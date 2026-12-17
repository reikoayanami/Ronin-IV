/* RKO (01/10/26 07:49) — T5.46: sysdolphin/baselib/shadow2.c (0x801CB3B0-0x801CC338, G4NJDA; decomp propio desde el asm de GNT4 — KAR no se copia): trozo de shadow.c: sombras de HSD (reserva y liberación, tamaño, render a textura, posición de la luz, objetos que proyectan y rectángulo de visión). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void C_MTXLightFrustum();
void C_MTXLightOrtho();
void C_MTXLightPerspective();
void C_MTXOrtho();
void GXBegin();
void GXCopyTex();
void GXGetTexBufferSize();
void GXInvalidateTexAll();
void GXLoadPosMtxImm();
void GXPixModeSync();
void GXSetCurrentMtx();
void GXSetProjection();
void GXSetScissor();
void GXSetTexCopyDst();
void GXSetTexCopySrc();
void GXSetViewport();
void GXSetVtxAttrFmt();
void GXSetVtxDesc();
void HSD_Alloc();
void HSD_CObjAlloc();
void HSD_CObjEndCurrent();
void HSD_CObjGetEyeDistance();
void HSD_CObjGetInterest();
void HSD_CObjGetProjectionType();
void HSD_CObjSetCurrent();
void HSD_CObjSetEyePosition();
void HSD_CObjSetScissorx4();
void HSD_CObjSetViewportfx4();
void HSD_ClearVtxDesc();
void HSD_Free();
void HSD_ImageDescAlloc();
void HSD_ImageDescFree();
void HSD_JObjDispAll();
void HSD_JObjUnref();
void HSD_LObjGetPosition();
void HSD_MObjAddShadowTexture();
void HSD_MObjDeleteShadowTexture();
void HSD_ObjAlloc();
void HSD_ObjFree();
void HSD_SListPrepend();
void HSD_SListRemove();
void HSD_SetupChannelAll();
void HSD_SetupPEMode();
void HSD_SetupTevStageAll();
void HSD_StateInitTev();
void HSD_StateSetCullMode();
void HSD_StateSetNumTexGens();
void HSD_TObjAlloc();
void HSD_TObjFree();
void HSD_VecGetOrthogonal();
void PSMTXConcat();
void PSMTXCopy();
void PSQUATScale();
void PSVECAdd();
void PSVECCrossProduct();
void PSVECMag();
void PSVECNormalize();
void PSVECSubtract();
void __assert();
void _restgpr_25();
void _restgpr_26();
void _restgpr_27();
void _savegpr_25();
void _savegpr_26();
void _savegpr_27();
extern u8 lbl_8021A7B8[];
extern u8 lbl_8021AC10[];
extern u8 lbl_8021AD20[];
extern u8 lbl_8021AE3C[];
extern u8 lbl_8021AE48[];
extern u8 lbl_8021AE70[];
extern u8 lbl_8024CD28[];
extern u8 lbl_80276ED8[7];
extern u8 lbl_80276EE0[5];
extern u8 lbl_80276EE8[2];
extern u8 lbl_80276EEC[5];
extern const gf32 lbl_8027C238;
extern const gf32 lbl_8027C23C;
extern const gf32 lbl_8027C240;
extern const gf32 lbl_8027C244;
extern const gf64 lbl_8027C248;
extern const gf32 lbl_8027C250;
extern const gf32 lbl_8027C254;
extern const gf32 lbl_8027C258;
extern const gf64 lbl_8027C260;
extern const gf32 lbl_8027C268;
extern const gf32 lbl_8027C26C;
void memset();
void HSD_ShadowAlloc();
void HSD_ShadowFree();
void HSD_ShadowInit();
void HSD_ShadowSetSize();
void HSD_ShadowStartRender();
void HSD_ShadowEndRender();
void HSD_ShadowCopyLightPos();
void HSD_ShadowSetActive();
void HSD_ShadowAddObject();
void HSD_ShadowDeleteObject();
void makeMatrix();
void HSD_ViewingRectInit();

asm void HSD_ShadowAlloc() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8024CD28@ha
    stw r0, 0x14(r1)
    addi r3, r3, lbl_8024CD28@l
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    bl HSD_ObjAlloc
    li r4, 0x0
    mr r30, r3
    li r5, 0x28
    bl memset
    bl HSD_CObjAlloc
    stw r3, 0x4(r30)
    bl HSD_TObjAlloc
    mr r31, r3
    li r4, 0x0
    stw r4, 0x10(r3)
    lis r3, 0x54
    addi r0, r3, 0x103
    stw r4, 0x40(r31)
    stw r4, 0x44(r31)
    stw r0, 0x4c(r31)
    bl HSD_ImageDescAlloc
    stw r3, 0x58(r31)
    li r4, 0x0
    lfs f1, lbl_8027C240(r2)
    li r0, 0x100
    stw r31, 0x8(r30)
    lfs f5, lbl_8027C238(r2)
    fmr f3, f1
    lfs f0, lbl_8027C23C(r2)
    stfs f5, 0xc(r30)
    lfs f2, lbl_8027C244(r2)
    stfs f0, 0x10(r30)
    fmr f4, f2
    stfs f5, 0x14(r30)
    stfs f5, 0x18(r30)
    stb r4, 0x20(r30)
    lwz r3, 0x8(r30)
    lwz r3, 0x58(r3)
    stw r4, 0x8(r3)
    lwz r3, 0x8(r30)
    lwz r3, 0x58(r3)
    sth r0, 0x4(r3)
    lwz r3, 0x8(r30)
    lwz r3, 0x58(r3)
    sth r0, 0x6(r3)
    lwz r3, 0x4(r30)
    bl HSD_CObjSetViewportfx4
    lwz r3, 0x4(r30)
    li r4, 0x0
    li r5, 0x100
    li r6, 0x0
    li r7, 0x100
    bl HSD_CObjSetScissorx4
    lwz r0, 0x14(r1)
    mr r3, r30
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_ShadowFree() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r3
    stw r30, 0x8(r1)
    beq lbl_801CB59C
    lwz r30, 0x4(r31)
    cmplwi r30, 0x0
    beq lbl_801CB540
    lis r3, 0x1
    lhz r4, 0x4(r30)
    subi r0, r3, 0x1
    clrlwi r0, r0, 16
    subf r0, r4, r0
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801CB4F8
    b lbl_801CB508
lbl_801CB4F8:
    subi r3, r4, 0x1
    cntlzw r0, r4
    sth r3, 0x4(r30)
    srwi r0, r0, 5
lbl_801CB508:
    cmpwi r0, 0x0
    beq lbl_801CB540
    cmplwi r30, 0x0
    beq lbl_801CB540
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
lbl_801CB540:
    mr r3, r31
    li r4, 0x0
    bl HSD_ShadowDeleteObject
    lwz r0, 0x1c(r31)
    cmpwi r0, 0x0
    beq lbl_801CB560
    lwz r3, 0x8(r31)
    bl HSD_MObjDeleteShadowTexture
lbl_801CB560:
    lwz r3, 0x8(r31)
    lwz r3, 0x58(r3)
    lwz r3, 0x0(r3)
    cmplwi r3, 0x0
    beq lbl_801CB578
    bl HSD_Free
lbl_801CB578:
    lwz r30, 0x8(r31)
    lwz r3, 0x58(r30)
    bl HSD_ImageDescFree
    mr r3, r30
    bl HSD_TObjFree
    lis r3, lbl_8024CD28@ha
    mr r4, r31
    addi r3, r3, lbl_8024CD28@l
    bl HSD_ObjFree
lbl_801CB59C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_ShadowInit() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r3
    bne lbl_801CB5E0
    lis r3, lbl_8021AD20@ha
    li r4, 0xf5
    addi r3, r3, lbl_8021AD20@l
    la r5, lbl_80276ED8(r13)
    bl __assert
lbl_801CB5E0:
    lwz r5, 0x8(r31)
    li r3, 0x0
    li r4, 0x0
    lwz r31, 0x58(r5)
    lhz r5, 0x4(r31)
    lhz r6, 0x6(r31)
    bl GXSetTexCopySrc
    lhz r3, 0x4(r31)
    li r5, 0x20
    lhz r4, 0x6(r31)
    li r6, 0x0
    bl GXSetTexCopyDst
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_ShadowSetSize() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x30
    bl _savegpr_26
    mr. r29, r3
    lis r3, lbl_8021AD20@ha
    mr r30, r4
    mr r31, r5
    addi r28, r3, lbl_8021AD20@l
    bne lbl_801CB660
    addi r3, r28, 0x0
    li r4, 0x115
    la r5, lbl_80276ED8(r13)
    bl __assert
lbl_801CB660:
    clrlwi. r0, r30, 16
    bne lbl_801CB678
    addi r3, r28, 0x0
    addi r5, r28, 0xc
    li r4, 0x116
    bl __assert
lbl_801CB678:
    clrlwi. r0, r31, 16
    bne lbl_801CB690
    addi r3, r28, 0x0
    addi r5, r28, 0x18
    li r4, 0x117
    bl __assert
lbl_801CB690:
    lwz r3, 0x8(r29)
    lwz r26, 0x58(r3)
    lwz r3, 0x0(r26)
    cmplwi r3, 0x0
    beq lbl_801CB6C4
    lhz r4, 0x4(r26)
    clrlwi r0, r30, 16
    cmplw r4, r0
    bne lbl_801CB6C4
    lhz r4, 0x6(r26)
    clrlwi r0, r31, 16
    cmplw r4, r0
    beq lbl_801CB76C
lbl_801CB6C4:
    cmplwi r3, 0x0
    beq lbl_801CB6D0
    bl HSD_Free
lbl_801CB6D0:
    mr r3, r30
    mr r4, r31
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    bl GXGetTexBufferSize
    mr. r27, r3
    bne lbl_801CB700
    addi r3, r28, 0x0
    addi r5, r28, 0x24
    li r4, 0x122
    bl __assert
lbl_801CB700:
    mr r3, r27
    bl HSD_Alloc
    lis r4, 0x4330
    stw r3, 0x0(r26)
    clrlwi r3, r30, 16
    clrlwi r0, r31, 16
    sth r30, 0x4(r26)
    lfs f1, lbl_8027C240(r2)
    sth r31, 0x6(r26)
    lfd f4, lbl_8027C248(r2)
    fmr f3, f1
    stw r3, 0xc(r1)
    lwz r3, 0x4(r29)
    stw r4, 0x8(r1)
    lfd f0, 0x8(r1)
    stw r0, 0x14(r1)
    fsubs f2, f0, f4
    stw r4, 0x10(r1)
    lfd f0, 0x10(r1)
    fsubs f4, f0, f4
    bl HSD_CObjSetViewportfx4
    lwz r3, 0x4(r29)
    mr r5, r30
    mr r7, r31
    li r4, 0x0
    li r6, 0x0
    bl HSD_CObjSetScissorx4
lbl_801CB76C:
    addi r11, r1, 0x30
    bl _restgpr_26
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void HSD_ShadowStartRender() {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    addi r11, r1, 0x70
    bl _savegpr_26
    mr. r26, r3
    lis r3, lbl_8021AD20@ha
    addi r31, r3, lbl_8021AD20@l
    bne lbl_801CB7B8
    addi r3, r31, 0x0
    li r4, 0x159
    la r5, lbl_80276ED8(r13)
    bl __assert
lbl_801CB7B8:
    lwz r0, 0x4(r26)
    cmplwi r0, 0x0
    bne lbl_801CB7D4
    addi r3, r31, 0x0
    addi r5, r31, 0xe0
    li r4, 0x15a
    bl __assert
lbl_801CB7D4:
    lwz r0, 0x8(r26)
    cmplwi r0, 0x0
    bne lbl_801CB7F0
    addi r3, r31, 0x0
    addi r5, r31, 0xf0
    li r4, 0x15b
    bl __assert
lbl_801CB7F0:
    lwz r3, 0x8(r26)
    lwz r0, 0x58(r3)
    cmplwi r0, 0x0
    bne lbl_801CB810
    addi r3, r31, 0x0
    addi r5, r31, 0x100
    li r4, 0x15c
    bl __assert
lbl_801CB810:
    lwz r0, 0x1c(r26)
    lwz r3, 0x8(r26)
    cmpwi r0, 0x0
    lwz r28, 0x4(r26)
    lwz r27, 0x58(r3)
    beq lbl_801CBA14
    bl HSD_StateInitTev
    addi r3, r31, 0x60
    bl HSD_SetupTevStageAll
    bl HSD_StateSetNumTexGens
    addi r4, r31, 0xd4
    li r3, 0x0
    bl HSD_SetupPEMode
    addi r30, r31, 0x30
    li r0, 0xff
    stb r0, 0x10(r30)
    mr r3, r30
    addi r29, r30, 0x12
    stb r0, 0x11(r30)
    stb r0, 0x12(r30)
    bl HSD_SetupChannelAll
    lfs f1, lbl_8027C250(r2)
    addi r3, r1, 0x8
    lfs f2, lbl_8027C240(r2)
    fmr f4, f1
    lfs f5, lbl_8027C254(r2)
    fmr f3, f2
    fmr f6, f1
    bl C_MTXOrtho
    addi r3, r1, 0x8
    li r4, 0x1
    bl GXSetProjection
    lhz r4, 0x4(r27)
    lis r3, 0x4330
    lhz r0, 0x6(r27)
    stw r4, 0x4c(r1)
    lfs f1, lbl_8027C240(r2)
    stw r3, 0x48(r1)
    lfd f4, lbl_8027C248(r2)
    fmr f2, f1
    lfd f0, 0x48(r1)
    fmr f5, f1
    stw r0, 0x54(r1)
    fsubs f3, f0, f4
    lfs f6, lbl_8027C250(r2)
    stw r3, 0x50(r1)
    lfd f0, 0x50(r1)
    fsubs f4, f0, f4
    bl GXSetViewport
    lhz r5, 0x4(r27)
    li r3, 0x0
    lhz r6, 0x6(r27)
    li r4, 0x0
    bl GXSetScissor
    lis r3, lbl_8021A7B8@ha
    li r4, 0x0
    addi r3, r3, lbl_8021A7B8@l
    bl GXLoadPosMtxImm
    lis r4, lbl_8021AC10@ha
    li r3, 0x0
    addi r5, r4, lbl_8021AC10@l
    lwz r4, 0xc(r5)
    addi r0, r4, 0x1
    stw r0, 0xc(r5)
    bl GXSetCurrentMtx
    bl HSD_ClearVtxDesc
    li r3, 0x9
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0x0
    li r4, 0x9
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    bl GXSetVtxAttrFmt
    li r3, 0x2
    bl HSD_StateSetCullMode
    li r3, 0x80
    li r4, 0x0
    li r5, 0x4
    bl GXBegin
    li r5, 0x0
    lis r4, 0xcc01
    stb r5, -0x8000(r4)
    li r0, 0x1
    mr r3, r30
    stb r0, -0x8000(r4)
    stb r0, -0x8000(r4)
    stb r0, -0x8000(r4)
    stb r0, -0x8000(r4)
    stb r5, -0x8000(r4)
    stb r5, -0x8000(r4)
    stb r5, -0x8000(r4)
    lbz r0, 0x20(r26)
    stb r0, 0x10(r30)
    stb r0, 0x11(r30)
    stb r0, 0x0(r29)
    bl HSD_SetupChannelAll
    lwz r0, 0x0(r26)
    cmplwi r0, 0x0
    beq lbl_801CBA14
    mr r3, r28
    bl HSD_CObjGetEyeDistance
    lfs f0, lbl_8027C258(r2)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_801CBA14
    mr r3, r28
    bl HSD_CObjSetCurrent
    cmpwi r3, 0x0
    beq lbl_801CBA14
    lhz r5, 0x4(r27)
    li r3, 0x2
    lhz r6, 0x6(r27)
    li r4, 0x2
    subi r5, r5, 0x4
    subi r6, r6, 0x4
    bl GXSetScissor
    lwz r26, 0x0(r26)
    b lbl_801CBA08
lbl_801CB9F0:
    lwz r3, 0x4(r26)
    li r4, 0x0
    li r5, 0x5
    lis r6, 0x400
    bl HSD_JObjDispAll
    lwz r26, 0x0(r26)
lbl_801CBA08:
    cmplwi r26, 0x0
    bne lbl_801CB9F0
    bl HSD_CObjEndCurrent
lbl_801CBA14:
    addi r11, r1, 0x70
    bl _restgpr_26
    lwz r0, 0x74(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}

asm void HSD_ShadowEndRender() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    addi r11, r1, 0x40
    bl _savegpr_25
    mr. r25, r3
    lis r3, lbl_8021AD20@ha
    addi r31, r3, lbl_8021AD20@l
    bne lbl_801CBA60
    addi r3, r31, 0x0
    li r4, 0x1ed
    la r5, lbl_80276ED8(r13)
    bl __assert
lbl_801CBA60:
    lwz r3, 0x8(r25)
    lwz r26, 0x58(r3)
    lwz r0, 0x0(r26)
    cmplwi r0, 0x0
    bne lbl_801CBB90
    cmplwi r25, 0x0
    lhz r27, 0x6(r26)
    lhz r28, 0x4(r26)
    bne lbl_801CBA94
    addi r3, r31, 0x0
    li r4, 0x115
    la r5, lbl_80276ED8(r13)
    bl __assert
lbl_801CBA94:
    cmplwi r28, 0x0
    bne lbl_801CBAAC
    addi r3, r31, 0x0
    addi r5, r31, 0xc
    li r4, 0x116
    bl __assert
lbl_801CBAAC:
    cmplwi r27, 0x0
    bne lbl_801CBAC4
    addi r3, r31, 0x0
    addi r5, r31, 0x18
    li r4, 0x117
    bl __assert
lbl_801CBAC4:
    lwz r3, 0x8(r25)
    lwz r30, 0x58(r3)
    lwz r3, 0x0(r30)
    cmplwi r3, 0x0
    beq lbl_801CBAF0
    lhz r0, 0x4(r30)
    cmplw r0, r28
    bne lbl_801CBAF0
    lhz r0, 0x6(r30)
    cmplw r0, r27
    beq lbl_801CBB90
lbl_801CBAF0:
    cmplwi r3, 0x0
    beq lbl_801CBAFC
    bl HSD_Free
lbl_801CBAFC:
    mr r3, r28
    mr r4, r27
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    bl GXGetTexBufferSize
    mr. r29, r3
    bne lbl_801CBB2C
    addi r3, r31, 0x0
    addi r5, r31, 0x24
    li r4, 0x122
    bl __assert
lbl_801CBB2C:
    mr r3, r29
    bl HSD_Alloc
    lis r0, 0x4330
    stw r3, 0x0(r30)
    lfs f1, lbl_8027C240(r2)
    sth r28, 0x4(r30)
    lfd f4, lbl_8027C248(r2)
    fmr f3, f1
    sth r27, 0x6(r30)
    stw r28, 0xc(r1)
    lwz r3, 0x4(r25)
    stw r0, 0x8(r1)
    lfd f0, 0x8(r1)
    stw r27, 0x14(r1)
    fsubs f2, f0, f4
    stw r0, 0x10(r1)
    lfd f0, 0x10(r1)
    fsubs f4, f0, f4
    bl HSD_CObjSetViewportfx4
    lwz r3, 0x4(r25)
    mr r5, r28
    mr r7, r27
    li r4, 0x0
    li r6, 0x0
    bl HSD_CObjSetScissorx4
lbl_801CBB90:
    lwz r3, 0x0(r26)
    li r4, 0x1
    bl GXCopyTex
    bl GXPixModeSync
    bl GXInvalidateTexAll
    mr r3, r25
    bl makeMatrix
    addi r11, r1, 0x40
    bl _restgpr_25
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void HSD_ShadowCopyLightPos() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stw r31, 0x3c(r1)
    stw r30, 0x38(r1)
    mr. r30, r3
    fmr f31, f1
    mr r31, r4
    bne lbl_801CBC04
    lis r3, lbl_8021AD20@ha
    li r4, 0x211
    addi r3, r3, lbl_8021AD20@l
    la r5, lbl_80276ED8(r13)
    bl __assert
lbl_801CBC04:
    cmplwi r31, 0x0
    bne lbl_801CBC20
    lis r3, lbl_8021AD20@ha
    li r4, 0x212
    addi r3, r3, lbl_8021AD20@l
    la r5, lbl_80276EE0(r13)
    bl __assert
lbl_801CBC20:
    lhz r0, 0x8(r31)
    clrlwi r0, r0, 30
    cmpwi r0, 0x1
    beq lbl_801CBC40
    blt lbl_801CBCB4
    cmpwi r0, 0x4
    bge lbl_801CBCB4
    b lbl_801CBC98
lbl_801CBC40:
    lwz r3, 0x4(r30)
    addi r4, r1, 0x14
    bl HSD_CObjGetInterest
    mr r3, r31
    addi r4, r1, 0x8
    bl HSD_LObjGetPosition
    addi r3, r1, 0x8
    bl PSVECMag
    lfs f0, lbl_8027C258(r2)
    addi r3, r1, 0x8
    mr r4, r3
    fadds f0, f0, f1
    fdivs f1, f31, f0
    bl PSQUATScale
    addi r3, r1, 0x14
    addi r4, r1, 0x8
    addi r5, r1, 0x20
    bl PSVECAdd
    lwz r3, 0x4(r30)
    addi r4, r1, 0x20
    bl HSD_CObjSetEyePosition
    b lbl_801CBCC8
lbl_801CBC98:
    mr r3, r31
    addi r4, r1, 0x20
    bl HSD_LObjGetPosition
    lwz r3, 0x4(r30)
    addi r4, r1, 0x20
    bl HSD_CObjSetEyePosition
    b lbl_801CBCC8
lbl_801CBCB4:
    lis r3, lbl_8021AD20@ha
    li r4, 0x224
    addi r3, r3, lbl_8021AD20@l
    la r5, lbl_80276EE8(r13)
    bl __assert
lbl_801CBCC8:
    psq_l f31, 0x48(r1), 0, 0
    lwz r0, 0x54(r1)
    lfd f31, 0x40(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void HSD_ShadowSetActive() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x30
    bl _savegpr_26
    mr. r31, r3
    lis r3, lbl_8021AD20@ha
    mr r26, r4
    addi r30, r3, lbl_8021AD20@l
    bne lbl_801CBD20
    addi r3, r30, 0x0
    li r4, 0x23a
    la r5, lbl_80276ED8(r13)
    bl __assert
lbl_801CBD20:
    lwz r0, 0x1c(r31)
    cmpwi r0, 0x0
    beq lbl_801CBD34
    cmpwi r26, 0x0
    bne lbl_801CBE98
lbl_801CBD34:
    cmpwi r0, 0x0
    bne lbl_801CBD48
    cmpwi r26, 0x0
    bne lbl_801CBD48
    b lbl_801CBE98
lbl_801CBD48:
    cmpwi r26, 0x0
    stw r26, 0x1c(r31)
    beq lbl_801CBE90
    lwz r3, 0x8(r31)
    lwz r3, 0x58(r3)
    lwz r0, 0x0(r3)
    cmplwi r0, 0x0
    bne lbl_801CBE84
    cmplwi r31, 0x0
    lhz r26, 0x6(r3)
    lhz r27, 0x4(r3)
    bne lbl_801CBD88
    addi r3, r30, 0x0
    li r4, 0x115
    la r5, lbl_80276ED8(r13)
    bl __assert
lbl_801CBD88:
    cmplwi r27, 0x0
    bne lbl_801CBDA0
    addi r3, r30, 0x0
    addi r5, r30, 0xc
    li r4, 0x116
    bl __assert
lbl_801CBDA0:
    cmplwi r26, 0x0
    bne lbl_801CBDB8
    addi r3, r30, 0x0
    addi r5, r30, 0x18
    li r4, 0x117
    bl __assert
lbl_801CBDB8:
    lwz r3, 0x8(r31)
    lwz r29, 0x58(r3)
    lwz r3, 0x0(r29)
    cmplwi r3, 0x0
    beq lbl_801CBDE4
    lhz r0, 0x4(r29)
    cmplw r0, r27
    bne lbl_801CBDE4
    lhz r0, 0x6(r29)
    cmplw r0, r26
    beq lbl_801CBE84
lbl_801CBDE4:
    cmplwi r3, 0x0
    beq lbl_801CBDF0
    bl HSD_Free
lbl_801CBDF0:
    mr r3, r27
    mr r4, r26
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    bl GXGetTexBufferSize
    mr. r28, r3
    bne lbl_801CBE20
    addi r3, r30, 0x0
    addi r5, r30, 0x24
    li r4, 0x122
    bl __assert
lbl_801CBE20:
    mr r3, r28
    bl HSD_Alloc
    lis r0, 0x4330
    stw r3, 0x0(r29)
    lfs f1, lbl_8027C240(r2)
    sth r27, 0x4(r29)
    lfd f4, lbl_8027C248(r2)
    fmr f3, f1
    sth r26, 0x6(r29)
    stw r27, 0xc(r1)
    lwz r3, 0x4(r31)
    stw r0, 0x8(r1)
    lfd f0, 0x8(r1)
    stw r26, 0x14(r1)
    fsubs f2, f0, f4
    stw r0, 0x10(r1)
    lfd f0, 0x10(r1)
    fsubs f4, f0, f4
    bl HSD_CObjSetViewportfx4
    lwz r3, 0x4(r31)
    mr r5, r27
    mr r7, r26
    li r4, 0x0
    li r6, 0x0
    bl HSD_CObjSetScissorx4
lbl_801CBE84:
    lwz r3, 0x8(r31)
    bl HSD_MObjAddShadowTexture
    b lbl_801CBE98
lbl_801CBE90:
    lwz r3, 0x8(r31)
    bl HSD_MObjDeleteShadowTexture
lbl_801CBE98:
    addi r11, r1, 0x30
    bl _restgpr_26
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void HSD_ShadowAddObject() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr. r30, r3
    beq lbl_801CBF44
    cmplwi r31, 0x0
    bne lbl_801CBEDC
    b lbl_801CBF44
lbl_801CBEDC:
    lwz r3, 0x0(r30)
    mr r4, r3
    b lbl_801CBEF8
lbl_801CBEE8:
    lwz r0, 0x4(r4)
    cmplw r0, r31
    beq lbl_801CBF44
    lwz r4, 0x0(r4)
lbl_801CBEF8:
    cmplwi r4, 0x0
    bne lbl_801CBEE8
    mr r4, r31
    bl HSD_SListPrepend
    cmplwi r31, 0x0
    stw r3, 0x0(r30)
    beq lbl_801CBF44
    lhz r3, 0x4(r31)
    addi r0, r3, 0x1
    sth r0, 0x4(r31)
    lhz r0, 0x4(r31)
    cmplwi r0, 0xffff
    bne lbl_801CBF44
    lis r3, lbl_8021AE3C@ha
    lis r5, lbl_8021AE48@ha
    addi r3, r3, lbl_8021AE3C@l
    li r4, 0x5d
    addi r5, r5, lbl_8021AE48@l
    bl __assert
lbl_801CBF44:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_ShadowDeleteObject() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r3
    beq lbl_801CBFDC
    cmplwi r4, 0x0
    beq lbl_801CBFD0
    b lbl_801CBFA8
lbl_801CBF80:
    lwz r0, 0x4(r3)
    cmplw r0, r4
    bne lbl_801CBFA4
    mr r3, r4
    bl HSD_JObjUnref
    lwz r3, 0x0(r31)
    bl HSD_SListRemove
    stw r3, 0x0(r31)
    b lbl_801CBFDC
lbl_801CBFA4:
    mr r31, r3
lbl_801CBFA8:
    lwz r3, 0x0(r31)
    cmplwi r3, 0x0
    bne lbl_801CBF80
    b lbl_801CBFDC
    b lbl_801CBFD0
lbl_801CBFBC:
    lwz r3, 0x4(r3)
    bl HSD_JObjUnref
    lwz r3, 0x0(r31)
    bl HSD_SListRemove
    stw r3, 0x0(r31)
lbl_801CBFD0:
    lwz r3, 0x0(r31)
    cmplwi r3, 0x0
    bne lbl_801CBFBC
lbl_801CBFDC:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void makeMatrix() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stw r31, 0x4c(r1)
    mr r31, r3
    lwz r3, 0x4(r3)
    bl HSD_CObjGetEyeDistance
    lfs f0, lbl_8027C258(r2)
    fcmpo cr0, f1, f0
    bge lbl_801CC030
    lwz r4, 0x8(r31)
    lis r3, lbl_8021AE70@ha
    addi r3, r3, lbl_8021AE70@l
    addi r4, r4, 0x74
    bl PSMTXCopy
    b lbl_801CC118
lbl_801CC030:
    lwz r3, 0x4(r31)
    bl HSD_CObjGetProjectionType
    cmpwi r3, 0x2
    beq lbl_801CC084
    bge lbl_801CC050
    cmpwi r3, 0x1
    bge lbl_801CC05C
    b lbl_801CC0EC
lbl_801CC050:
    cmpwi r3, 0x4
    bge lbl_801CC0EC
    b lbl_801CC0BC
lbl_801CC05C:
    lwz r4, 0x4(r31)
    addi r3, r1, 0x10
    lfs f3, 0xc(r31)
    lfs f1, 0x40(r4)
    lfs f2, 0x44(r4)
    lfs f4, 0x10(r31)
    lfs f5, 0x14(r31)
    lfs f6, 0x18(r31)
    bl C_MTXLightPerspective
    b lbl_801CC100
lbl_801CC084:
    lwz r4, 0x4(r31)
    addi r3, r1, 0x10
    lfs f0, 0x18(r31)
    stfs f0, 0x8(r1)
    lfs f1, 0x40(r4)
    lfs f2, 0x44(r4)
    lfs f3, 0x48(r4)
    lfs f4, 0x4c(r4)
    lfs f5, 0x38(r4)
    lfs f6, 0xc(r31)
    lfs f7, 0x10(r31)
    lfs f8, 0x14(r31)
    bl C_MTXLightFrustum
    b lbl_801CC100
lbl_801CC0BC:
    lwz r4, 0x4(r31)
    addi r3, r1, 0x10
    lfs f5, 0xc(r31)
    lfs f1, 0x40(r4)
    lfs f2, 0x44(r4)
    lfs f3, 0x48(r4)
    lfs f4, 0x4c(r4)
    lfs f6, 0x10(r31)
    lfs f7, 0x14(r31)
    lfs f8, 0x18(r31)
    bl C_MTXLightOrtho
    b lbl_801CC100
lbl_801CC0EC:
    lis r3, lbl_8021AD20@ha
    li r4, 0x2bb
    addi r3, r3, lbl_8021AD20@l
    la r5, lbl_80276EE8(r13)
    bl __assert
lbl_801CC100:
    lwz r4, 0x4(r31)
    addi r3, r1, 0x10
    lwz r5, 0x8(r31)
    addi r4, r4, 0x54
    addi r5, r5, 0x74
    bl PSMTXConcat
lbl_801CC118:
    lwz r0, 0x54(r1)
    lwz r31, 0x4c(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void HSD_ViewingRectInit() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    addi r11, r1, 0x20
    bl _savegpr_27
    mr. r31, r3
    mr r27, r4
    mr r28, r5
    mr r29, r6
    mr r30, r7
    bne lbl_801CC16C
    lis r3, lbl_8021AD20@ha
    li r4, 0x31e
    addi r3, r3, lbl_8021AD20@l
    la r5, lbl_80276EEC(r13)
    bl __assert
lbl_801CC16C:
    lbz r0, 0x50(r31)
    li r3, 0x0
    rlwimi r0, r3, 6, 25, 25
    mr r3, r28
    stb r0, 0x50(r31)
    mr r4, r27
    addi r5, r31, 0x24
    lwz r6, 0x0(r27)
    lwz r0, 0x4(r27)
    stw r6, 0x0(r31)
    stw r0, 0x4(r31)
    lwz r0, 0x8(r27)
    stw r0, 0x8(r31)
    bl PSVECSubtract
    addic. r0, r31, 0x24
    beq lbl_801CC1B4
    addic. r0, r31, 0x30
    bne lbl_801CC1BC
lbl_801CC1B4:
    li r0, -0x1
    b lbl_801CC214
lbl_801CC1BC:
    lfs f0, 0x24(r31)
    lfd f1, lbl_8027C260(r2)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801CC204
    lfs f0, 0x28(r31)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801CC204
    lfs f0, 0x2c(r31)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801CC204
    li r0, -0x1
    b lbl_801CC214
lbl_801CC204:
    addi r3, r31, 0x24
    addi r4, r31, 0x30
    bl PSVECNormalize
    li r0, 0x0
lbl_801CC214:
    cmpwi r0, 0x0
    bge lbl_801CC230
    lbz r0, 0x50(r31)
    li r3, 0x1
    rlwimi r0, r3, 6, 25, 25
    stb r0, 0x50(r31)
    b lbl_801CC320
lbl_801CC230:
    mr r4, r29
    addi r3, r31, 0x30
    addi r5, r31, 0x18
    bl PSVECCrossProduct
    addic. r0, r31, 0x18
    beq lbl_801CC250
    addic. r0, r31, 0x18
    bne lbl_801CC258
lbl_801CC250:
    li r0, -0x1
    b lbl_801CC2B0
lbl_801CC258:
    lfs f0, 0x18(r31)
    lfd f1, lbl_8027C260(r2)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801CC2A0
    lfs f0, 0x1c(r31)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801CC2A0
    lfs f0, 0x20(r31)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801CC2A0
    li r0, -0x1
    b lbl_801CC2B0
lbl_801CC2A0:
    addi r3, r31, 0x18
    mr r4, r3
    bl PSVECNormalize
    li r0, 0x0
lbl_801CC2B0:
    cmpwi r0, 0x0
    bge lbl_801CC2D0
    addi r3, r31, 0x30
    addi r4, r31, 0x18
    bl HSD_VecGetOrthogonal
    addi r3, r31, 0x18
    mr r4, r3
    bl PSVECNormalize
lbl_801CC2D0:
    addi r3, r31, 0x18
    addi r4, r31, 0x30
    addi r5, r31, 0xc
    bl PSVECCrossProduct
    addi r3, r31, 0x24
    bl PSVECMag
    stfs f1, 0x3c(r31)
    neg r0, r30
    lfs f1, lbl_8027C268(r2)
    or r0, r0, r30
    srwi r0, r0, 31
    lfs f0, lbl_8027C26C(r2)
    stfs f1, 0x4c(r31)
    extsb r3, r0
    stfs f1, 0x40(r31)
    stfs f0, 0x48(r31)
    stfs f0, 0x44(r31)
    lbz r0, 0x50(r31)
    rlwimi r0, r3, 7, 24, 24
    stb r0, 0x50(r31)
lbl_801CC320:
    addi r11, r1, 0x20
    bl _restgpr_27
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

#else
/* RKO (01/10/26 07:59) — T5.46: C del port de las sombras de HSD (HSD_Shadow, 0x28 B de la reserva lbl_8024CD28):
 * reserva y liberación, tamaño de la textura (buffer de HSD_Alloc + viewport/scissor de su CObj), posición de la luz,
 * lista de JObj que proyectan, render a textura (estado de TEV/PE/canal, cuadrado de fondo y JObj; GX es nulo en el
 * port hasta F7: la FIFO 0xCC008000 no se escribe, salvo, desde T7.7, los vértices del cuadrado de fondo, que van por la
 * FIFO del port), matriz de proyección de la textura y rectángulo de visión.
 * Los inline de HSD (HSD_ShadowSetSize dentro de SetActive/EndRender, unref de hsdObj, ref de JObj,
 * HSD_VecNormalize) se reescriben como ayudantes static con los mismos asertos.
 * RKO (24/10/26 20:37) — T7.10 (R): desfasado: desde T7.9 todo el GX del port escribe su FIFO (port/src/os/gx/), no solo los
 * vértices del cuadrado de fondo; desde T7.10 llega a la imagen (volcado .dff y dffview). */
#include <math.h>
#include "sysdolphin/lobj.h"    /* HSD_LObj (+ HSD_Obj, HSD_JObj) */
#include "sysdolphin/mobj.h"    /* HSD_TObj, HSD_SList */
#include "sysdolphin/objalloc.h"
#include "guest/ppcfp.h"
#include "guest/gxfifo.h"       /* RKO (23/10/26 19:31) — T7.7: la FIFO de GX del port (HSD_ShadowStartRender) */

/* los vectores y matrices locales son gf32 (big-endian, como en la RAM de consola) y se pasan como void* a funciones
 * que los leen en big-endian: el aviso de orden de escalares no aplica */
#pragma GCC diagnostic ignored "-Wscalar-storage-order"

typedef struct DISC_STRUCT HSD_Shadow {
    DISC_PTR(HSD_SList) objects; /* 0x00 JObj que proyectan */
    DISC_PTR(void) camera;       /* 0x04 HSD_CObj (tipo local de cobj.c) */
    DISC_PTR(HSD_TObj) texture;  /* 0x08 */
    f32 scaleS;                  /* 0x0C */
    f32 scaleT;                  /* 0x10 */
    f32 transS;                  /* 0x14 */
    f32 transT;                  /* 0x18 */
    s32 active;                  /* 0x1C */
    u8 intensity;                /* 0x20 */
    u8 pad21[3];
    DISC_PTR(void) lobj;         /* 0x24 del juego: la LObj de la sombra (fn_80070C14) */
} HSD_Shadow;
GMEM_ASSERT_SIZE(HSD_Shadow, 0x28);

typedef struct DISC_STRUCT HSD_ImageDesc {
    DISC_PTR(void) image_ptr;    /* 0x00 */
    u16 width;                   /* 0x04 */
    u16 height;                  /* 0x06 */
    u32 format;                  /* 0x08 */
    u32 mipmap;                  /* 0x0C */
    f32 minLOD;                  /* 0x10 */
    f32 maxLOD;                  /* 0x14 */
} HSD_ImageDesc;
GMEM_ASSERT_SIZE(HSD_ImageDesc, 0x18);

/* rectángulo de visión de HSD_ViewingRectInit (0x54 B) */
typedef struct DISC_STRUCT HSD_ViewingRect {
    f32 eye[3];                  /* 0x00 */
    f32 up[3];                   /* 0x0C */
    f32 right[3];                /* 0x18 */
    f32 dir[3];                  /* 0x24 interest - eye */
    f32 ndir[3];                 /* 0x30 dir normalizado */
    f32 dist;                    /* 0x3C |dir| */
    f32 xmin, ymax, xmax, ymin;  /* 0x40 -FLT_MAX, FLT_MAX, FLT_MAX, -FLT_MAX */
    u8 flags;                    /* 0x50 0x40 = dir nulo, 0x80 = ortográfica */
    u8 pad51[3];
} HSD_ViewingRect;
GMEM_ASSERT_SIZE(HSD_ViewingRect, 0x54);

#define TEX_IDESC(s)  DP(HSD_ImageDesc, DP(HSD_TObj, (s)->texture)->imagedesc)
#define TOBJ_MTX(t)   ((f32*)((u8*)(t) + 0x74))  /* Mtx de la textura (TObj +0x74) */
#define COBJ_F32(c, o) (((gf32*)((u8*)(c) + (o)))->v)

extern HSD_ObjAllocData lbl_8024CD28; /* reserva de sombras */
extern u8 lbl_8021AD20[];             /* "shadow.c" + cadenas de asertos + HSD_Chan (+0x30), TEV (+0x60) y PE (+0xD4) */
extern char lbl_80276ED8[];           /* "shadow" */
extern char lbl_80276EE0[];           /* "lobj" */
extern char lbl_80276EE8[];           /* "0" */
extern char lbl_80276EEC[];           /* "rect" */
extern char lbl_8021AE3C[];           /* "object.h" */
extern char lbl_8021AE48[];           /* "HSD_OBJ(o)->ref_count != HSD_OBJ_NOREF" */
extern gf32 lbl_8021A7B8[12];          /* Mtx identidad */
extern u8 lbl_8021AC10[];             /* estadísticas de render (+0xC: cargas de matriz) */
extern gf32 lbl_8021AE70[12];          /* Mtx de la textura sin luz (distancia nula) */
extern const gf32 lbl_8027C238;       /* 0.5 */
extern const gf32 lbl_8027C23C;       /* -0.5 */
extern const gf32 lbl_8027C240;       /* 0 */
extern const gf32 lbl_8027C244;       /* 256 */
extern const gf32 lbl_8027C250;       /* 1 */
extern const gf32 lbl_8027C254;       /* -1 */
extern const gf32 lbl_8027C258;       /* FLT_EPSILON */
extern const gf64 lbl_8027C260;       /* FLT_MIN */
extern const gf32 lbl_8027C268;       /* -FLT_MAX */
extern const gf32 lbl_8027C26C;       /* FLT_MAX */

#define SH_FILE ((char*)lbl_8021AD20)
#define SH_STR(o) ((char*)lbl_8021AD20 + (o))

void __assert(char* file, int line, char* cond);
void* HSD_Alloc(u32 size);
void HSD_Free(void* p);
HSD_TObj* HSD_TObjAlloc(void);
void HSD_TObjFree(HSD_TObj* tobj);
void* HSD_ImageDescAlloc(void);
void HSD_ImageDescFree(void* idesc);
void HSD_MObjAddShadowTexture(HSD_TObj* tobj);
void HSD_MObjDeleteShadowTexture(HSD_TObj* tobj);
HSD_SList* HSD_SListPrepend(HSD_SList* list, void* data);
void HSD_JObjUnref(HSD_JObj* jobj);
void HSD_JObjDispAll(HSD_JObj* jobj, void* vmtx, u32 flags, u32 rendermode);
/* CObj (cobj.c; HSD_CObj es un tipo local de cobj.c: aquí void*) */
void* HSD_CObjAlloc(void);
void HSD_CObjSetViewportfx4(void* cobj, f32 l, f32 r, f32 t, f32 b);
void HSD_CObjSetScissorx4(void* cobj, u16 l, u16 r, u16 t, u16 b);
f32 HSD_CObjGetEyeDistance(void* cobj);
s32 HSD_CObjSetCurrent(void* cobj);
void HSD_CObjEndCurrent(void);
void HSD_CObjGetInterest(void* cobj, void* v);
void HSD_CObjSetEyePosition(void* cobj, const void* v);
u8 HSD_CObjGetProjectionType(void* cobj);
s32 HSD_LObjGetPosition(HSD_LObj* lobj, void* pos);
/* estado de HSD (state.c, tev2.c, pobj3.c) */
void HSD_StateInitTev(void);
void HSD_SetupTevStageAll(void* tev);
void HSD_StateSetNumTexGens(void);
void HSD_SetupPEMode(u32 mode, void* pe);
void HSD_SetupChannelAll(void* ch);
void HSD_StateSetCullMode(s32 mode);
void HSD_ClearVtxDesc(void);
/* GX y mtx del SDK (shims de port/src/os o stubs UNIMPL) */
void GXSetTexCopySrc(u16 left, u16 top, u16 wd, u16 ht);
void GXSetTexCopyDst(u16 wd, u16 ht, u32 fmt, u8 mipmap);
u32 GXGetTexBufferSize(u16 w, u16 h, u32 fmt, u8 mipmap, u8 max_lod);
void GXSetProjection(void* mtx44, u32 type);
void GXSetViewport(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz);
void GXSetScissor(u32 left, u32 top, u32 wd, u32 ht);
void GXCopyTex(void* dest, u8 clear);
void GXPixModeSync(void);
void GXInvalidateTexAll(void);
void C_MTXOrtho(void* m44, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
void C_MTXLightPerspective(void* m, f32 fovy, f32 aspect, f32 scaleS, f32 scaleT, f32 transS, f32 transT);
void C_MTXLightFrustum(void* m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 scaleS, f32 scaleT, f32 transS,
                       f32 transT);
void C_MTXLightOrtho(void* m, f32 t, f32 b, f32 l, f32 r, f32 scaleS, f32 scaleT, f32 transS, f32 transT);
void PSMTXCopy(const f32* src, f32* dst);
void PSMTXConcat(const f32* a, const f32* b, f32* ab);
f32 PSVECMag(const void* v);
void PSVECAdd(const void* a, const void* b, void* d);
void PSVECSubtract(const void* va, const void* vb, void* vd);
void PSVECNormalize(const void* vs, void* vd);
void PSVECCrossProduct(const void* va, const void* vb, void* vd);
void PSQUATScale(const void* q, void* r, f32 scale);
void HSD_VecGetOrthogonal(const void* src, void* dst);

void HSD_ShadowDeleteObject(HSD_Shadow* shadow, HSD_JObj* jobj);
void makeMatrix(HSD_Shadow* shadow);

/* inline de object.h: soltar una referencia (0xFFFF = sin cuenta: cuenta como la última); a cero, release + destroy */
static void shadow_obj_unref(void* p) {
    HSD_Obj* o = (HSD_Obj*)p;
    u16 rc;
    s32 dead;

    if (o == NULL) return;
    rc = o->ref_count;
    if (rc == HSD_OBJ_NOREF) {
        dead = 1;
    } else {
        o->ref_count = (u16)(rc - 1);
        dead = rc == 0;
    }
    if (dead && o != NULL) {
        GFNCALL(void (*)(void*), DP(HSD_ClassInfo, o->class_info)->release)(o);
        GFNCALL(void (*)(void*), DP(HSD_ClassInfo, o->class_info)->destroy)(o);
    }
}

/* HSD_ShadowSetSize en línea (también en SetActive y EndRender): rehacer el buffer de la textura si no existe o cambia
 * el tamaño, y ajustar viewport y scissor de la cámara */
static void shadow_set_size(HSD_Shadow* shadow, u16 w, u16 h) {
    HSD_ImageDesc* idesc;
    u32 size;

    if (shadow == NULL) __assert(SH_FILE, 0x115, lbl_80276ED8);
    if (w == 0) __assert(SH_FILE, 0x116, SH_STR(0xC));
    if (h == 0) __assert(SH_FILE, 0x117, SH_STR(0x18));
    idesc = TEX_IDESC(shadow);
    if (idesc->image_ptr != 0 && idesc->width == w && idesc->height == h) return;
    if (idesc->image_ptr != 0) HSD_Free(DP(void, idesc->image_ptr));
    size = GXGetTexBufferSize(w, h, 0, 0, 0);
    if (size == 0) __assert(SH_FILE, 0x122, SH_STR(0x24));
    DP_SET(idesc->image_ptr, HSD_Alloc(size));
    idesc->width = w;
    idesc->height = h;
    HSD_CObjSetViewportfx4(DP(void, shadow->camera), lbl_8027C240.v, (f32)w, lbl_8027C240.v, (f32)h);
    HSD_CObjSetScissorx4(DP(void, shadow->camera), 0, w, 0, h);
}

/* HSD_VecNormalize en línea: -1 si algún puntero es NULL (en 32 bits) o el vector es nulo (|x|,|y|,|z| ≤ FLT_MIN) */
static s32 shadow_vec_normalize(u32 src, u32 dst) {
    const gf32* v;
    f64 eps;

    if (src == 0 || dst == 0) return -1;
    v = DP(gf32, src);
    eps = lbl_8027C260.v;
    if (fabsf(v[0].v) <= eps && fabsf(v[1].v) <= eps && fabsf(v[2].v) <= eps) return -1;
    PSVECNormalize(v, DP(void, dst));
    return 0;
}

HSD_Shadow* HSD_ShadowAlloc(void) {
    HSD_Shadow* shadow = (HSD_Shadow*)HSD_ObjAlloc(&lbl_8024CD28);
    HSD_TObj* tobj;
    HSD_ImageDesc* idesc;

    memset(shadow, 0, 0x28);
    DP_SET(shadow->camera, HSD_CObjAlloc());
    tobj = HSD_TObjAlloc();
    tobj->src = 0;
    tobj->wrap_s = 0;
    tobj->wrap_t = 0;
    tobj->flags = 0x540103;
    DP_SET(tobj->imagedesc, HSD_ImageDescAlloc());
    DP_SET(shadow->texture, tobj);
    shadow->scaleS = lbl_8027C238.v;
    shadow->scaleT = lbl_8027C23C.v;
    shadow->transS = lbl_8027C238.v;
    shadow->transT = lbl_8027C238.v;
    shadow->intensity = 0;
    idesc = TEX_IDESC(shadow);
    idesc->format = 0;
    TEX_IDESC(shadow)->width = 0x100;
    TEX_IDESC(shadow)->height = 0x100;
    HSD_CObjSetViewportfx4(DP(void, shadow->camera), lbl_8027C240.v, lbl_8027C244.v, lbl_8027C240.v, lbl_8027C244.v);
    HSD_CObjSetScissorx4(DP(void, shadow->camera), 0, 0x100, 0, 0x100);
    return shadow;
}

void HSD_ShadowFree(HSD_Shadow* shadow) {
    HSD_TObj* tobj;

    if (shadow == NULL) return;
    shadow_obj_unref(DP(void, shadow->camera));
    HSD_ShadowDeleteObject(shadow, NULL);
    if (shadow->active != 0) HSD_MObjDeleteShadowTexture(DP(HSD_TObj, shadow->texture));
    if (TEX_IDESC(shadow)->image_ptr != 0) HSD_Free(DP(void, TEX_IDESC(shadow)->image_ptr));
    tobj = DP(HSD_TObj, shadow->texture);
    HSD_ImageDescFree(DP(void, tobj->imagedesc));
    HSD_TObjFree(tobj);
    HSD_ObjFree(&lbl_8024CD28, shadow);
}

/* origen y destino de la copia EFB → textura (formato 0x20, sin mipmap) */
void HSD_ShadowInit(HSD_Shadow* shadow) {
    HSD_ImageDesc* idesc;

    if (shadow == NULL) __assert(SH_FILE, 0xF5, lbl_80276ED8);
    idesc = TEX_IDESC(shadow);
    GXSetTexCopySrc(0, 0, idesc->width, idesc->height);
    GXSetTexCopyDst(idesc->width, idesc->height, 0x20, 0);
}

void HSD_ShadowSetSize(HSD_Shadow* shadow, s32 w, s32 h) {
    shadow_set_size(shadow, (u16)w, (u16)h);
}

/* dibujar en la textura: fondo (cuadrado 0..1 con el color de intensidad) y los JObj que proyectan con la cámara de la
 * luz (si está a distancia y se puede activar), dentro de un margen de 2 píxeles */
void HSD_ShadowStartRender(HSD_Shadow* shadow) {
    gf32 proj[4][4];
    void* cobj;
    HSD_ImageDesc* idesc;
    u8* chan;
    HSD_SList* l;

    if (shadow == NULL) __assert(SH_FILE, 0x159, lbl_80276ED8);
    if (shadow->camera == 0) __assert(SH_FILE, 0x15A, SH_STR(0xE0));
    if (shadow->texture == 0) __assert(SH_FILE, 0x15B, SH_STR(0xF0));
    if (DP(HSD_TObj, shadow->texture)->imagedesc == 0) __assert(SH_FILE, 0x15C, SH_STR(0x100));
    cobj = DP(void, shadow->camera);
    idesc = TEX_IDESC(shadow);
    if (shadow->active == 0) return;

    HSD_StateInitTev();
    HSD_SetupTevStageAll(SH_STR(0x60));
    HSD_StateSetNumTexGens();
    HSD_SetupPEMode(0, SH_STR(0xD4));
    chan = (u8*)SH_STR(0x30);
    chan[0x10] = 0xFF;
    chan[0x11] = 0xFF;
    chan[0x12] = 0xFF;
    HSD_SetupChannelAll(chan);
    C_MTXOrtho((void*)proj, lbl_8027C250.v, lbl_8027C240.v, lbl_8027C240.v, lbl_8027C250.v, lbl_8027C254.v,
               lbl_8027C250.v);
    GXSetProjection((void*)proj, 1);
    GXSetViewport(lbl_8027C240.v, lbl_8027C240.v, (f32)idesc->width, (f32)idesc->height, lbl_8027C240.v,
                  lbl_8027C250.v);
    GXSetScissor(0, 0, idesc->width, idesc->height);
    GXLoadPosMtxImm((void*)lbl_8021A7B8, 0);
    ((gu32*)(lbl_8021AC10 + 0xC))->v++;
    GXSetCurrentMtx(0);
    HSD_ClearVtxDesc();
    GXSetVtxDesc(9, 1);         /* GX_VA_POS, GX_DIRECT */
    GXSetVtxAttrFmt(0, 9, 0, 0, 0); /* GX_VTXFMT0, POS_XY, U8 */
    HSD_StateSetCullMode(2);
    GXBegin(0x80, 0, 4);        /* GX_QUADS: (0,1) (1,1) (1,0) (0,0) en u8 */
    /* RKO (23/10/26 19:31) — T7.7: los 4 vértices por la FIFO del port, en el orden del asm (stb 0, 1, 1, 1, 1, 0, 0, 0) */
    gxfifo_u8(0); gxfifo_u8(1); /* (0,1) */
    gxfifo_u8(1); gxfifo_u8(1); /* (1,1) */
    gxfifo_u8(1); gxfifo_u8(0); /* (1,0) */
    gxfifo_u8(0); gxfifo_u8(0); /* (0,0) */
    chan[0x10] = shadow->intensity;
    chan[0x11] = shadow->intensity;
    chan[0x12] = shadow->intensity;
    HSD_SetupChannelAll(chan);

    if (shadow->objects == 0) return;
    if (!(HSD_CObjGetEyeDistance(cobj) >= lbl_8027C258.v)) return;
    if (HSD_CObjSetCurrent(cobj) == 0) return;
    GXSetScissor(2, 2, (u32)idesc->width - 4, (u32)idesc->height - 4);
    for (l = DP(HSD_SList, shadow->objects); l != NULL; l = DP(HSD_SList, l->next))
        HSD_JObjDispAll(DP(HSD_JObj, l->data), NULL, 5, 0x04000000);
    HSD_CObjEndCurrent();
}

/* copiar el EFB a la textura (creando el buffer si aún no existe) y rehacer su matriz */
void HSD_ShadowEndRender(HSD_Shadow* shadow) {
    HSD_ImageDesc* idesc;

    if (shadow == NULL) __assert(SH_FILE, 0x1ED, lbl_80276ED8);
    idesc = TEX_IDESC(shadow);
    if (idesc->image_ptr == 0) shadow_set_size(shadow, idesc->width, idesc->height);
    GXCopyTex(DP(void, idesc->image_ptr), 1);
    GXPixModeSync();
    GXInvalidateTexAll();
    makeMatrix(shadow);
}

/* ojo de la cámara de la sombra: luz infinita (1) → interés + posición escalada a la distancia dada; puntual/foco
 * (2/3) → la posición de la luz */
void HSD_ShadowCopyLightPos(HSD_Shadow* shadow, HSD_LObj* lobj, f32 dist) {
    gf32 pos[3], interest[3], eye[3];
    f32 mag;

    /* a cero: PSQUATScale sigue como stub UNIMPL en el port y no escribe su salida (PSVECAdd tiene C desde T5.56; RKO 09/10/26 19:35) */
    memset(pos, 0, sizeof(pos));
    memset(interest, 0, sizeof(interest));
    memset(eye, 0, sizeof(eye));
    if (shadow == NULL) __assert(SH_FILE, 0x211, lbl_80276ED8);
    if (lobj == NULL) __assert(SH_FILE, 0x212, lbl_80276EE0);
    switch (lobj->flags & LOBJ_TYPE_MASK) {
    case 1:
        HSD_CObjGetInterest(DP(void, shadow->camera), (void*)interest);
        HSD_LObjGetPosition(lobj, (void*)pos);
        mag = PSVECMag((void*)pos);
        PSQUATScale((void*)pos, (void*)pos, dist / (lbl_8027C258.v + mag));
        PSVECAdd((void*)interest, (void*)pos, (void*)eye);
        HSD_CObjSetEyePosition(DP(void, shadow->camera), (void*)eye);
        break;
    case 2:
    case 3:
        HSD_LObjGetPosition(lobj, (void*)eye);
        HSD_CObjSetEyePosition(DP(void, shadow->camera), (void*)eye);
        break;
    default:
        __assert(SH_FILE, 0x224, lbl_80276EE8);
        break;
    }
}

/* activar (registrar la textura en las MObj; crea el buffer si falta) o desactivar; sin cambio, nada */
void HSD_ShadowSetActive(HSD_Shadow* shadow, s32 active) {
    HSD_ImageDesc* idesc;

    if (shadow == NULL) __assert(SH_FILE, 0x23A, lbl_80276ED8);
    if (shadow->active != 0 && active != 0) return;
    if (shadow->active == 0 && active == 0) return;
    shadow->active = active;
    if (active != 0) {
        idesc = TEX_IDESC(shadow);
        if (idesc->image_ptr == 0) shadow_set_size(shadow, idesc->width, idesc->height);
        HSD_MObjAddShadowTexture(DP(HSD_TObj, shadow->texture));
    } else {
        HSD_MObjDeleteShadowTexture(DP(HSD_TObj, shadow->texture));
    }
}

/* añadir un JObj que proyecta (sin repetir) y tomarle una referencia */
void HSD_ShadowAddObject(HSD_Shadow* shadow, HSD_JObj* jobj) {
    HSD_SList* l;

    if (shadow == NULL || jobj == NULL) return;
    for (l = DP(HSD_SList, shadow->objects); l != NULL; l = DP(HSD_SList, l->next)) {
        if (l->data == GADDR(jobj)) return;
    }
    DP_SET(shadow->objects, HSD_SListPrepend(DP(HSD_SList, shadow->objects), jobj));
    if (jobj != NULL) {
        jobj->object.ref_count++;
        if (jobj->object.ref_count == HSD_OBJ_NOREF) __assert(lbl_8021AE3C, 0x5D, lbl_8021AE48);
    }
}

/* quitar un JObj (o todos, con NULL) soltando su referencia */
void HSD_ShadowDeleteObject(HSD_Shadow* shadow, HSD_JObj* jobj) {
    gu32* link;
    HSD_SList* l;

    if (shadow == NULL) return;
    if (jobj != NULL) {
        /* objects es el primer campo, como next en HSD_SList: la sombra hace de nodo cabeza */
        for (link = (gu32*)shadow; (l = DP(HSD_SList, link->v)) != NULL; link = (gu32*)l) {
            if (l->data == GADDR(jobj)) {
                HSD_JObjUnref(jobj);
                DP_SET(link->v, HSD_SListRemove(DP(HSD_SList, link->v)));
                return;
            }
        }
        return;
    }
    while ((l = DP(HSD_SList, shadow->objects)) != NULL) {
        HSD_JObjUnref(DP(HSD_JObj, l->data));
        DP_SET(shadow->objects, HSD_SListRemove(DP(HSD_SList, shadow->objects)));
    }
}

/* matriz de la textura de sombra: proyección de la luz según el tipo de cámara · vista; con distancia nula, la fija */
void makeMatrix(HSD_Shadow* shadow) {
    gf32 m[12];
    u8* c;
    HSD_TObj* tobj;

    if (!(HSD_CObjGetEyeDistance(DP(void, shadow->camera)) >= lbl_8027C258.v)) {
        PSMTXCopy((const f32*)lbl_8021AE70, TOBJ_MTX(DP(HSD_TObj, shadow->texture)));
        return;
    }
    switch (HSD_CObjGetProjectionType(DP(void, shadow->camera))) {
    case 1:
        c = DP(u8, shadow->camera);
        C_MTXLightPerspective((void*)m, COBJ_F32(c, 0x40), COBJ_F32(c, 0x44), shadow->scaleS, shadow->scaleT,
                              shadow->transS, shadow->transT);
        break;
    case 2:
        c = DP(u8, shadow->camera);
        C_MTXLightFrustum((void*)m, COBJ_F32(c, 0x40), COBJ_F32(c, 0x44), COBJ_F32(c, 0x48), COBJ_F32(c, 0x4C),
                          COBJ_F32(c, 0x38), shadow->scaleS, shadow->scaleT, shadow->transS, shadow->transT);
        break;
    case 3:
        c = DP(u8, shadow->camera);
        C_MTXLightOrtho((void*)m, COBJ_F32(c, 0x40), COBJ_F32(c, 0x44), COBJ_F32(c, 0x48), COBJ_F32(c, 0x4C),
                        shadow->scaleS, shadow->scaleT, shadow->transS, shadow->transT);
        break;
    default:
        __assert(SH_FILE, 0x2BB, lbl_80276EE8);
        break;
    }
    tobj = DP(HSD_TObj, shadow->texture);
    PSMTXConcat((f32*)m, (f32*)(DP(u8, shadow->camera) + 0x54), TOBJ_MTX(tobj));
}

/* rectángulo de visión desde el ojo hacia el interés (dirección, derecha y arriba normalizados, distancia y límites
 * abiertos); dirección nula → flag 0x40 y nada más */
void HSD_ViewingRectInit(HSD_ViewingRect* rect, const void* eye, const void* interest, const void* up, s32 ortho) {
    u32 ra;
    const gu32* e = (const gu32*)eye;

    if (rect == NULL) __assert(SH_FILE, 0x31E, lbl_80276EEC);
    rect->flags &= ~0x40;
    ((gu32*)rect->eye)[0].v = e[0].v;
    ((gu32*)rect->eye)[1].v = e[1].v;
    ((gu32*)rect->eye)[2].v = e[2].v;
    PSVECSubtract(interest, eye, rect->dir);
    ra = GADDR(rect);
    if (shadow_vec_normalize(ra + 0x24, ra + 0x30) < 0) {
        rect->flags |= 0x40;
        return;
    }
    PSVECCrossProduct(rect->ndir, up, rect->right);
    if (shadow_vec_normalize(ra + 0x18, ra + 0x18) < 0) {
        HSD_VecGetOrthogonal(rect->ndir, rect->right);
        PSVECNormalize(rect->right, rect->right);
    }
    PSVECCrossProduct(rect->right, rect->ndir, rect->up);
    rect->dist = PSVECMag(rect->dir);
    rect->ymin = lbl_8027C268.v;
    rect->xmin = lbl_8027C268.v;
    rect->xmax = lbl_8027C26C.v;
    rect->ymax = lbl_8027C26C.v;
    rect->flags = (u8)((rect->flags & ~0x80) | (ortho != 0 ? 0x80 : 0));
}
#endif
