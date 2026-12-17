/* RKO (27/09/26 12:56) — T5.28: game/math.c (0x80012498-0x80012C28, G4NJDA; nombre propio): matemáticas del juego con ángulos enteros de 16 bits (65536 = una vuelta): tablas de senos (0x4000 entradas) y arcotangentes (0x801) creadas en MATH_Init, atan/atan2 por octantes, esféricas → cartesianas, eje + giro → ángulos, reflexión. En el DOL, su asm original; en el port, C de lo que se usa. OJO: sin/atan del port son los de libm (el DOL usa los de MSL). */
#include "game/slib.h"

EXTERN_C_BEGIN
void MATH_sph2cart(f32* out, f32* in);
void MATH_vec_euler_rotation(f32* out, f32* in);
s32 MATH_atan(f32 t);
s32 MATH_atan2(f32 y, f32 x);
void MATH_Init(void);
EXTERN_C_END

#if defined(__MWERKS__)
void atan();
extern u8 lbl_80222BA8[];
extern u8 lbl_80277038[4];
extern u8 lbl_8027703C[4];
extern const gf32 lbl_80277D48;
extern const gf32 lbl_80277D4C;
extern const gf32 lbl_80277D50;
extern const gf64 lbl_80277D58;
extern const gf64 lbl_80277D60;
extern const gf64 lbl_80277D68;
extern const gf32 lbl_80277D70;
extern const gf32 lbl_80277D74;
extern const gf32 lbl_80277D78;
extern const gf32 lbl_80277D7C;
extern const gf32 lbl_80277D80;
extern const gf32 lbl_80277D84;
extern const gf32 lbl_80277D88;
extern const gf32 lbl_80277D8C;
extern const gf32 lbl_80277D90;
void sin();
void MATH_yaw_pitch_roll();
void MATH_vec_reflect();
void MATH_800127f4_();
void MATH_80012878_();
void MATH_vec_zx_atan2();

asm void MATH_sph2cart(f32* out, f32* in) {
    nofralloc
    stwu r1, -0x20(r1)
    lfs f2, lbl_80277D48(r2)
    lfs f1, 0x0(r4)
    lfs f0, 0x4(r4)
    fmuls f1, f2, f1
    lwz r8, lbl_8027703C(r13)
    fmuls f0, f2, f0
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x8(r1)
    stfd f0, 0x10(r1)
    lwz r6, 0xc(r1)
    lwz r5, 0x14(r1)
    addi r0, r6, 0x2
    srawi r7, r0, 2
    addi r0, r5, 0x2
    srawi r5, r0, 2
    addi r6, r5, 0x1000
    addi r0, r7, 0x1000
    rlwinm r7, r7, 2, 16, 29
    rlwinm r5, r5, 2, 16, 29
    rlwinm r6, r6, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f0, r8, r7
    lfsx f1, r8, r6
    lfsx f3, r8, r5
    lfsx f2, r8, r0
    fmuls f1, f0, f1
    fmuls f0, f0, f3
    stfs f2, 0x0(r3)
    stfs f1, 0x4(r3)
    stfs f0, 0x8(r3)
    lfs f0, 0xc(r4)
    stfs f0, 0xc(r3)
    addi r1, r1, 0x20
    blr
}

asm void MATH_yaw_pitch_roll() {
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
    lfd f3, lbl_80277D68(r2)
    stw r0, 0x10(r1)
    lfs f1, lbl_80277D4C(r2)
    lfd f2, 0x10(r1)
    lfs f0, lbl_80277D50(r2)
    fsubs f2, f2, f3
    fmuls f1, f1, f2
    stfs f1, 0x4(r30)
    lfs f1, 0x8(r31)
    fmuls f1, f1, f1
    fmadds f1, f31, f31, f1
    fcmpo cr0, f1, f0
    ble lbl_800125E8
    frsqrte f2, f1
    lfd f4, lbl_80277D58(r2)
    lfd f3, lbl_80277D60(r2)
    fmul f0, f2, f2
    fmul f2, f4, f2
    fnmsub f0, f1, f0, f3
    fmul f2, f2, f0
    fmul f0, f2, f2
    fmul f2, f4, f2
    fnmsub f0, f1, f0, f3
    fmul f2, f2, f0
    fmul f0, f2, f2
    fmul f2, f4, f2
    fnmsub f0, f1, f0, f3
    fmul f0, f2, f0
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x8(r1)
lbl_800125E8:
    lfs f2, 0x0(r31)
    bl MATH_atan2
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x14(r1)
    lfd f3, lbl_80277D68(r2)
    stw r0, 0x10(r1)
    lfs f1, lbl_80277D4C(r2)
    lfd f2, 0x10(r1)
    lfs f0, lbl_80277D50(r2)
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

asm void MATH_vec_euler_rotation(f32* out, f32* in) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r4
    stw r30, 0x18(r1)
    mr r30, r3
    lfs f1, 0x4(r4)
    lfs f2, 0x0(r4)
    bl MATH_atan2
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x14(r1)
    lfd f3, lbl_80277D68(r2)
    stw r0, 0x10(r1)
    lfs f1, lbl_80277D74(r2)
    lfd f2, 0x10(r1)
    lfs f0, lbl_80277D50(r2)
    fsubs f2, f2, f3
    fmuls f1, f1, f2
    stfs f1, 0x8(r30)
    lfs f2, 0x4(r31)
    lfs f1, 0x0(r31)
    fmuls f2, f2, f2
    fmuls f1, f1, f1
    fadds f2, f2, f1
    fcmpo cr0, f2, f0
    ble lbl_80012704
    frsqrte f1, f2
    lfd f4, lbl_80277D58(r2)
    lfd f3, lbl_80277D60(r2)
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
lbl_80012704:
    lfs f0, 0x8(r31)
    fneg f1, f0
    bl MATH_atan2
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x14(r1)
    lfd f3, lbl_80277D68(r2)
    stw r0, 0x10(r1)
    lfs f0, lbl_80277D74(r2)
    lfd f2, 0x10(r1)
    lfs f1, lbl_80277D78(r2)
    fsubs f2, f2, f3
    fmuls f0, f0, f2
    stfs f0, 0x4(r30)
    lfs f0, 0xc(r31)
    fmuls f0, f1, f0
    stfs f0, 0x0(r30)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void MATH_vec_reflect() {
    nofralloc
    lfs f2, 0x4(r4)
    lfs f0, 0x4(r3)
    lfs f4, 0x0(r4)
    fmuls f0, f2, f0
    lfs f3, 0x0(r3)
    lfs f6, 0x8(r4)
    lfs f5, 0x8(r3)
    fmadds f2, f4, f3, f0
    lfs f0, lbl_80277D50(r2)
    fmadds f5, f6, f5, f2
    fcmpo cr0, f5, f0
    cror eq, gt, eq
    beqlr
    lfs f2, lbl_80277D7C(r2)
    lfs f0, lbl_80277D80(r2)
    fmuls f5, f5, f2
    fsubs f2, f0, f1
    fmadds f0, f4, f5, f3
    stfs f0, 0x0(r3)
    lfs f1, 0x4(r4)
    lfs f0, 0x4(r3)
    fmadds f0, f1, f5, f0
    stfs f0, 0x4(r3)
    lfs f1, 0x8(r4)
    lfs f0, 0x8(r3)
    fmadds f0, f1, f5, f0
    stfs f0, 0x8(r3)
    lfs f0, 0x0(r3)
    fmuls f0, f0, f2
    stfs f0, 0x0(r3)
    lfs f0, 0x4(r3)
    fmuls f0, f0, f2
    stfs f0, 0x4(r3)
    lfs f0, 0x8(r3)
    fmuls f0, f0, f2
    stfs f0, 0x8(r3)
    blr
}

asm void MATH_800127f4_() {
    nofralloc
    addi r4, r4, 0x2
    addi r0, r5, 0x2
    srawi r5, r4, 2
    lwz r7, lbl_8027703C(r13)
    srawi r4, r0, 2
    addi r6, r5, 0x1000
    rlwinm r0, r5, 2, 16, 29
    addi r5, r4, 0x1000
    rlwinm r4, r4, 2, 16, 29
    rlwinm r6, r6, 2, 16, 29
    rlwinm r8, r5, 2, 16, 29
    lfsx f2, r7, r6
    lfsx f0, r7, r8
    fmuls f0, f2, f0
    stfs f0, 0x0(r3)
    lwz r5, lbl_8027703C(r13)
    lfsx f0, r5, r4
    stfs f0, 0x4(r3)
    lwz r4, lbl_8027703C(r13)
    lfsx f2, r4, r0
    lfsx f0, r4, r8
    fmuls f0, f2, f0
    stfs f0, 0x8(r3)
    lfs f0, 0x0(r3)
    fmuls f0, f0, f1
    stfs f0, 0x0(r3)
    lfs f0, 0x4(r3)
    fmuls f0, f0, f1
    stfs f0, 0x4(r3)
    lfs f0, 0x8(r3)
    fmuls f0, f0, f1
    stfs f0, 0x8(r3)
    blr
}

asm void MATH_80012878_() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lfs f0, 0x0(r3)
    lfs f1, 0x8(r3)
    fmuls f2, f0, f0
    lfs f0, lbl_80277D50(r2)
    fmuls f1, f1, f1
    fadds f2, f2, f1
    fcmpo cr0, f2, f0
    ble lbl_800128F0
    frsqrte f1, f2
    lfd f4, lbl_80277D58(r2)
    lfd f3, lbl_80277D60(r2)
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
lbl_800128F0:
    lfs f1, 0x4(r3)
    bl MATH_atan2
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void MATH_vec_zx_atan2() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lfs f1, 0x8(r3)
    lfs f2, 0x0(r3)
    bl MATH_atan2
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm s32 MATH_atan2(f32 y, f32 x) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lfs f0, lbl_80277D50(r2)
    stw r0, 0x14(r1)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_800129E8
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne lbl_800129A0
    fcmpo cr0, f1, f2
    cror eq, gt, eq
    bne lbl_80012984
    fcmpu cr0, f0, f1
    bne lbl_80012974
    li r3, 0x0
    b lbl_80012A5C
lbl_80012974:
    fdivs f1, f2, f1
    bl MATH_atan
    subfic r3, r3, 0x4000
    b lbl_80012A5C
lbl_80012984:
    fcmpu cr0, f0, f2
    bne lbl_80012994
    li r3, 0x4000
    b lbl_80012A5C
lbl_80012994:
    fdivs f1, f1, f2
    bl MATH_atan
    b lbl_80012A5C
lbl_800129A0:
    fneg f2, f2
    fcmpo cr0, f1, f2
    cror eq, gt, eq
    bne lbl_800129D0
    fcmpu cr0, f0, f1
    bne lbl_800129C0
    li r3, 0x0
    b lbl_80012A5C
lbl_800129C0:
    fdivs f1, f2, f1
    bl MATH_atan
    addi r3, r3, 0x4000
    b lbl_80012A5C
lbl_800129D0:
    fdivs f1, f1, f2
    bl MATH_atan
    lis r4, 0x1
    addi r0, r4, -0x8000
    subf r3, r3, r0
    b lbl_80012A5C
lbl_800129E8:
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne lbl_80012A34
    fcmpu cr0, f0, f2
    bne lbl_80012A04
    li r3, -0x4000
    b lbl_80012A5C
lbl_80012A04:
    fneg f0, f1
    fcmpo cr0, f0, f2
    cror eq, gt, eq
    bne lbl_80012A24
    fdivs f1, f2, f0
    bl MATH_atan
    subi r3, r3, 0x4000
    b lbl_80012A5C
lbl_80012A24:
    fdivs f1, f0, f2
    bl MATH_atan
    neg r3, r3
    b lbl_80012A5C
lbl_80012A34:
    fcmpo cr0, f1, f2
    cror eq, lt, eq
    bne lbl_80012A50
    fdivs f1, f2, f1
    bl MATH_atan
    subfic r3, r3, -0x4000
    b lbl_80012A5C
lbl_80012A50:
    fdivs f1, f1, f2
    bl MATH_atan
    addi r3, r3, -0x8000
lbl_80012A5C:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm s32 MATH_atan(f32 t) {
    nofralloc
    lfs f2, lbl_80277D88(r2)
    lfs f0, lbl_80277D50(r2)
    fmuls f1, f2, f1
    stwu r1, -0x20(r1)
    fcmpo cr0, f1, f0
    ble lbl_80012A9C
    lfs f0, lbl_80277D84(r2)
    fadds f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    b lbl_80012AB0
lbl_80012A9C:
    lfs f0, lbl_80277D84(r2)
    fsubs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r0, 0x14(r1)
lbl_80012AB0:
    lwz r3, lbl_80277038(r13)
    slwi r0, r0, 1
    lhzx r3, r3, r0
    addi r1, r1, 0x20
    blr
}

asm void MATH_Init(void) {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    stfd f31, 0x60(r1)
    psq_st f31, 0x68(r1), 0, 0
    stfd f30, 0x50(r1)
    psq_st f30, 0x58(r1), 0, 0
    stfd f29, 0x40(r1)
    psq_st f29, 0x48(r1), 0, 0
    stfd f28, 0x30(r1)
    psq_st f28, 0x38(r1), 0, 0
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    stw r29, 0x24(r1)
    lis r3, lbl_80222BA8@ha
    lis r4, 0x1
    addi r3, r3, lbl_80222BA8@l
    bl F_LoadMalloc
    lis r4, lbl_80222BA8@ha
    stw r3, lbl_8027703C(r13)
    addi r3, r4, lbl_80222BA8@l
    li r4, 0x1002
    bl F_LoadMalloc
    stw r3, lbl_80277038(r13)
    li r29, 0x0
    lfs f28, lbl_80277D78(r2)
    li r30, 0x0
    lfs f31, lbl_80277D8C(r2)
    lis r31, 0x4330
    lfd f30, lbl_80277D68(r2)
    lfs f29, lbl_80277D90(r2)
lbl_80012B40:
    xoris r0, r29, 0x8000
    stw r31, 0x8(r1)
    stw r0, 0xc(r1)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f30
    fmuls f0, f31, f0
    fdivs f0, f0, f29
    fmuls f1, f28, f0
    bl sin
    frsp f0, f1
    lwz r3, lbl_8027703C(r13)
    addi r29, r29, 0x1
    cmpwi r29, 0x4000
    stfsx f0, r3, r30
    addi r30, r30, 0x4
    blt lbl_80012B40
    li r29, 0x0
    lfd f29, lbl_80277D68(r2)
    lfs f30, lbl_80277D88(r2)
    mr r30, r29
    lfs f31, lbl_80277D70(r2)
    lis r31, 0x4330
lbl_80012B98:
    xoris r0, r29, 0x8000
    stw r31, 0x8(r1)
    stw r0, 0xc(r1)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f29
    fdivs f1, f0, f30
    bl atan
    frsp f0, f1
    addi r29, r29, 0x1
    lwz r3, lbl_80277038(r13)
    cmpwi r29, 0x800
    fmuls f0, f31, f0
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r0, 0x14(r1)
    sthx r0, r3, r30
    addi r30, r30, 0x2
    blt lbl_80012B98
    lwz r3, lbl_80277038(r13)
    li r0, 0x2000
    sth r0, 0x1000(r3)
    psq_l f31, 0x68(r1), 0, 0
    lfd f31, 0x60(r1)
    psq_l f30, 0x58(r1), 0, 0
    lfd f30, 0x50(r1)
    psq_l f29, 0x48(r1), 0, 0
    lfd f29, 0x40(r1)
    psq_l f28, 0x38(r1), 0, 0
    lfd f28, 0x30(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r0, 0x74(r1)
    lwz r29, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}

#else
#include <math.h>
#include "guest/ppcfp.h"
/* RKO (22/10/26 11:12) — T5.73: la libm de MSL (port/src/os/msl_math.c), no la del host */
f64 msl_sin(f64 x);
f64 msl_atan(f64 x);
extern const gf32 lbl_80277D48;  /* 65536/360 */
extern const gf32 lbl_80277D50;  /* 0.0f */
extern const gf64 lbl_80277D58;  /* 0.5 */
extern const gf64 lbl_80277D60;  /* 3.0 */
extern const gf32 lbl_80277D70;  /* 32768/π (radianes → ángulo de 16 bits) */
extern const gf32 lbl_80277D74;  /* 2π/65536 (ángulo de 16 bits → radianes) */
extern const gf32 lbl_80277D78;  /* π/180 */
extern const gf32 lbl_80277D84;  /* 0.5f */
extern const gf32 lbl_80277D88;  /* 2048.0f */
extern const gf32 lbl_80277D8C;  /* 360.0f */
extern const gf32 lbl_80277D90;  /* 16384.0f */
extern GPTR(f32) lbl_8027703C;    /* seno: 0x4000 entradas por vuelta */
extern GPTR(s16) lbl_80277038;    /* arcotangente: 0x801 entradas (t = i / 2048) */
#define SIN16(i) (((gf32*)GVP(f32, lbl_8027703C))[(i) & 0x3FFF].v)

void MATH_sph2cart(f32* out, f32* in) {
    gf32* o = (gf32*)out;
    gf32* v = (gf32*)in;
    s32 a = ((s32)(lbl_80277D48.v * v[0].v) + 2) >> 2;
    s32 b = ((s32)(lbl_80277D48.v * v[1].v) + 2) >> 2;
    f32 sa = SIN16(a);

    o[0].v = SIN16(a + 0x1000);
    o[1].v = sa * SIN16(b + 0x1000);
    o[2].v = sa * SIN16(b);
    o[3].v = v[3].v;
}

/* eje (x, y, z) + giro en grados → ángulos (radianes): z = acimut, y = elevación, x = giro */
void MATH_vec_euler_rotation(f32* out, f32* in) {
    gf32* o = (gf32*)out;
    gf32* v = (gf32*)in;
    f32 r;

    o[2].v = lbl_80277D74.v * (f32)MATH_atan2(v[1].v, v[0].v);
    r = v[1].v * v[1].v + v[0].v * v[0].v;
    if (r > lbl_80277D50.v) {
        f64 e = PPC_FRSQRTE(r);

        e = lbl_80277D58.v * e * -((f64)r * (e * e) - lbl_80277D60.v);
        e = lbl_80277D58.v * e * -((f64)r * (e * e) - lbl_80277D60.v);
        e = lbl_80277D58.v * e * -((f64)r * (e * e) - lbl_80277D60.v);
        r = (f32)((f64)r * e);
    }
    o[1].v = lbl_80277D74.v * (f32)MATH_atan2(-v[2].v, r);
    o[0].v = lbl_80277D78.v * v[3].v;
}

s32 MATH_atan(f32 t) {
    f32 x = lbl_80277D88.v * t;
    s32 i = x > lbl_80277D50.v ? PPC_FCTIWZ(lbl_80277D84.v + x) : PPC_FCTIWZ(x - lbl_80277D84.v);

    /* RKO (03/10/26 17:22) — T5.51: lhzx (sin signo), no lha: con gs16 el C extendía el signo y MATH_atan2 daba 0xBF45
     * donde el asm 0xFFFFBF45.
     * RKO (08/10/26 15:48) — T5.54: fctiwz satura como Gekko (NaN → 0x80000000) y slwi + lhzx van en 32 bits sobre la dirección de
     * consola: con NaN el asm lee table[0]; el C de antes indexaba con 64 bits y leía 4 GB por debajo (SIGSEGV del host) */
    return ((const gu16*)DP(u8, lbl_80277038.v + ((u32)i << 1)))->v;
}

/* ángulo de 16 bits de (x, y) por octantes con la tabla de arcotangentes */
s32 MATH_atan2(f32 y, f32 x) {
    f32 z = lbl_80277D50.v;

    if (y >= z) {
        if (x >= z) {
            if (y >= x) {
                return z == y ? 0 : 0x4000 - MATH_atan(x / y);
            }
            return z == x ? 0x4000 : MATH_atan(y / x);
        } else {
            f32 nx = -x;

            if (y >= nx) {
                return z == y ? 0 : MATH_atan(nx / y) + 0x4000;
            }
            return 0x8000 - MATH_atan(y / nx);
        }
    }
    if (x >= z) {
        f32 ny;

        if (z == x) {
            return -0x4000;
        }
        ny = -y;
        if (ny >= x) {
            return MATH_atan(x / ny) - 0x4000;
        }
        return -MATH_atan(ny / x);
    }
    if (y <= x) {
        return -0x4000 - MATH_atan(x / y);
    }
    return MATH_atan(y / x) - 0x8000;
}

/* RKO (09/10/26 19:34) — T5.56: ángulo de 16 bits del vector v en el plano ZX (MATH_atan2(v.z, v.x)); lo usa fn_80060DB0 para
 * elegir la pieza del escenario por el eje (en stub daba 0 y la pieza salía siempre la misma) */
s32 MATH_vec_zx_atan2(void* v) {
    return MATH_atan2(((gf32*)v)[2].v, ((gf32*)v)[0].v);
}

void MATH_Init(void) {
    gf32* s;
    gs16* t;
    s32 i;

    DP_SET(GV(lbl_8027703C), (f32*)F_LoadMalloc(lbl_80222BA8, 0x10000));
    DP_SET(GV(lbl_80277038), (s16*)F_LoadMalloc(lbl_80222BA8, 0x1002));
    s = (gf32*)GVP(f32, lbl_8027703C);
    for (i = 0; i < 0x4000; i++) {
        s[i].v = (f32)msl_sin(lbl_80277D78.v * ((lbl_80277D8C.v * (f32)i) / lbl_80277D90.v));
    }
    t = (gs16*)GVP(s16, lbl_80277038);
    for (i = 0; i < 0x800; i++) {
        t[i].v = (s16)(lbl_80277D70.v * (f32)msl_atan((f32)i / lbl_80277D88.v));
    }
    t[0x800].v = 0x2000;
}

/* RKO (10/10/26 17:15) — T5.60 (eftcmd; bloque para math.c, a empalmar antes del #endif final). Las llaman EFT_CmdV
 * 0x13 y 0x0F (eft_scmd.c). */
extern const gf32 lbl_80277D4C;  /* 360/65536 (ángulo de 16 bits → grados) */
extern const gf32 lbl_80277D7C;  /* -2.0f */
extern const gf32 lbl_80277D80;  /* 1.0f */

/* sqrtf en línea de MSL: frsqrte y 3 pasos de Newton en doble (fnmsub: el NaN no cambia de signo); x ≤ 0 o NaN se
 * devuelve tal cual (ble) */
static f32 ypr_sqrtf(f32 x) {
    if (x > lbl_80277D50.v) {
        f64 r = PPC_FRSQRTE(x), t;
        int k;

        for (k = 0; k < 3; k++) {
            t = r * r;
            r = lbl_80277D58.v * r;
            t = PPC_FMSUB(x, t, lbl_80277D60.v);
            t = isnan(t) ? t : -t;
            r = r * t;
        }
        return PPC_FRSP((f64)x * r);
    }
    return x;
}

/* vector (x, y, z, w) → ángulos en grados: out[1] = atan2(z, y), out[0] = atan2(|yz|, x), out[2] = 0, out[3] = w */
void MATH_yaw_pitch_roll(f32* out, f32* in) {
    gf32* o = (gf32*)out;
    gf32* v = (gf32*)in;
    f32 y = v[1].v;
    f32 r;

    o[1].v = PPC_FMULS(lbl_80277D4C.v, PPC_FRSP((f64)MATH_atan2(v[2].v, y)));
    r = PPC_FMADDS(y, y, PPC_FMULS(v[2].v, v[2].v));
    r = ypr_sqrtf(r);
    o[0].v = PPC_FMULS(lbl_80277D4C.v, PPC_FRSP((f64)MATH_atan2(r, v[0].v)));
    o[2].v = lbl_80277D50.v;
    o[3].v = v[3].v;
}

/* reflejo de v contra la normal n, v = (v - 2(v·n)·n)·(1 - k), salvo si v·n ≥ 0 (fcmpo + cror eq,gt,eq + beqlr: con
 * un v·n NaN también refleja) */
void MATH_vec_reflect(f32* v, f32* n, f32 k) {
    gf32* a = (gf32*)v;
    gf32* b = (gf32*)n;
    f32 n0 = b[0].v, v0 = a[0].v;
    f32 d, s, f;

    d = PPC_FMADDS(n0, v0, PPC_FMULS(b[1].v, a[1].v));
    d = PPC_FMADDS(b[2].v, a[2].v, d);
    if (d >= lbl_80277D50.v) return;
    s = PPC_FMULS(d, lbl_80277D7C.v);
    f = lbl_80277D80.v - k;   /* fsubs con frA = 1.0: solo k puede ser NaN */
    a[0].v = PPC_FMADDS(n0, s, v0);
    a[1].v = PPC_FMADDS(b[1].v, s, a[1].v);
    a[2].v = PPC_FMADDS(b[2].v, s, a[2].v);
    a[0].v = PPC_FMULS(a[0].v, f);
    a[1].v = PPC_FMULS(a[1].v, f);
    a[2].v = PPC_FMULS(a[2].v, f);
}
/* RKO (12/10/26 22:07) — T5.63 (cam; bloque para src/game/math.c, a empalmar antes del #endif final): MATH_800127f4_,
 * punto de la esfera de radio r con los ángulos de 16 bits a (acimut) y b (elevación): v = (cos a·cos b, sin b,
 * sin a·cos b)·r, con la tabla de senos (índice ((ángulo + 2) >> 2) & 0x3FFF; el coseno, +0x1000). La usan la cámara
 * (los submodos del modo 2 de camera.c) y el grupo 0x22 de la VM (seq12.c). El asm relee el puntero de la tabla tras
 * cada escritura en v; los productos son fmuls (v·r con frA = v). */
void MATH_800127f4_(void* v, s32 a, s32 b, f32 r);

void MATH_800127f4_(void* v, s32 a, s32 b, f32 r) {
    gf32* o = (gf32*)v;
    u32 ia = ((u32)a + 2) >> 2;
    u32 ib = ((u32)b + 2) >> 2;

    o[0].v = PPC_FMULS(SIN16(ia + 0x1000), SIN16(ib + 0x1000));
    o[1].v = SIN16(ib);
    o[2].v = PPC_FMULS(SIN16(ia), SIN16(ib + 0x1000));
    o[0].v = PPC_FMULS(o[0].v, r);
    o[1].v = PPC_FMULS(o[1].v, r);
    o[2].v = PPC_FMULS(o[2].v, r);
}

/* RKO (30/10/26 08:21) — T5.79 (P4): MATH_80012878_, elevación de 16 bits del vector v: MATH_atan2(v.y, |v.xz|), con |v.xz| la sqrtf en
 * línea de MSL sobre x·x + z·z (fmuls, fmuls, fadds: frA = x·x; si la suma no es > 0 o es NaN, va tal cual). Desde el asm; la
 * usa fn_80024530 (camera.c). */
s32 MATH_80012878_(void* v);

s32 MATH_80012878_(void* v) {
    gf32* a = (gf32*)v;
    f32 d = PPC_FADDS(PPC_FMULS(a[0].v, a[0].v), PPC_FMULS(a[2].v, a[2].v));

    d = ypr_sqrtf(d);
    return MATH_atan2(a[1].v, d);
}
#endif
