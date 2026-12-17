/* RKO (20/11/26 01:22) — T8.16 (B): la síntesis de cada voz y la mezcla del renderizador AX del host. La semántica (acelerador, SRC,
 * filtro, envolvente, mezcla, depop) y sus fuentes, en port/include/audio/mx_voz.h. Enteros, sin coma flotante, sin estado global:
 * determinista e igual en cualquier host (Linux, Windows, Vita). C99. */
#include "audio/mx_voz.h"

#include <string.h>

/* la tabla propia del remuestreo polifase (GENERADA por tools/musyx/tabla_src.py; ADR 007, decisión 9) */
#include "mx_voz_tabla.inc"

#define MXV_FASES 256u
/* tope de muestras de entrada por muestra de salida (una relación absurda no cuelga el hilo del host: más de 64× no la pide ningún
 * tono de MusyX; se cuenta en raros) */
#define MXV_MAX_AVANCE 64u

static inline int16_t sat16(int64_t x) {
    return (int16_t)(x > 32767 ? 32767 : (x < -32768 ? -32768 : x));
}

/* suelo de x / 2^n para 64 bits */
static inline int64_t asr64(int64_t x, unsigned n) {
    return x >= 0 ? (int64_t)((uint64_t)x >> n) : (int64_t)~(~(uint64_t)x >> n);
}

static inline uint8_t rd8(const MxvAram* a, uint32_t off, MxvVoz* v) {
    if (a && a->m && off < a->bytes) return a->m[off];
    v->raros++;
    return 0;
}

int16_t mxv_adpcm_nibble(unsigned nib, unsigned ps, const int16_t coef[8][2], int16_t* yn1, int16_t* yn2) {
    int32_t n = (nib & 8u) ? (int32_t)(nib & 15u) - 16 : (int32_t)(nib & 15u);
    unsigned k = (ps >> 4) & 7u;
    int64_t pred = 1024 + (int64_t)coef[k][0] * *yn1 + (int64_t)coef[k][1] * *yn2;
    int16_t s = sat16((int64_t)n * ((int64_t)1 << (ps & 15u)) + asr64(pred, 11));

    *yn2 = *yn1;
    *yn1 = s;
    return s;
}

int16_t mxv_acelerador(MxvVoz* v, const MxvAram* a) {
    int16_t s;

    switch (v->formato) {
    case MXL_FMT_ADPCM: {
        uint8_t b;

        if ((v->cur & 15u) == 0) {   /* cabecera de la trama: el pred_scale nuevo */
            v->ps = rd8(a, v->cur >> 1, v);
            v->cur += 2;
        }
        b = rd8(a, v->cur >> 1, v);
        s = mxv_adpcm_nibble((v->cur & 1u) ? (b & 15u) : (b >> 4), v->ps, v->coef, &v->yn1, &v->yn2);
        break;
    }
    case MXL_FMT_PCM16: {
        int16_t x = 0;

        if (a && a->m && v->cur < a->bytes / 2u)
            x = (int16_t)(uint16_t)((uint32_t)a->m[v->cur * 2u] << 8 | a->m[v->cur * 2u + 1u]);
        else
            v->raros++;
        s = sat16(asr64((int64_t)x * v->gain, 11));
        v->yn2 = v->yn1;
        v->yn1 = s;
        break;
    }
    case MXL_FMT_PCM8:
        s = sat16((int64_t)(int8_t)rd8(a, v->cur, v) * v->gain);
        v->yn2 = v->yn1;
        v->yn1 = s;
        break;
    default:
        s = 0;
        v->raros++;
        break;
    }
    if (v->cur == v->end) {   /* la última muestra (incluida): al bucle, con su contexto */
        v->cur = v->loop;
        v->ps = v->loop_ps;
        if (v->tipo_bucle == 0) {
            v->yn1 = v->loop_yn1;
            v->yn2 = v->loop_yn2;
        }
        v->fines++;
    } else {
        v->cur++;
    }
    return s;
}

int16_t mxv_src(const int16_t h[4], uint16_t frac, unsigned src, unsigned coef_sel) {
    if (src == 1)   /* lineal, en el mismo punto que la polifase (entre h[1] y h[2]) */
        return sat16(h[1] + asr64((int64_t)(h[2] - h[1]) * frac, 16));
    {
        const int16_t* c = mxv_src_tabla[coef_sel > 2u ? 2u : coef_sel][frac >> 8];
        int32_t acc = (int32_t)c[0] * h[0] + (int32_t)c[1] * h[1] + (int32_t)c[2] * h[2] + (int32_t)c[3] * h[3] + 8192;

        return sat16(mxv_asr(acc, 14));
    }
}

static inline void meter(MxvVoz* v, int16_t s) {
    v->hist[0] = v->hist[1];
    v->hist[1] = v->hist[2];
    v->hist[2] = v->hist[3];
    v->hist[3] = s;
}

void mxv_voz_arrancar(MxvVoz* v, const MxlFuente* f) {
    unsigned i;

    v->formato = f->formato;
    v->bucle = f->bucle;
    v->tipo_bucle = f->loop_type;
    v->conocida = 1;
    v->cur = f->dir_actual;
    v->loop = f->dir_bucle;
    v->end = f->dir_fin;
    for (i = 0; i < 16; i++) v->coef[i >> 1][i & 1] = f->coef[i];
    v->gain = f->ganancia;
    v->ps = f->ps;
    v->yn1 = f->yn1;
    v->yn2 = f->yn2;
    v->loop_ps = f->loop_ps;
    v->loop_yn1 = f->loop_yn1;
    v->loop_yn2 = f->loop_yn2;
    v->frac = f->frac;
    for (i = 0; i < 4; i++) v->hist[i] = f->ult[i];
    v->lpf_yn1 = 0;
    memset(v->ultimo, 0, sizeof v->ultimo);
    v->ultimo_buses = 0;
}

void mxv_voz_ms(MxvVoz* v, const MxlVozMs* ms, const MxvAram* a, MxvBuses* b, unsigned sub) {
    int32_t* bus[MXV_BUSES];
    unsigned nb = 0, idx[MXV_BUSES], k, i;

    if (!ms->suena || !v->conocida || sub >= MXV_SUB) {
        memset(v->ultimo, 0, sizeof v->ultimo);
        v->ultimo_buses = 0;
        return;
    }
    for (i = 0; i < MXV_BUSES; i++)
        if (ms->buses & (1u << i)) {
            idx[nb] = i;
            bus[nb++] = &b->m[i][sub * MXV_MS];
        }
    memset(v->ultimo, 0, sizeof v->ultimo);
    v->ultimo_buses = ms->buses;
    for (k = 0; k < MXV_MS; k++) {
        int16_t y, e;

        /* 1-2. el acelerador y el remuestreo */
        if (ms->src_select == 2) {
            y = mxv_acelerador(v, a);
            meter(v, y);
        } else {
            uint64_t f = (uint64_t)v->frac + ms->ratio;
            uint64_t n = f >> 16;

            y = mxv_src(v->hist, v->frac, ms->src_select, ms->coef_select);
            v->frac = (uint16_t)f;
            if (n > MXV_MAX_AVANCE) {
                n = MXV_MAX_AVANCE;
                v->raros++;
            }
            while (n--) meter(v, mxv_acelerador(v, a));
        }
        /* 3. la envolvente: MUL/MULMV CON SIGNO de la envolvente por la muestra (0x0359-0x0397), ×2 (M2), suelo y saturación (SET40).
         * RKO (20/11/26 01:57) — T8.16 (R): el SET15 de 0x0329 solo vale para la familia MULX (la tabla de 0x032F: 0x8000 sin signo por 2·delta);
         * MUL y MULMV multiplican siempre con signo (Dolphin, GPL, solo leído: Core/DSP/Interpreter/DSPIntMultiplier.cpp, «treat them both as
         * signed»). La envolvente de MusyX no pasa de 0x7FFF (synth_adsr.c), así que en el juego da lo mismo; arriba de 0x7FFF invierte la fase */
        e = sat16(mxv_asr((int32_t)y * (int32_t)(int16_t)(uint16_t)(ms->env.v0 + k * (uint32_t)(int32_t)ms->env.delta), 15));
        /* 4. el filtro de un polo, DESPUÉS de la envolvente (microcódigo 0x039A, tras el bucle de 0x0351), coeficientes sin signo */
        if (ms->lpf_on) {
            e = sat16(asr64((int64_t)e * ms->lpf_a0 + (int64_t)v->lpf_yn1 * ms->lpf_b0, 15));
            v->lpf_yn1 = e;
        }
        /* 5. la mezcla */
        for (i = 0; i < nb; i++) {
            const MxlRampa* r = &ms->vol[idx[i]];
            int32_t c = mxv_asr((int32_t)e * (int16_t)(uint16_t)(r->v0 + k * (uint32_t)(int32_t)r->delta), 15);

            bus[i][k] += c;
            if (k == MXV_MS - 1) v->ultimo[idx[i]] = (int16_t)c;
        }
    }
}

void mxv_depop_voz(MxvDepop* d, MxvVoz* v) {
    unsigned i;

    for (i = 0; i < MXV_BUSES; i++) {
        if (v->ultimo_buses & (1u << i)) {
            int32_t s = d->suma[i] + v->ultimo[i];
            d->suma[i] = s > 0x7FFFFF ? 0x7FFFFF : (s < -0x7FFFFF ? -0x7FFFFF : s);
        }
        v->ultimo[i] = 0;
    }
    v->ultimo_buses = 0;
}

void mxv_depop_tic(MxvDepop* d, MxvBuses* b) {
    unsigned i, k;

    for (i = 0; i < MXV_BUSES; i++) {
        int32_t h = d->suma[i], delta;

        if (h == 0) continue;
        if (h <= -160) delta = h <= -3200 ? 20 : -h / 160;
        else if (h >= 160) delta = h >= 3200 ? -20 : -h / 160;
        else delta = 0;
        for (k = 0; k < MXV_TIC; k++) b->m[i][k] += h + delta * (int32_t)k;
        d->suma[i] = h + delta * (int32_t)MXV_TIC;
    }
}

void mxv_a_s16(const int32_t* bus, unsigned n, int16_t* out, unsigned paso) {
    unsigned k;

    for (k = 0; k < n; k++) out[k * paso] = sat16(bus[k]);
}

void mxv_iniciar(MxvMezcla* m) {
    memset(m, 0, sizeof *m);
}

void mxv_tic(MxvMezcla* m, const MxlTic* t, const MxvAram* a) {
    unsigned i, s, sub, k, maestros = 0;

    m->tics++;
    memset(m->estudio, 0, sizeof m->estudio);
    memset(&m->salida, 0, sizeof m->salida);
    /* al principio del tic: los cortes (depop con lo último de cada voz), los arranques y lo que la CPU puede cambiar de la fuente de
     * una voz que sigue (el bucle de los streams) */
    for (i = 0; i < t->n_voces && i < MXL_VOCES; i++) {
        const MxlVoz* lv = &t->voz[i];
        MxvVoz* v;

        if (lv->indice >= MXL_VOCES) continue;
        v = &m->voz[lv->indice];
        if (lv->corta) mxv_depop_voz(&m->depop[lv->estudio < MXL_ESTUDIOS ? lv->estudio : 0], v);
        if (lv->arranca) {
            mxv_voz_arrancar(v, &lv->fuente);
        } else if (v->conocida && lv->en_cadena) {
            v->loop = lv->fuente.dir_bucle;
            v->end = lv->fuente.dir_fin;
            v->loop_ps = lv->fuente.loop_ps;
            v->loop_yn1 = lv->fuente.loop_yn1;
            v->loop_yn2 = lv->fuente.loop_yn2;
        }
        if (lv->muda) v->conocida = 0;
        if (lv->lpf_reset) v->lpf_yn1 = 0;
    }
    /* cada estudio: sus voces en el orden de la cadena (el de la DSP), las 5 subtramas, y su depop (el del host y el del _SPB, que en el
     * port vale 0) */
    for (s = 0; s < MXL_ESTUDIOS; s++) {
        const MxlEstudio* st = &t->estudio[s];
        MxvBuses* b = &m->estudio[s];

        if (!st->activo) continue;
        for (i = 0; i < st->n_voces && i < MXL_VOCES; i++) {
            const MxlVoz* lv;

            if (st->voces[i] >= t->n_voces) continue;
            lv = &t->voz[st->voces[i]];
            if (lv->indice >= MXL_VOCES || !lv->en_cadena || lv->muda) continue;
            for (sub = 0; sub < MXV_SUB; sub++) {
                mxv_voz_ms(&m->voz[lv->indice], &lv->ms[sub], a, b, sub);
                if (lv->ms[sub].suena) m->voces_ms++;
            }
        }
        mxv_depop_tic(&m->depop[s], b);
        for (k = 0; k < MXV_BUSES; k++) {
            int32_t d0 = st->depop_inicio[k], dd = st->depop_delta[k];
            unsigned n;

            if (d0 == 0 && dd == 0) continue;
            for (n = 0; n < MXV_TIC; n++) b->m[k][n] += d0 + dd * (int32_t)n;
        }
        if (st->maestro) maestros++;
    }
    /* la salida: los estudios maestros (MIX_AUXB_NOWRITE); si no hay ninguno marcado, todos los activos */
    for (s = 0; s < MXL_ESTUDIOS; s++) {
        const MxlEstudio* st = &t->estudio[s];

        if (!st->activo || (maestros && !st->maestro)) continue;
        for (k = 0; k < MXV_BUSES; k++)
            for (i = 0; i < MXV_TIC; i++) m->salida.m[k][i] += m->estudio[s].m[k][i];
    }
}
