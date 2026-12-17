/* RKO (26/11/26 16:43) — T9.4 (A): «ppcfp_lote»: el fuzz de O2 (ppcfp_lote_fuzz.c). Uso: test_ppcfp_lote [CASOS [SEMILLA [MÁSCARA]]]
 * CASOS por función (en ctest, 20000), SEMILLA (cada trozo del fuzz largo, una distinta) y MÁSCARA de funciones (1 concat,
 * 2 inverse, 4 invxpose, 8 multvec, 16 multvecsr, 32 project; 63 = todas). Sale con 1 si algún caso es distinto. */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "guest/ppcfp.h"
#include "ppcfp_lote_fuzz.h"

static void msg(const char* t) { fprintf(stderr, "%s\n", t); }

int main(int argc, char** argv) {
    uint64_t casos = argc > 1 ? strtoull(argv[1], NULL, 0) : 20000;
    uint64_t semilla = argc > 2 ? strtoull(argv[2], NULL, 0) : 1;
    unsigned mascara = argc > 3 ? (unsigned)strtoul(argv[3], NULL, 0) : FZ_TODAS;
    FuzzCuenta c[6];
    struct timespec t0, t1;
    uint64_t d;
    int i;

    PPC_SET_NI(1);
    clock_gettime(CLOCK_MONOTONIC, &t0);
    d = ppcfp_lote_fuzz(casos, semilla, mascara, c, msg);
    clock_gettime(CLOCK_MONOTONIC, &t1);
    for (i = 0; i < 6; i++)
        if (mascara & (1u << i))
            printf("%-10s casos %12llu lotes %12llu (%.4f %%) empates %10llu franjas %10llu distintos %llu\n", ppcfp_lote_fuzz_nombre(i),
                   (unsigned long long)c[i].casos, (unsigned long long)c[i].lotes,
                   c[i].casos ? 100.0 * (double)c[i].lotes / (double)c[i].casos : 0.0, (unsigned long long)c[i].empates, (unsigned long long)c[i].franjas,
                   (unsigned long long)c[i].distintos);
    printf("semilla %llu: %s (%.2f s)\n", (unsigned long long)semilla, d ? "DISTINTOS" : "todo igual",
           (double)(t1.tv_sec - t0.tv_sec) + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-9);
    return d != 0;
}
