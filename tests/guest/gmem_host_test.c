/* RKO (26/09/26 09:55) — T4.1: lado GCC (host x86-64) del test de gmem.h. Lo compila y ejecuta tools/check.sh.
 *   gmem_host_test dump   → imprime en hex los bytes de `gmem_sample` (check.sh los compara con los de MWCC)
 *   gmem_host_test        → pruebas: lectura BE de campos, DP/GADDR, NULL, y que un puntero fuera de la
 *                           ventana aborta (en un proceso hijo). Sale con 0 si todo va bien. */
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "gmem_sample.h"

int gmem_scon4 = 0;

void gmem_fault(uint64_t addr, const char* file, int line) {
    fprintf(stderr, "gmem: puntero fuera de la ventana de consola 0x%llx (%s:%d)\n", (unsigned long long)addr, file,
            line);
    abort();
}

static Sample gmem_sample = SAMPLE_INIT;
static int fails;

#define CHECK(c)                                                         \
    do {                                                                 \
        if (!(c)) {                                                      \
            fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c); \
            fails++;                                                     \
        }                                                                \
    } while (0)

static int aborts(void (*fn)(void)) {
    pid_t pid = fork();
    if (pid == 0) {
        freopen("/dev/null", "w", stderr);
        fn();
        _exit(0);
    }
    int st;
    waitpid(pid, &st, 0);
    return WIFSIGNALED(st) && WTERMSIG(st) == SIGABRT;
}

static void bad_dp(void) { (void)DP(Sample, 0x7FFFFFF0u); }
static void bad_gaddr(void) {
    static int host_var;
    (void)GADDR(&host_var); /* dirección del host fuera de la ventana */
}
static void bad_set(void) {
    Sample s = gmem_sample;
    int local;
    DP_SET(s.next, (Sample*)&local);
    (void)s;
}

int main(int argc, char** argv) {
    const unsigned char* b = (const unsigned char*)&gmem_sample;
    if (argc > 1 && !strcmp(argv[1], "dump")) {
        for (size_t i = 0; i < sizeof(gmem_sample); i++) printf("%02X", b[i]);
        printf("\n");
        return 0;
    }
    /* Los campos se leen con su valor aunque en memoria estén en big-endian. */
    CHECK(gmem_sample.v_s32 == -123456789);
    CHECK(b[4] == 0xF8 && b[5] == 0xA4 && b[6] == 0x32 && b[7] == 0xEB); /* -123456789 en BE */
    CHECK(gmem_sample.v_u16 == 0xBEEF && b[2] == 0xBE && b[3] == 0xEF);
    CHECK(gmem_sample.v_f32 == 1.5f && gmem_sample.pos.z == 1024.0f && gmem_sample.v_f64 == -2.25);
    CHECK(gmem_sample.arr[2] == 0x5566 && gmem_sample.bf_c == 0x2ABCDE && gmem_sample.tail == 0x7F);
    CHECK(gmem_sample.next == 0x80401230u);
    /* DP/GADDR dentro de la ventana (sin desreferenciar: la RAM de consola se mapea en T4.2). */
    CHECK((uintptr_t)DP(Sample, gmem_sample.next) == 0x80401230u);
    CHECK(GADDR((void*)(uintptr_t)0x817FFFFCu) == 0x817FFFFCu);
    CHECK(GADDR((void*)(uintptr_t)0xC0001000u) == 0xC0001000u);
    CHECK(DP(Sample, 0) == NULL && GADDR(NULL) == 0);
    Sample s = gmem_sample;
    DP_SET(s.next, (Sample*)(uintptr_t)0x80001000u);
    CHECK(s.next == 0x80001000u);
    /* Fuera de la ventana: abort(). */
    CHECK(aborts(bad_dp));
    CHECK(aborts(bad_gaddr));
    CHECK(aborts(bad_set));
    CHECK(SCON4() == 0);
    gmem_scon4 = 1;
    CHECK(SCON4() == 1);
    if (fails) {
        fprintf(stderr, "gmem_host_test: %d fallo(s)\n", fails);
        return 1;
    }
    printf("gmem_host_test: OK\n");
    return 0;
}
