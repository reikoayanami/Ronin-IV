/* RKO (02/10/26 14:12) — T5.47: sysdolphin/baselib/tev2.c (0x801ABF8C-0x801ACC50, G4NJDA; decomp propio desde el asm de GNT4 — KAR no se copia): trozo de tev.c: canales de color e iluminación, generadores de coordenadas, etapas y registros TEV del estado de HSD, conversiones de índices GX e invalidación de la caché de estado. En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void GXSetChanAmbColor();
void GXSetChanCtrl();
void GXSetChanMatColor();
void GXSetNumChans();
void GXSetNumTevStages();
void GXSetNumTexGens();
void GXSetTevAlphaIn();
void GXSetTevAlphaOp();
void GXSetTevColorIn();
void GXSetTevColorOp();
void GXSetTevColorS10();
void GXSetTevKAlphaSel();
void GXSetTevKColorSel();
void GXSetTevOp();
void GXSetTevOrder();
void GXSetTevSwapMode();
void __assert();
extern u8 jumptable_80219250[];
extern u8 jumptable_80219290[];
extern u8 lbl_80219160[];
extern u8 lbl_80219190[];
extern u8 lbl_802192D0[];
extern u8 lbl_80276C48[6];
extern u8 lbl_80276C50[2];
extern u8 lbl_80277910[4];
extern u8 lbl_80277914[4];
extern u8 lbl_80277918[8];
extern u8 lbl_80277920[8];
extern u8 lbl_80277928[8];
void memcpy();
void HSD_SetupChannel();
void HSD_DisableChannelLighting();
void HSD_StateSetNumChans();
void HSD_SetupChannelAll();
void HSD_StateRegisterTexGen();
void HSD_StateSetNumTexGens();
void HSD_StateInitTev();
void HSD_StateGetNumTevStages();
void HSD_StateAssignTev();
void HSD_StateSetNumTevStages();
void HSD_SetupTevStage();
void HSD_SetupTevStageAll();
void HSD_Channel2Num();
void HSD_Index2TevStage();
void HSD_TevStage2Num();
void HSD_SetTevRegAll();
void HSD_TexCoordID2Num();
void _HSD_StateInvalidateColorChannel();
void _HSD_StateInvalidateTevStage();
void _HSD_StateInvalidateTevRegister();
void _HSD_StateInvalidateTexCoordGen();

asm void HSD_SetupChannel() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    stw r29, 0x24(r1)
    stw r28, 0x20(r1)
    mr. r28, r3
    beq lbl_801AC310
    lwz r3, 0x4(r28)
    cmpwi r3, 0xff
    bne lbl_801ABFC0
    b lbl_801AC310
lbl_801ABFC0:
    lbz r0, 0x14(r28)
    mr r29, r3
    clrlwi r30, r3, 30
    clrlwi r31, r3, 31
    cmplwi r0, 0x0
    beq lbl_801AC0E8
    lwz r0, 0x18(r28)
    cmpwi r0, 0x0
    bne lbl_801AC0E8
    slwi r4, r31, 2
    la r5, lbl_80277920(r13)
    lwzx r0, r5, r4
    cmpwi r0, 0x0
    beq lbl_801AC030
    li r0, 0x0
    addi r3, r31, 0x4
    stwx r0, r5, r4
    addi r4, r1, 0x14
    lwz r0, 0xc(r28)
    stw r0, 0x14(r1)
    bl GXSetChanAmbColor
    mulli r3, r31, 0x30
    lis r4, lbl_80219190@ha
    lwz r0, 0xc(r28)
    addi r4, r4, lbl_80219190@l
    add r3, r4, r3
    stw r0, 0xc(r3)
    b lbl_801AC0E8
lbl_801AC030:
    cmpwi r3, 0x4
    beq lbl_801AC040
    cmpwi r3, 0x5
    bne lbl_801AC068
lbl_801AC040:
    mulli r5, r31, 0x30
    lis r3, lbl_80219190@ha
    lwz r4, 0xc(r28)
    addi r0, r3, lbl_80219190@l
    add r3, r0, r5
    lwz r0, 0xc(r3)
    cmplw r4, r0
    beq lbl_801AC0E8
    stw r4, 0xc(r3)
    b lbl_801AC0D4
lbl_801AC068:
    cmpwi r3, 0x0
    beq lbl_801AC078
    cmpwi r3, 0x1
    bne lbl_801AC0AC
lbl_801AC078:
    mulli r4, r31, 0x30
    lis r3, lbl_80219190@ha
    lwz r5, 0xc(r28)
    addi r0, r3, lbl_80219190@l
    add r3, r0, r4
    addi r4, r3, 0xc
    lwz r3, 0xc(r3)
    xor r0, r5, r3
    clrrwi. r0, r0, 8
    beq lbl_801AC0E8
    rlwimi r5, r3, 0, 24, 31
    stw r5, 0x0(r4)
    b lbl_801AC0D4
lbl_801AC0AC:
    mulli r0, r31, 0x30
    lis r3, lbl_80219190@ha
    lbz r4, 0xf(r28)
    addi r3, r3, lbl_80219190@l
    add r3, r3, r0
    lbz r0, 0xf(r3)
    addi r3, r3, 0xf
    cmplw r4, r0
    beq lbl_801AC0E8
    stb r4, 0x0(r3)
lbl_801AC0D4:
    lwz r0, 0xc(r28)
    mr r3, r29
    addi r4, r1, 0x10
    stw r0, 0x10(r1)
    bl GXSetChanAmbColor
lbl_801AC0E8:
    lwz r0, 0x1c(r28)
    cmpwi r0, 0x0
    bne lbl_801AC1F8
    slwi r4, r31, 2
    la r5, lbl_80277918(r13)
    lwzx r0, r5, r4
    cmpwi r0, 0x0
    beq lbl_801AC140
    li r0, 0x0
    addi r3, r31, 0x4
    stwx r0, r5, r4
    addi r4, r1, 0xc
    lwz r0, 0x10(r28)
    stw r0, 0xc(r1)
    bl GXSetChanMatColor
    mulli r3, r31, 0x30
    lis r4, lbl_80219190@ha
    lwz r0, 0x10(r28)
    addi r4, r4, lbl_80219190@l
    add r3, r4, r3
    stw r0, 0x10(r3)
    b lbl_801AC1F8
lbl_801AC140:
    cmpwi r29, 0x4
    beq lbl_801AC150
    cmpwi r29, 0x5
    bne lbl_801AC178
lbl_801AC150:
    mulli r5, r31, 0x30
    lis r3, lbl_80219190@ha
    lwz r4, 0x10(r28)
    addi r0, r3, lbl_80219190@l
    add r3, r0, r5
    lwz r0, 0x10(r3)
    cmplw r4, r0
    beq lbl_801AC1F8
    stw r4, 0x10(r3)
    b lbl_801AC1E4
lbl_801AC178:
    cmpwi r29, 0x0
    beq lbl_801AC188
    cmpwi r29, 0x1
    bne lbl_801AC1BC
lbl_801AC188:
    mulli r4, r31, 0x30
    lis r3, lbl_80219190@ha
    lwz r5, 0x10(r28)
    addi r0, r3, lbl_80219190@l
    add r3, r0, r4
    addi r4, r3, 0x10
    lwz r3, 0x10(r3)
    xor r0, r5, r3
    clrrwi. r0, r0, 8
    beq lbl_801AC1F8
    rlwimi r5, r3, 0, 24, 31
    stw r5, 0x0(r4)
    b lbl_801AC1E4
lbl_801AC1BC:
    mulli r0, r31, 0x30
    lis r3, lbl_80219190@ha
    lbz r4, 0x13(r28)
    addi r3, r3, lbl_80219190@l
    add r3, r3, r0
    lbz r0, 0x13(r3)
    addi r3, r3, 0x13
    cmplw r4, r0
    beq lbl_801AC1F8
    stb r4, 0x0(r3)
lbl_801AC1E4:
    lwz r0, 0x10(r28)
    mr r3, r29
    addi r4, r1, 0x8
    stw r0, 0x8(r1)
    bl GXSetChanMatColor
lbl_801AC1F8:
    mulli r31, r30, 0x30
    lis r3, lbl_80219190@ha
    lbz r4, 0x14(r28)
    addi r3, r3, lbl_80219190@l
    add r30, r3, r31
    lbzu r0, 0x14(r30)
    cmplw r4, r0
    bne lbl_801AC26C
    add r5, r3, r31
    lwz r3, 0x18(r28)
    lwz r0, 0x18(r5)
    cmpw r3, r0
    bne lbl_801AC26C
    lwz r3, 0x1c(r28)
    lwz r0, 0x1c(r5)
    cmpw r3, r0
    bne lbl_801AC26C
    lwz r3, 0x20(r28)
    lwz r0, 0x20(r5)
    cmpw r3, r0
    bne lbl_801AC26C
    lwz r3, 0x24(r28)
    lwz r0, 0x24(r5)
    cmpw r3, r0
    bne lbl_801AC26C
    lwz r3, 0x28(r28)
    lwz r0, 0x28(r5)
    cmpw r3, r0
    beq lbl_801AC310
lbl_801AC26C:
    lwz r5, 0x18(r28)
    mr r3, r29
    lwz r6, 0x1c(r28)
    lwz r7, 0x20(r28)
    lwz r8, 0x24(r28)
    lwz r9, 0x28(r28)
    bl GXSetChanCtrl
    lbz r4, 0x14(r28)
    lis r3, lbl_80219190@ha
    addi r0, r3, lbl_80219190@l
    cmpwi r29, 0x4
    stb r4, 0x0(r30)
    add r3, r0, r31
    lwz r0, 0x18(r28)
    stw r0, 0x18(r3)
    lwz r0, 0x1c(r28)
    stw r0, 0x1c(r3)
    lwz r0, 0x20(r28)
    stw r0, 0x20(r3)
    lwz r0, 0x24(r28)
    stw r0, 0x24(r3)
    lwz r0, 0x28(r28)
    stw r0, 0x28(r3)
    beq lbl_801AC2D4
    cmpwi r29, 0x5
    bne lbl_801AC310
lbl_801AC2D4:
    lis r3, lbl_80219190@ha
    lbz r4, 0x14(r28)
    addi r0, r3, lbl_80219190@l
    add r3, r0, r31
    stb r4, 0x74(r3)
    lwz r0, 0x18(r28)
    stw r0, 0x78(r3)
    lwz r0, 0x1c(r28)
    stw r0, 0x7c(r3)
    lwz r0, 0x20(r28)
    stw r0, 0x80(r3)
    lwz r0, 0x24(r28)
    stw r0, 0x84(r3)
    lwz r0, 0x28(r28)
    stw r0, 0x88(r3)
lbl_801AC310:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    lwz r28, 0x20(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void HSD_DisableChannelLighting() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r3, 0x6
    stw r0, 0x14(r1)
    clrlwi r0, r3, 30
    bge lbl_801AC3D0
    cmpwi r3, 0x4
    bge lbl_801AC354
    b lbl_801AC3D0
lbl_801AC354:
    mulli r6, r0, 0x30
    lis r4, lbl_80219190@ha
    addi r4, r4, lbl_80219190@l
    add r8, r4, r6
    lbzu r0, 0x14(r8)
    cmplwi r0, 0x0
    bne lbl_801AC380
    add r4, r4, r6
    lbz r0, 0x74(r4)
    cmplwi r0, 0x0
    beq lbl_801AC418
lbl_801AC380:
    lis r4, lbl_80219190@ha
    li r5, 0x0
    addi r0, r4, lbl_80219190@l
    li r7, 0x0
    add r10, r0, r6
    li r4, 0x0
    stb r5, 0x74(r10)
    stb r5, 0x0(r8)
    stw r5, 0x80(r10)
    stw r5, 0x20(r10)
    lwz r5, 0x18(r10)
    lwz r6, 0x1c(r10)
    lwz r8, 0x24(r10)
    lwz r9, 0x28(r10)
    stw r5, 0x78(r10)
    stw r6, 0x7c(r10)
    stw r8, 0x84(r10)
    stw r9, 0x88(r10)
    bl GXSetChanCtrl
    b lbl_801AC418
lbl_801AC3D0:
    mulli r6, r0, 0x30
    lis r4, lbl_80219190@ha
    addi r4, r4, lbl_80219190@l
    add r5, r4, r6
    lbzu r0, 0x14(r5)
    cmplwi r0, 0x0
    beq lbl_801AC418
    li r0, 0x0
    add r9, r4, r6
    stb r0, 0x0(r5)
    li r4, 0x0
    li r7, 0x0
    stw r0, 0x20(r9)
    lwz r5, 0x18(r9)
    lwz r6, 0x1c(r9)
    lwz r8, 0x24(r9)
    lwz r9, 0x28(r9)
    bl GXSetChanCtrl
lbl_801AC418:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_StateSetNumChans() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r0, lbl_80277914(r13)
    cmpw r0, r31
    beq lbl_801AC454
    clrlwi r3, r31, 24
    bl GXSetNumChans
    stw r31, lbl_80277914(r13)
lbl_801AC454:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_SetupChannelAll() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    li r31, 0x0
    stw r30, 0x8(r1)
    mr r30, r3
    b lbl_801AC4A8
lbl_801AC488:
    lwz r3, 0x4(r30)
    bl HSD_Channel2Num
    cmpw r3, r31
    ble lbl_801AC49C
    mr r31, r3
lbl_801AC49C:
    mr r3, r30
    bl HSD_SetupChannel
    lwz r30, 0x0(r30)
lbl_801AC4A8:
    cmplwi r30, 0x0
    bne lbl_801AC488
    lwz r0, lbl_80277914(r13)
    clrlwi r31, r31, 24
    cmpw r0, r31
    beq lbl_801AC4CC
    mr r3, r31
    bl GXSetNumChans
    stw r31, lbl_80277914(r13)
lbl_801AC4CC:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_StateRegisterTexGen() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl HSD_TexCoordID2Num
    lwz r0, lbl_80277910(r13)
    cmpw r3, r0
    ble lbl_801AC504
    stw r3, lbl_80277910(r13)
lbl_801AC504:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_StateSetNumTexGens() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r0, lbl_80277910(r13)
    clrlwi r3, r0, 24
    bl GXSetNumTexGens
    li r0, 0x0
    stw r0, lbl_80277910(r13)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_StateInitTev() {
    nofralloc
    li r0, 0x0
    stw r0, lbl_80277928(r13)
    blr
}

asm void HSD_StateGetNumTevStages() {
    nofralloc
    lwz r3, lbl_80277928(r13)
    blr
}

asm void HSD_StateAssignTev() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r3, lbl_80277928(r13)
    addi r0, r3, 0x1
    stw r0, lbl_80277928(r13)
    bl HSD_Index2TevStage
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_StateSetNumTevStages() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r0, lbl_80277928(r13)
    clrlwi r3, r0, 24
    bl GXSetNumTevStages
    li r0, 0x0
    stw r0, lbl_80277928(r13)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_SetupTevStage() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r3, 0x8(r3)
    lwz r4, 0xc(r31)
    lwz r5, 0x10(r31)
    lwz r6, 0x14(r31)
    bl GXSetTevOrder
    lwz r0, 0x4(r31)
    cmplwi r0, 0x0
    bne lbl_801AC608
    lwz r3, 0x8(r31)
    lwz r4, 0x18(r31)
    bl GXSetTevOp
    lwz r3, 0x8(r31)
    li r4, 0x0
    li r5, 0x0
    bl GXSetTevSwapMode
    b lbl_801AC698
lbl_801AC608:
    lwz r3, 0x8(r31)
    lwz r4, 0x18(r31)
    lwz r5, 0x30(r31)
    lwz r6, 0x2c(r31)
    lbz r7, 0x34(r31)
    lwz r8, 0x38(r31)
    bl GXSetTevColorOp
    lwz r3, 0x8(r31)
    lwz r4, 0x1c(r31)
    lwz r5, 0x20(r31)
    lwz r6, 0x24(r31)
    lwz r7, 0x28(r31)
    bl GXSetTevColorIn
    lwz r3, 0x8(r31)
    lwz r4, 0x3c(r31)
    lwz r5, 0x54(r31)
    lwz r6, 0x50(r31)
    lbz r7, 0x58(r31)
    lwz r8, 0x5c(r31)
    bl GXSetTevAlphaOp
    lwz r3, 0x8(r31)
    lwz r4, 0x40(r31)
    lwz r5, 0x44(r31)
    lwz r6, 0x48(r31)
    lwz r7, 0x4c(r31)
    bl GXSetTevAlphaIn
    lwz r3, 0x8(r31)
    lwz r4, 0x64(r31)
    lwz r5, 0x68(r31)
    bl GXSetTevSwapMode
    lwz r3, 0x8(r31)
    lwz r4, 0x6c(r31)
    bl GXSetTevKColorSel
    lwz r3, 0x8(r31)
    lwz r4, 0x70(r31)
    bl GXSetTevKAlphaSel
lbl_801AC698:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_SetupTevStageAll() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    li r31, 0x0
    stw r30, 0x8(r1)
    mr r30, r3
    b lbl_801AC7B4
lbl_801AC6CC:
    lwz r3, 0x8(r30)
    bl HSD_TevStage2Num
    cmpw r3, r31
    ble lbl_801AC6E0
    mr r31, r3
lbl_801AC6E0:
    lwz r3, 0x8(r30)
    lwz r4, 0xc(r30)
    lwz r5, 0x10(r30)
    lwz r6, 0x14(r30)
    bl GXSetTevOrder
    lwz r0, 0x4(r30)
    cmplwi r0, 0x0
    bne lbl_801AC720
    lwz r3, 0x8(r30)
    lwz r4, 0x18(r30)
    bl GXSetTevOp
    lwz r3, 0x8(r30)
    li r4, 0x0
    li r5, 0x0
    bl GXSetTevSwapMode
    b lbl_801AC7B0
lbl_801AC720:
    lwz r3, 0x8(r30)
    lwz r4, 0x18(r30)
    lwz r5, 0x30(r30)
    lwz r6, 0x2c(r30)
    lbz r7, 0x34(r30)
    lwz r8, 0x38(r30)
    bl GXSetTevColorOp
    lwz r3, 0x8(r30)
    lwz r4, 0x1c(r30)
    lwz r5, 0x20(r30)
    lwz r6, 0x24(r30)
    lwz r7, 0x28(r30)
    bl GXSetTevColorIn
    lwz r3, 0x8(r30)
    lwz r4, 0x3c(r30)
    lwz r5, 0x54(r30)
    lwz r6, 0x50(r30)
    lbz r7, 0x58(r30)
    lwz r8, 0x5c(r30)
    bl GXSetTevAlphaOp
    lwz r3, 0x8(r30)
    lwz r4, 0x40(r30)
    lwz r5, 0x44(r30)
    lwz r6, 0x48(r30)
    lwz r7, 0x4c(r30)
    bl GXSetTevAlphaIn
    lwz r3, 0x8(r30)
    lwz r4, 0x64(r30)
    lwz r5, 0x68(r30)
    bl GXSetTevSwapMode
    lwz r3, 0x8(r30)
    lwz r4, 0x6c(r30)
    bl GXSetTevKColorSel
    lwz r3, 0x8(r30)
    lwz r4, 0x70(r30)
    bl GXSetTevKAlphaSel
lbl_801AC7B0:
    lwz r30, 0x0(r30)
lbl_801AC7B4:
    cmplwi r30, 0x0
    bne lbl_801AC6CC
    stw r31, lbl_80277928(r13)
    clrlwi r3, r31, 24
    bl GXSetNumTevStages
    li r0, 0x0
    stw r0, lbl_80277928(r13)
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_Channel2Num() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r3, 0x4
    stw r0, 0x14(r1)
    beq lbl_801AC85C
    bge lbl_801AC824
    cmpwi r3, 0x1
    beq lbl_801AC844
    bge lbl_801AC818
    cmpwi r3, 0x0
    bge lbl_801AC83C
    b lbl_801AC874
lbl_801AC818:
    cmpwi r3, 0x3
    bge lbl_801AC854
    b lbl_801AC84C
lbl_801AC824:
    cmpwi r3, 0xff
    beq lbl_801AC86C
    bge lbl_801AC874
    cmpwi r3, 0x6
    bge lbl_801AC874
    b lbl_801AC864
lbl_801AC83C:
    li r3, 0x1
    b lbl_801AC888
lbl_801AC844:
    li r3, 0x2
    b lbl_801AC888
lbl_801AC84C:
    li r3, 0x1
    b lbl_801AC888
lbl_801AC854:
    li r3, 0x2
    b lbl_801AC888
lbl_801AC85C:
    li r3, 0x1
    b lbl_801AC888
lbl_801AC864:
    li r3, 0x2
    b lbl_801AC888
lbl_801AC86C:
    li r3, 0x0
    b lbl_801AC888
lbl_801AC874:
    la r3, lbl_80276C48(r13)
    li r4, 0x2d2
    la r5, lbl_80276C50(r13)
    bl __assert
    li r3, 0x0
lbl_801AC888:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_Index2TevStage() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0xf
    stw r0, 0x14(r1)
    bgt lbl_801AC944
    lis r4, jumptable_80219250@ha
    slwi r0, r3, 2
    addi r3, r4, jumptable_80219250@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r3, 0x0
    b lbl_801AC958
    li r3, 0x1
    b lbl_801AC958
    li r3, 0x2
    b lbl_801AC958
    li r3, 0x3
    b lbl_801AC958
    li r3, 0x4
    b lbl_801AC958
    li r3, 0x5
    b lbl_801AC958
    li r3, 0x6
    b lbl_801AC958
    li r3, 0x7
    b lbl_801AC958
    li r3, 0x8
    b lbl_801AC958
    li r3, 0x9
    b lbl_801AC958
    li r3, 0xa
    b lbl_801AC958
    li r3, 0xb
    b lbl_801AC958
    li r3, 0xc
    b lbl_801AC958
    li r3, 0xd
    b lbl_801AC958
    li r3, 0xe
    b lbl_801AC958
    li r3, 0xf
    b lbl_801AC958
lbl_801AC944:
    la r3, lbl_80276C48(r13)
    li r4, 0x307
    la r5, lbl_80276C50(r13)
    bl __assert
    li r3, 0xf
lbl_801AC958:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_TevStage2Num() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0xf
    stw r0, 0x14(r1)
    bgt lbl_801ACA14
    lis r4, jumptable_80219290@ha
    slwi r0, r3, 2
    addi r3, r4, jumptable_80219290@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r3, 0x1
    b lbl_801ACA28
    li r3, 0x2
    b lbl_801ACA28
    li r3, 0x3
    b lbl_801ACA28
    li r3, 0x4
    b lbl_801ACA28
    li r3, 0x5
    b lbl_801ACA28
    li r3, 0x6
    b lbl_801ACA28
    li r3, 0x7
    b lbl_801ACA28
    li r3, 0x8
    b lbl_801ACA28
    li r3, 0x9
    b lbl_801ACA28
    li r3, 0xa
    b lbl_801ACA28
    li r3, 0xb
    b lbl_801ACA28
    li r3, 0xc
    b lbl_801ACA28
    li r3, 0xd
    b lbl_801ACA28
    li r3, 0xe
    b lbl_801ACA28
    li r3, 0xf
    b lbl_801ACA28
    li r3, 0x10
    b lbl_801ACA28
lbl_801ACA14:
    la r3, lbl_80276C48(r13)
    li r4, 0x35b
    la r5, lbl_80276C50(r13)
    bl __assert
    li r3, 0x0
lbl_801ACA28:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_SetTevRegAll() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_80219160@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    addi r31, r3, lbl_80219160@l
    stw r30, 0x18(r1)
    li r30, 0x0
lbl_801ACA58:
    lwz r0, 0x8(r31)
    cmpwi r0, 0x0
    beq lbl_801ACAD0
    lwz r3, 0x0(r31)
    cmpwi r30, 0x2
    lwz r0, 0x4(r31)
    stw r3, 0x8(r1)
    stw r0, 0xc(r1)
    beq lbl_801ACAAC
    bge lbl_801ACA90
    cmpwi r30, 0x0
    beq lbl_801ACA9C
    bge lbl_801ACAA4
    b lbl_801ACABC
lbl_801ACA90:
    cmpwi r30, 0x4
    bge lbl_801ACABC
    b lbl_801ACAB4
lbl_801ACA9C:
    li r3, 0x1
    b lbl_801ACAC0
lbl_801ACAA4:
    li r3, 0x2
    b lbl_801ACAC0
lbl_801ACAAC:
    li r3, 0x3
    b lbl_801ACAC0
lbl_801ACAB4:
    li r3, 0x0
    b lbl_801ACAC0
lbl_801ACABC:
    li r3, 0x1
lbl_801ACAC0:
    addi r4, r1, 0x8
    bl GXSetTevColorS10
    li r0, 0x0
    stw r0, 0x8(r31)
lbl_801ACAD0:
    addi r30, r30, 0x1
    addi r31, r31, 0xc
    cmplwi r30, 0x4
    blt lbl_801ACA58
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_TexCoordID2Num() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r3, 0x5
    stw r0, 0x14(r1)
    beq lbl_801ACB7C
    bge lbl_801ACB38
    cmpwi r3, 0x2
    beq lbl_801ACB64
    bge lbl_801ACB2C
    cmpwi r3, 0x0
    beq lbl_801ACB54
    bge lbl_801ACB5C
    b lbl_801ACB9C
lbl_801ACB2C:
    cmpwi r3, 0x4
    bge lbl_801ACB74
    b lbl_801ACB6C
lbl_801ACB38:
    cmpwi r3, 0xff
    beq lbl_801ACB94
    bge lbl_801ACB9C
    cmpwi r3, 0x7
    beq lbl_801ACB8C
    bge lbl_801ACB9C
    b lbl_801ACB84
lbl_801ACB54:
    li r3, 0x1
    b lbl_801ACBB0
lbl_801ACB5C:
    li r3, 0x2
    b lbl_801ACBB0
lbl_801ACB64:
    li r3, 0x3
    b lbl_801ACBB0
lbl_801ACB6C:
    li r3, 0x4
    b lbl_801ACBB0
lbl_801ACB74:
    li r3, 0x5
    b lbl_801ACBB0
lbl_801ACB7C:
    li r3, 0x6
    b lbl_801ACBB0
lbl_801ACB84:
    li r3, 0x7
    b lbl_801ACBB0
lbl_801ACB8C:
    li r3, 0x8
    b lbl_801ACBB0
lbl_801ACB94:
    li r3, 0x0
    b lbl_801ACBB0
lbl_801ACB9C:
    la r3, lbl_80276C48(r13)
    li r4, 0x434
    la r5, lbl_80276C50(r13)
    bl __assert
    li r3, 0x0
lbl_801ACBB0:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void _HSD_StateInvalidateColorChannel() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_80219190@ha
    lis r4, lbl_802192D0@ha
    stw r0, 0x14(r1)
    addi r3, r3, lbl_80219190@l
    li r5, 0xc0
    addi r4, r4, lbl_802192D0@l
    bl memcpy
    li r5, 0x1
    la r4, lbl_80277920(r13)
    la r3, lbl_80277918(r13)
    li r0, -0x1
    stw r5, lbl_80277920(r13)
    stw r5, 0x4(r4)
    stw r5, lbl_80277918(r13)
    stw r5, 0x4(r3)
    stw r0, lbl_80277914(r13)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void _HSD_StateInvalidateTevStage() {
    nofralloc
    li r0, 0x0
    stw r0, lbl_80277928(r13)
    blr
}

asm void _HSD_StateInvalidateTevRegister() {
    nofralloc
    lis r3, lbl_80219160@ha
    li r0, 0x0
    addi r3, r3, lbl_80219160@l
    stw r0, 0x8(r3)
    stw r0, 0x14(r3)
    stw r0, 0x20(r3)
    stw r0, 0x2c(r3)
    blr
}

asm void _HSD_StateInvalidateTexCoordGen() {
    nofralloc
    li r0, 0x0
    stw r0, lbl_80277910(r13)
    blr
}

#else
/* RKO (02/10/26 14:23) — T5.47: C del port de la caché de estado de TEV de HSD (trozo de tev.c): canales de color
 * (lbl_80219190: 4 HSD_Chan de estado indexados por GXChannelID & 3; colores ambiente/material con validez por canal
 * en lbl_80277920/lbl_80277918), nº de canales (lbl_80277914), generadores de coordenadas (máximo en lbl_80277910),
 * etapas TEV (contador en lbl_80277928), registros TEV (lbl_80219160: 4 × {GXColorS10, válido}), conversiones de
 * índices GX y las invalidaciones que pide HSD_StateInvalidate. Las escrituras en GX son shims del port (render en F7);
 * lo que vive en RAM de consola es fiel al asm. */
#include "sysdolphin/texp.h"
#include "sysdolphin/initialize.h" /* GXColor */

extern u8 lbl_80219160[];      /* registros TEV: 4 × {GXColorS10 (8 B), s32 válido} */
extern u8 lbl_80219190[];      /* HSD_Chan[4] de estado: COLOR0, COLOR1, ALPHA0, ALPHA1 */
extern u8 lbl_802192D0[];      /* HSD_Chan[4] de estado inicial (invalidar) */
extern char lbl_80276C48[];    /* "tev.c" */
extern char lbl_80276C50[];    /* "0" */
extern gs32 lbl_80277910;      /* nº de generadores de coordenadas registrados */
extern gs32 lbl_80277914;      /* nº de canales de color fijado en GX (-1 = desconocido) */
extern gs32 lbl_80277918[2];   /* color material de COLOR0A0/COLOR1A1 sin validar */
extern gs32 lbl_80277920[2];   /* color ambiente de COLOR0A0/COLOR1A1 sin validar */
extern gs32 lbl_80277928;      /* nº de etapas TEV asignadas */

void __assert(char* file, int line, char* cond);
void GXSetChanAmbColor(s32 chan, GXColor color);
void GXSetChanMatColor(s32 chan, GXColor color);
void GXSetChanCtrl(s32 chan, u8 enable, s32 amb_src, s32 mat_src, u32 light_mask, s32 diff_fn, s32 attn_fn);
void GXSetNumChans(u8 n);
void GXSetNumTexGens(u8 n);
void GXSetNumTevStages(u8 n);
void GXSetTevOrder(u32 stage, u32 coord, u32 map, u32 color);
void GXSetTevOp(u32 stage, u32 mode);
void GXSetTevSwapMode(u32 stage, u32 ras_sel, u32 tex_sel);
void GXSetTevColorOp(u32 stage, u32 op, u32 bias, u32 scale, u8 clamp, u32 out_reg);
void GXSetTevColorIn(u32 stage, u32 a, u32 b, u32 c, u32 d);
void GXSetTevAlphaOp(u32 stage, u32 op, u32 bias, u32 scale, u8 clamp, u32 out_reg);
void GXSetTevAlphaIn(u32 stage, u32 a, u32 b, u32 c, u32 d);
void GXSetTevKColorSel(u32 stage, u32 sel);
void GXSetTevKAlphaSel(u32 stage, u32 sel);
/* GXColorS10 (8 B) por valor: MWCC pasa un puntero a la copia; el port lo declara así hasta que exista el shim */
void GXSetTevColorS10(u32 id, const void* color);

#define CHST(i)    ((HSD_Chan*)(lbl_80219190 + (i) * 0x30))
#define COLW(p)    (((gu32*)(p))->v)

static GXColor chan_color(const u8* p) {
    GXColor c;

    memcpy(&c, p, 4);
    return c;
}

/* fija en GX lo que cambie del canal frente a la caché: ambiente (si hay luz y su fuente es el registro), material
 * (fuente registro) y el control del canal; los colores van por COLOR0A0/COLOR1A1 (chan & 1) */
void HSD_SetupChannel(HSD_Chan* ch) {
    s32 chan, idx, num;
    HSD_Chan* st;

    if (ch == NULL || ch->chan == 0xFF) return;
    chan = ch->chan;
    idx = chan & 3;
    num = chan & 1;
    st = CHST(num);
    if (ch->enable != 0 && ch->amb_src == 0) {
        if (lbl_80277920[num].v != 0) {
            lbl_80277920[num].v = 0;
            GXSetChanAmbColor(num + 4, chan_color(ch->amb_color));
            COLW(st->amb_color) = COLW(ch->amb_color);
        } else if (chan == 4 || chan == 5) {
            if (COLW(ch->amb_color) != COLW(st->amb_color)) {
                COLW(st->amb_color) = COLW(ch->amb_color);
                GXSetChanAmbColor(chan, chan_color(ch->amb_color));
            }
        } else if (chan == 0 || chan == 1) {
            u32 c = COLW(ch->amb_color), s = COLW(st->amb_color);

            if ((c ^ s) & 0xFFFFFF00u) {
                COLW(st->amb_color) = (c & 0xFFFFFF00u) | (s & 0xFF);
                GXSetChanAmbColor(chan, chan_color(ch->amb_color));
            }
        } else if (ch->amb_color[3] != st->amb_color[3]) {
            st->amb_color[3] = ch->amb_color[3];
            GXSetChanAmbColor(chan, chan_color(ch->amb_color));
        }
    }
    if (ch->mat_src == 0) {
        if (lbl_80277918[num].v != 0) {
            lbl_80277918[num].v = 0;
            GXSetChanMatColor(num + 4, chan_color(ch->mat_color));
            COLW(st->mat_color) = COLW(ch->mat_color);
        } else if (chan == 4 || chan == 5) {
            if (COLW(ch->mat_color) != COLW(st->mat_color)) {
                COLW(st->mat_color) = COLW(ch->mat_color);
                GXSetChanMatColor(chan, chan_color(ch->mat_color));
            }
        } else if (chan == 0 || chan == 1) {
            u32 c = COLW(ch->mat_color), s = COLW(st->mat_color);

            if ((c ^ s) & 0xFFFFFF00u) {
                COLW(st->mat_color) = (c & 0xFFFFFF00u) | (s & 0xFF);
                GXSetChanMatColor(chan, chan_color(ch->mat_color));
            }
        } else if (ch->mat_color[3] != st->mat_color[3]) {
            st->mat_color[3] = ch->mat_color[3];
            GXSetChanMatColor(chan, chan_color(ch->mat_color));
        }
    }
    st = CHST(idx);
    if (ch->enable != st->enable || ch->amb_src != st->amb_src || ch->mat_src != st->mat_src ||
        ch->light_mask != st->light_mask || ch->diff_fn != st->diff_fn || ch->attn_fn != st->attn_fn) {
        GXSetChanCtrl(chan, ch->enable, ch->amb_src, ch->mat_src, ch->light_mask, ch->diff_fn, ch->attn_fn);
        st->enable = ch->enable;
        st->amb_src = ch->amb_src;
        st->mat_src = ch->mat_src;
        st->light_mask = ch->light_mask;
        st->diff_fn = ch->diff_fn;
        st->attn_fn = ch->attn_fn;
        if (chan == 4 || chan == 5) { /* COLORxA0: también el canal de alfa */
            HSD_Chan* sa = CHST(idx + 2);

            sa->enable = ch->enable;
            sa->amb_src = ch->amb_src;
            sa->mat_src = ch->mat_src;
            sa->light_mask = ch->light_mask;
            sa->diff_fn = ch->diff_fn;
            sa->attn_fn = ch->attn_fn;
        }
    }
}

/* apaga la iluminación del canal (y de su alfa si es COLORxA0) si estaba encendida */
void HSD_DisableChannelLighting(u32 chan_) {
    s32 chan = (s32)chan_;
    HSD_Chan* st = CHST(chan & 3);

    if (chan < 6 && chan >= 4) {
        HSD_Chan* sa = CHST((chan & 3) + 2);

        if (st->enable == 0 && sa->enable == 0) return;
        sa->enable = 0;
        st->enable = 0;
        sa->light_mask = 0;
        st->light_mask = 0;
        sa->amb_src = st->amb_src;
        sa->mat_src = st->mat_src;
        sa->diff_fn = st->diff_fn;
        sa->attn_fn = st->attn_fn;
        GXSetChanCtrl(chan, 0, st->amb_src, st->mat_src, 0, st->diff_fn, st->attn_fn);
        return;
    }
    if (st->enable == 0) return;
    st->enable = 0;
    st->light_mask = 0;
    GXSetChanCtrl(chan, 0, st->amb_src, st->mat_src, 0, st->diff_fn, st->attn_fn);
}

void HSD_StateSetNumChans(s32 n) {
    if (lbl_80277914.v != n) {
        GXSetNumChans((u8)n);
        lbl_80277914.v = n;
    }
}

void HSD_SetupChannelAll(HSD_Chan* ch) {
    s32 n = 0;

    for (; ch != NULL; ch = DP(HSD_Chan, ch->next)) {
        s32 k = HSD_Channel2Num(ch->chan);

        if (k > n) n = k;
        HSD_SetupChannel(ch);
    }
    n = (u8)n;
    if (lbl_80277914.v != n) {
        GXSetNumChans((u8)n);
        lbl_80277914.v = n;
    }
}

void HSD_StateRegisterTexGen(s32 coord) {
    s32 n = HSD_TexCoordID2Num(coord);

    if (n > lbl_80277910.v) lbl_80277910.v = n;
}

void HSD_StateSetNumTexGens(void) {
    GXSetNumTexGens((u8)lbl_80277910.v);
    lbl_80277910.v = 0;
}

void HSD_StateInitTev(void) {
    lbl_80277928.v = 0;
}

s32 HSD_StateGetNumTevStages(void) {
    return lbl_80277928.v;
}

u32 HSD_StateAssignTev(void) {
    s32 n = lbl_80277928.v;

    lbl_80277928.v = n + 1;
    return HSD_Index2TevStage((u32)n);
}

void HSD_StateSetNumTevStages(void) {
    GXSetNumTevStages((u8)lbl_80277928.v);
    lbl_80277928.v = 0;
}

void HSD_SetupTevStage(HSD_TevDesc* d) {
    GXSetTevOrder(d->stage, d->coord, d->map, d->color);
    if (d->flags == 0) {
        GXSetTevOp(d->stage, d->clr_op);
        GXSetTevSwapMode(d->stage, 0, 0);
        return;
    }
    GXSetTevColorOp(d->stage, d->clr_op, d->clr_bias, d->clr_scale, d->clr_clamp, d->clr_out_reg);
    GXSetTevColorIn(d->stage, d->clr_a, d->clr_b, d->clr_c, d->clr_d);
    GXSetTevAlphaOp(d->stage, d->alpha_op, d->alpha_bias, d->alpha_scale, d->alpha_clamp, d->alpha_out_reg);
    GXSetTevAlphaIn(d->stage, d->alpha_a, d->alpha_b, d->alpha_c, d->alpha_d);
    GXSetTevSwapMode(d->stage, d->ras_swap, d->tex_swap);
    GXSetTevKColorSel(d->stage, d->kcsel);
    GXSetTevKAlphaSel(d->stage, d->kasel);
}

/* toda la lista de etapas (el asm lleva HSD_SetupTevStage en línea) y su número en GX */
void HSD_SetupTevStageAll(HSD_TevDesc* d) {
    s32 n = 0;

    for (; d != NULL; d = DP(HSD_TevDesc, d->next)) {
        s32 k = HSD_TevStage2Num(d->stage);

        if (k > n) n = k;
        HSD_SetupTevStage(d);
    }
    lbl_80277928.v = n;
    GXSetNumTevStages((u8)n);
    lbl_80277928.v = 0;
}

/* GXChannelID → nº de canales que hace falta activar */
s32 HSD_Channel2Num(s32 chan) {
    switch (chan) {
    case 0: return 1;
    case 1: return 2;
    case 2: return 1;
    case 3: return 2;
    case 4: return 1;
    case 5: return 2;
    case 0xFF: return 0;
    }
    __assert(lbl_80276C48, 0x2D2, lbl_80276C50);
    return 0;
}

/* índice → GXTevStageID (identidad, tabla de salto jumptable_80219250) */
u32 HSD_Index2TevStage(u32 i) {
    if (i <= 15) return i;
    __assert(lbl_80276C48, 0x307, lbl_80276C50);
    return 15;
}

/* GXTevStageID → nº de etapas (stage + 1, jumptable_80219290) */
s32 HSD_TevStage2Num(u32 stage) {
    if (stage <= 15) return (s32)stage + 1;
    __assert(lbl_80276C48, 0x35B, lbl_80276C50);
    return 0;
}

/* sube a GX los registros TEV marcados como válidos: 0-2 → GX_TEVREG0-2, 3 → GX_TEVPREV */
void HSD_SetTevRegAll(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        u8* e = lbl_80219160 + i * 0xC;

        if (((gs32*)(e + 8))->v != 0) {
            u8 c[8];
            u32 id;

            memcpy(c, e, 8);
            switch (i) {
            case 0: id = 1; break;
            case 1: id = 2; break;
            case 2: id = 3; break;
            case 3: id = 0; break;
            default: id = 1; break;
            }
            GXSetTevColorS10(id, c);
            ((gs32*)(e + 8))->v = 0;
        }
    }
}

/* GXTexCoordID → nº de generadores (id + 1; GX_TEXCOORD_NULL → 0) */
s32 HSD_TexCoordID2Num(s32 coord) {
    if (coord >= 0 && coord <= 7) return coord + 1;
    if (coord == 0xFF) return 0;
    __assert(lbl_80276C48, 0x434, lbl_80276C50);
    return 0;
}

void _HSD_StateInvalidateColorChannel(void) {
    memcpy(lbl_80219190, lbl_802192D0, 0xC0);
    lbl_80277920[0].v = 1;
    lbl_80277920[1].v = 1;
    lbl_80277918[0].v = 1;
    lbl_80277918[1].v = 1;
    lbl_80277914.v = -1;
}

void _HSD_StateInvalidateTevStage(void) {
    lbl_80277928.v = 0;
}

void _HSD_StateInvalidateTevRegister(void) {
    ((gs32*)(lbl_80219160 + 0x08))->v = 0;
    ((gs32*)(lbl_80219160 + 0x14))->v = 0;
    ((gs32*)(lbl_80219160 + 0x20))->v = 0;
    ((gs32*)(lbl_80219160 + 0x2C))->v = 0;
}

void _HSD_StateInvalidateTexCoordGen(void) {
    lbl_80277910.v = 0;
}
#endif
