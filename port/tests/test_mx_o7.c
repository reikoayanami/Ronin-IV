/* RKO (27/11/26 10:45) — T9.6 (A): «mx_o7»: el fuzz de O7 (mx_o7_fuzz.c). Uso: test_mx_o7 [CASOS [SEMILLA]]: CASOS llamadas a HandleReverb (160
 * muestras cada una; en ctest, 20000), SEMILLA (cada trozo del fuzz largo, una distinta). Además, el microbanco con el modo lento y el
 * rápido tiene que dar la misma suma. Sale con 1 si algún caso es distinto. Tercer argumento DAZ = 1 (x86): MXCSR.DAZ encendido todo el
 * rato (las entradas subnormales del host se leen como 0, lo que hace el FZ de ARM; el FTZ lo pone PPC_SET_NI con el NI). */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#if defined(__SSE__)
#include <xmmintrin.h>
#endif

#include "guest/ppcfp.h"
#include "guestmem.h"
#include "musyx/mx_o7.h"
#include "mx_o7_fuzz.h"

#define ZONA 0x80700000u

static void msg(const char* t) { fprintf(stderr, "%s\n", t); }

static double ahora(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (double)t.tv_sec + (double)t.tv_nsec * 1e-9;
}

int main(int argc, char** argv) {
    uint64_t casos = argc > 1 ? strtoull(argv[1], NULL, 0) : 20000;
    uint64_t semilla = argc > 2 ? strtoull(argv[2], NULL, 0) : 1;
    Mxo7FuzzCuenta c;
    uint64_t d;
    uint32_t s0, s1;
    double t0, t1, tl, tr;

    if (gmem_init() != 0) return 2;
    PPC_SET_NI(1);
    if (argc > 3 && atoi(argv[3]) == 1) {
#if defined(__SSE__)
        _mm_setcsr(_mm_getcsr() | 0x0040u); /* DAZ */
        printf("DAZ encendido\n");
#endif
    }
    t0 = ahora();
    d = mx_o7_fuzz(casos, semilla, ZONA, &c, msg);
    t1 = ahora();
    printf("mx_o7: casos %llu (muestras %llu) enteras %llu caídas %llu guarda %llu muestras por el lote %llu (%.2f %%) empates %llu "
           "franjas %llu distintos %llu\n",
           (unsigned long long)c.casos, (unsigned long long)c.casos * 160, (unsigned long long)c.enteras, (unsigned long long)c.caidas,
           (unsigned long long)c.guarda, (unsigned long long)c.muestras, c.casos ? 100.0 * (double)c.muestras / (double)(c.casos * 160) : 0.0,
           (unsigned long long)c.empates, (unsigned long long)c.franjas, (unsigned long long)c.distintos);
    tl = ahora();
    s0 = mx_o7_micro(ZONA, 3000, 0);
    tl = ahora() - tl;
    tr = ahora();
    mx_o7_cuentas_cero();
    s1 = mx_o7_micro(ZONA, 3000, 1);
    tr = ahora() - tr;
    printf("micro rápido: llamadas %u rápidas %u guarda %u caídas %u muestras lentas %u\n", (unsigned)mx_o7_cuenta[MX_O7_LLAMADAS],
           (unsigned)mx_o7_cuenta[MX_O7_RAPIDAS], (unsigned)mx_o7_cuenta[MX_O7_GUARDA], (unsigned)mx_o7_cuenta[MX_O7_CAIDAS],
           (unsigned)mx_o7_cuenta[MX_O7_MUESTRAS_LENTAS]);
    printf("micro: 3000 llamadas, lento %.3f µs/llamada, rápido %.3f µs/llamada (%.2fx); suma %08x / %08x %s\n", tl / 3000 * 1e6, tr / 3000 * 1e6,
           tl / tr, (unsigned)s0, (unsigned)s1, s0 == s1 ? "iguales" : "DISTINTAS");
    printf("semilla %llu: %s (%.2f s)\n", (unsigned long long)semilla, d || s0 != s1 ? "DISTINTOS" : "todo igual", t1 - t0);
    return d != 0 || s0 != s1;
}
