/* RKO (26/11/26 16:37) — T9.4 (A): O2 (ADR 008), lotes exactos de las matrices de estado: interfaz. */
/* Un «lote» calcula una función de matrices entera (PSMTXConcat, PSMTXInverse…) con la coma flotante nativa del host
 * (dobles y simples de C: SSE en x86, VFP en ARM; nada de NEON ni de fma del host), las MISMAS operaciones en el MISMO
 * orden que la vía lenta de port/src/os/mtx.c / ppcfp.h, y comprobaciones ENTERAS baratas en vez de las de cada macro:
 *   - entradas: ni subnormales, ni inf, ni NaN (barrido de las palabras);
 *   - cada resultado que pasa a simple: el doble r antes del redondeo no es «diminuto» (0 < |r| < 2^-126: lo único en
 *     que la vía lenta depende del NI, ppcfp_single); en FMADDS/FMSUBS, si es un empate a simple tras la fma en doble
 *     (palabra baja & 0x1FFFFFFF == 0x10000000), la misma corrección con 2Sum que ppcfp_madd_fff (no cae);
 *   - salidas: ningún NaN (el NaN de Gekko lo elige ppcfp.h; el host no).
 * Si algo salta, el lote NO escribe nada y devuelve 0: el llamador sigue por la vía lenta, que es la referencia.
 * Por qué no las banderas del host: SSE decide «diminuto» después de redondear (Intel SDM vol. 1 §4.9.1.5) y ppcfp.h
 * antes; un doble en [(1-2^-25)·2^-126, 2^-126) da FLT_MIN en el host sin UE. Las pruebas enteras no dependen del
 * FTZ/DAZ/FZ/DN del host ni del NI del momento, así que el mismo código vale en x86-64, i686 y ARM y se prueba en el PC
 * (port/tests/test_ppcfp_lote.c, fuzz contra la vía lenta).
 * Interruptor: SCON4_O2=lento (la vía de siempre) | rapido (por defecto), leído una vez. */
#ifndef GUEST_PPCFP_LOTE_H
#define GUEST_PPCFP_LOTE_H

#include "guest/gtypes.h"

/* -1 = sin leer SCON4_O2; 0 = lento; 1 = rápido */
extern int ppcfp_lote_modo;
int ppcfp_lote_iniciar(void);
static inline int ppcfp_lote_on(void) {
    int m = ppcfp_lote_modo;
    return m >= 0 ? m : ppcfp_lote_iniciar();
}
/* pruebas y banco: fija el modo sin mirar SCON4_O2 */
void ppcfp_lote_fijar(int on);

/* contadores de diagnóstico por función: [0] = lotes intentados, [1] = caídas a la vía lenta */
enum { PPCFP_LOTE_CONCAT, PPCFP_LOTE_INVERSE, PPCFP_LOTE_INVXPOSE, PPCFP_LOTE_MULTVEC, PPCFP_LOTE_MULTVECSR,
       PPCFP_LOTE_PROJECT, PPCFP_LOTE_N };
extern u32 ppcfp_lote_cuenta[PPCFP_LOTE_N][2];
extern const char* const ppcfp_lote_nombre[PPCFP_LOTE_N];
void ppcfp_lote_cuentas_cero(void);

/* Los lotes (mismos argumentos que las funciones del SDK; matrices y vectores en RAM de consola, big-endian).
 * Devuelven 1 si dejaron escrito el resultado exacto y 0 si hay que ir por la vía lenta (sin haber escrito nada). */
int ppcfp_lote_concat(const f32* a, const f32* b, f32* ab);
int ppcfp_lote_inverse(const f32* src, f32* inv, u32* ret);
int ppcfp_lote_invxpose(const f32* src, f32* dst, u32* ret);
int ppcfp_lote_multvec(const f32* m, const void* src, void* dst);
int ppcfp_lote_multvecsr(const f32* m, const void* src, void* dst);
int ppcfp_lote_project(f32 x, f32 y, f32 z, const void* mtx, const f32* pm, const f32* vp, f32* sx, f32* sy, f32* sz);

#endif /* GUEST_PPCFP_LOTE_H */
