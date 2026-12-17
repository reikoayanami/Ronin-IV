/* RKO (26/09/26 12:45) — T4.4: arranque desde la ISO frente al volcado de Dolphin en el entry.
 *   test_boot ISO VOLCADO_MEM1.raw
 * Toda la MEM1 (24 MiB) debe coincidir salvo lo que el port no reproduce a propósito (docs/boot_state.md). */
#include <stdio.h>
#include <stdlib.h>

#include "boot.h"
#include "guest/gmem.h"
#include "guestmem.h"

static const struct {
    u32 lo, hi;
    const char* what;
} IGNORED[] = {
    {0x80000300u, 0x80000304u, "stub de excepción rfi (DSI)"},
    {0x80000800u, 0x80000804u, "stub de excepción rfi (FP no disponible)"},
    {0x80000C00u, 0x80000C04u, "stub de excepción rfi (syscall)"},
    {0x80001800u, 0x80001810u, "marca STUBHAXX del debugger de Dolphin"},
    {0x800030D4u, 0x800030E0u, "base de tiempos del arranque (fija en el port)"},
    {0x81200000u, 0x81300010u, "código, datos y pila del apploader"},
    {0x81560000u, 0x81566550u, "marcos de pila del HLE bajo r1 inicial"},
};

int main(int argc, char** argv) {
    if (argc < 3) return 2;
    if (gmem_init() != 0) return 1;
    BootState bs;
    if (boot_from_iso(argv[1], &bs) != 0) return 1;
    printf("ISO %s: %s, FST 0x%08X (+0x%X), bi2 0x%08X, SCON4()=%d\n", argv[1], dol_variant_name(bs.dol.variant),
           bs.fst_addr, bs.fst_size, bs.bi2_addr, SCON4());
    FILE* f = fopen(argv[2], "rb");
    u8* dump = malloc(GMEM_MEM1_SIZE);
    if (!f || fread(dump, 1, GMEM_MEM1_SIZE, f) != GMEM_MEM1_SIZE) return 1;
    fclose(f);
    const u8* ram = gmem_host(0x80000000u);
    unsigned bad = 0, ignored = 0;
    for (u32 off = 0; off < GMEM_MEM1_SIZE; off++) {
        if (ram[off] == dump[off]) continue;
        u32 a = 0x80000000u + off;
        int ign = 0;
        for (size_t i = 0; i < sizeof(IGNORED) / sizeof(IGNORED[0]); i++) ign |= a >= IGNORED[i].lo && a < IGNORED[i].hi;
        if (ign) {
            ignored++;
        } else if (bad++ < 20) {
            printf("  distinto en 0x%08X: port %02X, Dolphin %02X\n", a, ram[off], dump[off]);
        }
    }
    printf("MEM1: %u B distintos fuera de lo ignorado, %u B en regiones ignoradas\n", bad, ignored);
    free(dump);
    gmem_shutdown();
    printf("test_boot: %s\n", bad ? "FALLO" : "OK");
    return bad != 0;
}
