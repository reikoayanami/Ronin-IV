/* RKO (11/12/26 11:17) — T9.19 (A): el EXPANSOR de O1 en otro hilo (la app de la Vita: el 4.º núcleo). La simulación emite las órdenes de matriz
 * solo-GX (gxmtx.h) en «diferido», pero en lugar de escribir la pseudo-orden en la FIFO (gxfifo.c) las deja en una COLA con la posición de la
 * FIFO del frame donde irían sus bytes (off); otro hilo las ejecuta en orden con el ejecutor EXACTO de gxmtx.c (gxmtx_exp.c lo compila otra vez
 * con otros nombres: sus dos registros, el ACUMULADOR y el NODO, son suyos) y escribe los bytes de GX en SU búfer (GxmtxExpSal), sin tocar
 * gx_fifo; al cerrar el frame, gxmtx_exp_juntar intercala la FIFO cruda y las expansiones: el resultado es BYTE A BYTE la FIFO de inmediato
 * (port/tests/test_gxmtx_exp.c).
 * Contrato del hilo que ejecuta: gos_fp_ni no cambia mientras haya órdenes sin ejecutar (en el juego, PPC_SET_NI(1) solo en OSInit) y su FPSCR es
 * el del hilo del juego (el «flush to zero» del NI); si una orden trae otro NI, se ejecuta con el actual y se cuenta en ni_distinto.
 * Nada de hilos aquí (C99): la cola, las atómicas y el hilo son de quien lo use (port/src/vita/app_juego.c). */
#ifndef SCON4_GFX_GXMTX_EXP_H
#define SCON4_GFX_GXMTX_EXP_H

#include <stdint.h>

#include "gxmtx.h"

#ifdef __cplusplus
extern "C" {
#endif

/* una orden en la cola: dónde van sus bytes en la FIFO cruda del frame (off), dónde acaban en la salida del expansor (fin, lo pone
 * gxmtx_exp_ejecutar) y si es la primera del frame (la salida empieza de cero) */
typedef struct GxmtxExpEnt {
    uint32_t off;
    uint32_t fin;
    uint32_t primera;
    uint32_t pad;
    GxmtxOrden o;
} GxmtxExpEnt;

/* la salida del expansor (bytes de GX de las órdenes del frame, seguidos) */
typedef struct GxmtxExpSal {
    uint8_t* p;
    uint32_t len, cap;
    uint32_t ni_distinto; /* órdenes con o.ni distinto de gos_fp_ni al ejecutarlas */
    uint32_t sin_memoria; /* órdenes que no cupieron (realloc fallido): sus bytes faltan */
    uint64_t ordenes;
} GxmtxExpSal;

/* ejecuta e->o (con e->primera, la salida vuelve a 0) y añade sus bytes a s; e->fin = s->len después. 0 bien, -1 sin memoria */
int gxmtx_exp_ejecutar(GxmtxExpSal* s, GxmtxExpEnt* e);
/* la FIFO del frame: raw[0..n) con las expansiones de las órdenes ent[(i0 + j) & mask], j = 0..k-1 (ya ejecutadas, del mismo frame, la
 * primera con primera = 1, off crecientes y <= n), cada una en su off; dst necesita n + s->len bytes. Devuelve los bytes escritos. */
uint32_t gxmtx_exp_juntar(uint8_t* dst, const uint8_t* raw, uint32_t n, const GxmtxExpSal* s, const GxmtxExpEnt* ent, uint32_t mask, uint32_t i0,
                          uint32_t k);
void gxmtx_exp_cerrar(GxmtxExpSal* s);

#ifdef __cplusplus
}
#endif

#endif
