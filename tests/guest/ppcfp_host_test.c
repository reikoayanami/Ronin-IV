/* RKO (26/09/26 17:05) — T4.5: prueba de include/guest/ppcfp.h en el host (tools/check.sh [3]). */
#include <float.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "guest/ppcfp.h"
#include "ppcfp_vectors.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)

static u32 fbits(f32 f) {
    u32 u;
    memcpy(&u, &f, 4);
    return u;
}
static f32 fval(u32 u) {
    f32 f;
    memcpy(&f, &u, 4);
    return f;
}

/* RKO (22/10/26 16:01) — T7.1: FPSCR.NI es estado del SO del port (gos_fp_ni y PPC_SET_NI, port/src/os/gos.c). Esta
 * prueba no enlaza el port: hace de SO con un PPC_SET_NI que solo cambia la variable. */
int gos_fp_ni;
void PPC_SET_NI(int on) { gos_fp_ni = on != 0; }

int main(void) {
    /* 1) frsqrte: 57 vectores medidos en hardware (Dolphin) */
    int fr = 0;
    for (int i = 0; i < 57; i++) fr += ppcfp_bits(PPC_FRSQRTE(ppcfp_dbl(frsqrte_in[i]))) == frsqrte_out[i];
    CHECK(fr == 57);

    /* 2) fmadds con empate (ejemplo documentado en Dolphin): un solo redondeo → 0xBF55BF17 */
    f32 a = fval(0x42480000u), c = fval(0xBC88CC38u), b = fval(0x1B1C72A0u);
    CHECK(fbits(PPC_FNMADDS(a, c, b)) == 0x3F55BF17u || fbits(PPC_FMADDS(a, c, b)) == 0xBF55BF17u);
    CHECK(fbits(PPC_FMADDS(a, c, b)) == 0xBF55BF17u);
    CHECK(fbits((f32)fma(a, c, b)) == 0xBF55BF18u); /* doble redondeo ingenuo: 1 ulp distinto */
    CHECK(fbits(PPC_FMADDS(1.5f, 2.0f, 0.25f)) == fbits(3.25f));
    CHECK(fbits(PPC_FMSUBS(1.5f, 2.0f, 0.25f)) == fbits(2.75f));
    CHECK(fbits(PPC_FNMADDS(1.5f, 2.0f, 0.25f)) == fbits(-3.25f));

    /* 3) Force25Bit: frC double se redondea a 25 bits antes de multiplicar */
    f64 cd = 1.0 + ldexp(1.0, -25) + ldexp(1.0, -30);
    CHECK(fbits(PPC_FMULS(3.0, cd)) == 0x40400001u); /* 3·(1+2^-24) → 3+2^-22 */
    CHECK(fbits((f32)(3.0 * cd)) == 0x40400000u);    /* IEEE ingenuo: 3.0 */
    CHECK(fbits(PPC_FMULS(1.25f, 3.5f)) == fbits(4.375f)); /* con floats de verdad no cambia nada */

    /* 4) fres: especiales y precisión (≤ 1/4096 relativo) */
    CHECK(fbits(PPC_FRES(1.0)) == 0x3F7FF800u);
    CHECK(isinf(PPC_FRES(0.0)) && PPC_FRES(0.0) > 0 && PPC_FRES(-0.0) < 0);
    CHECK(PPC_FRES(INFINITY) == 0.0f && signbit(PPC_FRES(-INFINITY)));
    CHECK(PPC_FRES(1e-300) == FLT_MAX && PPC_FRES(1e300) == 0.0f);
    CHECK(isnan(PPC_FRES(NAN)));
    double worst = 0;
    for (u32 u = 0x00800000u; u < 0x7E800000u; u += 0x1357u) { /* [2^-126, 2^126): 1/x normal */
        f32 x = fval(u);
        double rel = fabs(PPC_FRES(x) * (double)x - 1.0);
        if (rel > worst) worst = rel;
    }
    printf("fres: error relativo máximo %.3g (límite 1/4096 = %.3g)\n", worst, 1.0 / 4096);
    CHECK(worst < 1.0 / 4096);

    /* 5) conversiones a entero (fctiwz) y a u32 (__cvt_fp2unsigned) */
    CHECK(PPC_FCTIWZ(-0.9) == 0 && PPC_FCTIWZ(2.9) == 2 && PPC_FCTIWZ(-2.9) == -2);
    CHECK(PPC_FCTIWZ(3e9) == 0x7FFFFFFF && PPC_FCTIWZ(INFINITY) == 0x7FFFFFFF);
    CHECK(PPC_FCTIWZ(-3e9) == (s32)0x80000000u && PPC_FCTIWZ(NAN) == (s32)0x80000000u);
    CHECK(PPC_FCTIWZ(2147483647.9) == 0x7FFFFFFF && PPC_FCTIWZ(-2147483648.5) == (s32)0x80000000u);
    /* RKO (30/09/26 22:15) — T5.44b: NaN → 0xFFFFFFFF como __cvt_fp2unsigned del DOL (comprobado con tools/ppcdiff) */
    CHECK(PPC_FP2U(-1.0) == 0 && PPC_FP2U(NAN) == 0xFFFFFFFFu && PPC_FP2U(5e9) == 0xFFFFFFFFu);
    CHECK(PPC_FP2U(3e9) == 3000000000u && PPC_FP2U(12.7) == 12u && PPC_FP2U(4294967295.5) == 0xFFFFFFFFu);

    /* 6) fsel y NaN a la PPC */
    CHECK(PPC_FSEL(0.0, 1.0, 2.0) == 1.0 && PPC_FSEL(-0.0, 1.0, 2.0) == 1.0 && PPC_FSEL(-1e-9, 1.0, 2.0) == 2.0);
    CHECK(PPC_FSEL(NAN, 1.0, 2.0) == 2.0);
    f64 qa = ppcfp_dbl(0x7FF0000000000001ull), qb = ppcfp_dbl(0x7FF8000000000002ull); /* sNaN a, qNaN b */
    CHECK(ppcfp_bits(PPC_FMADD(qa, 1.0, qb)) == 0x7FF8000000000001ull); /* primero a, silenciado */
    CHECK(ppcfp_bits(PPC_FMADD(1.0, 1.0, qb)) == 0x7FF8000000000002ull);
    CHECK(ppcfp_bits(PPC_FMADD(INFINITY, 0.0, 1.0)) == PPCFP_NAN); /* inf·0: NaN por defecto de PPC */

    /* 7) FPSCR.NI (modo no IEEE del SDK). RKO (22/10/26 16:01) — T7.1: las macros solo miran gos_fp_ni (el sustituto de
     * arriba no toca el FTZ del host): así se comprueba que no dependen del MXCSR. El FTZ del host que pone el
     * PPC_SET_NI de verdad (gos.c) se prueba en el port: port/tests/test_gos.c. */
    volatile f32 tiny = 1e-38f, k = 0.01f;
    f64 below = ldexp(1.0, -126) * (1.0 - ldexp(1.0, -30)); /* bajo el menor normal; redondea a 2^-126 */
    CHECK(!PPC_GET_NI());
    CHECK(tiny * k != 0.0f && fbits(PPC_FRSP(below)) == 0x00800000u); /* IEEE: subnormal; frsp → 2^-126 */
    PPC_SET_NI(1);
    CHECK(PPC_GET_NI());
    CHECK(tiny * k != 0.0f);                      /* el FTZ del host sigue apagado: lo de abajo es solo NI */
    CHECK(fbits((f32)below) == 0x00800000u);      /* C plano: el host decide tras redondear → normal */
    CHECK(fbits(PPC_FRSP(below)) == 0x00000000u); /* Gekko: decide antes de redondear → 0 */
    CHECK(fbits(PPC_FRSP(-below)) == 0x80000000u);
    CHECK(fbits(PPC_FMADDS(below, 1.0, 0.0)) == 0x00000000u);
    CHECK(fbits(PPC_FMULS(ldexp(1.0, -100), ldexp(1.0, -30))) == 0x00000000u); /* 2^-130: subnormal → 0 */
    CHECK(fbits(PPC_FADDS(below, 0.0)) == 0x00000000u);
    PPC_SET_NI(0);
    CHECK(!PPC_GET_NI() && fbits(PPC_FMULS(ldexp(1.0, -100), ldexp(1.0, -30))) == 0x00080000u); /* IEEE: 2^-130 = 2^19 · 2^-149 */

    /* 8) RKO (07/11/26 12:41) — T7.12b (B): la fma de las macros (ppcfp_fma; con PPCFP_FMA_SOFT, la propia) frente a la tabla
     * de bordes sacada de la fma de glibc en x86 (ppcfp_vectors.h; la prueba grande es ppcfp_fma_test). Este SO de prueba no
     * toca el FTZ del host: la fma de la libm solo coincide en las filas con NI = 0, la soft en todas (depende solo de NI). */
    int fv = 0, fvn = 0;
    for (int i = 0; i < (int)(sizeof fma_vec / sizeof fma_vec[0]); i++) {
        if (!PPCFP_FMA_SOFT && fma_vec[i][3]) continue;
        PPC_SET_NI((int)fma_vec[i][3]);
        f64 r = ppcfp_fma(ppcfp_dbl(fma_vec[i][0]), ppcfp_dbl(fma_vec[i][1]), ppcfp_dbl(fma_vec[i][2]));
        fv += (isnan(r) ? PPCFP_NAN : ppcfp_bits(r)) == fma_vec[i][4];
        fvn++;
    }
    PPC_SET_NI(0);
    CHECK(fv == fvn);
#if PPCFP_FMA_SOFT
    /* con NI y el FTZ del host apagado, la soft da ±0 también en el atajo del producto exacto (cancelación diminuta) y en
     * la ruta entera: 2^-511 · 2^-511·(1 + 2^-40) − 2^-1022 = 2^-1062 (subnormal: 2^12 · 2^-1074) */
    f64 aa = ldexp(1.0, -511), cc = ldexp(1.0 + ldexp(1.0, -40), -511), bb = -ldexp(1.0, -1022);
    CHECK(ppcfp_bits(ppcfp_fma(aa, cc, bb)) == 0x1000ull); /* NI = 0 */
    CHECK(ppcfp_bits(ppcfp_fma_soft(aa, cc, bb, 0)) == 0x1000ull);
    PPC_SET_NI(1);
    CHECK(ppcfp_bits(ppcfp_fma(aa, cc, bb)) == 0 && ppcfp_bits(ppcfp_fma(-aa, cc, -bb)) == 0x8000000000000000ull);
    CHECK(ppcfp_bits(PPC_FMADD(aa, cc, bb)) == 0 && ppcfp_bits(ppcfp_fma_soft(aa, cc, bb, 1)) == 0);
    PPC_SET_NI(0);

    /* 9) RKO (07/11/26 13:03) — T7.12b (B): con la fma soft, PPC_FMADDS y compañía con operandos f32 van por la vía f32
     * (ppcfp_madd_fff); tiene que dar los mismos bits que la general (ppcfp_gen_*), NaN incluidos: floats de bits al azar (con
     * NaN, inf, subnormales y ceros) y con exponentes moderados, con NI 0 y 1; y empates construidos (producto de 25-28 bits con
     * el patrón de empate y b = ±ulp/4 del doble), donde redondear dos veces daría otro float. */
    {
        u64 st = 0x9E3779B97F4A7C15ull;
#define XS() (st ^= st << 13, st ^= st >> 7, st ^= st << 17)
        int dif = 0, emp = 0, empdist = 0;
        for (int ni = 0; ni < 2; ni++) {
            PPC_SET_NI(ni);
            for (int i = 0; i < 1000000; i++) {
                u32 r1 = (u32)XS(), r2 = (u32)(st >> 32), r3 = (u32)XS();
                if (i & 1) { /* exponentes moderados: cancelaciones y empates de verdad */
                    r1 = (r1 & 0x80FFFFFFu) | 0x3F000000u;
                    r2 = (r2 & 0x80FFFFFFu) | 0x3F000000u;
                    r3 = (r3 & 0x81FFFFFFu) | 0x3E000000u;
                }
                f32 a = fval(r1), c = fval(r2), b = fval(r3);
                dif += fbits(PPC_FMADDS(a, c, b)) != fbits(ppcfp_gen_PPC_FMADDS(a, c, b));
                dif += fbits(PPC_FMSUBS(a, c, b)) != fbits(ppcfp_gen_PPC_FMSUBS(a, c, b));
                dif += fbits(PPC_FNMADDS(a, c, b)) != fbits(ppcfp_gen_PPC_FNMADDS(a, c, b));
                dif += fbits(PPC_FNMSUBS(a, c, b)) != fbits(ppcfp_gen_PPC_FNMSUBS(a, c, b));
            }
            for (int i = 0; i < 400000; i++) { /* empates: a y c de 14 bits → producto de ≤ 28 bits */
                u32 r1 = ((u32)XS() & 0x807FFC00u) | 0x3F800000u, r2 = ((u32)(st >> 32) & 0x807FFC00u) | 0x40000000u;
                f32 a = fval(r1), c = fval(r2);
                f64 p = (f64)a * c;
                if ((ppcfp_bits(p) & 0x1FFFFFFFull) != 0x10000000ull) continue;
                f32 b = (f32)ldexp((XS() & 1) ? 1.0 : -1.0, ilogb(p) - 54); /* un cuarto del ulp del doble */
                emp++;
                empdist += fbits(PPC_FMADDS(a, c, b)) != fbits((f32)((f64)a * c + b)); /* el doble redondeo ingenuo falla */
                dif += fbits(PPC_FMADDS(a, c, b)) != fbits(ppcfp_gen_PPC_FMADDS(a, c, b));
                dif += fbits(PPC_FMSUBS(a, c, b)) != fbits(ppcfp_gen_PPC_FMSUBS(a, c, b));
                dif += fbits(PPC_FNMSUBS(a, c, -b)) != fbits(ppcfp_gen_PPC_FNMSUBS(a, c, -b));
            }
        }
        PPC_SET_NI(0);
#undef XS
        printf("vía f32: %d diferencias; %d empates construidos (%d en que el doble redondeo ingenuo da otro float)\n", dif, emp,
               empdist);
        CHECK(dif == 0 && emp > 1000 && empdist > emp / 4);
    }
#endif
#if (defined(__vita__) || (defined(__arm__) && !defined(__ARM_FEATURE_FMA))) && !PPCFP_FMA_SOFT
#error "en ARM sin fma de hardware PPCFP_FMA_SOFT tiene que estar a 1"
#endif

    if (fails) {
        fprintf(stderr, "ppcfp_host_test: %d fallo(s)\n", fails);
        return 1;
    }
    printf("ppcfp_host_test: OK (frsqrte 57/57 vectores de hardware; fma %d/%d bordes, PPCFP_FMA_SOFT=%d)\n", fv, fvn,
           PPCFP_FMA_SOFT);
    return 0;
}
