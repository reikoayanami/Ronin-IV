/* RKO (03/12/26 18:55) — T9.12b-3 (A): D2, la instrumentación de stores (docs/f9/dibujo-estudio.md §3 y §8; build/t912b3/REGLAS.md, tarea A).
 * Con la opción de CMake SCON4_D2=ON (apagada por defecto), el código que escribe la RAM de consola durante la lógica (scon4_game y scon4_os:
 * port/CMakeLists.txt dice qué entra y por qué) se compila con
 *   -fsanitize=kernel-address -fsanitize-recover=kernel-address --param asan-instrument-reads=0 --param asan-stack=0 --param asan-globals=1
 *   --param asan-instrumentation-with-call-threshold=0 --param asan-kernel-mem-intrinsic-prefix=1
 * y gcc pone un «bl __asan_storeN_noabort» delante de cada store (N = 1, 2, 4, 8, 16; __asan_storeN_noabort(p, n) para los demás) y llama a
 * __asan_memcpy / __asan_memmove / __asan_memset en vez de memcpy / memmove / memset (también los que sin ASan irían en línea). Aquí, en
 * port/src/d2_marca.c (scon4_guest, SIN instrumentar), esas funciones: si el store cae en MEM1 de __gmem_ram (24 MiB), marcan su bloque de
 * 64 B en d2_mapa (un byte por bloque: 393 216 bytes); si no, vuelven. Nada de sombra ni de informes de ASan.
 * Lo que haría falta en producción para el plan B (V1): saber qué bloques de MEM1 escribió la lógica desde la última copia. El barrido (contar
 * y borrar el mapa) lo hace quien copia: aquí d2_barrer (el banco lo cronometra aparte, fuera de la medida del frame).
 * d2_lim = 0 apaga la marca en caliente (la llamada se hace y vuelve tras la comparación): separa el coste de la llamada del de la marca.
 * En el PC (no en la Vita) se cuentan además las llamadas (d2_llamadas) y está la COBERTURA: SCON4_D2_COB=<fichero.tsv> compara en cada frame
 * lógico (gancho del mando, os/pad.c gos_visor_frame) la MEM1 con su copia del frame anterior, bloque a bloque, y cuenta los bloques cambiados
 * SIN marca, por quién (envoltorios del enlazador de memcpy/memmove/memset/pread/fread/read en el PC: d2_marca.c). */
#ifndef SCON4_D2_MARCA_H
#define SCON4_D2_MARCA_H
#include <stddef.h>
#include <stdint.h>

#define D2_BLOQUE_LOG 6u                       /* bloques de 64 B */
#define D2_MEM1       0x01800000u              /* MEM1: 24 MiB desde __gmem_ram */
#define D2_BLOQUES    (D2_MEM1 >> D2_BLOQUE_LOG) /* 393 216 */

/* Todo junto (una sola dirección que formar en cada llamada: en Thumb, un movw/movt para base, límite y mapa) */
typedef struct D2Estado {
    uintptr_t base;                          /* __gmem_ram */
    uintptr_t lim;                           /* la marca: (p - base) < lim; D2_MEM1 = encendida, 0 = apagada (la llamada vuelve) */
    unsigned char mapa[D2_BLOQUES + 16];     /* 1 = bloque escrito; los 16 de más: el último byte de un store del último bloque */
} D2Estado;
extern D2Estado d2_e;
extern uint64_t d2_llamadas;      /* solo en el PC (en la Vita no se cuenta: encarecería la llamada); 0 en la Vita */

/* d2_lim = D2_MEM1 (1) o 0 (0); y d2_base = __gmem_ram */
void d2_encender(int on);
/* Cuenta los bloques marcados y deja el mapa a cero. Devuelve cuántos había. */
uint32_t d2_barrer(void);
#endif
