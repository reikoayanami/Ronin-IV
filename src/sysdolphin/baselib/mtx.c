/* RKO (02/10/26 17:48) — T5.48: sysdolphin/baselib/mtx.c (0x801C5958-0x801C6A10, G4NJDA; decomp propio desde el asm de GNT4 — KAR no se copia): primer trozo de mtx.c: matrices de HSD (HSD_MtxInverseConcat, HSD_MtxGetRotation, HSD_MtxGetRotationMtx, HSD_MtxGetTranslate, HSD_MtxGetScale y HSD_MkRotationMtx: inversa concatenada, extracción de rotación, traslación y escala, y matriz de rotación). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void PSMTXCopy();
void PSQUATDotProduct();
void PSQUATScale();
void PSVECCrossProduct();
void PSVECMag();
void PSVECNormalize();
void PSVECSquareMag();
void PSVECSubtract();
void asin();
void atan2();
void cos();
extern const gf32 lbl_8027C168;
extern const gf32 lbl_8027C16C;
extern const gf64 lbl_8027C170;
extern const gf64 lbl_8027C178;
extern const gf32 lbl_8027C180;
extern const gf32 lbl_8027C184;
extern const gf32 lbl_8027C188;
extern const gf32 lbl_8027C18C;
extern const gf32 lbl_8027C190;
extern const gf64 lbl_8027C198;
extern const gf64 lbl_8027C1A0;
void sin();
void HSD_MtxInverseConcat();
void HSD_MtxGetRotation();
void HSD_MtxGetRotationMtx();
void HSD_MtxGetTranslate();
void HSD_MtxGetScale();
void HSD_MkRotationMtx();

asm void HSD_MtxInverseConcat() {
    nofralloc
    stwu r1, -0xd0(r1)
    mflr r0
    stw r0, 0xd4(r1)
    stfd f31, 0xc0(r1)
    psq_st f31, 0xc8(r1), 0, 0
    stfd f30, 0xb0(r1)
    psq_st f30, 0xb8(r1), 0, 0
    stfd f29, 0xa0(r1)
    psq_st f29, 0xa8(r1), 0, 0
    stfd f28, 0x90(r1)
    psq_st f28, 0x98(r1), 0, 0
    stfd f27, 0x80(r1)
    psq_st f27, 0x88(r1), 0, 0
    stfd f26, 0x70(r1)
    psq_st f26, 0x78(r1), 0, 0
    stfd f25, 0x60(r1)
    psq_st f25, 0x68(r1), 0, 0
    stfd f24, 0x50(r1)
    psq_st f24, 0x58(r1), 0, 0
    stfd f23, 0x40(r1)
    psq_st f23, 0x48(r1), 0, 0
    lfs f7, 0x18(r3)
    lfs f23, 0x4(r3)
    lfs f3, 0x10(r3)
    fmuls f8, f23, f7
    lfs f24, 0x20(r3)
    lfs f1, 0x14(r3)
    fmuls f10, f3, f23
    lfs f6, 0x0(r3)
    lfs f2, 0x8(r3)
    fmuls f11, f6, f1
    lfs f4, 0x28(r3)
    fmuls f9, f24, f8
    lfs f5, 0x24(r3)
    fmuls f0, f2, f3
    lfs f12, lbl_8027C168(r2)
    fmadds f13, f4, f11, f9
    fmuls f9, f24, f1
    fmuls f29, f6, f5
    fmadds f13, f5, f0, f13
    fnmsubs f13, f2, f9, f13
    fnmsubs f13, f4, f10, f13
    fnmsubs f25, f7, f29, f13
    fcmpu cr0, f12, f25
    bne lbl_801C5A14
    li r3, 0x0
    b lbl_801C5D30
lbl_801C5A14:
    lfs f13, lbl_8027C16C(r2)
    fmuls f28, f5, f7
    fmuls f27, f5, f2
    lfs f12, 0x1c(r3)
    fdivs f30, f13, f25
    lfs f13, 0xc(r3)
    lfs f31, 0x2c(r3)
    cmplw r3, r5
    fmuls f26, f24, f7
    fmuls f25, f24, f2
    fnmsubs f24, f24, f23, f29
    fmsubs f29, f1, f4, f28
    fnmsubs f28, f23, f4, f27
    fnmsubs f27, f3, f4, f26
    fmsubs f26, f6, f4, f25
    fmsubs f25, f3, f5, f9
    fneg f24, f24
    fmuls f3, f30, f29
    fmuls f4, f30, f28
    fmuls f5, f30, f27
    fmuls f9, f30, f26
    fmuls f29, f30, f25
    fmuls f28, f30, f24
    fnmsubs f26, f1, f2, f8
    fnmsubs f25, f6, f7, f0
    fsubs f24, f11, f10
    fneg f10, f3
    fmuls f1, f4, f12
    fneg f8, f5
    fmuls f2, f9, f12
    fneg f7, f29
    fmuls f6, f28, f12
    fmuls f0, f30, f26
    fmsubs f11, f10, f13, f1
    fmuls f1, f30, f25
    fmsubs f10, f8, f13, f2
    fmuls f2, f30, f24
    fmsubs f8, f7, f13, f6
    fnmsubs f6, f0, f31, f11
    fnmsubs f7, f1, f31, f10
    fnmsubs f8, f2, f31, f8
    beq lbl_801C5AC4
    cmplw r4, r5
    bne lbl_801C5BD0
lbl_801C5AC4:
    lfs f10, 0x10(r4)
    addi r3, r1, 0x8
    lfs f13, 0x0(r4)
    fmuls f12, f4, f10
    lfs f24, 0x20(r4)
    fmuls f11, f9, f10
    fmuls f10, f28, f10
    fmadds f12, f3, f13, f12
    fmadds f11, f5, f13, f11
    fmadds f10, f29, f13, f10
    fmadds f13, f0, f24, f12
    fmadds f31, f1, f24, f11
    fmadds f12, f2, f24, f10
    stfs f13, 0x8(r1)
    lfs f10, 0x14(r4)
    lfs f24, 0x4(r4)
    fmuls f13, f4, f10
    lfs f25, 0x24(r4)
    fmuls f11, f9, f10
    fmuls f10, f28, f10
    fmadds f13, f3, f24, f13
    fmadds f11, f5, f24, f11
    fmadds f10, f29, f24, f10
    fmadds f13, f0, f25, f13
    fmadds f30, f1, f25, f11
    fmadds f11, f2, f25, f10
    stfs f13, 0xc(r1)
    lfs f10, 0x18(r4)
    lfs f25, 0x8(r4)
    fmuls f24, f4, f10
    lfs f26, 0x28(r4)
    fmuls f13, f9, f10
    fmuls f10, f28, f10
    fmadds f24, f3, f25, f24
    fmadds f13, f5, f25, f13
    fmadds f10, f29, f25, f10
    fmadds f24, f0, f26, f24
    fmadds f13, f1, f26, f13
    fmadds f10, f2, f26, f10
    stfs f24, 0x10(r1)
    lfs f26, 0x1c(r4)
    lfs f25, 0xc(r4)
    fmuls f27, f4, f26
    lfs f24, 0x2c(r4)
    fmuls f9, f9, f26
    mr r4, r5
    fmuls f4, f28, f26
    stfs f31, 0x18(r1)
    fmadds f28, f3, f25, f27
    stfs f30, 0x1c(r1)
    fmadds f5, f5, f25, f9
    fmadds f3, f29, f25, f4
    stfs f13, 0x20(r1)
    fmadds f4, f0, f24, f28
    fmadds f1, f1, f24, f5
    stfs f12, 0x28(r1)
    fmadds f0, f2, f24, f3
    fadds f2, f6, f4
    stfs f11, 0x2c(r1)
    fadds f1, f7, f1
    fadds f0, f8, f0
    stfs f10, 0x30(r1)
    stfs f2, 0x14(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x34(r1)
    bl PSMTXCopy
    b lbl_801C5D2C
lbl_801C5BD0:
    lfs f10, 0x10(r4)
    lfs f11, 0x0(r4)
    fmuls f10, f4, f10
    lfs f12, 0x20(r4)
    fmadds f10, f3, f11, f10
    fmadds f10, f0, f12, f10
    stfs f10, 0x0(r5)
    lfs f10, 0x14(r4)
    lfs f11, 0x4(r4)
    fmuls f10, f4, f10
    lfs f12, 0x24(r4)
    fmadds f10, f3, f11, f10
    fmadds f10, f0, f12, f10
    stfs f10, 0x4(r5)
    lfs f10, 0x18(r4)
    lfs f11, 0x8(r4)
    fmuls f10, f4, f10
    lfs f12, 0x28(r4)
    fmadds f10, f3, f11, f10
    fmadds f10, f0, f12, f10
    stfs f10, 0x8(r5)
    lfs f10, 0x1c(r4)
    lfs f11, 0xc(r4)
    fmuls f4, f4, f10
    lfs f10, 0x2c(r4)
    fmadds f3, f3, f11, f4
    fmadds f0, f0, f10, f3
    fadds f0, f6, f0
    stfs f0, 0xc(r5)
    lfs f0, 0x10(r4)
    lfs f3, 0x0(r4)
    fmuls f0, f9, f0
    lfs f4, 0x20(r4)
    fmadds f0, f5, f3, f0
    fmadds f0, f1, f4, f0
    stfs f0, 0x10(r5)
    lfs f0, 0x14(r4)
    lfs f3, 0x4(r4)
    fmuls f0, f9, f0
    lfs f4, 0x24(r4)
    fmadds f0, f5, f3, f0
    fmadds f0, f1, f4, f0
    stfs f0, 0x14(r5)
    lfs f0, 0x18(r4)
    lfs f3, 0x8(r4)
    fmuls f0, f9, f0
    lfs f4, 0x28(r4)
    fmadds f0, f5, f3, f0
    fmadds f0, f1, f4, f0
    stfs f0, 0x18(r5)
    lfs f0, 0x1c(r4)
    lfs f3, 0xc(r4)
    fmuls f0, f9, f0
    lfs f4, 0x2c(r4)
    fmadds f0, f5, f3, f0
    fmadds f0, f1, f4, f0
    fadds f0, f7, f0
    stfs f0, 0x1c(r5)
    lfs f0, 0x10(r4)
    lfs f1, 0x0(r4)
    fmuls f0, f28, f0
    lfs f3, 0x20(r4)
    fmadds f0, f29, f1, f0
    fmadds f0, f2, f3, f0
    stfs f0, 0x20(r5)
    lfs f0, 0x14(r4)
    lfs f1, 0x4(r4)
    fmuls f0, f28, f0
    lfs f3, 0x24(r4)
    fmadds f0, f29, f1, f0
    fmadds f0, f2, f3, f0
    stfs f0, 0x24(r5)
    lfs f0, 0x18(r4)
    lfs f1, 0x8(r4)
    fmuls f0, f28, f0
    lfs f3, 0x28(r4)
    fmadds f0, f29, f1, f0
    fmadds f0, f2, f3, f0
    stfs f0, 0x28(r5)
    lfs f0, 0x1c(r4)
    lfs f1, 0xc(r4)
    fmuls f0, f28, f0
    lfs f3, 0x2c(r4)
    fmadds f0, f29, f1, f0
    fmadds f0, f2, f3, f0
    fadds f0, f8, f0
    stfs f0, 0x2c(r5)
lbl_801C5D2C:
    li r3, 0x1
lbl_801C5D30:
    psq_l f31, 0xc8(r1), 0, 0
    lfd f31, 0xc0(r1)
    psq_l f30, 0xb8(r1), 0, 0
    lfd f30, 0xb0(r1)
    psq_l f29, 0xa8(r1), 0, 0
    lfd f29, 0xa0(r1)
    psq_l f28, 0x98(r1), 0, 0
    lfd f28, 0x90(r1)
    psq_l f27, 0x88(r1), 0, 0
    lfd f27, 0x80(r1)
    psq_l f26, 0x78(r1), 0, 0
    lfd f26, 0x70(r1)
    psq_l f25, 0x68(r1), 0, 0
    lfd f25, 0x60(r1)
    psq_l f24, 0x58(r1), 0, 0
    lfd f24, 0x50(r1)
    psq_l f23, 0x48(r1), 0, 0
    lwz r0, 0xd4(r1)
    lfd f23, 0x40(r1)
    mtlr r0
    addi r1, r1, 0xd0
    blr
}

asm void HSD_MtxGetRotation() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stfd f31, 0x30(r1)
    psq_st f31, 0x38(r1), 0, 0
    stfd f30, 0x20(r1)
    psq_st f30, 0x28(r1), 0, 0
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r3
    lfs f1, lbl_8027C168(r2)
    lfs f2, 0x0(r3)
    mr r31, r4
    lfs f0, 0x10(r3)
    fmuls f2, f2, f2
    lfs f3, 0x20(r3)
    fmuls f0, f0, f0
    fmuls f3, f3, f3
    fadds f0, f2, f0
    fadds f0, f3, f0
    fcmpo cr0, f0, f1
    ble lbl_801C5E2C
    frsqrte f2, f0
    lfd f4, lbl_8027C170(r2)
    lfd f3, lbl_8027C178(r2)
    fmul f1, f2, f2
    fmul f2, f4, f2
    fnmsub f1, f0, f1, f3
    fmul f2, f2, f1
    fmul f1, f2, f2
    fmul f2, f4, f2
    fnmsub f1, f0, f1, f3
    fmul f2, f2, f1
    fmul f1, f2, f2
    fmul f2, f4, f2
    fnmsub f1, f0, f1, f3
    fmul f1, f2, f1
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0x10(r1)
    lfs f0, 0x10(r1)
lbl_801C5E2C:
    lfs f1, lbl_8027C180(r2)
    fcmpo cr0, f0, f1
    blt lbl_801C6070
    lfs f2, 0x4(r30)
    lfs f1, 0x14(r30)
    fmuls f3, f2, f2
    lfs f4, 0x24(r30)
    fmuls f2, f1, f1
    lfs f1, lbl_8027C168(r2)
    fmuls f4, f4, f4
    fadds f2, f3, f2
    fadds f31, f4, f2
    fcmpo cr0, f31, f1
    ble lbl_801C5EB0
    frsqrte f2, f31
    lfd f4, lbl_8027C170(r2)
    lfd f3, lbl_8027C178(r2)
    fmul f1, f2, f2
    fmul f2, f4, f2
    fnmsub f1, f31, f1, f3
    fmul f2, f2, f1
    fmul f1, f2, f2
    fmul f2, f4, f2
    fnmsub f1, f31, f1, f3
    fmul f2, f2, f1
    fmul f1, f2, f2
    fmul f2, f4, f2
    fnmsub f1, f31, f1, f3
    fmul f1, f2, f1
    fmul f1, f31, f1
    frsp f1, f1
    stfs f1, 0xc(r1)
    lfs f31, 0xc(r1)
lbl_801C5EB0:
    lfs f1, lbl_8027C180(r2)
    fcmpo cr0, f31, f1
    blt lbl_801C6070
    lfs f2, 0x8(r30)
    lfs f1, 0x18(r30)
    fmuls f3, f2, f2
    lfs f4, 0x28(r30)
    fmuls f2, f1, f1
    lfs f1, lbl_8027C168(r2)
    fmuls f4, f4, f4
    fadds f2, f3, f2
    fadds f30, f4, f2
    fcmpo cr0, f30, f1
    ble lbl_801C5F34
    frsqrte f2, f30
    lfd f4, lbl_8027C170(r2)
    lfd f3, lbl_8027C178(r2)
    fmul f1, f2, f2
    fmul f2, f4, f2
    fnmsub f1, f30, f1, f3
    fmul f2, f2, f1
    fmul f1, f2, f2
    fmul f2, f4, f2
    fnmsub f1, f30, f1, f3
    fmul f2, f2, f1
    fmul f1, f2, f2
    fmul f2, f4, f2
    fnmsub f1, f30, f1, f3
    fmul f1, f2, f1
    fmul f1, f30, f1
    frsp f1, f1
    stfs f1, 0x8(r1)
    lfs f30, 0x8(r1)
lbl_801C5F34:
    lfs f1, lbl_8027C180(r2)
    fcmpo cr0, f30, f1
    blt lbl_801C6070
    lfs f1, 0x20(r30)
    lfs f2, lbl_8027C16C(r2)
    fneg f1, f1
    fdivs f1, f1, f0
    fcmpo cr0, f1, f2
    cror eq, gt, eq
    bne lbl_801C5F64
    lfs f0, lbl_8027C184(r2)
    b lbl_801C5F84
lbl_801C5F64:
    lfs f0, lbl_8027C188(r2)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_801C5F7C
    lfs f0, lbl_8027C18C(r2)
    b lbl_801C5F84
lbl_801C5F7C:
    bl asin
    frsp f0, f1
lbl_801C5F84:
    stfs f0, 0x4(r31)
    lfs f1, 0x4(r31)
    bl cos
    frsp f1, f1
    lfs f0, lbl_8027C180(r2)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_801C6028
    lfs f0, 0x28(r30)
    lfs f1, 0x24(r30)
    fdivs f2, f0, f30
    lfs f0, lbl_8027C168(r2)
    fdivs f1, f1, f31
    fcmpu cr0, f0, f2
    bne lbl_801C5FDC
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_801C5FD4
    lfs f0, lbl_8027C184(r2)
    b lbl_801C5FE4
lbl_801C5FD4:
    lfs f0, lbl_8027C18C(r2)
    b lbl_801C5FE4
lbl_801C5FDC:
    bl atan2
    frsp f0, f1
lbl_801C5FE4:
    stfs f0, 0x0(r31)
    lfs f0, lbl_8027C168(r2)
    lfs f2, 0x0(r30)
    lfs f1, 0x10(r30)
    fcmpu cr0, f0, f2
    bne lbl_801C6018
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_801C6010
    lfs f0, lbl_8027C184(r2)
    b lbl_801C6020
lbl_801C6010:
    lfs f0, lbl_8027C18C(r2)
    b lbl_801C6020
lbl_801C6018:
    bl atan2
    frsp f0, f1
lbl_801C6020:
    stfs f0, 0x8(r31)
    b lbl_801C6080
lbl_801C6028:
    lfs f2, 0x14(r30)
    lfs f0, lbl_8027C168(r2)
    lfs f1, 0x4(r30)
    fcmpu cr0, f0, f2
    bne lbl_801C6058
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_801C6050
    lfs f0, lbl_8027C184(r2)
    b lbl_801C6060
lbl_801C6050:
    lfs f0, lbl_8027C18C(r2)
    b lbl_801C6060
lbl_801C6058:
    bl atan2
    frsp f0, f1
lbl_801C6060:
    stfs f0, 0x0(r31)
    lfs f0, lbl_8027C168(r2)
    stfs f0, 0x8(r31)
    b lbl_801C6080
lbl_801C6070:
    lfs f0, lbl_8027C168(r2)
    stfs f0, 0x0(r31)
    stfs f0, 0x4(r31)
    stfs f0, 0x8(r31)
lbl_801C6080:
    psq_l f31, 0x38(r1), 0, 0
    lfd f31, 0x30(r1)
    psq_l f30, 0x28(r1), 0, 0
    lfd f30, 0x20(r1)
    lwz r31, 0x1c(r1)
    lwz r0, 0x44(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void HSD_MtxGetRotationMtx() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    extsb r0, r5
    cmpwi r0, 0x78
    stw r31, 0x3c(r1)
    mr r31, r6
    stw r30, 0x38(r1)
    mr r30, r4
    stw r29, 0x34(r1)
    mr r29, r3
    beq lbl_801C6100
    bge lbl_801C60F4
    cmpwi r0, 0x59
    beq lbl_801C61D0
    bge lbl_801C62A0
    cmpwi r0, 0x58
    bge lbl_801C6100
    b lbl_801C62A0
lbl_801C60F4:
    cmpwi r0, 0x7a
    bge lbl_801C62A0
    b lbl_801C61D0
lbl_801C6100:
    lfs f0, 0x0(r29)
    addi r3, r1, 0x20
    mr r4, r3
    stfs f0, 0x20(r1)
    lfs f0, 0x10(r29)
    stfs f0, 0x24(r1)
    lfs f0, 0x20(r29)
    stfs f0, 0x28(r1)
    bl PSVECNormalize
    extsb r0, r31
    cmpwi r0, 0x7a
    beq lbl_801C6140
    bge lbl_801C6188
    cmpwi r0, 0x5a
    beq lbl_801C6140
    b lbl_801C6188
lbl_801C6140:
    lfs f0, 0x8(r29)
    addi r3, r1, 0x8
    mr r4, r3
    stfs f0, 0x8(r1)
    lfs f0, 0x18(r29)
    stfs f0, 0xc(r1)
    lfs f0, 0x28(r29)
    stfs f0, 0x10(r1)
    bl PSVECNormalize
    addi r3, r1, 0x8
    addi r4, r1, 0x20
    addi r5, r1, 0x14
    bl PSVECCrossProduct
    addi r3, r1, 0x20
    addi r4, r1, 0x14
    addi r5, r1, 0x8
    bl PSVECCrossProduct
    b lbl_801C636C
lbl_801C6188:
    lfs f0, 0x4(r29)
    addi r3, r1, 0x14
    mr r4, r3
    stfs f0, 0x14(r1)
    lfs f0, 0x14(r29)
    stfs f0, 0x18(r1)
    lfs f0, 0x24(r29)
    stfs f0, 0x1c(r1)
    bl PSVECNormalize
    addi r3, r1, 0x20
    addi r4, r1, 0x14
    addi r5, r1, 0x8
    bl PSVECCrossProduct
    addi r3, r1, 0x8
    addi r4, r1, 0x20
    addi r5, r1, 0x14
    bl PSVECCrossProduct
    b lbl_801C636C
lbl_801C61D0:
    lfs f0, 0x4(r29)
    addi r3, r1, 0x14
    mr r4, r3
    stfs f0, 0x14(r1)
    lfs f0, 0x14(r29)
    stfs f0, 0x18(r1)
    lfs f0, 0x24(r29)
    stfs f0, 0x1c(r1)
    bl PSVECNormalize
    extsb r0, r31
    cmpwi r0, 0x78
    beq lbl_801C6210
    bge lbl_801C6258
    cmpwi r0, 0x58
    beq lbl_801C6210
    b lbl_801C6258
lbl_801C6210:
    lfs f0, 0x0(r29)
    addi r3, r1, 0x20
    mr r4, r3
    stfs f0, 0x20(r1)
    lfs f0, 0x10(r29)
    stfs f0, 0x24(r1)
    lfs f0, 0x20(r29)
    stfs f0, 0x28(r1)
    bl PSVECNormalize
    addi r3, r1, 0x20
    addi r4, r1, 0x14
    addi r5, r1, 0x8
    bl PSVECCrossProduct
    addi r3, r1, 0x14
    addi r4, r1, 0x8
    addi r5, r1, 0x20
    bl PSVECCrossProduct
    b lbl_801C636C
lbl_801C6258:
    lfs f0, 0x8(r29)
    addi r3, r1, 0x8
    mr r4, r3
    stfs f0, 0x8(r1)
    lfs f0, 0x18(r29)
    stfs f0, 0xc(r1)
    lfs f0, 0x28(r29)
    stfs f0, 0x10(r1)
    bl PSVECNormalize
    addi r3, r1, 0x14
    addi r4, r1, 0x8
    addi r5, r1, 0x20
    bl PSVECCrossProduct
    addi r3, r1, 0x20
    addi r4, r1, 0x14
    addi r5, r1, 0x8
    bl PSVECCrossProduct
    b lbl_801C636C
lbl_801C62A0:
    lfs f0, 0x8(r29)
    addi r3, r1, 0x8
    mr r4, r3
    stfs f0, 0x8(r1)
    lfs f0, 0x18(r29)
    stfs f0, 0xc(r1)
    lfs f0, 0x28(r29)
    stfs f0, 0x10(r1)
    bl PSVECNormalize
    extsb r0, r31
    cmpwi r0, 0x79
    beq lbl_801C62E0
    bge lbl_801C6328
    cmpwi r0, 0x59
    beq lbl_801C62E0
    b lbl_801C6328
lbl_801C62E0:
    lfs f0, 0x4(r29)
    addi r3, r1, 0x14
    mr r4, r3
    stfs f0, 0x14(r1)
    lfs f0, 0x14(r29)
    stfs f0, 0x18(r1)
    lfs f0, 0x24(r29)
    stfs f0, 0x1c(r1)
    bl PSVECNormalize
    addi r3, r1, 0x14
    addi r4, r1, 0x8
    addi r5, r1, 0x20
    bl PSVECCrossProduct
    addi r3, r1, 0x8
    addi r4, r1, 0x20
    addi r5, r1, 0x14
    bl PSVECCrossProduct
    b lbl_801C636C
lbl_801C6328:
    lfs f0, 0x0(r29)
    addi r3, r1, 0x20
    mr r4, r3
    stfs f0, 0x20(r1)
    lfs f0, 0x10(r29)
    stfs f0, 0x24(r1)
    lfs f0, 0x20(r29)
    stfs f0, 0x28(r1)
    bl PSVECNormalize
    addi r3, r1, 0x8
    addi r4, r1, 0x20
    addi r5, r1, 0x14
    bl PSVECCrossProduct
    addi r3, r1, 0x14
    addi r4, r1, 0x8
    addi r5, r1, 0x20
    bl PSVECCrossProduct
lbl_801C636C:
    lfs f1, 0x20(r1)
    lfs f0, lbl_8027C168(r2)
    stfs f1, 0x0(r30)
    lfs f1, 0x24(r1)
    stfs f1, 0x10(r30)
    lfs f1, 0x28(r1)
    stfs f1, 0x20(r30)
    lfs f1, 0x14(r1)
    stfs f1, 0x4(r30)
    lfs f1, 0x18(r1)
    stfs f1, 0x14(r30)
    lfs f1, 0x1c(r1)
    stfs f1, 0x24(r30)
    lfs f1, 0x8(r1)
    stfs f1, 0x8(r30)
    lfs f1, 0xc(r1)
    stfs f1, 0x18(r30)
    lfs f1, 0x10(r1)
    stfs f1, 0x28(r30)
    stfs f0, 0xc(r30)
    stfs f0, 0x1c(r30)
    stfs f0, 0x2c(r30)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    lwz r29, 0x34(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void HSD_MtxGetTranslate() {
    nofralloc
    lfs f0, 0xc(r3)
    stfs f0, 0x0(r4)
    lfs f0, 0x1c(r3)
    stfs f0, 0x4(r4)
    lfs f0, 0x2c(r3)
    stfs f0, 0x8(r4)
    blr
}

asm void HSD_MtxGetScale() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stw r31, 0x5c(r1)
    mr r31, r4
    stw r30, 0x58(r1)
    mr r30, r3
    lfs f0, 0x0(r3)
    addi r3, r1, 0x40
    stfs f0, 0x40(r1)
    lfs f0, 0x10(r30)
    stfs f0, 0x44(r1)
    lfs f0, 0x20(r30)
    stfs f0, 0x48(r1)
    bl PSVECSquareMag
    lfs f0, lbl_8027C190(r2)
    fcmpo cr0, f1, f0
    ble lbl_801C6794
    lfs f2, lbl_8027C16C(r2)
    lfs f0, lbl_8027C168(r2)
    fdivs f1, f2, f1
    fcmpo cr0, f1, f0
    ble lbl_801C64A4
    frsqrte f2, f1
    lfd f4, lbl_8027C170(r2)
    lfd f3, lbl_8027C178(r2)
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
    stfs f0, 0x18(r1)
    lfs f1, 0x18(r1)
lbl_801C64A4:
    lfs f0, lbl_8027C16C(r2)
    addi r3, r1, 0x40
    mr r4, r3
    fdivs f0, f0, f1
    stfs f0, 0x0(r31)
    bl PSQUATScale
    lfs f0, 0x4(r30)
    addi r3, r1, 0x40
    addi r4, r1, 0x34
    stfs f0, 0x34(r1)
    lfs f0, 0x14(r30)
    stfs f0, 0x38(r1)
    lfs f0, 0x24(r30)
    stfs f0, 0x3c(r1)
    bl PSQUATDotProduct
    addi r3, r1, 0x40
    addi r4, r1, 0x1c
    bl PSQUATScale
    addi r3, r1, 0x34
    addi r4, r1, 0x1c
    mr r5, r3
    bl PSVECSubtract
    addi r3, r1, 0x34
    bl PSVECSquareMag
    lfs f0, lbl_8027C190(r2)
    fcmpo cr0, f1, f0
    ble lbl_801C66CC
    lfs f2, lbl_8027C16C(r2)
    lfs f0, lbl_8027C168(r2)
    fdivs f1, f2, f1
    fcmpo cr0, f1, f0
    ble lbl_801C6570
    frsqrte f2, f1
    lfd f4, lbl_8027C170(r2)
    lfd f3, lbl_8027C178(r2)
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
    stfs f0, 0x14(r1)
    lfs f1, 0x14(r1)
lbl_801C6570:
    lfs f0, lbl_8027C16C(r2)
    addi r3, r1, 0x34
    mr r4, r3
    fdivs f0, f0, f1
    stfs f0, 0x4(r31)
    bl PSQUATScale
    lfs f0, 0x8(r30)
    addi r3, r1, 0x34
    addi r4, r1, 0x28
    stfs f0, 0x28(r1)
    lfs f0, 0x18(r30)
    stfs f0, 0x2c(r1)
    lfs f0, 0x28(r30)
    stfs f0, 0x30(r1)
    bl PSQUATDotProduct
    addi r3, r1, 0x34
    addi r4, r1, 0x1c
    bl PSQUATScale
    addi r3, r1, 0x28
    addi r4, r1, 0x1c
    mr r5, r3
    bl PSVECSubtract
    addi r3, r1, 0x40
    addi r4, r1, 0x28
    bl PSQUATDotProduct
    addi r3, r1, 0x40
    addi r4, r1, 0x1c
    bl PSQUATScale
    addi r3, r1, 0x28
    addi r4, r1, 0x1c
    mr r5, r3
    bl PSVECSubtract
    addi r3, r1, 0x28
    bl PSVECSquareMag
    lfs f0, lbl_8027C190(r2)
    fcmpo cr0, f1, f0
    ble lbl_801C66C0
    lfs f0, lbl_8027C168(r2)
    fcmpo cr0, f1, f0
    ble lbl_801C665C
    frsqrte f2, f1
    lfd f4, lbl_8027C170(r2)
    lfd f3, lbl_8027C178(r2)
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
    stfs f0, 0x10(r1)
    lfs f1, 0x10(r1)
lbl_801C665C:
    stfs f1, 0x8(r31)
    addi r3, r1, 0x34
    addi r4, r1, 0x28
    addi r5, r1, 0x1c
    bl PSVECCrossProduct
    addi r3, r1, 0x40
    addi r4, r1, 0x1c
    bl PSQUATDotProduct
    lfd f0, lbl_8027C198(r2)
    fcmpo cr0, f1, f0
    bge lbl_801C68BC
    lfs f0, 0x0(r31)
    lfd f1, lbl_8027C1A0(r2)
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0x0(r31)
    lfs f0, 0x4(r31)
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0x4(r31)
    lfs f0, 0x8(r31)
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0x8(r31)
    b lbl_801C68BC
lbl_801C66C0:
    lfs f0, lbl_8027C168(r2)
    stfs f0, 0x8(r31)
    b lbl_801C68BC
lbl_801C66CC:
    lfs f0, lbl_8027C168(r2)
    addi r3, r1, 0x40
    addi r4, r1, 0x28
    stfs f0, 0x4(r31)
    lfs f0, 0x8(r30)
    stfs f0, 0x28(r1)
    lfs f0, 0x18(r30)
    stfs f0, 0x2c(r1)
    lfs f0, 0x28(r30)
    stfs f0, 0x30(r1)
    bl PSQUATDotProduct
    addi r3, r1, 0x40
    addi r4, r1, 0x1c
    bl PSQUATScale
    addi r3, r1, 0x28
    addi r4, r1, 0x1c
    mr r5, r3
    bl PSVECSubtract
    addi r3, r1, 0x28
    bl PSVECSquareMag
    lfs f0, lbl_8027C190(r2)
    fcmpo cr0, f1, f0
    ble lbl_801C6788
    lfs f0, lbl_8027C168(r2)
    fcmpo cr0, f1, f0
    ble lbl_801C6780
    frsqrte f2, f1
    lfd f4, lbl_8027C170(r2)
    lfd f3, lbl_8027C178(r2)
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
    stfs f0, 0xc(r1)
    lfs f1, 0xc(r1)
lbl_801C6780:
    stfs f1, 0x8(r31)
    b lbl_801C68BC
lbl_801C6788:
    lfs f0, lbl_8027C168(r2)
    stfs f0, 0x8(r31)
    b lbl_801C68BC
lbl_801C6794:
    lfs f0, lbl_8027C168(r2)
    addi r3, r1, 0x34
    stfs f0, 0x0(r31)
    lfs f0, 0x4(r30)
    stfs f0, 0x34(r1)
    lfs f0, 0x14(r30)
    stfs f0, 0x38(r1)
    lfs f0, 0x24(r30)
    stfs f0, 0x3c(r1)
    bl PSVECSquareMag
    lfs f0, lbl_8027C190(r2)
    fcmpo cr0, f1, f0
    ble lbl_801C6890
    lfs f2, lbl_8027C16C(r2)
    lfs f0, lbl_8027C168(r2)
    fdivs f1, f2, f1
    fcmpo cr0, f1, f0
    ble lbl_801C6828
    frsqrte f2, f1
    lfd f4, lbl_8027C170(r2)
    lfd f3, lbl_8027C178(r2)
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
lbl_801C6828:
    lfs f0, lbl_8027C16C(r2)
    addi r3, r1, 0x34
    mr r4, r3
    fdivs f0, f0, f1
    stfs f0, 0x4(r31)
    bl PSQUATScale
    lfs f0, 0x8(r30)
    addi r3, r1, 0x34
    addi r4, r1, 0x28
    stfs f0, 0x28(r1)
    lfs f0, 0x18(r30)
    stfs f0, 0x2c(r1)
    lfs f0, 0x28(r30)
    stfs f0, 0x30(r1)
    bl PSQUATDotProduct
    addi r3, r1, 0x34
    addi r4, r1, 0x1c
    bl PSQUATScale
    addi r3, r1, 0x28
    addi r4, r1, 0x1c
    mr r5, r3
    bl PSVECSubtract
    addi r3, r1, 0x28
    bl PSVECMag
    stfs f1, 0x8(r31)
    b lbl_801C68BC
lbl_801C6890:
    lfs f0, lbl_8027C168(r2)
    addi r3, r1, 0x28
    stfs f0, 0x4(r31)
    lfs f0, 0x8(r30)
    stfs f0, 0x28(r1)
    lfs f0, 0x18(r30)
    stfs f0, 0x2c(r1)
    lfs f0, 0x28(r30)
    stfs f0, 0x30(r1)
    bl PSVECMag
    stfs f1, 0x8(r31)
lbl_801C68BC:
    lwz r0, 0x64(r1)
    lwz r31, 0x5c(r1)
    lwz r30, 0x58(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void HSD_MkRotationMtx() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stfd f31, 0x50(r1)
    psq_st f31, 0x58(r1), 0, 0
    stfd f30, 0x40(r1)
    psq_st f30, 0x48(r1), 0, 0
    stfd f29, 0x30(r1)
    psq_st f29, 0x38(r1), 0, 0
    stfd f28, 0x20(r1)
    psq_st f28, 0x28(r1), 0, 0
    stfd f27, 0x10(r1)
    psq_st f27, 0x18(r1), 0, 0
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r31, r4
    mr r30, r3
    lfs f1, 0x0(r4)
    bl sin
    frsp f31, f1
    lfs f1, 0x0(r31)
    bl cos
    frsp f30, f1
    lfs f1, 0x4(r31)
    bl sin
    frsp f29, f1
    lfs f1, 0x4(r31)
    bl cos
    frsp f28, f1
    lfs f1, 0x8(r31)
    bl sin
    frsp f27, f1
    lfs f1, 0x8(r31)
    bl cos
    frsp f6, f1
    lfs f0, lbl_8027C168(r2)
    fmuls f5, f28, f27
    fmuls f7, f31, f29
    fmuls f3, f28, f6
    fmuls f2, f30, f27
    fmuls f1, f30, f6
    stfs f3, 0x0(r30)
    fneg f4, f29
    fmsubs f3, f6, f7, f2
    stfs f5, 0x10(r30)
    fmadds f5, f27, f7, f1
    fmuls f7, f30, f29
    stfs f4, 0x20(r30)
    fmuls f2, f31, f27
    fmuls f1, f31, f6
    stfs f3, 0x4(r30)
    fmuls f4, f31, f28
    fmadds f3, f6, f7, f2
    stfs f5, 0x14(r30)
    fmsubs f2, f27, f7, f1
    fmuls f1, f30, f28
    stfs f4, 0x24(r30)
    stfs f3, 0x8(r30)
    stfs f2, 0x18(r30)
    stfs f1, 0x28(r30)
    stfs f0, 0xc(r30)
    stfs f0, 0x1c(r30)
    stfs f0, 0x2c(r30)
    psq_l f31, 0x58(r1), 0, 0
    lfd f31, 0x50(r1)
    psq_l f30, 0x48(r1), 0, 0
    lfd f30, 0x40(r1)
    psq_l f29, 0x38(r1), 0, 0
    lfd f29, 0x30(r1)
    psq_l f28, 0x28(r1), 0, 0
    lfd f28, 0x20(r1)
    psq_l f27, 0x18(r1), 0, 0
    lfd f27, 0x10(r1)
    lwz r31, 0xc(r1)
    lwz r0, 0x64(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

#else
/* RKO (02/10/26 18:39) — T5.48: C del port de sysdolphin/baselib/mtx.c. Por ahora solo HSD_MkRotationMtx (la llama
 * tobj3.c) y (T5.49) HSD_MtxInverseConcat; el resto de la TU (HSD_MtxGetRotation, HSD_MtxGetRotationMtx,
 * HSD_MtxGetTranslate, HSD_MtxGetScale) sigue en los stubs del port. */
/* RKO (03/10/26 14:50) — T5.51: y HSD_MtxGetRotation (al final de la sección); siguen en stubs HSD_MtxGetRotationMtx,
 * HSD_MtxGetTranslate y HSD_MtxGetScale. */
/* RKO (04/10/26 10:33) — T5.53: y HSD_MtxGetTranslate y HSD_MtxGetScale (al final de la sección); solo sigue en stub
 * HSD_MtxGetRotationMtx. */
/* RKO (09/10/26 20:12) — T5.57: y HSD_MtxGetRotationMtx (al final de la sección): la TU entera tiene C del port. */
#include "guest/ppcfp.h"

extern const gf32 lbl_8027C168; /* 0.0f */
extern const gf32 lbl_8027C16C; /* 1.0f */
void PSMTXCopy(const f32* src, f32* dst);

f64 msl_sin(f64 x);   /* RKO (22/10/26 11:12) — T5.73: la libm de MSL (port/src/os/msl_math.c), no la del host */
f64 msl_cos(f64 x);

/* matriz 3×4 de rotación de Euler (X, Y, Z) en radianes, sin traslación: sin/cos en doble y redondeo a float (frsp),
 * productos fmuls y las cuatro sumas de productos con fmadds/fmsubs de Gekko */
void HSD_MkRotationMtx(void* mtx, const void* rot) {
    gf32* m = (gf32*)mtx;
    const gf32* r = (const gf32*)rot;
    f32 sx = PPC_FRSP(msl_sin(r[0].v));
    f32 cx = PPC_FRSP(msl_cos(r[0].v));
    f32 sy = PPC_FRSP(msl_sin(r[1].v));
    f32 cy = PPC_FRSP(msl_cos(r[1].v));
    f32 sz = PPC_FRSP(msl_sin(r[2].v));
    f32 cz = PPC_FRSP(msl_cos(r[2].v));
    f32 zero = lbl_8027C168.v;
    f32 sxsy = PPC_FMULS(sx, sy);
    f32 cxsz = PPC_FMULS(cx, sz);
    f32 cxcz = PPC_FMULS(cx, cz);
    f32 cxsy = PPC_FMULS(cx, sy);
    f32 sxsz = PPC_FMULS(sx, sz);
    f32 sxcz = PPC_FMULS(sx, cz);

    m[0].v = PPC_FMULS(cy, cz);
    m[4].v = PPC_FMULS(cy, sz);
    m[8].v = -sy;
    m[1].v = PPC_FMSUBS(cz, sxsy, cxsz);
    m[5].v = PPC_FMADDS(sz, sxsy, cxcz);
    m[9].v = PPC_FMULS(sx, cy);
    m[2].v = PPC_FMADDS(cz, cxsy, sxsz);
    m[6].v = PPC_FMSUBS(sz, cxsy, sxcz);
    m[10].v = PPC_FMULS(cx, cy);
    m[3].v = zero;
    m[7].v = zero;
    m[11].v = zero;
}

/* fila r de dest = inv⁻¹ · src: las tres columnas de rotación y la de traslación (+ t de la inversa, fadds) */
static void inv_concat_row(const gf32* B, gf32* d, f32 r0, f32 r1, f32 r2, f32 t) {
    int j;

    for (j = 0; j < 3; j++) d[j].v = PPC_FMADDS(r2, B[8 + j].v, PPC_FMADDS(r0, B[j].v, PPC_FMULS(r1, B[4 + j].v)));
    d[3].v = t + PPC_FMADDS(r2, B[11].v, PPC_FMADDS(r0, B[3].v, PPC_FMULS(r1, B[7].v)));
}

/* dest = inv⁻¹ · src (3×4); 0 si inv es singular. La inversa sale de los adjuntos por 1/det (fdivs) y su traslación de
 * -(R⁻¹·t), con fmuls/fmadds/fmsubs/fnmsubs de Gekko en el orden del original. Si dest es inv o src, el producto va a una
 * temporal y se copia con PSMTXCopy, como el original; si no, fila a fila directamente en dest */
u32 HSD_MtxInverseConcat(const f32* inv, const f32* src, f32* dest) {
    const gf32* A = (const gf32*)inv;
    const gf32* B = (const gf32*)src;
    f32 a00 = A[0].v, a01 = A[1].v, a02 = A[2].v;
    f32 a10 = A[4].v, a11 = A[5].v, a12 = A[6].v;
    f32 a20 = A[8].v, a21 = A[9].v, a22 = A[10].v;
    f32 a01a12 = PPC_FMULS(a01, a12);
    f32 a10a01 = PPC_FMULS(a10, a01);
    f32 a00a11 = PPC_FMULS(a00, a11);
    f32 a02a10 = PPC_FMULS(a02, a10);
    f32 a20a11 = PPC_FMULS(a20, a11);
    f32 a00a21 = PPC_FMULS(a00, a21);
    f32 det, rdet, a03, a13, a23;
    f32 i00, i01, i02, i03, i10, i11, i12, i13, i20, i21, i22, i23;

    det = PPC_FMADDS(a22, a00a11, PPC_FMULS(a20, a01a12));
    det = PPC_FMADDS(a21, a02a10, det);
    det = PPC_FNMSUBS(a02, a20a11, det);
    det = PPC_FNMSUBS(a22, a10a01, det);
    det = PPC_FNMSUBS(a12, a00a21, det);
    if (lbl_8027C168.v == det) return 0;

    rdet = lbl_8027C16C.v / det;
    a03 = A[3].v;
    a13 = A[7].v;
    a23 = A[11].v;
    i00 = PPC_FMULS(rdet, PPC_FMSUBS(a11, a22, PPC_FMULS(a21, a12)));
    i01 = PPC_FMULS(rdet, PPC_FNMSUBS(a01, a22, PPC_FMULS(a21, a02)));
    i10 = PPC_FMULS(rdet, PPC_FNMSUBS(a10, a22, PPC_FMULS(a20, a12)));
    i11 = PPC_FMULS(rdet, PPC_FMSUBS(a00, a22, PPC_FMULS(a20, a02)));
    i20 = PPC_FMULS(rdet, PPC_FMSUBS(a10, a21, a20a11));
    i21 = PPC_FMULS(rdet, -PPC_FNMSUBS(a20, a01, a00a21));
    i02 = PPC_FMULS(rdet, PPC_FNMSUBS(a11, a02, a01a12));
    i12 = PPC_FMULS(rdet, PPC_FNMSUBS(a00, a12, a02a10));
    i22 = PPC_FMULS(rdet, a00a11 - a10a01);
    i03 = PPC_FNMSUBS(i02, a23, PPC_FMSUBS(-i00, a03, PPC_FMULS(i01, a13)));
    i13 = PPC_FNMSUBS(i12, a23, PPC_FMSUBS(-i10, a03, PPC_FMULS(i11, a13)));
    i23 = PPC_FNMSUBS(i22, a23, PPC_FMSUBS(-i20, a03, PPC_FMULS(i21, a13)));

    if (inv == dest || src == dest) {
        gf32 tmp[12];

        inv_concat_row(B, &tmp[0], i00, i01, i02, i03);
        inv_concat_row(B, &tmp[4], i10, i11, i12, i13);
        inv_concat_row(B, &tmp[8], i20, i21, i22, i23);
        PSMTXCopy((const f32*)(void*)tmp, dest);
    } else {
        gf32* D = (gf32*)dest;

        inv_concat_row(B, &D[0], i00, i01, i02, i03);
        inv_concat_row(B, &D[4], i10, i11, i12, i13);
        inv_concat_row(B, &D[8], i20, i21, i22, i23);
    }
    return 1;
}

/* RKO (03/10/26 14:50) — T5.51: HSD_MtxGetRotation, escrita desde el asm: ángulos de Euler (X, Y, Z) en radianes de la
 * parte 3×3 de m (la inversa de HSD_MkRotationMtx). Escalas de columna = sqrtf en línea de MSL (frsqrte y 3 pasos de
 * Newton en doble con fnmsub, x·e y frsp; solo si la suma es > 0). Con alguna escala < FLT_MIN (NaN no cuenta), los tres
 * ángulos a 0. Y = asin(-m20 / sx) saturado a ±π/2; si cos(Y) ≥ FLT_MIN, X = atan2(m21/sy, m22/sz) y Z = atan2(m10, m00);
 * si no, X = atan2(m01, m11) y Z = 0. atan2 con el divisor 0 da ±π/2 según el signo del dividendo (≥ 0; NaN → -π/2).
 * Las lecturas de m y las escrituras de rot van en el orden del asm (Y se relee de rot para el coseno). */
extern const gf64 lbl_8027C170; /* 0.5 */
extern const gf64 lbl_8027C178; /* 3.0 */
extern const gf32 lbl_8027C180; /* FLT_MIN */
extern const gf32 lbl_8027C184; /* π/2 */
extern const gf32 lbl_8027C188; /* -1.0f */
extern const gf32 lbl_8027C18C; /* -π/2 */
f64 msl_asin(f64 x);
f64 msl_atan2(f64 y, f64 x);

/* sqrtf en línea de MSL: frsqrte + 3 pasos de Newton en doble, e = (0.5·e)·-(x·e² - 3) con fnmsub (un redondeo; el NaN
 * no cambia de signo), y frsp(x·e). Con x ≤ 0 o NaN devuelve x. */
static f32 hsd_mtx_sqrtf(f32 x) {
    f64 e, t, h;
    int i;

    if (!(x > lbl_8027C168.v)) return x;
    e = PPC_FRSQRTE(x);
    for (i = 0; i < 3; i++) {
        t = e * e;
        h = lbl_8027C170.v * e;
        t = PPC_FMSUB(x, t, lbl_8027C178.v);
        if (!isnan(t)) t = -t;
        e = h * t;
    }
    return PPC_FRSP((f64)x * e);
}

/* ±π/2 según el signo de v (v ≥ 0; NaN → -π/2): atan2 con divisor 0 en el original */
static f32 hsd_mtx_half_pi(f32 v) { return v >= lbl_8027C168.v ? lbl_8027C184.v : lbl_8027C18C.v; }

void HSD_MtxGetRotation(const f32* m, void* rot) {
    const gf32* M = (const gf32*)m;
    gf32* r = (gf32*)rot;
    f32 sx, sy, sz, t, a, b;

    sx = PPC_FMULS(M[8].v, M[8].v) + (PPC_FMULS(M[0].v, M[0].v) + PPC_FMULS(M[4].v, M[4].v));
    sx = hsd_mtx_sqrtf(sx);
    if (sx < lbl_8027C180.v) goto zero;
    sy = PPC_FMULS(M[9].v, M[9].v) + (PPC_FMULS(M[1].v, M[1].v) + PPC_FMULS(M[5].v, M[5].v));
    sy = hsd_mtx_sqrtf(sy);
    if (sy < lbl_8027C180.v) goto zero;
    sz = PPC_FMULS(M[10].v, M[10].v) + (PPC_FMULS(M[2].v, M[2].v) + PPC_FMULS(M[6].v, M[6].v));
    sz = hsd_mtx_sqrtf(sz);
    if (sz < lbl_8027C180.v) goto zero;

    t = -M[8].v / sx;
    if (t >= lbl_8027C16C.v) {
        r[1].v = lbl_8027C184.v;
    } else if (t <= lbl_8027C188.v) {
        r[1].v = lbl_8027C18C.v;
    } else {
        r[1].v = PPC_FRSP(msl_asin(t));
    }
    if (PPC_FRSP(msl_cos(r[1].v)) >= lbl_8027C180.v) {
        b = M[10].v / sz;
        a = M[9].v / sy;
        r[0].v = (lbl_8027C168.v == b) ? hsd_mtx_half_pi(a) : PPC_FRSP(msl_atan2(a, b));
        b = M[0].v;
        a = M[4].v;
        r[2].v = (lbl_8027C168.v == b) ? hsd_mtx_half_pi(a) : PPC_FRSP(msl_atan2(a, b));
    } else {
        b = M[5].v;
        a = M[1].v;
        r[0].v = (lbl_8027C168.v == b) ? hsd_mtx_half_pi(a) : PPC_FRSP(msl_atan2(a, b));
        r[2].v = lbl_8027C168.v;
    }
    return;

zero:
    r[0].v = lbl_8027C168.v;
    r[1].v = lbl_8027C168.v;
    r[2].v = lbl_8027C168.v;
}

/* RKO (04/10/26 09:06) — T5.53: HSD_MtxGetTranslate (traslación = 4.ª columna) y HSD_MtxGetScale, desde el asm. La escala
 * sale por Gram-Schmidt de las columnas de m (cada una copiada a la pila en el orden del asm, después de escribir la
 * componente anterior de scale): x = 1/r con r = sqrtf(1/|c0|²) (sqrtf en línea de MSL) y c0 normalizada (·r); y igual
 * con c1 ortogonalizada respecto a c0; z = |c2 ortogonalizada| (sqrtf en línea, o PSVECMag si x es 0). Normas² ≤ 1e-10
 * (o NaN) dan 0 en esa componente. Con las tres, si (c0 · (c1 × c2)) < 0 (NaN no), las tres se multiplican por -1.0 en
 * doble y frsp. Los productos y restas de vectores son los callees del SDK (PSQUATDotProduct/PSQUATScale del DOL son el
 * PSVECDotProduct/PSVECScale de tp). La llaman genPosUpdate y fixGeneratorJObj (partículas), jobj3.c y robj2.c.
 * Validado con ppcdiff (--tu src/sysdolphin/baselib/mtx.c), también siguiendo los seis callees (--follow, con el C nuevo
 * de PSVECSquareMag) y con matrices de mantisa completa (--poke), que distinguen el orden de las ortogonalizaciones. */
extern const gf32 lbl_8027C190; /* 1e-10f */
extern const gf64 lbl_8027C198; /* 0.0 */
extern const gf64 lbl_8027C1A0; /* -1.0 */
f32 PSVECSquareMag(const void* v);
f32 PSVECMag(const void* v);
f32 PSQUATDotProduct(const void* va, const void* vb);
void PSQUATScale(const void* src, void* dst, f32 s);
void PSVECSubtract(const void* va, const void* vb, void* vd);
void PSVECCrossProduct(const void* va, const void* vb, void* vd);

void HSD_MtxGetTranslate(const f32* m, void* v) {
    const gf32* M = (const gf32*)m;
    gf32* d = (gf32*)v;

    d[0].v = M[3].v;
    d[1].v = M[7].v;
    d[2].v = M[11].v;
}

/* columna c de la matriz 3×4 a un vector de la pila */
static void hsd_mtx_col(const gf32* M, int c, gf32* v) {
    v[0].v = M[c].v;
    v[1].v = M[4 + c].v;
    v[2].v = M[8 + c].v;
}

/* v -= (a · v)·a, con tmp de por medio (PSQUATDotProduct, PSQUATScale y PSVECSubtract, como el asm) */
static void hsd_mtx_ortho(const gf32* a, gf32* v, gf32* tmp) {
    PSQUATScale((const void*)a, (void*)tmp, PSQUATDotProduct((const void*)a, (const void*)v));
    PSVECSubtract((const void*)v, (const void*)tmp, (void*)v);
}

void HSD_MtxGetScale(const f32* m, void* scale) {
    const gf32* M = (const gf32*)m;
    gf32* s = (gf32*)scale;
    gf32 v[3], w[3], u[3], tmp[3]; /* pila del asm: +0x40, +0x34, +0x28 y +0x1C */
    f32 sq, r;

    hsd_mtx_col(M, 0, v);
    sq = PSVECSquareMag((const void*)v);
    if (sq > lbl_8027C190.v) {
        r = hsd_mtx_sqrtf(lbl_8027C16C.v / sq);
        s[0].v = lbl_8027C16C.v / r;
        PSQUATScale((const void*)v, (void*)v, r);
        hsd_mtx_col(M, 1, w);
        hsd_mtx_ortho(v, w, tmp);
        sq = PSVECSquareMag((const void*)w);
        if (sq > lbl_8027C190.v) {
            r = hsd_mtx_sqrtf(lbl_8027C16C.v / sq);
            s[1].v = lbl_8027C16C.v / r;
            PSQUATScale((const void*)w, (void*)w, r);
            hsd_mtx_col(M, 2, u);
            hsd_mtx_ortho(w, u, tmp);
            hsd_mtx_ortho(v, u, tmp);
            sq = PSVECSquareMag((const void*)u);
            if (sq > lbl_8027C190.v) {
                s[2].v = hsd_mtx_sqrtf(sq);
                PSVECCrossProduct((const void*)w, (const void*)u, (void*)tmp);
                if (PSQUATDotProduct((const void*)v, (const void*)tmp) < lbl_8027C198.v) {
                    s[0].v = PPC_FRSP((f64)s[0].v * lbl_8027C1A0.v);
                    s[1].v = PPC_FRSP((f64)s[1].v * lbl_8027C1A0.v);
                    s[2].v = PPC_FRSP((f64)s[2].v * lbl_8027C1A0.v);
                }
            } else {
                s[2].v = lbl_8027C168.v;
            }
        } else {
            s[1].v = lbl_8027C168.v;
            hsd_mtx_col(M, 2, u);
            hsd_mtx_ortho(v, u, tmp);
            sq = PSVECSquareMag((const void*)u);
            s[2].v = sq > lbl_8027C190.v ? hsd_mtx_sqrtf(sq) : lbl_8027C168.v;
        }
    } else {
        s[0].v = lbl_8027C168.v;
        hsd_mtx_col(M, 1, w);
        sq = PSVECSquareMag((const void*)w);
        if (sq > lbl_8027C190.v) {
            r = hsd_mtx_sqrtf(lbl_8027C16C.v / sq);
            s[1].v = lbl_8027C16C.v / r;
            PSQUATScale((const void*)w, (void*)w, r);
            hsd_mtx_col(M, 2, u);
            hsd_mtx_ortho(w, u, tmp);
            s[2].v = PSVECMag((const void*)u);
        } else {
            s[1].v = lbl_8027C168.v;
            hsd_mtx_col(M, 2, u);
            s[2].v = PSVECMag((const void*)u);
        }
    }
}

/* RKO (09/10/26 20:12) — T5.57: HSD_MtxGetRotationMtx desde el asm. Base ortonormal de la rotación de m, sin escala ni
 * traslación: se normaliza la columna del eje a (PSVECNormalize en su sitio), luego la del eje b, y los otros dos ejes
 * salen de dos productos vectoriales de la base derecha (el tercero, y después b rehecho para que sea perpendicular a
 * a). Ejes como letras ('x'/'X', 'y'/'Y'; cualquier otra cosa, z), comparadas con signo (extsb): a = x → b z o (por
 * defecto) y; a = y → b x o z; a = z → b y o x. Escribe X, Y y Z en las columnas 0-2 de out y 0.0 en la traslación;
 * lee m entero (columna a columna, en el orden del asm) antes de escribir out. */
void PSVECNormalize(const void* vs, void* vd);
void HSD_MtxGetRotationMtx(const f32* m, f32* out, s32 a, s32 b);

void HSD_MtxGetRotationMtx(const f32* m, f32* out, s32 a, s32 b) {
    const gf32* M = (const gf32*)m;
    gf32* o = (gf32*)out;
    gf32 x[3], y[3], z[3]; /* pila del asm: +0x20, +0x14 y +0x8 */
    s8 fa = (s8)a, fb = (s8)b;

    if (fa == 'x' || fa == 'X') {
        hsd_mtx_col(M, 0, x);
        PSVECNormalize((const void*)x, (void*)x);
        if (fb == 'z' || fb == 'Z') {
            hsd_mtx_col(M, 2, z);
            PSVECNormalize((const void*)z, (void*)z);
            PSVECCrossProduct((const void*)z, (const void*)x, (void*)y);
            PSVECCrossProduct((const void*)x, (const void*)y, (void*)z);
        } else {
            hsd_mtx_col(M, 1, y);
            PSVECNormalize((const void*)y, (void*)y);
            PSVECCrossProduct((const void*)x, (const void*)y, (void*)z);
            PSVECCrossProduct((const void*)z, (const void*)x, (void*)y);
        }
    } else if (fa == 'y' || fa == 'Y') {
        hsd_mtx_col(M, 1, y);
        PSVECNormalize((const void*)y, (void*)y);
        if (fb == 'x' || fb == 'X') {
            hsd_mtx_col(M, 0, x);
            PSVECNormalize((const void*)x, (void*)x);
            PSVECCrossProduct((const void*)x, (const void*)y, (void*)z);
            PSVECCrossProduct((const void*)y, (const void*)z, (void*)x);
        } else {
            hsd_mtx_col(M, 2, z);
            PSVECNormalize((const void*)z, (void*)z);
            PSVECCrossProduct((const void*)y, (const void*)z, (void*)x);
            PSVECCrossProduct((const void*)x, (const void*)y, (void*)z);
        }
    } else {
        hsd_mtx_col(M, 2, z);
        PSVECNormalize((const void*)z, (void*)z);
        if (fb == 'y' || fb == 'Y') {
            hsd_mtx_col(M, 1, y);
            PSVECNormalize((const void*)y, (void*)y);
            PSVECCrossProduct((const void*)y, (const void*)z, (void*)x);
            PSVECCrossProduct((const void*)z, (const void*)x, (void*)y);
        } else {
            hsd_mtx_col(M, 0, x);
            PSVECNormalize((const void*)x, (void*)x);
            PSVECCrossProduct((const void*)z, (const void*)x, (void*)y);
            PSVECCrossProduct((const void*)y, (const void*)z, (void*)x);
        }
    }
    o[0].v = x[0].v;
    o[4].v = x[1].v;
    o[8].v = x[2].v;
    o[1].v = y[0].v;
    o[5].v = y[1].v;
    o[9].v = y[2].v;
    o[2].v = z[0].v;
    o[6].v = z[1].v;
    o[10].v = z[2].v;
    o[3].v = lbl_8027C168.v;
    o[7].v = lbl_8027C168.v;
    o[11].v = lbl_8027C168.v;
}
#endif
