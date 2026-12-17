/* RKO (27/11/26 07:30) — T9.5 (A): «ppcfp_o4»: el fuzz de O4 (ppcfp_o4_fuzz.c). Uso: test_ppcfp_o4 [CASOS [SEMILLA [MÁSCARA [FZ]]]]
 * CASOS en total (repartidos entre las familias de la máscara; en ctest, 400000), SEMILLA (cada trozo del largo, una distinta), MÁSCARA de
 * familias (bit i = familia i; 1023 = todas) y FZ (1 = el camino rápido con el «flush to zero» del host, como la Vita; 0 = sin; 2 = mitad
 * y mitad, por defecto). Sale con 1 si algún caso es distinto. */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "guest/ppcfp.h"
#include "ppcfp_o4_fuzz.h"

static void msg(const char* t) { fprintf(stderr, "%s\n", t); }

int main(int argc, char** argv) {
    uint64_t casos = argc > 1 ? strtoull(argv[1], NULL, 0) : 400000;
    uint64_t semilla = argc > 2 ? strtoull(argv[2], NULL, 0) : 1;
    unsigned mascara = argc > 3 ? (unsigned)strtoul(argv[3], NULL, 0) : O4F_TODAS;
    int fz = argc > 4 ? atoi(argv[4]) : 2, i, k;
    O4Cuenta c[2], t = {{0}, {0}, {0}, {0}};
    struct timespec t0, t1;
    uint64_t d = 0;

    clock_gettime(CLOCK_MONOTONIC, &t0);
    for (k = 0; k < 2; k++) {
        int f = fz == 2 ? k : fz;
        if (fz != 2 && k) break;
        d += ppcfp_o4_fuzz(fz == 2 ? casos / 2 : casos, semilla * 2 + (uint64_t)k, mascara, f, &c[k], msg);
        for (i = 0; i < O4F_FAMILIAS; i++)
            t.casos[i] += c[k].casos[i], t.aceptados[i] += c[k].aceptados[i], t.decide[i] += c[k].decide[i], t.distintos[i] += c[k].distintos[i];
    }
    clock_gettime(CLOCK_MONOTONIC, &t1);
    for (i = 0; i < O4F_FAMILIAS; i++)
        if (mascara & (1u << i))
            printf("%-14s casos %12llu aceptados %12llu (%6.2f %%) decide %10llu distintos %llu\n", ppcfp_o4_fuzz_nombre(i),
                   (unsigned long long)t.casos[i], (unsigned long long)t.aceptados[i],
                   t.casos[i] ? 100.0 * (double)t.aceptados[i] / (double)t.casos[i] : 0.0, (unsigned long long)t.decide[i],
                   (unsigned long long)t.distintos[i]);
    printf("semilla %llu fz %d: %s (%.2f s)\n", (unsigned long long)semilla, fz, d ? "DISTINTOS" : "todo igual",
           (double)(t1.tv_sec - t0.tv_sec) + (double)(t1.tv_nsec - t0.tv_nsec) * 1e-9);
    return d != 0;
}
