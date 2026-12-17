/* RKO (21/10/26 22:25) — T5.72 (herramientas): atan y atan2 de MSL (la libc del juego) bit a bit y sin la libm del host.
 *
 * El juego llama al atan2 de MSL del DOL (0x801966B4, que solo salta a __ieee754_atan2 en 0x80193508; este usa atan en
 * 0x80195D94). Hasta T5.71 el C del port usaba el de la libm del host: en Linux (glibc) coincide con el de MSL tras el frsp
 * en los 65 280 pares de enteros del stick, pero nada lo garantiza en Windows ni en la Vita (ADR 005). Aquí van escritas
 * desde el asm del DOL (build/G4NJDA/asm/MSL_C/e_atan2.s y s_atan.s), con las mismas operaciones y en el mismo orden:
 *   - MWCC fusiona en fmadd/fmsub/fnmsub el polinomio de atan, «2·x − 1», «1 + 1,5·x», «x − x·(s1+s2)» y
 *     «x·(s1+s2) − atanlo»: aquí, PPC_FMADD/PPC_FMSUB de ppcfp.h (un solo redondeo);
 *   - el resto (fadd, fsub, fmul, fdiv) en doble con el NaN de Gekko (el de frA, si no el de frB, silenciados; si la
 *     operación lo genera, el NaN por defecto), como ppcfp_nan2; fneg y fabs solo tocan el bit de signo (también en NaN);
 *   - las constantes, las del DOL (atanhi 0x802057E8, atanlo 0x80205808, aT 0x80205828 y las de .sdata2): «π/2 + 0,5·pi_lo»
 *     y «π + tiny» del original ya vienen plegadas por MWCC (π/2 y π).
 * Corre con FPSCR.NI = 1 como todo el juego (subnormales → 0, ppcfp.h): las operaciones de C del host lo respetan igual
 * que el intérprete de ppcdiff.
 * Validado contra el asm del DOL con el intérprete de ppcdiff: los 65 536 pares de enteros del stick, floats y dobles
 * aleatorios y los casos especiales (build/t572/herramientas/atan2/).
 *
 * RKO (22/10/26 10:53) — T5.73 (libm): el resto de la libm de MSL que usa el juego, escrita igual desde el asm del DOL
 * (build/G4NJDA/asm/MSL_C): sin/cos/tan con __ieee754_rem_pio2, __kernel_rem_pio2 (solo prec = 2, la única que se usa) y
 * los núcleos k_sin/k_cos/k_tan; sinf/cosf/tanf (math_ppc: la doble y frsp); asin, acos, exp, log, pow, fmod, floor,
 * ldexp, copysign y la sqrt de math_ppc (frsqrte y 3 pasos de Newton, redondeada a simple: NO es la raíz IEEE). Detalles
 * de MSL que el asm deja ver y que la libm del host no tiene:
 *   - asin/acos de |x| > 1 o NaN, y pow de negativo a no entero, devuelven __float_nan (0x7FFFFFFF en simple); pow y log
 *     de un negativo ponen errno = EDOM (0x21) en la RAM de consola (errno, .sbss 0x802777B0);
 *   - asin, acos y pow(x, 0,5) usan una raíz en línea (frsqrte y 4 pasos en doble, sin frsp);
 *   - pow con |y| > 2^31 devuelve +inf o 0 sin signo (fdlibm 5.3, sin el «s»); (±1)^±inf = NaN;
 *   - fmod no multiplica por 1 su resultado subnormal (con NI = 1 no se pierde); log divide por un «zero» de .sbss;
 *   - las constantes plegadas por MWCC (pio2_hi + pio2_lo, huge·huge = +inf, tiny·tiny = 0…).
 * Los fmadd/fmsub/fnmsub de MWCC van con PPC_FMADD/PPC_FMSUB (un solo redondeo, con el fma() del host: ver la nota de
 * plataformas en build/t573/libm/) y el resto en doble con el NaN de Gekko (msl_add…). Validado contra el asm del DOL
 * interpretado (build/t573/libm/mslchk.c): 10 M argumentos al azar por función y los bordes, con NI a 1 y a 0. */
#include "dolvars.h"
#include "guest/gmem.h"
#include "guest/ppcfp.h"

f64 msl_atan(f64 x);
f64 msl_atan2(f64 y, f64 x);
f64 msl_sin(f64 x);
f64 msl_cos(f64 x);
f64 msl_tan(f64 x);
f32 msl_sinf(f32 x);
f32 msl_cosf(f32 x);
f32 msl_tanf(f32 x);
f64 msl_asin(f64 x);
f64 msl_acos(f64 x);
f64 msl_exp(f64 x);
f64 msl_log(f64 x);
f64 msl_pow(f64 x, f64 y);
f64 msl_fmod(f64 x, f64 y);
f64 msl_floor(f64 x);
f64 msl_ldexp(f64 x, s32 n);
f64 msl_copysign(f64 x, f64 y);
f64 msl_sqrt(f64 x);

#define MSL_SIGN 0x8000000000000000ull

static const u64 atanhi_b[4] = {0x3FDDAC670561BB4Full, 0x3FE921FB54442D18ull, 0x3FEF730BD281F69Bull,
                                0x3FF921FB54442D18ull};
static const u64 atanlo_b[4] = {0x3C7A2B7F222F65E2ull, 0x3C81A62633145C07ull, 0x3C7007887AF0CBBDull,
                                0x3C91A62633145C07ull};
static const u64 aT_b[11] = {0x3FD555555555550Dull, 0xBFC999999998EBC4ull, 0x3FC24924920083FFull, 0xBFBC71C6FE231671ull,
                             0x3FB745CDC54C206Eull, 0xBFB3B0F2AF749A6Dull, 0x3FB10D66A0D03D51ull, 0xBFADDE2D52DEFD9Aull,
                             0x3FA97B4B24760DEBull, 0xBFA2B4442C6A6C2Full, 0x3F90AD3AE322DA11ull};

#define K(b) ppcfp_dbl(b)
#define ATANHI(i) K(atanhi_b[i])
#define ATANLO(i) K(atanlo_b[i])
#define AT(i)     K(aT_b[i])
#define HUGE_     K(0x7E37E43C8800759Cull)   /* 1e300 (@100 de s_atan) */
#define ONE       K(0x3FF0000000000000ull)
#define TWO       K(0x4000000000000000ull)
#define ONE_HALF  K(0x3FF8000000000000ull)
#define MONE      K(0xBFF0000000000000ull)
#define PI        K(0x400921FB54442D18ull)   /* @127 de e_atan2; @128 = −π */
#define PI_O_2    K(0x3FF921FB54442D18ull)   /* @130; @129 = −π/2 */
#define PI_O_4    K(0x3FE921FB54442D18ull)   /* @131; @132 = −π/4 */
#define PI3_O_4   K(0x4002D97C7F3321D2ull)   /* @133; @134 = −3π/4 */
#define PI_LO     K(0x3CA1A62633145C07ull)   /* @137 */

static inline s32 msl_hi(f64 d) { return (s32)(ppcfp_bits(d) >> 32); }
static inline u32 msl_lo(f64 d) { return (u32)ppcfp_bits(d); }
static inline f64 msl_neg(f64 d) { return ppcfp_dbl(ppcfp_bits(d) ^ MSL_SIGN); }    /* fneg */
static inline f64 msl_abs(f64 d) { return ppcfp_dbl(ppcfp_bits(d) & ~MSL_SIGN); }   /* fabs */
static inline f64 msl_add(f64 a, f64 b) { return ppcfp_nan2(a + b, a, b); }          /* fadd frD, a, b */
static inline f64 msl_sub(f64 a, f64 b) { return ppcfp_nan2(a - b, a, b); }          /* fsub */
static inline f64 msl_mul(f64 a, f64 c) { return ppcfp_nan2(a * c, a, c); }          /* fmul frD, a, c */
static inline f64 msl_div(f64 a, f64 b) { return ppcfp_nan2(a / b, a, b); }          /* fdiv */
/* fnmsub frD, a, c, b = −(a·c − b) con un solo redondeo; un NaN no cambia de signo (como PPC_FNMSUBS) */
static inline f64 msl_fnmsub(f64 a, f64 c, f64 b) {
    f64 r = PPC_FMSUB(a, c, b);
    return isnan(r) ? r : -r;
}

/* atan (s_atan.c de MSL, 0x80195D94) */
f64 msl_atan(f64 x) {
    s32 hx = msl_hi(x), ix = hx & 0x7FFFFFFF, id;
    f64 t, z, w, s1, s2, e0, e1, e2, e3, o0, o1, o2;

    if (ix >= 0x44100000) {   /* |x| ≥ 2^66 */
        if (ix > 0x7FF00000 || (ix == 0x7FF00000 && msl_lo(x) != 0)) return msl_add(x, x);   /* NaN */
        if (hx > 0) return msl_add(ATANHI(3), ATANLO(3));
        return msl_sub(msl_neg(ATANHI(3)), ATANLO(3));
    }
    if (ix < 0x3FDC0000) {   /* |x| < 0,4375 */
        if (ix < 0x3E200000 && msl_add(HUGE_, x) > ONE) return x;   /* |x| < 2^-29 (fcmpo + ble: sin NaN aquí) */
        id = -1;
        t = x;
    } else {
        f64 ax = msl_abs(x);

        if (ix < 0x3FF30000) {       /* |x| < 1,1875 */
            if (ix < 0x3FE60000) {   /* 7/16 ≤ |x| < 11/16: (2·x − 1) / (2 + x) */
                id = 0;
                t = msl_div(PPC_FMSUB(TWO, ax, ONE), msl_add(TWO, ax));
            } else {                 /* 11/16 ≤ |x| < 19/16: (x − 1) / (1 + x) */
                id = 1;
                t = msl_div(msl_sub(ax, ONE), msl_add(ONE, ax));
            }
        } else if (ix < 0x40038000) {   /* |x| < 2,4375: (x − 1,5) / (1,5·x + 1) */
            id = 2;
            t = msl_div(msl_sub(ax, ONE_HALF), PPC_FMADD(ONE_HALF, ax, ONE));
        } else {                        /* 2,4375 ≤ |x| < 2^66: −1/x */
            id = 3;
            t = msl_div(MONE, ax);
        }
    }
    /* polinomio en el orden del asm (fmadd frD, w, frC, frB = w·frC + frB) */
    z = msl_mul(t, t);
    w = msl_mul(z, z);
    e0 = PPC_FMADD(w, AT(10), AT(8));
    o0 = PPC_FMADD(w, AT(9), AT(7));
    e1 = PPC_FMADD(w, e0, AT(6));
    o1 = PPC_FMADD(w, o0, AT(5));
    e2 = PPC_FMADD(w, e1, AT(4));
    o2 = PPC_FMADD(w, o1, AT(3));
    e3 = PPC_FMADD(w, e2, AT(2));
    o2 = PPC_FMADD(w, o2, AT(1));
    e3 = PPC_FMADD(w, e3, AT(0));
    s2 = msl_mul(w, o2);
    s1 = msl_mul(z, e3);
    if (id < 0) return msl_fnmsub(t, msl_add(s1, s2), t);   /* x − x·(s1+s2) */
    z = msl_sub(ATANHI(id), msl_sub(PPC_FMSUB(t, msl_add(s1, s2), ATANLO(id)), t));
    return hx < 0 ? msl_neg(z) : z;
}

/* atan2 (w_atan2.c → __ieee754_atan2 de e_atan2.c, 0x80193508) */
f64 msl_atan2(f64 y, f64 x) {
    s32 hx = msl_hi(x), hy = msl_hi(y), m, k;
    u32 lx = msl_lo(x), ly = msl_lo(y), ix = (u32)hx & 0x7FFFFFFFu, iy = (u32)hy & 0x7FFFFFFFu;
    f64 z;

    if ((ix | ((lx | (0u - lx)) >> 31)) > 0x7FF00000u || (iy | ((ly | (0u - ly)) >> 31)) > 0x7FF00000u)
        return msl_add(x, y);                                     /* x o y NaN */
    if ((((u32)hx - 0x3FF00000u) | lx) == 0) return msl_atan(y);   /* x = 1 */
    m = (s32)((((u32)hx >> 30) & 2u) | ((u32)hy >> 31));           /* 2·signo(x) + signo(y) */
    if ((iy | ly) == 0) {   /* y = ±0 */
        if (m == 2) return PI;
        if (m == 3) return msl_neg(PI);
        return y;           /* m = 0, 1 */
    }
    if ((ix | lx) == 0) return hy < 0 ? msl_neg(PI_O_2) : PI_O_2;   /* x = ±0 */
    if (ix == 0x7FF00000u) {   /* x = ±inf */
        if (iy == 0x7FF00000u) {
            switch (m) {
            case 0: return PI_O_4;
            case 1: return msl_neg(PI_O_4);
            case 2: return PI3_O_4;
            default: return msl_neg(PI3_O_4);
            }
        }
        switch (m) {
        case 0: return K(0);
        case 1: return K(MSL_SIGN);
        case 2: return PI;
        default: return msl_neg(PI);
        }
    }
    if (iy == 0x7FF00000u) return hy < 0 ? msl_neg(PI_O_2) : PI_O_2;   /* y = ±inf */
    k = (s32)(iy - ix) >> 20;
    if (k > 60) z = PI_O_2;                        /* |y/x| > 2^60 */
    else if (hx < 0 && k < -60) z = K(0);          /* |y|/x < −2^60 */
    else z = msl_atan(msl_abs(msl_div(y, x)));
    switch (m) {
    case 0: return z;
    case 1: return msl_neg(z);                     /* xoris del signo en la palabra alta */
    case 2: return msl_sub(PI, msl_sub(z, PI_LO));
    default: return msl_sub(msl_sub(z, PI_LO), PI);
    }
}

/* ===================================================================================================================
 * RKO (22/10/26 10:53) — T5.73 (libm): el resto de la libm de MSL (ver la cabecera del fichero)
 * =================================================================================================================== */
#define HALF       K(0x3FE0000000000000ull)
#define THREE      K(0x4008000000000000ull)
#define ZERO       K(0)
#define INF        K(0x7FF0000000000000ull)
#define MSL_HUGE   K(0x7E37E43C8800759Cull)   /* 1e300 */
#define MSL_TINY   K(0x01A56E1FC2F8F359ull)   /* 1e-300 */
#define TWO24      K(0x4170000000000000ull)
#define TWON24     K(0x3E70000000000000ull)

static inline f64 msl_mkd(u32 hi, u32 lo) { return ppcfp_dbl((u64)hi << 32 | lo); }
static inline f64 msl_sethi(f64 d, u32 hi) { return ppcfp_dbl((ppcfp_bits(d) & 0xFFFFFFFFull) | (u64)hi << 32); }
static inline f64 msl_setlo(f64 d, u32 lo) { return ppcfp_dbl((ppcfp_bits(d) & ~0xFFFFFFFFull) | lo); }
/* __float_nan de MSL (.sdata 0x80276B80, 0x7FFFFFFF): lfs en doble */
static inline f64 msl_float_nan(void) { return (f64)DP(gf32, DV_ADDR_guest___float_nan)->v; }
static inline void msl_edom(void) { DP(gs32, DV_ADDR_guest_errno)->v = 0x21; }

/* raíz en línea de MSL (math_ppc.h) en e_acos, e_asin y e_pow: frsqrte y 4 pasos de Newton en doble (g = 0,5·g·(3 − x·g²),
 * con «3 − x·g²» en fnmsub), x·g sin frsp; x = ±0 → +0; negativo o NaN → __float_nan (la rama de __float_huge del
 * original no se alcanza: va detrás de un «x == 0» ya descartado) */
static f64 msl_sqrt_inl(f64 x) {
    f64 g, t;
    int k;

    if (x > ZERO) {
        g = PPC_FRSQRTE(x);
        for (k = 0; k < 4; k++) {
            t = msl_mul(g, g);
            g = msl_mul(HALF, g);
            t = msl_fnmsub(x, t, THREE);
            g = msl_mul(g, t);
        }
        return msl_mul(x, g);
    }
    if (ZERO == x) return ZERO;
    return msl_float_nan();
}

/* sqrt de math_ppc.c (0x80196754): x ≤ 0 o NaN → x tal cual; si no, frsqrte, 3 pasos y x·g redondeado a simple
 * (frsp + stfs/lfs). La llama psInterpretParticle0. */
f64 msl_sqrt(f64 x) {
    f64 g, t;
    int k;

    if (!(x > ZERO)) return x;   /* fcmpo + ble con 0.0f */
    g = PPC_FRSQRTE(x);
    for (k = 0; k < 3; k++) {
        t = msl_mul(g, g);
        g = msl_mul(HALF, g);
        t = msl_fnmsub(x, t, THREE);
        g = msl_mul(g, t);
    }
    return (f64)PPC_FRSP(msl_mul(x, g));
}

/* copysign (s_copysign.c, 0x80195F94): rlwimi de la palabra alta */
f64 msl_copysign(f64 x, f64 y) {
    return msl_sethi(x, ((u32)msl_hi(x) & 0x7FFFFFFFu) | ((u32)msl_hi(y) & 0x80000000u));
}

/* ldexp (s_ldexp.c, 0x80196264): __fpclassify y luego el scalbn de fdlibm (sin errno) */
f64 msl_ldexp(f64 x, s32 n) {
    u32 hx = (u32)msl_hi(x), e = hx & 0x7FF00000u;
    s32 k;

    if (e == 0x7FF00000u) return x;   /* NaN o inf (clase ≤ 2) */
    if (ZERO == x) return x;          /* fcmpu con 0.0 (±0) */
    k = (s32)(e >> 20);
    if (k == 0) {                     /* subnormal */
        x = msl_mul(x, K(0x4350000000000000ull));   /* two54 */
        hx = (u32)msl_hi(x);
        k = (s32)((hx >> 20) & 0x7FF) - 54;
        if (n < -50000) return msl_mul(K(0x01A56E1FC2F8F359ull), x);   /* tiny·x */
    }
    if (k == 0x7FF) return msl_add(x, x);   /* no se alcanza */
    k += n;
    if (k > 0x7FE) return msl_mul(MSL_HUGE, msl_copysign(MSL_HUGE, x));
    if (k > 0) return msl_sethi(x, (hx & 0x800FFFFFu) | (u32)k << 20);
    if (k <= -54) {
        if (n > 50000) return msl_mul(MSL_HUGE, msl_copysign(MSL_HUGE, x));
        return msl_mul(MSL_TINY, msl_copysign(MSL_TINY, x));
    }
    k += 54;
    return msl_mul(K(0x3C90000000000000ull), msl_sethi(x, (hx & 0x800FFFFFu) | (u32)k << 20));   /* twom54·x */
}

/* floor (s_floor.c, 0x80196090) */
f64 msl_floor(f64 x) {
    s32 i0 = msl_hi(x), j0;
    u32 i1 = msl_lo(x), i, j;

    j0 = ((i0 >> 20) & 0x7FF) - 0x3FF;
    if (j0 < 20) {
        if (j0 < 0) {
            if (msl_add(MSL_HUGE, x) > ZERO) {
                if (i0 >= 0) {
                    i0 = 0, i1 = 0;
                } else if ((((u32)i0 & 0x7FFFFFFFu) | i1) != 0) {
                    i0 = (s32)0xBFF00000u, i1 = 0;
                }
            }
        } else {
            i = 0x000FFFFFu >> j0;
            if ((((u32)i0 & i) | i1) == 0) return x;
            if (msl_add(MSL_HUGE, x) > ZERO) {
                if (i0 < 0) i0 += 0x00100000 >> j0;
                i0 = (s32)((u32)i0 & ~i), i1 = 0;
            }
        }
    } else if (j0 > 51) {
        if (j0 == 0x400) return msl_add(x, x);   /* inf o NaN */
        return x;
    } else {
        i = 0xFFFFFFFFu >> (j0 - 20);
        if ((i1 & i) == 0) return x;
        if (msl_add(MSL_HUGE, x) > ZERO) {
            if (i0 < 0) {
                if (j0 == 20) {
                    i0 += 1;
                } else {
                    j = i1 + (1u << (52 - j0));
                    if (j < i1) i0 += 1;
                    i1 = j;
                }
            }
            i1 &= ~i;
        }
    }
    return msl_mkd((u32)i0, i1);
}

/* ---- sin, cos, tan ---- */
static const u32 msl_two_over_pi[66] = {
    0xA2F983, 0x6E4E44, 0x1529FC, 0x2757D1, 0xF534DD, 0xC0DB62, 0x95993C, 0x439041, 0xFE5163, 0xABDEBB, 0xC561B7,
    0x246E3A, 0x424DD2, 0xE00649, 0x2EEA09, 0xD1921C, 0xFE1DEB, 0x1CB129, 0xA73EE8, 0x8235F5, 0x2EBB44, 0x84E99C,
    0x7026B4, 0x5F7E41, 0x3991D6, 0x398353, 0x39F49C, 0x845F8B, 0xBDF928, 0x3B1FF8, 0x97FFDE, 0x05980F, 0xEF2F11,
    0x8B5A0A, 0x6D1F6D, 0x367ECF, 0x27CB09, 0xB74F46, 0x3F669E, 0x5FEA2D, 0x7527BA, 0xC7EBE5, 0xF17B3D, 0x0739F7,
    0x8A5292, 0xEA6BFB, 0x5FB11F, 0x8D5D08, 0x560330, 0x46FC7B, 0x6BABF0, 0xCFBC20, 0x9AF436, 0x1DA9E3, 0x91615E,
    0xE61B08, 0x659985, 0x5F14A0, 0x68408D, 0xFFD880, 0x4D7327, 0x310606, 0x1556CA, 0x73A8C9, 0x60E27B, 0xC08C6B};
static const u32 msl_npio2_hw[32] = {
    0x3FF921FB, 0x400921FB, 0x4012D97C, 0x401921FB, 0x401F6A7A, 0x4022D97C, 0x4025FDBB, 0x402921FB,
    0x402C463A, 0x402F6A7A, 0x4031475C, 0x4032D97C, 0x40346B9C, 0x4035FDBB, 0x40378FDB, 0x403921FB,
    0x403AB41B, 0x403C463A, 0x403DD85A, 0x403F6A7A, 0x40407E4C, 0x4041475C, 0x4042106C, 0x4042D97C,
    0x4043A28C, 0x40446B9C, 0x404534AC, 0x4045FDBB, 0x4046C6CB, 0x40478FDB, 0x404858EB, 0x404921FB};
static const u64 msl_PIo2_b[8] = {0x3FF921FB40000000ull, 0x3E74442D00000000ull, 0x3CF8469880000000ull,
                                  0x3B78CC5160000000ull, 0x39F01B8380000000ull, 0x387A252040000000ull,
                                  0x36E3822280000000ull, 0x3569F31D00000000ull};

/* __kernel_rem_pio2 (k_rem_pio2.c, 0x80194C8C) con prec = 2 (jk = init_jk[2] = 4): la única forma en que la llama
 * __ieee754_rem_pio2. Sumas «fw += a·b» en fmadd; «z − two24·fw» y «z − 8·floor(z/8)» en fnmsub; ldexp y floor de MSL. */
static s32 msl_k_rem_pio2(const f64* x, f64* y, s32 e0, s32 nx) {
    s32 jz, jx, jv, jp, jk, carry, n, iq[20], i, j, k, m, q0, ih;
    f64 z, fw, f[20], fq[20], q[20];

    jk = 4;
    jp = jk;
    jx = nx - 1;
    jv = (e0 - 3) / 24;
    if (jv < 0) jv = 0;
    q0 = e0 - 24 * (jv + 1);
    j = jv - jx;
    m = jx + jk;
    for (i = 0; i <= m; i++, j++) f[i] = j < 0 ? ZERO : (f64)(s32)msl_two_over_pi[j];
    for (i = 0; i <= jk; i++) {
        for (j = 0, fw = ZERO; j <= jx; j++) fw = PPC_FMADD(x[j], f[jx + i - j], fw);
        q[i] = fw;
    }
    jz = jk;
recompute:
    for (i = 0, j = jz, z = q[jz]; j > 0; i++, j--) {
        fw = (f64)PPC_FCTIWZ(msl_mul(TWON24, z));
        iq[i] = PPC_FCTIWZ(msl_fnmsub(TWO24, fw, z));
        z = msl_add(fw, q[j - 1]);
    }
    z = msl_ldexp(z, q0);
    z = msl_fnmsub(K(0x4020000000000000ull), msl_floor(msl_mul(K(0x3FC0000000000000ull), z)), z);   /* z − 8·floor(z/8) */
    n = PPC_FCTIWZ(z);
    z = msl_sub(z, (f64)n);
    ih = 0;
    if (q0 > 0) {
        i = iq[jz - 1] >> (24 - q0);
        n += i;
        iq[jz - 1] -= (s32)((u32)i << (24 - q0));
        ih = iq[jz - 1] >> (23 - q0);
    } else if (q0 == 0) {
        ih = iq[jz - 1] >> 23;
    } else if (z >= HALF) {
        ih = 2;
    }
    if (ih > 0) {
        n += 1;
        carry = 0;
        for (i = 0; i < jz; i++) {
            j = iq[i];
            if (carry == 0) {
                if (j != 0) {
                    carry = 1;
                    iq[i] = 0x1000000 - j;
                }
            } else {
                iq[i] = 0xFFFFFF - j;
            }
        }
        if (q0 > 0) {
            switch (q0) {
            case 1: iq[jz - 1] &= 0x7FFFFF; break;
            case 2: iq[jz - 1] &= 0x3FFFFF; break;
            }
        }
        if (ih == 2) {
            z = msl_sub(ONE, z);
            if (carry != 0) z = msl_sub(z, msl_ldexp(ONE, q0));
        }
    }
    if (z == ZERO) {   /* ¿hay que recalcular? */
        j = 0;
        for (i = jz - 1; i >= jk; i--) j |= iq[i];
        if (j == 0) {
            for (k = 1; iq[jk - k] == 0; k++)
                ;
            for (i = jz + 1; i <= jz + k; i++) {
                f[jx + i] = (f64)(s32)msl_two_over_pi[jv + i];
                for (j = 0, fw = ZERO; j <= jx; j++) fw = PPC_FMADD(x[j], f[jx + i - j], fw);
                q[i] = fw;
            }
            jz += k;
            goto recompute;
        }
    }
    if (z == ZERO) {   /* quitar los términos nulos */
        jz -= 1;
        q0 -= 24;
        while (iq[jz] == 0) {
            jz--;
            q0 -= 24;
        }
    } else {           /* partir z en trozos de 24 bits */
        z = msl_ldexp(z, -q0);
        if (z >= TWO24) {
            fw = (f64)PPC_FCTIWZ(msl_mul(TWON24, z));
            iq[jz] = PPC_FCTIWZ(msl_fnmsub(TWO24, fw, z));
            jz += 1;
            q0 += 24;
            iq[jz] = PPC_FCTIWZ(fw);
        } else {
            iq[jz] = PPC_FCTIWZ(z);
        }
    }
    fq[0] = ZERO;   /* (para el aviso de GCC: jz ≥ 0 siempre y el bucle de abajo lo escribe) */
    fw = msl_ldexp(ONE, q0);
    for (i = jz; i >= 0; i--) {
        q[i] = msl_mul(fw, (f64)iq[i]);
        fw = msl_mul(fw, TWON24);
    }
    for (i = jz; i >= 0; i--) {
        for (fw = ZERO, k = 0; k <= jp && k <= jz - i; k++) fw = PPC_FMADD(K(msl_PIo2_b[k]), q[i + k], fw);
        fq[jz - i] = fw;
    }
    fw = ZERO;
    for (i = jz; i >= 0; i--) fw = msl_add(fw, fq[i]);
    y[0] = ih == 0 ? fw : msl_neg(fw);
    fw = msl_sub(fq[0], fw);
    for (i = 1; i <= jz; i++) fw = msl_add(fw, fq[i]);
    y[1] = ih == 0 ? fw : msl_neg(fw);
    return n & 7;
}

#define PIO2_1  K(0x3FF921FB54400000ull)
#define PIO2_1T K(0x3DD0B4611A626331ull)
#define PIO2_2  K(0x3DD0B4611A600000ull)
#define PIO2_2T K(0x3BA3198A2E037073ull)
#define PIO2_3  K(0x3BA3198A2E000000ull)
#define PIO2_3T K(0x397B839A252049C1ull)

/* __ieee754_rem_pio2 (e_rem_pio2.c, 0x801947F8): x = n·π/2 + y[0] + y[1] */
static s32 msl_rem_pio2(f64 x, f64* y) {
    s32 hx = msl_hi(x), ix = hx & 0x7FFFFFFF, n, i, j, e0, nx;
    f64 z, w, t, r, fn, tx[3];

    if (ix <= 0x3FE921FB) {
        y[0] = x, y[1] = ZERO;
        return 0;
    }
    if (ix < 0x4002D97C) {   /* |x| < 3π/4: n = ±1 */
        if (hx > 0) {
            z = msl_sub(x, PIO2_1);
            if (ix != 0x3FF921FB) {
                y[0] = msl_sub(z, PIO2_1T);
                y[1] = msl_sub(msl_sub(z, y[0]), PIO2_1T);
            } else {
                z = msl_sub(z, PIO2_2);
                y[0] = msl_sub(z, PIO2_2T);
                y[1] = msl_sub(msl_sub(z, y[0]), PIO2_2T);
            }
            return 1;
        }
        z = msl_add(PIO2_1, x);
        if (ix != 0x3FF921FB) {
            y[0] = msl_add(PIO2_1T, z);
            y[1] = msl_add(PIO2_1T, msl_sub(z, y[0]));
        } else {
            z = msl_add(z, PIO2_2);
            y[0] = msl_add(PIO2_2T, z);
            y[1] = msl_add(PIO2_2T, msl_sub(z, y[0]));
        }
        return -1;
    }
    if (ix <= 0x413921FB) {   /* |x| ≲ 2^19·π/2 */
        t = msl_abs(x);
        n = PPC_FCTIWZ(PPC_FMADD(K(0x3FE45F306DC9C883ull), t, HALF));   /* t·2/π + 0,5 */
        fn = (f64)n;
        r = msl_fnmsub(PIO2_1, fn, t);
        w = msl_mul(PIO2_1T, fn);
        if (n < 32 && ix != (s32)msl_npio2_hw[n - 1]) {
            y[0] = msl_sub(r, w);
        } else {
            j = ix >> 20;
            y[0] = msl_sub(r, w);
            i = j - ((msl_hi(y[0]) >> 20) & 0x7FF);
            if (i > 16) {
                t = r;
                w = msl_mul(PIO2_2, fn);
                r = msl_sub(t, w);
                w = PPC_FMSUB(PIO2_2T, fn, msl_sub(msl_sub(t, r), w));
                y[0] = msl_sub(r, w);
                i = j - ((msl_hi(y[0]) >> 20) & 0x7FF);
                if (i > 49) {
                    t = r;
                    w = msl_mul(PIO2_3, fn);
                    r = msl_sub(t, w);
                    w = PPC_FMSUB(PIO2_3T, fn, msl_sub(msl_sub(t, r), w));
                    y[0] = msl_sub(r, w);
                }
            }
        }
        y[1] = msl_sub(msl_sub(r, y[0]), w);
        if (hx < 0) {
            y[0] = msl_neg(y[0]), y[1] = msl_neg(y[1]);
            return -n;
        }
        return n;
    }
    if (ix >= 0x7FF00000) {   /* inf o NaN */
        y[0] = y[1] = msl_sub(x, x);
        return 0;
    }
    e0 = (ix >> 20) - 1046;
    z = msl_mkd((u32)ix - ((u32)e0 << 20), msl_lo(x));
    for (i = 0; i < 2; i++) {
        tx[i] = (f64)PPC_FCTIWZ(z);
        z = msl_mul(TWO24, msl_sub(z, tx[i]));
    }
    tx[2] = z;
    nx = 3;
    while (tx[nx - 1] == ZERO) nx--;
    n = msl_k_rem_pio2(tx, y, e0, nx);
    if (hx < 0) {
        y[0] = msl_neg(y[0]), y[1] = msl_neg(y[1]);
        return -n;
    }
    return n;
}

/* __kernel_sin (k_sin.c, 0x80195AE0) */
static f64 msl_k_sin(f64 x, f64 y, s32 iy) {
    s32 ix = msl_hi(x) & 0x7FFFFFFF;
    f64 z, v, r, t;

    if (ix < 0x3E400000 && PPC_FCTIWZ(x) == 0) return x;
    z = msl_mul(x, x);
    r = PPC_FMADD(K(0x3DE5D93A5ACFD57Cull), z, K(0xBE5AE5E68A2B9CEBull));   /* S6·z + S5 */
    v = msl_mul(z, x);
    r = PPC_FMADD(z, r, K(0x3EC71DE357B1FE7Dull));   /* S4 */
    r = PPC_FMADD(z, r, K(0xBF2A01A019C161D5ull));   /* S3 */
    r = PPC_FMADD(z, r, K(0x3F8111111110F8A6ull));   /* S2 */
    if (iy == 0) return PPC_FMADD(v, PPC_FMADD(z, r, K(0xBFC5555555555549ull)), x);   /* x + v·(S1 + z·r) */
    t = PPC_FMSUB(HALF, y, msl_mul(v, r));
    t = PPC_FMSUB(z, t, y);
    t = msl_fnmsub(K(0xBFC5555555555549ull), v, t);   /* (z·(y/2 − v·r) − y) − v·S1 */
    return msl_sub(x, t);
}

/* __kernel_cos (k_cos.c, 0x80194B98) */
static f64 msl_k_cos(f64 x, f64 y) {
    s32 ix = msl_hi(x) & 0x7FFFFFFF;
    f64 z, r, qx, hz, a, t;

    if (ix < 0x3E400000 && PPC_FCTIWZ(x) == 0) return ONE;
    z = msl_mul(x, x);
    r = PPC_FMADD(K(0xBDA8FAE9BE8838D4ull), z, K(0x3E21EE9EBDB4B1C4ull));   /* C6·z + C5 */
    r = PPC_FMADD(z, r, K(0xBE927E4F809C52ADull));   /* C4 */
    r = PPC_FMADD(z, r, K(0x3EFA01A019CB1590ull));   /* C3 */
    r = PPC_FMADD(z, r, K(0xBF56C16C16C15177ull));   /* C2 */
    r = PPC_FMADD(z, r, K(0x3FA555555555554Cull));   /* C1 */
    r = msl_mul(z, r);
    if (ix < 0x3FD33333) {   /* |x| < 0,3 */
        t = PPC_FMSUB(z, r, msl_mul(x, y));
        t = PPC_FMSUB(HALF, z, t);
        return msl_sub(ONE, t);
    }
    qx = ix > 0x3FE90000 ? K(0x3FD2000000000000ull) : msl_mkd((u32)ix - 0x00200000u, 0);   /* 0,28125 o x/4 */
    t = msl_mul(x, y);
    hz = PPC_FMSUB(HALF, z, qx);
    t = PPC_FMSUB(z, r, t);
    a = msl_sub(ONE, qx);
    return msl_sub(a, msl_sub(hz, t));
}

static const u64 msl_T_b[13] = {0x3FD5555555555563ull, 0x3FC111111110FE7Aull, 0x3FABA1BA1BB341FEull, 0x3F9664F48406D637ull,
                                0x3F8226E3E96E8493ull, 0x3F6D6D22C9560328ull, 0x3F57DBC8FEE08315ull, 0x3F4344D8F2F26501ull,
                                0x3F3026F71A8D1068ull, 0x3F147E88A03792A6ull, 0x3F12B80F32F0A7E9ull, 0xBEF375CBDB605373ull,
                                0x3EFB2A7074BF7AD4ull};
#define TT(i) K(msl_T_b[i])

/* __kernel_tan (k_tan.c, 0x80195B80; la de fdlibm 5.3) */
static f64 msl_k_tan(f64 x, f64 y, s32 iy) {
    s32 hx = msl_hi(x), ix = hx & 0x7FFFFFFF;
    f64 z, w, s, r, v, e, o, a, t;

    if (ix < 0x3E300000 && PPC_FCTIWZ(x) == 0) {   /* |x| < 2^-28 */
        if (((u32)ix | msl_lo(x) | (u32)(iy + 1)) == 0) return msl_div(ONE, msl_abs(x));
        if (iy == 1) return x;
        return msl_div(MONE, x);
    }
    if (ix >= 0x3FE59428) {   /* |x| ≥ 0,6744 */
        if (hx < 0) {
            x = msl_neg(x);
            y = msl_neg(y);
        }
        z = msl_sub(K(0x3FE921FB54442D18ull), x);   /* π/4 − x */
        w = msl_sub(K(0x3C81A62633145C07ull), y);   /* π/4 lo − y */
        x = msl_add(z, w);
        y = ZERO;
    }
    z = msl_mul(x, x);
    w = msl_mul(z, z);
    s = msl_mul(z, x);
    e = PPC_FMADD(w, TT(12), TT(10));
    o = PPC_FMADD(w, TT(11), TT(9));
    e = PPC_FMADD(w, e, TT(8));
    o = PPC_FMADD(w, o, TT(7));
    e = PPC_FMADD(w, e, TT(6));
    o = PPC_FMADD(w, o, TT(5));
    e = PPC_FMADD(w, e, TT(4));
    o = PPC_FMADD(w, o, TT(3));
    e = PPC_FMADD(w, e, TT(2));
    o = PPC_FMADD(w, o, TT(1));   /* r */
    v = msl_mul(z, e);
    r = PPC_FMADD(s, msl_add(o, v), y);
    r = PPC_FMADD(z, r, y);
    r = PPC_FMADD(TT(0), s, r);
    w = msl_add(x, r);
    if (ix >= 0x3FE59428) {
        v = (f64)iy;
        t = msl_div(msl_mul(w, w), msl_add(w, v));
        t = msl_sub(x, msl_sub(t, r));
        t = msl_fnmsub(TWO, t, v);   /* v − 2·(x − (w²/(w+v) − r)) */
        return msl_mul((f64)(1 - (s32)(((u32)hx >> 30) & 2)), t);
    }
    if (iy == 1) return w;
    z = msl_setlo(w, 0);   /* −1/(x + r) con precisión */
    a = msl_div(MONE, w);
    t = msl_setlo(a, 0);
    v = msl_sub(r, msl_sub(z, x));
    s = PPC_FMADD(t, z, ONE);
    s = PPC_FMADD(t, v, s);
    return PPC_FMADD(a, s, t);
}

/* sin (s_sin.c, 0x80196524) */
f64 msl_sin(f64 x) {
    s32 ix = msl_hi(x) & 0x7FFFFFFF, n;
    f64 y[2];

    if (ix <= 0x3FE921FB) return msl_k_sin(x, ZERO, 0);
    if (ix >= 0x7FF00000) return msl_sub(x, x);
    n = msl_rem_pio2(x, y);
    switch (n & 3) {
    case 0: return msl_k_sin(y[0], y[1], 1);
    case 1: return msl_k_cos(y[0], y[1]);
    case 2: return msl_neg(msl_k_sin(y[0], y[1], 1));
    default: return msl_neg(msl_k_cos(y[0], y[1]));
    }
}

/* cos (s_cos.c, 0x80195FBC) */
f64 msl_cos(f64 x) {
    s32 ix = msl_hi(x) & 0x7FFFFFFF, n;
    f64 y[2];

    if (ix <= 0x3FE921FB) return msl_k_cos(x, ZERO);
    if (ix >= 0x7FF00000) return msl_sub(x, x);
    n = msl_rem_pio2(x, y);
    switch (n & 3) {
    case 0: return msl_k_cos(y[0], y[1]);
    case 1: return msl_neg(msl_k_sin(y[0], y[1], 1));
    case 2: return msl_neg(msl_k_cos(y[0], y[1]));
    default: return msl_k_sin(y[0], y[1], 1);
    }
}

/* tan (s_tan.c, 0x801965FC) */
f64 msl_tan(f64 x) {
    s32 ix = msl_hi(x) & 0x7FFFFFFF, n;
    f64 y[2];

    if (ix <= 0x3FE921FB) return msl_k_tan(x, ZERO, 1);
    if (ix >= 0x7FF00000) return msl_sub(x, x);
    n = msl_rem_pio2(x, y);
    return msl_k_tan(y[0], y[1], 1 - ((n & 1) << 1));
}

/* sinf/cosf/tanf (math_ppc.c): la doble y frsp */
f32 msl_sinf(f32 x) { return PPC_FRSP(msl_sin(x)); }
f32 msl_cosf(f32 x) { return PPC_FRSP(msl_cos(x)); }
f32 msl_tanf(f32 x) { return PPC_FRSP(msl_tan(x)); }

/* ---- asin, acos ---- */
#define PS0 K(0x3FC5555555555555ull)
#define PS1 K(0xBFD4D61203EB6F7Dull)
#define PS2 K(0x3FC9C1550E884455ull)
#define PS3 K(0xBFA48228B5688F3Bull)
#define PS4 K(0x3F49EFE07501B288ull)
#define PS5 K(0x3F023DE10DFDF709ull)
#define QS1 K(0xC0033A271C8A2D4Bull)
#define QS2 K(0x40002AE59C598AC8ull)
#define QS3 K(0xBFE6066C1B8D0159ull)
#define QS4 K(0x3FB3B8C5B12E9282ull)
#define PIO2_HI K(0x3FF921FB54442D18ull)
#define PIO2_LO K(0x3C91A62633145C07ull)

/* acos (w_acos.c → __ieee754_acos de e_acos.c, 0x80192F94) */
f64 msl_acos(f64 x) {
    s32 hx = msl_hi(x), ix = hx & 0x7FFFFFFF;
    f64 z, p, q, r, s, w, c, df, a, b;

    if (ix >= 0x3FF00000) {
        if ((((u32)ix - 0x3FF00000u) | msl_lo(x)) == 0) return hx > 0 ? ZERO : PI;
        return msl_float_nan();   /* |x| > 1 o NaN */
    }
    if (ix < 0x3FE00000) {   /* |x| < 0,5 */
        if (ix <= 0x3C600000) return PIO2_HI;
        z = msl_mul(x, x);
        a = PPC_FMADD(PS5, z, PS4);
        b = PPC_FMADD(QS4, z, QS3);
        a = PPC_FMADD(z, a, PS3);
        a = PPC_FMADD(z, a, PS2);
        b = PPC_FMADD(z, b, QS2);
        a = PPC_FMADD(z, a, PS1);
        b = PPC_FMADD(z, b, QS1);
        a = PPC_FMADD(z, a, PS0);
        q = PPC_FMADD(z, b, ONE);
        p = msl_mul(z, a);
        r = msl_div(p, q);
        return msl_sub(PIO2_HI, msl_sub(x, msl_fnmsub(x, r, PIO2_LO)));   /* π/2 hi − (x − (π/2 lo − x·r)) */
    }
    if (hx < 0) {   /* x < −0,5 */
        z = msl_mul(HALF, msl_add(ONE, x));
        a = PPC_FMADD(PS5, z, PS4);
        b = PPC_FMADD(QS4, z, QS3);
        a = PPC_FMADD(z, a, PS3);
        b = PPC_FMADD(z, b, QS2);
        a = PPC_FMADD(z, a, PS2);
        b = PPC_FMADD(z, b, QS1);
        a = PPC_FMADD(z, a, PS1);
        q = PPC_FMADD(z, b, ONE);
        a = PPC_FMADD(z, a, PS0);
        p = msl_mul(z, a);
        s = msl_sqrt_inl(z);
        r = msl_div(p, q);
        w = PPC_FMSUB(r, s, PIO2_LO);
        return msl_fnmsub(TWO, msl_add(s, w), PI);   /* π − 2·(s + w) */
    }
    /* x > 0,5 */
    z = msl_mul(HALF, msl_sub(ONE, x));
    s = msl_sqrt_inl(z);
    a = PPC_FMADD(PS5, z, PS4);
    df = msl_setlo(s, 0);
    a = PPC_FMADD(z, a, PS3);
    c = msl_fnmsub(df, df, z);   /* z − df² */
    a = PPC_FMADD(z, a, PS2);
    b = PPC_FMADD(QS4, z, QS3);
    a = PPC_FMADD(z, a, PS1);
    b = PPC_FMADD(z, b, QS2);
    a = PPC_FMADD(z, a, PS0);
    b = PPC_FMADD(z, b, QS1);
    w = msl_add(s, df);
    p = msl_mul(z, a);
    q = PPC_FMADD(z, b, ONE);
    c = msl_div(c, w);
    r = msl_div(p, q);
    w = PPC_FMADD(r, s, c);
    return msl_mul(TWO, msl_add(df, w));
}

/* asin (w_asin.c → __ieee754_asin de e_asin.c, 0x801932A4) */
f64 msl_asin(f64 x) {
    s32 hx = msl_hi(x), ix = hx & 0x7FFFFFFF;
    f64 t, w, p, q, c, r, s, a, b;

    if (ix >= 0x3FF00000) {
        if ((((u32)ix - 0x3FF00000u) | msl_lo(x)) == 0) return PPC_FMADD(PIO2_HI, x, msl_mul(PIO2_LO, x));
        return msl_float_nan();   /* |x| > 1 o NaN */
    }
    if (ix < 0x3FE00000) {   /* |x| < 0,5 */
        if (ix < 0x3E400000) {
            if (msl_add(MSL_HUGE, x) > ONE) return x;
            t = ZERO;   /* no se alcanza (el asm seguiría con f2 sin iniciar) */
        } else {
            t = msl_mul(x, x);
        }
        a = PPC_FMADD(PS5, t, PS4);
        a = PPC_FMADD(t, a, PS3);
        b = PPC_FMADD(QS4, t, QS3);
        a = PPC_FMADD(t, a, PS2);
        b = PPC_FMADD(t, b, QS2);
        a = PPC_FMADD(t, a, PS1);
        b = PPC_FMADD(t, b, QS1);
        a = PPC_FMADD(t, a, PS0);
        q = PPC_FMADD(t, b, ONE);
        p = msl_mul(t, a);
        w = msl_div(p, q);
        return PPC_FMADD(x, w, x);
    }
    /* 0,5 ≤ |x| < 1 */
    w = msl_sub(ONE, msl_abs(x));
    t = msl_mul(HALF, w);
    a = PPC_FMADD(PS5, t, PS4);
    b = PPC_FMADD(QS4, t, QS3);
    a = PPC_FMADD(t, a, PS3);
    b = PPC_FMADD(t, b, QS2);
    a = PPC_FMADD(t, a, PS2);
    b = PPC_FMADD(t, b, QS1);
    a = PPC_FMADD(t, a, PS1);
    q = PPC_FMADD(t, b, ONE);
    a = PPC_FMADD(t, a, PS0);
    p = msl_mul(t, a);
    s = msl_sqrt_inl(t);
    if (ix >= 0x3FEF3333) {   /* |x| > 0,975 */
        w = msl_div(p, q);
        t = msl_sub(PIO2_HI, PPC_FMSUB(TWO, PPC_FMADD(s, w, s), PIO2_LO));
    } else {
        r = msl_div(p, q);
        w = msl_setlo(s, 0);
        c = msl_div(msl_fnmsub(w, w, t), msl_add(s, w));
        a = msl_mul(TWO, s);
        c = msl_fnmsub(TWO, c, PIO2_LO);                 /* π/2 lo − 2·c */
        b = msl_fnmsub(TWO, w, K(0x3FE921FB54442D18ull)); /* q = π/4 hi − 2·w */
        c = PPC_FMSUB(a, r, c);                          /* p = 2·s·r − (π/2 lo − 2·c) */
        t = msl_sub(K(0x3FE921FB54442D18ull), msl_sub(c, b));
    }
    return hx > 0 ? t : msl_neg(t);
}

/* ---- exp, log ---- */
/* exp (w_exp.c → __ieee754_exp de e_exp.c, 0x80193798) */
f64 msl_exp(f64 x) {
    static const u64 halF_b[2] = {0x3FE0000000000000ull, 0xBFE0000000000000ull};
    static const u64 ln2HI_b[2] = {0x3FE62E42FEE00000ull, 0xBFE62E42FEE00000ull};
    static const u64 ln2LO_b[2] = {0x3DEA39EF35793C76ull, 0xBDEA39EF35793C76ull};
    u32 hx = (u32)msl_hi(x);
    s32 xsb = (s32)(hx >> 31), k = 0;
    f64 hi = ZERO, lo = ZERO, t, c, y;

    hx &= 0x7FFFFFFFu;
    if (hx >= 0x40862E42u) {   /* |x| ≥ 709,78 */
        if (hx >= 0x7FF00000u) {
            if (((hx & 0xFFFFFu) | msl_lo(x)) != 0) return msl_add(x, x);   /* NaN */
            return xsb == 0 ? x : ZERO;
        }
        if (x > K(0x40862E42FEFA39EFull)) return INF;    /* o_threshold: huge·huge */
        if (x < K(0xC0874910D52D3051ull)) return ZERO;   /* u_threshold: twom1000² */
    }
    if (hx > 0x3FD62E42u) {   /* |x| > 0,5·ln2 */
        if (hx < 0x3FF0A2B2u) {
            hi = msl_sub(x, K(ln2HI_b[xsb]));
            lo = K(ln2LO_b[xsb]);
            k = 1 - xsb - xsb;
        } else {
            k = PPC_FCTIWZ(PPC_FMADD(K(0x3FF71547652B82FEull), x, K(halF_b[xsb])));   /* invln2·x + ±0,5 */
            t = (f64)k;
            hi = msl_fnmsub(t, K(ln2HI_b[0]), x);
            lo = msl_mul(t, K(ln2LO_b[0]));
        }
        x = msl_sub(hi, lo);
    } else if (hx < 0x3E300000u) {   /* |x| < 2^-28 */
        if (msl_add(MSL_HUGE, x) > ONE) return msl_add(ONE, x);
        /* no se alcanza (el asm seguiría con k sin iniciar) */
    } else {
        k = 0;
    }
    t = msl_mul(x, x);
    c = PPC_FMADD(K(0x3E66376972BEA4D0ull), t, K(0xBEBBBD41C5D26BF1ull));   /* P5·t + P4 */
    c = PPC_FMADD(t, c, K(0x3F11566AAF25DE2Cull));   /* P3 */
    c = PPC_FMADD(t, c, K(0xBF66C16C16BEBD93ull));   /* P2 */
    c = PPC_FMADD(t, c, K(0x3FC555555555553Eull));   /* P1 */
    c = msl_fnmsub(t, c, x);                         /* x − t·(…) */
    if (k == 0) return msl_sub(ONE, msl_sub(msl_div(msl_mul(x, c), msl_sub(c, TWO)), x));
    y = msl_sub(ONE, msl_sub(msl_sub(lo, msl_div(msl_mul(x, c), msl_sub(TWO, c))), hi));
    if (k >= -1021) return msl_sethi(y, (u32)msl_hi(y) + ((u32)k << 20));
    return msl_mul(K(0x0170000000000000ull), msl_sethi(y, (u32)msl_hi(y) + ((u32)(k + 1000) << 20)));   /* ·2^-1000 */
}

/* log (w_log.c → __ieee754_log de e_log.c, 0x80193CF0); «zero» es una doble de .sbss (0x802777C0) que vale 0 */
f64 msl_log(f64 x) {
    s32 hx = msl_hi(x), k = 0, i, j;
    u32 lx = msl_lo(x);
    f64 f, s, z, w, R, t1, t2, dk, hfsq;

    if (hx < 0x00100000) {
        if ((((u32)hx & 0x7FFFFFFFu) | lx) == 0) return msl_div(K(0xC350000000000000ull), ZERO);   /* −two54/0 */
        if (hx < 0) {
            f = msl_sub(x, x);
            msl_edom();
            return msl_div(f, ZERO);
        }
        k = -54;
        x = msl_mul(x, K(0x4350000000000000ull));
        hx = msl_hi(x);
    }
    if (hx >= 0x7FF00000) return msl_add(x, x);
    k += (hx >> 20) - 1023;
    hx &= 0x000FFFFF;
    i = (hx + 0x95F64) & 0x100000;
    x = msl_sethi(x, (u32)hx | ((u32)i ^ 0x3FF00000u));
    k += i >> 20;
    f = msl_sub(x, ONE);
    if ((0x000FFFFF & (2 + hx)) < 3) {   /* |f| < 2^-20 */
        if (f == ZERO) {
            if (k == 0) return ZERO;
            dk = (f64)k;
            return PPC_FMADD(K(0x3FE62E42FEE00000ull), dk, msl_mul(K(0x3DEA39EF35793C76ull), dk));
        }
        R = msl_mul(msl_fnmsub(K(0x3FD5555555555555ull), f, HALF), msl_mul(f, f));   /* (0,5 − f/3)·f² */
        if (k == 0) return msl_sub(f, R);
        dk = (f64)k;
        return PPC_FMSUB(K(0x3FE62E42FEE00000ull), dk,
                         msl_sub(msl_fnmsub(K(0x3DEA39EF35793C76ull), dk, R), f));   /* dk·ln2_hi − ((R − dk·ln2_lo) − f) */
    }
    s = msl_div(f, msl_add(TWO, f));
    i = hx - 0x6147A;
    j = 0x6B851 - hx;
    z = msl_mul(s, s);
    w = msl_mul(z, z);
    t1 = PPC_FMADD(K(0x3FC2F112DF3E5244ull), w, K(0x3FC7466496CB03DEull));   /* Lg7·w + Lg5 */
    t2 = PPC_FMADD(K(0x3FC39A09D078C69Full), w, K(0x3FCC71C51D8E78AFull));   /* Lg6·w + Lg4 */
    t1 = PPC_FMADD(w, t1, K(0x3FD2492494229359ull));   /* Lg3 */
    t2 = PPC_FMADD(w, t2, K(0x3FD999999997FA04ull));   /* Lg2 */
    t1 = PPC_FMADD(w, t1, K(0x3FE5555555555593ull));   /* Lg1 */
    t2 = msl_mul(w, t2);                               /* t1 de fdlibm */
    t1 = msl_mul(z, t1);                               /* t2 de fdlibm */
    dk = (f64)k;
    R = msl_add(t1, t2);
    i |= j;
    if (i > 0) {
        hfsq = msl_mul(msl_mul(HALF, f), f);
        if (k == 0) return msl_sub(f, msl_fnmsub(s, msl_add(hfsq, R), hfsq));
        return PPC_FMSUB(K(0x3FE62E42FEE00000ull), dk,
                         msl_sub(msl_sub(hfsq, PPC_FMADD(s, msl_add(hfsq, R), msl_mul(K(0x3DEA39EF35793C76ull), dk))), f));
    }
    if (k == 0) return msl_fnmsub(s, msl_sub(f, R), f);
    return PPC_FMSUB(K(0x3FE62E42FEE00000ull), dk,
                     msl_sub(PPC_FMSUB(s, msl_sub(f, R), msl_mul(K(0x3DEA39EF35793C76ull), dk)), f));
}

/* ---- pow ---- */
/* pow (w_pow.c → __ieee754_pow de e_pow.c, 0x80193F6C) */
f64 msl_pow(f64 x, f64 y) {
    static const u64 bp_b[2] = {0x3FF0000000000000ull, 0x3FF8000000000000ull};
    static const u64 dp_h_b[2] = {0, 0x3FE2B80340000000ull};
    static const u64 dp_l_b[2] = {0, 0x3E4CFDEB43CFD006ull};
    s32 hx = msl_hi(x), hy = msl_hi(y), ix = hx & 0x7FFFFFFF, iy = hy & 0x7FFFFFFF;
    u32 lx = msl_lo(x), ly = msl_lo(y);
    s32 yisint = 0, k, j, n, i, ex;
    f64 ax, z, t, w, u, v, t1, t2, s, y1, p_l, p_h, ss, s2, s_h, s_l, t_h, t_l, r, z_h, z_l, sh2, tt;

    if ((iy | ly) == 0) return ONE;
    if (ix > 0x7FF00000 || (ix == 0x7FF00000 && lx != 0) || iy > 0x7FF00000 || (iy == 0x7FF00000 && ly != 0))
        return msl_add(x, y);
    if (hx < 0) {   /* yisint: 0 no entero, 1 impar, 2 par */
        if (iy >= 0x43400000) {
            yisint = 2;
        } else if (iy >= 0x3FF00000) {
            k = (iy >> 20) - 0x3FF;
            if (k > 20) {
                j = (s32)(ly >> (52 - k));
                if (((u32)j << (52 - k)) == ly) yisint = 2 - (j & 1);
            } else if (ly == 0) {
                j = iy >> (20 - k);
                if ((j << (20 - k)) == iy) yisint = 2 - (j & 1);
            }
        }
    }
    if (ly == 0) {
        if (iy == 0x7FF00000) {   /* y = ±inf */
            if ((((u32)ix - 0x3FF00000u) | lx) == 0) return msl_sub(y, y);
            if (ix >= 0x3FF00000) return hy >= 0 ? y : ZERO;
            return hy < 0 ? msl_neg(y) : ZERO;
        }
        if (iy == 0x3FF00000) return hy < 0 ? msl_div(ONE, x) : x;
        if (hy == 0x40000000) return msl_mul(x, x);
        if (hy == 0x3FE00000 && hx >= 0) return msl_sqrt_inl(x);
    }
    ax = msl_abs(x);
    if (lx == 0 && (ix == 0x7FF00000 || ix == 0 || ix == 0x3FF00000)) {   /* x = ±0, ±inf, ±1 */
        z = ax;
        if (hy < 0) z = msl_div(ONE, z);
        if (hx < 0) {
            if ((((u32)ix - 0x3FF00000u) | (u32)yisint) == 0) {
                z = msl_sub(z, z);
                z = msl_div(z, z);
            } else if (yisint == 1) {
                z = msl_neg(z);
            }
        }
        return z;
    }
    n = (hx >> 31) + 1;
    if ((n | yisint) == 0) {   /* (x < 0)^(no entero) */
        msl_edom();
        return msl_float_nan();
    }
    if (iy > 0x41E00000) {   /* |y| > 2^31 */
        if (iy > 0x43F00000) {
            if (ix <= 0x3FEFFFFF) return hy < 0 ? INF : ZERO;
            if (ix >= 0x3FF00000) return hy > 0 ? INF : ZERO;
        }
        if (ix < 0x3FEFFFFF) return hy < 0 ? INF : ZERO;
        if (ix > 0x3FF00000) return hy > 0 ? INF : ZERO;
        t = msl_sub(x, ONE);
        w = msl_fnmsub(K(0x3FD0000000000000ull), t, K(0x3FD5555555555555ull));   /* 1/3 − t/4 */
        tt = msl_mul(t, t);
        w = msl_fnmsub(t, w, HALF);
        u = msl_mul(K(0x3FF7154760000000ull), t);   /* ivln2_h·t */
        w = msl_mul(tt, w);
        v = PPC_FMSUB(K(0x3E54AE0BF85DDF44ull), t, msl_mul(K(0x3FF71547652B82FEull), w));   /* t·ivln2_l − w·ivln2 */
        t1 = msl_setlo(msl_add(u, v), 0);
        t2 = msl_sub(v, msl_sub(t1, u));
    } else {
        ex = 0;
        if (ix < 0x00100000) {   /* subnormal */
            ax = msl_mul(ax, K(0x4340000000000000ull));
            ex = -53;
            ix = msl_hi(ax);
        }
        j = ix & 0x000FFFFF;
        ex += (ix >> 20) - 0x3FF;
        ix = j | 0x3FF00000;
        if (j <= 0x3988E) {
            k = 0;
        } else if (j < 0xBB67A) {
            k = 1;
        } else {
            k = 0;
            ex += 1;
            ix -= 0x00100000;
        }
        ax = msl_sethi(ax, (u32)ix);
        u = msl_sub(ax, K(bp_b[k]));
        v = msl_div(ONE, msl_add(ax, K(bp_b[k])));
        t_h = msl_mkd((((u32)ix >> 1) | 0x20000000u) + 0x00080000u + ((u32)k << 18), 0);
        ss = msl_mul(u, v);
        s2 = msl_mul(ss, ss);
        s_h = msl_setlo(ss, 0);
        t_l = msl_sub(ax, msl_sub(t_h, K(bp_b[k])));
        r = PPC_FMADD(K(0x3FCA7E284A454EEFull), s2, K(0x3FCD864A93C9DB65ull));   /* L6·s2 + L5 */
        s_l = msl_fnmsub(s_h, t_h, u);                    /* u − s_h·t_h */
        r = PPC_FMADD(s2, r, K(0x3FD17460A91D4101ull));   /* L4 */
        s_l = msl_fnmsub(s_h, t_l, s_l);                  /* − s_h·t_l */
        r = PPC_FMADD(s2, r, K(0x3FD55555518F264Dull));   /* L3 */
        sh2 = msl_mul(s_h, s_h);
        r = PPC_FMADD(s2, r, K(0x3FDB6DB6DB6FABFFull));   /* L2 */
        r = PPC_FMADD(s2, r, K(0x3FE3333333333303ull));   /* L1 */
        s_l = msl_mul(v, s_l);
        r = msl_mul(msl_mul(s2, s2), r);
        r = PPC_FMADD(s_l, msl_add(s_h, ss), r);
        t_h = msl_setlo(msl_add(msl_add(THREE, sh2), r), 0);
        t_l = msl_sub(r, msl_sub(msl_sub(t_h, THREE), sh2));
        u = msl_mul(s_h, t_h);
        v = PPC_FMADD(s_l, t_h, msl_mul(t_l, ss));
        p_h = msl_setlo(msl_add(u, v), 0);
        z_h = msl_mul(K(0x3FEEC709E0000000ull), p_h);   /* cp_h·p_h */
        p_l = msl_sub(v, msl_sub(p_h, u));
        z_l = PPC_FMADD(K(0xBE3E2FE0145B01F5ull), p_h, msl_mul(K(0x3FEEC709DC3A03FDull), p_l));   /* cp_l·p_h + p_l·cp */
        z_l = msl_add(K(dp_l_b[k]), z_l);
        t = (f64)ex;
        t1 = msl_setlo(msl_add(t, msl_add(msl_add(z_h, z_l), K(dp_h_b[k]))), 0);
        t2 = msl_sub(z_l, msl_sub(msl_sub(msl_sub(t1, t), K(dp_h_b[k])), z_h));
    }
    s = (n | (yisint - 1)) == 0 ? MONE : ONE;   /* (−x)^impar */
    y1 = msl_setlo(y, 0);
    p_l = PPC_FMADD(t1, msl_sub(y, y1), msl_mul(y, t2));
    p_h = msl_mul(y1, t1);
    z = msl_add(p_l, p_h);
    j = msl_hi(z);
    i = (s32)msl_lo(z);
    if (j >= 0x40900000) {   /* z ≥ 1024 */
        if ((((u32)j - 0x40900000u) | (u32)i) != 0) return msl_mul(MSL_HUGE, msl_mul(MSL_HUGE, s));
        if (msl_add(K(0x3C971547652B82FEull), p_l) > msl_sub(z, p_h)) return msl_mul(MSL_HUGE, msl_mul(MSL_HUGE, s));
    } else if ((j & 0x7FFFFFFF) >= 0x4090CC00) {   /* z ≤ −1075 */
        if ((((u32)j - 0xC090CC00u) | (u32)i) != 0) return msl_mul(MSL_TINY, msl_mul(MSL_TINY, s));
        if (p_l <= msl_sub(z, p_h)) return msl_mul(MSL_TINY, msl_mul(MSL_TINY, s));
    }
    i = j & 0x7FFFFFFF;
    k = (i >> 20) - 0x3FF;
    n = 0;
    if (i > 0x3FE00000) {   /* |z| > 0,5: n = [z + 0,5] */
        n = j + (0x00100000 >> (k + 1));
        k = ((n & 0x7FFFFFFF) >> 20) - 0x3FF;
        t = msl_mkd((u32)n & ~(0x000FFFFFu >> k), 0);
        n = ((n & 0x000FFFFF) | 0x00100000) >> (20 - k);
        if (j < 0) n = -n;
        p_h = msl_sub(p_h, t);
    }
    t = msl_setlo(msl_add(p_l, p_h), 0);
    u = msl_mul(K(0x3FE62E4300000000ull), t);   /* lg2_h·t */
    v = PPC_FMADD(K(0x3FE62E42FEFA39EFull), msl_sub(p_l, msl_sub(t, p_h)), msl_mul(K(0xBE205C610CA86C39ull), t));
    z = msl_add(u, v);
    tt = msl_mul(z, z);
    w = msl_sub(v, msl_sub(z, u));
    t1 = PPC_FMADD(K(0x3E66376972BEA4D0ull), tt, K(0xBEBBBD41C5D26BF1ull));   /* P5·t + P4 */
    t1 = PPC_FMADD(tt, t1, K(0x3F11566AAF25DE2Cull));   /* P3 */
    r = PPC_FMADD(z, w, w);                             /* w + z·w */
    t1 = PPC_FMADD(tt, t1, K(0xBF66C16C16BEBD93ull));   /* P2 */
    t1 = PPC_FMADD(tt, t1, K(0x3FC555555555553Eull));   /* P1 */
    t1 = msl_sub(z, msl_mul(tt, t1));
    r = msl_sub(msl_div(msl_mul(z, t1), msl_sub(t1, TWO)), r);
    z = msl_sub(ONE, msl_sub(r, z));
    j = msl_hi(z) + (s32)((u32)n << 20);
    if ((j >> 20) <= 0) z = msl_ldexp(z, n);   /* salida subnormal */
    else z = msl_sethi(z, (u32)j);
    return msl_mul(s, z);
}

/* ---- fmod ---- */
/* fmod (w_fmod.c → __ieee754_fmod de e_fmod.c, 0x801939B4): exacta y entera; el resultado subnormal no pasa por «·1» */
f64 msl_fmod(f64 x, f64 y) {
    s32 n, hx, hy, hz, ix, iy, sx, i;
    u32 lx, ly, lz;

    hx = msl_hi(x), lx = msl_lo(x);
    hy = msl_hi(y), ly = msl_lo(y);
    sx = (s32)((u32)hx & 0x80000000u);
    hx ^= sx;
    hy &= 0x7FFFFFFF;
    if ((hy | (s32)ly) == 0 || hx >= 0x7FF00000 || ((u32)hy | ((ly | (0u - ly)) >> 31)) > 0x7FF00000u)
        return msl_div(msl_mul(x, y), msl_mul(x, y));
    if (hx <= hy) {
        if (hx < hy || lx < ly) return x;
        if (lx == ly) return sx ? K(MSL_SIGN) : ZERO;
    }
    if (hx < 0x00100000) {   /* ilogb(x) */
        if (hx == 0) {
            for (ix = -1043, i = (s32)lx; i > 0; i = (s32)((u32)i << 1)) ix -= 1;
        } else {
            for (ix = -1022, i = (s32)((u32)hx << 11); i > 0; i = (s32)((u32)i << 1)) ix -= 1;
        }
    } else {
        ix = (hx >> 20) - 1023;
    }
    if (hy < 0x00100000) {   /* ilogb(y) */
        if (hy == 0) {
            for (iy = -1043, i = (s32)ly; i > 0; i = (s32)((u32)i << 1)) iy -= 1;
        } else {
            for (iy = -1022, i = (s32)((u32)hy << 11); i > 0; i = (s32)((u32)i << 1)) iy -= 1;
        }
    } else {
        iy = (hy >> 20) - 1023;
    }
    if (ix >= -1022) {
        hx = 0x00100000 | (0x000FFFFF & hx);
    } else {
        n = -1022 - ix;
        if (n <= 31) {
            hx = (s32)(((u32)hx << n) | (lx >> (32 - n)));
            lx <<= n;
        } else {
            hx = (s32)(lx << (n - 32));
            lx = 0;
        }
    }
    if (iy >= -1022) {
        hy = 0x00100000 | (0x000FFFFF & hy);
    } else {
        n = -1022 - iy;
        if (n <= 31) {
            hy = (s32)(((u32)hy << n) | (ly >> (32 - n)));
            ly <<= n;
        } else {
            hy = (s32)(ly << (n - 32));
            ly = 0;
        }
    }
    n = ix - iy;
    while (n--) {
        hz = hx - hy;
        lz = lx - ly;
        if (lx < ly) hz -= 1;
        if (hz < 0) {
            hx = hx + hx + (s32)(lx >> 31);
            lx = lx + lx;
        } else {
            if ((hz | (s32)lz) == 0) return sx ? K(MSL_SIGN) : ZERO;
            hx = hz + hz + (s32)(lz >> 31);
            lx = lz + lz;
        }
    }
    hz = hx - hy;
    lz = lx - ly;
    if (lx < ly) hz -= 1;
    if (hz >= 0) {
        hx = hz;
        lx = lz;
    }
    if ((hx | (s32)lx) == 0) return sx ? K(MSL_SIGN) : ZERO;
    while (hx < 0x00100000) {
        hx = hx + hx + (s32)(lx >> 31);
        lx = lx + lx;
        iy -= 1;
    }
    if (iy >= -1022) {
        hx = (s32)(((u32)hx - 0x00100000u) | ((u32)(iy + 1023) << 20));
        return msl_mkd((u32)(hx | sx), lx);
    }
    n = -1022 - iy;   /* subnormal */
    if (n <= 20) {
        lx = (lx >> n) | ((u32)hx << (32 - n));
        hx >>= n;
    } else if (n <= 31) {
        lx = ((u32)hx << (32 - n)) | (lx >> n);
        hx = sx;
    } else {
        lx = (u32)(hx >> (n - 32));
        hx = sx;
    }
    return msl_mkd((u32)(hx | sx), lx);
}
