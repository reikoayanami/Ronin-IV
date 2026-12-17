/* RKO (24/11/26 09:25) — T8.25 (B): LA GRABACIÓN DEL HILO DE AUDIO (formato MXG1), para medir el mezclador del host fuera del juego (el pase M de
 * scon4-banco, port/src/vita/banco_mezclador.c: en la Vita, sin la simulación). HERRAMIENTA del host: SCON4_AUDIO_GRABAR=fichero
 * (port/src/audio/salida.c) escribe, EN EL ORDEN EN QUE LOS CONSUME EL HILO DE AUDIO (el número de secuencia común), todo lo que entra en
 * el mezclador: las fotos de la música (AuFoto), los eventos del flujo de la DSP (fotos de la DSP, escrituras en la ARAM, perdidos) y los
 * bloques de la AI DMA que no son de MusyX (el vídeo). Reproducidos en orden por render.c y efectos.c con las mismas opciones salen LAS
 * MISMAS MUESTRAS que el WAV (SCON4_AUDIO_WAV) de esa ejecución. Solo escribe: ni la simulación ni lo que suena cambian. Datos del juego:
 * no se versionan (build/).
 *
 * Fichero: «MXG1», u32 versión (1), u32 0; después registros «u8 tipo, u32 bytes, carga» hasta el final. Todo en little-endian, campo a
 * campo (nada de structs del host: x86-64, i686 y ARM leen lo mismo):
 *   MXG_MUSICA 1: la AuFoto (render.h): n, frame (u32), t (s64), la GosDvdStream (activo, corriendo, parar_al_final, inicio, longitud,
 *                 sig_inicio, sig_longitud, muestras, posicion, fines: u32; t_fin, t_fin_prevista: s64; medios: u32), vol_l, vol_r,
 *                 dtk_misma, sin_hueco, dtk_estado, dtk_vol_l, dtk_vol_r (u8), sec (u64)
 *   MXG_ARAM 2:   dir, n (u32) y los n bytes escritos
 *   MXG_FOTO 3:   u32 bytes de la foto serializada (numero u64, tiempo s64, lista, tam_primera, n_trozos, bytes, recortada u32, los n_trozos
 *                 DspColaTrozo como 5 u32 y datos[0, bytes) tal cual —big-endian de consola—) y esa serialización XOR la de la foto
 *                 anterior (a cero lo que falte), en RLE de ceros: pares «varint ceros, varint literales» + los literales (de una foto a la
 *                 siguiente casi todo se repite: ≈ 10-20× menos)
 *   MXG_PERDIDO 4: u32 el tipo perdido (DSP_EV_*)
 *   MXG_AI 5:     t0 (s64), medios, n (u32) y 2·n s16 (L, R)
 * C99, solo cabecera (funciones static inline: la usan salida.c y el banco sin tocar el CMake). */
#ifndef PORT_AUDIO_GRABACION_H
#define PORT_AUDIO_GRABACION_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "audio/render.h"
#include "os/dsp_cola.h"

enum { MXG_MUSICA = 1, MXG_ARAM = 2, MXG_FOTO = 3, MXG_PERDIDO = 4, MXG_AI = 5 };
#define MXG_FOTO_MAX (8u + 8u + 5u * 4u + DSP_COLA_TROZOS * 20u + DSP_COLA_DATOS) /* serialización más larga de una foto */
#define MXG_MUSICA_BYTES (4u + 4u + 8u + 10u * 4u + 8u + 8u + 4u + 7u + 8u)

/* ---- bytes ---- */
static inline void mxg_p32(uint8_t* p, uint32_t v) { p[0] = (uint8_t)v, p[1] = (uint8_t)(v >> 8), p[2] = (uint8_t)(v >> 16), p[3] = (uint8_t)(v >> 24); }
static inline void mxg_p64(uint8_t* p, uint64_t v) { mxg_p32(p, (uint32_t)v), mxg_p32(p + 4, (uint32_t)(v >> 32)); }
static inline uint32_t mxg_g32(const uint8_t* p) { return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24; }
static inline uint64_t mxg_g64(const uint8_t* p) { return (uint64_t)mxg_g32(p) | (uint64_t)mxg_g32(p + 4) << 32; }

/* ---- la foto de la música ---- */
static inline uint32_t mxg_musica_ser(const AuFoto* f, uint8_t* p) {
    uint8_t* q = p;
    const GosDvdStream* s = &f->s;
    const uint32_t u[10] = {s->activo, s->corriendo, s->parar_al_final, s->inicio, s->longitud, s->sig_inicio, s->sig_longitud,
                            s->muestras, s->posicion, s->fines};
    unsigned i;

    mxg_p32(q, f->n), q += 4;
    mxg_p32(q, f->frame), q += 4;
    mxg_p64(q, (uint64_t)f->t), q += 8;
    for (i = 0; i < 10; i++) mxg_p32(q, u[i]), q += 4;
    mxg_p64(q, (uint64_t)s->t_fin), q += 8;
    mxg_p64(q, (uint64_t)s->t_fin_prevista), q += 8;
    mxg_p32(q, s->medios), q += 4;
    *q++ = f->vol_l, *q++ = f->vol_r, *q++ = f->dtk_misma, *q++ = f->sin_hueco, *q++ = f->dtk_estado, *q++ = f->dtk_vol_l, *q++ = f->dtk_vol_r;
    mxg_p64(q, f->sec), q += 8;
    return (uint32_t)(q - p);
}
static inline void mxg_musica_des(const uint8_t* q, AuFoto* f) {
    GosDvdStream* s = &f->s;
    uint32_t u[10];
    unsigned i;

    memset(f, 0, sizeof *f);
    f->n = mxg_g32(q), q += 4;
    f->frame = mxg_g32(q), q += 4;
    f->t = (int64_t)mxg_g64(q), q += 8;
    for (i = 0; i < 10; i++) u[i] = mxg_g32(q), q += 4;
    s->activo = u[0], s->corriendo = u[1], s->parar_al_final = u[2], s->inicio = u[3], s->longitud = u[4];
    s->sig_inicio = u[5], s->sig_longitud = u[6], s->muestras = u[7], s->posicion = u[8], s->fines = u[9];
    s->t_fin = (int64_t)mxg_g64(q), q += 8;
    s->t_fin_prevista = (int64_t)mxg_g64(q), q += 8;
    s->medios = mxg_g32(q), q += 4;
    f->vol_l = q[0], f->vol_r = q[1], f->dtk_misma = q[2], f->sin_hueco = q[3], f->dtk_estado = q[4], f->dtk_vol_l = q[5], f->dtk_vol_r = q[6];
    q += 7;
    f->sec = mxg_g64(q);
}

/* ---- la foto de la DSP ---- */
static inline uint32_t mxg_foto_ser(const DspFoto* f, uint8_t* p) {
    uint8_t* q = p;
    uint32_t i, nt = f->n_trozos > DSP_COLA_TROZOS ? DSP_COLA_TROZOS : f->n_trozos, nb = f->bytes > DSP_COLA_DATOS ? DSP_COLA_DATOS : f->bytes;

    mxg_p64(q, f->numero), q += 8;
    mxg_p64(q, (uint64_t)f->tiempo), q += 8;
    mxg_p32(q, f->lista), q += 4;
    mxg_p32(q, f->tam_primera), q += 4;
    mxg_p32(q, nt), q += 4;
    mxg_p32(q, nb), q += 4;
    mxg_p32(q, f->recortada), q += 4;
    for (i = 0; i < nt; i++) {
        const DspColaTrozo* t = &f->trozo[i];
        mxg_p32(q, t->tipo), mxg_p32(q + 4, t->indice), mxg_p32(q + 8, t->dir), mxg_p32(q + 12, t->bytes), mxg_p32(q + 16, t->off);
        q += 20;
    }
    memcpy(q, f->datos, nb), q += nb;
    return (uint32_t)(q - p);
}
/* 0 = bien; -1 = serialización rota */
static inline int mxg_foto_des(const uint8_t* q, uint32_t n, DspFoto* f) {
    uint32_t i, nt, nb;

    if (n < 36) return -1;
    f->numero = mxg_g64(q), f->tiempo = (int64_t)mxg_g64(q + 8);
    f->lista = mxg_g32(q + 16), f->tam_primera = mxg_g32(q + 20);
    nt = mxg_g32(q + 24), nb = mxg_g32(q + 28), f->recortada = mxg_g32(q + 32);
    if (nt > DSP_COLA_TROZOS || nb > DSP_COLA_DATOS || n != 36u + nt * 20u + nb) return -1;
    f->n_trozos = nt, f->bytes = nb;
    q += 36;
    for (i = 0; i < nt; i++, q += 20) {
        DspColaTrozo* t = &f->trozo[i];
        t->tipo = mxg_g32(q), t->indice = mxg_g32(q + 4), t->dir = mxg_g32(q + 8), t->bytes = mxg_g32(q + 12), t->off = mxg_g32(q + 16);
    }
    memcpy(f->datos, q, nb);
    return 0;
}

/* ---- XOR con la anterior + RLE de ceros ---- */
static inline uint8_t* mxg_varint(uint8_t* o, uint32_t v) {
    while (v >= 0x80) *o++ = (uint8_t)(v | 0x80), v >>= 7;
    *o++ = (uint8_t)v;
    return o;
}
static inline const uint8_t* mxg_varint_leer(const uint8_t* p, const uint8_t* fin, uint32_t* v) {
    uint32_t r = 0;
    unsigned s = 0;

    while (p < fin && s < 35) {
        uint8_t b = *p++;
        r |= (uint32_t)(b & 0x7F) << s;
        if (!(b & 0x80)) return *v = r, p;
        s += 7;
    }
    return NULL;
}
static inline uint8_t mxg_ant(const uint8_t* ant, uint32_t n_ant, uint32_t i) { return i < n_ant ? ant[i] : 0; }
/* cur[0, n) frente a ant[0, n_ant) → o (cabe en 8 + 2·n + 16); devuelve los bytes escritos (con el u32 de n delante) */
static inline uint32_t mxg_rle(const uint8_t* cur, uint32_t n, const uint8_t* ant, uint32_t n_ant, uint8_t* o0) {
    uint8_t* o = o0 + 4;
    uint32_t i = 0;

    mxg_p32(o0, n);
    while (i < n) {
        uint32_t z = i, l;
        while (z < n && (uint8_t)(cur[z] ^ mxg_ant(ant, n_ant, z)) == 0) z++;
        l = z;
        /* literales hasta 4 ceros seguidos (un par de varints cuesta 2) */
        while (l < n) {
            uint32_t k = l;
            while (k < n && k < l + 4 && (uint8_t)(cur[k] ^ mxg_ant(ant, n_ant, k)) == 0) k++;
            if (k == n || k == l + 4) break;
            l = k + 1;
        }
        o = mxg_varint(o, z - i);
        o = mxg_varint(o, l - z);
        for (; z < l; z++) *o++ = (uint8_t)(cur[z] ^ mxg_ant(ant, n_ant, z));
        i = l;
    }
    return (uint32_t)(o - o0);
}
/* lo contrario: p[0, np) con ant[0, n_ant) → cur (cabe MXG_FOTO_MAX); devuelve los bytes de la foto o -1 si está rota */
static inline int32_t mxg_unrle(const uint8_t* p, uint32_t np, const uint8_t* ant, uint32_t n_ant, uint8_t* cur) {
    const uint8_t* fin = p + np;
    uint32_t n, i = 0;

    if (np < 4) return -1;
    n = mxg_g32(p), p += 4;
    if (n > MXG_FOTO_MAX) return -1;
    while (i < n) {
        uint32_t z, l;
        p = mxg_varint_leer(p, fin, &z);
        if (p == NULL) return -1;
        p = mxg_varint_leer(p, fin, &l);
        if (p == NULL || z > n - i || l > n - i - z || l > (uint32_t)(fin - p)) return -1;
        for (; z > 0; z--, i++) cur[i] = mxg_ant(ant, n_ant, i);
        for (; l > 0; l--, i++) cur[i] = (uint8_t)(*p++ ^ mxg_ant(ant, n_ant, i));
    }
    return p == fin ? (int32_t)n : -1;
}

/* ---- el escritor (salida.c) ---- */
typedef struct MxgEscritor {
    FILE* fp;
    uint8_t *ant, *cur, *rle;
    uint32_t n_ant;
    uint64_t bytes, eventos[6], foto_cruda; /* cuentas: bytes escritos, registros por tipo, bytes de las fotos sin comprimir */
    int error;
} MxgEscritor;

static inline int mxg_abrir(MxgEscritor* g, const char* ruta) {
    uint8_t h[12] = {'M', 'X', 'G', '1'};
    memset(g, 0, sizeof *g);
    g->ant = (uint8_t*)calloc(1, MXG_FOTO_MAX);
    g->cur = (uint8_t*)malloc(MXG_FOTO_MAX);
    g->rle = (uint8_t*)malloc(2u * MXG_FOTO_MAX + 64u);
    g->fp = g->ant && g->cur && g->rle ? fopen(ruta, "wb") : NULL;
    if (g->fp == NULL) {
        free(g->ant), free(g->cur), free(g->rle);
        memset(g, 0, sizeof *g);
        return -1;
    }
    mxg_p32(h + 4, 1);
    g->bytes = fwrite(h, 1, 12, g->fp);
    return 0;
}
static inline void mxg_registro(MxgEscritor* g, unsigned tipo, const void* a, uint32_t na, const void* b, uint32_t nb) {
    uint8_t h[5];
    if (g->fp == NULL) return;
    h[0] = (uint8_t)tipo;
    mxg_p32(h + 1, na + nb);
    if (fwrite(h, 1, 5, g->fp) != 5 || (na && fwrite(a, 1, na, g->fp) != na) || (nb && fwrite(b, 1, nb, g->fp) != nb)) g->error = 1;
    g->bytes += 5u + na + nb;
    if (tipo < 6) g->eventos[tipo]++;
}
static inline void mxg_musica(MxgEscritor* g, const AuFoto* f) {
    uint8_t b[MXG_MUSICA_BYTES];
    mxg_registro(g, MXG_MUSICA, b, mxg_musica_ser(f, b), NULL, 0);
}
static inline void mxg_aram(MxgEscritor* g, uint32_t dir, const uint8_t* datos, uint32_t n) {
    uint8_t b[8];
    mxg_p32(b, dir), mxg_p32(b + 4, n);
    mxg_registro(g, MXG_ARAM, b, 8, datos, n);
}
static inline void mxg_foto(MxgEscritor* g, const DspFoto* f) {
    uint32_t n, nr;
    uint8_t* t;
    if (g->fp == NULL) return;
    n = mxg_foto_ser(f, g->cur);
    nr = mxg_rle(g->cur, n, g->ant, g->n_ant, g->rle);
    mxg_registro(g, MXG_FOTO, g->rle, nr, NULL, 0);
    g->foto_cruda += n;
    t = g->ant, g->ant = g->cur, g->cur = t, g->n_ant = n;
}
static inline void mxg_perdido(MxgEscritor* g, uint32_t tipo) {
    uint8_t b[4];
    mxg_p32(b, tipo);
    mxg_registro(g, MXG_PERDIDO, b, 4, NULL, 0);
}
static inline void mxg_ai(MxgEscritor* g, int64_t t0, uint32_t medios, const int16_t* lr, uint32_t n) {
    uint8_t* b;
    uint32_t i;
    if (g->fp == NULL) return;
    b = (uint8_t*)malloc(16u + 4u * (size_t)n);
    if (b == NULL) { g->error = 1; return; }
    mxg_p64(b, (uint64_t)t0), mxg_p32(b + 8, medios), mxg_p32(b + 12, n);
    for (i = 0; i < 2 * n; i++) b[16 + 2 * i] = (uint8_t)(uint16_t)lr[i], b[17 + 2 * i] = (uint8_t)((uint16_t)lr[i] >> 8);
    mxg_registro(g, MXG_AI, b, 16u + 4u * n, NULL, 0);
    free(b);
}
/* cierra; 0 = todo escrito */
static inline int mxg_cerrar(MxgEscritor* g) {
    int e = g->error;
    if (g->fp && fclose(g->fp) != 0) e = 1;
    free(g->ant), free(g->cur), free(g->rle);
    g->fp = NULL, g->ant = g->cur = g->rle = NULL;
    return e ? -1 : 0;
}

#endif
