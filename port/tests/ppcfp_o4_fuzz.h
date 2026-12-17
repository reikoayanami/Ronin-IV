/* RKO (27/11/26 07:29) — T9.5 (A): el fuzz de O4 (el camino rápido de la fma de doble, ppcfp_fma_rapida, frente a ppcfp_fma_lenta), reutilizable
 * por el banco de la Vita (sin main, sin hilos, sin reloj y sin %zu). */
/* ppcfp_o4_fuzz(): «casos» tríos (x, y, z) de las familias de la máscara; para cada uno, ppcfp_fma_lenta con NI = 0 y NI = 1 y, si el
 * prefiltro lo acepta, ppcfp_fma_rapida (que no depende del NI) bit a bit contra las dos; además ppcfp_fma_soft (el despachador, con O4
 * encendido) contra la lenta con el NI de turno. Con fz = 1 el camino rápido corre con el «flush to zero» del host puesto (x86: MXCSR
 * FTZ + DAZ; ARM: FPSCR.FZ): si algún intermedio fuera subnormal, saldría distinto. «decide» cuenta los aceptados en los que la versión
 * SIN redondeo a impar (RN(th + RN(tl + ul))) da otro resultado: los casi-empates que de verdad prueban el redondeo a impar. */
#ifndef PPCFP_O4_FUZZ_H
#define PPCFP_O4_FUZZ_H

#include <stdint.h>

#define O4F_FAMILIAS 10
enum { O4F_TODAS = (1u << O4F_FAMILIAS) - 1 };

typedef struct {
    uint64_t casos[O4F_FAMILIAS];      /* comparados */
    uint64_t aceptados[O4F_FAMILIAS];  /* el camino rápido dio resultado (los demás caen a la lenta) */
    uint64_t decide[O4F_FAMILIAS];     /* aceptados en los que sin redondeo a impar saldría otro resultado */
    uint64_t distintos[O4F_FAMILIAS];  /* rápido ≠ lenta o soft ≠ lenta: debe ser 0 */
} O4Cuenta;

const char* ppcfp_o4_fuzz_nombre(int familia);
/* devuelve el total de distintos; deja el modo de O4 encendido (ppcfp_o4_fijar(1)) y el FZ del host como estaba */
uint64_t ppcfp_o4_fuzz(uint64_t casos, uint64_t semilla, unsigned mascara, int fz, O4Cuenta* c, void (*msg)(const char* texto));
/* microbanco: n fma con entradas como las del juego (polinomios de sen/cos y raíces de MSL) por ppcfp_fma_soft con O4 = rapido; el
 * llamador lo cronometra; devuelve una suma de los bits (para que no se elimine). Deja el modo como estaba. */
uint64_t ppcfp_o4_micro(uint32_t n, int rapido);

#endif
