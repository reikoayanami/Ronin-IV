/* RKO (26/09/26 09:50) — T4.1: lado MWCC del test de gmem.h (lo compila tools/check.sh con GC/1.3.2).
 * 1) `gmem_sample` en .data: check.sh compara sus bytes con los del lado GCC.
 * 2) Pares con macros / sin macros: deben generar exactamente el mismo código (coste cero en el DOL). */
#include "gmem_sample.h"

Sample gmem_sample = SAMPLE_INIT;

s32 with_macros(Sample* s) {
    Sample* n = DP(Sample, s->next);
    DP_SET(s->next, n->next ? DP(Sample, n->next) : s);
    return SCON4() ? n->v_s32 + 1 : n->v_s32;
}

s32 without_macros(Sample* s) {
    Sample* n = s->next;
    s->next = n->next ? n->next : s;
#ifdef VERSION_SG4JDA
    return n->v_s32 + 1;
#else
    return n->v_s32;
#endif
}
