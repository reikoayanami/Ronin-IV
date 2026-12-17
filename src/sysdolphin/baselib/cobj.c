/* RKO (27/09/26 15:14) — T5.37: HSD cobj.c (0x801B345C-0x801B5CCC, G4NJDA): cámaras (viewport, tijera, ojo/interés, proyecciones, cámara actual). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void C_MTXFrustum();
void C_MTXLookAt();
void C_MTXOrtho();
void C_MTXPerspective();
void GXSetProjection();
void GXSetScissor();
void GXSetViewport();
void GXSetViewportJitter();
void HSD_AObjRemove();
void HSD_MtxAlloc();
void HSD_MtxFree();
void HSD_Panic();
void HSD_SetCurrentRenderPass();
void HSD_WObjAlloc();
void HSD_WObjGetPosition();
void HSD_WObjInit();
void HSD_WObjSetPosition();
void OSReport();
void PSMTXCopy();
void PSMTXInverse();
void PSMTXMultVecSR();
void PSMTXRotAxisRad();
void PSQUATDotProduct();
void PSVECMag();
void PSVECNormalize();
void PSVECSubtract();
void VIGetNextField();
void _HSD_ZListClear();
void _HSD_ZListDisp();
void _HSD_ZListSort();
void __assert();
void __cvt_fp2unsigned();
void _restgpr_26();
void _restgpr_27();
void _savegpr_26();
void _savegpr_27();
void atan2();
void fn_8007A6F4();
void hsdInitClassInfo();
void hsdNew();
void hsdSearchClassInfo();
extern u8 jumptable_80219C1C[];
extern u8 lbl_80219BB8[];
extern u8 lbl_80219C50[];
extern u8 lbl_80219C70[];
extern u8 lbl_80219C80[];
extern u8 lbl_80219C90[];
extern u8 lbl_80219C9C[];
extern u8 lbl_80219CA8[];
extern u8 lbl_80219CE0[];
extern u8 lbl_8021ACA0[];
extern u8 lbl_8024B1C0[];
extern u8 lbl_80276CB8[4];
extern u8 lbl_80276CBC[4];
extern u8 lbl_80276CC0[7];
extern u8 lbl_80276CC8[5];
extern u8 lbl_80276CD0[2];
extern u8 lbl_80277970[4];
extern u8 lbl_80277974[4];
extern const gf64 lbl_8027BF70;
extern const gf32 lbl_8027BF78;
extern const gf32 lbl_8027BF7C;
extern const gf64 lbl_8027BF80;
extern const gf64 lbl_8027BF88;
extern const gf64 lbl_8027BF90;
extern const gf32 lbl_8027BF98;
extern const gf32 lbl_8027BF9C;
extern const gf64 lbl_8027BFA0;
extern const gf32 lbl_8027BFA8;
extern const gf32 lbl_8027BFAC;
extern const gf32 lbl_8027BFB0;
extern const gf64 lbl_8027BFB8;
extern const gf64 lbl_8027BFC0;
extern const gf64 lbl_8027BFC8;
void tan();
void CObjUpdateFunc();
void setupTopHalfCamera();
void setupBottomHalfCamera();
void HSD_CObjSetupViewingMtx();
void HSD_CObjSetCurrent();
void HSD_CObjEndCurrent();
void HSD_CObjGetInterestWObj();
void HSD_CObjGetEyePositionWObj();
void HSD_CObjGetInterest();
void HSD_CObjSetInterest();
void HSD_CObjGetEyePosition();
void HSD_CObjSetEyePosition();
void HSD_CObjGetEyeDistance();
void upvec2roll();
void roll2upvec();
void HSD_CObjGetUpVector();
void HSD_CObjSetUpVector();
void HSD_CObjSetMtxDirty();
void HSD_CObjMtxIsDirty();
void HSD_CObjGetViewingMtx();
void HSD_CObjGetInvViewingMtxPtrDirect();
void HSD_CObjGetViewingMtxPtr();
void HSD_CObjGetInvViewingMtxPtr();
void HSD_CObjGetRoll();
void HSD_CObjSetRoll();
void HSD_CObjGetFov();
void HSD_CObjSetFov();
void HSD_CObjSetAspect();
void HSD_CObjGetNear();
void HSD_CObjSetNear();
void HSD_CObjGetFar();
void HSD_CObjSetFar();
void HSD_CObjGetScissor();
void HSD_CObjSetScissor();
void HSD_CObjSetScissorx4();
void HSD_CObjGetViewportf();
void HSD_CObjSetViewport();
void HSD_CObjSetViewportfx4();
void HSD_CObjGetProjectionType();
void HSD_CObjSetProjectionType();
void HSD_CObjSetPerspective();
void HSD_CObjSetFrustum();
void HSD_CObjSetOrtho();
void HSD_CObjGetFlags();
void HSD_CObjSetFlags();
void HSD_CObjClearFlags();
void HSD_CObjGetCurrent();
void HSD_CObjAlloc();
void CObjLoad();
void HSD_CObjLoadDesc();
void CObjInit();
void CObjRelease();
void CObjAmnesia();
void CObjInfoInit();

asm void CObjUpdateFunc() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr. r31, r3
    stw r30, 0x18(r1)
    mr r30, r5
    beq lbl_801B3588
    cmplwi r4, 0xc
    bgt lbl_801B3588
    lis r5, jumptable_80219C1C@ha
    slwi r0, r4, 2
    addi r4, r5, jumptable_80219C1C@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    addi r4, r1, 0x8
    bl HSD_CObjGetEyePosition
    lfs f0, 0x0(r30)
    mr r3, r31
    addi r4, r1, 0x8
    stfs f0, 0x8(r1)
    bl HSD_CObjSetEyePosition
    b lbl_801B3588
    addi r4, r1, 0x8
    bl HSD_CObjGetEyePosition
    lfs f0, 0x0(r30)
    mr r3, r31
    addi r4, r1, 0x8
    stfs f0, 0xc(r1)
    bl HSD_CObjSetEyePosition
    b lbl_801B3588
    addi r4, r1, 0x8
    bl HSD_CObjGetEyePosition
    lfs f0, 0x0(r30)
    mr r3, r31
    addi r4, r1, 0x8
    stfs f0, 0x10(r1)
    bl HSD_CObjSetEyePosition
    b lbl_801B3588
    addi r4, r1, 0x8
    bl HSD_CObjGetInterest
    lfs f0, 0x0(r30)
    mr r3, r31
    addi r4, r1, 0x8
    stfs f0, 0x8(r1)
    bl HSD_CObjSetInterest
    b lbl_801B3588
    addi r4, r1, 0x8
    bl HSD_CObjGetInterest
    lfs f0, 0x0(r30)
    mr r3, r31
    addi r4, r1, 0x8
    stfs f0, 0x8(r1)
    bl HSD_CObjSetInterest
    b lbl_801B3588
    addi r4, r1, 0x8
    bl HSD_CObjGetInterest
    lfs f0, 0x0(r30)
    mr r3, r31
    addi r4, r1, 0x8
    stfs f0, 0x8(r1)
    bl HSD_CObjSetInterest
    b lbl_801B3588
    lfs f1, 0x0(r30)
    bl HSD_CObjSetRoll
    b lbl_801B3588
    lfs f1, 0x0(r30)
    bl HSD_CObjSetFov
    b lbl_801B3588
    lfs f1, 0x0(r30)
    bl HSD_CObjSetNear
    b lbl_801B3588
    lfs f1, 0x0(r30)
    bl HSD_CObjSetFar
lbl_801B3588:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void setupTopHalfCamera() {
    nofralloc
    stwu r1, -0xb0(r1)
    mflr r0
    stw r0, 0xb4(r1)
    stfd f31, 0xa0(r1)
    psq_st f31, 0xa8(r1), 0, 0
    stfd f30, 0x90(r1)
    psq_st f30, 0x98(r1), 0, 0
    stfd f29, 0x80(r1)
    psq_st f29, 0x88(r1), 0, 0
    addi r11, r1, 0x80
    bl _savegpr_26
    lis r4, lbl_8024B1C0@ha
    lis r0, 0x4330
    addi r28, r4, lbl_8024B1C0@l
    mr r26, r3
    lhz r3, 0x6(r28)
    stw r0, 0x48(r1)
    lfd f1, lbl_8027BF80(r2)
    stw r3, 0x4c(r1)
    lfs f31, 0x14(r26)
    lfd f0, 0x48(r1)
    fsubs f0, f0, f1
    fcmpo cr0, f31, f0
    cror eq, gt, eq
    bne lbl_801B360C
    li r3, 0x0
    b lbl_801B37D4
lbl_801B360C:
    stw r3, 0x4c(r1)
    lfs f2, 0x18(r26)
    stw r0, 0x48(r1)
    lfs f30, 0xc(r26)
    lfd f0, 0x48(r1)
    lfs f29, 0x10(r26)
    fsubs f0, f0, f1
    fcmpo cr0, f2, f0
    bge lbl_801B3634
    b lbl_801B3644
lbl_801B3634:
    stw r3, 0x54(r1)
    stw r0, 0x50(r1)
    lfd f0, 0x50(r1)
    fsubs f2, f0, f1
lbl_801B3644:
    fsubs f1, f2, f31
    bl __cvt_fp2unsigned
    fsubs f1, f29, f30
    mr r29, r3
    bl __cvt_fp2unsigned
    fmr f1, f31
    mr r30, r3
    bl __cvt_fp2unsigned
    fmr f1, f30
    mr r31, r3
    bl __cvt_fp2unsigned
    mr r4, r31
    mr r5, r30
    mr r6, r29
    bl GXSetScissor
    lhz r3, 0x6(r28)
    lis r0, 0x4330
    stw r0, 0x58(r1)
    lfd f3, lbl_8027BF80(r2)
    stw r3, 0x5c(r1)
    lfs f6, 0x18(r26)
    lfd f0, 0x58(r1)
    lfs f2, 0x14(r26)
    fsubs f0, f0, f3
    lfs f1, 0xc(r26)
    lfs f7, 0x10(r26)
    fcmpo cr0, f6, f0
    bge lbl_801B36BC
    fmr f0, f6
    b lbl_801B36CC
lbl_801B36BC:
    stw r3, 0x64(r1)
    stw r0, 0x60(r1)
    lfd f0, 0x60(r1)
    fsubs f0, f0, f3
lbl_801B36CC:
    fsubs f4, f0, f2
    lfs f5, lbl_8027BF78(r2)
    fsubs f0, f6, f2
    lfs f6, lbl_8027BF7C(r2)
    fsubs f3, f7, f1
    fdivs f31, f4, f0
    bl GXSetViewport
    lbz r0, 0x50(r26)
    cmpwi r0, 0x2
    beq lbl_801B3768
    bge lbl_801B3704
    cmpwi r0, 0x1
    bge lbl_801B3710
    b lbl_801B37C4
lbl_801B3704:
    cmpwi r0, 0x4
    bge lbl_801B37C4
    b lbl_801B3798
lbl_801B3710:
    lfd f1, lbl_8027BF70(r2)
    li r27, 0x0
    lfs f0, 0x40(r26)
    lfd f2, lbl_8027BF90(r2)
    fmul f0, f1, f0
    fmul f1, f2, f0
    frsp f1, f1
    bl tan
    frsp f0, f1
    lfs f5, 0x38(r26)
    lfs f3, 0x44(r26)
    addi r3, r1, 0x8
    lfs f2, lbl_8027BF98(r2)
    fmuls f1, f5, f0
    lfs f0, lbl_8027BF7C(r2)
    lfs f6, 0x3c(r26)
    fnmsubs f0, f2, f31, f0
    fmuls f4, f1, f3
    fmuls f2, f1, f0
    fneg f3, f4
    bl C_MTXFrustum
    b lbl_801B37C4
lbl_801B3768:
    lfs f1, 0x40(r26)
    addi r3, r1, 0x8
    lfs f0, 0x44(r26)
    li r27, 0x0
    lfs f3, 0x48(r26)
    fsubs f0, f1, f0
    lfs f4, 0x4c(r26)
    lfs f5, 0x38(r26)
    lfs f6, 0x3c(r26)
    fnmsubs f2, f31, f0, f1
    bl C_MTXFrustum
    b lbl_801B37C4
lbl_801B3798:
    lfs f1, 0x40(r26)
    addi r3, r1, 0x8
    lfs f0, 0x44(r26)
    li r27, 0x1
    lfs f3, 0x48(r26)
    fsubs f0, f1, f0
    lfs f4, 0x4c(r26)
    lfs f5, 0x38(r26)
    lfs f6, 0x3c(r26)
    fnmsubs f2, f31, f0, f1
    bl C_MTXOrtho
lbl_801B37C4:
    mr r4, r27
    addi r3, r1, 0x8
    bl GXSetProjection
    li r3, 0x1
lbl_801B37D4:
    psq_l f31, 0xa8(r1), 0, 0
    lfd f31, 0xa0(r1)
    psq_l f30, 0x98(r1), 0, 0
    lfd f30, 0x90(r1)
    psq_l f29, 0x88(r1), 0, 0
    addi r11, r1, 0x80
    lfd f29, 0x80(r1)
    bl _restgpr_26
    lwz r0, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void setupBottomHalfCamera() {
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
    addi r11, r1, 0xa0
    bl _savegpr_26
    lis r4, lbl_8024B1C0@ha
    lis r5, 0x4330
    addi r4, r4, lbl_8024B1C0@l
    mr r30, r3
    lhz r3, 0x6(r4)
    stw r5, 0x48(r1)
    subi r26, r3, 0x8
    lfd f1, lbl_8027BF80(r2)
    stw r26, 0x4c(r1)
    lfs f2, 0x18(r30)
    lfd f0, 0x48(r1)
    fsubs f0, f0, f1
    fcmpo cr0, f2, f0
    bge lbl_801B3870
    li r3, 0x0
    b lbl_801B3AA0
lbl_801B3870:
    lhz r3, 0x1c(r30)
    mr r4, r26
    lhz r0, 0x1e(r30)
    stw r3, 0x4c(r1)
    lhz r3, 0x20(r30)
    stw r5, 0x48(r1)
    cmplw r3, r26
    lfd f0, 0x48(r1)
    stw r0, 0x54(r1)
    fsubs f30, f0, f1
    stw r5, 0x50(r1)
    lfd f0, 0x50(r1)
    fsubs f29, f0, f1
    ble lbl_801B38AC
    mr r4, r3
lbl_801B38AC:
    lhz r0, 0x22(r30)
    lis r3, 0x4330
    subf r4, r26, r4
    stw r3, 0x58(r1)
    subf r0, r26, r0
    lfd f1, lbl_8027BF80(r2)
    stw r4, 0x5c(r1)
    lfd f0, 0x58(r1)
    stw r0, 0x64(r1)
    fsubs f31, f0, f1
    stw r3, 0x60(r1)
    lfd f0, 0x60(r1)
    fsubs f0, f0, f1
    fsubs f1, f0, f31
    bl __cvt_fp2unsigned
    fsubs f1, f29, f30
    mr r27, r3
    bl __cvt_fp2unsigned
    fmr f1, f31
    mr r28, r3
    bl __cvt_fp2unsigned
    fmr f1, f30
    mr r29, r3
    bl __cvt_fp2unsigned
    mr r4, r29
    mr r5, r28
    mr r6, r27
    bl GXSetScissor
    lis r0, 0x4330
    stw r26, 0x6c(r1)
    lfd f2, lbl_8027BF80(r2)
    stw r0, 0x68(r1)
    lfs f3, 0x14(r30)
    lfd f0, 0x68(r1)
    lfs f1, 0xc(r30)
    fsubs f0, f0, f2
    lfs f4, 0x10(r30)
    fcmpo cr0, f3, f0
    ble lbl_801B3950
    fmr f8, f3
    b lbl_801B3960
lbl_801B3950:
    stw r26, 0x74(r1)
    stw r0, 0x70(r1)
    lfd f0, 0x70(r1)
    fsubs f8, f0, f2
lbl_801B3960:
    lis r0, 0x4330
    lfs f9, 0x18(r30)
    stw r26, 0x7c(r1)
    fsubs f0, f9, f3
    lfd f7, lbl_8027BF80(r2)
    stw r0, 0x78(r1)
    fsubs f3, f4, f1
    lfs f5, lbl_8027BF78(r2)
    lfd f2, 0x78(r1)
    stw r26, 0x84(r1)
    fsubs f2, f2, f7
    lfs f6, lbl_8027BF7C(r2)
    stw r0, 0x80(r1)
    lfd f4, 0x80(r1)
    fsubs f2, f8, f2
    fsubs f4, f4, f7
    fsubs f4, f9, f4
    fsubs f4, f4, f2
    fdivs f29, f4, f0
    bl GXSetViewport
    lbz r0, 0x50(r30)
    cmpwi r0, 0x2
    beq lbl_801B3A34
    bge lbl_801B39CC
    cmpwi r0, 0x1
    bge lbl_801B39D8
    b lbl_801B3A90
lbl_801B39CC:
    cmpwi r0, 0x4
    bge lbl_801B3A90
    b lbl_801B3A64
lbl_801B39D8:
    lfd f1, lbl_8027BF70(r2)
    li r31, 0x0
    lfs f0, 0x40(r30)
    lfd f2, lbl_8027BF90(r2)
    fmul f0, f1, f0
    fmul f1, f2, f0
    frsp f1, f1
    bl tan
    frsp f0, f1
    lfs f5, 0x38(r30)
    lfs f2, 0x44(r30)
    addi r3, r1, 0x8
    lfs f1, lbl_8027BF98(r2)
    fmuls f3, f5, f0
    lfs f0, lbl_8027BF9C(r2)
    lfs f6, 0x3c(r30)
    fmadds f0, f1, f29, f0
    fmuls f4, f3, f2
    fneg f2, f3
    fmuls f1, f3, f0
    fneg f3, f4
    bl C_MTXFrustum
    b lbl_801B3A90
lbl_801B3A34:
    lfs f2, 0x44(r30)
    addi r3, r1, 0x8
    lfs f0, 0x40(r30)
    li r31, 0x0
    lfs f3, 0x48(r30)
    fsubs f0, f0, f2
    lfs f4, 0x4c(r30)
    lfs f5, 0x38(r30)
    lfs f6, 0x3c(r30)
    fmadds f1, f29, f0, f2
    bl C_MTXFrustum
    b lbl_801B3A90
lbl_801B3A64:
    lfs f2, 0x44(r30)
    addi r3, r1, 0x8
    lfs f0, 0x40(r30)
    li r31, 0x1
    lfs f3, 0x48(r30)
    fsubs f0, f0, f2
    lfs f4, 0x4c(r30)
    lfs f5, 0x38(r30)
    lfs f6, 0x3c(r30)
    fmadds f1, f29, f0, f2
    bl C_MTXOrtho
lbl_801B3A90:
    mr r4, r31
    addi r3, r1, 0x8
    bl GXSetProjection
    li r3, 0x1
lbl_801B3AA0:
    psq_l f31, 0xc8(r1), 0, 0
    lfd f31, 0xc0(r1)
    psq_l f30, 0xb8(r1), 0, 0
    lfd f30, 0xb0(r1)
    psq_l f29, 0xa8(r1), 0, 0
    addi r11, r1, 0xa0
    lfd f29, 0xa0(r1)
    bl _restgpr_26
    lwz r0, 0xd4(r1)
    mtlr r0
    addi r1, r1, 0xd0
    blr
}

asm void HSD_CObjSetupViewingMtx() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    mr r31, r3
    lwz r0, 0x8(r3)
    rlwinm. r0, r0, 0, 30, 30
    bne lbl_801B3B88
    bl HSD_CObjMtxIsDirty
    cmpwi r3, 0x0
    beq lbl_801B3B88
    mr r3, r31
    addi r4, r1, 0x20
    bl HSD_CObjGetEyePosition
    mr r3, r31
    addi r4, r1, 0x14
    bl HSD_CObjGetUpVector
    cmpwi r3, 0x0
    bne lbl_801B3B30
    lfs f1, lbl_8027BF78(r2)
    lfs f0, lbl_8027BF7C(r2)
    stfs f1, 0x14(r1)
    stfs f0, 0x18(r1)
    stfs f1, 0x1c(r1)
lbl_801B3B30:
    mr r3, r31
    addi r4, r1, 0x8
    bl HSD_CObjGetInterest
    addi r3, r31, 0x54
    addi r4, r1, 0x20
    addi r5, r1, 0x14
    addi r6, r1, 0x8
    bl C_MTXLookAt
    lwz r5, 0x24(r31)
    mr r3, r31
    lis r4, 0x4000
    lwz r0, 0x8(r5)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x8(r5)
    lwz r5, 0x28(r31)
    lwz r0, 0x8(r5)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x8(r5)
    bl HSD_CObjClearFlags
    mr r3, r31
    lis r4, 0x8000
    bl HSD_CObjSetFlags
lbl_801B3B88:
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void HSD_CObjSetCurrent() {
    nofralloc
    stwu r1, -0x150(r1)
    mflr r0
    stw r0, 0x154(r1)
    stfd f31, 0x140(r1)
    psq_st f31, 0x148(r1), 0, 0
    stfd f30, 0x130(r1)
    psq_st f30, 0x138(r1), 0, 0
    stfd f29, 0x120(r1)
    psq_st f29, 0x128(r1), 0, 0
    stfd f28, 0x110(r1)
    psq_st f28, 0x118(r1), 0, 0
    stfd f27, 0x100(r1)
    psq_st f27, 0x108(r1), 0, 0
    stfd f26, 0xf0(r1)
    psq_st f26, 0xf8(r1), 0, 0
    addi r11, r1, 0xf0
    bl _savegpr_27
    mr. r30, r3
    bne lbl_801B3BF0
    li r3, 0x0
    b lbl_801B4058
lbl_801B3BF0:
    bl HSD_SetCurrentRenderPass
    mr r27, r3
    bl _HSD_ZListClear
    cmpwi r27, 0x2
    stw r30, lbl_80277974(r13)
    beq lbl_801B3F74
    bge lbl_801B3C1C
    cmpwi r27, 0x0
    beq lbl_801B3D0C
    bge lbl_801B3F68
    b lbl_801B3F80
lbl_801B3C1C:
    cmpwi r27, 0x4
    bge lbl_801B3F80
    lfs f2, 0x14(r30)
    lfs f0, 0x18(r30)
    lfs f1, 0xc(r30)
    lfs f3, 0x10(r30)
    fsubs f4, f0, f2
    lfs f5, lbl_8027BF78(r2)
    fsubs f3, f3, f1
    lfs f6, lbl_8027BF7C(r2)
    bl GXSetViewport
    lhz r4, 0x20(r30)
    lhz r0, 0x22(r30)
    lhz r3, 0x1c(r30)
    lhz r5, 0x1e(r30)
    subf r6, r4, r0
    subf r5, r3, r5
    bl GXSetScissor
    lbz r0, 0x50(r30)
    cmpwi r0, 0x2
    beq lbl_801B3CAC
    bge lbl_801B3C80
    cmpwi r0, 0x1
    bge lbl_801B3C8C
    b lbl_801B3CF8
lbl_801B3C80:
    cmpwi r0, 0x4
    bge lbl_801B3CF8
    b lbl_801B3CD4
lbl_801B3C8C:
    lfs f1, 0x40(r30)
    addi r3, r1, 0x6c
    lfs f2, 0x44(r30)
    li r28, 0x0
    lfs f3, 0x38(r30)
    lfs f4, 0x3c(r30)
    bl C_MTXPerspective
    b lbl_801B3CF8
lbl_801B3CAC:
    lfs f1, 0x40(r30)
    addi r3, r1, 0x6c
    lfs f2, 0x44(r30)
    li r28, 0x0
    lfs f3, 0x48(r30)
    lfs f4, 0x4c(r30)
    lfs f5, 0x38(r30)
    lfs f6, 0x3c(r30)
    bl C_MTXFrustum
    b lbl_801B3CF8
lbl_801B3CD4:
    lfs f1, 0x40(r30)
    addi r3, r1, 0x6c
    lfs f2, 0x44(r30)
    li r28, 0x1
    lfs f3, 0x48(r30)
    lfs f4, 0x4c(r30)
    lfs f5, 0x38(r30)
    lfs f6, 0x3c(r30)
    bl C_MTXOrtho
lbl_801B3CF8:
    mr r4, r28
    addi r3, r1, 0x6c
    bl GXSetProjection
    li r3, 0x1
    b lbl_801B3F9C
lbl_801B3D0C:
    lis r3, lbl_8024B1C0@ha
    lis r6, 0x4330
    addi r8, r3, lbl_8024B1C0@l
    lwz r3, lbl_80276CB8(r13)
    lwz r0, lbl_80276CBC(r13)
    lhz r7, 0x4(r8)
    xoris r5, r3, 0x8000
    lhz r4, 0x6(r8)
    xoris r3, r0, 0x8000
    stw r7, 0xb4(r1)
    lfd f7, lbl_8027BF80(r2)
    stw r6, 0xb0(r1)
    lfd f6, lbl_8027BF88(r2)
    lfd f0, 0xb0(r1)
    stw r5, 0xbc(r1)
    fsub f4, f0, f7
    lbz r0, 0x18(r8)
    stw r6, 0xb8(r1)
    lfs f3, 0xc(r30)
    cmplwi r0, 0x0
    lfd f0, 0xb8(r1)
    stw r4, 0xc4(r1)
    fsub f0, f0, f6
    lfs f2, 0x14(r30)
    stw r6, 0xc0(r1)
    lfs f1, 0x10(r30)
    fdiv f31, f4, f0
    lfd f5, 0xc0(r1)
    stw r3, 0xcc(r1)
    lfs f0, 0x18(r30)
    stw r6, 0xc8(r1)
    lfd f4, 0xc8(r1)
    fmul f28, f3, f31
    fmul f1, f1, f31
    fsub f5, f5, f7
    fsub f3, f4, f6
    frsp f28, f28
    frsp f1, f1
    fdiv f26, f5, f3
    fmul f27, f2, f26
    fmul f0, f0, f26
    frsp f27, f27
    fsubs f29, f1, f28
    frsp f0, f0
    fsubs f30, f0, f27
    beq lbl_801B3DE8
    bl VIGetNextField
    fmr f1, f28
    lfs f5, lbl_8027BF78(r2)
    fmr f2, f27
    lfs f6, lbl_8027BF7C(r2)
    fmr f3, f29
    fmr f4, f30
    bl GXSetViewportJitter
    b lbl_801B3E04
lbl_801B3DE8:
    fmr f1, f28
    lfs f5, lbl_8027BF78(r2)
    fmr f2, f27
    lfs f6, lbl_8027BF7C(r2)
    fmr f3, f29
    fmr f4, f30
    bl GXSetViewport
lbl_801B3E04:
    lhz r3, 0x20(r30)
    lis r4, 0x4330
    lhz r0, 0x22(r30)
    stw r3, 0xc4(r1)
    lhz r3, 0x1c(r30)
    stw r4, 0xc0(r1)
    lfd f2, lbl_8027BF80(r2)
    lfd f0, 0xc0(r1)
    stw r0, 0xbc(r1)
    fsub f1, f0, f2
    stw r4, 0xb8(r1)
    lfd f0, 0xb8(r1)
    fmul f27, f1, f26
    stw r3, 0xcc(r1)
    fsub f0, f0, f2
    stw r4, 0xc8(r1)
    frsp f27, f27
    lfd f1, 0xc8(r1)
    fmul f0, f0, f26
    fsub f1, f1, f2
    frsp f0, f0
    fmul f26, f1, f31
    fsubs f1, f0, f27
    frsp f26, f26
    bl __cvt_fp2unsigned
    lhz r4, 0x1e(r30)
    lis r0, 0x4330
    stw r0, 0xb0(r1)
    mr r27, r3
    lfd f1, lbl_8027BF80(r2)
    stw r4, 0xb4(r1)
    lfd f0, 0xb0(r1)
    fsub f0, f0, f1
    fmul f0, f0, f31
    frsp f0, f0
    fsubs f1, f0, f26
    bl __cvt_fp2unsigned
    fmr f1, f27
    mr r28, r3
    bl __cvt_fp2unsigned
    fmr f1, f26
    mr r29, r3
    bl __cvt_fp2unsigned
    mr r4, r29
    mr r5, r28
    mr r6, r27
    bl GXSetScissor
    lbz r0, 0x50(r30)
    cmpwi r0, 0x2
    beq lbl_801B3F08
    bge lbl_801B3EDC
    cmpwi r0, 0x1
    bge lbl_801B3EE8
    b lbl_801B3F54
lbl_801B3EDC:
    cmpwi r0, 0x4
    bge lbl_801B3F54
    b lbl_801B3F30
lbl_801B3EE8:
    lfs f1, 0x40(r30)
    addi r3, r1, 0x2c
    lfs f2, 0x44(r30)
    li r31, 0x0
    lfs f3, 0x38(r30)
    lfs f4, 0x3c(r30)
    bl C_MTXPerspective
    b lbl_801B3F54
lbl_801B3F08:
    lfs f1, 0x40(r30)
    addi r3, r1, 0x2c
    lfs f2, 0x44(r30)
    li r31, 0x0
    lfs f3, 0x48(r30)
    lfs f4, 0x4c(r30)
    lfs f5, 0x38(r30)
    lfs f6, 0x3c(r30)
    bl C_MTXFrustum
    b lbl_801B3F54
lbl_801B3F30:
    lfs f1, 0x40(r30)
    addi r3, r1, 0x2c
    lfs f2, 0x44(r30)
    li r31, 0x1
    lfs f3, 0x48(r30)
    lfs f4, 0x4c(r30)
    lfs f5, 0x38(r30)
    lfs f6, 0x3c(r30)
    bl C_MTXOrtho
lbl_801B3F54:
    mr r4, r31
    addi r3, r1, 0x2c
    bl GXSetProjection
    li r3, 0x1
    b lbl_801B3F9C
lbl_801B3F68:
    mr r3, r30
    bl setupTopHalfCamera
    b lbl_801B3F9C
lbl_801B3F74:
    mr r3, r30
    bl setupBottomHalfCamera
    b lbl_801B3F9C
lbl_801B3F80:
    lis r4, lbl_80219C50@ha
    la r3, lbl_80276CC0(r13)
    addi r5, r4, lbl_80219C50@l
    li r4, 0x297
    bl HSD_Panic
    li r3, 0x0
    b lbl_801B4058
lbl_801B3F9C:
    cmpwi r3, 0x0
    bne lbl_801B3FAC
    li r3, 0x0
    b lbl_801B4058
lbl_801B3FAC:
    lwz r0, 0x8(r30)
    rlwinm. r0, r0, 0, 30, 30
    bne lbl_801B4054
    mr r3, r30
    bl HSD_CObjMtxIsDirty
    cmpwi r3, 0x0
    beq lbl_801B4054
    mr r3, r30
    addi r4, r1, 0x8
    bl HSD_CObjGetEyePosition
    mr r3, r30
    addi r4, r1, 0x14
    bl HSD_CObjGetUpVector
    cmpwi r3, 0x0
    bne lbl_801B3FFC
    lfs f1, lbl_8027BF78(r2)
    lfs f0, lbl_8027BF7C(r2)
    stfs f1, 0x14(r1)
    stfs f0, 0x18(r1)
    stfs f1, 0x1c(r1)
lbl_801B3FFC:
    mr r3, r30
    addi r4, r1, 0x20
    bl HSD_CObjGetInterest
    addi r3, r30, 0x54
    addi r4, r1, 0x8
    addi r5, r1, 0x14
    addi r6, r1, 0x20
    bl C_MTXLookAt
    lwz r5, 0x24(r30)
    mr r3, r30
    lis r4, 0x4000
    lwz r0, 0x8(r5)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x8(r5)
    lwz r5, 0x28(r30)
    lwz r0, 0x8(r5)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x8(r5)
    bl HSD_CObjClearFlags
    mr r3, r30
    lis r4, 0x8000
    bl HSD_CObjSetFlags
lbl_801B4054:
    li r3, 0x1
lbl_801B4058:
    psq_l f31, 0x148(r1), 0, 0
    lfd f31, 0x140(r1)
    psq_l f30, 0x138(r1), 0, 0
    lfd f30, 0x130(r1)
    psq_l f29, 0x128(r1), 0, 0
    lfd f29, 0x120(r1)
    psq_l f28, 0x118(r1), 0, 0
    lfd f28, 0x110(r1)
    psq_l f27, 0x108(r1), 0, 0
    lfd f27, 0x100(r1)
    psq_l f26, 0xf8(r1), 0, 0
    addi r11, r1, 0xf0
    lfd f26, 0xf0(r1)
    bl _restgpr_27
    lwz r0, 0x154(r1)
    mtlr r0
    addi r1, r1, 0x150
    blr
}

asm void HSD_CObjEndCurrent() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl _HSD_ZListSort
    bl _HSD_ZListDisp
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_CObjGetInterestWObj() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r3
    bne lbl_801B40EC
    la r3, lbl_80276CC0(r13)
    li r4, 0x2bc
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B40EC:
    lwz r0, 0x14(r1)
    lwz r3, 0x28(r31)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_CObjGetEyePositionWObj() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r3
    bne lbl_801B412C
    la r3, lbl_80276CC0(r13)
    li r4, 0x2d4
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B412C:
    lwz r0, 0x14(r1)
    lwz r3, 0x24(r31)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_CObjGetInterest() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr. r30, r3
    bne lbl_801B4174
    la r3, lbl_80276CC0(r13)
    li r4, 0x2ec
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B4174:
    cmplwi r30, 0x0
    bne lbl_801B418C
    la r3, lbl_80276CC0(r13)
    li r4, 0x2bc
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B418C:
    lwz r3, 0x28(r30)
    mr r4, r31
    bl HSD_WObjGetPosition
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_CObjSetInterest() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr. r30, r3
    bne lbl_801B41E0
    la r3, lbl_80276CC0(r13)
    li r4, 0x2f8
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B41E0:
    cmplwi r30, 0x0
    bne lbl_801B41F8
    la r3, lbl_80276CC0(r13)
    li r4, 0x2bc
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B41F8:
    lwz r3, 0x28(r30)
    mr r4, r31
    bl HSD_WObjSetPosition
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_CObjGetEyePosition() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr. r30, r3
    bne lbl_801B424C
    la r3, lbl_80276CC0(r13)
    li r4, 0x304
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B424C:
    cmplwi r30, 0x0
    bne lbl_801B4264
    la r3, lbl_80276CC0(r13)
    li r4, 0x2d4
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B4264:
    lwz r3, 0x24(r30)
    mr r4, r31
    bl HSD_WObjGetPosition
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_CObjSetEyePosition() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr. r30, r3
    bne lbl_801B42B8
    la r3, lbl_80276CC0(r13)
    li r4, 0x310
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B42B8:
    cmplwi r30, 0x0
    bne lbl_801B42D0
    la r3, lbl_80276CC0(r13)
    li r4, 0x2d4
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B42D0:
    lwz r3, 0x24(r30)
    mr r4, r31
    bl HSD_WObjSetPosition
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_CObjGetEyeDistance() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    mr. r31, r3
    bne lbl_801B4314
    lfs f1, lbl_8027BF78(r2)
    b lbl_801B43E4
lbl_801B4314:
    lwz r0, 0x24(r31)
    cmplwi r0, 0x0
    bne lbl_801B4334
    lis r4, lbl_80219C70@ha
    la r3, lbl_80276CC0(r13)
    addi r5, r4, lbl_80219C70@l
    li r4, 0x33f
    bl __assert
lbl_801B4334:
    lwz r0, 0x28(r31)
    cmplwi r0, 0x0
    bne lbl_801B4354
    lis r4, lbl_80219C80@ha
    la r3, lbl_80276CC0(r13)
    addi r5, r4, lbl_80219C80@l
    li r4, 0x340
    bl __assert
lbl_801B4354:
    cmplwi r31, 0x0
    bne lbl_801B436C
    la r3, lbl_80276CC0(r13)
    li r4, 0x304
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B436C:
    cmplwi r31, 0x0
    bne lbl_801B4384
    la r3, lbl_80276CC0(r13)
    li r4, 0x2d4
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B4384:
    lwz r3, 0x24(r31)
    addi r4, r1, 0x20
    bl HSD_WObjGetPosition
    cmplwi r31, 0x0
    bne lbl_801B43A8
    la r3, lbl_80276CC0(r13)
    li r4, 0x2ec
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B43A8:
    cmplwi r31, 0x0
    bne lbl_801B43C0
    la r3, lbl_80276CC0(r13)
    li r4, 0x2bc
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B43C0:
    lwz r3, 0x28(r31)
    addi r4, r1, 0x14
    bl HSD_WObjGetPosition
    addi r3, r1, 0x14
    addi r4, r1, 0x20
    addi r5, r1, 0x8
    bl PSVECSubtract
    addi r3, r1, 0x8
    bl PSVECMag
lbl_801B43E4:
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void upvec2roll() {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    stw r31, 0x6c(r1)
    mr r31, r4
    stw r30, 0x68(r1)
    mr. r30, r3
    beq lbl_801B4430
    lwz r0, 0x24(r30)
    cmplwi r0, 0x0
    beq lbl_801B4430
    lwz r0, 0x28(r30)
    cmplwi r0, 0x0
    bne lbl_801B4438
lbl_801B4430:
    li r0, 0x0
    b lbl_801B4520
lbl_801B4438:
    cmplwi r30, 0x0
    bne lbl_801B4450
    la r3, lbl_80276CC0(r13)
    li r4, 0x304
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B4450:
    cmplwi r30, 0x0
    bne lbl_801B4468
    la r3, lbl_80276CC0(r13)
    li r4, 0x2d4
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B4468:
    lwz r3, 0x24(r30)
    addi r4, r1, 0x8
    bl HSD_WObjGetPosition
    cmplwi r30, 0x0
    bne lbl_801B448C
    la r3, lbl_80276CC0(r13)
    li r4, 0x2ec
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B448C:
    cmplwi r30, 0x0
    bne lbl_801B44A4
    la r3, lbl_80276CC0(r13)
    li r4, 0x2bc
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B44A4:
    lwz r3, 0x28(r30)
    addi r4, r1, 0x14
    bl HSD_WObjGetPosition
    addi r3, r1, 0x14
    addi r4, r1, 0x8
    addi r5, r1, 0x20
    bl PSVECSubtract
    lfs f0, 0x20(r1)
    lfd f1, lbl_8027BFA0(r2)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B4508
    lfs f0, 0x24(r1)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B4508
    lfs f0, 0x28(r1)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B4508
    li r0, -0x1
    b lbl_801B4518
lbl_801B4508:
    addi r3, r1, 0x20
    mr r4, r3
    bl PSVECNormalize
    li r0, 0x0
lbl_801B4518:
    cntlzw r0, r0
    srwi r0, r0, 5
lbl_801B4520:
    cmpwi r0, 0x0
    bne lbl_801B4530
    lfs f1, lbl_8027BF78(r2)
    b lbl_801B45C8
lbl_801B4530:
    mr r3, r31
    addi r4, r1, 0x20
    bl PSQUATDotProduct
    fabs f1, f1
    lfs f2, lbl_8027BF7C(r2)
    lfs f0, lbl_8027BFA8(r2)
    frsp f1, f1
    fsubs f1, f2, f1
    fcmpo cr0, f1, f0
    bge lbl_801B4560
    lfs f1, lbl_8027BF78(r2)
    b lbl_801B45C8
lbl_801B4560:
    lis r3, lbl_80219C90@ha
    lis r5, lbl_80219C9C@ha
    addi r4, r3, lbl_80219C90@l
    addi r6, r1, 0x20
    addi r3, r1, 0x38
    addi r5, r5, lbl_80219C9C@l
    bl C_MTXLookAt
    mr r4, r31
    addi r3, r1, 0x38
    addi r5, r1, 0x2c
    bl PSMTXMultVecSR
    lfs f1, 0x2c(r1)
    lfs f2, 0x30(r1)
    lfs f0, lbl_8027BF78(r2)
    fneg f1, f1
    fcmpu cr0, f0, f2
    bne lbl_801B45C0
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_801B45B8
    lfs f1, lbl_8027BFAC(r2)
    b lbl_801B45C8
lbl_801B45B8:
    lfs f1, lbl_8027BFB0(r2)
    b lbl_801B45C8
lbl_801B45C0:
    bl atan2
    frsp f1, f1
lbl_801B45C8:
    lwz r0, 0x74(r1)
    lwz r31, 0x6c(r1)
    lwz r30, 0x68(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}

asm void roll2upvec() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stfd f31, 0x90(r1)
    psq_st f31, 0x98(r1), 0, 0
    stw r31, 0x8c(r1)
    stw r30, 0x88(r1)
    mr. r30, r3
    fmr f31, f1
    mr r31, r4
    beq lbl_801B4624
    lwz r0, 0x24(r30)
    cmplwi r0, 0x0
    beq lbl_801B4624
    lwz r0, 0x28(r30)
    cmplwi r0, 0x0
    bne lbl_801B462C
lbl_801B4624:
    li r0, 0x0
    b lbl_801B4714
lbl_801B462C:
    cmplwi r30, 0x0
    bne lbl_801B4644
    la r3, lbl_80276CC0(r13)
    li r4, 0x304
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B4644:
    cmplwi r30, 0x0
    bne lbl_801B465C
    la r3, lbl_80276CC0(r13)
    li r4, 0x2d4
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B465C:
    lwz r3, 0x24(r30)
    addi r4, r1, 0x10
    bl HSD_WObjGetPosition
    cmplwi r30, 0x0
    bne lbl_801B4680
    la r3, lbl_80276CC0(r13)
    li r4, 0x2ec
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B4680:
    cmplwi r30, 0x0
    bne lbl_801B4698
    la r3, lbl_80276CC0(r13)
    li r4, 0x2bc
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B4698:
    lwz r3, 0x28(r30)
    addi r4, r1, 0x1c
    bl HSD_WObjGetPosition
    addi r3, r1, 0x1c
    addi r4, r1, 0x10
    addi r5, r1, 0x40
    bl PSVECSubtract
    lfs f0, 0x40(r1)
    lfd f1, lbl_8027BFA0(r2)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B46FC
    lfs f0, 0x44(r1)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B46FC
    lfs f0, 0x48(r1)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B46FC
    li r0, -0x1
    b lbl_801B470C
lbl_801B46FC:
    addi r3, r1, 0x40
    mr r4, r3
    bl PSVECNormalize
    li r0, 0x0
lbl_801B470C:
    cntlzw r0, r0
    srwi r0, r0, 5
lbl_801B4714:
    cmpwi r0, 0x0
    bne lbl_801B4724
    li r3, 0x0
    b lbl_801B48A4
lbl_801B4724:
    lfs f3, 0x44(r1)
    lfd f2, lbl_8027BFB8(r2)
    fabs f1, f3
    lfd f0, lbl_8027BFC0(r2)
    frsp f1, f1
    fsub f1, f2, f1
    fcmpo cr0, f1, f0
    bge lbl_801B47DC
    lfs f1, 0x48(r1)
    fmuls f2, f3, f3
    lfs f0, lbl_8027BF78(r2)
    fmuls f1, f1, f1
    fadds f4, f2, f1
    fcmpo cr0, f4, f0
    ble lbl_801B47AC
    frsqrte f1, f4
    lfd f3, lbl_8027BF70(r2)
    lfd f2, lbl_8027BFC8(r2)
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
    stfs f0, 0xc(r1)
    lfs f4, 0xc(r1)
lbl_801B47AC:
    lfs f0, 0x40(r1)
    frsp f1, f4
    lfs f3, 0x44(r1)
    fneg f2, f0
    lfs f0, 0x48(r1)
    stfs f4, 0x34(r1)
    fdivs f2, f2, f1
    fmuls f1, f3, f2
    fmuls f0, f0, f2
    stfs f1, 0x38(r1)
    stfs f0, 0x3c(r1)
    b lbl_801B4874
lbl_801B47DC:
    lfs f0, 0x40(r1)
    lfs f1, 0x48(r1)
    fmuls f2, f0, f0
    lfs f0, lbl_8027BF78(r2)
    fmuls f1, f1, f1
    fadds f4, f2, f1
    fcmpo cr0, f4, f0
    ble lbl_801B4848
    frsqrte f1, f4
    lfd f3, lbl_8027BF70(r2)
    lfd f2, lbl_8027BFC8(r2)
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
    stfs f0, 0x8(r1)
    lfs f4, 0x8(r1)
lbl_801B4848:
    lfs f0, 0x44(r1)
    frsp f1, f4
    lfs f3, 0x40(r1)
    fneg f2, f0
    lfs f0, 0x48(r1)
    stfs f4, 0x38(r1)
    fdivs f2, f2, f1
    fmuls f1, f3, f2
    fmuls f0, f0, f2
    stfs f1, 0x34(r1)
    stfs f0, 0x3c(r1)
lbl_801B4874:
    fneg f1, f31
    addi r3, r1, 0x4c
    addi r4, r1, 0x40
    bl PSMTXRotAxisRad
    addi r3, r1, 0x4c
    addi r4, r1, 0x34
    addi r5, r1, 0x28
    bl PSMTXMultVecSR
    mr r4, r31
    addi r3, r1, 0x28
    bl PSVECNormalize
    li r3, 0x1
lbl_801B48A4:
    psq_l f31, 0x98(r1), 0, 0
    lwz r0, 0xa4(r1)
    lfd f31, 0x90(r1)
    lwz r31, 0x8c(r1)
    lwz r30, 0x88(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void HSD_CObjGetUpVector() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x0
    stw r0, 0x14(r1)
    beq lbl_801B48E0
    cmplwi r4, 0x0
    bne lbl_801B48E8
lbl_801B48E0:
    li r3, 0x0
    b lbl_801B491C
lbl_801B48E8:
    lwz r0, 0x8(r3)
    clrlwi. r0, r0, 31
    beq lbl_801B4914
    lwz r5, 0x2c(r3)
    lwz r0, 0x30(r3)
    stw r5, 0x0(r4)
    stw r0, 0x4(r4)
    lwz r0, 0x34(r3)
    li r3, 0x1
    stw r0, 0x8(r4)
    b lbl_801B491C
lbl_801B4914:
    lfs f1, 0x2c(r3)
    bl roll2upvec
lbl_801B491C:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_CObjSetUpVector() {
    nofralloc
    stwu r1, -0x90(r1)
    mflr r0
    stw r0, 0x94(r1)
    stw r31, 0x8c(r1)
    stw r30, 0x88(r1)
    mr r30, r4
    stw r29, 0x84(r1)
    mr. r29, r3
    lis r3, lbl_80219BB8@ha
    addi r31, r3, lbl_80219BB8@l
    beq lbl_801B4C0C
    cmplwi r30, 0x0
    bne lbl_801B4964
    b lbl_801B4C0C
lbl_801B4964:
    lwz r0, 0x8(r29)
    clrlwi. r0, r0, 31
    beq lbl_801B4A54
    cmplwi r30, 0x0
    beq lbl_801B497C
    b lbl_801B4984
lbl_801B497C:
    li r0, -0x1
    b lbl_801B49DC
lbl_801B4984:
    lfs f0, 0x0(r30)
    lfd f1, lbl_8027BFA0(r2)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B49CC
    lfs f0, 0x4(r30)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B49CC
    lfs f0, 0x8(r30)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B49CC
    li r0, -0x1
    b lbl_801B49DC
lbl_801B49CC:
    mr r3, r30
    addi r4, r1, 0x38
    bl PSVECNormalize
    li r0, 0x0
lbl_801B49DC:
    cmpwi r0, 0x0
    beq lbl_801B4A00
    addi r3, r31, 0xf0
    crclr 6
    bl OSReport
    la r3, lbl_80276CC0(r13)
    li r4, 0x3d0
    la r5, lbl_80276CD0(r13)
    bl __assert
lbl_801B4A00:
    lfs f1, 0x2c(r29)
    lfs f0, 0x38(r1)
    fcmpu cr0, f1, f0
    bne lbl_801B4A30
    lfs f1, 0x30(r29)
    lfs f0, 0x3c(r1)
    fcmpu cr0, f1, f0
    bne lbl_801B4A30
    lfs f1, 0x34(r29)
    lfs f0, 0x40(r1)
    fcmpu cr0, f1, f0
    beq lbl_801B4C0C
lbl_801B4A30:
    mr r3, r29
    bl HSD_CObjSetMtxDirty
    lwz r3, 0x38(r1)
    lwz r0, 0x3c(r1)
    stw r3, 0x2c(r29)
    stw r0, 0x30(r29)
    lwz r0, 0x40(r1)
    stw r0, 0x34(r29)
    b lbl_801B4C0C
lbl_801B4A54:
    cmplwi r29, 0x0
    beq lbl_801B4A74
    lwz r0, 0x24(r29)
    cmplwi r0, 0x0
    beq lbl_801B4A74
    lwz r0, 0x28(r29)
    cmplwi r0, 0x0
    bne lbl_801B4A7C
lbl_801B4A74:
    li r0, 0x0
    b lbl_801B4B64
lbl_801B4A7C:
    cmplwi r29, 0x0
    bne lbl_801B4A94
    la r3, lbl_80276CC0(r13)
    li r4, 0x304
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B4A94:
    cmplwi r29, 0x0
    bne lbl_801B4AAC
    la r3, lbl_80276CC0(r13)
    li r4, 0x2d4
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B4AAC:
    lwz r3, 0x24(r29)
    addi r4, r1, 0x8
    bl HSD_WObjGetPosition
    cmplwi r29, 0x0
    bne lbl_801B4AD0
    la r3, lbl_80276CC0(r13)
    li r4, 0x2ec
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B4AD0:
    cmplwi r29, 0x0
    bne lbl_801B4AE8
    la r3, lbl_80276CC0(r13)
    li r4, 0x2bc
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B4AE8:
    lwz r3, 0x28(r29)
    addi r4, r1, 0x14
    bl HSD_WObjGetPosition
    addi r3, r1, 0x14
    addi r4, r1, 0x8
    addi r5, r1, 0x2c
    bl PSVECSubtract
    lfs f0, 0x2c(r1)
    lfd f1, lbl_8027BFA0(r2)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B4B4C
    lfs f0, 0x30(r1)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B4B4C
    lfs f0, 0x34(r1)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B4B4C
    li r0, -0x1
    b lbl_801B4B5C
lbl_801B4B4C:
    addi r3, r1, 0x2c
    mr r4, r3
    bl PSVECNormalize
    li r0, 0x0
lbl_801B4B5C:
    cntlzw r0, r0
    srwi r0, r0, 5
lbl_801B4B64:
    cmpwi r0, 0x0
    bne lbl_801B4B74
    lfs f1, lbl_8027BF78(r2)
    b lbl_801B4C04
lbl_801B4B74:
    mr r3, r30
    addi r4, r1, 0x2c
    bl PSQUATDotProduct
    fabs f1, f1
    lfs f2, lbl_8027BF7C(r2)
    lfs f0, lbl_8027BFA8(r2)
    frsp f1, f1
    fsubs f1, f2, f1
    fcmpo cr0, f1, f0
    bge lbl_801B4BA4
    lfs f1, lbl_8027BF78(r2)
    b lbl_801B4C04
lbl_801B4BA4:
    addi r3, r1, 0x44
    addi r4, r31, 0xd8
    addi r5, r31, 0xe4
    addi r6, r1, 0x2c
    bl C_MTXLookAt
    mr r4, r30
    addi r3, r1, 0x44
    addi r5, r1, 0x20
    bl PSMTXMultVecSR
    lfs f1, 0x20(r1)
    lfs f2, 0x24(r1)
    lfs f0, lbl_8027BF78(r2)
    fneg f1, f1
    fcmpu cr0, f0, f2
    bne lbl_801B4BFC
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_801B4BF4
    lfs f1, lbl_8027BFAC(r2)
    b lbl_801B4C04
lbl_801B4BF4:
    lfs f1, lbl_8027BFB0(r2)
    b lbl_801B4C04
lbl_801B4BFC:
    bl atan2
    frsp f1, f1
lbl_801B4C04:
    mr r3, r29
    bl HSD_CObjSetRoll
lbl_801B4C0C:
    lwz r0, 0x94(r1)
    lwz r31, 0x8c(r1)
    lwz r30, 0x88(r1)
    lwz r29, 0x84(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}

asm void HSD_CObjSetMtxDirty() {
    nofralloc
    lwz r0, 0x8(r3)
    oris r0, r0, 0xc000
    stw r0, 0x8(r3)
    blr
}

asm void HSD_CObjMtxIsDirty() {
    nofralloc
    lwz r0, 0x8(r3)
    li r4, 0x0
    rlwinm. r0, r0, 0, 1, 1
    bne lbl_801B4C78
    lwz r5, 0x24(r3)
    cmplwi r5, 0x0
    beq lbl_801B4C60
    lwz r0, 0x8(r5)
    rlwinm. r0, r0, 0, 30, 30
    bne lbl_801B4C78
lbl_801B4C60:
    lwz r3, 0x28(r3)
    cmplwi r3, 0x0
    beq lbl_801B4C7C
    lwz r0, 0x8(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_801B4C7C
lbl_801B4C78:
    li r4, 0x1
lbl_801B4C7C:
    mr r3, r4
    blr
}

asm void HSD_CObjGetViewingMtx() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    bl HSD_CObjGetViewingMtxPtr
    mr r4, r31
    bl PSMTXCopy
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_CObjGetInvViewingMtxPtrDirect() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r0, 0x8(r3)
    clrrwi. r0, r0, 31
    beq lbl_801B4D04
    lwz r0, 0x88(r31)
    cmplwi r0, 0x0
    bne lbl_801B4CEC
    bl HSD_MtxAlloc
    stw r3, 0x88(r31)
lbl_801B4CEC:
    lwz r4, 0x88(r31)
    addi r3, r31, 0x54
    bl PSMTXInverse
    mr r3, r31
    lis r4, 0x8000
    bl HSD_CObjClearFlags
lbl_801B4D04:
    lwz r0, 0x14(r1)
    lwz r3, 0x88(r31)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_CObjGetViewingMtxPtr() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bl HSD_CObjSetupViewingMtx
    lwz r0, 0x14(r1)
    addi r3, r31, 0x54
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_CObjGetInvViewingMtxPtr() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bl HSD_CObjSetupViewingMtx
    lwz r0, 0x8(r31)
    clrrwi. r0, r0, 31
    beq lbl_801B4D9C
    lwz r0, 0x88(r31)
    cmplwi r0, 0x0
    bne lbl_801B4D84
    bl HSD_MtxAlloc
    stw r3, 0x88(r31)
lbl_801B4D84:
    lwz r4, 0x88(r31)
    addi r3, r31, 0x54
    bl PSMTXInverse
    mr r3, r31
    lis r4, 0x8000
    bl HSD_CObjClearFlags
lbl_801B4D9C:
    lwz r0, 0x14(r1)
    lwz r3, 0x88(r31)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_CObjGetRoll() {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    stw r0, 0x84(r1)
    stw r31, 0x7c(r1)
    mr. r31, r3
    bne lbl_801B4DD4
    lfs f1, lbl_8027BF78(r2)
    b lbl_801B4FB8
lbl_801B4DD4:
    lwz r0, 0x8(r31)
    clrlwi. r0, r0, 31
    beq lbl_801B4FB4
    addi r4, r1, 0x38
    bl HSD_CObjGetUpVector
    cmpwi r3, 0x0
    bne lbl_801B4DF8
    lfs f1, lbl_8027BF78(r2)
    b lbl_801B4FB8
lbl_801B4DF8:
    cmplwi r31, 0x0
    beq lbl_801B4E18
    lwz r0, 0x24(r31)
    cmplwi r0, 0x0
    beq lbl_801B4E18
    lwz r0, 0x28(r31)
    cmplwi r0, 0x0
    bne lbl_801B4E20
lbl_801B4E18:
    li r0, 0x0
    b lbl_801B4F08
lbl_801B4E20:
    cmplwi r31, 0x0
    bne lbl_801B4E38
    la r3, lbl_80276CC0(r13)
    li r4, 0x304
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B4E38:
    cmplwi r31, 0x0
    bne lbl_801B4E50
    la r3, lbl_80276CC0(r13)
    li r4, 0x2d4
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B4E50:
    lwz r3, 0x24(r31)
    addi r4, r1, 0x8
    bl HSD_WObjGetPosition
    cmplwi r31, 0x0
    bne lbl_801B4E74
    la r3, lbl_80276CC0(r13)
    li r4, 0x2ec
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B4E74:
    cmplwi r31, 0x0
    bne lbl_801B4E8C
    la r3, lbl_80276CC0(r13)
    li r4, 0x2bc
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B4E8C:
    lwz r3, 0x28(r31)
    addi r4, r1, 0x14
    bl HSD_WObjGetPosition
    addi r3, r1, 0x14
    addi r4, r1, 0x8
    addi r5, r1, 0x2c
    bl PSVECSubtract
    lfs f0, 0x2c(r1)
    lfd f1, lbl_8027BFA0(r2)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B4EF0
    lfs f0, 0x30(r1)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B4EF0
    lfs f0, 0x34(r1)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B4EF0
    li r0, -0x1
    b lbl_801B4F00
lbl_801B4EF0:
    addi r3, r1, 0x2c
    mr r4, r3
    bl PSVECNormalize
    li r0, 0x0
lbl_801B4F00:
    cntlzw r0, r0
    srwi r0, r0, 5
lbl_801B4F08:
    cmpwi r0, 0x0
    bne lbl_801B4F18
    lfs f1, lbl_8027BF78(r2)
    b lbl_801B4FB8
lbl_801B4F18:
    addi r3, r1, 0x38
    addi r4, r1, 0x2c
    bl PSQUATDotProduct
    fabs f1, f1
    lfs f2, lbl_8027BF7C(r2)
    lfs f0, lbl_8027BFA8(r2)
    frsp f1, f1
    fsubs f1, f2, f1
    fcmpo cr0, f1, f0
    bge lbl_801B4F48
    lfs f1, lbl_8027BF78(r2)
    b lbl_801B4FB8
lbl_801B4F48:
    lis r3, lbl_80219C90@ha
    lis r5, lbl_80219C9C@ha
    addi r4, r3, lbl_80219C90@l
    addi r6, r1, 0x2c
    addi r3, r1, 0x44
    addi r5, r5, lbl_80219C9C@l
    bl C_MTXLookAt
    addi r3, r1, 0x44
    addi r4, r1, 0x38
    addi r5, r1, 0x20
    bl PSMTXMultVecSR
    lfs f1, 0x20(r1)
    lfs f2, 0x24(r1)
    lfs f0, lbl_8027BF78(r2)
    fneg f1, f1
    fcmpu cr0, f0, f2
    bne lbl_801B4FA8
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_801B4FA0
    lfs f1, lbl_8027BFAC(r2)
    b lbl_801B4FB8
lbl_801B4FA0:
    lfs f1, lbl_8027BFB0(r2)
    b lbl_801B4FB8
lbl_801B4FA8:
    bl atan2
    frsp f1, f1
    b lbl_801B4FB8
lbl_801B4FB4:
    lfs f1, 0x2c(r31)
lbl_801B4FB8:
    lwz r0, 0x84(r1)
    lwz r31, 0x7c(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void HSD_CObjSetRoll() {
    nofralloc
    stwu r1, -0xc0(r1)
    mflr r0
    stw r0, 0xc4(r1)
    stfd f31, 0xb0(r1)
    psq_st f31, 0xb8(r1), 0, 0
    stw r31, 0xac(r1)
    mr. r31, r3
    fmr f31, f1
    beq lbl_801B53D8
    lwz r3, 0x8(r31)
    clrlwi. r0, r3, 31
    beq lbl_801B53C0
    cmplwi r31, 0x0
    beq lbl_801B501C
    lwz r0, 0x24(r31)
    cmplwi r0, 0x0
    beq lbl_801B501C
    lwz r0, 0x28(r31)
    cmplwi r0, 0x0
    bne lbl_801B5024
lbl_801B501C:
    li r0, 0x0
    b lbl_801B50EC
lbl_801B5024:
    cmplwi r31, 0x0
    bne lbl_801B503C
    la r3, lbl_80276CC0(r13)
    li r4, 0x304
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B503C:
    mr r3, r31
    bl HSD_CObjGetEyePositionWObj
    addi r4, r1, 0x28
    bl HSD_WObjGetPosition
    cmplwi r31, 0x0
    bne lbl_801B5064
    la r3, lbl_80276CC0(r13)
    li r4, 0x2ec
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B5064:
    mr r3, r31
    bl HSD_CObjGetInterestWObj
    addi r4, r1, 0x34
    bl HSD_WObjGetPosition
    addi r3, r1, 0x34
    addi r4, r1, 0x28
    addi r5, r1, 0x40
    bl PSVECSubtract
    lfs f1, 0x40(r1)
    bl fn_8007A6F4
    lfd f0, lbl_8027BFA0(r2)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_801B50D4
    lfs f1, 0x44(r1)
    bl fn_8007A6F4
    lfd f0, lbl_8027BFA0(r2)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_801B50D4
    lfs f1, 0x48(r1)
    bl fn_8007A6F4
    lfd f0, lbl_8027BFA0(r2)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_801B50D4
    li r0, -0x1
    b lbl_801B50E4
lbl_801B50D4:
    addi r3, r1, 0x40
    mr r4, r3
    bl PSVECNormalize
    li r0, 0x0
lbl_801B50E4:
    cntlzw r0, r0
    srwi r0, r0, 5
lbl_801B50EC:
    cmpwi r0, 0x0
    beq lbl_801B5270
    lfs f3, 0x44(r1)
    lfd f2, lbl_8027BFB8(r2)
    fabs f1, f3
    lfd f0, lbl_8027BFC0(r2)
    frsp f1, f1
    fsub f1, f2, f1
    fcmpo cr0, f1, f0
    bge lbl_801B51AC
    lfs f1, 0x48(r1)
    fmuls f2, f3, f3
    lfs f0, lbl_8027BF78(r2)
    fmuls f1, f1, f1
    fadds f4, f2, f1
    fcmpo cr0, f4, f0
    ble lbl_801B517C
    frsqrte f1, f4
    lfd f3, lbl_8027BF70(r2)
    lfd f2, lbl_8027BFC8(r2)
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
    stfs f0, 0xc(r1)
    lfs f4, 0xc(r1)
lbl_801B517C:
    lfs f0, 0x40(r1)
    frsp f1, f4
    lfs f3, 0x44(r1)
    fneg f2, f0
    lfs f0, 0x48(r1)
    stfs f4, 0x4c(r1)
    fdivs f2, f2, f1
    fmuls f1, f3, f2
    fmuls f0, f0, f2
    stfs f1, 0x50(r1)
    stfs f0, 0x54(r1)
    b lbl_801B5244
lbl_801B51AC:
    lfs f0, 0x40(r1)
    lfs f1, 0x48(r1)
    fmuls f2, f0, f0
    lfs f0, lbl_8027BF78(r2)
    fmuls f1, f1, f1
    fadds f4, f2, f1
    fcmpo cr0, f4, f0
    ble lbl_801B5218
    frsqrte f1, f4
    lfd f3, lbl_8027BF70(r2)
    lfd f2, lbl_8027BFC8(r2)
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
    stfs f0, 0x8(r1)
    lfs f4, 0x8(r1)
lbl_801B5218:
    lfs f0, 0x44(r1)
    frsp f1, f4
    lfs f3, 0x40(r1)
    fneg f2, f0
    lfs f0, 0x48(r1)
    stfs f4, 0x50(r1)
    fdivs f2, f2, f1
    fmuls f1, f3, f2
    fmuls f0, f0, f2
    stfs f1, 0x4c(r1)
    stfs f0, 0x54(r1)
lbl_801B5244:
    fneg f1, f31
    addi r3, r1, 0x70
    addi r4, r1, 0x40
    bl PSMTXRotAxisRad
    addi r3, r1, 0x70
    addi r4, r1, 0x4c
    addi r5, r1, 0x58
    bl PSMTXMultVecSR
    addi r3, r1, 0x58
    addi r4, r1, 0x64
    bl PSVECNormalize
lbl_801B5270:
    cmplwi r31, 0x0
    beq lbl_801B53D8
    lwz r0, 0x8(r31)
    clrlwi. r0, r0, 31
    beq lbl_801B5364
    lfs f1, 0x64(r1)
    bl fn_8007A6F4
    lfd f0, lbl_8027BFA0(r2)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_801B52D4
    lfs f1, 0x68(r1)
    bl fn_8007A6F4
    lfd f0, lbl_8027BFA0(r2)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_801B52D4
    lfs f1, 0x6c(r1)
    bl fn_8007A6F4
    lfd f0, lbl_8027BFA0(r2)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_801B52D4
    li r0, -0x1
    b lbl_801B52E4
lbl_801B52D4:
    addi r3, r1, 0x64
    addi r4, r1, 0x1c
    bl PSVECNormalize
    li r0, 0x0
lbl_801B52E4:
    cmpwi r0, 0x0
    beq lbl_801B530C
    lis r3, lbl_80219CA8@ha
    addi r3, r3, lbl_80219CA8@l
    crclr 6
    bl OSReport
    la r3, lbl_80276CC0(r13)
    li r4, 0x3d0
    la r5, lbl_80276CD0(r13)
    bl __assert
lbl_801B530C:
    lfs f1, 0x2c(r31)
    lfs f0, 0x1c(r1)
    fcmpu cr0, f1, f0
    bne lbl_801B533C
    lfs f1, 0x30(r31)
    lfs f0, 0x20(r1)
    fcmpu cr0, f1, f0
    bne lbl_801B533C
    lfs f1, 0x34(r31)
    lfs f0, 0x24(r1)
    fcmpu cr0, f1, f0
    beq lbl_801B53D8
lbl_801B533C:
    lwz r0, 0x8(r31)
    oris r0, r0, 0xc000
    stw r0, 0x8(r31)
    lwz r3, 0x1c(r1)
    lwz r0, 0x20(r1)
    stw r3, 0x2c(r31)
    stw r0, 0x30(r31)
    lwz r0, 0x24(r1)
    stw r0, 0x34(r31)
    b lbl_801B53D8
lbl_801B5364:
    mr r3, r31
    addi r4, r1, 0x64
    bl upvec2roll
    fmr f31, f1
    cmplwi r31, 0x0
    beq lbl_801B53D8
    lwz r0, 0x8(r31)
    clrlwi. r0, r0, 31
    beq lbl_801B53A4
    mr r3, r31
    addi r4, r1, 0x10
    bl roll2upvec
    mr r3, r31
    addi r4, r1, 0x10
    bl HSD_CObjSetUpVector
    b lbl_801B53D8
lbl_801B53A4:
    lfs f0, 0x2c(r31)
    fcmpu cr0, f0, f31
    beq lbl_801B53B8
    mr r3, r31
    bl HSD_CObjSetMtxDirty
lbl_801B53B8:
    stfs f31, 0x2c(r31)
    b lbl_801B53D8
lbl_801B53C0:
    lfs f0, 0x2c(r31)
    fcmpu cr0, f0, f31
    beq lbl_801B53D4
    oris r0, r3, 0xc000
    stw r0, 0x8(r31)
lbl_801B53D4:
    stfs f31, 0x2c(r31)
lbl_801B53D8:
    psq_l f31, 0xb8(r1), 0, 0
    lwz r0, 0xc4(r1)
    lfd f31, 0xb0(r1)
    lwz r31, 0xac(r1)
    mtlr r0
    addi r1, r1, 0xc0
    blr
}

asm void HSD_CObjGetFov() {
    nofralloc
    cmplwi r3, 0x0
    beq lbl_801B5408
    lbz r0, 0x50(r3)
    cmplwi r0, 0x1
    beq lbl_801B5410
lbl_801B5408:
    lfs f1, lbl_8027BF78(r2)
    blr
lbl_801B5410:
    lfs f1, 0x40(r3)
    blr
}

asm void HSD_CObjSetFov() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    lbz r0, 0x50(r3)
    cmplwi r0, 0x1
    opword 0x41820008 /* beq +8: MWCC lo juntaría con el blr */
    blr
lbl_801B5430:
    stfs f1, 0x40(r3)
    blr
}

asm void HSD_CObjSetAspect() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    lbz r0, 0x50(r3)
    cmplwi r0, 0x1
    opword 0x41820008 /* beq +8: MWCC lo juntaría con el blr */
    blr
lbl_801B5450:
    stfs f1, 0x44(r3)
    blr
}

asm void HSD_CObjGetNear() {
    nofralloc
    cmplwi r3, 0x0
    bne lbl_801B5468
    lfs f1, lbl_8027BF78(r2)
    blr
lbl_801B5468:
    lfs f1, 0x38(r3)
    blr
}

asm void HSD_CObjSetNear() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    stfs f1, 0x38(r3)
    blr
}

asm void HSD_CObjGetFar() {
    nofralloc
    cmplwi r3, 0x0
    bne lbl_801B5490
    lfs f1, lbl_8027BF78(r2)
    blr
lbl_801B5490:
    lfs f1, 0x3c(r3)
    blr
}

asm void HSD_CObjSetFar() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    stfs f1, 0x3c(r3)
    blr
}

asm void HSD_CObjGetScissor() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    lwz r5, 0x1c(r3)
    lwz r0, 0x20(r3)
    stw r5, 0x0(r4)
    stw r0, 0x4(r4)
    blr
}

asm void HSD_CObjSetScissor() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    lwz r5, 0x0(r4)
    lwz r0, 0x4(r4)
    stw r5, 0x1c(r3)
    stw r0, 0x20(r3)
    blr
}

asm void HSD_CObjSetScissorx4() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    sth r4, 0x1c(r3)
    sth r5, 0x1e(r3)
    sth r6, 0x20(r3)
    sth r7, 0x22(r3)
    blr
}

asm void HSD_CObjGetViewportf() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    lwz r5, 0xc(r3)
    lwz r0, 0x10(r3)
    stw r5, 0x0(r4)
    stw r0, 0x4(r4)
    lwz r5, 0x14(r3)
    lwz r0, 0x18(r3)
    stw r5, 0x8(r4)
    stw r0, 0xc(r4)
    blr
}

asm void HSD_CObjSetViewport() {
    nofralloc
    cmplwi r3, 0x0
    stwu r1, -0x30(r1)
    beq lbl_801B55AC
    lha r0, 0x0(r4)
    lis r5, 0x4330
    stw r5, 0x8(r1)
    xoris r0, r0, 0x8000
    lfd f1, lbl_8027BF88(r2)
    stw r0, 0xc(r1)
    lfd f0, 0x8(r1)
    stw r5, 0x10(r1)
    fsubs f0, f0, f1
    stw r5, 0x18(r1)
    stfs f0, 0xc(r3)
    lha r0, 0x2(r4)
    stw r5, 0x20(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f1
    stfs f0, 0x10(r3)
    lha r0, 0x4(r4)
    xoris r0, r0, 0x8000
    stw r0, 0x1c(r1)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f1
    stfs f0, 0x14(r3)
    lha r0, 0x6(r4)
    xoris r0, r0, 0x8000
    stw r0, 0x24(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f1
    stfs f0, 0x18(r3)
lbl_801B55AC:
    addi r1, r1, 0x30
    blr
}

asm void HSD_CObjSetViewportfx4() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    stfs f1, 0xc(r3)
    stfs f2, 0x10(r3)
    stfs f3, 0x14(r3)
    stfs f4, 0x18(r3)
    blr
}

asm void HSD_CObjGetProjectionType() {
    nofralloc
    cmplwi r3, 0x0
    bne lbl_801B55E0
    li r3, 0x1
    blr
lbl_801B55E0:
    lbz r3, 0x50(r3)
    blr
}

asm void HSD_CObjSetProjectionType() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    stb r4, 0x50(r3)
    blr
}

asm void HSD_CObjSetPerspective() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    li r0, 0x1
    stb r0, 0x50(r3)
    stfs f1, 0x40(r3)
    stfs f2, 0x44(r3)
    blr
}

asm void HSD_CObjSetFrustum() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    li r0, 0x2
    stb r0, 0x50(r3)
    stfs f1, 0x40(r3)
    stfs f2, 0x44(r3)
    stfs f3, 0x48(r3)
    stfs f4, 0x4c(r3)
    blr
}

asm void HSD_CObjSetOrtho() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    li r0, 0x3
    stb r0, 0x50(r3)
    stfs f1, 0x40(r3)
    stfs f2, 0x44(r3)
    stfs f3, 0x48(r3)
    stfs f4, 0x4c(r3)
    blr
}

asm void HSD_CObjGetFlags() {
    nofralloc
    lwz r3, 0x8(r3)
    blr
}

asm void HSD_CObjSetFlags() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    lwz r0, 0x8(r3)
    or r0, r0, r4
    stw r0, 0x8(r3)
    blr
}

asm void HSD_CObjClearFlags() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    lwz r0, 0x8(r3)
    andc r0, r0, r4
    stw r0, 0x8(r3)
    blr
}

asm void HSD_CObjGetCurrent() {
    nofralloc
    lwz r3, lbl_80277974(r13)
    blr
}

asm void HSD_CObjAlloc() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    lwz r3, lbl_80277970(r13)
    cmplwi r3, 0x0
    beq lbl_801B56BC
    b lbl_801B56C4
lbl_801B56BC:
    lis r3, lbl_80219BB8@ha
    addi r3, r3, lbl_80219BB8@l
lbl_801B56C4:
    bl hsdNew
    mr. r31, r3
    bne lbl_801B56E0
    la r3, lbl_80276CC0(r13)
    li r4, 0x790
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B56E0:
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void CObjLoad() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    mr r31, r4
    stw r30, 0x28(r1)
    mr. r30, r3
    lhz r0, 0x4(r4)
    stw r0, 0x8(r3)
    lhz r3, 0x4(r4)
    beq lbl_801B5730
    lwz r0, 0x8(r30)
    rlwimi r3, r0, 0, 0, 1
    stw r3, 0x8(r30)
lbl_801B5730:
    cmplwi r30, 0x0
    beq lbl_801B57B0
    lha r0, 0x8(r31)
    lis r3, 0x4330
    stw r3, 0x8(r1)
    xoris r0, r0, 0x8000
    lfd f1, lbl_8027BF88(r2)
    stw r0, 0xc(r1)
    lfd f0, 0x8(r1)
    stw r3, 0x10(r1)
    fsubs f0, f0, f1
    stw r3, 0x18(r1)
    stfs f0, 0xc(r30)
    lha r0, 0xa(r31)
    stw r3, 0x20(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f1
    stfs f0, 0x10(r30)
    lha r0, 0xc(r31)
    xoris r0, r0, 0x8000
    stw r0, 0x1c(r1)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f1
    stfs f0, 0x14(r30)
    lha r0, 0xe(r31)
    xoris r0, r0, 0x8000
    stw r0, 0x24(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f1
    stfs f0, 0x18(r30)
lbl_801B57B0:
    cmplwi r30, 0x0
    beq lbl_801B57C8
    lwz r3, 0x10(r31)
    lwz r0, 0x14(r31)
    stw r3, 0x1c(r30)
    stw r0, 0x20(r30)
lbl_801B57C8:
    lwz r3, 0x24(r30)
    lwz r4, 0x18(r31)
    bl HSD_WObjInit
    lwz r3, 0x28(r30)
    lwz r4, 0x1c(r31)
    bl HSD_WObjInit
    cmplwi r30, 0x0
    lfs f0, 0x28(r31)
    beq lbl_801B57F0
    stfs f0, 0x38(r30)
lbl_801B57F0:
    cmplwi r30, 0x0
    lfs f0, 0x2c(r31)
    beq lbl_801B5800
    stfs f0, 0x3c(r30)
lbl_801B5800:
    lhz r0, 0x4(r31)
    clrlwi. r0, r0, 31
    beq lbl_801B5838
    lwz r4, 0x24(r31)
    cmplwi r4, 0x0
    beq lbl_801B5824
    mr r3, r30
    bl HSD_CObjSetUpVector
    b lbl_801B5844
lbl_801B5824:
    lis r4, lbl_80219CE0@ha
    mr r3, r30
    addi r4, r4, lbl_80219CE0@l
    bl HSD_CObjSetUpVector
    b lbl_801B5844
lbl_801B5838:
    lfs f1, 0x20(r31)
    mr r3, r30
    bl HSD_CObjSetRoll
lbl_801B5844:
    lhz r0, 0x6(r31)
    cmpwi r0, 0x2
    beq lbl_801B58C4
    bge lbl_801B5860
    cmpwi r0, 0x1
    bge lbl_801B586C
    b lbl_801B58F8
lbl_801B5860:
    cmpwi r0, 0x4
    bge lbl_801B58F8
    b lbl_801B5890
lbl_801B586C:
    cmplwi r30, 0x0
    lfs f1, 0x34(r31)
    lfs f0, 0x30(r31)
    beq lbl_801B5908
    li r0, 0x1
    stb r0, 0x50(r30)
    stfs f0, 0x40(r30)
    stfs f1, 0x44(r30)
    b lbl_801B5908
lbl_801B5890:
    cmplwi r30, 0x0
    lfs f3, 0x3c(r31)
    lfs f2, 0x38(r31)
    lfs f1, 0x34(r31)
    lfs f0, 0x30(r31)
    beq lbl_801B5908
    li r0, 0x3
    stb r0, 0x50(r30)
    stfs f0, 0x40(r30)
    stfs f1, 0x44(r30)
    stfs f2, 0x48(r30)
    stfs f3, 0x4c(r30)
    b lbl_801B5908
lbl_801B58C4:
    cmplwi r30, 0x0
    lfs f3, 0x3c(r31)
    lfs f2, 0x38(r31)
    lfs f1, 0x34(r31)
    lfs f0, 0x30(r31)
    beq lbl_801B5908
    li r0, 0x2
    stb r0, 0x50(r30)
    stfs f0, 0x40(r30)
    stfs f1, 0x44(r30)
    stfs f2, 0x48(r30)
    stfs f3, 0x4c(r30)
    b lbl_801B5908
lbl_801B58F8:
    la r3, lbl_80276CC0(r13)
    li r4, 0x7be
    la r5, lbl_80276CD0(r13)
    bl __assert
lbl_801B5908:
    lwz r0, 0x34(r1)
    li r3, 0x0
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void HSD_CObjLoadDesc() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr. r30, r3
    beq lbl_801B59CC
    lwz r3, 0x0(r30)
    cmplwi r3, 0x0
    beq lbl_801B5958
    bl hsdSearchClassInfo
    cmplwi r3, 0x0
    bne lbl_801B5990
lbl_801B5958:
    lwz r3, lbl_80277970(r13)
    cmplwi r3, 0x0
    beq lbl_801B5968
    b lbl_801B5970
lbl_801B5968:
    lis r3, lbl_80219BB8@ha
    addi r3, r3, lbl_80219BB8@l
lbl_801B5970:
    bl hsdNew
    mr. r31, r3
    bne lbl_801B59AC
    la r3, lbl_80276CC0(r13)
    li r4, 0x790
    la r5, lbl_80276CC8(r13)
    bl __assert
    b lbl_801B59AC
lbl_801B5990:
    bl hsdNew
    mr. r31, r3
    bne lbl_801B59AC
    la r3, lbl_80276CC0(r13)
    li r4, 0x7e5
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B59AC:
    lwz r5, 0x0(r31)
    mr r3, r31
    mr r4, r30
    lwz r12, 0x3c(r5)
    mtctr r12
    bctrl
    mr r3, r31
    b lbl_801B59D0
lbl_801B59CC:
    li r3, 0x0
lbl_801B59D0:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void CObjInit() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_80219BB8@ha
    stw r0, 0x14(r1)
    addi r4, r4, lbl_80219BB8@l
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r4, 0x14(r4)
    lwz r12, 0x2c(r4)
    mtctr r12
    bctrl
    cmpwi r3, 0x0
    bge lbl_801B5A20
    b lbl_801B5A48
lbl_801B5A20:
    cmplwi r31, 0x0
    beq lbl_801B5A34
    lwz r0, 0x8(r31)
    oris r0, r0, 0xc000
    stw r0, 0x8(r31)
lbl_801B5A34:
    bl HSD_WObjAlloc
    stw r3, 0x24(r31)
    bl HSD_WObjAlloc
    stw r3, 0x28(r31)
    li r3, 0x0
lbl_801B5A48:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void CObjRelease() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    stw r30, 0x8(r1)
    lwz r3, 0x84(r3)
    bl HSD_AObjRemove
    cmplwi r31, 0x0
    bne lbl_801B5A94
    la r3, lbl_80276CC0(r13)
    li r4, 0x2d4
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B5A94:
    lwz r30, 0x24(r31)
    cmplwi r30, 0x0
    beq lbl_801B5B0C
    lis r3, 0x1
    lhz r4, 0x4(r30)
    subi r0, r3, 0x1
    clrlwi r0, r0, 16
    subf r0, r4, r0
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801B5AC4
    b lbl_801B5AD4
lbl_801B5AC4:
    subi r3, r4, 0x1
    cntlzw r0, r4
    sth r3, 0x4(r30)
    srwi r0, r0, 5
lbl_801B5AD4:
    cmpwi r0, 0x0
    beq lbl_801B5B0C
    cmplwi r30, 0x0
    beq lbl_801B5B0C
    lwz r4, 0x0(r30)
    mr r3, r30
    lwz r12, 0x30(r4)
    mtctr r12
    bctrl
    lwz r4, 0x0(r30)
    mr r3, r30
    lwz r12, 0x34(r4)
    mtctr r12
    bctrl
lbl_801B5B0C:
    cmplwi r31, 0x0
    bne lbl_801B5B24
    la r3, lbl_80276CC0(r13)
    li r4, 0x2bc
    la r5, lbl_80276CC8(r13)
    bl __assert
lbl_801B5B24:
    lwz r30, 0x28(r31)
    cmplwi r30, 0x0
    beq lbl_801B5B9C
    lis r3, 0x1
    lhz r4, 0x4(r30)
    subi r0, r3, 0x1
    clrlwi r0, r0, 16
    subf r0, r4, r0
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801B5B54
    b lbl_801B5B64
lbl_801B5B54:
    subi r3, r4, 0x1
    cntlzw r0, r4
    sth r3, 0x4(r30)
    srwi r0, r0, 5
lbl_801B5B64:
    cmpwi r0, 0x0
    beq lbl_801B5B9C
    cmplwi r30, 0x0
    beq lbl_801B5B9C
    lwz r4, 0x0(r30)
    mr r3, r30
    lwz r12, 0x30(r4)
    mtctr r12
    bctrl
    lwz r4, 0x0(r30)
    mr r3, r30
    lwz r12, 0x34(r4)
    mtctr r12
    bctrl
lbl_801B5B9C:
    lwz r3, 0x88(r31)
    cmplwi r3, 0x0
    beq lbl_801B5BAC
    bl HSD_MtxFree
lbl_801B5BAC:
    lis r4, lbl_80219BB8@ha
    mr r3, r31
    addi r4, r4, lbl_80219BB8@l
    lwz r4, 0x14(r4)
    lwz r12, 0x30(r4)
    mtctr r12
    bctrl
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void CObjAmnesia() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r0, lbl_80277970(r13)
    cmplw r3, r0
    bne lbl_801B5C00
    li r0, 0x0
    stw r0, lbl_80277970(r13)
lbl_801B5C00:
    lis r4, lbl_80219BB8@ha
    addi r0, r4, lbl_80219BB8@l
    cmplw r3, r0
    bne lbl_801B5C18
    li r0, 0x0
    stw r0, lbl_80277974(r13)
lbl_801B5C18:
    lis r4, lbl_80219BB8@ha
    addi r4, r4, lbl_80219BB8@l
    lwz r4, 0x14(r4)
    lwz r12, 0x38(r4)
    mtctr r12
    bctrl
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void CObjInfoInit() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_80219BB8@ha
    lis r3, lbl_8021ACA0@ha
    stw r0, 0x14(r1)
    li r7, 0x44
    li r8, 0x8c
    stw r31, 0xc(r1)
    addi r31, r4, lbl_80219BB8@l
    addi r4, r3, lbl_8021ACA0@l
    addi r3, r31, 0x0
    addi r5, r31, 0x134
    addi r6, r31, 0x14c
    bl hsdInitClassInfo
    lis r7, CObjInit@ha
    lis r6, CObjRelease@ha
    lis r5, CObjAmnesia@ha
    lis r4, CObjLoad@ha
    lis r3, CObjUpdateFunc@ha
    addi r8, r7, CObjInit@l
    addi r7, r31, 0x0
    addi r6, r6, CObjRelease@l
    addi r5, r5, CObjAmnesia@l
    addi r4, r4, CObjLoad@l
    addi r0, r3, CObjUpdateFunc@l
    stw r8, 0x2c(r7)
    stw r6, 0x30(r7)
    stw r5, 0x38(r7)
    stw r4, 0x3c(r7)
    stw r0, 0x40(r7)
    lwz r31, 0xc(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* RKO (27/09/26 15:38) — T5.38: C del port de la clase CObj, ojo/objetivo/roll, parámetros de proyección y la cámara actual
 * (matriz de vista con LookAt). Lo que solo programa GX (viewport, scissor, proyección de SetCurrent; las mitades de
 * campo) queda para F7; el modo vector-up (+8 & 1) solo en lo que lo usa GetUpVector/SetRoll; sin carga desde
 * descriptor ni animación. */
/* RKO (24/10/26 19:52) — T7.10 (A1): SetCurrent ya programa GX (viewport, scissor y proyección de las pasadas 0 y 3, más
 * abajo); las mitades de campo (pasadas 1 y 2, setupTop/BottomHalfCamera) siguen sin portar (ningún escenario las alcanza).
 * RKO (04/11/26 19:56) — T5.80 (P4): ya tienen C (al final del fichero, con CObjUpdateFunc, upvec2roll y HSD_CObjSetUpVector). */
#include "sysdolphin/class.h"
#include "sysdolphin/jobj.h"
#include "guest/ppcfp.h"
#include <math.h>
#include <string.h> /* RKO (24/10/26 19:52) — T7.10 (A1): memset (cobj_proyeccion) */

/* los vectores y matrices locales son gf32 (big-endian, como en la RAM de consola) y se pasan como void* a funciones
 * que los leen en big-endian: el aviso de orden de escalares no aplica */
#pragma GCC diagnostic ignored "-Wscalar-storage-order"

typedef struct DISC_STRUCT HSD_CObj {
    u32 class_info;            /* 0x00 */
    u16 ref_count;             /* 0x04 */
    u16 ref_count_individual;  /* 0x06 */
    u32 flags;                 /* 0x08 1 = vector up (si no, roll), 2 = vista fija, 0x40000000 vista sucia,
                                *      0x80000000 inversa sucia */
    f32 viewport[4];           /* 0x0C izquierda, derecha, arriba, abajo */
    u16 scissor[4];            /* 0x1C izquierda, derecha, arriba, abajo */
    u32 eye;                   /* 0x24 HSD_WObj */
    u32 interest;              /* 0x28 HSD_WObj */
    f32 up[3];                 /* 0x2C up[0] = roll en modo roll */
    f32 near_, far_;           /* 0x38 */
    f32 proj[4];               /* 0x40 perspectiva: fov, aspecto; frustum/orto: arriba, abajo, izquierda, derecha */
    u8 proj_type;              /* 0x50 1 perspectiva, 2 frustum, 3 ortográfica */
    u8 pad51[3];
    f32 view_mtx[12];          /* 0x54 */
    u32 aobj;                  /* 0x84 */
    u32 inv_mtx;               /* 0x88 */
} HSD_CObj;
GMEM_ASSERT_SIZE(HSD_CObj, 0x8C);

typedef struct DISC_STRUCT HSD_CObjInfo {
    HSD_ClassInfo parent;
    u32 load;                  /* 0x3C */
    u32 update;                /* 0x40 */
} HSD_CObjInfo;
GMEM_ASSERT_SIZE(HSD_CObjInfo, 0x44);

#define WOBJ_FLAGS(w) (((gu32*)(DP(u8, (w)) + 8))->v)

extern HSD_CObjInfo lbl_80219BB8;   /* hsdCObj */
extern HSD_ClassInfo lbl_8021ACA0;  /* hsdObj */
extern gu32 lbl_80277970;           /* clase por defecto */
extern gu32 lbl_80277974;           /* cámara actual */
extern char lbl_80276CC0[], lbl_80276CC8[], lbl_80219C50[];
extern gf32 lbl_8027BF78;           /* 0.0 */
extern gf32 lbl_8027BF7C;           /* 1.0 */
extern gf64 lbl_8027BF70;           /* 0.5 */
extern gf64 lbl_8027BFA0;           /* épsilon de vector nulo */
extern gf64 lbl_8027BFB8;           /* 1.0 */
extern gf64 lbl_8027BFC0;           /* umbral de up casi vertical */
extern gf64 lbl_8027BFC8;           /* 3.0 */
void __assert(char* file, int line, char* expr);
void HSD_Panic(char* file, int line, char* msg);
void* HSD_WObjAlloc(void);
void HSD_WObjSetPosition(void* w, const void* v);
void HSD_WObjGetPosition(void* w, void* v);
void HSD_MtxFree(void* m);
u32 HSD_SetCurrentRenderPass(void);
void _HSD_ZListClear(void);
void _HSD_ZListSort(void);
void _HSD_ZListDisp(void);
s32 setupTopHalfCamera(HSD_CObj* c);
s32 setupBottomHalfCamera(HSD_CObj* c);
void PSMTXCopy(const f32* src, f32* dst);
void PSVECSubtract(const void* a, const void* b, void* d);
void PSVECNormalize(const void* s, void* d);
void C_MTXLookAt(f32* m, const void* cam, const void* up, const void* target);
void PSMTXRotAxisRad(f32* m, const void* axis, f32 rad);
void PSMTXMultVecSR(const f32* m, const void* src, void* dst);
s32 CObjInit(HSD_CObj* c);
void CObjRelease(HSD_CObj* c);
void CObjAmnesia(HSD_ClassInfo* info);
s32 CObjLoad(HSD_CObj* c, void* desc);
void CObjUpdateFunc(void* obj, u32 type, void* val);

#define PARENT() DP(HSD_ClassInfo, lbl_80219BB8.parent.parent)

void CObjInfoInit(void) {
    hsdInitClassInfo(&lbl_80219BB8.parent, &lbl_8021ACA0, GP_RAW(char, GA_RAW(&lbl_80219BB8) + 0x134),
                     GP_RAW(char, GA_RAW(&lbl_80219BB8) + 0x14C), sizeof(HSD_CObjInfo), sizeof(HSD_CObj));
    lbl_80219BB8.parent.init = GFNU(CObjInit);
    lbl_80219BB8.parent.release = GFNU(CObjRelease);
    lbl_80219BB8.parent.amnesia = GFNU(CObjAmnesia);
    lbl_80219BB8.load = GFNU(CObjLoad);
    lbl_80219BB8.update = GFNU(CObjUpdateFunc);
}

s32 CObjInit(HSD_CObj* c) {
    s32 r = GFNCALL(s32 (*)(void*), PARENT()->init)(c);

    if (r < 0) return r;
    if (c != NULL) c->flags |= 0xC0000000;
    DP_SET(c->eye, HSD_WObjAlloc());
    DP_SET(c->interest, HSD_WObjAlloc());
    return 0;
}

/* soltar una referencia de un objeto de HSD (0xFFFF = sin cuenta); a cero, release + destroy de su clase */
static void obj_unref(u32 addr) {
    u8* o = DP(u8, addr);
    gu16* rc;
    s32 last;

    if (o == NULL) return;
    rc = (gu16*)(o + 4);
    if (rc->v == 0xFFFF) {
        last = 1;
    } else {
        last = rc->v == 0;
        rc->v = (u16)(rc->v - 1);
    }
    if (last) {
        HSD_ClassInfo* ci = DP(HSD_ClassInfo, ((gu32*)o)->v);

        GFNCALL(void (*)(void*), ci->release)(o);
        ci = DP(HSD_ClassInfo, ((gu32*)o)->v);
        GFNCALL(void (*)(void*), ci->destroy)(o);
    }
}

void CObjRelease(HSD_CObj* c) {
    HSD_AObjRemove(DP(void, c->aobj));
    obj_unref(c->eye);
    obj_unref(c->interest);
    if (c->inv_mtx != 0) HSD_MtxFree(DP(void, c->inv_mtx));
    GFNCALL(void (*)(void*), PARENT()->release)(c);
}

void CObjAmnesia(HSD_ClassInfo* info) {
    if (GADDR(info) == lbl_80277970.v) lbl_80277970.v = 0;
    if (info == &lbl_80219BB8.parent) lbl_80277974.v = 0;
    GFNCALL(void (*)(HSD_ClassInfo*), PARENT()->amnesia)(info);
}

HSD_CObj* HSD_CObjAlloc(void) {
    HSD_ClassInfo* info = lbl_80277970.v != 0 ? DP(HSD_ClassInfo, lbl_80277970.v) : &lbl_80219BB8.parent;
    HSD_CObj* c = (HSD_CObj*)hsdNew(info);

    if (c == NULL) __assert(lbl_80276CC0, 0x790, lbl_80276CC8);
    return c;
}

void* HSD_CObjGetEyePositionWObj(HSD_CObj* c) {
    if (c == NULL) __assert(lbl_80276CC0, 0x2D4, lbl_80276CC8);
    return DP(void, c->eye);
}

void* HSD_CObjGetInterestWObj(HSD_CObj* c) {
    if (c == NULL) __assert(lbl_80276CC0, 0x2BC, lbl_80276CC8);
    return DP(void, c->interest);
}

void HSD_CObjGetEyePosition(HSD_CObj* c, void* v) { HSD_WObjGetPosition(HSD_CObjGetEyePositionWObj(c), v); }
void HSD_CObjSetEyePosition(HSD_CObj* c, const void* v) { HSD_WObjSetPosition(HSD_CObjGetEyePositionWObj(c), v); }
void HSD_CObjGetInterest(HSD_CObj* c, void* v) { HSD_WObjGetPosition(HSD_CObjGetInterestWObj(c), v); }
void HSD_CObjSetInterest(HSD_CObj* c, const void* v) { HSD_WObjSetPosition(HSD_CObjGetInterestWObj(c), v); }

/* dirección de la mirada normalizada; 0 si ojo y objetivo coinciden (o falta alguno) */
static s32 cobj_look_dir(HSD_CObj* c, gf32* dir) {
    gf32 eye[3], at[3];
    f64 eps;

    if (c == NULL || c->eye == 0 || c->interest == 0) return 0;
    HSD_CObjGetEyePosition(c, eye);
    HSD_CObjGetInterest(c, at);
    PSVECSubtract(at, eye, dir);
    eps = lbl_8027BFA0.v;
    if (fabsf(dir[0].v) <= eps && fabsf(dir[1].v) <= eps && fabsf(dir[2].v) <= eps) return 0;
    PSVECNormalize(dir, dir);
    return 1;
}

/* sqrtf en línea de MSL: frsqrte y 3 pasos de Newton en doble */
static f32 cobj_sqrtf(f32 x) {
    if (x > lbl_8027BF78.v) {
        f64 half = lbl_8027BF70.v, three = lbl_8027BFC8.v;
        f64 r = PPC_FRSQRTE(x);
        f64 t;
        int k;

        for (k = 0; k < 3; k++) {
            t = r * r;
            r = half * r;
            t = -PPC_FMSUB(x, t, three);
            r = r * t;
        }
        return (f32)(x * r);
    }
    return x;
}

/* vector up a partir del roll: perpendicular a la mirada, girado -roll alrededor de ella */
s32 roll2upvec(HSD_CObj* c, void* up, f32 roll) {
    gf32 dir[3], perp[3], r[3];
    gf32 m[12];

    if (!cobj_look_dir(c, dir)) return 0;
    if ((f32)(lbl_8027BFB8.v - (f64)(f32)fabsf(dir[1].v)) < lbl_8027BFC0.v) {
        f32 len = cobj_sqrtf(dir[1].v * dir[1].v + dir[2].v * dir[2].v);
        f32 k = -dir[0].v / len;

        perp[0].v = len;
        perp[1].v = dir[1].v * k;
        perp[2].v = dir[2].v * k;
    } else {
        f32 len = cobj_sqrtf(dir[0].v * dir[0].v + dir[2].v * dir[2].v);
        f32 k = -dir[1].v / len;

        perp[1].v = len;
        perp[0].v = dir[0].v * k;
        perp[2].v = dir[2].v * k;
    }
    PSMTXRotAxisRad((f32*)m, dir, -roll);
    PSMTXMultVecSR((f32*)m, perp, r);
    PSVECNormalize(r, up);
    return 1;
}

s32 HSD_CObjGetUpVector(HSD_CObj* c, void* v) {
    gf32* up = (gf32*)v;

    if (c == NULL || up == NULL) return 0;
    if (c->flags & 1) {
        up[0].v = c->up[0];
        up[1].v = c->up[1];
        up[2].v = c->up[2];
        return 1;
    }
    return roll2upvec(c, up, c->up[0]);
}

void HSD_CObjSetMtxDirty(HSD_CObj* c) { c->flags |= 0xC0000000; }

extern char lbl_80219CA8[];         /* "illegal up vector.\n" */
extern char lbl_80276CD0[];         /* "0" */
void OSReport(const char* fmt, ...);

void HSD_CObjSetRoll(HSD_CObj* c, f32 roll) {
    if (c == NULL) return;
    if (c->flags & 1) {
        gf32 up[3], n[3];
        f64 eps = lbl_8027BFA0.v;

        up[0].v = up[1].v = up[2].v = 0.0f;   /* el original deja la pila sin tocar si no hay mirada */
        n[0].v = n[1].v = n[2].v = 0.0f;
        roll2upvec(c, up, roll);
        if (fabsf(up[0].v) <= eps && fabsf(up[1].v) <= eps && fabsf(up[2].v) <= eps) {
            /* RKO (04/11/26 18:52) — T5.80 (P4): como el asm (HSD_CObjSetUpVector en línea): primero OSReport("illegal up vector.")
             * y el aserto con el texto "0" (lbl_80276CD0; aquí decía "cobj", lbl_80276CC8: lo vio ppcdiff), y luego sigue.
             * En la consola __assert no vuelve (HSD_Panic → OSPanic); si volviera, el asm compararía con n sin escribir
             * (pila sin iniciar): aquí n = 0, lo que ve ppcdiff, que arranca cada caso con la pila del intérprete a 0. */
            OSReport(lbl_80219CA8);
            __assert(lbl_80276CC0, 0x3D0, lbl_80276CD0);
        } else {
            PSVECNormalize(up, n);
        }
        if (c->up[0] != n[0].v || c->up[1] != n[1].v || c->up[2] != n[2].v) {
            c->flags |= 0xC0000000;
            ((gu32*)c->up)[0].v = ((gu32*)n)[0].v;   /* lwz/stw: copia de bits */
            ((gu32*)c->up)[1].v = ((gu32*)n)[1].v;
            ((gu32*)c->up)[2].v = ((gu32*)n)[2].v;
        }
        return;
    }
    if (c->up[0] != roll) c->flags |= 0xC0000000;
    c->up[0] = roll;
}

s32 HSD_CObjMtxIsDirty(HSD_CObj* c) {
    if (c->flags & 0x40000000) return 1;
    if (c->eye != 0 && (WOBJ_FLAGS(c->eye) & 2)) return 1;
    if (c->interest != 0 && (WOBJ_FLAGS(c->interest) & 2)) return 1;
    return 0;
}

void HSD_CObjSetupViewingMtx(HSD_CObj* c) {
    gf32 eye[3], up[3], at[3];

    if ((c->flags & 2) || !HSD_CObjMtxIsDirty(c)) return;
    HSD_CObjGetEyePosition(c, eye);
    if (!HSD_CObjGetUpVector(c, up)) {
        up[0].v = lbl_8027BF78.v;
        up[1].v = lbl_8027BF7C.v;
        up[2].v = lbl_8027BF78.v;
    }
    HSD_CObjGetInterest(c, at);
    C_MTXLookAt(c->view_mtx, eye, up, at);
    WOBJ_FLAGS(c->eye) &= ~2u;
    WOBJ_FLAGS(c->interest) &= ~2u;
    c->flags &= ~0x40000000u;
    c->flags |= 0x80000000u;
}

f32* HSD_CObjGetViewingMtxPtr(HSD_CObj* c) {
    HSD_CObjSetupViewingMtx(c);
    return c->view_mtx;
}

void HSD_CObjGetViewingMtx(void* c, Mtx m) { PSMTXCopy(HSD_CObjGetViewingMtxPtr((HSD_CObj*)c), (f32*)m); }

u32 HSD_CObjGetFlags(HSD_CObj* c) { return c->flags; }

void HSD_CObjSetFlags(HSD_CObj* c, u32 f) {
    if (c != NULL) c->flags |= f;
}

void HSD_CObjClearFlags(HSD_CObj* c, u32 f) {
    if (c != NULL) c->flags &= ~f;
}

f32 HSD_CObjGetFov(HSD_CObj* c) { return (c == NULL || c->proj_type != 1) ? lbl_8027BF78.v : c->proj[0]; }

void HSD_CObjSetFov(HSD_CObj* c, f32 v) {
    if (c != NULL && c->proj_type == 1) c->proj[0] = v;
}

void HSD_CObjSetAspect(HSD_CObj* c, f32 v) {
    if (c != NULL && c->proj_type == 1) c->proj[1] = v;
}

f32 HSD_CObjGetNear(HSD_CObj* c) { return c == NULL ? lbl_8027BF78.v : c->near_; }

void HSD_CObjSetNear(HSD_CObj* c, f32 v) {
    if (c != NULL) c->near_ = v;
}

f32 HSD_CObjGetFar(HSD_CObj* c) { return c == NULL ? lbl_8027BF78.v : c->far_; }

void HSD_CObjSetFar(HSD_CObj* c, f32 v) {
    if (c != NULL) c->far_ = v;
}

void HSD_CObjGetScissor(HSD_CObj* c, void* v) {
    if (c != NULL) {
        ((gu32*)v)[0].v = ((gu32*)c->scissor)[0].v;
        ((gu32*)v)[1].v = ((gu32*)c->scissor)[1].v;
    }
}

void HSD_CObjSetScissor(HSD_CObj* c, const void* v) {
    if (c != NULL) {
        ((gu32*)c->scissor)[0].v = ((const gu32*)v)[0].v;
        ((gu32*)c->scissor)[1].v = ((const gu32*)v)[1].v;
    }
}

void HSD_CObjSetScissorx4(HSD_CObj* c, u16 l, u16 r, u16 t, u16 b) {
    if (c == NULL) return;
    c->scissor[0] = l;
    c->scissor[1] = r;
    c->scissor[2] = t;
    c->scissor[3] = b;
}

void HSD_CObjGetViewportf(HSD_CObj* c, void* v) {
    if (c != NULL) {
        s32 k;

        for (k = 0; k < 4; k++) ((gf32*)v)[k].v = c->viewport[k];
    }
}

void HSD_CObjSetViewport(HSD_CObj* c, const void* v) {
    if (c != NULL) {
        s32 k;

        for (k = 0; k < 4; k++) c->viewport[k] = (f32)((const gs16*)v)[k].v; /* lha: con signo (T5.53) */
    }
}

void HSD_CObjSetViewportfx4(HSD_CObj* c, f32 l, f32 r, f32 t, f32 b) {
    if (c == NULL) return;
    c->viewport[0] = l;
    c->viewport[1] = r;
    c->viewport[2] = t;
    c->viewport[3] = b;
}

u8 HSD_CObjGetProjectionType(HSD_CObj* c) { return c == NULL ? 1 : c->proj_type; }

void HSD_CObjSetProjectionType(HSD_CObj* c, s32 t) {
    if (c != NULL) c->proj_type = (u8)t;
}

void HSD_CObjSetPerspective(HSD_CObj* c, f32 fov, f32 aspect) {
    if (c == NULL) return;
    c->proj_type = 1;
    c->proj[0] = fov;
    c->proj[1] = aspect;
}

static void cobj_set_proj4(HSD_CObj* c, u8 type, f32 t, f32 b, f32 l, f32 r) {
    if (c == NULL) return;
    c->proj_type = type;
    c->proj[0] = t;
    c->proj[1] = b;
    c->proj[2] = l;
    c->proj[3] = r;
}

void HSD_CObjSetFrustum(HSD_CObj* c, f32 t, f32 b, f32 l, f32 r) { cobj_set_proj4(c, 2, t, b, l, r); }
void HSD_CObjSetOrtho(HSD_CObj* c, f32 t, f32 b, f32 l, f32 r) { cobj_set_proj4(c, 3, t, b, l, r); }

void* HSD_CObjGetCurrent(void) { return DP(HSD_CObj, lbl_80277974.v); }

/* RKO (24/10/26 19:52) — T7.10 (A1): lo que SetCurrent programa en GX (en el asm, en línea): viewport, scissor y
 * proyección de la cámara, con su FIFO y su __GXData por os/gx. Hasta T7.10 el port no lo hacía y los .dff del port
 * salían negros (sin XF 0x101A ni 0x1020 ni BP 0x20/0x21 de la cámara principal: se quedaban los de la pasada de sombra).
 * Desde el asm; validado con ppcdiff --fifo (sin stub de GX ni de las matrices). */
#include "sysdolphin/initialize.h" /* HSD_VIData: el modo de vídeo de HSD (lbl_8024B1C0) */
extern HSD_VIData lbl_8024B1C0;
extern gs32 lbl_80276CB8, lbl_80276CBC; /* ancho y alto de pantalla de las coordenadas de la cámara (.sdata) */
void GXSetViewport(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz);
void GXSetViewportJitter(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz, u32 field);
void GXSetScissor(u32 left, u32 top, u32 wd, u32 ht);
void GXSetProjection(void* mtx44, u32 type);
u32 VIGetNextField(void);
void C_MTXPerspective(f32* m, f32 fovY, f32 aspect, f32 n, f32 f);
void C_MTXFrustum(f32* m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
void C_MTXOrtho(f32* m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);

/* la proyección de la cámara (+0x50: 1 perspectiva, 2 frustum, 3 ortográfica) a GX: la matriz 4×4 (big-endian) con
 * C_MTX* y GXSetProjection con el tipo de GX (1 = ortográfica, 0 el resto). Con otro tipo el asm no escribe la matriz
 * (basura de la pila) y pasa un registro no volátil sin tocar como tipo: aquí, matriz a cero y tipo 0 (pauta de los
 * registros sin inicializar; el juego no lo hace). */
static void cobj_proyeccion(HSD_CObj* c) {
    gf32 m[16];
    u32 tipo = 0;

    switch (c->proj_type) {
    case 1:
        C_MTXPerspective((f32*)(void*)m, c->proj[0], c->proj[1], c->near_, c->far_);
        break;
    case 2:
        C_MTXFrustum((f32*)(void*)m, c->proj[0], c->proj[1], c->proj[2], c->proj[3], c->near_, c->far_);
        break;
    case 3:
        C_MTXOrtho((f32*)(void*)m, c->proj[0], c->proj[1], c->proj[2], c->proj[3], c->near_, c->far_);
        tipo = 1;
        break;
    default:
        memset(m, 0, sizeof m);
        break;
    }
    GXSetProjection(m, tipo);
}

/* pasada 0 (la de siempre): viewport y scissor de la cámara escalados al EFB, x por fbWidth/W e y por efbHeight/H (W y H
 * = lbl_80276CB8/CBC; fbWidth y efbHeight, del rmode de lbl_8024B1C0), con z de 0 a 1 y, con field_rendering, con el
 * jitter del campo siguiente. Como el asm: las escalas en doble (fdiv) y los productos en doble con frsp al guardar; las
 * restas en simple (fsubs); el scissor a u32 con __cvt_fp2unsigned, en el orden del asm. */
static s32 cobj_camara_normal(HSD_CObj* c) {
    const GXRenderModeObj* rm = &lbl_8024B1C0.current.vis.rmode;
    f64 sx = (f64)rm->fbWidth / (f64)lbl_80276CB8.v;
    f64 sy = (f64)rm->efbHeight / (f64)lbl_80276CBC.v;
    f32 l = (f32)((f64)c->viewport[0] * sx), r = (f32)((f64)c->viewport[1] * sx);
    f32 t = (f32)((f64)c->viewport[2] * sy), b = (f32)((f64)c->viewport[3] * sy);
    f32 w = PPC_FSUBS(r, l), h = PPC_FSUBS(b, t);
    u32 sh, sw, st;

    if (rm->field_rendering != 0) {
        u32 field = VIGetNextField();

        GXSetViewportJitter(l, t, w, h, lbl_8027BF78.v, lbl_8027BF7C.v, field);
    } else {
        GXSetViewport(l, t, w, h, lbl_8027BF78.v, lbl_8027BF7C.v);
    }
    t = (f32)((f64)c->scissor[2] * sy);
    b = (f32)((f64)c->scissor[3] * sy);
    l = (f32)((f64)c->scissor[0] * sx);
    sh = PPC_FP2U((f64)PPC_FSUBS(b, t));
    r = (f32)((f64)c->scissor[1] * sx);
    sw = PPC_FP2U((f64)PPC_FSUBS(r, l));
    st = PPC_FP2U((f64)t);
    GXSetScissor(PPC_FP2U((f64)l), st, sw, sh);
    cobj_proyeccion(c);
    return 1;
}

/* pasada 3: viewport y scissor tal cual (sin escalar ni jitter), z de 0 a 1; el ancho y el alto del scissor, restas de
 * u32 (subf) */
static s32 cobj_camara_directa(HSD_CObj* c) {
    GXSetViewport(c->viewport[0], c->viewport[2], PPC_FSUBS(c->viewport[1], c->viewport[0]),
                  PPC_FSUBS(c->viewport[3], c->viewport[2]), lbl_8027BF78.v, lbl_8027BF7C.v);
    GXSetScissor(c->scissor[0], c->scissor[2], (u32)c->scissor[1] - c->scissor[0], (u32)c->scissor[3] - c->scissor[2]);
    cobj_proyeccion(c);
    return 1;
}

/* empezar a dibujar con la cámara c: pasa a ser la actual, se vacía la lista Z y se rehace la vista si está sucia.
 * Viewport, scissor y proyección son estado de GX (F7): en el port no se programan.
 * RKO (24/10/26 19:52) — T7.10 (A1): ya se programan (pasadas 0 y 3, arriba). */
s32 HSD_CObjSetCurrent(HSD_CObj* c) {
    u32 pass;
    s32 ok;

    if (c == NULL) return 0;
    pass = HSD_SetCurrentRenderPass();
    _HSD_ZListClear();
    DP_SET(lbl_80277974.v, c);
    switch (pass) {
    case 0:
        ok = cobj_camara_normal(c);
        break;
    case 3:
        ok = cobj_camara_directa(c);
        break;
    case 1:
        ok = setupTopHalfCamera(c);
        break;
    case 2:
        ok = setupBottomHalfCamera(c);
        break;
    default:
        HSD_Panic(lbl_80276CC0, 0x297, lbl_80219C50);
        return 0;
    }
    if (!ok) return 0;
    HSD_CObjSetupViewingMtx(c);
    return 1;
}

void HSD_CObjEndCurrent(void) {
    _HSD_ZListSort();
    _HSD_ZListDisp();
}

/* RKO (30/09/26 22:56) — T5.45: C del port de la inversa de la matriz de vista (se calcula al pedirla si está sucia,
 * +8 bit 31) y de la carga de una cámara desde su descriptor (clase por nombre o la de por defecto, y el método load:
 * flags, viewport, scissor, ojo/objetivo como WObj, near/far, vector up o roll y proyección). */
typedef struct DISC_STRUCT HSD_CObjDesc {
    DISC_PTR(char) class_name; /* 0x00 */
    u16 flags;                 /* 0x04 1 = vector up (si no, roll) */
    u16 projection_type;       /* 0x06 1 perspectiva, 2 frustum, 3 ortográfica */
    s16 viewport[4];           /* 0x08 */
    u16 scissor[4];            /* 0x10 */
    DISC_PTR(void) eye;        /* 0x18 HSD_WObjDesc */
    DISC_PTR(void) interest;   /* 0x1C HSD_WObjDesc */
    f32 roll;                  /* 0x20 */
    DISC_PTR(void) up;         /* 0x24 Vec3 (o NULL = el de por defecto) */
    f32 near_, far_;           /* 0x28 */
    f32 proj[4];               /* 0x30 */
} HSD_CObjDesc;
GMEM_ASSERT_SIZE(HSD_CObjDesc, 0x40);

extern gf32 lbl_80219CE0[3];        /* vector up por defecto */
extern char lbl_80276CD0[];         /* "0" */
void* HSD_MtxAlloc(void);
u32 PSMTXInverse(const f32* src, f32* inv);
void HSD_WObjInit(void* w, void* desc);
void HSD_CObjSetUpVector(HSD_CObj* c, const void* v);
f32* HSD_CObjGetInvViewingMtxPtrDirect(HSD_CObj* c);
f32* HSD_CObjGetInvViewingMtxPtr(HSD_CObj* c);
void* HSD_CObjLoadDesc(void* desc);

static f32* cobj_inv_mtx(HSD_CObj* c) {
    if (c->flags & 0x80000000u) {
        if (c->inv_mtx == 0) DP_SET(c->inv_mtx, HSD_MtxAlloc());
        PSMTXInverse(c->view_mtx, DP(f32, c->inv_mtx));
        HSD_CObjClearFlags(c, 0x80000000u);
    }
    return DP(f32, c->inv_mtx);
}

f32* HSD_CObjGetInvViewingMtxPtrDirect(HSD_CObj* c) {
    return cobj_inv_mtx(c);
}

f32* HSD_CObjGetInvViewingMtxPtr(HSD_CObj* c) {
    HSD_CObjSetupViewingMtx(c);
    return cobj_inv_mtx(c);
}

s32 CObjLoad(HSD_CObj* c, void* p) {
    HSD_CObjDesc* desc = (HSD_CObjDesc*)p;
    s32 i;

    /* el asm escribe los flags antes de mirar c y reinserta sus bits 30-31, que acaba de poner a 0 */
    c->flags = desc->flags;
    if (c != NULL) {
        for (i = 0; i < 4; i++) c->viewport[i] = (f32)desc->viewport[i];
    }
    if (c != NULL) {
        for (i = 0; i < 4; i++) c->scissor[i] = desc->scissor[i];
    }
    HSD_WObjInit(DP(void, c->eye), DP(void, desc->eye));
    HSD_WObjInit(DP(void, c->interest), DP(void, desc->interest));
    if (c != NULL) c->near_ = desc->near_;
    if (c != NULL) c->far_ = desc->far_;
    if (desc->flags & 1) {
        HSD_CObjSetUpVector(c, desc->up != 0 ? DP(void, desc->up) : (void*)lbl_80219CE0);
    } else {
        HSD_CObjSetRoll(c, desc->roll);
    }
    switch (desc->projection_type) {
    case 1:
        if (c != NULL) {
            c->proj_type = 1;
            c->proj[0] = desc->proj[0];
            c->proj[1] = desc->proj[1];
        }
        break;
    case 2:
    case 3:
        cobj_set_proj4(c, (u8)desc->projection_type, desc->proj[0], desc->proj[1], desc->proj[2], desc->proj[3]);
        break;
    default:
        __assert(lbl_80276CC0, 0x7BE, lbl_80276CD0);
        break;
    }
    return 0;
}

void* HSD_CObjLoadDesc(void* p) {
    HSD_CObjDesc* desc = (HSD_CObjDesc*)p;
    HSD_ClassInfo* info;
    HSD_CObj* c;

    if (desc == NULL) return NULL;
    if (desc->class_name == 0 || (info = hsdSearchClassInfo(DP(char, desc->class_name))) == NULL) {
        c = HSD_CObjAlloc();
    } else {
        c = (HSD_CObj*)hsdNew(info);
        if (c == NULL) __assert(lbl_80276CC0, 0x7E5, lbl_80276CC8);
    }
    GFNCALL(s32 (*)(HSD_CObj*, void*), DP(HSD_CObjInfo, c->class_info)->load)(c, desc);
    return c;
}

/* RKO (02/10/26 14:24) — T5.47: roll de la cámara. En modo roll (+8 bit 0 a 0) es up[0]; en modo vector up, el ángulo
 * del vector up visto desde la mirada (LookAt desde el origen hacia la dirección normalizada; atan2(-x, y) del up en ese
 * espacio, ±90° si y == 0). 0 sin cámara, sin up, sin mirada o con el up casi paralelo a la mirada. El asm llama a
 * HSD_WObjGetPosition directamente (GetEyePosition/GetInterest en línea, con asertos que nunca saltan aquí). */
extern gf32 lbl_80219C90[3];        /* (0, 0, 0): ojo de LookAt */
extern gf32 lbl_80219C9C[3];        /* up de LookAt */
extern gf32 lbl_8027BFA8;           /* umbral de 1 - |up · dir| */
extern gf32 lbl_8027BFAC;           /* roll con y == 0 y x >= 0 */
extern gf32 lbl_8027BFB0;           /* roll con y == 0 y x < 0 */
f32 PSQUATDotProduct(const void* a, const void* b); /* en el DOL es el producto escalar de 3 componentes */
f32 HSD_CObjGetRoll(void* cobj);
f64 msl_atan2(f64 y, f64 x);   /* RKO (22/10/26 11:06) — T5.73: la libm de MSL (port/src/os/msl_math.c), no la del host */

f32 HSD_CObjGetRoll(void* cobj) {
    HSD_CObj* c = (HSD_CObj*)cobj;
    gf32 up[3], dir[3], v[3];
    gf32 m[12];
    f32 x, y;

    if (c == NULL) return lbl_8027BF78.v;
    if (!(c->flags & 1)) return c->up[0];
    if (!HSD_CObjGetUpVector(c, up)) return lbl_8027BF78.v;
    if (!cobj_look_dir(c, dir)) return lbl_8027BF78.v;
    if (lbl_8027BF7C.v - fabsf(PSQUATDotProduct(up, dir)) < lbl_8027BFA8.v) return lbl_8027BF78.v; /* bge: NaN sigue */
    C_MTXLookAt((f32*)m, lbl_80219C90, lbl_80219C9C, dir);
    PSMTXMultVecSR((f32*)m, up, v);
    x = -v[0].v;
    y = v[1].v;
    if (lbl_8027BF78.v == y) return x >= lbl_8027BF78.v ? lbl_8027BFAC.v : lbl_8027BFB0.v;
    return (f32)msl_atan2((f64)x, (f64)y);
}

/* RKO (02/10/26 21:45) — T5.50: HSD_CObjGetEyeDistance, distancia del ojo al objetivo (|objetivo - ojo|); 0 sin cámara.
 * Asertos de cobj.c 0x33F/0x340 si falta el WObj del ojo o del objetivo (el asm sigue después del __assert). Como en
 * HSD_CObjGetRoll, GetEyePosition/GetInterest van en línea: llama a HSD_WObjGetPosition directamente. */
extern char lbl_80219C70[];         /* "cobj->eyepos" */
extern char lbl_80219C80[];         /* "cobj->interest" */
f32 PSVECMag(const void* v);
f32 HSD_CObjGetEyeDistance(HSD_CObj* c);

f32 HSD_CObjGetEyeDistance(HSD_CObj* c) {
    gf32 eye[3], at[3], d[3];

    if (c == NULL) return lbl_8027BF78.v;
    if (c->eye == 0) __assert(lbl_80276CC0, 0x33F, lbl_80219C70);
    if (c->interest == 0) __assert(lbl_80276CC0, 0x340, lbl_80219C80);
    HSD_WObjGetPosition(DP(void, c->eye), eye);
    HSD_WObjGetPosition(DP(void, c->interest), at);
    PSVECSubtract(at, eye, d);
    return PSVECMag(d);
}

/* RKO (04/11/26 18:47) — T5.80 (P4): CObjUpdateFunc, upvec2roll, HSD_CObjSetUpVector y las cámaras de media pantalla
 * (setupTopHalfCamera/setupBottomHalfCamera, pasadas 1 y 2 de HSD_CObjSetCurrent), desde el asm. */
f32 upvec2roll(HSD_CObj* c, const void* up);
f64 msl_tan(f64 x);
extern gf64 lbl_8027BF90;           /* π/180 */
extern gf32 lbl_8027BF98;           /* 2.0 */
extern gf32 lbl_8027BF9C;           /* -1.0 */

/* método update de la clase CObj (animación): ojo x/y/z (1-3), objetivo (5-7), roll (9), fovY (10), near (11), far (12);
 * 0, 4, 8 y > 12 no hacen nada. El asm escribe la x del objetivo en los tres casos 5, 6 y 7 (stfs a +0x8 en los tres
 * bloques de la tabla de salto jumptable_80219C1C): se conserva. */
void CObjUpdateFunc(void* obj, u32 type, void* val) {
    HSD_CObj* c = (HSD_CObj*)obj;
    gf32 p[3];

    if (c == NULL) return;
    switch (type) {
    case 1:
    case 2:
    case 3:
        HSD_CObjGetEyePosition(c, p);
        p[type - 1].v = ((gf32*)val)->v;
        HSD_CObjSetEyePosition(c, p);
        break;
    case 5:
    case 6:
    case 7:
        HSD_CObjGetInterest(c, p);
        p[0].v = ((gf32*)val)->v;
        HSD_CObjSetInterest(c, p);
        break;
    case 9:
        HSD_CObjSetRoll(c, ((gf32*)val)->v);
        break;
    case 10:
        HSD_CObjSetFov(c, ((gf32*)val)->v);
        break;
    case 11:
        HSD_CObjSetNear(c, ((gf32*)val)->v);
        break;
    case 12:
        HSD_CObjSetFar(c, ((gf32*)val)->v);
        break;
    default:
        break;
    }
}

/* roll equivalente a un vector up (la segunda mitad de HSD_CObjGetRoll): 0 sin mirada (ojo = objetivo, o sin WObj) o con
 * el up casi paralelo a la mirada (1 - |up · dir| < lbl_8027BFA8; NaN sigue); si no, el ángulo de up en el espacio de
 * LookAt desde el origen hacia la mirada: atan2(-x, y), o ±90° (lbl_8027BFAC/lbl_8027BFB0) si y == 0. Los asertos del
 * asm (cámara NULL) no pueden saltar aquí. */
f32 upvec2roll(HSD_CObj* c, const void* up) {
    gf32 dir[3], v[3];
    gf32 m[12];
    f32 x, y;

    if (!cobj_look_dir(c, dir)) return lbl_8027BF78.v;
    if (lbl_8027BF7C.v - fabsf(PSQUATDotProduct(up, dir)) < lbl_8027BFA8.v) return lbl_8027BF78.v; /* bge: NaN sigue */
    C_MTXLookAt((f32*)m, lbl_80219C90, lbl_80219C9C, dir);
    PSMTXMultVecSR((f32*)m, up, v);
    x = -v[0].v;
    y = v[1].v;
    if (lbl_8027BF78.v == y) return x >= lbl_8027BF78.v ? lbl_8027BFAC.v : lbl_8027BFB0.v;
    return (f32)msl_atan2((f64)x, (f64)y);
}

/* en modo vector up (+8 bit 0), guarda el up normalizado (copia de bits, lwz/stw) y marca la vista sucia si cambia
 * (fcmpu: con NaN, cambia); un up nulo (|x|, |y|, |z| <= lbl_8027BFA0) da OSReport("illegal up vector.") y el aserto de
 * la línea 0x3D0, y sigue con n = 0 (en la consola __assert no vuelve; ver HSD_CObjSetRoll). En modo roll, el roll
 * equivalente (upvec2roll, en línea en el asm) con HSD_CObjSetRoll. Sin cámara o sin up, nada. */
void HSD_CObjSetUpVector(HSD_CObj* c, const void* v) {
    const gf32* up = (const gf32*)v;

    if (c == NULL || up == NULL) return;
    if (c->flags & 1) {
        gf32 n[3];
        f64 eps = lbl_8027BFA0.v;

        n[0].v = n[1].v = n[2].v = 0.0f;   /* sin escribir tras el aserto (ver HSD_CObjSetRoll) */
        if (fabsf(up[0].v) <= eps && fabsf(up[1].v) <= eps && fabsf(up[2].v) <= eps) {
            OSReport(lbl_80219CA8);
            __assert(lbl_80276CC0, 0x3D0, lbl_80276CD0);
        } else {
            PSVECNormalize(up, n);
        }
        if (c->up[0] != n[0].v || c->up[1] != n[1].v || c->up[2] != n[2].v) {
            HSD_CObjSetMtxDirty(c);
            ((gu32*)c->up)[0].v = ((gu32*)n)[0].v;
            ((gu32*)c->up)[1].v = ((gu32*)n)[1].v;
            ((gu32*)c->up)[2].v = ((gu32*)n)[2].v;
        }
        return;
    }
    HSD_CObjSetRoll(c, upvec2roll(c, up));
}

/* proyección de una media pantalla (pasadas 1 y 2): la de la cámara con el borde de abajo (arriba en la 2) movido a la
 * fracción `ratio` del alto: perspectiva → frustum con t = near·tan(fovY/2 en radianes) y r = t·aspecto; frustum y
 * ortográfica, con t/b recortados. Tipo de GX: 1 en la ortográfica, 0 en el resto. Con otro tipo de proyección el asm
 * pasa una matriz de la pila sin escribir y un registro no volátil del llamador como tipo: aquí, matriz a cero y tipo 0
 * (como cobj_proyeccion). `abajo` = 0 en la pasada 1 (mitad de arriba) y 1 en la 2. */
static void cobj_proyeccion_mitad(HSD_CObj* c, f32 ratio, int abajo) {
    gf32 m[16];
    u32 tipo = 0;
    f32 t, b;

    switch (c->proj_type) {
    case 1:
        t = PPC_FMULS(c->near_, (f32)msl_tan((f64)(f32)(lbl_8027BF90.v * (lbl_8027BF70.v * (f64)c->proj[0]))));
        if (!abajo) {
            f32 r = PPC_FMULS(t, c->proj[1]);

            C_MTXFrustum((f32*)(void*)m, t, PPC_FMULS(t, PPC_FNMSUBS(lbl_8027BF98.v, ratio, lbl_8027BF7C.v)), -r, r,
                         c->near_, c->far_);
        } else {
            f32 r = PPC_FMULS(t, c->proj[1]);

            C_MTXFrustum((f32*)(void*)m, PPC_FMULS(t, PPC_FMADDS(lbl_8027BF98.v, ratio, lbl_8027BF9C.v)), -t, -r, r,
                         c->near_, c->far_);
        }
        break;
    case 2:
    case 3:
        if (!abajo) {
            t = c->proj[0];
            b = PPC_FNMSUBS(ratio, PPC_FSUBS(t, c->proj[1]), t);
        } else {
            b = c->proj[1];
            t = PPC_FMADDS(ratio, PPC_FSUBS(c->proj[0], b), b);
        }
        if (c->proj_type == 2) {
            C_MTXFrustum((f32*)(void*)m, t, b, c->proj[2], c->proj[3], c->near_, c->far_);
        } else {
            C_MTXOrtho((f32*)(void*)m, t, b, c->proj[2], c->proj[3], c->near_, c->far_);
            tipo = 1;
        }
        break;
    default:
        memset(m, 0, sizeof m);
        break;
    }
    GXSetProjection(m, tipo);
}

/* pasada 1: la mitad de arriba del EFB (alto H = efbHeight del rmode de lbl_8024B1C0): 0 si el viewport empieza en H o
 * más abajo (cror gt|eq: NaN sigue). Scissor y viewport recortados a H (bge: con NaN, H), sin escalar; las restas en
 * simple (fsubs) y el scissor a u32 con __cvt_fp2unsigned, en el orden del asm. ratio = alto recortado / alto. */
s32 setupTopHalfCamera(HSD_CObj* c) {
    const GXRenderModeObj* rm = &lbl_8024B1C0.current.vis.rmode;
    f32 h = (f32)rm->efbHeight;
    f32 t = c->viewport[2];
    f32 b, ratio;
    u32 sh, sw, st;

    if (t >= h) return 0;
    b = c->viewport[3];
    if (!(b < h)) b = h;
    sh = PPC_FP2U((f64)PPC_FSUBS(b, t));
    sw = PPC_FP2U((f64)PPC_FSUBS(c->viewport[1], c->viewport[0]));
    st = PPC_FP2U((f64)t);
    GXSetScissor(PPC_FP2U((f64)c->viewport[0]), st, sw, sh);
    h = (f32)rm->efbHeight;
    b = c->viewport[3] < h ? c->viewport[3] : h;
    b = PPC_FSUBS(b, c->viewport[2]);
    ratio = PPC_FDIVS(b, PPC_FSUBS(c->viewport[3], c->viewport[2]));
    GXSetViewport(c->viewport[0], c->viewport[2], PPC_FSUBS(c->viewport[1], c->viewport[0]), b, lbl_8027BF78.v,
                  lbl_8027BF7C.v);
    cobj_proyeccion_mitad(c, ratio, 0);
    return 1;
}

/* pasada 2: la mitad de abajo, desde H8 = efbHeight - 8 (u32: da la vuelta si efbHeight < 8): 0 si el viewport acaba
 * antes de H8 (bge: NaN sigue). Scissor en enteros relativos a H8 (arriba = max(arriba, H8) sin signo; restas u32 que
 * pueden dar la vuelta) pasados a float y de vuelta a u32; viewport con arriba = max(arriba, H8) (ble: con NaN, H8) − H8 y
 * alto = (abajo − H8) − esa arriba; ratio = ese alto / alto del viewport. */
s32 setupBottomHalfCamera(HSD_CObj* c) {
    const GXRenderModeObj* rm = &lbl_8024B1C0.current.vis.rmode;
    u32 h8 = (u32)rm->efbHeight - 8;
    f32 fh8 = (f32)h8;
    f32 sl, sr, st, sb, t, ht, ratio;
    u32 ut, ush, usw, ust;

    if (c->viewport[3] < fh8) return 0;
    sl = (f32)(u32)c->scissor[0];
    sr = (f32)(u32)c->scissor[1];
    ut = c->scissor[2] > h8 ? c->scissor[2] : h8;
    st = (f32)(ut - h8);
    sb = (f32)((u32)c->scissor[3] - h8);
    ush = PPC_FP2U((f64)PPC_FSUBS(sb, st));
    usw = PPC_FP2U((f64)PPC_FSUBS(sr, sl));
    ust = PPC_FP2U((f64)st);
    GXSetScissor(PPC_FP2U((f64)sl), ust, usw, ush);
    t = c->viewport[2] > fh8 ? c->viewport[2] : fh8;
    t = PPC_FSUBS(t, fh8);
    ht = PPC_FSUBS(PPC_FSUBS(c->viewport[3], fh8), t);
    ratio = PPC_FDIVS(ht, PPC_FSUBS(c->viewport[3], c->viewport[2]));
    GXSetViewport(c->viewport[0], t, PPC_FSUBS(c->viewport[1], c->viewport[0]), ht, lbl_8027BF78.v, lbl_8027BF7C.v);
    cobj_proyeccion_mitad(c, ratio, 1);
    return 1;
}
#endif
