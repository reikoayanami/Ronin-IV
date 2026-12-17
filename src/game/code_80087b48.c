/* RKO (02/10/26 20:01) — T5.49: game/code_80087b48.c (0x80087B48-0x80088114, G4NJDA; trozo sin nombre en el hueco entre jmtx.c y vec3.c; decomp propio desde el asm de GNT4): fn_80087D6C, fn_80087F84 y vecinas (12 funciones). En el DOL, su asm original; en el port, C de lo que se alcanza. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void MATH_atan2();
void PSMTXConcat();
void PSMTXMultVec();
void PSVECMag();
void fn_800882E0();
extern u8 lbl_8020BDE8[];
extern u8 lbl_8020BE18[];
extern u8 lbl_8027703C[4];
extern const gf32 lbl_80279320;
extern const gf64 lbl_80279328;
extern const gf64 lbl_80279330;
extern const gf32 lbl_80279338;
extern const gf32 lbl_8027933C;
extern const gf64 lbl_80279340;
extern const gf32 lbl_80279348;
extern const gf64 lbl_80279350;
extern const gf32 lbl_80279358;
extern const gf64 lbl_80279360;
void fn_80087B48();
void fn_80087BFC();
void fn_80087D1C();
void fn_80087D6C();
void fn_80087EEC();
void fn_80087F84();
void fn_80087FF4();
void fn_8008808C();
void fn_800880B8();
void fn_800880D4();
void fn_800880E4();
void fn_80088100();

asm void fn_80087B48() {
    nofralloc
    stwu r1, -0x20(r1)
    lfs f3, lbl_8027933C(r2)
    lfs f1, 0x0(r4)
    lfs f0, 0x4(r4)
    fmuls f2, f3, f1
    lwz r8, lbl_8027703C(r13)
    fmuls f1, f3, f0
    lfd f0, lbl_80279340(r2)
    fctiwz f2, f2
    fctiwz f1, f1
    stfd f2, 0x8(r1)
    stfd f1, 0x10(r1)
    lwz r6, 0xc(r1)
    lwz r5, 0x14(r1)
    addi r0, r6, 0x2
    srawi r6, r0, 2
    addi r7, r6, 0x1000
    addi r0, r5, 0x2
    srawi r9, r0, 2
    rlwinm r6, r6, 2, 16, 29
    addi r5, r9, 0x1000
    rlwinm r7, r7, 2, 16, 29
    rlwinm r0, r9, 2, 16, 29
    lfsx f3, r8, r6
    rlwinm r5, r5, 2, 16, 29
    lfsx f2, r8, r7
    lfsx f4, r8, r5
    lfsx f5, r8, r0
    stfs f2, 0x0(r3)
    lfs f1, 0x4(r4)
    fabs f1, f1
    fcmpo cr0, f1, f0
    ble lbl_80087BD8
    fmuls f0, f4, f3
    stfs f0, 0x4(r3)
    b lbl_80087BE4
lbl_80087BD8:
    fneg f0, f3
    fmuls f0, f4, f0
    stfs f0, 0x4(r3)
lbl_80087BE4:
    fmuls f0, f5, f2
    stfs f0, 0x8(r3)
    lfs f0, 0xc(r4)
    stfs f0, 0xc(r3)
    addi r1, r1, 0x20
    blr
}

asm void fn_80087BFC() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stfd f31, 0x20(r1)
    psq_st f31, 0x28(r1), 0, 0
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r31, r4
    mr r30, r3
    lfs f31, 0x4(r4)
    lfs f1, 0x8(r4)
    fmr f2, f31
    bl MATH_atan2
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x14(r1)
    lfd f3, lbl_80279328(r2)
    stw r0, 0x10(r1)
    lfs f1, lbl_80279348(r2)
    lfd f2, 0x10(r1)
    lfs f0, lbl_80279338(r2)
    fsubs f2, f2, f3
    fmuls f1, f1, f2
    stfs f1, 0x4(r30)
    lfs f1, 0x8(r31)
    fmuls f1, f1, f1
    fmadds f2, f31, f31, f1
    fcmpo cr0, f2, f0
    ble lbl_80087CBC
    frsqrte f1, f2
    lfd f4, lbl_80279330(r2)
    lfd f3, lbl_80279350(r2)
    fmul f0, f1, f1
    fmul f1, f4, f1
    fnmsub f0, f2, f0, f3
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f4, f1
    fnmsub f0, f2, f0, f3
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f4, f1
    fnmsub f0, f2, f0, f3
    fmul f0, f1, f0
    fmul f0, f2, f0
    frsp f0, f0
    stfs f0, 0x8(r1)
    lfs f2, 0x8(r1)
lbl_80087CBC:
    lfs f1, 0x0(r31)
    bl MATH_atan2
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x14(r1)
    lfd f3, lbl_80279328(r2)
    stw r0, 0x10(r1)
    lfs f1, lbl_80279348(r2)
    lfd f2, 0x10(r1)
    lfs f0, lbl_80279338(r2)
    fsubs f2, f2, f3
    fmuls f1, f1, f2
    stfs f1, 0x0(r30)
    stfs f0, 0x8(r30)
    lfs f0, 0xc(r31)
    stfs f0, 0xc(r30)
    psq_l f31, 0x28(r1), 0, 0
    lwz r0, 0x34(r1)
    lfd f31, 0x20(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_80087D1C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lfs f0, 0x8(r3)
    lfs f1, 0x0(r3)
    fneg f2, f0
    bl MATH_atan2
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xc(r1)
    lfd f2, lbl_80279328(r2)
    stw r0, 0x8(r1)
    lfs f0, lbl_80279348(r2)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f1, f0, f1
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80087D6C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lfs f0, lbl_80279338(r2)
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    lfs f1, 0x4(r4)
    lfs f2, 0x0(r4)
    fabs f3, f1
    lfs f1, 0x8(r4)
    fabs f2, f2
    fabs f4, f1
    fadd f1, f2, f3
    fadd f1, f4, f1
    frsp f1, f1
    fcmpu cr0, f1, f0
    beq lbl_80087E48
    mr r3, r31
    bl PSVECMag
    lfs f0, lbl_80279338(r2)
    fcmpu cr0, f0, f1
    beq lbl_80087DFC
    lfs f2, lbl_80279320(r2)
    lfs f0, 0x0(r31)
    fdivs f1, f2, f1
    fmuls f0, f0, f1
    stfs f0, 0x0(r30)
    lfs f0, 0x4(r31)
    fmuls f0, f0, f1
    stfs f0, 0x4(r30)
    lfs f0, 0x8(r31)
    fmuls f0, f0, f1
    stfs f0, 0x8(r30)
    b lbl_80087E40
lbl_80087DFC:
    lfs f1, 0x0(r31)
    mr r3, r31
    lfs f0, lbl_80279358(r2)
    fadds f0, f1, f0
    stfs f0, 0x0(r31)
    bl PSVECMag
    lfs f2, lbl_80279320(r2)
    lfs f0, 0x0(r31)
    fdivs f1, f2, f1
    fmuls f0, f0, f1
    stfs f0, 0x0(r30)
    lfs f0, 0x4(r31)
    fmuls f0, f0, f1
    stfs f0, 0x4(r30)
    lfs f0, 0x8(r31)
    fmuls f0, f0, f1
    stfs f0, 0x8(r30)
lbl_80087E40:
    li r3, 0x1
    b lbl_80087ED4
lbl_80087E48:
    clrlwi r0, r5, 24
    cmpwi r0, 0x78
    beq lbl_80087E8C
    bge lbl_80087E7C
    cmpwi r0, 0x59
    beq lbl_80087EA4
    bge lbl_80087E70
    cmpwi r0, 0x58
    bge lbl_80087E8C
    b lbl_80087ED0
lbl_80087E70:
    cmpwi r0, 0x5b
    bge lbl_80087ED0
    b lbl_80087EBC
lbl_80087E7C:
    cmpwi r0, 0x7a
    beq lbl_80087EBC
    bge lbl_80087ED0
    b lbl_80087EA4
lbl_80087E8C:
    lfs f1, lbl_80279320(r2)
    lfs f0, lbl_80279338(r2)
    stfs f1, 0x0(r30)
    stfs f0, 0x8(r30)
    stfs f0, 0x4(r30)
    b lbl_80087ED0
lbl_80087EA4:
    lfs f1, lbl_80279320(r2)
    lfs f0, lbl_80279338(r2)
    stfs f1, 0x4(r30)
    stfs f0, 0x8(r30)
    stfs f0, 0x0(r30)
    b lbl_80087ED0
lbl_80087EBC:
    lfs f1, lbl_80279320(r2)
    lfs f0, lbl_80279338(r2)
    stfs f1, 0x8(r30)
    stfs f0, 0x4(r30)
    stfs f0, 0x0(r30)
lbl_80087ED0:
    li r3, 0x0
lbl_80087ED4:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80087EEC() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    lfd f1, lbl_80279360(r2)
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    mr r31, r5
    stw r30, 0x38(r1)
    mr r30, r3
    lfs f0, 0x4(r5)
    lfs f2, 0x0(r5)
    fabs f3, f0
    lfs f0, 0x8(r5)
    fabs f2, f2
    fabs f4, f0
    fadd f0, f2, f3
    fadd f0, f4, f0
    fcmpu cr0, f1, f0
    bne lbl_80087F48
    lfs f0, lbl_80279338(r2)
    stfs f0, 0x0(r30)
    stfs f0, 0x4(r30)
    stfs f0, 0x8(r30)
    b lbl_80087F6C
lbl_80087F48:
    mr r3, r4
    addi r4, r1, 0x8
    bl fn_800882E0
    addi r3, r1, 0x8
    bl fn_80088100
    mr r4, r31
    mr r5, r30
    addi r3, r1, 0x8
    bl PSMTXMultVec
lbl_80087F6C:
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_80087F84() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lfd f1, lbl_80279360(r2)
    mr r6, r3
    stw r0, 0x14(r1)
    lfs f0, 0x4(r5)
    lfs f2, 0x0(r5)
    fabs f3, f0
    lfs f0, 0x8(r5)
    fabs f2, f2
    fabs f4, f0
    fadd f0, f2, f3
    fadd f0, f4, f0
    fcmpu cr0, f1, f0
    bne lbl_80087FD4
    lfs f0, lbl_80279338(r2)
    stfs f0, 0x0(r6)
    stfs f0, 0x4(r6)
    stfs f0, 0x8(r6)
    b lbl_80087FE4
lbl_80087FD4:
    mr r3, r4
    mr r4, r5
    mr r5, r6
    bl PSMTXMultVec
lbl_80087FE4:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80087FF4() {
    nofralloc
    cmplwi r3, 0x0
    stwu r1, -0x20(r1)
    beq lbl_8008805C
    subi r4, r3, 0x1
    cmplwi r4, 0x7
    ble lbl_80088010
    li r4, 0x7
lbl_80088010:
    lis r3, lbl_8020BE18@ha
    lis r0, 0x4330
    slwi r4, r4, 3
    stw r0, 0x10(r1)
    addi r3, r3, lbl_8020BE18@l
    lfd f2, lbl_80279328(r2)
    lfsx f3, r3, r4
    add r3, r3, r4
    lfs f0, 0x4(r3)
    fmuls f1, f1, f3
    fctiwz f1, f1
    stfd f1, 0x8(r1)
    lwz r0, 0xc(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f1, f1, f0
    b lbl_80088084
lbl_8008805C:
    fctiwz f0, f1
    lis r0, 0x4330
    stw r0, 0x8(r1)
    lfd f1, lbl_80279328(r2)
    stfd f0, 0x10(r1)
    lwz r0, 0x14(r1)
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f0, 0x8(r1)
    fsubs f1, f0, f1
lbl_80088084:
    addi r1, r1, 0x20
    blr
}

asm void fn_8008808C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r6, lbl_8020BDE8@ha
    mr r5, r4
    stw r0, 0x14(r1)
    addi r4, r6, lbl_8020BDE8@l
    bl PSMTXConcat
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800880B8() {
    nofralloc
    lfs f0, 0xc(r3)
    stfs f0, 0xc(r4)
    lfs f0, 0x1c(r3)
    stfs f0, 0x1c(r4)
    lfs f0, 0x2c(r3)
    stfs f0, 0x2c(r4)
    blr
}

asm void fn_800880D4() {
    nofralloc
    stfs f1, 0xc(r3)
    stfs f2, 0x1c(r3)
    stfs f3, 0x2c(r3)
    blr
}

asm void fn_800880E4() {
    nofralloc
    lfs f0, 0x0(r3)
    stfs f0, 0xc(r4)
    lfs f0, 0x4(r3)
    stfs f0, 0x1c(r4)
    lfs f0, 0x8(r3)
    stfs f0, 0x2c(r4)
    blr
}

asm void fn_80088100() {
    nofralloc
    lfs f0, lbl_80279338(r2)
    stfs f0, 0x2c(r3)
    stfs f0, 0x1c(r3)
    stfs f0, 0xc(r3)
    blr
}

#else
/* RKO (02/10/26 20:02) — T5.49: C del port de fn_80087D6C (normalizar un vector, o eje por defecto si es nulo) y fn_80087F84
 * (vector por matriz salvo que sea nulo), que usa modeldyn.c en los huesos dinámicos. El resto del trozo sigue en los
 * stubs del port. */
#include <math.h>
#include "guest/ppcfp.h"

extern const gf32 lbl_80279320; /* 1.0f */
extern const gf32 lbl_80279338; /* 0.0f */
extern const gf32 lbl_80279358; /* 1e-5f */
extern const gf64 lbl_80279360; /* 0.0 */
f32 PSVECMag(const void* v);
void PSMTXMultVec(const f32* m, const void* src, void* dst);

/* dst = src normalizado (1/|src| con fdivs, fmuls por componente) → 1. Si |x|+|y|+|z| (en doble, frsp) es 0, dst = el
 * eje unitario de axis ('x'/'X', 'y'/'Y', 'z'/'Z'; otro valor: dst sin tocar) → 0. Si la suma no es 0 pero la norma sí
 * (subnormales), suma 1e-5 a src.x y vuelve a medir, como el original */
s32 fn_80087D6C(f32* dst, f32* src, s32 axis) {
    gf32* d = (gf32*)dst;
    gf32* v = (gf32*)src;
    f32 zero = lbl_80279338.v;
    f64 sum = (f64)fabsf(v[0].v) + (f64)fabsf(v[1].v);
    f32 mag, r;

    sum = (f64)fabsf(v[2].v) + sum;
    if (PPC_FRSP(sum) == zero) {
        f32 one = lbl_80279320.v;

        switch ((u8)axis) {
        case 'X':
        case 'x':
            d[0].v = one;
            d[2].v = zero;
            d[1].v = zero;
            break;
        case 'Y':
        case 'y':
            d[1].v = one;
            d[2].v = zero;
            d[0].v = zero;
            break;
        case 'Z':
        case 'z':
            d[2].v = one;
            d[1].v = zero;
            d[0].v = zero;
            break;
        }
        return 0;
    }
    mag = PSVECMag((void*)v);
    if (zero == mag) {
        v[0].v = v[0].v + lbl_80279358.v;
        mag = PSVECMag((void*)v);
    }
    r = lbl_80279320.v / mag;
    d[0].v = PPC_FMULS(v[0].v, r);
    d[1].v = PPC_FMULS(v[1].v, r);
    d[2].v = PPC_FMULS(v[2].v, r);
    return 1;
}

/* dst = mtx · src, o (0, 0, 0) si |x|+|y|+|z| (en doble, sin frsp) es 0 */
void fn_80087F84(f32* dst, f32* mtx, f32* src) {
    const gf32* v = (const gf32*)src;
    f64 sum = (f64)fabsf(v[0].v) + (f64)fabsf(v[1].v);

    sum = (f64)fabsf(v[2].v) + sum;
    if (lbl_80279360.v == sum) {
        gf32* d = (gf32*)dst;
        f32 zero = lbl_80279338.v;

        d[0].v = zero;
        d[1].v = zero;
        d[2].v = zero;
        return;
    }
    PSMTXMultVec(mtx, src, dst);
}

/* RKO (02/10/26 21:40) — T5.50: C del port de fn_80087B48 (dos ángulos en grados → eje unitario con la tabla de senos),
 * fn_80087BFC (la inversa, con MATH_atan2 y la raíz en línea de MSL), fn_800880D4 (poner la traslación de una matriz
 * 3×4) y fn_80088100 (ponerla a 0), desde el asm. El 4.º valor del vector pasa tal cual. */
extern GPTR(f32) lbl_8027703C;   /* tabla de senos (0x4000 entradas; coseno = +0x1000) */
extern const gf64 lbl_80279330;  /* 0.5 */
extern const gf32 lbl_8027933C;  /* 65536/360 (grados → ángulo de 16 bits) */
extern const gf64 lbl_80279340;  /* 90.0 */
extern const gf32 lbl_80279348;  /* 360/65536 (ángulo de 16 bits → grados) */
extern const gf64 lbl_80279350;  /* 3.0 */
s32 MATH_atan2(f32 y, f32 x);

#define TSIN(i) (((gf32*)GVP(f32, lbl_8027703C))[(u32)(i) & 0x3FFFu].v)

/* d = (cos a, ±sin a · cos b, sin b · cos a, s[3]), con a = s[0] y b = s[1] (fctiwz y (x + 2) >> 2); el signo de la
 * segunda es + solo si |s[1]| > 90 (con NaN, −), y s[1] se relee tras escribir d[0] */
void fn_80087B48(f32* out, f32* in) {
    gf32* d = (gf32*)out;
    gf32* s = (gf32*)in;
    f32 k = lbl_8027933C.v;
    s32 a = PPC_FCTIWZ(k * s[0].v);
    s32 b = PPC_FCTIWZ(k * s[1].v);
    s32 ia = (s32)((u32)a + 2u) >> 2;
    s32 ib = (s32)((u32)b + 2u) >> 2;
    f32 sa = TSIN(ia);
    f32 ca = TSIN((u32)ia + 0x1000u);
    f32 cb = TSIN((u32)ib + 0x1000u);
    f32 sb = TSIN(ib);

    d[0].v = ca;
    if ((f64)fabsf(s[1].v) > lbl_80279340.v) {
        d[1].v = cb * sa;
    } else {
        d[1].v = cb * -sa;
    }
    d[2].v = sb * ca;
    d[3].v = s[3].v;
}

/* d = (atan2(s[0], |(s[1], s[2])|), atan2(s[2], s[1]), 0, s[3]) en grados; s[2] se relee tras escribir d[1] */
void fn_80087BFC(f32* out, f32* in) {
    gf32* d = (gf32*)out;
    gf32* s = (gf32*)in;
    f32 y = s[1].v;
    f32 q;

    d[1].v = lbl_80279348.v * (f32)MATH_atan2(s[2].v, y);
    q = s[2].v;
    q = PPC_FMADDS(y, y, q * q);
    if (q > lbl_80279338.v) { /* sqrtf en línea de MSL: frsqrte y 3 pasos de Newton en doble */
        f64 half = lbl_80279330.v, three = lbl_80279350.v;
        f64 r = PPC_FRSQRTE(q), t;
        int n;

        for (n = 0; n < 3; n++) {
            t = r * r;
            r = half * r;
            /* RKO (02/10/26 22:05) — T5.50: fnmsub no cambia el signo de un NaN (q = +inf: inf·0); como
             * PPC_FNMSUBS de ppcfp.h y Dolphin */
            t = PPC_FMSUB(q, t, three);
            t = isnan(t) ? t : -t;
            r = r * t;
        }
        q = PPC_FRSP((f64)q * r);
    }
    d[0].v = lbl_80279348.v * (f32)MATH_atan2(s[0].v, q);
    d[2].v = lbl_80279338.v;
    d[3].v = s[3].v;
}

/* traslación de una matriz 3×4 (+0xC, +0x1C, +0x2C) */
void fn_800880D4(f32* m, f32 x, f32 y, f32 z) {
    gf32* d = (gf32*)m;

    d[3].v = x;
    d[7].v = y;
    d[11].v = z;
}

/* traslación a 0 (en el orden del asm: +0x2C, +0x1C, +0xC) */
void fn_80088100(f32* m) {
    gf32* d = (gf32*)m;
    f32 zero = lbl_80279338.v;

    d[11].v = zero;
    d[7].v = zero;
    d[3].v = zero;
}

/* RKO (03/10/26 15:15) — T5.51: C del port de fn_80087FF4 (redondeo de x a n decimales, n = 1..8, tope 8; n = 0: truncar a entero),
 * desde el asm. lbl_8020BE18: pares (10^k, 10^-k) en float. fctiwz trunca hacia 0 (satura; NaN → 0x80000000) y el entero
 * vuelve a float con un solo redondeo (fsubs de 2^52 + 2^31); los productos son fmuls. La usa fn_80088130. */
extern u8 lbl_8020BE18[];
f32 fn_80087FF4(u32 n, f32 x) {
    if (n != 0) {
        u32 k = n - 1;
        gf32* t;

        if (k > 7) k = 7;
        t = (gf32*)(lbl_8020BE18 + k * 8);
        return (f32)PPC_FCTIWZ(x * t[0].v) * t[1].v;
    }
    return (f32)PPC_FCTIWZ(x);
}

/* RKO (04/10/26 09:29) — T5.53: fn_800880B8, copiar la traslación (+0xC, +0x1C, +0x2C) de src a dst, desde el asm
 * (lfs/stfs en ese orden; la llama handle_tex_obj cada dibujo 2D) */
void fn_800880B8(f32* src, f32* dst) {
    const gf32* s = (const gf32*)src;
    gf32* d = (gf32*)dst;

    d[3].v = s[3].v;
    d[7].v = s[7].v;
    d[11].v = s[11].v;
}

/* RKO (30/10/26 08:35) — T5.79 (P1): fn_80087D1C, fn_80087EEC, fn_8008808C y fn_800880E4, desde el asm (ninguna la alcanza un
 * escenario; validadas con ppcdiff, build/t579/p1/pd). */
extern u8 lbl_8020BDE8[];          /* matriz 3×4 (0x30 B) que fn_8008808C pone a la derecha */
void fn_800882E0(f32* src, f32* dst);                  /* code_80088130.c */
void PSMTXConcat(const f32* a, const f32* b, f32* ab);
f32 fn_80087D1C(void* v);
void fn_80087EEC(f32* d, f32* m, f32* v);
void fn_8008808C(f32* src, f32* dst);
void fn_800880E4(f32* v, f32* m);

/* ángulo en grados de (v.x, −v.z): (360/65536) · MATH_atan2(v.x, −v.z) (fneg, conversión con signo y fmuls con frA = la
 * constante; el asm deja v en r3, que MATH_atan2 no lee) */
f32 fn_80087D1C(void* v) {
    const gf32* p = (const gf32*)v;
    f32 z = p[2].v;

    return PPC_FMULS(lbl_80279348.v, (f32)MATH_atan2(p[0].v, -z));
}

/* d = (la matriz de fn_800882E0(m) sin traslación) · v, o (0, 0, 0) si |x|+|y|+|z| (en doble, sin frsp: fcmpu, con NaN
 * no) es 0, como fn_80087F84. d y v pueden ser el mismo vector (los llamadores de model1.c lo hacen). */
void fn_80087EEC(f32* d, f32* m, f32* v) {
    const gf32* s = (const gf32*)v;
    f64 sum = (f64)__builtin_fabsf(s[0].v) + (f64)__builtin_fabsf(s[1].v);
    gf32 mt[12];                                       /* sp+0x8 */

    sum = (f64)__builtin_fabsf(s[2].v) + sum;
    if (lbl_80279360.v == sum) {
        gf32* o = (gf32*)d;
        f32 zero = lbl_80279338.v;

        o[0].v = zero;
        o[1].v = zero;
        o[2].v = zero;
        return;
    }
    fn_800882E0(m, (f32*)(void*)mt);
    fn_80088100((f32*)(void*)mt);
    PSMTXMultVec((const f32*)(void*)mt, (const void*)v, (void*)d);
}

/* dst = src · lbl_8020BDE8 */
void fn_8008808C(f32* src, f32* dst) {
    PSMTXConcat(src, (const f32*)(void*)lbl_8020BDE8, dst);
}

/* poner v como traslación de la matriz 3×4 m (+0xC, +0x1C, +0x2C; lfs/stfs en ese orden) */
void fn_800880E4(f32* v, f32* m) {
    const gf32* s = (const gf32*)v;
    gu32* d = (gu32*)m;

    d[3].v = ((const gu32*)s)[0].v;
    d[7].v = ((const gu32*)s)[1].v;
    d[11].v = ((const gu32*)s)[2].v;
}
#endif
