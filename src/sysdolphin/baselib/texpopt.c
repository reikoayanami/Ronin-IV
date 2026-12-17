/* RKO (02/10/26 17:47) — T5.48: sysdolphin/baselib/texpopt.c (0x801D336C-0x801D5D4C, G4NJDA; decomp propio desde el asm de GNT4 — KAR no se copia): optimización de las expresiones TEV de HSD (SimplifySrc, SimplifyThis, SimplifyByMerge, CalcTevRange, HSD_TExpSimplify y HSD_TExpSimplify2: simplificación de fuentes, fusión de etapas y rango de cada etapa). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void HSD_TExpGetType();
void HSD_TExpRef();
void HSD_TExpUnref();
void _restgpr_20();
void _restgpr_26();
void _restgpr_27();
void _savegpr_20();
void _savegpr_26();
void _savegpr_27();
extern u8 jumptable_8021B6B0[];
extern u8 lbl_80276F60[4];
extern u8 lbl_80276F64[4];
void SimplifySrc();
void SimplifyThis();
void SimplifyByMerge();
void CalcTevRange();
void HSD_TExpSimplify();
void HSD_TExpSimplify2();

asm void SimplifySrc() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    addi r11, r1, 0x20
    bl _savegpr_26
    mr r26, r3
    li r29, 0x0
    mr r31, r26
    li r30, 0x0
lbl_801D3390:
    lbz r0, 0x24(r31)
    cmplwi r0, 0x1
    bne lbl_801D3608
    lwz r28, 0x28(r31)
    lbz r27, 0x25(r31)
    mr r3, r28
    bl HSD_TExpSimplify
    cmpwi r3, 0x0
    beq lbl_801D33B8
    li r29, 0x1
lbl_801D33B8:
    cmplwi r27, 0x1
    bne lbl_801D35CC
    lbz r0, 0xd(r28)
    cmpwi r0, 0xff
    beq lbl_801D33DC
    bge lbl_801D3608
    cmpwi r0, 0x0
    beq lbl_801D3400
    b lbl_801D3608
lbl_801D33DC:
    mr r3, r28
    mr r4, r27
    bl HSD_TExpUnref
    lwz r3, lbl_80276F60(r13)
    li r29, 0x1
    lwz r0, lbl_80276F64(r13)
    stw r3, 0x24(r31)
    stw r0, 0x28(r31)
    b lbl_801D3608
lbl_801D3400:
    lbz r0, 0x25(r28)
    cmplwi r0, 0x7
    bne lbl_801D3608
    lbz r0, 0x2d(r28)
    cmplwi r0, 0x7
    bne lbl_801D3608
    lbz r0, 0xf(r28)
    cmplwi r0, 0x0
    bne lbl_801D3608
    lbz r0, 0x10(r28)
    cmplwi r0, 0x0
    bne lbl_801D3608
    lbz r0, 0x3c(r28)
    cmpwi r0, 0x3
    beq lbl_801D3554
    bge lbl_801D3450
    cmpwi r0, 0x1
    beq lbl_801D348C
    bge lbl_801D34DC
    b lbl_801D3608
lbl_801D3450:
    cmpwi r0, 0x5
    beq lbl_801D345C
    b lbl_801D3608
lbl_801D345C:
    lwz r3, 0x3c(r28)
    lwz r0, 0x40(r28)
    stw r3, 0x24(r31)
    stw r0, 0x28(r31)
    lwz r3, 0x28(r31)
    lbz r4, 0x25(r31)
    bl HSD_TExpRef
    mr r3, r28
    mr r4, r27
    bl HSD_TExpUnref
    li r29, 0x1
    b lbl_801D3608
lbl_801D348C:
    cmpwi r30, 0x3
    bne lbl_801D34AC
    lbz r0, 0xe(r28)
    cmplwi r0, 0x0
    beq lbl_801D34AC
    lbz r0, 0x11(r28)
    cmplwi r0, 0x1
    beq lbl_801D3608
lbl_801D34AC:
    lwz r3, 0x3c(r28)
    lwz r0, 0x40(r28)
    stw r3, 0x24(r31)
    stw r0, 0x28(r31)
    lwz r3, 0x28(r31)
    lbz r4, 0x25(r31)
    bl HSD_TExpRef
    mr r3, r28
    mr r4, r27
    bl HSD_TExpUnref
    li r29, 0x1
    b lbl_801D3608
lbl_801D34DC:
    lwz r3, 0x64(r26)
    cmplwi r3, 0x0
    beq lbl_801D34F4
    lwz r0, 0x64(r28)
    cmplw r3, r0
    bne lbl_801D3608
lbl_801D34F4:
    lbz r3, 0x1e(r26)
    cmplwi r3, 0xff
    beq lbl_801D3514
    lbz r0, 0x1e(r28)
    cmplwi r0, 0xff
    beq lbl_801D3514
    cmplw r3, r0
    bne lbl_801D3608
lbl_801D3514:
    lwz r3, 0x3c(r28)
    lwz r0, 0x40(r28)
    stw r3, 0x24(r31)
    stw r0, 0x28(r31)
    lwz r0, 0x64(r28)
    stw r0, 0x64(r26)
    lbz r0, 0x1e(r26)
    cmplwi r0, 0xff
    bne lbl_801D3540
    lbz r0, 0x1e(r28)
    stb r0, 0x1e(r26)
lbl_801D3540:
    mr r3, r28
    mr r4, r27
    bl HSD_TExpUnref
    li r29, 0x1
    b lbl_801D3608
lbl_801D3554:
    lbz r3, 0x68(r26)
    cmplwi r3, 0xff
    beq lbl_801D356C
    lbz r0, 0x68(r28)
    cmplw r3, r0
    bne lbl_801D3608
lbl_801D356C:
    lbz r3, 0x1f(r26)
    cmplwi r3, 0xff
    beq lbl_801D358C
    lbz r0, 0x1f(r28)
    cmplwi r0, 0xff
    beq lbl_801D358C
    cmplw r3, r0
    bne lbl_801D3608
lbl_801D358C:
    lwz r3, 0x3c(r28)
    lwz r0, 0x40(r28)
    stw r3, 0x24(r31)
    stw r0, 0x28(r31)
    lbz r0, 0x68(r28)
    stb r0, 0x68(r26)
    lbz r0, 0x1f(r26)
    cmplwi r0, 0xff
    bne lbl_801D35B8
    lbz r0, 0x1f(r28)
    stb r0, 0x1f(r26)
lbl_801D35B8:
    mr r3, r28
    mr r4, r27
    bl HSD_TExpUnref
    li r29, 0x1
    b lbl_801D3608
lbl_801D35CC:
    lbz r0, 0x19(r28)
    cmpwi r0, 0xff
    beq lbl_801D35E8
    bge lbl_801D3608
    cmpwi r0, 0x0
    beq lbl_801D3608
    b lbl_801D3608
lbl_801D35E8:
    mr r3, r28
    mr r4, r27
    bl HSD_TExpUnref
    lwz r3, lbl_80276F60(r13)
    li r29, 0x1
    lwz r0, lbl_80276F64(r13)
    stw r3, 0x24(r31)
    stw r0, 0x28(r31)
lbl_801D3608:
    addi r30, r30, 0x1
    addi r31, r31, 0x8
    cmpwi r30, 0x4
    blt lbl_801D3390
    li r30, 0x0
    mr r31, r26
lbl_801D3620:
    lbz r0, 0x44(r31)
    cmplwi r0, 0x1
    bne lbl_801D37D8
    lwz r27, 0x48(r31)
    lbz r28, 0x45(r31)
    mr r3, r27
    bl HSD_TExpSimplify
    lbz r0, 0x19(r27)
    cmpwi r0, 0xff
    beq lbl_801D3658
    bge lbl_801D37D8
    cmpwi r0, 0x0
    beq lbl_801D367C
    b lbl_801D37D8
lbl_801D3658:
    mr r3, r27
    mr r4, r28
    bl HSD_TExpUnref
    lwz r3, lbl_80276F60(r13)
    li r29, 0x1
    lwz r0, lbl_80276F64(r13)
    stw r3, 0x44(r31)
    stw r0, 0x48(r31)
    b lbl_801D37D8
lbl_801D367C:
    lbz r0, 0x45(r27)
    cmplwi r0, 0x7
    bne lbl_801D37D8
    lbz r0, 0x4d(r27)
    cmplwi r0, 0x7
    bne lbl_801D37D8
    lbz r0, 0x1b(r27)
    cmplwi r0, 0x0
    bne lbl_801D37D8
    lbz r0, 0x1c(r27)
    cmplwi r0, 0x0
    bne lbl_801D37D8
    lbz r0, 0x5c(r27)
    cmpwi r0, 0x3
    beq lbl_801D3798
    bge lbl_801D36CC
    cmpwi r0, 0x1
    beq lbl_801D3704
    bge lbl_801D3754
    b lbl_801D37D8
lbl_801D36CC:
    cmpwi r0, 0x5
    beq lbl_801D36D8
    b lbl_801D37D8
lbl_801D36D8:
    lwz r3, 0x5c(r27)
    lwz r0, 0x60(r27)
    stw r3, 0x44(r31)
    stw r0, 0x48(r31)
    lwz r3, 0x48(r31)
    lbz r4, 0x45(r31)
    bl HSD_TExpRef
    mr r3, r27
    mr r4, r28
    bl HSD_TExpUnref
    li r29, 0x1
lbl_801D3704:
    cmpwi r30, 0x3
    bne lbl_801D3724
    lbz r0, 0x1a(r27)
    cmplwi r0, 0x0
    beq lbl_801D3724
    lbz r0, 0x1d(r27)
    cmplwi r0, 0x1
    beq lbl_801D37D8
lbl_801D3724:
    lwz r3, 0x5c(r27)
    lwz r0, 0x60(r27)
    stw r3, 0x44(r31)
    stw r0, 0x48(r31)
    lwz r3, 0x48(r31)
    lbz r4, 0x45(r31)
    bl HSD_TExpRef
    mr r3, r27
    mr r4, r28
    bl HSD_TExpUnref
    li r29, 0x1
    b lbl_801D37D8
lbl_801D3754:
    lwz r3, 0x64(r26)
    cmplwi r3, 0x0
    beq lbl_801D376C
    lwz r0, 0x64(r27)
    cmplw r3, r0
    bne lbl_801D37D8
lbl_801D376C:
    lwz r5, 0x5c(r27)
    mr r3, r27
    lwz r0, 0x60(r27)
    mr r4, r28
    stw r5, 0x44(r31)
    stw r0, 0x48(r31)
    lwz r0, 0x64(r27)
    stw r0, 0x64(r26)
    bl HSD_TExpUnref
    li r29, 0x1
    b lbl_801D37D8
lbl_801D3798:
    lbz r3, 0x68(r26)
    cmplwi r3, 0xff
    beq lbl_801D37B0
    lbz r0, 0x68(r27)
    cmplw r3, r0
    bne lbl_801D37D8
lbl_801D37B0:
    lwz r5, 0x5c(r27)
    mr r3, r27
    lwz r0, 0x60(r27)
    mr r4, r28
    stw r5, 0x44(r31)
    stw r0, 0x48(r31)
    lbz r0, 0x68(r27)
    stb r0, 0x68(r26)
    bl HSD_TExpUnref
    li r29, 0x1
lbl_801D37D8:
    addi r30, r30, 0x1
    addi r31, r31, 0x8
    cmpwi r30, 0x4
    blt lbl_801D3620
    mr r3, r29
    addi r11, r1, 0x20
    bl _restgpr_26
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void SimplifyThis() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    li r31, 0x0
    stw r30, 0x18(r1)
    mr r30, r3
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
lbl_801D3828:
    li r0, 0x2
    mr r3, r30
    li r5, -0x1
    li r6, -0x1
    li r7, -0x1
    li r8, -0x1
    li r4, 0x0
    mtctr r0
lbl_801D3848:
    lbz r0, 0x24(r3)
    cmpwi r0, 0x3
    beq lbl_801D386C
    bge lbl_801D3870
    cmpwi r0, 0x2
    bge lbl_801D3864
    b lbl_801D3870
lbl_801D3864:
    mr r5, r4
    b lbl_801D3870
lbl_801D386C:
    mr r7, r4
lbl_801D3870:
    lbz r0, 0x44(r3)
    cmpwi r0, 0x3
    beq lbl_801D3894
    bge lbl_801D3898
    cmpwi r0, 0x2
    bge lbl_801D388C
    b lbl_801D3898
lbl_801D388C:
    mr r6, r4
    b lbl_801D3898
lbl_801D3894:
    mr r8, r4
lbl_801D3898:
    lbz r0, 0x2c(r3)
    addi r4, r4, 0x1
    cmpwi r0, 0x3
    beq lbl_801D38C0
    bge lbl_801D38C4
    cmpwi r0, 0x2
    bge lbl_801D38B8
    b lbl_801D38C4
lbl_801D38B8:
    mr r5, r4
    b lbl_801D38C4
lbl_801D38C0:
    mr r7, r4
lbl_801D38C4:
    lbz r0, 0x4c(r3)
    cmpwi r0, 0x3
    beq lbl_801D38E8
    bge lbl_801D38EC
    cmpwi r0, 0x2
    bge lbl_801D38E0
    b lbl_801D38EC
lbl_801D38E0:
    mr r6, r4
    b lbl_801D38EC
lbl_801D38E8:
    mr r8, r4
lbl_801D38EC:
    addi r3, r3, 0x10
    addi r4, r4, 0x1
    bdnz lbl_801D3848
    cmpwi r5, -0x1
    bne lbl_801D3918
    cmpwi r6, -0x1
    bne lbl_801D3918
    li r3, 0x0
    li r0, 0xff
    stw r3, 0x64(r30)
    stb r0, 0x1e(r30)
lbl_801D3918:
    cmpwi r7, -0x1
    bne lbl_801D3934
    cmpwi r8, -0x1
    bne lbl_801D3934
    li r0, 0xff
    stb r0, 0x68(r30)
    stb r0, 0x1f(r30)
lbl_801D3934:
    lbz r4, 0x19(r30)
    li r0, 0x0
    cmplwi r4, 0xff
    beq lbl_801D3964
    subi r3, r4, 0xe
    clrlwi r3, r3, 24
    cmplwi r3, 0x1
    ble lbl_801D3964
    cmplwi r4, 0x0
    beq lbl_801D3964
    cmplwi r4, 0x1
    bne lbl_801D3CC0
lbl_801D3964:
    lbz r3, 0xd(r30)
    cmplwi r3, 0xff
    beq lbl_801D39BC
    lwz r3, 0x8(r30)
    cmpwi r3, 0x0
    bne lbl_801D39BC
    li r0, 0xff
    mr r29, r30
    stb r0, 0xd(r30)
    li r28, 0x0
lbl_801D398C:
    lwz r3, 0x28(r29)
    lbz r4, 0x25(r29)
    bl HSD_TExpUnref
    lwz r3, lbl_80276F60(r13)
    addi r28, r28, 0x1
    lwz r0, lbl_80276F64(r13)
    cmpwi r28, 0x4
    stw r3, 0x24(r29)
    stw r0, 0x28(r29)
    addi r29, r29, 0x8
    blt lbl_801D398C
    li r0, 0x1
lbl_801D39BC:
    lbz r3, 0xd(r30)
    cmplwi r3, 0xf
    bgt lbl_801D3CC0
    lis r4, jumptable_8021B6B0@ha
    slwi r3, r3, 2
    addi r4, r4, jumptable_8021B6B0@l
    lwzx r3, r4, r3
    mtctr r3
    bctr
    lbz r3, 0x35(r30)
    cmplwi r3, 0x7
    bne lbl_801D3A58
    lbz r4, 0x2d(r30)
    cmplwi r4, 0x7
    beq lbl_801D3A14
    lwz r3, 0x30(r30)
    bl HSD_TExpUnref
    lwz r4, lbl_80276F60(r13)
    li r0, 0x1
    lwz r3, lbl_80276F64(r13)
    stw r4, 0x2c(r30)
    stw r3, 0x30(r30)
lbl_801D3A14:
    lbz r3, 0xd(r30)
    cmplwi r3, 0x0
    bne lbl_801D3A58
    lbz r3, 0x3d(r30)
    cmplwi r3, 0x7
    bne lbl_801D3A58
    lwz r5, 0x24(r30)
    li r3, 0x1
    lwz r4, 0x28(r30)
    li r0, 0x1
    stw r5, 0x3c(r30)
    stw r4, 0x40(r30)
    lwz r5, lbl_80276F60(r13)
    lwz r4, lbl_80276F64(r13)
    stw r5, 0x24(r30)
    stw r4, 0x28(r30)
    stb r3, 0xe(r30)
lbl_801D3A58:
    lbz r3, 0x35(r30)
    cmplwi r3, 0x8
    bne lbl_801D3AD8
    lbz r4, 0x25(r30)
    cmplwi r4, 0x7
    beq lbl_801D3A8C
    lwz r3, 0x28(r30)
    bl HSD_TExpUnref
    lwz r4, lbl_80276F60(r13)
    li r0, 0x1
    lwz r3, lbl_80276F64(r13)
    stw r4, 0x24(r30)
    stw r3, 0x28(r30)
lbl_801D3A8C:
    lbz r3, 0xd(r30)
    cmplwi r3, 0x0
    bne lbl_801D3AD8
    lbz r3, 0x3d(r30)
    cmplwi r3, 0x7
    bne lbl_801D3AD8
    lwz r4, 0x2c(r30)
    li r0, 0x1
    lwz r3, 0x30(r30)
    stw r4, 0x3c(r30)
    stw r3, 0x40(r30)
    lwz r4, lbl_80276F60(r13)
    lwz r3, lbl_80276F64(r13)
    stw r4, 0x2c(r30)
    stw r3, 0x30(r30)
    lwz r4, lbl_80276F60(r13)
    lwz r3, lbl_80276F64(r13)
    stw r4, 0x34(r30)
    stw r3, 0x38(r30)
lbl_801D3AD8:
    lbz r3, 0x25(r30)
    cmplwi r3, 0x7
    bne lbl_801D3B24
    lbz r3, 0x2d(r30)
    cmplwi r3, 0x8
    bne lbl_801D3B24
    lwz r4, 0x34(r30)
    li r0, 0x1
    lwz r3, 0x38(r30)
    stw r4, 0x24(r30)
    stw r3, 0x28(r30)
    lwz r4, lbl_80276F60(r13)
    lwz r3, lbl_80276F64(r13)
    stw r4, 0x2c(r30)
    stw r3, 0x30(r30)
    lwz r4, lbl_80276F60(r13)
    lwz r3, lbl_80276F64(r13)
    stw r4, 0x34(r30)
    stw r3, 0x38(r30)
lbl_801D3B24:
    lbz r3, 0x25(r30)
    cmplwi r3, 0x7
    bne lbl_801D3CC0
    lbz r3, 0x2d(r30)
    cmplwi r3, 0x7
    bne lbl_801D3CC0
    lbz r3, 0x3d(r30)
    cmplwi r3, 0x7
    bne lbl_801D3CC0
    lbz r3, 0xf(r30)
    cmplwi r3, 0x0
    bne lbl_801D3CC0
    li r0, 0xff
    stb r0, 0xd(r30)
    lwz r3, 0x38(r30)
    lbz r4, 0x35(r30)
    bl HSD_TExpUnref
    lwz r4, lbl_80276F60(r13)
    li r0, 0x1
    lwz r3, lbl_80276F64(r13)
    stw r4, 0x34(r30)
    stw r3, 0x38(r30)
    b lbl_801D3CC0
    lbz r3, 0x35(r30)
    cmplwi r3, 0x7
    bne lbl_801D3BD4
    li r0, 0x0
    stb r0, 0xd(r30)
    lwz r3, 0x28(r30)
    lbz r4, 0x25(r30)
    bl HSD_TExpUnref
    lwz r3, lbl_80276F60(r13)
    lwz r0, lbl_80276F64(r13)
    stw r3, 0x24(r30)
    stw r0, 0x28(r30)
    lwz r3, 0x30(r30)
    lbz r4, 0x2d(r30)
    bl HSD_TExpUnref
    lwz r4, lbl_80276F60(r13)
    li r0, 0x1
    lwz r3, lbl_80276F64(r13)
    stw r4, 0x2c(r30)
    stw r3, 0x30(r30)
    b lbl_801D3CC0
lbl_801D3BD4:
    lbz r3, 0x25(r30)
    cmplwi r3, 0x7
    bne lbl_801D3CC0
    li r0, 0x0
    stb r0, 0xd(r30)
    lwz r3, 0x30(r30)
    lbz r4, 0x2d(r30)
    bl HSD_TExpUnref
    lwz r3, lbl_80276F60(r13)
    lwz r0, lbl_80276F64(r13)
    stw r3, 0x2c(r30)
    stw r0, 0x30(r30)
    lwz r3, 0x38(r30)
    lbz r4, 0x35(r30)
    bl HSD_TExpUnref
    lwz r4, lbl_80276F60(r13)
    li r0, 0x1
    lwz r3, lbl_80276F64(r13)
    stw r4, 0x34(r30)
    stw r3, 0x38(r30)
    b lbl_801D3CC0
    lbz r3, 0x35(r30)
    cmplwi r3, 0x7
    bne lbl_801D3C7C
    li r0, 0x0
    stb r0, 0xd(r30)
    lwz r3, 0x28(r30)
    lbz r4, 0x25(r30)
    bl HSD_TExpUnref
    lwz r3, lbl_80276F60(r13)
    lwz r0, lbl_80276F64(r13)
    stw r3, 0x24(r30)
    stw r0, 0x28(r30)
    lwz r3, 0x30(r30)
    lbz r4, 0x2d(r30)
    bl HSD_TExpUnref
    lwz r4, lbl_80276F60(r13)
    li r0, 0x1
    lwz r3, lbl_80276F64(r13)
    stw r4, 0x2c(r30)
    stw r3, 0x30(r30)
    b lbl_801D3CC0
lbl_801D3C7C:
    lbz r3, 0x25(r30)
    cmplwi r3, 0x7
    bne lbl_801D3CC0
    lbz r3, 0x2d(r30)
    cmplwi r3, 0x7
    bne lbl_801D3CC0
    li r3, 0x0
    li r0, 0x1
    stb r3, 0xd(r30)
    lwz r4, 0x34(r30)
    lwz r3, 0x38(r30)
    stw r4, 0x24(r30)
    stw r3, 0x28(r30)
    lwz r4, lbl_80276F60(r13)
    lwz r3, lbl_80276F64(r13)
    stw r4, 0x34(r30)
    stw r3, 0x38(r30)
lbl_801D3CC0:
    lbz r3, 0x19(r30)
    cmplwi r3, 0xff
    beq lbl_801D3D18
    lwz r3, 0x14(r30)
    cmpwi r3, 0x0
    bne lbl_801D3D18
    li r0, 0xff
    mr r29, r30
    stb r0, 0x19(r30)
    li r28, 0x0
lbl_801D3CE8:
    lwz r3, 0x48(r29)
    lbz r4, 0x45(r29)
    bl HSD_TExpUnref
    lwz r3, lbl_80276F60(r13)
    addi r28, r28, 0x1
    lwz r0, lbl_80276F64(r13)
    cmpwi r28, 0x4
    stw r3, 0x44(r29)
    stw r0, 0x48(r29)
    addi r29, r29, 0x8
    blt lbl_801D3CE8
    li r0, 0x1
lbl_801D3D18:
    lbz r3, 0x19(r30)
    cmpwi r3, 0xe
    beq lbl_801D3ECC
    bge lbl_801D3D48
    cmpwi r3, 0x2
    bge lbl_801D3D3C
    cmpwi r3, 0x0
    bge lbl_801D3D54
    b lbl_801D400C
lbl_801D3D3C:
    cmpwi r3, 0x8
    bge lbl_801D3E78
    b lbl_801D400C
lbl_801D3D48:
    cmpwi r3, 0x10
    bge lbl_801D400C
    b lbl_801D3F74
lbl_801D3D54:
    lbz r3, 0x55(r30)
    cmplwi r3, 0x7
    bne lbl_801D3DC4
    lbz r4, 0x4d(r30)
    cmplwi r4, 0x7
    beq lbl_801D3D88
    lwz r3, 0x50(r30)
    bl HSD_TExpUnref
    lwz r4, lbl_80276F60(r13)
    li r0, 0x1
    lwz r3, lbl_80276F64(r13)
    stw r4, 0x4c(r30)
    stw r3, 0x50(r30)
lbl_801D3D88:
    lbz r3, 0x19(r30)
    cmplwi r3, 0x0
    bne lbl_801D3DC4
    lbz r3, 0x5d(r30)
    cmplwi r3, 0x7
    bne lbl_801D3DC4
    lwz r4, 0x44(r30)
    li r0, 0x1
    lwz r3, 0x48(r30)
    stw r4, 0x5c(r30)
    stw r3, 0x60(r30)
    lwz r4, lbl_80276F60(r13)
    lwz r3, lbl_80276F64(r13)
    stw r4, 0x44(r30)
    stw r3, 0x48(r30)
lbl_801D3DC4:
    lbz r3, 0x55(r30)
    cmplwi r3, 0x8
    bne lbl_801D3E44
    lbz r4, 0x45(r30)
    cmplwi r4, 0x7
    beq lbl_801D3DF8
    lwz r3, 0x48(r30)
    bl HSD_TExpUnref
    lwz r4, lbl_80276F60(r13)
    li r0, 0x1
    lwz r3, lbl_80276F64(r13)
    stw r4, 0x44(r30)
    stw r3, 0x48(r30)
lbl_801D3DF8:
    lbz r3, 0x19(r30)
    cmplwi r3, 0x0
    bne lbl_801D3E44
    lbz r3, 0x5d(r30)
    cmplwi r3, 0x7
    bne lbl_801D3E44
    lwz r4, 0x4c(r30)
    li r0, 0x1
    lwz r3, 0x50(r30)
    stw r4, 0x5c(r30)
    stw r3, 0x60(r30)
    lwz r4, lbl_80276F60(r13)
    lwz r3, lbl_80276F64(r13)
    stw r4, 0x4c(r30)
    stw r3, 0x50(r30)
    lwz r4, lbl_80276F60(r13)
    lwz r3, lbl_80276F64(r13)
    stw r4, 0x54(r30)
    stw r3, 0x58(r30)
lbl_801D3E44:
    lbz r3, 0x45(r30)
    cmplwi r3, 0x7
    bne lbl_801D400C
    lbz r3, 0x4d(r30)
    cmplwi r3, 0x7
    bne lbl_801D400C
    lbz r3, 0x5d(r30)
    cmplwi r3, 0x7
    bne lbl_801D400C
    li r3, 0xff
    li r0, 0x1
    stb r3, 0x19(r30)
    b lbl_801D400C
lbl_801D3E78:
    lbz r3, 0x55(r30)
    cmplwi r3, 0x7
    bne lbl_801D400C
    li r0, 0x0
    stb r0, 0x19(r30)
    lwz r3, 0x48(r30)
    lbz r4, 0x45(r30)
    bl HSD_TExpUnref
    lwz r3, lbl_80276F60(r13)
    lwz r0, lbl_80276F64(r13)
    stw r3, 0x44(r30)
    stw r0, 0x48(r30)
    lwz r3, 0x50(r30)
    lbz r4, 0x4d(r30)
    bl HSD_TExpUnref
    lwz r4, lbl_80276F60(r13)
    li r0, 0x1
    lwz r3, lbl_80276F64(r13)
    stw r4, 0x4c(r30)
    stw r3, 0x50(r30)
    b lbl_801D400C
lbl_801D3ECC:
    lbz r3, 0x55(r30)
    cmplwi r3, 0x7
    bne lbl_801D3F20
    li r0, 0x0
    stb r0, 0x19(r30)
    lwz r3, 0x48(r30)
    lbz r4, 0x45(r30)
    bl HSD_TExpUnref
    lwz r3, lbl_80276F60(r13)
    lwz r0, lbl_80276F64(r13)
    stw r3, 0x44(r30)
    stw r0, 0x48(r30)
    lwz r3, 0x50(r30)
    lbz r4, 0x4d(r30)
    bl HSD_TExpUnref
    lwz r4, lbl_80276F60(r13)
    li r0, 0x1
    lwz r3, lbl_80276F64(r13)
    stw r4, 0x4c(r30)
    stw r3, 0x50(r30)
    b lbl_801D400C
lbl_801D3F20:
    lbz r3, 0x45(r30)
    cmplwi r3, 0x7
    bne lbl_801D400C
    li r0, 0x0
    stb r0, 0x19(r30)
    lwz r3, 0x50(r30)
    lbz r4, 0x4d(r30)
    bl HSD_TExpUnref
    lwz r3, lbl_80276F60(r13)
    lwz r0, lbl_80276F64(r13)
    stw r3, 0x4c(r30)
    stw r0, 0x50(r30)
    lwz r3, 0x58(r30)
    lbz r4, 0x55(r30)
    bl HSD_TExpUnref
    lwz r4, lbl_80276F60(r13)
    li r0, 0x1
    lwz r3, lbl_80276F64(r13)
    stw r4, 0x54(r30)
    stw r3, 0x58(r30)
    b lbl_801D400C
lbl_801D3F74:
    lbz r3, 0x55(r30)
    cmplwi r3, 0x7
    bne lbl_801D3FC8
    li r0, 0x0
    stb r0, 0x19(r30)
    lwz r3, 0x48(r30)
    lbz r4, 0x45(r30)
    bl HSD_TExpUnref
    lwz r3, lbl_80276F60(r13)
    lwz r0, lbl_80276F64(r13)
    stw r3, 0x44(r30)
    stw r0, 0x48(r30)
    lwz r3, 0x50(r30)
    lbz r4, 0x4d(r30)
    bl HSD_TExpUnref
    lwz r4, lbl_80276F60(r13)
    li r0, 0x1
    lwz r3, lbl_80276F64(r13)
    stw r4, 0x4c(r30)
    stw r3, 0x50(r30)
    b lbl_801D400C
lbl_801D3FC8:
    lbz r3, 0x45(r30)
    cmplwi r3, 0x7
    bne lbl_801D400C
    lbz r3, 0x4d(r30)
    cmplwi r3, 0x7
    bne lbl_801D400C
    li r3, 0x0
    li r0, 0x1
    stb r3, 0x19(r30)
    lwz r4, 0x54(r30)
    lwz r3, 0x58(r30)
    stw r4, 0x44(r30)
    stw r3, 0x48(r30)
    lwz r4, lbl_80276F60(r13)
    lwz r3, lbl_80276F64(r13)
    stw r4, 0x54(r30)
    stw r3, 0x58(r30)
lbl_801D400C:
    cmpwi r0, 0x0
    beq lbl_801D4018
    li r31, 0x1
lbl_801D4018:
    cmpwi r0, 0x0
    bne lbl_801D3828
    lwz r0, 0x24(r1)
    mr r3, r31
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void SimplifyByMerge() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    addi r11, r1, 0x50
    bl _savegpr_20
    mr r27, r3
    li r31, 0x0
lbl_801D4060:
    lbz r7, 0xd(r27)
    li r30, 0x0
    cmplwi r7, 0x0
    beq lbl_801D4078
    cmplwi r7, 0x1
    bne lbl_801D45E0
lbl_801D4078:
    lbz r0, 0x35(r27)
    cmplwi r0, 0x7
    bne lbl_801D45E0
    lbz r3, 0x24(r27)
    lwz r4, 0x28(r27)
    lbz r0, 0x25(r27)
    cmplwi r3, 0x1
    mr r25, r4
    mr r26, r0
    bne lbl_801D4198
    cmplwi r0, 0x1
    bne lbl_801D4198
    lbz r5, 0x11(r4)
    cmplwi r5, 0x0
    bne lbl_801D4198
    lbz r5, 0x3d(r4)
    cmplwi r5, 0x7
    bne lbl_801D4198
    lwz r6, 0x64(r27)
    cmplwi r6, 0x0
    beq lbl_801D40E8
    lwz r5, 0x64(r4)
    cmplwi r5, 0x0
    beq lbl_801D40E8
    cmplw r6, r5
    beq lbl_801D40E8
    li r5, 0x1
    b lbl_801D4114
lbl_801D40E8:
    lbz r6, 0x68(r27)
    cmplwi r6, 0xff
    beq lbl_801D4110
    lbz r5, 0x68(r25)
    cmplwi r5, 0xff
    beq lbl_801D4110
    cmplw r6, r5
    beq lbl_801D4110
    li r5, 0x1
    b lbl_801D4114
lbl_801D4110:
    li r5, 0x0
lbl_801D4114:
    cmpwi r5, 0x0
    bne lbl_801D4198
    cmplwi r3, 0x4
    li r6, 0x0
    beq lbl_801D414C
    lbz r5, 0x2c(r27)
    cmplwi r5, 0x4
    beq lbl_801D414C
    lbz r5, 0x34(r27)
    cmplwi r5, 0x4
    beq lbl_801D414C
    lbz r5, 0x3c(r27)
    cmplwi r5, 0x4
    bne lbl_801D4150
lbl_801D414C:
    li r6, 0x1
lbl_801D4150:
    cmpwi r6, 0x0
    beq lbl_801D4318
    lbz r5, 0x24(r25)
    li r6, 0x0
    cmplwi r5, 0x4
    beq lbl_801D418C
    lbz r5, 0x2c(r25)
    cmplwi r5, 0x4
    beq lbl_801D418C
    lbz r5, 0x34(r25)
    cmplwi r5, 0x4
    beq lbl_801D418C
    lbz r5, 0x3c(r25)
    cmplwi r5, 0x4
    bne lbl_801D4190
lbl_801D418C:
    li r6, 0x1
lbl_801D4190:
    cmpwi r6, 0x0
    beq lbl_801D4318
lbl_801D4198:
    lbz r5, 0x3d(r27)
    cmplwi r7, 0x0
    lwz r25, 0x40(r27)
    mr r26, r5
    bne lbl_801D45E0
    lbz r7, 0x3c(r27)
    cmplwi r7, 0x1
    bne lbl_801D45E0
    cmplwi r5, 0x1
    bne lbl_801D45E0
    lbz r5, 0x11(r25)
    cmplwi r5, 0x0
    bne lbl_801D45E0
    lbz r5, 0x3d(r25)
    cmplwi r5, 0x7
    bne lbl_801D45E0
    lwz r6, 0x64(r27)
    cmplwi r6, 0x0
    beq lbl_801D4200
    lwz r5, 0x64(r25)
    cmplwi r5, 0x0
    beq lbl_801D4200
    cmplw r6, r5
    beq lbl_801D4200
    li r5, 0x1
    b lbl_801D422C
lbl_801D4200:
    lbz r6, 0x68(r27)
    cmplwi r6, 0xff
    beq lbl_801D4228
    lbz r5, 0x68(r25)
    cmplwi r5, 0xff
    beq lbl_801D4228
    cmplw r6, r5
    beq lbl_801D4228
    li r5, 0x1
    b lbl_801D422C
lbl_801D4228:
    li r5, 0x0
lbl_801D422C:
    cmpwi r5, 0x0
    bne lbl_801D45E0
    cmplwi r3, 0x4
    li r6, 0x0
    beq lbl_801D4260
    lbz r5, 0x2c(r27)
    cmplwi r5, 0x4
    beq lbl_801D4260
    lbz r5, 0x34(r27)
    cmplwi r5, 0x4
    beq lbl_801D4260
    cmplwi r7, 0x4
    bne lbl_801D4264
lbl_801D4260:
    li r6, 0x1
lbl_801D4264:
    cmpwi r6, 0x0
    beq lbl_801D42AC
    lbz r5, 0x24(r25)
    li r6, 0x0
    cmplwi r5, 0x4
    beq lbl_801D42A0
    lbz r5, 0x2c(r25)
    cmplwi r5, 0x4
    beq lbl_801D42A0
    lbz r5, 0x34(r25)
    cmplwi r5, 0x4
    beq lbl_801D42A0
    lbz r5, 0x3c(r25)
    cmplwi r5, 0x4
    bne lbl_801D42A4
lbl_801D42A0:
    li r6, 0x1
lbl_801D42A4:
    cmpwi r6, 0x0
    bne lbl_801D45E0
lbl_801D42AC:
    cmplwi r3, 0x1
    bne lbl_801D42F0
    cmplwi r0, 0x1
    bne lbl_801D42D8
    lbz r0, 0x11(r4)
    cmplwi r0, 0x0
    beq lbl_801D42F0
    lbz r0, 0xe(r4)
    cmplwi r0, 0x1
    bne lbl_801D45E0
    b lbl_801D42F0
lbl_801D42D8:
    lbz r0, 0x1d(r4)
    cmplwi r0, 0x0
    beq lbl_801D42F0
    lbz r0, 0x1a(r4)
    cmplwi r0, 0x1
    bne lbl_801D45E0
lbl_801D42F0:
    lwz r5, 0x24(r27)
    lwz r4, 0x28(r27)
    lwz r3, 0x3c(r27)
    lwz r0, 0x40(r27)
    stw r5, 0x10(r1)
    stw r3, 0x24(r27)
    stw r0, 0x28(r27)
    stw r5, 0x3c(r27)
    stw r4, 0x14(r1)
    stw r4, 0x40(r27)
lbl_801D4318:
    lbz r3, 0x10(r25)
    cmplwi r3, 0x0
    bne lbl_801D43E8
    lbz r0, 0xf(r25)
    lbz r5, 0xf(r27)
    cmpwi r0, 0x2
    lbz r4, 0xd(r27)
    beq lbl_801D4350
    bge lbl_801D4358
    cmpwi r0, 0x1
    bge lbl_801D4348
    b lbl_801D4358
lbl_801D4348:
    li r3, 0x1
    b lbl_801D435C
lbl_801D4350:
    li r3, -0x1
    b lbl_801D435C
lbl_801D4358:
    li r3, 0x0
lbl_801D435C:
    cmpwi r4, 0x1
    bne lbl_801D4368
    neg r3, r3
lbl_801D4368:
    cmpwi r5, 0x2
    beq lbl_801D4388
    bge lbl_801D438C
    cmpwi r5, 0x1
    bge lbl_801D4380
    b lbl_801D438C
lbl_801D4380:
    addi r3, r3, 0x1
    b lbl_801D438C
lbl_801D4388:
    subi r3, r3, 0x1
lbl_801D438C:
    cmpwi r3, 0x0
    beq lbl_801D43B0
    bge lbl_801D43A4
    cmpwi r3, -0x1
    bge lbl_801D43C8
    b lbl_801D43D4
lbl_801D43A4:
    cmpwi r3, 0x2
    bge lbl_801D43D4
    b lbl_801D43BC
lbl_801D43B0:
    li r29, 0x0
    li r0, 0x1
    b lbl_801D43D8
lbl_801D43BC:
    li r29, 0x1
    li r0, 0x1
    b lbl_801D43D8
lbl_801D43C8:
    li r29, 0x2
    li r0, 0x1
    b lbl_801D43D8
lbl_801D43D4:
    li r0, 0x0
lbl_801D43D8:
    cmpwi r0, 0x0
    beq lbl_801D45E0
    lbz r28, 0x10(r27)
    b lbl_801D4514
lbl_801D43E8:
    lbz r0, 0x3d(r27)
    cmplwi r0, 0x7
    bne lbl_801D45E0
    lbz r0, 0xf(r27)
    cmplwi r0, 0x0
    bne lbl_801D45E0
    lbz r0, 0x10(r27)
    cmpwi r0, 0x2
    beq lbl_801D443C
    bge lbl_801D4420
    cmpwi r0, 0x0
    beq lbl_801D442C
    bge lbl_801D4434
    b lbl_801D444C
lbl_801D4420:
    cmpwi r0, 0x4
    bge lbl_801D444C
    b lbl_801D4444
lbl_801D442C:
    li r0, 0x2
    b lbl_801D4450
lbl_801D4434:
    li r0, 0x4
    b lbl_801D4450
lbl_801D443C:
    li r0, 0x8
    b lbl_801D4450
lbl_801D4444:
    li r0, 0x1
    b lbl_801D4450
lbl_801D444C:
    li r0, 0x2
lbl_801D4450:
    cmpwi r3, 0x2
    beq lbl_801D4488
    bge lbl_801D446C
    cmpwi r3, 0x0
    beq lbl_801D4478
    bge lbl_801D4480
    b lbl_801D4498
lbl_801D446C:
    cmpwi r3, 0x4
    bge lbl_801D4498
    b lbl_801D4490
lbl_801D4478:
    li r3, 0x2
    b lbl_801D449C
lbl_801D4480:
    li r3, 0x4
    b lbl_801D449C
lbl_801D4488:
    li r3, 0x8
    b lbl_801D449C
lbl_801D4490:
    li r3, 0x1
    b lbl_801D449C
lbl_801D4498:
    li r3, 0x2
lbl_801D449C:
    mullw r3, r0, r3
    srwi r0, r3, 31
    add r0, r0, r3
    srawi r0, r0, 1
    cmpwi r0, 0x4
    beq lbl_801D44EC
    bge lbl_801D44D0
    cmpwi r0, 0x2
    beq lbl_801D44E4
    bge lbl_801D44FC
    cmpwi r0, 0x1
    bge lbl_801D44DC
    b lbl_801D44FC
lbl_801D44D0:
    cmpwi r0, 0x8
    beq lbl_801D44F4
    b lbl_801D44FC
lbl_801D44DC:
    li r28, 0x3
    b lbl_801D4504
lbl_801D44E4:
    li r28, 0x0
    b lbl_801D4504
lbl_801D44EC:
    li r28, 0x1
    b lbl_801D4504
lbl_801D44F4:
    li r28, 0x2
    b lbl_801D4504
lbl_801D44FC:
    li r0, 0x0
    b lbl_801D4508
lbl_801D4504:
    li r0, 0x1
lbl_801D4508:
    cmpwi r0, 0x0
    beq lbl_801D45E0
    lbz r29, 0xf(r25)
lbl_801D4514:
    lbz r0, 0xd(r27)
    cmplwi r0, 0x1
    bne lbl_801D4534
    lbz r0, 0xd(r25)
    cntlzw r0, r0
    extrwi r0, r0, 8, 19
    stb r0, 0xd(r27)
    b lbl_801D453C
lbl_801D4534:
    lbz r0, 0xd(r25)
    stb r0, 0xd(r27)
lbl_801D453C:
    mr r30, r25
    mr r24, r27
    li r22, 0x0
lbl_801D4548:
    lwz r3, 0x24(r30)
    lwz r0, 0x28(r30)
    stw r3, 0x24(r24)
    stw r0, 0x28(r24)
    lwz r3, 0x28(r24)
    lbz r4, 0x25(r24)
    bl HSD_TExpRef
    addi r22, r22, 0x1
    addi r24, r24, 0x8
    cmpwi r22, 0x3
    addi r30, r30, 0x8
    blt lbl_801D4548
    stb r29, 0xf(r27)
    mr r3, r25
    mr r4, r26
    stb r28, 0x10(r27)
    bl HSD_TExpUnref
    lwz r0, 0x64(r27)
    cmplwi r0, 0x0
    bne lbl_801D45A0
    lwz r0, 0x64(r25)
    stw r0, 0x64(r27)
lbl_801D45A0:
    lbz r0, 0x68(r27)
    cmplwi r0, 0xff
    bne lbl_801D45B4
    lbz r0, 0x68(r25)
    stb r0, 0x68(r27)
lbl_801D45B4:
    lbz r0, 0x1e(r27)
    cmplwi r0, 0xff
    bne lbl_801D45C8
    lbz r0, 0x1e(r25)
    stb r0, 0x1e(r27)
lbl_801D45C8:
    lbz r0, 0x1f(r27)
    cmplwi r0, 0xff
    bne lbl_801D45DC
    lbz r0, 0x1f(r25)
    stb r0, 0x1f(r27)
lbl_801D45DC:
    li r30, 0x1
lbl_801D45E0:
    lbz r4, 0x3c(r27)
    lwz r26, 0x40(r27)
    cmplwi r4, 0x1
    lbz r25, 0x3d(r27)
    bne lbl_801D4C64
    cmplwi r25, 0x1
    bne lbl_801D4C64
    lwz r3, 0x64(r27)
    cmplwi r3, 0x0
    beq lbl_801D4624
    lwz r0, 0x64(r26)
    cmplwi r0, 0x0
    beq lbl_801D4624
    cmplw r3, r0
    beq lbl_801D4624
    li r0, 0x1
    b lbl_801D4650
lbl_801D4624:
    lbz r3, 0x68(r27)
    cmplwi r3, 0xff
    beq lbl_801D464C
    lbz r0, 0x68(r26)
    cmplwi r0, 0xff
    beq lbl_801D464C
    cmplw r3, r0
    beq lbl_801D464C
    li r0, 0x1
    b lbl_801D4650
lbl_801D464C:
    li r0, 0x0
lbl_801D4650:
    cmpwi r0, 0x0
    bne lbl_801D4C64
    lbz r0, 0x24(r27)
    li r3, 0x0
    cmplwi r0, 0x4
    beq lbl_801D4688
    lbz r0, 0x2c(r27)
    cmplwi r0, 0x4
    beq lbl_801D4688
    lbz r0, 0x34(r27)
    cmplwi r0, 0x4
    beq lbl_801D4688
    cmplwi r4, 0x4
    bne lbl_801D468C
lbl_801D4688:
    li r3, 0x1
lbl_801D468C:
    cmpwi r3, 0x0
    beq lbl_801D46D4
    lbz r0, 0x24(r26)
    li r3, 0x0
    cmplwi r0, 0x4
    beq lbl_801D46C8
    lbz r0, 0x2c(r26)
    cmplwi r0, 0x4
    beq lbl_801D46C8
    lbz r0, 0x34(r26)
    cmplwi r0, 0x4
    beq lbl_801D46C8
    lbz r0, 0x3c(r26)
    cmplwi r0, 0x4
    bne lbl_801D46CC
lbl_801D46C8:
    li r3, 0x1
lbl_801D46CC:
    cmpwi r3, 0x0
    bne lbl_801D4C64
lbl_801D46D4:
    lbz r0, 0x11(r26)
    cmplwi r0, 0x0
    beq lbl_801D48F0
    lbz r0, 0xe(r26)
    cmplwi r0, 0x1
    bne lbl_801D48F0
    lbz r0, 0x25(r27)
    cmplwi r0, 0x7
    bne lbl_801D4C64
    lbz r0, 0x35(r27)
    cmplwi r0, 0x7
    bne lbl_801D4C64
    lbz r0, 0xf(r27)
    cmplwi r0, 0x0
    bne lbl_801D4C64
    lbz r3, 0x10(r27)
    cmplwi r3, 0x3
    beq lbl_801D4C64
    cmpwi r3, 0x2
    lbz r0, 0x10(r26)
    beq lbl_801D4758
    bge lbl_801D473C
    cmpwi r3, 0x0
    beq lbl_801D4748
    bge lbl_801D4750
    b lbl_801D4768
lbl_801D473C:
    cmpwi r3, 0x4
    bge lbl_801D4768
    b lbl_801D4760
lbl_801D4748:
    li r3, 0x2
    b lbl_801D476C
lbl_801D4750:
    li r3, 0x4
    b lbl_801D476C
lbl_801D4758:
    li r3, 0x8
    b lbl_801D476C
lbl_801D4760:
    li r3, 0x1
    b lbl_801D476C
lbl_801D4768:
    li r3, 0x2
lbl_801D476C:
    cmpwi r0, 0x2
    beq lbl_801D47A4
    bge lbl_801D4788
    cmpwi r0, 0x0
    beq lbl_801D4794
    bge lbl_801D479C
    b lbl_801D47B4
lbl_801D4788:
    cmpwi r0, 0x4
    bge lbl_801D47B4
    b lbl_801D47AC
lbl_801D4794:
    li r0, 0x2
    b lbl_801D47B8
lbl_801D479C:
    li r0, 0x4
    b lbl_801D47B8
lbl_801D47A4:
    li r0, 0x8
    b lbl_801D47B8
lbl_801D47AC:
    li r0, 0x1
    b lbl_801D47B8
lbl_801D47B4:
    li r0, 0x2
lbl_801D47B8:
    mullw r3, r3, r0
    srwi r0, r3, 31
    add r0, r0, r3
    srawi r0, r0, 1
    cmpwi r0, 0x4
    beq lbl_801D4808
    bge lbl_801D47EC
    cmpwi r0, 0x2
    beq lbl_801D4800
    bge lbl_801D4818
    cmpwi r0, 0x1
    bge lbl_801D47F8
    b lbl_801D4818
lbl_801D47EC:
    cmpwi r0, 0x8
    beq lbl_801D4810
    b lbl_801D4818
lbl_801D47F8:
    li r28, 0x3
    b lbl_801D4820
lbl_801D4800:
    li r28, 0x0
    b lbl_801D4820
lbl_801D4808:
    li r28, 0x1
    b lbl_801D4820
lbl_801D4810:
    li r28, 0x2
    b lbl_801D4820
lbl_801D4818:
    li r0, 0x0
    b lbl_801D4824
lbl_801D4820:
    li r0, 0x1
lbl_801D4824:
    cmpwi r0, 0x0
    beq lbl_801D4C64
    lbz r0, 0xf(r26)
    li r30, 0x1
    stb r0, 0xf(r27)
    stb r28, 0x10(r27)
    lbz r0, 0xe(r27)
    cmplwi r0, 0x1
    beq lbl_801D4850
    lbz r0, 0xe(r26)
    stb r0, 0xe(r27)
lbl_801D4850:
    lwz r0, 0x64(r27)
    cmplwi r0, 0x0
    bne lbl_801D4864
    lwz r0, 0x64(r26)
    stw r0, 0x64(r27)
lbl_801D4864:
    lbz r0, 0x68(r27)
    cmplwi r0, 0xff
    bne lbl_801D4878
    lbz r0, 0x68(r26)
    stb r0, 0x68(r27)
lbl_801D4878:
    lbz r0, 0x1e(r27)
    cmplwi r0, 0xff
    bne lbl_801D488C
    lbz r0, 0x1e(r26)
    stb r0, 0x1e(r27)
lbl_801D488C:
    lbz r0, 0x1f(r27)
    cmplwi r0, 0xff
    bne lbl_801D48A0
    lbz r0, 0x1f(r26)
    stb r0, 0x1f(r27)
lbl_801D48A0:
    mr r24, r27
    li r22, 0x0
lbl_801D48A8:
    lwz r23, 0x28(r24)
    lbz r25, 0x25(r24)
    lwz r3, 0x24(r26)
    lwz r0, 0x28(r26)
    stw r3, 0x24(r24)
    stw r0, 0x28(r24)
    lwz r3, 0x28(r24)
    lbz r4, 0x25(r24)
    bl HSD_TExpRef
    mr r3, r23
    mr r4, r25
    bl HSD_TExpUnref
    addi r22, r22, 0x1
    addi r26, r26, 0x8
    cmpwi r22, 0x4
    addi r24, r24, 0x8
    blt lbl_801D48A8
    b lbl_801D4C64
lbl_801D48F0:
    lbz r3, 0x19(r27)
    cmplwi r3, 0xff
    beq lbl_801D4938
    subi r0, r3, 0xe
    clrlwi r0, r0, 24
    cmplwi r0, 0x1
    ble lbl_801D4938
    cmplwi r3, 0x1
    ble lbl_801D4938
    lbz r0, 0x25(r26)
    cmplwi r0, 0x7
    bne lbl_801D4C64
    lbz r0, 0x2d(r26)
    cmplwi r0, 0x7
    bne lbl_801D4C64
    lbz r0, 0x35(r26)
    cmplwi r0, 0x7
    bne lbl_801D4C64
lbl_801D4938:
    lbz r3, 0x10(r26)
    cmplwi r3, 0x0
    bne lbl_801D4A28
    lbz r0, 0x25(r27)
    cmplwi r0, 0x7
    bne lbl_801D495C
    lbz r0, 0x35(r27)
    cmplwi r0, 0x7
    beq lbl_801D4974
lbl_801D495C:
    lbz r0, 0x25(r26)
    cmplwi r0, 0x7
    bne lbl_801D4C64
    lbz r0, 0x35(r26)
    cmplwi r0, 0x7
    bne lbl_801D4C64
lbl_801D4974:
    lbz r0, 0xf(r26)
    lbz r4, 0xf(r27)
    cmpwi r0, 0x2
    beq lbl_801D499C
    bge lbl_801D49A4
    cmpwi r0, 0x1
    bge lbl_801D4994
    b lbl_801D49A4
lbl_801D4994:
    li r3, 0x1
    b lbl_801D49A8
lbl_801D499C:
    li r3, -0x1
    b lbl_801D49A8
lbl_801D49A4:
    li r3, 0x0
lbl_801D49A8:
    cmpwi r4, 0x2
    beq lbl_801D49C8
    bge lbl_801D49CC
    cmpwi r4, 0x1
    bge lbl_801D49C0
    b lbl_801D49CC
lbl_801D49C0:
    addi r3, r3, 0x1
    b lbl_801D49CC
lbl_801D49C8:
    subi r3, r3, 0x1
lbl_801D49CC:
    cmpwi r3, 0x0
    beq lbl_801D49F0
    bge lbl_801D49E4
    cmpwi r3, -0x1
    bge lbl_801D4A08
    b lbl_801D4A14
lbl_801D49E4:
    cmpwi r3, 0x2
    bge lbl_801D4A14
    b lbl_801D49FC
lbl_801D49F0:
    li r29, 0x0
    li r0, 0x1
    b lbl_801D4A18
lbl_801D49FC:
    li r29, 0x1
    li r0, 0x1
    b lbl_801D4A18
lbl_801D4A08:
    li r29, 0x2
    li r0, 0x1
    b lbl_801D4A18
lbl_801D4A14:
    li r0, 0x0
lbl_801D4A18:
    cmpwi r0, 0x0
    beq lbl_801D4C64
    lbz r28, 0x10(r27)
    b lbl_801D4B6C
lbl_801D4A28:
    lbz r0, 0x25(r27)
    cmplwi r0, 0x7
    bne lbl_801D4C64
    lbz r0, 0x2d(r27)
    cmplwi r0, 0x7
    bne lbl_801D4C64
    lbz r0, 0x35(r27)
    cmplwi r0, 0x7
    bne lbl_801D4C64
    lbz r0, 0xf(r27)
    cmplwi r0, 0x0
    bne lbl_801D4C64
    lbz r0, 0x10(r27)
    cmpwi r0, 0x2
    beq lbl_801D4A94
    bge lbl_801D4A78
    cmpwi r0, 0x0
    beq lbl_801D4A84
    bge lbl_801D4A8C
    b lbl_801D4AA4
lbl_801D4A78:
    cmpwi r0, 0x4
    bge lbl_801D4AA4
    b lbl_801D4A9C
lbl_801D4A84:
    li r0, 0x2
    b lbl_801D4AA8
lbl_801D4A8C:
    li r0, 0x4
    b lbl_801D4AA8
lbl_801D4A94:
    li r0, 0x8
    b lbl_801D4AA8
lbl_801D4A9C:
    li r0, 0x1
    b lbl_801D4AA8
lbl_801D4AA4:
    li r0, 0x2
lbl_801D4AA8:
    cmpwi r3, 0x2
    beq lbl_801D4AE0
    bge lbl_801D4AC4
    cmpwi r3, 0x0
    beq lbl_801D4AD0
    bge lbl_801D4AD8
    b lbl_801D4AF0
lbl_801D4AC4:
    cmpwi r3, 0x4
    bge lbl_801D4AF0
    b lbl_801D4AE8
lbl_801D4AD0:
    li r3, 0x2
    b lbl_801D4AF4
lbl_801D4AD8:
    li r3, 0x4
    b lbl_801D4AF4
lbl_801D4AE0:
    li r3, 0x8
    b lbl_801D4AF4
lbl_801D4AE8:
    li r3, 0x1
    b lbl_801D4AF4
lbl_801D4AF0:
    li r3, 0x2
lbl_801D4AF4:
    mullw r3, r0, r3
    srwi r0, r3, 31
    add r0, r0, r3
    srawi r0, r0, 1
    cmpwi r0, 0x4
    beq lbl_801D4B44
    bge lbl_801D4B28
    cmpwi r0, 0x2
    beq lbl_801D4B3C
    bge lbl_801D4B54
    cmpwi r0, 0x1
    bge lbl_801D4B34
    b lbl_801D4B54
lbl_801D4B28:
    cmpwi r0, 0x8
    beq lbl_801D4B4C
    b lbl_801D4B54
lbl_801D4B34:
    li r28, 0x3
    b lbl_801D4B5C
lbl_801D4B3C:
    li r28, 0x0
    b lbl_801D4B5C
lbl_801D4B44:
    li r28, 0x1
    b lbl_801D4B5C
lbl_801D4B4C:
    li r28, 0x2
    b lbl_801D4B5C
lbl_801D4B54:
    li r0, 0x0
    b lbl_801D4B60
lbl_801D4B5C:
    li r0, 0x1
lbl_801D4B60:
    cmpwi r0, 0x0
    beq lbl_801D4C64
    lbz r29, 0xf(r26)
lbl_801D4B6C:
    lwz r3, 0x3c(r26)
    li r30, 0x1
    lwz r0, 0x40(r26)
    stw r3, 0x3c(r27)
    stw r0, 0x40(r27)
    lwz r3, 0x40(r27)
    lbz r4, 0x3d(r27)
    bl HSD_TExpRef
    stb r29, 0xf(r27)
    stb r28, 0x10(r27)
    lwz r0, 0x64(r27)
    cmplwi r0, 0x0
    bne lbl_801D4BA8
    lwz r0, 0x64(r26)
    stw r0, 0x64(r27)
lbl_801D4BA8:
    lbz r0, 0x68(r27)
    cmplwi r0, 0xff
    bne lbl_801D4BBC
    lbz r0, 0x68(r26)
    stb r0, 0x68(r27)
lbl_801D4BBC:
    lbz r0, 0x1e(r27)
    cmplwi r0, 0xff
    bne lbl_801D4BD0
    lbz r0, 0x1e(r26)
    stb r0, 0x1e(r27)
lbl_801D4BD0:
    lbz r0, 0x1f(r27)
    cmplwi r0, 0xff
    bne lbl_801D4BE4
    lbz r0, 0x1f(r26)
    stb r0, 0x1f(r27)
lbl_801D4BE4:
    lbz r0, 0x25(r26)
    cmplwi r0, 0x7
    bne lbl_801D4C08
    lbz r0, 0x2d(r26)
    cmplwi r0, 0x7
    bne lbl_801D4C08
    lbz r0, 0x35(r26)
    cmplwi r0, 0x7
    beq lbl_801D4C58
lbl_801D4C08:
    mr r24, r27
    mr r23, r26
    li r22, 0x0
lbl_801D4C14:
    lwz r21, 0x28(r24)
    lbz r20, 0x25(r24)
    lwz r3, 0x24(r23)
    lwz r0, 0x28(r23)
    stw r3, 0x24(r24)
    stw r0, 0x28(r24)
    lwz r3, 0x28(r24)
    lbz r4, 0x25(r24)
    bl HSD_TExpRef
    mr r3, r21
    mr r4, r20
    bl HSD_TExpUnref
    addi r22, r22, 0x1
    addi r23, r23, 0x8
    cmpwi r22, 0x3
    addi r24, r24, 0x8
    blt lbl_801D4C14
lbl_801D4C58:
    mr r3, r26
    mr r4, r25
    bl HSD_TExpUnref
lbl_801D4C64:
    lbz r6, 0x19(r27)
    cmplwi r6, 0x0
    beq lbl_801D4C78
    cmplwi r6, 0x1
    bne lbl_801D51A8
lbl_801D4C78:
    lbz r0, 0x55(r27)
    cmplwi r0, 0x7
    bne lbl_801D51A8
    lbz r0, 0x44(r27)
    lwz r3, 0x48(r27)
    cmplwi r0, 0x1
    lbz r25, 0x45(r27)
    mr r26, r3
    bne lbl_801D4D8C
    lbz r4, 0x1d(r3)
    cmplwi r4, 0x0
    bne lbl_801D4D8C
    lbz r4, 0x5d(r3)
    cmplwi r4, 0x7
    bne lbl_801D4D8C
    lwz r5, 0x64(r27)
    cmplwi r5, 0x0
    beq lbl_801D4CDC
    lwz r4, 0x64(r3)
    cmplwi r4, 0x0
    beq lbl_801D4CDC
    cmplw r5, r4
    beq lbl_801D4CDC
    li r4, 0x1
    b lbl_801D4D08
lbl_801D4CDC:
    lbz r5, 0x68(r27)
    cmplwi r5, 0xff
    beq lbl_801D4D04
    lbz r4, 0x68(r26)
    cmplwi r4, 0xff
    beq lbl_801D4D04
    cmplw r5, r4
    beq lbl_801D4D04
    li r4, 0x1
    b lbl_801D4D08
lbl_801D4D04:
    li r4, 0x0
lbl_801D4D08:
    cmpwi r4, 0x0
    bne lbl_801D4D8C
    cmplwi r0, 0x4
    li r5, 0x0
    beq lbl_801D4D40
    lbz r4, 0x4c(r27)
    cmplwi r4, 0x4
    beq lbl_801D4D40
    lbz r4, 0x54(r27)
    cmplwi r4, 0x4
    beq lbl_801D4D40
    lbz r4, 0x5c(r27)
    cmplwi r4, 0x4
    bne lbl_801D4D44
lbl_801D4D40:
    li r5, 0x1
lbl_801D4D44:
    cmpwi r5, 0x0
    beq lbl_801D4EE0
    lbz r4, 0x44(r26)
    li r5, 0x0
    cmplwi r4, 0x4
    beq lbl_801D4D80
    lbz r4, 0x4c(r26)
    cmplwi r4, 0x4
    beq lbl_801D4D80
    lbz r4, 0x54(r26)
    cmplwi r4, 0x4
    beq lbl_801D4D80
    lbz r4, 0x5c(r26)
    cmplwi r4, 0x4
    bne lbl_801D4D84
lbl_801D4D80:
    li r5, 0x1
lbl_801D4D84:
    cmpwi r5, 0x0
    beq lbl_801D4EE0
lbl_801D4D8C:
    cmplwi r6, 0x0
    lwz r26, 0x60(r27)
    lbz r25, 0x5d(r27)
    bne lbl_801D51A8
    lbz r4, 0x5c(r27)
    cmplwi r4, 0x1
    bne lbl_801D51A8
    lbz r4, 0x1d(r26)
    cmplwi r4, 0x0
    bne lbl_801D51A8
    lbz r4, 0x5d(r26)
    cmplwi r4, 0x7
    bne lbl_801D51A8
    lwz r5, 0x64(r27)
    cmplwi r5, 0x0
    beq lbl_801D4DE8
    lwz r4, 0x64(r26)
    cmplwi r4, 0x0
    beq lbl_801D4DE8
    cmplw r5, r4
    beq lbl_801D4DE8
    li r4, 0x1
    b lbl_801D4E14
lbl_801D4DE8:
    lbz r5, 0x68(r27)
    cmplwi r5, 0xff
    beq lbl_801D4E10
    lbz r4, 0x68(r26)
    cmplwi r4, 0xff
    beq lbl_801D4E10
    cmplw r5, r4
    beq lbl_801D4E10
    li r4, 0x1
    b lbl_801D4E14
lbl_801D4E10:
    li r4, 0x0
lbl_801D4E14:
    cmpwi r4, 0x0
    bne lbl_801D51A8
    lbz r6, 0x44(r26)
    li r5, 0x0
    cmplwi r6, 0x4
    beq lbl_801D4E50
    lbz r4, 0x4c(r26)
    cmplwi r4, 0x4
    beq lbl_801D4E50
    lbz r4, 0x54(r26)
    cmplwi r4, 0x4
    beq lbl_801D4E50
    lbz r4, 0x5c(r26)
    cmplwi r4, 0x4
    bne lbl_801D4E54
lbl_801D4E50:
    li r5, 0x1
lbl_801D4E54:
    cmpwi r5, 0x0
    beq lbl_801D4E98
    cmplwi r6, 0x4
    li r5, 0x0
    beq lbl_801D4E8C
    lbz r4, 0x4c(r26)
    cmplwi r4, 0x4
    beq lbl_801D4E8C
    lbz r4, 0x54(r26)
    cmplwi r4, 0x4
    beq lbl_801D4E8C
    lbz r4, 0x5c(r26)
    cmplwi r4, 0x4
    bne lbl_801D4E90
lbl_801D4E8C:
    li r5, 0x1
lbl_801D4E90:
    cmpwi r5, 0x0
    bne lbl_801D51A8
lbl_801D4E98:
    cmplwi r0, 0x1
    bne lbl_801D4EB8
    lbz r0, 0x1d(r3)
    cmplwi r0, 0x0
    beq lbl_801D4EB8
    lbz r0, 0x1a(r3)
    cmplwi r0, 0x1
    bne lbl_801D51A8
lbl_801D4EB8:
    lwz r5, 0x44(r27)
    lwz r4, 0x48(r27)
    lwz r3, 0x5c(r27)
    lwz r0, 0x60(r27)
    stw r5, 0x8(r1)
    stw r3, 0x44(r27)
    stw r0, 0x48(r27)
    stw r5, 0x5c(r27)
    stw r4, 0xc(r1)
    stw r4, 0x60(r27)
lbl_801D4EE0:
    lbz r3, 0x1c(r26)
    cmplwi r3, 0x0
    bne lbl_801D4FB0
    lbz r0, 0x1b(r26)
    lbz r5, 0x1b(r27)
    cmpwi r0, 0x2
    lbz r4, 0x19(r27)
    beq lbl_801D4F18
    bge lbl_801D4F20
    cmpwi r0, 0x1
    bge lbl_801D4F10
    b lbl_801D4F20
lbl_801D4F10:
    li r3, 0x1
    b lbl_801D4F24
lbl_801D4F18:
    li r3, -0x1
    b lbl_801D4F24
lbl_801D4F20:
    li r3, 0x0
lbl_801D4F24:
    cmpwi r4, 0x1
    bne lbl_801D4F30
    neg r3, r3
lbl_801D4F30:
    cmpwi r5, 0x2
    beq lbl_801D4F50
    bge lbl_801D4F54
    cmpwi r5, 0x1
    bge lbl_801D4F48
    b lbl_801D4F54
lbl_801D4F48:
    addi r3, r3, 0x1
    b lbl_801D4F54
lbl_801D4F50:
    subi r3, r3, 0x1
lbl_801D4F54:
    cmpwi r3, 0x0
    beq lbl_801D4F78
    bge lbl_801D4F6C
    cmpwi r3, -0x1
    bge lbl_801D4F90
    b lbl_801D4F9C
lbl_801D4F6C:
    cmpwi r3, 0x2
    bge lbl_801D4F9C
    b lbl_801D4F84
lbl_801D4F78:
    li r29, 0x0
    li r0, 0x1
    b lbl_801D4FA0
lbl_801D4F84:
    li r29, 0x1
    li r0, 0x1
    b lbl_801D4FA0
lbl_801D4F90:
    li r29, 0x2
    li r0, 0x1
    b lbl_801D4FA0
lbl_801D4F9C:
    li r0, 0x0
lbl_801D4FA0:
    cmpwi r0, 0x0
    beq lbl_801D51A8
    lbz r28, 0x1c(r27)
    b lbl_801D50DC
lbl_801D4FB0:
    lbz r0, 0x5d(r27)
    cmplwi r0, 0x7
    bne lbl_801D51A8
    lbz r0, 0x1b(r27)
    cmplwi r0, 0x0
    bne lbl_801D51A8
    lbz r0, 0x1c(r27)
    cmpwi r0, 0x2
    beq lbl_801D5004
    bge lbl_801D4FE8
    cmpwi r0, 0x0
    beq lbl_801D4FF4
    bge lbl_801D4FFC
    b lbl_801D5014
lbl_801D4FE8:
    cmpwi r0, 0x4
    bge lbl_801D5014
    b lbl_801D500C
lbl_801D4FF4:
    li r0, 0x2
    b lbl_801D5018
lbl_801D4FFC:
    li r0, 0x4
    b lbl_801D5018
lbl_801D5004:
    li r0, 0x8
    b lbl_801D5018
lbl_801D500C:
    li r0, 0x1
    b lbl_801D5018
lbl_801D5014:
    li r0, 0x2
lbl_801D5018:
    cmpwi r3, 0x2
    beq lbl_801D5050
    bge lbl_801D5034
    cmpwi r3, 0x0
    beq lbl_801D5040
    bge lbl_801D5048
    b lbl_801D5060
lbl_801D5034:
    cmpwi r3, 0x4
    bge lbl_801D5060
    b lbl_801D5058
lbl_801D5040:
    li r3, 0x2
    b lbl_801D5064
lbl_801D5048:
    li r3, 0x4
    b lbl_801D5064
lbl_801D5050:
    li r3, 0x8
    b lbl_801D5064
lbl_801D5058:
    li r3, 0x1
    b lbl_801D5064
lbl_801D5060:
    li r3, 0x2
lbl_801D5064:
    mullw r3, r0, r3
    srwi r0, r3, 31
    add r0, r0, r3
    srawi r0, r0, 1
    cmpwi r0, 0x4
    beq lbl_801D50B4
    bge lbl_801D5098
    cmpwi r0, 0x2
    beq lbl_801D50AC
    bge lbl_801D50C4
    cmpwi r0, 0x1
    bge lbl_801D50A4
    b lbl_801D50C4
lbl_801D5098:
    cmpwi r0, 0x8
    beq lbl_801D50BC
    b lbl_801D50C4
lbl_801D50A4:
    li r28, 0x3
    b lbl_801D50CC
lbl_801D50AC:
    li r28, 0x0
    b lbl_801D50CC
lbl_801D50B4:
    li r28, 0x1
    b lbl_801D50CC
lbl_801D50BC:
    li r28, 0x2
    b lbl_801D50CC
lbl_801D50C4:
    li r0, 0x0
    b lbl_801D50D0
lbl_801D50CC:
    li r0, 0x1
lbl_801D50D0:
    cmpwi r0, 0x0
    beq lbl_801D51A8
    lbz r29, 0x1b(r26)
lbl_801D50DC:
    lbz r0, 0x19(r27)
    cmplwi r0, 0x1
    bne lbl_801D50FC
    lbz r0, 0x19(r26)
    cntlzw r0, r0
    extrwi r0, r0, 8, 19
    stb r0, 0x19(r27)
    b lbl_801D5104
lbl_801D50FC:
    lbz r0, 0x19(r26)
    stb r0, 0x19(r27)
lbl_801D5104:
    mr r23, r26
    mr r24, r27
    li r22, 0x0
lbl_801D5110:
    lwz r3, 0x44(r23)
    lwz r0, 0x48(r23)
    stw r3, 0x44(r24)
    stw r0, 0x48(r24)
    lwz r3, 0x48(r24)
    lbz r4, 0x45(r24)
    bl HSD_TExpRef
    addi r22, r22, 0x1
    addi r24, r24, 0x8
    cmpwi r22, 0x3
    addi r23, r23, 0x8
    blt lbl_801D5110
    stb r29, 0x1b(r27)
    mr r3, r26
    mr r4, r25
    stb r28, 0x1c(r27)
    bl HSD_TExpUnref
    lwz r0, 0x64(r27)
    cmplwi r0, 0x0
    bne lbl_801D5168
    lwz r0, 0x64(r26)
    stw r0, 0x64(r27)
lbl_801D5168:
    lbz r0, 0x68(r27)
    cmplwi r0, 0xff
    bne lbl_801D517C
    lbz r0, 0x68(r26)
    stb r0, 0x68(r27)
lbl_801D517C:
    lbz r0, 0x1e(r27)
    cmplwi r0, 0xff
    bne lbl_801D5190
    lbz r0, 0x1e(r26)
    stb r0, 0x1e(r27)
lbl_801D5190:
    lbz r0, 0x1f(r27)
    cmplwi r0, 0xff
    bne lbl_801D51A4
    lbz r0, 0x1f(r26)
    stb r0, 0x1f(r27)
lbl_801D51A4:
    li r30, 0x1
lbl_801D51A8:
    lbz r4, 0x5c(r27)
    lwz r26, 0x60(r27)
    cmplwi r4, 0x1
    lbz r25, 0x5d(r27)
    bne lbl_801D57DC
    lwz r3, 0x64(r27)
    cmplwi r3, 0x0
    beq lbl_801D51E4
    lwz r0, 0x64(r26)
    cmplwi r0, 0x0
    beq lbl_801D51E4
    cmplw r3, r0
    beq lbl_801D51E4
    li r0, 0x1
    b lbl_801D5210
lbl_801D51E4:
    lbz r3, 0x68(r27)
    cmplwi r3, 0xff
    beq lbl_801D520C
    lbz r0, 0x68(r26)
    cmplwi r0, 0xff
    beq lbl_801D520C
    cmplw r3, r0
    beq lbl_801D520C
    li r0, 0x1
    b lbl_801D5210
lbl_801D520C:
    li r0, 0x0
lbl_801D5210:
    cmpwi r0, 0x0
    bne lbl_801D57DC
    lbz r0, 0x44(r27)
    li r3, 0x0
    cmplwi r0, 0x4
    beq lbl_801D5248
    lbz r0, 0x4c(r27)
    cmplwi r0, 0x4
    beq lbl_801D5248
    lbz r0, 0x54(r27)
    cmplwi r0, 0x4
    beq lbl_801D5248
    cmplwi r4, 0x4
    bne lbl_801D524C
lbl_801D5248:
    li r3, 0x1
lbl_801D524C:
    cmpwi r3, 0x0
    beq lbl_801D5294
    lbz r0, 0x44(r26)
    li r3, 0x0
    cmplwi r0, 0x4
    beq lbl_801D5288
    lbz r0, 0x4c(r26)
    cmplwi r0, 0x4
    beq lbl_801D5288
    lbz r0, 0x54(r26)
    cmplwi r0, 0x4
    beq lbl_801D5288
    lbz r0, 0x5c(r26)
    cmplwi r0, 0x4
    bne lbl_801D528C
lbl_801D5288:
    li r3, 0x1
lbl_801D528C:
    cmpwi r3, 0x0
    bne lbl_801D57DC
lbl_801D5294:
    lbz r0, 0x1d(r26)
    cmplwi r0, 0x0
    beq lbl_801D54B0
    lbz r0, 0x1a(r26)
    cmplwi r0, 0x1
    bne lbl_801D54B0
    lbz r0, 0x45(r27)
    cmplwi r0, 0x7
    bne lbl_801D57DC
    lbz r0, 0x55(r27)
    cmplwi r0, 0x7
    bne lbl_801D57DC
    lbz r0, 0x1b(r27)
    cmplwi r0, 0x0
    bne lbl_801D57DC
    lbz r3, 0x1c(r27)
    cmplwi r3, 0x3
    beq lbl_801D57DC
    cmpwi r3, 0x2
    lbz r0, 0x1c(r26)
    beq lbl_801D5318
    bge lbl_801D52FC
    cmpwi r3, 0x0
    beq lbl_801D5308
    bge lbl_801D5310
    b lbl_801D5328
lbl_801D52FC:
    cmpwi r3, 0x4
    bge lbl_801D5328
    b lbl_801D5320
lbl_801D5308:
    li r3, 0x2
    b lbl_801D532C
lbl_801D5310:
    li r3, 0x4
    b lbl_801D532C
lbl_801D5318:
    li r3, 0x8
    b lbl_801D532C
lbl_801D5320:
    li r3, 0x1
    b lbl_801D532C
lbl_801D5328:
    li r3, 0x2
lbl_801D532C:
    cmpwi r0, 0x2
    beq lbl_801D5364
    bge lbl_801D5348
    cmpwi r0, 0x0
    beq lbl_801D5354
    bge lbl_801D535C
    b lbl_801D5374
lbl_801D5348:
    cmpwi r0, 0x4
    bge lbl_801D5374
    b lbl_801D536C
lbl_801D5354:
    li r0, 0x2
    b lbl_801D5378
lbl_801D535C:
    li r0, 0x4
    b lbl_801D5378
lbl_801D5364:
    li r0, 0x8
    b lbl_801D5378
lbl_801D536C:
    li r0, 0x1
    b lbl_801D5378
lbl_801D5374:
    li r0, 0x2
lbl_801D5378:
    mullw r3, r3, r0
    srwi r0, r3, 31
    add r0, r0, r3
    srawi r0, r0, 1
    cmpwi r0, 0x4
    beq lbl_801D53C8
    bge lbl_801D53AC
    cmpwi r0, 0x2
    beq lbl_801D53C0
    bge lbl_801D53D8
    cmpwi r0, 0x1
    bge lbl_801D53B8
    b lbl_801D53D8
lbl_801D53AC:
    cmpwi r0, 0x8
    beq lbl_801D53D0
    b lbl_801D53D8
lbl_801D53B8:
    li r28, 0x3
    b lbl_801D53E0
lbl_801D53C0:
    li r28, 0x0
    b lbl_801D53E0
lbl_801D53C8:
    li r28, 0x1
    b lbl_801D53E0
lbl_801D53D0:
    li r28, 0x2
    b lbl_801D53E0
lbl_801D53D8:
    li r0, 0x0
    b lbl_801D53E4
lbl_801D53E0:
    li r0, 0x1
lbl_801D53E4:
    cmpwi r0, 0x0
    beq lbl_801D57DC
    lbz r0, 0x1b(r26)
    li r30, 0x1
    stb r0, 0x1b(r27)
    stb r28, 0x1c(r27)
    lbz r0, 0x1a(r27)
    cmplwi r0, 0x1
    beq lbl_801D5410
    lbz r0, 0x1a(r26)
    stb r0, 0x1a(r27)
lbl_801D5410:
    lwz r0, 0x64(r27)
    cmplwi r0, 0x0
    bne lbl_801D5424
    lwz r0, 0x64(r26)
    stw r0, 0x64(r27)
lbl_801D5424:
    lbz r0, 0x68(r27)
    cmplwi r0, 0xff
    bne lbl_801D5438
    lbz r0, 0x68(r26)
    stb r0, 0x68(r27)
lbl_801D5438:
    lbz r0, 0x1e(r27)
    cmplwi r0, 0xff
    bne lbl_801D544C
    lbz r0, 0x1e(r26)
    stb r0, 0x1e(r27)
lbl_801D544C:
    lbz r0, 0x1f(r27)
    cmplwi r0, 0xff
    bne lbl_801D5460
    lbz r0, 0x1f(r26)
    stb r0, 0x1f(r27)
lbl_801D5460:
    mr r23, r27
    li r22, 0x0
lbl_801D5468:
    lwz r20, 0x48(r23)
    lbz r21, 0x45(r23)
    lwz r3, 0x44(r26)
    lwz r0, 0x48(r26)
    stw r3, 0x44(r23)
    stw r0, 0x48(r23)
    lwz r3, 0x48(r23)
    lbz r4, 0x45(r23)
    bl HSD_TExpRef
    mr r3, r20
    mr r4, r21
    bl HSD_TExpUnref
    addi r22, r22, 0x1
    addi r26, r26, 0x8
    cmpwi r22, 0x4
    addi r23, r23, 0x8
    blt lbl_801D5468
    b lbl_801D57DC
lbl_801D54B0:
    lbz r3, 0x1c(r26)
    cmplwi r3, 0x0
    bne lbl_801D55A0
    lbz r0, 0x45(r27)
    cmplwi r0, 0x7
    bne lbl_801D54D4
    lbz r0, 0x55(r27)
    cmplwi r0, 0x7
    beq lbl_801D54EC
lbl_801D54D4:
    lbz r0, 0x45(r26)
    cmplwi r0, 0x7
    bne lbl_801D57DC
    lbz r0, 0x55(r26)
    cmplwi r0, 0x7
    bne lbl_801D57DC
lbl_801D54EC:
    lbz r0, 0x1b(r26)
    lbz r4, 0x1b(r27)
    cmpwi r0, 0x2
    beq lbl_801D5514
    bge lbl_801D551C
    cmpwi r0, 0x1
    bge lbl_801D550C
    b lbl_801D551C
lbl_801D550C:
    li r3, 0x1
    b lbl_801D5520
lbl_801D5514:
    li r3, -0x1
    b lbl_801D5520
lbl_801D551C:
    li r3, 0x0
lbl_801D5520:
    cmpwi r4, 0x2
    beq lbl_801D5540
    bge lbl_801D5544
    cmpwi r4, 0x1
    bge lbl_801D5538
    b lbl_801D5544
lbl_801D5538:
    addi r3, r3, 0x1
    b lbl_801D5544
lbl_801D5540:
    subi r3, r3, 0x1
lbl_801D5544:
    cmpwi r3, 0x0
    beq lbl_801D5568
    bge lbl_801D555C
    cmpwi r3, -0x1
    bge lbl_801D5580
    b lbl_801D558C
lbl_801D555C:
    cmpwi r3, 0x2
    bge lbl_801D558C
    b lbl_801D5574
lbl_801D5568:
    li r29, 0x0
    li r0, 0x1
    b lbl_801D5590
lbl_801D5574:
    li r29, 0x1
    li r0, 0x1
    b lbl_801D5590
lbl_801D5580:
    li r29, 0x2
    li r0, 0x1
    b lbl_801D5590
lbl_801D558C:
    li r0, 0x0
lbl_801D5590:
    cmpwi r0, 0x0
    beq lbl_801D57DC
    lbz r28, 0x1c(r27)
    b lbl_801D56E4
lbl_801D55A0:
    lbz r0, 0x45(r27)
    cmplwi r0, 0x7
    bne lbl_801D57DC
    lbz r0, 0x4d(r27)
    cmplwi r0, 0x7
    bne lbl_801D57DC
    lbz r0, 0x55(r27)
    cmplwi r0, 0x7
    bne lbl_801D57DC
    lbz r0, 0x1b(r27)
    cmplwi r0, 0x0
    bne lbl_801D57DC
    lbz r0, 0x1c(r27)
    cmpwi r0, 0x2
    beq lbl_801D560C
    bge lbl_801D55F0
    cmpwi r0, 0x0
    beq lbl_801D55FC
    bge lbl_801D5604
    b lbl_801D561C
lbl_801D55F0:
    cmpwi r0, 0x4
    bge lbl_801D561C
    b lbl_801D5614
lbl_801D55FC:
    li r0, 0x2
    b lbl_801D5620
lbl_801D5604:
    li r0, 0x4
    b lbl_801D5620
lbl_801D560C:
    li r0, 0x8
    b lbl_801D5620
lbl_801D5614:
    li r0, 0x1
    b lbl_801D5620
lbl_801D561C:
    li r0, 0x2
lbl_801D5620:
    cmpwi r3, 0x2
    beq lbl_801D5658
    bge lbl_801D563C
    cmpwi r3, 0x0
    beq lbl_801D5648
    bge lbl_801D5650
    b lbl_801D5668
lbl_801D563C:
    cmpwi r3, 0x4
    bge lbl_801D5668
    b lbl_801D5660
lbl_801D5648:
    li r3, 0x2
    b lbl_801D566C
lbl_801D5650:
    li r3, 0x4
    b lbl_801D566C
lbl_801D5658:
    li r3, 0x8
    b lbl_801D566C
lbl_801D5660:
    li r3, 0x1
    b lbl_801D566C
lbl_801D5668:
    li r3, 0x2
lbl_801D566C:
    mullw r3, r0, r3
    srwi r0, r3, 31
    add r0, r0, r3
    srawi r0, r0, 1
    cmpwi r0, 0x4
    beq lbl_801D56BC
    bge lbl_801D56A0
    cmpwi r0, 0x2
    beq lbl_801D56B4
    bge lbl_801D56CC
    cmpwi r0, 0x1
    bge lbl_801D56AC
    b lbl_801D56CC
lbl_801D56A0:
    cmpwi r0, 0x8
    beq lbl_801D56C4
    b lbl_801D56CC
lbl_801D56AC:
    li r28, 0x3
    b lbl_801D56D4
lbl_801D56B4:
    li r28, 0x0
    b lbl_801D56D4
lbl_801D56BC:
    li r28, 0x1
    b lbl_801D56D4
lbl_801D56C4:
    li r28, 0x2
    b lbl_801D56D4
lbl_801D56CC:
    li r0, 0x0
    b lbl_801D56D8
lbl_801D56D4:
    li r0, 0x1
lbl_801D56D8:
    cmpwi r0, 0x0
    beq lbl_801D57DC
    lbz r29, 0x1b(r26)
lbl_801D56E4:
    lwz r3, 0x5c(r26)
    li r30, 0x1
    lwz r0, 0x60(r26)
    stw r3, 0x5c(r27)
    stw r0, 0x60(r27)
    lwz r3, 0x60(r27)
    lbz r4, 0x5d(r27)
    bl HSD_TExpRef
    stb r29, 0x1b(r27)
    stb r28, 0x1c(r27)
    lwz r0, 0x64(r27)
    cmplwi r0, 0x0
    bne lbl_801D5720
    lwz r0, 0x64(r26)
    stw r0, 0x64(r27)
lbl_801D5720:
    lbz r0, 0x68(r27)
    cmplwi r0, 0xff
    bne lbl_801D5734
    lbz r0, 0x68(r26)
    stb r0, 0x68(r27)
lbl_801D5734:
    lbz r0, 0x1e(r27)
    cmplwi r0, 0xff
    bne lbl_801D5748
    lbz r0, 0x1e(r26)
    stb r0, 0x1e(r27)
lbl_801D5748:
    lbz r0, 0x1f(r27)
    cmplwi r0, 0xff
    bne lbl_801D575C
    lbz r0, 0x1f(r26)
    stb r0, 0x1f(r27)
lbl_801D575C:
    lbz r0, 0x45(r26)
    cmplwi r0, 0x7
    bne lbl_801D5780
    lbz r0, 0x4d(r26)
    cmplwi r0, 0x7
    bne lbl_801D5780
    lbz r0, 0x55(r26)
    cmplwi r0, 0x7
    beq lbl_801D57D0
lbl_801D5780:
    mr r23, r27
    mr r24, r26
    li r22, 0x0
lbl_801D578C:
    lwz r20, 0x48(r23)
    lbz r21, 0x45(r23)
    lwz r3, 0x44(r24)
    lwz r0, 0x48(r24)
    stw r3, 0x44(r23)
    stw r0, 0x48(r23)
    lwz r3, 0x48(r23)
    lbz r4, 0x45(r23)
    bl HSD_TExpRef
    mr r3, r20
    mr r4, r21
    bl HSD_TExpUnref
    addi r22, r22, 0x1
    addi r24, r24, 0x8
    cmpwi r22, 0x3
    addi r23, r23, 0x8
    blt lbl_801D578C
lbl_801D57D0:
    mr r3, r26
    mr r4, r25
    bl HSD_TExpUnref
lbl_801D57DC:
    cmpwi r30, 0x0
    beq lbl_801D57E8
    li r31, 0x1
lbl_801D57E8:
    cmpwi r30, 0x0
    bne lbl_801D4060
    mr r3, r31
    addi r11, r1, 0x50
    bl _restgpr_20
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void CalcTevRange() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lbz r0, 0x3d(r3)
    cmplwi r0, 0x7
    beq lbl_801D58B4
    lwz r3, 0x40(r31)
    bl HSD_TExpGetType
    cmpwi r3, 0x1
    beq lbl_801D5844
    b lbl_801D58B0
lbl_801D5844:
    lbz r0, 0x3d(r31)
    cmplwi r0, 0x1
    bne lbl_801D5880
    lwz r3, 0x40(r31)
    lbz r0, 0xe(r3)
    cmplwi r0, 0x1
    beq lbl_801D5878
    lbz r0, 0x11(r3)
    cmplwi r0, 0x1
    bne lbl_801D5878
    li r0, 0x1
    stb r0, 0x11(r31)
    b lbl_801D5984
lbl_801D5878:
    li r4, 0x100
    b lbl_801D58B4
lbl_801D5880:
    lwz r3, 0x40(r31)
    lbz r0, 0x1a(r3)
    cmplwi r0, 0x1
    beq lbl_801D58A8
    lbz r0, 0x1d(r3)
    cmplwi r0, 0x1
    bne lbl_801D58A8
    li r0, 0x1
    stb r0, 0x11(r31)
    b lbl_801D5984
lbl_801D58A8:
    li r4, 0x100
    b lbl_801D58B4
lbl_801D58B0:
    li r4, 0x100
lbl_801D58B4:
    li r0, 0x3
    mr r3, r31
    mtctr r0
lbl_801D58C0:
    lbz r0, 0x25(r3)
    cmplwi r0, 0x7
    beq lbl_801D58EC
    lbz r0, 0xd(r31)
    cmplwi r0, 0x1
    bne lbl_801D58E4
    li r0, 0x1
    stb r0, 0x11(r31)
    b lbl_801D5984
lbl_801D58E4:
    addi r4, r4, 0x100
    b lbl_801D58F4
lbl_801D58EC:
    addi r3, r3, 0x8
    bdnz lbl_801D58C0
lbl_801D58F4:
    lbz r0, 0xf(r31)
    cmpwi r0, 0x2
    beq lbl_801D5918
    bge lbl_801D5924
    cmpwi r0, 0x1
    bge lbl_801D5910
    b lbl_801D5924
lbl_801D5910:
    addi r4, r4, 0x80
    b lbl_801D5924
lbl_801D5918:
    li r0, 0x1
    stb r0, 0x11(r31)
    b lbl_801D5984
lbl_801D5924:
    lbz r0, 0x10(r31)
    cmpwi r0, 0x2
    beq lbl_801D5954
    bge lbl_801D5940
    cmpwi r0, 0x1
    bge lbl_801D594C
    b lbl_801D5968
lbl_801D5940:
    cmpwi r0, 0x4
    bge lbl_801D5968
    b lbl_801D595C
lbl_801D594C:
    slwi r4, r4, 1
    b lbl_801D5968
lbl_801D5954:
    slwi r4, r4, 2
    b lbl_801D5968
lbl_801D595C:
    srwi r0, r4, 31
    add r0, r0, r4
    srawi r4, r0, 1
lbl_801D5968:
    li r0, 0x100
    xor r0, r4, r0
    srawi r3, r0, 1
    and r0, r0, r4
    subf r0, r0, r3
    srwi r0, r0, 31
    stb r0, 0x11(r31)
lbl_801D5984:
    lbz r0, 0x5d(r31)
    li r4, 0x0
    cmplwi r0, 0x7
    beq lbl_801D59DC
    lwz r3, 0x60(r31)
    bl HSD_TExpGetType
    cmpwi r3, 0x1
    beq lbl_801D59A8
    b lbl_801D59D8
lbl_801D59A8:
    lwz r3, 0x60(r31)
    lbz r0, 0x1a(r3)
    cmplwi r0, 0x1
    beq lbl_801D59D0
    lbz r0, 0x1d(r3)
    cmplwi r0, 0x1
    bne lbl_801D59D0
    li r0, 0x1
    stb r0, 0x1d(r31)
    b lbl_801D5AAC
lbl_801D59D0:
    li r4, 0x100
    b lbl_801D59DC
lbl_801D59D8:
    li r4, 0x100
lbl_801D59DC:
    li r0, 0x3
    mr r3, r31
    mtctr r0
lbl_801D59E8:
    lbz r0, 0x45(r3)
    cmplwi r0, 0x7
    beq lbl_801D5A14
    lbz r0, 0x19(r31)
    cmplwi r0, 0x1
    bne lbl_801D5A0C
    li r0, 0x1
    stb r0, 0x1d(r31)
    b lbl_801D5AAC
lbl_801D5A0C:
    addi r4, r4, 0x100
    b lbl_801D5A1C
lbl_801D5A14:
    addi r3, r3, 0x8
    bdnz lbl_801D59E8
lbl_801D5A1C:
    lbz r0, 0x1b(r31)
    cmpwi r0, 0x2
    beq lbl_801D5A40
    bge lbl_801D5A4C
    cmpwi r0, 0x1
    bge lbl_801D5A38
    b lbl_801D5A4C
lbl_801D5A38:
    addi r4, r4, 0x80
    b lbl_801D5A4C
lbl_801D5A40:
    li r0, 0x1
    stb r0, 0x1d(r31)
    b lbl_801D5AAC
lbl_801D5A4C:
    lbz r0, 0x1c(r31)
    cmpwi r0, 0x2
    beq lbl_801D5A7C
    bge lbl_801D5A68
    cmpwi r0, 0x1
    bge lbl_801D5A74
    b lbl_801D5A90
lbl_801D5A68:
    cmpwi r0, 0x4
    bge lbl_801D5A90
    b lbl_801D5A84
lbl_801D5A74:
    slwi r4, r4, 1
    b lbl_801D5A90
lbl_801D5A7C:
    slwi r4, r4, 2
    b lbl_801D5A90
lbl_801D5A84:
    srwi r0, r4, 31
    add r0, r0, r4
    srawi r4, r0, 1
lbl_801D5A90:
    li r0, 0x100
    xor r0, r4, r0
    srawi r3, r0, 1
    and r0, r0, r4
    subf r0, r0, r3
    srwi r0, r0, 31
    stb r0, 0x1d(r31)
lbl_801D5AAC:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_TExpSimplify() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    stw r30, 0x8(r1)
    li r30, 0x0
    bl HSD_TExpGetType
    cmpwi r3, 0x1
    beq lbl_801D5AF0
    li r3, 0x0
    b lbl_801D5B38
lbl_801D5AF0:
    mr r3, r31
    bl SimplifySrc
    cmpwi r3, 0x0
    beq lbl_801D5B04
    li r30, 0x1
lbl_801D5B04:
    mr r3, r31
    bl SimplifyThis
    cmpwi r3, 0x0
    beq lbl_801D5B18
    li r30, 0x1
lbl_801D5B18:
    mr r3, r31
    bl SimplifyByMerge
    cmpwi r3, 0x0
    beq lbl_801D5B2C
    li r30, 0x1
lbl_801D5B2C:
    mr r3, r31
    bl CalcTevRange
    mr r3, r30
lbl_801D5B38:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_TExpSimplify2() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    addi r11, r1, 0x20
    bl _savegpr_27
    mr r31, r3
    li r30, 0x0
    mr r29, r31
lbl_801D5B70:
    lbz r0, 0x24(r29)
    lwz r27, 0x28(r29)
    cmplwi r0, 0x1
    lbz r28, 0x25(r29)
    bne lbl_801D5C40
    cmplwi r28, 0x1
    bne lbl_801D5C40
    lbz r0, 0xd(r27)
    li r3, 0x0
    cmplwi r0, 0x0
    bne lbl_801D5BD0
    lbz r0, 0x25(r27)
    cmplwi r0, 0x7
    bne lbl_801D5BD0
    lbz r0, 0x2d(r27)
    cmplwi r0, 0x7
    bne lbl_801D5BD0
    lbz r0, 0xf(r27)
    cmplwi r0, 0x0
    bne lbl_801D5BD0
    lbz r0, 0x10(r27)
    cmplwi r0, 0x0
    bne lbl_801D5BD0
    li r3, 0x1
lbl_801D5BD0:
    cmpwi r3, 0x0
    beq lbl_801D5C40
    lbz r0, 0x3c(r27)
    cmpwi r0, 0x6
    beq lbl_801D5BF4
    bge lbl_801D5C40
    cmpwi r0, 0x5
    bge lbl_801D5C18
    b lbl_801D5C40
lbl_801D5BF4:
    lbz r3, 0x20(r31)
    cmplwi r3, 0xff
    bne lbl_801D5C0C
    lbz r0, 0x20(r27)
    stb r0, 0x20(r31)
    b lbl_801D5C18
lbl_801D5C0C:
    lbz r0, 0x20(r27)
    cmplw r3, r0
    bne lbl_801D5C40
lbl_801D5C18:
    lwz r3, 0x3c(r27)
    lwz r0, 0x40(r27)
    stw r3, 0x24(r29)
    stw r0, 0x28(r29)
    lwz r3, 0x28(r29)
    lbz r4, 0x25(r29)
    bl HSD_TExpRef
    mr r3, r27
    mr r4, r28
    bl HSD_TExpUnref
lbl_801D5C40:
    addi r30, r30, 0x1
    addi r29, r29, 0x8
    cmpwi r30, 0x4
    blt lbl_801D5B70
    li r30, 0x0
    mr r29, r31
lbl_801D5C58:
    lbz r0, 0x44(r29)
    lwz r28, 0x48(r29)
    cmplwi r0, 0x1
    lbz r27, 0x45(r29)
    bne lbl_801D5D20
    lbz r0, 0x19(r28)
    li r3, 0x0
    cmplwi r0, 0x0
    bne lbl_801D5CB0
    lbz r0, 0x45(r28)
    cmplwi r0, 0x7
    bne lbl_801D5CB0
    lbz r0, 0x4d(r28)
    cmplwi r0, 0x7
    bne lbl_801D5CB0
    lbz r0, 0x1b(r28)
    cmplwi r0, 0x0
    bne lbl_801D5CB0
    lbz r0, 0x1c(r28)
    cmplwi r0, 0x0
    bne lbl_801D5CB0
    li r3, 0x1
lbl_801D5CB0:
    cmpwi r3, 0x0
    beq lbl_801D5D20
    lbz r0, 0x5c(r28)
    cmpwi r0, 0x6
    beq lbl_801D5CD4
    bge lbl_801D5D20
    cmpwi r0, 0x5
    bge lbl_801D5CF8
    b lbl_801D5D20
lbl_801D5CD4:
    lbz r3, 0x21(r31)
    cmplwi r3, 0xff
    bne lbl_801D5CEC
    lbz r0, 0x21(r28)
    stb r0, 0x21(r31)
    b lbl_801D5CF8
lbl_801D5CEC:
    lbz r0, 0x21(r28)
    cmplw r3, r0
    bne lbl_801D5D20
lbl_801D5CF8:
    lwz r3, 0x5c(r28)
    lwz r0, 0x60(r28)
    stw r3, 0x44(r29)
    stw r0, 0x48(r29)
    lwz r3, 0x48(r29)
    lbz r4, 0x45(r29)
    bl HSD_TExpRef
    mr r3, r28
    mr r4, r27
    bl HSD_TExpUnref
lbl_801D5D20:
    addi r30, r30, 0x1
    addi r29, r29, 0x8
    cmpwi r30, 0x4
    blt lbl_801D5C58
    li r3, 0x0
    addi r11, r1, 0x20
    bl _restgpr_27
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

#else
/* RKO (02/10/26 18:17) — T5.48: C del port de las simplificaciones de las expresiones TEV de HSD (texpopt.c).
 * HSD_TExpSimplify recorre una etapa y sus fuentes: SimplifySrc pliega en la entrada las fuentes que solo pasan su
 * entrada d (o que no producen nada), SimplifyThis quita las entradas que no influyen según la operación (y la propia
 * operación si queda en nada), SimplifyByMerge fusiona una etapa con su fuente y CalcTevRange marca si el resultado
 * puede salirse de [0, 1] (c_range +0x11, a_range +0x1D). HSD_TExpSimplify2 pliega las fuentes que solo pasan una
 * constante (inmediata o konst, con su selector). Las etapas viven en RAM de consola; las entradas se copian como el
 * asm (las dos palabras leídas antes de escribir) y la entrada «cero» sale de .sdata (lbl_80276F60/64). Se conservan
 * las rarezas del original: el caso 5 (inmediato) del alfa de SimplifySrc sigue en el 1 (falta un break: dos Ref y dos
 * Unref) y el resultado de HSD_TExpSimplify sobre las fuentes de alfa se descarta. */
#include "sysdolphin/texp.h"
#include "guest/ppcint.h"

extern gu32 lbl_80276F60; /* entrada «cero»: tipo 0, sel 7 (HSD_TE_0), arg 0xFF */
extern gu32 lbl_80276F64; /* su exp (NULL) */

/* entrada idx de una etapa (base 0x24 color, 0x44 alfa) */
#define TEVIN(tev, base, idx) DP(HSD_TevInput, GADDR(tev) + (base) + (u32)(idx) * 8)
#define C_RANGE(t) ((t)->pad11[0]) /* +0x11 */
#define A_RANGE(t) ((t)->pad1D)    /* +0x1D */

static void in_copy(HSD_TevInput* dst, HSD_TevInput* src) {
    u32 w0 = ((gu32*)src)[0].v;
    u32 w1 = ((gu32*)src)[1].v;

    ((gu32*)dst)[0].v = w0;
    ((gu32*)dst)[1].v = w1;
}

static void in_zero(HSD_TevInput* dst) {
    u32 w0 = lbl_80276F60.v;
    u32 w1 = lbl_80276F64.v;

    ((gu32*)dst)[0].v = w0;
    ((gu32*)dst)[1].v = w1;
}

static void in_unref(HSD_TevInput* in) {
    HSD_TExpUnref(GP_RAW(HSD_TExp, in->exp), in->sel);
}

/* pliega en cada entrada de tipo etapa la fuente que no aporta nada (operación nula → cero) o que solo pasa su entrada
 * d (a = b = 0, sin bias ni escala): inmediato, otra etapa (salvo d con clamp y rango fuera de [0, 1]), textura (si
 * casa con la de la etapa) o rasterizado (si casa el canal). Devuelve 1 si ha cambiado algo. */
s32 SimplifySrc(HSD_TETev* tev) {
    s32 ret = 0;
    s32 j;

    for (j = 0; j < 4; j++) {
        HSD_TevInput* in = TEVIN(tev, 0x24, j);
        HSD_TETev* src;
        u32 e;
        u8 sel;

        if (in->type != HSD_TE_TEV) continue;
        e = in->exp;
        sel = in->sel;
        if (HSD_TExpSimplify(GP_RAW(HSD_TExp, e))) ret = 1;
        src = DP(HSD_TETev, e);
        if (sel == 1) {
            switch (src->c_op) {
            case 0xFF:
                HSD_TExpUnref((HSD_TExp*)src, sel);
                in_zero(in);
                ret = 1;
                break;
            case 0:
                if (src->c_in[0].sel != 7 || src->c_in[1].sel != 7 || src->c_bias != 0 || src->c_scale != 0) break;
                switch (src->c_in[3].type) {
                case 1:
                    if (j == 3 && src->c_clamp != 0 && C_RANGE(src) == 1) break;
                    /* fall through */
                case 5:
                    in_copy(in, &src->c_in[3]);
                    HSD_TExpRef(GP_RAW(HSD_TExp, in->exp), in->sel);
                    HSD_TExpUnref((HSD_TExp*)src, sel);
                    ret = 1;
                    break;
                case 2:
                    if (tev->tex != 0 && tev->tex != src->tex) break;
                    if (tev->tex_swap != 0xFF && src->tex_swap != 0xFF && tev->tex_swap != src->tex_swap) break;
                    in_copy(in, &src->c_in[3]);
                    tev->tex = src->tex;
                    if (tev->tex_swap == 0xFF) tev->tex_swap = src->tex_swap;
                    HSD_TExpUnref((HSD_TExp*)src, sel);
                    ret = 1;
                    break;
                case 3:
                    if (tev->chan != 0xFF && tev->chan != src->chan) break;
                    if (tev->ras_swap != 0xFF && src->ras_swap != 0xFF && tev->ras_swap != src->ras_swap) break;
                    in_copy(in, &src->c_in[3]);
                    tev->chan = src->chan;
                    if (tev->ras_swap == 0xFF) tev->ras_swap = src->ras_swap;
                    HSD_TExpUnref((HSD_TExp*)src, sel);
                    ret = 1;
                    break;
                }
                break;
            }
        } else if (src->a_op == 0xFF) {
            HSD_TExpUnref((HSD_TExp*)src, sel);
            in_zero(in);
            ret = 1;
        }
    }
    for (j = 0; j < 4; j++) {
        HSD_TevInput* in = TEVIN(tev, 0x44, j);
        HSD_TETev* src;
        u32 e;
        u8 sel;

        if (in->type != HSD_TE_TEV) continue;
        e = in->exp;
        sel = in->sel;
        HSD_TExpSimplify(GP_RAW(HSD_TExp, e)); /* el original descarta el resultado */
        src = DP(HSD_TETev, e);
        switch (src->a_op) {
        case 0xFF:
            HSD_TExpUnref((HSD_TExp*)src, sel);
            in_zero(in);
            ret = 1;
            break;
        case 0:
            if (src->a_in[0].sel != 7 || src->a_in[1].sel != 7 || src->a_bias != 0 || src->a_scale != 0) break;
            switch (src->a_in[3].type) {
            case 5:
                in_copy(in, &src->a_in[3]);
                HSD_TExpRef(GP_RAW(HSD_TExp, in->exp), in->sel);
                HSD_TExpUnref((HSD_TExp*)src, sel);
                ret = 1;
                /* fall through (sin break en el original) */
            case 1:
                if (j == 3 && src->a_clamp != 0 && A_RANGE(src) == 1) break;
                in_copy(in, &src->a_in[3]);
                HSD_TExpRef(GP_RAW(HSD_TExp, in->exp), in->sel);
                HSD_TExpUnref((HSD_TExp*)src, sel);
                ret = 1;
                break;
            case 2:
                if (tev->tex != 0 && tev->tex != src->tex) break;
                in_copy(in, &src->a_in[3]);
                tev->tex = src->tex;
                HSD_TExpUnref((HSD_TExp*)src, sel);
                ret = 1;
                break;
            case 3:
                if (tev->chan != 0xFF && tev->chan != src->chan) break;
                in_copy(in, &src->a_in[3]);
                tev->chan = src->chan;
                HSD_TExpUnref((HSD_TExp*)src, sel);
                ret = 1;
                break;
            }
            break;
        }
    }
    return ret;
}

/* quita lo que no influye en la etapa, hasta que no cambie nada: textura y canal sin entradas que los lean; una
 * operación sin referencias; según la operación (suma/resta, comparaciones), entradas multiplicadas por 0 o por 1 y
 * la operación entera si solo queda d = 0. La parte de color solo se mira si la operación de alfa es nula, suma, resta
 * o una de las comparaciones de alfa (14/15). Devuelve 1 si ha cambiado algo. */
s32 SimplifyThis(HSD_TETev* tev) {
    s32 ret = 0;
    s32 changed;

    do {
        s32 tc = -1, ta = -1, rc = -1, ra = -1;
        s32 j;
        u8 op;

        for (j = 0; j < 4; j++) {
            u8 t = TEVIN(tev, 0x24, j)->type;

            if (t == 3) rc = j;
            else if (t == 2) tc = j;
            t = TEVIN(tev, 0x44, j)->type;
            if (t == 3) ra = j;
            else if (t == 2) ta = j;
        }
        if (tc == -1 && ta == -1) {
            tev->tex = 0;
            tev->tex_swap = 0xFF;
        }
        if (rc == -1 && ra == -1) {
            tev->chan = 0xFF;
            tev->ras_swap = 0xFF;
        }
        changed = 0;
        op = tev->a_op;
        if (op == 0xFF || (u8)(op - 0xE) <= 1 || op == 0 || op == 1) {
            if (tev->c_op != 0xFF && tev->c_ref == 0) {
                tev->c_op = 0xFF;
                for (j = 0; j < 4; j++) {
                    HSD_TevInput* in = TEVIN(tev, 0x24, j);

                    in_unref(in);
                    in_zero(in);
                }
                changed = 1;
            }
            switch (tev->c_op) {
            case 0:
            case 1:
                if (tev->c_in[2].sel == 7) {
                    if (tev->c_in[1].sel != 7) {
                        in_unref(&tev->c_in[1]);
                        in_zero(&tev->c_in[1]);
                        changed = 1;
                    }
                    if (tev->c_op == 0 && tev->c_in[3].sel == 7) {
                        in_copy(&tev->c_in[3], &tev->c_in[0]);
                        in_zero(&tev->c_in[0]);
                        tev->c_clamp = 1;
                        changed = 1;
                    }
                }
                if (tev->c_in[2].sel == 8) {
                    if (tev->c_in[0].sel != 7) {
                        in_unref(&tev->c_in[0]);
                        in_zero(&tev->c_in[0]);
                        changed = 1;
                    }
                    if (tev->c_op == 0 && tev->c_in[3].sel == 7) {
                        in_copy(&tev->c_in[3], &tev->c_in[1]);
                        in_zero(&tev->c_in[1]);
                        in_zero(&tev->c_in[2]);
                        changed = 1;
                    }
                }
                if (tev->c_in[0].sel == 7 && tev->c_in[1].sel == 8) {
                    in_copy(&tev->c_in[0], &tev->c_in[2]);
                    in_zero(&tev->c_in[1]);
                    in_zero(&tev->c_in[2]);
                    changed = 1;
                }
                if (tev->c_in[0].sel == 7 && tev->c_in[1].sel == 7 && tev->c_in[3].sel == 7 && tev->c_bias == 0) {
                    tev->c_op = 0xFF;
                    in_unref(&tev->c_in[2]);
                    in_zero(&tev->c_in[2]);
                    changed = 1;
                }
                break;
            case 8:
            case 10:
            case 12:
            case 14:
                if (tev->c_in[2].sel == 7) {
                    tev->c_op = 0;
                    in_unref(&tev->c_in[0]);
                    in_zero(&tev->c_in[0]);
                    in_unref(&tev->c_in[1]);
                    in_zero(&tev->c_in[1]);
                    changed = 1;
                } else if (tev->c_in[0].sel == 7) {
                    tev->c_op = 0;
                    in_unref(&tev->c_in[1]);
                    in_zero(&tev->c_in[1]);
                    in_unref(&tev->c_in[2]);
                    in_zero(&tev->c_in[2]);
                    changed = 1;
                }
                break;
            case 9:
            case 11:
            case 13:
            case 15:
                if (tev->c_in[2].sel == 7) {
                    tev->c_op = 0;
                    in_unref(&tev->c_in[0]);
                    in_zero(&tev->c_in[0]);
                    in_unref(&tev->c_in[1]);
                    in_zero(&tev->c_in[1]);
                    changed = 1;
                } else if (tev->c_in[0].sel == 7 && tev->c_in[1].sel == 7) {
                    tev->c_op = 0;
                    changed = 1;
                    in_copy(&tev->c_in[0], &tev->c_in[2]);
                    in_zero(&tev->c_in[2]);
                }
                break;
            }
        }
        if (tev->a_op != 0xFF && tev->a_ref == 0) {
            tev->a_op = 0xFF;
            for (j = 0; j < 4; j++) {
                HSD_TevInput* in = TEVIN(tev, 0x44, j);

                in_unref(in);
                in_zero(in);
            }
            changed = 1;
        }
        op = tev->a_op;
        if (op <= 1) {
            if (tev->a_in[2].sel == 7) {
                if (tev->a_in[1].sel != 7) {
                    in_unref(&tev->a_in[1]);
                    in_zero(&tev->a_in[1]);
                    changed = 1;
                }
                if (tev->a_op == 0 && tev->a_in[3].sel == 7) {
                    in_copy(&tev->a_in[3], &tev->a_in[0]);
                    in_zero(&tev->a_in[0]);
                    changed = 1;
                }
            }
            if (tev->a_in[2].sel == 8) {
                if (tev->a_in[0].sel != 7) {
                    in_unref(&tev->a_in[0]);
                    in_zero(&tev->a_in[0]);
                    changed = 1;
                }
                if (tev->a_op == 0 && tev->a_in[3].sel == 7) {
                    in_copy(&tev->a_in[3], &tev->a_in[1]);
                    in_zero(&tev->a_in[1]);
                    in_zero(&tev->a_in[2]);
                    changed = 1;
                }
            }
            if (tev->a_in[0].sel == 7 && tev->a_in[1].sel == 7 && tev->a_in[3].sel == 7) {
                tev->a_op = 0xFF;
                changed = 1;
            }
        } else if (op >= 8 && op <= 0xF) {
            if (tev->a_in[2].sel == 7) {
                tev->a_op = 0;
                in_unref(&tev->a_in[0]);
                in_zero(&tev->a_in[0]);
                in_unref(&tev->a_in[1]);
                in_zero(&tev->a_in[1]);
                changed = 1;
            } else if (op == 0xE) {
                if (tev->a_in[0].sel == 7) {
                    tev->a_op = 0;
                    in_unref(&tev->a_in[1]);
                    in_zero(&tev->a_in[1]);
                    in_unref(&tev->a_in[2]);
                    in_zero(&tev->a_in[2]);
                    changed = 1;
                }
            } else if (op == 0xF) {
                if (tev->a_in[0].sel == 7 && tev->a_in[1].sel == 7) {
                    tev->a_op = 0;
                    changed = 1;
                    in_copy(&tev->a_in[0], &tev->a_in[2]);
                    in_zero(&tev->a_in[2]);
                }
            }
        }
        if (changed) ret = 1;
    } while (changed);
    return ret;
}

/* RKO (04/10/26 08:55) — T5.53: SimplifyByMerge (0x801D4044). Fusiona en la etapa una fuente de tipo etapa que no
 * se puede ahorrar con SimplifySrc, hasta que no cambie nada. Cuatro intentos por vuelta:
 *  1. color con c = 0 (c_op suma o resta): la fuente en a, o la de d cambiando a por d (solo suma). La fuente da su
 *     operación y sus a, b, c; tiene que tener d = 0 (sel 7, HSD_TE_0), rango dentro de [0, 1] y bias y escala
 *     que quepan;
 *  2. color con la fuente en d (selector RGB): si la fuente se sale de rango pero tiene clamp, la etapa solo pasa d y
 *     toma las 4 entradas de la fuente; si no, toma su d y, si la fuente tiene a, b o c, también esos;
 *  3. y 4. lo mismo para el alfa.
 * Condiciones comunes: textura y canal compatibles (fijados y distintos = no) y que no tengan konst sin asignar
 * (tipo 4) las dos a la vez. Bias en medios (+½, −½, con signo cambiado si la etapa resta) y escala en mitades
 * (×1 = 2, ×2 = 4, ×4 = 8, ½ = 1), recodificados; si no caben, no se fusiona. Rarezas del original que se conservan:
 *  - el cambio de a por d (1 y 3) se queda hecho aunque luego no quepan bias o escala (y sin contar como cambio);
 *  - en el 2 y el 4 la etapa no toma la operación de la fuente (ni comprueba la suya);
 *  - en el d del alfa (3) la konst se mira dos veces en la fuente y nunca en la etapa;
 *  - el alfa no comprueba el selector de la entrada.
 * Las entradas se copian como el asm (las dos palabras leídas antes de escribir), y los Ref/Unref van en su orden. */

/* textura o canal fijados en las dos y distintos */
static s32 merge_conflict(HSD_TETev* tev, HSD_TETev* src) {
    if (tev->tex != 0 && src->tex != 0 && tev->tex != src->tex) return 1;
    if (tev->chan != 0xFF && src->chan != 0xFF && tev->chan != src->chan) return 1;
    return 0;
}

/* alguna de las 4 entradas (base 0x24 color, 0x44 alfa) es una constante sin asignar */
static s32 has_cnst(HSD_TETev* t, u32 base) {
    return TEVIN(t, base, 0)->type == HSD_TE_CNST || TEVIN(t, base, 1)->type == HSD_TE_CNST ||
           TEVIN(t, base, 2)->type == HSD_TE_CNST || TEVIN(t, base, 3)->type == HSD_TE_CNST;
}

/* bias en medios: GX_TB_ADDHALF (1) = +1, GX_TB_SUBHALF (2) = −1 */
static s32 bias_half(u8 b) {
    switch (b) {
    case 1: return 1;
    case 2: return -1;
    default: return 0;
    }
}

/* suma a b el bias de la etapa y lo vuelve a codificar en out; 0 si queda fuera de ±½ */
static s32 bias_merge(s32 b, u8 tb, u8* out) {
    switch (tb) {
    case 1: b += 1; break;
    case 2: b -= 1; break;
    }
    switch (b) {
    case 0: *out = 0; return 1;
    case 1: *out = 1; return 1;
    case -1: *out = 2; return 1;
    default: return 0;
    }
}

/* escala en mitades: GX_CS_SCALE_1 (0) = 2, SCALE_2 (1) = 4, SCALE_4 (2) = 8, DIVIDE_2 (3) = 1 (otra: 2) */
static s32 scale_half(u8 s) {
    switch (s) {
    case 0: return 2;
    case 1: return 4;
    case 2: return 8;
    case 3: return 1;
    default: return 2;
    }
}

/* producto de las dos escalas recodificado en out; 0 si no es ½, 1, 2 ni 4 */
static s32 scale_merge(u8 ts, u8 ss, u8* out) {
    s32 p = scale_half(ts) * scale_half(ss) / 2;

    switch (p) {
    case 2: *out = 0; return 1;
    case 4: *out = 1; return 1;
    case 8: *out = 2; return 1;
    case 1: *out = 3; return 1;
    default: return 0;
    }
}

/* la etapa hereda de la fuente la textura, el canal y los swaps que no tenga */
static void merge_fill(HSD_TETev* tev, HSD_TETev* src) {
    if (tev->tex == 0) tev->tex = src->tex;
    if (tev->chan == 0xFF) tev->chan = src->chan;
    if (tev->tex_swap == 0xFF) tev->tex_swap = src->tex_swap;
    if (tev->ras_swap == 0xFF) tev->ras_swap = src->ras_swap;
}

/* copia la entrada y referencia la nueva */
static void in_take(HSD_TevInput* dst, HSD_TevInput* src) {
    in_copy(dst, src);
    HSD_TExpRef(GP_RAW(HSD_TExp, dst->exp), dst->sel);
}

/* igual, soltando después la que había */
static void in_replace(HSD_TevInput* dst, HSD_TevInput* src) {
    u32 old_e = dst->exp;
    u8 old_s = dst->sel;

    in_take(dst, src);
    HSD_TExpUnref(GP_RAW(HSD_TExp, old_e), old_s);
}

/* fusión con la fuente que está en a (base 0x24 color / 0x44 alfa); 0 si bias o escala no caben */
static s32 merge_a(HSD_TETev* tev, u32 e, u8 s, s32 alpha) {
    HSD_TETev* src = DP(HSD_TETev, e);
    u32 base = alpha ? 0x44 : 0x24;
    u8 sc = alpha ? src->a_scale : src->c_scale;
    u8 bias, scale;
    s32 j;

    if (sc == 0) {
        s32 b = bias_half(alpha ? src->a_bias : src->c_bias);

        if ((alpha ? tev->a_op : tev->c_op) == 1) b = -b;
        if (!bias_merge(b, alpha ? tev->a_bias : tev->c_bias, &bias)) return 0;
        scale = alpha ? tev->a_scale : tev->c_scale;
    } else {
        if (TEVIN(tev, base, 3)->sel != 7) return 0;
        if ((alpha ? tev->a_bias : tev->c_bias) != 0) return 0;
        if (!scale_merge(alpha ? tev->a_scale : tev->c_scale, sc, &scale)) return 0;
        bias = alpha ? src->a_bias : src->c_bias;
    }
    if (alpha) {
        if (tev->a_op == 1) tev->a_op = (src->a_op == 0);
        else tev->a_op = src->a_op;
    } else {
        if (tev->c_op == 1) tev->c_op = (src->c_op == 0);
        else tev->c_op = src->c_op;
    }
    for (j = 0; j < 3; j++) in_take(TEVIN(tev, base, j), TEVIN(src, base, j));
    if (alpha) {
        tev->a_bias = bias;
        tev->a_scale = scale;
    } else {
        tev->c_bias = bias;
        tev->c_scale = scale;
    }
    HSD_TExpUnref((HSD_TExp*)src, s);
    merge_fill(tev, src);
    return 1;
}

/* intento 1/3: c = 0 y operación suma o resta; la fuente en a o, si es suma, en d (cambiando a por d) */
static s32 merge_ad(HSD_TETev* tev, s32 alpha) {
    u32 base = alpha ? 0x44 : 0x24;
    u8 op = alpha ? tev->a_op : tev->c_op;
    HSD_TevInput* in0 = TEVIN(tev, base, 0);
    HSD_TevInput* in3 = TEVIN(tev, base, 3);
    u8 t0, s0, s3;
    u32 e0, e3;
    HSD_TETev* src;

    if (op != 0 && op != 1) return 0;
    if (TEVIN(tev, base, 2)->sel != 7) return 0;
    t0 = in0->type;
    e0 = in0->exp;
    s0 = in0->sel;
    /* fuente en a (el color exige el selector RGB) */
    if (t0 == HSD_TE_TEV && (alpha || s0 == 1)) {
        src = DP(HSD_TETev, e0);
        if ((alpha ? A_RANGE(src) : C_RANGE(src)) == 0 && TEVIN(src, base, 3)->sel == 7 && !merge_conflict(tev, src) &&
            (!has_cnst(tev, base) || !has_cnst(src, base)))
            return merge_a(tev, e0, s0, alpha);
    }
    /* fuente en d: solo con suma */
    e3 = in3->exp;
    s3 = in3->sel;
    if (op != 0) return 0;
    if (in3->type != HSD_TE_TEV) return 0;
    if (!alpha && s3 != 1) return 0;
    src = DP(HSD_TETev, e3);
    if ((alpha ? A_RANGE(src) : C_RANGE(src)) != 0) return 0;
    if (TEVIN(src, base, 3)->sel != 7) return 0;
    if (merge_conflict(tev, src)) return 0;
    if (alpha) {
        if (has_cnst(src, base)) return 0; /* el original mira dos veces la fuente (no la etapa) */
    } else if (has_cnst(tev, base) && has_cnst(src, base)) {
        return 0;
    }
    /* a pasa a d: si a es una etapa que se sale de rango sin clamp, no */
    if (t0 == HSD_TE_TEV) {
        HSD_TETev* a = DP(HSD_TETev, e0);

        if (!alpha && s0 == 1) {
            if (C_RANGE(a) != 0 && a->c_clamp != 1) return 0;
        } else {
            if (A_RANGE(a) != 0 && a->a_clamp != 1) return 0;
        }
    }
    {
        u32 a0 = ((gu32*)in0)[0].v;
        u32 a1 = ((gu32*)in0)[1].v;
        u32 d0 = ((gu32*)in3)[0].v;
        u32 d1 = ((gu32*)in3)[1].v;

        ((gu32*)in0)[0].v = d0;
        ((gu32*)in0)[1].v = d1;
        ((gu32*)in3)[0].v = a0;
        ((gu32*)in3)[1].v = a1;
    }
    return merge_a(tev, e3, s3, alpha); /* si falla, el cambio de a por d se queda */
}

/* intento 2/4: la fuente en d */
static s32 merge_d(HSD_TETev* tev, s32 alpha) {
    u32 base = alpha ? 0x44 : 0x24;
    HSD_TevInput* in3 = TEVIN(tev, base, 3);
    u8 t3 = in3->type;
    u32 e3 = in3->exp;
    u8 s3 = in3->sel;
    HSD_TETev* src;
    u8 bias, scale;
    s32 j;

    if (t3 != HSD_TE_TEV) return 0;
    if (!alpha && s3 != 1) return 0;
    src = DP(HSD_TETev, e3);
    if (merge_conflict(tev, src)) return 0;
    if (has_cnst(tev, base) && has_cnst(src, base)) return 0;
    if ((alpha ? A_RANGE(src) : C_RANGE(src)) != 0 && (alpha ? src->a_clamp : src->c_clamp) == 1) {
        /* la fuente se sale de rango pero tiene clamp: la etapa tiene que pasar d tal cual (a = c = 0, sin bias) */
        u8 ts = alpha ? tev->a_scale : tev->c_scale;

        if (TEVIN(tev, base, 0)->sel != 7 || TEVIN(tev, base, 2)->sel != 7) return 0;
        if ((alpha ? tev->a_bias : tev->c_bias) != 0) return 0;
        if (ts == 3) return 0;
        if (!scale_merge(ts, alpha ? src->a_scale : src->c_scale, &scale)) return 0;
        if (alpha) {
            tev->a_bias = src->a_bias;
            tev->a_scale = scale;
            if (tev->a_clamp != 1) tev->a_clamp = src->a_clamp;
        } else {
            tev->c_bias = src->c_bias;
            tev->c_scale = scale;
            if (tev->c_clamp != 1) tev->c_clamp = src->c_clamp;
        }
        merge_fill(tev, src);
        for (j = 0; j < 4; j++) in_replace(TEVIN(tev, base, j), TEVIN(src, base, j));
        return 1;
    }
    /* el color, si el alfa no es nulo, suma, resta ni comparación de alfa, exige una fuente que solo pase su d */
    if (!alpha) {
        u8 aop = tev->a_op;

        if (aop != 0xFF && (u8)(aop - 0xE) > 1 && aop > 1) {
            if (src->c_in[0].sel != 7 || src->c_in[1].sel != 7 || src->c_in[2].sel != 7) return 0;
        }
    }
    if ((alpha ? src->a_scale : src->c_scale) == 0) {
        if (TEVIN(tev, base, 0)->sel != 7 || TEVIN(tev, base, 2)->sel != 7) {
            if (TEVIN(src, base, 0)->sel != 7 || TEVIN(src, base, 2)->sel != 7) return 0;
        }
        if (!bias_merge(bias_half(alpha ? src->a_bias : src->c_bias), alpha ? tev->a_bias : tev->c_bias, &bias))
            return 0;
        scale = alpha ? tev->a_scale : tev->c_scale;
    } else {
        if (TEVIN(tev, base, 0)->sel != 7 || TEVIN(tev, base, 1)->sel != 7 || TEVIN(tev, base, 2)->sel != 7) return 0;
        if ((alpha ? tev->a_bias : tev->c_bias) != 0) return 0;
        if (!scale_merge(alpha ? tev->a_scale : tev->c_scale, alpha ? src->a_scale : src->c_scale, &scale)) return 0;
        bias = alpha ? src->a_bias : src->c_bias;
    }
    in_take(in3, TEVIN(src, base, 3));
    if (alpha) {
        tev->a_bias = bias;
        tev->a_scale = scale;
    } else {
        tev->c_bias = bias;
        tev->c_scale = scale;
    }
    merge_fill(tev, src);
    if (TEVIN(src, base, 0)->sel != 7 || TEVIN(src, base, 1)->sel != 7 || TEVIN(src, base, 2)->sel != 7) {
        for (j = 0; j < 3; j++) in_replace(TEVIN(tev, base, j), TEVIN(src, base, j));
    }
    HSD_TExpUnref((HSD_TExp*)src, s3);
    return 1;
}

s32 SimplifyByMerge(HSD_TETev* tev) {
    s32 ret = 0;
    s32 changed;

    do {
        changed = 0;
        if (merge_ad(tev, 0)) changed = 1;
        if (merge_d(tev, 0)) changed = 1;
        if (merge_ad(tev, 1)) changed = 1;
        if (merge_d(tev, 1)) changed = 1;
        if (changed) ret = 1;
    } while (changed);
    return ret;
}

/* rango del resultado tras bias y escala (en 1/256): 1 si puede pasar de 1.0 (o si hay resta, sustracción de la mitad
 * o d es otra etapa sin clamp que ya se sale) */
static u8 tev_range(s32 r) {
    u32 x = (u32)r ^ 0x100;

    return (u8)(((u32)PPC_SRAW((s32)x, 1) - (x & (u32)r)) >> 31);
}

static s32 tev_scale(s32 r, u8 scale) {
    switch (scale) {
    case 1: return (s32)((u32)r << 1);
    case 2: return (s32)((u32)r << 2);
    case 3: return PPC_SRAW((s32)((u32)r + ((u32)r >> 31)), 1);
    default: return r;
    }
}

void CalcTevRange(HSD_TETev* tev) {
    s32 r = 0;
    s32 k;

    if (tev->c_in[3].sel != 7) {
        if (HSD_TExpGetType(GP_RAW(HSD_TExp, tev->c_in[3].exp)) == HSD_TE_TEV) {
            if (tev->c_in[3].sel == 1) {
                HSD_TETev* d = DP(HSD_TETev, tev->c_in[3].exp);

                if (d->c_clamp != 1 && C_RANGE(d) == 1) {
                    C_RANGE(tev) = 1;
                    goto alpha;
                }
            } else {
                HSD_TETev* d = DP(HSD_TETev, tev->c_in[3].exp);

                if (d->a_clamp != 1 && A_RANGE(d) == 1) {
                    C_RANGE(tev) = 1;
                    goto alpha;
                }
            }
        }
        r = 0x100;
    }
    for (k = 0; k < 3; k++) {
        if (TEVIN(tev, 0x24, k)->sel != 7) {
            if (tev->c_op == 1) {
                C_RANGE(tev) = 1;
                goto alpha;
            }
            r += 0x100;
            break;
        }
    }
    if (tev->c_bias == 2) {
        C_RANGE(tev) = 1;
        goto alpha;
    }
    if (tev->c_bias == 1) r += 0x80;
    r = tev_scale(r, tev->c_scale);
    C_RANGE(tev) = tev_range(r);
alpha:
    r = 0;
    if (tev->a_in[3].sel != 7) {
        if (HSD_TExpGetType(GP_RAW(HSD_TExp, tev->a_in[3].exp)) == HSD_TE_TEV) {
            HSD_TETev* d = DP(HSD_TETev, tev->a_in[3].exp);

            if (d->a_clamp != 1 && A_RANGE(d) == 1) {
                A_RANGE(tev) = 1;
                return;
            }
        }
        r = 0x100;
    }
    for (k = 0; k < 3; k++) {
        if (TEVIN(tev, 0x44, k)->sel != 7) {
            if (tev->a_op == 1) {
                A_RANGE(tev) = 1;
                return;
            }
            r += 0x100;
            break;
        }
    }
    if (tev->a_bias == 2) {
        A_RANGE(tev) = 1;
        return;
    }
    if (tev->a_bias == 1) r += 0x80;
    r = tev_scale(r, tev->a_scale);
    A_RANGE(tev) = tev_range(r);
}

/* simplifica una etapa y, recursivamente, sus fuentes; devuelve 1 si ha cambiado algo */
s32 HSD_TExpSimplify(HSD_TExp* texp) {
    s32 ret = 0;
    HSD_TETev* tev;

    if (HSD_TExpGetType(texp) != HSD_TE_TEV) return 0;
    tev = (HSD_TETev*)texp;
    if (SimplifySrc(tev)) ret = 1;
    if (SimplifyThis(tev)) ret = 1;
    if (SimplifyByMerge(tev)) ret = 1;
    CalcTevRange(tev);
    return ret;
}

/* tras asignar registros: pliega las fuentes que solo pasan un inmediato o una konst (con el mismo selector de konst
 * que la etapa, o tomándolo si no tiene). El asm devuelve 0 (texp.c lo declara void). */
void HSD_TExpSimplify2(HSD_TExp* texp) {
    HSD_TETev* tev = (HSD_TETev*)texp;
    s32 j;

    for (j = 0; j < 4; j++) {
        HSD_TevInput* in = TEVIN(tev, 0x24, j);
        u8 type = in->type;
        u32 e = in->exp;
        u8 sel = in->sel;
        HSD_TETev* src;

        if (type != HSD_TE_TEV || sel != 1) continue;
        src = DP(HSD_TETev, e);
        if (src->c_op != 0 || src->c_in[0].sel != 7 || src->c_in[1].sel != 7 || src->c_bias != 0 || src->c_scale != 0)
            continue;
        switch (src->c_in[3].type) {
        case 6:
            if (tev->kcsel == 0xFF) tev->kcsel = src->kcsel;
            else if (tev->kcsel != src->kcsel) continue;
            /* fall through */
        case 5:
            in_copy(in, &src->c_in[3]);
            HSD_TExpRef(GP_RAW(HSD_TExp, in->exp), in->sel);
            HSD_TExpUnref((HSD_TExp*)src, sel);
            break;
        }
    }
    for (j = 0; j < 4; j++) {
        HSD_TevInput* in = TEVIN(tev, 0x44, j);
        u8 type = in->type;
        u32 e = in->exp;
        u8 sel = in->sel;
        HSD_TETev* src;

        if (type != HSD_TE_TEV) continue;
        src = DP(HSD_TETev, e);
        if (src->a_op != 0 || src->a_in[0].sel != 7 || src->a_in[1].sel != 7 || src->a_bias != 0 || src->a_scale != 0)
            continue;
        switch (src->a_in[3].type) {
        case 6:
            if (tev->kasel == 0xFF) tev->kasel = src->kasel;
            else if (tev->kasel != src->kasel) continue;
            /* fall through */
        case 5:
            in_copy(in, &src->a_in[3]);
            HSD_TExpRef(GP_RAW(HSD_TExp, in->exp), in->sel);
            HSD_TExpUnref((HSD_TExp*)src, sel);
            break;
        }
    }
}
#endif
