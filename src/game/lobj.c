/* RKO (30/09/26 22:34) — T5.45: game/lobj.c (0x801B0C84-0x801B345C, G4NJDA; decomp propio desde el asm de GNT4 — KAR no se copia): luces de HSD (LObj: flags, máscaras de luz, luces activas y actuales, animación, carga y clase hsdLObj). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void GXInitLightAttn();
void GXInitLightColor();
void GXInitLightDir();
void GXInitLightDistAttn();
void GXInitLightPos();
void GXInitLightSpot();
void GXLoadLightObjImm();
void HSD_AObjInterpretAnim();
void HSD_AObjLoadDesc();
void HSD_AObjRemove();
void HSD_AObjReqAnim();
void HSD_Panic();
void HSD_SListPrepend();
void HSD_SListRemove();
void HSD_WObjAddAnim();
void HSD_WObjAlloc();
void HSD_WObjGetPosition();
void HSD_WObjInterpretAnim();
void HSD_WObjLoadDesc();
void HSD_WObjReqAnim();
void HSD_WObjSetPosition();
void OSReport();
void PSMTXMultVec();
void PSMTXMultVecSR();
void PSVECAdd();
void PSVECNormalize();
void PSVECSubtract();
void __assert();
void _restgpr_24();
void _savegpr_24();
void hsdInitClassInfo();
void hsdNew();
void hsdSearchClassInfo();
extern u8 jumptable_80219A9C[];
extern u8 jumptable_80219B08[];
extern u8 lbl_802058B0[];
extern u8 lbl_802058BC[];
extern u8 lbl_80219A58[];
extern u8 lbl_80219AD4[];
extern u8 lbl_80219AE0[];
extern u8 lbl_80219B2C[];
extern u8 lbl_80219B3C[];
extern u8 lbl_80219B70[];
extern u8 lbl_8021ACA0[];
extern u8 lbl_8024B100[];
extern u8 lbl_80276C90[7];
extern u8 lbl_80276C98[2];
extern u8 lbl_80276C9C[7];
extern u8 lbl_80276CA4[5];
extern u8 lbl_80276CAC[4];
extern u8 lbl_80276CB0[4];
extern u8 lbl_80276CB4[3];
extern u8 lbl_80277950[4];
extern u8 lbl_80277954[4];
extern u8 lbl_80277958[4];
extern u8 lbl_8027795C[4];
extern u8 lbl_80277960[4];
extern u8 lbl_80277964[4];
extern u8 lbl_80277968[8];
extern const gf64 lbl_8027BF38;
extern const gf32 lbl_8027BF40;
extern const gf32 lbl_8027BF44;
extern const gf32 lbl_8027BF48;
extern const gf64 lbl_8027BF50;
extern const gf32 lbl_8027BF58;
extern const gf32 lbl_8027BF5C;
extern const gf32 lbl_8027BF60;
extern const gf32 lbl_8027BF64;
extern const gf32 lbl_8027BF68;
void HSD_LObjSetFlags();
void HSD_LObjClearFlags();
void HSD_LObjGetLightMaskDiffuse();
void HSD_LObjGetLightMaskAttnFunc();
void HSD_LObjGetLightMaskAlpha();
void HSD_LObjGetLightMaskSpecular();
void HSD_LObjGetNbActive();
void HSD_LObjGetActiveByID();
void HSD_LObjGetActiveByIndex();
void LObjUpdateFunc();
void HSD_LObjAnimAll();
void HSD_LObjReqAnimByFlags();
void HSD_LObjGetLightVector();
void HSD_LObjSetup();
void HSD_LObjSetupSpecularInit();
void HSD_LObjSetupInit();
void HSD_LObjAddCurrent();
void HSD_LObjDeleteCurrent();
void HSD_LObjDeleteCurrentAll();
void HSD_LObjGetCurrentByType();
void HSD_LightID2Index();
void HSD_Index2LightID();
void HSD_LObjRemoveAll();
void HSD_LObjSetColor();
void HSD_LObjSetSpot();
void HSD_LObjSetDistAttn();
void HSD_LObjSetPosition();
void HSD_LObjGetPosition();
void HSD_LObjSetInterest();
void HSD_LObjGetInterest();
void HSD_LObjAlloc();
void HSD_LObjGetPositionWObj();
void HSD_LObjGetInterestWObj();
void LObjLoad();
void HSD_LObjLoadDesc();
void HSD_LObjAddAnimAll();
void LObjRelease();
void LObjAmnesia();
void LObjInfoInit();

asm void HSD_LObjSetFlags() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    lhz r0, 0x8(r3)
    or r0, r0, r4
    sth r0, 0x8(r3)
    blr
}

asm void HSD_LObjClearFlags() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    lhz r0, 0x8(r3)
    andc r0, r0, r4
    sth r0, 0x8(r3)
    blr
}

asm void HSD_LObjGetLightMaskDiffuse() {
    nofralloc
    lwz r3, lbl_8027795C(r13)
    blr
}

asm void HSD_LObjGetLightMaskAttnFunc() {
    nofralloc
    lwz r3, lbl_80277964(r13)
    blr
}

asm void HSD_LObjGetLightMaskAlpha() {
    nofralloc
    lwz r3, lbl_80277968(r13)
    blr
}

asm void HSD_LObjGetLightMaskSpecular() {
    nofralloc
    lwz r3, lbl_80277960(r13)
    blr
}

asm void HSD_LObjGetNbActive() {
    nofralloc
    lwz r3, lbl_80277958(r13)
    blr
}

asm void HSD_LObjGetActiveByID() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl HSD_LightID2Index
    cmpwi r3, 0x0
    blt lbl_801B0D10
    cmpwi r3, 0x9
    bge lbl_801B0D10
    lis r4, lbl_8024B100@ha
    slwi r0, r3, 2
    addi r3, r4, lbl_8024B100@l
    lwzx r3, r3, r0
    b lbl_801B0D14
lbl_801B0D10:
    li r3, 0x0
lbl_801B0D14:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_LObjGetActiveByIndex() {
    nofralloc
    cmpwi r3, 0x0
    blt lbl_801B0D48
    cmpwi r3, 0x8
    bge lbl_801B0D48
    lis r4, lbl_8024B100@ha
    slwi r0, r3, 2
    addi r3, r4, lbl_8024B100@l
    lwzx r3, r3, r0
    blr
lbl_801B0D48:
    li r3, 0x0
    blr
}

asm void LObjUpdateFunc() {
    nofralloc
    cmplwi r3, 0x0
    stwu r1, -0x10(r1)
    beq lbl_801B0F94
    subi r0, r4, 0x9
    cmplwi r0, 0xd
    bgt lbl_801B0F94
    lis r4, jumptable_80219A9C@ha
    slwi r0, r0, 2
    addi r4, r4, jumptable_80219A9C@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    lfs f1, 0x0(r5)
    lfd f0, lbl_8027BF38(r2)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_801B0DA4
    lhz r0, 0x8(r3)
    rlwinm r0, r0, 0, 27, 25
    sth r0, 0x8(r3)
    b lbl_801B0F94
lbl_801B0DA4:
    lhz r0, 0x8(r3)
    ori r0, r0, 0x20
    sth r0, 0x8(r3)
    b lbl_801B0F94
    lhz r0, 0x8(r3)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_801B0DCC
    lfs f0, 0x0(r5)
    stfs f0, 0x20(r3)
    b lbl_801B0F94
lbl_801B0DCC:
    lfs f0, 0x0(r5)
    stfs f0, 0x20(r3)
    b lbl_801B0F94
    lhz r0, 0x8(r3)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_801B0DF0
    lfs f0, 0x0(r5)
    stfs f0, 0x24(r3)
    b lbl_801B0F94
lbl_801B0DF0:
    lfs f0, 0x0(r5)
    stfs f0, 0x2c(r3)
    b lbl_801B0F94
    lhz r0, 0x8(r3)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_801B0E14
    lfs f0, 0x0(r5)
    stfs f0, 0x28(r3)
    b lbl_801B0F94
lbl_801B0E14:
    lfs f0, 0x0(r5)
    stfs f0, 0x28(r3)
    b lbl_801B0F94
    lhz r0, 0x8(r3)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_801B0F94
    lfs f0, 0x0(r5)
    stfs f0, 0x2c(r3)
    b lbl_801B0F94
    lhz r0, 0x8(r3)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_801B0F94
    lfs f0, 0x0(r5)
    stfs f0, 0x30(r3)
    b lbl_801B0F94
    lhz r0, 0x8(r3)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_801B0F94
    lfs f0, 0x0(r5)
    stfs f0, 0x34(r3)
    b lbl_801B0F94
    lfs f0, 0x0(r5)
    lfs f1, lbl_8027BF40(r2)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B0E80
    b lbl_801B0E98
lbl_801B0E80:
    lfs f1, lbl_8027BF44(r2)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801B0E94
    b lbl_801B0E98
lbl_801B0E94:
    fmr f1, f0
lbl_801B0E98:
    lfs f0, lbl_8027BF48(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0x10(r3)
    b lbl_801B0F94
    lfs f0, 0x0(r5)
    lfs f1, lbl_8027BF40(r2)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B0ECC
    b lbl_801B0EE4
lbl_801B0ECC:
    lfs f1, lbl_8027BF44(r2)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801B0EE0
    b lbl_801B0EE4
lbl_801B0EE0:
    fmr f1, f0
lbl_801B0EE4:
    lfs f0, lbl_8027BF48(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0x11(r3)
    b lbl_801B0F94
    lfs f0, 0x0(r5)
    lfs f1, lbl_8027BF40(r2)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B0F18
    b lbl_801B0F30
lbl_801B0F18:
    lfs f1, lbl_8027BF44(r2)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801B0F2C
    b lbl_801B0F30
lbl_801B0F2C:
    fmr f1, f0
lbl_801B0F30:
    lfs f0, lbl_8027BF48(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0x12(r3)
    b lbl_801B0F94
    lfs f0, 0x0(r5)
    lfs f1, lbl_8027BF40(r2)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B0F64
    b lbl_801B0F7C
lbl_801B0F64:
    lfs f1, lbl_8027BF44(r2)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801B0F78
    b lbl_801B0F7C
lbl_801B0F78:
    fmr f1, f0
lbl_801B0F7C:
    lfs f0, lbl_8027BF48(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0x13(r3)
lbl_801B0F94:
    addi r1, r1, 0x10
    blr
}

asm void HSD_LObjAnimAll() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    beq lbl_801B0FFC
    mr r31, r3
    b lbl_801B0FF4
lbl_801B0FBC:
    cmplwi r31, 0x0
    beq lbl_801B0FF0
    lwz r5, 0x0(r31)
    mr r4, r31
    lwz r3, 0x48(r31)
    lwz r5, 0x40(r5)
    bl HSD_AObjInterpretAnim
    mr r3, r31
    bl HSD_LObjGetPositionWObj
    bl HSD_WObjInterpretAnim
    mr r3, r31
    bl HSD_LObjGetInterestWObj
    bl HSD_WObjInterpretAnim
lbl_801B0FF0:
    lwz r31, 0xc(r31)
lbl_801B0FF4:
    cmplwi r31, 0x0
    bne lbl_801B0FBC
lbl_801B0FFC:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_LObjReqAnimByFlags() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmplwi r3, 0x0
    stw r0, 0x24(r1)
    stfd f31, 0x18(r1)
    fmr f31, f1
    stw r31, 0x14(r1)
    beq lbl_801B1078
    mr r31, r3
    b lbl_801B1070
lbl_801B1038:
    cmplwi r31, 0x0
    beq lbl_801B106C
    fmr f1, f31
    lwz r3, 0x48(r31)
    bl HSD_AObjReqAnim
    mr r3, r31
    bl HSD_LObjGetPositionWObj
    fmr f1, f31
    bl HSD_WObjReqAnim
    mr r3, r31
    bl HSD_LObjGetInterestWObj
    fmr f1, f31
    bl HSD_WObjReqAnim
lbl_801B106C:
    lwz r31, 0xc(r31)
lbl_801B1070:
    cmplwi r31, 0x0
    bne lbl_801B1038
lbl_801B1078:
    lwz r0, 0x24(r1)
    lfd f31, 0x18(r1)
    lwz r31, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_LObjGetLightVector() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r6, lbl_802058B0@ha
    lis r5, lbl_802058BC@ha
    stw r0, 0x34(r1)
    addi r7, r6, lbl_802058B0@l
    addi r6, r5, lbl_802058BC@l
    stw r31, 0x2c(r1)
    mr r31, r4
    stw r30, 0x28(r1)
    mr. r30, r3
    lwz r9, 0x0(r7)
    lwz r8, 0x4(r7)
    lwz r7, 0x8(r7)
    lwz r5, 0x0(r6)
    lwz r4, 0x4(r6)
    lwz r0, 0x8(r6)
    stw r9, 0x14(r1)
    stw r8, 0x18(r1)
    stw r7, 0x1c(r1)
    stw r5, 0x8(r1)
    stw r4, 0xc(r1)
    stw r0, 0x10(r1)
    beq lbl_801B119C
    addi r4, r1, 0x14
    bl HSD_LObjGetPosition
    mr r3, r30
    addi r4, r1, 0x8
    bl HSD_LObjGetInterest
    mr r5, r31
    addi r3, r1, 0x8
    addi r4, r1, 0x14
    bl PSVECSubtract
    cmplwi r31, 0x0
    beq lbl_801B1120
    bne lbl_801B1128
lbl_801B1120:
    li r0, -0x1
    b lbl_801B1180
lbl_801B1128:
    lfs f0, 0x0(r31)
    lfd f1, lbl_8027BF50(r2)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B1170
    lfs f0, 0x4(r31)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B1170
    lfs f0, 0x8(r31)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B1170
    li r0, -0x1
    b lbl_801B1180
lbl_801B1170:
    mr r3, r31
    mr r4, r31
    bl PSVECNormalize
    li r0, 0x0
lbl_801B1180:
    cmpwi r0, 0x0
    beq lbl_801B119C
    lfs f1, lbl_8027BF40(r2)
    lfs f0, lbl_8027BF44(r2)
    stfs f1, 0x0(r31)
    stfs f1, 0x4(r31)
    stfs f0, 0x8(r31)
lbl_801B119C:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void HSD_LObjSetup() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stfd f31, 0x20(r1)
    psq_st f31, 0x28(r1), 0, 0
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r31, r3
    lhz r3, 0x8(r3)
    fmr f31, f1
    mr r30, r4
    rlwinm. r0, r3, 0, 26, 26
    bne lbl_801B12F8
    clrlwi. r0, r3, 30
    bne lbl_801B11F4
    b lbl_801B12F8
lbl_801B11F4:
    andi. r0, r3, 0x14
    beq lbl_801B1288
    lbz r3, 0x14(r31)
    lbz r0, 0x0(r30)
    cmplw r3, r0
    bne lbl_801B123C
    lbz r3, 0x15(r31)
    lbz r0, 0x1(r30)
    cmplw r3, r0
    bne lbl_801B123C
    lbz r3, 0x16(r31)
    lbz r0, 0x2(r30)
    cmplw r3, r0
    bne lbl_801B123C
    lbz r3, 0x17(r31)
    lbz r0, 0x3(r30)
    cmplw r3, r0
    beq lbl_801B1264
lbl_801B123C:
    lwz r0, 0x0(r30)
    addi r3, r31, 0x50
    addi r4, r1, 0x8
    stw r0, 0x8(r1)
    bl GXInitLightColor
    lwz r0, 0x0(r30)
    stw r0, 0x14(r31)
    lhz r0, 0x8(r31)
    ori r0, r0, 0x80
    sth r0, 0x8(r31)
lbl_801B1264:
    lhz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_801B1288
    lwz r4, 0x4c(r31)
    addi r3, r31, 0x50
    bl GXLoadLightObjImm
    lhz r0, 0x8(r31)
    rlwinm r0, r0, 0, 25, 23
    sth r0, 0x8(r31)
lbl_801B1288:
    lwz r0, 0x90(r31)
    cmpwi r0, 0x0
    beq lbl_801B12F8
    lfs f0, 0x38(r31)
    fcmpu cr0, f0, f31
    beq lbl_801B12D4
    lfs f0, lbl_8027BF58(r2)
    addi r3, r31, 0x94
    lfs f1, lbl_8027BF40(r2)
    fmuls f4, f31, f0
    lfs f3, lbl_8027BF44(r2)
    fmr f2, f1
    stfs f31, 0x38(r31)
    fmr f5, f1
    fsubs f6, f3, f4
    bl GXInitLightAttn
    lhz r0, 0x8(r31)
    ori r0, r0, 0x100
    sth r0, 0x8(r31)
lbl_801B12D4:
    lhz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_801B12F8
    lwz r4, 0x90(r31)
    addi r3, r31, 0x94
    bl GXLoadLightObjImm
    lhz r0, 0x8(r31)
    rlwinm r0, r0, 0, 24, 22
    sth r0, 0x8(r31)
lbl_801B12F8:
    psq_l f31, 0x28(r1), 0, 0
    lwz r0, 0x34(r1)
    lfd f31, 0x20(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void HSD_LObjSetupSpecularInit() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    lfd f0, lbl_8027BF50(r2)
    stw r0, 0x54(r1)
    stw r31, 0x4c(r1)
    stw r30, 0x48(r1)
    stw r29, 0x44(r1)
    stw r28, 0x40(r1)
    lfs f1, 0xc(r3)
    stfs f1, 0x20(r1)
    fabs f1, f1
    lfs f2, 0x1c(r3)
    fcmpo cr0, f1, f0
    stfs f2, 0x24(r1)
    lfs f1, 0x2c(r3)
    stfs f1, 0x28(r1)
    cror eq, lt, eq
    bne lbl_801B1388
    fabs f2, f2
    fcmpo cr0, f2, f0
    cror eq, lt, eq
    bne lbl_801B1388
    fabs f1, f1
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_801B1388
    li r0, -0x1
    b lbl_801B1398
lbl_801B1388:
    addi r3, r1, 0x20
    addi r4, r1, 0x2c
    bl PSVECNormalize
    li r0, 0x0
lbl_801B1398:
    cmpwi r0, 0x0
    beq lbl_801B13B4
    lfs f1, lbl_8027BF40(r2)
    lfs f0, lbl_8027BF5C(r2)
    stfs f1, 0x2c(r1)
    stfs f1, 0x30(r1)
    stfs f0, 0x34(r1)
lbl_801B13B4:
    lis r3, lbl_8024B100@ha
    lwz r30, lbl_80277958(r13)
    addi r29, r3, lbl_8024B100@l
    li r28, 0x0
    b lbl_801B1568
lbl_801B13C8:
    cmpwi r28, 0x0
    blt lbl_801B13E0
    cmpwi r28, 0x8
    bge lbl_801B13E0
    lwz r31, 0x0(r29)
    b lbl_801B13E4
lbl_801B13E0:
    li r31, 0x0
lbl_801B13E4:
    lwz r0, 0x90(r31)
    cmpwi r0, 0x0
    beq lbl_801B1560
    lhz r0, 0x8(r31)
    clrlwi r0, r0, 30
    cmpwi r0, 0x1
    beq lbl_801B14A8
    blt lbl_801B14BC
    cmpwi r0, 0x4
    bge lbl_801B14BC
    addi r3, r1, 0x20
    addi r4, r31, 0x3c
    addi r5, r1, 0x8
    bl PSVECSubtract
    lfs f0, 0x8(r1)
    lfd f1, lbl_8027BF50(r2)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B1464
    lfs f0, 0xc(r1)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B1464
    lfs f0, 0x10(r1)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B1464
    li r0, -0x1
    b lbl_801B1474
lbl_801B1464:
    addi r3, r1, 0x8
    mr r4, r3
    bl PSVECNormalize
    li r0, 0x0
lbl_801B1474:
    cmpwi r0, 0x0
    bne lbl_801B1490
    addi r3, r1, 0x8
    addi r4, r1, 0x2c
    addi r5, r1, 0x14
    bl PSVECAdd
    b lbl_801B14CC
lbl_801B1490:
    lfs f1, lbl_8027BF40(r2)
    lfs f0, lbl_8027BF44(r2)
    stfs f1, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    b lbl_801B1540
lbl_801B14A8:
    addi r3, r31, 0x3c
    addi r4, r1, 0x2c
    addi r5, r1, 0x14
    bl PSVECAdd
    b lbl_801B14CC
lbl_801B14BC:
    la r3, lbl_80276C90(r13)
    li r4, 0x27a
    la r5, lbl_80276C98(r13)
    bl __assert
lbl_801B14CC:
    lfs f0, 0x14(r1)
    lfd f1, lbl_8027BF50(r2)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B1514
    lfs f0, 0x18(r1)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B1514
    lfs f0, 0x1c(r1)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B1514
    li r0, -0x1
    b lbl_801B1524
lbl_801B1514:
    addi r3, r1, 0x14
    mr r4, r3
    bl PSVECNormalize
    li r0, 0x0
lbl_801B1524:
    cmpwi r0, 0x0
    beq lbl_801B1540
    lfs f1, lbl_8027BF40(r2)
    lfs f0, lbl_8027BF44(r2)
    stfs f1, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
lbl_801B1540:
    lfs f1, 0x14(r1)
    addi r3, r31, 0x94
    lfs f2, 0x18(r1)
    lfs f3, 0x1c(r1)
    bl GXInitLightDir
    lhz r0, 0x8(r31)
    ori r0, r0, 0x100
    sth r0, 0x8(r31)
lbl_801B1560:
    addi r29, r29, 0x4
    addi r28, r28, 0x1
lbl_801B1568:
    cmpw r28, r30
    blt lbl_801B13C8
    lwz r0, 0x54(r1)
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    lwz r29, 0x44(r1)
    lwz r28, 0x40(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void HSD_LObjSetupInit() {
    nofralloc
    stwu r1, -0xf0(r1)
    mflr r0
    stw r0, 0xf4(r1)
    stfd f31, 0xe0(r1)
    psq_st f31, 0xe8(r1), 0, 0
    stfd f30, 0xd0(r1)
    psq_st f30, 0xd8(r1), 0, 0
    stfd f29, 0xc0(r1)
    psq_st f29, 0xc8(r1), 0, 0
    addi r11, r1, 0xc0
    bl _savegpr_24
    lis r4, lbl_8024B100@ha
    li r0, 0x0
    addi r26, r4, lbl_8024B100@l
    stw r0, lbl_8027795C(r13)
    lwz r25, lbl_80277954(r13)
    addi r29, r3, 0x54
    stw r0, 0x0(r26)
    li r24, 0x0
    stw r0, 0x4(r26)
    stw r0, 0x8(r26)
    stw r0, 0xc(r26)
    stw r0, 0x10(r26)
    stw r0, 0x14(r26)
    stw r0, 0x18(r26)
    stw r0, 0x1c(r26)
    stw r0, 0x20(r26)
    stw r0, lbl_80277960(r13)
    stw r0, lbl_80277964(r13)
    stw r0, lbl_80277968(r13)
    stw r0, lbl_80277958(r13)
    b lbl_801B1CC0
lbl_801B1610:
    lwz r27, 0x4(r25)
    cmplwi r27, 0x0
    beq lbl_801B1CBC
    lhz r3, 0x8(r27)
    rlwinm. r0, r3, 0, 26, 26
    bne lbl_801B1CBC
    rlwinm. r28, r3, 0, 27, 29
    clrlwi r30, r3, 30
    beq lbl_801B1CBC
    cmplwi r30, 0x0
    bne lbl_801B1650
    lwz r0, 0x20(r26)
    li r3, 0x8
    cmplwi r0, 0x0
    beq lbl_801B165C
    b lbl_801B1674
lbl_801B1650:
    lwz r3, lbl_80277958(r13)
    addi r0, r3, 0x1
    stw r0, lbl_80277958(r13)
lbl_801B165C:
    lis r4, lbl_8024B100@ha
    slwi r0, r3, 2
    addi r4, r4, lbl_8024B100@l
    stwx r27, r4, r0
    bl HSD_Index2LightID
    stw r3, 0x4c(r27)
lbl_801B1674:
    lwz r24, lbl_80277958(r13)
    li r0, 0x0
    cmpwi r30, 0x2
    stw r0, 0x90(r27)
    beq lbl_801B1750
    bge lbl_801B169C
    cmpwi r30, 0x0
    beq lbl_801B1CBC
    bge lbl_801B16A8
    b lbl_801B1A38
lbl_801B169C:
    cmpwi r30, 0x4
    bge lbl_801B1A38
    b lbl_801B1848
lbl_801B16A8:
    mr r3, r27
    addi r4, r1, 0x8c
    bl HSD_LObjGetPosition
    lfs f2, 0x8c(r1)
    addi r4, r1, 0x8c
    lfs f3, lbl_8027BF64(r2)
    mr r3, r29
    lfs f1, 0x90(r1)
    mr r5, r4
    lfs f0, 0x94(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x8c(r1)
    stfs f1, 0x90(r1)
    stfs f0, 0x94(r1)
    bl PSMTXMultVec
    lhz r0, 0x8(r27)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_801B172C
    lfs f1, 0x8c(r1)
    addi r3, r27, 0x50
    lfs f2, 0x90(r1)
    lfs f3, 0x94(r1)
    bl GXInitLightPos
    lfs f2, lbl_8027BF40(r2)
    addi r3, r27, 0x50
    lfs f1, lbl_8027BF44(r2)
    fmr f3, f2
    fmr f4, f1
    fmr f5, f2
    fmr f6, f2
    bl GXInitLightAttn
lbl_801B172C:
    lhz r0, 0x8(r27)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_801B1A38
    lfs f1, 0x8c(r1)
    addi r3, r27, 0x94
    lfs f2, 0x90(r1)
    lfs f3, 0x94(r1)
    bl GXInitLightPos
    b lbl_801B1A38
lbl_801B1750:
    lwz r0, 0x10(r27)
    addi r3, r27, 0x50
    addi r4, r1, 0x18
    stw r0, 0x18(r1)
    bl GXInitLightColor
    lwz r0, 0x10(r27)
    mr r3, r27
    addi r4, r1, 0x80
    stw r0, 0x14(r27)
    bl HSD_LObjGetPosition
    addi r4, r1, 0x80
    mr r3, r29
    mr r5, r4
    bl PSMTXMultVec
    lfs f1, 0x80(r1)
    addi r3, r27, 0x50
    lfs f2, 0x84(r1)
    lfs f3, 0x88(r1)
    bl GXInitLightPos
    lfs f1, 0x80(r1)
    addi r3, r27, 0x94
    lfs f2, 0x84(r1)
    lfs f3, 0x88(r1)
    bl GXInitLightPos
    lhz r0, 0x8(r27)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_801B17E0
    lfs f2, lbl_8027BF40(r2)
    addi r3, r27, 0x50
    lfs f1, lbl_8027BF44(r2)
    fmr f3, f2
    lfs f4, 0x2c(r27)
    lfs f5, 0x30(r27)
    lfs f6, 0x34(r27)
    bl GXInitLightAttn
    b lbl_801B1A38
lbl_801B17E0:
    lfs f31, 0x2c(r27)
    lfs f0, lbl_8027BF68(r2)
    lfs f30, 0x28(r27)
    fcmpo cr0, f31, f0
    lwz r30, 0x30(r27)
    bge lbl_801B17FC
    fmr f31, f0
lbl_801B17FC:
    lfs f0, lbl_8027BF68(r2)
    fcmpo cr0, f30, f0
    bge lbl_801B180C
    fmr f30, f0
lbl_801B180C:
    fmr f1, f31
    mr r4, r30
    fmr f2, f30
    addi r3, r27, 0x50
    bl GXInitLightDistAttn
    lfs f1, lbl_8027BF40(r2)
    addi r3, r27, 0x50
    li r4, 0x0
    bl GXInitLightSpot
    fmr f1, f31
    mr r4, r30
    fmr f2, f30
    addi r3, r27, 0x94
    bl GXInitLightDistAttn
    b lbl_801B1A38
lbl_801B1848:
    mr r3, r27
    addi r4, r1, 0x68
    bl HSD_LObjGetPosition
    addi r4, r1, 0x68
    mr r3, r29
    mr r5, r4
    bl PSMTXMultVec
    lis r4, lbl_802058B0@ha
    lwzu r8, lbl_802058B0@l(r4)
    lis r3, lbl_802058BC@ha
    cmplwi r27, 0x0
    addi r5, r3, lbl_802058BC@l
    lwz r7, 0x4(r4)
    lwz r6, 0x8(r4)
    lwz r4, 0x0(r5)
    lwz r3, 0x4(r5)
    lwz r0, 0x8(r5)
    stw r8, 0x50(r1)
    stw r7, 0x54(r1)
    stw r6, 0x58(r1)
    stw r4, 0x5c(r1)
    stw r3, 0x60(r1)
    stw r0, 0x64(r1)
    beq lbl_801B1944
    mr r3, r27
    addi r4, r1, 0x50
    bl HSD_LObjGetPosition
    mr r3, r27
    addi r4, r1, 0x5c
    bl HSD_LObjGetInterest
    addi r3, r1, 0x5c
    addi r4, r1, 0x50
    addi r5, r1, 0x74
    bl PSVECSubtract
    lfs f0, 0x74(r1)
    lfd f1, lbl_8027BF50(r2)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B1918
    lfs f0, 0x78(r1)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B1918
    lfs f0, 0x7c(r1)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B1918
    li r0, -0x1
    b lbl_801B1928
lbl_801B1918:
    addi r3, r1, 0x74
    mr r4, r3
    bl PSVECNormalize
    li r0, 0x0
lbl_801B1928:
    cmpwi r0, 0x0
    beq lbl_801B1944
    lfs f1, lbl_8027BF40(r2)
    lfs f0, lbl_8027BF44(r2)
    stfs f1, 0x74(r1)
    stfs f1, 0x78(r1)
    stfs f0, 0x7c(r1)
lbl_801B1944:
    addi r4, r1, 0x74
    mr r3, r29
    mr r5, r4
    bl PSMTXMultVecSR
    addi r3, r1, 0x74
    mr r4, r3
    bl PSVECNormalize
    lfs f1, 0x68(r1)
    addi r3, r27, 0x50
    lfs f2, 0x6c(r1)
    lfs f3, 0x70(r1)
    bl GXInitLightPos
    lfs f1, 0x68(r1)
    addi r3, r27, 0x94
    lfs f2, 0x6c(r1)
    lfs f3, 0x70(r1)
    bl GXInitLightPos
    lfs f1, 0x74(r1)
    addi r3, r27, 0x50
    lfs f2, 0x78(r1)
    lfs f3, 0x7c(r1)
    bl GXInitLightDir
    lhz r0, 0x8(r27)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_801B19CC
    lfs f1, 0x20(r27)
    addi r3, r27, 0x50
    lfs f2, 0x24(r27)
    lfs f3, 0x28(r27)
    lfs f4, 0x2c(r27)
    lfs f5, 0x30(r27)
    lfs f6, 0x34(r27)
    bl GXInitLightAttn
    b lbl_801B1A38
lbl_801B19CC:
    lfs f31, 0x2c(r27)
    lfs f0, lbl_8027BF68(r2)
    lfs f29, 0x28(r27)
    fcmpo cr0, f31, f0
    lfs f30, 0x20(r27)
    lwz r31, 0x24(r27)
    lwz r30, 0x30(r27)
    bge lbl_801B19F0
    fmr f31, f0
lbl_801B19F0:
    lfs f0, lbl_8027BF68(r2)
    fcmpo cr0, f29, f0
    bge lbl_801B1A00
    fmr f29, f0
lbl_801B1A00:
    fmr f1, f31
    mr r4, r30
    fmr f2, f29
    addi r3, r27, 0x50
    bl GXInitLightDistAttn
    fmr f1, f31
    mr r4, r30
    fmr f2, f29
    addi r3, r27, 0x94
    bl GXInitLightDistAttn
    fmr f1, f30
    mr r4, r31
    addi r3, r27, 0x50
    bl GXInitLightSpot
lbl_801B1A38:
    andi. r0, r28, 0x14
    beq lbl_801B1AE4
    lwz r0, 0x10(r27)
    addi r3, r27, 0x50
    addi r4, r1, 0x14
    stw r0, 0x14(r1)
    bl GXInitLightColor
    lwz r0, 0x10(r27)
    stw r0, 0x14(r27)
    lhz r0, 0x8(r27)
    ori r0, r0, 0x80
    sth r0, 0x8(r27)
    lhz r0, 0x8(r27)
    clrlwi r0, r0, 30
    cmpwi r0, 0x1
    beq lbl_801B1AA8
    blt lbl_801B1A98
    cmpwi r0, 0x4
    bge lbl_801B1A98
    lwz r3, lbl_80277964(r13)
    lwz r0, 0x4c(r27)
    or r0, r3, r0
    stw r0, lbl_80277964(r13)
    b lbl_801B1AA8
lbl_801B1A98:
    la r3, lbl_80276C90(r13)
    li r4, 0x298
    la r5, lbl_80276C98(r13)
    bl __assert
lbl_801B1AA8:
    lhz r0, 0x8(r27)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_801B1AC4
    lwz r3, lbl_8027795C(r13)
    lwz r0, 0x4c(r27)
    or r0, r3, r0
    stw r0, lbl_8027795C(r13)
lbl_801B1AC4:
    lhz r0, 0x8(r27)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_801B1CBC
    lwz r3, lbl_80277968(r13)
    lwz r0, 0x4c(r27)
    or r0, r3, r0
    stw r0, lbl_80277968(r13)
    b lbl_801B1CBC
lbl_801B1AE4:
    rlwinm. r0, r28, 0, 28, 28
    beq lbl_801B1CBC
    lwz r31, 0x4c(r27)
    cmpwi r31, 0x0
    stw r31, 0x90(r27)
    beq lbl_801B1CBC
    lwz r0, 0x10(r27)
    addi r3, r27, 0x94
    addi r4, r1, 0x10
    stw r0, 0x10(r1)
    bl GXInitLightColor
    lfs f0, lbl_8027BF60(r2)
    addi r3, r27, 0x94
    lfs f1, lbl_8027BF40(r2)
    stfs f0, 0x38(r27)
    lfs f0, lbl_8027BF58(r2)
    fmr f2, f1
    lfs f4, 0x38(r27)
    fmr f5, f1
    lfs f3, lbl_8027BF44(r2)
    fmuls f4, f4, f0
    fsubs f6, f3, f4
    bl GXInitLightAttn
    lhz r0, 0x8(r27)
    clrlwi r0, r0, 30
    cmpwi r0, 0x1
    beq lbl_801B1B7C
    blt lbl_801B1C94
    cmpwi r0, 0x4
    bge lbl_801B1C94
    mr r3, r27
    addi r4, r27, 0x3c
    bl HSD_LObjGetPosition
    addi r4, r27, 0x3c
    mr r3, r29
    mr r5, r4
    bl PSMTXMultVec
    b lbl_801B1CA4
lbl_801B1B7C:
    lis r4, lbl_802058B0@ha
    lwzu r8, lbl_802058B0@l(r4)
    lis r3, lbl_802058BC@ha
    cmplwi r27, 0x0
    addi r5, r3, lbl_802058BC@l
    lwz r7, 0x4(r4)
    lwz r6, 0x8(r4)
    lwz r4, 0x0(r5)
    lwz r3, 0x4(r5)
    lwz r0, 0x8(r5)
    stw r8, 0x38(r1)
    stw r7, 0x3c(r1)
    stw r6, 0x40(r1)
    stw r4, 0x44(r1)
    stw r3, 0x48(r1)
    stw r0, 0x4c(r1)
    beq lbl_801B1C74
    mr r3, r27
    addi r4, r1, 0x38
    bl HSD_LObjGetPosition
    mr r3, r27
    addi r4, r1, 0x44
    bl HSD_LObjGetInterest
    addi r3, r1, 0x44
    addi r4, r1, 0x38
    addi r5, r27, 0x3c
    bl PSVECSubtract
    addic. r0, r27, 0x3c
    beq lbl_801B1BF8
    addic. r0, r27, 0x3c
    bne lbl_801B1C00
lbl_801B1BF8:
    li r0, -0x1
    b lbl_801B1C58
lbl_801B1C00:
    lfs f0, 0x3c(r27)
    lfd f1, lbl_8027BF50(r2)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B1C48
    lfs f0, 0x40(r27)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B1C48
    lfs f0, 0x44(r27)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B1C48
    li r0, -0x1
    b lbl_801B1C58
lbl_801B1C48:
    addi r3, r27, 0x3c
    mr r4, r3
    bl PSVECNormalize
    li r0, 0x0
lbl_801B1C58:
    cmpwi r0, 0x0
    beq lbl_801B1C74
    lfs f1, lbl_8027BF40(r2)
    lfs f0, lbl_8027BF44(r2)
    stfs f1, 0x3c(r27)
    stfs f1, 0x40(r27)
    stfs f0, 0x44(r27)
lbl_801B1C74:
    addi r4, r27, 0x3c
    mr r3, r29
    mr r5, r4
    bl PSMTXMultVecSR
    addi r3, r27, 0x3c
    mr r4, r3
    bl PSVECNormalize
    b lbl_801B1CA4
lbl_801B1C94:
    la r3, lbl_80276C90(r13)
    li r4, 0x2c0
    la r5, lbl_80276C98(r13)
    bl __assert
lbl_801B1CA4:
    lhz r0, 0x8(r27)
    ori r0, r0, 0x100
    sth r0, 0x8(r27)
    lwz r0, lbl_80277960(r13)
    or r0, r0, r31
    stw r0, lbl_80277960(r13)
lbl_801B1CBC:
    lwz r25, 0x0(r25)
lbl_801B1CC0:
    cmpwi r24, 0x8
    bge lbl_801B1CD0
    cmplwi r25, 0x0
    bne lbl_801B1610
lbl_801B1CD0:
    li r3, 0x100
    bl HSD_LightID2Index
    cmpwi r3, 0x0
    blt lbl_801B1CFC
    cmpwi r3, 0x9
    bge lbl_801B1CFC
    lis r4, lbl_8024B100@ha
    slwi r0, r3, 2
    addi r3, r4, lbl_8024B100@l
    lwzx r0, r3, r0
    b lbl_801B1D00
lbl_801B1CFC:
    li r0, 0x0
lbl_801B1D00:
    cmplwi r0, 0x0
    bne lbl_801B1D84
    b lbl_801B1D7C
lbl_801B1D0C:
    lwz r27, 0x4(r25)
    cmplwi r27, 0x0
    beq lbl_801B1D78
    lhz r3, 0x8(r27)
    rlwinm. r0, r3, 0, 26, 26
    bne lbl_801B1D78
    clrlwi. r4, r3, 30
    bne lbl_801B1D78
    andi. r0, r3, 0x14
    beq lbl_801B1D78
    cmplwi r4, 0x0
    bne lbl_801B1D50
    lwz r0, 0x20(r26)
    li r3, 0x8
    cmplwi r0, 0x0
    beq lbl_801B1D5C
    b lbl_801B1D84
lbl_801B1D50:
    lwz r3, lbl_80277958(r13)
    addi r0, r3, 0x1
    stw r0, lbl_80277958(r13)
lbl_801B1D5C:
    lis r4, lbl_8024B100@ha
    slwi r0, r3, 2
    addi r4, r4, lbl_8024B100@l
    stwx r27, r4, r0
    bl HSD_Index2LightID
    stw r3, 0x4c(r27)
    b lbl_801B1D84
lbl_801B1D78:
    lwz r25, 0x0(r25)
lbl_801B1D7C:
    cmplwi r25, 0x0
    bne lbl_801B1D0C
lbl_801B1D84:
    lwz r28, lbl_80277958(r13)
    mr r27, r26
    li r25, 0x0
    b lbl_801B1FAC
lbl_801B1D94:
    cmpwi r25, 0x0
    blt lbl_801B1DAC
    cmpwi r25, 0x8
    bge lbl_801B1DAC
    lwz r30, 0x0(r27)
    b lbl_801B1DB0
lbl_801B1DAC:
    li r30, 0x0
lbl_801B1DB0:
    cmplwi r30, 0x0
    beq lbl_801B1FA4
    lhz r3, 0x8(r30)
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_801B1FA4
    andi. r0, r3, 0x14
    beq lbl_801B1FA4
    mr r3, r24
    addi r24, r24, 0x1
    bl HSD_Index2LightID
    mr. r31, r3
    stw r31, 0x90(r30)
    beq lbl_801B1FA4
    lwz r0, 0x10(r30)
    addi r3, r30, 0x94
    addi r4, r1, 0xc
    stw r0, 0xc(r1)
    bl GXInitLightColor
    lfs f0, lbl_8027BF60(r2)
    addi r3, r30, 0x94
    lfs f1, lbl_8027BF40(r2)
    stfs f0, 0x38(r30)
    lfs f0, lbl_8027BF58(r2)
    fmr f2, f1
    lfs f4, 0x38(r30)
    fmr f5, f1
    lfs f3, lbl_8027BF44(r2)
    fmuls f4, f4, f0
    fsubs f6, f3, f4
    bl GXInitLightAttn
    lhz r0, 0x8(r30)
    clrlwi r0, r0, 30
    cmpwi r0, 0x1
    beq lbl_801B1E64
    blt lbl_801B1F7C
    cmpwi r0, 0x4
    bge lbl_801B1F7C
    mr r3, r30
    addi r4, r30, 0x3c
    bl HSD_LObjGetPosition
    addi r4, r30, 0x3c
    mr r3, r29
    mr r5, r4
    bl PSMTXMultVec
    b lbl_801B1F8C
lbl_801B1E64:
    lis r4, lbl_802058B0@ha
    lwzu r8, lbl_802058B0@l(r4)
    lis r3, lbl_802058BC@ha
    cmplwi r30, 0x0
    addi r5, r3, lbl_802058BC@l
    lwz r7, 0x4(r4)
    lwz r6, 0x8(r4)
    lwz r4, 0x0(r5)
    lwz r3, 0x4(r5)
    lwz r0, 0x8(r5)
    stw r8, 0x20(r1)
    stw r7, 0x24(r1)
    stw r6, 0x28(r1)
    stw r4, 0x2c(r1)
    stw r3, 0x30(r1)
    stw r0, 0x34(r1)
    beq lbl_801B1F5C
    mr r3, r30
    addi r4, r1, 0x20
    bl HSD_LObjGetPosition
    mr r3, r30
    addi r4, r1, 0x2c
    bl HSD_LObjGetInterest
    addi r3, r1, 0x2c
    addi r4, r1, 0x20
    addi r5, r30, 0x3c
    bl PSVECSubtract
    addic. r0, r30, 0x3c
    beq lbl_801B1EE0
    addic. r0, r30, 0x3c
    bne lbl_801B1EE8
lbl_801B1EE0:
    li r0, -0x1
    b lbl_801B1F40
lbl_801B1EE8:
    lfs f0, 0x3c(r30)
    lfd f1, lbl_8027BF50(r2)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B1F30
    lfs f0, 0x40(r30)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B1F30
    lfs f0, 0x44(r30)
    fabs f0, f0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801B1F30
    li r0, -0x1
    b lbl_801B1F40
lbl_801B1F30:
    addi r3, r30, 0x3c
    mr r4, r3
    bl PSVECNormalize
    li r0, 0x0
lbl_801B1F40:
    cmpwi r0, 0x0
    beq lbl_801B1F5C
    lfs f1, lbl_8027BF40(r2)
    lfs f0, lbl_8027BF44(r2)
    stfs f1, 0x3c(r30)
    stfs f1, 0x40(r30)
    stfs f0, 0x44(r30)
lbl_801B1F5C:
    addi r4, r30, 0x3c
    mr r3, r29
    mr r5, r4
    bl PSMTXMultVecSR
    addi r3, r30, 0x3c
    mr r4, r3
    bl PSVECNormalize
    b lbl_801B1F8C
lbl_801B1F7C:
    la r3, lbl_80276C90(r13)
    li r4, 0x2c0
    la r5, lbl_80276C98(r13)
    bl __assert
lbl_801B1F8C:
    lhz r0, 0x8(r30)
    ori r0, r0, 0x100
    sth r0, 0x8(r30)
    lwz r0, lbl_80277960(r13)
    or r0, r0, r31
    stw r0, lbl_80277960(r13)
lbl_801B1FA4:
    addi r27, r27, 0x4
    addi r25, r25, 0x1
lbl_801B1FAC:
    cmpwi r24, 0x8
    bge lbl_801B1FBC
    cmpw r25, r28
    blt lbl_801B1D94
lbl_801B1FBC:
    li r27, 0x0
    b lbl_801B2114
lbl_801B1FC4:
    cmpwi r27, 0x0
    blt lbl_801B1FDC
    cmpwi r27, 0x8
    bge lbl_801B1FDC
    lwz r30, 0x0(r26)
    b lbl_801B1FE0
lbl_801B1FDC:
    li r30, 0x0
lbl_801B1FE0:
    cmplwi r30, 0x0
    beq lbl_801B210C
    lhz r4, 0x8(r30)
    lwz r3, 0x10(r30)
    rlwinm. r0, r4, 0, 26, 26
    lfs f29, 0x38(r30)
    stw r3, 0x1c(r1)
    bne lbl_801B210C
    clrlwi. r0, r4, 30
    beq lbl_801B210C
    andi. r0, r4, 0x14
    beq lbl_801B209C
    lbz r3, 0x14(r30)
    lbz r0, 0x1c(r1)
    cmplw r3, r0
    bne lbl_801B2050
    lbz r3, 0x15(r30)
    lbz r0, 0x1d(r1)
    cmplw r3, r0
    bne lbl_801B2050
    lbz r3, 0x16(r30)
    lbz r0, 0x1e(r1)
    cmplw r3, r0
    bne lbl_801B2050
    lbz r3, 0x17(r30)
    lbz r0, 0x1f(r1)
    cmplw r3, r0
    beq lbl_801B2078
lbl_801B2050:
    lwz r0, 0x1c(r1)
    addi r3, r30, 0x50
    addi r4, r1, 0x8
    stw r0, 0x8(r1)
    bl GXInitLightColor
    lwz r0, 0x1c(r1)
    stw r0, 0x14(r30)
    lhz r0, 0x8(r30)
    ori r0, r0, 0x80
    sth r0, 0x8(r30)
lbl_801B2078:
    lhz r0, 0x8(r30)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_801B209C
    lwz r4, 0x4c(r30)
    addi r3, r30, 0x50
    bl GXLoadLightObjImm
    lhz r0, 0x8(r30)
    rlwinm r0, r0, 0, 25, 23
    sth r0, 0x8(r30)
lbl_801B209C:
    lwz r0, 0x90(r30)
    cmpwi r0, 0x0
    beq lbl_801B210C
    lfs f0, 0x38(r30)
    fcmpu cr0, f0, f29
    beq lbl_801B20E8
    lfs f0, lbl_8027BF58(r2)
    addi r3, r30, 0x94
    lfs f1, lbl_8027BF40(r2)
    fmuls f4, f29, f0
    lfs f3, lbl_8027BF44(r2)
    fmr f2, f1
    stfs f29, 0x38(r30)
    fmr f5, f1
    fsubs f6, f3, f4
    bl GXInitLightAttn
    lhz r0, 0x8(r30)
    ori r0, r0, 0x100
    sth r0, 0x8(r30)
lbl_801B20E8:
    lhz r0, 0x8(r30)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_801B210C
    lwz r4, 0x90(r30)
    addi r3, r30, 0x94
    bl GXLoadLightObjImm
    lhz r0, 0x8(r30)
    rlwinm r0, r0, 0, 24, 22
    sth r0, 0x8(r30)
lbl_801B210C:
    addi r26, r26, 0x4
    addi r27, r27, 0x1
lbl_801B2114:
    cmpw r27, r28
    blt lbl_801B1FC4
    psq_l f31, 0xe8(r1), 0, 0
    lfd f31, 0xe0(r1)
    psq_l f30, 0xd8(r1), 0, 0
    lfd f30, 0xd0(r1)
    psq_l f29, 0xc8(r1), 0, 0
    addi r11, r1, 0xc0
    lfd f29, 0xc0(r1)
    bl _restgpr_24
    lwz r0, 0xf4(r1)
    mtlr r0
    addi r1, r1, 0xf0
    blr
}

asm void HSD_LObjAddCurrent() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    mr r28, r3
    b lbl_801B2258
lbl_801B2170:
    cmplwi r28, 0x0
    beq lbl_801B2254
    lwz r3, lbl_80277954(r13)
    b lbl_801B219C
lbl_801B2180:
    lwz r0, 0x4(r3)
    cmplw r0, r28
    bne lbl_801B2198
    mr r3, r28
    bl HSD_LObjDeleteCurrent
    b lbl_801B21A4
lbl_801B2198:
    lwz r3, 0x0(r3)
lbl_801B219C:
    cmplwi r3, 0x0
    bne lbl_801B2180
lbl_801B21A4:
    cmplwi r28, 0x0
    beq lbl_801B21DC
    lhz r3, 0x4(r28)
    addi r0, r3, 0x1
    sth r0, 0x4(r28)
    lhz r0, 0x4(r28)
    cmplwi r0, 0xffff
    bne lbl_801B21DC
    lis r3, lbl_80219AD4@ha
    lis r5, lbl_80219AE0@ha
    addi r3, r3, lbl_80219AD4@l
    li r4, 0x5d
    addi r5, r5, lbl_80219AE0@l
    bl __assert
lbl_801B21DC:
    la r31, lbl_80277954(r13)
    b lbl_801B2238
lbl_801B21E4:
    cmplwi r28, 0x0
    bne lbl_801B21FC
    la r3, lbl_80276C9C(r13)
    li r4, 0x163
    la r5, lbl_80276CA4(r13)
    bl __assert
lbl_801B21FC:
    lwz r3, 0x0(r31)
    lhz r0, 0xa(r28)
    lwz r30, 0x4(r3)
    clrlwi r29, r0, 24
    cmplwi r30, 0x0
    bne lbl_801B2224
    la r3, lbl_80276C9C(r13)
    li r4, 0x163
    la r5, lbl_80276CA4(r13)
    bl __assert
lbl_801B2224:
    lhz r0, 0xa(r30)
    clrlwi r0, r0, 24
    cmplw r0, r29
    bgt lbl_801B2244
    lwz r31, 0x0(r31)
lbl_801B2238:
    lwz r0, 0x0(r31)
    cmplwi r0, 0x0
    bne lbl_801B21E4
lbl_801B2244:
    lwz r3, 0x0(r31)
    mr r4, r28
    bl HSD_SListPrepend
    stw r3, 0x0(r31)
lbl_801B2254:
    lwz r28, 0xc(r28)
lbl_801B2258:
    cmplwi r28, 0x0
    bne lbl_801B2170
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_LObjDeleteCurrent() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r3
    stw r30, 0x8(r1)
    beq lbl_801B23E0
    la r30, lbl_80277954(r13)
    b lbl_801B23D4
lbl_801B22A4:
    lwz r0, 0x4(r3)
    cmplw r0, r31
    bne lbl_801B23D0
    lis r3, lbl_8024B100@ha
    li r0, 0x0
    addi r4, r3, lbl_8024B100@l
    lwz r3, 0x0(r4)
    cmplw r31, r3
    bne lbl_801B22CC
    stw r0, 0x0(r4)
lbl_801B22CC:
    lwzu r3, 0x4(r4)
    cmplw r31, r3
    bne lbl_801B22DC
    stw r0, 0x0(r4)
lbl_801B22DC:
    lwzu r3, 0x4(r4)
    cmplw r31, r3
    bne lbl_801B22EC
    stw r0, 0x0(r4)
lbl_801B22EC:
    lwzu r3, 0x4(r4)
    cmplw r31, r3
    bne lbl_801B22FC
    stw r0, 0x0(r4)
lbl_801B22FC:
    lwzu r3, 0x4(r4)
    cmplw r31, r3
    bne lbl_801B230C
    stw r0, 0x0(r4)
lbl_801B230C:
    lwzu r3, 0x4(r4)
    cmplw r31, r3
    bne lbl_801B231C
    stw r0, 0x0(r4)
lbl_801B231C:
    lwzu r3, 0x4(r4)
    cmplw r31, r3
    bne lbl_801B232C
    stw r0, 0x0(r4)
lbl_801B232C:
    lwzu r3, 0x4(r4)
    cmplw r31, r3
    bne lbl_801B233C
    stw r0, 0x0(r4)
lbl_801B233C:
    lwzu r3, 0x4(r4)
    cmplw r31, r3
    bne lbl_801B234C
    stw r0, 0x0(r4)
lbl_801B234C:
    lwz r3, 0x0(r30)
    bl HSD_SListRemove
    cmplwi r31, 0x0
    stw r3, 0x0(r30)
    beq lbl_801B23E0
    lis r3, 0x1
    lhz r4, 0x4(r31)
    subi r0, r3, 0x1
    clrlwi r0, r0, 16
    subf r0, r4, r0
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801B2384
    b lbl_801B2394
lbl_801B2384:
    subi r3, r4, 0x1
    cntlzw r0, r4
    sth r3, 0x4(r31)
    srwi r0, r0, 5
lbl_801B2394:
    cmpwi r0, 0x0
    beq lbl_801B23E0
    cmplwi r31, 0x0
    beq lbl_801B23E0
    lwz r4, 0x0(r31)
    mr r3, r31
    lwz r12, 0x30(r4)
    mtctr r12
    bctrl
    lwz r4, 0x0(r31)
    mr r3, r31
    lwz r12, 0x34(r4)
    mtctr r12
    bctrl
    b lbl_801B23E0
lbl_801B23D0:
    mr r30, r3
lbl_801B23D4:
    lwz r3, 0x0(r30)
    cmplwi r3, 0x0
    bne lbl_801B22A4
lbl_801B23E0:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_LObjDeleteCurrentAll() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r3
    stw r30, 0x8(r1)
    beq lbl_801B2574
    b lbl_801B2568
lbl_801B2418:
    cmplwi r31, 0x0
    beq lbl_801B2564
    la r30, lbl_80277954(r13)
    b lbl_801B2558
lbl_801B2428:
    lwz r0, 0x4(r3)
    cmplw r0, r31
    bne lbl_801B2554
    lis r3, lbl_8024B100@ha
    li r0, 0x0
    addi r4, r3, lbl_8024B100@l
    lwz r3, 0x0(r4)
    cmplw r31, r3
    bne lbl_801B2450
    stw r0, 0x0(r4)
lbl_801B2450:
    lwzu r3, 0x4(r4)
    cmplw r31, r3
    bne lbl_801B2460
    stw r0, 0x0(r4)
lbl_801B2460:
    lwzu r3, 0x4(r4)
    cmplw r31, r3
    bne lbl_801B2470
    stw r0, 0x0(r4)
lbl_801B2470:
    lwzu r3, 0x4(r4)
    cmplw r31, r3
    bne lbl_801B2480
    stw r0, 0x0(r4)
lbl_801B2480:
    lwzu r3, 0x4(r4)
    cmplw r31, r3
    bne lbl_801B2490
    stw r0, 0x0(r4)
lbl_801B2490:
    lwzu r3, 0x4(r4)
    cmplw r31, r3
    bne lbl_801B24A0
    stw r0, 0x0(r4)
lbl_801B24A0:
    lwzu r3, 0x4(r4)
    cmplw r31, r3
    bne lbl_801B24B0
    stw r0, 0x0(r4)
lbl_801B24B0:
    lwzu r3, 0x4(r4)
    cmplw r31, r3
    bne lbl_801B24C0
    stw r0, 0x0(r4)
lbl_801B24C0:
    lwzu r3, 0x4(r4)
    cmplw r31, r3
    bne lbl_801B24D0
    stw r0, 0x0(r4)
lbl_801B24D0:
    lwz r3, 0x0(r30)
    bl HSD_SListRemove
    cmplwi r31, 0x0
    stw r3, 0x0(r30)
    beq lbl_801B2564
    lis r3, 0x1
    lhz r4, 0x4(r31)
    subi r0, r3, 0x1
    clrlwi r0, r0, 16
    subf r0, r4, r0
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801B2508
    b lbl_801B2518
lbl_801B2508:
    subi r3, r4, 0x1
    cntlzw r0, r4
    sth r3, 0x4(r31)
    srwi r0, r0, 5
lbl_801B2518:
    cmpwi r0, 0x0
    beq lbl_801B2564
    cmplwi r31, 0x0
    beq lbl_801B2564
    lwz r4, 0x0(r31)
    mr r3, r31
    lwz r12, 0x30(r4)
    mtctr r12
    bctrl
    lwz r4, 0x0(r31)
    mr r3, r31
    lwz r12, 0x34(r4)
    mtctr r12
    bctrl
    b lbl_801B2564
lbl_801B2554:
    mr r30, r3
lbl_801B2558:
    lwz r3, 0x0(r30)
    cmplwi r3, 0x0
    bne lbl_801B2428
lbl_801B2564:
    lwz r31, 0xc(r31)
lbl_801B2568:
    cmplwi r31, 0x0
    bne lbl_801B2418
    b lbl_801B2638
lbl_801B2574:
    li r0, 0x0
    lis r3, lbl_8024B100@ha
    stwu r0, lbl_8024B100@l(r3)
    stw r0, 0x4(r3)
    stw r0, 0x8(r3)
    stw r0, 0xc(r3)
    stw r0, 0x10(r3)
    stw r0, 0x14(r3)
    stw r0, 0x18(r3)
    stw r0, 0x1c(r3)
    stw r0, lbl_80277958(r13)
    stw r0, 0x20(r3)
    b lbl_801B262C
lbl_801B25A8:
    lwz r30, 0x4(r3)
    cmplwi r30, 0x0
    beq lbl_801B2620
    lis r3, 0x1
    lhz r4, 0x4(r30)
    subi r0, r3, 0x1
    clrlwi r0, r0, 16
    subf r0, r4, r0
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801B25D8
    b lbl_801B25E8
lbl_801B25D8:
    subi r3, r4, 0x1
    cntlzw r0, r4
    sth r3, 0x4(r30)
    srwi r0, r0, 5
lbl_801B25E8:
    cmpwi r0, 0x0
    beq lbl_801B2620
    cmplwi r30, 0x0
    beq lbl_801B2620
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
lbl_801B2620:
    lwz r3, lbl_80277954(r13)
    bl HSD_SListRemove
    stw r3, lbl_80277954(r13)
lbl_801B262C:
    lwz r3, lbl_80277954(r13)
    cmplwi r3, 0x0
    bne lbl_801B25A8
lbl_801B2638:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_LObjGetCurrentByType() {
    nofralloc
    lwz r5, lbl_80277954(r13)
    clrlwi r4, r3, 30
    b lbl_801B2674
lbl_801B265C:
    lwz r3, 0x4(r5)
    lhz r0, 0x8(r3)
    clrlwi r0, r0, 30
    cmplw r4, r0
    beqlr
    lwz r5, 0x0(r5)
lbl_801B2674:
    cmplwi r5, 0x0
    bne lbl_801B265C
    li r3, 0x0
    blr
}

asm void HSD_LightID2Index() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r3, 0x10
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    beq lbl_801B2720
    bge lbl_801B26D0
    cmpwi r3, 0x4
    beq lbl_801B2710
    bge lbl_801B26C4
    cmpwi r3, 0x2
    beq lbl_801B2708
    bge lbl_801B2748
    cmpwi r3, 0x1
    bge lbl_801B2700
    b lbl_801B2748
lbl_801B26C4:
    cmpwi r3, 0x8
    beq lbl_801B2718
    b lbl_801B2748
lbl_801B26D0:
    cmpwi r3, 0x80
    beq lbl_801B2738
    bge lbl_801B26F4
    cmpwi r3, 0x40
    beq lbl_801B2730
    bge lbl_801B2748
    cmpwi r3, 0x20
    beq lbl_801B2728
    b lbl_801B2748
lbl_801B26F4:
    cmpwi r3, 0x100
    beq lbl_801B2740
    b lbl_801B2748
lbl_801B2700:
    li r31, 0x0
    b lbl_801B2758
lbl_801B2708:
    li r31, 0x1
    b lbl_801B2758
lbl_801B2710:
    li r31, 0x2
    b lbl_801B2758
lbl_801B2718:
    li r31, 0x3
    b lbl_801B2758
lbl_801B2720:
    li r31, 0x4
    b lbl_801B2758
lbl_801B2728:
    li r31, 0x5
    b lbl_801B2758
lbl_801B2730:
    li r31, 0x6
    b lbl_801B2758
lbl_801B2738:
    li r31, 0x7
    b lbl_801B2758
lbl_801B2740:
    li r31, 0x8
    b lbl_801B2758
lbl_801B2748:
    la r3, lbl_80276C90(r13)
    li r4, 0x4a8
    la r5, lbl_80276C98(r13)
    bl __assert
lbl_801B2758:
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_Index2LightID() {
    nofralloc
    cmplwi r3, 0x8
    bgt lbl_801B27D8
    lis r4, jumptable_80219B08@ha
    slwi r0, r3, 2
    addi r3, r4, jumptable_80219B08@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r3, 0x1
    blr
    li r3, 0x2
    blr
    li r3, 0x4
    blr
    li r3, 0x8
    blr
    li r3, 0x10
    blr
    li r3, 0x20
    blr
    li r3, 0x40
    blr
    li r3, 0x80
    blr
    li r3, 0x100
    blr
lbl_801B27D8:
    li r3, 0x0
    blr
}

asm void HSD_LObjRemoveAll() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r3
    stw r29, 0x14(r1)
    b lbl_801B29C8
lbl_801B2800:
    cmplwi r30, 0x0
    lwz r31, 0xc(r30)
    beq lbl_801B2950
    la r29, lbl_80277954(r13)
    b lbl_801B2944
lbl_801B2814:
    lwz r0, 0x4(r3)
    cmplw r0, r30
    bne lbl_801B2940
    lis r3, lbl_8024B100@ha
    li r0, 0x0
    addi r4, r3, lbl_8024B100@l
    lwz r3, 0x0(r4)
    cmplw r30, r3
    bne lbl_801B283C
    stw r0, 0x0(r4)
lbl_801B283C:
    lwzu r3, 0x4(r4)
    cmplw r30, r3
    bne lbl_801B284C
    stw r0, 0x0(r4)
lbl_801B284C:
    lwzu r3, 0x4(r4)
    cmplw r30, r3
    bne lbl_801B285C
    stw r0, 0x0(r4)
lbl_801B285C:
    lwzu r3, 0x4(r4)
    cmplw r30, r3
    bne lbl_801B286C
    stw r0, 0x0(r4)
lbl_801B286C:
    lwzu r3, 0x4(r4)
    cmplw r30, r3
    bne lbl_801B287C
    stw r0, 0x0(r4)
lbl_801B287C:
    lwzu r3, 0x4(r4)
    cmplw r30, r3
    bne lbl_801B288C
    stw r0, 0x0(r4)
lbl_801B288C:
    lwzu r3, 0x4(r4)
    cmplw r30, r3
    bne lbl_801B289C
    stw r0, 0x0(r4)
lbl_801B289C:
    lwzu r3, 0x4(r4)
    cmplw r30, r3
    bne lbl_801B28AC
    stw r0, 0x0(r4)
lbl_801B28AC:
    lwzu r3, 0x4(r4)
    cmplw r30, r3
    bne lbl_801B28BC
    stw r0, 0x0(r4)
lbl_801B28BC:
    lwz r3, 0x0(r29)
    bl HSD_SListRemove
    cmplwi r30, 0x0
    stw r3, 0x0(r29)
    beq lbl_801B2950
    lis r3, 0x1
    lhz r4, 0x4(r30)
    subi r0, r3, 0x1
    clrlwi r0, r0, 16
    subf r0, r4, r0
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801B28F4
    b lbl_801B2904
lbl_801B28F4:
    subi r3, r4, 0x1
    cntlzw r0, r4
    sth r3, 0x4(r30)
    srwi r0, r0, 5
lbl_801B2904:
    cmpwi r0, 0x0
    beq lbl_801B2950
    cmplwi r30, 0x0
    beq lbl_801B2950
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
    b lbl_801B2950
lbl_801B2940:
    mr r29, r3
lbl_801B2944:
    lwz r3, 0x0(r29)
    cmplwi r3, 0x0
    bne lbl_801B2814
lbl_801B2950:
    cmplwi r30, 0x0
    beq lbl_801B29C4
    lis r3, 0x1
    lhz r4, 0x4(r30)
    subi r0, r3, 0x1
    clrlwi r0, r0, 16
    subf r0, r4, r0
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801B297C
    b lbl_801B298C
lbl_801B297C:
    subi r3, r4, 0x1
    cntlzw r0, r4
    sth r3, 0x4(r30)
    srwi r0, r0, 5
lbl_801B298C:
    cmpwi r0, 0x0
    beq lbl_801B29C4
    cmplwi r30, 0x0
    beq lbl_801B29C4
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
lbl_801B29C4:
    mr r30, r31
lbl_801B29C8:
    cmplwi r30, 0x0
    bne lbl_801B2800
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_LObjSetColor() {
    nofralloc
    lwz r0, 0x0(r4)
    stw r0, 0x10(r3)
    blr
}

asm void HSD_LObjSetSpot() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    stfs f1, 0x20(r3)
    stw r4, 0x24(r3)
    blr
}

asm void HSD_LObjSetDistAttn() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    stfs f1, 0x2c(r3)
    stfs f2, 0x28(r3)
    stw r4, 0x30(r3)
    blr
}

asm void HSD_LObjSetPosition() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr. r30, r3
    bne lbl_801B2A54
    la r3, lbl_80276C90(r13)
    li r4, 0x56f
    la r5, lbl_80276CA4(r13)
    bl __assert
lbl_801B2A54:
    lwz r0, 0x18(r30)
    cmplwi r0, 0x0
    bne lbl_801B2A88
    bl HSD_WObjAlloc
    stw r3, 0x18(r30)
    lwz r0, 0x18(r30)
    cmplwi r0, 0x0
    bne lbl_801B2A88
    lis r4, lbl_80219B2C@ha
    la r3, lbl_80276C90(r13)
    addi r5, r4, lbl_80219B2C@l
    li r4, 0x572
    bl __assert
lbl_801B2A88:
    lwz r3, 0x18(r30)
    mr r4, r31
    bl HSD_WObjSetPosition
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_LObjGetPosition() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x0
    stw r0, 0x14(r1)
    beq lbl_801B2AD8
    lwz r3, 0x18(r3)
    cmplwi r3, 0x0
    beq lbl_801B2AD8
    bl HSD_WObjGetPosition
    li r3, 0x1
    b lbl_801B2ADC
lbl_801B2AD8:
    li r3, 0x0
lbl_801B2ADC:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_LObjSetInterest() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr. r30, r3
    bne lbl_801B2B1C
    la r3, lbl_80276C90(r13)
    li r4, 0x593
    la r5, lbl_80276CA4(r13)
    bl __assert
lbl_801B2B1C:
    lwz r0, 0x1c(r30)
    cmplwi r0, 0x0
    bne lbl_801B2B50
    bl HSD_WObjAlloc
    stw r3, 0x1c(r30)
    lwz r0, 0x1c(r30)
    cmplwi r0, 0x0
    bne lbl_801B2B50
    lis r4, lbl_80219B3C@ha
    la r3, lbl_80276C90(r13)
    addi r5, r4, lbl_80219B3C@l
    li r4, 0x596
    bl __assert
lbl_801B2B50:
    lwz r3, 0x1c(r30)
    mr r4, r31
    bl HSD_WObjSetPosition
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_LObjGetInterest() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x0
    stw r0, 0x14(r1)
    beq lbl_801B2BA0
    lwz r3, 0x1c(r3)
    cmplwi r3, 0x0
    beq lbl_801B2BA0
    bl HSD_WObjGetPosition
    li r3, 0x1
    b lbl_801B2BA4
lbl_801B2BA0:
    li r3, 0x0
lbl_801B2BA4:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_LObjAlloc() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    lwz r3, lbl_80277950(r13)
    cmplwi r3, 0x0
    beq lbl_801B2BD4
    b lbl_801B2BDC
lbl_801B2BD4:
    lis r3, lbl_80219A58@ha
    addi r3, r3, lbl_80219A58@l
lbl_801B2BDC:
    bl hsdNew
    mr. r31, r3
    bne lbl_801B2BF8
    la r3, lbl_80276C90(r13)
    li r4, 0x5dc
    la r5, lbl_80276CAC(r13)
    bl __assert
lbl_801B2BF8:
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_LObjGetPositionWObj() {
    nofralloc
    cmplwi r3, 0x0
    beq lbl_801B2C20
    lwz r3, 0x18(r3)
    blr
lbl_801B2C20:
    li r3, 0x0
    blr
}

asm void HSD_LObjGetInterestWObj() {
    nofralloc
    cmplwi r3, 0x0
    beq lbl_801B2C38
    lwz r3, 0x1c(r3)
    blr
lbl_801B2C38:
    li r3, 0x0
    blr
}

asm void LObjLoad() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r4
    stw r30, 0x18(r1)
    mr. r30, r3
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    lwz r0, 0xc(r4)
    stw r0, 0x10(r3)
    lhz r3, 0x8(r4)
    beq lbl_801B2C80
    lhz r0, 0x8(r30)
    or r0, r0, r3
    sth r0, 0x8(r30)
lbl_801B2C80:
    lhz r4, 0x8(r31)
    clrlwi r0, r4, 30
    cmpwi r0, 0x2
    beq lbl_801B2D44
    bge lbl_801B2CA4
    cmpwi r0, 0x0
    beq lbl_801B3030
    bge lbl_801B2CB0
    b lbl_801B3010
lbl_801B2CA4:
    cmpwi r0, 0x4
    bge lbl_801B3010
    b lbl_801B2E44
lbl_801B2CB0:
    lwz r3, 0x10(r31)
    bl HSD_WObjLoadDesc
    cmplwi r30, 0x0
    mr r29, r3
    beq lbl_801B3030
    lwz r31, 0x18(r30)
    cmplwi r31, 0x0
    beq lbl_801B2D3C
    lis r3, 0x1
    lhz r4, 0x4(r31)
    subi r0, r3, 0x1
    clrlwi r0, r0, 16
    subf r0, r4, r0
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801B2CF4
    b lbl_801B2D04
lbl_801B2CF4:
    subi r3, r4, 0x1
    cntlzw r0, r4
    sth r3, 0x4(r31)
    srwi r0, r0, 5
lbl_801B2D04:
    cmpwi r0, 0x0
    beq lbl_801B2D3C
    cmplwi r31, 0x0
    beq lbl_801B2D3C
    lwz r4, 0x0(r31)
    mr r3, r31
    lwz r12, 0x30(r4)
    mtctr r12
    bctrl
    lwz r4, 0x0(r31)
    mr r3, r31
    lwz r12, 0x34(r4)
    mtctr r12
    bctrl
lbl_801B2D3C:
    stw r29, 0x18(r30)
    b lbl_801B3030
lbl_801B2D44:
    lwz r3, 0x10(r31)
    bl HSD_WObjLoadDesc
    cmplwi r30, 0x0
    mr r29, r3
    beq lbl_801B2DD4
    lwz r28, 0x18(r30)
    cmplwi r28, 0x0
    beq lbl_801B2DD0
    lis r3, 0x1
    lhz r4, 0x4(r28)
    subi r0, r3, 0x1
    clrlwi r0, r0, 16
    subf r0, r4, r0
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801B2D88
    b lbl_801B2D98
lbl_801B2D88:
    subi r3, r4, 0x1
    cntlzw r0, r4
    sth r3, 0x4(r28)
    srwi r0, r0, 5
lbl_801B2D98:
    cmpwi r0, 0x0
    beq lbl_801B2DD0
    cmplwi r28, 0x0
    beq lbl_801B2DD0
    lwz r4, 0x0(r28)
    mr r3, r28
    lwz r12, 0x30(r4)
    mtctr r12
    bctrl
    lwz r4, 0x0(r28)
    mr r3, r28
    lwz r12, 0x34(r4)
    mtctr r12
    bctrl
lbl_801B2DD0:
    stw r29, 0x18(r30)
lbl_801B2DD4:
    lhz r0, 0xa(r31)
    clrlwi. r0, r0, 31
    beq lbl_801B2E1C
    cmplwi r30, 0x0
    beq lbl_801B2DF4
    lhz r0, 0x8(r30)
    ori r0, r0, 0x40
    sth r0, 0x8(r30)
lbl_801B2DF4:
    lwz r3, 0x18(r31)
    cmplwi r30, 0x0
    lfs f2, 0x14(r3)
    lfs f1, 0x10(r3)
    lfs f0, 0xc(r3)
    beq lbl_801B3030
    stfs f0, 0x2c(r30)
    stfs f1, 0x30(r30)
    stfs f2, 0x34(r30)
    b lbl_801B3030
lbl_801B2E1C:
    lwz r3, 0x18(r31)
    cmplwi r30, 0x0
    lwz r0, 0x8(r3)
    lfs f1, 0x0(r3)
    lfs f0, 0x4(r3)
    beq lbl_801B3030
    stfs f0, 0x2c(r30)
    stfs f1, 0x28(r30)
    stw r0, 0x30(r30)
    b lbl_801B3030
lbl_801B2E44:
    lwz r3, 0x10(r31)
    bl HSD_WObjLoadDesc
    cmplwi r30, 0x0
    mr r29, r3
    beq lbl_801B2ED4
    lwz r28, 0x18(r30)
    cmplwi r28, 0x0
    beq lbl_801B2ED0
    lis r3, 0x1
    lhz r4, 0x4(r28)
    subi r0, r3, 0x1
    clrlwi r0, r0, 16
    subf r0, r4, r0
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801B2E88
    b lbl_801B2E98
lbl_801B2E88:
    subi r3, r4, 0x1
    cntlzw r0, r4
    sth r3, 0x4(r28)
    srwi r0, r0, 5
lbl_801B2E98:
    cmpwi r0, 0x0
    beq lbl_801B2ED0
    cmplwi r28, 0x0
    beq lbl_801B2ED0
    lwz r4, 0x0(r28)
    mr r3, r28
    lwz r12, 0x30(r4)
    mtctr r12
    bctrl
    lwz r4, 0x0(r28)
    mr r3, r28
    lwz r12, 0x34(r4)
    mtctr r12
    bctrl
lbl_801B2ED0:
    stw r29, 0x18(r30)
lbl_801B2ED4:
    lwz r3, 0x14(r31)
    bl HSD_WObjLoadDesc
    cmplwi r30, 0x0
    mr r29, r3
    beq lbl_801B2F64
    lwz r28, 0x1c(r30)
    cmplwi r28, 0x0
    beq lbl_801B2F60
    lis r3, 0x1
    lhz r4, 0x4(r28)
    subi r0, r3, 0x1
    clrlwi r0, r0, 16
    subf r0, r4, r0
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801B2F18
    b lbl_801B2F28
lbl_801B2F18:
    subi r3, r4, 0x1
    cntlzw r0, r4
    sth r3, 0x4(r28)
    srwi r0, r0, 5
lbl_801B2F28:
    cmpwi r0, 0x0
    beq lbl_801B2F60
    cmplwi r28, 0x0
    beq lbl_801B2F60
    lwz r4, 0x0(r28)
    mr r3, r28
    lwz r12, 0x30(r4)
    mtctr r12
    bctrl
    lwz r4, 0x0(r28)
    mr r3, r28
    lwz r12, 0x34(r4)
    mtctr r12
    bctrl
lbl_801B2F60:
    stw r29, 0x1c(r30)
lbl_801B2F64:
    lhz r0, 0xa(r31)
    clrlwi. r0, r0, 31
    beq lbl_801B2FCC
    cmplwi r30, 0x0
    beq lbl_801B2F84
    lhz r0, 0x8(r30)
    ori r0, r0, 0x40
    sth r0, 0x8(r30)
lbl_801B2F84:
    lwz r3, 0x18(r31)
    cmplwi r30, 0x0
    lfs f5, 0x14(r3)
    lfs f4, 0x10(r3)
    lfs f3, 0xc(r3)
    lfs f2, 0x8(r3)
    lfs f1, 0x4(r3)
    lfs f0, 0x0(r3)
    beq lbl_801B2FB4
    stfs f0, 0x20(r30)
    stfs f1, 0x24(r30)
    stfs f2, 0x28(r30)
lbl_801B2FB4:
    cmplwi r30, 0x0
    beq lbl_801B3030
    stfs f3, 0x2c(r30)
    stfs f4, 0x30(r30)
    stfs f5, 0x34(r30)
    b lbl_801B3030
lbl_801B2FCC:
    lwz r3, 0x18(r31)
    cmplwi r30, 0x0
    lwz r0, 0x10(r3)
    lfs f1, 0x8(r3)
    lfs f0, 0xc(r3)
    beq lbl_801B2FF0
    stfs f0, 0x2c(r30)
    stfs f1, 0x28(r30)
    stw r0, 0x30(r30)
lbl_801B2FF0:
    lwz r3, 0x18(r31)
    cmplwi r30, 0x0
    lwz r0, 0x4(r3)
    lfs f0, 0x0(r3)
    beq lbl_801B3030
    stfs f0, 0x20(r30)
    stw r0, 0x24(r30)
    b lbl_801B3030
lbl_801B3010:
    lis r3, lbl_80219B70@ha
    addi r3, r3, lbl_80219B70@l
    crclr 6
    bl OSReport
    la r3, lbl_80276C90(r13)
    li r4, 0x660
    la r5, lbl_80276CB0(r13)
    bl HSD_Panic
lbl_801B3030:
    lwz r0, 0x24(r1)
    li r3, 0x0
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_LObjLoadDesc() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    addi r30, r1, 0x8
    stw r29, 0x14(r1)
    mr r29, r3
    b lbl_801B3114
lbl_801B3078:
    lwz r3, 0x0(r29)
    cmplwi r3, 0x0
    beq lbl_801B3090
    bl hsdSearchClassInfo
    cmplwi r3, 0x0
    bne lbl_801B30CC
lbl_801B3090:
    lwz r3, lbl_80277950(r13)
    cmplwi r3, 0x0
    beq lbl_801B30A0
    b lbl_801B30A8
lbl_801B30A0:
    lis r3, lbl_80219A58@ha
    addi r3, r3, lbl_80219A58@l
lbl_801B30A8:
    bl hsdNew
    mr. r31, r3
    bne lbl_801B30C4
    la r3, lbl_80276C90(r13)
    li r4, 0x5dc
    la r5, lbl_80276CAC(r13)
    bl __assert
lbl_801B30C4:
    stw r31, 0x0(r30)
    b lbl_801B30F0
lbl_801B30CC:
    bl hsdNew
    stw r3, 0x0(r30)
    lwz r0, 0x0(r30)
    cmplwi r0, 0x0
    bne lbl_801B30F0
    la r3, lbl_80276C90(r13)
    li r4, 0x682
    la r5, lbl_80276CB4(r13)
    bl __assert
lbl_801B30F0:
    lwz r3, 0x0(r30)
    mr r4, r29
    lwz r5, 0x0(r3)
    lwz r12, 0x3c(r5)
    mtctr r12
    bctrl
    lwz r3, 0x0(r30)
    lwz r29, 0x4(r29)
    addi r30, r3, 0xc
lbl_801B3114:
    cmplwi r29, 0x0
    bne lbl_801B3078
    li r0, 0x0
    stw r0, 0x0(r30)
    lwz r3, 0x8(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_LObjAddAnimAll() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    beq lbl_801B3200
    mr r31, r3
    mr r30, r4
    b lbl_801B31F8
lbl_801B316C:
    cmplwi r31, 0x0
    beq lbl_801B31D0
    cmplwi r30, 0x0
    beq lbl_801B31D0
    lwz r3, 0x48(r31)
    cmplwi r3, 0x0
    beq lbl_801B318C
    bl HSD_AObjRemove
lbl_801B318C:
    lwz r3, 0x4(r30)
    bl HSD_AObjLoadDesc
    cmplwi r31, 0x0
    stw r3, 0x48(r31)
    beq lbl_801B31A8
    lwz r3, 0x18(r31)
    b lbl_801B31AC
lbl_801B31A8:
    li r3, 0x0
lbl_801B31AC:
    lwz r4, 0x8(r30)
    bl HSD_WObjAddAnim
    cmplwi r31, 0x0
    beq lbl_801B31C4
    lwz r3, 0x1c(r31)
    b lbl_801B31C8
lbl_801B31C4:
    li r3, 0x0
lbl_801B31C8:
    lwz r4, 0xc(r30)
    bl HSD_WObjAddAnim
lbl_801B31D0:
    cmplwi r31, 0x0
    beq lbl_801B31E0
    lwz r31, 0xc(r31)
    b lbl_801B31E4
lbl_801B31E0:
    li r31, 0x0
lbl_801B31E4:
    cmplwi r30, 0x0
    beq lbl_801B31F4
    lwz r30, 0x0(r30)
    b lbl_801B31F8
lbl_801B31F4:
    li r30, 0x0
lbl_801B31F8:
    cmplwi r31, 0x0
    bne lbl_801B316C
lbl_801B3200:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void LObjRelease() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    stw r30, 0x8(r1)
    lwz r3, 0x48(r3)
    bl HSD_AObjRemove
    cmplwi r31, 0x0
    beq lbl_801B3248
    lwz r30, 0x18(r31)
    b lbl_801B324C
lbl_801B3248:
    li r30, 0x0
lbl_801B324C:
    cmplwi r30, 0x0
    beq lbl_801B32C0
    lis r3, 0x1
    lhz r4, 0x4(r30)
    subi r0, r3, 0x1
    clrlwi r0, r0, 16
    subf r0, r4, r0
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801B3278
    b lbl_801B3288
lbl_801B3278:
    subi r3, r4, 0x1
    cntlzw r0, r4
    sth r3, 0x4(r30)
    srwi r0, r0, 5
lbl_801B3288:
    cmpwi r0, 0x0
    beq lbl_801B32C0
    cmplwi r30, 0x0
    beq lbl_801B32C0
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
lbl_801B32C0:
    cmplwi r31, 0x0
    beq lbl_801B32D0
    lwz r30, 0x1c(r31)
    b lbl_801B32D4
lbl_801B32D0:
    li r30, 0x0
lbl_801B32D4:
    cmplwi r30, 0x0
    beq lbl_801B3348
    lis r3, 0x1
    lhz r4, 0x4(r30)
    subi r0, r3, 0x1
    clrlwi r0, r0, 16
    subf r0, r4, r0
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801B3300
    b lbl_801B3310
lbl_801B3300:
    subi r3, r4, 0x1
    cntlzw r0, r4
    sth r3, 0x4(r30)
    srwi r0, r0, 5
lbl_801B3310:
    cmpwi r0, 0x0
    beq lbl_801B3348
    cmplwi r30, 0x0
    beq lbl_801B3348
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
lbl_801B3348:
    lis r4, lbl_80219A58@ha
    mr r3, r31
    addi r4, r4, lbl_80219A58@l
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

asm void LObjAmnesia() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r0, lbl_80277950(r13)
    cmplw r3, r0
    bne lbl_801B339C
    li r0, 0x0
    stw r0, lbl_80277950(r13)
lbl_801B339C:
    lis r4, lbl_80219A58@ha
    addi r0, r4, lbl_80219A58@l
    cmplw r3, r0
    bne lbl_801B33B4
    li r0, 0x0
    stw r0, lbl_80277954(r13)
lbl_801B33B4:
    lis r4, lbl_80219A58@ha
    addi r4, r4, lbl_80219A58@l
    lwz r4, 0x14(r4)
    lwz r12, 0x38(r4)
    mtctr r12
    bctrl
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void LObjInfoInit() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_80219A58@ha
    lis r3, lbl_8021ACA0@ha
    stw r0, 0x14(r1)
    li r7, 0x44
    li r8, 0xd4
    stw r31, 0xc(r1)
    addi r31, r4, lbl_80219A58@l
    addi r4, r3, lbl_8021ACA0@l
    addi r3, r31, 0x0
    addi r5, r31, 0x13c
    addi r6, r31, 0x154
    bl hsdInitClassInfo
    lis r6, LObjRelease@ha
    lis r5, LObjAmnesia@ha
    lis r4, LObjLoad@ha
    lis r3, LObjUpdateFunc@ha
    addi r7, r6, LObjRelease@l
    addi r6, r31, 0x0
    addi r5, r5, LObjAmnesia@l
    addi r4, r4, LObjLoad@l
    addi r0, r3, LObjUpdateFunc@l
    stw r7, 0x30(r6)
    stw r5, 0x38(r6)
    stw r4, 0x3c(r6)
    stw r0, 0x40(r6)
    lwz r31, 0xc(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* RKO (30/09/26 22:52) — T5.45: C del port de las luces de HSD (LObj): clase hsdLObj, flags, máscaras y tabla de luces
 * activas, lista de luces actuales (ordenada por prioridad), carga desde descriptor, animación y la preparación de
 * los GXLightObj del frame (HSD_LObjSetupInit/Setup/SetupSpecularInit). Lo de GX (GXInitLight*, GXLoadLightObjImm)
 * son los shims de port/src/os/gx.c; AObj/WObj/SList, los de sus TU. Los inline de HSD (unref de hsdObj,
 * HSD_LObjSetFlags, GetLightVector, DeleteCurrent, Setup) se reescriben como llamadas o ayudantes static. */
#include <float.h>
#include <math.h>
#include "sysdolphin/lobj.h"
#include "sysdolphin/mobj.h" /* HSD_SList, HSD_SListRemove */
#include "guest/ppcfp.h"

/* los vectores locales son gf32 (big-endian, como en la RAM de consola) y se pasan como void* a funciones que los leen
 * en big-endian: el aviso de orden de escalares no aplica */
#pragma GCC diagnostic ignored "-Wscalar-storage-order"

extern HSD_LObjInfo lbl_80219A58;   /* hsdLObj */
extern HSD_ClassInfo lbl_8021ACA0;  /* hsdObj */
extern gu32 lbl_80277950;           /* clase por defecto (HSD_LObjSetDefaultClass) */
extern gu32 lbl_80277954;           /* HSD_SList de luces actuales */
extern gs32 lbl_80277958;           /* nº de luces activas numeradas (sin la ambiental) */
extern gu32 lbl_8027795C;           /* máscara de IDs difusos */
extern gu32 lbl_80277960;           /* máscara de IDs especulares */
extern gu32 lbl_80277964;           /* máscara de IDs con atenuación (puntual/foco) */
extern gu32 lbl_80277968;           /* máscara de IDs alfa */
extern gu32 lbl_8024B100[9];        /* luces activas: 0-7 por número, 8 = la ambiental */
extern char lbl_80276C90[];         /* "lobj.c" */
extern char lbl_80276C98[];         /* "0" */
extern char lbl_80276C9C[];         /* "lobj.h" */
extern char lbl_80276CA4[];         /* "lobj" */
extern char lbl_80276CAC[];         /* "new" */
extern char lbl_80276CB0[];         /* "" */
extern char lbl_80276CB4[];         /* "*p" */
extern char lbl_80219AD4[];         /* "object.h" */
extern char lbl_80219AE0[];         /* "HSD_OBJ(o)->ref_count != HSD_OBJ_NOREF" */
extern char lbl_80219B2C[];         /* "lobj->position" */
extern char lbl_80219B3C[];         /* "lobj->interest" */
extern char lbl_80219B70[];         /* aviso de tipo de luz desconocido */
extern const gf32 lbl_802058B0[3];  /* (0, 0, 0) */
extern const gf32 lbl_802058BC[3];  /* (0, 0, 0) */
extern const gf64 lbl_8027BF38;     /* 0.5 */
extern const gf64 lbl_8027BF50;     /* FLT_MIN: umbral de vector nulo */
void __assert(char* file, int line, char* cond);
void HSD_Panic(char* file, int line, char* msg);
void OSReport(const char* fmt, ...);
/* AObj (aobj2.c; firmas de include/sysdolphin/aobj.h con void*) */
void HSD_AObjInterpretAnim(void* aobj, void* obj, gmem_u32 update);
void* HSD_AObjLoadDesc(void* desc);
void HSD_AObjRemove(void* aobj);
void HSD_AObjReqAnim(void* aobj, f32 frame);
HSD_SList* HSD_SListPrepend(HSD_SList* list, void* data);
void* HSD_WObjAlloc(void);
void HSD_WObjSetPosition(void* w, const void* v);
void HSD_WObjGetPosition(void* w, void* v);
void* HSD_WObjLoadDesc(void* desc);
void HSD_WObjAddAnim(void* wobj, void* anim);
void HSD_WObjInterpretAnim(void* wobj);
void HSD_WObjReqAnim(void* wobj, f32 frame);
void PSMTXMultVec(const f32* m, const void* src, void* dst);
void PSMTXMultVecSR(const f32* m, const void* src, void* dst);
void PSVECAdd(const void* a, const void* b, void* d);
void PSVECSubtract(const void* a, const void* b, void* d);
void PSVECNormalize(const void* s, void* d);
void GXInitLightAttn(GXLightObj* l, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2);
void GXInitLightSpot(GXLightObj* l, f32 cutoff, u32 spot);
void GXInitLightDistAttn(GXLightObj* l, f32 ref_dist, f32 ref_br, s32 dist);
void GXInitLightPos(GXLightObj* l, f32 x, f32 y, f32 z);
void GXInitLightDir(GXLightObj* l, f32 nx, f32 ny, f32 nz);
void GXInitLightColor(GXLightObj* l, GXColor c);
void GXLoadLightObjImm(GXLightObj* l, int id);

#define ACTIVE(i)  (lbl_8024B100[i].v)
#define LVEC(l)    ((gf32*)((u8*)(l) + 0x3C))
#define PARENT()   DP(HSD_ClassInfo, lbl_80219A58.parent.parent)

/* inline de object.h: soltar una referencia (0xFFFF = sin cuenta: cuenta como la última); a cero, release + destroy */
static void lobj_obj_unref(void* p) {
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
    if (dead) {
        GFNCALL(void (*)(void*), DP(HSD_ClassInfo, o->class_info)->release)(o);
        GFNCALL(void (*)(void*), DP(HSD_ClassInfo, o->class_info)->destroy)(o);
    }
}

/* |x|, |y| y |z| ≤ FLT_MIN (en doble, como el asm) */
static s32 lobj_vec_small(const gf32* v) {
    f64 eps = lbl_8027BF50.v;

    return fabsf(v[0].v) <= eps && fabsf(v[1].v) <= eps && fabsf(v[2].v) <= eps;
}

/* HSD_VecNormalize en línea: normalizar en su sitio; si es NULL o nulo, (0, 0, 1) */
static void lobj_normalize_dir(gf32* d) {
    s32 r;

    if (d == NULL || lobj_vec_small(d)) {
        r = -1;
    } else {
        PSVECNormalize(d, d);
        r = 0;
    }
    if (r != 0) {
        d[0].v = 0.0f;
        d[1].v = 0.0f;
        d[2].v = 1.0f;
    }
}

/* canal de color de la animación: [0, 1] → byte (fctiwz de 255·c; NaN → 0) */
static u8 lobj_color_byte(f32 v) {
    f32 c;

    if (v <= 0.0f) c = 0.0f;
    else if (v >= 1.0f) c = 1.0f;
    else c = v;
    return (u8)PPC_FCTIWZ(255.0f * c);
}

void HSD_LObjSetFlags(HSD_LObj* lobj, u32 flags) {
    if (lobj == NULL) return;
    lobj->flags |= flags;
}

void HSD_LObjClearFlags(HSD_LObj* lobj, u32 flags) {
    if (lobj == NULL) return;
    lobj->flags &= ~flags;
}

u32 HSD_LObjGetLightMaskDiffuse(void) { return lbl_8027795C.v; }
u32 HSD_LObjGetLightMaskAttnFunc(void) { return lbl_80277964.v; }
u32 HSD_LObjGetLightMaskAlpha(void) { return lbl_80277968.v; }
u32 HSD_LObjGetLightMaskSpecular(void) { return lbl_80277960.v; }
s32 HSD_LObjGetNbActive(void) { return lbl_80277958.v; }

HSD_LObj* HSD_LObjGetActiveByID(s32 id) {
    s32 i = HSD_LightID2Index(id);

    if (i >= 0 && i < 9) return DP(HSD_LObj, ACTIVE(i));
    return NULL;
}

HSD_LObj* HSD_LObjGetActiveByIndex(s32 idx) {
    if (idx >= 0 && idx < 8) return DP(HSD_LObj, ACTIVE(idx));
    return NULL;
}

/* animación de la luz (tipos HSD_A_L_*): 9-11 y 22 color RGBA, 12 visibilidad, 13-21 parámetros en +0x20 (en crudo si
 * LOBJ_RAW_PARAM; si no, foco + distancia) */
void LObjUpdateFunc(void* obj, u32 type, void* val) {
    HSD_LObj* l = (HSD_LObj*)obj;
    f32 v;

    if (l == NULL) return;
    switch (type) {
    case 12: /* visibilidad */
        if (((gf32*)val)->v >= lbl_8027BF38.v) l->flags &= ~LOBJ_HIDDEN;
        else l->flags |= LOBJ_HIDDEN;
        break;
    case 13: /* a0 / cutoff (los dos modos, mismo sitio) */
    case 19:
        l->u.attn.a0 = ((gf32*)val)->v;
        break;
    case 14: /* a1 en crudo; si no, ref_dist */
    case 20:
        if (l->flags & LOBJ_RAW_PARAM) l->u.attn.a1 = ((gf32*)val)->v;
        else l->u.spot.ref_dist = ((gf32*)val)->v;
        break;
    case 15: /* a2 / ref_br */
    case 21:
        l->u.attn.a2 = ((gf32*)val)->v;
        break;
    case 16: /* k0, k1, k2: solo en crudo */
        if (l->flags & LOBJ_RAW_PARAM) l->u.attn.k0 = ((gf32*)val)->v;
        break;
    case 17:
        if (l->flags & LOBJ_RAW_PARAM) l->u.attn.k1 = ((gf32*)val)->v;
        break;
    case 18:
        if (l->flags & LOBJ_RAW_PARAM) l->u.attn.k2 = ((gf32*)val)->v;
        break;
    case 9:
        v = ((gf32*)val)->v;
        l->color.r = lobj_color_byte(v);
        break;
    case 10:
        v = ((gf32*)val)->v;
        l->color.g = lobj_color_byte(v);
        break;
    case 11:
        v = ((gf32*)val)->v;
        l->color.b = lobj_color_byte(v);
        break;
    case 22:
        v = ((gf32*)val)->v;
        l->color.a = lobj_color_byte(v);
        break;
    default:
        break;
    }
}

void HSD_LObjAnimAll(HSD_LObj* lobj) {
    HSD_LObj* l;

    if (lobj == NULL) return;
    for (l = lobj; l != NULL; l = DP(HSD_LObj, l->next)) {
        HSD_AObjInterpretAnim(DP(void, l->aobj), l, DP(HSD_LObjInfo, l->object.class_info)->update);
        HSD_WObjInterpretAnim(HSD_LObjGetPositionWObj(l));
        HSD_WObjInterpretAnim(HSD_LObjGetInterestWObj(l));
    }
}

void HSD_LObjReqAnimByFlags(HSD_LObj* lobj, f32 frame) {
    HSD_LObj* l;

    if (lobj == NULL) return;
    for (l = lobj; l != NULL; l = DP(HSD_LObj, l->next)) {
        HSD_AObjReqAnim(DP(void, l->aobj), frame);
        HSD_WObjReqAnim(HSD_LObjGetPositionWObj(l), frame);
        HSD_WObjReqAnim(HSD_LObjGetInterestWObj(l), frame);
    }
}

/* dirección posición → objetivo, normalizada ((0, 0, 1) si no hay); sin LObj no toca dir */
void HSD_LObjGetLightVector(HSD_LObj* lobj, void* dir) {
    gf32* d = (gf32*)dir;
    gf32 pos[3], at[3];

    pos[0] = lbl_802058B0[0], pos[1] = lbl_802058B0[1], pos[2] = lbl_802058B0[2];
    at[0] = lbl_802058BC[0], at[1] = lbl_802058BC[1], at[2] = lbl_802058BC[2];
    if (lobj == NULL) return;
    HSD_LObjGetPosition(lobj, pos);
    HSD_LObjGetInterest(lobj, at);
    PSVECSubtract(at, pos, d);
    lobj_normalize_dir(d);
}

/* del frame: recargar en GX lo que cambió (color de la difusa, brillo de la especular) */
void HSD_LObjSetup(HSD_LObj* lobj, const GXColor* color, f32 shininess) {
    u32 flags = lobj->flags;

    if (flags & LOBJ_HIDDEN) return;
    if ((flags & LOBJ_TYPE_MASK) == LOBJ_AMBIENT) return;
    if (flags & (LOBJ_DIFFUSE | LOBJ_ALPHA)) {
        if (lobj->hw_color.r != color->r || lobj->hw_color.g != color->g || lobj->hw_color.b != color->b ||
            lobj->hw_color.a != color->a) {
            GXInitLightColor(&lobj->lightobj, *color);
            lobj->hw_color = *color;
            lobj->flags |= LOBJ_DIFF_DIRTY;
        }
        if (lobj->flags & LOBJ_DIFF_DIRTY) {
            GXLoadLightObjImm(&lobj->lightobj, (int)lobj->id);
            lobj->flags &= ~LOBJ_DIFF_DIRTY;
        }
    }
    if (lobj->spec_id != 0) {
        if (lobj->shininess != shininess) {
            f32 k = shininess * 0.5f;

            lobj->shininess = shininess;
            GXInitLightAttn(&lobj->spec_lightobj, 0.0f, 0.0f, 1.0f, k, 0.0f, 1.0f - k);
            lobj->flags |= LOBJ_SPEC_DIRTY;
        }
        if (lobj->flags & LOBJ_SPEC_DIRTY) {
            GXLoadLightObjImm(&lobj->spec_lightobj, (int)lobj->spec_id);
            lobj->flags &= ~LOBJ_SPEC_DIRTY;
        }
    }
}

/* especulares de las activas: dirección del medio vector entre la luz y el ojo (traslación de la vista). d y half
 * empiezan a 0 (en el asm, pila sin inicializar; solo se nota si PSVECSubtract/PSVECAdd no escribieran) */
void HSD_LObjSetupSpecularInit(f32* vmtx) {
    const gf32* m = (const gf32*)vmtx;
    gf32 cam[3], eye[3], d[3] = {{0.0f}, {0.0f}, {0.0f}}, half[3] = {{0.0f}, {0.0f}, {0.0f}};
    s32 i, n;

    cam[0].v = m[3].v;
    cam[1].v = m[7].v;
    cam[2].v = m[11].v;
    if (lobj_vec_small(cam)) {
        eye[0].v = 0.0f;
        eye[1].v = 0.0f;
        eye[2].v = -1.0f;
    } else {
        PSVECNormalize(cam, eye);
    }
    n = lbl_80277958.v;
    for (i = 0; i < n; i++) {
        HSD_LObj* l = (i >= 0 && i < 8) ? DP(HSD_LObj, ACTIVE(i)) : NULL;

        if (l->spec_id == 0) continue;
        switch (l->flags & LOBJ_TYPE_MASK) {
        case LOBJ_INFINITE:
            PSVECAdd(LVEC(l), eye, half);
            break;
        case LOBJ_POINT:
        case LOBJ_SPOT:
            PSVECSubtract(cam, LVEC(l), d);
            if (lobj_vec_small(d)) {
                half[0].v = 0.0f;
                half[1].v = 0.0f;
                half[2].v = 1.0f;
                goto set_dir;
            }
            PSVECNormalize(d, d);
            PSVECAdd(d, eye, half);
            break;
        default:
            __assert(lbl_80276C90, 0x27A, lbl_80276C98);
            break;
        }
        lobj_normalize_dir(half);
    set_dir:
        GXInitLightDir(&l->spec_lightobj, half[0].v, half[1].v, half[2].v);
        l->flags |= LOBJ_SPEC_DIRTY;
    }
}

/* nueva luz activa: la ambiental al hueco 8 (si está libre); las demás, por orden */
static void lobj_add_active(HSD_LObj* l, u32 type) {
    s32 i;

    if (type == LOBJ_AMBIENT) {
        if (ACTIVE(8) != 0) return;
        i = 8;
    } else {
        i = lbl_80277958.v;
        lbl_80277958.v = i + 1;
    }
    DP_SET(ACTIVE(i), l);
    l->id = (u32)HSD_Index2LightID(i);
}

/* especular de l con su ID (id != 0, ya en spec_id): color, brillo 50 y lvec (dirección o posición) en vista */
static void lobj_setup_specular(HSD_LObj* l, u32 id, const f32* vmtx) {
    f32 k;

    GXInitLightColor(&l->spec_lightobj, l->color);
    l->shininess = 50.0f;
    k = l->shininess * 0.5f;
    GXInitLightAttn(&l->spec_lightobj, 0.0f, 0.0f, 1.0f, k, 0.0f, 1.0f - k);
    switch (l->flags & LOBJ_TYPE_MASK) {
    case LOBJ_INFINITE:
        HSD_LObjGetLightVector(l, LVEC(l));
        PSMTXMultVecSR(vmtx, LVEC(l), LVEC(l));
        PSVECNormalize(LVEC(l), LVEC(l));
        break;
    case LOBJ_POINT:
    case LOBJ_SPOT:
        HSD_LObjGetPosition(l, LVEC(l));
        PSMTXMultVec(vmtx, LVEC(l), LVEC(l));
        break;
    default:
        __assert(lbl_80276C90, 0x2C0, lbl_80276C98);
        break;
    }
    l->flags |= LOBJ_SPEC_DIRTY;
    lbl_80277960.v |= id;
}

/* luces del frame con la cámara actual: hasta 8 activas numeradas (de la lista actual, por prioridad) + la ambiental;
 * posiciones y direcciones a espacio de vista, atenuaciones y máscaras de canal; al final, Setup de cada una. */
void HSD_LObjSetupInit(void* cobj) {
    const f32* vmtx = (const f32*)((u8*)cobj + 0x54);
    f32 eps = FLT_EPSILON;
    /* uno por hueco de la pila del asm (infinita, puntual, foco: posición y dirección): sin WObj de posición, el asm
     * reutiliza lo que dejó en ese hueco la luz anterior del mismo tipo (la primera vez, basura; aquí 0) */
    gf32 p_inf[3] = {{0.0f}, {0.0f}, {0.0f}}, p_pt[3] = {{0.0f}, {0.0f}, {0.0f}};
    gf32 p_sp[3] = {{0.0f}, {0.0f}, {0.0f}}, d_sp[3] = {{0.0f}, {0.0f}, {0.0f}};
    HSD_SList* node;
    HSD_LObj* l;
    s32 n, i, nb;

    lbl_8027795C.v = 0;
    node = DP(HSD_SList, lbl_80277954.v);
    for (i = 0; i < 9; i++) ACTIVE(i) = 0;
    n = 0;
    lbl_80277960.v = 0;
    lbl_80277964.v = 0;
    lbl_80277968.v = 0;
    lbl_80277958.v = 0;
    for (; n < 8 && node != NULL; node = DP(HSD_SList, node->next)) {
        u32 flags, lights, type;

        l = DP(HSD_LObj, node->data);
        if (l == NULL) continue;
        flags = l->flags;
        if (flags & LOBJ_HIDDEN) continue;
        lights = flags & (LOBJ_DIFFUSE | LOBJ_SPECULAR | LOBJ_ALPHA);
        type = flags & LOBJ_TYPE_MASK;
        if (lights == 0) continue;
        lobj_add_active(l, type);
        n = lbl_80277958.v;
        l->spec_id = 0;
        switch (type) {
        case LOBJ_AMBIENT:
            continue;
        case LOBJ_INFINITE: {
            gf32* p = p_inf;

            HSD_LObjGetPosition(l, p);
            p[0].v = p[0].v * 1048576.0f;
            p[1].v = p[1].v * 1048576.0f;
            p[2].v = p[2].v * 1048576.0f;
            PSMTXMultVec(vmtx, p, p);
            if (l->flags & LOBJ_DIFFUSE) {
                GXInitLightPos(&l->lightobj, p[0].v, p[1].v, p[2].v);
                GXInitLightAttn(&l->lightobj, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
            }
            if (l->flags & LOBJ_SPECULAR) GXInitLightPos(&l->spec_lightobj, p[0].v, p[1].v, p[2].v);
            break;
        }
        case LOBJ_POINT: {
            gf32* p = p_pt;

            GXInitLightColor(&l->lightobj, l->color);
            l->hw_color = l->color;
            HSD_LObjGetPosition(l, p);
            PSMTXMultVec(vmtx, p, p);
            GXInitLightPos(&l->lightobj, p[0].v, p[1].v, p[2].v);
            GXInitLightPos(&l->spec_lightobj, p[0].v, p[1].v, p[2].v);
            if (l->flags & LOBJ_RAW_PARAM) {
                GXInitLightAttn(&l->lightobj, 1.0f, 0.0f, 0.0f, l->u.attn.k0, l->u.attn.k1, l->u.attn.k2);
            } else {
                f32 ref_dist = l->u.spot.ref_dist, ref_br = l->u.spot.ref_br;
                u32 dfn = l->u.spot.dist_func;

                if (ref_dist < eps) ref_dist = eps; /* bge: NaN se queda */
                if (ref_br < eps) ref_br = eps;
                GXInitLightDistAttn(&l->lightobj, ref_dist, ref_br, (s32)dfn);
                GXInitLightSpot(&l->lightobj, 0.0f, 0);
                GXInitLightDistAttn(&l->spec_lightobj, ref_dist, ref_br, (s32)dfn);
            }
            break;
        }
        case LOBJ_SPOT: {
            gf32 *p = p_sp, *d = d_sp;

            HSD_LObjGetPosition(l, p);
            PSMTXMultVec(vmtx, p, p);
            HSD_LObjGetLightVector(l, d);
            PSMTXMultVecSR(vmtx, d, d);
            PSVECNormalize(d, d);
            GXInitLightPos(&l->lightobj, p[0].v, p[1].v, p[2].v);
            GXInitLightPos(&l->spec_lightobj, p[0].v, p[1].v, p[2].v);
            GXInitLightDir(&l->lightobj, d[0].v, d[1].v, d[2].v);
            if (l->flags & LOBJ_RAW_PARAM) {
                GXInitLightAttn(&l->lightobj, l->u.attn.a0, l->u.attn.a1, l->u.attn.a2, l->u.attn.k0, l->u.attn.k1,
                                l->u.attn.k2);
            } else {
                f32 ref_dist = l->u.spot.ref_dist, ref_br = l->u.spot.ref_br, cutoff = l->u.spot.cutoff;
                u32 sfn = l->u.spot.spot_func, dfn = l->u.spot.dist_func;

                if (ref_dist < eps) ref_dist = eps; /* bge: NaN se queda */
                if (ref_br < eps) ref_br = eps;
                GXInitLightDistAttn(&l->lightobj, ref_dist, ref_br, (s32)dfn);
                GXInitLightDistAttn(&l->spec_lightobj, ref_dist, ref_br, (s32)dfn);
                GXInitLightSpot(&l->lightobj, cutoff, sfn);
            }
            break;
        }
        default:
            break;
        }
        if (lights & (LOBJ_DIFFUSE | LOBJ_ALPHA)) {
            GXInitLightColor(&l->lightobj, l->color);
            l->hw_color = l->color;
            l->flags |= LOBJ_DIFF_DIRTY;
            switch (l->flags & LOBJ_TYPE_MASK) {
            case LOBJ_INFINITE:
                break;
            case LOBJ_POINT:
            case LOBJ_SPOT:
                lbl_80277964.v |= l->id;
                break;
            default:
                __assert(lbl_80276C90, 0x298, lbl_80276C98);
                break;
            }
            if (l->flags & LOBJ_DIFFUSE) lbl_8027795C.v |= l->id;
            if (l->flags & LOBJ_ALPHA) lbl_80277968.v |= l->id;
        } else if (lights & LOBJ_SPECULAR) {
            u32 id = l->id;

            l->spec_id = id;
            if (id != 0) lobj_setup_specular(l, id, vmtx);
        }
    }

    /* sin ambiental entre las procesadas: la primera ambiental visible del resto de la lista */
    if (HSD_LObjGetActiveByID(0x100) == NULL) {
        for (; node != NULL; node = DP(HSD_SList, node->next)) {
            u32 flags;

            l = DP(HSD_LObj, node->data);
            if (l == NULL) continue;
            flags = l->flags;
            if (flags & LOBJ_HIDDEN) continue;
            if ((flags & LOBJ_TYPE_MASK) != LOBJ_AMBIENT) continue;
            if (!(flags & (LOBJ_DIFFUSE | LOBJ_ALPHA))) continue;
            lobj_add_active(l, flags & LOBJ_TYPE_MASK);
            break;
        }
    }

    /* especulares de las activas con difusa/alfa, con los IDs que quedan libres */
    nb = lbl_80277958.v;
    for (i = 0; n < 8 && i < nb; i++) {
        u32 flags, id;

        l = HSD_LObjGetActiveByIndex(i);
        if (l == NULL) continue;
        flags = l->flags;
        if (!(flags & LOBJ_SPECULAR) || !(flags & (LOBJ_DIFFUSE | LOBJ_ALPHA))) continue;
        id = (u32)HSD_Index2LightID(n++);
        l->spec_id = id;
        if (id != 0) lobj_setup_specular(l, id, vmtx);
    }

    for (i = 0; i < nb; i++) {
        l = HSD_LObjGetActiveByIndex(i);
        if (l != NULL) {
            GXColor c = l->color;

            HSD_LObjSetup(l, &c, l->shininess);
        }
    }
}

/* meter las luces de la cadena en la lista actual (una referencia más), ordenadas por prioridad (byte bajo) */
void HSD_LObjAddCurrent(HSD_LObj* lobj) {
    HSD_LObj* l;

    for (l = lobj; l != NULL; l = DP(HSD_LObj, l->next)) {
        HSD_SList* node;
        u32 pp;
        u8 prio;

        for (node = DP(HSD_SList, lbl_80277954.v); node != NULL; node = DP(HSD_SList, node->next)) {
            if (node->data == GADDR(l)) {
                HSD_LObjDeleteCurrent(l);
                break;
            }
        }
        /* HSD_LObjRef en línea */
        l->object.ref_count = (u16)(l->object.ref_count + 1);
        if (l->object.ref_count == HSD_OBJ_NOREF) __assert(lbl_80219AD4, 0x5D, lbl_80219AE0);
        /* pp: dirección del enlace (la cabeza o el next de un nodo, en +0) */
        for (pp = GADDR(&lbl_80277954); DP(gu32, pp)->v != 0; pp = DP(gu32, pp)->v) {
            HSD_LObj* o;

            prio = (u8)l->priority;
            o = DP(HSD_LObj, DP(HSD_SList, DP(gu32, pp)->v)->data);
            if (o == NULL) __assert(lbl_80276C9C, 0x163, lbl_80276CA4);
            if ((u8)o->priority > prio) break;
        }
        DP(gu32, pp)->v = GADDR(HSD_SListPrepend(DP(HSD_SList, DP(gu32, pp)->v), l));
    }
}

/* quitarla de las activas (los 9 huecos) */
static void lobj_clear_active(HSD_LObj* lobj) {
    s32 i;

    for (i = 0; i < 9; i++)
        if (ACTIVE(i) == GADDR(lobj)) ACTIVE(i) = 0;
}

void HSD_LObjDeleteCurrent(HSD_LObj* lobj) {
    u32 pp;

    if (lobj == NULL) return;
    for (pp = GADDR(&lbl_80277954); DP(gu32, pp)->v != 0; pp = DP(gu32, pp)->v) {
        HSD_SList* node = DP(HSD_SList, DP(gu32, pp)->v);

        if (node->data == GADDR(lobj)) {
            lobj_clear_active(lobj);
            DP(gu32, pp)->v = GADDR(HSD_SListRemove(node));
            lobj_obj_unref(lobj);
            return;
        }
    }
}

/* con NULL, vaciar la lista actual y las activas */
void HSD_LObjDeleteCurrentAll(void* p) {
    HSD_LObj* lobj = (HSD_LObj*)p;
    s32 i;

    if (lobj != NULL) {
        HSD_LObj* l;

        for (l = lobj; l != NULL; l = DP(HSD_LObj, l->next)) HSD_LObjDeleteCurrent(l);
        return;
    }
    for (i = 0; i < 9; i++) ACTIVE(i) = 0;
    lbl_80277958.v = 0;
    while (lbl_80277954.v != 0) {
        lobj_obj_unref(DP(void, DP(HSD_SList, lbl_80277954.v)->data));
        lbl_80277954.v = GADDR(HSD_SListRemove(DP(HSD_SList, lbl_80277954.v)));
    }
}

HSD_LObj* HSD_LObjGetCurrentByType(u32 type) {
    HSD_SList* node;
    u32 t = type & LOBJ_TYPE_MASK;

    for (node = DP(HSD_SList, lbl_80277954.v); node != NULL; node = DP(HSD_SList, node->next)) {
        HSD_LObj* l = DP(HSD_LObj, node->data);

        if ((l->flags & LOBJ_TYPE_MASK) == t) return l;
    }
    return NULL;
}

/* GXLightID (un bit) → índice 0-8. Otro valor: aserto, y el asm devuelve r31 sin inicializar (el r31 del llamador);
 * el port devuelve 0 */
s32 HSD_LightID2Index(s32 id) {
    switch (id) {
    case 0x001: return 0;
    case 0x002: return 1;
    case 0x004: return 2;
    case 0x008: return 3;
    case 0x010: return 4;
    case 0x020: return 5;
    case 0x040: return 6;
    case 0x080: return 7;
    case 0x100: return 8;
    default:
        __assert(lbl_80276C90, 0x4A8, lbl_80276C98);
        return 0;
    }
}

int HSD_Index2LightID(int i) {
    if ((u32)i > 8) return 0;
    return 1 << i;
}

void HSD_LObjRemoveAll(HSD_LObj* lobj) {
    while (lobj != NULL) {
        HSD_LObj* next = DP(HSD_LObj, lobj->next);

        HSD_LObjDeleteCurrent(lobj);
        lobj_obj_unref(lobj);
        lobj = next;
    }
}

void HSD_LObjSetColor(HSD_LObj* lobj, const GXColor* color) { lobj->color = *color; }

void HSD_LObjSetSpot(HSD_LObj* lobj, f32 cutoff, u32 spot_func) {
    if (lobj == NULL) return;
    lobj->u.spot.cutoff = cutoff;
    lobj->u.spot.spot_func = spot_func;
}

void HSD_LObjSetDistAttn(void* p, f32 ref_dist, f32 ref_br, int func) {
    HSD_LObj* lobj = (HSD_LObj*)p;

    if (lobj == NULL) return;
    lobj->u.spot.ref_dist = ref_dist;
    lobj->u.spot.ref_br = ref_br;
    lobj->u.spot.dist_func = (u32)func;
}

void HSD_LObjSetPosition(void* p, HSD_Vec3* pos) {
    HSD_LObj* lobj = (HSD_LObj*)p;

    if (lobj == NULL) __assert(lbl_80276C90, 0x56F, lbl_80276CA4);
    if (lobj->position == 0) {
        DP_SET(lobj->position, HSD_WObjAlloc());
        if (lobj->position == 0) __assert(lbl_80276C90, 0x572, lbl_80219B2C);
    }
    HSD_WObjSetPosition(DP(void, lobj->position), pos);
}

s32 HSD_LObjGetPosition(HSD_LObj* lobj, void* pos) {
    if (lobj == NULL || lobj->position == 0) return 0;
    HSD_WObjGetPosition(DP(void, lobj->position), pos);
    return 1;
}

void HSD_LObjSetInterest(HSD_LObj* lobj, HSD_Vec3* at) {
    if (lobj == NULL) __assert(lbl_80276C90, 0x593, lbl_80276CA4);
    if (lobj->interest == 0) {
        DP_SET(lobj->interest, HSD_WObjAlloc());
        if (lobj->interest == 0) __assert(lbl_80276C90, 0x596, lbl_80219B3C);
    }
    HSD_WObjSetPosition(DP(void, lobj->interest), at);
}

s32 HSD_LObjGetInterest(HSD_LObj* lobj, void* at) {
    if (lobj == NULL || lobj->interest == 0) return 0;
    HSD_WObjGetPosition(DP(void, lobj->interest), at);
    return 1;
}

HSD_LObj* HSD_LObjAlloc(void) {
    HSD_ClassInfo* info = lbl_80277950.v != 0 ? DP(HSD_ClassInfo, lbl_80277950.v) : &lbl_80219A58.parent;
    HSD_LObj* l = (HSD_LObj*)hsdNew(info);

    if (l == NULL) __assert(lbl_80276C90, 0x5DC, lbl_80276CAC);
    return l;
}

void* HSD_LObjGetPositionWObj(HSD_LObj* lobj) { return lobj != NULL ? DP(void, lobj->position) : NULL; }
void* HSD_LObjGetInterestWObj(HSD_LObj* lobj) { return lobj != NULL ? DP(void, lobj->interest) : NULL; }

/* cambiar el WObj de posición (+0x18) u objetivo (+0x1C) soltando el anterior */
static void lobj_replace_wobj(HSD_LObj* lobj, s32 interest, void* w) {
    gu32* slot = (gu32*)((u8*)lobj + (interest ? 0x1C : 0x18));

    lobj_obj_unref(DP(void, slot->v));
    DP_SET(slot->v, w);
}

/* método load: color, flags, WObj de posición/objetivo y parámetros (en crudo o foco + distancia) según el tipo */
s32 LObjLoad(HSD_LObj* lobj, HSD_LightDesc* desc) {
    void* w;

    lobj->color = desc->color;
    HSD_LObjSetFlags(lobj, desc->flags);
    switch (desc->flags & LOBJ_TYPE_MASK) {
    case LOBJ_AMBIENT:
        break;
    case LOBJ_INFINITE:
        w = HSD_WObjLoadDesc(DP(void, desc->position));
        if (lobj != NULL) lobj_replace_wobj(lobj, 0, w);
        break;
    case LOBJ_POINT:
        w = HSD_WObjLoadDesc(DP(void, desc->position));
        if (lobj != NULL) lobj_replace_wobj(lobj, 0, w);
        if (desc->attnflags & 1) {
            HSD_LightAttnDesc* a;
            f32 k0, k1, k2;

            if (lobj != NULL) lobj->flags |= LOBJ_RAW_PARAM;
            a = DP(HSD_LightAttnDesc, desc->u);
            k2 = a->k2, k1 = a->k1, k0 = a->k0;
            if (lobj != NULL) {
                lobj->u.attn.k0 = k0;
                lobj->u.attn.k1 = k1;
                lobj->u.attn.k2 = k2;
            }
        } else {
            HSD_LightPointDesc* pd = DP(HSD_LightPointDesc, desc->u);
            u32 dfn = pd->dist_func;
            f32 ref_br = pd->ref_br, ref_dist = pd->ref_dist;

            HSD_LObjSetDistAttn(lobj, ref_dist, ref_br, (int)dfn);
        }
        break;
    case LOBJ_SPOT:
        w = HSD_WObjLoadDesc(DP(void, desc->position));
        if (lobj != NULL) lobj_replace_wobj(lobj, 0, w);
        w = HSD_WObjLoadDesc(DP(void, desc->interest));
        if (lobj != NULL) lobj_replace_wobj(lobj, 1, w);
        if (desc->attnflags & 1) {
            HSD_LightAttnDesc* a;
            f32 a0, a1, a2, k0, k1, k2;

            if (lobj != NULL) lobj->flags |= LOBJ_RAW_PARAM;
            a = DP(HSD_LightAttnDesc, desc->u);
            k2 = a->k2, k1 = a->k1, k0 = a->k0, a2 = a->a2, a1 = a->a1, a0 = a->a0;
            if (lobj != NULL) {
                lobj->u.attn.a0 = a0;
                lobj->u.attn.a1 = a1;
                lobj->u.attn.a2 = a2;
            }
            if (lobj != NULL) {
                lobj->u.attn.k0 = k0;
                lobj->u.attn.k1 = k1;
                lobj->u.attn.k2 = k2;
            }
        } else {
            HSD_LightSpotDesc* sd = DP(HSD_LightSpotDesc, desc->u);
            u32 dfn = sd->dist_func;
            f32 ref_br = sd->ref_br, ref_dist = sd->ref_dist, cutoff;
            u32 sfn;

            HSD_LObjSetDistAttn(lobj, ref_dist, ref_br, (int)dfn);
            sd = DP(HSD_LightSpotDesc, desc->u);
            sfn = sd->spot_func;
            cutoff = sd->cutoff;
            HSD_LObjSetSpot(lobj, cutoff, sfn);
        }
        break;
    default:
        OSReport(lbl_80219B70);
        HSD_Panic(lbl_80276C90, 0x660, lbl_80276CB0);
        break;
    }
    return 0;
}

/* cadena de descriptores → cadena de LObj (clase del descriptor si existe; si no, la por defecto) */
void* HSD_LObjLoadDesc(void* p) {
    HSD_LightDesc* desc = (HSD_LightDesc*)p;
    gu32 top;
    gu32* slot = &top;

    while (desc != NULL) {
        HSD_ClassInfo* info = NULL;
        HSD_LObj* l;

        if (desc->class_name != 0) info = hsdSearchClassInfo(DP(char, desc->class_name));
        if (info == NULL) {
            DP_SET(slot->v, HSD_LObjAlloc());
        } else {
            DP_SET(slot->v, hsdNew(info));
            if (slot->v == 0) __assert(lbl_80276C90, 0x682, lbl_80276CB4);
        }
        l = DP(HSD_LObj, slot->v);
        GFNCALL(s32 (*)(HSD_LObj*, HSD_LightDesc*), DP(HSD_LObjInfo, l->object.class_info)->load)(l, desc);
        slot = (gu32*)((u8*)DP(HSD_LObj, slot->v) + 0xC);
        desc = DP(HSD_LightDesc, desc->next);
    }
    slot->v = 0;
    return DP(void, top.v);
}

void HSD_LObjAddAnimAll(HSD_LObj* lobj, HSD_LightAnim* anim) {
    HSD_LObj* l;
    HSD_LightAnim* a;

    if (lobj == NULL) return;
    for (l = lobj, a = anim; l != NULL; l = l != NULL ? DP(HSD_LObj, l->next) : NULL,
        a = a != NULL ? DP(HSD_LightAnim, a->next) : NULL) {
        if (l == NULL || a == NULL) continue;
        if (l->aobj != 0) HSD_AObjRemove(DP(void, l->aobj));
        DP_SET(l->aobj, HSD_AObjLoadDesc(DP(void, a->aobjdesc)));
        HSD_WObjAddAnim(HSD_LObjGetPositionWObj(l), DP(void, a->position_anim));
        HSD_WObjAddAnim(HSD_LObjGetInterestWObj(l), DP(void, a->interest_anim));
    }
}

void LObjRelease(HSD_LObj* lobj) {
    HSD_AObjRemove(DP(void, lobj->aobj));
    lobj_obj_unref(HSD_LObjGetPositionWObj(lobj));
    lobj_obj_unref(HSD_LObjGetInterestWObj(lobj));
    GFNCALL(void (*)(void*), PARENT()->release)(lobj);
}

void LObjAmnesia(HSD_ClassInfo* info) {
    if (GADDR(info) == lbl_80277950.v) lbl_80277950.v = 0;
    if (info == &lbl_80219A58.parent) lbl_80277954.v = 0;
    GFNCALL(void (*)(HSD_ClassInfo*), PARENT()->amnesia)(info);
}

void LObjInfoInit(void) {
    hsdInitClassInfo(&lbl_80219A58.parent, &lbl_8021ACA0, GP_RAW(char, GA_RAW(&lbl_80219A58) + 0x13C),
                     GP_RAW(char, GA_RAW(&lbl_80219A58) + 0x154), sizeof(HSD_LObjInfo), sizeof(HSD_LObj));
    lbl_80219A58.parent.release = GFNU(LObjRelease);
    lbl_80219A58.parent.amnesia = GFNU(LObjAmnesia);
    lbl_80219A58.load = GFNU(LObjLoad);
    lbl_80219A58.update = GFNU(LObjUpdateFunc);
}
#endif
