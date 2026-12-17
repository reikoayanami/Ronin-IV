/* RKO (22/10/26 20:21) — T7.3: tablas de mando (formato de tools/tdol/padlog.py y tools/pad/padgen.py): lectura (fuente
 * «guion», SCON4_PAD_REPLAY, y mando virtual de las pruebas) y escritura (grabación, SCON4_PAD_RECORD).
 * Una fila por frame lógico: «FRAME w0 … w12» en hexadecimal de 8 cifras; # comenta. Los mensajes y los errores de la
 * lectura son los de pad.c desde T5.66. */
#ifndef SCON4_INPUT_GUION_H
#define SCON4_INPUT_GUION_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#include "gcpad.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GuionFila {
    uint32_t frame;
    EntradaFila f;
} GuionFila;

typedef struct Guion {
    GuionFila* filas;
    size_t n, cap;
} Guion;

/* Lee la tabla; `var` es el nombre de la variable para los mensajes («SCON4_PAD_REPLAY»). Si no se puede abrir o hay una
 * fila mal formada o desordenada, lo dice y sale con 2 (como desde T5.66). */
void guion_cargar(Guion* g, const char* ruta, const char* var);
const EntradaFila* guion_buscar(const Guion* g, uint32_t frame);
uint32_t guion_ultimo(const Guion* g);
int guion_anadir(Guion* g, uint32_t frame, const EntradaFila* f); /* 0 = bien (en orden creciente) */

/* «%08x %08x … %08x\n», el formato de padgen.py */
void guion_escribir_fila(FILE* f, uint32_t frame, const EntradaFila* fila);

#ifdef __cplusplus
}
#endif
#endif
