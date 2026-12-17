/* RKO (26/09/26 09:40) — T4.1: estructura de muestra compartida por el test de MWCC y el de GCC.
 * tools/check.sh compara byte a byte la instancia `gmem_sample` de ambos compiladores: layout, relleno,
 * big-endian, bitfields, floats y punteros de consola deben ser idénticos. */
#ifndef GMEM_SAMPLE_H
#define GMEM_SAMPLE_H
#include "guest/gmem.h"

#if GMEM_TARGET_DOL
#define SAMPLE_PTR(T, a) ((T*)(a))
#else
#define SAMPLE_PTR(T, a) (a)
#endif

typedef struct DISC_STRUCT SampleVec {
    f32 x, y, z;
} SampleVec;

typedef struct DISC_STRUCT Sample {
    s8 v_s8;                         /* 0x00 */
    u16 v_u16;                       /* 0x02 */
    s32 v_s32;                       /* 0x04 */
    f32 v_f32;                       /* 0x08 */
    f64 v_f64;                       /* 0x10 */
    DISC_PTR(struct Sample) next;    /* 0x18 */
    SampleVec pos;                   /* 0x1C */
    u16 arr[3];                      /* 0x28 */
    u32 bf_a : 3;                    /* 0x2E: MWCC y GCC-SSO empaquetan los bitfields tras arr (sin alinear a 4) */
    u32 bf_b : 7;
    u32 bf_c : 22;
    u8 tail;                         /* 0x33 */
} Sample;
GMEM_ASSERT_SIZE(Sample, 0x38);

/* Valores de muestra (mismo inicializador en los dos compiladores). */
#define SAMPLE_INIT { -5, 0xBEEF, -123456789, 1.5f, -2.25, SAMPLE_PTR(struct Sample, 0x80401230u), \
    { 1.0f, -0.5f, 1024.0f }, { 0x1122, 0x3344, 0x5566 }, 5, 0x41, 0x2ABCDE, 0x7F }
#endif
