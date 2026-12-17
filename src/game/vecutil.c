/* RKO (27/09/26 14:36) — T5.34: trozo de una TU sin nombre (0x8007A60C-0x8007A850, G4NJDA): utilidades de vectores de 3 y 4
 * componentes (poner, copiar, sumar, restar, escalar), valor absoluto y trasponer una matriz 3×4 a 4×3 por PSMTXCopy. */
#include "guest/gmem.h"
#include "guest/ppcfp.h" /* RKO (12/10/26 22:14) — T5.63: fadds/fsubs/fmuls con el NaN de frA de Gekko */
#include "game/cxx.h"
#if !defined(__MWERKS__)
#include <math.h>
#endif

EXTERN_C_BEGIN
void PSMTXCopy(const f32* src, f32* dst);

void Set__9nlVector3Ffff(gf32* v, f32 x, f32 y, f32 z) {
    v[0].v = x;
    v[1].v = y;
    v[2].v = z;
}

void dJointSetCharacterNoMotionDirection(gf32* d, gf32* s) {
    d[0].v = s[0].v;
    d[1].v = s[1].v;
    d[2].v = s[2].v;
}

void fn_8007A638(gf32* d, gf32* a, gf32* b) {
    d[0].v = PPC_FSUBS(a[0].v, b[0].v);
    d[1].v = PPC_FSUBS(a[1].v, b[1].v);
    d[2].v = PPC_FSUBS(a[2].v, b[2].v);
    d[3].v = PPC_FSUBS(a[3].v, b[3].v);
}

void fn_8007A67C(gf32* d, gf32* a, f32 k) {
    d[0].v = PPC_FMULS(a[0].v, k);
    d[1].v = PPC_FMULS(a[1].v, k);
    d[2].v = PPC_FMULS(a[2].v, k);
    d[3].v = PPC_FMULS(a[3].v, k);
}

void fn_8007A6B0(gf32* d, gf32* a, gf32* b) {
    d[0].v = PPC_FADDS(a[0].v, b[0].v);
    d[1].v = PPC_FADDS(a[1].v, b[1].v);
    d[2].v = PPC_FADDS(a[2].v, b[2].v);
    d[3].v = PPC_FADDS(a[3].v, b[3].v);
}

/* el original devuelve el fabs sin frsp: tipo double */
f64 fn_8007A6F4(f64 x) {
#if defined(__MWERKS__)
    return __fabs(x);
#else
    return fabs(x);
#endif
}

/* matriz 3×4 → su traspuesta en m */
void fn_8007A6FC(f32* m, gf32* s) {
    gf32 t[12];

    t[0].v = s[0].v;
    t[4].v = s[1].v;
    t[8].v = s[2].v;
    t[1].v = s[4].v;
    t[5].v = s[5].v;
    t[9].v = s[6].v;
    t[2].v = s[8].v;
    t[6].v = s[9].v;
    t[10].v = s[10].v;
    t[3].v = s[3].v;
    t[7].v = s[7].v;
    t[11].v = s[11].v;
    PSMTXCopy((f32*)t, m);
}

void fn_8007A788(gf32* d, gf32* a, gf32* b) {
    d[0].v = PPC_FSUBS(a[0].v, b[0].v);
    d[1].v = PPC_FSUBS(a[1].v, b[1].v);
    d[2].v = PPC_FSUBS(a[2].v, b[2].v);
}

void fn_8007A7BC(gf32* d, gf32* s) {
    d[0].v = s[0].v;
    d[1].v = s[1].v;
    d[2].v = s[2].v;
    d[3].v = s[3].v;
}

void dVector4Set(gf32* v, f32 x, f32 y, f32 z, f32 w) {
    v[0].v = x;
    v[1].v = y;
    v[2].v = z;
    v[3].v = w;
}

void fn_8007A7F4(gf32* d, gf32* a, f32 k) {
    d[0].v = PPC_FMULS(a[0].v, k);
    d[1].v = PPC_FMULS(a[1].v, k);
    d[2].v = PPC_FMULS(a[2].v, k);
}

void fn_8007A81C(gf32* d, gf32* a, gf32* b) {
    d[0].v = PPC_FADDS(a[0].v, b[0].v);
    d[1].v = PPC_FADDS(a[1].v, b[1].v);
    d[2].v = PPC_FADDS(a[2].v, b[2].v);
}
EXTERN_C_END
