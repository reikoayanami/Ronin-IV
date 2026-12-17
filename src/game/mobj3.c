/* RKO (01/10/26 07:51) — T5.46: game/mobj3.c (0x801AD360-0x801AE0C0, G4NJDA; decomp propio desde el asm de GNT4 — KAR no se copia): trozo de mobj.c: TEV de los MObj (construir las expresiones TExp, compilarlas y aplicarlas, preparar y deshacer el material, TObj de toon y primera TObj). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void HSD_SetMaterialColor();
void HSD_SetMaterialShininess();
void HSD_SetupRenderModeWithCustomPE();
void HSD_StateInitTev();
void HSD_TExpAlphaIn();
void HSD_TExpAlphaOp();
void HSD_TExpCnst();
void HSD_TExpColorIn();
void HSD_TExpColorOp();
void HSD_TExpCompile();
void HSD_TExpFreeList();
void HSD_TExpFreeTevDesc();
void HSD_TExpGetType();
void HSD_TExpOrder();
void HSD_TExpSetupTev();
void HSD_TExpTev();
void HSD_TObjAssignResources();
void HSD_TObjLoadDesc();
void HSD_TObjSetup();
void HSD_TObjSetupTextureCoordGen();
void HSD_TObjSetupVolatileTev();
void OSReport();
void __assert();
void _restgpr_24();
void _savegpr_24();
extern u8 lbl_80219390[];
extern u8 lbl_80219440[];
extern u8 lbl_80276C58[7];
extern u8 lbl_80276C65[3];
extern u8 lbl_80276C68[5];
extern u8 lbl_80277938[4];
extern u8 lbl_8027793C[4];
void MObjMakeTExp();
void HSD_MObjCompileTev();
void MObjSetupTev();
void HSD_MObjSetup();
void HSD_MObjUnset();
void SetToonTObj();
void HSD_MObjGetTObj();

asm void MObjMakeTExp() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    addi r11, r1, 0x40
    bl _savegpr_24
    mr. r27, r5
    mr r25, r3
    mr r26, r4
    li r30, 0x0
    li r29, 0x0
    bne lbl_801AD39C
    la r3, lbl_80276C58(r13)
    li r4, 0x18b
    la r5, lbl_80276C68(r13)
    bl __assert
lbl_801AD39C:
    li r0, 0x0
    mr r3, r26
    stw r0, 0x0(r27)
    b lbl_801AD3C4
lbl_801AD3AC:
    lwz r0, 0x4c(r3)
    clrlwi r0, r0, 28
    cmplwi r0, 0x4
    bne lbl_801AD3C0
    mr r30, r3
lbl_801AD3C0:
    lwz r3, 0x8(r3)
lbl_801AD3C4:
    cmplwi r3, 0x0
    bne lbl_801AD3AC
    lwz r0, 0x4(r25)
    clrlwi. r24, r0, 30
    bne lbl_801AD3DC
    li r24, 0x1
lbl_801AD3DC:
    rlwinm. r28, r0, 0, 17, 18
    bne lbl_801AD3E8
    slwi r28, r24, 13
lbl_801AD3E8:
    mr r3, r27
    bl HSD_TExpTev
    lwz r0, 0x4(r25)
    mr r31, r3
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_801AD574
    cmpwi r24, 0x2
    beq lbl_801AD40C
    b lbl_801AD450
lbl_801AD40C:
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpColorOp
    li r0, 0x0
    mr r3, r31
    stw r0, 0x8(r1)
    li r4, 0x7
    li r5, 0x0
    li r6, 0x7
    li r7, 0x0
    li r8, 0x7
    li r9, 0x0
    li r10, 0x8
    bl HSD_TExpColorIn
    b lbl_801AD4AC
lbl_801AD450:
    lwz r3, 0xc(r25)
    mr r6, r27
    li r4, 0x1
    li r5, 0x0
    addi r3, r3, 0x4
    bl HSD_TExpCnst
    mr r24, r3
    mr r3, r31
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpColorOp
    stw r24, 0x8(r1)
    mr r3, r31
    li r4, 0x7
    li r5, 0x0
    li r6, 0x7
    li r7, 0x0
    li r8, 0x7
    li r9, 0x0
    li r10, 0x1
    bl HSD_TExpColorIn
lbl_801AD4AC:
    cmpwi r28, 0x4000
    beq lbl_801AD4B8
    b lbl_801AD514
lbl_801AD4B8:
    mr r6, r27
    la r3, lbl_80276C65(r13)
    li r4, 0x6
    li r5, 0x0
    bl HSD_TExpCnst
    mr r24, r3
    mr r3, r31
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpAlphaOp
    stw r24, 0x8(r1)
    mr r3, r31
    li r4, 0x7
    li r5, 0x0
    li r6, 0x7
    li r7, 0x0
    li r8, 0x7
    li r9, 0x0
    li r10, 0x6
    bl HSD_TExpAlphaIn
    b lbl_801AD804
lbl_801AD514:
    lwz r3, 0xc(r25)
    mr r6, r27
    li r4, 0x6
    li r5, 0x3
    addi r3, r3, 0xc
    bl HSD_TExpCnst
    mr r24, r3
    mr r3, r31
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpAlphaOp
    stw r24, 0x8(r1)
    mr r3, r31
    li r4, 0x7
    li r5, 0x0
    li r6, 0x7
    li r7, 0x0
    li r8, 0x7
    li r9, 0x0
    li r10, 0x6
    bl HSD_TExpAlphaIn
    b lbl_801AD804
lbl_801AD574:
    cmpwi r24, 0x2
    beq lbl_801AD5EC
    bge lbl_801AD64C
    cmpwi r24, 0x1
    bge lbl_801AD58C
    b lbl_801AD64C
lbl_801AD58C:
    lwz r3, 0xc(r25)
    mr r6, r27
    li r4, 0x1
    li r5, 0x0
    addi r3, r3, 0x4
    bl HSD_TExpCnst
    mr r24, r3
    mr r3, r31
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpColorOp
    stw r24, 0x8(r1)
    mr r3, r31
    li r4, 0x7
    li r5, 0x0
    li r6, 0x7
    li r7, 0x0
    li r8, 0x7
    li r9, 0x0
    li r10, 0x1
    bl HSD_TExpColorIn
    b lbl_801AD6C4
lbl_801AD5EC:
    mr r4, r30
    li r5, 0x4
    bl HSD_TExpOrder
    mr r3, r31
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpColorOp
    cmplwi r30, 0x0
    li r0, -0x2
    beq lbl_801AD620
    li r0, -0x1
lbl_801AD620:
    stw r0, 0x8(r1)
    mr r3, r31
    li r4, 0x7
    li r5, 0x0
    li r6, 0x7
    li r7, 0x0
    li r8, 0x7
    li r9, 0x0
    li r10, 0x1
    bl HSD_TExpColorIn
    b lbl_801AD6C4
lbl_801AD64C:
    lwz r3, 0xc(r25)
    mr r6, r27
    li r4, 0x1
    li r5, 0x0
    addi r3, r3, 0x4
    bl HSD_TExpCnst
    mr r24, r3
    mr r3, r31
    mr r4, r30
    li r5, 0x4
    bl HSD_TExpOrder
    mr r3, r31
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpColorOp
    cmplwi r30, 0x0
    stw r24, 0x8(r1)
    mr r3, r31
    li r4, 0x1
    li r5, -0x2
    beq lbl_801AD6AC
    li r5, -0x1
lbl_801AD6AC:
    li r6, 0x7
    li r7, 0x0
    li r8, 0x7
    li r9, 0x0
    li r10, 0x1
    bl HSD_TExpColorIn
lbl_801AD6C4:
    cmpwi r28, 0x4000
    beq lbl_801AD73C
    bge lbl_801AD794
    cmpwi r28, 0x2000
    beq lbl_801AD6DC
    b lbl_801AD794
lbl_801AD6DC:
    lwz r3, 0xc(r25)
    mr r6, r27
    li r4, 0x6
    li r5, 0x3
    addi r3, r3, 0xc
    bl HSD_TExpCnst
    mr r24, r3
    mr r3, r31
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpAlphaOp
    stw r24, 0x8(r1)
    mr r3, r31
    li r4, 0x7
    li r5, 0x0
    li r6, 0x7
    li r7, 0x0
    li r8, 0x7
    li r9, 0x0
    li r10, 0x6
    bl HSD_TExpAlphaIn
    b lbl_801AD804
lbl_801AD73C:
    mr r3, r31
    mr r4, r30
    li r5, 0x4
    bl HSD_TExpOrder
    mr r3, r31
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpAlphaOp
    li r0, -0x2
    mr r3, r31
    stw r0, 0x8(r1)
    li r4, 0x7
    li r5, 0x0
    li r6, 0x7
    li r7, 0x0
    li r8, 0x7
    li r9, 0x0
    li r10, 0x5
    bl HSD_TExpAlphaIn
    b lbl_801AD804
lbl_801AD794:
    lwz r3, 0xc(r25)
    mr r6, r27
    li r4, 0x6
    li r5, 0x3
    addi r3, r3, 0xc
    bl HSD_TExpCnst
    mr r24, r3
    mr r3, r31
    mr r4, r30
    li r5, 0x4
    bl HSD_TExpOrder
    mr r3, r31
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpAlphaOp
    li r0, 0x0
    mr r3, r31
    stw r0, 0x8(r1)
    mr r9, r24
    li r4, 0x7
    li r5, 0x0
    li r6, 0x5
    li r7, -0x2
    li r8, 0x6
    li r10, 0x7
    bl HSD_TExpAlphaIn
lbl_801AD804:
    stw r31, 0x1c(r1)
    mr r24, r26
    stw r31, 0x10(r1)
    b lbl_801AD858
lbl_801AD814:
    lwz r0, 0x4c(r24)
    andi. r0, r0, 0x50
    beq lbl_801AD854
    lwz r0, 0xc(r24)
    cmpwi r0, 0xff
    beq lbl_801AD854
    lwz r4, 0x0(r24)
    mr r3, r24
    mr r8, r27
    addi r6, r1, 0x1c
    lwz r12, 0x44(r4)
    addi r7, r1, 0x10
    li r4, 0x50
    li r5, 0x0
    mtctr r12
    bctrl
lbl_801AD854:
    lwz r24, 0x8(r24)
lbl_801AD858:
    cmplwi r24, 0x0
    bne lbl_801AD814
    lwz r0, 0x4(r25)
    ori r29, r29, 0x50
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_801ADA74
    rlwinm. r24, r28, 0, 17, 17
    beq lbl_801AD920
    mr r3, r27
    bl HSD_TExpTev
    li r4, 0x0
    mr r28, r3
    li r5, 0x5
    bl HSD_TExpOrder
    mr r3, r28
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpColorOp
    lwz r0, 0x1c(r1)
    mr r3, r28
    li r4, 0x7
    li r5, 0x0
    stw r0, 0x8(r1)
    li r6, 0x7
    li r7, 0x0
    li r8, 0x7
    li r9, 0x0
    li r10, 0x1
    bl HSD_TExpColorIn
    mr r3, r28
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpAlphaOp
    li r0, 0x0
    mr r3, r28
    stw r0, 0x8(r1)
    li r4, 0x5
    li r6, 0x7
    li r7, 0x0
    lwz r5, 0x10(r1)
    li r8, 0x5
    li r9, -0x2
    li r10, 0x7
    bl HSD_TExpAlphaIn
    stw r28, 0x1c(r1)
    stw r28, 0x10(r1)
lbl_801AD920:
    mr r3, r27
    bl HSD_TExpTev
    cmplwi r30, 0x0
    mr r28, r3
    beq lbl_801AD988
    mr r4, r30
    li r5, 0x4
    bl HSD_TExpOrder
    mr r3, r28
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpColorOp
    li r0, 0x0
    mr r3, r28
    stw r0, 0x8(r1)
    li r4, 0x7
    li r5, 0x0
    li r6, 0x1
    lwz r7, 0x1c(r1)
    li r8, 0x1
    li r9, -0x1
    li r10, 0x7
    bl HSD_TExpColorIn
    b lbl_801AD9D8
lbl_801AD988:
    li r4, 0x0
    li r5, 0x4
    bl HSD_TExpOrder
    mr r3, r28
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpColorOp
    li r0, 0x0
    mr r3, r28
    stw r0, 0x8(r1)
    li r4, 0x7
    li r5, 0x0
    li r6, 0x1
    lwz r7, 0x1c(r1)
    li r8, 0x1
    li r9, -0x2
    li r10, 0x7
    bl HSD_TExpColorIn
lbl_801AD9D8:
    cmplwi r24, 0x0
    stw r28, 0x1c(r1)
    beq lbl_801ADA2C
    mr r3, r28
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpAlphaOp
    li r0, 0x0
    mr r3, r28
    stw r0, 0x8(r1)
    li r4, 0x7
    li r5, 0x0
    li r6, 0x5
    lwz r7, 0x10(r1)
    li r8, 0x5
    li r9, -0x2
    li r10, 0x7
    bl HSD_TExpAlphaIn
    b lbl_801ADA70
lbl_801ADA2C:
    mr r3, r28
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpAlphaOp
    li r0, 0x0
    mr r3, r28
    stw r0, 0x8(r1)
    li r4, 0x5
    li r6, 0x7
    li r7, 0x0
    lwz r5, 0x10(r1)
    li r8, 0x5
    li r9, -0x2
    li r10, 0x7
    bl HSD_TExpAlphaIn
lbl_801ADA70:
    stw r28, 0x10(r1)
lbl_801ADA74:
    lwz r0, 0x4(r25)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_801ADBF0
    lwz r3, 0xc(r25)
    mr r6, r27
    li r4, 0x1
    li r5, 0x0
    addi r3, r3, 0x8
    bl HSD_TExpCnst
    mr r25, r3
    mr r3, r27
    bl HSD_TExpTev
    li r4, 0x0
    mr r24, r3
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpColorOp
    stw r25, 0x8(r1)
    mr r3, r24
    li r4, 0x7
    li r5, 0x0
    li r6, 0x7
    li r7, 0x0
    li r8, 0x7
    li r9, 0x0
    li r10, 0x1
    bl HSD_TExpColorIn
    stw r24, 0x18(r1)
    mr r24, r26
    b lbl_801ADB34
lbl_801ADAF0:
    lwz r0, 0x4c(r24)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_801ADB30
    lwz r0, 0xc(r24)
    cmpwi r0, 0xff
    beq lbl_801ADB30
    lwz r4, 0x0(r24)
    mr r3, r24
    mr r5, r29
    mr r8, r27
    lwz r12, 0x44(r4)
    addi r6, r1, 0x18
    addi r7, r1, 0x10
    li r4, 0x20
    mtctr r12
    bctrl
lbl_801ADB30:
    lwz r24, 0x8(r24)
lbl_801ADB34:
    cmplwi r24, 0x0
    bne lbl_801ADAF0
    mr r3, r27
    ori r29, r29, 0x20
    bl HSD_TExpTev
    li r4, 0x0
    mr r24, r3
    li r5, 0x5
    bl HSD_TExpOrder
    mr r3, r24
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpColorOp
    li r0, 0x0
    mr r3, r24
    stw r0, 0x8(r1)
    li r4, 0x7
    li r5, 0x0
    li r6, 0x1
    lwz r7, 0x18(r1)
    li r8, 0x1
    li r9, -0x2
    li r10, 0x7
    bl HSD_TExpColorIn
    stw r24, 0x18(r1)
    mr r3, r27
    bl HSD_TExpTev
    li r4, 0x0
    mr r24, r3
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpColorOp
    lwz r0, 0x1c(r1)
    mr r3, r24
    li r4, 0x1
    li r6, 0x7
    stw r0, 0x8(r1)
    li r7, 0x0
    li r8, 0x7
    li r9, 0x0
    lwz r5, 0x18(r1)
    li r10, 0x1
    bl HSD_TExpColorIn
    stw r24, 0x1c(r1)
lbl_801ADBF0:
    lwz r0, 0x1c(r1)
    mr r24, r26
    stw r0, 0x14(r1)
    b lbl_801ADC44
lbl_801ADC00:
    lwz r0, 0x4c(r24)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_801ADC40
    lwz r0, 0xc(r24)
    cmpwi r0, 0xff
    beq lbl_801ADC40
    lwz r4, 0x0(r24)
    mr r3, r24
    mr r5, r29
    mr r8, r27
    lwz r12, 0x44(r4)
    addi r6, r1, 0x14
    addi r7, r1, 0x10
    li r4, 0x80
    mtctr r12
    bctrl
lbl_801ADC40:
    lwz r24, 0x8(r24)
lbl_801ADC44:
    cmplwi r24, 0x0
    bne lbl_801ADC00
    lwz r3, 0x14(r1)
    lwz r0, 0x10(r1)
    cmplw r3, r0
    bne lbl_801ADC78
    bl HSD_TExpGetType
    cmpwi r3, 0x1
    bne lbl_801ADC78
    lwz r3, 0x10(r1)
    bl HSD_TExpGetType
    cmpwi r3, 0x1
    beq lbl_801ADD10
lbl_801ADC78:
    mr r3, r27
    bl HSD_TExpTev
    li r4, 0x0
    mr r24, r3
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpColorOp
    lwz r0, 0x14(r1)
    mr r3, r24
    li r4, 0x7
    li r5, 0x0
    stw r0, 0x8(r1)
    li r6, 0x7
    li r7, 0x0
    li r8, 0x7
    li r9, 0x0
    li r10, 0x1
    bl HSD_TExpColorIn
    mr r3, r24
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    bl HSD_TExpAlphaOp
    lwz r0, 0x10(r1)
    mr r3, r24
    li r4, 0x7
    li r5, 0x0
    stw r0, 0x8(r1)
    li r6, 0x7
    li r7, 0x0
    li r8, 0x7
    li r9, 0x0
    li r10, 0x5
    bl HSD_TExpAlphaIn
    mr r3, r24
    b lbl_801ADD14
lbl_801ADD10:
    lwz r3, 0x14(r1)
lbl_801ADD14:
    addi r11, r1, 0x40
    bl _restgpr_24
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void HSD_MObjCompileTev() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    li r31, 0x0
    stw r30, 0x18(r1)
    mr. r30, r3
    beq lbl_801ADE34
    lwz r3, 0x18(r30)
    cmplwi r3, 0x0
    beq lbl_801ADD64
    bl HSD_TExpFreeTevDesc
    li r0, 0x0
    stw r0, 0x18(r30)
lbl_801ADD64:
    lwz r3, 0x1c(r30)
    cmplwi r3, 0x0
    beq lbl_801ADD84
    li r4, 0x7
    li r5, 0x1
    bl HSD_TExpFreeList
    li r0, 0x0
    stw r0, 0x1c(r30)
lbl_801ADD84:
    lwz r0, 0x8(r30)
    stw r0, 0x8(r1)
    lwz r0, 0x4(r30)
    rlwinm. r0, r0, 0, 5, 5
    beq lbl_801ADDC0
    lwz r0, lbl_8027793C(r13)
    cmplwi r0, 0x0
    beq lbl_801ADDC0
    addi r31, r1, 0x8
    b lbl_801ADDB0
lbl_801ADDAC:
    addi r31, r3, 0x8
lbl_801ADDB0:
    lwz r3, 0x0(r31)
    cmplwi r3, 0x0
    bne lbl_801ADDAC
    stw r0, 0x0(r31)
lbl_801ADDC0:
    lwz r0, 0x4(r30)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_801ADDF4
    lwz r3, lbl_80277938(r13)
    cmplwi r3, 0x0
    beq lbl_801ADDF4
    lwz r0, 0x58(r3)
    cmplwi r0, 0x0
    beq lbl_801ADDF4
    lwz r0, 0x8(r1)
    stw r0, 0x8(r3)
    lwz r0, lbl_80277938(r13)
    stw r0, 0x8(r1)
lbl_801ADDF4:
    lwz r3, 0x8(r1)
    bl HSD_TObjAssignResources
    lwz r6, 0x0(r30)
    mr r3, r30
    addi r5, r30, 0x1c
    lwz r4, 0x8(r1)
    lwz r12, 0x44(r6)
    mtctr r12
    bctrl
    addi r4, r30, 0x18
    addi r5, r30, 0x1c
    bl HSD_TExpCompile
    cmplwi r31, 0x0
    beq lbl_801ADE34
    li r0, 0x0
    stw r0, 0x0(r31)
lbl_801ADE34:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void MObjSetupTev() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    mr r29, r3
    lwz r0, 0x18(r3)
    cmplwi r0, 0x0
    bne lbl_801ADE90
    lis r4, lbl_80219440@ha
    la r3, lbl_80276C58(r13)
    addi r5, r4, lbl_80219440@l
    li r4, 0x31e
    bl __assert
lbl_801ADE90:
    lwz r3, 0x18(r29)
    lwz r4, 0x1c(r29)
    bl HSD_TExpSetupTev
    mr r3, r30
    mr r4, r31
    bl HSD_TObjSetupVolatileTev
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_MObjSetup() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    mr r30, r3
    stw r29, 0x24(r1)
    bl HSD_StateInitTev
    lwz r5, 0xc(r30)
    addi r3, r1, 0x10
    lwz r31, 0x4(r30)
    addi r4, r1, 0xc
    lwz r0, 0x8(r5)
    addi r5, r1, 0x8
    stw r0, 0x8(r1)
    lwz r6, 0xc(r30)
    lwz r0, 0x4(r6)
    stw r0, 0xc(r1)
    lwz r6, 0xc(r30)
    lwz r0, 0x0(r6)
    stw r0, 0x10(r1)
    lwz r6, 0xc(r30)
    lfs f1, 0xc(r6)
    bl HSD_SetMaterialColor
    rlwinm. r0, r31, 0, 28, 28
    beq lbl_801ADF38
    lwz r3, 0xc(r30)
    lfs f1, 0x10(r3)
    bl HSD_SetMaterialShininess
lbl_801ADF38:
    lwz r3, 0x8(r30)
    rlwinm. r0, r31, 0, 5, 5
    li r29, 0x0
    stw r3, 0x14(r1)
    beq lbl_801ADF74
    lwz r0, lbl_8027793C(r13)
    cmplwi r0, 0x0
    beq lbl_801ADF74
    addi r29, r1, 0x14
    b lbl_801ADF64
lbl_801ADF60:
    addi r29, r3, 0x8
lbl_801ADF64:
    lwz r3, 0x0(r29)
    cmplwi r3, 0x0
    bne lbl_801ADF60
    stw r0, 0x0(r29)
lbl_801ADF74:
    rlwinm. r0, r31, 0, 19, 19
    beq lbl_801ADFA4
    lwz r3, lbl_80277938(r13)
    cmplwi r3, 0x0
    beq lbl_801ADFA4
    lwz r0, 0x58(r3)
    cmplwi r0, 0x0
    beq lbl_801ADFA4
    lwz r0, 0x14(r1)
    stw r0, 0x8(r3)
    lwz r0, lbl_80277938(r13)
    stw r0, 0x14(r1)
lbl_801ADFA4:
    lwz r3, 0x14(r1)
    bl HSD_TObjSetup
    lwz r3, 0x14(r1)
    bl HSD_TObjSetupTextureCoordGen
    lwz r6, 0x0(r30)
    mr r3, r30
    mr r5, r31
    lwz r4, 0x14(r1)
    lwz r12, 0x48(r6)
    mtctr r12
    bctrl
    lwz r4, 0x10(r30)
    mr r3, r31
    bl HSD_SetupRenderModeWithCustomPE
    cmplwi r29, 0x0
    beq lbl_801ADFEC
    li r0, 0x0
    stw r0, 0x0(r29)
lbl_801ADFEC:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void HSD_MObjUnset() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x0
    stw r0, 0x14(r1)
    bl HSD_TObjSetup
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void SetToonTObj() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_80219390@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    addi r31, r4, lbl_80219390@l
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r0, lbl_80277938(r13)
    cmplwi r0, 0x0
    bne lbl_801AE088
    addi r3, r31, 0xc0
    bl HSD_TObjLoadDesc
    cmplwi r3, 0x0
    stw r3, lbl_80277938(r13)
    bne lbl_801AE088
    addi r3, r31, 0x11c
    crclr 6
    bl OSReport
    addi r5, r31, 0x13c
    la r3, lbl_80276C58(r13)
    li r4, 0x396
    bl __assert
lbl_801AE088:
    lwz r3, lbl_80277938(r13)
    stw r30, 0x58(r3)
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_MObjGetTObj() {
    nofralloc
    cmplwi r3, 0x0
    bne lbl_801AE0B8
    li r3, 0x0
    blr
lbl_801AE0B8:
    lwz r3, 0x8(r3)
    blr
}

#else
/* RKO (01/10/26 08:10) — T5.46: C del port de la parte de TEV de los MObj: compilar el TEV (no llama a GX: libera la TevDesc y la
 * lista TExp anteriores, encadena temporalmente las texturas de sombra al final de la lista de TObj y la TObj de toon
 * delante, asigna recursos, construye las TExp con el método +0x44 de la clase y HSD_TExpCompile escribe la TevDesc en
 * mobj->tevdesc/texp), preparar y deshacer el material (colores, brillo, TObj, TEV con el método +0x48 y modo de render
 * con el PE propio), la TObj de toon y la primera TObj. */
#include "sysdolphin/mobj.h"
#include "sysdolphin/initialize.h" /* GXColor */

extern char lbl_80219390[];                /* hsdMObj; desde +0xC0 el TObjDesc de toon y textos */
extern char lbl_80219440[];                /* "mobj->tevdesc" */
extern char lbl_80276C58[7];               /* "mobj.c" */
extern GPTR(HSD_TObj) lbl_80277938;         /* TObj de toon */
extern GPTR(HSD_TObj) lbl_8027793C;         /* texturas de sombra */

void __assert(char* file, int line, char* cond);
void HSD_TExpFreeTevDesc(void* tevdesc);
void HSD_TExpFreeList(void* texp, int type, int all);
s32 HSD_TObjAssignResources(HSD_TObj* tobj); /* HSD_TObjSetup usa el retorno */
void* HSD_TExpCompile(void* texp, void* tevdesc, void* texp_list);
void HSD_TExpSetupTev(void* tevdesc, void* texp);
void HSD_TObjSetupVolatileTev(HSD_TObj* tobj, u32 rendermode);
void HSD_StateInitTev(void);
void HSD_SetMaterialColor(GXColor ambient, GXColor diffuse, GXColor specular, f32 alpha);
void HSD_SetMaterialShininess(f32 shininess);
void HSD_TObjSetup(HSD_TObj* tobj);
void HSD_TObjSetupTextureCoordGen(HSD_TObj* tobj);
void HSD_SetupRenderModeWithCustomPE(u32 rendermode, void* pe);

void HSD_MObjCompileTev(HSD_MObj* mobj);
void MObjSetupTev(HSD_MObj* mobj, HSD_TObj* tobj, u32 rendermode);
void HSD_MObjSetup(HSD_MObj* mobj, u32 rendermode);
void HSD_MObjUnset(HSD_MObj* mobj, u32 rendermode);
void SetToonTObj(void* imagedesc);
HSD_TObj* HSD_MObjGetTObj(HSD_MObj* mobj);

typedef void* (*MObjMakeTExpFn)(HSD_MObj* mobj, HSD_TObj* tobj, void* list);
typedef void (*MObjSetupTevFn)(HSD_MObj* mobj, HSD_TObj* tobj, u32 rendermode);

#define MOBJ_SHADOW 0x04000000u /* RENDER_SHADOW: añadir las texturas de sombra */
#define MOBJ_TOON   0x00001000u /* RENDER_TOON: TObj de toon delante */
#define TOBJ_NEXT(t) ((gu32*)((u8*)(t) + 8))

/* lista de TObj que se usa al compilar/preparar: head es una copia local de mobj->tobj; devuelve el campo next que se
 * apuntó a las sombras (para cortarlo después) o NULL */
static gu32* mobj_tobj_list(HSD_MObj* mobj, u32 rendermode, gu32* head) {
    gu32* tail = NULL;
    HSD_TObj* toon;

    head->v = mobj->tobj;
    if ((rendermode & MOBJ_SHADOW) && GV(lbl_8027793C) != 0) {
        u32 shadow = GV(lbl_8027793C);

        for (tail = head; tail->v != 0; tail = TOBJ_NEXT(DP(HSD_TObj, tail->v))) {
        }
        tail->v = shadow;
    }
    if ((rendermode & MOBJ_TOON) && (toon = GVP(HSD_TObj, lbl_80277938)) != NULL && toon->imagedesc != 0) {
        TOBJ_NEXT(toon)->v = head->v;
        head->v = GV(lbl_80277938);
    }
    return tail;
}

/* RKO (01/10/26 08:21) — T5.46: C del port de MObjMakeTExp (método +0x44 de hsdMObj): construye la lista de etapas TExp del
 * material. Color difuso y alfa según el modo (rendermode & 3 y & 0x6000; constante del material, vértice o TObj de
 * toon), las TObj con flags 0x50 (difuso), la luz (RENDER_DIFFUSE 0x4: rasterizado, con alfa especular si 0x4000), el
 * especular (0x8: constante + TObj 0x20 + rasterizado) y las TObj 0x80 (extensión); al final una etapa que junta
 * color y alfa salvo que ya sean la misma etapa de tipo 1. Las entradas -1/-2 son HSD_TEXP_TEX/HSD_TEXP_RAS. */
extern char lbl_80276C65[3];               /* constante de alfa 1 (byte 0xFF) */
extern char lbl_80276C68[5];               /* "list" */

void* HSD_TExpTev(void* list);
void HSD_TExpOrder(void* tev, HSD_TObj* tobj, u32 chan);
void HSD_TExpColorOp(void* tev, u32 op, u32 bias, u32 scale, u32 clamp);
void HSD_TExpAlphaOp(void* tev, u32 op, u32 bias, u32 scale, u32 clamp);
void HSD_TExpColorIn(void* tev, u32 sel_a, void* exp_a, u32 sel_b, void* exp_b, u32 sel_c, void* exp_c, u32 sel_d,
                     void* exp_d);
void HSD_TExpAlphaIn(void* tev, u32 sel_a, void* exp_a, u32 sel_b, void* exp_b, u32 sel_c, void* exp_c, u32 sel_d,
                     void* exp_d);
void* HSD_TExpCnst(void* val, u32 comp, u32 ctype, void* list);
s32 HSD_TExpGetType(void* texp);
void* MObjMakeTExp(HSD_MObj* mobj, HSD_TObj* tobj_top, void* list);

typedef void (*TObjMakeTExpFn)(HSD_TObj* tobj, u32 flags, u32 done, void* c, void* a, void* list);

#define TEXP_TEX GP_RAW(void, 0xFFFFFFFFu)
#define TEXP_RAS GP_RAW(void, 0xFFFFFFFEu)
#define MAT_AT(mobj, off) DP(void, (mobj)->mat + (off))

/* llama al método +0x44 (make_texp) de las TObj de la lista con alguno de los bits de flags y id != 0xFF */
static void mobj_tobj_texp(HSD_TObj* tobj_top, u32 bits, u32 flags, u32 done, gu32* c, gu32* a, void* list) {
    HSD_TObj* t;

    for (t = tobj_top; t != NULL; t = DP(HSD_TObj, t->next)) {
        if ((t->flags & bits) && (s32)t->unk0C != 0xFF) {
            GFNCALL(TObjMakeTExpFn, HSD_OBJ_INFO(t)->m44)(t, flags, done, (void*)c, (void*)a, list);
        }
    }
}

void* MObjMakeTExp(HSD_MObj* mobj, HSD_TObj* tobj_top, void* list) {
    HSD_TObj* toon = NULL;
    HSD_TObj* t;
    u32 done = 0;
    u32 diffuse_mode, alpha_mode, rm;
    void* tev;
    void* cnst;
    gu32 c, a, spec, ext;

    if (list == NULL) __assert(lbl_80276C58, 0x18B, lbl_80276C68);
    ((gu32*)list)->v = 0;
    for (t = tobj_top; t != NULL; t = DP(HSD_TObj, t->next)) {
        if ((t->flags & 0xF) == 4) toon = t;
    }
    rm = mobj->rendermode;
    diffuse_mode = rm & 3;
    if (diffuse_mode == 0) diffuse_mode = 1;
    alpha_mode = rm & 0x6000;
    if (alpha_mode == 0) alpha_mode = diffuse_mode << 13;

    tev = HSD_TExpTev(list);
    if (mobj->rendermode & 0x4) {
        if (diffuse_mode == 2) {
            HSD_TExpColorOp(tev, 0, 0, 0, 1);
            HSD_TExpColorIn(tev, 7, NULL, 7, NULL, 7, NULL, 8, NULL);
        } else {
            cnst = HSD_TExpCnst(MAT_AT(mobj, 4), 1, 0, list);
            HSD_TExpColorOp(tev, 0, 0, 0, 1);
            HSD_TExpColorIn(tev, 7, NULL, 7, NULL, 7, NULL, 1, cnst);
        }
        if (alpha_mode == 0x4000) {
            cnst = HSD_TExpCnst(lbl_80276C65, 6, 0, list);
        } else {
            cnst = HSD_TExpCnst(MAT_AT(mobj, 0xC), 6, 3, list);
        }
        HSD_TExpAlphaOp(tev, 0, 0, 0, 1);
        HSD_TExpAlphaIn(tev, 7, NULL, 7, NULL, 7, NULL, 6, cnst);
    } else {
        if (diffuse_mode == 2) {
            HSD_TExpOrder(tev, toon, 4);
            HSD_TExpColorOp(tev, 0, 0, 0, 1);
            HSD_TExpColorIn(tev, 7, NULL, 7, NULL, 7, NULL, 1, toon != NULL ? TEXP_TEX : TEXP_RAS);
        } else if (diffuse_mode == 1) {
            cnst = HSD_TExpCnst(MAT_AT(mobj, 4), 1, 0, list);
            HSD_TExpColorOp(tev, 0, 0, 0, 1);
            HSD_TExpColorIn(tev, 7, NULL, 7, NULL, 7, NULL, 1, cnst);
        } else {
            cnst = HSD_TExpCnst(MAT_AT(mobj, 4), 1, 0, list);
            HSD_TExpOrder(tev, toon, 4);
            HSD_TExpColorOp(tev, 0, 0, 0, 1);
            HSD_TExpColorIn(tev, 1, toon != NULL ? TEXP_TEX : TEXP_RAS, 7, NULL, 7, NULL, 1, cnst);
        }
        if (alpha_mode == 0x2000) {
            cnst = HSD_TExpCnst(MAT_AT(mobj, 0xC), 6, 3, list);
            HSD_TExpAlphaOp(tev, 0, 0, 0, 1);
            HSD_TExpAlphaIn(tev, 7, NULL, 7, NULL, 7, NULL, 6, cnst);
        } else if (alpha_mode == 0x4000) {
            HSD_TExpOrder(tev, toon, 4);
            HSD_TExpAlphaOp(tev, 0, 0, 0, 1);
            HSD_TExpAlphaIn(tev, 7, NULL, 7, NULL, 7, NULL, 5, TEXP_RAS);
        } else {
            cnst = HSD_TExpCnst(MAT_AT(mobj, 0xC), 6, 3, list);
            HSD_TExpOrder(tev, toon, 4);
            HSD_TExpAlphaOp(tev, 0, 0, 0, 1);
            HSD_TExpAlphaIn(tev, 7, NULL, 5, TEXP_RAS, 6, cnst, 7, NULL);
        }
    }

    /* texturas de difuso */
    c.v = GA_RAW(tev);
    a.v = GA_RAW(tev);
    mobj_tobj_texp(tobj_top, 0x50, 0x50, 0, &c, &a, list);
    done |= 0x50;

    /* luz difusa */
    if (mobj->rendermode & 0x4) {
        u32 spec_alpha = alpha_mode & 0x4000;

        if (spec_alpha) {
            tev = HSD_TExpTev(list);
            HSD_TExpOrder(tev, NULL, 5);
            HSD_TExpColorOp(tev, 0, 0, 0, 1);
            HSD_TExpColorIn(tev, 7, NULL, 7, NULL, 7, NULL, 1, GP_RAW(void, c.v));
            HSD_TExpAlphaOp(tev, 0, 0, 0, 1);
            HSD_TExpAlphaIn(tev, 5, GP_RAW(void, a.v), 7, NULL, 5, TEXP_RAS, 7, NULL);
            c.v = GA_RAW(tev);
            a.v = GA_RAW(tev);
        }
        tev = HSD_TExpTev(list);
        HSD_TExpOrder(tev, toon, 4);
        HSD_TExpColorOp(tev, 0, 0, 0, 1);
        HSD_TExpColorIn(tev, 7, NULL, 1, GP_RAW(void, c.v), 1, toon != NULL ? TEXP_TEX : TEXP_RAS, 7, NULL);
        c.v = GA_RAW(tev);
        HSD_TExpAlphaOp(tev, 0, 0, 0, 1);
        if (spec_alpha) {
            HSD_TExpAlphaIn(tev, 7, NULL, 5, GP_RAW(void, a.v), 5, TEXP_RAS, 7, NULL);
        } else {
            HSD_TExpAlphaIn(tev, 5, GP_RAW(void, a.v), 7, NULL, 5, TEXP_RAS, 7, NULL);
        }
        a.v = GA_RAW(tev);
    }

    /* especular */
    if (mobj->rendermode & 0x8) {
        cnst = HSD_TExpCnst(MAT_AT(mobj, 8), 1, 0, list);
        tev = HSD_TExpTev(list);
        HSD_TExpColorOp(tev, 0, 0, 0, 1);
        HSD_TExpColorIn(tev, 7, NULL, 7, NULL, 7, NULL, 1, cnst);
        spec.v = GA_RAW(tev);
        mobj_tobj_texp(tobj_top, 0x20, 0x20, done, &spec, &a, list);
        done |= 0x20;
        tev = HSD_TExpTev(list);
        HSD_TExpOrder(tev, NULL, 5);
        HSD_TExpColorOp(tev, 0, 0, 0, 1);
        HSD_TExpColorIn(tev, 7, NULL, 1, GP_RAW(void, spec.v), 1, TEXP_RAS, 7, NULL);
        spec.v = GA_RAW(tev);
        tev = HSD_TExpTev(list);
        HSD_TExpColorOp(tev, 0, 0, 0, 1);
        HSD_TExpColorIn(tev, 1, GP_RAW(void, spec.v), 7, NULL, 7, NULL, 1, GP_RAW(void, c.v));
        c.v = GA_RAW(tev);
    }

    /* texturas de extensión */
    ext.v = c.v;
    mobj_tobj_texp(tobj_top, 0x80, 0x80, done, &ext, &a, list);
    if (ext.v == a.v && HSD_TExpGetType(GP_RAW(void, ext.v)) == 1 && HSD_TExpGetType(GP_RAW(void, a.v)) == 1) {
        return GP_RAW(void, ext.v);
    }
    tev = HSD_TExpTev(list);
    HSD_TExpColorOp(tev, 0, 0, 0, 1);
    HSD_TExpColorIn(tev, 7, NULL, 7, NULL, 7, NULL, 1, GP_RAW(void, ext.v));
    HSD_TExpAlphaOp(tev, 0, 0, 0, 1);
    HSD_TExpAlphaIn(tev, 7, NULL, 7, NULL, 7, NULL, 5, GP_RAW(void, a.v));
    return tev;
}

void HSD_MObjCompileTev(HSD_MObj* mobj) {
    gu32 head;
    gu32* tail;
    void* texp;

    if (mobj == NULL) return;
    if (mobj->tevdesc != 0) {
        HSD_TExpFreeTevDesc(DP(void, mobj->tevdesc));
        mobj->tevdesc = 0;
    }
    if (mobj->texp != 0) {
        HSD_TExpFreeList(DP(void, mobj->texp), 7, 1);
        mobj->texp = 0;
    }
    tail = mobj_tobj_list(mobj, mobj->rendermode, &head);
    HSD_TObjAssignResources(DP(HSD_TObj, head.v));
    texp = GFNCALL(MObjMakeTExpFn, HSD_OBJ_INFO(mobj)->m44)(mobj, DP(HSD_TObj, head.v), (u8*)mobj + 0x1C);
    HSD_TExpCompile(texp, (u8*)mobj + 0x18, (u8*)mobj + 0x1C);
    if (tail != NULL) tail->v = 0;
}

void MObjSetupTev(HSD_MObj* mobj, HSD_TObj* tobj, u32 rendermode) {
    if (mobj->tevdesc == 0) __assert(lbl_80276C58, 0x31E, lbl_80219440);
    HSD_TExpSetupTev(DP(void, mobj->tevdesc), DP(void, mobj->texp));
    HSD_TObjSetupVolatileTev(tobj, rendermode);
}

/* el modo de render es el del propio MObj (el argumento no se usa) */
void HSD_MObjSetup(HSD_MObj* mobj, u32 rendermode_arg) {
    HSD_Material* mat;
    GXColor amb, dif, spe;
    u32 rendermode;
    gu32 head;
    gu32* tail;

    (void)rendermode_arg;
    HSD_StateInitTev();
    mat = DP(HSD_Material, mobj->mat);
    rendermode = mobj->rendermode;
    spe = *(GXColor*)((u8*)mat + 8);
    dif = *(GXColor*)((u8*)DP(HSD_Material, mobj->mat) + 4);
    amb = *(GXColor*)DP(HSD_Material, mobj->mat);
    HSD_SetMaterialColor(amb, dif, spe, DP(HSD_Material, mobj->mat)->alpha);
    if (rendermode & 0x8) HSD_SetMaterialShininess(DP(HSD_Material, mobj->mat)->shininess);
    tail = mobj_tobj_list(mobj, rendermode, &head);
    HSD_TObjSetup(DP(HSD_TObj, head.v));
    HSD_TObjSetupTextureCoordGen(DP(HSD_TObj, head.v));
    GFNCALL(MObjSetupTevFn, HSD_OBJ_INFO(mobj)->m48)(mobj, DP(HSD_TObj, head.v), rendermode);
    HSD_SetupRenderModeWithCustomPE(rendermode, DP(void, mobj->pe));
    if (tail != NULL) tail->v = 0;
}

void HSD_MObjUnset(HSD_MObj* mobj, u32 rendermode) {
    (void)mobj;
    (void)rendermode;
    HSD_TObjSetup(NULL);
}

/* TObj de toon (se carga la primera vez desde el TObjDesc de lbl_80219390+0xC0) con la imagen dada */
void SetToonTObj(void* imagedesc) {
    if (GV(lbl_80277938) == 0) {
        DP_SET(GV(lbl_80277938), HSD_TObjLoadDesc((HSD_TObjDesc*)(lbl_80219390 + 0xC0)));
        if (GV(lbl_80277938) == 0) {
            OSReport(lbl_80219390 + 0x11C);
            __assert(lbl_80276C58, 0x396, lbl_80219390 + 0x13C);
        }
    }
    DP_SET(GVP(HSD_TObj, lbl_80277938)->imagedesc, imagedesc);
}

HSD_TObj* HSD_MObjGetTObj(HSD_MObj* mobj) {
    return mobj != NULL ? DP(HSD_TObj, mobj->tobj) : NULL;
}
#endif
