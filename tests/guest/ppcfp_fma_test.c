/* RKO (07/11/26 12:32) — T7.12b (B): prueba de la fma soft de include/guest/ppcfp.h (PPCFP_FMA_SOFT) contra la fma de la
 * libm del host, que en x86-64 es la de la referencia (glibc: FMA3 en las CPU que la tienen) con MXCSR.FTZ = NI.
 *
 *   ppcfp_fma_test [N]          x86-64: N casos por valor de NI (por defecto 2 000 000), en 10 familias; compara bit a bit
 *                               ppcfp_fma (la de las macros, con sus atajos) y ppcfp_fma_soft (solo la ruta entera) con
 *                               fma(); NaN = NaN (el NaN concreto lo decide ppcfp_nan3). Escribe además el hash FNV-1a 64
 *                               de los resultados de los 2 000 000 primeros casos (con NI = 0 y = 1).
 *   ppcfp_fma_test --tabla      x86-64: escribe la tabla de bordes para ppcfp_vectors.h (fma_vec).
 *   en otra arquitectura        (la Vita, ARM) sin oráculo: calcula el hash de los 2 000 000 primeros casos y lo compara con
 *                               el de x86 (PPCFP_FMA_HASH0/1 de ppcfp_vectors.h).
 * Con -DPPCFP_FMA_TEST_EMBED no hay main ni SO de prueba: queda ppcfp_fma_autotest() para el banco de la Vita, que la llama
 * con el PPC_SET_NI de verdad (gos.c: pone también el FZ del FPSCR, así que comprueba los atajos con el FZ de ARM). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "guest/ppcfp.h"
#include "ppcfp_vectors.h"

#ifndef PPCFP_FMA_TEST_EMBED
/* SO de prueba: NI es la variable; en x86-64 el FTZ del MXCSR la acompaña, para que la fma de glibc (el oráculo) lo vea */
int gos_fp_ni;
void PPC_SET_NI(int on) {
    gos_fp_ni = on != 0;
#if defined(__x86_64__)
    unsigned csr;
    __asm__ volatile("stmxcsr %0" : "=m"(csr));
    csr = on ? (csr | 0x8000u) : (csr & ~0x8000u);
    __asm__ volatile("ldmxcsr %0" ::"m"(csr));
#endif
}
#endif

#define FAMILIAS 10
#if defined(__x86_64__) && !defined(PPCFP_FMA_TEST_EMBED)
static const char* const fam_nombre[FAMILIAS] = {
    "bits al azar",      "exponentes ±60",       "cancelación",         "floats (atajo exacto)", "diminutos (2^-1022)",
    "cerca de desbordar", "entradas subnormales", "b domina / ab domina", "valores de borde",      "bordes de los atajos",
};
#endif

static u64 rng_s;
static u64 rng(void) { /* xorshift64* */
    rng_s ^= rng_s >> 12;
    rng_s ^= rng_s << 25;
    rng_s ^= rng_s >> 27;
    return rng_s * 0x2545F4914F6CDD1Dull;
}
/* doble con exponente sin sesgo e (−1074…1023; fuera, subnormal o inf) y mantisa al azar; signo al azar */
static f64 dbl_exp(int e) {
    u64 m = rng() & PPCFP_FRAC, s = rng() & 0x8000000000000000ull;
    int b = e + 1023;
    if (b >= 0x7FF) return ppcfp_dbl(s | PPCFP_EXP);
    if (b <= 0) {
        int sh = 1 - b; /* subnormal */
        return ppcfp_dbl(s | (sh >= 64 ? 1 : ((m | (1ull << 52)) >> sh)));
    }
    return ppcfp_dbl(s | ((u64)b << 52) | m);
}
/* a·c redondeado sin la FPU del host (con FZ/FTZ los casos cambiarían): la ruta entera con ftz = 0 */
static f64 mulq(f64 a, f64 c) { return ppcfp_fma_soft(a, c, 0.0, 0); }
static int rnd_int(int lo, int hi) { return lo + (int)(rng() % (u64)(hi - lo + 1)); }

static const u64 borde[] = {
    0x0000000000000000ull, 0x8000000000000000ull, 0x0000000000000001ull, 0x000FFFFFFFFFFFFFull, 0x0010000000000000ull,
    0x0010000000000001ull, 0x001FFFFFFFFFFFFFull, 0x3FF0000000000000ull, 0xBFF0000000000000ull, 0x3FEFFFFFFFFFFFFFull,
    0x3FF0000000000001ull, 0x7FEFFFFFFFFFFFFFull, 0x7FF0000000000000ull, 0xFFF0000000000000ull, 0x7FF8000000000000ull,
    0x7FF0000000000001ull, 0x3CA0000000000000ull, 0x3C90000000000000ull, 0x4340000000000000ull, 0x2000000000000000ull,
    0x1FFFFFFFFFFFFFFFull, 0x5FE0000000000000ull, 0x5FEFFFFFFFFFFFFFull, 0x5FF0000000000000ull, 0x3810000000000000ull,
    0x380FFFFFFFFFFFFFull, 0x3690000000000000ull, 0x47EFFFFFE0000000ull, 0x0008000000000000ull, 0x8008000000000000ull,
    0x3FF8000000000000ull, 0x4000000000000000ull, 0x3E80000000000000ull, 0x41F0000000000000ull, 0x0000000000000003ull,
    0x0350000000000000ull, 0x7C90000000000000ull, 0x3FD5555555555555ull, 0xBFE0000000000001ull, 0x433FFFFFFFFFFFFFull,
};
#define NBORDE ((int)(sizeof borde / sizeof borde[0]))

/* el caso i (familia i % FAMILIAS); todo sale de rng(), así que la secuencia es la misma en cualquier máquina */
static void caso(u64 i, f64* a, f64* c, f64* b) {
    switch ((int)(i % FAMILIAS)) {
    case 0:
        *a = ppcfp_dbl(rng()), *c = ppcfp_dbl(rng()), *b = ppcfp_dbl(rng());
        break;
    case 1:
        *a = dbl_exp(rnd_int(-60, 60)), *c = dbl_exp(rnd_int(-60, 60)), *b = dbl_exp(rnd_int(-120, 120));
        break;
    case 2: { /* b ≈ −a·c: el producto redondeado ± unos ulp, o un trozo de su parte baja */
        *a = dbl_exp(rnd_int(-300, 300)), *c = dbl_exp(rnd_int(-300, 300));
        f64 p = mulq(*a, *c);
        u64 pb = ppcfp_bits(p) ^ 0x8000000000000000ull;
        int k = rnd_int(0, 3);
        if (k == 0) *b = ppcfp_dbl(pb);
        else if (k == 1) *b = ppcfp_dbl(pb + (u64)rnd_int(-4, 4));
        else if (k == 2) *b = ppcfp_dbl((ppcfp_bits(p) ^ 0x8000000000000000ull) & (rng() | 0xFFFFFFF000000000ull));
        else *b = ppcfp_dbl(pb ^ (rng() & 0xFFull));
        break;
    }
    case 3: { /* operandos de simple (el uso de PPC_FMADDS): a y b floats, c float o doble */
        f32 fa, fb, fc;
        u32 r1 = (u32)rng(), r2 = (u32)rng(), r3 = (u32)rng();
        r1 = (r1 & 0x807FFFFFu) | ((u32)rnd_int(0x60, 0x9F) << 23);
        r2 = (r2 & 0x807FFFFFu) | ((u32)rnd_int(0x40, 0xBF) << 23);
        r3 = (r3 & 0x807FFFFFu) | ((u32)rnd_int(0x60, 0x9F) << 23);
        memcpy(&fa, &r1, 4), memcpy(&fb, &r2, 4), memcpy(&fc, &r3, 4);
        *a = fa, *b = fb;
        *c = (rng() & 1) ? ppcfp_force25(dbl_exp(rnd_int(-30, 30))) : (f64)fc;
        if ((rng() & 7) == 0) *b = ppcfp_dbl(ppcfp_bits(mulq(*a, *c)) ^ 0x8000000000000000ull); /* cancelación con el atajo */
        break;
    }
    case 4: { /* resultados alrededor de 2^-1022 (FTZ después de redondear) */
        int ea = rnd_int(-600, -420), ec = -1022 - ea + rnd_int(-3, 2);
        *a = dbl_exp(ea), *c = dbl_exp(ec);
        int k = rnd_int(0, 3);
        if (k == 0) *b = 0.0;
        else if (k == 1) *b = dbl_exp(rnd_int(-1080, -1020));
        else if (k == 2) *b = ppcfp_dbl((ppcfp_bits(mulq(*a, *c)) ^ 0x8000000000000000ull) + (u64)rnd_int(-3, 3));
        else *b = ppcfp_dbl(0x0010000000000000ull | (rng() & 0x8000000000000000ull)); /* ±2^-1022 */
        break;
    }
    case 5: { /* cerca de desbordar */
        int ea = rnd_int(500, 530), ec = 1023 - ea + rnd_int(-2, 2);
        *a = dbl_exp(ea), *c = dbl_exp(ec);
        *b = (rng() & 1) ? dbl_exp(rnd_int(1015, 1023)) : ppcfp_dbl(ppcfp_bits(mulq(*a, *c)) ^ 0x8000000000000000ull);
        if ((rng() & 3) == 0) { /* producto exacto de 2^1023 a 2^1025 y b ≈ −DBL_MAX: el resultado vuelve a ser finito */
            *a = ppcfp_dbl(((u64)(1023 + rnd_int(511, 512)) << 52) | (rng() & 0x000FFFFFE0000000ull));
            *c = ppcfp_dbl(((u64)(1023 + rnd_int(511, 512)) << 52) | (rng() & 0x000FFFFFE0000000ull));
            *b = ppcfp_dbl(0xFFE0000000000000ull | (rng() & PPCFP_FRAC));
        }
        break;
    }
    case 6: { /* un subnormal por algo grande, o b subnormal */
        *a = dbl_exp(rnd_int(-1074, -1023)), *c = dbl_exp(rnd_int(0, 1060));
        *b = (rng() & 1) ? dbl_exp(rnd_int(-1074, -1023)) : dbl_exp(rnd_int(-60, 60));
        if (rng() & 1) {
            f64 t = *a;
            *a = *c, *c = t;
        }
        break;
    }
    case 7: { /* un término muy por debajo del otro (sticky) */
        int ea = rnd_int(-200, 200), ec = rnd_int(-200, 200), d = rnd_int(40, 1200);
        *a = dbl_exp(ea), *c = dbl_exp(ec);
        *b = (rng() & 1) ? dbl_exp(ea + ec + d) : dbl_exp(ea + ec - d);
        break;
    }
    case 8:
        *a = ppcfp_dbl(borde[rng() % NBORDE] ^ (rng() & 0x8000000000000000ull));
        *c = ppcfp_dbl(borde[rng() % NBORDE] ^ (rng() & 0x8000000000000000ull));
        *b = ppcfp_dbl(borde[rng() % NBORDE] ^ (rng() & 0x8000000000000000ull));
        break;
    default: { /* exponentes en los bordes de los atajos (0x1FF/0x200, 0x5FE/0x5FF) y b normal, cero o subnormal */
        static const int bord[] = {-513, -512, -511, -510, 510, 511, 512, 513};
        *a = dbl_exp(bord[rng() % 8]), *c = dbl_exp(bord[rng() % 8]);
        if (rng() & 1) *a = ppcfp_dbl(ppcfp_bits(*a) & 0xFFFFFFFFE0000000ull); /* 24 bits: producto exacto */
        if (rng() & 1) *c = ppcfp_force25(*c);
        int k = rnd_int(0, 3);
        *b = k == 0   ? 0.0
             : k == 1 ? dbl_exp(rnd_int(-1074, -1023))
             : k == 2 ? ppcfp_dbl(ppcfp_bits(mulq(*a, *c)) ^ 0x8000000000000000ull)
                      : dbl_exp(rnd_int(-1100, 1100));
        break;
    }
    }
}

static u64 canon(f64 r) { return isnan(r) ? PPCFP_NAN : ppcfp_bits(r); }
#define FNV0 0xCBF29CE484222325ull
static u64 fnv(u64 h, u64 v) {
    for (int k = 0; k < 8; k++) h = (h ^ ((v >> (8 * k)) & 0xFF)) * 0x100000001B3ull;
    return h;
}
#define NHASH 2000000ull

/* hash de los NHASH primeros casos con NI = ni (ppcfp_fma: la de las macros) */
static u64 hash_casos(int ni) {
    PPC_SET_NI(ni);
    rng_s = 0x5C0A4F3A12B7ull;
    u64 h = FNV0;
    for (u64 i = 0; i < NHASH; i++) {
        f64 a, c, b;
        caso(i, &a, &c, &b);
        h = fnv(h, canon(ppcfp_fma(a, c, b)));
    }
    PPC_SET_NI(0);
    return h;
}

/* para el banco de la Vita: 0 si los hashes y la tabla de bordes coinciden con los de x86; msg dice cuál falla */
int ppcfp_fma_autotest(char* msg, size_t len) {
    int ni0 = PPC_GET_NI(), malos = 0;
    for (int i = 0; i < (int)(sizeof fma_vec / sizeof fma_vec[0]); i++) {
        PPC_SET_NI((int)fma_vec[i][3]);
        malos += canon(ppcfp_fma(ppcfp_dbl(fma_vec[i][0]), ppcfp_dbl(fma_vec[i][1]), ppcfp_dbl(fma_vec[i][2]))) != fma_vec[i][4];
    }
    u64 h0 = hash_casos(0), h1 = hash_casos(1);
    PPC_SET_NI(ni0);
    snprintf(msg, len, "fma soft (PPCFP_FMA_SOFT=%d): tabla %d mal de %d; hash NI=0 %016llx %s, NI=1 %016llx %s", PPCFP_FMA_SOFT,
             malos, (int)(sizeof fma_vec / sizeof fma_vec[0]), (unsigned long long)h0, h0 == PPCFP_FMA_HASH0 ? "OK" : "MAL",
             (unsigned long long)h1, h1 == PPCFP_FMA_HASH1 ? "OK" : "MAL");
    return malos || h0 != PPCFP_FMA_HASH0 || h1 != PPCFP_FMA_HASH1;
}

#ifndef PPCFP_FMA_TEST_EMBED
#if defined(__x86_64__)
/* tabla de bordes para ppcfp_vectors.h: cada borde × unos pocos, con NI 0 y 1, del oráculo */
static void tabla(void) {
    rng_s = 0x7AB1A5ull;
    printf("/* a, c, b, NI, fma (canónica: NaN = 0x7FF8000000000000) */\nstatic const unsigned long long fma_vec[][5] = {\n");
    int n = 0;
    for (int ni = 0; ni < 2; ni++) {
        PPC_SET_NI(ni);
        for (int i = 0; i < 160; i++) {
            f64 a, c, b;
            caso((u64)(i % 2 ? 8 : 2 + 2 * (i % 4)), &a, &c, &b); /* bordes y familias 2, 4, 6, 8 */
            f64 r = fma(a, c, b);
            printf("    {0x%016llXull, 0x%016llXull, 0x%016llXull, %d, 0x%016llXull},\n", (unsigned long long)ppcfp_bits(a),
                   (unsigned long long)ppcfp_bits(c), (unsigned long long)ppcfp_bits(b), ni, (unsigned long long)canon(r));
            n++;
        }
    }
    PPC_SET_NI(0);
    printf("}; /* %d */\n", n);
}
#endif

int main(int argc, char** argv) {
#if defined(__x86_64__)
    if (argc > 1 && !strcmp(argv[1], "--tabla")) {
        tabla();
        return 0;
    }
    u64 n = argc > 1 ? strtoull(argv[1], 0, 0) : NHASH;
    long long mal_sel[2][FAMILIAS] = {{0}}, mal_soft[2][FAMILIAS] = {{0}}, cuenta[FAMILIAS] = {0};
    u64 h[2];
    for (int ni = 0; ni < 2; ni++) {
        PPC_SET_NI(ni);
        rng_s = 0x5C0A4F3A12B7ull;
        u64 hh = FNV0;
        for (u64 i = 0; i < n; i++) {
            f64 a, c, b;
            caso(i, &a, &c, &b);
            int f = (int)(i % FAMILIAS);
            u64 ref = canon(fma(a, c, b));
            u64 sel = canon(ppcfp_fma(a, c, b)), soft = canon(ppcfp_fma_soft(a, c, b, ni));
            if (i < NHASH) hh = fnv(hh, sel);
            if (!ni) cuenta[f]++;
            if (sel != ref) {
                if (mal_sel[ni][f]++ < 3)
                    printf("  MAL ppcfp_fma NI=%d fam %d: a=%016llx c=%016llx b=%016llx → %016llx, libm %016llx\n", ni, f,
                           (unsigned long long)ppcfp_bits(a), (unsigned long long)ppcfp_bits(c),
                           (unsigned long long)ppcfp_bits(b), (unsigned long long)sel, (unsigned long long)ref);
            }
            if (soft != ref) {
                if (mal_soft[ni][f]++ < 3)
                    printf("  MAL ppcfp_fma_soft NI=%d fam %d: a=%016llx c=%016llx b=%016llx → %016llx, libm %016llx\n", ni,
                           f, (unsigned long long)ppcfp_bits(a), (unsigned long long)ppcfp_bits(c),
                           (unsigned long long)ppcfp_bits(b), (unsigned long long)soft, (unsigned long long)ref);
            }
        }
        h[ni] = hh;
    }
    PPC_SET_NI(0);
    long long total = 0;
    printf("ppcfp_fma_test: PPCFP_FMA_SOFT=%d, %llu casos por NI\n", PPCFP_FMA_SOFT, (unsigned long long)n);
    printf("  %-24s %10s %8s %8s %8s %8s\n", "familia", "casos", "sel NI0", "sel NI1", "soft NI0", "soft NI1");
    for (int f = 0; f < FAMILIAS; f++) {
        printf("  %-24s %10lld %8lld %8lld %8lld %8lld\n", fam_nombre[f], cuenta[f], mal_sel[0][f], mal_sel[1][f],
               mal_soft[0][f], mal_soft[1][f]);
        total += mal_sel[0][f] + mal_sel[1][f] + mal_soft[0][f] + mal_soft[1][f];
    }
    if (n >= NHASH)
        printf("  hash de los %llu primeros: NI=0 %016llx, NI=1 %016llx (ppcfp_vectors.h: %016llx, %016llx)\n",
               (unsigned long long)NHASH, (unsigned long long)h[0], (unsigned long long)h[1],
               (unsigned long long)PPCFP_FMA_HASH0, (unsigned long long)PPCFP_FMA_HASH1);
    int vmal = 0;
    for (int i = 0; i < (int)(sizeof fma_vec / sizeof fma_vec[0]); i++) {
        PPC_SET_NI((int)fma_vec[i][3]);
        vmal += canon(ppcfp_fma(ppcfp_dbl(fma_vec[i][0]), ppcfp_dbl(fma_vec[i][1]), ppcfp_dbl(fma_vec[i][2]))) != fma_vec[i][4];
    }
    PPC_SET_NI(0);
    printf("  tabla de bordes: %d mal de %d\n", vmal, (int)(sizeof fma_vec / sizeof fma_vec[0]));
    int ok = !total && !vmal && (n < NHASH || (h[0] == PPCFP_FMA_HASH0 && h[1] == PPCFP_FMA_HASH1));
    printf("ppcfp_fma_test: %s\n", ok ? "OK" : "FALLO");
    return !ok;
#else
    (void)argc, (void)argv;
    char msg[256];
    int r = ppcfp_fma_autotest(msg, sizeof msg);
    printf("%s\nppcfp_fma_test: %s\n", msg, r ? "FALLO" : "OK");
    return r;
#endif
}
#endif
