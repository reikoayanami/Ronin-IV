/* RKO (20/11/26 01:20) — T8.16 (C): los efectos de MusyX en la salida del host (contrato en include/audio/efectos.h). C99. */
#include "audio/efectos.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "audio/mx_aux.h"
#include "audio/mx_lista.h"
#include "audio/mx_voz.h"
#include "os/ai.h"

/* ---------------------------------------------------------------------------------------------- el motor: A (lista) + B (voz) ---- */
/* RKO (20/11/26 01:23) — T8.16 (C): el estado de A (mx_lista: la copia del lado de la DSP de cada voz) y de B (mx_voz: las fuentes, el depop y los
 * buses), ≈ 150 KB en el montón del host */
struct AuFxMotor {
    MxlEstado lista;
    MxlTic tic;
    MxvMezcla mezcla;
    MxaEstado aux; /* RKO (20/11/26 07:07) — T8.17 (B): los auxiliares de A (audio/mx_aux.h: reverb HI y eco) */
};

static struct AuFxMotor* motor_nuevo(void) {
    struct AuFxMotor* m = calloc(1, sizeof *m);

    if (m != NULL) mxl_iniciar(&m->lista), mxv_iniciar(&m->mezcla), mxa_iniciar(&m->aux, 0);
    return m;
}
static void motor_soltar(struct AuFxMotor* m) {
    if (m != NULL) mxa_cerrar(&m->aux);
    free(m);
}

/* RKO (20/11/26 07:07) — T8.17 (B): sin auxiliares (SCON4_AUDIO_AUX=0, opción del port para escuchar sin ellos; la consola los tiene) y sus cuentas */
void au_fx_sin_aux(AuEfectos* fx, int apagado) {
    /* RKO (08/12/26 15:57) — T9.16a (B): con mxa_apagar: al cambiar en caliente («sonido reducido» del menú), los auxiliares vuelven a empezar como recién creados */
    if (fx->motor != NULL) mxa_apagar(&fx->motor->aux, apagado);
}
const MxaCuentas* au_fx_aux_cuentas(const AuEfectos* fx) { return fx->motor != NULL ? &fx->motor->aux.c : NULL; }
/* RKO (06/12/26 17:35) — T9.14 (B): el modo del salto de la reverb/eco sin envíos (audio/mx_aux.h: 0-3; por defecto SCON4_AUDIO_AUX_SALTO o 1) */
void au_fx_aux_salto(AuEfectos* fx, int modo) {
    if (fx->motor != NULL) mxa_salto(&fx->motor->aux, modo);
}

static int16_t sat16_32(int32_t v) { return (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : v); }

/* RKO (20/11/26 07:05) — T8.17 (B): los almacenamientos de la DSP con SET40 saturan a 32 bits (la lectura de AC.M de un acumulador de 40 bits
 * que no cabe en s32 da 0x7FFF/0x8000 arriba; abajo queda AC.L, lo que en la práctica no se ve: se modela como saturación entera) */
static int32_t sat32(int64_t v, uint64_t* cuenta) {
    if (v > INT32_MAX) return (*cuenta)++, INT32_MAX;
    if (v < INT32_MIN) return (*cuenta)++, INT32_MIN;
    return (int32_t)v;
}

uint32_t au_fx_salida_dsp(AuEfectos* fx, const int32_t* bl, const int32_t* br, const int32_t* bs, int32_t* l, int32_t* r) {
    uint32_t i, rec = 0;

    for (i = 0; i < AU_FX_TIC_32K; i++) {
        int32_t sa = fx->s_ant[i];
        /* SET_OPPOSITE_LR: L = −S_ant, R = +S_ant (sat32 del NEG), y MIX_AUXB_NOWRITE: + el principal (sat32) */
        int32_t L = sat32((int64_t)sat32(-(int64_t)sa, &fx->recortes_32) + bl[i], &fx->recortes_32);
        int32_t R = sat32((int64_t)sa + br[i], &fx->recortes_32);

        fx->s_ant[i] = bs[i]; /* OUTPUT: el S final (0 + el de los maestros) a dspSurround, para el tic siguiente */
        l[i] = sat16_32(L);
        r[i] = sat16_32(R);
        if (l[i] != L || r[i] != R) rec++;
    }
    return rec;
}

/* RKO (24/11/26 09:26) — T8.25 (B): las variantes reducidas del host (efectos.h: max_voces y src_lineal), sobre el tic que acaba de interpretar A y
 * antes de que lo sintetice B. Solo con alguna puesta: por defecto no se llama. */
_Static_assert(AU_FX_VOCES == MXL_VOCES, "AU_FX_VOCES");
static int voz_suena(const MxlVoz* v) {
    unsigned k;
    if (!v->en_cadena || v->muda) return 0;
    for (k = 0; k < MXL_MS; k++)
        if (v->ms[k].suena) return 1;
    return 0;
}
static uint32_t voz_volumen(const MxlVoz* v) {
    uint32_t e = 0, b = 0;
    unsigned k;
    for (k = 0; k < MXL_MS; k++) {
        const MxlVozMs* x = &v->ms[k];
        int32_t fin = (int32_t)x->env.v0 + 31 * (int32_t)x->env.delta;
        uint32_t f = fin < 0 ? 0u : fin > 0xFFFF ? 0xFFFFu : (uint32_t)fin;
        if (!x->suena) continue;
        if (x->env.v0 > e) e = x->env.v0;
        if (f > e) e = f;
        if (x->vol[MXL_BUS_L].v0 > b) b = x->vol[MXL_BUS_L].v0;
        if (x->vol[MXL_BUS_R].v0 > b) b = x->vol[MXL_BUS_R].v0;
    }
    return e * b;
}
static void reducir(AuEfectos* fx, struct AuFxMotor* m) {
    MxlTic* t = &m->tic;
    uint32_t vol[MXL_VOCES], i, k, dentro = 0;
    uint8_t* e = fx->lim;

    if (fx->src_lineal)
        for (i = 0; i < t->n_voces && i < MXL_VOCES; i++)
            for (k = 0; k < MXL_MS; k++) t->voz[i].ms[k].src_select = 1;
    if (fx->max_voces == 0) return;
    /* las que dejan de sonar quedan libres; las que re-arrancan se vuelven a decidir */
    for (i = 0; i < t->n_voces && i < MXL_VOCES; i++) {
        MxlVoz* v = &t->voz[i];
        vol[i] = 0;
        if (v->indice >= MXL_VOCES) continue;
        if (v->arranca && e[v->indice] == 2) e[v->indice] = 0;
        if (!voz_suena(v)) {
            e[v->indice] = 0;
            continue;
        }
        vol[i] = voz_volumen(v);
        if (e[v->indice] == 1) dentro++;
    }
    /* las nuevas, de la más fuerte a la más baja */
    for (;;) {
        uint32_t mejor = MXL_VOCES, j;
        for (i = 0; i < t->n_voces && i < MXL_VOCES; i++) {
            const MxlVoz* v = &t->voz[i];
            if (v->indice < MXL_VOCES && e[v->indice] == 0 && voz_suena(v) && (mejor == MXL_VOCES || vol[i] > vol[mejor])) mejor = i;
        }
        if (mejor == MXL_VOCES) break;
        if (dentro < fx->max_voces) {
            e[t->voz[mejor].indice] = 1, dentro++;
            continue;
        }
        /* lleno: la más baja de dentro sale si la nueva suena más */
        j = MXL_VOCES;
        for (i = 0; i < t->n_voces && i < MXL_VOCES; i++) {
            const MxlVoz* v = &t->voz[i];
            if (v->indice < MXL_VOCES && e[v->indice] == 1 && (j == MXL_VOCES || vol[i] < vol[j])) j = i;
        }
        if (j != MXL_VOCES && vol[mejor] > vol[j]) {
            const MxlVoz* s = &t->voz[j];
            e[s->indice] = 2;
            mxv_depop_voz(&m->mezcla.depop[s->estudio < MXL_ESTUDIOS ? s->estudio : 0], &m->mezcla.voz[s->indice]);
            e[t->voz[mejor].indice] = 1;
            fx->lim_expulsadas++;
        } else {
            e[t->voz[mejor].indice] = 2;
        }
    }
    /* las de fuera, calladas: no se sintetizan ni avanzan */
    for (i = 0; i < t->n_voces && i < MXL_VOCES; i++) {
        MxlVoz* v = &t->voz[i];
        if (v->indice >= MXL_VOCES || e[v->indice] != 2 || !voz_suena(v)) continue;
        for (k = 0; k < MXL_MS; k++) v->ms[k].suena = 0;
        fx->lim_calladas++;
    }
}

/* un tic: los buses L y R de la salida a 32 029 Hz (AU_FX_TIC_32K muestras), saturados a 16 bits como los escribe la DSP en el búfer de la
 * AI DMA (OUTPUT). RKO (20/11/26 07:07) — T8.17 (B): con los auxiliares de A y la salida final del microcódigo (au_fx_salida_dsp: el S del tic anterior en
 * contrafase en L/R); se cuenta si el S trae algo (fx->s_no_cero). 1 = hay algo distinto de cero */
static int motor_tic(AuEfectos* fx, const DspFoto* f, uint64_t s, int32_t* l, int32_t* r) {
    struct AuFxMotor* m = fx->motor;
    MxvAram aram = {fx->aram, AU_FX_ARAM};
    uint32_t i;
    int algo = 0;

    AuFxMedida* md = fx->medida; /* RKO (24/11/26 09:26) — T8.25 (B): la medida por fases (NULL: ni se lee el reloj) */
    uint64_t t0 = md ? md->reloj() : 0, t1;

    if (mxl_tic(&m->lista, f, &m->tic) != 0) {
        fx->sin_lista++;
        memset(l, 0, AU_FX_TIC_32K * sizeof *l);
        memset(r, 0, AU_FX_TIC_32K * sizeof *r);
        if (md) md->ns[0] += md->reloj() - t0;
        return 0;
    }
    if (m->tic.errores) fx->errores_lista++, fx->errores_bits |= m->tic.errores;
    if (md) {
        t1 = md->reloj(), md->ns[0] += t1 - t0, t0 = t1;
        for (i = 0; i < m->tic.n_voces && i < MXL_VOCES; i++) md->voces += (uint32_t)voz_suena(&m->tic.voz[i]);
    }
    if (fx->max_voces || fx->src_lineal) reducir(fx, m); /* T8.25 (B): solo con una variante reducida */
    if (md) {
        for (i = 0; i < m->tic.n_voces && i < MXL_VOCES; i++) md->mezcladas += (uint32_t)voz_suena(&m->tic.voz[i]);
        t0 = md->reloj(); /* (el recuento no entra en la medida) */
    }
    mxv_tic(&m->mezcla, &m->tic, &aram);
    fx->voces_ms = m->mezcla.voces_ms;
    if (md) t1 = md->reloj(), md->ns[1] += t1 - t0, t0 = t1;
    /* RKO (20/11/26 07:07) — T8.17 (B): los auxiliares (A): guardan los envíos, suman la vuelta (de hace 2 tics) a L/R/S del estudio y de la salida y hacen
     * el efecto; en el microcódigo es MIX_AUXA/AUXB, antes de UPLOAD_LRS y de la salida final */
    mxa_tic(&m->aux, f, &m->tic, &m->mezcla);
    if (md) t1 = md->reloj(), md->ns[2] += t1 - t0, t0 = t1;
    /* RKO (20/11/26 07:05) — T8.17 (B): la salida final como el microcódigo (efectos.h): SET_OPPOSITE_LR con el S del tic anterior, el principal
     * de los maestros y OUTPUT (sat16 de L y R; S a dspSurround) */
    for (i = 0; i < AU_FX_TIC_32K; i++)
        if (m->mezcla.salida.m[MXL_BUS_S][i] != 0) fx->s_no_cero++;
    fx->recortes_dsp += au_fx_salida_dsp(fx, m->mezcla.salida.m[MXL_BUS_L], m->mezcla.salida.m[MXL_BUS_R], m->mezcla.salida.m[MXL_BUS_S], l, r);
    for (i = 0; i < AU_FX_TIC_32K; i++) algo |= l[i] | r[i];
    if (md) md->ns[3] += md->reloj() - t0;
    for (i = 0; i < m->tic.n_voces; i++) {
        const MxlVoz* v = &m->tic.voz[i];
        if (v->arranca) fx->arranques++;
        if (v->corta) fx->cortes++;
        if (fx->traza && (v->arranca || v->corta)) { /* SCON4_AUDIO_EFECTOS_TRAZA: hora, frame, qué, voz, subtrama, muestra de salida, y
                                                       * la primera subtrama en que suena (5: ninguna) */
            unsigned k = 0;
            while (k < MXL_MS && !v->ms[k].suena) k++;
            fprintf(fx->traza, "%lld\t%u\t%s\t%u\t%u\t%llu\t%u\n", (long long)f->tiempo, fx->frame, v->arranca ? "arranca" : "corta", v->indice,
                    v->arranca ? v->ms_arranque : 0u, (unsigned long long)(s + (v->arranca ? v->ms_arranque : 0u) * 48u), k);
        }
    }
    return algo != 0;
}

/* RKO (22/11/26 20:10) — T8.18 (C): SCON4_AUDIO_WAV_DSP: un tic de la salida de la DSP (L y R ya a 16 bits), en s16 LE intercalado. Solo escribe */
static void volcar_dsp(AuEfectos* fx, const int32_t* l, const int32_t* r) {
    uint8_t b[4 * AU_FX_TIC_32K];
    uint32_t i;

    for (i = 0; i < AU_FX_TIC_32K; i++) {
        uint16_t a = (uint16_t)(int16_t)l[i], c = (uint16_t)(int16_t)r[i];
        b[4 * i] = (uint8_t)a, b[4 * i + 1] = (uint8_t)(a >> 8), b[4 * i + 2] = (uint8_t)c, b[4 * i + 3] = (uint8_t)(c >> 8);
    }
    fwrite(b, 4, AU_FX_TIC_32K, fx->wav_dsp);
    fx->wav_dsp_muestras += AU_FX_TIC_32K;
}

/* ------------------------------------------------------------------------------------------------------------- utilidades ---- */
static uint64_t ns_ahora(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000u + (uint64_t)ts.tv_nsec;
}

static int16_t sat16(int64_t v) { return (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : v); }

/* que quepan las muestras [base, hasta) en el búfer en espera (crece; lo nuevo, a cero) */
static int reservar(AuEfectos* fx, uint64_t hasta) {
    uint64_t q = hasta - fx->base;

    if (q > fx->cap) {
        uint32_t nc = fx->cap ? fx->cap : 4096;
        int32_t* p;

        while (nc < q) nc *= 2;
        p = realloc(fx->buf, (size_t)nc * 2 * sizeof *p);
        if (p == NULL) return -1;
        fx->buf = p, fx->cap = nc;
    }
    if (q > fx->n) {
        memset(fx->buf + 2 * fx->n, 0, (size_t)(q - fx->n) * 2 * sizeof *fx->buf);
        fx->n = (uint32_t)q;
    }
    return 0;
}

/* ------------------------------------------------------------------------------------------------------------- interfaz ---- */
int au_fx_iniciar(AuEfectos* fx, int callar) {
    memset(fx, 0, sizeof *fx);
    fx->aram = calloc(1, AU_FX_ARAM);
    fx->motor = motor_nuevo();
    if (fx->aram == NULL || fx->motor == NULL) {
        au_fx_cerrar(fx);
        return -1;
    }
    fx->callar = callar;
    return 0;
}

void au_fx_cerrar(AuEfectos* fx) {
    free(fx->aram);
    motor_soltar(fx->motor);
    free(fx->buf);
    fx->aram = NULL, fx->motor = NULL, fx->buf = NULL;
    fx->n = fx->cap = 0;
    free(fx->ai.buf); /* RKO (23/11/26 21:36) — T8.24 (D) */
    memset(&fx->ai, 0, sizeof fx->ai);
}

void au_fx_aram(AuEfectos* fx, uint32_t dir, const uint8_t* datos, uint32_t n) {
    if (fx->aram == NULL) return;
    fx->escrituras++;
    if (dir >= AU_FX_ARAM || n > AU_FX_ARAM - dir) { /* la simulación aborta antes (gos_aram_host): no pasa */
        fx->aram_fuera++;
        return;
    }
    memcpy(fx->aram + dir, datos, n);
    fx->bytes_aram += n;
}

void au_fx_perdido(AuEfectos* fx, uint32_t tipo) {
    if (tipo == DSP_EV_FOTO) fx->perdidas_fotos++;
    else fx->perdidas_aram++;
}

static void colocar(AuEfectos* fx, uint64_t s, int32_t* l, int32_t* r);

/* RKO (24/11/26 13:32) — T8.26 (B): las 2 últimas fotos sintetizadas (las que serían los búferes viejos si ahora empezara un vídeo) */
static void guardar_ult(AuEfectos* fx, const int32_t* l, const int32_t* r) {
    memcpy(fx->ult[0], fx->ult[1], sizeof fx->ult[0]);
    memcpy(fx->ult[1][0] + 1, l, AU_FX_TIC_32K * sizeof *l);
    memcpy(fx->ult[1][1] + 1, r, AU_FX_TIC_32K * sizeof *r);
    if (fx->n_ult < 2) fx->n_ult++;
}

/* dónde cae el bloque de la hora t (efectos.h); actualiza dónde caerá el siguiente */
static uint64_t donde(AuEfectos* fx, int64_t t, int64_t t0) {
    uint64_t s = (uint64_t)(t - t0) * 2u / AI_MEDIOS_TICKS_48K + AU_FX_LATENCIA;

    /* RKO (24/11/26 13:32) — T8.26 (B): la 1.ª foto tras un vídeo (efectos.h, «la vuelta del vídeo»): a fin + 480, con los 2 búferes viejos delante */
    if (!fx->hay_sig && fx->ai.hay_sig && fx->ai.colocados > 0) {
        uint64_t fin = fx->ai.sig, v = fin + AU_FX_VUELTA;

        if (s + AU_FX_PEGA >= v && s <= v + AU_FX_PEGA) {
            int k;

            fx->vueltas++;
            s = fin + 2 * AU_FX_TIC_48K;
            for (k = 0; k < fx->n_viejos && !fx->callar; k++) {
                int32_t l[AU_FX_TIC_32K + 1], r[AU_FX_TIC_32K + 1];
                int j = 2 - fx->n_viejos + k; /* con una sola foto vieja, la segunda posición */

                memcpy(l, fx->viejos[j][0], sizeof l);
                memcpy(r, fx->viejos[j][1], sizeof r);
                if (fx->wav_dsp) volcar_dsp(fx, l + 1, r + 1);
                colocar(fx, fin + (uint64_t)j * AU_FX_TIC_48K, l, r);
                fx->viejos_sonados++;
            }
        }
        fx->n_viejos = 0;
    }
    if (fx->hay_sig) {
        if (s + AU_FX_PEGA >= fx->sig && s <= fx->sig + AU_FX_PEGA) s = fx->sig;
        else {
            fx->saltos++;
            if (s < fx->sig) s = fx->sig; /* nunca encima del anterior */
        }
    }
    fx->hay_sig = 1;
    fx->sig = s + AU_FX_TIC_48K;
    return s;
}

/* el bloque l/r (AU_FX_TIC_32K muestras desde l[1]; l[0] se usa para la última del bloque anterior) remuestreado 2 → 3 en la salida desde
 * la muestra s. Lineal: la salida m está en la entrada −1 + 2m/3 (media muestra de entrada de retardo), con división entera de C */
static void colocar_lineal(AuEfectos* fx, uint64_t s, int32_t* l, int32_t* r) {
    int32_t* o;
    uint32_t m;
    int nada;

    l[0] = fx->x_ant[0], r[0] = fx->x_ant[1];
    fx->x_ant[0] = l[AU_FX_TIC_32K], fx->x_ant[1] = r[AU_FX_TIC_32K];
    if (s < fx->base) { /* la música ya pasó por aquí (no debería: los eventos van en orden y hay 15 ms de latencia) */
        fx->tarde++;
        return;
    }
    nada = l[0] == 0 && r[0] == 0;
    for (m = 1; nada && m <= AU_FX_TIC_32K; m++) nada = l[m] == 0 && r[m] == 0;
    if (nada) return; /* todo a cero: lo que no está en el búfer es silencio */
    if (s + AU_FX_TIC_48K - fx->base > AU_FX_LEJOS || reservar(fx, s + AU_FX_TIC_48K) != 0) { /* la música no avanza: no se guarda más */
        fx->lejos++;
        return;
    }
    o = fx->buf + 2 * (s - fx->base);
    for (m = 0; m < AU_FX_TIC_48K; m++) {
        uint32_t k = (2 * m) / 3, fr = (2 * m) % 3; /* entrada (con el desplazamiento de 1) y fracción en tercios */
        int32_t a, b;

        a = fr == 0 ? l[k] : (l[k] * (3 - (int32_t)fr) + l[k + 1] * (int32_t)fr) / 3;
        b = fr == 0 ? r[k] : (r[k] * (3 - (int32_t)fr) + r[k + 1] * (int32_t)fr) / 3;
        o[2 * m] = a, o[2 * m + 1] = b;
        if (a || b) fx->muestras_no_cero++;
        if (a > fx->pico) fx->pico = a;
        if (-a > fx->pico) fx->pico = -a;
        if (b > fx->pico) fx->pico = b;
        if (-b > fx->pico) fx->pico = -b;
    }
}

/* RKO (20/11/26 07:05) — T8.17 (B): EL FIR 2 → 3 con la tabla propia (efectos.h; tools/musyx/tabla_2a3.py). La salida m del bloque (0-239) es
 * y[m] = suelo((16384 + Σ_i c[p][i]·x[k0 − i]) / 32768), p = 2m mod 3, k0 = (2m − p)/3, sobre la historia (AU_FX_HIST entradas) y el bloque;
 * cae en s − AU_FX_RETARDO + m (el retardo del grupo, exacto, compensado). En 64 bits, sin coma flotante: igual en la Vita. */
#include "efectos_2a3.inc"

static int32_t asr64_15(int64_t x) { return (int32_t)(x >= 0 ? (int64_t)((uint64_t)x >> 15) : (int64_t)~(~(uint64_t)x >> 15)); }

static void colocar_fir(AuEfectos* fx, uint64_t s, const int32_t* l, const int32_t* r) {
    int32_t x[2][AU_FX_HIST + AU_FX_TIC_32K];
    const int32_t* e[2] = {l + 1, r + 1};
    uint64_t o0;
    int32_t* o;
    uint32_t m, c, i;
    int nada = 1;

    for (c = 0; c < 2; c++) {
        memcpy(x[c], fx->hist[c], sizeof fx->hist[c]);
        memcpy(x[c] + AU_FX_HIST, e[c], AU_FX_TIC_32K * sizeof(int32_t));
        memcpy(fx->hist[c], x[c] + AU_FX_TIC_32K, sizeof fx->hist[c]);
        for (i = 0; nada && i < AU_FX_HIST + AU_FX_TIC_32K; i++) nada = x[c][i] == 0;
    }
    if (nada) return; /* entrada y cola a cero: la salida también (lo que no está en el búfer es silencio) */
    if (s < AU_FX_RETARDO || s - AU_FX_RETARDO < fx->base) { /* la música ya pasó por aquí (no debería: 15 ms de latencia) */
        fx->tarde++;
        return;
    }
    o0 = s - AU_FX_RETARDO;
    if (o0 + AU_FX_TIC_48K - fx->base > AU_FX_LEJOS || reservar(fx, o0 + AU_FX_TIC_48K) != 0) {
        fx->lejos++;
        return;
    }
    o = fx->buf + 2 * (o0 - fx->base);
    for (m = 0; m < AU_FX_TIC_48K; m++) {
        uint32_t p = (2 * m) % 3, k0 = (2 * m - p) / 3 + AU_FX_HIST;
        const int16_t* t = au_fx_2a3_tabla[p];

        for (c = 0; c < 2; c++) {
            int64_t acc = 16384;
            int32_t y;

            for (i = 0; i < AU_FX_2A3_TAPS; i++) acc += (int64_t)t[i] * x[c][k0 - i];
            y = asr64_15(acc);
            o[2 * m + c] = y;
            if (y > 32767 || y < -32768) fx->sobre16++;
            if (y > fx->pico) fx->pico = y;
            if (-y > fx->pico) fx->pico = -y;
        }
        if (o[2 * m] || o[2 * m + 1]) fx->muestras_no_cero++;
    }
}

static void colocar(AuEfectos* fx, uint64_t s, int32_t* l, int32_t* r) {
    if (fx->lineal) colocar_lineal(fx, s, l, r);
    else colocar_fir(fx, s, l, r);
}

void au_fx_foto(AuEfectos* fx, const DspFoto* f, int hay_t0, int64_t t0) {
    int32_t l[AU_FX_TIC_32K + 1], r[AU_FX_TIC_32K + 1];
    uint64_t s, ns0, d;

    if (fx->aram == NULL) return;
    if (fx->medida) memset(fx->medida->ns, 0, sizeof fx->medida->ns), fx->medida->voces = fx->medida->mezcladas = 0; /* T8.25 (B) */
    fx->fotos++;
    if (f->recortada) fx->recortadas++;
    if (!hay_t0 || f->tiempo < t0) { /* aún no hay música: sin sitio en la salida */
        fx->antes_t0++;
        /* RKO (20/11/26 01:57) — T8.16 (R): pero A y B la ven igual (sin colocarla): si no, la primera foto sintetizada no es la siguiente
         * (MXL_ERR_SALTO) y una voz que arrancara antes de la música se quedaría muda hasta re-arrancar */
        if (!fx->callar) {
            motor_tic(fx, f, 0, l + 1, r + 1);
            if (fx->wav_dsp) volcar_dsp(fx, l + 1, r + 1); /* T8.18 (C) */
            guardar_ult(fx, l + 1, r + 1);                 /* T8.26 (B) */
        }
        return;
    }
    s = donde(fx, f->tiempo, t0);
    if (fx->callar) return;
    /* el tic: A + B + el remuestreo (coste medido con el reloj del host: solo informativo, no cambia nada de lo que suena) */
    ns0 = ns_ahora();
    motor_tic(fx, f, s, l + 1, r + 1);
    if (fx->wav_dsp) volcar_dsp(fx, l + 1, r + 1); /* T8.18 (C) */
    guardar_ult(fx, l + 1, r + 1);                 /* T8.26 (B): antes de colocar (colocar_lineal toca l[0]) */
    fx->sintetizadas++;
    if (fx->medida) { /* RKO (24/11/26 09:26) — T8.25 (B): el 2 → 3, la fase 4 */
        uint64_t c0 = fx->medida->reloj();
        colocar(fx, s, l, r);
        fx->medida->ns[4] += fx->medida->reloj() - c0;
    } else {
        colocar(fx, s, l, r);
    }
    d = ns_ahora() - ns0;
    fx->ns_total += d;
    if (d > fx->ns_max) fx->ns_max = d;
}

/* ------------------------------------------------------------------------------ lo que la AI DMA lee de la RAM (el vídeo) ---- */
/* RKO (23/11/26 21:36) — T8.24 (D): el búfer propio (efectos.h, AuFxAi), el corte de los efectos de MusyX y el bloque */
static int reservar_ai(AuFxAi* a, uint64_t hasta) {
    uint64_t q = hasta - a->base;

    if (q > a->cap) {
        uint32_t nc = a->cap ? a->cap : 4096;
        int32_t* p;

        while (nc < q) nc *= 2;
        p = realloc(a->buf, (size_t)nc * 2 * sizeof *p);
        if (p == NULL) return -1;
        a->buf = p, a->cap = nc;
    }
    if (q > a->n) {
        memset(a->buf + 2 * a->n, 0, (size_t)(q - a->n) * 2 * sizeof *a->buf);
        a->n = (uint32_t)q;
    }
    return 0;
}

static void consumir_ai(AuFxAi* a, uint64_t hasta) {
    if (hasta <= a->base) return;
    if (hasta >= a->base + a->n) {
        a->base = hasta, a->n = 0;
        return;
    }
    memmove(a->buf, a->buf + 2 * (hasta - a->base), (size_t)(a->base + a->n - hasta) * 2 * sizeof *a->buf);
    a->n -= (uint32_t)(hasta - a->base);
    a->base = hasta;
}

/* desde la muestra s la AI lee otro búfer: lo que haya de MusyX desde ahí no suena (la consola nunca lo lee) y los efectos empiezan de cero */
static void cortar_efectos(AuEfectos* fx, uint64_t s) {
    int algo = 0;

    if (fx->buf != NULL && fx->n > 0 && s < fx->base + fx->n) {
        uint64_t desde = s < fx->base ? fx->base : s, j;

        for (j = desde; j < fx->base + fx->n; j++)
            if (fx->buf[2 * (j - fx->base)] || fx->buf[2 * (j - fx->base) + 1]) fx->ai.tiradas++;
        fx->n = (uint32_t)(desde - fx->base);
        algo = 1;
    }
    if (fx->hay_sig) {
        fx->hay_sig = 0;
        /* RKO (24/11/26 13:32) — T8.26 (B): las 2 últimas fotos son los búferes viejos que la AI tocará al volver (efectos.h) */
        memcpy(fx->viejos, fx->ult, sizeof fx->viejos);
        fx->n_viejos = fx->n_ult;
        memset(fx->hist, 0, sizeof fx->hist);
        fx->x_ant[0] = fx->x_ant[1] = 0;
        algo = 1;
    }
    if (algo) fx->ai.cortes++;
}

/* SCON4_AUDIO_WAV_DSP: el bloque tal cual (s16 LE, L y R) */
static void volcar_lr(AuEfectos* fx, const int16_t* lr, uint32_t n) {
    uint8_t b[4 * AU_FX_AI_MAX];
    uint32_t i;

    for (i = 0; i < 2 * n; i++) b[2 * i] = (uint8_t)(uint16_t)lr[i], b[2 * i + 1] = (uint8_t)((uint16_t)lr[i] >> 8);
    fwrite(b, 4, n, fx->wav_dsp);
    fx->wav_dsp_muestras += n;
}

void au_fx_ai(AuEfectos* fx, int64_t t, int hay_t0, int64_t t0, const int16_t* lr, uint32_t n, uint32_t medios) {
    AuFxAi* a = &fx->ai;
    int32_t x[2][AU_FX_HIST + AU_FX_AI_MAX];
    int a32 = medios == AI_MEDIOS_TICKS_32K;
    uint64_t s, o0;
    uint32_t nout, m, c, i;
    int nada = 1;

    if (n == 0 || n > AU_FX_AI_MAX || (!a32 && medios != AI_MEDIOS_TICKS_48K) || (a32 && n % 2 != 0)) {
        a->raros++;
        return;
    }
    if (fx->wav_dsp && a32) volcar_lr(fx, lr, n);
    if (!hay_t0 || t < t0) { /* aún no hay música: sin sitio en la salida (como las fotos de la DSP) */
        a->antes_t0++;
        a->hay_sig = 0;
        return;
    }
    s = (uint64_t)(t - t0) * 2u / AI_MEDIOS_TICKS_48K;
    if (a->hay_sig && s + AU_FX_PEGA >= a->sig && s <= a->sig + AU_FX_PEGA) {
        s = a->sig; /* va pegado al anterior: la AI DMA es periódica y exacta */
    } else {
        a->tramos++;
        memset(a->hist, 0, sizeof a->hist);
        if (a->hay_sig && s < a->sig) s = a->sig; /* nunca encima del anterior */
    }
    nout = a32 ? n / 2 * 3 : n;
    a->hay_sig = 1;
    a->sig = s + nout;
    cortar_efectos(fx, s);
    a->colocados++;
    /* la entrada con su historia (a 48 kHz no hay FIR: la historia no se usa) */
    for (c = 0; c < 2; c++) {
        for (i = 0; i < AU_FX_HIST; i++) x[c][i] = a->hist[c][i];
        for (i = 0; i < n; i++) x[c][AU_FX_HIST + i] = lr[2 * i + c];
        if (a32) memcpy(a->hist[c], x[c] + n, sizeof a->hist[c]);
        for (i = 0; nada && i < AU_FX_HIST + n; i++) nada = x[c][i] == 0;
    }
    if (nada) return; /* entrada y cola a cero: la salida también (lo que no está en el búfer es silencio) */
    /* SIN compensar el retardo del FIR (AU_FX_RETARDO, 0,5 ms): el bloque llega en el instante en que empieza a sonar y la música ya puede
     * haber emitido hasta ahí (los efectos tienen 15 ms de margen; esto, ninguno), así que el vídeo sale 24 muestras (0,5 ms) después de su
     * hora, siempre lo mismo. Si aun así la música ya pasó por el principio (redondeos del stream: ±1 muestra), se escribe desde donde va */
    o0 = s;
    if (o0 + nout <= a->base) {
        a->tarde++;
        return;
    }
    if (o0 + nout - a->base > AU_FX_LEJOS || reservar_ai(a, o0 + nout) != 0) {
        a->lejos++;
        return;
    }
    if (o0 < a->base) a->tarde++;
    for (m = 0; m < nout; m++) {
        int32_t* o;

        if (o0 + m < a->base) continue;
        o = a->buf + 2 * (o0 + m - a->base);

        for (c = 0; c < 2; c++) {
            int32_t y;

            if (a32) {
                uint32_t p = (2 * m) % 3, k0 = (2 * m - p) / 3 + AU_FX_HIST;
                const int16_t* tb = au_fx_2a3_tabla[p];
                int64_t acc = 16384;

                for (i = 0; i < AU_FX_2A3_TAPS; i++) acc += (int64_t)tb[i] * x[c][k0 - i];
                y = asr64_15(acc);
            } else {
                y = x[c][AU_FX_HIST + m];
            }
            o[c] = y;
            if (y > a->pico) a->pico = y;
            if (-y > a->pico) a->pico = -y;
        }
        if (o[0] || o[1]) a->no_cero++;
    }
}

void au_fx_bloque_prueba(AuEfectos* fx, int64_t t, int64_t t0, const int32_t* l, const int32_t* r) {
    int32_t a[AU_FX_TIC_32K + 1], b[AU_FX_TIC_32K + 1];

    memcpy(a + 1, l, AU_FX_TIC_32K * sizeof *a);
    memcpy(b + 1, r, AU_FX_TIC_32K * sizeof *b);
    colocar(fx, donde(fx, t, t0), a, b);
    guardar_ult(fx, l, r); /* RKO (24/11/26 13:32) — T8.26 (B) */
}

/* da por consumidas las muestras anteriores a «hasta» */
static void consumir(AuEfectos* fx, uint64_t hasta) {
    if (hasta <= fx->base) return;
    if (hasta >= fx->base + fx->n) {
        fx->base = hasta, fx->n = 0;
        return;
    }
    memmove(fx->buf, fx->buf + 2 * (hasta - fx->base), (size_t)(fx->base + fx->n - hasta) * 2 * sizeof *fx->buf);
    fx->n -= (uint32_t)(hasta - fx->base);
    fx->base = hasta;
}

void au_fx_mezclar(AuEfectos* fx, uint64_t idx, uint32_t n, int32_t g_fx, const int16_t* m1, int16_t* s1, const int16_t* m2, int16_t* s2) {
    au_fx_mezclar_g(fx, idx, n, g_fx, m1, s1, g_fx, g_fx, m2, s2);
}

/* RKO (20/11/26 07:05) — T8.17 (B): con la segunda ganancia en rampa (efectos.h). Con g2a = g2b = g1 da lo mismo que la de T8.16 */
void au_fx_mezclar_g(AuEfectos* fx, uint64_t idx, uint32_t n, int32_t g1, const int16_t* m1, int16_t* s1, int32_t g2a, int32_t g2b,
                     const int16_t* m2, int16_t* s2) {
    uint32_t i;

    for (i = 0; i < n; i++) {
        uint64_t j = idx + i;
        int64_t a = 0, b = 0, x, y;
        int32_t ea = 0, eb = 0;

        int32_t va = 0, vb = 0; /* RKO (23/11/26 21:37) — T8.24 (D): lo que la AI DMA lee de la RAM (el vídeo), a 1,0 en las dos salidas (sin el deslizador «efectos») */

        if (fx->buf != NULL && j >= fx->base && j < fx->base + fx->n) {
            ea = fx->buf[2 * (j - fx->base)], eb = fx->buf[2 * (j - fx->base) + 1];
            a = (int64_t)ea * g1 / 65536;
            b = (int64_t)eb * g1 / 65536;
        }
        if (fx->ai.buf != NULL && j >= fx->ai.base && j < fx->ai.base + fx->ai.n)
            va = fx->ai.buf[2 * (j - fx->ai.base)], vb = fx->ai.buf[2 * (j - fx->ai.base) + 1];
        x = m1[2 * i] + a + va, y = m1[2 * i + 1] + b + vb;
        if (x > 32767 || x < -32768 || y > 32767 || y < -32768) fx->recortes_salida++;
        s1[2 * i] = sat16(x), s1[2 * i + 1] = sat16(y);
        if (m2 != NULL) {
            int64_t g2 = g2a + (int64_t)(g2b - g2a) * (int64_t)(i + 1) / (int64_t)n;
            s2[2 * i] = sat16(m2[2 * i] + (int64_t)ea * g2 / 65536 + va), s2[2 * i + 1] = sat16(m2[2 * i + 1] + (int64_t)eb * g2 / 65536 + vb);
        }
    }
    consumir(fx, idx + n);
    consumir_ai(&fx->ai, idx + n); /* T8.24 (D) */
}
