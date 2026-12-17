/* RKO (26/09/26 11:50) — T4.3: prueba de lo generado por tools/gen_guest.py.
 *   test_guestfn main.dol
 * - HSD_Rand "portada" aquí (símbolo fuerte) sustituye a su stub UNIMPL; el resto siguen siendo stubs;
 * - gfn_by_guest/gfn_by_host van y vuelven;
 * - modo estricto: llamar a un stub aborta (en un hijo); modo tolerante: devuelve 0 y cuenta;
 * - `extern u32 last_rnd;` resuelve (dolsyms.ld) a 0x80276FB8 y ve el valor cargado del DOL (1). */
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

#include "dolload.h"
#include "dolvars.h"
#include "guest/gmem.h"
#include "guestfn.h"
#include "guestmem.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)

/* Versión "portada" de HSD_Rand (fuerte): gana al stub débil de fntable.c. Usa la variable del DOL tal cual. */
typedef struct DISC_STRUCT BeU32 {
    u32 v;
} BeU32;
extern BeU32 last_rnd; /* resuelto por dolsyms.ld a su dirección de consola */
u32 HSD_Rand(void) {
    last_rnd.v = last_rnd.v * 214013u + 2531011u;
    return last_rnd.v >> 16;
}

typedef unsigned long long (*AnyFn)();

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    CHECK(gmem_init() == 0);
    DolInfo di;
    CHECK(dol_load(argv[1], &di, 1) == 0);
    if (fails) return 1;

    /* Variables del DOL */
    CHECK(GADDR(&last_rnd) == DV_ADDR_last_rnd && DV_ADDR_last_rnd == 0x80276FB8u); /* RKO (07/11/26 12:34) — T7.12b (A): GADDR (base variable) */
    CHECK(last_rnd.v == 1);
    CHECK(DV(BeU32, last_rnd).v == 1);

    /* Tabla de funciones */
    CHECK(gfn_count > 5000);
    const GuestFn* r = gfn_by_guest(0x801CCDC8u);
    CHECK(r && r->host == (void*)HSD_Rand && !gfn_is_unimpl(r));
    CHECK(gfn_by_host((void*)HSD_Rand) == r);
    CHECK(HSD_Rand() == ((1u * 214013u + 2531011u) >> 16) && last_rnd.v == 1u * 214013u + 2531011u);
    const GuestFn* rep = gfn_by_guest(0x80167898u); /* OSReport: aún sin portar */
    CHECK(rep && gfn_is_unimpl(rep));
    CHECK(gfn_by_guest(0x80167899u) == NULL);
    unsigned stubs = 0;
    for (unsigned i = 0; i < gfn_count; i++) stubs += gfn_is_unimpl(&gfn_table[i]);
    CHECK(stubs == gfn_count - 1);

    /* Modo estricto (por defecto): aborta, en un proceso hijo */
    pid_t pid = fork();
    if (pid == 0) {
        freopen("/dev/null", "w", stderr);
        ((AnyFn)rep->host)("hola %d\n", 5);
        _exit(0);
    }
    int st;
    waitpid(pid, &st, 0);
    CHECK(WIFSIGNALED(st) && WTERMSIG(st) == SIGABRT);

    /* Modo tolerante: devuelve 0 y cuenta funciones distintas */
    setenv("SCON4_UNIMPL", "tolerant", 1);
    CHECK(((AnyFn)rep->host)("hola\n") == 0);
    CHECK(((AnyFn)rep->host)("otra vez\n") == 0);
    CHECK(((AnyFn)gfn_by_guest(0x8000C978u)->host)() == 0); /* main del juego (guest_main) */
    CHECK(gunimpl_distinct_hits() == 2);

    gmem_shutdown();
    if (fails) {
        fprintf(stderr, "test_guestfn: %d fallo(s)\n", fails);
        return 1;
    }
    printf("test_guestfn: OK (%u funciones, %u stubs, 1 portada)\n", gfn_count, stubs);
    return 0;
}
