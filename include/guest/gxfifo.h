/* RKO (23/10/26 19:25) — T7.7: el «WGPipe» del port, la FIFO de escritura de GX (ADR 006 punto 1; docs/f7/imagen.md §2.2 y §3.2).
 *
 * En la consola, los dibujos del juego y los inline del SDK escriben en GXWGFifo (0xCC008000) con stb/sth/stw/stfs/psq_st, y
 * la GPU recibe esos bytes BE. En el port, todo eso (los shims X_fifo_T de las TU del juego, GXPosition2f32/GXColor4u8 y, desde
 * T7.8-T7.9, las órdenes de os/gx.c) pasa por aquí. Es CONTRATO de T7.7: no cambiar la API sin avisar.
 *
 * Modos:
 *   GXFIFO_DESCARTAR  (por defecto) no guarda nada; solo cuenta los bytes. Es lo de siempre: resimulación del rollback,
 *                     herramientas sin imagen. El juego no lee nunca lo que escribe, así que nada del estado cambia.
 *   GXFIFO_BUFER      guarda los bytes del frame en curso (BE) para gxdec/gxtrad; gxfifo_nuevo_frame() lo vacía.
 *   GXFIFO_GANCHO     llama a gancho(v, n) por cada escritura (n = 1, 2 o 4 bytes, v en los n bytes bajos), en orden:
 *                     lo usa ppcdiff --fifo (pd_fifo_put tiene esta firma) y las pruebas.
 * Un f32 se escribe como sus 32 bits (un psq_st de dos floats son dos escrituras de 4). Solo para el port (GCC): las TU del
 * juego lo incluyen fuera de #if defined(__MWERKS__). C99, sin nada del host salvo memcpy: vale para Windows y la Vita.
 * RKO (23/10/26 20:51) — aclarado tras la revisión de T7.7: el puntero de gxfifo_frame() deja de valer en cuanto se escribe algo más en
 * modo búfer (el búfer puede moverse al crecer), no solo con gxfifo_nuevo_frame(). Un gancho NO debe escribir en la FIFO (en
 * modo gancho sería un bucle sin fin); sí puede cambiar de modo. Cambiar de modo a mitad de frame vacía el búfer: lo de ese
 * frame anterior al cambio se pierde (el registro SCON4_GXFIFO_LOG cuenta desde ahí). */
#ifndef SCON4_GUEST_GXFIFO_H
#define SCON4_GUEST_GXFIFO_H

#include <stdint.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

enum { GXFIFO_DESCARTAR = 0, GXFIFO_BUFER = 1, GXFIFO_GANCHO = 2 };

typedef void (*GxFifoGancho)(uint32_t v, uint32_t n);

typedef struct GxFifo {
    int modo;
    GxFifoGancho gancho;   /* GXFIFO_GANCHO */
    uint8_t* buf;          /* GXFIFO_BUFER: bytes del frame en curso */
    uint32_t len, cap;
    uint64_t total;        /* bytes escritos desde el arranque, en cualquier modo */
    uint32_t frames;       /* veces que se ha llamado a gxfifo_nuevo_frame() */
} GxFifo;

extern GxFifo gx_fifo;     /* port/src/os/gxfifo.c */

/* Cambia de modo (y de gancho); vacía el búfer. */
void gxfifo_modo(int modo, GxFifoGancho gancho);
/* Camino lento del modo búfer: hace sitio para n bytes más (crece; si no hay memoria, aborta con un mensaje). */
void gxfifo_crecer(uint32_t n);
/* Los bytes del frame en curso (modo búfer; len = 0 en los otros). */
const uint8_t* gxfifo_frame(uint32_t* len);
/* Fin de frame: vacía el búfer y suma uno a frames (los bytes ya entregados dejan de ser válidos). */
void gxfifo_nuevo_frame(void);

static inline void gxfifo_put(uint32_t v, uint32_t n) {
    gx_fifo.total += n;
    if (gx_fifo.modo == GXFIFO_DESCARTAR) return;
    if (gx_fifo.modo == GXFIFO_GANCHO) {
        if (gx_fifo.gancho) gx_fifo.gancho(v, n);
        return;
    }
    if (gx_fifo.cap - gx_fifo.len < n) gxfifo_crecer(n);
    {
        uint8_t* p = gx_fifo.buf + gx_fifo.len;
        if (n == 4) p[0] = (uint8_t)(v >> 24), p[1] = (uint8_t)(v >> 16), p[2] = (uint8_t)(v >> 8), p[3] = (uint8_t)v;
        else if (n == 2) p[0] = (uint8_t)(v >> 8), p[1] = (uint8_t)v;
        else p[0] = (uint8_t)v;
        gx_fifo.len += n;
    }
}
/* RKO (26/11/26 13:01) — T9.3 (B): PSEUDO-ÓRDENES DEL PORT (modo diferido de O1, SCON4_O1=diferido; ADR 008 fila O1; port/src/gfx/gxmtx.h).
 * Una orden que GX no tiene: el opcode 0xF8 (ni el hardware, ni Dolphin, ni gxdec antes de T9.3 lo aceptan: gxdec daba ERR_OPCODE), un
 * subtipo u8, la longitud de la carga u16 (BE) y la carga, que son bytes del HOST tal cual (memcpy de un registro sin punteros: solo
 * vive en este proceso; nunca va a la GPU ni a un .dff, que se graban desde gxdec ya expandidos). Hoy hay un subtipo, GXFIFO_PSEUDO_MTX
 * (la carga es una GxmtxOrden empaquetada: su cabecera y las matrices que lee el ejecutor). Solo en la FIFO del frame (gx_fifo en modo
 * búfer), nunca dentro de una DL (el port no graba DL).
 * Quien lee la FIFO con gxdec la ve EXPANDIDA (gxdec_expansor = gxfifo_expandir): lo que habría escrito el modo inmediato, como si
 * estuviera ahí. Quien lee los bytes CRUDOS (el hash de SCON4_GXFIFO_LOG, la 8.ª columna de SCON4_PAD_LOG) ve la pseudo-orden.
 * La escribe gxmtx_diferir (gxfifo.c): en búfer, la pseudo-orden; en descartar, solo cuenta sus bytes (nadie la expandirá: la cuenta
 * no se hace nunca); en gancho (ppcdiff), ejecuta en el acto (el gancho espera los bytes de GX de verdad). */
#define GXFIFO_PSEUDO_OP 0xF8u
#define GXFIFO_PSEUDO_CAB 4u /* opcode, subtipo, longitud u16 BE */
enum { GXFIFO_PSEUDO_MTX = 0x10 }; /* RKO (26/11/26 13:10) — T9.3 (B): | máscara de las matrices de la orden que van en la carga (bits 0-2; gxfifo.c) */
/* Expande una pseudo-orden (para gxdec): ejecuta la carga con gx_fifo desviado a un búfer aparte (gx_fifo queda como estaba, total
 * incluido) y devuelve lo escrito en out y len (válido hasta la siguiente expansión). 0 bien; -1 subtipo o longitud que no valen, sin
 * ejecutor enlazado o llamada desde dentro de otra expansión. No es reentrante ni vale para varios hilos (en la Vita, T9.13). */
int gxfifo_expandir(unsigned sub, const uint8_t* carga, uint32_t n, const uint8_t** out, uint32_t* len);
/* pseudo-órdenes escritas (o contadas, en descartar) y expandidas desde el arranque */
uint64_t gxfifo_pseudo_escritas(void);
uint64_t gxfifo_pseudo_expandidas(void);
/* una línea con los casos del ejecutor que ha cubierto la expansión (tipos y bits de las órdenes, pesos < 1 y >= 1, NI); como snprintf */
int gxfifo_pseudo_cobertura(char* txt, size_t n);

static inline void gxfifo_u8(uint8_t v) { gxfifo_put(v, 1); }
static inline void gxfifo_s8(int8_t v) { gxfifo_put((uint8_t)v, 1); }
static inline void gxfifo_u16(uint16_t v) { gxfifo_put(v, 2); }
static inline void gxfifo_s16(int16_t v) { gxfifo_put((uint16_t)v, 2); }
static inline void gxfifo_u32(uint32_t v) { gxfifo_put(v, 4); }
static inline void gxfifo_s32(int32_t v) { gxfifo_put((uint32_t)v, 4); }
static inline void gxfifo_f32(float v) {
    uint32_t b;
    memcpy(&b, &v, 4);
    gxfifo_put(b, 4);
}

#ifdef __cplusplus
}
#endif
#endif
