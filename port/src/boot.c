/* RKO (26/09/26 12:40) — T4.4: estado de arranque (IPL + apploader) reproducido desde la ISO. Ver docs/boot_state.md:
 * valores medidos en un volcado de Dolphin 2606 en el entry del DOL. No se reproduce lo que el juego no necesita
 * (código/pila del apploader, stubs de excepción, marca STUBHAXX) ni la base de tiempos (0x800030D8), que en el
 * port es fija para que la ejecución sea determinista. */
#include "boot.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "guest/gmem.h"
#include "guestmem.h"

/* Globals bajos del SO (dolphin/os: OSBootInfo + DVD/debugger). Big-endian vía DISC_STRUCT. */
typedef struct DISC_STRUCT OSBootInfo {
    u8 disk_id[0x20];  /* 0x00 cabecera del disco (id, maker, versión…) */
    u32 magic;         /* 0x20 0x0D15EA5E = arranque normal */
    u32 version;       /* 0x24 */
    u32 memory_size;   /* 0x28 */
    u32 console_type;  /* 0x2C */
    u32 arena_lo;      /* 0x30 0: OSInit la calcula */
    u32 arena_hi;      /* 0x34 */
    u32 fst_location;  /* 0x38 */
    u32 fst_max_length; /* 0x3C */
} OSBootInfo;
GMEM_ASSERT_SIZE(OSBootInfo, 0x40);

#define BOOT_MAGIC        0x0D15EA5Eu
#define CONSOLE_RETAIL_HW 0x10000006u /* valor que pone Dolphin (retail + dev HW2) */
#define ARAM_SIZE         0x01000000u
#define BUS_CLOCK         162000000u
#define CPU_CLOCK         486000000u
#define MEM1_TOP          0x81800000u

static void put32(u32 addr, u32 v) {
    typedef struct DISC_STRUCT BeWord {
        u32 v;
    } BeWord;
    DP(BeWord, addr)->v = v;
}

static int read_at(FILE* f, long off, void* buf, size_t n) {
    return fseek(f, off, SEEK_SET) == 0 && fread(buf, 1, n, f) == n ? 0 : -1;
}

int boot_from_iso(const char* iso, BootState* out) {
    memset(out, 0, sizeof(*out));
    FILE* f = fopen(iso, "rb");
    if (!f) {
        perror(iso);
        return -1;
    }
    u8 hdr[0x440];
    int rc = -1;
    u8* buf = NULL;
    if (read_at(f, 0, hdr, sizeof(hdr)) != 0) goto done;
    u32 dol_off = (u32)hdr[0x420] << 24 | hdr[0x421] << 16 | hdr[0x422] << 8 | hdr[0x423];
    u32 fst_off = (u32)hdr[0x424] << 24 | hdr[0x425] << 16 | hdr[0x426] << 8 | hdr[0x427];
    u32 fst_size = (u32)hdr[0x428] << 24 | hdr[0x429] << 16 | hdr[0x42A] << 8 | hdr[0x42B];
    u32 fst_max = (u32)hdr[0x42C] << 24 | hdr[0x42D] << 16 | hdr[0x42E] << 8 | hdr[0x42F];
    if (fst_size > fst_max || fst_max > 0x100000) goto done;

    /* DOL: su tamaño es el fin de la sección más alta del fichero */
    u8 dh[0x100];
    if (read_at(f, dol_off, dh, sizeof(dh)) != 0) goto done;
    u32 dol_len = 0x100;
    for (int i = 0; i < 18; i++) {
        u32 o = (u32)dh[4 * i] << 24 | dh[4 * i + 1] << 16 | dh[4 * i + 2] << 8 | dh[4 * i + 3];
        u32 s = (u32)dh[0x90 + 4 * i] << 24 | dh[0x91 + 4 * i] << 16 | dh[0x92 + 4 * i] << 8 | dh[0x93 + 4 * i];
        if (s && o + s > dol_len) dol_len = o + s;
    }
    buf = malloc(dol_len);
    if (!buf || read_at(f, dol_off, buf, dol_len) != 0) goto done;
    if (dol_load_buf(buf, dol_len, &out->dol, 1) != 0) goto done;

    /* FST y bi2 en lo alto de MEM1 (como el apploader) */
    out->fst_addr = (MEM1_TOP - fst_max) & ~0x1Fu;
    out->fst_size = fst_size;
    out->bi2_addr = out->fst_addr - 0x2000;
    if (read_at(f, fst_off, gmem_host(out->fst_addr), fst_size) != 0) goto done;
    if (read_at(f, 0x440, gmem_host(out->bi2_addr), 0x2000) != 0) goto done;

    OSBootInfo* bi = DP(OSBootInfo, 0x80000000u);
    memcpy(bi->disk_id, hdr, sizeof(bi->disk_id));
    bi->magic = BOOT_MAGIC;
    bi->version = 1;
    bi->memory_size = GMEM_MEM1_SIZE;
    bi->console_type = CONSOLE_RETAIL_HW;
    bi->arena_lo = 0;
    bi->arena_hi = out->fst_addr;
    bi->fst_location = out->fst_addr;
    bi->fst_max_length = fst_max;
    put32(0x800000D0u, ARAM_SIZE);
    put32(0x800000ECu, MEM1_TOP);        /* techo de memoria para el debugger */
    put32(0x800000F0u, GMEM_MEM1_SIZE);  /* tamaño simulado */
    put32(0x800000F4u, out->bi2_addr);
    put32(0x800000F8u, BUS_CLOCK);
    put32(0x800000FCu, CPU_CLOCK);
    rc = 0;
done:
    if (rc) fprintf(stderr, "boot: no se puede arrancar desde %s\n", iso);
    free(buf);
    fclose(f);
    return rc;
}
