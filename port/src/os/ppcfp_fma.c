/* RKO (26/11/26 16:31) — T9.4 (B): O3 (ADR 008): la fma soft de include/guest/ppcfp.h (PPCFP_FMA_SOFT; T7.12b), una sola definición extern para todo el
 * port en lugar de una copia static noinline en cada unidad que incluía ppcfp.h. Es el texto de T7.12b movido tal cual (los ayudantes de 128 bits
 * quedan aquí, static: solo los usa ella); la declaración y lo que dice de su semántica siguen en ppcfp.h. Va en scon4_guest, la biblioteca que
 * enlazan todos los binarios del port (scon4-core, scon4-banco, los tests y, en la Vita, el banco): solo aritmética entera, no depende del
 * FPSCR/MXCSR ni del SO. */
/* RKO (27/11/26 07:28) — T9.5 (A): O4 (ADR 008): camino rápido exacto de la fma de doble (transformaciones sin error + redondeo a impar,
 * Boldo y Melquiond 2008) con prefiltro de rango y caída a la de arriba; SCON4_O4 y contadores de caídas. Al final del fichero. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "guest/ppcfp.h"

/* RKO (07/11/26 12:30) — T7.12b (B): fma soft. Enteros de 128 bits como pares de u64 (en ARM de 32 bits no hay
 * __int128). Un valor es m · 2^e con m entero; el producto (≤ 106 bits) y z se colocan con el bit alto en el 125 (dos
 * de margen para el acarreo de la suma), se alinean (lo que sale por la derecha queda como 1 en el bit 0: «sticky», ~70
 * bits por debajo del bit de redondeo, así que redondear la suma o la resta aproximada da lo mismo que redondear la
 * exacta) y se redondea una vez al más cercano, par en el empate. */
static inline void ppcfp_shl128(u64* h, u64* l, int s) { /* 0 ≤ s < 128 */
    if (s == 0) return;
    if (s < 64) {
        *h = (*h << s) | (*l >> (64 - s));
        *l <<= s;
    } else {
        *h = *l << (s - 64);
        *l = 0;
    }
}
static inline void ppcfp_shr128_sticky(u64* h, u64* l, int s) { /* s ≥ 0 */
    u64 H = *h, L = *l, st;
    if (s == 0) return;
    if (s < 64) {
        st = (L << (64 - s)) != 0;
        L = (L >> s) | (H << (64 - s));
        H >>= s;
    } else if (s == 64) {
        st = L != 0;
        L = H;
        H = 0;
    } else if (s < 128) {
        st = L != 0 || (H << (128 - s)) != 0;
        L = H >> (s - 64);
        H = 0;
    } else {
        st = (H | L) != 0;
        L = H = 0;
    }
    *h = H;
    *l = L | st;
}
/* (h,l) redondeado al más cercano (par en el empate) en el bit pos: devuelve (h,l) >> pos redondeado; el llamador
 * garantiza que cabe en 54 bits. pos ≤ 0: desplazamiento exacto a la izquierda. */
static inline u64 ppcfp_round128(u64 h, u64 l, int pos) {
    if (pos <= 0) return l << -pos;
    if (pos > 128) return 0; /* todo por debajo de medio ulp */
    u64 q, half, rest;
    if (pos < 64) {
        q = (l >> pos) | (h << (64 - pos));
        half = (l >> (pos - 1)) & 1;
        rest = l & ((1ull << (pos - 1)) - 1);
    } else if (pos == 64) {
        q = h;
        half = l >> 63;
        rest = l & 0x7FFFFFFFFFFFFFFFull;
    } else {
        q = pos == 128 ? 0 : h >> (pos - 64);
        half = (h >> (pos - 65)) & 1;
        rest = l | (pos == 65 ? 0 : h & ((1ull << (pos - 65)) - 1));
    }
    return q + (half && (rest || (q & 1)));
}
/* significando con el bit implícito y exponente (valor = m · 2^(k − 1075)), con los subnormales normalizados (bit 52)
 */
static inline u64 ppcfp_sig(u64 u, int* k) {
    u64 m = u & PPCFP_FRAC;
    int e = (int)((u >> 52) & 0x7FF);
    if (e) {
        *k = e;
        return m | (1ull << 52);
    }
    int s = __builtin_clzll(m) - 11;
    *k = 1 - s;
    return m << s;
}
/* fma(x, y, z) con un solo redondeo al más cercano. ftz = NI: resultado ±0 si es diminuto después de redondear (como
 * x86 con MXCSR.FTZ). Entradas subnormales tal cual. NaN: uno cualquiera (ppcfp_nan3 decide luego el de la PPC). */
/* RKO (07/11/26 12:43) — T7.12b (B): noinline: con -O3, GCC la metía entera en cada llamada (~1000 instrucciones de
 * ARM por sitio)
 * RKO (26/11/26 16:31) — T9.4 (B): O3: ya no es static noinline en la cabecera (una copia por unidad, ≈ 34, 99 KB en ARM) sino esta, la única;
 * el cuerpo no cambia ni una línea.
 * RKO (27/11/26 07:28) — T9.5 (A): O4: este cuerpo pasa a llamarse ppcfp_fma_lenta (la referencia, sin tocar una línea); ppcfp_fma_soft,
 * al final del fichero, prueba antes el camino rápido exacto. */
f64 ppcfp_fma_lenta(f64 x, f64 y, f64 z, int ftz) {
    const u64 SIGN = 0x8000000000000000ull;
    u64 ux = ppcfp_bits(x), uy = ppcfp_bits(y), uz = ppcfp_bits(z);
    u64 sp = (ux ^ uy) & SIGN, sz = uz & SIGN;
    int ex = (int)((ux >> 52) & 0x7FF), ey = (int)((uy >> 52) & 0x7FF), ez = (int)((uz >> 52) & 0x7FF);
    /* inf y NaN (sin aritmética del host: con el FZ de ARM, inf · subnormal daría NaN) */
    if (ex == 0x7FF || ey == 0x7FF || ez == 0x7FF) {
        if ((ex == 0x7FF && (ux & PPCFP_FRAC)) || (ey == 0x7FF && (uy & PPCFP_FRAC)) ||
            (ez == 0x7FF && (uz & PPCFP_FRAC)))
            return ppcfp_dbl(PPCFP_NAN);
        if (ex == 0x7FF || ey == 0x7FF) {
            if (!(ux << 1) || !(uy << 1)) return ppcfp_dbl(PPCFP_NAN); /* inf · 0 */
            if (ez == 0x7FF && sz != sp) return ppcfp_dbl(PPCFP_NAN); /* inf − inf */
            return ppcfp_dbl(sp | PPCFP_EXP);
        }
        return z; /* x · y finito + inf */
    }
    if (!(ux << 1) || !(uy << 1)) { /* producto ±0 exacto */
        if (!(uz << 1)) return ppcfp_dbl(sp & sz); /* +0 salvo (−0) + (−0) */
        return ftz && ez == 0 ? ppcfp_dbl(sz) : z;
    }
    int kx, ky, kz;
    u64 mx = ppcfp_sig(ux, &kx), my = ppcfp_sig(uy, &ky);
    /* producto de 53 × 53 bits en cuatro de 32 × 32 (a1, b1 < 2^21: mid < 2^54) */
    u64 a0 = (u32)mx, a1 = mx >> 32, b0 = (u32)my, b1 = my >> 32;
    u64 p00 = a0 * b0, mid = a0 * b1 + a1 * b0;
    u64 pl = p00 + (mid << 32), ph = a1 * b1 + (mid >> 32) + (pl < p00);
    int e = kx + ky - 2150; /* producto = (ph,pl) · 2^e, bit alto en el 104 o el 105 */
    int s = (ph >> 41) ? 20 : 21;
    ppcfp_shl128(&ph, &pl, s);
    e -= s;
    u64 sign = sp;
    if (uz << 1) {
        u64 mz = ppcfp_sig(uz, &kz);
        u64 zh = mz << 9, zl = 0; /* bit 52 → 125 */
        int ezz = kz - 1075 - 73;
        if (e < ezz || (e == ezz && (zh > ph || (zh == ph && zl > pl)))) { /* |z| mayor: intercambiar */
            u64 th = ph, tl = pl;
            int te = e;
            ph = zh, pl = zl, e = ezz, sign = sz;
            zh = th, zl = tl, ezz = te;
        }
        ppcfp_shr128_sticky(&zh, &zl, e - ezz);
        if (sp == sz) {
            u64 l = pl + zl;
            ph = ph + zh + (l < pl);
            pl = l;
        } else {
            u64 l = pl - zl;
            ph = ph - zh - (pl < zl);
            pl = l;
            if (!(ph | pl)) return 0.0; /* cancelación exacta: +0 al más cercano */
        }
    }
    int k = ph ? 127 - __builtin_clzll(ph) : 63 - __builtin_clzll(pl); /* bit alto */
    int E = e + k; /* valor en [2^E, 2^(E+1)) */
    if (ftz && E < -1022) { /* diminuto salvo que redondear a 53 bits lo lleve a 2^-1022 */
        if (E < -1023 || ppcfp_round128(ph, pl, k - 52) != (1ull << 53)) return ppcfp_dbl(sign);
    }
    int pos = k - 52;
    if (e + pos < -1074) pos = -1074 - e; /* subnormal: el ulp es 2^-1074 */
    u64 m = ppcfp_round128(ph, pl, pos);
    int eb = e + pos + 1074; /* bits = eb·2^52 + m (m con el bit implícito suma 1 al exponente; subnormal: eb = 0) */
    if (eb >= 0x7FF) return ppcfp_dbl(sign | PPCFP_EXP);
    u64 r = ((u64)eb << 52) + m;
    if (r >= PPCFP_EXP) r = PPCFP_EXP; /* desbordamiento al redondear: inf */
    return ppcfp_dbl(sign | r);
}

/* RKO (27/11/26 07:28) — T9.5 (A): O4 (ADR 008), la fma de doble con un camino rápido EXACTO.
 *
 * Algoritmo 1 de S. Boldo y G. Melquiond, «Emulation of FMA and correctly rounded sums: proved algorithms using rounding to odd»,
 * IEEE Transactions on Computers 57(4), 2008 (versión leída: guillaume.melquiond.fr/doc/08-tc.pdf, 27/11/26), con las operaciones de C
 * en doble del host (SSE2 en x86-64 e i686, VFP en ARM; redondeo al más cercano, par en el empate; -ffp-contract=off en todo el port):
 *     (uh, ul) = ExactMult(x, y)    Dekker (1971) con la partición de Veltkamp (C = 2^27 + 1): uh = RN(x·y), uh + ul = x·y exacto
 *     (th, tl) = ExactAdd(z, uh)    2Sum de Knuth/Møller (sin condición de orden): th = RN(z + uh), th + tl = z + uh exacto
 *     v        = RO(tl + ul)        redondeo a impar: s = RN(tl + ul), su error e exacto con 2Sum; si e ≠ 0 y la mantisa de s es par,
 *                                   s pasa al vecino impar del lado de e (±1 en los bits). Pruebas ENTERAS, sin modo ni banderas del host.
 *     r        = RN(th + v)
 * Teorema 4 (FmaEmul) del artículo, probado en Coq: si ul es representable y p ≥ 5 (aquí 53), r = RN(x·y + z). El formato del artículo
 * no tiene exponente máximo («los desbordamientos no importan», §II-A): lo pone el prefiltro. Hipótesis que el prefiltro garantiza
 * (ea, eb, ec = exponentes sin sesgo de x, y, z; valor en [2^e, 2^(e+1))):
 *   - x, y normales y z normal o ±0 (nada de subnormales, inf ni NaN: caen por «clase»).
 *   - ea, eb ∈ [-960, 990]: C·x < 2^1019 (Veltkamp no desborda) y las dos mitades de x son múltiplos de 2^(ea-52) ≥ 2^-1012, normales o
 *     cero: la partición es exacta y ninguna operación de ella ve un subnormal.
 *   - ea + eb ∈ [-900, 1020] y ec ∈ [-900, 1020] (o z = ±0): todo lo que calcula el algoritmo (productos parciales de Dekker, uh, ul, th,
 *     tl, s, e, v, r) es una suma de productos y sumandos exactos, así que es múltiplo de u = 2^min(ea+eb-104, ec-52) ≥ 2^-1004: si no es 0,
 *     es normal (≥ 2^-1004). Así ul es representable (la hipótesis del teorema), 2Sum es exacta, el host nunca ve ni produce un subnormal
 *     (el FTZ de x86 con NI, el FZ/DAZ de ARM y el «diminuto antes o después de redondear» no intervienen) y el resultado exacto, si no
 *     es 0, cumple |x·y + z| ≥ 2^-1004 > 2^-1022: el NI (ftz) de ppcfp_fma_lenta nunca actúa, y la fma no depende de él.
 *     Por arriba: |x·y| < 2^1022, |z| < 2^1021, así que |th|, |r| < 2^1023 y ninguna suma intermedia desborda.
 *   - Signo del cero: x·y ≠ 0, así que r = 0 solo si x·y + z = 0 exacto (cancelación); entonces th + v es t + (−t) en RN = +0 (o th = +0
 *     y v = +0: 2Sum y Dekker dan +0 y no −0 porque empiezan por una resta a − a), como la lenta («cancelación exacta: +0»).
 *   - El redondeo a impar con ±1 en los bits es correcto porque s es normal y ≠ 0 cuando e ≠ 0 (s = 0 ⇒ tl + ul = 0 exacto ⇒ e = 0); de
 *     2^k par hacia abajo da el predecesor (mantisa toda unos, impar), que es el vecino impar de debajo.
 * No hay fma del host (la de la Vita no es fusionada), ni x87 (i686 con -mfpmath=sse), ni contracción (-ffp-contract=off; además, sin
 * FMA3/VFPv4 en los objetivos). DN de ARM no importa: no hay NaN. Pruebas: port/tests/ppcfp_o4_fuzz.c (frente a ppcfp_fma_lenta bit a bit).
 * Mutantes para el fuzz (-DPPCFP_O4_MUTANTE=n, solo en pruebas): 1 sin redondeo a impar, 2 impar siempre hacia arriba, 3 sin prefiltro de
 * rango, 4 prefiltro de abajo relajado, 5 sin el error del producto (ul = 0), 6 Fast2Sum en vez de 2Sum, 7 prefiltro de arriba relajado. */
#ifndef PPCFP_O4_MUTANTE
#define PPCFP_O4_MUTANTE 0
#endif
#if PPCFP_O4_MUTANTE == 3
#define O4_AB_MIN 1u
#define O4_AB_N 0x7FEu
#define O4_SUMA_MIN 0u
#define O4_SUMA_N 0xFFFu
#define O4_C_MIN 1u
#define O4_C_N 0x7FEu
#elif PPCFP_O4_MUTANTE == 4 /* ea, eb, ec ≥ -1022 y ea + eb ≥ -1040 */
#define O4_AB_MIN 1u
#define O4_AB_N (2013u - 1u + 1u)
#define O4_SUMA_MIN 1006u
#define O4_SUMA_N (3066u - 1006u + 1u)
#define O4_C_MIN 1u
#define O4_C_N (2043u - 1u + 1u)
#elif PPCFP_O4_MUTANTE == 7 /* ea, eb, ec ≤ 1023 y ea + eb ≤ 1023 */
#define O4_AB_MIN 63u
#define O4_AB_N (2046u - 63u + 1u)
#define O4_SUMA_MIN 1146u
#define O4_SUMA_N (3069u - 1146u + 1u)
#define O4_C_MIN 123u
#define O4_C_N (2046u - 123u + 1u)
#else
/* sesgados: ea ∈ [-960, 990] → [63, 2013]; ea + eb ∈ [-900, 1020] → ba + bb ∈ [1146, 3066]; ec ∈ [-900, 1020] → [123, 2043] */
#define O4_AB_MIN 63u
#define O4_AB_N (2013u - 63u + 1u)
#define O4_SUMA_MIN 1146u
#define O4_SUMA_N (3066u - 1146u + 1u)
#define O4_C_MIN 123u
#define O4_C_N (2043u - 123u + 1u)
#endif

int ppcfp_fma_rapida(f64 x, f64 y, f64 z, f64* out) {
    u64 ux = ppcfp_bits(x), uy = ppcfp_bits(y), uz = ppcfp_bits(z);
    u32 bx = (u32)(ux >> 52) & 0x7FF, by = (u32)(uy >> 52) & 0x7FF, bz = (u32)(uz >> 52) & 0x7FF;
    if (bx - O4_AB_MIN >= O4_AB_N || by - O4_AB_MIN >= O4_AB_N)
        return (bx - 1u >= 0x7FEu || by - 1u >= 0x7FEu) ? PPCFP_O4_CLASE : PPCFP_O4_RANGO;
    if (bx + by - O4_SUMA_MIN >= O4_SUMA_N) return PPCFP_O4_RANGO;
    if (bz - O4_C_MIN >= O4_C_N && (uz << 1)) return (bz - 1u >= 0x7FEu) ? PPCFP_O4_CLASE : PPCFP_O4_RANGO;
    /* ExactMult: Veltkamp + Dekker */
    const f64 C = 134217729.0; /* 2^27 + 1 */
    f64 g = C * x, xh = g - (g - x), xl = x - xh;
    g = C * y;
    f64 yh = g - (g - y), yl = y - yh;
    f64 uh = x * y;
#if PPCFP_O4_MUTANTE == 5
    f64 ul = 0.0;
    (void)xl, (void)yl;
#else
    f64 ul = ((xh * yh - uh) + xh * yl + xl * yh) + xl * yl;
#endif
    /* ExactAdd (2Sum) */
    f64 th = z + uh;
#if PPCFP_O4_MUTANTE == 6
    f64 tl = uh - (th - z);
#else
    f64 bb = th - z, tl = (z - (th - bb)) + (uh - bb);
#endif
    /* v = RO(tl + ul): la suma, su error exacto (2Sum) y pruebas enteras */
    f64 s = tl + ul, sb = s - tl, e = (tl - (s - sb)) + (ul - sb);
    u64 us = ppcfp_bits(s), ue = ppcfp_bits(e);
#if PPCFP_O4_MUTANTE == 1
    (void)ue;
#elif PPCFP_O4_MUTANTE == 2
    if ((ue << 1) && !(us & 1)) us += 1;
#else
    if ((ue << 1) && !(us & 1)) us += ((ue ^ us) >> 63) ? ~0ull : 1ull; /* e del otro signo: hacia 0; del mismo: hacia fuera */
#endif
    *out = th + ppcfp_dbl(us);
    return PPCFP_O4_RAPIDO;
}

/* ---- el interruptor y los contadores ---- */
int ppcfp_o4_modo = -1;
u32 ppcfp_o4_cuenta[PPCFP_O4_N];
const char* const ppcfp_o4_nombre[PPCFP_O4_N] = {"llamadas", "rapido", "lento (SCON4_O4)", "caida: clase", "caida: rango"};

static void ppcfp_o4_informe(void) {
    int i;

    for (i = 0; i < PPCFP_O4_N; i++) fprintf(stderr, "O4 %-17s %10lu\n", ppcfp_o4_nombre[i], (unsigned long)ppcfp_o4_cuenta[i]);
}

/* SCON4_O4=rapido o vacío/sin definir → rápido; «lento» → la soft de siempre; cualquier otro valor → lento, con un aviso (en T9.4 R vio
 * que «0»/«off» encendían O2). SCON4_O4_CUENTAS=1: los contadores a stderr al salir. */
int ppcfp_o4_iniciar(void) {
    const char* v = getenv("SCON4_O4");
    const char* c = getenv("SCON4_O4_CUENTAS");

    ppcfp_o4_modo = (v == NULL || v[0] == 0 || strcmp(v, "rapido") == 0) ? 1 : 0;
    if (!ppcfp_o4_modo && strcmp(v, "lento") != 0) fprintf(stderr, "SCON4_O4=«%s» no es «rapido» ni «lento»: lento\n", v);
    if (c != NULL && c[0] == '1') atexit(ppcfp_o4_informe);
    return ppcfp_o4_modo;
}

void ppcfp_o4_fijar(int on) { ppcfp_o4_modo = on != 0; }

void ppcfp_o4_cuentas_cero(void) { memset(ppcfp_o4_cuenta, 0, sizeof(ppcfp_o4_cuenta)); }

/* La fma soft de todo el port: el camino rápido si el prefiltro lo deja; si no (o con SCON4_O4=lento), la lenta. Mismos bits siempre. */
f64 ppcfp_fma_soft(f64 x, f64 y, f64 z, int ftz) {
    int m = ppcfp_o4_modo;
    f64 r;
    int c;

    if (m < 0) m = ppcfp_o4_iniciar();
    ppcfp_o4_cuenta[PPCFP_O4_LLAMADAS]++;
    if (!m) {
        ppcfp_o4_cuenta[PPCFP_O4_LENTO]++;
        return ppcfp_fma_lenta(x, y, z, ftz);
    }
    c = ppcfp_fma_rapida(x, y, z, &r);
    ppcfp_o4_cuenta[c]++;
    return c == PPCFP_O4_RAPIDO ? r : ppcfp_fma_lenta(x, y, z, ftz);
}
