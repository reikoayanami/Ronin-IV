/* RKO (30/09/26 21:23) — T5.44b: pruebas del intérprete Gekko (tools/ppcdiff/ppc_interp.c). Arranca gmem y carga la ISO
 * (como port/tests/test_tcggrp.c), ensambla fragmentos con las binutils del repo (powerpc-eabi-as -mgekko, enlazados en
 * 0x80C00000+ con los símbolos del DOL que usan) y comprueba registros y memoria:
 *   - enteros: sumas/restas de 64 bits con addc/adde/subfc/subfe, OV/SO/CR0 y mcrxr, divw/divwu en los casos límite,
 *     rlwinm/rlwimi/rlwnm, desplazamientos con CA, cntlzw/extsb/extsh, CR y ramas con CTR, lmw/stmw, lswi/stswi,
 *     accesos byte-reversed, dcbz, mftb;
 *   - coma flotante: el idioma int→float de MWCC (xoris 0x8000 + lfd 0x43300000… + fsub), fctiwz/fctiw + stfd/lwz,
 *     fmadds (fusionado), las simples frente a ppcfp.h (ps1 = ps0), fcmpu/fcmpo con NaN, mffs;
 *   - paired singles: psq_l/psq_st con GQR (u8 y s16 con escala), ps_add/madd/merge/sum0/muls1/sel/cmpo0;
 *   - funciones REALES del DOL: strlen, memset (llama a __fill_mem), memcpy (b dentro de la función), __div2i/__div2u/
 *     __mod2i frente a C, __cvt_fp2unsigned frente a PPC_FP2U, sqrt de MSL y PSVECMag frente a un espejo en C con
 *     ppcfp.h, PSVECAdd, PSMTXConcat, OSDisableInterrupts/OSRestoreInterrupts;
 *   - ganchos: FOLLOW (pila sombra y depth), HANDLED en bl / bctrl y en salto de cola;
 *   - estados: FAULT (lectura, escritura, pc), UNSUPPORTED, STEPLIMIT, TRAP; cobertura (cov);
 *   - FIFO de GX (T5.57): sin gancho se descarta; con ppc_fifo_hook, stb/sth/stw/stfs/stfd/psq_st por orden;
 *   - RKO (24/10/26 17:39) — T7.9 (P3): MMIO 0xCC000000-0xCC00FFFF con ppc_mmio_modo (falla sin él; con él se relee y se registra);
 *   - formas restantes (actualización/indexadas de FP, crnor/crnand/crorc, psq_lux/stux, blrl/bnectrl);
 *   - informativo: rendimiento (M instr/s) y barrido de todas las palabras de texto del DOL (cuáles quedarían en
 *     PPC_UNSUPPORTED).
 * Uso: ppcdiff_test_interp <G4NJDA.iso>   (binutils: <dir del ejecutable>/binutils o $PPC_BINUTILS) */
#include <libgen.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include "boot.h"
#include "guest/ppcfp.h"
#include "guestmem.h"
#include "ppc_interp.h"

static int fails, checks;
#define CHECK(c)                                                                           \
    do {                                                                                   \
        checks++;                                                                          \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++;   \
    } while (0)
#define CHECKX(got, exp)                                                                                          \
    do {                                                                                                          \
        unsigned long long g_ = (unsigned long long)(got), e_ = (unsigned long long)(exp);                         \
        checks++;                                                                                                 \
        if (g_ != e_)                                                                                             \
            fprintf(stderr, "FALLO %s:%d: %s = 0x%llX, esperado 0x%llX\n", __FILE__, __LINE__, #got, g_, e_), \
                fails++;                                                                                          \
    } while (0)

/* direcciones del DOL G4NJDA (config/G4NJDA/symbols.txt) */
#define A_MEMSET      0x800054E4u
#define A_FILLMEM     0x80005514u
#define A_MEMCPY      0x800055CCu
#define A_FP2U        0x8018E154u
#define A_DIV2U       0x8018E2E0u
#define A_DIV2I       0x8018E3CCu
#define A_MOD2I       0x8018E5E8u
#define A_STRLEN      0x80192E2Cu
#define A_SQRT        0x80196754u
#define A_OSDISABLE   0x80169B58u
#define A_OSRESTORE   0x80169B80u
#define A_PSMTXCONCAT 0x8016D668u
#define A_PSVECADD    0x8016E2A4u
#define A_PSVECMAG    0x8016E364u
#define SDA2_BASE     0x8027FCA0u /* r2 (__init_registers) */
#define SDA_BASE      0x8027E920u /* r13 */

/* RAM de consola libre tras el arranque */
#define CODE_A    0x80C00000u
#define DATA_A    0x80C80000u
#define OUT_A     0x80C90000u
#define STACK_TOP 0x80D00000u

/* ---- memoria de consola (big-endian) ---- */
static uint32_t rd32(uint32_t a) { return __builtin_bswap32(*(uint32_t*)gmem_host(a)); }
static uint16_t rd16(uint32_t a) { return __builtin_bswap16(*(uint16_t*)gmem_host(a)); }
static uint8_t rd8(uint32_t a) { return *(uint8_t*)gmem_host(a); }
static void wr32(uint32_t a, uint32_t v) { *(uint32_t*)gmem_host(a) = __builtin_bswap32(v); }
static void wrf(uint32_t a, float f) {
    uint32_t u;
    memcpy(&u, &f, 4);
    wr32(a, u);
}
static float rdf(uint32_t a) {
    uint32_t u = rd32(a);
    float f;
    memcpy(&f, &u, 4);
    return f;
}
static double rdd(uint32_t a) {
    uint64_t u = ((uint64_t)rd32(a) << 32) | rd32(a + 4);
    double d;
    memcpy(&d, &u, 8);
    return d;
}
static uint32_t fbits(float f) {
    uint32_t u;
    memcpy(&u, &f, 4);
    return u;
}
static uint64_t dbits(double d) {
    uint64_t u;
    memcpy(&u, &d, 8);
    return u;
}
static double dnan(void) { return ppcfp_dbl(0x7FF8000000000000ull); }

/* ---- ensamblado de fragmentos ---- */
static char g_bin[512], g_tmp[512];
static uint32_t g_next = CODE_A;

static uint32_t asm_fn(const char* src) {
    uint32_t at = g_next;
    char path[600], cmd[16384];
    snprintf(path, sizeof path, "%s/t.s", g_tmp);
    FILE* f = fopen(path, "w");
    if (!f) exit(2);
    fprintf(f, "\t.text\n%s\n", src);
    fclose(f);
    snprintf(cmd, sizeof cmd,
             "%1$s/powerpc-eabi-as -mgekko -mregnames -o %2$s/t.o %2$s/t.s && "
             "%1$s/powerpc-eabi-ld -Ttext=0x%3$08X -e 0x%3$08X --defsym strlen=0x%4$08X --defsym memset=0x%5$08X "
             "-o %2$s/t.elf %2$s/t.o && %1$s/powerpc-eabi-objcopy -O binary -j .text %2$s/t.elf %2$s/t.bin",
             g_bin, g_tmp, at, A_STRLEN, A_MEMSET);
    if (system(cmd) != 0) {
        fprintf(stderr, "no se pudo ensamblar:\n%s\n", src);
        exit(2);
    }
    snprintf(path, sizeof path, "%s/t.bin", g_tmp);
    f = fopen(path, "rb");
    if (!f) exit(2);
    size_t n = fread(gmem_host(at), 1, 0x10000, f);
    fclose(f);
    g_next = (at + (uint32_t)n + 0xFF) & ~0xFFu;
    return at;
}

/* ---- CPU y ganchos ---- */
static PpcCpu cpu;

static void reset(uint32_t pc) {
    memset(&cpu, 0, sizeof cpu);
    cpu.r[1] = STACK_TOP;
    cpu.r[2] = SDA2_BASE;
    cpu.r[13] = SDA_BASE;
    cpu.lr = PPC_RET_MAGIC;
    cpu.pc = pc;
    for (int i = 0; i < 32; i++) cpu.ps1[i] = 777.0; /* testigo: las dobles no tocan ps1 */
}

typedef struct HookLog {
    int calls, tails;
    uint32_t last_call, last_tail;
    int depth_at_call[8];
    uint32_t handle; /* función que el gancho sustituye (strlen en C) */
} HookLog;

static int hook_log(PpcCpu* c, uint32_t target, int tail, void* user) {
    HookLog* h = user;
    if (tail) {
        h->tails++;
        h->last_tail = target;
    } else {
        if (h->calls < 8) h->depth_at_call[h->calls] = c->depth;
        h->calls++;
        h->last_call = target;
    }
    if (h->handle && target == h->handle) {
        c->r[3] = (uint32_t)strlen((const char*)gmem_host(c->r[3]));
        return PPC_CALL_HANDLED;
    }
    return PPC_CALL_FOLLOW;
}

static PpcResult run_h(HookLog* h, uint64_t max) {
    PpcResult r = ppc_run(&cpu, hook_log, h, max);
    return r;
}
static int run_ok(HookLog* h) {
    PpcResult r = run_h(h, 10000000);
    if (r.st != PPC_OK) fprintf(stderr, "  ppc_run: st=%d pc=%08X %s\n", r.st, r.pc, r.msg);
    return r.st == PPC_OK;
}

/* ======================================================================================================== */

static void t_int64(void) {
    uint32_t fn = asm_fn("addc r4, r4, r6\n adde r3, r3, r5\n subfc r8, r10, r8\n subfe r7, r9, r7\n"
                         " addic r12, r11, -1\n addme r14, r15\n subfic r16, r17, 5\n subfze r18, r19\n"
                         " mullw r20, r21, r22\n mulhw r23, r21, r22\n mulhwu r24, r21, r22\n mulli r25, r21, -3\n"
                         " neg r26, r21\n blr");
    uint64_t seed = 0x1234567;
    for (int it = 0; it < 500; it++) {
        seed = seed * 6364136223846793005ull + 1442695040888963407ull;
        uint64_t x = seed;
        seed = seed * 6364136223846793005ull + 1442695040888963407ull;
        uint64_t y = seed;
        if (it == 0) x = 0x00000001FFFFFFFFull, y = 1; /* acarreo entre palabras */
        if (it == 1) x = 0, y = 1;                     /* préstamo */
        reset(fn);
        HookLog h = {0};
        cpu.r[3] = (uint32_t)(x >> 32), cpu.r[4] = (uint32_t)x, cpu.r[5] = (uint32_t)(y >> 32), cpu.r[6] = (uint32_t)y;
        cpu.r[7] = (uint32_t)(x >> 32), cpu.r[8] = (uint32_t)x, cpu.r[9] = (uint32_t)(y >> 32), cpu.r[10] = (uint32_t)y;
        cpu.r[11] = (uint32_t)(x >> 7) & 1; /* 0 o 1: addic con acarreo o sin él */
        cpu.r[15] = (uint32_t)y;
        cpu.r[17] = (uint32_t)x;
        cpu.r[19] = (uint32_t)(y >> 13);
        cpu.r[21] = (uint32_t)x, cpu.r[22] = (uint32_t)y;
        if (!run_ok(&h)) {
            fails++;
            return;
        }
        uint64_t s = x + y, d = x - y;
        CHECKX(((uint64_t)cpu.r[3] << 32) | cpu.r[4], s);
        CHECKX(((uint64_t)cpu.r[7] << 32) | cpu.r[8], d);
        /* addic r12 = r11 - 1 (CA = r11 != 0); addme r14 = r15 + CA - 1 */
        uint32_t ca1 = cpu.r[11] != 0 ? 1u : 0u;
        CHECKX(cpu.r[12], cpu.r[11] - 1u);
        CHECKX(cpu.r[14], (uint32_t)y + ca1 - 1u);
        /* subfic r16 = 5 - r17 (CA = r17 <= 5); subfze r18 = ~r19 + CA */
        uint32_t ca2 = (uint32_t)x <= 5u ? 1u : 0u;
        CHECKX(cpu.r[16], 5u - (uint32_t)x);
        uint64_t sz = (uint64_t)(uint32_t)~(uint32_t)(y >> 13) + ca2;
        CHECKX(cpu.r[18], (uint32_t)sz);
        CHECKX((cpu.xer >> 29) & 1, sz >> 32);
        int64_t p = (int64_t)(int32_t)x * (int32_t)y;
        CHECKX(cpu.r[20], (uint32_t)p);
        CHECKX(cpu.r[23], (uint32_t)((uint64_t)p >> 32));
        CHECKX(cpu.r[24], (uint32_t)(((uint64_t)(uint32_t)x * (uint32_t)y) >> 32));
        CHECKX(cpu.r[25], (uint32_t)((int32_t)x * -3));
        CHECKX(cpu.r[26], 0u - (uint32_t)x);
    }

    /* OV, SO pegajoso, CR0 y mcrxr */
    fn = asm_fn("addo. r5, r3, r4\n mfxer r6\n mfcr r7\n add. r8, r4, r4\n mfcr r9\n mcrxr cr2\n mfxer r10\n"
                " mfcr r11\n subfo r12, r4, r3\n mfxer r14\n blr");
    reset(fn);
    cpu.r[3] = 0x7FFFFFFF, cpu.r[4] = 1;
    HookLog h = {0};
    if (run_ok(&h)) {
        CHECKX(cpu.r[5], 0x80000000u);
        CHECKX(cpu.r[6] & 0xC0000000u, 0xC0000000u);
        CHECKX(cpu.r[7] >> 28, 0x9u); /* LT | SO */
        CHECKX(cpu.r[9] >> 28, 0x5u); /* GT | SO (SO pegajoso) */
        CHECKX(cpu.r[10] & 0xE0000000u, 0u);
        CHECKX((cpu.r[11] >> 20) & 0xF, 0xCu); /* cr2 = SO OV CA de antes */
        CHECKX(cpu.r[12], 0x7FFFFFFEu);        /* sin desbordamiento: OV = 0 */
        CHECKX(cpu.r[14] & 0x40000000u, 0u);
    }
}

static void t_div(void) {
    uint32_t fn = asm_fn("divw r5, r3, r4\n divwu r6, r3, r4\n li r0, 0\n mtxer r0\n divwo. r7, r3, r4\n"
                         " mfxer r8\n divwuo r9, r3, r4\n mfxer r10\n blr");
    static const struct { uint32_t a, b, q, qu; int ov, ovu; } T[] = {
        {7, (uint32_t)-2, (uint32_t)-3, 0, 0, 0},
        {(uint32_t)-7, 2, (uint32_t)-3, 0x7FFFFFFCu, 0, 0},
        {5, 0, 0, 0, 1, 1},
        {(uint32_t)-5, 0, 0xFFFFFFFFu, 0, 1, 1},
        {0x80000000u, 0xFFFFFFFFu, 0xFFFFFFFFu, 0, 1, 0},
        {0xFFFFFFFFu, 2, 0, 0x7FFFFFFFu, 0, 0},
        {100, 7, 14, 14, 0, 0},
    };
    for (unsigned i = 0; i < sizeof T / sizeof T[0]; i++) {
        reset(fn);
        cpu.r[3] = T[i].a, cpu.r[4] = T[i].b;
        HookLog h = {0};
        if (!run_ok(&h)) {
            fails++;
            continue;
        }
        CHECKX(cpu.r[5], T[i].q);
        CHECKX(cpu.r[6], T[i].qu);
        CHECKX(cpu.r[7], T[i].q);
        CHECKX((cpu.r[8] >> 30) & 1, (uint32_t)T[i].ov);
        CHECKX(cpu.r[9], T[i].qu);
        CHECKX((cpu.r[10] >> 30) & 1, (uint32_t)T[i].ovu);
        CHECKX((cpu.r[10] >> 31) & 1, (uint32_t)(T[i].ov | T[i].ovu)); /* SO pegajoso */
    }
}

static void t_rot(void) {
    uint32_t fn = asm_fn("rlwinm r5, r3, 8, 24, 31\n rlwinm r6, r3, 0, 28, 3\n rlwimi r7, r3, 16, 8, 15\n"
                         " rlwnm r8, r3, r4, 0, 31\n slw r9, r3, r4\n srw r10, r3, r4\n sraw r11, r3, r4\n"
                         " mfxer r12\n srawi r14, r3, 4\n mfxer r15\n cntlzw r16, r3\n extsb r17, r3\n"
                         " extsh r18, r3\n rlwinm. r19, r3, 0, 0, 0\n mfcr r20\n blr");
    static const struct { uint32_t r3, r4, r5, r6, r7, r8, r9, r10, r11, ca, r14, ca2, r16, r17, r18; } T[] = {
        {0x812345E7u, 4, 0x81, 0x80000007u, 0x11E73344u, 0x12345E78u, 0x12345E70u, 0x0812345Eu, 0xF812345Eu, 1,
         0xF812345Eu, 1, 0, 0xFFFFFFE7u, 0x45E7u},
        {0x812345E7u, 36, 0x81, 0x80000007u, 0x11E73344u, 0x12345E78u, 0, 0, 0xFFFFFFFFu, 1, 0xF812345Eu, 1, 0,
         0xFFFFFFE7u, 0x45E7u},
        {0x00000100u, 8, 0x00, 0x00000000u, 0x11003344u, 0x00010000u, 0x00010000u, 0x1u, 0x1u, 0, 0x10u, 0, 23, 0,
         0x100u},
    };
    for (unsigned i = 0; i < sizeof T / sizeof T[0]; i++) {
        reset(fn);
        cpu.r[3] = T[i].r3, cpu.r[4] = T[i].r4, cpu.r[7] = 0x11223344u;
        HookLog h = {0};
        if (!run_ok(&h)) {
            fails++;
            continue;
        }
        CHECKX(cpu.r[5], T[i].r5);
        CHECKX(cpu.r[6], T[i].r6);
        CHECKX(cpu.r[7], T[i].r7);
        CHECKX(cpu.r[8], T[i].r8);
        CHECKX(cpu.r[9], T[i].r9);
        CHECKX(cpu.r[10], T[i].r10);
        CHECKX(cpu.r[11], T[i].r11);
        CHECKX((cpu.r[12] >> 29) & 1, T[i].ca);
        CHECKX(cpu.r[14], T[i].r14);
        CHECKX((cpu.r[15] >> 29) & 1, T[i].ca2);
        CHECKX(cpu.r[16], T[i].r16);
        CHECKX(cpu.r[17], T[i].r17);
        CHECKX(cpu.r[18], T[i].r18);
        CHECKX(cpu.r[20] >> 28, (T[i].r3 & 0x80000000u) ? 0x8u : 0x2u); /* rlwinm.: CR0 */
    }
}

static void t_branch(void) {
    uint32_t fn = asm_fn("mtctr r3\n li r5, 0\n"
                         "1: mfctr r6\n add r5, r5, r6\n bdnz 1b\n"
                         " li r7, 1\n cmpw cr1, r4, r7\n cmplw cr2, r4, r7\n"
                         " cror 3, 4, 10\n crandc 0, 9, 6\n mfcr r8\n"
                         " li r9, 0\n blt cr1, 2f\n li r9, 1\n"
                         "2: bgt cr2, 3f\n li r9, 2\n"
                         "3: li r10, 0\n mtctr r3\n bdnzf 2, 4f\n li r10, 5\n"
                         "4: mfctr r11\n lis r12, 0x7000\n ori r12, r12, 0x0003\n mtcrf 0x81, r12\n mfcr r14\n"
                         " mcrf cr3, cr0\n crxor 1, 1, 1\n creqv 5, 5, 5\n mfcr r15\n"
                         " li r16, 3\n mtctr r16\n li r17, 0\n"
                         "5: addi r17, r17, 1\n cmpwi r17, 100\n bdnzt lt, 5b\n mfctr r18\n"
                         " cmpw r3, r3\n beqlr\n li r3, -1\n blr");
    reset(fn);
    cpu.r[3] = 10, cpu.r[4] = (uint32_t)-1;
    HookLog h = {0};
    if (!run_ok(&h)) {
        fails++;
        return;
    }
    CHECKX(cpu.r[5], 55u);
    CHECKX(cpu.r[6], 1u);
    CHECKX(cpu.r[8] & 0xFFF00000u, 0x98400000u); /* cr0 = LT|SO (cror/crandc), cr1 = LT, cr2 = GT */
    CHECKX(cpu.r[9], 0u);
    CHECKX(cpu.r[10], 0u);
    CHECKX(cpu.r[11], 9u);
    CHECKX(cpu.r[14], (0x98400000u & 0x0FFFFFF0u) | 0x70000003u); /* mtcrf 0x81: cr0 y cr7 */
    /* cr3 = cr0 (7); crxor 1 → gt de cr0 = 0 → cr0 = 3; creqv 5 → gt de cr1 = 1 → cr1 = 0xC */
    CHECKX(cpu.r[15] >> 16, 0x3C47u);
    CHECKX(cpu.r[17], 3u); /* bdnzt: sale al agotar CTR */
    CHECKX(cpu.r[18], 0u);
    CHECKX(cpu.r[3], 10u); /* beqlr */
    CHECK(h.calls == 0 && h.tails == 0);
}

static void t_mem(void) {
    static const uint8_t src[16] = {0x80, 0x01, 0x7F, 0x12, 0x34, 0x56, 0x78, 0x9A,
                                    0xAB, 0xCD, 0xEF, 0x01, 0x23, 0x45, 0x67, 0x89};
    memcpy(gmem_host(DATA_A), src, sizeof src);
    memset(gmem_host(OUT_A), 0xEE, 0x100);
    uint32_t fn = asm_fn("lhz r5, 0(r3)\n lha r6, 0(r3)\n lbz r7, 2(r3)\n lwzx r8, r3, r4\n lhbrx r9, 0, r3\n"
                         " lwbrx r10, 0, r3\n sth r5, 0(r11)\n stb r7, 2(r11)\n stwbrx r8, r4, r11\n"
                         " lswi r14, r3, 7\n stswi r14, r12, 7\n dcbz 0, r16\n fctiwz f2, f1\n stfiwx f2, 0, r17\n"
                         " lbzu r18, 3(r19)\n sthu r5, 0x30(r20)\n lhau r21, 0(r20)\n"
                         " addi r19, r3, 8\n lwzux r22, r19, r4\n blr");
    reset(fn);
    cpu.r[3] = DATA_A, cpu.r[4] = 4, cpu.r[11] = OUT_A, cpu.r[12] = OUT_A + 8, cpu.r[16] = OUT_A + 0x45;
    cpu.r[17] = OUT_A + 0x20, cpu.r[19] = DATA_A, cpu.r[20] = OUT_A;
    cpu.f[1].d = -7.9;
    HookLog h = {0};
    if (!run_ok(&h)) {
        fails++;
        return;
    }
    CHECKX(cpu.r[5], 0x8001u);
    CHECKX(cpu.r[6], 0xFFFF8001u);
    CHECKX(cpu.r[7], 0x7Fu);
    CHECKX(cpu.r[8], 0x3456789Au);
    CHECKX(cpu.r[9], 0x0180u);
    CHECKX(cpu.r[10], 0x127F0180u);
    CHECKX(rd16(OUT_A), 0x8001u);
    CHECKX(rd8(OUT_A + 2), 0x7Fu);
    CHECKX(rd8(OUT_A + 3), 0xEEu);
    CHECKX(rd32(OUT_A + 4), 0x9A785634u);
    CHECKX(cpu.r[14], 0x80017F12u);
    CHECKX(cpu.r[15], 0x34567800u);
    CHECK(memcmp(gmem_host(OUT_A + 8), src, 7) == 0);
    CHECKX(rd8(OUT_A + 15), 0xEEu);
    int z = 1;
    for (int i = 0; i < 32; i++) z &= rd8(OUT_A + 0x40 + i) == 0;
    CHECK(z);
    CHECKX(rd8(OUT_A + 0x3F), 0xEEu);
    CHECKX(rd8(OUT_A + 0x60), 0xEEu);
    CHECKX(rd32(OUT_A + 0x20), 0xFFFFFFF9u); /* fctiwz(-7.9) = -7 */
    CHECKX(cpu.r[18], 0x12u);
    CHECKX(cpu.r[19], DATA_A + 12); /* lwzux: rA = ea */
    CHECKX(cpu.r[22], 0x23456789u);
    CHECKX(cpu.r[20], OUT_A + 0x30); /* sthu */
    CHECKX(cpu.r[21], 0xFFFF8001u);

    /* lmw / stmw */
    for (int i = 0; i < 12; i++) wr32(DATA_A + 0x100 + 4 * i, 0xA0000000u + (uint32_t)i);
    fn = asm_fn("stmw r20, 0(r3)\n lmw r22, 0(r4)\n blr");
    reset(fn);
    for (int i = 20; i < 32; i++) cpu.r[i] = 0x5000u + (uint32_t)i;
    cpu.r[3] = OUT_A + 0x80, cpu.r[4] = DATA_A + 0x100;
    if (run_ok(&h)) {
        for (int i = 20; i < 32; i++) CHECKX(rd32(OUT_A + 0x80 + 4 * (uint32_t)(i - 20)), 0x5000u + (uint32_t)i);
        CHECKX(cpu.r[20], 0x5014u);
        CHECKX(cpu.r[21], 0x5015u);
        for (int i = 22; i < 32; i++) CHECKX(cpu.r[i], 0xA0000000u + (uint32_t)(i - 22));
    }

    /* mftb: determinista y creciente */
    fn = asm_fn("mftb r3\n nop\n nop\n mftb r4\n mftbu r5\n blr");
    reset(fn);
    if (run_ok(&h)) {
        CHECKX(cpu.r[4] - cpu.r[3], 3u);
        CHECKX(cpu.r[5], 0u);
    }
}

/* ---- coma flotante ---- */
static void t_i2f(void) {
    /* idioma de MWCC para (float)(s32)x: 0x43300000:(x ^ 0x80000000) - 0x4330000080000000 */
    wr32(DATA_A + 0x200, 0x43300000u);
    wr32(DATA_A + 0x204, 0x80000000u);
    uint32_t fn = asm_fn("stwu r1, -0x20(r1)\n lis r0, 0x4330\n stw r0, 8(r1)\n xoris r3, r3, 0x8000\n"
                         " stw r3, 0xC(r1)\n lfd f1, 8(r1)\n lfd f2, 0(r4)\n fsub f1, f1, f2\n frsp f1, f1\n"
                         " stfs f1, 0x10(r1)\n lwz r3, 0x10(r1)\n addi r1, r1, 0x20\n blr");
    static const int32_t V[] = {0, -5, 1, 123456789, 0x7FFFFFFF, (int32_t)0x80000000, 16777217, -16777219};
    for (unsigned i = 0; i < sizeof V / sizeof V[0]; i++) {
        reset(fn);
        cpu.r[3] = (uint32_t)V[i], cpu.r[4] = DATA_A + 0x200;
        HookLog h = {0};
        if (!run_ok(&h)) {
            fails++;
            continue;
        }
        CHECKX(cpu.r[3], fbits((float)V[i]));
        CHECKX(dbits(cpu.f[1].d), dbits((double)(float)V[i]));
        CHECKX(dbits(cpu.ps1[1]), dbits(cpu.f[1].d)); /* frsp: ps1 = ps0 */
        CHECKX(cpu.r[1], STACK_TOP);
    }
}

static void t_fctiwz(void) {
    uint32_t fn = asm_fn("stwu r1, -0x20(r1)\n fctiwz f2, f1\n stfd f2, 8(r1)\n lwz r3, 0xC(r1)\n lwz r4, 8(r1)\n"
                         " fctiw f3, f1\n stfd f3, 0x10(r1)\n lwz r5, 0x14(r1)\n lwz r6, 0x10(r1)\n"
                         " addi r1, r1, 0x20\n blr");
    static const struct { double x; uint32_t z, zhi, n, nhi; } T[] = {
        {-3.7, (uint32_t)-3, 0xFFF80000u, (uint32_t)-4, 0xFFF80000u},
        {2.5, 2, 0xFFF80000u, 2, 0xFFF80000u},
        {3.5, 3, 0xFFF80000u, 4, 0xFFF80000u},
        {1e10, 0x7FFFFFFFu, 0xFFF80000u, 0x7FFFFFFFu, 0xFFF80000u},
        {-1e10, 0x80000000u, 0xFFF80000u, 0x80000000u, 0xFFF80000u},
        {2147483647.9, 0x7FFFFFFFu, 0xFFF80000u, 0x7FFFFFFFu, 0xFFF80000u},
        {-0.5, 0, 0xFFF80001u, 0, 0xFFF80001u},
        {0.0, 0, 0xFFF80000u, 0, 0xFFF80000u},
    };
    for (unsigned i = 0; i < sizeof T / sizeof T[0] + 1; i++) {
        reset(fn);
        int isn = i == sizeof T / sizeof T[0];
        cpu.f[1].d = isn ? dnan() : T[i].x;
        HookLog h = {0};
        if (!run_ok(&h)) {
            fails++;
            continue;
        }
        if (isn) {
            CHECKX(cpu.r[3], 0x80000000u);
            CHECKX(cpu.r[5], 0x80000000u);
            continue;
        }
        CHECKX(cpu.r[3], T[i].z);
        CHECKX(cpu.r[3], (uint32_t)PPC_FCTIWZ(T[i].x));
        CHECKX(cpu.r[4], T[i].zhi);
        CHECKX(cpu.r[5], T[i].n);
        CHECKX(cpu.r[6], T[i].nhi);
    }
}

static void t_fsingle(void) {
    uint32_t fn = asm_fn("fmadds f4, f1, f2, f3\n fmuls f5, f1, f2\n fadds f6, f1, f3\n fdivs f7, f1, f2\n"
                         " fres f8, f2\n frsqrte f9, f2\n fnmsubs f10, f1, f2, f3\n fsel f11, f1, f2, f3\n"
                         " fmadd f12, f1, f2, f3\n fneg f13, f1\n fabs f14, f13\n fnabs f15, f1\n fmr f16, f1\n"
                         " fsubs f17, f1, f3\n fmsubs f18, f1, f2, f3\n fnmadds f19, f1, f2, f3\n fmul f20, f1, f2\n"
                         " fadd f21, f1, f3\n fsub f22, f3, f3\n fdiv f23, f1, f2\n fnmadd f24, f1, f2, f3\n"
                         " fmsub f25, f1, f2, f3\n fnmsub f26, f1, f2, f3\n blr");
    /* fusionado: 3 * (1/3)f - 1 = 2^-25 exacto (con fmuls + fadds saldría 0) */
    static const double V[][3] = {
        {3.0, 0.3333333432674408, -1.0},
        {1.5, -2.25, 0.125},
        {1e30, 1e10, -3.0},
        {-0.0, 4.0, 1.0},
        {1.0000001192092896, 0.9999999403953552, -1.0},
        {0.1, 0.7, 0.2}, /* dobles no representables en simple: Force25Bit y doble redondeo */
    };
    for (unsigned i = 0; i < sizeof V / sizeof V[0]; i++) {
        double a = V[i][0], c = V[i][1], b = V[i][2];
        reset(fn);
        cpu.f[1].d = a, cpu.f[2].d = c, cpu.f[3].d = b;
        HookLog h = {0};
        if (!run_ok(&h)) {
            fails++;
            continue;
        }
        if (i == 0) CHECKX(dbits(cpu.f[4].d), dbits(ldexp(1.0, -25)));
        CHECKX(dbits(cpu.f[4].d), dbits((double)PPC_FMADDS(a, c, b)));
        CHECKX(dbits(cpu.f[5].d), dbits((double)PPC_FMULS(a, c)));
        CHECKX(dbits(cpu.f[6].d), dbits((double)PPC_FRSP(a + b)));
        CHECKX(dbits(cpu.f[7].d), dbits((double)PPC_FRSP(a / c)));
        CHECKX(dbits(cpu.f[8].d), dbits((double)PPC_FRES(c)));
        CHECKX(dbits(cpu.f[9].d), dbits(PPC_FRSQRTE(c)));
        CHECKX(dbits(cpu.f[10].d), dbits((double)PPC_FNMSUBS(a, c, b)));
        CHECKX(dbits(cpu.f[11].d), dbits(PPC_FSEL(a, c, b)));
        CHECKX(dbits(cpu.f[12].d), dbits(PPC_FMADD(a, c, b)));
        CHECKX(dbits(cpu.f[13].d), dbits(a) ^ 0x8000000000000000ull);
        CHECKX(dbits(cpu.f[14].d), dbits(a) & ~0x8000000000000000ull);
        CHECKX(dbits(cpu.f[15].d), dbits(a) | 0x8000000000000000ull);
        CHECKX(dbits(cpu.f[16].d), dbits(a));
        CHECKX(dbits(cpu.f[17].d), dbits((double)PPC_FRSP(a - b)));
        CHECKX(dbits(cpu.f[18].d), dbits((double)PPC_FMSUBS(a, c, b)));
        CHECKX(dbits(cpu.f[19].d), dbits((double)PPC_FNMADDS(a, c, b)));
        CHECKX(dbits(cpu.f[20].d), dbits(a * c));
        CHECKX(dbits(cpu.f[21].d), dbits(a + b));
        CHECKX(dbits(cpu.f[22].d), dbits(0.0));
        CHECKX(dbits(cpu.f[23].d), dbits(a / c));
        CHECKX(dbits(cpu.f[24].d), dbits(-PPC_FMADD(a, c, b)));
        CHECKX(dbits(cpu.f[25].d), dbits(PPC_FMSUB(a, c, b)));
        CHECKX(dbits(cpu.f[26].d), dbits(-PPC_FMSUB(a, c, b)));
        /* simples (y fres): ps1 = ps0; dobles, fsel, frsqrte, fmr…: ps1 intacto */
        for (int r = 4; r <= 8; r++) CHECKX(dbits(cpu.ps1[r]), dbits(cpu.f[r].d));
        for (int r = 17; r <= 19; r++) CHECKX(dbits(cpu.ps1[r]), dbits(cpu.f[r].d));
        CHECKX(dbits(cpu.ps1[10]), dbits(cpu.f[10].d));
        for (int r = 11; r <= 16; r++) CHECK(cpu.ps1[r] == 777.0);
        CHECK(cpu.ps1[9] == 777.0 && cpu.ps1[20] == 777.0 && cpu.ps1[26] == 777.0);
    }
    /* NaN: el generado es el de PPC (positivo); un NaN de entrada se propaga silenciado */
    reset(fn);
    cpu.f[1].d = INFINITY, cpu.f[2].d = 0.0, cpu.f[3].d = -INFINITY;
    HookLog h = {0};
    if (run_ok(&h)) {
        CHECKX(dbits(cpu.f[21].d), 0x7FF8000000000000ull); /* inf + -inf */
        CHECKX(dbits(cpu.f[20].d), 0x7FF8000000000000ull); /* inf * 0 */
        CHECKX(dbits(cpu.f[6].d), 0x7FF8000000000000ull);
    }
    reset(fn);
    cpu.f[1].u = 0x7FF0000000000123ull, cpu.f[2].d = 1.0, cpu.f[3].u = 0xFFF8000000000456ull; /* sNaN, qNaN */
    if (run_ok(&h)) {
        CHECKX(dbits(cpu.f[21].d), 0x7FF8000000000123ull); /* primer NaN (frA) silenciado */
        CHECKX(dbits(cpu.f[22].d), 0xFFF8000000000456ull);
    }
}

static void t_fcmp(void) {
    uint32_t fn = asm_fn("stwu r1, -0x20(r1)\n fcmpu cr0, f1, f2\n mfcr r3\n fcmpu cr3, f1, f1\n mfcr r4\n"
                         " li r5, 0\n bun cr0, 1f\n li r5, 1\n"
                         "1: fcmpo cr1, f2, f3\n mfcr r6\n mffs f4\n stfd f4, 8(r1)\n lwz r7, 0xC(r1)\n"
                         " lwz r8, 8(r1)\n fcmpu cr7, f3, f2\n mfcr r9\n fcmpu cr6, f2, f2\n mfcr r10\n"
                         " mtfsfi 7, 1\n mffs f5\n stfd f5, 0x10(r1)\n lwz r11, 0x14(r1)\n mtfsb1 31\n mtfsb0 31\n"
                         " mffs f6\n stfd f6, 0x10(r1)\n lwz r12, 0x14(r1)\n"
                         " li r14, 0\n stw r14, 0x18(r1)\n lfd f7, 0x10(r1)\n mtfsf 0xFF, f7\n"
                         " addi r1, r1, 0x20\n blr");
    int ni0 = PPC_GET_NI();
    PPC_SET_NI(0);
    reset(fn);
    cpu.f[1].d = dnan(), cpu.f[2].d = 1.0, cpu.f[3].d = 2.0;
    HookLog h = {0};
    if (!run_ok(&h)) {
        fails++;
        return;
    }
    CHECKX(cpu.r[3] >> 28, 1u);          /* FU */
    CHECKX((cpu.r[4] >> 16) & 0xF, 1u);  /* NaN frente a sí mismo */
    CHECKX(cpu.r[5], 0u);                /* bun tomado */
    CHECKX((cpu.r[6] >> 24) & 0xF, 8u);  /* 1 < 2: FL */
    CHECKX(cpu.r[7] & 0xF000u, 0x8000u); /* FPSCR.FPCC = FL */
    CHECKX(cpu.r[8], 0xFFF80000u);       /* mffs: altos 0xFFF80000 */
    CHECKX(cpu.r[9] & 0xF, 4u);          /* 2 > 1: FG */
    CHECKX((cpu.r[10] >> 4) & 0xF, 2u);  /* FE */
    CHECKX(cpu.r[11] & 0xF, 1u);         /* mtfsfi 7, 1: RN = 1 */
    CHECKX(cpu.r[12] & 0xF, 0u);         /* mtfsb1 31 + mtfsb0 31 */
    CHECK(PPC_GET_NI() == 0);
    /* FPSCR.NI ≡ modo NI del port (RKO 22/10/26 16:01 — T7.1: gos_fp_ni, antes MXCSR.FTZ): mtfsb1 29 lo activa en el
     * proceso y mffs lo lee de ahí */
    fn = asm_fn("stwu r1, -0x20(r1)\n mtfsb1 29\n mffs f1\n stfd f1, 8(r1)\n lwz r3, 0xC(r1)\n addi r1, r1, 0x20\n blr");
    reset(fn);
    if (run_ok(&h)) {
        CHECK(PPC_GET_NI() == 1);
        CHECKX(cpu.r[3] & 4u, 4u);
    }
    fn = asm_fn("mtfsb0 29\n blr");
    reset(fn);
    if (run_ok(&h)) CHECK(PPC_GET_NI() == 0);
    PPC_SET_NI(ni0);
}

/* ---- paired singles ---- */
static void t_ps(void) {
    wr32(DATA_A + 0x300, 0x20300000u); /* u8: 32, 48 */
    wrf(DATA_A + 0x310, 0.5f);
    wrf(DATA_A + 0x314, -1.25f);
    wrf(DATA_A + 0x318, 9.0f);
    memset(gmem_host(OUT_A + 0x100), 0xEE, 0x20);
    uint32_t fn = asm_fn("lis r8, 0x0404\n ori r8, r8, 0x0807\n mtspr 914, r8\n mfspr r9, 914\n"
                         " psq_l f1, 0(r3), 0, 2\n psq_l f2, 0(r4), 0, 0\n ps_add f3, f1, f2\n"
                         " ps_madd f4, f1, f2, f3\n ps_merge10 f5, f4, f3\n ps_sum0 f6, f1, f2, f3\n"
                         " ps_muls1 f7, f1, f2\n psq_st f5, 0(r5), 0, 2\n psq_st f6, 4(r5), 1, 0\n"
                         " psq_l f8, 8(r4), 1, 0\n ps_sel f9, f2, f1, f3\n ps_cmpo0 cr1, f1, f2\n mfcr r6\n"
                         " li r7, 0\n psq_lx f10, r3, r7, 0, 2\n ps_merge01 f11, f1, f2\n ps_neg f12, f2\n"
                         " ps_abs f13, f12\n ps_mr f14, f2\n ps_res f15, f1\n ps_sub f16, f1, f2\n ps_mul f17, f1, f2\n"
                         " ps_msub f18, f1, f2, f3\n ps_nmadd f19, f1, f2, f3\n ps_div f20, f1, f2\n"
                         " ps_merge00 f21, f1, f2\n ps_merge11 f22, f1, f2\n ps_sum1 f23, f1, f2, f3\n"
                         " ps_madds0 f24, f1, f2, f3\n ps_muls0 f25, f1, f2\n addi r10, r5, 0x10\n"
                         " psq_stu f3, 8(r10), 0, 0\n ps_cmpu1 cr2, f2, f1\n mfcr r11\n blr");
    reset(fn);
    cpu.r[3] = DATA_A + 0x300, cpu.r[4] = DATA_A + 0x310, cpu.r[5] = OUT_A + 0x100;
    HookLog h = {0};
    if (!run_ok(&h)) {
        fails++;
        return;
    }
    CHECKX(cpu.r[9], 0x04040807u);
    CHECK(cpu.f[1].d == 2.0 && cpu.ps1[1] == 3.0);
    CHECK(cpu.f[3].d == 2.5 && cpu.ps1[3] == 1.75);
    CHECK(cpu.f[4].d == 3.5 && cpu.ps1[4] == -2.0);
    CHECK(cpu.f[5].d == -2.0 && cpu.ps1[5] == 2.5);
    CHECK(cpu.f[6].d == 3.75 && cpu.ps1[6] == -1.25); /* ps_sum0 frD, frA, frC, frB: (a0 + b1, c1) */
    CHECK(cpu.f[7].d == -2.5 && cpu.ps1[7] == -3.75);
    CHECKX(rd16(OUT_A + 0x100), 0xFE00u); /* -2.0 * 256 */
    CHECKX(rd16(OUT_A + 0x102), 0x0280u); /* 2.5 * 256 */
    CHECKX(rd32(OUT_A + 0x104), fbits(3.75f));
    CHECKX(rd32(OUT_A + 0x108), 0xEEEEEEEEu);
    CHECK(cpu.f[8].d == 9.0 && cpu.ps1[8] == 1.0);
    CHECK(cpu.f[9].d == 2.0 && cpu.ps1[9] == 1.75);
    CHECKX((cpu.r[6] >> 24) & 0xF, 4u); /* 2 > 0.5 */
    CHECK(cpu.f[10].d == 2.0 && cpu.ps1[10] == 3.0);
    CHECK(cpu.f[11].d == 2.0 && cpu.ps1[11] == -1.25);
    CHECK(cpu.f[12].d == -0.5 && cpu.ps1[12] == 1.25);
    CHECK(cpu.f[13].d == 0.5 && cpu.ps1[13] == 1.25);
    CHECK(cpu.f[14].d == 0.5 && cpu.ps1[14] == -1.25);
    CHECKX(dbits(cpu.f[15].d), dbits((double)PPC_FRES(2.0)));
    CHECKX(dbits(cpu.ps1[15]), dbits((double)PPC_FRES(3.0)));
    CHECK(cpu.f[16].d == 1.5 && cpu.ps1[16] == 4.25);
    CHECK(cpu.f[17].d == 1.0 && cpu.ps1[17] == -3.75);
    CHECK(cpu.f[18].d == 1.0 - 2.5 && cpu.ps1[18] == -3.75 - 1.75);
    CHECK(cpu.f[19].d == -(1.0 + 2.5) && cpu.ps1[19] == -(-3.75 + 1.75));
    CHECK(cpu.f[20].d == 4.0 && cpu.ps1[20] == (double)(3.0f / -1.25f));
    CHECK(cpu.f[21].d == 2.0 && cpu.ps1[21] == 0.5);
    CHECK(cpu.f[22].d == 3.0 && cpu.ps1[22] == -1.25);
    CHECK(cpu.f[23].d == 0.5 && cpu.ps1[23] == 3.75); /* ps_sum1: (c0, a0 + b1) */
    CHECK(cpu.f[24].d == 2.0 * 0.5 + 2.5 && cpu.ps1[24] == 3.0 * 0.5 + 1.75);
    CHECK(cpu.f[25].d == 1.0 && cpu.ps1[25] == 1.5);
    CHECKX(cpu.r[10], OUT_A + 0x118);
    CHECKX(rd32(OUT_A + 0x118), fbits(2.5f));
    CHECKX(rd32(OUT_A + 0x11C), fbits(1.75f));
    CHECKX((cpu.r[11] >> 20) & 0xF, 8u); /* ps_cmpu1: -1.25 < 3 */
}

/* ---- funciones reales del DOL ---- */
static void t_dol_mem(void) {
    static const char s[] = "Hola, Gekko!";
    memcpy(gmem_host(DATA_A + 0x400), s, sizeof s);
    uint8_t cov[0x1C / 4] = {0};
    reset(A_STRLEN);
    cpu.r[3] = DATA_A + 0x400;
    cpu.cov = cov, cpu.cov_lo = A_STRLEN, cpu.cov_hi = A_STRLEN + 0x1C;
    HookLog h = {0};
    if (run_ok(&h)) {
        CHECKX(cpu.r[3], (uint32_t)strlen(s));
        CHECK(h.calls == 0 && h.tails == 0);
        int all = 1;
        for (unsigned i = 0; i < sizeof cov; i++) all &= cov[i] == 1;
        CHECK(all);
        CHECKX(cpu.steps, 3u + 4u * (strlen(s) + 1)); /* 2 + 4 por byte (contando el 0) + blr */
    }

    /* memset: llama a __fill_mem (FOLLOW, pila sombra) */
    memset(gmem_host(OUT_A), 0x11, 0x200);
    reset(A_MEMSET);
    cpu.r[3] = OUT_A + 0x13, cpu.r[4] = 0x1AB, cpu.r[5] = 150;
    memset(&h, 0, sizeof h);
    if (run_ok(&h)) {
        CHECKX(cpu.r[3], OUT_A + 0x13);
        int ok = 1;
        for (uint32_t i = 0; i < 0x200; i++) ok &= rd8(OUT_A + i) == ((i >= 0x13 && i < 0x13 + 150) ? 0xAB : 0x11);
        CHECK(ok);
        CHECK(h.calls == 1 && h.last_call == A_FILLMEM && h.depth_at_call[0] == 0);
        CHECKX(cpu.depth, 0);
        CHECKX(cpu.r[1], STACK_TOP);
    }

    /* memcpy (hacia delante y hacia atrás): b incondicional dentro de la función → gancho con tail = 1 */
    for (int dir = 0; dir < 2; dir++) {
        for (uint32_t i = 0; i < 0x200; i++) *(uint8_t*)gmem_host(OUT_A + i) = (uint8_t)(i * 7 + 3);
        uint8_t ref[0x200];
        memcpy(ref, gmem_host(OUT_A), sizeof ref);
        uint32_t dst = dir ? OUT_A + 0x40 : OUT_A + 0x10, srcp = dir ? OUT_A + 0x10 : OUT_A + 0x40;
        memmove(ref + (dst - OUT_A), ref + (srcp - OUT_A), 77);
        reset(A_MEMCPY);
        cpu.r[3] = dst, cpu.r[4] = srcp, cpu.r[5] = 77;
        memset(&h, 0, sizeof h);
        if (run_ok(&h)) {
            CHECK(memcmp(gmem_host(OUT_A), ref, sizeof ref) == 0);
            CHECKX(cpu.r[3], dst);
            CHECK(h.tails >= 1 && h.last_tail > A_MEMCPY && h.last_tail < A_MEMCPY + 0x50);
        }
    }
}

static double now_s(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + ts.tv_nsec * 1e-9;
}

static void t_dol_runtime(void) {
    uint64_t seed = 42, maxsteps = 0, total = 0;
    int bad = 0;
    double t0 = now_s();
    for (int it = 0; it < 3000; it++) {
        seed = seed * 6364136223846793005ull + 1442695040888963407ull;
        int64_t a = (int64_t)seed;
        seed = seed * 6364136223846793005ull + 1442695040888963407ull;
        int64_t b = (int64_t)seed >> (seed & 63);
        if (it % 3 == 1) a >>= (seed >> 8) & 63;
        if (b == 0 || (a == INT64_MIN && b == -1)) continue;
        for (int k = 0; k < 3; k++) {
            uint32_t f = k == 0 ? A_DIV2I : k == 1 ? A_DIV2U : A_MOD2I;
            reset(f);
            cpu.r[3] = (uint32_t)((uint64_t)a >> 32), cpu.r[4] = (uint32_t)a;
            cpu.r[5] = (uint32_t)((uint64_t)b >> 32), cpu.r[6] = (uint32_t)b;
            HookLog h = {0};
            if (!run_ok(&h)) {
                bad++;
                break;
            }
            uint64_t got = ((uint64_t)cpu.r[3] << 32) | cpu.r[4];
            uint64_t exp = k == 0 ? (uint64_t)(a / b) : k == 1 ? (uint64_t)a / (uint64_t)b : (uint64_t)(a % b);
            if (got != exp) {
                if (bad < 5)
                    fprintf(stderr, "FALLO runtime %d: %lld, %lld → 0x%llX, esperado 0x%llX\n", k, (long long)a,
                            (long long)b, (unsigned long long)got, (unsigned long long)exp);
                bad++;
            }
            if (cpu.steps > maxsteps) maxsteps = cpu.steps;
            total += cpu.steps;
        }
    }
    double dt = now_s() - t0;
    checks++;
    if (bad) fails++;
    printf("  __div2i/__div2u/__mod2i: %s (máx. %llu instrucciones por llamada; %.1f M instr/s con reset)\n",
           bad ? "FALLAN" : "OK", (unsigned long long)maxsteps, (double)total / dt * 1e-6);

    static const double V[] = {-1.0, 0.0, 0.5, 1.5, 2147483647.0, 2147483648.0, 3000000000.5, 4294967295.0,
                               4294967296.0, 1e20, -0.0};
    for (unsigned i = 0; i <= sizeof V / sizeof V[0]; i++) {
        double x = i < sizeof V / sizeof V[0] ? V[i] : dnan();
        reset(A_FP2U);
        cpu.f[1].d = x;
        HookLog h = {0};
        if (!run_ok(&h)) {
            fails++;
            continue;
        }
        /* NaN: el asm devuelve 0xFFFFFFFF (fcmpu no ordenado → bge cr6 tomado); PPC_FP2U de ppcfp.h da 0 */
        if (isnan(x)) {
            CHECKX(cpu.r[3], 0xFFFFFFFFu);
            if (PPC_FP2U(x) != 0xFFFFFFFFu)
                printf("  AVISO: PPC_FP2U(NaN) = 0x%X, pero __cvt_fp2unsigned del DOL da 0x%X\n", PPC_FP2U(x), cpu.r[3]);
        } else {
            CHECKX(cpu.r[3], PPC_FP2U(x));
        }
    }
}

/* espejo en C de sqrt (MSL math_ppc.c): 3 Newton-Raphson dobles sobre frsqrte, frsp y vuelta por la pila */
static double sqrt_ref(double x) {
    double zero = (double)rdf(0x8027BD78u), half = rdd(0x8027BD80u), three = rdd(0x8027BD88u);
    if (!(x > zero)) return x;
    double g = PPC_FRSQRTE(x), f0, f2;
    for (int i = 0; i < 3; i++) {
        f0 = g * g;
        f2 = half * g;
        f0 = -PPC_FMSUB(x, f0, three);
        g = f2 * f0;
    }
    return (double)PPC_FRSP(x * g);
}
/* espejo de PSVECMag */
static float vecmag_ref(float x, float y, float z) {
    double half = (double)rdf(0x8027B708u), three = (double)rdf(0x8027B70Cu);
    double xx = PPC_FMULS(x, x), yy = PPC_FMULS(y, y);
    double s = PPC_FMADDS(z, z, xx);
    s = (double)PPC_FRSP(s + yy);
    if (s == 0.0) return 0.0f;
    double g = PPC_FRSQRTE(s);
    double f2 = PPC_FMULS(g, g), f0 = PPC_FMULS(g, half);
    f2 = PPC_FNMSUBS(f2, s, three);
    f0 = PPC_FMULS(f2, f0);
    return PPC_FMULS(s, f0);
}

static void t_dol_fp(void) {
    static const double X[] = {2.0, 0.25, 10.0, 12345.678, 1e-3, 3.0e8, 0.0, -4.0, 1.0 / 3.0};
    for (unsigned i = 0; i < sizeof X / sizeof X[0]; i++) {
        reset(A_SQRT);
        cpu.f[1].d = X[i];
        HookLog h = {0};
        if (!run_ok(&h)) {
            fails++;
            continue;
        }
        CHECKX(dbits(cpu.f[1].d), dbits(sqrt_ref(X[i])));
        if (X[i] > 0) CHECK(fabs(cpu.f[1].d - sqrt(X[i])) <= sqrt(X[i]) * 1.2e-7);
    }

    static const float Vm[][3] = {{3, 4, 12}, {1, 1, 1}, {0, 0, 0}, {-2.5f, 0.125f, 7}, {1e-3f, 2e-3f, -3e-3f}};
    for (unsigned i = 0; i < sizeof Vm / sizeof Vm[0]; i++) {
        for (int k = 0; k < 3; k++) wrf(DATA_A + 0x500 + 4 * (uint32_t)k, Vm[i][k]);
        reset(A_PSVECMAG);
        cpu.r[3] = DATA_A + 0x500;
        HookLog h = {0};
        if (!run_ok(&h)) {
            fails++;
            continue;
        }
        float ref = vecmag_ref(Vm[i][0], Vm[i][1], Vm[i][2]);
        CHECKX(dbits(cpu.f[1].d), dbits((double)ref));
        float m = sqrtf(Vm[i][0] * Vm[i][0] + Vm[i][1] * Vm[i][1] + Vm[i][2] * Vm[i][2]);
        CHECK(fabsf((float)cpu.f[1].d - m) <= m * 1e-5f);
    }

    /* PSVECAdd: exacto frente a sumas float */
    static const float A[3] = {1.5f, -2.25f, 1e20f}, B[3] = {0.1f, 3.0f, -1e20f};
    for (int k = 0; k < 3; k++) wrf(DATA_A + 0x520 + 4 * (uint32_t)k, A[k]), wrf(DATA_A + 0x530 + 4 * (uint32_t)k, B[k]);
    reset(A_PSVECADD);
    cpu.r[3] = DATA_A + 0x520, cpu.r[4] = DATA_A + 0x530, cpu.r[5] = OUT_A + 0x180;
    HookLog h = {0};
    if (run_ok(&h))
        for (int k = 0; k < 3; k++) CHECKX(rd32(OUT_A + 0x180 + 4 * (uint32_t)k), fbits(A[k] + B[k]));

    /* PSMTXConcat: frente a un producto de matrices 3x4 en doble (tolerancia) y registros preservados */
    float m1[12], m2[12];
    for (int k = 0; k < 12; k++) {
        m1[k] = (float)(k + 1) * 0.5f - 2.0f;
        m2[k] = (float)((k * 5) % 7) - 1.5f;
        wrf(DATA_A + 0x600 + 4 * (uint32_t)k, m1[k]);
        wrf(DATA_A + 0x640 + 4 * (uint32_t)k, m2[k]);
    }
    reset(A_PSMTXCONCAT);
    cpu.r[3] = DATA_A + 0x600, cpu.r[4] = DATA_A + 0x640, cpu.r[5] = OUT_A + 0x1C0;
    cpu.f[14].d = 14.0, cpu.f[15].d = 15.0, cpu.f[31].d = 31.0;
    if (run_ok(&h)) {
        int ok = 1;
        for (int r = 0; r < 3; r++)
            for (int col = 0; col < 4; col++) {
                double e = (col == 3) ? m1[r * 4 + 3] : 0.0;
                for (int k = 0; k < 3; k++) e += (double)m1[r * 4 + k] * m2[k * 4 + col];
                double g = rdf(OUT_A + 0x1C0 + 4 * (uint32_t)(r * 4 + col));
                if (fabs(g - e) > 1e-4 * (1 + fabs(e))) {
                    fprintf(stderr, "  PSMTXConcat [%d][%d] = %g, esperado %g\n", r, col, g, e);
                    ok = 0;
                }
            }
        CHECK(ok);
        CHECK(cpu.f[14].d == 14.0 && cpu.f[15].d == 15.0 && cpu.f[31].d == 31.0);
        CHECKX(cpu.r[1], STACK_TOP);
    }

    /* OSDisableInterrupts / OSRestoreInterrupts: MSR ficticio (EE activo al empezar) */
    reset(A_OSDISABLE);
    if (run_ok(&h)) CHECKX(cpu.r[3], 1u);
    reset(A_OSDISABLE);
    if (run_ok(&h)) CHECKX(cpu.r[3], 0u);
    reset(A_OSRESTORE);
    cpu.r[3] = 1;
    if (run_ok(&h)) CHECKX(cpu.r[3], 0u); /* devuelve el EE anterior (0) */
    reset(A_OSDISABLE);
    if (run_ok(&h)) CHECKX(cpu.r[3], 1u);
    reset(A_OSRESTORE);
    cpu.r[3] = 1;
    run_ok(&h);
}

/* ---- ganchos ---- */
static void t_hooks(void) {
    static const char s[] = "hola";
    memcpy(gmem_host(DATA_A + 0x700), s, sizeof s);
    const char* prolog = "mflr r0\n stw r0, 4(r1)\n stwu r1, -16(r1)\n";
    const char* epilog = " addi r3, r3, 100\n lwz r0, 20(r1)\n addi r1, r1, 16\n mtlr r0\n blr";
    char src[1024];
    snprintf(src, sizeof src, "%s bl strlen\n%s", prolog, epilog);
    uint32_t f_bl = asm_fn(src);
    snprintf(src, sizeof src, "%s lis r12, strlen@ha\n addi r12, r12, strlen@l\n mtctr r12\n bctrl\n%s", prolog,
             epilog);
    uint32_t f_bctrl = asm_fn(src);
    uint32_t f_tail = asm_fn("b strlen");
    snprintf(src, sizeof src, "%s mr r31, r3\n li r4, 0x5A\n li r5, 9\n bl memset\n mr r3, r31\n bl strlen\n%s",
             prolog, epilog);
    uint32_t f_nest = asm_fn(src);

    for (int handled = 0; handled < 2; handled++) {
        HookLog h = {0};
        h.handle = handled ? A_STRLEN : 0;
        reset(f_bl);
        cpu.r[3] = DATA_A + 0x700;
        if (run_ok(&h)) {
            CHECKX(cpu.r[3], 104u);
            CHECK(h.calls == 1 && h.last_call == A_STRLEN && h.depth_at_call[0] == 0);
            CHECKX(cpu.depth, 0);
            CHECKX(cpu.r[1], STACK_TOP);
            CHECK(handled ? cpu.steps == 9 : cpu.steps > 9);
        }
        memset(&h, 0, sizeof h);
        h.handle = handled ? A_STRLEN : 0;
        reset(f_bctrl);
        cpu.r[3] = DATA_A + 0x700;
        if (run_ok(&h)) {
            CHECKX(cpu.r[3], 104u);
            CHECK(h.calls == 1 && h.last_call == A_STRLEN);
            CHECKX(cpu.depth, 0);
        }
        memset(&h, 0, sizeof h);
        h.handle = handled ? A_STRLEN : 0;
        reset(f_tail);
        cpu.r[3] = DATA_A + 0x700;
        if (run_ok(&h)) {
            CHECKX(cpu.r[3], 4u);
            CHECK(h.tails == 1 && h.last_tail == A_STRLEN && h.calls == 0);
            CHECK(handled ? cpu.steps == 1 : cpu.steps > 1);
        }
    }
    /* anidadas: memset (FOLLOW) → __fill_mem a profundidad 1; luego strlen HANDLED */
    HookLog h = {0};
    h.handle = A_STRLEN;
    memcpy(gmem_host(DATA_A + 0x700), "hola, mundo", 12);
    reset(f_nest);
    cpu.r[3] = DATA_A + 0x740;
    memset(gmem_host(DATA_A + 0x740), 0, 16);
    if (run_ok(&h)) {
        CHECKX(cpu.r[3], 109u); /* 9 bytes 0x5A y un 0 → strlen 9 */
        CHECK(h.calls == 3 && h.depth_at_call[0] == 0 && h.depth_at_call[1] == 1 && h.depth_at_call[2] == 0);
        CHECKX(cpu.depth, 0);
        CHECKX(rd8(DATA_A + 0x740 + 8), 0x5Au);
    }
}

/* ---- RKO (22/10/26 11:32) — T5.73: PPC_CALL_ABORT y el límite de pasos con un ppc_run anidado (lo que hace text_call de harness.c
 * con sprintf/vsprintf): el gancho ejecuta el callee aparte; un fallo dentro sale tal cual del ppc_run de fuera y los pasos
 * de dentro cuentan para el límite de fuera ---- */
static int hook_nest(PpcCpu* c, uint32_t target, int tail, void* user) {
    const uint32_t* t = user;
    (void)tail;
    if (target != t[0] && target != t[1]) return PPC_CALL_FOLLOW;
    PpcCpu c2 = *c;
    c2.pc = target;
    c2.lr = PPC_RET_MAGIC;
    PpcResult r = ppc_run(&c2, NULL, NULL, 0);
    if (r.st != PPC_OK) {
        ppc_call_abort_res = r;
        return PPC_CALL_ABORT;
    }
    uint32_t lr = c->lr;
    *c = c2;
    c->lr = lr;
    return PPC_CALL_HANDLED;
}
static void t_abort(void) {
    uint32_t f_bad = asm_fn("li r5, 3\n lwz r4, 0x10(0)\n blr");
    uint32_t f_loop = asm_fn("li r0, 100\n mtctr r0\n1: bdnz 1b\n li r3, 5\n blr");
    char src[512];
    const char* prolog = "mflr r0\n stw r0, 4(r1)\n stwu r1, -16(r1)\n";
    const char* epilog = " lwz r0, 20(r1)\n addi r1, r1, 16\n mtlr r0\n blr";
    snprintf(src, sizeof src, "%s lis r12, 0x%X\n ori r12, r12, 0x%X\n mtctr r12\n bctrl\n li r6, 9\n%s", prolog,
             f_bad >> 16, f_bad & 0xFFFF, epilog);
    uint32_t f_call_bad = asm_fn(src);
    snprintf(src, sizeof src, "%s lis r12, 0x%X\n ori r12, r12, 0x%X\n mtctr r12\n bctrl\n addi r3, r3, 1\n%s", prolog,
             f_loop >> 16, f_loop & 0xFFFF, epilog);
    uint32_t f_call_loop = asm_fn(src);
    uint32_t tg[2] = {f_bad, f_loop};
    reset(f_call_bad);
    PpcResult r = ppc_run(&cpu, hook_nest, tg, 1000);
    CHECK(r.st == PPC_FAULT && r.addr == 0x10 && r.pc == f_bad + 4 && r.insn == 0x80800010u);
    CHECKX(cpu.pc, f_call_bad + 4 * 6);   /* el bctrl */
    CHECKX(cpu.r[6], 0u);                 /* no siguió tras la llamada */
    reset(f_call_loop);
    r = ppc_run(&cpu, hook_nest, tg, 1000);
    CHECK(r.st == PPC_OK);
    CHECKX(cpu.r[3], 6u);
    uint64_t total = cpu.steps;
    CHECK(total > 100);                   /* los ~103 pasos del bucle anidado cuentan en cpu->steps */
    reset(f_call_loop);
    r = ppc_run(&cpu, hook_nest, tg, 60);  /* el bucle anidado agota el límite de fuera: para tras volver */
    CHECK(r.st == PPC_STEPLIMIT && r.pc == f_call_loop + 4 * 7);
    reset(f_call_loop);
    r = ppc_run(&cpu, hook_nest, tg, total);
    CHECK(r.st == PPC_OK);                /* con el límite justo, termina */
}

/* ---- estados de salida ---- */
static void t_status(void) {
    HookLog h = {0};
    uint32_t f = asm_fn("li r3, 1\n lwz r4, 0x10(0)\n blr");
    reset(f);
    PpcResult r = run_h(&h, 1000);
    CHECK(r.st == PPC_FAULT && r.addr == 0x10 && r.pc == f + 4 && r.insn == 0x80800010u);
    CHECKX(cpu.pc, f + 4);
    CHECKX(cpu.r[4], 0u);
    printf("  FAULT: %s\n", r.msg);

    f = asm_fn("lis r4, 0x8200\n stw r3, -2(r4)\n blr");
    reset(f);
    r = run_h(&h, 1000);
    CHECK(r.st == PPC_FAULT && r.addr == 0x81FFFFFEu);

    f = asm_fn("lis r4, 0xC000\n li r5, 0x77\n stb r5, 0x7F(r4)\n lbz r6, 0x7F(r4)\n blr");
    reset(f);
    if (run_ok(&h)) {
        CHECKX(cpu.r[6], 0x77u);
        CHECKX(rd8(0x8000007Fu), 0x77u); /* espejo sin caché = misma memoria */
    }

    reset(0x00001000u);
    r = run_h(&h, 1000);
    CHECK(r.st == PPC_FAULT && r.addr == 0x1000u);

    f = asm_fn(".long 0\n blr");
    reset(f);
    r = run_h(&h, 1000);
    CHECK(r.st == PPC_UNSUPPORTED && r.pc == f && r.insn == 0);
    printf("  UNSUPPORTED: %s\n", r.msg);

    f = asm_fn("fadd. f1, f2, f3\n blr");
    reset(f);
    r = run_h(&h, 1000);
    CHECK(r.st == PPC_UNSUPPORTED && strstr(r.msg, "fadd.") && strstr(r.msg, "CR1"));
    printf("  UNSUPPORTED: %s\n", r.msg);

    f = asm_fn("1: b 1b");
    reset(f);
    memset(&h, 0, sizeof h);
    r = run_h(&h, 1000);
    CHECK(r.st == PPC_STEPLIMIT && r.pc == f && h.tails == 1000);

    f = asm_fn("tw 4, r3, r4\n twi 16, r3, 0\n addi r3, r3, 1\n twi 31, r0, 0\n blr");
    reset(f);
    cpu.r[3] = 1, cpu.r[4] = 2;
    r = run_h(&h, 1000);
    CHECK(r.st == PPC_TRAP && r.pc == f + 12 && cpu.r[3] == 2);
    printf("  TRAP: %s\n", r.msg);
    f = asm_fn("sc\n blr");
    reset(f);
    r = run_h(&h, 1000);
    CHECK(r.st == PPC_TRAP && r.pc == f);
}

/* ---- RKO (09/10/26 21:15) — T5.57: FIFO de GX (0xCC008000). Sin gancho, las escrituras se aceptan y se descartan
 * (T5.48); con ppc_fifo_hook (ppcdiff --fifo), cada una le llega por orden con su tamaño: stfd en dos de 4 B (la alta
 * primero) y psq_st de un par en dos f32. La memoria de alrededor no se toca ---- */
static uint32_t fifo_v[16], fifo_n[16];
static int fifo_cnt;
static void fifo_rec(uint32_t v, uint32_t n) {
    if (fifo_cnt < 16) fifo_v[fifo_cnt] = v, fifo_n[fifo_cnt] = n;
    fifo_cnt++;
}
static void t_fifo(void) {
    static const uint32_t ev[8] = {0xABu, 0x01ABu, 0x01ABu, 0x3FC00000u, 0x3FF80000u, 0u, 0x3FC00000u, 0xC0000000u};
    static const uint32_t en[8] = {1, 2, 4, 4, 4, 4, 4, 4};
    HookLog h = {0};
    uint32_t f = asm_fn("lis r4, 0xCC01\n li r5, 0x1AB\n stb r5, -0x8000(r4)\n sth r5, -0x8000(r4)\n stw r5, -0x8000(r4)\n"
                        " stfs f1, -0x8000(r4)\n stfd f1, -0x8000(r4)\n addi r6, r4, -0x8000\n psq_st f1, 0(r6), 0, 0\n blr");
    memset(gmem_host(OUT_A), 0xEE, 0x10);
    for (int pass = 0; pass < 2; pass++) {   /* 0: sin gancho; 1: con él */
        reset(f);
        cpu.f[1].d = 1.5;
        cpu.ps1[1] = -2.0;
        fifo_cnt = 0;
        ppc_fifo_hook = pass ? fifo_rec : NULL;
        int ok = run_ok(&h);
        ppc_fifo_hook = NULL;
        CHECK(ok);
        CHECKX((uint32_t)fifo_cnt, pass ? 8u : 0u);
        for (int i = 0; pass && i < 8 && i < fifo_cnt; i++) {
            CHECKX(fifo_v[i], ev[i]);
            CHECKX(fifo_n[i], en[i]);
        }
        CHECKX(rd32(OUT_A), 0xEEEEEEEEu);
    }
    /* RKO (22/10/26 12:32) — T5.73: una escritura en lo alto de los 4 GB (0xFFFFFFFF) falla; antes gxfifo desbordaba y la aceptaba */
    static const char* const top[3] = {"li r4, -1\n stw r5, 0(r4)\n blr", "li r4, -1\n stb r5, 0(r4)\n blr",
                                       "li r4, -4\n stfd f1, 0(r4)\n blr"};
    for (int i = 0; i < 3; i++) {
        reset(asm_fn(top[i]));
        PpcResult r = run_h(&h, 100);
        CHECK(r.st == PPC_FAULT && r.addr == (i < 2 ? 0xFFFFFFFFu : 0xFFFFFFFCu));
    }
}

/* ---- RKO (24/10/26 17:39) — T7.9 (P3): registros de hardware 0xCC000000-0xCC00FFFF (ppcdiff --mmio). Con ppc_mmio_modo = 0 (por
 * defecto) una escritura en 0xCC000006 falla como siempre; con 1 se acepta, lo escrito se relee (lhz tras sth, también
 * la mitad baja con lbz) y cada escritura llega a ppc_mmio_hook con dirección, valor y tamaño (stfd en dos de 4 B, la alta
 * primero). La FIFO sigue yendo a su gancho y no al de MMIO; la memoria de alrededor no se toca; más de 8 B (dcbz) falla ---- */
static uint32_t mmio_a[16], mmio_v[16], mmio_n[16];
static int mmio_cnt;
static void mmio_rec(uint32_t a, uint32_t v, uint32_t n) {
    if (mmio_cnt < 16) mmio_a[mmio_cnt] = a, mmio_v[mmio_cnt] = v, mmio_n[mmio_cnt] = n;
    mmio_cnt++;
}
static void t_mmio(void) {
    HookLog h = {0};
    uint32_t f = asm_fn("lis r3, 0xCC00\n li r4, 0x1234\n sth r4, 6(r3)\n lhz r5, 6(r3)\n lbz r6, 7(r3)\n"
                        " stw r4, 0x1004(r3)\n stfd f1, 0x1008(r3)\n lwz r7, 0x100C(r3)\n lis r8, 0xCC01\n"
                        " stb r4, -0x8000(r8)\n blr");
    memset(gmem_host(OUT_A), 0xEE, 0x10);
    /* sin la opción: falla en la primera escritura */
    reset(f);
    PpcResult r = run_h(&h, 100);
    CHECK(r.st == PPC_FAULT && r.addr == 0xCC000006u);
    for (int pass = 0; pass < 2; pass++) {   /* 0: aceptar sin gancho; 1: con gancho */
        reset(f);
        cpu.f[1].d = 1.5;
        memset(ppc_mmio_mem, 0, sizeof ppc_mmio_mem);
        mmio_cnt = fifo_cnt = 0;
        ppc_mmio_modo = 1;
        ppc_mmio_hook = pass ? mmio_rec : NULL;
        ppc_fifo_hook = fifo_rec;
        int ok = run_ok(&h);
        ppc_mmio_modo = 0;
        ppc_mmio_hook = NULL;
        ppc_fifo_hook = NULL;
        CHECK(ok);
        CHECKX(cpu.r[5], 0x1234u);
        CHECKX(cpu.r[6], 0x34u);
        CHECKX(cpu.r[7], 0u);   /* palabra baja de 1.5 en double */
        CHECKX((uint32_t)fifo_cnt, 1u);
        CHECKX((uint32_t)mmio_cnt, pass ? 4u : 0u);
        static const uint32_t ea[4] = {0xCC000006u, 0xCC001004u, 0xCC001008u, 0xCC00100Cu};
        static const uint32_t ev[4] = {0x1234u, 0x1234u, 0x3FF80000u, 0u}, en[4] = {2, 4, 4, 4};
        for (int i = 0; pass && i < 4 && i < mmio_cnt; i++) {
            CHECKX(mmio_a[i], ea[i]);
            CHECKX(mmio_v[i], ev[i]);
            CHECKX(mmio_n[i], en[i]);
        }
        CHECKX(rd32(OUT_A), 0xEEEEEEEEu);
    }
    /* dcbz (32 B) en MMIO sigue fallando con la opción */
    reset(asm_fn("lis r3, 0xCC00\n dcbz 0, r3\n blr"));
    ppc_mmio_modo = 1;
    r = run_h(&h, 100);
    ppc_mmio_modo = 0;
    CHECK(r.st == PPC_FAULT && r.addr == 0xCC000000u);
}

/* formas restantes: actualización/indexadas de FP y enteros, crnor/crnand/crorc, más paired singles, blrl/bnectrl */
static void t_extra(void) {
    wrf(DATA_A + 0x804, 1.5f);
    wr32(DATA_A + 0x810, 0xFF80FFFFu);
    memset(gmem_host(OUT_A + 0x200), 0xEE, 0x80);
    uint32_t fn = asm_fn("lfsu f1, 4(r3)\n stfdu f1, 8(r4)\n lfdx f2, r4, r5\n stfsx f2, r6, r5\n lhaux r7, r8, r9\n"
                         " stbux r7, r10, r9\n lfsx f3, r3, r5\n stfsux f3, r6, r11\n lfdux f4, r4, r5\n"
                         " crnor 0, 1, 2\n crnand 4, 1, 1\n crorc 8, 0, 1\n mfcr r12\n blr");
    reset(fn);
    cpu.r[3] = DATA_A + 0x800, cpu.r[4] = OUT_A + 0x200, cpu.r[5] = 0, cpu.r[6] = OUT_A + 0x220;
    cpu.r[8] = DATA_A + 0x800, cpu.r[9] = 0x10, cpu.r[10] = OUT_A + 0x230, cpu.r[11] = 4;
    HookLog h = {0};
    if (run_ok(&h)) {
        CHECK(cpu.f[1].d == 1.5 && cpu.ps1[1] == 1.5);
        CHECKX(cpu.r[3], DATA_A + 0x804);
        CHECKX(cpu.r[4], OUT_A + 0x208);
        CHECK(rdd(OUT_A + 0x208) == 1.5 && cpu.f[2].d == 1.5 && cpu.f[3].d == 1.5 && cpu.f[4].d == 1.5);
        CHECKX(rd32(OUT_A + 0x220), fbits(1.5f));
        CHECKX(rd32(OUT_A + 0x224), fbits(1.5f));
        CHECKX(cpu.r[6], OUT_A + 0x224);
        CHECKX(cpu.r[7], 0xFFFFFF80u);
        CHECKX(cpu.r[8], DATA_A + 0x810);
        CHECKX(rd8(OUT_A + 0x240), 0x80u);
        CHECKX(cpu.r[10], OUT_A + 0x240);
        CHECKX(cpu.r[12], 0x88800000u);
    }

    wrf(DATA_A + 0x900, 4.0f);
    wrf(DATA_A + 0x904, 9.0f);
    fn = asm_fn("psq_lux f1, r3, r4, 0, 0\n ps_rsqrte f2, f1\n ps_madds1 f5, f1, f6, f7\n ps_nmsub f8, f1, f6, f7\n"
                " ps_nabs f9, f1\n ps_cmpo1 cr3, f1, f6\n mfcr r5\n psq_stux f5, r6, r4, 0, 0\n blr");
    reset(fn);
    cpu.r[3] = DATA_A + 0x8F8, cpu.r[4] = 8, cpu.r[6] = OUT_A + 0x278;
    cpu.f[6].d = 0.5, cpu.ps1[6] = 2.0, cpu.f[7].d = 1.0, cpu.ps1[7] = 1.0;
    if (run_ok(&h)) {
        CHECKX(cpu.r[3], DATA_A + 0x900);
        CHECK(cpu.f[1].d == 4.0 && cpu.ps1[1] == 9.0);
        CHECKX(dbits(cpu.f[2].d), dbits((double)PPC_FRSP(PPC_FRSQRTE(4.0))));
        CHECKX(dbits(cpu.ps1[2]), dbits((double)PPC_FRSP(PPC_FRSQRTE(9.0))));
        CHECK(cpu.f[5].d == 9.0 && cpu.ps1[5] == 19.0);
        CHECK(cpu.f[8].d == -1.0 && cpu.ps1[8] == -17.0);
        CHECK(cpu.f[9].d == -4.0 && cpu.ps1[9] == -9.0);
        CHECKX((cpu.r[5] >> 16) & 0xF, 4u);
        CHECKX(cpu.r[6], OUT_A + 0x280);
        CHECKX(rd32(OUT_A + 0x280), fbits(9.0f));
        CHECKX(rd32(OUT_A + 0x284), fbits(19.0f));
        CHECKX(rd32(OUT_A + 0x278), 0xEEEEEEEEu);
    }

    /* blrl y bnectrl (llamada condicional) con FOLLOW: pila sombra en ambos */
    memcpy(gmem_host(DATA_A + 0x700), "hola", 5);
    fn = asm_fn("mflr r0\n stw r0, 4(r1)\n stwu r1, -16(r1)\n mr r31, r3\n lis r12, strlen@ha\n"
                " addi r12, r12, strlen@l\n mtlr r12\n blrl\n mr r30, r3\n cmpwi r30, 0\n mr r3, r31\n mtctr r12\n"
                " bnectrl\n add r3, r3, r30\n lwz r0, 20(r1)\n addi r1, r1, 16\n mtlr r0\n blr");
    reset(fn);
    cpu.r[3] = DATA_A + 0x700;
    memset(&h, 0, sizeof h);
    if (run_ok(&h)) {
        CHECKX(cpu.r[3], 8u);
        CHECK(h.calls == 2 && h.last_call == A_STRLEN && h.depth_at_call[0] == 0 && h.depth_at_call[1] == 0);
        CHECKX(cpu.depth, 0);
        CHECKX(cpu.r[1], STACK_TOP);
    }
}

/* informativo: cada palabra de las secciones de texto del DOL, ejecutada una vez (max_steps = 1) en un sitio aparte
 * con registros que apuntan a RAM libre: ¿cuántas acabarían en PPC_UNSUPPORTED? */
static BootState g_bs;
static void t_scan(void) {
    enum { NB = 64 };
    struct { uint32_t key, n, ex; } hist[NB];
    int nh = 0;
    uint64_t words = 0, unsup = 0;
    int ni0 = PPC_GET_NI();
    const uint32_t at = 0x80F00000u;
    for (int s = 0; s < 7; s++) {
        const DolSection* sec = &g_bs.dol.text[s];
        for (uint32_t a = sec->addr; a < sec->addr + sec->size; a += 4) {
            uint32_t w = rd32(a);
            words++;
            wr32(at, w);
            memset(&cpu, 0, sizeof cpu);
            for (int i = 0; i < 32; i++) cpu.r[i] = 0x80E00000u;
            cpu.lr = cpu.ctr = at + 8;
            cpu.pc = at;
            PpcResult r = ppc_run(&cpu, NULL, NULL, 1);
            if (r.st != PPC_UNSUPPORTED) continue;
            unsup++;
            uint32_t key = (w >> 26) << 16 | ((w >> 1) & 0x3FF);
            int k;
            for (k = 0; k < nh && hist[k].key != key; k++) {
            }
            if (k == nh && nh < NB) hist[nh].key = key, hist[nh].n = 0, hist[nh].ex = w, nh++;
            if (k < nh) hist[k].n++;
        }
    }
    PPC_SET_NI(ni0);
    printf("  %llu palabras de texto; %llu no soportadas (%.3f %%)\n", (unsigned long long)words,
           (unsigned long long)unsup, words ? 100.0 * (double)unsup / (double)words : 0.0);
    for (int k = 0; k < nh; k++) {
        char d[64];
        if (hist[k].n >= 2 || nh <= 20)
            printf("    %6u × op %2u xo %4u  p. ej. %08X %s\n", hist[k].n, hist[k].key >> 16, hist[k].key & 0xFFFF,
                   hist[k].ex, ppc_disasm(hist[k].ex, 0, d, sizeof d));
    }
}

static void t_disasm(void) {
    static const struct { uint32_t w, pc; const char* s; } T[] = {
        {0x7C0802A6u, 0, "mflr r0"},
        {0x4E800020u, 0, "blr"},
        {0x9421FFF0u, 0, "stwu r1, -16(r1)"},
        {0x4182FFF4u, 0x80192E40u, "beq cr0, 0x80192E34"},
        {0x7C6C42E6u, 0, "mftb r3, 268"},
        {0xE0232000u, 0, "psq_l f1, 0(r3), 0, qr2"},
        {0xFC00081Eu, 0, "fctiwz f0, f1"},
        {0xEC43203Au, 0, "fmadds f2, f3, f0, f4"},
        {0x7C632214u, 0, "add r3, r3, r4"},
        {0x7C632615u, 0, "addo. r3, r3, r4"},
        {0x5463103Au, 0, "rlwinm r3, r3, 2, 0, 29"},
        {0x4BFFFFFDu, 0x80001000u, "bl 0x80000FFC"},
    };
    char buf[96];
    for (unsigned i = 0; i < sizeof T / sizeof T[0]; i++) {
        ppc_disasm(T[i].w, T[i].pc, buf, sizeof buf);
        checks++;
        if (strcmp(buf, T[i].s) != 0) {
            fprintf(stderr, "FALLO disasm %08X: \"%s\", esperado \"%s\"\n", T[i].w, buf, T[i].s);
            fails++;
        }
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        fprintf(stderr, "uso: %s <G4NJDA.iso>\n", argv[0]);
        return 2;
    }
    const char* env = getenv("PPC_BINUTILS");
    if (env) {
        snprintf(g_bin, sizeof g_bin, "%s", env);
    } else {
        char tmp[1024];
        snprintf(tmp, sizeof tmp, "%s", argv[0]);
        snprintf(g_bin, sizeof g_bin, "%s/binutils", dirname(tmp));
    }
    const char* td = getenv("TMPDIR");
    snprintf(g_tmp, sizeof g_tmp, "%s/ppcdiff_test_XXXXXX", td ? td : "/tmp");
    if (!mkdtemp(g_tmp)) {
        perror("mkdtemp");
        return 2;
    }
    BootState bs;
    if (gmem_init() != 0 || boot_from_iso(argv[1], &bs) != 0) {
        fprintf(stderr, "no se pudo arrancar la ISO\n");
        return 2;
    }
    if (bs.dol.variant != DOL_G4NJDA) {
        fprintf(stderr, "se necesita el DOL de G4NJDA (direcciones de symbols.txt)\n");
        return 2;
    }
    g_bs = bs;
    static const struct { const char* name; void (*fn)(void); } T[] = {
        {"enteros 64 bits / OV / CR0", t_int64}, {"divw / divwu", t_div}, {"rotaciones y desplazamientos", t_rot},
        {"CR y ramas con CTR", t_branch},       {"carga/almacenamiento", t_mem}, {"int→float de MWCC", t_i2f},
        {"fctiwz / fctiw", t_fctiwz},           {"coma flotante (ppcfp.h)", t_fsingle}, {"fcmpu / FPSCR", t_fcmp},
        {"paired singles", t_ps},               {"DOL: strlen / memset / memcpy", t_dol_mem},
        {"DOL: runtime 64 bits / fp2u", t_dol_runtime}, {"DOL: sqrt / PSVEC / PSMTX / OS", t_dol_fp},
        {"ganchos FOLLOW / HANDLED", t_hooks}, {"ganchos ABORT y pasos anidados (T5.73)", t_abort}, {"formas restantes", t_extra},  {"estados de salida", t_status}, {"FIFO de GX", t_fifo}, {"MMIO (T7.9)", t_mmio}, {"desensamblado", t_disasm},
        {"barrido del texto del DOL (informativo)", t_scan},
    };
    for (unsigned i = 0; i < sizeof T / sizeof T[0]; i++) {
        int f0 = fails;
        printf("[%s]\n", T[i].name);
        T[i].fn();
        if (fails != f0) printf("  → %d fallos\n", fails - f0);
    }
    char cmd[1200];
    snprintf(cmd, sizeof cmd, "rm -rf '%s'", g_tmp);
    if (system(cmd) != 0) fprintf(stderr, "no se pudo borrar %s\n", g_tmp);
    printf("%s: %d comprobaciones, %d fallos\n", fails ? "FALLO" : "OK", checks, fails);
    return fails ? 1 : 0;
}
