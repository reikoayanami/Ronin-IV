/* RKO (26/09/26 21:03) — T5.10: OSInit del port (port/src/os/osinit.c) tras boot_from_iso.
 * Oráculo: el OSReport del SDK en Dolphin (T-DOL, docs/oracles.md) para G4NJDA: "Arena : 0x8028c580 - 0x817fcc00". */
#include <stdio.h>
#include <string.h>
#ifndef _WIN32
#include <sys/wait.h>
#include <unistd.h>
#endif

#include "boot.h"
#include "dolvars.h"
#include "game/sdk.h"
#include "guest/gmem.h"
#include "guestmem.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    if (gmem_init() != 0) return 1;
    BootState bs;
    if (boot_from_iso(argv[1], &bs) != 0) return 1;
    memset(gmem_host(0x80300000u), 0xAB, 0x100); /* basura dentro de la futura arena */
    OSInit();
    u32 lo = GADDR(OSGetArenaLo()), hi = GADDR(OSGetArenaHi());
    printf("arena 0x%08x - 0x%08x\n", lo, hi);
    CHECK(lo == 0x8028C580u); /* (_stack_addr + 0x1F) & ~0x1F: el flag de depuración del bi2 es < 2 */
    CHECK(hi == bs.fst_addr);
    if (strstr(argv[1], "G4NJDA")) CHECK(hi == 0x817FCC00u); /* lo que imprime Dolphin */
    CHECK(DP(gu32, DV_ADDR_BootInfo_80277438)->v == 0x80000000u);
    CHECK(DP(gu32, DV_ADDR_guest___DVDLongFileNameFlag)->v == 1);
    CHECK(DP(gu32, DV_ADDR_BI2DebugFlag_8027743C)->v == bs.bi2_addr + 0xC);
    CHECK(*(u8*)gmem_host(0x80300000u) == 0 && OSGetResetCode() == 0); /* ClearArena (arranque en frío) */
    void* p = OSAllocFromArenaLo(0x100, 32);
    CHECK(GADDR(p) == 0x8028C580u && GADDR(OSGetArenaLo()) == 0x8028C680u);
    OSInit(); /* segunda vez: no hace nada */
    CHECK(GADDR(OSGetArenaLo()) == 0x8028C680u);
#ifndef _WIN32
    { /* RKO (16/11/26 17:38) — T8.6 (B): OSResetSystem no vuelve: el proceso acaba con el código 5 (en un hijo) */
        pid_t h = fork();
        int st = 0;

        if (h == 0) {
            OSResetSystem(1, 0, 1);
            _exit(99); /* no debe llegar */
        }
        CHECK(h > 0 && waitpid(h, &st, 0) == h && WIFEXITED(st) && WEXITSTATUS(st) == 5);
    }
#endif
    printf("test_osinit: %s\n", fails ? "FALLO" : "OK");
    gmem_shutdown();
    return fails != 0;
}
