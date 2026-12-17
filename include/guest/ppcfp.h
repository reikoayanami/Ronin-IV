/* RKO (26/09/26 16:50) — T4.5: coma flotante de Gekko común a MWCC (DOL) y GCC (port x86-64).
 *
 * El código de juego escribe PPC_FMADDS(a, c, b) y compañía donde el asm original tiene fmadds, fres, frsqrte, fsel,
 * fctiwz… En MWCC son los intrínsecos del compilador (misma instrucción: el matching no cambia). En el port son una
 * emulación bit a bit de Gekko: redondeo al más cercano, sin excepciones activas y con FPSCR.NI (modo no IEEE) tal
 * como lo deja el SDK: OSInit llama a PPCSetFpNonIEEEMode() sin condiciones, así que todo el juego corre con NI=1
 * (resultados subnormales → 0). En el port NI = bit FTZ de MXCSR (como Dolphin: FTZ sin DAZ); gos_init lo activa
 * y cada corrutina hereda el MXCSR de quien la crea (igual que la FPU perezosa del SDK hereda el FPSCR).
 * [Desde T7.1, NI es una variable del SO del port y el FTZ del host la acompaña: ver la nota de T7.1 más abajo.]
 * Las operaciones normales de C (+ - * / en float y double, conversiones int↔float, double→float) ya coinciden con
 * IEEE en x86-64 con SSE2 y -ffp-contract=off (el port lo fuerza), así que no necesitan macro.
 *
 * Semántica y tablas tomadas de Dolphin (GPL-2.0-or-later, medidas en hardware; ver docs/PROVENANCE.md):
 *  - Force25Bit: en fmuls/fmadds/… el operando frC se redondea a 25 bits de mantisa antes de multiplicar
 *    (no-op si frC ya es un float de verdad; importa cuando frC es un double);
 *  - fmadds/fmsubs/fnmadds/fnmsubs: un solo redondeo a simple (Dolphin: FMA en doble + corrección del empate
 *    con 2Sum);
 *  - NaN: se devuelve el primer NaN de (a, b, c) silenciado; si la operación genera NaN, el NaN por defecto de PPC
 *    0x7FF8000000000000;
 *  - fres / frsqrte: tablas de estimación de Gekko (Common/FloatUtils.cpp de Dolphin);
 *  - fctiwz: truncar con saturación (NaN y < -2^31 → 0x80000000; ≥ 2^31 → 0x7FFFFFFF);
 *  - __cvt_fp2unsigned (runtime de MWCC para double → u32): < 0 o NaN → 0; ≥ 2^32 → 0xFFFFFFFF.
 *
 * RKO (10/10/26 16:17) — T5.60: PPC_FADDS/PPC_FSUBS/PPC_FDIVS, fadds/fsubs/fdivs con el NaN de Gekko. En C plano, GCC
 * conmuta los operandos de addss/mulss (para IEEE da igual) y x86 devuelve el NaN del primer operando de la
 * instrucción: con dos NaN distintos salía a veces el de frB, y el NaN que genera x86 (inf - inf, 0/0) lleva el signo
 * (0xFFC00000). Gekko devuelve el NaN de frA si lo es, si no el de frB (silenciados), y si la operación lo genera,
 * 0x7FC00000. PPC_FMULS ya lo hacía. Se usan en lugar de + - / donde el resultado puede ser NaN y llegar a memoria
 * (lo detecta ppcdiff --strict-nan).
 *
 * RKO (22/10/26 16:01) — T7.1: caché del modo NI. FPSCR.NI ya no se lee del MXCSR en cada operación (el stmxcsr de cada
 * PPC_FRSP/PPC_FMADDS era la mayor parte del coste de la simulación, y una instrucción de x86 en el camino del juego,
 * ADR 005): es estado del SO del port, la variable gos_fp_ni (port/src/os/gos.c), que PPC_GET_NI lee y solo PPC_SET_NI
 * cambia. PPC_SET_NI (en gos.c, con el código de cada arquitectura) pone a la vez el «flush to zero» del host (x86-64:
 * MXCSR.FTZ; ARM: FPCR/FPSCR.FZ), que siguen necesitando las operaciones de C en simple. Una sola variable para todo el
 * SO: el juego fija NI una vez, en OSInit, antes de crear hilos (ADR 004, «Caché del modo NI»).
 *
 * RKO (07/11/26 12:30) — T7.12b (B): fma de doble precisión sin fma de hardware (ADR 005: el Cortex-A9 de la Vita no
 * la tiene, y la fma() de la newlib de VitaSDK es vmla.f64, multiplicar y sumar con DOS redondeos). Todas las macros
 * pasan por ppcfp_fma(a, c, b) (salvo, en modo soft, PPC_FMADDS y compañía con operandos f32, que no la necesitan: más
 * abajo). Con PPCFP_FMA_SOFT = 1 es una fma propia, escrita aquí (ppcfp_fma_soft: aritmética entera de 128 bits,
 * correctamente redondeada al más cercano, que no depende del FPSCR/MXCSR del host) con atajos donde un solo redondeo
 * de C ya es el de la fma (producto exacto, p. ej. operandos de simple con Force25Bit; o b = 0) o no hace falta
 * redondear (a o c = 0); si no, el fma() de la libm, como siempre. PPCFP_FMA_SOFT se activa sola en la Vita y en ARM
 * sin fma de hardware; en Linux se fuerza con -DPPCFP_FMA_SOFT=1 (pruebas). Las dos dan los mismos bits: la soft copia
 * la fma de x86 (FMA3 o glibc) bajo MXCSR.FTZ = NI, que es la de la referencia: entradas subnormales tal cual (sin
 * DAZ) y, con NI, resultado ±0 si el redondeo con exponente sin límite queda por debajo de 2^-1022 («diminuto después
 * de redondear», como x86). */
#ifndef GUEST_PPCFP_H
#define GUEST_PPCFP_H

#include "guest/gtypes.h"

#if defined(__MWERKS__)
/* ---- MWCC: intrínsecos (una instrucción) ---- */
#define PPC_FMADDS(a, c, b)  __fmadds((a), (c), (b))
#define PPC_FMSUBS(a, c, b)  __fmsubs((a), (c), (b))
#define PPC_FNMADDS(a, c, b) __fnmadds((a), (c), (b))
#define PPC_FNMSUBS(a, c, b) __fnmsubs((a), (c), (b))
#define PPC_FMADD(a, c, b)   __fmadd((a), (c), (b))
#define PPC_FMSUB(a, c, b)   __fmsub((a), (c), (b))
#define PPC_FMULS(a, c)      ((f32)((a) * (c)))
/* RKO (10/10/26 16:17) — T5.60: con operandos f32, MWCC emite fadds/fsubs/fdivs con a en frA */
#define PPC_FADDS(a, b)      ((f32)((a) + (b)))
#define PPC_FSUBS(a, b)      ((f32)((a) - (b)))
#define PPC_FDIVS(a, b)      ((f32)((a) / (b)))
#define PPC_FRSP(d)          ((f32)(d))
#define PPC_FRES(x)          __fres(x)
#define PPC_FRSQRTE(x)       __frsqrte(x)
#define PPC_FSEL(a, b, c)    __fsel((a), (b), (c))
#define PPC_FCTIWZ(x)        ((s32)(x))
#define PPC_FP2U(x)          ((u32)(x))

#else
/* ---- GCC (port): emulación ---- */
#include <math.h>
#include <string.h>

/* RKO (07/11/26 12:30) — T7.12b (B): sin fma de hardware (la Vita y cualquier ARM de 32 bits sin VFPv4), la fma soft es
 * obligatoria: la de la libm no es fiable ahí (newlib = vmla.f64, dos redondeos). */
#if defined(__vita__) || (defined(__arm__) && !defined(__ARM_FEATURE_FMA))
#if defined(PPCFP_FMA_SOFT) && !PPCFP_FMA_SOFT
#error "PPCFP_FMA_SOFT=0 sin fma de hardware: la fma() de la libm daría otra simulación (ADR 005)"
#endif
#undef PPCFP_FMA_SOFT
#define PPCFP_FMA_SOFT 1
#endif
#ifndef PPCFP_FMA_SOFT
#define PPCFP_FMA_SOFT 0
#endif

static inline u64 ppcfp_bits(f64 d) {
    u64 u;
    memcpy(&u, &d, 8);
    return u;
}
static inline f64 ppcfp_dbl(u64 u) {
    f64 d;
    memcpy(&d, &u, 8);
    return d;
}

#define PPCFP_EXP  0x7FF0000000000000ull
#define PPCFP_FRAC 0x000FFFFFFFFFFFFFull
#define PPCFP_NAN  0x7FF8000000000000ull

static inline f64 ppcfp_quiet(f64 d) { return ppcfp_dbl(ppcfp_bits(d) | 0x0008000000000000ull); }

/* RKO (22/10/26 16:01) — T7.1: FPSCR.NI = gos_fp_ni, estado del SO del port (0 o 1; 0 al arrancar el proceso, como el
 * FTZ del host). PPC_SET_NI cambia la variable y el «flush to zero» del host (port/src/os/gos.c). */
extern int gos_fp_ni;
static inline int PPC_GET_NI(void) { return gos_fp_ni; }
void PPC_SET_NI(int on);

/* Redondeo a simple (ForceSingle de Dolphin): con NI, si el valor ANTES de redondear es menor que el menor normal de
 * simple (2^-126), sale ±0 aunque el redondeo lo hubiera llevado a normal (x86 con FTZ decide tras redondear). */
static inline f32 ppcfp_single(f64 d) {
    if (PPC_GET_NI() && (ppcfp_bits(d) & ~0x8000000000000000ull) < 0x3810000000000000ull)
        return signbit(d) ? -0.0f : 0.0f;
    return (f32)d;
}
static inline f32 PPC_FRSP(f64 d) { return isnan(d) ? (f32)d : ppcfp_single(d); }

/* Force25Bit (Dolphin Interpreter_FPUtils.h) */
static inline f64 ppcfp_force25(f64 d) {
    u64 x = ppcfp_bits(d), e = x & PPCFP_EXP, f = x & PPCFP_FRAC;
    if (e == 0 && f != 0) {
        s64 keep = (s64)0xFFFFFFFFF8000000ull;
        u64 round = 0x8000000ull;
        unsigned shift = (unsigned)(__builtin_clzll(f) - (63 - 52));
        keep >>= shift;
        round >>= shift;
        x = (x & (u64)keep) + (x & round);
    } else {
        x = (x & 0xFFFFFFFFF8000000ull) + (x & 0x8000000ull);
    }
    return ppcfp_dbl(x);
}

/* NaN a la PPC para a*c(+b): primer NaN de a, b, c silenciado; si no, NaN por defecto. */
static inline int ppcfp_nan3(f64 r, f64 a, f64 b, f64 c, f64* out) {
    if (!isnan(r)) return 0;
    *out = isnan(a) ? ppcfp_quiet(a) : isnan(b) ? ppcfp_quiet(b) : isnan(c) ? ppcfp_quiet(c) : ppcfp_dbl(PPCFP_NAN);
    return 1;
}

/* fma(x, y, z) con un solo redondeo al más cercano. ftz = NI: resultado ±0 si es diminuto después de redondear (como
 * x86 con MXCSR.FTZ). Entradas subnormales tal cual. NaN: uno cualquiera (ppcfp_nan3 decide luego el de la PPC).
 * RKO (26/11/26 16:31) — T9.4 (B): O3 (ADR 008): una sola definición, extern, en port/src/os/ppcfp_fma.c (con sus ayudantes de 128 bits; antes,
 * static noinline aquí: una copia en cada unidad, ≈ 34, 99 KB en ARM). Mismo texto, mismos bits; la enlaza scon4_guest. */
f64 ppcfp_fma_soft(f64 x, f64 y, f64 z, int ftz);
/* RKO (27/11/26 07:28) — T9.5 (A): O4 (ADR 008; port/src/os/ppcfp_fma.c): ppcfp_fma_soft prueba primero un camino rápido EXACTO
 * (transformaciones sin error + redondeo a impar, Boldo y Melquiond 2008) con prefiltro de rango, y si no, la de siempre, que pasa a
 * llamarse ppcfp_fma_lenta (la referencia). Mismos bits en todos los casos y plataformas. SCON4_O4=rapido (por defecto) | lento,
 * leída una vez; SCON4_O4_CUENTAS=1 escribe los contadores al salir. ppcfp_fma_rapida devuelve PPCFP_O4_RAPIDO si dejó el
 * resultado en *r, o la causa de la caída (sin escribir nada). Contadores: una causa por llamada más el total (LLAMADAS). */
f64 ppcfp_fma_lenta(f64 x, f64 y, f64 z, int ftz);
enum { PPCFP_O4_LLAMADAS, PPCFP_O4_RAPIDO, PPCFP_O4_LENTO, PPCFP_O4_CLASE, PPCFP_O4_RANGO, PPCFP_O4_N };
int ppcfp_fma_rapida(f64 x, f64 y, f64 z, f64* r);
extern int ppcfp_o4_modo; /* -1 = sin leer SCON4_O4; 0 = lento; 1 = rápido */
int ppcfp_o4_iniciar(void);
void ppcfp_o4_fijar(int on); /* pruebas y banco: sin mirar SCON4_O4 */
extern u32 ppcfp_o4_cuenta[PPCFP_O4_N];
extern const char* const ppcfp_o4_nombre[PPCFP_O4_N];
void ppcfp_o4_cuentas_cero(void);

/* La fma de todas las macros. Atajos (solo con PPCFP_FMA_SOFT): con a y c en [2^-511, 2^512) y b normal o ±0, el
 * producto es normal y finito y un solo redondeo de C da la fma: si b = ±0, el del producto; si el producto es exacto
 * (bits significativos de a + los de c ≤ 53: siempre que a sea un float, porque Force25Bit deja c en 26), el de la suma
 * (una suma diminuta de dos dobles normales es exacta). Así el FZ/DAZ de ARM no ve subnormales en ninguna entrada. El
 * ±0 con NI se hace aquí, sin depender del FTZ del host. */
static inline f64 ppcfp_fma(f64 a, f64 c, f64 b) {
#if PPCFP_FMA_SOFT
    u64 ua = ppcfp_bits(a), uc = ppcfp_bits(c), ub = ppcfp_bits(b);
    u32 ea = (u32)(ua >> 52) & 0x7FF, ec = (u32)(uc >> 52) & 0x7FF, eb = (u32)(ub >> 52) & 0x7FF;
    if (ea - 0x200u < 0x3FFu && ec - 0x200u < 0x3FFu) {
        if (!(ub << 1)) return a * c + b; /* producto normal, nunca diminuto */
        if (eb - 1u < 0x7FEu &&
            __builtin_ctzll(ua | (1ull << 52)) + __builtin_ctzll(uc | (1ull << 52)) >= 53) {
            f64 r = a * c + b;
            if (PPC_GET_NI() && (ppcfp_bits(r) << 1) < (0x0010000000000000ull << 1))
                r = ppcfp_dbl(ppcfp_bits(r) & 0x8000000000000000ull);
            return r;
        }
    }
    /* RKO (07/11/26 12:53) — T7.12b (B): a o c = ±0 con el otro finito (en las matrices, muchas veces): producto ±0
     * exacto y resultado b, sin la FPU (con el FZ de ARM un b subnormal se leería 0); como en ppcfp_fma_soft. */
    if ((!(ua << 1) && ec != 0x7FF) || (!(uc << 1) && ea != 0x7FF)) {
        if (!(ub << 1)) return ppcfp_dbl((ua ^ uc) & ub & 0x8000000000000000ull); /* +0 salvo (−0) + (−0) */
        if (eb == 0 && PPC_GET_NI()) return ppcfp_dbl(ub & 0x8000000000000000ull);
        return b;
    }
    return ppcfp_fma_soft(a, c, b, PPC_GET_NI());
#else
    return fma(a, c, b);
#endif
}

/* a*c ± b en simple con un solo redondeo (Dolphin NI_madd_msub<single>) */
static inline f64 ppcfp_madd_single(f64 a, f64 c, f64 b, int sub) {
    f64 cr = ppcfp_force25(c), bs = sub ? -b : b;
    f64 r = ppcfp_fma(a, cr, bs), out;
    if (ppcfp_nan3(r, a, b, c, &out)) return out;
    u64 rb = ppcfp_bits(r);
    if ((rb & 0x1FFFFFFFull) == 0x10000000ull) { /* empate al pasar a simple: decidir con el error de la FMA */
        f64 ap = bs - r, bp = r + ap;
        f64 da = ppcfp_fma(a, cr, ap), db = bs - bp;
        f64 err = da + db;
        if (err != 0.0) r = ppcfp_dbl((err > 0.0) == (r > 0.0) ? rb + 1 : rb - 1);
    }
    return r;
}

/* RKO (07/11/26 13:01) — T7.12b (B): con PPCFP_FMA_SOFT, PPC_FMADDS/FMSUBS/FNMADDS/FNMSUBS son macros que, si a, c y b
 * son de tipo f32 (las matrices: mtx.c, PSMTX…), van a ppcfp_madd_fff: Force25Bit no cambia un float, el producto de
 * dos floats es exacto y normal en doble y ningún resultado es un subnormal de doble, así que (f64)a·c ± b (un
 * redondeo) ES la fma, sin las comprobaciones de ppcfp_fma (en ARM, un PPC_FMADDS de floats pasa de ~480 a ~100
 * instrucciones). Mismos bits que la vía general, NaN y empates incluidos (ppcfp_host_test, paso 9). Sin la fma soft,
 * como siempre: funciones con operandos f64. */
#if PPCFP_FMA_SOFT
#define PPCFP_GEN(n) ppcfp_gen_##n
#else
#define PPCFP_GEN(n) n
#endif
static inline f32 PPCFP_GEN(PPC_FMADDS)(f64 a, f64 c, f64 b) { return PPC_FRSP(ppcfp_madd_single(a, c, b, 0)); }
static inline f32 PPCFP_GEN(PPC_FMSUBS)(f64 a, f64 c, f64 b) { return PPC_FRSP(ppcfp_madd_single(a, c, b, 1)); }
static inline f32 PPCFP_GEN(PPC_FNMADDS)(f64 a, f64 c, f64 b) {
    f32 r = PPCFP_GEN(PPC_FMADDS)(a, c, b);
    return isnan(r) ? r : -r;
}
static inline f32 PPCFP_GEN(PPC_FNMSUBS)(f64 a, f64 c, f64 b) {
    f32 r = PPCFP_GEN(PPC_FMSUBS)(a, c, b);
    return isnan(r) ? r : -r;
}
#if PPCFP_FMA_SOFT
static inline f64 ppcfp_madd_fff(f32 a, f32 c, f32 b, int sub) {
    f64 bs = sub ? -(f64)b : (f64)b;
    f64 r = (f64)a * c + bs, out;
    if (ppcfp_nan3(r, a, b, c, &out)) return out;
    u64 rb = ppcfp_bits(r);
    if ((rb & 0x1FFFFFFFull) == 0x10000000ull) { /* empate al pasar a simple, como en ppcfp_madd_single */
        f64 ap = bs - r, bp = r + ap;
        f64 da = (f64)a * c + ap, db = bs - bp;
        f64 err = da + db;
        if (err != 0.0) r = ppcfp_dbl((err > 0.0) == (r > 0.0) ? rb + 1 : rb - 1);
    }
    return r;
}
static inline f32 ppcfp_fmadds_fff(f32 a, f32 c, f32 b) { return PPC_FRSP(ppcfp_madd_fff(a, c, b, 0)); }
static inline f32 ppcfp_fmsubs_fff(f32 a, f32 c, f32 b) { return PPC_FRSP(ppcfp_madd_fff(a, c, b, 1)); }
static inline f32 ppcfp_fnmadds_fff(f32 a, f32 c, f32 b) {
    f32 r = ppcfp_fmadds_fff(a, c, b);
    return isnan(r) ? r : -r;
}
static inline f32 ppcfp_fnmsubs_fff(f32 a, f32 c, f32 b) {
    f32 r = ppcfp_fmsubs_fff(a, c, b);
    return isnan(r) ? r : -r;
}
/* +(x): sin calificadores (const/volatile) y sin lvalue; un float sigue siendo float */
#define PPCFP_SEL3(a, c, b, f3, fg) \
    _Generic(+(a), f32: _Generic(+(c), f32: _Generic(+(b), f32: f3, default: fg), default: fg), default: fg)
#define PPC_FMADDS(a, c, b)  PPCFP_SEL3(a, c, b, ppcfp_fmadds_fff, ppcfp_gen_PPC_FMADDS)((a), (c), (b))
#define PPC_FMSUBS(a, c, b)  PPCFP_SEL3(a, c, b, ppcfp_fmsubs_fff, ppcfp_gen_PPC_FMSUBS)((a), (c), (b))
#define PPC_FNMADDS(a, c, b) PPCFP_SEL3(a, c, b, ppcfp_fnmadds_fff, ppcfp_gen_PPC_FNMADDS)((a), (c), (b))
#define PPC_FNMSUBS(a, c, b) PPCFP_SEL3(a, c, b, ppcfp_fnmsubs_fff, ppcfp_gen_PPC_FNMSUBS)((a), (c), (b))
#endif
static inline f64 PPC_FMADD(f64 a, f64 c, f64 b) {
    f64 r = ppcfp_fma(a, c, b), out;
    return ppcfp_nan3(r, a, b, c, &out) ? out : r;
}
static inline f64 PPC_FMSUB(f64 a, f64 c, f64 b) {
    f64 r = ppcfp_fma(a, c, -b), out;
    return ppcfp_nan3(r, a, b, c, &out) ? out : r;
}

/* fmuls: frC redondeado a 25 bits; el producto (≤ 49 bits de mantisa si frA es float) cabe exacto en double.
 * RKO (10/10/26 16:17) — T5.60: el NaN ya es el de Gekko: con dos NaN, el de frA (a); generado (0 · inf), el de PPC. */
static inline f32 PPC_FMULS(f64 a, f64 c) {
    f64 r = a * ppcfp_force25(c);
    if (isnan(r)) r = isnan(a) ? ppcfp_quiet(a) : isnan(c) ? ppcfp_quiet(c) : ppcfp_dbl(PPCFP_NAN);
    return PPC_FRSP(r);
}

/* RKO (10/10/26 16:17) — T5.60: NaN a la PPC para a op b (fadd/fsub/fdiv y sus formas en simple): el de frA (a)
 * si lo es, si no el de frB (b), silenciados; si la operación lo genera (inf - inf, 0/0, inf/inf), el NaN por defecto
 * de PPC. Es el fnan2 del intérprete de ppcdiff (tools/ppcdiff/ppc_interp.c). */
static inline f64 ppcfp_nan2(f64 r, f64 a, f64 b) {
    if (!isnan(r)) return r;
    return isnan(a) ? ppcfp_quiet(a) : isnan(b) ? ppcfp_quiet(b) : ppcfp_dbl(PPCFP_NAN);
}

/* fadds/fsubs/fdivs: operación en doble y redondeo a simple (ForceSingle, con FPSCR.NI), como Dolphin y el intérprete
 * de ppcdiff. Con operandos float, el doble redondeo no cambia nada (53 ≥ 2·24 + 2 bits). a es frA, el operando que
 * gana con dos NaN. Sustituyen a los ayudantes locales «isnan(a) ? a + a : a + b» (mtx_fadds, dsp_fadds…), que
 * además dejan el signo de x86 en el NaN generado. */
static inline f32 PPC_FADDS(f64 a, f64 b) { return PPC_FRSP(ppcfp_nan2(a + b, a, b)); }
static inline f32 PPC_FSUBS(f64 a, f64 b) { return PPC_FRSP(ppcfp_nan2(a - b, a, b)); }
static inline f32 PPC_FDIVS(f64 a, f64 b) { return PPC_FRSP(ppcfp_nan2(a / b, a, b)); }

/* fres (Dolphin ApproximateReciprocal); devuelve el resultado ya como float (fres escribe simple). */
static inline f32 PPC_FRES(f64 val) {
    static const struct { s32 base, dec; } T[32] = {
        {0x7ff800, 0x3e1}, {0x783800, 0x3a7}, {0x70ea00, 0x371}, {0x6a0800, 0x340}, {0x638800, 0x313},
        {0x5d6200, 0x2ea}, {0x579000, 0x2c4}, {0x520800, 0x2a0}, {0x4cc800, 0x27f}, {0x47ca00, 0x261},
        {0x430800, 0x245}, {0x3e8000, 0x22a}, {0x3a2c00, 0x212}, {0x360800, 0x1fb}, {0x321400, 0x1e5},
        {0x2e4a00, 0x1d1}, {0x2aa800, 0x1be}, {0x272c00, 0x1ac}, {0x23d600, 0x19b}, {0x209e00, 0x18b},
        {0x1d8800, 0x17c}, {0x1a9000, 0x16e}, {0x17ae00, 0x15b}, {0x14f800, 0x15b}, {0x124400, 0x143},
        {0x0fbe00, 0x143}, {0x0d3800, 0x12d}, {0x0ade00, 0x12d}, {0x088400, 0x11a}, {0x065000, 0x11a},
        {0x041c00, 0x108}, {0x020c00, 0x106},
    };
    u64 x = ppcfp_bits(val);
    u64 man = x & PPCFP_FRAC, sign = x & 0x8000000000000000ull;
    s64 e = (s64)(x & PPCFP_EXP);
    if (man == 0 && e == 0) return (f32)copysign(INFINITY, val);
    if ((u64)e == PPCFP_EXP) return man == 0 ? (f32)copysign(0.0, val) : (f32)ppcfp_quiet(val);
    if (e < (895LL << 52)) return (f32)copysign(3.40282346638528859812e+38, val); /* FLT_MAX */
    if (e >= (1149LL << 52)) return (f32)copysign(0.0, val);
    e = (0x7FDLL << 52) - e;
    int i = (int)(man >> 37);
    u64 r = sign | (u64)e | ((u64)(s64)(T[i / 1024].base - (T[i / 1024].dec * (i % 1024) + 1) / 2) << 29);
    return (f32)ppcfp_dbl(r);
}

/* frsqrte (Dolphin ApproximateReciprocalSquareRoot); resultado double (frsqrte escribe doble). */
static inline f64 PPC_FRSQRTE(f64 val) {
    static const struct { s32 base, dec; } T[32] = {
        {0x1a7e800, -0x568}, {0x17cb800, -0x4f3}, {0x1552800, -0x48d}, {0x130c000, -0x435},
        {0x10f2000, -0x3e7}, {0x0eff000, -0x3a2}, {0x0d2e000, -0x365}, {0x0b7c000, -0x32e},
        {0x09e5000, -0x2fc}, {0x0867000, -0x2d0}, {0x06ff000, -0x2a8}, {0x05ab800, -0x283},
        {0x046a000, -0x261}, {0x0339800, -0x243}, {0x0218800, -0x226}, {0x0105800, -0x20b},
        {0x3ffa000, -0x7a4}, {0x3c29000, -0x700}, {0x38aa000, -0x670}, {0x3572000, -0x5f2},
        {0x3279000, -0x584}, {0x2fb7000, -0x524}, {0x2d26000, -0x4cc}, {0x2ac0000, -0x47e},
        {0x2881000, -0x43a}, {0x2665000, -0x3fa}, {0x2468000, -0x3c2}, {0x2287000, -0x38e},
        {0x20c1000, -0x35e}, {0x1f12000, -0x332}, {0x1d79000, -0x30a}, {0x1bf4000, -0x2e6},
    };
    u64 x = ppcfp_bits(val);
    s64 man = (s64)(x & PPCFP_FRAC);
    u64 sign = x & 0x8000000000000000ull;
    s64 e = (s64)(x & PPCFP_EXP);
    if (man == 0 && e == 0) return sign ? -INFINITY : INFINITY;
    if ((u64)e == PPCFP_EXP) {
        if (man == 0) return sign ? ppcfp_dbl(PPCFP_NAN) : 0.0;
        return ppcfp_quiet(val);
    }
    if (sign) return ppcfp_dbl(PPCFP_NAN);
    if (!e) { /* normalizar subnormales */
        do {
            e -= 1LL << 52;
            man <<= 1;
        } while (!(man & (1LL << 52)));
        man &= (1LL << 52) - 1;
        e += 1LL << 52;
    }
    s64 lsb = e & (1LL << 52);
    e = ((0x3FFLL << 52) - ((e - (0x3FELL << 52)) / 2)) & (0x7FFLL << 52);
    int i = (int)((lsb | man) >> 37);
    u64 r = sign | (u64)e | ((u64)(s64)(T[i / 2048].base + T[i / 2048].dec * (i % 2048)) << 26);
    return ppcfp_dbl(r);
}

static inline f64 PPC_FSEL(f64 a, f64 b, f64 c) { return a >= 0.0 ? b : c; } /* NaN → c */

static inline s32 PPC_FCTIWZ(f64 x) {
    if (isnan(x)) return (s32)0x80000000u;
    f64 t = trunc(x);
    if (t >= 2147483648.0) return 0x7FFFFFFF;
    if (t < -2147483648.0) return (s32)0x80000000u;
    return (s32)t;
}

static inline u32 PPC_FP2U(f64 x) { /* __cvt_fp2unsigned */
    if (x != x) return 0xFFFFFFFFu; /* RKO (30/09/26 21:42) — T5.44b: NaN → -1 como el DOL (blt no salta, bge cr6 sí) */
    if (!(x >= 0.0)) return 0; /* negativos */
    if (x >= 4294967296.0) return 0xFFFFFFFFu;
    if (x < 2147483648.0) return (u32)PPC_FCTIWZ(x);
    return (u32)PPC_FCTIWZ(x - 2147483648.0) + 0x80000000u;
}
#endif

#endif /* GUEST_PPCFP_H */
