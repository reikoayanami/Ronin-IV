/* RKO (15/11/26 08:22) — T8.3 (A): el render de la música en tiempo virtual (contrato en port/include/audio/render.h). Sin hilos, sin
 * reloj de pared y sin estado global: todo sale de las fotos y del disco. */
#include "audio/render.h"

#include <string.h>

#define BLQ_NINGUNO 0xFFFFFFFFu
#define MAX_SEG 12

static uint32_t muestras_pista(uint32_t longitud) { return longitud / ADP_BLOQUE * ADP_MUESTRAS; }

/* ------------------------------------------------------------------------------------------------------------------- voces ---- */
static void voz_reiniciar(AuVoz* v, uint32_t inicio, uint32_t longitud) {
    v->inicio = inicio;
    v->longitud = longitud;
    v->pos = 0;
    v->blq = BLQ_NINGUNO;
    adp_reiniciar(&v->adp);
}

/* la muestra siguiente de la voz (0 fuera de la pista o si el disco no se lee) */
static void voz_dar(AuRender* r, AuVoz* v, int32_t* l, int32_t* d) {
    uint32_t b = v->pos / ADP_MUESTRAS, i = v->pos % ADP_MUESTRAS;
    uint8_t blq[ADP_BLOQUE];

    if (v->longitud == 0 || v->pos >= muestras_pista(v->longitud)) {
        *l = *d = 0;
        return;
    }
    if (b != v->blq) {   /* siempre el siguiente (la historia va de seguido): voz_ir decodifica los intermedios */
        if (r->leer(r->leer_ctx, v->inicio + b * ADP_BLOQUE, ADP_BLOQUE, blq) != 0) {
            memset(blq, 0, sizeof blq);
            r->errores++;
        }
        adp_bloque(&v->adp, blq, v->pcm);
        v->blq = b;
    }
    *l = v->pcm[2 * i];
    *d = v->pcm[2 * i + 1];
    v->pos++;
}

/* deja la voz en la muestra pos de la pista (inicio, longitud): de seguido si ya va por ahí; si no, desde el principio de la pista
 * (la historia del ADP necesita todos los bloques anteriores) */
static void voz_ir(AuRender* r, AuVoz* v, uint32_t inicio, uint32_t longitud, uint32_t pos) {
    int32_t l, d;

    if (v->inicio != inicio || v->longitud != longitud || pos < v->pos) {
        voz_reiniciar(v, inicio, longitud);
        if (pos != 0) r->saltos++;
    }
    while (v->pos < pos && v->pos < muestras_pista(longitud)) voz_dar(r, v, &l, &d);
    v->pos = pos; /* más allá del final: silencio */
}

/* ------------------------------------------------------------------------------------------------------------------ salida ---- */
static void vaciar(AuRender* r) {
    if (r->nbuf) r->emitir(r->emitir_ctx, r->buf, r->nbuf);
    r->nbuf = 0;
}

static int16_t sat16(int64_t v) { return (int16_t)(v < -32768 ? -32768 : v > 32767 ? 32767 : v); }

/* una muestra de salida: volumen del AI en rampa sobre el intervalo y la voz que sale (fundido) */
static void sacar(AuRender* r, int32_t l, int32_t d) {
    uint64_t n = r->i_n ? r->i_n : 1, i = r->i_pos < n ? r->i_pos : n;
    int64_t gl = ((int64_t)r->v0[0] * (int64_t)(n - i) + (int64_t)r->v1[0] * (int64_t)i) * 256 / (int64_t)n;
    int64_t gd = ((int64_t)r->v0[1] * (int64_t)(n - i) + (int64_t)r->v1[1] * (int64_t)i) * 256 / (int64_t)n;
    int64_t sl = l, sd = d;

    if (r->s_rest) {   /* la voz del bucle que sale, en fundido lineal */
        int32_t a, b;

        voz_dar(r, &r->svoz, &a, &b);
        if (r->svoz.pos >= muestras_pista(r->svoz.longitud)) voz_reiniciar(&r->svoz, r->svoz.inicio, r->svoz.longitud);
        sl += (int64_t)a * r->s_rest / AU_FUNDIDO;
        sd += (int64_t)b * r->s_rest / AU_FUNDIDO;
        r->s_rest--;
    }
    sl = sat16(sl);
    sd = sat16(sd);
    r->buf[2 * r->nbuf] = sat16(sl * gl / (255 * 256));
    r->buf[2 * r->nbuf + 1] = sat16(sd * gd / (255 * 256));
    r->i_pos++;
    r->emitidas++;
    if (++r->nbuf == 1024) vaciar(r);
}

/* una muestra del stream a su frecuencia (medios ticks por muestra): a 48 kHz tal cual; a 32 kHz, interpolación lineal 2 → 3 */
static void entrada(AuRender* r, uint32_t medios, int32_t l, int32_t d) {
    if (medios == AI_MEDIOS_TICKS_48K) {
        r->x1[0] = l, r->x1[1] = d, r->fase = 0;
        sacar(r, l, d);
        return;
    }
    r->x0[0] = r->x1[0], r->x0[1] = r->x1[1];
    r->x1[0] = l, r->x1[1] = d;
    while (r->fase < medios) {
        sacar(r, r->x0[0] + (int32_t)((int64_t)(r->x1[0] - r->x0[0]) * r->fase / medios),
              r->x0[1] + (int32_t)((int64_t)(r->x1[1] - r->x0[1]) * r->fase / medios));
        r->fase += AI_MEDIOS_TICKS_48K;
    }
    r->fase -= medios;
}

/* muestras de salida que darán n muestras de entrada (sin tocar el estado) */
static uint64_t cuenta_salida(const AuRender* r, uint32_t medios, uint64_t n) {
    uint64_t c = 0, f = r->fase, q;

    if (medios == AI_MEDIOS_TICKS_48K) return n;
    /* cada muestra de entrada da las salidas con fase < medios; la fase avanza 1686 por salida y baja medios por entrada */
    q = n;
    while (q > 0) {
        while (f < medios) c++, f += AI_MEDIOS_TICKS_48K;
        f -= medios;
        q--;
    }
    return c;
}

uint64_t au_render_reloj(const AuRender* r, int64_t t) {
    if (!r->hay_prev || t <= r->t0) return 0;
    return (uint64_t)(t - r->t0) * 2u / AI_MEDIOS_TICKS_48K;
}

/* ------------------------------------------------------------------------------------------------------------------ render ---- */
enum { SEG_PISTA, SEG_PARADA, SEG_PAUSA, SEG_BUCLE };
typedef struct Seg {
    int tipo;
    uint32_t inicio, longitud, desde;
    uint64_t n; /* PISTA y BUCLE: muestras de entrada; PARADA y PAUSA: de salida */
} Seg;

typedef struct Segs {
    Seg s[MAX_SEG];
    int n;
} Segs;

static void seg(Segs* g, int tipo, uint32_t inicio, uint32_t longitud, uint32_t desde, uint64_t n) {
    Seg* s;

    if (g->n == MAX_SEG) return;
    s = &g->s[g->n++];
    s->tipo = tipo, s->inicio = inicio, s->longitud = longitud, s->desde = desde, s->n = n;
}

static int misma_pista(const GosDvdStream* a, const GosDvdStream* b) { return a->inicio == b->inicio && a->longitud == b->longitud; }

/* lo que ha hecho la unidad entre P y C (ver render.h) */
static void segmentos(const AuFoto* P, const AuFoto* C, Segs* g) {
    const GosDvdStream *p = &P->s, *c = &C->s;
    uint32_t k = c->fines - p->fines;

    g->n = 0;
    if (k == 0) {
        if (p->activo && c->activo && misma_pista(p, c) && c->muestras >= p->muestras) {
            if (!p->corriendo && !c->corriendo) {
                seg(g, SEG_PAUSA, 0, 0, 0, 0);
            } else {
                if (!p->corriendo) seg(g, SEG_PAUSA, 0, 0, 0, 0);    /* reanudada en el intervalo */
                seg(g, SEG_PISTA, p->inicio, p->longitud, p->muestras, c->muestras - p->muestras);
                if (!c->corriendo) seg(g, SEG_PAUSA, 0, 0, 0, 0);    /* pausada en el intervalo */
            }
        } else if (c->activo) {   /* empezó (o cambió sin acabar: cancelada y preparada otra) */
            seg(g, SEG_PARADA, 0, 0, 0, 0);
            if (c->muestras) seg(g, SEG_PISTA, c->inicio, c->longitud, 0, c->muestras);
            if (!c->corriendo) seg(g, SEG_PAUSA, 0, 0, 0, 0);
        } else if (p->activo) {   /* cancelada: la posición se queda donde estaba */
            if (misma_pista(p, c) && c->muestras > p->muestras)
                seg(g, SEG_PISTA, p->inicio, p->longitud, p->muestras, c->muestras - p->muestras);
            seg(g, SEG_PARADA, 0, 0, 0, 0);
        } else {
            seg(g, SEG_PARADA, 0, 0, 0, 0);
        }
        return;
    }
    /* k finales: el resto de la de P, las vueltas enteras de la siguiente y el principio de la de C (o silencio si se paró) */
    if (p->activo && muestras_pista(p->longitud) > p->muestras)
        seg(g, SEG_PISTA, p->inicio, p->longitud, p->muestras, muestras_pista(p->longitud) - p->muestras);
    if (!p->activo) seg(g, SEG_PARADA, 0, 0, 0, 0);   /* empezó en el intervalo (y ya ha acabado k veces): silencio antes */
    {   /* las vueltas enteras de la siguiente en un solo tramo (la voz da la vuelta sola): k − 1, o k si empezó en el intervalo;
         * como mucho 10 s */
        uint32_t si = p->activo ? p->sig_inicio : c->inicio, sl = p->activo ? p->sig_longitud : c->longitud;
        uint64_t n = (uint64_t)(p->activo ? k - 1 : k) * muestras_pista(sl);

        if (n > 10ull * AU_HZ) n = 10ull * AU_HZ;
        if (n) seg(g, SEG_PISTA, si, sl, 0, n);
    }
    if (c->activo) {
        if (c->muestras) seg(g, SEG_PISTA, c->inicio, c->longitud, 0, c->muestras);
        if (!c->corriendo) seg(g, SEG_PAUSA, 0, 0, 0, 0);
    } else {
        seg(g, SEG_PARADA, 0, 0, 0, 0);
    }
}

void au_render_iniciar(AuRender* r, AuLeer leer, void* leer_ctx, AuEmitir emitir, void* emitir_ctx) {
    memset(r, 0, sizeof *r);
    r->leer = leer, r->leer_ctx = leer_ctx, r->emitir = emitir, r->emitir_ctx = emitir_ctx;
    voz_reiniciar(&r->voz, 0, 0);
    voz_reiniciar(&r->bvoz, 0, 0);
    voz_reiniciar(&r->svoz, 0, 0);
}

static void bucle_salir(AuRender* r) {
    r->svoz = r->bvoz;   /* sigue sonando AU_FUNDIDO muestras, bajando */
    r->s_rest = AU_FUNDIDO;
    r->bucle = 0;
    r->salidas_bucle++;
}

void au_render_foto(AuRender* r, const AuFoto* C) {
    const AuFoto* P = &r->prev;
    Segs g;
    uint64_t cn = 0, objetivo, sil;
    uint32_t medios = C->s.medios ? C->s.medios : AI_MEDIOS_TICKS_48K;
    int i, hueco = -1;

    r->fotos++;
    if (!r->hay_prev) {
        r->hay_prev = 1;
        r->t0 = C->t;
        r->prev = *C;
        return;
    }
    if (C->t - P->t > r->dt_max) r->dt_max = C->t - P->t;
    if (C->t - P->t > 2025000) r->dt_largos++; /* 50 ms */
    segmentos(P, C, &g);
    for (i = 0; i < g.n; i++) {
        if (g.s[i].tipo == SEG_PISTA) cn += cuenta_salida(r, medios, g.s[i].n);
        else if (hueco < 0) hueco = i;
    }
    objetivo = au_render_reloj(r, C->t);
    sil = (hueco >= 0 && objetivo > r->emitidas + cn) ? objetivo - r->emitidas - cn : 0;
    for (i = 0; i < g.n; i++)
        if (g.s[i].tipo != SEG_PISTA) g.s[i].n = (i == hueco) ? sil : 0;

    /* «sin hueco»: ¿entra en el bucle? (acabó con «parar al final» la pista que el DTK va a repetir) */
    if (!r->bucle && C->sin_hueco && C->s.fines != P->s.fines && !C->s.activo && P->s.activo && P->s.parar_al_final &&
        P->dtk_misma && muestras_pista(P->s.longitud)) {
        r->bucle = 1;
        r->bucles++;
        r->b_hueco = 0;
        voz_reiniciar(&r->bvoz, P->s.inicio, P->s.longitud);
        /* lo de después del final (el silencio) pasa a ser el bucle; el resto de la pista suena tal cual */
        for (i = 0; i < g.n; i++)
            if (g.s[i].tipo == SEG_PARADA) g.s[i].tipo = SEG_BUCLE, g.s[i].n = g.s[i].n * AI_MEDIOS_TICKS_48K / medios;
    } else if (r->bucle) {
        int salir = !C->sin_hueco || (!C->s.activo && !C->dtk_misma) || r->b_hueco > 4ull * AU_HZ;

        for (i = 0; i < g.n && !salir; i++)
            if (g.s[i].tipo == SEG_PISTA && (g.s[i].inicio != r->bvoz.inicio || g.s[i].longitud != r->bvoz.longitud)) salir = 1;
        if (salir) {
            bucle_salir(r);
        } else {
            for (i = 0; i < g.n; i++) {
                if (g.s[i].tipo == SEG_PISTA) g.s[i].tipo = SEG_BUCLE;
                else if (g.s[i].tipo == SEG_PARADA || (g.s[i].tipo == SEG_PAUSA && C->dtk_estado != 2)) {
                    /* el hueco, y la pausa de la AI del re-arranque (no la del DTK, estado 2), son bucle */
                    g.s[i].tipo = SEG_BUCLE;
                    r->b_hueco += g.s[i].n;
                    g.s[i].n = g.s[i].n * AI_MEDIOS_TICKS_48K / medios;
                }
            }
            if (C->s.activo) r->b_hueco = 0;
        }
    }

    /* emitir: el volumen va en rampa de P a C sobre el intervalo */
    r->i_pos = 0;
    r->i_n = objetivo > au_render_reloj(r, P->t) ? objetivo - au_render_reloj(r, P->t) : 1;
    r->v0[0] = P->vol_l, r->v0[1] = P->vol_r, r->v1[0] = C->vol_l, r->v1[1] = C->vol_r;
    /* RKO (15/11/26 09:25) — T8.3 (R): sin rampa cuando el stream arranca o se para en el intervalo. El DTK pone el volumen y arranca la AI a la
     * vez (__DTKStartAi: AISetStreamVolLeft/Right y luego AISetStreamPlayState(1); __DTKStopAi, al revés: volumen 0 y pausa): en la
     * consola la primera muestra ya suena con el volumen nuevo y la última con el viejo. Mientras el stream no avanza el volumen no
     * se oye, así que vale el del lado en que sí suena. La rampa queda para los cambios con el stream sonando (fundidos del juego). */
    if (!P->s.corriendo && C->s.corriendo) r->v0[0] = r->v1[0], r->v0[1] = r->v1[1];
    else if (P->s.corriendo && !C->s.corriendo) r->v1[0] = r->v0[0], r->v1[1] = r->v0[1];
    if (r->bucle) {   /* dentro del bucle, el volumen que quiere el DTK (no el 0 de __DTKStopAi al re-preparar) */
        r->v0[0] = P->dtk_estado ? P->dtk_vol_l : P->vol_l, r->v0[1] = P->dtk_estado ? P->dtk_vol_r : P->vol_r;
        r->v1[0] = C->dtk_estado ? C->dtk_vol_l : C->vol_l, r->v1[1] = C->dtk_estado ? C->dtk_vol_r : C->vol_r;
    }
    for (i = 0; i < g.n; i++) {
        Seg* s = &g.s[i];
        uint64_t j;
        int32_t l, d;

        switch (s->tipo) {
        case SEG_PISTA:
            voz_ir(r, &r->voz, s->inicio, s->longitud, s->desde);
            for (j = 0; j < s->n; j++) {
                if (r->voz.pos >= muestras_pista(r->voz.longitud)) voz_reiniciar(&r->voz, r->voz.inicio, r->voz.longitud); /* vueltas */
                voz_dar(r, &r->voz, &l, &d);
                entrada(r, medios, l, d);
            }
            break;
        case SEG_BUCLE:
            for (j = 0; j < s->n; j++) {
                if (r->bvoz.pos >= muestras_pista(r->bvoz.longitud)) voz_reiniciar(&r->bvoz, r->bvoz.inicio, r->bvoz.longitud);
                voz_dar(r, &r->bvoz, &l, &d);
                entrada(r, medios, l, d);
            }
            break;
        default:
            for (j = 0; j < s->n; j++) sacar(r, 0, 0);
            r->x1[0] = r->x1[1] = 0;
            break;
        }
    }
    vaciar(r);
    r->prev = *C;
}
