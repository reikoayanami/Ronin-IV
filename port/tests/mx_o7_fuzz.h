/* RKO (27/11/26 10:43) — T9.6 (A): el fuzz de O7 (HandleReverb por el lote frente a la vía de siempre) y su microbanco, reutilizables por el banco. */
/* mx_o7_fuzz(): «casos» llamadas a HandleReverb (160 muestras cada una) con estados aleatorios montados en la RAM de consola a partir
 * de «zona» (512 KiB libres, dirección de consola en MEM1): líneas con las longitudes reales de GNT4 y cortas (muchas vueltas), índices
 * con el desfase real y al azar, coeficientes reales y de todas las clases (≥ 2, negativos, subnormales, inf, NaN), contenidos de las
 * líneas de todas las clases (audio, diminutos, cerca de las cotas 2^100 y 2^128, especiales), entradas enteras de todo el rango,
 * retardo previo, constantes 0,3/0,6 cambiadas a veces, solapes que la guarda tiene que rechazar, EMPATES de FMADDS y productos en la
 * franja de «diminuto» construidos a propósito; NI = 0 y NI = 1 a partes iguales. Compara BYTE A BYTE toda la zona tras la vía de
 * siempre (SCON4_O7 lento) y tras el lote (rápido) desde la misma foto. Deja NI = 1, el modo de O7 y las dos constantes como estaban.
 * Sin hilos, sin reloj y sin %zu (lo usa el banco de la Vita). */
#ifndef MX_O7_FUZZ_H
#define MX_O7_FUZZ_H

#include <stdint.h>

typedef struct {
    uint64_t casos;     /* llamadas comparadas */
    uint64_t enteras;   /* el lote hizo las 160 muestras */
    uint64_t caidas;    /* el lote paró a mitad */
    uint64_t guarda;    /* la guarda mandó la llamada entera a la vía de siempre */
    uint64_t muestras;  /* muestras hechas por el lote */
    uint64_t empates;   /* empates de FMADDS construidos que lo son de verdad (palabra baja del doble = 0x10000000) */
    uint64_t franjas;   /* productos plantados en la franja de «diminuto» [(1-2^-25)·2^-126, 2^-126) */
    uint64_t distintos; /* la zona difiere: debe ser 0 */
} Mxo7FuzzCuenta;

uint64_t mx_o7_fuzz(uint64_t casos, uint64_t semilla, uint32_t zona, Mxo7FuzzCuenta* c, void (*msg)(const char* texto));

/* «llamadas» HandleReverb (canales 0, 1, 2 por turno) sobre la reverb de GNT4 montada en «zona» (las longitudes reales, retardo previo 0,
 * coeficientes de ReverbHICreate con tiempo 2,5 s) con ruido de amplitud 2^22 en la entrada, en el modo dado (0 lento, 1 rápido) y con
 * NI = 1. Devuelve una suma de las salidas: la misma con modo 0 y 1. El tiempo lo toma quien llama. */
uint32_t mx_o7_micro(uint32_t zona, uint32_t llamadas, int modo);

#endif
