/* RKO (26/09/26 10:55) — T4.2: prueba de guestmem + dolload.
 *   test_dolload DOL [VOLCADO_MEM1.raw]
 * 1) mapea la RAM de consola, comprueba el alias 0xC0000000 y que DP/GADDR funcionan sobre memoria real;
 * 2) carga el DOL (bss a cero + secciones) y fija SCON4();
 * 3) con volcado de Dolphin en el entry: las secciones del DOL deben ser idénticas byte a byte; el resto de
 *    diferencias (lo que prepara el IPL/apploader: globals bajos, FST…) se lista para T4.4. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dolload.h"
#include "guest/gmem.h"
#include "guestmem.h"

static int fails;
#define CHECK(c)                                                                   \
    do {                                                                           \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)

typedef struct DISC_STRUCT Words {
    u32 w[2];
} Words;

int main(int argc, char** argv) {
    if (argc < 2) {
        fprintf(stderr, "uso: %s main.dol [mem1.raw]\n", argv[0]);
        return 2;
    }
    CHECK(gmem_init() == 0);
    if (fails) return 1;

    /* Alias sin caché: mismo memfd. */
    *(volatile u32*)gmem_host(0xC0001000u) = 0x12345678u;
    CHECK(*(volatile u32*)gmem_host(0x80001000u) == 0x12345678u);
    *(volatile u32*)gmem_host(0x80001000u) = 0;

    DolInfo di;
    CHECK(dol_load(argv[1], &di, 1) == 0);
    if (fails) return 1;
    printf("DOL %s: %s, entry 0x%08X, bss 0x%08X+0x%X, SCON4()=%d\n", argv[1], dol_variant_name(di.variant), di.entry,
           di.bss_addr, di.bss_size, SCON4());
    CHECK(SCON4() == (di.variant == DOL_SG4JDA));

    /* DP sobre memoria real: la primera instrucción del entry leída como big-endian vía DISC_STRUCT. */
    const Words* w = DP(Words, di.entry);
    const u8* raw = gmem_host(di.entry);
    CHECK(w->w[0] == ((u32)raw[0] << 24 | raw[1] << 16 | raw[2] << 8 | raw[3]));
    CHECK(GADDR(w) == di.entry);

    if (argc > 2) {
        FILE* f = fopen(argv[2], "rb");
        u8* dump = malloc(GMEM_MEM1_SIZE);
        CHECK(f && fread(dump, 1, GMEM_MEM1_SIZE, f) == GMEM_MEM1_SIZE);
        if (f) fclose(f);
        if (fails) return 1;
        const u8* ram = gmem_host(0x80000000u);
        /* 1) secciones del DOL: idénticas */
        u32 sec_bytes = 0, sec_diff = 0;
        for (int i = 0; i < 18; i++) {
            const DolSection* s = i < 7 ? &di.text[i] : &di.data[i - 7];
            for (u32 k = 0; k < s->size; k++) sec_diff += ram[s->addr - 0x80000000u + k] != dump[s->addr - 0x80000000u + k];
            sec_bytes += s->size;
        }
        printf("secciones del DOL: %u B, %u distintos\n", sec_bytes, sec_diff);
        CHECK(sec_diff == 0);
        /* 2) resto: regiones distintas (agrupadas con huecos < 0x100) */
        printf("otras regiones distintas del volcado (las prepara el IPL/apploader; T4.4):\n");
        u32 start = 0, last = 0, total = 0, nreg = 0;
        int open = 0;
        for (u32 a = 0; a <= GMEM_MEM1_SIZE; a++) {
            int diff = a < GMEM_MEM1_SIZE && ram[a] != dump[a];
            if (diff) {
                if (!open) start = a, open = 1;
                last = a;
                total++;
            } else if (open && (a - last > 0x100 || a == GMEM_MEM1_SIZE)) {
                if (nreg++ < 40) printf("  0x%08X-0x%08X (%u B)\n", 0x80000000u + start, 0x80000001u + last, last - start + 1);
                open = 0;
            }
        }
        printf("  total %u B distintos en %u regiones\n", total, nreg);
        free(dump);
    }
    gmem_shutdown();
    if (fails) {
        fprintf(stderr, "test_dolload: %d fallo(s)\n", fails);
        return 1;
    }
    printf("test_dolload: OK\n");
    return 0;
}
