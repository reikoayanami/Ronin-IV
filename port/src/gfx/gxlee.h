/* RKO (04/12/26 14:38) — T9.13b-1 (B): gxlee, lo que LEE de la RAM de consola el lado de GX de un frame (gxpaq + gxtex: lo que tiene que quedarse quieto
 * entre gxcola_meter(N) y la barrera, M1 de build/t913b/AVISOS.md), y GxComprobar, el MODO COMPROBAR de la decisión «c1» del usuario
 * (04/12/26): FOTO de esos bytes en meter (C(N)) y COMPARACIÓN en la barrera (al salir del dibujo N+1): si alguno cambió, la cola NO daría
 * la salida de serie → avisar/fallar. Para el PC y el lockstep (cuesta decodificar la FIFO otra vez y copiar 1-2,6 MiB por frame): en la
 * Vita, no. C99, sin hilos; recorre la FIFO con un gxdec propio (con hash: da igual, solo cuenta la salida).
 *
 * El conjunto (como build/t913b/b/m1/m1_traza.c, que lo midió en 54 549 frames, y port/src/gfx/dff_escritor.c, que graba lo mismo):
 *   GXLEE_DL    los bytes de cada CALL_DL
 *   GXLEE_VTX   por dibujo y atributo indexado: del índice mínimo al máximo (base + paso·mín … + tamaño del componente; NBT3: los tres)
 *   GXLEE_XF    los LOAD_INDX de XF (A/B/C/D)
 *   GXLEE_TEX   las texturas que usa cada dibujo con vértices (TEV y etapas indirectas), con sus mips (hasta max_lod y el nivel 1×1)
 *   GXLEE_TLUT  el origen de las cargas de TLUT (BP 0x65) y de las precargas (BP 0x63)
 * Direcciones físicas (lo que no cae en mem->size se cuenta en «fuera» y no se mira). */
#ifndef SCON4_GFX_GXLEE_H
#define SCON4_GFX_GXLEE_H

#include <stdint.h>

#include "gxdec.h"

#ifdef __cplusplus
extern "C" {
#endif

enum { GXLEE_DL = 1, GXLEE_VTX = 2, GXLEE_XF = 4, GXLEE_TEX = 8, GXLEE_TLUT = 16 };

/* un rango leído (físico; tam > 0) */
typedef void (*GxLeeCb)(void* ud, uint32_t fis, uint32_t tam, unsigned tipo);

/* recorre la FIFO del frame desde el registro *r (el de antes del frame) y lo deja en el de después; rc de gxdec_run */
int gxlee_frame(GxRegFile* r, const uint8_t* fifo, uint32_t len, const GxMemView* mem, GxLeeCb cb, void* ud);

typedef struct GxComprobarRes {
    uint32_t bytes;  /* bytes de la foto que cambiaron */
    uint32_t rangos; /* rangos (juntados) con algún cambio */
    uint32_t primero; /* dirección física del primer byte cambiado */
    unsigned tipos;  /* GXLEE_* de los rangos con cambios (al juntar rangos solapados, el OR) */
} GxComprobarRes;

typedef struct GxComprobar {
    GxRegFile r;       /* el registro de GX que sigue (el del productor; empieza como lo ponga quien llama) */
    const GxMemView* mem;
    /* la foto del último frame: rangos juntados y ordenados y sus bytes */
    uint32_t *ini, *tam;
    uint8_t* tipo;
    uint32_t n, cap;
    uint8_t* bytes;
    uint32_t n_bytes, cap_bytes;
    void* crudo;       /* los rangos tal cual (interno) */
    uint32_t n_crudo, cap_crudo;
    uint32_t fuera;    /* rangos fuera de la RAM en el último frame */
    int rc;            /* de gxdec en el último frame */
} GxComprobar;

void gxcomprobar_iniciar(GxComprobar* c, const GxMemView* mem, const GxRegFile* r_ini);
/* en meter(N): el conjunto del frame y la copia de sus bytes (avanza c->r); 0 o -1 sin memoria */
int gxcomprobar_foto(GxComprobar* c, const uint8_t* fifo, uint32_t len);
/* en la barrera: bytes de la foto que ya no son iguales (0 = la cola da lo de serie) */
uint32_t gxcomprobar_ver(const GxComprobar* c, GxComprobarRes* res);
void gxcomprobar_cerrar(GxComprobar* c);

#ifdef __cplusplus
}
#endif
#endif
