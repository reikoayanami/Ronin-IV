/* RKO (27/11/26 07:30) — T9.5 (A): el fuzz de O4 (ver ppcfp_o4_fuzz.h). */
#include <stdio.h>
#include <string.h>

#include "guest/ppcfp.h"
#include "ppcfp_o4_fuzz.h"

static const char* const nombres[O4F_FAMILIAS] = {"bits al azar", "todo el rango", "tipicos 2^±60", "cancelacion",  "dispersos",
                                                  "empates",      "frontera",      "diminuto/desb", "clases",       "como el juego"};
const char* ppcfp_o4_fuzz_nombre(int i) { return i >= 0 && i < O4F_FAMILIAS ? nombres[i] : "?"; }

/* ---- azar: splitmix64 ---- */
static uint64_t st;
static uint64_t r64(void) {
    uint64_t z = (st += 0x9E3779B97F4A7C15ull);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
    return z ^ (z >> 31);
}
static uint32_t r32(void) { return (uint32_t)(r64() >> 32); }
static int rint_(int lo, int hi) { return lo + (int)(r32() % (uint32_t)(hi - lo + 1)); } /* [lo, hi] */

/* doble con exponente sin sesgo e (fuera de [-1022, 1023]: subnormal / inf) y mantisa m (52 bits), signo s */
static f64 hacer(int e, u64 m, u64 s) {
    int b = e + 1023;
    s <<= 63;
    if (b >= 0x7FF) return ppcfp_dbl(s | PPCFP_EXP);
    if (b <= 0) {
        int sh = 1 - b;
        return ppcfp_dbl(s | (sh >= 64 ? 0 : (((m & PPCFP_FRAC) | (1ull << 52)) >> sh)));
    }
    return ppcfp_dbl(s | ((u64)b << 52) | (m & PPCFP_FRAC));
}
static f64 azar(int e) { return hacer(e, r64(), r64() & 1); }
static int expo(f64 d) { return (int)((ppcfp_bits(d) >> 52) & 0x7FF) - 1023; }
/* mantisa con 1-3 bits puestos (o todos menos 1-3) */
static u64 dispersa(void) {
    u64 m = 0;
    int k = rint_(0, 3), i;
    for (i = 0; i < k; i++) m |= 1ull << rint_(0, 51);
    return (r32() & 3) == 0 ? ~m & PPCFP_FRAC : m;
}
static f64 especial(void) {
    switch (r32() % 10) {
    case 0: return 0.0;
    case 1: return -0.0;
    case 2: return hacer(-1023 - rint_(0, 52), r64(), r64() & 1); /* subnormal */
    case 3: return ppcfp_dbl(PPCFP_EXP | ((r64() & 1) << 63));     /* ±inf */
    case 4: return ppcfp_dbl(PPCFP_EXP | (r64() & PPCFP_FRAC) | 1 | ((r64() & 1) << 63)); /* NaN */
    case 5: return hacer(-1022, 0, r64() & 1);                       /* menor normal */
    case 6: return hacer(1023, PPCFP_FRAC, r64() & 1);               /* mayor */
    case 7: return hacer(-1022, r64(), r64() & 1);
    default: return ppcfp_dbl(r64());
    }
}

/* el host con «flush to zero» (y DAZ en x86): como el FZ de la Vita */
static unsigned fz_poner(int on) {
#if defined(__x86_64__) || defined(__i386__)
    unsigned csr, nuevo;
    __asm__ volatile("stmxcsr %0" : "=m"(csr));
    nuevo = on ? (csr | 0x8040u) : (csr & ~0x8040u);
    __asm__ volatile("ldmxcsr %0" ::"m"(nuevo));
    return csr;
#elif defined(__arm__)
    unsigned f, nuevo;
    __asm__ volatile("vmrs %0, fpscr" : "=r"(f));
    nuevo = on ? (f | (1u << 24)) : (f & ~(1u << 24));
    __asm__ volatile("vmsr fpscr, %0" ::"r"(nuevo));
    return f;
#else
    (void)on;
    return 0;
#endif
}
static void fz_restaurar(unsigned v) {
#if defined(__x86_64__) || defined(__i386__)
    __asm__ volatile("ldmxcsr %0" ::"m"(v));
#elif defined(__arm__)
    __asm__ volatile("vmsr fpscr, %0" ::"r"(v));
#else
    (void)v;
#endif
}

/* el algoritmo SIN redondeo a impar (copia propia, solo para contar los casos que lo necesitan) */
static f64 sin_impar(f64 x, f64 y, f64 z) {
    const f64 C = 134217729.0;
    f64 g = C * x, xh = g - (g - x), xl = x - xh;
    g = C * y;
    f64 yh = g - (g - y), yl = y - yh, uh = x * y;
    f64 ul = ((xh * yh - uh) + xh * yl + xl * yh) + xl * yl;
    f64 th = z + uh, bb = th - z, tl = (z - (th - bb)) + (uh - bb);
    return th + (tl + ul);
}

static void generar(int fam, f64* px, f64* py, f64* pz) {
    f64 x, y, z;
    int ex, ey, ez;
    switch (fam) {
    case 0:
        x = ppcfp_dbl(r64()), y = ppcfp_dbl(r64()), z = ppcfp_dbl(r64());
        break;
    case 1:
        x = azar(rint_(-1074, 1023)), y = azar(rint_(-1074, 1023)), z = azar(rint_(-1074, 1023));
        break;
    case 2:
        ex = rint_(-60, 60), ey = rint_(-60, 60);
        x = azar(ex), y = azar(ey), z = azar(ex + ey + rint_(-60, 60));
        break;
    case 3: { /* x·y ≈ −z: z = −RN(x·y) tocado en los bits bajos, o con bits bajos borrados, o ×(1 ± 2^-k) */
        ex = rint_(-200, 200), ey = rint_(-200, 200);
        x = azar(ex), y = azar(ey);
        if (r32() & 1) x = hacer(ex, dispersa(), r64() & 1);
        u64 p = ppcfp_bits(ppcfp_fma_lenta(x, y, 0.0, 0)) ^ 0x8000000000000000ull;
        switch (r32() % 4) {
        case 0: p += (u64)(s64)rint_(-3, 3); break;
        case 1: p ^= r64() & ((1ull << rint_(1, 40)) - 1); break;
        case 2: p &= ~((1ull << rint_(1, 52)) - 1); break;
        default: break;
        }
        z = ppcfp_dbl(p);
        if ((r32() & 7) == 0) z = ppcfp_fma_lenta(z, 1.0 + ppcfp_dbl((u64)(1023 - rint_(1, 60)) << 52), 0.0, 0);
        break;
    }
    case 4: /* mantisas dispersas: sus productos y sumas caen en empates y casi-empates */
        ex = rint_(-30, 30), ey = rint_(-30, 30);
        x = hacer(ex, dispersa(), r64() & 1), y = hacer(ey, dispersa(), r64() & 1);
        z = hacer(ex + ey + rint_(-110, 5), dispersa(), r64() & 1);
        break;
    case 5: { /* x·y exacto de 53-54 bits (impar·impar de 27 bits) y z diminuto a su lado: empates (z = 0 no, lo atajan) y casi-empates */
        u64 a, b;
        do { /* el producto con 54 bits (impar): justo en un punto medio entre dos dobles */
            a = (r64() & ((1ull << 27) - 1)) | (1ull << 26) | 1, b = (r64() & ((1ull << 27) - 1)) | (1ull << 26) | 1;
        } while (!((a * b) >> 53));
        ex = rint_(-100, 100), ey = rint_(-100, 100);
        x = hacer(ex, (a << 26) & PPCFP_FRAC, r64() & 1), y = hacer(ey, (b << 26) & PPCFP_FRAC, r64() & 1);
        int ep = ex + ey + (int)((a * b) >> 53 ? 1 : 0); /* exponente de x·y */
        switch (r32() % 6) {
        case 4:
        case 5:
        case 0: z = hacer(ep - 53 - rint_(1, 120), r32() & 1 ? 0 : r64(), r64() & 1); break; /* muy por debajo del medio ulp */
        case 1: z = hacer(ep - 54 - rint_(0, 8), dispersa(), r64() & 1); break;           /* cerca del bit de redondeo */
        case 2: z = hacer(ep + rint_(-2, 2), dispersa(), r64() & 1); break;                /* del mismo tamaño */
        default: z = hacer(ep + rint_(1, 60), dispersa(), r64() & 1); break;               /* z domina, x·y cerca de su medio ulp */
        }
        break;
    }
    case 6: { /* las fronteras del prefiltro, a los dos lados */
        static const int LX[] = {-960, 990}, LS[] = {-900, 1020}, LC[] = {-900, 1020};
        ex = LX[r32() & 1] + rint_(-3, 3);
        int suma = (r32() & 1) ? LS[r32() & 1] + rint_(-3, 3) : ex + rint_(-60, 60);
        ey = suma - ex;
        if (ey < -1074) ey = -1074;
        if (ey > 1023) ey = 1023;
        ez = (r32() & 1) ? LC[r32() & 1] + rint_(-3, 3) : suma + rint_(-60, 2);
        x = azar(ex), y = azar(ey), z = azar(ez);
        if (r32() & 1) { f64 t = x; x = y; y = t; }
        if ((r32() & 3) == 0) z = ppcfp_dbl(ppcfp_bits(ppcfp_fma_lenta(x, y, 0.0, 0)) ^ 0x8000000000000000ull ^ (r64() & 0xFFFF));
        break;
    }
    case 7: { /* productos alrededor de 2^-1022 y del desbordamiento; cancelación cerca del límite de abajo */
        int s = (r32() % 3 == 0) ? rint_(1010, 1030) : rint_(-1080, -880);
        ex = rint_(-540, 540);
        if (s - ex < -1074 || s - ex > 1023) ex = s / 2;
        ey = s - ex;
        x = azar(ex), y = azar(ey);
        z = (r32() & 1) ? azar(s + rint_(-60, 3)) : ppcfp_dbl(ppcfp_bits(ppcfp_fma_lenta(x, y, 0.0, 0)) ^ 0x8000000000000000ull ^ (r64() & 0xFF));
        break;
    }
    case 8: /* una entrada especial y las otras normales */
        x = azar(rint_(-60, 60)), y = azar(rint_(-60, 60)), z = azar(rint_(-60, 60));
        switch (r32() % 3) {
        case 0: x = especial(); break;
        case 1: y = especial(); break;
        default: z = especial(); break;
        }
        break;
    default: { /* como el juego: polinomios de sen/cos (x² pequeño · coeficiente + coeficiente) y Newton de raíces (1 − y·x² ≈ 0) */
        if (r32() & 1) {
            x = azar(rint_(-20, 0)), y = azar(rint_(-40, 0)), z = azar(rint_(-30, 0));
        } else {
            x = azar(rint_(-8, 8));
            y = ppcfp_fma_lenta(x, x, 0.0, 0);
            y = 1.0 / y;
            y = ppcfp_dbl(ppcfp_bits(y) ^ (r64() & 0x3FF));
            z = -1.0;
            if (r32() & 1) { f64 t = x; x = y; y = t * t; z = ppcfp_dbl(ppcfp_bits(-1.0) ^ (r64() & 0xF)); }
        }
        break;
    }
    }
    *px = x, *py = y, *pz = z;
}

uint64_t ppcfp_o4_fuzz(uint64_t casos, uint64_t semilla, unsigned mascara, int fz, O4Cuenta* c, void (*msg)(const char* texto)) {
    int fams[O4F_FAMILIAS], nf = 0, i, mostrados = 0;
    uint64_t n, dist = 0;
    unsigned guardado;

    memset(c, 0, sizeof *c);
    for (i = 0; i < O4F_FAMILIAS; i++)
        if (mascara & (1u << i)) fams[nf++] = i;
    if (!nf) return 0;
    st = semilla * 0xD1B54A32D192ED03ull + 0x8CB92BA72F3D8DD7ull;
    ppcfp_o4_fijar(1);
    guardado = fz_poner(fz);
    for (n = 0; n < casos; n++) {
        int fam = fams[n % (uint64_t)nf], ni, mal = 0;
        f64 x, y, z, l[2], r = 0.0, s[2];
        generar(fam, &x, &y, &z);
        l[0] = ppcfp_fma_lenta(x, y, z, 0);
        l[1] = ppcfp_fma_lenta(x, y, z, 1);
        c->casos[fam]++;
        if (ppcfp_fma_rapida(x, y, z, &r) == PPCFP_O4_RAPIDO) {
            c->aceptados[fam]++;
            if (ppcfp_bits(r) != ppcfp_bits(l[0]) || ppcfp_bits(r) != ppcfp_bits(l[1])) mal |= 1;
            if (ppcfp_bits(sin_impar(x, y, z)) != ppcfp_bits(l[0])) c->decide[fam]++;
        }
        for (ni = 0; ni < 2; ni++) {
            s[ni] = ppcfp_fma_soft(x, y, z, ni);
            if (ppcfp_bits(s[ni]) != ppcfp_bits(l[ni])) mal |= 2;
        }
        if (mal) {
            c->distintos[fam]++;
            dist++;
            if (msg && mostrados < 12) {
                char t[256];
                mostrados++;
                snprintf(t, sizeof t, "O4 DISTINTO (%s, %d): x=%016llx y=%016llx z=%016llx lenta0=%016llx lenta1=%016llx rapida=%016llx", nombres[fam],
                         mal, (unsigned long long)ppcfp_bits(x), (unsigned long long)ppcfp_bits(y), (unsigned long long)ppcfp_bits(z),
                         (unsigned long long)ppcfp_bits(l[0]), (unsigned long long)ppcfp_bits(l[1]), (unsigned long long)ppcfp_bits(r));
                msg(t);
            }
        }
    }
    fz_restaurar(guardado);
    (void)expo;
    return dist;
}

uint64_t ppcfp_o4_micro(uint32_t n, int rapido) {
    enum { M = 256 };
    f64 x[M], y[M], z[M];
    uint64_t suma = 0, guardado_st = st;
    int antes = ppcfp_o4_modo;
    uint32_t i;

    st = 12345;
    for (i = 0; i < M; i++) generar(9, &x[i], &y[i], &z[i]);
    st = guardado_st;
    ppcfp_o4_fijar(rapido);
    for (i = 0; i < n; i++) suma += ppcfp_bits(ppcfp_fma_soft(x[i % M], y[i % M], z[i % M], 1));
    ppcfp_o4_modo = antes;
    return suma;
}
