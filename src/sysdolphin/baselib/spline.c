/* RKO (30/09/26 22:36) — T5.45: sysdolphin/baselib/spline.c (0x801C4F18-0x801C5958, G4NJDA; decomp propio desde el asm de GNT4 — KAR no se copia): splines de HSD (Hermite, punto de la curva, longitud de arco y parámetro/punto por longitud de arco). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
extern const gf32 lbl_8027C118;
extern const gf32 lbl_8027C11C;
extern const gf32 lbl_8027C120;
extern const gf32 lbl_8027C124;
extern const gf32 lbl_8027C128;
extern const gf32 lbl_8027C12C;
extern const gf32 lbl_8027C130;
extern const gf64 lbl_8027C138;
extern const gf32 lbl_8027C140;
extern const gf64 lbl_8027C148;
extern const gf64 lbl_8027C150;
extern const gf32 lbl_8027C158;
extern const gf32 lbl_8027C15C;
extern const gf64 lbl_8027C160;
void splGetHelmite();
void splGetSplinePoint();
void splArcLength();
void splArcLengthGetParameter();
void splArcLengthPoint();

asm void splGetHelmite() {
    nofralloc
    fmuls f11, f2, f2
    lfs f0, lbl_8027C11C(r2)
    fmuls f10, f1, f1
    lfs f8, lbl_8027C118(r2)
    lfs f7, lbl_8027C120(r2)
    fmuls f9, f11, f2
    fmuls f0, f0, f11
    fmuls f11, f11, f1
    fmuls f9, f10, f9
    fmuls f10, f0, f10
    fmuls f0, f8, f9
    fsubs f9, f9, f11
    fmuls f1, f0, f1
    fsubs f8, f9, f11
    fneg f0, f1
    fsubs f1, f1, f10
    fadds f2, f2, f8
    fadds f0, f0, f10
    fadds f1, f7, f1
    fmuls f0, f4, f0
    fmadds f0, f3, f1, f0
    fmadds f0, f5, f2, f0
    fmadds f1, f6, f9, f0
    blr
}

asm void splGetSplinePoint() {
    nofralloc
    stwu r1, -0x30(r1)
    stfd f31, 0x20(r1)
    psq_st f31, 0x28(r1), 0, 0
    lfs f7, lbl_8027C130(r2)
    fcmpo cr0, f1, f7
    blt lbl_801C53F8
    lfs f0, lbl_8027C120(r2)
    fcmpo cr0, f1, f0
    ble lbl_801C4FA0
    b lbl_801C53F8
lbl_801C4FA0:
    bge lbl_801C52AC
    lha r6, 0x2(r4)
    lis r5, 0x4330
    lbz r0, 0x0(r4)
    subi r6, r6, 0x1
    stw r5, 0x8(r1)
    xoris r6, r6, 0x8000
    lfd f3, lbl_8027C138(r2)
    stw r6, 0xc(r1)
    cmpwi r0, 0x2
    lfd f2, 0x8(r1)
    stw r5, 0x18(r1)
    fsubs f2, f2, f3
    fmuls f2, f1, f2
    fctiwz f1, f2
    stfd f1, 0x10(r1)
    lwz r5, 0x14(r1)
    extsh r6, r5
    xoris r5, r6, 0x8000
    stw r5, 0x1c(r1)
    lfd f1, 0x18(r1)
    fsubs f1, f1, f3
    fsubs f2, f2, f1
    beq lbl_801C5110
    bge lbl_801C5014
    cmpwi r0, 0x0
    beq lbl_801C5020
    bge lbl_801C506C
    b lbl_801C53F8
lbl_801C5014:
    cmpwi r0, 0x4
    bge lbl_801C53F8
    b lbl_801C51DC
lbl_801C5020:
    mulli r0, r6, 0xc
    lwz r4, 0x8(r4)
    add r4, r4, r0
    lfs f1, 0x0(r4)
    lfs f0, 0xc(r4)
    fsubs f0, f0, f1
    fmadds f0, f2, f0, f1
    stfs f0, 0x0(r3)
    lfs f1, 0x4(r4)
    lfs f0, 0x10(r4)
    fsubs f0, f0, f1
    fmadds f0, f2, f0, f1
    stfs f0, 0x4(r3)
    lfs f1, 0x8(r4)
    lfs f0, 0x14(r4)
    fsubs f0, f0, f1
    fmadds f0, f2, f0, f1
    stfs f0, 0x8(r3)
    b lbl_801C53F8
lbl_801C506C:
    fsubs f8, f0, f2
    lfs f0, lbl_8027C11C(r2)
    fmuls f5, f2, f2
    mulli r0, r6, 0x24
    lwz r4, 0x8(r4)
    fmuls f3, f0, f2
    fmuls f7, f8, f8
    add r4, r4, r0
    fmuls f4, f0, f5
    lfs f0, 0xc(r4)
    lfs f1, 0x0(r4)
    fmuls f5, f5, f2
    fmuls f6, f3, f7
    lfs f2, 0x18(r4)
    fmuls f7, f7, f8
    lfs f3, 0x24(r4)
    fmuls f4, f4, f8
    fmuls f0, f0, f6
    fmadds f0, f1, f7, f0
    fmadds f0, f2, f4, f0
    fmadds f0, f3, f5, f0
    stfs f0, 0x0(r3)
    lfs f0, 0x10(r4)
    lfs f1, 0x4(r4)
    fmuls f0, f0, f6
    lfs f2, 0x1c(r4)
    lfs f3, 0x28(r4)
    fmadds f0, f1, f7, f0
    fmadds f0, f2, f4, f0
    fmadds f0, f3, f5, f0
    stfs f0, 0x4(r3)
    lfs f0, 0x14(r4)
    lfs f1, 0x8(r4)
    fmuls f0, f0, f6
    lfs f2, 0x20(r4)
    lfs f3, 0x2c(r4)
    fmadds f0, f1, f7, f0
    fmadds f0, f2, f4, f0
    fmadds f0, f3, f5, f0
    stfs f0, 0x8(r3)
    b lbl_801C53F8
lbl_801C5110:
    fmuls f31, f2, f2
    lfs f1, lbl_8027C12C(r2)
    lfs f9, lbl_8027C11C(r2)
    fsubs f12, f0, f2
    lfs f11, lbl_8027C124(r2)
    mulli r0, r6, 0xc
    fmuls f13, f31, f2
    lwz r4, 0x8(r4)
    fmuls f1, f1, f31
    lfs f7, lbl_8027C128(r2)
    add r4, r4, r0
    fmuls f5, f11, f12
    fmsubs f6, f9, f13, f1
    lfs f3, 0xc(r4)
    fneg f1, f13
    lfs f4, 0x0(r4)
    fmuls f10, f12, f5
    lfs f5, 0x18(r4)
    fadds f8, f7, f6
    lfs f6, 0x24(r4)
    fadds f7, f1, f31
    fmuls f1, f12, f10
    fmuls f10, f11, f8
    fadds f7, f2, f7
    fmuls f8, f11, f13
    fmuls f2, f3, f10
    fmadds f3, f9, f7, f0
    fmadds f0, f4, f1, f2
    fmuls f7, f11, f3
    fmadds f0, f5, f7, f0
    fmadds f0, f6, f8, f0
    stfs f0, 0x0(r3)
    lfs f0, 0x10(r4)
    lfs f2, 0x4(r4)
    fmuls f0, f0, f10
    lfs f3, 0x1c(r4)
    lfs f4, 0x28(r4)
    fmadds f0, f2, f1, f0
    fmadds f0, f3, f7, f0
    fmadds f0, f4, f8, f0
    stfs f0, 0x4(r3)
    lfs f0, 0x14(r4)
    lfs f2, 0x8(r4)
    fmuls f0, f0, f10
    lfs f3, 0x20(r4)
    lfs f4, 0x2c(r4)
    fmadds f0, f2, f1, f0
    fmadds f0, f3, f7, f0
    fmadds f0, f4, f8, f0
    stfs f0, 0x8(r3)
    b lbl_801C53F8
lbl_801C51DC:
    fmuls f12, f2, f2
    lfs f13, 0x4(r4)
    lfs f3, lbl_8027C11C(r2)
    mulli r0, r6, 0xc
    lfs f10, lbl_8027C118(r2)
    fmuls f11, f12, f2
    fsubs f1, f13, f3
    lwz r4, 0x8(r4)
    fnmsubs f7, f10, f13, f3
    fneg f3, f11
    add r4, r4, r0
    fsubs f5, f10, f13
    fmuls f4, f1, f12
    lfs f1, 0xc(r4)
    fmadds f8, f10, f12, f3
    fsubs f6, f11, f12
    lfs f3, 0x0(r4)
    fmadds f5, f5, f11, f4
    fsubs f9, f8, f2
    lfs f4, 0x18(r4)
    fsubs f8, f13, f10
    fadds f10, f0, f5
    lfs f5, 0x24(r4)
    fmuls f7, f7, f12
    fmuls f9, f13, f9
    fmuls f0, f1, f10
    fmadds f1, f8, f11, f7
    fmuls f6, f13, f6
    fmadds f0, f3, f9, f0
    fmadds f7, f13, f2, f1
    fmadds f0, f4, f7, f0
    fmadds f0, f5, f6, f0
    stfs f0, 0x0(r3)
    lfs f0, 0x10(r4)
    lfs f1, 0x4(r4)
    fmuls f0, f0, f10
    lfs f2, 0x1c(r4)
    lfs f3, 0x28(r4)
    fmadds f0, f1, f9, f0
    fmadds f0, f2, f7, f0
    fmadds f0, f3, f6, f0
    stfs f0, 0x4(r3)
    lfs f0, 0x14(r4)
    lfs f1, 0x8(r4)
    fmuls f0, f0, f10
    lfs f2, 0x20(r4)
    lfs f3, 0x2c(r4)
    fmadds f0, f1, f9, f0
    fmadds f0, f2, f7, f0
    fmadds f0, f3, f6, f0
    stfs f0, 0x8(r3)
    b lbl_801C53F8
lbl_801C52AC:
    lbz r0, 0x0(r4)
    lha r5, 0x2(r4)
    cmpwi r0, 0x2
    subi r5, r5, 0x1
    extsh r5, r5
    beq lbl_801C5334
    bge lbl_801C52D8
    cmpwi r0, 0x0
    beq lbl_801C52E4
    bge lbl_801C530C
    b lbl_801C53F8
lbl_801C52D8:
    cmpwi r0, 0x4
    bge lbl_801C53F8
    b lbl_801C53D0
lbl_801C52E4:
    mulli r0, r5, 0xc
    lwz r4, 0x8(r4)
    add r5, r4, r0
    lwz r4, 0x0(r5)
    lwz r0, 0x4(r5)
    stw r4, 0x0(r3)
    stw r0, 0x4(r3)
    lwz r0, 0x8(r5)
    stw r0, 0x8(r3)
    b lbl_801C53F8
lbl_801C530C:
    mulli r0, r5, 0x24
    lwz r4, 0x8(r4)
    add r5, r4, r0
    lwz r4, 0x0(r5)
    lwz r0, 0x4(r5)
    stw r4, 0x0(r3)
    stw r0, 0x4(r3)
    lwz r0, 0x8(r5)
    stw r0, 0x8(r3)
    b lbl_801C53F8
lbl_801C5334:
    fneg f1, f0
    mulli r5, r5, 0xc
    lwz r0, 0x8(r4)
    lfs f6, lbl_8027C124(r2)
    fadds f2, f1, f0
    subi r4, r5, 0xc
    add r4, r0, r4
    lfs f5, lbl_8027C11C(r2)
    lfs f1, 0xc(r4)
    fadds f4, f0, f2
    fmuls f1, f1, f6
    lfs f2, 0x0(r4)
    lfs f3, 0x18(r4)
    fmadds f5, f5, f4, f0
    lfs f4, 0x24(r4)
    fmadds f0, f2, f7, f1
    fmuls f5, f6, f5
    fmadds f0, f3, f5, f0
    fmadds f0, f4, f6, f0
    stfs f0, 0x0(r3)
    lfs f0, 0x10(r4)
    lfs f1, 0x4(r4)
    fmuls f0, f0, f6
    lfs f2, 0x1c(r4)
    lfs f3, 0x28(r4)
    fmadds f0, f1, f7, f0
    fmadds f0, f2, f5, f0
    fmadds f0, f3, f6, f0
    stfs f0, 0x4(r3)
    lfs f0, 0x14(r4)
    lfs f1, 0x8(r4)
    fmuls f0, f0, f6
    lfs f2, 0x20(r4)
    lfs f3, 0x2c(r4)
    fmadds f0, f1, f7, f0
    fmadds f0, f2, f5, f0
    fmadds f0, f3, f6, f0
    stfs f0, 0x8(r3)
    b lbl_801C53F8
lbl_801C53D0:
    mulli r5, r5, 0xc
    lwz r4, 0x8(r4)
    addi r0, r5, 0xc
    add r5, r4, r0
    lwz r4, 0x0(r5)
    lwz r0, 0x4(r5)
    stw r4, 0x0(r3)
    stw r0, 0x4(r3)
    lwz r0, 0x8(r5)
    stw r0, 0x8(r3)
lbl_801C53F8:
    psq_l f31, 0x28(r1), 0, 0
    lfd f31, 0x20(r1)
    addi r1, r1, 0x30
    blr
}

asm void splArcLength() {
    nofralloc
    fsubs f3, f2, f1
    lfs f0, lbl_8027C158(r2)
    li r0, 0x7
    stwu r1, -0x20(r1)
    lfs f4, lbl_8027C130(r2)
    li r4, 0x2
    fmuls f3, f3, f0
    fadds f0, f1, f3
    mtctr r0
lbl_801C542C:
    clrlwi. r0, r4, 31
    bne lbl_801C54E8
    fmuls f13, f0, f0
    lfs f5, 0x4(r3)
    lfs f8, 0x0(r3)
    lfs f9, 0x8(r3)
    fmuls f12, f13, f0
    lfs f10, 0xc(r3)
    lfs f11, 0x10(r3)
    lfs f6, lbl_8027C130(r2)
    fmuls f7, f12, f0
    fmuls f5, f5, f12
    fmadds f5, f8, f7, f5
    fmadds f5, f9, f13, f5
    fmadds f5, f10, f0, f5
    fadds f9, f11, f5
    fcmpo cr0, f9, f6
    bge lbl_801C5484
    lfs f5, lbl_8027C140(r2)
    fcmpo cr0, f9, f5
    ble lbl_801C5484
    fmr f9, f6
lbl_801C5484:
    lfs f5, lbl_8027C130(r2)
    fcmpo cr0, f9, f5
    ble lbl_801C54DC
    frsqrte f6, f9
    lfd f8, lbl_8027C148(r2)
    lfd f7, lbl_8027C150(r2)
    fmul f5, f6, f6
    fmul f6, f8, f6
    fnmsub f5, f9, f5, f7
    fmul f6, f6, f5
    fmul f5, f6, f6
    fmul f6, f8, f6
    fnmsub f5, f9, f5, f7
    fmul f6, f6, f5
    fmul f5, f6, f6
    fmul f6, f8, f6
    fnmsub f5, f9, f5, f7
    fmul f5, f6, f5
    fmul f5, f9, f5
    frsp f5, f5
    stfs f5, 0x14(r1)
    lfs f9, 0x14(r1)
lbl_801C54DC:
    lfs f5, lbl_8027C128(r2)
    fmadds f4, f5, f9, f4
    b lbl_801C5598
lbl_801C54E8:
    fmuls f13, f0, f0
    lfs f5, 0x4(r3)
    lfs f8, 0x0(r3)
    lfs f9, 0x8(r3)
    fmuls f12, f13, f0
    lfs f10, 0xc(r3)
    lfs f11, 0x10(r3)
    lfs f6, lbl_8027C130(r2)
    fmuls f7, f12, f0
    fmuls f5, f5, f12
    fmadds f5, f8, f7, f5
    fmadds f5, f9, f13, f5
    fmadds f5, f10, f0, f5
    fadds f9, f11, f5
    fcmpo cr0, f9, f6
    bge lbl_801C5538
    lfs f5, lbl_8027C140(r2)
    fcmpo cr0, f9, f5
    ble lbl_801C5538
    fmr f9, f6
lbl_801C5538:
    lfs f5, lbl_8027C130(r2)
    fcmpo cr0, f9, f5
    ble lbl_801C5590
    frsqrte f6, f9
    lfd f8, lbl_8027C148(r2)
    lfd f7, lbl_8027C150(r2)
    fmul f5, f6, f6
    fmul f6, f8, f6
    fnmsub f5, f9, f5, f7
    fmul f6, f6, f5
    fmul f5, f6, f6
    fmul f6, f8, f6
    fnmsub f5, f9, f5, f7
    fmul f6, f6, f5
    fmul f5, f6, f6
    fmul f6, f8, f6
    fnmsub f5, f9, f5, f7
    fmul f5, f6, f5
    fmul f5, f9, f5
    frsp f5, f5
    stfs f5, 0x10(r1)
    lfs f9, 0x10(r1)
lbl_801C5590:
    lfs f5, lbl_8027C118(r2)
    fmadds f4, f5, f9, f4
lbl_801C5598:
    fadds f0, f0, f3
    addi r4, r4, 0x1
    bdnz lbl_801C542C
    fmuls f12, f1, f1
    lfs f0, 0x4(r3)
    lfs f7, 0x0(r3)
    lfs f8, 0x8(r3)
    fmuls f11, f12, f1
    lfs f9, 0xc(r3)
    lfs f10, 0x10(r3)
    lfs f5, lbl_8027C130(r2)
    fmuls f6, f11, f1
    fmuls f0, f0, f11
    fmadds f0, f7, f6, f0
    fmadds f0, f8, f12, f0
    fmadds f0, f9, f1, f0
    fadds f0, f10, f0
    fcmpo cr0, f0, f5
    bge lbl_801C55F4
    lfs f1, lbl_8027C140(r2)
    fcmpo cr0, f0, f1
    ble lbl_801C55F4
    fmr f0, f5
lbl_801C55F4:
    lfs f1, lbl_8027C130(r2)
    fcmpo cr0, f0, f1
    ble lbl_801C564C
    frsqrte f5, f0
    lfd f7, lbl_8027C148(r2)
    lfd f6, lbl_8027C150(r2)
    fmul f1, f5, f5
    fmul f5, f7, f5
    fnmsub f1, f0, f1, f6
    fmul f5, f5, f1
    fmul f1, f5, f5
    fmul f5, f7, f5
    fnmsub f1, f0, f1, f6
    fmul f5, f5, f1
    fmul f1, f5, f5
    fmul f5, f7, f5
    fnmsub f1, f0, f1, f6
    fmul f1, f5, f1
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0xc(r1)
    lfs f0, 0xc(r1)
lbl_801C564C:
    fmuls f12, f2, f2
    lfs f1, 0x4(r3)
    lfs f7, 0x0(r3)
    lfs f8, 0x8(r3)
    fmuls f11, f12, f2
    lfs f9, 0xc(r3)
    lfs f10, 0x10(r3)
    lfs f5, lbl_8027C130(r2)
    fmuls f6, f11, f2
    fmuls f1, f1, f11
    fmadds f1, f7, f6, f1
    fmadds f1, f8, f12, f1
    fmadds f1, f9, f2, f1
    fadds f7, f10, f1
    fcmpo cr0, f7, f5
    bge lbl_801C569C
    lfs f1, lbl_8027C140(r2)
    fcmpo cr0, f7, f1
    ble lbl_801C569C
    fmr f7, f5
lbl_801C569C:
    lfs f1, lbl_8027C130(r2)
    fcmpo cr0, f7, f1
    ble lbl_801C56F4
    frsqrte f2, f7
    lfd f6, lbl_8027C148(r2)
    lfd f5, lbl_8027C150(r2)
    fmul f1, f2, f2
    fmul f2, f6, f2
    fnmsub f1, f7, f1, f5
    fmul f2, f2, f1
    fmul f1, f2, f2
    fmul f2, f6, f2
    fnmsub f1, f7, f1, f5
    fmul f2, f2, f1
    fmul f1, f2, f2
    fmul f2, f6, f2
    fnmsub f1, f7, f1, f5
    fmul f1, f2, f1
    fmul f1, f7, f1
    frsp f1, f1
    stfs f1, 0x8(r1)
    lfs f7, 0x8(r1)
lbl_801C56F4:
    fadds f1, f4, f0
    lfs f0, lbl_8027C11C(r2)
    fadds f1, f1, f7
    fmuls f1, f3, f1
    fdivs f1, f1, f0
    addi r1, r1, 0x20
    blr
}

asm void splArcLengthGetParameter() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stfd f31, 0x90(r1)
    psq_st f31, 0x98(r1), 0, 0
    stfd f30, 0x80(r1)
    psq_st f30, 0x88(r1), 0, 0
    stfd f29, 0x70(r1)
    psq_st f29, 0x78(r1), 0, 0
    stfd f28, 0x60(r1)
    psq_st f28, 0x68(r1), 0, 0
    stfd f27, 0x50(r1)
    psq_st f27, 0x58(r1), 0, 0
    stfd f26, 0x40(r1)
    psq_st f26, 0x48(r1), 0, 0
    stfd f25, 0x30(r1)
    psq_st f25, 0x38(r1), 0, 0
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    stw r29, 0x24(r1)
    lfs f28, lbl_8027C130(r2)
    mr r29, r3
    lfs f27, lbl_8027C120(r2)
    li r30, 0x0
    fcmpo cr0, f1, f28
    cror eq, lt, eq
    bne lbl_801C5784
    fmr f1, f28
    b lbl_801C58BC
lbl_801C5784:
    fcmpo cr0, f1, f27
    cror eq, gt, eq
    bne lbl_801C58B0
    fmr f1, f27
    b lbl_801C58BC
    b lbl_801C57A4
lbl_801C579C:
    addi r3, r3, 0x4
    addi r30, r30, 0x1
lbl_801C57A4:
    lfs f0, 0x4(r3)
    fcmpo cr0, f0, f1
    blt lbl_801C579C
    lbz r0, 0x0(r29)
    cmpwi r0, 0x0
    beq lbl_801C57CC
    blt lbl_801C5868
    cmpwi r0, 0x4
    bge lbl_801C5868
    b lbl_801C57EC
lbl_801C57CC:
    slwi r0, r30, 2
    add r3, r4, r0
    lfsx f2, r4, r0
    lfs f0, 0x4(r3)
    fsubs f1, f1, f2
    fsubs f0, f0, f2
    fdivs f26, f1, f0
    b lbl_801C5868
lbl_801C57EC:
    slwi r0, r30, 2
    lfs f2, 0xc(r29)
    lfsx f0, r4, r0
    mulli r31, r30, 0x14
    lfs f31, lbl_8027C160(r2)
    fsubs f0, f1, f0
    lfs f29, lbl_8027C15C(r2)
    lfs f30, lbl_8027C130(r2)
    fmuls f25, f2, f0
    b lbl_801C584C
lbl_801C5814:
    fadds f0, f28, f27
    lwz r0, 0x14(r29)
    fmr f1, f28
    add r3, r0, r31
    fmuls f26, f0, f29
    fmr f2, f26
    bl splArcLength
    fadds f0, f31, f1
    fcmpo cr0, f25, f0
    bge lbl_801C5844
    fmr f27, f26
    b lbl_801C584C
lbl_801C5844:
    fmr f28, f26
    fsubs f25, f25, f1
lbl_801C584C:
    fsubs f0, f28, f27
    fcmpo cr0, f0, f30
    bge lbl_801C585C
    fneg f0, f0
lbl_801C585C:
    fcmpo cr0, f0, f31
    cror eq, gt, eq
    beq lbl_801C5814
lbl_801C5868:
    lha r0, 0x2(r29)
    lis r3, 0x4330
    xoris r4, r30, 0x8000
    stw r3, 0x8(r1)
    xoris r0, r0, 0x8000
    lfd f3, lbl_8027C138(r2)
    stw r4, 0xc(r1)
    lfs f0, lbl_8027C120(r2)
    lfd f1, 0x8(r1)
    stw r0, 0x14(r1)
    fsubs f2, f1, f3
    stw r3, 0x10(r1)
    lfd f1, 0x10(r1)
    fadds f2, f26, f2
    fsubs f1, f1, f3
    fsubs f0, f1, f0
    fdivs f1, f2, f0
    b lbl_801C58BC
lbl_801C58B0:
    lwz r4, 0x10(r29)
    mr r3, r4
    b lbl_801C57A4
lbl_801C58BC:
    psq_l f31, 0x98(r1), 0, 0
    lfd f31, 0x90(r1)
    psq_l f30, 0x88(r1), 0, 0
    lfd f30, 0x80(r1)
    psq_l f29, 0x78(r1), 0, 0
    lfd f29, 0x70(r1)
    psq_l f28, 0x68(r1), 0, 0
    lfd f28, 0x60(r1)
    psq_l f27, 0x58(r1), 0, 0
    lfd f27, 0x50(r1)
    psq_l f26, 0x48(r1), 0, 0
    lfd f26, 0x40(r1)
    psq_l f25, 0x38(r1), 0, 0
    lfd f25, 0x30(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r0, 0xa4(r1)
    lwz r29, 0x24(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void splArcLengthPoint() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    mr r3, r31
    bl splArcLengthGetParameter
    mr r3, r30
    mr r4, r31
    bl splGetSplinePoint
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* RKO (30/09/26 22:46) — T5.45: C del port de splGetHelmite: interpolación de Hermite de un tramo de curva.
 * fterm = 1/duración del tramo, time = tiempo dentro del tramo, p0/p1 = valores y d0/d1 = pendientes en los extremos.
 * Todo en simple, en el orden del asm (fmuls/fsubs/fadds) y con las cuatro fmadds del final (un solo redondeo). */
#include "guest/ppcfp.h"
#include "sysdolphin/fobj.h"
#include "sysdolphin/jobj.h"

/* RKO (30/09/26 23:10) — T5.45: spline de HSD (solo los campos que usa splGetSplinePoint; declarado aquí: no hay
 * cabecera de spline todavía). */
typedef struct DISC_STRUCT HSD_Spline {
    u8 type;                   /* 0x00 0 lineal, 1 Bézier, 2 B-spline, 3 cardinal */
    u8 pad;                    /* 0x01 */
    s16 numcv;                 /* 0x02 */
    f32 tension;               /* 0x04 (cardinal) */
    DISC_PTR(HSD_Vec3) cv;     /* 0x08 puntos de control */
    /* RKO (01/10/26 08:18) — T5.46: campos de la longitud de arco (splArcLength*) */
    f32 totalLength;           /* 0x0C longitud total */
    DISC_PTR(gf32) segLength;  /* 0x10 longitud acumulada normalizada al final de cada tramo (numcv elementos) */
    DISC_PTR(gf32) segPoly;    /* 0x14 por tramo, 5 coeficientes del polinomio de |dP/dt|² (0x14 B) */
} HSD_Spline;

f32 splGetHelmite(f32 fterm, f32 time, f32 p0, f32 p1, f32 d0, f32 d1) {
    f32 t2 = time * time;
    f32 ft2 = fterm * fterm;
    f32 t3 = t2 * time;
    f32 t2x3 = 3.0f * t2;
    f32 t2ft = t2 * fterm;
    f32 a = ft2 * t3;                /* fterm² t³ */
    f32 b = t2x3 * ft2;              /* 3 fterm² t² */
    f32 c = (2.0f * a) * fterm;      /* 2 fterm³ t³ */
    f32 h11 = a - t2ft;              /* fterm² t³ - fterm t² */
    f32 h10 = time + (h11 - t2ft);   /* t + fterm² t³ - 2 fterm t² */
    f32 h01 = -c + b;                /* -2 fterm³ t³ + 3 fterm² t² */
    f32 h00 = 1.0f + (c - b);        /* 1 + 2 fterm³ t³ - 3 fterm² t² */
    f32 r = p1 * h01;

    r = PPC_FMADDS(p0, h00, r);
    r = PPC_FMADDS(d0, h10, r);
    return PPC_FMADDS(d1, h11, r);
}

/* RKO (30/09/26 23:10) — T5.45: punto de la curva en t ∈ [0, 1]. Tramo = (s16)fctiwz(t·(numcv-1)); u = parte
 * fraccionaria. Por tipo: 0 lineal entre cv[seg] y cv[seg+1]; 1 Bézier cúbica (cv[3·seg..3·seg+3]); 2 B-spline
 * uniforme y 3 cardinal con tensión (cv[seg..seg+3]). En t = 1 el asm copia el último punto (tipos 0, 1 y 3) o evalúa
 * la B-spline en u = 1 del tramo anterior. Pesos en simple con el orden de operaciones del asm. */
static HSD_Vec3* SplCV(HSD_Spline* spl, s32 byteoff) {
    return DP(HSD_Vec3, spl->cv + (u32)byteoff);
}

/* x/y/z (i = 0/1/2) de q[3·k + i] con los pesos w0..w3: p1·w1, y después p0·w0, p2·w2, p3·w3 con fmadds */
static f32 SplMix(HSD_Vec3* p, int i, f32 w0, f32 w1, f32 w2, f32 w3) {
    gf32* q = (gf32*)p;
    f32 r = q[3 + i].v * w1;

    r = PPC_FMADDS(q[0 + i].v, w0, r);
    r = PPC_FMADDS(q[6 + i].v, w2, r);
    return PPC_FMADDS(q[9 + i].v, w3, r);
}

static void SplMix3(HSD_Vec3* result, HSD_Vec3* p, f32 w0, f32 w1, f32 w2, f32 w3) {
    result->x = SplMix(p, 0, w0, w1, w2, w3);
    result->y = SplMix(p, 1, w0, w1, w2, w3);
    result->z = SplMix(p, 2, w0, w1, w2, w3);
}

/* copia de un punto palabra a palabra (lwz/lwz/stw/stw, lwz/stw) */
static void SplCopy(HSD_Vec3* result, HSD_Vec3* p) {
    gu32* s = (gu32*)p;
    gu32* d = (gu32*)result;
    u32 a = s[0].v;
    u32 b = s[1].v;

    d[0].v = a;
    d[1].v = b;
    d[2].v = s[2].v;
}

void splGetSplinePoint(HSD_Vec3* result, HSD_Spline* spl, f32 t) {
    const f32 zero = 0.0f;
    const f32 sixth = 0.16666667f;

    if (t < 0.0f) {
        return;
    }
    /* RKO (01/10/26 08:31) — T5.46: fcmpo + ble: con t NaN (no ordenado) el asm no sale aquí sino que sigue y, como tampoco es
     * < 1, copia/evalúa el último punto (lo encontró ppcdiff de splArcLengthPoint: el parámetro sale NaN con numcv 1) */
    if (t > 1.0f) {
        return;
    }
    if (t < 1.0f) {
        f32 fs = t * (f32)((s32)spl->numcv - 1);
        s32 seg = (s16)PPC_FCTIWZ(fs);
        f32 u = fs - (f32)seg;

        switch (spl->type) {
        case 0: {
            HSD_Vec3* p = SplCV(spl, seg * 12);
            gf32* q = (gf32*)p;
            f32 a;

            a = q[0].v;
            result->x = PPC_FMADDS(u, q[3].v - a, a);
            a = q[1].v;
            result->y = PPC_FMADDS(u, q[4].v - a, a);
            a = q[2].v;
            result->z = PPC_FMADDS(u, q[5].v - a, a);
            break;
        }
        case 1: {
            f32 iu = 1.0f - u;
            f32 u2 = u * u;
            f32 u3x = 3.0f * u;
            f32 iu2 = iu * iu;
            f32 b2 = 3.0f * u2;
            f32 b3 = u2 * u;
            f32 b1 = u3x * iu2;
            f32 b0 = iu2 * iu;

            b2 = b2 * iu;
            SplMix3(result, SplCV(spl, seg * 0x24), b0, b1, b2, b3);
            break;
        }
        case 2: {
            f32 u2 = u * u;
            f32 iu = 1.0f - u;
            f32 u3 = u2 * u;
            f32 u2x6 = 6.0f * u2;
            f32 a = sixth * iu;
            f32 c = PPC_FMSUBS(3.0f, u3, u2x6);
            f32 nu3 = -u3;
            f32 iu2 = iu * a;
            f32 d = 4.0f + c;
            f32 e = nu3 + u2;
            f32 w0 = iu * iu2;
            f32 w1 = sixth * d;
            f32 w3;
            f32 w2;

            e = u + e;
            w3 = sixth * u3;
            w2 = sixth * PPC_FMADDS(3.0f, e, 1.0f);
            SplMix3(result, SplCV(spl, seg * 12), w0, w1, w2, w3);
            break;
        }
        case 3: {
            f32 u2 = u * u;
            f32 tn = spl->tension;
            f32 u3 = u2 * u;
            f32 a = tn - 3.0f;
            f32 b = PPC_FNMSUBS(2.0f, tn, 3.0f);
            f32 nu3 = -u3;
            f32 c = 2.0f - tn;
            f32 d = a * u2;
            f32 e = PPC_FMADDS(2.0f, u2, nu3);
            f32 g = u3 - u2;
            f32 h;
            f32 w0, w1, w2, w3;

            c = PPC_FMADDS(c, u3, d);
            e = e - u;
            h = tn - 2.0f;
            w1 = 1.0f + c;
            b = b * u2;
            w0 = tn * e;
            h = PPC_FMADDS(h, u3, b);
            w3 = tn * g;
            w2 = PPC_FMADDS(tn, u, h);
            SplMix3(result, SplCV(spl, seg * 12), w0, w1, w2, w3);
            break;
        }
        default:
            break;
        }
        return;
    }
    {
        s32 last = (s16)(spl->numcv - 1);

        switch (spl->type) {
        case 0:
            SplCopy(result, SplCV(spl, last * 12));
            break;
        case 1:
            SplCopy(result, SplCV(spl, last * 0x24));
            break;
        case 2: {
            f32 m1 = -1.0f;
            f32 z = m1 + 1.0f;
            f32 one = 1.0f + z;
            f32 w2 = sixth * PPC_FMADDS(3.0f, one, 1.0f);

            SplMix3(result, SplCV(spl, last * 12 - 12), zero, sixth, w2, sixth);
            break;
        }
        case 3:
            SplCopy(result, SplCV(spl, last * 12 + 12));
            break;
        default:
            break;
        }
    }
}

/* RKO (01/10/26 08:18) — T5.46: C del port de la longitud de arco. splArcLength integra sqrt(a t⁴ + b t³ + c t² + d t + e)
 * entre t0 y t1 por Simpson con 8 intervalos (pesos 4/2 en los puntos interiores; el radicando entre -0.001 y 0 se
 * toma como 0; sqrtf en línea de MWCC). splArcLengthGetParameter pasa de longitud normalizada s a parámetro t: busca el
 * tramo en segLength y, en las curvas no lineales, biseca dentro del tramo hasta 1e-5 con splArcLength. */
extern const gf32 lbl_8027C118;             /* 2.0f */
extern const gf32 lbl_8027C11C;             /* 3.0f */
extern const gf32 lbl_8027C120;             /* 1.0f */
extern const gf32 lbl_8027C128;             /* 4.0f */
extern const gf32 lbl_8027C130;             /* 0.0f */
extern const gf32 lbl_8027C140;             /* -0.001f */
extern const gf64 lbl_8027C148;             /* 0.5 */
extern const gf64 lbl_8027C150;             /* 3.0 */
extern const gf32 lbl_8027C158;             /* 0.125f */
extern const gf32 lbl_8027C15C;             /* 0.5f */
extern const gf32 lbl_8027C160;             /* 1e-5f */

f32 splArcLength(gf32* poly, f32 t0, f32 t1);
f32 splArcLengthGetParameter(HSD_Spline* spl, f32 s);
void splArcLengthPoint(void* p, void* spline, f32 s);

/* sqrt(poly(t)) con la saturación del asm: radicando en (-0.001, 0) → 0; ≤ 0 (o NaN) se devuelve tal cual */
static f32 SplArcIntegrand(gf32* poly, f32 t) {
    f32 t2 = t * t;
    f32 t3 = t2 * t;
    f32 t4 = t3 * t;
    f32 v = poly[1].v * t3;
    f32 zero = lbl_8027C130.v;

    v = PPC_FMADDS(poly[0].v, t4, v);
    v = PPC_FMADDS(poly[2].v, t2, v);
    v = PPC_FMADDS(poly[3].v, t, v);
    v = poly[4].v + v;
    if (!(v >= zero) && v > lbl_8027C140.v) v = zero;
    if (v > lbl_8027C130.v) {
        f64 e = PPC_FRSQRTE(v);
        int i;

        for (i = 0; i < 3; i++) {
            f64 r = PPC_FMSUB(v, e * e, lbl_8027C150.v);

            r = isnan(r) ? r : -r;
            e = (lbl_8027C148.v * e) * r;
        }
        v = PPC_FRSP((f64)v * e);
    }
    return v;
}

f32 splArcLength(gf32* poly, f32 t0, f32 t1) {
    f32 h = (t1 - t0) * lbl_8027C158.v;
    f32 sum = lbl_8027C130.v;
    f32 t = t0 + h;
    f32 a, b;
    int i;

    for (i = 2; i < 9; i++) {
        f32 f = SplArcIntegrand(poly, t);

        sum = PPC_FMADDS((i & 1) ? lbl_8027C118.v : lbl_8027C128.v, f, sum);
        t = t + h;
    }
    a = SplArcIntegrand(poly, t0);
    b = SplArcIntegrand(poly, t1);
    return (h * ((sum + a) + b)) / lbl_8027C11C.v;
}

f32 splArcLengthGetParameter(HSD_Spline* spl, f32 s) {
    f32 lo = lbl_8027C130.v;
    f32 hi = lbl_8027C120.v;
    f32 u = 0.0f; /* tipos ≥ 4: el asm deja f26 sin escribir (lo que traiga el llamador) */
    gf32* len;
    s32 seg = 0;

    if (s <= lo) return lo;
    if (s >= hi) return hi;
    len = DP(gf32, spl->segLength);
    while (len[seg + 1].v < s) seg++;
    if (spl->type == 0) {
        f32 l0 = len[seg].v;

        u = (s - l0) / (len[seg + 1].v - l0);
    } else if (spl->type < 4) {
        f32 eps = lbl_8027C160.v;
        f32 rest = spl->totalLength * (s - len[seg].v);
        gf32* poly = DP(gf32, spl->segPoly + (u32)seg * 0x14);
        f32 d;

        for (;;) {
            f32 l;

            d = lo - hi;
            if (d < lbl_8027C130.v) d = -d;
            if (!(d >= eps)) break;
            u = (lo + hi) * lbl_8027C15C.v;
            l = splArcLength(poly, lo, u);
            if (rest < eps + l) {
                hi = u;
            } else {
                lo = u;
                rest = rest - l;
            }
        }
    }
    return (u + (f32)seg) / ((f32)spl->numcv - lbl_8027C120.v);
}

void splArcLengthPoint(void* p, void* spline, f32 s) {
    splGetSplinePoint((HSD_Vec3*)p, (HSD_Spline*)spline, splArcLengthGetParameter((HSD_Spline*)spline, s));
}
#endif
