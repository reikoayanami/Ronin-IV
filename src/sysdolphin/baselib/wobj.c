/* RKO (27/09/26 15:34) — T5.38: sysdolphin/baselib/wobj.c (0x801C9B24-0x801CA3FC, G4NJDA; decomp propio desde el asm de GNT4): objetos de mundo de HSD (posición de ojo/objetivo de las cámaras, opcionalmente atada a un JObj). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void HSD_AObjInterpretAnim();
void HSD_AObjLoadDesc();
void HSD_AObjRemove();
void HSD_AObjReqAnim();
void HSD_JObjSetupMatrixSub();
void HSD_RObjAddAnimAll();
void HSD_RObjAnimAll();
void HSD_RObjLoadDesc();
void HSD_RObjRemoveAll();
void HSD_RObjReqAnimAll();
void HSD_RObjResolveRefsAll();
void PSMTXMultVec();
void __assert();
void hsdInitClassInfo();
void hsdNew();
void hsdSearchClassInfo();
extern u8 lbl_8021A9C0[];
extern u8 lbl_8021AA04[];
extern u8 lbl_8021AA10[];
extern u8 lbl_8021ACA0[];
extern u8 lbl_80276E58[7];
extern u8 lbl_80276E60[3];
extern u8 lbl_80276E64[5];
extern u8 lbl_80276E6C[7];
extern u8 lbl_80276E74[5];
extern u8 lbl_80277A18[8];
extern const gf64 lbl_8027C1E8;
extern const gf32 lbl_8027C1F0;
extern const gf64 lbl_8027C1F8;
extern const gf64 lbl_8027C200;
void splArcLengthPoint();
void HSD_WObjReqAnim();
void HSD_WObjAddAnim();
void WObjUpdateFunc();
void HSD_WObjInterpretAnim();
void WObjLoad();
void HSD_WObjInit();
void HSD_WObjLoadDesc();
void HSD_WObjSetPosition();
void HSD_WObjSetPositionX();
void HSD_WObjSetPositionY();
void HSD_WObjSetPositionZ();
void HSD_WObjGetPosition();
void HSD_WObjAlloc();
void WObjRelease();
void WObjAmnesia();
void WObjInfoInit();

asm void HSD_WObjReqAnim() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stfd f31, 0x18(r1)
    fmr f31, f1
    stw r31, 0x14(r1)
    mr. r31, r3
    beq lbl_801C9B58
    lwz r3, 0x18(r31)
    bl HSD_AObjReqAnim
    fmr f1, f31
    lwz r3, 0x1c(r31)
    bl HSD_RObjReqAnimAll
lbl_801C9B58:
    lwz r0, 0x24(r1)
    lfd f31, 0x18(r1)
    lwz r31, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_WObjAddAnim() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr. r30, r3
    beq lbl_801C9BC0
    cmplwi r31, 0x0
    beq lbl_801C9BC0
    lwz r3, 0x18(r30)
    cmplwi r3, 0x0
    beq lbl_801C9BA8
    bl HSD_AObjRemove
lbl_801C9BA8:
    lwz r3, 0x0(r31)
    bl HSD_AObjLoadDesc
    stw r3, 0x18(r30)
    lwz r3, 0x1c(r30)
    lwz r4, 0x4(r31)
    bl HSD_RObjAddAnimAll
lbl_801C9BC0:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void WObjUpdateFunc() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    mr. r31, r3
    stw r30, 0x28(r1)
    stw r29, 0x24(r1)
    mr r29, r5
    beq lbl_801C9D00
    cmpwi r4, 0x6
    beq lbl_801C9CEC
    bge lbl_801C9C18
    cmpwi r4, 0x4
    beq lbl_801C9C24
    bge lbl_801C9CE0
    b lbl_801C9D00
lbl_801C9C18:
    cmpwi r4, 0x8
    bge lbl_801C9D00
    b lbl_801C9CF8
lbl_801C9C24:
    lfs f1, 0x0(r29)
    lfd f0, lbl_8027C1E8(r2)
    fcmpo cr0, f1, f0
    bge lbl_801C9C3C
    lfs f0, lbl_8027C1F0(r2)
    stfs f0, 0x0(r29)
lbl_801C9C3C:
    lfd f1, lbl_8027C1F8(r2)
    lfs f0, 0x0(r29)
    fcmpo cr0, f1, f0
    bge lbl_801C9C54
    lfs f0, lbl_8027C200(r2)
    stfs f0, 0x0(r29)
lbl_801C9C54:
    lwz r0, 0x18(r31)
    cmplwi r0, 0x0
    bne lbl_801C9C74
    lis r4, lbl_8021AA04@ha
    la r3, lbl_80276E58(r13)
    addi r5, r4, lbl_8021AA04@l
    li r4, 0x98
    bl __assert
lbl_801C9C74:
    lwz r3, 0x18(r31)
    lwz r30, 0x18(r3)
    cmplwi r30, 0x0
    bne lbl_801C9C94
    la r3, lbl_80276E58(r13)
    li r4, 0x9a
    la r5, lbl_80276E60(r13)
    bl __assert
lbl_801C9C94:
    lwz r0, 0x18(r30)
    cmplwi r0, 0x0
    bne lbl_801C9CB4
    lis r4, lbl_8021AA10@ha
    la r3, lbl_80276E58(r13)
    addi r5, r4, lbl_8021AA10@l
    li r4, 0x9b
    bl __assert
lbl_801C9CB4:
    lwz r4, 0x18(r30)
    addi r3, r1, 0x8
    lfs f1, 0x0(r29)
    bl splArcLengthPoint
    mr r3, r31
    addi r4, r1, 0x8
    bl HSD_WObjSetPosition
    lwz r0, 0x8(r31)
    ori r0, r0, 0x1
    stw r0, 0x8(r31)
    b lbl_801C9D00
lbl_801C9CE0:
    lfs f1, 0x0(r29)
    bl HSD_WObjSetPositionX
    b lbl_801C9D00
lbl_801C9CEC:
    lfs f1, 0x0(r29)
    bl HSD_WObjSetPositionY
    b lbl_801C9D00
lbl_801C9CF8:
    lfs f1, 0x0(r29)
    bl HSD_WObjSetPositionZ
lbl_801C9D00:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void HSD_WObjInterpretAnim() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r3
    beq lbl_801C9D50
    lwz r5, 0x0(r31)
    mr r4, r31
    lwz r3, 0x18(r31)
    lwz r5, 0x40(r5)
    bl HSD_AObjInterpretAnim
    lwz r3, 0x1c(r31)
    bl HSD_RObjAnimAll
lbl_801C9D50:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void WObjLoad() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    addi r4, r31, 0x4
    stw r30, 0x8(r1)
    mr r30, r3
    bl HSD_WObjSetPosition
    lwz r3, 0x1c(r30)
    cmplwi r3, 0x0
    beq lbl_801C9D98
    bl HSD_RObjRemoveAll
lbl_801C9D98:
    lwz r3, 0x10(r31)
    bl HSD_RObjLoadDesc
    stw r3, 0x1c(r30)
    lwz r3, 0x1c(r30)
    lwz r4, 0x10(r31)
    bl HSD_RObjResolveRefsAll
    lwz r0, 0x14(r1)
    li r3, 0x0
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_WObjInit() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr. r30, r3
    beq lbl_801C9E28
    cmplwi r31, 0x0
    bne lbl_801C9DF8
    b lbl_801C9E28
lbl_801C9DF8:
    addi r4, r31, 0x4
    bl HSD_WObjSetPosition
    lwz r3, 0x1c(r30)
    cmplwi r3, 0x0
    beq lbl_801C9E10
    bl HSD_RObjRemoveAll
lbl_801C9E10:
    lwz r3, 0x10(r31)
    bl HSD_RObjLoadDesc
    stw r3, 0x1c(r30)
    lwz r3, 0x1c(r30)
    lwz r4, 0x10(r31)
    bl HSD_RObjResolveRefsAll
lbl_801C9E28:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_WObjLoadDesc() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr. r30, r3
    beq lbl_801C9EBC
    lwz r3, 0x0(r30)
    cmplwi r3, 0x0
    beq lbl_801C9E74
    bl hsdSearchClassInfo
    cmplwi r3, 0x0
    bne lbl_801C9E80
lbl_801C9E74:
    bl HSD_WObjAlloc
    mr r31, r3
    b lbl_801C9E9C
lbl_801C9E80:
    bl hsdNew
    mr. r31, r3
    bne lbl_801C9E9C
    la r3, lbl_80276E58(r13)
    li r4, 0x104
    la r5, lbl_80276E64(r13)
    bl __assert
lbl_801C9E9C:
    lwz r5, 0x0(r31)
    mr r3, r31
    mr r4, r30
    lwz r12, 0x3c(r5)
    mtctr r12
    bctrl
    mr r3, r31
    b lbl_801C9EC0
lbl_801C9EBC:
    li r3, 0x0
lbl_801C9EC0:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_WObjSetPosition() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    cmplwi r4, 0x0
    opword 0x40820008 /* bne +8: MWCC lo juntaría con el blr */
    blr
lbl_801C9EEC:
    lwz r5, 0x0(r4)
    lwz r0, 0x4(r4)
    stw r5, 0xc(r3)
    stw r0, 0x10(r3)
    lwz r0, 0x8(r4)
    stw r0, 0x14(r3)
    lwz r0, 0x8(r3)
    ori r0, r0, 0x2
    stw r0, 0x8(r3)
    lwz r0, 0x8(r3)
    clrrwi r0, r0, 1
    stw r0, 0x8(r3)
    blr
}

asm void HSD_WObjSetPositionX() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stfd f31, 0x18(r1)
    fmr f31, f1
    stw r31, 0x14(r1)
    stw r30, 0x10(r1)
    mr. r30, r3
    beq lbl_801C9FD8
    lwz r0, 0x8(r30)
    clrlwi. r0, r0, 31
    beq lbl_801C9FC8
    lwz r3, 0x18(r30)
    cmplwi r3, 0x0
    beq lbl_801C9FBC
    lwz r31, 0x18(r3)
    cmplwi r31, 0x0
    beq lbl_801C9FBC
    beq lbl_801C9FAC
    bne lbl_801C9F80
    la r3, lbl_80276E6C(r13)
    li r4, 0x25d
    la r5, lbl_80276E74(r13)
    bl __assert
lbl_801C9F80:
    lwz r4, 0x14(r31)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801C9F9C
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801C9F9C
    li r3, 0x1
lbl_801C9F9C:
    cmpwi r3, 0x0
    beq lbl_801C9FAC
    mr r3, r31
    bl HSD_JObjSetupMatrixSub
lbl_801C9FAC:
    addi r4, r30, 0xc
    addi r3, r31, 0x44
    mr r5, r4
    bl PSMTXMultVec
lbl_801C9FBC:
    lwz r0, 0x8(r30)
    clrrwi r0, r0, 1
    stw r0, 0x8(r30)
lbl_801C9FC8:
    stfs f31, 0xc(r30)
    lwz r0, 0x8(r30)
    ori r0, r0, 0x2
    stw r0, 0x8(r30)
lbl_801C9FD8:
    lwz r0, 0x24(r1)
    lfd f31, 0x18(r1)
    lwz r31, 0x14(r1)
    lwz r30, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_WObjSetPositionY() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stfd f31, 0x18(r1)
    fmr f31, f1
    stw r31, 0x14(r1)
    stw r30, 0x10(r1)
    mr. r30, r3
    beq lbl_801CA0AC
    lwz r0, 0x8(r30)
    clrlwi. r0, r0, 31
    beq lbl_801CA09C
    lwz r3, 0x18(r30)
    cmplwi r3, 0x0
    beq lbl_801CA090
    lwz r31, 0x18(r3)
    cmplwi r31, 0x0
    beq lbl_801CA090
    beq lbl_801CA080
    bne lbl_801CA054
    la r3, lbl_80276E6C(r13)
    li r4, 0x25d
    la r5, lbl_80276E74(r13)
    bl __assert
lbl_801CA054:
    lwz r4, 0x14(r31)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801CA070
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801CA070
    li r3, 0x1
lbl_801CA070:
    cmpwi r3, 0x0
    beq lbl_801CA080
    mr r3, r31
    bl HSD_JObjSetupMatrixSub
lbl_801CA080:
    addi r4, r30, 0xc
    addi r3, r31, 0x44
    mr r5, r4
    bl PSMTXMultVec
lbl_801CA090:
    lwz r0, 0x8(r30)
    clrrwi r0, r0, 1
    stw r0, 0x8(r30)
lbl_801CA09C:
    stfs f31, 0x10(r30)
    lwz r0, 0x8(r30)
    ori r0, r0, 0x2
    stw r0, 0x8(r30)
lbl_801CA0AC:
    lwz r0, 0x24(r1)
    lfd f31, 0x18(r1)
    lwz r31, 0x14(r1)
    lwz r30, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_WObjSetPositionZ() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stfd f31, 0x18(r1)
    fmr f31, f1
    stw r31, 0x14(r1)
    stw r30, 0x10(r1)
    mr. r30, r3
    beq lbl_801CA180
    lwz r0, 0x8(r30)
    clrlwi. r0, r0, 31
    beq lbl_801CA170
    lwz r3, 0x18(r30)
    cmplwi r3, 0x0
    beq lbl_801CA164
    lwz r31, 0x18(r3)
    cmplwi r31, 0x0
    beq lbl_801CA164
    beq lbl_801CA154
    bne lbl_801CA128
    la r3, lbl_80276E6C(r13)
    li r4, 0x25d
    la r5, lbl_80276E74(r13)
    bl __assert
lbl_801CA128:
    lwz r4, 0x14(r31)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801CA144
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801CA144
    li r3, 0x1
lbl_801CA144:
    cmpwi r3, 0x0
    beq lbl_801CA154
    mr r3, r31
    bl HSD_JObjSetupMatrixSub
lbl_801CA154:
    addi r4, r30, 0xc
    addi r3, r31, 0x44
    mr r5, r4
    bl PSMTXMultVec
lbl_801CA164:
    lwz r0, 0x8(r30)
    clrrwi r0, r0, 1
    stw r0, 0x8(r30)
lbl_801CA170:
    stfs f31, 0x14(r30)
    lwz r0, 0x8(r30)
    ori r0, r0, 0x2
    stw r0, 0x8(r30)
lbl_801CA180:
    lwz r0, 0x24(r1)
    lfd f31, 0x18(r1)
    lwz r31, 0x14(r1)
    lwz r30, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_WObjGetPosition() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    mr. r29, r3
    beq lbl_801CA268
    cmplwi r30, 0x0
    bne lbl_801CA1CC
    b lbl_801CA268
lbl_801CA1CC:
    lwz r0, 0x8(r29)
    clrlwi. r0, r0, 31
    beq lbl_801CA250
    lwz r3, 0x18(r29)
    cmplwi r3, 0x0
    beq lbl_801CA244
    lwz r31, 0x18(r3)
    cmplwi r31, 0x0
    beq lbl_801CA244
    beq lbl_801CA234
    bne lbl_801CA208
    la r3, lbl_80276E6C(r13)
    li r4, 0x25d
    la r5, lbl_80276E74(r13)
    bl __assert
lbl_801CA208:
    lwz r4, 0x14(r31)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801CA224
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801CA224
    li r3, 0x1
lbl_801CA224:
    cmpwi r3, 0x0
    beq lbl_801CA234
    mr r3, r31
    bl HSD_JObjSetupMatrixSub
lbl_801CA234:
    addi r4, r29, 0xc
    addi r3, r31, 0x44
    mr r5, r4
    bl PSMTXMultVec
lbl_801CA244:
    lwz r0, 0x8(r29)
    clrrwi r0, r0, 1
    stw r0, 0x8(r29)
lbl_801CA250:
    lwz r3, 0xc(r29)
    lwz r0, 0x10(r29)
    stw r3, 0x0(r30)
    stw r0, 0x4(r30)
    lwz r0, 0x14(r29)
    stw r0, 0x8(r30)
lbl_801CA268:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_WObjAlloc() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    lwz r3, lbl_80277A18(r13)
    cmplwi r3, 0x0
    beq lbl_801CA2A4
    b lbl_801CA2AC
lbl_801CA2A4:
    lis r3, lbl_8021A9C0@ha
    addi r3, r3, lbl_8021A9C0@l
lbl_801CA2AC:
    bl hsdNew
    mr. r31, r3
    bne lbl_801CA2C8
    la r3, lbl_80276E58(r13)
    li r4, 0x257
    la r5, lbl_80276E64(r13)
    bl __assert
lbl_801CA2C8:
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void WObjRelease() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r3, 0x1c(r3)
    bl HSD_RObjRemoveAll
    lwz r3, 0x18(r31)
    bl HSD_AObjRemove
    lis r4, lbl_8021A9C0@ha
    mr r3, r31
    addi r4, r4, lbl_8021A9C0@l
    lwz r4, 0x14(r4)
    lwz r12, 0x30(r4)
    mtctr r12
    bctrl
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void WObjAmnesia() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r0, lbl_80277A18(r13)
    cmplw r3, r0
    bne lbl_801CA354
    li r0, 0x0
    stw r0, lbl_80277A18(r13)
lbl_801CA354:
    lis r4, lbl_8021A9C0@ha
    addi r4, r4, lbl_8021A9C0@l
    lwz r4, 0x14(r4)
    lwz r12, 0x38(r4)
    mtctr r12
    bctrl
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void WObjInfoInit() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8021A9C0@ha
    lis r3, lbl_8021ACA0@ha
    stw r0, 0x14(r1)
    li r7, 0x44
    li r8, 0x20
    stw r31, 0xc(r1)
    addi r31, r4, lbl_8021A9C0@l
    addi r4, r3, lbl_8021ACA0@l
    addi r3, r31, 0x0
    addi r5, r31, 0x84
    addi r6, r31, 0x9c
    bl hsdInitClassInfo
    lis r6, WObjRelease@ha
    lis r5, WObjAmnesia@ha
    lis r4, WObjLoad@ha
    lis r3, WObjUpdateFunc@ha
    addi r7, r6, WObjRelease@l
    addi r6, r31, 0x0
    addi r5, r5, WObjAmnesia@l
    addi r4, r4, WObjLoad@l
    addi r0, r3, WObjUpdateFunc@l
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
/* RKO (27/09/26 15:37) — T5.38: C del port de la clase WObj, la posición y su lectura (atada a un JObj si +8 & 1). Carga desde
 * descriptor y animación (RObj/AObj) sin portar. */
#include "sysdolphin/class.h"
#include "sysdolphin/jobj.h"

typedef struct DISC_STRUCT HSD_WObj {
    u32 class_info;            /* 0x00 */
    u16 ref_count;             /* 0x04 */
    u16 ref_count_individual;  /* 0x06 */
    u32 flags;                 /* 0x08 1 = posición relativa a un JObj (sin resolver), 2 = sucia */
    f32 pos[3];                /* 0x0C */
    u32 aobj;                  /* 0x18 */
    u32 robj;                  /* 0x1C */
} HSD_WObj;
GMEM_ASSERT_SIZE(HSD_WObj, 0x20);

typedef struct DISC_STRUCT HSD_WObjInfo {
    HSD_ClassInfo parent;
    u32 load;                  /* 0x3C */
    u32 update;                /* 0x40 */
} HSD_WObjInfo;
GMEM_ASSERT_SIZE(HSD_WObjInfo, 0x44);

extern HSD_WObjInfo lbl_8021A9C0;   /* hsdWObj */
extern HSD_ClassInfo lbl_8021ACA0;  /* hsdObj */
extern gu32 lbl_80277A18;           /* clase por defecto */
extern char lbl_80276E58[], lbl_80276E64[];
void __assert(char* file, int line, char* expr);
void HSD_RObjRemoveAll(void* robj);
void HSD_JObjSetupMatrixSub(HSD_JObj* jobj);
void PSMTXMultVec(const f32* m, const void* src, void* dst);
void WObjRelease(HSD_WObj* w);
void WObjAmnesia(HSD_ClassInfo* info);
s32 WObjLoad(HSD_WObj* w, void* desc);
void WObjUpdateFunc(void* obj, u32 type, void* val);

void WObjInfoInit(void) {
    hsdInitClassInfo(&lbl_8021A9C0.parent, &lbl_8021ACA0, GP_RAW(char, GA_RAW(&lbl_8021A9C0) + 0x84),
                     GP_RAW(char, GA_RAW(&lbl_8021A9C0) + 0x9C), sizeof(HSD_WObjInfo), sizeof(HSD_WObj));
    lbl_8021A9C0.parent.release = GFNU(WObjRelease);
    lbl_8021A9C0.parent.amnesia = GFNU(WObjAmnesia);
    lbl_8021A9C0.load = GFNU(WObjLoad);
    lbl_8021A9C0.update = GFNU(WObjUpdateFunc);
}

HSD_WObj* HSD_WObjAlloc(void) {
    HSD_ClassInfo* info = lbl_80277A18.v != 0 ? DP(HSD_ClassInfo, lbl_80277A18.v) : &lbl_8021A9C0.parent;
    HSD_WObj* w = (HSD_WObj*)hsdNew(info);

    if (w == NULL) __assert(lbl_80276E58, 0x257, lbl_80276E64);
    return w;
}

void WObjRelease(HSD_WObj* w) {
    HSD_RObjRemoveAll(DP(void, w->robj));
    HSD_AObjRemove(DP(void, w->aobj));
    GFNCALL(void (*)(void*), DP(HSD_ClassInfo, lbl_8021A9C0.parent.parent)->release)(w);
}

void WObjAmnesia(HSD_ClassInfo* info) {
    if (GADDR(info) == lbl_80277A18.v) lbl_80277A18.v = 0;
    GFNCALL(void (*)(HSD_ClassInfo*), DP(HSD_ClassInfo, lbl_8021A9C0.parent.parent)->amnesia)(info);
}

void HSD_WObjSetPosition(HSD_WObj* w, const void* v) {
    const gf32* p = (const gf32*)v;

    if (w == NULL || p == NULL) return;
    w->pos[0] = p[0].v;
    w->pos[1] = p[1].v;
    w->pos[2] = p[2].v;
    w->flags |= 2;
    w->flags &= ~1u;
}

/* resolver la posición relativa al JObj de su AObj (una vez) */
static void wobj_resolve(HSD_WObj* w) {
    if (!(w->flags & 1)) return;
    if (w->aobj != 0) {
        u32 jo = ((gu32*)(DP(u8, w->aobj) + 0x18))->v;

        if (jo != 0) {
            HSD_JObj* j = DP(HSD_JObj, jo);
            u32 f = ((gu32*)((u8*)j + 0x14))->v;

            if (!(f & 0x800000) && (f & 0x40)) HSD_JObjSetupMatrixSub(j);
            PSMTXMultVec((f32*)((u8*)j + 0x44), w->pos, w->pos);
        }
    }
    w->flags &= ~1u;
}

void HSD_WObjSetPositionX(HSD_WObj* w, f32 x) {
    if (w == NULL) return;
    wobj_resolve(w);
    w->pos[0] = x;
    w->flags |= 2;
}

void HSD_WObjSetPositionY(HSD_WObj* w, f32 y) {
    if (w == NULL) return;
    wobj_resolve(w);
    w->pos[1] = y;
    w->flags |= 2;
}

void HSD_WObjSetPositionZ(HSD_WObj* w, f32 z) {
    if (w == NULL) return;
    wobj_resolve(w);
    w->pos[2] = z;
    w->flags |= 2;
}

void HSD_WObjGetPosition(HSD_WObj* w, void* v) {
    gf32* p = (gf32*)v;

    if (w == NULL || p == NULL) return;
    wobj_resolve(w);
    p[0].v = w->pos[0];
    p[1].v = w->pos[1];
    p[2].v = w->pos[2];
}

/* RKO (30/09/26 23:08) — T5.45: C del port de la animación del WObj (petición, carga del AObj y de las de sus RObj,
 * intérprete con WObjUpdateFunc: canal 4 = posición sobre el spline del JObj del AObj, 5-7 = X/Y/Z) y de la carga
 * desde descriptor (clase por nombre o la de por defecto, y el método load: posición + RObj). */
#include "sysdolphin/aobj.h"
#include "sysdolphin/robj.h"

typedef struct DISC_STRUCT HSD_WObjDesc {
    DISC_PTR(char) class_name; /* 0x00 */
    f32 pos[3];                /* 0x04 */
    DISC_PTR(void) robjdesc;   /* 0x10 */
    DISC_PTR(struct HSD_WObjDesc) next; /* 0x14 */
} HSD_WObjDesc;
GMEM_ASSERT_SIZE(HSD_WObjDesc, 0x18);

/* animación de un WObj en los .dat */
typedef struct DISC_STRUCT HSD_WObjAnim {
    DISC_PTR(HSD_AObjDesc) aobjdesc; /* 0x0 */
    DISC_PTR(void) robjanim;   /* 0x4 */
} HSD_WObjAnim;

extern gf64 lbl_8027C1E8;           /* 0.0 */
extern gf32 lbl_8027C1F0;           /* 0.0 */
extern gf64 lbl_8027C1F8;           /* 1.0 */
extern gf32 lbl_8027C200;           /* 1.0 */
extern char lbl_80276E60[], lbl_8021AA04[], lbl_8021AA10[];
void splArcLengthPoint(void* p, void* spline, f32 t);
void HSD_WObjReqAnim(HSD_WObj* w, f32 frame);
void HSD_WObjAddAnim(HSD_WObj* w, void* anim);
void HSD_WObjInterpretAnim(HSD_WObj* w);
void HSD_WObjInit(void* w, void* desc);
void* HSD_WObjLoadDesc(void* desc);

void HSD_WObjReqAnim(HSD_WObj* w, f32 frame) {
    if (w == NULL) return;
    HSD_AObjReqAnim(DP(HSD_AObj, w->aobj), frame);
    HSD_RObjReqAnimAll(DP(void, w->robj), frame);
}

void HSD_WObjAddAnim(HSD_WObj* w, void* p) {
    HSD_WObjAnim* anim = (HSD_WObjAnim*)p;

    if (w == NULL || anim == NULL) return;
    if (w->aobj != 0) HSD_AObjRemove(DP(void, w->aobj));
    DP_SET(w->aobj, HSD_AObjLoadDesc(DP(HSD_AObjDesc, anim->aobjdesc)));
    HSD_RObjAddAnimAll(DP(void, w->robj), DP(void, anim->robjanim));
}

void WObjUpdateFunc(void* obj, u32 type, void* p) {
    HSD_WObj* w = (HSD_WObj*)obj;
    gf32* val = (gf32*)p;

    if (w == NULL) return;
    switch ((s32)type) {
    case 4: {
        HSD_AObj* aobj;
        HSD_JObj* jobj;
        gf32 pos[3];

        /* parámetro del spline recortado a [0, 1] */
        if ((f64)val->v < lbl_8027C1E8.v) val->v = lbl_8027C1F0.v;
        if (lbl_8027C1F8.v < (f64)val->v) val->v = lbl_8027C200.v;
        if (w->aobj == 0) __assert(lbl_80276E58, 0x98, lbl_8021AA04);
        aobj = DP(HSD_AObj, w->aobj);
        jobj = DP(HSD_JObj, aobj->hsd_obj);
        if (jobj == NULL) __assert(lbl_80276E58, 0x9A, lbl_80276E60);
        if (jobj->u == 0) __assert(lbl_80276E58, 0x9B, lbl_8021AA10);
        /* splArcLengthPoint escribe las tres; a 0 para no leer pila sin inicializar si no lo hiciera (stub) */
        pos[0].v = pos[1].v = pos[2].v = 0.0f;
        splArcLengthPoint((void*)pos, DP(void, jobj->u), val->v);
        HSD_WObjSetPosition(w, (void*)pos);
        w->flags |= 1;
        break;
    }
    case 5:
        HSD_WObjSetPositionX(w, val->v);
        break;
    case 6:
        HSD_WObjSetPositionY(w, val->v);
        break;
    case 7:
        HSD_WObjSetPositionZ(w, val->v);
        break;
    default:
        break;
    }
}

void HSD_WObjInterpretAnim(HSD_WObj* w) {
    if (w == NULL) return;
    HSD_AObjInterpretAnim(DP(void, w->aobj), (void*)w, DP(HSD_WObjInfo, w->class_info)->update);
    HSD_RObjAnimAll(DP(void, w->robj));
}

s32 WObjLoad(HSD_WObj* w, void* p) {
    HSD_WObjDesc* desc = (HSD_WObjDesc*)p;

    HSD_WObjSetPosition(w, (const void*)((u8*)desc + 4));
    if (w->robj != 0) HSD_RObjRemoveAll(DP(void, w->robj));
    DP_SET(w->robj, HSD_RObjLoadDesc(DP(void, desc->robjdesc)));
    HSD_RObjResolveRefsAll(DP(void, w->robj), DP(void, desc->robjdesc));
    return 0;
}

void HSD_WObjInit(void* p, void* desc) {
    if (p == NULL || desc == NULL) return;
    WObjLoad((HSD_WObj*)p, desc);
}

void* HSD_WObjLoadDesc(void* p) {
    HSD_WObjDesc* desc = (HSD_WObjDesc*)p;
    HSD_ClassInfo* info;
    HSD_WObj* w;

    if (desc == NULL) return NULL;
    if (desc->class_name == 0 || (info = hsdSearchClassInfo(DP(char, desc->class_name))) == NULL) {
        w = HSD_WObjAlloc();
    } else {
        w = (HSD_WObj*)hsdNew(info);
        if (w == NULL) __assert(lbl_80276E58, 0x104, lbl_80276E64);
    }
    GFNCALL(s32 (*)(HSD_WObj*, void*), DP(HSD_WObjInfo, w->class_info)->load)(w, (void*)desc);
    return (void*)w;
}
#endif
