/* RKO (26/11/26 16:41) — T9.4 (A): el fuzz de O2 (lotes exactos de ppcfp_lote.c frente a la vía lenta), reutilizable por el banco. */
/* ppcfp_lote_fuzz(): para cada función elegida, «casos» entradas aleatorias de todas las clases (matrices de verdad,
 * normales de todo el rango, enteros pequeños y cancelaciones exactas, valores que fabrican empates de FMADDS, la
 * franja de «diminuto» [(1-2^-25)·2^-126, 2^-126), cerca del desbordamiento, ±0, subnormales, ±inf, NaN de varias cargas,
 * y empates y productos en la franja construidos a propósito), con NI = 1 y NI = 0 (mitad y mitad) y destinos que solapan los orígenes. Compara
 * bit a bit el lote (ppcfp_lote_*) con la vía lenta (las funciones de mtx.c / gx_transform.c con SCON4_O2 apagado), y
 * cada 16 casos también la función de siempre con el lote encendido. Si el lote cae, comprueba que no escribió nada.
 * Sin hilos, sin reloj y sin %zu (lo usa el banco de la Vita). */
#ifndef PPCFP_LOTE_FUZZ_H
#define PPCFP_LOTE_FUZZ_H

#include <stdint.h>

enum { FZ_CONCAT = 1, FZ_INVERSE = 2, FZ_INVXPOSE = 4, FZ_MULTVEC = 8, FZ_MULTVECSR = 16, FZ_PROJECT = 32, FZ_TODAS = 63 };

typedef struct {
    uint64_t casos;    /* comparados */
    uint64_t lotes;    /* el lote dio resultado (los demás cayeron a la vía lenta) */
    uint64_t empates;  /* empates de FMADDS construidos en los que redondear dos veces habría dado otro float */
    uint64_t franjas;  /* productos plantados en la franja de «diminuto» [(1-2^-25)·2^-126, 2^-126) con NI = 1 */
    uint64_t distintos; /* lote ≠ vía lenta, o escribió al caer: debe ser 0 */
} FuzzCuenta;

/* nombre corto de la función i (0..5) */
const char* ppcfp_lote_fuzz_nombre(int i);
/* corre «casos» por función de la máscara; cuentas[6] por función; devuelve el total de distintos. Deja NI = 1 y el
 * modo de O2 como estaba. Si msg no es NULL, se le pasan los primeros distintos (texto). */
uint64_t ppcfp_lote_fuzz(uint64_t casos, uint64_t semilla, unsigned mascara, FuzzCuenta cuentas[6],
                         void (*msg)(const char* texto));

#endif
