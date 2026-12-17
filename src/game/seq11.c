/* RKO (27/09/26 13:12) — T5.29: trozo de seq.c (0x800AA9B8-0x800AB754, G4NJDA): SEQ_CmdMEM y los grupos 0x56 y 0x55 de la VM (texturas de ojos y objetos). SG4JDA parchea el grupo 0x55 (Allow Additional Eye Textures: C2 + dos nop) → MatchingFor(G4NJDA); en el port, la lógica de SCON4 va tras SCON4(). En el DOL, su asm original; en el port, C por frontera del grupo 0x55. */
#include "game/seq.h"

EXTERN_C_BEGIN
seqw* seq_opcode_group_55(_SEQ_T* seq, SREG_T* r, seqw* pc);
EXTERN_C_END

#if defined(__MWERKS__)
void HSD_CObjGetEyePosition();
void HSD_Rand();
void MATH_atan2();
void SLIB_M_Free__FUlPv();
void file_sprintf_concat();
void fn_8001D71C();
void fn_80042254();
void fn_800710B0();
void fn_80076B40();
void fn_80087B40();
void fn_800A1298();
void fn_800A14CC();
void fn_800A1590();
void fn_800A1610();
void fn_800A1718();
void fn_800D0E68();
void fn_800D6844();
void fn_800D6858();
void fn_800E156C();
extern u8 jumptable_8020E5E0[];
extern u8 lbl_80222BA8[];
extern u8 lbl_802261D8[];
extern const u8 lbl_80279738[5];
void load_texture();
void maybeLoadBonePosition();
void memcpy();
void memset();
void SEQ_CmdMEM__FP6_SEQ_TP6SREG_TPUi();
void seq_opcode_group_56();

asm void SEQ_CmdMEM__FP6_SEQ_TP6SREG_TPUi() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0xa
    bgt lbl_800AAC48
    lis r5, jumptable_8020E5E0@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020E5E0@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    lis r5, lbl_80222BA8@ha
    addi r0, r5, lbl_80222BA8@l
    mr r31, r3
    lwz r4, 0x0(r4)
    mr r3, r0
    bl F_LoadMalloc
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800AAC48
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    lis r5, lbl_80222BA8@ha
    addi r0, r5, lbl_80222BA8@l
    mr r31, r3
    lwz r4, 0x0(r4)
    mr r3, r0
    bl M_Alloc_Full
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800AAC48
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lis r4, lbl_80222BA8@ha
    mr r31, r3
    addi r0, r4, lbl_80222BA8@l
    mr r3, r0
    bl HeapDoNothing
    lis r5, lbl_80222BA8@ha
    mr r4, r3
    addi r3, r5, lbl_80222BA8@l
    bl F_LoadMalloc
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800AAC48
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0xc(r1)
    lis r6, lbl_80222BA8@ha
    lwz r5, 0x8(r1)
    addi r0, r6, lbl_80222BA8@l
    lwz r4, 0x0(r4)
    mr r31, r3
    lwz r5, 0x0(r5)
    mr r3, r0
    bl fn_80013068
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800AAC48
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r4, 0x0(r4)
    cmpwi r4, 0x0
    beq lbl_800AAC48
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    b lbl_800AAC48
    lwz r29, 0x5c(r30)
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    lwz r5, 0x0(r29)
    bl memcpy
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800AAC48
    lwz r29, 0x5c(r30)
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    lwz r5, 0x0(r29)
    bl memset
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800AAC48
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    lis r5, lbl_80222BA8@ha
    mr r31, r3
    lwz r4, 0x0(r4)
    addi r3, r5, lbl_80222BA8@l
    mr r5, r31
    bl fn_80012DE4
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
lbl_800AABC4:
    lwz r3, 0x0(r31)
    clrrwi. r0, r3, 24
    beq lbl_800AABF0
    rlwinm. r0, r3, 0, 8, 15
    beq lbl_800AABF0
    rlwinm. r0, r3, 0, 16, 23
    beq lbl_800AABF0
    clrlwi. r0, r3, 24
    beq lbl_800AABF0
    addi r31, r31, 0x4
    b lbl_800AABC4
lbl_800AABF0:
    addi r31, r31, 0x4
    b lbl_800AAC48
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0xc(r1)
    lis r6, lbl_80222BA8@ha
    lwz r5, 0x8(r1)
    addi r0, r6, lbl_80222BA8@l
    lwz r4, 0x0(r4)
    mr r31, r3
    lwz r5, 0x0(r5)
    mr r3, r0
    bl fn_80012DE4
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800AAC48
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl HeapGetLastUnused
    addi r31, r31, 0x4
lbl_800AAC48:
    lwz r0, 0x24(r1)
    mr r3, r31
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void seq_opcode_group_56() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r5
    stw r29, 0x14(r1)
    mr r29, r4
    lwz r0, 0x0(r30)
    lwz r5, 0x14(r3)
    extrwi r0, r0, 8, 8
    cmpwi r0, 0x10
    lwz r31, 0x38(r5)
    beq lbl_800AAD04
    bge lbl_800AACB0
    cmpwi r0, 0x0
    beq lbl_800AACBC
    b lbl_800AAD04
lbl_800AACB0:
    cmpwi r0, 0x20
    beq lbl_800AACC8
    b lbl_800AAD04
lbl_800AACBC:
    bl fn_800E156C
    addi r30, r30, 0x4
    b lbl_800AAD04
lbl_800AACC8:
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x954(r31)
    mr r30, r3
    cmplwi r4, 0x0
    bne lbl_800AACF0
    lwz r3, 0x40(r4)
    lwz r4, 0x40(r3)
lbl_800AACF0:
    lwz r3, 0x8(r1)
    lwz r0, 0x1c(r4)
    lwz r3, 0x0(r3)
    subf r0, r3, r0
    stw r0, 0x54(r29)
lbl_800AAD04:
    lwz r0, 0x24(r1)
    mr r3, r30
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm seqw* seq_opcode_group_55(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stmw r25, 0x44(r1)
    mr r28, r5
    mr r25, r3
    mr r27, r4
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmpwi r0, 0x11
    beq lbl_800AB528
    bge lbl_800AADAC
    cmpwi r0, 0x5
    beq lbl_800AB2D8
    bge lbl_800AAD88
    cmpwi r0, 0x2
    beq lbl_800AAEB0
    bge lbl_800AAD7C
    cmpwi r0, 0x0
    beq lbl_800AADF4
    bge lbl_800AAE4C
    b lbl_800AB73C
lbl_800AAD7C:
    cmpwi r0, 0x4
    bge lbl_800AB73C
    b lbl_800AAEFC
lbl_800AAD88:
    cmpwi r0, 0x8
    beq lbl_800AB488
    bge lbl_800AADA0
    cmpwi r0, 0x7
    bge lbl_800AB3D8
    b lbl_800AB3B8
lbl_800AADA0:
    cmpwi r0, 0x10
    bge lbl_800AB4D8
    b lbl_800AB73C
lbl_800AADAC:
    cmpwi r0, 0x82
    beq lbl_800AB6A4
    bge lbl_800AADD0
    cmpwi r0, 0x80
    beq lbl_800AB5F0
    bge lbl_800AB660
    cmpwi r0, 0x20
    beq lbl_800AB588
    b lbl_800AB73C
lbl_800AADD0:
    cmpwi r0, 0xa1
    beq lbl_800AB714
    bge lbl_800AADE8
    cmpwi r0, 0xa0
    bge lbl_800AB6E8
    b lbl_800AB73C
lbl_800AADE8:
    cmpwi r0, 0xff
    beq lbl_800AB738
    b lbl_800AB73C
lbl_800AADF4:
    mr r6, r28
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    lis r5, lbl_802261D8@ha
    addi r5, r5, lbl_802261D8@l
    mr r27, r3
    lwz r0, 0x0(r4)
    slwi r0, r0, 2
    add r3, r5, r0
    lwz r3, 0x2220(r3)
    lwz r0, 0x880(r3)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_800AAE44
    lwz r4, 0x110(r3)
    lwz r5, 0x0(r27)
    lwz r6, 0x4(r27)
    lwz r7, 0x8(r27)
    lwz r8, 0xc(r27)
    bl fn_800A14CC
lbl_800AAE44:
    addi r28, r27, 0x10
    b lbl_800AB73C
lbl_800AAE4C:
    mr r6, r28
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    lis r5, lbl_802261D8@ha
    mr r28, r3
    lwz r0, 0x0(r4)
    addi r4, r5, lbl_802261D8@l
    slwi r0, r0, 2
    add r3, r4, r0
    lwz r27, 0x2220(r3)
    lwz r0, 0x880(r27)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_800AAE8C
    mr r3, r27
    bl fn_800A1610
lbl_800AAE8C:
    lwz r3, 0x880(r27)
    li r0, 0x0
    rlwinm r3, r3, 0, 31, 28
    stw r3, 0x880(r27)
    stw r0, 0x8a0(r27)
    stw r0, 0x8a4(r27)
    stw r0, 0x8b0(r27)
    stw r0, 0x8b4(r27)
    b lbl_800AB73C
lbl_800AAEB0:
    mr r6, r28
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    lis r5, lbl_802261D8@ha
    mr r28, r3
    lwz r0, 0x0(r4)
    addi r4, r5, lbl_802261D8@l
    slwi r0, r0, 2
    add r3, r4, r0
    lwz r27, 0x2220(r3)
    lwz r0, 0x880(r27)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_800AB73C
    mr r3, r27
    bl fn_800A1718
    li r0, 0x78
    stw r0, 0x884(r27)
    b lbl_800AB73C
lbl_800AAEFC:
    mr r6, r28
    addi r5, r1, 0xc
    li r29, 0x1
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    lis r5, lbl_802261D8@ha
    mr r28, r3
    lwz r0, 0x0(r4)
    addi r4, r5, lbl_802261D8@l
    slwi r0, r0, 2
    add r3, r4, r0
    lwz r31, 0x2220(r3)
    cmplwi r31, 0x0
    beq lbl_800AAF40
    lwz r0, 0x868(r31)
    cmpwi r0, 0x0
    beq lbl_800AAF50
lbl_800AAF40:
    li r0, 0x0
    stw r0, 0x4c(r27)
    stw r0, 0x54(r27)
    b lbl_800AB73C
lbl_800AAF50:
    lwz r30, 0x40(r31)
    li r3, 0x8
    bl fn_80076B40
    cmpwi r3, 0x0
    bne lbl_800AAF70
    lwz r0, 0x880(r31)
    andi. r0, r0, 0x12
    beq lbl_800AAF80
lbl_800AAF70:
    li r0, 0x0
    stw r0, 0x4c(r27)
    stw r0, 0x54(r27)
    b lbl_800AB73C
lbl_800AAF80:
    li r3, 0x8
    bl fn_80076B40
    cmpwi r3, 0x0
    bne lbl_800AAF9C
    lwz r0, 0x880(r31)
    andi. r0, r0, 0x12
    beq lbl_800AAFAC
lbl_800AAF9C:
    li r0, 0x0
    stw r0, 0x4c(r27)
    stw r0, 0x54(r27)
    b lbl_800AB73C
lbl_800AAFAC:
    li r3, 0x4
    bl fn_80076B40
    cmpwi r3, 0x0
    beq lbl_800AB010
    li r0, 0x0
    mr r3, r31
    stw r0, 0x4c(r27)
    li r5, 0x0
    li r6, 0x2
    li r7, 0xa0
    stw r0, 0x54(r27)
    li r8, 0x0
    lwz r4, 0x110(r31)
    bl fn_800A14CC
    lwz r0, 0x1c(r31)
    cmpwi r0, 0x21
    bne lbl_800AB73C
    lwz r4, 0x110(r31)
    mr r3, r31
    li r5, 0x0
    li r6, 0x2
    li r7, 0xa0
    li r8, 0x1
    bl fn_800A14CC
    b lbl_800AB73C
lbl_800AB010:
    li r3, 0x1
    bl fn_80076B40
    cmpwi r3, 0x0
    beq lbl_800AB098
    li r3, 0x0
    bl fn_8001D71C
    addi r4, r1, 0x1c
    bl HSD_CObjGetEyePosition
    lfs f2, 0x19c(r31)
    addi r3, r1, 0x10
    lfs f0, 0x1c(r1)
    lfs f1, 0x20(r1)
    fsubs f2, f2, f0
    lfs f0, 0x24(r1)
    stfs f2, 0x10(r1)
    lfs f2, 0x1a0(r31)
    fsubs f1, f2, f1
    stfs f1, 0x14(r1)
    lfs f1, 0x1a4(r31)
    fsubs f0, f1, f0
    stfs f0, 0x18(r1)
    bl fn_80042254
    lwz r4, 0x110(r31)
    lwz r0, 0x1b0(r31)
    lwz r4, 0x3c(r4)
    subf r0, r0, r3
    lwz r3, 0x4e0(r4)
    slwi r0, r0, 16
    srawi r30, r0, 16
    lfs f1, 0x6c(r3)
    lfs f2, 0x4c(r3)
    bl MATH_atan2
    mr r25, r3
    b lbl_800AB190
lbl_800AB098:
    lwz r0, 0x148(r31)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_800AB0C0
    lwz r0, 0x954(r31)
    cmplwi r0, 0x0
    beq lbl_800AB0B8
    mr r30, r0
    b lbl_800AB0EC
lbl_800AB0B8:
    li r30, 0x0
    b lbl_800AB0EC
lbl_800AB0C0:
    lis r4, lbl_802261D8@ha
    lis r3, 0x8000
    addi r4, r4, lbl_802261D8@l
    lwz r4, 0x8(r4)
    addi r0, r3, 0xc
    and. r0, r4, r0
    beq lbl_800AB0EC
    bl fn_800D0E68
    cmpwi r3, 0x0
    beq lbl_800AB0EC
    li r30, 0x0
lbl_800AB0EC:
    lwz r3, 0x110(r31)
    lwz r3, 0x3c(r3)
    lwz r26, 0x4e0(r3)
    lfs f1, 0x6c(r26)
    lfs f2, 0x4c(r26)
    bl MATH_atan2
    cmplwi r30, 0x0
    mr r25, r3
    beq lbl_800AB184
    mr r3, r26
    bl fn_80087B40
    addi r4, r1, 0x28
    bl maybeLoadBonePosition
    lwz r3, 0x110(r30)
    lwz r3, 0x3c(r3)
    lwz r3, 0x4e0(r3)
    bl fn_80087B40
    addi r4, r1, 0x1c
    bl maybeLoadBonePosition
    lfs f1, 0x28(r1)
    addi r3, r1, 0x10
    lfs f0, 0x1c(r1)
    lfs f3, 0x2c(r1)
    lfs f2, 0x20(r1)
    fsubs f4, f1, f0
    lfs f1, 0x30(r1)
    lfs f0, 0x24(r1)
    fsubs f2, f3, f2
    stfs f4, 0x10(r1)
    fsubs f0, f1, f0
    stfs f2, 0x14(r1)
    stfs f0, 0x18(r1)
    bl fn_80042254
    lwz r0, 0x1b0(r31)
    subf r0, r0, r3
    slwi r0, r0, 16
    srawi r30, r0, 16
    b lbl_800AB190
lbl_800AB184:
    lwz r25, 0x1b0(r31)
    li r30, 0x0
    li r29, 0x0
lbl_800AB190:
    cmpwi r29, 0x0
    beq lbl_800AB230
    lwz r0, 0x1b0(r31)
    subf. r25, r0, r25
    bge lbl_800AB1AC
    addis r25, r25, 0x1
    b lbl_800AB1BC
lbl_800AB1AC:
    lis r0, 0xffff
    cmpw r25, r0
    bge lbl_800AB1BC
    addis r25, r25, 0x2
lbl_800AB1BC:
    lis r3, 0x1
    subf r25, r30, r25
    addi r0, r3, -0x8000
    cmpw r25, r0
    ble lbl_800AB1D8
    subis r25, r25, 0x1
    b lbl_800AB1E4
lbl_800AB1D8:
    cmpwi r25, -0x8000
    bge lbl_800AB1E4
    addis r25, r25, 0x1
lbl_800AB1E4:
    cmpwi r25, -0x2e38
    mr r26, r25
    bge lbl_800AB1F8
    li r26, -0x2e38
    b lbl_800AB204
lbl_800AB1F8:
    cmpwi r25, 0x2e38
    ble lbl_800AB204
    li r26, 0x2e38
lbl_800AB204:
    lis r3, 0x3763
    addi r26, r26, 0x2e38
    subi r0, r3, 0x128d
    mulhw r0, r0, r26
    srawi r0, r0, 10
    srwi r3, r0, 31
    add r26, r0, r3
    cmpwi r26, 0x5
    blt lbl_800AB234
    li r26, 0x4
    b lbl_800AB234
lbl_800AB230:
    li r26, 0x2
lbl_800AB234:
    li r3, 0x2
    bl fn_80076B40
    cmpwi r3, 0x0
    bne lbl_800AB284
    cmpwi r26, 0x2
    bne lbl_800AB284
    lwz r3, 0x884(r31)
    subic. r0, r3, 0x1
    stw r0, 0x884(r31)
    bgt lbl_800AB284
    bl HSD_Rand
    rlwinm r3, r3, 6, 10, 25
    li r0, 0x1
    srawi r3, r3, 16
    addze r3, r3
    addi r3, r3, 0x78
    stw r3, 0x884(r31)
    stw r0, 0x4c(r27)
    stw r0, 0x54(r27)
    b lbl_800AB73C
lbl_800AB284:
    lwz r4, 0x110(r31)
    mr r3, r31
    mr r6, r26
    li r5, 0x0
    li r7, 0xa0
    li r8, 0x0
    bl fn_800A14CC
    lwz r0, 0x1c(r31)
    cmpwi r0, 0x21
    bne lbl_800AB2C8
    lwz r4, 0x110(r31)
    mr r3, r31
    mr r6, r26
    li r5, 0x0
    li r7, 0xa0
    li r8, 0x1
    bl fn_800A14CC
lbl_800AB2C8:
    li r0, 0x0
    stw r0, 0x4c(r27)
    stw r0, 0x54(r27)
    b lbl_800AB73C
lbl_800AB2D8:
    mr r7, r28
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    lwz r0, 0x880(r3)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_800AB3B0
    lwz r0, 0x8(r31)
    lwz r5, 0x14(r25)
    lwz r4, 0x8(r1)
    slwi r6, r0, 4
    addi r7, r6, 0x898
    lwz r5, 0x5c(r5)
    lwz r0, 0x0(r4)
    add r7, r3, r7
    add r0, r5, r0
    stw r0, 0xc(r7)
    lwz r0, 0x8(r31)
    cmplwi r0, 0x0
    bne lbl_800AB344
    lwz r0, 0x880(r3)
    ori r0, r0, 0x6
    stw r0, 0x880(r3)
    b lbl_800AB350
lbl_800AB344:
    lwz r0, 0x880(r3)
    ori r0, r0, 0x82
    stw r0, 0x880(r3)
lbl_800AB350:
    lwz r0, 0x0(r31)
    stw r0, 0x4(r7)
    lwz r0, 0x4(r31)
    stw r0, 0x8(r7)
    lwz r6, 0xc(r7)
    lha r0, 0x4(r6)
    stw r0, 0x0(r7)
    lwz r4, 0x114(r3)
    lwz r0, 0x0(r4)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_800AB398
    lha r5, 0x0(r6)
    li r7, 0xa0
    lwz r4, 0x110(r3)
    lha r6, 0x6(r6)
    lwz r8, 0x8(r31)
    bl fn_800A14CC
    b lbl_800AB3B0
lbl_800AB398:
    lha r5, 0x0(r6)
    li r7, 0xa0
    lwz r4, 0x110(r3)
    lha r6, 0x2(r6)
    lwz r8, 0x8(r31)
    bl fn_800A14CC
lbl_800AB3B0:
    addi r28, r31, 0xc
    b lbl_800AB73C
lbl_800AB3B8:
    mr r6, r28
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r28, r3
    lwz r3, 0x0(r4)
    bl fn_800A1298
    b lbl_800AB73C
lbl_800AB3D8:
    mr r6, r28
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    lis r5, lbl_802261D8@ha
    addi r5, r5, lbl_802261D8@l
    mr r27, r3
    lwz r0, 0x0(r4)
    slwi r0, r0, 2
    add r3, r5, r0
    lwz r28, 0x2220(r3)
    lwz r0, 0x880(r28)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_800AB480
    lwz r3, 0x114(r28)
    cmplwi r3, 0x0
    beq lbl_800AB464
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_800AB448
    lwz r4, 0x110(r28)
    mr r3, r28
    lwz r5, 0x0(r27)
    lwz r6, 0xc(r27)
    lwz r7, 0x8(r27)
    lwz r8, 0x10(r27)
    bl fn_800A14CC
    b lbl_800AB464
lbl_800AB448:
    lwz r4, 0x110(r28)
    mr r3, r28
    lwz r5, 0x0(r27)
    lwz r6, 0x4(r27)
    lwz r7, 0x8(r27)
    lwz r8, 0x10(r27)
    bl fn_800A14CC
lbl_800AB464:
    lwz r3, 0x880(r28)
    li r0, -0x85
    ori r3, r3, 0x2
    stw r3, 0x880(r28)
    lwz r3, 0x880(r28)
    and r0, r3, r0
    stw r0, 0x880(r28)
lbl_800AB480:
    addi r28, r27, 0x14
    b lbl_800AB73C
lbl_800AB488:
    mr r6, r28
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r28, r3
    lwz r5, 0x0(r4)
    lwz r4, 0x880(r5)
    rlwinm. r0, r4, 0, 27, 27
    bne lbl_800AB73C
    li r3, -0x87
    li r0, 0x0
    and r3, r4, r3
    stw r3, 0x880(r5)
    stw r0, 0x8a4(r5)
    stw r0, 0x898(r5)
    stw r0, 0x8a0(r5)
    stw r0, 0x8b4(r5)
    stw r0, 0x8a8(r5)
    stw r0, 0x8b0(r5)
    b lbl_800AB73C
lbl_800AB4D8:
    mr r6, r28
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r28, r3
    lwz r3, 0x0(r4)
    lwz r0, 0x24(r3)
    cmpwi r0, 0x1
    beq lbl_800AB508
    lwz r0, 0x854(r3)
    rlwinm. r0, r0, 0, 29, 30
    beq lbl_800AB518
lbl_800AB508:
    li r0, 0x1
    stw r0, 0x4c(r27)
    stw r0, 0x54(r27)
    b lbl_800AB73C
lbl_800AB518:
    li r0, 0x0
    stw r0, 0x4c(r27)
    stw r0, 0x54(r27)
    b lbl_800AB73C
lbl_800AB528:
    mr r6, r28
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    lis r5, lbl_802261D8@ha
    addi r5, r5, lbl_802261D8@l
    mr r27, r3
    lwz r0, 0x0(r4)
    slwi r0, r0, 2
    add r3, r5, r0
    lwz r3, 0x2220(r3)
    lwz r0, 0x880(r3)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_800AB580
    lwz r5, 0xc(r27)
    lwz r0, 0x4(r3)
    lwz r3, 0x110(r3)
    lwz r4, 0x4(r27)
    add r6, r5, r0
    lwz r5, 0x8(r27)
    lwz r7, 0x0(r27)
    bl fn_800A1590
lbl_800AB580:
    addi r28, r27, 0x10
    b lbl_800AB73C
lbl_800AB588:
    mr r6, r28
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    lwz r5, 0x0(r4)
    lwz r4, 0x110(r5)
    lwz r6, 0x124(r4)
    cmplwi r6, 0x0
    beq lbl_800AB5E8
    lwz r0, 0x0(r3)
    sth r0, 0x12c(r6)
    lwz r4, 0x114(r5)
    cmplwi r4, 0x0
    beq lbl_800AB5E8
    addic. r4, r4, 0xc0
    beq lbl_800AB5E8
    lwz r0, 0x0(r4)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_800AB5E0
    lwz r0, 0x4(r3)
    sth r0, 0x12e(r6)
    b lbl_800AB5E8
lbl_800AB5E0:
    lwz r0, 0x8(r3)
    sth r0, 0x12e(r6)
lbl_800AB5E8:
    addi r28, r3, 0xc
    b lbl_800AB73C
lbl_800AB5F0:
    lwz r25, 0x5c(r27)
    mr r7, r28
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r5, 0x8(r25)
    mr r28, r3
    lwz r7, 0x0(r25)
    cmpwi r5, 0x1
    beq lbl_800AB620
    cmpwi r5, 0xe
    bne lbl_800AB630
lbl_800AB620:
    cmpwi r7, 0x0
    beq lbl_800AB634
    li r7, 0x1
    b lbl_800AB634
lbl_800AB630:
    li r7, 0x0
lbl_800AB634:
    lwz r3, 0xc(r1)
    la r8, lbl_80279738(r2)
    lwz r4, 0x8(r1)
    lwz r3, 0x0(r3)
    lwz r4, 0x0(r4)
    lwz r6, 0x4(r25)
    bl file_sprintf_concat
    lwz r3, 0x5c(r27)
    addi r0, r3, 0xc
    stw r0, 0x5c(r27)
    b lbl_800AB73C
lbl_800AB660:
    mr r7, r28
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r5, 0x8(r1)
    mr r27, r3
    lwz r3, 0xc(r1)
    li r4, 0x800
    lwz r6, 0x0(r27)
    lwz r0, 0x0(r5)
    lwz r3, 0x0(r3)
    add r25, r6, r0
    bl fn_800710B0
    clrlwi r4, r25, 16
    bl load_texture
    addi r28, r27, 0x4
    b lbl_800AB73C
lbl_800AB6A4:
    mr r6, r28
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    lis r5, lbl_802261D8@ha
    addi r5, r5, lbl_802261D8@l
    mr r28, r3
    lwz r5, 0x14(r5)
    lwz r0, 0x0(r4)
    cmplw r5, r0
    bne lbl_800AB6DC
    li r0, 0x1
    stw r0, 0x54(r27)
    b lbl_800AB73C
lbl_800AB6DC:
    li r0, 0x0
    stw r0, 0x54(r27)
    b lbl_800AB73C
lbl_800AB6E8:
    mr r7, r28
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r28, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_800D6858
    b lbl_800AB73C
lbl_800AB714:
    mr r6, r28
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r28, r3
    lwz r3, 0x0(r4)
    bl fn_800D6844
    stw r3, 0x4c(r27)
    b lbl_800AB73C
lbl_800AB738:
    addi r28, r28, 0x4
lbl_800AB73C:
    mr r3, r28
    lmw r25, 0x44(r1)
    lwz r0, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

#else
extern const u8 lbl_80279738[4];   /* extensión («» o similar) para las rutas de texturas */
void file_sprintf_concat(char* dst, u32 kind, int idx, int a, int b, char* ext);
void* fn_800710B0(char* path, u32 flags);
void load_texture(void* data, u16 id);
#define RES(v) do { s32 v_ = (s32)(v); r->r[0x13] = v_; r->r[0x15] = v_; } while (0)
/* RKO (12/10/26 14:28) — T5.61: personaje GameCfg.chr[a] (lbl_802261D8 + 0x2220 + 4·a) con la dirección en 32 bits como
 * el asm (slwi + add). Con el índice sobre un puntero del host, un a basura daba un acceso a más de 4 GB donde la consola
 * da la vuelta (ppcdiff, 0x55/07; también en 0x00-0x03) */
extern u8 lbl_802261D8[];
#define G55_CFG_ADDR(a) (DP(gu32, GADDR(lbl_802261D8) + (SEQ_W(a) << 2) + 0x2220u)->v)
#define G55_CFG_CHR(a) DP(u8, G55_CFG_ADDR(a))

/* SCON4 «Allow Additional Eye Textures» (C2 en 0x800AB634 + dos nop): variante de ojos v permitida según el personaje */
static int scon4_eye_variant(int v, int k) {
    switch (v) {
    case 1:
        return (k == 14 || k == 1 || k == 2) ? 1 : 0;
    case 2:
        if (k == 4 || k == 14 || k == 1) return 2;
        switch (k) {
        case 16: case 17: case 33: case 6: case 5: case 35: case 27: case 8: case 21: case 38: case 19:
        case 28: case 31: case 32: case 29: case 34: case 18:
            return 1;
        }
        return 0;
    case 3:
        if (k == 14 || k == 1) return 3;
        if (k == 23 || k == 28 || k == 27 || k == 8 || k == 21) return 2;
        if (k == 13 || k == 10 || k == 37) return 1;
        return 0;
    }
    return 0;
}

seqw* seq_opcode_group_55(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    u32 op = SEQ_W(pc);
    seqw* a;
    seqw* b;

    switch ((op >> 16) & 0xFF) {
    case 0x80: { /* ruta de la textura de ojos: pila = variante, índice, personaje */
        gu32* top = DP(gu32, r->r[ST_SP]);
        int k = (int)top[2].v;
        int v = (int)top[0].v;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        if (SCON4()) {
            v = scon4_eye_variant(v, k);
        } else if (k == 1 || k == 14) {
            v = v != 0 ? 1 : 0;
        } else {
            v = 0;
        }
        file_sprintf_concat(DP(char, SEQ_W(a)), SEQ_W(b), k, (int)top[1].v, v, (char*)lbl_80279738);
        r->r[ST_SP] += 0xC;
        break;
    }
    case 0x02: { /* personaje a (GameCfg.chr[a]): si no tiene el bit 0x10 en +0x880, fn_800A1718 y +0x884 = 120 */
        extern u8 lbl_802261D8[];
        void fn_800A1718(void* chr);
        u8* chr;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        chr = G55_CFG_CHR(a);
        if (!(((gu32*)(chr + 0x880))->v & 0x10)) {
            fn_800A1718(chr);
            ((gu32*)(chr + 0x884))->v = 0x78;
        }
        break;
    }
    case 0x00: { /* T5.31: pose de cara del personaje a (GameCfg.chr[a]): 4 palabras inmediatas */
        extern u8 lbl_802261D8[];
        void fn_800A14CC(void* chr, void* model, s32 pose, s32 frame, s32 tex, s32 ch);
        u8* chr;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        chr = G55_CFG_CHR(a);
        if (!(((gu32*)(chr + 0x880))->v & 0x10)) {
            fn_800A14CC(chr, DP(void, ((gu32*)(chr + 0x110))->v), SEQ_W(pc), SEQ_W(pc + 1), SEQ_W(pc + 2),
                        SEQ_W(pc + 3));
        }
        pc += 4;
        break;
    }
    case 0x01: { /* T5.31: restaurar la cara del personaje a y parar sus animaciones de cara */
        extern u8 lbl_802261D8[];
        void fn_800A1610(void* chr);
        u8* chr;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        chr = G55_CFG_CHR(a);
        if (!(((gu32*)(chr + 0x880))->v & 0x10)) {
            fn_800A1610(chr);
        }
        ((gu32*)(chr + 0x880))->v &= ~6;
        ((gu32*)(chr + 0x8A0))->v = 0;
        ((gu32*)(chr + 0x8A4))->v = 0;
        ((gu32*)(chr + 0x8B0))->v = 0;
        ((gu32*)(chr + 0x8B4))->v = 0;
        break;
    }
    case 0x03: { /* T5.30: mirada del personaje a (GameCfg.chr[a]) hacia su rival o la cámara → pose de ojos 0-4 */
        extern u8 lbl_802261D8[];
        s32 fn_80076B40(u32 bits);
        void fn_800A14CC(void* chr, void* model, s32 pose, s32 frame, s32 tex, s32 ch);
        void* fn_8001D71C(s32 i);
        void HSD_CObjGetEyePosition(void* cobj, gf32* v);
        s32 fn_80042254(gf32* v);
        s32 MATH_atan2(f32 y, f32 x);
        s32 fn_800D0E68(void);
        f32* fn_80087B40(void* jobj);
        void maybeLoadBonePosition(f32* m, void* v);
        s32 HSD_Rand(void);
        u8* chr;
        u8* opp;
        u8* head;
        gf32 eye[3], p0[3], d[3];
        s32 look = 1, yaw, rel = 0, pose;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        chr = G55_CFG_CHR(a);
        if (chr == NULL || ((gs32*)(chr + 0x868))->v != 0) {
            RES(0);
            break;
        }
        opp = DP(u8, ((gu32*)(chr + 0x40))->v);
        if (fn_80076B40(8) != 0 || (((gu32*)(chr + 0x880))->v & 0x12)) {
            RES(0);
            break;
        }
        /* RKO (12/10/26 14:28) — T5.61: el asm repite la misma prueba (0x800AAF80: segunda llamada a fn_80076B40(8) y
         * otra lectura de +0x880); faltaba y ppcdiff lo vio con el mundo de build/t561/retro/w55 */
        if (fn_80076B40(8) != 0 || (((gu32*)(chr + 0x880))->v & 0x12)) {
            RES(0);
            break;
        }
#define CHR_HEAD(c) DP(u8, ((gu32*)(DP(u8, ((gu32*)(DP(u8, ((gu32*)((c) + 0x110))->v) + 0x3C))->v) + 0x4E0))->v)
#define F(p, o) (((gf32*)((p) + (o)))->v)
        if (fn_80076B40(4) != 0) { /* pose fija 2 */
            RES(0);
            fn_800A14CC(chr, DP(void, ((gu32*)(chr + 0x110))->v), 0, 2, 0xA0, 0);
            if (((gs32*)(chr + 0x1C))->v == 0x21) fn_800A14CC(chr, DP(void, ((gu32*)(chr + 0x110))->v), 0, 2, 0xA0, 1);
            break;
        }
        if (fn_80076B40(1) != 0) { /* mirar a la cámara */
            HSD_CObjGetEyePosition(fn_8001D71C(0), eye);
            d[0].v = F(chr, 0x19C) - eye[0].v;
            d[1].v = F(chr, 0x1A0) - eye[1].v;
            d[2].v = F(chr, 0x1A4) - eye[2].v;
            rel = (s16)(fn_80042254(d) - ((gs32*)(chr + 0x1B0))->v);
            head = CHR_HEAD(chr);
            yaw = MATH_atan2(F(head, 0x6C), F(head, 0x4C));
        } else { /* mirar al rival (o a la pareja con el bit 8 de +0x148) */
            if (((gu32*)(chr + 0x148))->v & 8) {
                opp = DP(u8, ((gu32*)(chr + 0x954))->v);
            } else if ((((gu32*)(lbl_802261D8 + 0x8))->v & 0x8000000C) && fn_800D0E68() != 0) {
                opp = NULL;
            }
            head = CHR_HEAD(chr);
            yaw = MATH_atan2(F(head, 0x6C), F(head, 0x4C));
            if (opp != NULL) {
                maybeLoadBonePosition(fn_80087B40(head), (void*)p0);
                maybeLoadBonePosition(fn_80087B40(CHR_HEAD(opp)), (void*)eye);
                d[0].v = p0[0].v - eye[0].v;
                d[1].v = p0[1].v - eye[1].v;
                d[2].v = p0[2].v - eye[2].v;
                rel = (s16)(fn_80042254(d) - ((gs32*)(chr + 0x1B0))->v);
            } else {
                yaw = ((gs32*)(chr + 0x1B0))->v;
                rel = 0;
                look = 0;
            }
        }
#undef CHR_HEAD
#undef F
        if (look) { /* diferencia de ángulos en ±0x8000, recortada a ±0x2E38 → 5 poses */
            yaw -= ((gs32*)(chr + 0x1B0))->v;
            if (yaw < 0) yaw += 0x10000;
            else if (yaw < (s32)0xFFFF0000) yaw += 0x20000;
            yaw -= rel;
            if (yaw > 0x8000) yaw -= 0x10000;
            else if (yaw < -0x8000) yaw += 0x10000;
            if (yaw < -0x2E38) yaw = -0x2E38;
            else if (yaw > 0x2E38) yaw = 0x2E38;
            pose = (yaw + 0x2E38) / 4733;
            if (pose >= 5) pose = 4;
        } else {
            pose = 2;
        }
        if (fn_80076B40(2) == 0 && pose == 2 && --((gs32*)(chr + 0x884))->v <= 0) { /* parpadeo */
            ((gs32*)(chr + 0x884))->v = (s32)(((u32)HSD_Rand() & 0xFFFF) << 6) / 65536 + 0x78;
            RES(1);
            break;
        }
        fn_800A14CC(chr, DP(void, ((gu32*)(chr + 0x110))->v), 0, pose, 0xA0, 0);
        if (((gs32*)(chr + 0x1C))->v == 0x21) fn_800A14CC(chr, DP(void, ((gu32*)(chr + 0x110))->v), 0, pose, 0xA0, 1);
        RES(0);
        break;
    }
    case 0x07: { /* T5.34: pose de cara del personaje a (GameCfg.chr[a]); con el reproductor en espejo, la otra pose */
        extern u8 lbl_802261D8[];
        void fn_800A14CC(void* chr, void* model, s32 pose, s32 frame, s32 tex, s32 ch);
        u8* chr;
        u8* mp;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        chr = G55_CFG_CHR(a);
        if (!(((gu32*)(chr + 0x880))->v & 0x10)) {
            mp = DP(u8, ((gu32*)(chr + 0x114))->v);
            if (mp != NULL) {
                fn_800A14CC(chr, DP(void, ((gu32*)(chr + 0x110))->v), SEQ_W(pc),
                            (((gu32*)mp)->v & 4) ? SEQ_W(pc + 3) : SEQ_W(pc + 1), SEQ_W(pc + 2), SEQ_W(pc + 4));
            }
            ((gu32*)(chr + 0x880))->v |= 2;
            ((gu32*)(chr + 0x880))->v &= ~0x84;
        }
        pc += 5;
        break;
    }
    case 0x08: { /* T5.34: parar las animaciones de cara del personaje a (puntero directo) */
        u8* chr;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        chr = DP(u8, SEQ_W(a));
        if (!(((gu32*)(chr + 0x880))->v & 0x10)) {
            ((gu32*)(chr + 0x880))->v &= ~0x86;
            ((gu32*)(chr + 0x8A4))->v = 0;
            ((gu32*)(chr + 0x898))->v = 0;
            ((gu32*)(chr + 0x8A0))->v = 0;
            ((gu32*)(chr + 0x8B4))->v = 0;
            ((gu32*)(chr + 0x8A8))->v = 0;
            ((gu32*)(chr + 0x8B0))->v = 0;
        }
        break;
    }
    case 0x06: {
        void fn_800A1298(void* chr);

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_800A1298(DP(void, SEQ_W(a)));
        break;
    }
    case 0x81: /* cargar el objeto a (texturas) y la textura w + b */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        load_texture(fn_800710B0(DP(char, SEQ_W(a)), 0x800), (u16)(SEQ_W(pc) + SEQ_W(b)));
        pc++;
        break;
    /* RKO (12/10/26 14:28) — T5.61: el resto de subopcodes del grupo (0x05, 0x10, 0x11, 0x20, 0x82, 0xA0, 0xA1 y 0xFF),
     * desde el asm. 0x20 salía como SEQ-UNIMPL en la ejecución larga de T5.60 (55200026 00000000 00000002). Los
     * personajes «directos» son el valor del operando a; los de GameCfg, lbl_802261D8 +0x2220 + 4·a (en 32 bits). */
    case 0x05: { /* 0x800AB2D8: animación de cara del personaje a (directo) en el canal k = pc[2] (chr + 0x898 + 16·k):
                  * +0xC = script + b (tabla de s16), +0x4/+0x8 = pc[0]/pc[1], +0x0 = (s16) tabla[2]; +0x880 |= 6 (canal 0)
                  * o 0x82; y la primera pose con fn_800A14CC (tabla[0], tabla[3] con el reproductor de +0x114 en espejo —bit
                  * 4— o tabla[1], 0xA0, k). Sin comprobar NULL en +0x114, como el asm */
        void fn_800A14CC(void* chr, void* model, s32 pose, s32 frame, s32 tex, s32 ch);
        u32 chr, slot, t;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        chr = SEQ_W(a);
        if (!(DP(gu32, chr + 0x880)->v & 0x10)) {
            slot = chr + (SEQ_W(pc + 2) << 4) + 0x898;
            DP(gu32, slot + 0xC)->v = (u32)DP(SREG_T, seq->reg)->r[0x17] + SEQ_W(b);
            if (SEQ_W(pc + 2) == 0) {
                DP(gu32, chr + 0x880)->v |= 6;
            } else {
                DP(gu32, chr + 0x880)->v |= 0x82;
            }
            DP(gu32, slot + 0x4)->v = SEQ_W(pc);
            DP(gu32, slot + 0x8)->v = SEQ_W(pc + 1);
            t = DP(gu32, slot + 0xC)->v;
            DP(gs32, slot)->v = DP(gs16, t + 0x4)->v;
            if (DP(gu32, DP(gu32, chr + 0x114)->v)->v & 4) {
                fn_800A14CC(DP(void, chr), DP(void, DP(gu32, chr + 0x110)->v), DP(gs16, t)->v, DP(gs16, t + 0x6)->v, 0xA0,
                            (s32)SEQ_W(pc + 2));
            } else {
                fn_800A14CC(DP(void, chr), DP(void, DP(gu32, chr + 0x110)->v), DP(gs16, t)->v, DP(gs16, t + 0x2)->v, 0xA0,
                            (s32)SEQ_W(pc + 2));
            }
        }
        pc += 3;
        break;
    }
    case 0x10: { /* 0x800AB4D8: r[0x13] = r[0x15] = 1 si el personaje a (directo) tiene +0x24 = 1 o algún bit 6 de +0x854 */
        u32 chr;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        chr = SEQ_W(a);
        if (DP(gs32, chr + 0x24)->v == 1 || (DP(gu32, chr + 0x854)->v & 6)) {
            RES(1);
        } else {
            RES(0);
        }
        break;
    }
    case 0x11: { /* 0x800AB528: personaje a (GameCfg): sin el bit 0x10 de +0x880, fn_800A1590(modelo +0x110, pc[1],
                  * pc[2], pc[3] + chr+0x4, pc[0]) */
        extern u8 lbl_802261D8[];
        void fn_800A1590(void* m, s32 pose, s32 frame, s32 tex, s32 idx);
        u32 chr;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        chr = G55_CFG_ADDR(a);
        if (!(DP(gu32, chr + 0x880)->v & 0x10)) {
            fn_800A1590(DP(void, DP(gu32, chr + 0x110)->v), (s32)SEQ_W(pc + 1), (s32)SEQ_W(pc + 2),
                        (s32)(SEQ_W(pc + 3) + DP(gu32, chr + 0x4)->v), (s32)SEQ_W(pc));
        }
        pc += 4;
        break;
    }
    case 0x20: { /* 0x800AB588: personaje a (directo): con el reproductor de cara del modelo (+0x110 → +0x124), +0x12C =
                  * pc[0] y, si +0x114 ≠ 0 (y +0x114 + 0xC0 ≠ 0, addic.), +0x12E = pc[1] con el bit 4 de [+0x114 + 0xC0]
                  * o pc[2] sin él (sth: 16 bits bajos) */
        u32 chr, m, f;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        chr = SEQ_W(a);
        m = DP(gu32, DP(gu32, chr + 0x110)->v + 0x124)->v;
        if (m != 0) {
            DP(gu16, m + 0x12C)->v = (u16)SEQ_W(pc);
            f = DP(gu32, chr + 0x114)->v;
            if (f != 0 && f + 0xC0u != 0) {
                if (DP(gu32, f + 0xC0u)->v & 4) {
                    DP(gu16, m + 0x12E)->v = (u16)SEQ_W(pc + 1);
                } else {
                    DP(gu16, m + 0x12E)->v = (u16)SEQ_W(pc + 2);
                }
            }
        }
        pc += 3;
        break;
    }
    case 0x82: { /* 0x800AB6A4: r[0x15] = 1 si GameCfg +0x14 == a (cmplw), si no 0 */
        extern u8 lbl_802261D8[];

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        r->r[0x15] = (((gu32*)(lbl_802261D8 + 0x14))->v == SEQ_W(a)) ? 1 : 0;
        break;
    }
    case 0xA0: { /* 0x800AB6E8: fn_800D6858(a, b) (seq_scene.c: lbl_80242D18[a] = b) */
        void fn_800D6858(int i, s32 v);

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_800D6858((int)SEQ_W(a), (s32)SEQ_W(b));
        break;
    }
    case 0xA1: { /* 0x800AB714: r[0x13] = fn_800D6844(a) (seq_scene.c: lbl_80242D18[a]) */
        s32 fn_800D6844(int i);

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        r->r[0x13] = fn_800D6844((int)SEQ_W(a));
        break;
    }
    case 0xFF: /* 0x800AB738: nada; sigue en pc + 1 */
        pc += 1;
        break;
    default: /* 0x800AB73C: el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}
/* RKO (30/09/26 14:51) — T5.43: SEQ_CmdMEM (0x800AA9B8, 0x2B0 B, tabla jumptable_8020E5E0): memoria del script sobre el pool
 * lbl_80222BA8; los punteros van al resultado (r[0x13] y r[0x15]) como direcciones de consola. Escrito desde el asm */
#include "game/slib.h"
#include <string.h>

seqw* SEQ_CmdMEM__FP6_SEQ_TP6SREG_TPUi(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;
    seqw* sp;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* 0x800AAA00: reservar a bytes */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(GADDR(F_LoadMalloc(lbl_80222BA8, SEQ_W(a))));
        break;
    case 0x01: /* 0x800AAA34: reservar a bytes (M_Alloc_Full) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(GADDR(M_Alloc_Full(lbl_80222BA8, SEQ_W(a))));
        break;
    case 0x02: /* 0x800AAA68: reservar el hueco libre más grande (el operando no se usa) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(GADDR(F_LoadMalloc(lbl_80222BA8, HeapDoNothing((MHeap*)lbl_80222BA8))));
        break;
    case 0x03: /* 0x800AAAA4: realloc(a, b) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(GADDR(fn_80013068(lbl_80222BA8, DP(void, SEQ_W(a)), SEQ_W(b))));
        break;
    case 0x04: /* 0x800AAAE4: liberar a (si no es 0) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        if (SEQ_W(a) != 0) SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, SEQ_W(a)));
        break;
    case 0x05: /* 0x800AAB14: memcpy(a, b, n) con n en la pila del hilo (se saca) */
        sp = DP(seqw, r->r[ST_SP]);
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        memcpy(DP(void, SEQ_W(a)), DP(void, SEQ_W(b)), SEQ_W(sp));
        r->r[ST_SP] += 4;
        break;
    case 0x06: /* 0x800AAB54: memset(a, b, n) con n en la pila del hilo (se saca) */
        sp = DP(seqw, r->r[ST_SP]);
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        memset(DP(void, SEQ_W(a)), (int)SEQ_W(b), SEQ_W(sp));
        r->r[ST_SP] += 4;
        break;
    case 0x07: /* 0x800AAB94: fn_80012DE4 con destino = la cadena en línea tras el opcode, que luego se salta */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(fn_80012DE4(lbl_80222BA8, DP(void, SEQ_W(a)), (void*)pc));
        for (;;) {
            u32 w = SEQ_W(pc);

            if (!(w & 0xFF000000) || !(w & 0x00FF0000) || !(w & 0x0000FF00) || !(w & 0x000000FF)) break;
            pc++;
        }
        pc++;
        break;
    case 0x08: /* 0x800AABF8: fn_80012DE4(a, b) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(fn_80012DE4(lbl_80222BA8, DP(void, SEQ_W(a)), DP(void, SEQ_W(b))));
        break;
    case 0x09: /* 0x800AAC38 */
        HeapGetLastUnused((MHeap*)lbl_80222BA8);
        pc += 1;
        break;
    default: /* 0x0A y > 0x0A (0x800AAC48): el asm devuelve el mismo pc (la consola repetiría el opcode) */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}
/* RKO (30/09/26 15:37) — T5.44: grupo 0x56 (0x800AAC68, 0xBC B; switch por comparaciones 0x10/0x00/0x20, sin tabla), escrito
 * desde el asm. Sin parches de SCON4 en su rango (inventory.csv). Direcciones de consola en u32: un NULL que el original
 * desreferencia da gmem_fault en el port (en la consola, excepción DSI) */
void fn_800E156C(void);

seqw* seq_opcode_group_56(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    u32 chr = (u32)DP(SREG_T, seq->reg)->r[0x0E];   /* personaje dueño del script (el asm lo lee antes del switch) */
    seqw* a;
    seqw* b;
    u32 p;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* 0x800AACBC: fn_800E156C (pone a cero lbl_802431D0: palabra 0 y 3 entradas de 5 s16 + 15 floats) */
        fn_800E156C();
        pc += 1;
        break;
    case 0x20: /* 0x800AACC8: r[0x15] = personaje (+0x1C) de la pareja (chr+0x954) − b; a no se usa */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        p = DP(gu32, chr + 0x954)->v;
        if (p == 0) { /* sin pareja, el original lee [0 + 0x40] y luego [+0x40] */
            p = DP(gu32, DP(gu32, p + 0x40)->v + 0x40)->v;
        }
        r->r[0x15] = (s32)(DP(gu32, p + 0x1C)->v - SEQ_W(b));
        break;
    case 0x10: /* comparado en 0x800AAC94, sin bloque propio: salta al final (devuelve el mismo pc) */
    default:   /* 0x800AAD04 */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}
#endif
