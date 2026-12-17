/* RKO (26/09/26 09:45) — T4.1: tipos de tamaño fijo comunes a MWCC y GCC-x86-64.
 * En la consola `long` mide 32 bits; en x86-64 mide 64. El código de juego NO usa `long`/`int` desnudos para
 * datos de consola: usa s32/u32… (tools/check.sh avisa de `long` en src/game y src/scon4).
 * MWCC: son los tipos del SDK (dolphin/types.h). GCC: los mismos nombres sobre <stdint.h>, con la misma guarda
 * que dolphin/types.h para que una inclusión posterior del SDK no los redefina. */
#ifndef GUEST_GTYPES_H
#define GUEST_GTYPES_H

#if defined(__MWERKS__)
#include <dolphin/types.h>
#else
#ifndef _DOLPHIN_TYPES_H_
#define _DOLPHIN_TYPES_H_
#include <stddef.h>
#include <stdint.h>
typedef int8_t s8;
typedef uint8_t u8;
typedef int16_t s16;
typedef uint16_t u16;
typedef int32_t s32;
typedef uint32_t u32;
typedef int64_t s64;
typedef uint64_t u64;
typedef volatile u8 vu8;
typedef volatile u16 vu16;
typedef volatile u32 vu32;
typedef volatile u64 vu64;
typedef volatile s8 vs8;
typedef volatile s16 vs16;
typedef volatile s32 vs32;
typedef volatile s64 vs64;
typedef float f32;
typedef double f64;
typedef volatile f32 vf32;
typedef volatile f64 vf64;
typedef int BOOL;
#define FALSE 0
#define TRUE 1
#ifndef ATTRIBUTE_ALIGN
#define ATTRIBUTE_ALIGN(num) __attribute__((aligned(num)))
#endif
#define AT_ADDRESS(addr)
#endif
#endif

/* RKO (07/11/26 12:37) — T7.12b (A, a propuesta de C): GSIZE = el size_t de las declaraciones de memcpy/memset/strlen que el código del juego
 * repite (include/game/sdk.h y 25 TU). En MWCC, «unsigned long», el mismo texto de antes (el DOL no cambia); en GCC, __SIZE_TYPE__:
 * unsigned long en x86-64 (como antes) y unsigned int en 32 bits (i686, la Vita), donde «unsigned long» chocaba con <string.h>. */
#if defined(__MWERKS__)
#define GSIZE unsigned long
#else
#define GSIZE __SIZE_TYPE__
#endif

#endif /* GUEST_GTYPES_H */
