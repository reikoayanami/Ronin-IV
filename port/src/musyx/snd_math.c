/* RKO (19/11/26 10:01) — T8.13 (orq): esqueleto; C del port de musyx/snd_math.c (0x801F7D14-0x801F7E74): salApplyMatrix, salNormalizeVector. Dueño: C.
 * RKO (19/11/26 10:09) — T8.13 (C): el C de libs/musyx/src/musyx/runtime/snd_math.c (MIT) como guía, comprobado contra el asm de GNT4: cada fmuls/fadds
 * con sus operandos en el orden del asm (frA decide el NaN), y la sqrtf en línea de MSL (frsqrte y 3 pasos de Newton en doble, con fsub,
 * y x·g con frsp). Las otras funciones de la TU de libs/musyx (salCrossProduct, salInvertMatrix) no están en el DOL. */
#include "musyx/mx_port.h"
#include "musyx/mx_math.h"
#include "guest/ppcfp.h"

/* out = mat·in + t, fila a fila; cada fila relee in (si out es in, la fila siguiente ve lo escrito, como el asm):
 * t + (m2·z + (m0·x + m1·y)) */
void salApplyMatrix(SND_FMATRIX* mat, SND_FVECTOR* in, SND_FVECTOR* out) {
    out->x = PPC_FADDS(mat->t[0], PPC_FADDS(PPC_FMULS(mat->m[0][2], in->z),
                                            PPC_FADDS(PPC_FMULS(mat->m[0][0], in->x), PPC_FMULS(mat->m[0][1], in->y))));
    out->y = PPC_FADDS(mat->t[1], PPC_FADDS(PPC_FMULS(mat->m[1][2], in->z),
                                            PPC_FADDS(PPC_FMULS(mat->m[1][0], in->x), PPC_FMULS(mat->m[1][1], in->y))));
    out->z = PPC_FADDS(mat->t[2], PPC_FADDS(PPC_FMULS(mat->m[2][2], in->z),
                                            PPC_FADDS(PPC_FMULS(mat->m[2][0], in->x), PPC_FMULS(mat->m[2][1], in->y))));
}

static inline f64 d_mul(f64 a, f64 c) { return ppcfp_nan2(a * c, a, c); } /* fmul frD, a, c */
static inline f64 d_sub(f64 a, f64 b) { return ppcfp_nan2(a - b, a, b); } /* fsub */

/* l = z² + (x² + y²); si l > 0 (fcmpo + ble: con NaN o ≤ 0 se divide por l tal cual), l = frsp(l·g) con g de frsqrte y 3 pasos
 * (g·g; 0,5·g; l·g²; 3 − eso; g·t); luego cada componente entre l (fdivs, relee el vector) y devuelve l */
f32 salNormalizeVector(SND_FVECTOR* vec) {
    f32 l;
    f64 g, t;
    int k;

    l = PPC_FADDS(PPC_FMULS(vec->z, vec->z), PPC_FADDS(PPC_FMULS(vec->x, vec->x), PPC_FMULS(vec->y, vec->y)));
    if (l > 0.0f) {
        g = PPC_FRSQRTE(l);
        for (k = 0; k < 3; k++) {
            t = d_mul(g, g);
            g = d_mul(0.5, g);
            t = d_mul(l, t);
            t = d_sub(3.0, t);
            g = d_mul(g, t);
        }
        l = PPC_FRSP(d_mul(l, g));
    }
    vec->x = PPC_FDIVS(vec->x, l);
    vec->y = PPC_FDIVS(vec->y, l);
    vec->z = PPC_FDIVS(vec->z, l);
    return l;
}
