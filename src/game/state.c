/* RKO (27/09/26 15:14) — T5.37: game/state.c del mapa (0x801AB264-0x801ABF0C, G4NJDA) = HSD state: caché del estado de GX (modo Z, actualización de color/alfa, mezcla, TEV…) para no repetir llamadas. En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void GXSetAlphaCompare();
void GXSetAlphaUpdate();
void GXSetBlendMode();
void GXSetColorUpdate();
void GXSetCullMode();
void GXSetDither();
void GXSetDstAlpha();
void GXSetLineWidth();
void GXSetPointSize();
void GXSetZCompLoc();
void GXSetZMode();
void HSD_ClearVtxDesc();
void HSD_DisableChannelLighting();
void HSD_LObjGetActiveByID();
void HSD_LObjGetActiveByIndex();
void HSD_LObjGetLightMaskAlpha();
void HSD_LObjGetLightMaskDiffuse();
void HSD_LObjGetLightMaskSpecular();
void HSD_LObjGetNbActive();
void HSD_LObjSetup();
void HSD_MulColor();
void HSD_SetTevRegAll();
void HSD_SetupChannel();
void HSD_SetupTevStage();
void HSD_StateAssignTev();
void HSD_StateGetNumTevStages();
void HSD_StateSetNumChans();
void HSD_StateSetNumTevStages();
void HSD_StateSetNumTexGens();
void _restgpr_23();
void _restgpr_27();
void _savegpr_23();
void _savegpr_27();
extern u8 lbl_80219000[];
extern u8 lbl_80219120[];
extern u8 lbl_8024B030[];
extern u8 lbl_80276C40[8];
extern u8 lbl_802778C8[1];
extern u8 lbl_802778C9[1];
extern u8 lbl_802778CA[1];
extern u8 lbl_802778CB[1];
extern u8 lbl_802778CC[1];
extern u8 lbl_802778CD[1];
extern u8 lbl_802778CE[1];
extern u8 lbl_802778D0[4];
extern u8 lbl_802778D4[4];
extern u8 lbl_802778D8[1];
extern u8 lbl_802778DC[4];
extern u8 lbl_802778E0[1];
extern u8 lbl_802778E4[4];
extern u8 lbl_802778E8[1];
extern u8 lbl_802778EC[4];
extern u8 lbl_802778F0[4];
extern u8 lbl_802778F4[4];
extern u8 lbl_802778F8[4];
extern u8 lbl_802778FC[4];
extern u8 lbl_80277900[4];
extern u8 lbl_80277904[1];
extern u8 lbl_80277908[4];
extern u8 lbl_8027790C[1];
extern const gf32 lbl_8027BF10;
extern const gf32 lbl_8027BF14;
extern const gf64 lbl_8027BF18;
void HSD_SetupChannelMode();
void HSD_SetupPEMode();
void HSD_SetupRenderModeWithCustomPE();
void HSD_SetupRenderMode();
void HSD_SetMaterialColor();
void HSD_SetMaterialShininess();
void HSD_StateSetLineWidth();
void HSD_StateSetCullMode();
void HSD_StateSetBlendMode();
void HSD_StateSetZMode();
void HSD_StateSetPointSize();
void HSD_StateSetAlphaCompare();
void HSD_StateSetColorUpdate();
void HSD_StateSetAlphaUpdate();
void HSD_StateSetDstAlpha();
void HSD_StateSetZCompLoc();
void HSD_StateSetDither();
void _HSD_StateInvalidatePrimitive();
void _HSD_StateInvalidateVtxAttr();
void _HSD_StateInvalidateRenderMode();
void HSD_StateInvalidate();

asm void HSD_SetupChannelMode() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    addi r11, r1, 0x40
    bl _savegpr_23
    mr r23, r3
    lis r3, lbl_80219000@ha
    clrlwi. r29, r23, 30
    li r27, 0x0
    addi r30, r3, lbl_80219000@l
    li r26, 0x0
    bne lbl_801AB298
    li r29, 0x1
lbl_801AB298:
    rlwinm. r28, r23, 0, 17, 18
    bne lbl_801AB2A4
    slwi r28, r29, 13
lbl_801AB2A4:
    rlwinm. r0, r23, 0, 28, 28
    beq lbl_801AB30C
    bl HSD_LObjGetLightMaskSpecular
    addi r4, r30, 0x0
    stw r3, 0x20(r4)
    mr r3, r4
    bl HSD_SetupChannel
    li r27, 0x1
    bl HSD_LObjGetNbActive
    lis r4, lbl_8024B030@ha
    mr r25, r3
    addi r31, r4, lbl_8024B030@l
    li r24, 0x0
    b lbl_801AB304
lbl_801AB2DC:
    mr r3, r24
    bl HSD_LObjGetActiveByIndex
    cmplwi r3, 0x0
    beq lbl_801AB300
    lwz r0, 0x10(r3)
    addi r4, r1, 0x8
    lfs f1, 0x10(r31)
    stw r0, 0x8(r1)
    bl HSD_LObjSetup
lbl_801AB300:
    addi r24, r24, 0x1
lbl_801AB304:
    cmpw r24, r25
    blt lbl_801AB2DC
lbl_801AB30C:
    rlwinm. r0, r23, 0, 29, 29
    beq lbl_801AB418
    li r3, 0x100
    bl HSD_LObjGetActiveByID
    mr. r31, r3
    beq lbl_801AB34C
    lhz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_801AB34C
    lis r3, lbl_8024B030@ha
    addi r5, r30, 0x30
    addi r3, r3, lbl_8024B030@l
    addi r4, r31, 0x10
    addi r5, r5, 0xc
    bl HSD_MulColor
    b lbl_801AB358
lbl_801AB34C:
    lwz r0, lbl_80276C40(r13)
    addi r3, r30, 0x30
    stw r0, 0xc(r3)
lbl_801AB358:
    extrwi r0, r29, 1, 30
    addi r3, r30, 0x30
    stw r0, 0x1c(r3)
    bl HSD_LObjGetLightMaskDiffuse
    addi r4, r30, 0x30
    stw r3, 0x20(r4)
    mr r3, r4
    bl HSD_SetupChannel
    rlwinm. r0, r28, 0, 17, 17
    beq lbl_801AB39C
    addi r3, r30, 0x60
    li r0, 0x3
    stw r0, 0x4(r3)
    addi r3, r30, 0x90
    li r26, 0x1
    bl HSD_SetupChannel
    b lbl_801AB3A8
lbl_801AB39C:
    addi r3, r30, 0x60
    li r0, 0x2
    stw r0, 0x4(r3)
lbl_801AB3A8:
    bl HSD_LObjGetLightMaskAlpha
    addi r4, r30, 0x60
    cmplwi r31, 0x0
    stw r3, 0x20(r4)
    beq lbl_801AB3D0
    lhz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_801AB3D0
    lbz r5, 0x13(r31)
    b lbl_801AB3D4
lbl_801AB3D0:
    li r5, 0x0
lbl_801AB3D4:
    lwz r0, 0x20(r4)
    cmpwi r0, 0x0
    beq lbl_801AB3FC
    addi r3, r30, 0x60
    li r4, 0x1
    li r0, 0xff
    stb r4, 0x14(r3)
    stb r0, 0x13(r3)
    stb r5, 0xf(r3)
    b lbl_801AB40C
lbl_801AB3FC:
    addi r3, r30, 0x60
    li r0, 0x0
    stb r0, 0x14(r3)
    stb r5, 0x13(r3)
lbl_801AB40C:
    addi r3, r30, 0x60
    bl HSD_SetupChannel
    b lbl_801AB438
lbl_801AB418:
    addi r3, r30, 0xc0
    extrwi r0, r29, 1, 30
    stw r0, 0x1c(r3)
    bl HSD_SetupChannel
    addi r3, r30, 0xf0
    extrwi r0, r28, 1, 17
    stw r0, 0x1c(r3)
    bl HSD_SetupChannel
lbl_801AB438:
    cmpwi r27, 0x0
    beq lbl_801AB45C
    cmpwi r26, 0x0
    bne lbl_801AB450
    li r3, 0x3
    bl HSD_DisableChannelLighting
lbl_801AB450:
    li r3, 0x2
    bl HSD_StateSetNumChans
    b lbl_801AB488
lbl_801AB45C:
    cmpwi r26, 0x0
    beq lbl_801AB478
    li r3, 0x1
    bl HSD_DisableChannelLighting
    li r3, 0x2
    bl HSD_StateSetNumChans
    b lbl_801AB488
lbl_801AB478:
    li r3, 0x5
    bl HSD_DisableChannelLighting
    li r3, 0x1
    bl HSD_StateSetNumChans
lbl_801AB488:
    addi r11, r1, 0x40
    bl _restgpr_23
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void HSD_SetupPEMode() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    stw r30, 0x8(r1)
    mr. r30, r4
    beq lbl_801AB544
    lbz r0, 0x0(r30)
    clrlwi r3, r0, 31
    bl HSD_StateSetColorUpdate
    lbz r0, 0x0(r30)
    rlwinm r3, r0, 0, 30, 30
    bl HSD_StateSetAlphaUpdate
    lbz r0, 0x0(r30)
    lbz r4, 0x3(r30)
    rlwinm r3, r0, 0, 29, 29
    bl HSD_StateSetDstAlpha
    lbz r3, 0x4(r30)
    lbz r4, 0x5(r30)
    lbz r5, 0x6(r30)
    lbz r6, 0x7(r30)
    bl HSD_StateSetBlendMode
    lbz r0, 0x0(r30)
    lbz r4, 0x8(r30)
    rlwinm r3, r0, 0, 27, 27
    rlwinm r5, r0, 0, 26, 26
    bl HSD_StateSetZMode
    lbz r0, 0x0(r30)
    rlwinm r3, r0, 0, 28, 28
    bl HSD_StateSetZCompLoc
    lbz r3, 0x9(r30)
    lbz r4, 0x1(r30)
    lbz r5, 0xa(r30)
    lbz r6, 0xb(r30)
    lbz r7, 0x2(r30)
    bl HSD_StateSetAlphaCompare
    lbz r0, 0x0(r30)
    rlwinm r3, r0, 0, 25, 25
    bl HSD_StateSetDither
    b lbl_801AB5FC
lbl_801AB544:
    li r3, 0x1
    bl HSD_StateSetColorUpdate
    li r3, 0x0
    bl HSD_StateSetAlphaUpdate
    li r3, 0x0
    li r4, 0x0
    bl HSD_StateSetDstAlpha
    extrwi r3, r31, 1, 1
    rlwinm r30, r31, 0, 1, 1
    li r4, 0x4
    li r5, 0x5
    li r6, 0xf
    bl HSD_StateSetBlendMode
    rlwinm. r0, r31, 0, 4, 4
    extrwi r3, r31, 1, 2
    xori r0, r3, 0x1
    rlwinm r31, r31, 0, 2, 2
    li r3, 0x1
    li r4, 0x3
    beq lbl_801AB598
    li r4, 0x7
lbl_801AB598:
    clrlwi r5, r0, 24
    bl HSD_StateSetZMode
    cmplwi r31, 0x0
    bne lbl_801AB5D4
    cmplwi r30, 0x0
    beq lbl_801AB5D4
    li r3, 0x0
    bl HSD_StateSetZCompLoc
    li r3, 0x4
    li r4, 0x0
    li r5, 0x0
    li r6, 0x4
    li r7, 0x0
    bl HSD_StateSetAlphaCompare
    b lbl_801AB5F4
lbl_801AB5D4:
    li r3, 0x1
    bl HSD_StateSetZCompLoc
    li r3, 0x7
    li r4, 0x0
    li r5, 0x0
    li r6, 0x7
    li r7, 0x0
    bl HSD_StateSetAlphaCompare
lbl_801AB5F4:
    li r3, 0x0
    bl HSD_StateSetDither
lbl_801AB5FC:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_SetupRenderModeWithCustomPE() {
    nofralloc
    stwu r1, -0x90(r1)
    mflr r0
    stw r0, 0x94(r1)
    stw r31, 0x8c(r1)
    mr r31, r3
    stw r30, 0x88(r1)
    stw r29, 0x84(r1)
    mr r29, r4
    bl HSD_StateGetNumTevStages
    cmpwi r3, 0x0
    bne lbl_801AB670
    li r0, 0x0
    stw r0, 0xc(r1)
    bl HSD_StateAssignTev
    li r4, 0xff
    li r0, 0x4
    stw r3, 0x10(r1)
    addi r3, r1, 0x8
    stw r4, 0x14(r1)
    stw r4, 0x18(r1)
    stw r0, 0x1c(r1)
    stw r0, 0x20(r1)
    bl HSD_SetupTevStage
lbl_801AB670:
    cmplwi r29, 0x0
    beq lbl_801AB6FC
    lbz r0, 0x0(r29)
    clrlwi r3, r0, 31
    bl HSD_StateSetColorUpdate
    lbz r0, 0x0(r29)
    rlwinm r3, r0, 0, 30, 30
    bl HSD_StateSetAlphaUpdate
    lbz r0, 0x0(r29)
    lbz r4, 0x3(r29)
    rlwinm r3, r0, 0, 29, 29
    bl HSD_StateSetDstAlpha
    lbz r3, 0x4(r29)
    lbz r4, 0x5(r29)
    lbz r5, 0x6(r29)
    lbz r6, 0x7(r29)
    bl HSD_StateSetBlendMode
    lbz r0, 0x0(r29)
    lbz r4, 0x8(r29)
    rlwinm r3, r0, 0, 27, 27
    rlwinm r5, r0, 0, 26, 26
    bl HSD_StateSetZMode
    lbz r0, 0x0(r29)
    rlwinm r3, r0, 0, 28, 28
    bl HSD_StateSetZCompLoc
    lbz r3, 0x9(r29)
    lbz r4, 0x1(r29)
    lbz r5, 0xa(r29)
    lbz r6, 0xb(r29)
    lbz r7, 0x2(r29)
    bl HSD_StateSetAlphaCompare
    lbz r0, 0x0(r29)
    rlwinm r3, r0, 0, 25, 25
    bl HSD_StateSetDither
    b lbl_801AB7B4
lbl_801AB6FC:
    li r3, 0x1
    bl HSD_StateSetColorUpdate
    li r3, 0x0
    bl HSD_StateSetAlphaUpdate
    li r3, 0x0
    li r4, 0x0
    bl HSD_StateSetDstAlpha
    extrwi r3, r31, 1, 1
    rlwinm r29, r31, 0, 1, 1
    li r4, 0x4
    li r5, 0x5
    li r6, 0xf
    bl HSD_StateSetBlendMode
    rlwinm. r0, r31, 0, 4, 4
    extrwi r3, r31, 1, 2
    xori r0, r3, 0x1
    rlwinm r30, r31, 0, 2, 2
    li r3, 0x1
    li r4, 0x3
    beq lbl_801AB750
    li r4, 0x7
lbl_801AB750:
    clrlwi r5, r0, 24
    bl HSD_StateSetZMode
    cmplwi r30, 0x0
    bne lbl_801AB78C
    cmplwi r29, 0x0
    beq lbl_801AB78C
    li r3, 0x0
    bl HSD_StateSetZCompLoc
    li r3, 0x4
    li r4, 0x0
    li r5, 0x0
    li r6, 0x4
    li r7, 0x0
    bl HSD_StateSetAlphaCompare
    b lbl_801AB7AC
lbl_801AB78C:
    li r3, 0x1
    bl HSD_StateSetZCompLoc
    li r3, 0x7
    li r4, 0x0
    li r5, 0x0
    li r6, 0x7
    li r7, 0x0
    bl HSD_StateSetAlphaCompare
lbl_801AB7AC:
    li r3, 0x0
    bl HSD_StateSetDither
lbl_801AB7B4:
    bl HSD_SetTevRegAll
    bl HSD_StateSetNumTevStages
    bl HSD_StateSetNumTexGens
    mr r3, r31
    bl HSD_SetupChannelMode
    lwz r0, 0x94(r1)
    lwz r31, 0x8c(r1)
    lwz r30, 0x88(r1)
    lwz r29, 0x84(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}

asm void HSD_SetupRenderMode() {
    nofralloc
    stwu r1, -0x90(r1)
    mflr r0
    stw r0, 0x94(r1)
    stw r31, 0x8c(r1)
    stw r30, 0x88(r1)
    stw r29, 0x84(r1)
    mr r29, r3
    bl HSD_StateGetNumTevStages
    cmpwi r3, 0x0
    bne lbl_801AB83C
    li r0, 0x0
    stw r0, 0xc(r1)
    bl HSD_StateAssignTev
    li r4, 0xff
    li r0, 0x4
    stw r3, 0x10(r1)
    addi r3, r1, 0x8
    stw r4, 0x14(r1)
    stw r4, 0x18(r1)
    stw r0, 0x1c(r1)
    stw r0, 0x20(r1)
    bl HSD_SetupTevStage
lbl_801AB83C:
    li r3, 0x1
    bl HSD_StateSetColorUpdate
    li r3, 0x0
    bl HSD_StateSetAlphaUpdate
    li r3, 0x0
    li r4, 0x0
    bl HSD_StateSetDstAlpha
    extrwi r3, r29, 1, 1
    rlwinm r30, r29, 0, 1, 1
    li r4, 0x4
    li r5, 0x5
    li r6, 0xf
    bl HSD_StateSetBlendMode
    rlwinm. r0, r29, 0, 4, 4
    extrwi r3, r29, 1, 2
    xori r0, r3, 0x1
    rlwinm r31, r29, 0, 2, 2
    li r3, 0x1
    li r4, 0x3
    beq lbl_801AB890
    li r4, 0x7
lbl_801AB890:
    clrlwi r5, r0, 24
    bl HSD_StateSetZMode
    cmplwi r31, 0x0
    bne lbl_801AB8CC
    cmplwi r30, 0x0
    beq lbl_801AB8CC
    li r3, 0x0
    bl HSD_StateSetZCompLoc
    li r3, 0x4
    li r4, 0x0
    li r5, 0x0
    li r6, 0x4
    li r7, 0x0
    bl HSD_StateSetAlphaCompare
    b lbl_801AB8EC
lbl_801AB8CC:
    li r3, 0x1
    bl HSD_StateSetZCompLoc
    li r3, 0x7
    li r4, 0x0
    li r5, 0x0
    li r6, 0x7
    li r7, 0x0
    bl HSD_StateSetAlphaCompare
lbl_801AB8EC:
    li r3, 0x0
    bl HSD_StateSetDither
    bl HSD_SetTevRegAll
    bl HSD_StateSetNumTevStages
    bl HSD_StateSetNumTexGens
    mr r3, r29
    bl HSD_SetupChannelMode
    lwz r0, 0x94(r1)
    lwz r31, 0x8c(r1)
    lwz r30, 0x88(r1)
    lwz r29, 0x84(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}

asm void HSD_SetMaterialColor() {
    nofralloc
    stwu r1, -0x10(r1)
    lis r7, lbl_8024B030@ha
    lfs f2, lbl_8027BF10(r2)
    lwz r6, 0x0(r3)
    lwz r3, 0x0(r4)
    fcmpo cr0, f1, f2
    stwu r6, lbl_8024B030@l(r7)
    lwz r0, 0x0(r5)
    stw r3, 0x4(r7)
    stw r0, 0x8(r7)
    cror eq, lt, eq
    bne lbl_801AB958
    b lbl_801AB970
lbl_801AB958:
    lfs f2, lbl_8027BF14(r2)
    fcmpo cr0, f1, f2
    cror eq, gt, eq
    bne lbl_801AB96C
    b lbl_801AB970
lbl_801AB96C:
    fmr f2, f1
lbl_801AB970:
    lfs f0, lbl_8027BF18(r2)
    lis r3, lbl_8024B030@ha
    addi r3, r3, lbl_8024B030@l
    fmuls f0, f0, f2
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0xc(r3)
    addi r1, r1, 0x10
    blr
}

asm void HSD_SetMaterialShininess() {
    nofralloc
    lis r3, lbl_8024B030@ha
    addi r3, r3, lbl_8024B030@l
    stfs f1, 0x10(r3)
    blr
}

asm void HSD_StateSetLineWidth() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    clrlwi r0, r30, 24
    lbz r3, lbl_8027790C(r13)
    cmplw r3, r0
    bne lbl_801AB9E0
    lwz r0, lbl_80277908(r13)
    cmpw r0, r31
    beq lbl_801AB9F4
lbl_801AB9E0:
    mr r3, r30
    mr r4, r31
    bl GXSetLineWidth
    stb r30, lbl_8027790C(r13)
    stw r31, lbl_80277908(r13)
lbl_801AB9F4:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_StateSetCullMode() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r0, lbl_802778FC(r13)
    cmpw r0, r31
    beq lbl_801ABA34
    bl GXSetCullMode
    stw r31, lbl_802778FC(r13)
lbl_801ABA34:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_StateSetBlendMode() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r6
    stw r30, 0x18(r1)
    mr r30, r5
    stw r29, 0x14(r1)
    mr r29, r4
    stw r28, 0x10(r1)
    mr r28, r3
    lwz r0, lbl_802778F8(r13)
    cmpw r0, r28
    bne lbl_801ABAA4
    lwz r0, lbl_802778F4(r13)
    cmpw r0, r29
    bne lbl_801ABAA4
    lwz r0, lbl_802778F0(r13)
    cmpw r0, r30
    bne lbl_801ABAA4
    lwz r0, lbl_802778EC(r13)
    cmpw r0, r31
    beq lbl_801ABAC8
lbl_801ABAA4:
    mr r3, r28
    mr r4, r29
    mr r5, r30
    mr r6, r31
    bl GXSetBlendMode
    stw r28, lbl_802778F8(r13)
    stw r29, lbl_802778F4(r13)
    stw r30, lbl_802778F0(r13)
    stw r31, lbl_802778EC(r13)
lbl_801ABAC8:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_StateSetZMode() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    neg r6, r5
    stw r0, 0x24(r1)
    neg r0, r3
    or r3, r0, r3
    stw r31, 0x1c(r1)
    srwi r31, r3, 31
    or r3, r6, r5
    stw r30, 0x18(r1)
    srwi r30, r3, 31
    stw r29, 0x14(r1)
    mr r29, r4
    lbz r0, lbl_802778E8(r13)
    cmplw r0, r31
    bne lbl_801ABB40
    lwz r0, lbl_802778E4(r13)
    cmpw r0, r29
    bne lbl_801ABB40
    lbz r0, lbl_802778E0(r13)
    cmplw r0, r30
    beq lbl_801ABB5C
lbl_801ABB40:
    mr r3, r31
    mr r4, r29
    mr r5, r30
    bl GXSetZMode
    stb r31, lbl_802778E8(r13)
    stw r29, lbl_802778E4(r13)
    stb r30, lbl_802778E0(r13)
lbl_801ABB5C:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_StateSetPointSize() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    clrlwi r0, r30, 24
    lbz r3, lbl_80277904(r13)
    cmplw r3, r0
    bne lbl_801ABBB0
    lwz r0, lbl_80277900(r13)
    cmpw r0, r31
    beq lbl_801ABBC4
lbl_801ABBB0:
    mr r3, r30
    mr r4, r31
    bl GXSetPointSize
    stb r30, lbl_80277904(r13)
    stw r31, lbl_80277900(r13)
lbl_801ABBC4:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_StateSetAlphaCompare() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    addi r11, r1, 0x20
    bl _savegpr_27
    lwz r0, lbl_802778DC(r13)
    mr r27, r3
    mr r28, r4
    mr r29, r5
    cmpw r0, r27
    mr r30, r6
    mr r31, r7
    bne lbl_801ABC48
    lbz r3, lbl_802778D8(r13)
    clrlwi r0, r28, 24
    cmplw r3, r0
    bne lbl_801ABC48
    lwz r0, lbl_802778D4(r13)
    cmpw r0, r29
    bne lbl_801ABC48
    lwz r0, lbl_802778D0(r13)
    cmpw r0, r30
    bne lbl_801ABC48
    lbz r3, lbl_802778CE(r13)
    clrlwi r0, r31, 24
    cmplw r3, r0
    beq lbl_801ABC74
lbl_801ABC48:
    mr r3, r27
    mr r4, r28
    mr r5, r29
    mr r6, r30
    mr r7, r31
    bl GXSetAlphaCompare
    stw r27, lbl_802778DC(r13)
    stb r28, lbl_802778D8(r13)
    stw r29, lbl_802778D4(r13)
    stw r30, lbl_802778D0(r13)
    stb r31, lbl_802778CE(r13)
lbl_801ABC74:
    addi r11, r1, 0x20
    bl _restgpr_27
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_StateSetColorUpdate() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    neg r4, r3
    stw r0, 0x14(r1)
    or r3, r4, r3
    stw r31, 0xc(r1)
    srwi r31, r3, 31
    lbz r0, lbl_802778CD(r13)
    cmplw r0, r31
    beq lbl_801ABCC0
    mr r3, r31
    bl GXSetColorUpdate
    stb r31, lbl_802778CD(r13)
lbl_801ABCC0:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_StateSetAlphaUpdate() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    neg r4, r3
    stw r0, 0x14(r1)
    or r3, r4, r3
    stw r31, 0xc(r1)
    srwi r31, r3, 31
    lbz r0, lbl_802778CC(r13)
    cmplw r0, r31
    beq lbl_801ABD08
    mr r3, r31
    bl GXSetAlphaUpdate
    stb r31, lbl_802778CC(r13)
lbl_801ABD08:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_StateSetDstAlpha() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    neg r5, r3
    stw r0, 0x14(r1)
    or r3, r5, r3
    stw r31, 0xc(r1)
    srwi r31, r3, 31
    stw r30, 0x8(r1)
    mr r30, r4
    lbz r0, lbl_802778CB(r13)
    cmplw r0, r31
    bne lbl_801ABD5C
    lbz r3, lbl_802778CA(r13)
    clrlwi r0, r30, 24
    cmplw r3, r0
    beq lbl_801ABD70
lbl_801ABD5C:
    mr r3, r31
    mr r4, r30
    bl GXSetDstAlpha
    stb r31, lbl_802778CB(r13)
    stb r30, lbl_802778CA(r13)
lbl_801ABD70:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_StateSetZCompLoc() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    neg r4, r3
    stw r0, 0x14(r1)
    or r3, r4, r3
    stw r31, 0xc(r1)
    srwi r31, r3, 31
    lbz r0, lbl_802778C9(r13)
    cmplw r0, r31
    beq lbl_801ABDBC
    mr r3, r31
    bl GXSetZCompLoc
    stb r31, lbl_802778C9(r13)
lbl_801ABDBC:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_StateSetDither() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    neg r4, r3
    stw r0, 0x14(r1)
    or r3, r4, r3
    stw r31, 0xc(r1)
    srwi r31, r3, 31
    lbz r0, lbl_802778C8(r13)
    cmplw r0, r31
    beq lbl_801ABE04
    mr r3, r31
    bl GXSetDither
    stb r31, lbl_802778C8(r13)
lbl_801ABE04:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void _HSD_StateInvalidatePrimitive() {
    nofralloc
    li r4, 0x0
    li r3, -0x1
    li r0, 0xff
    stb r4, lbl_80277904(r13)
    stw r3, lbl_802778FC(r13)
    stb r0, lbl_8027790C(r13)
    blr
}

asm void _HSD_StateInvalidateVtxAttr() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl HSD_ClearVtxDesc
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void _HSD_StateInvalidateRenderMode() {
    nofralloc
    li r4, -0x1
    li r3, 0xff
    li r0, 0x0
    stw r4, lbl_802778F8(r13)
    stw r4, lbl_802778F4(r13)
    stw r4, lbl_802778F0(r13)
    stw r4, lbl_802778EC(r13)
    stb r3, lbl_802778E8(r13)
    stw r4, lbl_802778E4(r13)
    stb r3, lbl_802778E0(r13)
    stw r4, lbl_802778DC(r13)
    stb r0, lbl_802778D8(r13)
    stw r4, lbl_802778D4(r13)
    stw r4, lbl_802778D0(r13)
    stb r0, lbl_802778CE(r13)
    stb r3, lbl_802778CD(r13)
    stb r3, lbl_802778CC(r13)
    stb r3, lbl_802778CB(r13)
    stb r0, lbl_802778CA(r13)
    stb r3, lbl_802778C9(r13)
    stb r3, lbl_802778C8(r13)
    blr
}

asm void HSD_StateInvalidate() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_80219120@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    addi r31, r4, lbl_80219120@l
    stw r30, 0x8(r1)
    mr r30, r3
    b lbl_801ABEE8
lbl_801ABED0:
    and. r0, r30, r0
    beq lbl_801ABEE4
    lwz r12, 0x4(r31)
    mtctr r12
    bctrl
lbl_801ABEE4:
    addi r31, r31, 0x8
lbl_801ABEE8:
    lwz r0, 0x0(r31)
    cmpwi r0, 0x0
    bne lbl_801ABED0
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* caché del estado de GX: solo se llama a GX si el valor cambia */
extern u8 lbl_802778CC, lbl_802778CD, lbl_802778CE, lbl_802778D8, lbl_802778E0, lbl_802778E8, lbl_80277904;
extern gs32 lbl_802778D0, lbl_802778D4, lbl_802778DC, lbl_802778E4, lbl_80277900;
void GXSetZMode(u8 enable, int func, u8 update);
void GXSetPointSize(u8 size, int fmt);
void GXSetAlphaCompare(int c0, u8 r0, int op, int c1, u8 r1);
void GXSetColorUpdate(u8 on);
void GXSetAlphaUpdate(u8 on);

void HSD_StateSetZMode(s32 enable, s32 func, s32 update) {
    u8 e = enable != 0, u = update != 0;

    if (lbl_802778E8 != e || lbl_802778E4.v != func || lbl_802778E0 != u) {
        GXSetZMode(e, func, u);
        lbl_802778E8 = e;
        lbl_802778E4.v = func;
        lbl_802778E0 = u;
    }
}

void HSD_StateSetPointSize(u8 size, s32 fmt) {
    if (lbl_80277904 != size || lbl_80277900.v != fmt) {
        GXSetPointSize(size, fmt);
        lbl_80277904 = size;
        lbl_80277900.v = fmt;
    }
}

void HSD_StateSetAlphaCompare(s32 c0, u8 r0, s32 op, s32 c1, u8 r1) {
    if (lbl_802778DC.v != c0 || lbl_802778D8 != r0 || lbl_802778D4.v != op || lbl_802778D0.v != c1 ||
        lbl_802778CE != r1) {
        GXSetAlphaCompare(c0, r0, op, c1, r1);
        lbl_802778DC.v = c0;
        lbl_802778D8 = r0;
        lbl_802778D4.v = op;
        lbl_802778D0.v = c1;
        lbl_802778CE = r1;
    }
}

void HSD_StateSetColorUpdate(s32 on) {
    u8 v = on != 0;

    if (lbl_802778CD != v) {
        GXSetColorUpdate(v);
        lbl_802778CD = v;
    }
}

void HSD_StateSetAlphaUpdate(s32 on) {
    u8 v = on != 0;

    if (lbl_802778CC != v) {
        GXSetAlphaUpdate(v);
        lbl_802778CC = v;
    }
}

/* RKO (01/10/26 08:20) — T5.46: C del port del resto de state.c: invalidación de la caché (tabla lbl_80219120 de
 * {máscara, función}: primitiva, atributos de vértice, canales, TEV, texgen y modo de render), los demás HSD_StateSet*
 * con caché, el color/brillo del material actual (lbl_8024B030), el modo de PE (desde un HSD_PEDesc o desde los bits del
 * rendermode) y los canales de color según el rendermode (tabla de 6 HSD_Chan en lbl_80219000). GX* son shims de
 * port/src/os o stubs UNIMPL; lo de tev2.c/pobj3.c (HSD_SetupChannel, HSD_SetupTevStage…) sigue en su TU. */
#include "sysdolphin/lobj.h" /* HSD_LObj, GXColor */
#include "guest/ppcfp.h"

typedef struct HSD_Color {
    u8 r, g, b, a;
} HSD_Color;

extern u8 lbl_802778C8, lbl_802778C9, lbl_802778CA, lbl_802778CB, lbl_8027790C;
extern gs32 lbl_802778EC, lbl_802778F0, lbl_802778F4, lbl_802778F8, lbl_802778FC, lbl_80277908;
extern u8 lbl_80219000[];       /* HSD_Chan[6] (0x30 B cada uno): especular, color0, alfa0, alfa0 por vértice, color0 y
                                 * alfa0 sin luces */
extern u8 lbl_80219120[];       /* {máscara, función}[], acabada en máscara 0 */
extern u8 lbl_8024B030[];       /* material actual: ambiente +0, difuso +4, especular +8, alfa +0xC, brillo +0x10 */
extern gu32 lbl_80276C40;       /* color ambiente por defecto (sin luz ambiental difusa) */
extern const gf32 lbl_8027BF10; /* 0 */
extern const gf32 lbl_8027BF14; /* 1 */
extern const gf32 lbl_8027BF18; /* 255 */
void GXSetLineWidth(u8 width, u32 tex_offsets);
void GXSetCullMode(s32 mode);
void GXSetBlendMode(s32 type, s32 src, s32 dst, s32 op);
void GXSetDstAlpha(u8 enable, u8 alpha);
void GXSetZCompLoc(u8 before_tex);
void GXSetDither(u8 dither);
void HSD_ClearVtxDesc(void);
void HSD_SetupChannel(void* ch);
void HSD_DisableChannelLighting(u32 mask);
void HSD_StateSetNumChans(s32 n);
void HSD_MulColor(HSD_Color* a, HSD_Color* b, HSD_Color* dst);
u32 HSD_LObjGetLightMaskDiffuse(void);
u32 HSD_LObjGetLightMaskAlpha(void);
u32 HSD_LObjGetLightMaskSpecular(void);
s32 HSD_LObjGetNbActive(void);
HSD_LObj* HSD_LObjGetActiveByID(s32 id);
HSD_LObj* HSD_LObjGetActiveByIndex(s32 idx);
void HSD_LObjSetup(HSD_LObj* lobj, const GXColor* color, f32 shininess);
s32 HSD_StateGetNumTevStages(void);
u32 HSD_StateAssignTev(void);
void HSD_SetupTevStage(void* desc);
void HSD_SetTevRegAll(void);
void HSD_StateSetNumTevStages(void);
void HSD_StateSetNumTexGens(void);
void HSD_StateSetDstAlpha(s32 enable, u8 alpha);
void HSD_StateSetBlendMode(s32 type, s32 src, s32 dst, s32 op);
void HSD_StateSetZCompLoc(s32 before_tex);
void HSD_StateSetDither(s32 dither);
void HSD_SetupChannelMode(u32 rendermode);

#define CHAN(i)        (lbl_80219000 + (i) * 0x30)
#define CHAN_U32(i, o) (((gu32*)(CHAN(i) + (o)))->v)

/* canales de color del rendermode: bits 0-1 fuente difusa (0 → 1), bits 13-14 alfa (0 → la difusa << 13), 0x8 especular
 * (con las luces activas), 0x4 difusa (ambiente × luz ambiental, alfa de la luz si es LOBJ_ALPHA) */
void HSD_SetupChannelMode(u32 rendermode) {
    u32 diffuse = rendermode & 3;
    u32 alpha;
    s32 spec = 0, alpha_vtx = 0;
    HSD_LObj* amb = NULL;

    if (diffuse == 0) diffuse = 1;
    alpha = rendermode & 0x6000;
    if (alpha == 0) alpha = diffuse << 13;
    if (rendermode & 0x8) {
        s32 i, n;

        CHAN_U32(0, 0x20) = HSD_LObjGetLightMaskSpecular();
        HSD_SetupChannel(CHAN(0));
        spec = 1;
        n = HSD_LObjGetNbActive();
        for (i = 0; i < n; i++) {
            HSD_LObj* l = HSD_LObjGetActiveByIndex(i);

            if (l != NULL) {
                gu32 color;

                color.v = ((gu32*)&l->color)->v;
                HSD_LObjSetup(l, (const GXColor*)&color, ((gf32*)(lbl_8024B030 + 0x10))->v);
            }
        }
    }
    if (rendermode & 0x4) {
        u8 a;

        amb = HSD_LObjGetActiveByID(0x100);
        if (amb != NULL && (amb->flags & LOBJ_DIFFUSE)) {
            HSD_MulColor((HSD_Color*)lbl_8024B030, (HSD_Color*)&amb->color, (HSD_Color*)(CHAN(1) + 0xC));
        } else {
            CHAN_U32(1, 0xC) = lbl_80276C40.v;
        }
        CHAN_U32(1, 0x1C) = (diffuse >> 1) & 1;
        CHAN_U32(1, 0x20) = HSD_LObjGetLightMaskDiffuse();
        HSD_SetupChannel(CHAN(1));
        if (alpha & 0x4000) {
            CHAN_U32(2, 0x4) = 3;
            alpha_vtx = 1;
            HSD_SetupChannel(CHAN(3));
        } else {
            CHAN_U32(2, 0x4) = 2;
        }
        CHAN_U32(2, 0x20) = HSD_LObjGetLightMaskAlpha();
        a = (amb != NULL && (amb->flags & LOBJ_ALPHA)) ? amb->color.a : 0;
        if (CHAN_U32(2, 0x20) != 0) {
            CHAN(2)[0x14] = 1;
            CHAN(2)[0x13] = 0xFF;
            CHAN(2)[0xF] = a;
        } else {
            CHAN(2)[0x14] = 0;
            CHAN(2)[0x13] = a;
        }
        HSD_SetupChannel(CHAN(2));
    } else {
        CHAN_U32(4, 0x1C) = (diffuse >> 1) & 1;
        HSD_SetupChannel(CHAN(4));
        CHAN_U32(5, 0x1C) = (alpha >> 14) & 1;
        HSD_SetupChannel(CHAN(5));
    }
    if (spec) {
        if (!alpha_vtx) HSD_DisableChannelLighting(3);
        HSD_StateSetNumChans(2);
    } else if (alpha_vtx) {
        HSD_DisableChannelLighting(1);
        HSD_StateSetNumChans(2);
    } else {
        HSD_DisableChannelLighting(5);
        HSD_StateSetNumChans(1);
    }
}

/* modo de PE: desde un HSD_PEDesc (flags +0, ref0 +1, ref1 +2, dst_alpha +3, tipo/src/dst/op de mezcla +4..+7, z_comp +8,
 * alpha_comp0 +9, alpha_op +0xA, alpha_comp1 +0xB) o, sin él, el de por defecto según el rendermode (bit 30 mezcla,
 * bit 29 sin escritura Z, bit 27 Z siempre, bit 30 sin bit 29 = test alfa antes de la textura) */
static void state_setup_pe(u32 rendermode, const u8* pe) {
    if (pe != NULL) {
        HSD_StateSetColorUpdate(pe[0] & 0x1);
        HSD_StateSetAlphaUpdate(pe[0] & 0x2);
        HSD_StateSetDstAlpha(pe[0] & 0x4, pe[3]);
        HSD_StateSetBlendMode(pe[4], pe[5], pe[6], pe[7]);
        HSD_StateSetZMode(pe[0] & 0x10, pe[8], pe[0] & 0x20);
        HSD_StateSetZCompLoc(pe[0] & 0x8);
        HSD_StateSetAlphaCompare(pe[9], pe[1], pe[0xA], pe[0xB], pe[2]);
        HSD_StateSetDither(pe[0] & 0x40);
        return;
    }
    HSD_StateSetColorUpdate(1);
    HSD_StateSetAlphaUpdate(0);
    HSD_StateSetDstAlpha(0, 0);
    HSD_StateSetBlendMode((rendermode >> 30) & 1, 4, 5, 0xF);
    HSD_StateSetZMode(1, (rendermode & 0x08000000) ? 7 : 3, (u8)(((rendermode >> 29) & 1) ^ 1));
    if (!(rendermode & 0x20000000) && (rendermode & 0x40000000)) {
        HSD_StateSetZCompLoc(0);
        HSD_StateSetAlphaCompare(4, 0, 0, 4, 0);
    } else {
        HSD_StateSetZCompLoc(1);
        HSD_StateSetAlphaCompare(7, 0, 0, 7, 0);
    }
    HSD_StateSetDither(0);
}

void HSD_SetupPEMode(u32 rendermode, void* pe) {
    state_setup_pe(rendermode, (const u8*)pe);
}

/* sin etapas de TEV asignadas: una que pasa el color/alfa rasterizado (HSD_TevDesc en la pila; solo stage, coord/map
 * 0xFF y color/alfa 4) */
static void state_default_tev(void) {
    gu32 td[0x20];

    if (HSD_StateGetNumTevStages() != 0) return;
    td[1].v = 0;
    td[2].v = HSD_StateAssignTev();
    td[3].v = 0xFF;
    td[4].v = 0xFF;
    td[5].v = 4;
    td[6].v = 4;
    HSD_SetupTevStage((void*)td);
}

void HSD_SetupRenderModeWithCustomPE(u32 rendermode, void* pe) {
    state_default_tev();
    state_setup_pe(rendermode, (const u8*)pe);
    HSD_SetTevRegAll();
    HSD_StateSetNumTevStages();
    HSD_StateSetNumTexGens();
    HSD_SetupChannelMode(rendermode);
}

void HSD_SetupRenderMode(u32 mode) {
    state_default_tev();
    state_setup_pe(mode, NULL);
    HSD_SetTevRegAll();
    HSD_StateSetNumTevStages();
    HSD_StateSetNumTexGens();
    HSD_SetupChannelMode(mode);
}

/* color del material actual; alfa en [0, 1] → byte */
void HSD_SetMaterialColor(GXColor ambient, GXColor diffuse, GXColor specular, f32 alpha) {
    f32 a;

    ((GXColor*)(lbl_8024B030 + 0x0))[0] = ambient;
    ((GXColor*)(lbl_8024B030 + 0x4))[0] = diffuse;
    ((GXColor*)(lbl_8024B030 + 0x8))[0] = specular;
    if (alpha <= lbl_8027BF10.v) a = lbl_8027BF10.v;
    else if (alpha >= lbl_8027BF14.v) a = lbl_8027BF14.v;
    else a = alpha;
    lbl_8024B030[0xC] = (u8)PPC_FCTIWZ(PPC_FMULS(lbl_8027BF18.v, a));
}

void HSD_SetMaterialShininess(f32 shininess) {
    ((gf32*)(lbl_8024B030 + 0x10))->v = shininess;
}

void HSD_StateSetLineWidth(u8 width, int unit) {
    if (lbl_8027790C != width || lbl_80277908.v != unit) {
        GXSetLineWidth(width, (u32)unit);
        lbl_8027790C = width;
        lbl_80277908.v = unit;
    }
}

void HSD_StateSetCullMode(s32 mode) {
    if (lbl_802778FC.v != mode) {
        GXSetCullMode(mode);
        lbl_802778FC.v = mode;
    }
}

void HSD_StateSetBlendMode(s32 type, s32 src, s32 dst, s32 op) {
    if (lbl_802778F8.v != type || lbl_802778F4.v != src || lbl_802778F0.v != dst || lbl_802778EC.v != op) {
        GXSetBlendMode(type, src, dst, op);
        lbl_802778F8.v = type;
        lbl_802778F4.v = src;
        lbl_802778F0.v = dst;
        lbl_802778EC.v = op;
    }
}

void HSD_StateSetDstAlpha(s32 enable, u8 alpha) {
    u8 e = enable != 0;

    if (lbl_802778CB != e || lbl_802778CA != alpha) {
        GXSetDstAlpha(e, alpha);
        lbl_802778CB = e;
        lbl_802778CA = alpha;
    }
}

void HSD_StateSetZCompLoc(s32 before_tex) {
    u8 v = before_tex != 0;

    if (lbl_802778C9 != v) {
        GXSetZCompLoc(v);
        lbl_802778C9 = v;
    }
}

void HSD_StateSetDither(s32 dither) {
    u8 v = dither != 0;

    if (lbl_802778C8 != v) {
        GXSetDither(v);
        lbl_802778C8 = v;
    }
}

void _HSD_StateInvalidatePrimitive(void) {
    lbl_80277904 = 0;
    lbl_802778FC.v = -1;
    lbl_8027790C = 0xFF;
}

void _HSD_StateInvalidateVtxAttr(void) {
    HSD_ClearVtxDesc();
}

void _HSD_StateInvalidateRenderMode(void) {
    lbl_802778F8.v = -1;
    lbl_802778F4.v = -1;
    lbl_802778F0.v = -1;
    lbl_802778EC.v = -1;
    lbl_802778E8 = 0xFF;
    lbl_802778E4.v = -1;
    lbl_802778E0 = 0xFF;
    lbl_802778DC.v = -1;
    lbl_802778D8 = 0;
    lbl_802778D4.v = -1;
    lbl_802778D0.v = -1;
    lbl_802778CE = 0;
    lbl_802778CD = 0xFF;
    lbl_802778CC = 0xFF;
    lbl_802778CB = 0xFF;
    lbl_802778CA = 0;
    lbl_802778C9 = 0xFF;
    lbl_802778C8 = 0xFF;
}

/* invalidar las partes de la caché cuyo bit está en mask (-1 = todo): llama a la función de cada entrada de la tabla */
void HSD_StateInvalidate(int mask) {
    const gu32* e;

    for (e = (const gu32*)lbl_80219120; e[0].v != 0; e += 2) {
        if ((u32)mask & e[0].v) GFNCALL(void (*)(void), e[1].v)();
    }
}
#endif
