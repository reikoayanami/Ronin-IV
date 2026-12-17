/* RKO (28/11/26 21:07) — T9.10a (B): el EVALUADOR INDEPENDIENTE del TEV y del lado de los vértices (build/t910a/REGLAS.md, «Qué es T9.10a» punto 3).
 * Escrito SIN leer port/src/gfx/gxtev.c: solo con los tipos y el contrato de gxtev.h (GxTevBanco, GxTevPixEnt/Sal, GxTevVtxEnt/Sal; acordados en
 * build/t910a/AVISOS.md el 28/11/26), gxdec.h, la semántica del SDK (libs/dolphin/src/gx/GXTev.c, GXLight.c, GXPixel.c, GXAttr.c), YAGCD y
 * docs/f7; aurora (lib/gx/shader.cpp, MIT) solo para contrastar. Evalúa DESDE LOS REGISTROS CRUDOS (GxRegFile + la sombra de BP 0xE0-0xE7), sin
 * pasar por la descripción de A: cada campo se lee de su BP/XF en el momento, con sus desplazamientos escritos aquí otra vez. Es lento a propósito
 * (la referencia, no el camino caliente). C99; para las pruebas y la red (port/tests/gxtev_red.c), no para la Vita. Cada regla, con su fuente, en
 * gxtev_ref.c. */
#ifndef SCON4_TESTS_GXTEV_REF_H
#define SCON4_TESTS_GXTEV_REF_H

#include <stdint.h>

#include "gxdec.h"
#include "gxtev.h"

#ifdef __cplusplus
extern "C" {
#endif

/* el píxel: lo que deja el TEV (con swaps, konst, niebla) y si el alpha compare lo descarta (s se pone a 0 entero antes de rellenarlo) */
void gxtev_ref_pixel(const GxRegFile* r, const GxTevBanco* k, const GxTevPixEnt* e, GxTevPixSal* s);
/* el vértice: posición y normal de vista, canales de color (luces) y coordenadas de textura (texgens con su post-matriz) */
void gxtev_ref_vertice(const GxRegFile* r, const GxTevBanco* k, const GxTevVtxEnt* e, GxTevVtxSal* s);

/* piezas sueltas (las prueba test_gxtev_ref con respuestas a mano) */
int gxtev_ref_s11(uint32_t campo11);                                     /* campo de 11 bits → −1024..1023 */
int gxtev_ref_combinar(int a, int b, int c, int d, unsigned sub, unsigned bias, unsigned escala, unsigned clamp); /* una componente de ADD/SUB */
unsigned gxtev_ref_konst_frac(unsigned sel);                             /* ksel 0-7 → 255, 223, …, 31 */
int gxtev_ref_acmp(unsigned comp, unsigned alfa, unsigned ref);          /* una comparación del alpha compare */
/* texto de los campos crudos que usa (para la primera diferencia de la red) */
int gxtev_ref_texto(const GxRegFile* r, const GxTevBanco* k, char* out, unsigned n);

#ifdef __cplusplus
}
#endif
#endif
