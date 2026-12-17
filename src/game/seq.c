/* RKO (27/09/26 11:15) — T5.21: game/seq.c, TU PARCIAL (0x800A6228-0x800A75C0, G4NJDA; el resto de la antigua
 * seq.c va en los trozos seq2-seq7.c): grupos de opcodes 0x1C, 0x1B, 0x1A, 0x19 (SEQ_CmdPRT), 0x18, 0x17 y 0x16. En el
 * DOL, su asm original; en el port, C de los grupos que pidió la frontera. C++ en el DOL. */
#include "game/seq.h"

EXTERN_C_BEGIN
#if defined(__MWERKS__)
extern u8 jumptable_8020E1D0[];
extern u8 jumptable_8020E298[];
extern u8 jumptable_8020E2C4[];
extern gf64 lbl_802796E8;
extern u8 lbl_802796F0[0x3];
extern u8 lbl_802796F4[0x3];
extern u8 lbl_802796F8[0x3];
extern gs16 lbl_802796FC;
/* destinos de los `bl` del asm (declarados solo para MWCC) */
void sound_queue_add();
void fn_800CEDD8();
void fn_800CEE08();
void fn_800CEDE0();
void fn_800CE7D8();
void fn_800CF36C();
void fn_800D01C4();
void fn_800D0010();
void fn_800D01B4();
void fn_800CF310();
void fn_800CF300();
void fn_800CF308();
void fn_800CE7C4();
void strcpy();
void fn_800710B0();
void fn_8000E608();
void fn_8000E570();
void fn_8000E554();
void fn_8000E540();
void fn_8000E298();
void fn_8000E13C();
void fn_8000E000();
void fn_80066FCC();
void fn_80066F6C();
void fn_80066FC4();
void fn_8006BC98();
void fn_8006BC48();
void fn_8006BC90();
void fn_8006B980();
void fn_8003F9BC();
void fn_8006B900();
void fn_8006B86C();
void fn_8006B7A0();
void HSD_LObjSetPosition();
void HSD_LObjSetDistAttn();
void fn_8006B6E4();
void fn_8006B6B0();
void fn_8006B730();
void fn_8003F8F8();
void fn_80070EA0();
void fn_80070DF8();
void fn_80070D54();
void fn_8007076C();
void fn_80070734();
void fn_800706F0();
void fn_800706AC();
void fn_80070668();
void fn_80070624();
void fn_80070CE8();
void fn_80064218();
void fn_800641A4();
void fn_80064210();
void fn_80063F08();
void fn_80064098();
void fn_80063EE4();
asm seqw* seq_opcode_group_1C(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmpwi r0, 0x1
    beq lbl_800A62B8
    bge lbl_800A6264
    cmpwi r0, 0x0
    bge lbl_800A6270
    b lbl_800A6308
lbl_800A6264:
    cmpwi r0, 0x3
    bge lbl_800A6308
    b lbl_800A62E0
lbl_800A6270:
    mr r7, r31
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r6, 0x10(r1)
    lwz r5, 0x5c(r30)
    lwz r3, 0x0(r6)
    lwz r4, 0x0(r4)
    lwz r5, 0x0(r5)
    bl fn_80063F08
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800A6308
lbl_800A62B8:
    mr r6, r31
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x10(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_80064098
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800A6308
lbl_800A62E0:
    mr r7, r31
    addi r5, r1, 0x10
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0x10(r1)
    lfs f1, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80063EE4
lbl_800A6308:
    lwz r0, 0x24(r1)
    mr r3, r31
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm seqw* seq_opcode_group_1B(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmpwi r0, 0x1
    beq lbl_800A63C8
    bge lbl_800A6360
    cmpwi r0, 0x0
    bge lbl_800A636C
    b lbl_800A643C
lbl_800A6360:
    cmpwi r0, 0x3
    bge lbl_800A643C
    b lbl_800A6400
lbl_800A636C:
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r0, 0x0(r4)
    ori r4, r0, 0x1
    bl fn_80064218
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
lbl_800A6394:
    lwz r3, 0x0(r31)
    clrrwi. r0, r3, 24
    beq lbl_800A63C0
    rlwinm. r0, r3, 0, 8, 15
    beq lbl_800A63C0
    rlwinm. r0, r3, 0, 16, 23
    beq lbl_800A63C0
    clrlwi. r0, r3, 24
    beq lbl_800A63C0
    addi r31, r31, 0x4
    b lbl_800A6394
lbl_800A63C0:
    addi r31, r31, 0x4
    b lbl_800A643C
lbl_800A63C8:
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    ori r4, r0, 0x1
    bl fn_80064218
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800A643C
lbl_800A6400:
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    cmplwi r3, 0x0
    bne lbl_800A6430
    bl fn_800641A4
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800A643C
lbl_800A6430:
    bl fn_80064210
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
lbl_800A643C:
    lwz r0, 0x24(r1)
    mr r3, r31
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm seqw* seq_opcode_group_1A(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    mr r31, r4
    stw r30, 0x28(r1)
    mr r30, r5
    stw r29, 0x24(r1)
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0x31
    bgt lbl_800A6AFC
    lis r5, jumptable_8020E1D0@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020E1D0@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r0, 0x0(r4)
    ori r4, r0, 0x1
    bl fn_80066FCC
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
lbl_800A64C8:
    lwz r3, 0x0(r30)
    clrrwi. r0, r3, 24
    beq lbl_800A64F4
    rlwinm. r0, r3, 0, 8, 15
    beq lbl_800A64F4
    rlwinm. r0, r3, 0, 16, 23
    beq lbl_800A64F4
    clrlwi. r0, r3, 24
    beq lbl_800A64F4
    addi r30, r30, 0x4
    b lbl_800A64C8
lbl_800A64F4:
    addi r30, r30, 0x4
    b lbl_800A6AFC
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r5, 0xc(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    ori r4, r0, 0x1
    bl fn_80066FCC
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    b lbl_800A6AFC
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r3, 0x0(r4)
    cmplwi r3, 0x0
    bne lbl_800A6564
    bl fn_80066F6C
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    b lbl_800A6AFC
lbl_800A6564:
    bl fn_80066FC4
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    b lbl_800A6AFC
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r5, 0xc(r1)
    lwz r0, 0x0(r4)
    lwz r4, 0x0(r5)
    ori r5, r0, 0x1
    bl fn_8006BC98
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
lbl_800A65A8:
    lwz r3, 0x0(r30)
    clrrwi. r0, r3, 24
    beq lbl_800A65D4
    rlwinm. r0, r3, 0, 8, 15
    beq lbl_800A65D4
    rlwinm. r0, r3, 0, 16, 23
    beq lbl_800A65D4
    clrlwi. r0, r3, 24
    beq lbl_800A65D4
    addi r30, r30, 0x4
    b lbl_800A65A8
lbl_800A65D4:
    addi r30, r30, 0x4
    b lbl_800A6AFC
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x5c(r31)
    mr r30, r3
    lwz r6, 0xc(r1)
    lwz r5, 0x8(r1)
    lwz r0, 0x0(r4)
    lwz r4, 0x0(r5)
    lwz r3, 0x0(r6)
    ori r5, r0, 0x1
    bl fn_8006BC98
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    lwz r3, 0x5c(r31)
    addi r0, r3, 0x4
    stw r0, 0x5c(r31)
    b lbl_800A6AFC
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r3, 0x0(r4)
    cmplwi r3, 0x0
    bne lbl_800A6658
    bl fn_8006BC48
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    b lbl_800A6AFC
lbl_800A6658:
    bl fn_8006BC90
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    b lbl_800A6AFC
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r30, r3
    li r3, 0x0
    lwz r29, 0x0(r4)
    li r4, 0x0
    bl fn_8006B980
    lwz r5, 0x8(r1)
    mr r4, r3
    mr r3, r29
    li r6, 0x0
    lwz r5, 0x0(r5)
    bl fn_8003F9BC
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    b lbl_800A6AFC
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r30, r3
    li r3, 0x0
    lwz r29, 0x0(r4)
    li r4, 0x0
    bl fn_8006B900
    lwz r5, 0x8(r1)
    mr r4, r3
    mr r3, r29
    li r6, 0x0
    lwz r5, 0x0(r5)
    bl fn_8003F9BC
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    b lbl_800A6AFC
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r30, r3
    li r3, 0x0
    lwz r29, 0x0(r4)
    li r4, 0x0
    bl fn_8006B86C
    lwz r5, 0x8(r1)
    mr r4, r3
    mr r3, r29
    li r6, 0x0
    lwz r5, 0x0(r5)
    bl fn_8003F9BC
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    b lbl_800A6AFC
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r30, r3
    li r3, 0x0
    lwz r29, 0x0(r4)
    li r4, 0x0
    bl fn_8006B7A0
    lwz r5, 0x8(r1)
    mr r4, r3
    mr r3, r29
    li r6, 0x0
    lwz r5, 0x0(r5)
    bl fn_8003F9BC
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    b lbl_800A6AFC
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r6, 0xc(r1)
    lwz r5, 0x0(r4)
    li r4, 0x0
    lwz r3, 0x0(r6)
    li r6, 0x0
    bl fn_8003F9BC
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    b lbl_800A6AFC
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r30, r3
    lfd f1, lbl_802796E8(r2)
    lwz r3, 0x0(r4)
    addi r4, r1, 0x10
    lfs f0, 0x10(r3)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x10(r1)
    lfs f0, 0x14(r3)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x14(r1)
    lfs f0, 0x18(r3)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x10(r1)
    lwz r3, 0x38(r3)
    bl HSD_LObjSetPosition
    b lbl_800A6AFC
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    mr r30, r3
    lwz r3, 0xc(r1)
    lfd f1, lbl_802796E8(r2)
    li r4, 0x3
    lfs f0, 0x0(r30)
    lwz r3, 0x0(r3)
    fmul f1, f1, f0
    lfs f2, 0x4(r30)
    lwz r3, 0x38(r3)
    frsp f1, f1
    bl HSD_LObjSetDistAttn
    addi r30, r30, 0x8
    b lbl_800A6AFC
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r0, 0x0(r4)
    clrlwi r3, r0, 24
    bl fn_8006B6E4
    b lbl_800A6AFC
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r0, 0x0(r4)
    clrlwi r3, r0, 24
    bl fn_8006B6B0
    b lbl_800A6AFC
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r0, 0x0(r4)
    clrlwi r3, r0, 24
    bl fn_8006B730
    cmplwi r3, 0x0
    beq lbl_800A6AFC
    lwz r4, 0x8(r1)
    bl HSD_LObjSetPosition
    b lbl_800A6AFC
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r30, r3
    li r3, 0x0
    li r4, 0x0
    lwz r29, 0x0(r5)
    bl fn_8006B86C
    lwz r5, 0x8(r1)
    mr r4, r3
    lwz r6, 0x0(r30)
    mr r3, r29
    lwz r5, 0x0(r5)
    li r7, 0x0
    bl fn_8003F8F8
    stw r3, 0x4c(r31)
    addi r30, r30, 0x4
    stw r3, 0x54(r31)
    b lbl_800A6AFC
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    mr r30, r3
    lwz r3, 0xc(r1)
    lwz r5, 0x0(r30)
    lwz r4, 0x8(r1)
    srwi r0, r5, 16
    lwz r3, 0x0(r3)
    extsh r6, r5
    lwz r4, 0x0(r4)
    extsh r5, r0
    bl fn_80070EA0
    addi r30, r30, 0x4
    b lbl_800A6AFC
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80070DF8
    b lbl_800A6AFC
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80070D54
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    b lbl_800A6AFC
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r3, 0x0(r4)
    bl fn_8007076C
    b lbl_800A6AFC
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r3, 0x0(r4)
    bl fn_80070734
    b lbl_800A6AFC
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_800706F0
    b lbl_800A6AFC
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_800706AC
    b lbl_800A6AFC
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80070668
    b lbl_800A6AFC
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80070624
    b lbl_800A6AFC
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80070CE8
lbl_800A6AFC:
    lwz r0, 0x34(r1)
    mr r3, r30
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm seqw* SEQ_CmdPRT__FP6_SEQ_TP6SREG_TPUi(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    lwz r6, 0x0(r5)
    extrwi r0, r6, 8, 8
    cmplwi r0, 0xa
    bgt lbl_800A703C
    lis r5, jumptable_8020E298@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020E298@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    extrwi r0, r6, 8, 16
    cmpwi r0, 0x1
    beq lbl_800A6B90
    bge lbl_800A703C
    cmpwi r0, 0x0
    bge lbl_800A6B74
    b lbl_800A703C
lbl_800A6B74:
    lwz r3, 0x4(r31)
    srwi r0, r3, 16
    extsh r4, r3
    extsh r3, r0
    bl fn_8000E608
    addi r31, r31, 0x8
    b lbl_800A703C
lbl_800A6B90:
    clrlwi. r0, r6, 24
    beq lbl_800A6BB0
    li r3, 0x0
    li r4, 0x0
    li r5, 0x1
    bl fn_8000E570
    addi r31, r31, 0x4
    b lbl_800A703C
lbl_800A6BB0:
    lwz r3, 0x4(r31)
    li r5, 0x0
    srwi r0, r3, 16
    extsh r4, r3
    extsh r3, r0
    bl fn_8000E570
    addi r31, r31, 0x8
    b lbl_800A703C
    lwz r0, 0x4(r31)
    srwi r3, r0, 24
    extrwi r4, r0, 8, 8
    extrwi r5, r0, 8, 16
    clrlwi r6, r0, 24
    bl fn_8000E554
    addi r31, r31, 0x8
    b lbl_800A703C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r31, r3
    lwz r4, 0x8(r1)
    lfs f1, 0x0(r5)
    lfs f2, 0x0(r4)
    bl fn_8000E540
    b lbl_800A703C
    extrwi r0, r6, 8, 16
    cmpwi r0, 0x2
    beq lbl_800A6CB4
    bge lbl_800A6C3C
    cmpwi r0, 0x0
    beq lbl_800A6C48
    bge lbl_800A6C8C
    b lbl_800A703C
lbl_800A6C3C:
    cmpwi r0, 0x4
    bge lbl_800A703C
    b lbl_800A6CDC
lbl_800A6C48:
    addi r31, r31, 0x4
    mr r3, r31
    crclr 6
    bl GLIB_DPrintf
lbl_800A6C58:
    lwz r3, 0x0(r31)
    clrrwi. r0, r3, 24
    beq lbl_800A6C84
    rlwinm. r0, r3, 0, 8, 15
    beq lbl_800A6C84
    rlwinm. r0, r3, 0, 16, 23
    beq lbl_800A6C84
    clrlwi. r0, r3, 24
    beq lbl_800A6C84
    addi r31, r31, 0x4
    b lbl_800A6C58
lbl_800A6C84:
    addi r31, r31, 0x4
    b lbl_800A703C
lbl_800A6C8C:
    mr r6, r31
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x10(r1)
    mr r31, r3
    la r3, lbl_802796F0(r2)
    lwz r4, 0x0(r4)
    crclr 6
    bl GLIB_DPrintf
    b lbl_800A703C
lbl_800A6CB4:
    mr r6, r31
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x10(r1)
    mr r31, r3
    la r3, lbl_802796F4(r2)
    lwz r4, 0x0(r4)
    crclr 6
    bl GLIB_DPrintf
    b lbl_800A703C
lbl_800A6CDC:
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    la r3, lbl_802796F8(r2)
    lfs f1, 0x0(r4)
    crset 6
    bl GLIB_DPrintf
    b lbl_800A703C
    extrwi r0, r6, 8, 16
    cmpwi r0, 0x2
    beq lbl_800A6DA8
    bge lbl_800A6D24
    cmpwi r0, 0x0
    beq lbl_800A6D30
    bge lbl_800A6D78
    b lbl_800A703C
lbl_800A6D24:
    cmpwi r0, 0x4
    bge lbl_800A703C
    b lbl_800A6DD8
lbl_800A6D30:
    lwz r3, 0x4(r31)
    addi r31, r31, 0x8
    mr r4, r31
    crclr 6
    bl fn_8000E298
lbl_800A6D44:
    lwz r3, 0x0(r31)
    clrrwi. r0, r3, 24
    beq lbl_800A6D70
    rlwinm. r0, r3, 0, 8, 15
    beq lbl_800A6D70
    rlwinm. r0, r3, 0, 16, 23
    beq lbl_800A6D70
    clrlwi. r0, r3, 24
    beq lbl_800A6D70
    addi r31, r31, 0x4
    b lbl_800A6D44
lbl_800A6D70:
    addi r31, r31, 0x4
    b lbl_800A703C
lbl_800A6D78:
    mr r6, r31
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r5, 0x10(r1)
    mr r31, r3
    lwz r3, 0x0(r3)
    la r4, lbl_802796FC(r2)
    lwz r5, 0x0(r5)
    crclr 6
    bl fn_8000E298
    addi r31, r31, 0x4
    b lbl_800A703C
lbl_800A6DA8:
    mr r6, r31
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r5, 0x10(r1)
    mr r31, r3
    lwz r3, 0x0(r3)
    la r4, lbl_802796F4(r2)
    lwz r5, 0x0(r5)
    crclr 6
    bl fn_8000E298
    addi r31, r31, 0x4
    b lbl_800A703C
lbl_800A6DD8:
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r5, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r3)
    la r4, lbl_802796F8(r2)
    lfs f1, 0x0(r5)
    crset 6
    bl fn_8000E298
    addi r31, r31, 0x4
    b lbl_800A703C
    extrwi r0, r6, 8, 16
    cmpwi r0, 0x2
    beq lbl_800A6EB4
    bge lbl_800A6E28
    cmpwi r0, 0x0
    beq lbl_800A6E34
    bge lbl_800A6E80
    b lbl_800A703C
lbl_800A6E28:
    cmpwi r0, 0x4
    bge lbl_800A703C
    b lbl_800A6EE8
lbl_800A6E34:
    lfs f1, 0x4(r31)
    lfs f2, 0x8(r31)
    addi r31, r31, 0xc
    mr r3, r31
    crset 6
    bl fn_8000E13C
lbl_800A6E4C:
    lwz r3, 0x0(r31)
    clrrwi. r0, r3, 24
    beq lbl_800A6E78
    rlwinm. r0, r3, 0, 8, 15
    beq lbl_800A6E78
    rlwinm. r0, r3, 0, 16, 23
    beq lbl_800A6E78
    clrlwi. r0, r3, 24
    beq lbl_800A6E78
    addi r31, r31, 0x4
    b lbl_800A6E4C
lbl_800A6E78:
    addi r31, r31, 0x4
    b lbl_800A703C
lbl_800A6E80:
    mr r6, r31
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x10(r1)
    mr r31, r3
    lfs f1, 0x0(r3)
    la r3, lbl_802796FC(r2)
    lfs f2, 0x4(r31)
    lwz r4, 0x0(r4)
    crset 6
    bl fn_8000E13C
    addi r31, r31, 0x8
    b lbl_800A703C
lbl_800A6EB4:
    mr r6, r31
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x10(r1)
    mr r31, r3
    lfs f1, 0x0(r3)
    la r3, lbl_802796F4(r2)
    lfs f2, 0x4(r31)
    lwz r4, 0x0(r4)
    crset 6
    bl fn_8000E13C
    addi r31, r31, 0x8
    b lbl_800A703C
lbl_800A6EE8:
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lfs f1, 0x0(r3)
    la r3, lbl_802796F8(r2)
    lfs f2, 0x4(r31)
    lfs f3, 0x0(r4)
    crset 6
    bl fn_8000E13C
    addi r31, r31, 0x8
    b lbl_800A703C
    extrwi r0, r6, 8, 16
    cmpwi r0, 0x2
    beq lbl_800A6FD0
    bge lbl_800A6F3C
    cmpwi r0, 0x0
    beq lbl_800A6F48
    bge lbl_800A6F98
    b lbl_800A703C
lbl_800A6F3C:
    cmpwi r0, 0x4
    bge lbl_800A703C
    b lbl_800A7008
lbl_800A6F48:
    lfs f1, 0x8(r31)
    lfs f2, 0xc(r31)
    lwz r3, 0x4(r31)
    addi r31, r31, 0x10
    mr r4, r31
    crset 6
    bl fn_8000E000
lbl_800A6F64:
    lwz r3, 0x0(r31)
    clrrwi. r0, r3, 24
    beq lbl_800A6F90
    rlwinm. r0, r3, 0, 8, 15
    beq lbl_800A6F90
    rlwinm. r0, r3, 0, 16, 23
    beq lbl_800A6F90
    clrlwi. r0, r3, 24
    beq lbl_800A6F90
    addi r31, r31, 0x4
    b lbl_800A6F64
lbl_800A6F90:
    addi r31, r31, 0x4
    b lbl_800A703C
lbl_800A6F98:
    mr r6, r31
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r5, 0x10(r1)
    mr r31, r3
    lfs f1, 0x4(r3)
    la r4, lbl_802796FC(r2)
    lfs f2, 0x8(r3)
    lwz r3, 0x0(r3)
    lwz r5, 0x0(r5)
    crset 6
    bl fn_8000E000
    addi r31, r31, 0xc
    b lbl_800A703C
lbl_800A6FD0:
    mr r6, r31
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r5, 0x10(r1)
    mr r31, r3
    lfs f1, 0x4(r3)
    la r4, lbl_802796F4(r2)
    lfs f2, 0x8(r3)
    lwz r3, 0x0(r3)
    lwz r5, 0x0(r5)
    crset 6
    bl fn_8000E000
    addi r31, r31, 0xc
    b lbl_800A703C
lbl_800A7008:
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r5, 0xc(r1)
    mr r31, r3
    lfs f1, 0x4(r3)
    la r4, lbl_802796F8(r2)
    lfs f2, 0x8(r3)
    lwz r3, 0x0(r3)
    lfs f3, 0x0(r5)
    crset 6
    bl fn_8000E000
    addi r31, r31, 0xc
lbl_800A703C:
    lwz r0, 0x24(r1)
    mr r3, r31
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm seqw* seq_opcode_group_18(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmpwi r0, 0x1
    beq lbl_800A70EC
    bge lbl_800A7120
    cmpwi r0, 0x0
    bge lbl_800A7090
    b lbl_800A7120
lbl_800A7090:
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r0, 0x0(r4)
    ori r4, r0, 0x8
    bl fn_800710B0
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
lbl_800A70B8:
    lwz r3, 0x0(r31)
    clrrwi. r0, r3, 24
    beq lbl_800A70E4
    rlwinm. r0, r3, 0, 8, 15
    beq lbl_800A70E4
    rlwinm. r0, r3, 0, 16, 23
    beq lbl_800A70E4
    clrlwi. r0, r3, 24
    beq lbl_800A70E4
    addi r31, r31, 0x4
    b lbl_800A70B8
lbl_800A70E4:
    addi r31, r31, 0x4
    b lbl_800A7120
lbl_800A70EC:
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    ori r4, r0, 0x8
    bl fn_800710B0
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
lbl_800A7120:
    lwz r0, 0x24(r1)
    mr r3, r31
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm seqw* seq_opcode_group_17(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x110(r1)
    mflr r0
    stw r0, 0x114(r1)
    stw r31, 0x10c(r1)
    mr r31, r5
    stw r30, 0x108(r1)
    mr r30, r3
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmpwi r0, 0x1
    beq lbl_800A71D8
    bge lbl_800A71E8
    cmpwi r0, 0x0
    bge lbl_800A717C
    b lbl_800A71E8
    b lbl_800A71E8
lbl_800A717C:
    addi r31, r31, 0x4
    addi r3, r1, 0x8
    mr r4, r31
    bl strcpy
    lwz r4, 0x14(r30)
    lwz r3, 0x30(r4)
    cmpwi r3, 0x0
    blt lbl_800A71A4
    addi r0, r3, 0x1
    stw r0, 0x30(r4)
lbl_800A71A4:
    lwz r3, 0x0(r31)
    clrrwi. r0, r3, 24
    beq lbl_800A71D0
    rlwinm. r0, r3, 0, 8, 15
    beq lbl_800A71D0
    rlwinm. r0, r3, 0, 16, 23
    beq lbl_800A71D0
    clrlwi. r0, r3, 24
    beq lbl_800A71D0
    addi r31, r31, 0x4
    b lbl_800A71A4
lbl_800A71D0:
    addi r31, r31, 0x4
    b lbl_800A71E8
lbl_800A71D8:
    lwz r3, 0x14(r30)
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x30(r3)
lbl_800A71E8:
    lwz r0, 0x114(r1)
    mr r3, r31
    lwz r31, 0x10c(r1)
    lwz r30, 0x108(r1)
    mtlr r0
    addi r1, r1, 0x110
    blr
}

asm seqw* seq_opcode_group_16(_SEQ_T* seq, SREG_T* r, seqw* pc) {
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
    cmplwi r0, 0x14
    bgt lbl_800A75A0
    lis r5, jumptable_8020E2C4@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020E2C4@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    li r3, 0x203
    li r5, 0x0
    lwz r4, 0x0(r4)
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    lwz r4, 0xc(r1)
    li r3, 0x200
    li r5, 0x0
    li r6, 0x0
    lwz r4, 0x0(r4)
    li r7, 0x0
    bl sound_queue_add
    b lbl_800A75A0
    li r3, 0x203
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    addi r31, r31, 0x4
    bl sound_queue_add
    b lbl_800A75A0
    addi r31, r31, 0x4
    bl fn_800CEDD8
    b lbl_800A75A0
    addi r31, r31, 0x4
    bl fn_800CEE08
    b lbl_800A75A0
    addi r31, r31, 0x4
    bl fn_800CEDE0
    b lbl_800A75A0
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r5, 0x8(r1)
    li r3, 0x300
    lwz r4, 0x0(r4)
    li r7, 0x0
    lwz r6, 0x0(r5)
    li r5, 0x7f00
    bl sound_queue_add
    b lbl_800A75A0
    li r3, 0x303
    li r4, -0x1
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    addi r31, r31, 0x4
    bl sound_queue_add
    b lbl_800A75A0
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_800CE7D8
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800A75A0
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r6, 0xc(r1)
    li r5, 0x0
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r6)
    li r6, 0x0
    bl fn_800CF36C
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800A75A0
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r6, 0xc(r1)
    li r5, 0x0
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r6)
    li r6, 0x0
    addi r4, r4, 0xb
    bl fn_800CF36C
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800A75A0
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r5, 0x8(r1)
    li r3, 0x303
    lwz r4, 0x0(r4)
    li r7, 0x0
    lwz r6, 0x0(r5)
    li r5, 0x7f00
    bl sound_queue_add
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800A75A0
    addi r31, r31, 0x4
    bl fn_800D01C4
    b lbl_800A75A0
    lwz r29, 0x5c(r30)
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    lwz r5, 0x4(r29)
    lwz r6, 0x0(r29)
    bl fn_800D0010
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x8
    stw r0, 0x5c(r30)
    b lbl_800A75A0
    addi r31, r31, 0x4
    bl fn_800D01B4
    b lbl_800A75A0
    addi r31, r31, 0x4
    bl fn_800CF310
    b lbl_800A75A0
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r6, 0x8(r1)
    li r3, 0x300
    lwz r4, 0x0(r4)
    li r7, 0x0
    lwz r5, 0x0(r30)
    lwz r6, 0x0(r6)
    bl sound_queue_add
    addi r31, r30, 0x4
    b lbl_800A75A0
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_800CF300
    b lbl_800A75A0
    bl fn_800CF308
    stw r3, 0x4c(r30)
    addi r31, r31, 0x4
    stw r3, 0x54(r30)
    b lbl_800A75A0
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    li r5, 0x0
    lwz r3, 0x0(r4)
    lwz r4, 0x4(r3)
    addi r6, r3, 0x848
    lwz r3, 0x1c(r3)
    addi r4, r4, 0xb
    bl fn_800CF36C
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800A75A0
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r31, r3
    lwz r4, 0x5c(r30)
    lwz r6, 0x0(r5)
    li r5, 0x0
    lwz r3, 0x0(r4)
    lwz r4, 0x18(r6)
    addi r6, r6, 0x850
    addi r4, r4, 0x7
    bl fn_800CF36C
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800A75A0
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_800CE7C4
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
lbl_800A75A0:
    lwz r0, 0x24(r1)
    mr r3, r31
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
#else
s32 sound_queue_add(int cmd, int a, int b, int c, int d);
void fn_800CEDD8(void);
void fn_800CEE08(void);
void fn_800CEDE0(void);
s32 fn_800CE7D8(int x);
s32 fn_800CF36C(int a, int b, int c, void* d);
void fn_800D01C4(void);
void fn_800D0010(int a, int b, int c, int d);
void fn_800D01B4(void);
void fn_800CF310(void);
void fn_800CF300(int x);
s32 fn_800CF308(void);
s32 fn_800CE7C4(int x);

#define RES(v) do { s32 v_ = (s32)(v); r->r[0x13] = v_; r->r[0x15] = v_; } while (0)
#define A SEQ_W(a)
#define B SEQ_W(b)
#define SP(i) SEQ_W(DP(seqw, r->r[ST_SP]) + (i))

/* grupo 0x16: sonido (cola de sonido y música) */
seqw* seq_opcode_group_16(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;
    seqw* q;
    s32 s0;
    s32 s1;
    u8* p;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        sound_queue_add(0x203, A, 0, 0, 0);
        sound_queue_add(0x200, A, 0, 0, 0);
        break;
    case 0x01:
        pc++;
        sound_queue_add(0x203, 0, 0, 0, 0);
        break;
    case 0x02:
        pc++;
        fn_800CEDD8();
        break;
    case 0x03:
        pc++;
        fn_800CEE08();
        break;
    case 0x04:
        pc++;
        fn_800CEDE0();
        break;
    case 0x05:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        sound_queue_add(0x300, A, 0x7F00, B, 0);
        break;
    case 0x06:
        pc++;
        sound_queue_add(0x303, -1, 0x7F00, 0, 0);
        break;
    case 0x07:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(fn_800CE7D8(A));
        break;
    case 0x08:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(fn_800CF36C(A, B, 0, NULL));
        break;
    case 0x09:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(fn_800CF36C(A, B + 0xB, 0, NULL));
        break;
    case 0x0A:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(sound_queue_add(0x303, A, 0x7F00, B, 0));
        break;
    case 0x0B:
        pc++;
        fn_800D01C4();
        break;
    case 0x0C:
        s0 = SP(0);
        s1 = SP(1);
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_800D0010(A, B, s1, s0);
        r->r[ST_SP] += 8;
        break;
    case 0x0D:
        pc++;
        fn_800D01B4();
        break;
    case 0x0E:
        pc++;
        fn_800CF310();
        break;
    case 0x0F: /* volumen en línea */
        q = SEQ_RegCMD2(seq, r, &a, &b, pc);
        sound_queue_add(0x300, A, SEQ_W(q), B, 0);
        pc = q + 1;
        break;
    case 0x10:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_800CF300(A);
        break;
    case 0x11:
        RES(fn_800CF308());
        pc++;
        break;
    case 0x12: /* sonido de un personaje (a = datos del personaje) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        p = DP(u8, A);
        RES(fn_800CF36C(((gs32*)(p + 0x1C))->v, ((gs32*)(p + 4))->v + 0xB, 0, p + 0x848));
        break;
    case 0x13:
        s0 = SP(0);
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        p = DP(u8, A);
        RES(fn_800CF36C(s0, ((gs32*)(p + 0x18))->v + 7, 0, p + 0x850));
        r->r[ST_SP] += 4;
        break;
    case 0x14:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(fn_800CE7C4(A));
        break;
    }
    return pc;
}

/* RKO (30/09/26 15:37) — T5.44: grupos 0x1C (0x800A6228), 0x1B (0x800A6324), 0x1A (0x800A6458, jumptable_8020E1D0),
 * 0x19 = SEQ_CmdPRT (0x800A6B1C, jumptable_8020E298), 0x18 (0x800A7054) y 0x17 (0x800A713C), escritos desde el asm:
 * animación y cámaras de la escena, niebla, luces (LObj), huecos de modelo, texto de depuración y carga de ficheros.
 * Los punteros que se devuelven al script van a r[0x13]/r[0x15] como direcciones de consola (GADDR). */
#include <string.h>
#include "sysdolphin/jobj.h"

extern gf64 lbl_802796E8;      /* 0.1 */
extern char lbl_802796F0[3];   /* "%d" */
extern char lbl_802796F4[3];   /* "%x" */
extern char lbl_802796F8[3];   /* "%f" */
extern char lbl_802796FC[2];   /* "d" (así en el DOL, sin %) */

s32 fn_80063F08(void* model, s32 anim, s32 x);
void fn_80063EE4(void* m, f32 frame);                  /* HSD_JObjReqAnimAll(m+0x34, frame) */
s32 fn_80064098(void* m);
void* fn_80064218(char* path, u32 types);
s32 fn_800641A4(void);
s32 fn_80064210(void);
void* fn_80066FCC(char* path, u32 types);              /* niebla de un .dat (LoadObj + HSD) */
s32 fn_80066F6C(void);
s32 fn_80066FC4(void);
void* fn_8006BC98(char* path, s32 idx, u32 types);     /* luz idx de un .dat */
s32 fn_8006BC48(void);
s32 fn_8006BC90(void);
void* fn_8006B980(s32 a, s32 b);                       /* crean una LObj (HSD_LObjAlloc); no leen a ni b */
void* fn_8006B900(s32 a, s32 b);
void* fn_8006B86C(s32 a, s32 b);
void* fn_8006B7A0(s32 a, s32 b);
void* fn_8003F9BC(void* base, void* lobj, s32 slot, s32 x);           /* hueco de luz base+0x80+slot·0x3C */
void* fn_8003F8F8(void* base, void* lobj, s32 slot, s32 prio, s32 x);
void HSD_LObjSetPosition(void* lobj, HSD_Vec3* pos);
void HSD_LObjSetDistAttn(void* lobj, f32 ref_dist, f32 ref_br, int func);
void fn_8006B6E4(u8 i);                                /* guardar la posición de la luz del enlace i */
void fn_8006B6B0(u8 i);                                /* restaurarla */
void* fn_8006B730(u8 i);                               /* LObj activa del enlace i */
void fn_80070EA0(void* m, s32 b, s32 slot, s32 d);
void fn_80070DF8(void* m, s32 x);
void* fn_80070D54(s32 n, s32 b);                       /* n-ésima LObj activa; no lee b */
void fn_8007076C(void* m);
void fn_80070734(void* m);
void fn_800706F0(void* m, s32 slot);
void fn_800706AC(void* m, s32 slot);
void fn_80070668(void* m, s32 slot);
void fn_80070624(void* m, s32 slot);
void fn_80070CE8(void* m, s32 x);
void fn_8000E608(s32 x, s32 y);
void fn_8000E570(s32 x, s32 y, s32 mode);
void fn_8000E554(u8 r, u8 g, u8 b, u8 a);
void fn_8000E540(f32 x, f32 y);
s32 fn_8000E298(s32 k, char* fmt, ...);
s32 fn_8000E13C(f32 x, f32 y, char* fmt, ...);
s32 fn_8000E000(s32 k, f32 x, f32 y, char* fmt, ...);
void* fn_800710B0(char* path, u32 flags);

#define SEQ_WF(p) (((gf32*)(p))->v)

/* cadena en línea: salta las palabras hasta la que lleva un byte 0 (incluida) */
static seqw* seq_skip_str(seqw* p) {
    for (;;) {
        u32 w = SEQ_W(p);

        if (!(w & 0xFF000000) || !(w & 0x00FF0000) || !(w & 0x0000FF00) || !(w & 0x000000FF)) break;
        p++;
    }
    return p + 1;
}

/* grupo 0x1C: animación de los modelos de la escena */
seqw* seq_opcode_group_1C(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* 0x800A6270: fn_80063F08(a, b, palabra de la pila), que se saca */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(fn_80063F08(DP(void, A), B, SP(0)));
        r->r[ST_SP] += 4;
        break;
    case 0x01: /* 0x800A62B8: número de animaciones del modelo a */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(fn_80064098(DP(void, A)));
        break;
    case 0x02: /* 0x800A62E0: animación del modelo a al frame b (float) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80063EE4(DP(void, A), SEQ_WF(b));
        break;
    default: /* < 0 o > 2 (0x800A6308): el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}

/* grupo 0x1B: cámaras de la escena */
seqw* seq_opcode_group_1B(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* 0x800A636C: cámara del .dat de la cadena en línea (tipos a | 1), que luego se salta */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(GADDR(fn_80064218((char*)pc, A | 1)));
        pc = seq_skip_str(pc);
        break;
    case 0x01: /* 0x800A63C8: lo mismo con la ruta en a (tipos b | 1) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(GADDR(fn_80064218(DP(char, A), B | 1)));
        break;
    case 0x02: /* 0x800A6400: a == 0: destruir las cámaras (devuelve cuántas); si no, 0 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        if (A == 0) {
            RES(fn_800641A4());
        } else {
            RES(fn_80064210());
        }
        break;
    default: /* < 0 o > 2 (0x800A643C): el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}

/* grupo 0x1A: niebla, luces (LObj) y huecos de modelo */
seqw* seq_opcode_group_1A(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;
    seqw m;
    void* l;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* 0x800A64A0: niebla del .dat de la cadena en línea (tipos a | 1), que luego se salta */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(GADDR(fn_80066FCC((char*)pc, A | 1)));
        pc = seq_skip_str(pc);
        break;
    case 0x01: /* 0x800A64FC: lo mismo con la ruta en a (tipos b | 1) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(GADDR(fn_80066FCC(DP(char, A), B | 1)));
        break;
    case 0x02: /* 0x800A6534: a == 0: borrar las nieblas (devuelve cuántas); si no, 0 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        if (A == 0) {
            RES(fn_80066F6C());
        } else {
            RES(fn_80066FC4());
        }
        break;
    case 0x14: /* 0x800A6574: luz a del .dat de la cadena en línea (tipos b | 1), que luego se salta */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(GADDR(fn_8006BC98((char*)pc, A, B | 1)));
        pc = seq_skip_str(pc);
        break;
    case 0x15: /* 0x800A65DC: luz b del .dat de ruta a (tipos = palabra de la pila | 1, que se saca) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(GADDR(fn_8006BC98(DP(char, A), B, SP(0) | 1)));
        r->r[ST_SP] += 4;
        break;
    case 0x16: /* 0x800A6628: a == 0: borrar las luces (devuelve cuántas); si no, 0 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        if (A == 0) {
            RES(fn_8006BC48());
        } else {
            RES(fn_8006BC90());
        }
        break;
    /* 0x17-0x1A: LObj nueva de un tipo (fn_8006B980/B900/B86C/B7A0) en el hueco b de la tabla de luces a; a se lee
     * antes de crearla y b después, como el asm */
    case 0x17: /* 0x800A6668 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        m = A;
        l = fn_8006B980(0, 0);
        RES(GADDR(fn_8003F9BC(DP(void, m), l, B, 0)));
        break;
    case 0x18: /* 0x800A66B4 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        m = A;
        l = fn_8006B900(0, 0);
        RES(GADDR(fn_8003F9BC(DP(void, m), l, B, 0)));
        break;
    case 0x19: /* 0x800A6700 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        m = A;
        l = fn_8006B86C(0, 0);
        RES(GADDR(fn_8003F9BC(DP(void, m), l, B, 0)));
        break;
    case 0x1A: /* 0x800A674C */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        m = A;
        l = fn_8006B7A0(0, 0);
        RES(GADDR(fn_8003F9BC(DP(void, m), l, B, 0)));
        break;
    case 0x1B: /* 0x800A6798: vaciar el hueco b de la tabla de luces a (LObj NULL) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(GADDR(fn_8003F9BC(DP(void, A), NULL, B, 0)));
        break;
    case 0x1C: { /* 0x800A67D4: posición de la luz del hueco a (+0x38) = 0.1 · (a+0x10, +0x14, +0x18) */
        HSD_Vec3 pos;
        u8* p;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        p = DP(u8, A);
        /* el original escribe x dos veces (con +0x10 y luego con +0x18) y no escribe z: en la consola z es lo que
         * hubiera en su pila; aquí 0 */
        pos.z = 0.0f;
        pos.x = (f32)(lbl_802796E8.v * ((gf32*)(p + 0x10))->v);
        pos.y = (f32)(lbl_802796E8.v * ((gf32*)(p + 0x14))->v);
        pos.x = (f32)(lbl_802796E8.v * ((gf32*)(p + 0x18))->v);
        HSD_LObjSetPosition(DP(void, ((gu32*)(p + 0x38))->v), &pos);
        break;
    }
    case 0x1D: /* 0x800A6830: atenuación de la luz del hueco a: 0.1 · float en línea, float en línea, GX_DA_STEEP */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        HSD_LObjSetDistAttn(DP(void, ((gu32*)(DP(u8, A) + 0x38))->v), (f32)(lbl_802796E8.v * SEQ_WF(pc)),
                            SEQ_WF(pc + 1), 3);
        pc += 2;
        break;
    case 0x1E: /* 0x800A6870: guardar la posición de la luz del enlace a */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_8006B6E4(A);
        break;
    case 0x1F: /* 0x800A6894: restaurarla */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_8006B6B0(A);
        break;
    case 0x20: /* 0x800A68B8: posición de la luz del enlace a = los 3 floats del operando b */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        l = fn_8006B730(A);
        if (l != NULL) HSD_LObjSetPosition(l, (HSD_Vec3*)b);
        break;
    case 0x21: /* 0x800A68F0: como 0x19 (fn_8006B86C) con fn_8003F8F8 y la palabra en línea */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        m = A;
        l = fn_8006B86C(0, 0);
        RES(GADDR(fn_8003F8F8(DP(void, m), l, B, SEQ_W(pc), 0)));
        pc++;
        break;
    case 0x28: /* 0x800A6944: fn_80070EA0(a, b, mitades con signo de la palabra en línea: alta, baja) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80070EA0(DP(void, A), B, (s16)(SEQ_W(pc) >> 16), (s16)SEQ_W(pc));
        pc++;
        break;
    case 0x29: /* 0x800A6984 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80070DF8(DP(void, A), B);
        break;
    case 0x2A: /* 0x800A69B0: LObj activa número a */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(GADDR(fn_80070D54(A, B)));
        break;
    case 0x2B: /* 0x800A69E4: recorrer el árbol del modelo a (fn_800707E8) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_8007076C(DP(void, A));
        break;
    case 0x2C: /* 0x800A6A04: ídem con fn_800707A4 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80070734(DP(void, A));
        break;
    case 0x2D: /* 0x800A6A24: ídem sobre el hueco b (fn_800707E8) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_800706F0(DP(void, A), B);
        break;
    case 0x2E: /* 0x800A6A50: ídem sobre el hueco b (fn_800707A4) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_800706AC(DP(void, A), B);
        break;
    case 0x2F: /* 0x800A6A7C: bit 0x04000000 en +4 del objeto +8 de cada nodo de la lista +0xB0 del hueco b */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80070668(DP(void, A), B);
        break;
    case 0x30: /* 0x800A6AA8: quitarlo */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80070624(DP(void, A), B);
        break;
    case 0x31: /* 0x800A6AD4 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80070CE8(DP(void, A), B);
        break;
    default: /* 0x03-0x13, 0x22-0x27 y > 0x31 (0x800A6AFC): el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}

/* grupo 0x19 (SEQ_CmdPRT): texto de depuración (posición, color, escala, GLIB_DPrintf y fn_8000E298/E13C/E000, que
 * formatean como vsprintf); el subopcode de segundo nivel es el byte 1 de la palabra */
seqw* SEQ_CmdPRT__FP6_SEQ_TP6SREG_TPUi(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;
    u32 w = SEQ_W(pc);
    u32 k;

    switch ((w >> 16) & 0xFF) {
    case 0x00: /* 0x800A6B58: posición del texto */
        switch ((w >> 8) & 0xFF) {
        case 0x00: /* 0x800A6B74: x, y = mitades con signo de la palabra en línea */
            k = SEQ_W(pc + 1);
            fn_8000E608((s16)(k >> 16), (s16)k);
            pc += 2;
            break;
        case 0x01: /* 0x800A6B90: byte bajo != 0: fn_8000E570(0, 0, 1); si no, x, y en línea y modo 0 */
            if (w & 0xFF) {
                fn_8000E570(0, 0, 1);
                pc += 1;
            } else {
                k = SEQ_W(pc + 1);
                fn_8000E570((s16)(k >> 16), (s16)k, 0);
                pc += 2;
            }
            break;
        default: /* > 1 (0x800A703C) */
            SEQ_CASE_UNIMPL(pc);
        }
        break;
    case 0x01: /* 0x800A6BD0: color = los 4 bytes de la palabra en línea */
        k = SEQ_W(pc + 1);
        fn_8000E554(k >> 24, (k >> 16) & 0xFF, (k >> 8) & 0xFF, k & 0xFF);
        pc += 2;
        break;
    case 0x02: /* 0x800A6BF0: escala (a, b floats) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_8000E540(SEQ_WF(a), SEQ_WF(b));
        break;
    case 0x03: /* 0x800A6C1C: GLIB_DPrintf */
        switch ((w >> 8) & 0xFF) {
        case 0x00: /* 0x800A6C48: la cadena en línea, que luego se salta */
            pc++;
            GLIB_DPrintf((char*)pc);
            pc = seq_skip_str(pc);
            break;
        case 0x01: /* 0x800A6C8C */
            pc = SEQ_RegCMD1(seq, r, &a, pc);
            GLIB_DPrintf(lbl_802796F0, A);
            break;
        case 0x02: /* 0x800A6CB4 */
            pc = SEQ_RegCMD1(seq, r, &a, pc);
            GLIB_DPrintf(lbl_802796F4, A);
            break;
        case 0x03: /* 0x800A6CDC: a como float (va como double) */
            pc = SEQ_RegCMD1(seq, r, &a, pc);
            GLIB_DPrintf(lbl_802796F8, (f64)SEQ_WF(a));
            break;
        default: /* > 3 (0x800A703C) */
            SEQ_CASE_UNIMPL(pc);
        }
        break;
    case 0x04: /* 0x800A6D04: fn_8000E298(k, formato, …) */
        switch ((w >> 8) & 0xFF) {
        case 0x00: /* 0x800A6D30: k en línea y la cadena detrás, que luego se salta */
            k = SEQ_W(pc + 1);
            pc += 2;
            fn_8000E298(k, (char*)pc);
            pc = seq_skip_str(pc);
            break;
        case 0x01: /* 0x800A6D78: k = palabra tras el operando; formato "d" (sic) */
            pc = SEQ_RegCMD1(seq, r, &a, pc);
            fn_8000E298(SEQ_W(pc), lbl_802796FC, A);
            pc++;
            break;
        case 0x02: /* 0x800A6DA8 */
            pc = SEQ_RegCMD1(seq, r, &a, pc);
            fn_8000E298(SEQ_W(pc), lbl_802796F4, A);
            pc++;
            break;
        case 0x03: /* 0x800A6DD8 */
            pc = SEQ_RegCMD1(seq, r, &a, pc);
            fn_8000E298(SEQ_W(pc), lbl_802796F8, (f64)SEQ_WF(a));
            pc++;
            break;
        default: /* > 3 (0x800A703C) */
            SEQ_CASE_UNIMPL(pc);
        }
        break;
    case 0x05: /* 0x800A6E08: fn_8000E13C(x, y, formato, …) con x, y floats */
        switch ((w >> 8) & 0xFF) {
        case 0x00: /* 0x800A6E34: x, y en línea y la cadena detrás, que luego se salta */
            fn_8000E13C(SEQ_WF(pc + 1), SEQ_WF(pc + 2), (char*)(pc + 3));
            pc = seq_skip_str(pc + 3);
            break;
        case 0x01: /* 0x800A6E80: x, y tras el operando; formato "d" (sic) */
            pc = SEQ_RegCMD1(seq, r, &a, pc);
            fn_8000E13C(SEQ_WF(pc), SEQ_WF(pc + 1), lbl_802796FC, A);
            pc += 2;
            break;
        case 0x02: /* 0x800A6EB4 */
            pc = SEQ_RegCMD1(seq, r, &a, pc);
            fn_8000E13C(SEQ_WF(pc), SEQ_WF(pc + 1), lbl_802796F4, A);
            pc += 2;
            break;
        case 0x03: /* 0x800A6EE8 */
            pc = SEQ_RegCMD1(seq, r, &a, pc);
            fn_8000E13C(SEQ_WF(pc), SEQ_WF(pc + 1), lbl_802796F8, (f64)SEQ_WF(a));
            pc += 2;
            break;
        default: /* > 3 (0x800A703C) */
            SEQ_CASE_UNIMPL(pc);
        }
        break;
    case 0x06: /* 0x800A6F1C: fn_8000E000(k, x, y, formato, …) */
        switch ((w >> 8) & 0xFF) {
        case 0x00: /* 0x800A6F48: k, x, y en línea y la cadena detrás, que luego se salta */
            fn_8000E000(SEQ_W(pc + 1), SEQ_WF(pc + 2), SEQ_WF(pc + 3), (char*)(pc + 4));
            pc = seq_skip_str(pc + 4);
            break;
        case 0x01: /* 0x800A6F98: k, x, y tras el operando; formato "d" (sic) */
            pc = SEQ_RegCMD1(seq, r, &a, pc);
            fn_8000E000(SEQ_W(pc), SEQ_WF(pc + 1), SEQ_WF(pc + 2), lbl_802796FC, A);
            pc += 3;
            break;
        case 0x02: /* 0x800A6FD0 */
            pc = SEQ_RegCMD1(seq, r, &a, pc);
            fn_8000E000(SEQ_W(pc), SEQ_WF(pc + 1), SEQ_WF(pc + 2), lbl_802796F4, A);
            pc += 3;
            break;
        case 0x03: /* 0x800A7008 */
            pc = SEQ_RegCMD1(seq, r, &a, pc);
            fn_8000E000(SEQ_W(pc), SEQ_WF(pc + 1), SEQ_WF(pc + 2), lbl_802796F8, (f64)SEQ_WF(a));
            pc += 3;
            break;
        default: /* > 3 (0x800A703C) */
            SEQ_CASE_UNIMPL(pc);
        }
        break;
    default: /* 0x07-0x0A y > 0x0A (0x800A703C): el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}

/* grupo 0x18: carga de ficheros (fn_800710B0 con flags | 8) */
seqw* seq_opcode_group_18(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* 0x800A7090: ruta = la cadena en línea (flags a | 8), que luego se salta */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(GADDR(fn_800710B0((char*)pc, A | 8)));
        pc = seq_skip_str(pc);
        break;
    case 0x01: /* 0x800A70EC: ruta en a (flags b | 8) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(GADDR(fn_800710B0(DP(char, A), B | 8)));
        break;
    default: /* < 0 o > 1 (0x800A7120): el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}

/* grupo 0x17: nivel de SEQ_Print (SG_PRINT del hilo 0) */
seqw* seq_opcode_group_17(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    char buf[0x100];
    SREG_T* g;

    (void)r;
    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* 0x800A717C: copia la cadena en línea a un búfer local que no se usa (como el asm), sube el nivel si
                * no es negativo y salta la cadena */
        pc++;
        /* RKO (30/09/26 15:50) — T5.44: el original hace strcpy sin límite a este búfer, que nunca se lee; en el port se acota
         * para no pisar la pila del host con una cadena de más de 0xFF bytes */
        strncpy(buf, (char*)pc, sizeof(buf) - 1);
        buf[sizeof(buf) - 1] = 0;
        g = DP(SREG_T, seq->reg);
        if (g->r[SG_PRINT] >= 0) g->r[SG_PRINT]++;
        pc = seq_skip_str(pc);
        break;
    case 0x01: /* 0x800A71D8: nivel a 0 */
        DP(SREG_T, seq->reg)->r[SG_PRINT] = 0;
        pc++;
        break;
    default: /* < 0 o > 1 (0x800A71E8): el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}
#endif
EXTERN_C_END
