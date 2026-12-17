/* RKO (27/09/26 12:58) — T5.28: trozo de sysdolphin/baselib/jobj.c (0x801BE4FC-0x801BF80C, G4NJDA; decomp propio): IK de dos huesos (resolveIKJoint1/2), preparar la matriz de un JObj (método make_mtx de su clase + IK/restricciones) y propagar la matriz sucia; callbacks de partículas/sonido. En el DOL, su asm original (recursión metida dentro por MWCC); en el port, C de HSD_JObjSetupMatrixSub y HSD_JObjSetMtxDirtySub. */
#include "sysdolphin/jobj.h"

EXTERN_C_BEGIN
void HSD_JObjSetupMatrixSub(HSD_JObj* jobj);
void HSD_JObjSetMtxDirtySub(HSD_JObj* jobj);
EXTERN_C_END

#if defined(__MWERKS__)
void HSD_JObjMtxIsDirty();
void HSD_MtxGetTranslate();
void HSD_RObjGetByType();
void HSD_RObjGetGlobalPosition();
void HSD_RObjUpdateAll();
void PSMTXMultVec();
void PSMTXRotAxisRad();
void PSQUATDotProduct();
void PSQUATScale();
void PSVECAdd();
void PSVECCrossProduct();
void PSVECNormalize();
void PSVECSubtract();
void __assert();
void acos();
extern u8 lbl_802058C8[];
extern u8 lbl_802058D4[];
extern u8 lbl_802058E0[];
extern u8 lbl_80276D10[7];
extern u8 lbl_80276D18[5];
extern u8 lbl_80276D20[7];
extern u8 lbl_80276D34[4];
extern u8 lbl_80276D38[5];
extern u8 lbl_802779A0[4];
extern u8 lbl_802779A4[4];
extern u8 lbl_802779A8[4];
extern const gf32 lbl_8027C030;
extern const gf32 lbl_8027C040;
extern const gf64 lbl_8027C048;
extern const gf32 lbl_8027C058;
extern const gf32 lbl_8027C05C;
extern const gf64 lbl_8027C060;
extern const gf32 lbl_8027C068;
extern const gf32 lbl_8027C06C;
extern const gf32 lbl_8027C070;
extern const gf32 lbl_8027C074;
void resolveIKJoint1();
void resolveIKJoint2();
void HSD_JObjSetDPtclCallback();
void HSD_JObjSetJSoundCallback();
void HSD_JObjSetPtclTargetCallback();

asm void resolveIKJoint1() {
    nofralloc
    stwu r1, -0x130(r1)
    mflr r0
    stw r0, 0x134(r1)
    stfd f31, 0x120(r1)
    psq_st f31, 0x128(r1), 0, 0
    stfd f30, 0x110(r1)
    psq_st f30, 0x118(r1), 0, 0
    stfd f29, 0x100(r1)
    psq_st f29, 0x108(r1), 0, 0
    stfd f28, 0xf0(r1)
    psq_st f28, 0xf8(r1), 0, 0
    stfd f27, 0xe0(r1)
    psq_st f27, 0xe8(r1), 0, 0
    stfd f26, 0xd0(r1)
    psq_st f26, 0xd8(r1), 0, 0
    stw r31, 0xcc(r1)
    stw r30, 0xc8(r1)
    stw r29, 0xc4(r1)
    stw r28, 0xc0(r1)
    lis r4, lbl_802058C8@ha
    mr r29, r3
    addi r5, r4, lbl_802058C8@l
    lfs f29, lbl_8027C030(r2)
    lwz r4, 0x0(r5)
    li r30, 0x0
    lwz r3, 0x4(r5)
    lwz r0, 0x8(r5)
    stw r4, 0x7c(r1)
    lwz r31, 0x10(r29)
    stw r3, 0x80(r1)
    stw r0, 0x84(r1)
    b lbl_801BE598
lbl_801BE57C:
    lwz r0, 0x14(r31)
    rlwinm r3, r0, 0, 9, 10
    subis r0, r3, 0x40
    cmplwi r0, 0x0
    bne lbl_801BE594
    b lbl_801BE5A4
lbl_801BE594:
    lwz r31, 0x8(r31)
lbl_801BE598:
    cmplwi r31, 0x0
    bne lbl_801BE57C
    li r31, 0x0
lbl_801BE5A4:
    lis r3, lbl_802058D4@ha
    addi r5, r3, lbl_802058D4@l
    lwz r4, 0x0(r5)
    lwz r3, 0x4(r5)
    lwz r0, 0x8(r5)
    stw r4, 0x70(r1)
    stw r3, 0x74(r1)
    stw r0, 0x78(r1)
    lwz r5, 0x74(r29)
    cmplwi r5, 0x0
    beq lbl_801BE5E8
    lwz r4, 0x0(r5)
    lwz r3, 0x4(r5)
    lwz r0, 0x8(r5)
    stw r4, 0x7c(r1)
    stw r3, 0x80(r1)
    stw r0, 0x84(r1)
lbl_801BE5E8:
    lwz r3, 0x80(r29)
    lis r4, 0x4000
    li r5, 0x0
    bl HSD_RObjGetByType
    mr. r28, r3
    bne lbl_801BE610
    la r3, lbl_80276D20(r13)
    li r4, 0x853
    la r5, lbl_80276D38(r13)
    bl __assert
lbl_801BE610:
    lfs f1, 0x8(r28)
    cmplwi r31, 0x0
    lfs f0, 0x7c(r1)
    lfs f26, 0xc(r28)
    fmuls f30, f1, f0
    beq lbl_801BE6D8
    lwz r3, 0x80(r31)
    lis r4, 0x4000
    li r5, 0x0
    bl HSD_RObjGetByType
    mr. r30, r3
    bne lbl_801BE650
    la r3, lbl_80276D20(r13)
    li r4, 0x85e
    la r5, lbl_80276D38(r13)
    bl __assert
lbl_801BE650:
    lfs f1, 0x8(r30)
    lfs f0, 0x2c(r31)
    lwz r0, 0x4(r30)
    fmuls f0, f1, f0
    lfs f1, 0x7c(r1)
    lwz r28, 0x10(r31)
    extrwi r30, r0, 1, 29
    fmuls f29, f1, f0
    b lbl_801BE690
lbl_801BE674:
    lwz r0, 0x14(r28)
    rlwinm r3, r0, 0, 9, 10
    subis r0, r3, 0x60
    cmplwi r0, 0x0
    bne lbl_801BE68C
    b lbl_801BE69C
lbl_801BE68C:
    lwz r28, 0x8(r28)
lbl_801BE690:
    cmplwi r28, 0x0
    bne lbl_801BE674
    li r28, 0x0
lbl_801BE69C:
    cmplwi r28, 0x0
    bne lbl_801BE6B4
    la r3, lbl_80276D20(r13)
    li r4, 0x824
    la r5, lbl_80276D34(r13)
    bl __assert
lbl_801BE6B4:
    lwz r3, 0x80(r28)
    lis r4, 0x1000
    li r5, 0x1
    bl HSD_RObjGetByType
    cmplwi r3, 0x0
    beq lbl_801BE6D0
    b lbl_801BE740
lbl_801BE6D0:
    li r28, 0x0
    b lbl_801BE740
lbl_801BE6D8:
    lwz r28, 0x10(r29)
    b lbl_801BE6FC
lbl_801BE6E0:
    lwz r0, 0x14(r28)
    rlwinm r3, r0, 0, 9, 10
    subis r0, r3, 0x60
    cmplwi r0, 0x0
    bne lbl_801BE6F8
    b lbl_801BE708
lbl_801BE6F8:
    lwz r28, 0x8(r28)
lbl_801BE6FC:
    cmplwi r28, 0x0
    bne lbl_801BE6E0
    li r28, 0x0
lbl_801BE708:
    cmplwi r28, 0x0
    bne lbl_801BE720
    la r3, lbl_80276D20(r13)
    li r4, 0x824
    la r5, lbl_80276D34(r13)
    bl __assert
lbl_801BE720:
    lwz r3, 0x80(r28)
    lis r4, 0x1000
    li r5, 0x1
    bl HSD_RObjGetByType
    cmplwi r3, 0x0
    beq lbl_801BE73C
    b lbl_801BE740
lbl_801BE73C:
    li r28, 0x0
lbl_801BE740:
    cmplwi r28, 0x0
    beq lbl_801BEC9C
    lwz r3, 0x80(r29)
    lis r4, 0x1000
    li r5, 0x3
    bl HSD_RObjGetByType
    cmplwi r3, 0x0
    bne lbl_801BE7E0
    cmplwi r29, 0x0
    beq lbl_801BE7E0
    lwz r3, 0x80(r29)
    cmplwi r3, 0x0
    beq lbl_801BE7E0
    lwz r5, 0x0(r29)
    mr r4, r29
    lwz r5, 0x50(r5)
    bl HSD_RObjUpdateAll
    cmplwi r29, 0x0
    bne lbl_801BE79C
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BE79C:
    lwz r4, 0x14(r29)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BE7B8
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BE7B8
    li r3, 0x1
lbl_801BE7B8:
    cmpwi r3, 0x0
    beq lbl_801BE7E0
    lwz r4, 0x0(r29)
    mr r3, r29
    lwz r12, 0x40(r4)
    mtctr r12
    bctrl
    lwz r0, 0x14(r29)
    rlwinm r0, r0, 0, 26, 24
    stw r0, 0x14(r29)
lbl_801BE7E0:
    lwz r3, 0xc(r29)
    cmplwi r3, 0x0
    beq lbl_801BE7F8
    addi r3, r3, 0x44
    addi r4, r1, 0x70
    bl HSD_MtxGetTranslate
lbl_801BE7F8:
    lwz r3, 0x80(r28)
    addi r5, r28, 0x38
    li r4, 0x1
    bl HSD_RObjGetGlobalPosition
    addi r3, r28, 0x38
    addi r4, r1, 0x70
    addi r5, r1, 0x58
    bl PSVECSubtract
    addi r3, r1, 0x58
    mr r4, r3
    bl PSQUATDotProduct
    fmr f31, f1
    lfs f0, lbl_8027C058(r2)
    fcmpo cr0, f31, f0
    ble lbl_801BEB1C
    lwz r6, 0x58(r1)
    addi r5, r1, 0x28
    lwz r3, 0x5c(r1)
    li r4, 0x3
    lwz r0, 0x60(r1)
    stw r6, 0x34(r1)
    stw r3, 0x38(r1)
    stw r0, 0x3c(r1)
    lwz r3, 0x80(r29)
    bl HSD_RObjGetGlobalPosition
    cmpwi r3, 0x0
    beq lbl_801BE8C4
    addi r3, r1, 0x28
    addi r4, r1, 0x70
    mr r5, r3
    bl PSVECSubtract
    lfs f0, lbl_8027C030(r2)
    fcmpu cr0, f0, f26
    beq lbl_801BE8A0
    fmr f1, f26
    addi r3, r1, 0x88
    addi r4, r1, 0x34
    bl PSMTXRotAxisRad
    addi r4, r1, 0x28
    addi r3, r1, 0x88
    mr r5, r4
    bl PSMTXMultVec
lbl_801BE8A0:
    addi r3, r1, 0x34
    addi r4, r1, 0x28
    addi r5, r1, 0x1c
    bl PSVECCrossProduct
    addi r3, r1, 0x1c
    addi r4, r1, 0x34
    addi r5, r1, 0x28
    bl PSVECCrossProduct
    b lbl_801BE8FC
lbl_801BE8C4:
    lfs f0, 0x4c(r29)
    addi r3, r1, 0x1c
    addi r4, r1, 0x34
    addi r5, r1, 0x28
    stfs f0, 0x1c(r1)
    lfs f0, 0x5c(r29)
    stfs f0, 0x20(r1)
    lfs f0, 0x6c(r29)
    stfs f0, 0x24(r1)
    bl PSVECCrossProduct
    addi r3, r1, 0x34
    addi r4, r1, 0x28
    addi r5, r1, 0x1c
    bl PSVECCrossProduct
lbl_801BE8FC:
    addi r3, r1, 0x1c
    mr r4, r3
    bl PSQUATDotProduct
    lfs f0, lbl_8027C05C(r2)
    lfs f2, lbl_8027C040(r2)
    fadds f1, f0, f1
    lfs f0, lbl_8027C030(r2)
    fdivs f1, f2, f1
    fcmpo cr0, f1, f0
    ble lbl_801BE970
    frsqrte f2, f1
    lfd f4, lbl_8027C048(r2)
    lfd f3, lbl_8027C060(r2)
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
lbl_801BE970:
    addi r3, r1, 0x1c
    addi r4, r1, 0x4c
    bl PSQUATScale
    addi r3, r1, 0x28
    mr r4, r3
    bl PSQUATDotProduct
    lfs f0, lbl_8027C05C(r2)
    lfs f2, lbl_8027C040(r2)
    fadds f1, f0, f1
    lfs f0, lbl_8027C030(r2)
    fdivs f1, f2, f1
    fcmpo cr0, f1, f0
    ble lbl_801BE9F0
    frsqrte f2, f1
    lfd f4, lbl_8027C048(r2)
    lfd f3, lbl_8027C060(r2)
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
lbl_801BE9F0:
    addi r3, r1, 0x28
    addi r4, r1, 0x40
    bl PSQUATScale
    fmuls f5, f30, f30
    lfs f3, lbl_8027C06C(r2)
    fmuls f28, f29, f29
    lfs f4, lbl_8027C068(r2)
    lfs f0, lbl_8027C030(r2)
    fsubs f1, f5, f28
    fadds f2, f5, f28
    fmuls f1, f1, f1
    fmsubs f2, f3, f2, f31
    fdivs f1, f1, f31
    fsubs f1, f2, f1
    fmuls f27, f4, f1
    fcmpo cr0, f27, f0
    bge lbl_801BEA38
    fmr f27, f0
lbl_801BEA38:
    fsubs f3, f5, f27
    lfs f1, lbl_8027C05C(r2)
    lfs f2, lbl_8027C040(r2)
    lfs f0, lbl_8027C030(r2)
    fdivs f5, f3, f31
    fadds f1, f1, f5
    fdivs f4, f2, f1
    fcmpo cr0, f4, f0
    ble lbl_801BEAA8
    frsqrte f1, f4
    lfd f3, lbl_8027C048(r2)
    lfd f2, lbl_8027C060(r2)
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f4, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f4, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f4, f0, f2
    fmul f0, f1, f0
    fmul f0, f4, f0
    frsp f0, f0
    stfs f0, 0x10(r1)
    lfs f4, 0x10(r1)
lbl_801BEAA8:
    lfs f0, lbl_8027C05C(r2)
    fmuls f1, f5, f4
    lfs f3, lbl_8027C040(r2)
    fadds f2, f0, f27
    lfs f0, lbl_8027C030(r2)
    fdivs f5, f3, f2
    fcmpo cr0, f5, f0
    ble lbl_801BEB14
    frsqrte f2, f5
    lfd f4, lbl_8027C048(r2)
    lfd f3, lbl_8027C060(r2)
    fmul f0, f2, f2
    fmul f2, f4, f2
    fnmsub f0, f5, f0, f3
    fmul f2, f2, f0
    fmul f0, f2, f2
    fmul f2, f4, f2
    fnmsub f0, f5, f0, f3
    fmul f2, f2, f0
    fmul f0, f2, f2
    fmul f2, f4, f2
    fnmsub f0, f5, f0, f3
    fmul f0, f2, f0
    fmul f0, f5, f0
    frsp f0, f0
    stfs f0, 0xc(r1)
    lfs f5, 0xc(r1)
lbl_801BEB14:
    fmuls f29, f27, f5
    b lbl_801BEB24
lbl_801BEB1C:
    lfs f1, lbl_8027C030(r2)
    fmr f29, f30
lbl_801BEB24:
    cmpwi r30, 0x0
    beq lbl_801BEB30
    fneg f29, f29
lbl_801BEB30:
    fsubs f0, f28, f27
    fcmpo cr0, f0, f31
    bge lbl_801BEB4C
    addi r3, r1, 0x58
    addi r4, r1, 0x64
    bl PSQUATScale
    b lbl_801BEB5C
lbl_801BEB4C:
    fneg f1, f1
    addi r3, r1, 0x58
    addi r4, r1, 0x64
    bl PSQUATScale
lbl_801BEB5C:
    fmr f1, f29
    addi r3, r1, 0x40
    addi r4, r1, 0x28
    bl PSQUATScale
    addi r3, r1, 0x64
    addi r4, r1, 0x28
    mr r5, r3
    bl PSVECAdd
    addi r3, r1, 0x64
    mr r4, r3
    bl PSQUATDotProduct
    lfs f0, lbl_8027C05C(r2)
    lfs f2, lbl_8027C040(r2)
    fadds f1, f0, f1
    lfs f0, lbl_8027C030(r2)
    fdivs f1, f2, f1
    fcmpo cr0, f1, f0
    ble lbl_801BEBF0
    frsqrte f2, f1
    lfd f4, lbl_8027C048(r2)
    lfd f3, lbl_8027C060(r2)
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
lbl_801BEBF0:
    addi r3, r1, 0x64
    mr r4, r3
    bl PSQUATScale
    lfs f0, 0x64(r1)
    addi r3, r1, 0x4c
    lfs f1, 0x7c(r1)
    addi r4, r1, 0x64
    addi r5, r1, 0x28
    fmuls f0, f0, f1
    stfs f0, 0x44(r29)
    lfs f0, 0x68(r1)
    fmuls f0, f0, f1
    stfs f0, 0x54(r29)
    lfs f0, 0x6c(r1)
    fmuls f0, f0, f1
    stfs f0, 0x64(r29)
    bl PSVECCrossProduct
    lfs f0, 0x28(r1)
    lfs f1, 0x80(r1)
    lfs f2, 0x84(r1)
    fmuls f0, f0, f1
    stfs f0, 0x48(r29)
    lfs f0, 0x2c(r1)
    fmuls f0, f0, f1
    stfs f0, 0x58(r29)
    lfs f0, 0x30(r1)
    fmuls f0, f0, f1
    stfs f0, 0x68(r29)
    lfs f0, 0x4c(r1)
    fmuls f0, f0, f2
    stfs f0, 0x4c(r29)
    lfs f0, 0x50(r1)
    fmuls f0, f0, f2
    stfs f0, 0x5c(r29)
    lfs f0, 0x54(r1)
    fmuls f0, f0, f2
    stfs f0, 0x6c(r29)
    lfs f0, 0x70(r1)
    stfs f0, 0x50(r29)
    lfs f0, 0x74(r1)
    stfs f0, 0x60(r29)
    lfs f0, 0x78(r1)
    stfs f0, 0x70(r29)
lbl_801BEC9C:
    psq_l f31, 0x128(r1), 0, 0
    lfd f31, 0x120(r1)
    psq_l f30, 0x118(r1), 0, 0
    lfd f30, 0x110(r1)
    psq_l f29, 0x108(r1), 0, 0
    lfd f29, 0x100(r1)
    psq_l f28, 0xf8(r1), 0, 0
    lfd f28, 0xf0(r1)
    psq_l f27, 0xe8(r1), 0, 0
    lfd f27, 0xe0(r1)
    psq_l f26, 0xd8(r1), 0, 0
    lfd f26, 0xd0(r1)
    lwz r31, 0xcc(r1)
    lwz r30, 0xc8(r1)
    lwz r29, 0xc4(r1)
    lwz r0, 0x134(r1)
    lwz r28, 0xc0(r1)
    mtlr r0
    addi r1, r1, 0x130
    blr
}

asm void resolveIKJoint2() {
    nofralloc
    stwu r1, -0xd0(r1)
    mflr r0
    stw r0, 0xd4(r1)
    stfd f31, 0xc0(r1)
    psq_st f31, 0xc8(r1), 0, 0
    addi r11, r1, 0xc0
    bl _savegpr_27
    lis r4, lbl_802058E0@ha
    mr r31, r3
    addi r5, r4, lbl_802058E0@l
    lfs f31, lbl_8027C040(r2)
    lwz r4, 0x0(r5)
    lwz r3, 0x4(r5)
    lwz r0, 0x8(r5)
    stw r4, 0x68(r1)
    lwz r29, 0x10(r31)
    stw r3, 0x6c(r1)
    stw r0, 0x70(r1)
    b lbl_801BED54
lbl_801BED38:
    lwz r0, 0x14(r29)
    rlwinm r3, r0, 0, 9, 10
    subis r0, r3, 0x60
    cmplwi r0, 0x0
    bne lbl_801BED50
    b lbl_801BED60
lbl_801BED50:
    lwz r29, 0x8(r29)
lbl_801BED54:
    cmplwi r29, 0x0
    bne lbl_801BED38
    li r29, 0x0
lbl_801BED60:
    cmplwi r29, 0x0
    bne lbl_801BED78
    la r3, lbl_80276D20(r13)
    li r4, 0x824
    la r5, lbl_80276D34(r13)
    bl __assert
lbl_801BED78:
    lwz r3, 0x80(r29)
    lis r4, 0x1000
    li r5, 0x1
    bl HSD_RObjGetByType
    cmplwi r3, 0x0
    beq lbl_801BED94
    b lbl_801BED98
lbl_801BED94:
    li r29, 0x0
lbl_801BED98:
    cmplwi r29, 0x0
    beq lbl_801BF228
    lwz r6, 0xc(r31)
    cmplwi r6, 0x0
    bne lbl_801BEDB0
    b lbl_801BF228
lbl_801BEDB0:
    lwz r5, 0x74(r31)
    cmplwi r5, 0x0
    beq lbl_801BEDD4
    lwz r4, 0x0(r5)
    lwz r3, 0x4(r5)
    lwz r0, 0x8(r5)
    stw r4, 0x68(r1)
    stw r3, 0x6c(r1)
    stw r0, 0x70(r1)
lbl_801BEDD4:
    lfs f0, 0x50(r6)
    addi r3, r1, 0x44
    mr r4, r3
    stfs f0, 0x50(r1)
    lfs f0, 0x60(r6)
    stfs f0, 0x54(r1)
    lfs f0, 0x70(r6)
    stfs f0, 0x58(r1)
    lwz r5, 0xc(r31)
    lfs f0, 0x44(r5)
    stfs f0, 0x44(r1)
    lfs f0, 0x54(r5)
    stfs f0, 0x48(r1)
    lfs f0, 0x64(r5)
    stfs f0, 0x4c(r1)
    bl PSQUATDotProduct
    lfs f0, lbl_8027C05C(r2)
    lfs f2, lbl_8027C040(r2)
    fadds f1, f0, f1
    lfs f0, lbl_8027C030(r2)
    fdivs f1, f2, f1
    fcmpo cr0, f1, f0
    ble lbl_801BEE7C
    frsqrte f2, f1
    lfd f4, lbl_8027C048(r2)
    lfd f3, lbl_8027C060(r2)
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
lbl_801BEE7C:
    addi r3, r1, 0x44
    mr r4, r3
    bl PSQUATScale
    lwz r4, 0xc(r31)
    lwz r3, 0x74(r4)
    cmplwi r3, 0x0
    beq lbl_801BEE9C
    lfs f31, 0x0(r3)
lbl_801BEE9C:
    lwz r3, 0x80(r4)
    lis r4, 0x4000
    li r5, 0x0
    bl HSD_RObjGetByType
    mr. r28, r3
    bne lbl_801BEEC4
    la r3, lbl_80276D20(r13)
    li r4, 0x8fc
    la r5, lbl_80276D38(r13)
    bl __assert
lbl_801BEEC4:
    lfs f0, 0x8(r28)
    addi r3, r1, 0x44
    mr r4, r3
    fmuls f1, f0, f31
    bl PSQUATScale
    addi r3, r1, 0x50
    addi r4, r1, 0x44
    addi r5, r1, 0x5c
    bl PSVECAdd
    addi r3, r29, 0x38
    addi r4, r1, 0x5c
    addi r5, r1, 0x44
    bl PSVECSubtract
    addi r3, r1, 0x44
    mr r4, r3
    bl PSQUATDotProduct
    lfs f0, lbl_8027C05C(r2)
    lfs f2, lbl_8027C040(r2)
    fadds f1, f0, f1
    lfs f0, lbl_8027C030(r2)
    fdivs f1, f2, f1
    fcmpo cr0, f1, f0
    ble lbl_801BEF6C
    frsqrte f2, f1
    lfd f4, lbl_8027C048(r2)
    lfd f3, lbl_8027C060(r2)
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
lbl_801BEF6C:
    addi r3, r1, 0x44
    mr r4, r3
    bl PSQUATScale
    lwz r3, 0x80(r31)
    lis r4, 0x2000
    li r5, 0x5
    bl HSD_RObjGetByType
    mr r28, r3
    lwz r3, 0x80(r31)
    lis r4, 0x2000
    li r5, 0x6
    bl HSD_RObjGetByType
    cmplwi r28, 0x0
    mr r29, r3
    bne lbl_801BEFB0
    cmplwi r29, 0x0
    beq lbl_801BF0DC
lbl_801BEFB0:
    lwz r3, 0x80(r31)
    li r27, 0x0
    lis r4, 0x4000
    li r5, 0x0
    bl HSD_RObjGetByType
    mr. r30, r3
    bne lbl_801BEFDC
    la r3, lbl_80276D20(r13)
    li r4, 0x91e
    la r5, lbl_80276D38(r13)
    bl __assert
lbl_801BEFDC:
    lwz r5, 0xc(r31)
    addi r3, r1, 0x20
    lwz r0, 0x4(r30)
    mr r4, r3
    lfs f0, 0x44(r5)
    extrwi r30, r0, 1, 29
    stfs f0, 0x20(r1)
    lfs f0, 0x54(r5)
    stfs f0, 0x24(r1)
    lfs f0, 0x64(r5)
    stfs f0, 0x28(r1)
    bl PSVECNormalize
    addi r3, r1, 0x20
    addi r4, r1, 0x44
    bl PSQUATDotProduct
    lfs f0, lbl_8027C040(r2)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_801BF030
    lfs f0, lbl_8027C030(r2)
    b lbl_801BF050
lbl_801BF030:
    lfs f0, lbl_8027C070(r2)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_801BF048
    lfs f0, lbl_8027C074(r2)
    b lbl_801BF050
lbl_801BF048:
    bl acos
    frsp f0, f1
lbl_801BF050:
    fmr f1, f0
    cmpwi r30, 0x0
    bne lbl_801BF060
    fneg f1, f0
lbl_801BF060:
    cmplwi r28, 0x0
    beq lbl_801BF080
    lfs f0, 0x8(r28)
    fcmpo cr0, f1, f0
    bge lbl_801BF080
    fmr f1, f0
    li r27, 0x1
    b lbl_801BF09C
lbl_801BF080:
    cmplwi r29, 0x0
    beq lbl_801BF09C
    lfs f0, 0x8(r29)
    fcmpo cr0, f0, f1
    bge lbl_801BF09C
    fmr f1, f0
    li r27, 0x1
lbl_801BF09C:
    cmpwi r27, 0x0
    beq lbl_801BF0DC
    lwz r5, 0xc(r31)
    addi r3, r1, 0x74
    addi r4, r1, 0x14
    lfs f0, 0x4c(r5)
    stfs f0, 0x14(r1)
    lfs f0, 0x5c(r5)
    stfs f0, 0x18(r1)
    lfs f0, 0x6c(r5)
    stfs f0, 0x1c(r1)
    bl PSMTXRotAxisRad
    addi r3, r1, 0x74
    addi r4, r1, 0x20
    addi r5, r1, 0x44
    bl PSMTXMultVec
lbl_801BF0DC:
    lwz r6, 0xc(r31)
    addi r3, r1, 0x2c
    addi r4, r1, 0x44
    addi r5, r1, 0x38
    lfs f0, 0x4c(r6)
    stfs f0, 0x2c(r1)
    lfs f0, 0x5c(r6)
    stfs f0, 0x30(r1)
    lfs f0, 0x6c(r6)
    stfs f0, 0x34(r1)
    bl PSVECCrossProduct
    addi r3, r1, 0x38
    mr r4, r3
    bl PSQUATDotProduct
    lfs f0, lbl_8027C05C(r2)
    lfs f2, lbl_8027C040(r2)
    fadds f1, f0, f1
    lfs f0, lbl_8027C030(r2)
    fdivs f1, f2, f1
    fcmpo cr0, f1, f0
    ble lbl_801BF17C
    frsqrte f2, f1
    lfd f4, lbl_8027C048(r2)
    lfd f3, lbl_8027C060(r2)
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
lbl_801BF17C:
    addi r3, r1, 0x38
    mr r4, r3
    bl PSQUATScale
    addi r3, r1, 0x44
    addi r4, r1, 0x38
    addi r5, r1, 0x2c
    bl PSVECCrossProduct
    lfs f0, 0x44(r1)
    lfs f1, 0x68(r1)
    lfs f2, 0x6c(r1)
    fmuls f0, f0, f1
    lfs f3, 0x70(r1)
    stfs f0, 0x44(r31)
    lfs f0, 0x48(r1)
    fmuls f0, f0, f1
    stfs f0, 0x54(r31)
    lfs f0, 0x4c(r1)
    fmuls f0, f0, f1
    stfs f0, 0x64(r31)
    lfs f0, 0x38(r1)
    fmuls f0, f0, f2
    stfs f0, 0x48(r31)
    lfs f0, 0x3c(r1)
    fmuls f0, f0, f2
    stfs f0, 0x58(r31)
    lfs f0, 0x40(r1)
    fmuls f0, f0, f2
    stfs f0, 0x68(r31)
    lfs f0, 0x2c(r1)
    fmuls f0, f0, f3
    stfs f0, 0x4c(r31)
    lfs f0, 0x30(r1)
    fmuls f0, f0, f3
    stfs f0, 0x5c(r31)
    lfs f0, 0x34(r1)
    fmuls f0, f0, f3
    stfs f0, 0x6c(r31)
    lfs f0, 0x5c(r1)
    stfs f0, 0x50(r31)
    lfs f0, 0x60(r1)
    stfs f0, 0x60(r31)
    lfs f0, 0x64(r1)
    stfs f0, 0x70(r31)
lbl_801BF228:
    psq_l f31, 0xc8(r1), 0, 0
    addi r11, r1, 0xc0
    lfd f31, 0xc0(r1)
    bl _restgpr_27
    lwz r0, 0xd4(r1)
    mtlr r0
    addi r1, r1, 0xd0
    blr
}

asm void HSD_JObjSetupMatrixSub(HSD_JObj* jobj) {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stw r31, 0x3c(r1)
    stw r30, 0x38(r1)
    stw r29, 0x34(r1)
    mr r31, r3
    lwz r4, 0x0(r3)
    lwz r12, 0x40(r4)
    mtctr r12
    bctrl
    lwz r0, 0x14(r31)
    rlwinm r0, r0, 0, 26, 24
    stw r0, 0x14(r31)
    lwz r3, 0x14(r31)
    rlwinm. r0, r3, 0, 8, 8
    bne lbl_801BF49C
    rlwinm r3, r3, 0, 9, 10
    lis r0, 0x40
    cmpw r3, r0
    beq lbl_801BF2D4
    bge lbl_801BF2B8
    lis r0, 0x20
    cmpw r3, r0
    beq lbl_801BF2C8
    b lbl_801BF408
lbl_801BF2B8:
    lis r0, 0x60
    cmpw r3, r0
    beq lbl_801BF2E0
    b lbl_801BF408
lbl_801BF2C8:
    mr r3, r31
    bl resolveIKJoint1
    b lbl_801BF490
lbl_801BF2D4:
    mr r3, r31
    bl resolveIKJoint2
    b lbl_801BF490
lbl_801BF2E0:
    lwz r29, 0xc(r31)
    lfs f31, lbl_8027C040(r2)
    cmplwi r29, 0x0
    beq lbl_801BF490
    lwz r3, 0x80(r29)
    lis r4, 0x4000
    li r5, 0x0
    bl HSD_RObjGetByType
    mr. r30, r3
    beq lbl_801BF490
    lfs f0, 0x50(r29)
    addi r3, r1, 0xc
    mr r4, r3
    stfs f0, 0x18(r1)
    lfs f0, 0x60(r29)
    stfs f0, 0x1c(r1)
    lfs f0, 0x70(r29)
    stfs f0, 0x20(r1)
    lfs f0, 0x44(r29)
    stfs f0, 0xc(r1)
    lfs f0, 0x54(r29)
    stfs f0, 0x10(r1)
    lfs f0, 0x64(r29)
    stfs f0, 0x14(r1)
    bl PSQUATDotProduct
    lfs f0, lbl_8027C05C(r2)
    lfs f2, lbl_8027C040(r2)
    fadds f1, f0, f1
    lfs f0, lbl_8027C030(r2)
    fdivs f1, f2, f1
    fcmpo cr0, f1, f0
    ble lbl_801BF3AC
    frsqrte f2, f1
    lfd f4, lbl_8027C048(r2)
    lfd f3, lbl_8027C060(r2)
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
lbl_801BF3AC:
    addi r3, r1, 0xc
    mr r4, r3
    bl PSQUATScale
    lwz r3, 0x74(r29)
    cmplwi r3, 0x0
    beq lbl_801BF3C8
    lfs f31, 0x0(r3)
lbl_801BF3C8:
    lfs f0, 0x8(r30)
    addi r3, r1, 0xc
    mr r4, r3
    fmuls f1, f0, f31
    bl PSQUATScale
    addi r3, r1, 0x18
    addi r4, r1, 0xc
    addi r5, r1, 0x24
    bl PSVECAdd
    lfs f0, 0x24(r1)
    stfs f0, 0x50(r31)
    lfs f0, 0x28(r1)
    stfs f0, 0x60(r31)
    lfs f0, 0x2c(r1)
    stfs f0, 0x70(r31)
    b lbl_801BF490
lbl_801BF408:
    lwz r3, 0x80(r31)
    cmplwi r3, 0x0
    beq lbl_801BF490
    cmplwi r31, 0x0
    beq lbl_801BF490
    cmplwi r3, 0x0
    beq lbl_801BF490
    lwz r5, 0x0(r31)
    mr r4, r31
    lwz r5, 0x50(r5)
    bl HSD_RObjUpdateAll
    cmplwi r31, 0x0
    bne lbl_801BF44C
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BF44C:
    lwz r4, 0x14(r31)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BF468
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BF468
    li r3, 0x1
lbl_801BF468:
    cmpwi r3, 0x0
    beq lbl_801BF490
    lwz r4, 0x0(r31)
    mr r3, r31
    lwz r12, 0x40(r4)
    mtctr r12
    bctrl
    lwz r0, 0x14(r31)
    rlwinm r0, r0, 0, 26, 24
    stw r0, 0x14(r31)
lbl_801BF490:
    lwz r0, 0x14(r31)
    rlwinm r0, r0, 0, 26, 24
    stw r0, 0x14(r31)
lbl_801BF49C:
    psq_l f31, 0x48(r1), 0, 0
    lwz r0, 0x54(r1)
    lfd f31, 0x40(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    lwz r29, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void HSD_JObjSetMtxDirtySub(HSD_JObj* jobj) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x30
    bl _savegpr_25
    lwz r0, 0x14(r3)
    ori r0, r0, 0x40
    stw r0, 0x14(r3)
    lwz r0, 0x14(r3)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BF7DC
    lwz r27, 0x10(r3)
    b lbl_801BF7D4
lbl_801BF4F4:
    lwz r0, 0x14(r27)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_801BF7D0
    cmplwi r27, 0x0
    bne lbl_801BF518
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BF518:
    lwz r4, 0x14(r27)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BF534
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BF534
    li r3, 0x1
lbl_801BF534:
    cmpwi r3, 0x0
    bne lbl_801BF7D0
    lwz r0, 0x14(r27)
    ori r0, r0, 0x40
    stw r0, 0x14(r27)
    lwz r0, 0x14(r27)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BF7D0
    lwz r31, 0x10(r27)
    b lbl_801BF7C8
lbl_801BF55C:
    lwz r0, 0x14(r31)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_801BF7C4
    cmplwi r31, 0x0
    bne lbl_801BF580
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BF580:
    lwz r4, 0x14(r31)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BF59C
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BF59C
    li r3, 0x1
lbl_801BF59C:
    cmpwi r3, 0x0
    bne lbl_801BF7C4
    lwz r0, 0x14(r31)
    ori r0, r0, 0x40
    stw r0, 0x14(r31)
    lwz r0, 0x14(r31)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BF7C4
    lwz r30, 0x10(r31)
    b lbl_801BF7BC
lbl_801BF5C4:
    lwz r0, 0x14(r30)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_801BF7B8
    cmplwi r30, 0x0
    bne lbl_801BF5E8
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BF5E8:
    lwz r4, 0x14(r30)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BF604
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BF604
    li r3, 0x1
lbl_801BF604:
    cmpwi r3, 0x0
    bne lbl_801BF7B8
    lwz r0, 0x14(r30)
    ori r0, r0, 0x40
    stw r0, 0x14(r30)
    lwz r0, 0x14(r30)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BF7B8
    lwz r29, 0x10(r30)
    b lbl_801BF7B0
lbl_801BF62C:
    lwz r0, 0x14(r29)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_801BF7AC
    cmplwi r29, 0x0
    bne lbl_801BF650
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BF650:
    lwz r4, 0x14(r29)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BF66C
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BF66C
    li r3, 0x1
lbl_801BF66C:
    cmpwi r3, 0x0
    bne lbl_801BF7AC
    lwz r0, 0x14(r29)
    ori r0, r0, 0x40
    stw r0, 0x14(r29)
    lwz r0, 0x14(r29)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BF7AC
    lwz r28, 0x10(r29)
    b lbl_801BF7A4
lbl_801BF694:
    lwz r0, 0x14(r28)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_801BF7A0
    cmplwi r28, 0x0
    bne lbl_801BF6B8
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BF6B8:
    lwz r4, 0x14(r28)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BF6D4
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BF6D4
    li r3, 0x1
lbl_801BF6D4:
    cmpwi r3, 0x0
    bne lbl_801BF7A0
    lwz r0, 0x14(r28)
    ori r0, r0, 0x40
    stw r0, 0x14(r28)
    lwz r0, 0x14(r28)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BF7A0
    lwz r26, 0x10(r28)
    b lbl_801BF798
lbl_801BF6FC:
    lwz r0, 0x14(r26)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_801BF794
    cmplwi r26, 0x0
    bne lbl_801BF720
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BF720:
    lwz r4, 0x14(r26)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BF73C
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BF73C
    li r3, 0x1
lbl_801BF73C:
    cmpwi r3, 0x0
    bne lbl_801BF794
    lwz r0, 0x14(r26)
    ori r0, r0, 0x40
    stw r0, 0x14(r26)
    lwz r0, 0x14(r26)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BF794
    lwz r25, 0x10(r26)
    b lbl_801BF78C
lbl_801BF764:
    lwz r0, 0x14(r25)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_801BF788
    mr r3, r25
    bl HSD_JObjMtxIsDirty
    cmpwi r3, 0x0
    bne lbl_801BF788
    mr r3, r25
    bl HSD_JObjSetMtxDirtySub
lbl_801BF788:
    lwz r25, 0x8(r25)
lbl_801BF78C:
    cmplwi r25, 0x0
    bne lbl_801BF764
lbl_801BF794:
    lwz r26, 0x8(r26)
lbl_801BF798:
    cmplwi r26, 0x0
    bne lbl_801BF6FC
lbl_801BF7A0:
    lwz r28, 0x8(r28)
lbl_801BF7A4:
    cmplwi r28, 0x0
    bne lbl_801BF694
lbl_801BF7AC:
    lwz r29, 0x8(r29)
lbl_801BF7B0:
    cmplwi r29, 0x0
    bne lbl_801BF62C
lbl_801BF7B8:
    lwz r30, 0x8(r30)
lbl_801BF7BC:
    cmplwi r30, 0x0
    bne lbl_801BF5C4
lbl_801BF7C4:
    lwz r31, 0x8(r31)
lbl_801BF7C8:
    cmplwi r31, 0x0
    bne lbl_801BF55C
lbl_801BF7D0:
    lwz r27, 0x8(r27)
lbl_801BF7D4:
    cmplwi r27, 0x0
    bne lbl_801BF4F4
lbl_801BF7DC:
    addi r11, r1, 0x30
    bl _restgpr_25
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void HSD_JObjSetDPtclCallback() {
    nofralloc
    stw r3, lbl_802779A0(r13)
    blr
}

asm void HSD_JObjSetJSoundCallback() {
    nofralloc
    stw r3, lbl_802779A4(r13)
    blr
}

asm void HSD_JObjSetPtclTargetCallback() {
    nofralloc
    stw r3, lbl_802779A8(r13)
    blr
}

#else
#include <stdio.h>
void HSD_RObjUpdateAll(void* robj, HSD_JObj* jobj, gmem_u32 update);
void resolveIKJoint1(HSD_JObj* jobj);
void resolveIKJoint2(HSD_JObj* jobj);
void seq_hsd_unimpl(const char* what);
#define JOBJ_MTX_DIRTY(j) (!((j)->flags & 0x800000) && ((j)->flags & 0x40))
typedef void (*JObjFn)(HSD_JObj* jobj);

/* RKO (04/11/26 19:15) — T5.80 (P4): C del port de la IK de dos huesos (resolveIKJoint1, resolveIKJoint2) y del efector de
 * HSD_JObjSetupMatrixSub (flags & 0x600000 = 0x600000), desde el asm. Cadena de IK: el JObj del hueso 1 (0x200000) tiene un
 * hijo hueso 2 (0x400000) con un hijo efector (0x600000); si no hay hueso 2, el efector cuelga del hueso 1. Cada hueso
 * lleva una RObj de tipo 0x40000000 (subtipo 0) con su largo en +8, el giro del plano en +0xC y en los flags (+4) el bit
 * 0x4 de «doblar al revés»; el efector, una de tipo 0x10000000 subtipo 1 (su posición global), y el hueso 1, opcional,
 * la de subtipo 3 (el polo: punto hacia el que se dobla). Límites de giro del hueso 2: tipo 0x20000000 subtipos 5 y 6.
 * Las raíces de MSL (sqrtf en línea: frsqrte + 3 pasos de Newton en doble) y las normalizaciones de HSD
 * (√(1 / (1e-10 + v·v))) en ayudantes; los + − × ÷ con ppcfp.h en el orden de operandos del asm. */
#include <string.h>
#include "guest/ppcfp.h"
#include "sysdolphin/robj.h"

extern const gf32 lbl_8027C030;   /* 0.0 */
extern const gf32 lbl_8027C040;   /* 1.0 */
extern const gf64 lbl_8027C048;   /* 0.5 */
extern const gf32 lbl_8027C058;   /* 1e-8: distancia² mínima al efector */
extern const gf32 lbl_8027C05C;   /* 1e-10 */
extern const gf64 lbl_8027C060;   /* 3.0 */
extern const gf32 lbl_8027C068;   /* 0.25 */
extern const gf32 lbl_8027C06C;   /* 2.0 */
extern const gf32 lbl_8027C070;   /* -1.0 */
extern const gf32 lbl_8027C074;   /* π */
extern u8 lbl_802058C8[];         /* .rodata: (1, 1, 1) */
extern u8 lbl_802058D4[];         /* .rodata: (0, 0, 0) */
extern u8 lbl_802058E0[];         /* .rodata: (1, 1, 1) */
extern char lbl_80276D10[];       /* "jobj.h" */
extern char lbl_80276D18[];       /* "jobj" */
extern char lbl_80276D20[];       /* "jobj.c" */
extern char lbl_80276D34[];       /* "eff" */
extern char lbl_80276D38[];       /* "robj" */
void __assert(char* file, int line, char* cond);
void HSD_MtxGetTranslate(const f32* m, void* v);
s32 HSD_RObjGetGlobalPosition(void* robj, u32 cnst, HSD_Vec3* pos);
f32 PSQUATDotProduct(const void* a, const void* b); /* en el DOL, el producto escalar de 3 componentes */
void PSQUATScale(const void* src, void* dst, f32 s); /* en el DOL, PSVECScale */
void PSVECAdd(const void* a, const void* b, void* d);
void PSVECSubtract(const void* a, const void* b, void* d);
void PSVECCrossProduct(const void* a, const void* b, void* d);
void PSVECNormalize(const void* s, void* d);
void PSMTXRotAxisRad(f32* m, const void* axis, f32 rad);
void PSMTXMultVec(const f32* m, const void* src, void* dst);
f64 msl_acos(f64 x);

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wscalar-storage-order" /* vectores gf32 de la pila a funciones que los leen en BE */

/* sqrtf en línea de MSL (fnmsub: el NaN no cambia de signo) */
static f32 ik_sqrtf(f32 x) {
    if (x > lbl_8027C030.v) {
        f64 half = lbl_8027C048.v, three = lbl_8027C060.v;
        f64 r = PPC_FRSQRTE(x), t;
        int k;

        for (k = 0; k < 3; k++) {
            t = r * r;
            r = half * r;
            t = PPC_FMSUB(x, t, three);
            t = isnan(t) ? t : -t;
            r = r * t;
        }
        return PPC_FRSP(x * r);
    }
    return x;
}

/* 1 / |v| de HSD a partir de v·v: √(1 / (1e-10 + v·v)) (fadds con frA = 1e-10, fdivs con frA = 1) */
static f32 ik_rnorm(f32 dot) {
    return ik_sqrtf(PPC_FDIVS(lbl_8027C040.v, PPC_FADDS(lbl_8027C05C.v, dot)));
}

/* primer hijo efector (flags & 0x600000 = 0x600000) con su RObj de posición (0x10000000, subtipo 1); NULL si no la tiene.
 * Sin efector, el aserto «eff» de jobj.c 0x824 (en la consola no vuelve; el asm lee después eff->robj de NULL). */
static HSD_JObj* ik_effector(HSD_JObj* parent) {
    HSD_JObj* e;

    for (e = DP(HSD_JObj, parent->child); e != NULL; e = DP(HSD_JObj, e->next)) {
        if ((e->flags & 0x600000) == 0x600000) break;
    }
    if (e == NULL) __assert(lbl_80276D20, 0x824, lbl_80276D34);
    if (HSD_RObjGetByType(DP(void, e->robj), 0x10000000, 1) == NULL) return NULL;
    return e;
}

/* columna k de la matriz de un JObj (+0x44, 3×4) en un vector de la pila (lfs/stfs) */
static void ik_col(HSD_JObj* j, int k, gf32* v) {
    v[0].v = j->mtx[k];
    v[1].v = j->mtx[4 + k];
    v[2].v = j->mtx[8 + k];
}

/* hueso 1: lo orienta para que el hueso 2 (o el extremo, sin hueso 2) llegue al efector. pos = traslación del padre (0
 * sin padre); d = efector − pos; con d·d > 1e-8 (NaN no) se arma la base del plano de giro: up hacia el polo (RObj
 * 0x10000000 subtipo 3 del hueso, girado `angle` alrededor de d si angle ≠ 0) o, sin polo, desde el eje z del propio
 * JObj; z = d × up normalizado e y = up normalizado; ley de los cosenos con l1 = largo · escala.x y l2 = largo2 ·
 * escala2.x · escala.x: h² = máx(0, ((2(l1² + l2²) − d²) − (l1² − l2²)² / d²) / 4), a = (l1² − h²) / d² · √(1 / (1e-10 +
 * (l1² − h²) / d²)) y la dirección del hueso es normalize(±a·d + ±h·y) (+a si l2² − h² < d²; el signo de h, el bit 0x4 de
 * la RObj del hueso 2). La matriz: x = dirección · escala.x, y = (z × x) ·
 * escala.y, z = z · escala.z, traslación = pos. Sin efector (o sin su RObj) no hace nada. Antes de calcular, si no hay
 * polo, actualiza las restricciones del JObj (HSD_RObjUpdateAll) y rehace su matriz si quedó sucia.
 * Con d·d ≤ 1e-8 (o NaN) el asm usa h = l1 y a = 0, y además lee sin iniciar f27/f28 (del llamador: h² y l2²) y los ejes
 * y y z de la pila: el port toma 0 para los cuatro (lo que ve ppcdiff, que arranca los no volátiles y la pila a 0). */
void resolveIKJoint1(HSD_JObj* jobj) {
    HSD_JObj* j2;
    HSD_JObj* eff;
    void* robj;
    gf32 scl[3], pos[3], d[3], dn[3], up[3], side[3], yax[3], zax[3], v[3];
    gf32 m[12];
    f32 l1, l2 = lbl_8027C030.v, angle, dsq, l1sq, l2sq, h2, a, h;
    int flip = 0;

    memcpy(scl, lbl_802058C8, 12);   /* lwz/stw: copia de bits */
    for (j2 = DP(HSD_JObj, jobj->child); j2 != NULL; j2 = DP(HSD_JObj, j2->next)) {
        if ((j2->flags & 0x600000) == 0x400000) break;
    }
    memcpy(pos, lbl_802058D4, 12);
    if (jobj->scl != 0) memcpy(scl, DP(void, jobj->scl), 12);
    robj = HSD_RObjGetByType(DP(void, jobj->robj), 0x40000000, 0);
    if (robj == NULL) __assert(lbl_80276D20, 0x853, lbl_80276D38);
    l1 = PPC_FMULS(ROBJ_F32(robj, 0), scl[0].v);
    angle = ROBJ_F32(robj, 4);
    if (j2 != NULL) {
        void* r2 = HSD_RObjGetByType(DP(void, j2->robj), 0x40000000, 0);

        if (r2 == NULL) __assert(lbl_80276D20, 0x85E, lbl_80276D38);
        flip = (((HSD_RObj*)r2)->flags >> 2) & 1;
        l2 = PPC_FMULS(scl[0].v, PPC_FMULS(ROBJ_F32(r2, 0), j2->scale.x));
        eff = ik_effector(j2);
    } else {
        eff = ik_effector(jobj);
    }
    if (eff == NULL) return;
    if (HSD_RObjGetByType(DP(void, jobj->robj), 0x10000000, 3) == NULL && jobj->robj != 0) {
        HSD_RObjUpdateAll(DP(void, jobj->robj), jobj, HSD_OBJ_INFO(jobj)->m50);
        if (JOBJ_MTX_DIRTY(jobj)) {
            GFNCALL(JObjFn, HSD_OBJ_INFO(jobj)->m40)(jobj);
            jobj->flags &= ~0x40;
        }
    }
    if (jobj->parent != 0) HSD_MtxGetTranslate((const f32*)((u8*)DP(HSD_JObj, jobj->parent) + 0x44), pos);
    HSD_RObjGetGlobalPosition(DP(void, eff->robj), 1, &eff->translate);
    PSVECSubtract(&eff->translate, pos, d);
    dsq = PSQUATDotProduct(d, d);
    memset(yax, 0, sizeof yax);   /* sin escribir en el asm con d·d ≤ 1e-8 (ver arriba) */
    memset(zax, 0, sizeof zax);
    h2 = lbl_8027C030.v;
    l2sq = lbl_8027C030.v;
    if (dsq > lbl_8027C058.v) {
        f32 a2;

        memcpy(dn, d, 12);
        if (HSD_RObjGetGlobalPosition(DP(void, jobj->robj), 3, (HSD_Vec3*)(void*)up) != 0) {
            PSVECSubtract(up, pos, up);
            if (lbl_8027C030.v != angle) {   /* fcmpu + beq: con NaN también gira */
                PSMTXRotAxisRad((f32*)(void*)m, dn, angle);
                PSMTXMultVec((f32*)(void*)m, up, up);
            }
            PSVECCrossProduct(dn, up, side);
            PSVECCrossProduct(side, dn, up);
        } else {
            ik_col(jobj, 2, side);
            PSVECCrossProduct(side, dn, up);
            PSVECCrossProduct(dn, up, side);
        }
        PSQUATScale(side, zax, ik_rnorm(PSQUATDotProduct(side, side)));
        PSQUATScale(up, yax, ik_rnorm(PSQUATDotProduct(up, up)));
        l1sq = PPC_FMULS(l1, l1);
        l2sq = PPC_FMULS(l2, l2);
        h2 = PPC_FMULS(lbl_8027C068.v,
                       PPC_FSUBS(PPC_FMSUBS(lbl_8027C06C.v, PPC_FADDS(l1sq, l2sq), dsq),
                                 PPC_FDIVS(PPC_FMULS(PPC_FSUBS(l1sq, l2sq), PPC_FSUBS(l1sq, l2sq)), dsq)));
        if (h2 < lbl_8027C030.v) h2 = lbl_8027C030.v;   /* bge: con NaN se queda */
        a2 = PPC_FDIVS(PPC_FSUBS(l1sq, h2), dsq);
        a = PPC_FMULS(a2, ik_sqrtf(PPC_FDIVS(lbl_8027C040.v, PPC_FADDS(lbl_8027C05C.v, a2))));
        h = PPC_FMULS(h2, ik_sqrtf(PPC_FDIVS(lbl_8027C040.v, PPC_FADDS(lbl_8027C05C.v, h2))));
    } else {
        a = lbl_8027C030.v;
        h = l1;
    }
    if (flip) h = -h;
    if (PPC_FSUBS(l2sq, h2) < dsq) {   /* bge: con NaN, −a */
        PSQUATScale(d, v, a);
    } else {
        PSQUATScale(d, v, -a);
    }
    PSQUATScale(yax, up, h);
    PSVECAdd(v, up, v);
    PSQUATScale(v, v, ik_rnorm(PSQUATDotProduct(v, v)));
    jobj->mtx[0] = PPC_FMULS(v[0].v, scl[0].v);
    jobj->mtx[4] = PPC_FMULS(v[1].v, scl[0].v);
    jobj->mtx[8] = PPC_FMULS(v[2].v, scl[0].v);
    PSVECCrossProduct(zax, v, up);
    jobj->mtx[1] = PPC_FMULS(up[0].v, scl[1].v);
    jobj->mtx[5] = PPC_FMULS(up[1].v, scl[1].v);
    jobj->mtx[9] = PPC_FMULS(up[2].v, scl[1].v);
    jobj->mtx[2] = PPC_FMULS(zax[0].v, scl[2].v);
    jobj->mtx[6] = PPC_FMULS(zax[1].v, scl[2].v);
    jobj->mtx[10] = PPC_FMULS(zax[2].v, scl[2].v);
    jobj->mtx[3] = pos[0].v;
    jobj->mtx[7] = pos[1].v;
    jobj->mtx[11] = pos[2].v;
}

/* hueso 2: el JObj se pone en el extremo del padre (traslación del padre + eje x del padre normalizado · largo del padre ·
 * escala.x del padre) y apunta al efector (x = dirección normalizada). Con límites de giro (RObj 0x20000000 subtipos 5 =
 * mínimo y 6 = máximo, en +8), el ángulo entre el eje x del padre y esa dirección (0 si coseno ≥ 1, π si ≤ −1, si no
 * acos; negativo sin el bit 0x4 de la RObj del hueso) se recorta y, si se recorta, x = el eje x del padre girado ese
 * ángulo alrededor del eje z del padre. y = (z del padre × x) normalizado, z = x × y; la matriz lleva las escalas del
 * JObj (1 sin vector de escala). Sin efector (o sin su RObj) o sin padre, nada. */
void resolveIKJoint2(HSD_JObj* jobj) {
    HSD_JObj* eff;
    HSD_JObj* par;
    void* rmin;
    void* rmax;
    void* r;
    gf32 scl[3], ppos[3], v[3], jpos[3], pv[3], axis[3], z[3], y[3];
    gf32 m[12];
    f32 pscl = lbl_8027C040.v;

    memcpy(scl, lbl_802058E0, 12);
    eff = ik_effector(jobj);
    if (eff == NULL || jobj->parent == 0) return;
    if (jobj->scl != 0) memcpy(scl, DP(void, jobj->scl), 12);
    par = DP(HSD_JObj, jobj->parent);
    ik_col(par, 3, ppos);
    ik_col(par, 0, v);
    PSQUATScale(v, v, ik_rnorm(PSQUATDotProduct(v, v)));
    if (par->scl != 0) pscl = DP(gf32, par->scl)->v;
    r = HSD_RObjGetByType(DP(void, par->robj), 0x40000000, 0);
    if (r == NULL) __assert(lbl_80276D20, 0x8FC, lbl_80276D38);
    PSQUATScale(v, v, PPC_FMULS(ROBJ_F32(r, 0), pscl));
    PSVECAdd(ppos, v, jpos);
    PSVECSubtract(&eff->translate, jpos, v);
    PSQUATScale(v, v, ik_rnorm(PSQUATDotProduct(v, v)));
    rmin = HSD_RObjGetByType(DP(void, jobj->robj), 0x20000000, 5);
    rmax = HSD_RObjGetByType(DP(void, jobj->robj), 0x20000000, 6);
    if (rmin != NULL || rmax != NULL) {
        int lim = 0, flip;
        f32 c, ang;

        r = HSD_RObjGetByType(DP(void, jobj->robj), 0x40000000, 0);
        if (r == NULL) __assert(lbl_80276D20, 0x91E, lbl_80276D38);
        flip = (((HSD_RObj*)r)->flags >> 2) & 1;
        ik_col(par, 0, pv);
        PSVECNormalize(pv, pv);
        c = PSQUATDotProduct(pv, v);
        if (c >= lbl_8027C040.v) {
            ang = lbl_8027C030.v;
        } else if (c <= lbl_8027C070.v) {
            ang = lbl_8027C074.v;
        } else {
            ang = PPC_FRSP(msl_acos(c));
        }
        if (!flip) ang = -ang;
        if (rmin != NULL && ang < ROBJ_F32(rmin, 0)) {   /* bge: con NaN no recorta */
            ang = ROBJ_F32(rmin, 0);
            lim = 1;
        } else if (rmax != NULL && ROBJ_F32(rmax, 0) < ang) {
            ang = ROBJ_F32(rmax, 0);
            lim = 1;
        }
        if (lim) {
            ik_col(par, 2, axis);
            PSMTXRotAxisRad((f32*)(void*)m, axis, ang);
            PSMTXMultVec((f32*)(void*)m, pv, v);
        }
    }
    ik_col(par, 2, z);
    PSVECCrossProduct(z, v, y);
    PSQUATScale(y, y, ik_rnorm(PSQUATDotProduct(y, y)));
    PSVECCrossProduct(v, y, z);
    jobj->mtx[0] = PPC_FMULS(v[0].v, scl[0].v);
    jobj->mtx[4] = PPC_FMULS(v[1].v, scl[0].v);
    jobj->mtx[8] = PPC_FMULS(v[2].v, scl[0].v);
    jobj->mtx[1] = PPC_FMULS(y[0].v, scl[1].v);
    jobj->mtx[5] = PPC_FMULS(y[1].v, scl[1].v);
    jobj->mtx[9] = PPC_FMULS(y[2].v, scl[1].v);
    jobj->mtx[2] = PPC_FMULS(z[0].v, scl[2].v);
    jobj->mtx[6] = PPC_FMULS(z[1].v, scl[2].v);
    jobj->mtx[10] = PPC_FMULS(z[2].v, scl[2].v);
    jobj->mtx[3] = jpos[0].v;
    jobj->mtx[7] = jpos[1].v;
    jobj->mtx[11] = jpos[2].v;
}

/* efector de IK (flags & 0x600000 = 0x600000) en HSD_JObjSetupMatrixSub: se coloca en el extremo del hueso padre (su
 * traslación + su eje x normalizado · largo de su RObj 0x40000000 · escala.x del padre); sin padre o sin esa RObj, nada */
static void ik_place_effector(HSD_JObj* jobj) {
    HSD_JObj* par = DP(HSD_JObj, jobj->parent);
    void* r;
    gf32 pos[3], v[3], o[3];
    f32 s = lbl_8027C040.v;

    if (par == NULL) return;
    r = HSD_RObjGetByType(DP(void, par->robj), 0x40000000, 0);
    if (r == NULL) return;
    ik_col(par, 3, pos);
    ik_col(par, 0, v);
    PSQUATScale(v, v, ik_rnorm(PSQUATDotProduct(v, v)));
    if (par->scl != 0) s = DP(gf32, par->scl)->v;
    PSQUATScale(v, v, PPC_FMULS(ROBJ_F32(r, 0), s));
    PSVECAdd(pos, v, o);
    jobj->mtx[3] = o[0].v;
    jobj->mtx[7] = o[1].v;
    jobj->mtx[11] = o[2].v;
}
#pragma GCC diagnostic pop

/* calcula la matriz del JObj con el método make_mtx de su clase y resuelve IK / restricciones */
void HSD_JObjSetupMatrixSub(HSD_JObj* jobj) {
    GFNCALL(JObjFn, HSD_OBJ_INFO(jobj)->m40)(jobj);
    jobj->flags &= ~0x40;
    if (jobj->flags & 0x800000) {
        return;
    }
    switch (jobj->flags & 0x600000) {
    case 0x200000:
        resolveIKJoint1(jobj);
        break;
    case 0x400000:
        resolveIKJoint2(jobj);
        break;
    case 0x600000:
        ik_place_effector(jobj);   /* RKO (04/11/26 19:15) — T5.80 (P4): antes un aviso HSD-UNIMPL */
        break;
    default:
        if (jobj->robj != 0) {
            HSD_RObjUpdateAll(DP(void, jobj->robj), jobj, HSD_OBJ_INFO(jobj)->m50);
            if (JOBJ_MTX_DIRTY(jobj)) {
                GFNCALL(JObjFn, HSD_OBJ_INFO(jobj)->m40)(jobj);
                jobj->flags &= ~0x40;
            }
        }
        break;
    }
    jobj->flags &= ~0x40;
}

/* marca la matriz sucia y la propaga a los hijos que no la tengan ya sucia (ni sean de matriz propia) */
void HSD_JObjSetMtxDirtySub(HSD_JObj* jobj) {
    HSD_JObj* c;

    jobj->flags |= 0x40;
    if (jobj->flags & JOBJ_INSTANCE) {
        return;
    }
    for (c = DP(HSD_JObj, jobj->child); c != NULL; c = DP(HSD_JObj, c->next)) {
        if (!(c->flags & 0x01000000) && !JOBJ_MTX_DIRTY(c)) {
            HSD_JObjSetMtxDirtySub(c);
        }
    }
}

/* RKO (03/10/26 21:08) — T5.52: registradores de callbacks de los JObj (el asm guarda r3 tal cual en .sbss) */
extern gu32 lbl_802779A0;   /* partículas dinámicas (psCreateGeneratorIDJObjD) */
extern gu32 lbl_802779A4;   /* sonido de JObj */
extern gu32 lbl_802779A8;   /* objetivo de partículas (psSetPointJObjNodup) */

void HSD_JObjSetDPtclCallback(void* cb) {
    lbl_802779A0.v = GA_RAW(cb);
}

void HSD_JObjSetJSoundCallback(void* cb) {
    lbl_802779A4.v = GA_RAW(cb);
}

void HSD_JObjSetPtclTargetCallback(void* cb) {
    lbl_802779A8.v = GA_RAW(cb);
}
#endif
