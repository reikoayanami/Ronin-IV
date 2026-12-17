/* RKO (26/09/26 20:35) — T5.5: game/slib_pack.c (FPK) compilada en el port (C), con slib_file/slib_ram reales y el
 * DVD del port (port/src/os/dvd.c) sobre la ISO del usuario.
 * Oráculo: tools/fpk_ref.py (descompresor LZS independiente en Python) → FNV-1a de cada fichero de
 * fpack/chr/obo1000.fpk (12 entradas: 11 comprimidas, 1 sin comprimir). Se comprueban las dos formas de abrir:
 *   FPACK_Open (paquete entero en RAM, offsets reubicados) y FPACK_OpenHead (solo la cabecera; cada carga lee del
 *   disco con F_LoadSize a un temporal de SLIB_OSAlloc que se libera).
 * Sustitutos de TU aún sin portar (T5.7: el pool lbl_80222BA8 ya es el heap real de slib_memory):
 * (T5.17: fn_8000E768, la tabla de ficheros residentes, ya es la real: desactivada en .bss → -2). fn_80010470 es
 * la real (T5.6): con la FDB vacía devuelve 0 y F_LoadSize va al DVD. */
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "boot.h"
#include "game/sdk.h"
#include "game/slib.h"
#include "guestmem.h"
#include "os/gos.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)

#define PACK "fpack/chr/obo1000.fpk"
static const struct {
    const char* name;
    u32 size, csize, fnv;
} REF[] = {
    /* python3 tools/fpk_ref.py orig/G4NJDA/G4NJDA.iso fpack/chr/obo1000.fpk */
    {"hr/obo/0000.mot", 0x16e90, 0xa164, 0xBE99A378}, {"hr/obo/0001.mot", 0xad0, 0x56d, 0xBACBC54B},
    {"hr/obo/1000.dat", 0x4a33, 0x3996, 0x3FB9D0E1},  {"hr/obo/1000.jcv", 0x24, 0x20, 0xB3D84C57},
    {"hr/obo/1000.txg", 0x1040, 0x89c, 0xD0FA3B08},   {"hr/obo/1001.txg", 0x1040, 0x6b3, 0xF3DDDF6B},
    {"hr/obo/1100.dat", 0x161b, 0x8b6, 0xC3247C21},   {"hr/obo/1100.jcv", 0x28, 0x23, 0xDAFA255D},
    {"hr/obo/1300.txg", 0xc0e0, 0x2338, 0x7D51DDA4},  {"hr/obo/2000.ptl", 0x7a, 0x4f, 0x6EF59091},
    {"hr/obo/2000.ref", 0x4, 0x4, 0x4B95F515},        {"hr/obo/2000.txg", 0x4040, 0x1a2, 0x6DA9FEAB},
};
#define NREF (int)(sizeof(REF) / sizeof(REF[0]))

/* ---- sustitutos ---- */
static int heap = -1;
/* RKO (26/09/26 21:37) — T5.13: HSD_GetHeap es la real (HSD initialize.c): se fija su variable del DOL */
#define HSD_HEAP_VAR 0x80276D60u

/* RKO (26/09/26 20:18) — T5.7: el pool lbl_80222BA8 es el heap real de game/slib_memory.c */
#define POOL_LO 0x80C00000u
#define POOL_SIZE 0x00200000u
static MHeap* pool_init(void) {
    MHeap* h = (MHeap*)lbl_80222BA8;
    M_Init(h, gmem_host(POOL_LO), POOL_SIZE);
    return h;
}

static u32 fnv1a(const u8* p, u32 n) {
    u32 h = 0x811C9DC5u;
    while (n--) h = (h ^ *p++) * 0x01000193u;
    return h;
}

/* Carga y comprueba las 12 entradas por SLIB_LoadFile (el camino del juego: FPACK primero). */
static void check_entries(const char* tag) {
    u8* buf = gmem_host(0x80A00000u);
    char path[32];
    for (int i = 0; i < NREF; i++) {
        snprintf(path, sizeof(path), "c%s", REF[i].name); /* "chr/obo/…": se comparan los últimos 15 caracteres */
        memset(buf, 0xCD, 0x20000);
        u32 n = SLIB_LoadFile(path, buf);
        u32 fnv = fnv1a(buf, REF[i].size);
        if (n != ((REF[i].size + 0x1F) & ~0x1Fu) || fnv != REF[i].fnv) {
            fprintf(stderr, "FALLO %s %s: %#x B (esperado %#x), fnv %08X (esperado %08X)\n", tag, path, n,
                    REF[i].size, fnv, REF[i].fnv);
            fails++;
        }
        CHECK(F_GetLength(path) == (s32)((REF[i].size + 0x1F) & ~0x1Fu));
    }
}

static void check_lzs(void) {
    /* control 1 1 1 | 0 0 1 0 (corta: 4 desde -3) | 0 1 + 0x0000 + 0 (fin) → "ABCABCA" */
    static const u8 enc[] = {0xE4, 'A', 'B', 'C', 0xFD, 0x80, 0x00, 0x00, 0x00};
    u8* src = gmem_host(0x80900000u);
    u8* dst = gmem_host(0x80900100u);
    memcpy(src, enc, sizeof(enc));
    memset(dst, 0, 16);
    CHECK(LZS_Encode(dst, src, sizeof(enc), 7) == 7 && memcmp(dst, "ABCABCA", 8) == 0);
    CHECK(LZS_Encode(dst, src, sizeof(enc), 8) == 0); /* tamaño que no cuadra → 0 */
    CHECK(LZS_Encode(dst, (u8*)"xyz", 3, 3) == 3 && memcmp(dst, "xyz", 3) == 0); /* csize == size: copia */
}

static int crashes(void (*fn)(void)) {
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
static void close_none_open(void) { FPACK_Close(1); }
static void open_too_many(void) {
    FPACK_Open(PACK, 0);
    FPACK_Open(PACK, 0);
}

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    if (gmem_init() != 0) return 1;
    BootState bs;
    if (boot_from_iso(argv[1], &bs) != 0 || gos_dvd_mount(argv[1]) != 0) return 1;
    void* lo = OSInitAlloc(gmem_host(0x80400000u), gmem_host(0x80800000u), 1);
    heap = OSCreateHeap(lo, gmem_host(0x80800000u));
    DP(gs32, HSD_HEAP_VAR)->v = heap;
    MHeap* ph = pool_init();
    FdbManager* fdb = &lbl_80222A50; /* FDB vacía */
    fdb->list.owner = FDB_END;
    DP_SET(fdb->list.prev, &fdb->list);
    DP_SET(fdb->list.next, &fdb->list);
    CHECK(F_GetMode() == 0 && strcmp(lbl_80277CF8, ".fpk") == 0);

    check_lzs();

    FPACK_Init(0);
    CHECK(lbl_80277000.v == 0 && GV(lbl_8027700C) == 0);
    FPACK_Init(2);
    FpkPack* packs = GVP(FpkPack, lbl_8027700C);
    CHECK(lbl_80277000.v == 2 && lbl_80277004.v == 0 && packs && packs[1].head == 0);
    CHECK(FPACK_Search("chr/obo/0000.mot") == NULL && FPACK_IsFile("chr/obo/0000.mot") == 1);

    /* 1) solo cabecera, en el pool: cada carga lee del disco */
    s32 os_before = lbl_80276FF8.v;
    int used0 = fn_80012FCC(ph);
    CHECK(FPACK_OpenHead(PACK, 1) == 1);
    CHECK(packs[0].flags == (1 | FPACK_HEAD) && strcmp(packs[0].path, PACK) == 0);
    FpkHeader* h = DP(FpkHeader, packs[0].head);
    CHECK(h->count == NREF && DP(FpkEntry, h->entries) == (FpkEntry*)(h + 1));
    CHECK(DP(FpkEntry, h->entries)[0].offset < 0x1000); /* sin reubicar: desplazamiento en el .fpk */
    check_entries("OpenHead");
    CHECK(lbl_80276FF8.v == os_before); /* los temporales de SLIB_OSAlloc se liberan */
    CHECK(FPACK_Close(1) == 0 && lbl_80277004.v == 0 && fn_80012FCC(ph) == used0 && packs[0].head == 0);

    /* 2) paquete entero en el heap del SO: offsets reubicados a direcciones de RAM */
    CHECK(FPACK_Open(PACK, 0) == 1);
    h = DP(FpkHeader, packs[0].head);
    CHECK(packs[0].flags == 0 && DP(FpkEntry, h->entries)[0].offset > GADDR(h));
    CHECK(lbl_80276FF8.v == os_before + 1);
    check_entries("Open");
    FpkEntry* e = FPACK_Search("x/chr/obo/1000.dat");
    CHECK(e && strcmp(e->name, "hr/obo/1000.dat") == 0 && GVP(FpkPack, lbl_80277008) == &packs[0]);
    CHECK(FPACK_IsFile("chr/obo/1000.dat") == 0 && FPACK_GetLength("chr/obo/9999.dat") == 0);
    FPACK_Print(1);
    CHECK(FPACK_Close(0) == 0 && lbl_80277004.v == 1); /* 0: no hace nada */
    CHECK(FPACK_Close(-1) == 0 && lbl_80277004.v == 0 && packs[0].head == 0 && lbl_80276FF8.v == os_before);

    CHECK(crashes(close_none_open));
    CHECK(crashes(open_too_many) == 0); /* 2 huecos: caben */
    FPACK_Init(1);
    CHECK(crashes(open_too_many)); /* el segundo no cabe → *(int*)1 = 0 */

    printf("test_slib_pack: %s (%d ficheros × 2 formas de abrir)\n", fails ? "FALLO" : "OK", NREF);
    gos_dvd_unmount();
    gmem_shutdown();
    return fails != 0;
}
