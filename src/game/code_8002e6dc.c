/* RKO (16/10/26 14:34) — T5.67: game/code_8002e6dc.c (0x8002E6DC-0x80030E48, G4NJDA; el hueco entre chr_obj2.c y battle_init.c; SCON4 parchea fn_8002E6DC: MatchingFor(G4NJDA); decomp propio desde el asm de GNT4). En el DOL, su asm original; en el port, C de lo que se alcanza. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void fn_8002A854();
void fn_8002AB2C();
void fn_8002AD30();
void fn_80031120();
void fn_8004D05C();
void fn_8004E8CC();
void fn_8005949C();
void fn_80059988();
void fn_8005D2F4();
void fn_800E0C10();
void init_partner_chr();
extern u8 jumptable_80207E38[];
extern u8 jumptable_80207E98[];
extern u8 jumptable_80207EFC[];
extern u8 jumptable_80207F64[];
extern u8 jumptable_80207FCC[];
extern u8 jumptable_80208030[];
extern u8 jumptable_80208090[];
extern u8 jumptable_802080F4[];
extern u8 jumptable_80208154[];
extern u8 jumptable_802081AC[];
extern u8 jumptable_80208220[];
extern u8 jumptable_80208288[];
extern u8 lbl_802261D8[];
void seq_init_game00();
void fn_8002E6DC();
void fn_8002F92C();
void fn_80030308();
void fn_80030B94();

asm void fn_8002E6DC() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    stw r0, 0x34(r1)
    li r0, 0x0
    stw r31, 0x2c(r1)
    addi r31, r4, lbl_802261D8@l
    stw r30, 0x28(r1)
    stw r29, 0x24(r1)
    mr r29, r3
    stw r0, 0x18(r1)
    lwz r0, 0x14(r31)
    lwz r30, 0x44(r31)
    cmpwi r0, 0x6
    bne lbl_8002E71C
    li r30, 0x11
lbl_8002E71C:
    lwz r0, 0x14(r31)
    cmpwi r0, 0x7
    bne lbl_8002E72C
    li r30, 0x11
lbl_8002E72C:
    lwz r0, 0x8(r31)
    andi. r0, r0, 0x90
    beq lbl_8002E73C
    li r30, 0x11
lbl_8002E73C:
    li r3, 0x0
    bl seq_init_game00
    lwz r3, 0x14(r31)
    cmpwi r3, 0xa
    bne lbl_8002E7DC
    lwz r4, 0x164(r31)
    addi r6, r1, 0x18
    li r0, 0x0
    li r3, 0x0
    stw r4, 0x8(r1)
    li r4, 0x0
    li r5, 0x10
    lwz r7, 0x98(r31)
    stw r7, 0xc(r1)
    stw r6, 0x10(r1)
    stw r0, 0x14(r1)
    lha r6, 0x156(r31)
    lha r7, 0x158(r31)
    lwz r8, 0x174(r31)
    lha r9, 0x184(r31)
    lwz r10, 0x160(r31)
    bl fn_8002AB2C
    lwz r4, 0x420(r31)
    addi r6, r1, 0x18
    li r0, 0x0
    li r3, 0x1
    stw r4, 0x8(r1)
    li r4, 0x1
    li r5, 0x10
    lwz r7, 0x98(r31)
    stw r7, 0xc(r1)
    stw r6, 0x10(r1)
    stw r0, 0x14(r1)
    lha r6, 0x412(r31)
    lha r7, 0x414(r31)
    lwz r8, 0x430(r31)
    lha r9, 0x440(r31)
    lwz r10, 0x41c(r31)
    bl fn_8002AB2C
    b lbl_8002F910
lbl_8002E7DC:
    cmpwi r3, 0xb
    bne lbl_8002E978
    lwz r6, 0x1fc(r31)
    addi r3, r31, 0x14c
    lwz r7, 0x164(r31)
    addi r9, r1, 0x18
    lwz r8, 0x98(r31)
    li r4, 0x0
    li r5, 0x10
    li r10, 0x0
    bl fn_8002A854
    lwz r6, 0x4b8(r31)
    addi r3, r31, 0x408
    lwz r7, 0x420(r31)
    addi r9, r1, 0x18
    lwz r8, 0x98(r31)
    li r4, 0x1
    li r5, 0x10
    li r10, 0x0
    bl fn_8002A854
    lwz r4, 0x164(r31)
    addi r6, r1, 0x18
    li r0, 0x0
    li r3, 0x0
    stw r4, 0x8(r1)
    li r4, 0x2
    li r5, 0x10
    lwz r7, 0x98(r31)
    stw r7, 0xc(r1)
    stw r6, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r6, 0x1e8(r31)
    lwz r7, 0x1f4(r31)
    lwz r8, 0x174(r31)
    lha r9, 0x184(r31)
    lwz r10, 0x200(r31)
    bl fn_8002AD30
    lwz r4, 0x420(r31)
    addi r6, r1, 0x18
    li r0, 0x0
    li r3, 0x1
    stw r4, 0x8(r1)
    li r4, 0x3
    li r5, 0x10
    lwz r7, 0x98(r31)
    stw r7, 0xc(r1)
    stw r6, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r6, 0x4a4(r31)
    lwz r7, 0x4b0(r31)
    lwz r8, 0x430(r31)
    lha r9, 0x440(r31)
    lwz r10, 0x4bc(r31)
    bl fn_8002AD30
    lwz r4, 0x164(r31)
    addi r6, r1, 0x18
    li r0, 0x0
    li r3, 0x0
    stw r4, 0x8(r1)
    li r4, 0x4
    li r5, 0x10
    lwz r7, 0x98(r31)
    stw r7, 0xc(r1)
    stw r6, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r6, 0x1ec(r31)
    lwz r7, 0x1f8(r31)
    lwz r8, 0x174(r31)
    lha r9, 0x184(r31)
    lwz r10, 0x204(r31)
    bl fn_8002AD30
    lwz r4, 0x420(r31)
    addi r6, r1, 0x18
    li r0, 0x0
    li r3, 0x1
    stw r4, 0x8(r1)
    li r4, 0x5
    li r5, 0x10
    lwz r7, 0x98(r31)
    stw r7, 0xc(r1)
    stw r6, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r6, 0x4a8(r31)
    lwz r7, 0x4b4(r31)
    lwz r8, 0x430(r31)
    lha r9, 0x440(r31)
    lwz r10, 0x4c0(r31)
    bl fn_8002AD30
    lis r3, lbl_802261D8@ha
    addi r8, r3, lbl_802261D8@l
    lwz r7, 0x2220(r8)
    lwz r6, 0x2228(r8)
    lwz r5, 0x2230(r8)
    lwz r4, 0x2224(r8)
    lwz r3, 0x222c(r8)
    lwz r0, 0x2234(r8)
    stw r7, 0x208(r8)
    stw r6, 0x20c(r8)
    stw r5, 0x210(r8)
    stw r4, 0x4c4(r8)
    stw r3, 0x4c8(r8)
    stw r0, 0x4cc(r8)
    b lbl_8002F910
lbl_8002E978:
    lha r0, 0x152(r31)
    cmpwi r0, 0x2
    bne lbl_8002EA98
    subi r0, r3, 0x4
    cmplwi r0, 0x17
    bgt lbl_8002EA54
    lis r3, jumptable_802080F4@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_802080F4@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_8002EA54
    lha r3, 0x156(r31)
    cmpwi r3, 0x0
    bne lbl_8002E9C8
    addi r0, r3, 0x1
    sth r0, 0x156(r31)
lbl_8002E9C8:
    lwz r4, 0x3fc(r31)
    mr r9, r29
    lwz r5, 0x160(r31)
    addi r3, r31, 0x14c
    lwz r6, 0x164(r31)
    addi r8, r1, 0x18
    lwz r7, 0x98(r31)
    bl init_partner_chr
    addi r3, r31, 0x14c
    li r4, 0x0
    bl fn_8004E8CC
    b lbl_8002EE1C
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lhz r0, 0x14c(r3)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_8002EA54
    lha r3, 0x156(r31)
    cmpwi r3, 0x0
    bne lbl_8002EA20
    addi r0, r3, 0x1
    sth r0, 0x156(r31)
lbl_8002EA20:
    lwz r4, 0x3fc(r31)
    mr r5, r30
    lwz r6, 0x160(r31)
    mr r10, r29
    lwz r7, 0x164(r31)
    addi r3, r31, 0x14c
    lwz r8, 0x98(r31)
    addi r9, r1, 0x18
    bl fn_8002A854
    addi r3, r31, 0x14c
    li r4, 0x0
    bl fn_8004E8CC
    b lbl_8002EE1C
lbl_8002EA54:
    lha r3, 0x156(r31)
    cmpwi r3, 0x0
    bne lbl_8002EA68
    addi r0, r3, 0x1
    sth r0, 0x156(r31)
lbl_8002EA68:
    lwz r4, 0x3fc(r31)
    mr r9, r29
    lwz r5, 0x160(r31)
    addi r3, r31, 0x14c
    lwz r6, 0x164(r31)
    addi r8, r1, 0x18
    lwz r7, 0x98(r31)
    bl init_partner_chr
    addi r3, r31, 0x14c
    li r4, 0x0
    bl fn_8004E8CC
    b lbl_8002EE1C
lbl_8002EA98:
    subi r0, r3, 0x4
    cmplwi r0, 0x18
    bgt lbl_8002EE1C
    lis r3, jumptable_80208090@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80208090@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_8002EAF0
    lwz r4, 0x3fc(r31)
    mr r5, r30
    lwz r6, 0x160(r31)
    mr r10, r29
    lwz r7, 0x164(r31)
    addi r3, r31, 0x14c
    lwz r8, 0x98(r31)
    addi r9, r1, 0x18
    bl fn_8002A854
    b lbl_8002EE1C
lbl_8002EAF0:
    lha r6, 0x156(r31)
    cmpwi r6, -0x1
    beq lbl_8002EE1C
    lis r3, 0x8000
    lwz r4, 0x8(r31)
    addi r0, r3, 0xc
    and. r0, r4, r0
    bne lbl_8002EB54
    lwz r4, 0x164(r31)
    addi r3, r1, 0x18
    li r0, 0x0
    mr r5, r30
    stw r4, 0x8(r1)
    li r4, 0x0
    lwz r7, 0x400(r31)
    stw r7, 0xc(r1)
    stw r3, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r3, 0x3fc(r31)
    lha r7, 0x158(r31)
    lwz r8, 0x50(r31)
    lha r9, 0x184(r31)
    lwz r10, 0x160(r31)
    bl fn_8002AB2C
    b lbl_8002EE1C
lbl_8002EB54:
    rlwinm. r0, r4, 0, 28, 28
    beq lbl_8002EC28
    lwz r4, 0x164(r31)
    addi r3, r1, 0x18
    li r0, 0x0
    mr r5, r30
    stw r4, 0x8(r1)
    li r4, 0x2
    li r9, 0x14
    lwz r7, 0x400(r31)
    stw r7, 0xc(r1)
    stw r3, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r3, 0x3fc(r31)
    lha r7, 0x158(r31)
    lwz r8, 0x50(r31)
    lwz r10, 0x160(r31)
    bl fn_8002AB2C
    lwz r4, 0x164(r31)
    addi r3, r1, 0x18
    li r0, 0x0
    mr r5, r30
    stw r4, 0x8(r1)
    li r4, 0x3
    li r9, 0x14
    lwz r6, 0x400(r31)
    stw r6, 0xc(r1)
    stw r3, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r3, 0x3fc(r31)
    lha r6, 0x156(r31)
    lha r7, 0x158(r31)
    lwz r8, 0x50(r31)
    lwz r10, 0x160(r31)
    bl fn_8002AB2C
    lwz r4, 0x164(r31)
    addi r3, r1, 0x18
    li r0, 0x0
    mr r5, r30
    stw r4, 0x8(r1)
    li r4, 0x4
    li r9, 0x14
    lwz r6, 0x400(r31)
    stw r6, 0xc(r1)
    stw r3, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r3, 0x3fc(r31)
    lha r6, 0x156(r31)
    lha r7, 0x158(r31)
    lwz r8, 0x50(r31)
    lwz r10, 0x160(r31)
    bl fn_8002AB2C
    b lbl_8002EE1C
lbl_8002EC28:
    lwz r4, 0x164(r31)
    addi r3, r1, 0x18
    li r0, 0x0
    mr r5, r30
    oris r4, r4, 0x200
    li r9, 0x14
    stw r4, 0x8(r1)
    li r4, 0x2
    lwz r7, 0x400(r31)
    stw r7, 0xc(r1)
    stw r3, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r3, 0x3fc(r31)
    lha r7, 0x158(r31)
    lwz r8, 0x50(r31)
    lwz r10, 0x160(r31)
    bl fn_8002AB2C
    lwz r4, 0x164(r31)
    addi r3, r1, 0x18
    li r0, 0x0
    mr r5, r30
    oris r6, r4, 0x200
    li r4, 0x3
    stw r6, 0x8(r1)
    li r9, 0x14
    lwz r6, 0x400(r31)
    stw r6, 0xc(r1)
    stw r3, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r3, 0x3fc(r31)
    lha r6, 0x156(r31)
    lha r7, 0x158(r31)
    lwz r8, 0x50(r31)
    lwz r10, 0x160(r31)
    bl fn_8002AB2C
    lwz r4, 0x164(r31)
    addi r3, r1, 0x18
    li r0, 0x0
    mr r5, r30
    oris r6, r4, 0x200
    li r4, 0x4
    stw r6, 0x8(r1)
    li r9, 0x14
    lwz r6, 0x400(r31)
    stw r6, 0xc(r1)
    stw r3, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r3, 0x3fc(r31)
    lha r6, 0x156(r31)
    lha r7, 0x158(r31)
    lwz r8, 0x50(r31)
    lwz r10, 0x160(r31)
    bl fn_8002AB2C
    lwz r4, 0x164(r31)
    addi r3, r1, 0x18
    li r0, 0x0
    mr r5, r30
    oris r6, r4, 0x200
    li r4, 0x5
    stw r6, 0x8(r1)
    li r9, 0x14
    lwz r6, 0x400(r31)
    stw r6, 0xc(r1)
    stw r3, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r3, 0x3fc(r31)
    lha r6, 0x156(r31)
    lha r7, 0x158(r31)
    lwz r8, 0x50(r31)
    lwz r10, 0x160(r31)
    bl fn_8002AB2C
    lwz r4, 0x164(r31)
    addi r3, r1, 0x18
    li r0, 0x0
    mr r5, r30
    oris r6, r4, 0x200
    li r4, 0x6
    stw r6, 0x8(r1)
    li r9, 0x14
    lwz r6, 0x400(r31)
    stw r6, 0xc(r1)
    stw r3, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r3, 0x3fc(r31)
    lha r6, 0x156(r31)
    lha r7, 0x158(r31)
    lwz r8, 0x50(r31)
    lwz r10, 0x160(r31)
    bl fn_8002AB2C
    lwz r4, 0x164(r31)
    addi r3, r1, 0x18
    li r0, 0x0
    mr r5, r30
    oris r6, r4, 0x200
    li r4, 0x7
    stw r6, 0x8(r1)
    li r9, 0x14
    lwz r6, 0x400(r31)
    stw r6, 0xc(r1)
    stw r3, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r3, 0x3fc(r31)
    lha r6, 0x156(r31)
    lha r7, 0x158(r31)
    lwz r8, 0x50(r31)
    lwz r10, 0x160(r31)
    bl fn_8002AB2C
    lwz r4, 0x164(r31)
    addi r3, r1, 0x18
    li r0, 0x0
    mr r5, r30
    oris r6, r4, 0x200
    li r4, 0x8
    stw r6, 0x8(r1)
    li r9, 0x14
    lwz r6, 0x400(r31)
    stw r6, 0xc(r1)
    stw r3, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r3, 0x3fc(r31)
    lha r6, 0x156(r31)
    lha r7, 0x158(r31)
    lwz r8, 0x50(r31)
    lwz r10, 0x160(r31)
    bl fn_8002AB2C
lbl_8002EE1C:
    lha r0, 0x40e(r31)
    cmpwi r0, 0x2
    bne lbl_8002EF40
    lwz r3, 0x14(r31)
    subi r0, r3, 0x4
    cmplwi r0, 0x17
    bgt lbl_8002EEFC
    lis r3, jumptable_80208030@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80208030@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_8002EEFC
    lha r3, 0x412(r31)
    cmpwi r3, 0x0
    bne lbl_8002EE70
    addi r0, r3, 0x1
    sth r0, 0x412(r31)
lbl_8002EE70:
    lwz r4, 0x6b8(r31)
    mr r9, r29
    lwz r5, 0x41c(r31)
    addi r3, r31, 0x408
    lwz r6, 0x420(r31)
    addi r8, r1, 0x18
    lwz r7, 0x98(r31)
    bl init_partner_chr
    addi r3, r31, 0x408
    li r4, 0x0
    bl fn_8004E8CC
    b lbl_8002F2C8
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lhz r0, 0x408(r3)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_8002EEFC
    lha r3, 0x412(r31)
    cmpwi r3, 0x0
    bne lbl_8002EEC8
    addi r0, r3, 0x1
    sth r0, 0x412(r31)
lbl_8002EEC8:
    lwz r4, 0x6b8(r31)
    mr r5, r30
    lwz r6, 0x41c(r31)
    mr r10, r29
    lwz r7, 0x420(r31)
    addi r3, r31, 0x408
    lwz r8, 0x98(r31)
    addi r9, r1, 0x18
    bl fn_8002A854
    addi r3, r31, 0x408
    li r4, 0x0
    bl fn_8004E8CC
    b lbl_8002F2C8
lbl_8002EEFC:
    lha r3, 0x412(r31)
    cmpwi r3, 0x0
    bne lbl_8002EF10
    addi r0, r3, 0x1
    sth r0, 0x412(r31)
lbl_8002EF10:
    lwz r4, 0x6b8(r31)
    mr r9, r29
    lwz r5, 0x41c(r31)
    addi r3, r31, 0x408
    lwz r6, 0x420(r31)
    addi r8, r1, 0x18
    lwz r7, 0x98(r31)
    bl init_partner_chr
    addi r3, r31, 0x408
    li r4, 0x0
    bl fn_8004E8CC
    b lbl_8002F2C8
lbl_8002EF40:
    lwz r3, 0x14(r31)
    subi r0, r3, 0x4
    cmplwi r0, 0x18
    bgt lbl_8002F2C8
    lis r3, jumptable_80207FCC@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80207FCC@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_8002EF9C
    lwz r4, 0x6b8(r31)
    mr r5, r30
    lwz r6, 0x41c(r31)
    mr r10, r29
    lwz r7, 0x420(r31)
    addi r3, r31, 0x408
    lwz r8, 0x98(r31)
    addi r9, r1, 0x18
    bl fn_8002A854
    b lbl_8002F2C8
lbl_8002EF9C:
    lha r6, 0x412(r31)
    cmpwi r6, -0x1
    beq lbl_8002F2C8
    lis r3, 0x8000
    lwz r4, 0x8(r31)
    addi r0, r3, 0xc
    and. r0, r4, r0
    bne lbl_8002F000
    lwz r4, 0x420(r31)
    addi r3, r1, 0x18
    li r0, 0x0
    mr r5, r30
    stw r4, 0x8(r1)
    li r4, 0x1
    lwz r7, 0x6bc(r31)
    stw r7, 0xc(r1)
    stw r3, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r3, 0x6b8(r31)
    lha r7, 0x414(r31)
    lwz r8, 0x50(r31)
    lha r9, 0x440(r31)
    lwz r10, 0x41c(r31)
    bl fn_8002AB2C
    b lbl_8002F2C8
lbl_8002F000:
    rlwinm. r0, r4, 0, 28, 28
    beq lbl_8002F0D4
    lwz r4, 0x420(r31)
    addi r3, r1, 0x18
    li r0, 0x0
    mr r5, r30
    stw r4, 0x8(r1)
    li r4, 0x2
    li r9, 0x14
    lwz r7, 0x6bc(r31)
    stw r7, 0xc(r1)
    stw r3, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r3, 0x6b8(r31)
    lha r7, 0x414(r31)
    lwz r8, 0x50(r31)
    lwz r10, 0x41c(r31)
    bl fn_8002AB2C
    lwz r4, 0x420(r31)
    addi r3, r1, 0x18
    li r0, 0x0
    mr r5, r30
    stw r4, 0x8(r1)
    li r4, 0x3
    li r9, 0x14
    lwz r6, 0x6bc(r31)
    stw r6, 0xc(r1)
    stw r3, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r3, 0x6b8(r31)
    lha r6, 0x412(r31)
    lha r7, 0x414(r31)
    lwz r8, 0x50(r31)
    lwz r10, 0x41c(r31)
    bl fn_8002AB2C
    lwz r4, 0x420(r31)
    addi r3, r1, 0x18
    li r0, 0x0
    mr r5, r30
    stw r4, 0x8(r1)
    li r4, 0x4
    li r9, 0x14
    lwz r6, 0x6bc(r31)
    stw r6, 0xc(r1)
    stw r3, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r3, 0x6b8(r31)
    lha r6, 0x412(r31)
    lha r7, 0x414(r31)
    lwz r8, 0x50(r31)
    lwz r10, 0x41c(r31)
    bl fn_8002AB2C
    b lbl_8002F2C8
lbl_8002F0D4:
    lwz r4, 0x420(r31)
    addi r3, r1, 0x18
    li r0, 0x0
    mr r5, r30
    oris r4, r4, 0x200
    li r9, 0x14
    stw r4, 0x8(r1)
    li r4, 0x2
    lwz r7, 0x6bc(r31)
    stw r7, 0xc(r1)
    stw r3, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r3, 0x6b8(r31)
    lha r7, 0x414(r31)
    lwz r8, 0x50(r31)
    lwz r10, 0x41c(r31)
    bl fn_8002AB2C
    lwz r4, 0x420(r31)
    addi r3, r1, 0x18
    li r0, 0x0
    mr r5, r30
    oris r6, r4, 0x200
    li r4, 0x3
    stw r6, 0x8(r1)
    li r9, 0x14
    lwz r6, 0x6bc(r31)
    stw r6, 0xc(r1)
    stw r3, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r3, 0x6b8(r31)
    lha r6, 0x412(r31)
    lha r7, 0x414(r31)
    lwz r8, 0x50(r31)
    lwz r10, 0x41c(r31)
    bl fn_8002AB2C
    lwz r4, 0x420(r31)
    addi r3, r1, 0x18
    li r0, 0x0
    mr r5, r30
    oris r6, r4, 0x200
    li r4, 0x4
    stw r6, 0x8(r1)
    li r9, 0x14
    lwz r6, 0x6bc(r31)
    stw r6, 0xc(r1)
    stw r3, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r3, 0x6b8(r31)
    lha r6, 0x412(r31)
    lha r7, 0x414(r31)
    lwz r8, 0x50(r31)
    lwz r10, 0x41c(r31)
    bl fn_8002AB2C
    lwz r4, 0x420(r31)
    addi r3, r1, 0x18
    li r0, 0x0
    mr r5, r30
    oris r6, r4, 0x200
    li r4, 0x5
    stw r6, 0x8(r1)
    li r9, 0x14
    lwz r6, 0x6bc(r31)
    stw r6, 0xc(r1)
    stw r3, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r3, 0x6b8(r31)
    lha r6, 0x412(r31)
    lha r7, 0x414(r31)
    lwz r8, 0x50(r31)
    lwz r10, 0x41c(r31)
    bl fn_8002AB2C
    lwz r4, 0x420(r31)
    addi r3, r1, 0x18
    li r0, 0x0
    mr r5, r30
    oris r6, r4, 0x200
    li r4, 0x6
    stw r6, 0x8(r1)
    li r9, 0x14
    lwz r6, 0x6bc(r31)
    stw r6, 0xc(r1)
    stw r3, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r3, 0x6b8(r31)
    lha r6, 0x412(r31)
    lha r7, 0x414(r31)
    lwz r8, 0x50(r31)
    lwz r10, 0x41c(r31)
    bl fn_8002AB2C
    lwz r4, 0x420(r31)
    addi r3, r1, 0x18
    li r0, 0x0
    mr r5, r30
    oris r6, r4, 0x200
    li r4, 0x7
    stw r6, 0x8(r1)
    li r9, 0x14
    lwz r6, 0x6bc(r31)
    stw r6, 0xc(r1)
    stw r3, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r3, 0x6b8(r31)
    lha r6, 0x412(r31)
    lha r7, 0x414(r31)
    lwz r8, 0x50(r31)
    lwz r10, 0x41c(r31)
    bl fn_8002AB2C
    lwz r4, 0x420(r31)
    addi r3, r1, 0x18
    li r0, 0x0
    mr r5, r30
    oris r6, r4, 0x200
    li r4, 0x8
    stw r6, 0x8(r1)
    li r9, 0x14
    lwz r6, 0x6bc(r31)
    stw r6, 0xc(r1)
    stw r3, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r3, 0x6b8(r31)
    lha r6, 0x412(r31)
    lha r7, 0x414(r31)
    lwz r8, 0x50(r31)
    lwz r10, 0x41c(r31)
    bl fn_8002AB2C
lbl_8002F2C8:
    lha r0, 0x6ca(r31)
    cmpwi r0, 0x2
    bne lbl_8002F318
    lha r3, 0x6ce(r31)
    cmpwi r3, 0x0
    bne lbl_8002F2E8
    addi r0, r3, 0x1
    sth r0, 0x6ce(r31)
lbl_8002F2E8:
    lwz r4, 0x974(r31)
    mr r9, r29
    lwz r5, 0x6d8(r31)
    addi r3, r31, 0x6c4
    lwz r6, 0x6dc(r31)
    addi r8, r1, 0x18
    lwz r7, 0x98(r31)
    bl init_partner_chr
    addi r3, r31, 0x6c4
    li r4, 0x0
    bl fn_8004E8CC
    b lbl_8002F38C
lbl_8002F318:
    lwz r3, 0x14(r31)
    subi r0, r3, 0x3
    cmplwi r0, 0x19
    bgt lbl_8002F38C
    lis r3, jumptable_80207F64@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80207F64@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lha r6, 0x6ce(r31)
    cmpwi r6, -0x1
    beq lbl_8002F38C
    lwz r4, 0x6dc(r31)
    addi r3, r1, 0x18
    li r0, 0x0
    mr r5, r30
    stw r4, 0x8(r1)
    li r4, 0x2
    lwz r7, 0x978(r31)
    stw r7, 0xc(r1)
    stw r3, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r3, 0x974(r31)
    lha r7, 0x6d0(r31)
    lwz r8, 0x50(r31)
    lha r9, 0x6fc(r31)
    lwz r10, 0x6d8(r31)
    bl fn_8002AB2C
lbl_8002F38C:
    lha r0, 0x986(r31)
    cmpwi r0, 0x2
    bne lbl_8002F3DC
    lha r3, 0x98a(r31)
    cmpwi r3, 0x0
    bne lbl_8002F3AC
    addi r0, r3, 0x1
    sth r0, 0x98a(r31)
lbl_8002F3AC:
    lwz r4, 0xc30(r31)
    mr r9, r29
    lwz r5, 0x994(r31)
    addi r3, r31, 0x980
    lwz r6, 0x998(r31)
    addi r8, r1, 0x18
    lwz r7, 0x98(r31)
    bl init_partner_chr
    addi r3, r31, 0x980
    li r4, 0x0
    bl fn_8004E8CC
    b lbl_8002F450
lbl_8002F3DC:
    lwz r3, 0x14(r31)
    subi r0, r3, 0x3
    cmplwi r0, 0x19
    bgt lbl_8002F450
    lis r3, jumptable_80207EFC@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80207EFC@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lha r6, 0x98a(r31)
    cmpwi r6, -0x1
    beq lbl_8002F450
    lwz r4, 0x998(r31)
    addi r3, r1, 0x18
    li r0, 0x0
    mr r5, r30
    stw r4, 0x8(r1)
    li r4, 0x3
    lwz r7, 0xc34(r31)
    stw r7, 0xc(r1)
    stw r3, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r3, 0xc30(r31)
    lha r7, 0x98c(r31)
    lwz r8, 0x50(r31)
    lha r9, 0x9b8(r31)
    lwz r10, 0x994(r31)
    bl fn_8002AB2C
lbl_8002F450:
    lwz r3, 0x14(r31)
    subi r0, r3, 0x4
    cmplwi r0, 0x18
    bgt lbl_8002F478
    lis r3, jumptable_80207E98@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80207E98@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
lbl_8002F478:
    lha r0, 0x152(r31)
    cmpwi r0, 0x2
    beq lbl_8002F4C8
    lwz r3, 0x5c(r31)
    addi r6, r1, 0x18
    li r0, 0x0
    mr r5, r30
    stw r3, 0x8(r1)
    li r3, 0x0
    li r4, 0x0
    lwz r7, 0x98(r31)
    stw r7, 0xc(r1)
    stw r6, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r6, 0x48(r31)
    lwz r7, 0x4c(r31)
    lwz r8, 0x50(r31)
    lwz r9, 0x54(r31)
    lwz r10, 0x58(r31)
    bl fn_8002AB2C
lbl_8002F4C8:
    lha r0, 0x40e(r31)
    cmpwi r0, 0x2
    beq lbl_8002F518
    lwz r3, 0x5c(r31)
    addi r6, r1, 0x18
    li r0, 0x0
    mr r5, r30
    stw r3, 0x8(r1)
    li r3, 0x1
    li r4, 0x1
    lwz r7, 0x98(r31)
    stw r7, 0xc(r1)
    stw r6, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r6, 0x48(r31)
    lwz r7, 0x4c(r31)
    lwz r8, 0x50(r31)
    lwz r9, 0x54(r31)
    lwz r10, 0x58(r31)
    bl fn_8002AB2C
lbl_8002F518:
    lwz r3, 0x14(r31)
    subi r0, r3, 0x4
    cmplwi r0, 0x17
    bgt lbl_8002F7E4
    lis r3, jumptable_80207E38@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80207E38@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_8002F7E4
    lha r0, 0x152(r31)
    cmpwi r0, 0x2
    bne lbl_8002F5EC
    lwz r6, 0x1e8(r31)
    cmpwi r6, 0x0
    beq lbl_8002F5A0
    lwz r4, 0x164(r31)
    addi r0, r1, 0x18
    li r3, 0x0
    li r5, 0x0
    stw r4, 0x8(r1)
    li r4, 0x2
    lwz r7, 0x98(r31)
    stw r7, 0xc(r1)
    stw r0, 0x10(r1)
    stw r29, 0x14(r1)
    lwz r7, 0x1f4(r31)
    lwz r8, 0x174(r31)
    lha r9, 0x184(r31)
    lwz r10, 0x200(r31)
    bl fn_8002AD30
lbl_8002F5A0:
    lwz r6, 0x1ec(r31)
    cmpwi r6, 0x0
    beq lbl_8002F67C
    lwz r4, 0x164(r31)
    addi r0, r1, 0x18
    li r3, 0x0
    li r5, 0x0
    stw r4, 0x8(r1)
    li r4, 0x4
    lwz r7, 0x98(r31)
    stw r7, 0xc(r1)
    stw r0, 0x10(r1)
    stw r29, 0x14(r1)
    lwz r7, 0x1f8(r31)
    lwz r8, 0x174(r31)
    lha r9, 0x184(r31)
    lwz r10, 0x204(r31)
    bl fn_8002AD30
    b lbl_8002F67C
lbl_8002F5EC:
    lwz r6, 0x1e8(r31)
    cmpwi r6, 0x0
    beq lbl_8002F634
    lwz r3, 0x164(r31)
    addi r0, r1, 0x18
    mr r5, r30
    li r4, 0x2
    stw r3, 0x8(r1)
    li r3, 0x0
    lwz r7, 0x98(r31)
    stw r7, 0xc(r1)
    stw r0, 0x10(r1)
    stw r29, 0x14(r1)
    lwz r7, 0x1f4(r31)
    lwz r8, 0x174(r31)
    lha r9, 0x184(r31)
    lwz r10, 0x200(r31)
    bl fn_8002AD30
lbl_8002F634:
    lwz r6, 0x1ec(r31)
    cmpwi r6, 0x0
    beq lbl_8002F67C
    lwz r3, 0x164(r31)
    addi r0, r1, 0x18
    mr r5, r30
    li r4, 0x4
    stw r3, 0x8(r1)
    li r3, 0x0
    lwz r7, 0x98(r31)
    stw r7, 0xc(r1)
    stw r0, 0x10(r1)
    stw r29, 0x14(r1)
    lwz r7, 0x1f8(r31)
    lwz r8, 0x174(r31)
    lha r9, 0x184(r31)
    lwz r10, 0x204(r31)
    bl fn_8002AD30
lbl_8002F67C:
    lha r0, 0x40e(r31)
    cmpwi r0, 0x2
    bne lbl_8002F71C
    lwz r6, 0x4a4(r31)
    cmpwi r6, 0x0
    beq lbl_8002F6D0
    lwz r4, 0x420(r31)
    addi r0, r1, 0x18
    li r3, 0x1
    li r5, 0x0
    stw r4, 0x8(r1)
    li r4, 0x3
    lwz r7, 0x98(r31)
    stw r7, 0xc(r1)
    stw r0, 0x10(r1)
    stw r29, 0x14(r1)
    lwz r7, 0x4b0(r31)
    lwz r8, 0x430(r31)
    lha r9, 0x440(r31)
    lwz r10, 0x4bc(r31)
    bl fn_8002AD30
lbl_8002F6D0:
    lwz r6, 0x4a8(r31)
    cmpwi r6, 0x0
    beq lbl_8002F7AC
    lwz r4, 0x420(r31)
    addi r0, r1, 0x18
    li r3, 0x1
    li r5, 0x0
    stw r4, 0x8(r1)
    li r4, 0x5
    lwz r7, 0x98(r31)
    stw r7, 0xc(r1)
    stw r0, 0x10(r1)
    stw r29, 0x14(r1)
    lwz r7, 0x4b4(r31)
    lwz r8, 0x430(r31)
    lha r9, 0x440(r31)
    lwz r10, 0x4c0(r31)
    bl fn_8002AD30
    b lbl_8002F7AC
lbl_8002F71C:
    lwz r6, 0x4a4(r31)
    cmpwi r6, 0x0
    beq lbl_8002F764
    lwz r3, 0x420(r31)
    addi r0, r1, 0x18
    mr r5, r30
    li r4, 0x3
    stw r3, 0x8(r1)
    li r3, 0x1
    lwz r7, 0x98(r31)
    stw r7, 0xc(r1)
    stw r0, 0x10(r1)
    stw r29, 0x14(r1)
    lwz r7, 0x4b0(r31)
    lwz r8, 0x430(r31)
    lha r9, 0x440(r31)
    lwz r10, 0x4bc(r31)
    bl fn_8002AD30
lbl_8002F764:
    lwz r6, 0x4a8(r31)
    cmpwi r6, 0x0
    beq lbl_8002F7AC
    lwz r3, 0x420(r31)
    addi r0, r1, 0x18
    mr r5, r30
    li r4, 0x5
    stw r3, 0x8(r1)
    li r3, 0x1
    lwz r7, 0x98(r31)
    stw r7, 0xc(r1)
    stw r0, 0x10(r1)
    stw r29, 0x14(r1)
    lwz r7, 0x4b4(r31)
    lwz r8, 0x430(r31)
    lha r9, 0x440(r31)
    lwz r10, 0x4c0(r31)
    bl fn_8002AD30
lbl_8002F7AC:
    lis r3, lbl_802261D8@ha
    addi r8, r3, lbl_802261D8@l
    lwz r7, 0x2220(r8)
    lwz r6, 0x2228(r8)
    lwz r5, 0x2230(r8)
    lwz r4, 0x2224(r8)
    lwz r3, 0x222c(r8)
    lwz r0, 0x2234(r8)
    stw r7, 0x208(r8)
    stw r6, 0x20c(r8)
    stw r5, 0x210(r8)
    stw r4, 0x4c4(r8)
    stw r3, 0x4c8(r8)
    stw r0, 0x4cc(r8)
lbl_8002F7E4:
    lwz r0, 0x14(r31)
    cmpwi r0, 0x7
    beq lbl_8002F834
    bge lbl_8002F800
    cmpwi r0, 0x6
    bge lbl_8002F810
    b lbl_8002F910
lbl_8002F800:
    cmpwi r0, 0x12
    beq lbl_8002F898
    blt lbl_8002F910
    b lbl_8002F910
lbl_8002F810:
    lwz r3, 0x2220(r31)
    lwz r0, 0x124(r3)
    ori r0, r0, 0x2
    stw r0, 0x124(r3)
    lwz r3, 0x2224(r31)
    lwz r0, 0x124(r3)
    ori r0, r0, 0x2
    stw r0, 0x124(r3)
    b lbl_8002F910
lbl_8002F834:
    lwz r3, 0x2220(r31)
    lwz r0, 0x124(r3)
    ori r0, r0, 0x2
    stw r0, 0x124(r3)
    lwz r3, 0x2224(r31)
    lwz r0, 0x124(r3)
    ori r0, r0, 0x2
    stw r0, 0x124(r3)
    lwz r3, 0x2228(r31)
    lwz r0, 0x124(r3)
    ori r0, r0, 0x2
    stw r0, 0x124(r3)
    lwz r3, 0x222c(r31)
    lwz r0, 0x124(r3)
    ori r0, r0, 0x2
    stw r0, 0x124(r3)
    lwz r3, 0x2230(r31)
    lwz r0, 0x124(r3)
    ori r0, r0, 0x2
    stw r0, 0x124(r3)
    lwz r3, 0x2234(r31)
    lwz r0, 0x124(r3)
    ori r0, r0, 0x2
    stw r0, 0x124(r3)
    b lbl_8002F910
lbl_8002F898:
    lwz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_8002F8C4
    lwz r3, 0x2220(r31)
    lwz r0, 0x124(r3)
    ori r0, r0, 0x2
    stw r0, 0x124(r3)
    lwz r3, 0x2224(r31)
    lwz r0, 0x124(r3)
    ori r0, r0, 0x2
    stw r0, 0x124(r3)
lbl_8002F8C4:
    lwz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_8002F910
    lwz r3, 0x2220(r31)
    lwz r0, 0x124(r3)
    ori r0, r0, 0x2
    stw r0, 0x124(r3)
    lwz r3, 0x2224(r31)
    lwz r0, 0x124(r3)
    ori r0, r0, 0x2
    stw r0, 0x124(r3)
    lwz r3, 0x2228(r31)
    lwz r0, 0x124(r3)
    ori r0, r0, 0x2
    stw r0, 0x124(r3)
    lwz r3, 0x2230(r31)
    lwz r0, 0x124(r3)
    ori r0, r0, 0x2
    stw r0, 0x124(r3)
lbl_8002F910:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8002F92C() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    li r5, -0x1
    stw r0, 0x54(r1)
    stmw r16, 0x10(r1)
    addi r31, r4, lbl_802261D8@l
    li r4, 0x0
    mr r16, r3
    li r30, -0x1
    li r29, -0x1
    li r28, -0x1
    li r27, -0x1
    li r26, -0x1
    li r25, -0x1
    li r24, -0x1
    li r23, -0x1
    li r22, -0x1
    li r21, -0x1
    li r20, -0x1
    li r19, -0x1
    lwz r0, 0x8(r31)
    stw r5, 0xc(r1)
    rlwinm. r0, r0, 0, 2, 2
    stw r4, 0x8(r1)
    beq lbl_8002F998
    bl fn_8005949C
lbl_8002F998:
    lwz r0, 0x14(r31)
    cmplwi r0, 0x1c
    bgt lbl_800301B8
    lis r3, jumptable_802081AC@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_802081AC@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    mr r3, r16
    addi r4, r1, 0xc
    addi r5, r1, 0x8
    bl fn_80059988
    lwz r0, 0x8(r1)
    cmpwi r0, 0x0
    beq lbl_8002FADC
    lwz r6, 0x1e4(r31)
    li r8, 0x0
    lwz r4, 0x1f0(r31)
    li r7, 0x1
    lwz r0, 0x1fc(r31)
    extsh r5, r6
    extsh r3, r4
    stw r8, 0x3fc(r31)
    lwz r26, 0x1e8(r31)
    mr r30, r5
    stw r7, 0x6b8(r31)
    mr r29, r3
    lwz r25, 0x1f4(r31)
    addi r3, r31, 0x14c
    sth r6, 0x156(r31)
    lwz r22, 0x1ec(r31)
    sth r4, 0x158(r31)
    lwz r21, 0x1f8(r31)
    stw r0, 0x160(r31)
    stw r8, 0x1e0(r31)
    bl fn_800E0C10
    lwz r7, 0x4a0(r31)
    li r0, 0x0
    lwz r5, 0x4ac(r31)
    lwz r4, 0x4b8(r31)
    extsh r6, r7
    stw r3, 0x214(r31)
    extsh r3, r5
    lwz r24, 0x4a4(r31)
    mr r28, r6
    sth r7, 0x412(r31)
    mr r27, r3
    lwz r23, 0x4b0(r31)
    addi r3, r31, 0x408
    sth r5, 0x414(r31)
    lwz r20, 0x4a8(r31)
    stw r4, 0x41c(r31)
    lwz r19, 0x4b4(r31)
    stw r0, 0x49c(r31)
    bl fn_800E0C10
    cmpwi r26, 0x0
    stw r3, 0x4d0(r31)
    bne lbl_8002FA90
    lwz r3, 0x1e0(r31)
    addi r0, r3, 0x1
    stw r0, 0x1e0(r31)
lbl_8002FA90:
    cmpwi r22, 0x0
    bne lbl_8002FAA4
    lwz r3, 0x1e0(r31)
    addi r0, r3, 0x1
    stw r0, 0x1e0(r31)
lbl_8002FAA4:
    cmpwi r24, 0x0
    bne lbl_8002FAB8
    lwz r3, 0x49c(r31)
    addi r0, r3, 0x1
    stw r0, 0x49c(r31)
lbl_8002FAB8:
    cmpwi r20, 0x0
    bne lbl_8002FACC
    lwz r3, 0x49c(r31)
    addi r0, r3, 0x1
    stw r0, 0x49c(r31)
lbl_8002FACC:
    lwz r0, 0x8(r31)
    oris r0, r0, 0x4000
    stw r0, 0x8(r31)
    b lbl_80030220
lbl_8002FADC:
    lha r30, 0x156(r31)
    lha r29, 0x158(r31)
    lha r28, 0x412(r31)
    lha r27, 0x414(r31)
    lha r26, 0x6ce(r31)
    lha r25, 0x6d0(r31)
    lha r24, 0x98a(r31)
    lha r23, 0x98c(r31)
    b lbl_80030220
    lwz r5, 0x84(r31)
    lwz r4, 0x7c(r31)
    lha r0, 0x152(r31)
    divw r3, r5, r4
    cmpwi r0, 0x2
    mullw r0, r3, r4
    subf r4, r0, r5
    bne lbl_8002FB30
    mulli r3, r4, 0x14
    addi r17, r31, 0x14c
    addi r18, r3, 0x218
    add r18, r31, r18
lbl_8002FB30:
    lha r0, 0x40e(r31)
    cmpwi r0, 0x2
    bne lbl_8002FB4C
    mulli r3, r4, 0x14
    addi r17, r31, 0x408
    addi r18, r3, 0x4d4
    add r18, r31, r18
lbl_8002FB4C:
    lha r0, 0x6(r18)
    mr r3, r17
    stw r0, 0xe8(r31)
    lha r0, 0x8(r18)
    stw r0, 0xec(r31)
    lha r0, 0xa(r18)
    stw r0, 0xf0(r31)
    lha r4, 0x6(r18)
    bl fn_8004D05C
    stw r3, 0xf4(r31)
    mr r3, r17
    lha r4, 0x8(r18)
    bl fn_8004D05C
    stw r3, 0xf8(r31)
    mr r3, r17
    lha r4, 0xa(r18)
    bl fn_8004D05C
    stw r3, 0xfc(r31)
    lha r3, 0x6(r18)
    bl fn_8005D2F4
    stw r3, 0x100(r31)
    lha r3, 0x8(r18)
    bl fn_8005D2F4
    stw r3, 0x104(r31)
    lha r3, 0xa(r18)
    bl fn_8005D2F4
    stw r3, 0x108(r31)
    mr r3, r16
    bl fn_80030B94
    lha r0, 0x152(r31)
    li r4, 0x0
    li r3, 0x1
    stw r4, 0x3fc(r31)
    cmpwi r0, 0x2
    stw r3, 0x6b8(r31)
    bne lbl_8002FC18
    lwz r6, 0x1e4(r31)
    lwz r4, 0x1f0(r31)
    lwz r0, 0x1fc(r31)
    extsh r5, r6
    extsh r3, r4
    sth r6, 0x156(r31)
    lwz r26, 0x1e8(r31)
    mr r30, r5
    sth r4, 0x158(r31)
    mr r29, r3
    lwz r25, 0x1f4(r31)
    stw r0, 0x160(r31)
    lwz r22, 0x1ec(r31)
    lwz r21, 0x1f8(r31)
    b lbl_8002FC90
lbl_8002FC18:
    lwz r10, 0xe8(r31)
    lwz r9, 0xf4(r31)
    lwz r8, 0x100(r31)
    mr r30, r10
    lwz r7, 0xec(r31)
    mr r29, r9
    lwz r6, 0xf8(r31)
    lwz r4, 0xf0(r31)
    mr r26, r7
    lwz r3, 0xfc(r31)
    mr r25, r6
    lwz r5, 0x104(r31)
    mr r22, r4
    lwz r0, 0x108(r31)
    mr r21, r3
    stw r10, 0x1e4(r31)
    stw r9, 0x1f0(r31)
    stw r8, 0x1fc(r31)
    stw r7, 0x1e8(r31)
    stw r6, 0x1f4(r31)
    stw r5, 0x200(r31)
    stw r4, 0x1ec(r31)
    stw r3, 0x1f8(r31)
    stw r0, 0x204(r31)
    stw r10, 0x48(r31)
    sth r10, 0x156(r31)
    stw r9, 0x4c(r31)
    sth r9, 0x158(r31)
    stw r8, 0x58(r31)
    stw r8, 0x160(r31)
lbl_8002FC90:
    li r0, 0x0
    addi r3, r31, 0x14c
    stw r0, 0x1e0(r31)
    bl fn_800E0C10
    lha r0, 0x40e(r31)
    stw r3, 0x214(r31)
    cmpwi r0, 0x2
    bne lbl_8002FCEC
    lwz r6, 0x4a0(r31)
    lwz r4, 0x4ac(r31)
    lwz r0, 0x4b8(r31)
    extsh r5, r6
    extsh r3, r4
    sth r6, 0x412(r31)
    lwz r24, 0x4a4(r31)
    mr r28, r5
    sth r4, 0x414(r31)
    mr r27, r3
    lwz r23, 0x4b0(r31)
    stw r0, 0x41c(r31)
    lwz r20, 0x4a8(r31)
    lwz r19, 0x4b4(r31)
    b lbl_8002FD64
lbl_8002FCEC:
    lwz r10, 0xe8(r31)
    lwz r9, 0xf4(r31)
    lwz r8, 0x100(r31)
    mr r28, r10
    lwz r7, 0xec(r31)
    mr r27, r9
    lwz r6, 0xf8(r31)
    lwz r4, 0xf0(r31)
    mr r24, r7
    lwz r3, 0xfc(r31)
    mr r23, r6
    lwz r5, 0x104(r31)
    mr r20, r4
    lwz r0, 0x108(r31)
    mr r19, r3
    stw r10, 0x4a0(r31)
    stw r9, 0x4ac(r31)
    stw r8, 0x4b8(r31)
    stw r7, 0x4a4(r31)
    stw r6, 0x4b0(r31)
    stw r5, 0x4bc(r31)
    stw r4, 0x4a8(r31)
    stw r3, 0x4b4(r31)
    stw r0, 0x4c0(r31)
    stw r10, 0x48(r31)
    sth r10, 0x412(r31)
    stw r9, 0x4c(r31)
    sth r9, 0x414(r31)
    stw r8, 0x58(r31)
    stw r8, 0x41c(r31)
lbl_8002FD64:
    li r0, 0x0
    addi r3, r31, 0x408
    stw r0, 0x49c(r31)
    bl fn_800E0C10
    cmpwi r26, 0x0
    stw r3, 0x4d0(r31)
    bne lbl_8002FD8C
    lwz r3, 0x1e0(r31)
    addi r0, r3, 0x1
    stw r0, 0x1e0(r31)
lbl_8002FD8C:
    cmpwi r22, 0x0
    bne lbl_8002FDA0
    lwz r3, 0x1e0(r31)
    addi r0, r3, 0x1
    stw r0, 0x1e0(r31)
lbl_8002FDA0:
    cmpwi r24, 0x0
    bne lbl_8002FDB4
    lwz r3, 0x49c(r31)
    addi r0, r3, 0x1
    stw r0, 0x49c(r31)
lbl_8002FDB4:
    cmpwi r20, 0x0
    bne lbl_8002FDC8
    lwz r3, 0x49c(r31)
    addi r0, r3, 0x1
    stw r0, 0x49c(r31)
lbl_8002FDC8:
    li r0, -0x1
    stw r0, 0xc(r1)
    b lbl_80030220
    lha r0, 0x152(r31)
    cmpwi r0, 0x2
    bne lbl_8002FDEC
    lha r30, 0x156(r31)
    lha r29, 0x158(r31)
    b lbl_8002FE00
lbl_8002FDEC:
    lha r0, 0x156(r31)
    cmpwi r0, -0x1
    beq lbl_8002FE00
    mr r30, r0
    lha r29, 0x158(r31)
lbl_8002FE00:
    lha r0, 0x40e(r31)
    cmpwi r0, 0x2
    bne lbl_8002FE18
    lha r28, 0x412(r31)
    lha r27, 0x414(r31)
    b lbl_8002FE2C
lbl_8002FE18:
    lha r0, 0x412(r31)
    cmpwi r0, -0x1
    beq lbl_8002FE2C
    mr r28, r0
    lha r27, 0x414(r31)
lbl_8002FE2C:
    lha r0, 0x6ca(r31)
    cmpwi r0, 0x2
    bne lbl_8002FE44
    lha r26, 0x6ce(r31)
    lha r25, 0x6d0(r31)
    b lbl_8002FE58
lbl_8002FE44:
    lha r0, 0x6ce(r31)
    cmpwi r0, -0x1
    beq lbl_8002FE58
    mr r26, r0
    lha r25, 0x6d0(r31)
lbl_8002FE58:
    lha r0, 0x986(r31)
    cmpwi r0, 0x2
    bne lbl_8002FE70
    lha r24, 0x98a(r31)
    lha r23, 0x98c(r31)
    b lbl_8002FE84
lbl_8002FE70:
    lha r0, 0x98a(r31)
    cmpwi r0, -0x1
    beq lbl_8002FE84
    mr r24, r0
    lha r23, 0x98c(r31)
lbl_8002FE84:
    li r0, 0x2
    stw r0, 0xc(r1)
    b lbl_80030220
    lha r0, 0x152(r31)
    li r4, 0x0
    li r3, 0x1
    stw r4, 0x3fc(r31)
    cmpwi r0, 0x2
    stw r3, 0x6b8(r31)
    bne lbl_8002FEB8
    lha r30, 0x156(r31)
    lha r29, 0x158(r31)
    b lbl_8002FED0
lbl_8002FEB8:
    li r0, 0x14
    stw r4, 0x4c(r31)
    li r30, 0x14
    li r29, 0x0
    stw r0, 0x48(r31)
    stw r4, 0x58(r31)
lbl_8002FED0:
    lha r0, 0x40e(r31)
    cmpwi r0, 0x2
    bne lbl_8002FEE8
    lha r28, 0x412(r31)
    lha r27, 0x414(r31)
    b lbl_8002FF04
lbl_8002FEE8:
    li r0, 0x0
    li r3, 0x14
    stw r3, 0x48(r31)
    li r28, 0x14
    li r27, 0x0
    stw r0, 0x4c(r31)
    stw r0, 0x58(r31)
lbl_8002FF04:
    li r0, 0x1
    stw r0, 0xc(r1)
    b lbl_80030220
    li r0, 0x1
    lha r30, 0x156(r31)
    stw r0, 0xc(r1)
    lha r29, 0x158(r31)
    lha r28, 0x412(r31)
    lha r27, 0x414(r31)
    b lbl_80030220
    lwz r7, 0x1e4(r31)
    addi r3, r31, 0x14c
    lwz r5, 0x1f0(r31)
    lwz r0, 0x1fc(r31)
    extsh r6, r7
    extsh r4, r5
    sth r7, 0x156(r31)
    lwz r26, 0x1e8(r31)
    mr r30, r6
    sth r5, 0x158(r31)
    mr r29, r4
    lwz r25, 0x1f4(r31)
    stw r0, 0x160(r31)
    lwz r22, 0x1ec(r31)
    lwz r21, 0x1f8(r31)
    bl fn_800E0C10
    lwz r6, 0x4a0(r31)
    lwz r4, 0x4ac(r31)
    lwz r0, 0x4b8(r31)
    extsh r5, r6
    stw r3, 0x214(r31)
    extsh r3, r4
    lwz r24, 0x4a4(r31)
    mr r28, r5
    sth r6, 0x412(r31)
    mr r27, r3
    lwz r23, 0x4b0(r31)
    addi r3, r31, 0x408
    sth r4, 0x414(r31)
    lwz r20, 0x4a8(r31)
    stw r0, 0x41c(r31)
    lwz r19, 0x4b4(r31)
    bl fn_800E0C10
    stw r3, 0x4d0(r31)
    b lbl_80030220
    lwz r7, 0x84(r31)
    li r8, 0x0
    lwz r6, 0x7c(r31)
    li r5, 0x1
    lwz r4, 0x98(r31)
    mr r3, r16
    divw r0, r7, r6
    stw r8, 0x3fc(r31)
    lha r30, 0x156(r31)
    stw r8, 0x6b8(r31)
    lha r29, 0x158(r31)
    stw r5, 0x974(r31)
    mullw r0, r0, r6
    stw r4, 0x978(r31)
    lha r28, 0x412(r31)
    lha r27, 0x414(r31)
    subf r0, r0, r7
    mulli r0, r0, 0x14
    add r6, r31, r0
    addi r7, r6, 0x218
    lha r0, 0x21e(r6)
    addi r6, r6, 0x4d4
    sth r0, 0x6ce(r31)
    sth r8, 0x6d0(r31)
    lwz r0, 0x10(r7)
    stw r0, 0x6d8(r31)
    stw r5, 0xc30(r31)
    stw r4, 0xc34(r31)
    lha r0, 0x6(r6)
    sth r0, 0x98a(r31)
    sth r8, 0x98c(r31)
    lwz r0, 0x10(r6)
    stw r0, 0x994(r31)
    bl fn_80030B94
    li r0, 0x2
    lha r26, 0x6ce(r31)
    stw r0, 0xc(r1)
    lha r25, 0x6d0(r31)
    lha r24, 0x98a(r31)
    lha r23, 0x98c(r31)
    b lbl_80030220
    lwz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_800301B8
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x3c(r3)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_800301B8
    lwz r3, 0x40(r3)
    li r4, 0x0
    subi r0, r3, 0x143
    cmplwi r0, 0x15
    bgt lbl_80030154
    lis r3, jumptable_80208154@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80208154@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r4, 0xb
    b lbl_80030154
    li r4, 0x12
    b lbl_80030154
    li r4, 0x2
    b lbl_80030154
    li r4, 0x25
    b lbl_80030154
    li r4, 0x6
    b lbl_80030154
    li r4, 0xd
    b lbl_80030154
    li r4, 0x1c
    b lbl_80030154
    li r4, 0x8
    b lbl_80030154
    li r4, 0x26
    b lbl_80030154
    li r4, 0x9
    b lbl_80030154
    li r4, 0x24
    b lbl_80030154
    li r4, 0x20
    b lbl_80030154
    li r4, 0x21
    b lbl_80030154
    li r4, 0x22
    b lbl_80030154
    li r4, 0x23
    b lbl_80030154
    li r4, 0x1f
    b lbl_80030154
    li r4, 0x1f
    b lbl_80030154
    li r4, 0x13
    b lbl_80030154
    li r4, 0x1e
    b lbl_80030154
    li r4, 0x22
    b lbl_80030154
    li r4, 0x23
    b lbl_80030154
    li r4, 0x27
lbl_80030154:
    lwz r0, 0x48(r31)
    cmpw r0, r4
    bne lbl_800301B8
    lwz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_800301B8
    lha r0, 0x152(r31)
    cmpwi r0, 0x2
    bne lbl_8003017C
    addi r17, r31, 0x14c
lbl_8003017C:
    lha r0, 0x40e(r31)
    cmpwi r0, 0x2
    bne lbl_8003018C
    addi r17, r31, 0x408
lbl_8003018C:
    lha r3, 0xa(r17)
    lha r0, 0x19a(r17)
    lha r4, 0xc(r17)
    cmpw r3, r0
    stw r0, 0x48(r31)
    bne lbl_800301B0
    addi r0, r4, 0x1
    clrlwi r0, r0, 31
    stw r0, 0x4c(r31)
lbl_800301B0:
    lwz r0, 0x1a4(r17)
    stw r0, 0x58(r31)
lbl_800301B8:
    lha r0, 0x152(r31)
    li r4, 0x0
    li r3, 0x1
    stw r4, 0x3fc(r31)
    cmpwi r0, 0x2
    stw r3, 0x6b8(r31)
    bne lbl_800301E0
    lha r30, 0x156(r31)
    lha r29, 0x158(r31)
    b lbl_800301F0
lbl_800301E0:
    mr r3, r16
    bl fn_80030B94
    lwz r30, 0x48(r31)
    lwz r29, 0x4c(r31)
lbl_800301F0:
    lha r0, 0x40e(r31)
    cmpwi r0, 0x2
    bne lbl_80030208
    lha r28, 0x412(r31)
    lha r27, 0x414(r31)
    b lbl_80030218
lbl_80030208:
    mr r3, r16
    bl fn_80030B94
    lwz r28, 0x48(r31)
    lwz r27, 0x4c(r31)
lbl_80030218:
    li r0, 0x1
    stw r0, 0xc(r1)
lbl_80030220:
    li r3, 0x0
    stw r30, 0x10c(r31)
    stw r28, 0x110(r31)
    stw r26, 0x114(r31)
    stw r24, 0x118(r31)
    stw r22, 0x11c(r31)
    stw r20, 0x120(r31)
    stw r29, 0x124(r31)
    stw r27, 0x128(r31)
    stw r25, 0x12c(r31)
    stw r23, 0x130(r31)
    stw r21, 0x134(r31)
    stw r19, 0x138(r31)
    stw r3, 0x13c(r31)
    lwz r0, 0x10c(r31)
    cmpwi r0, 0x0
    ble lbl_8003026C
    addi r0, r3, 0x1
    stw r0, 0x13c(r31)
lbl_8003026C:
    addi r4, r31, 0x4
    lwz r0, 0x110(r31)
    cmpwi r0, 0x0
    ble lbl_80030288
    lwz r3, 0x13c(r31)
    addi r0, r3, 0x1
    stw r0, 0x13c(r31)
lbl_80030288:
    lwz r0, 0x110(r4)
    addi r4, r4, 0x4
    cmpwi r0, 0x0
    ble lbl_800302A4
    lwz r3, 0x13c(r31)
    addi r0, r3, 0x1
    stw r0, 0x13c(r31)
lbl_800302A4:
    lwz r0, 0x110(r4)
    addi r4, r4, 0x4
    cmpwi r0, 0x0
    ble lbl_800302C0
    lwz r3, 0x13c(r31)
    addi r0, r3, 0x1
    stw r0, 0x13c(r31)
lbl_800302C0:
    lwz r0, 0x110(r4)
    addi r4, r4, 0x4
    cmpwi r0, 0x0
    ble lbl_800302DC
    lwz r3, 0x13c(r31)
    addi r0, r3, 0x1
    stw r0, 0x13c(r31)
lbl_800302DC:
    lwz r0, 0x110(r4)
    cmpwi r0, 0x0
    ble lbl_800302F4
    lwz r3, 0x13c(r31)
    addi r0, r3, 0x1
    stw r0, 0x13c(r31)
lbl_800302F4:
    lmw r16, 0x10(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_80030308() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    li r5, -0x1
    stw r0, 0xa4(r1)
    stmw r14, 0x58(r1)
    addi r31, r4, lbl_802261D8@l
    li r4, 0x0
    mr r15, r3
    li r30, -0x1
    li r29, -0x1
    li r28, -0x1
    li r27, -0x1
    li r26, -0x1
    li r25, -0x1
    li r24, -0x1
    li r23, -0x1
    li r22, -0x1
    li r21, -0x1
    li r20, -0x1
    li r19, -0x1
    li r18, -0x1
    li r17, -0x1
    li r14, -0x1
    li r16, 0x1
    lwz r0, 0x8(r31)
    stw r5, 0x44(r1)
    rlwinm. r0, r0, 0, 2, 2
    li r0, -0x1
    stw r4, 0x40(r1)
    stw r0, 0x50(r1)
    li r0, -0x1
    stw r0, 0x4c(r1)
    li r0, -0x1
    stw r0, 0x48(r1)
    beq lbl_8003039C
    bl fn_8005949C
lbl_8003039C:
    lwz r3, 0x14(r31)
    subi r0, r3, 0x3
    cmplwi r0, 0x19
    bgt lbl_80030A98
    lis r3, jumptable_80208220@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80208220@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    mr r3, r15
    addi r4, r1, 0x44
    addi r5, r1, 0x40
    bl fn_80059988
    lwz r0, 0x40(r1)
    mr r16, r3
    cmpwi r0, 0x0
    beq lbl_8003050C
    lwz r0, 0x1fc(r31)
    li r8, 0x0
    lwz r6, 0x1e4(r31)
    li r7, 0x1
    mr r20, r0
    stw r0, 0x160(r31)
    lwz r0, 0x1f8(r31)
    extsh r5, r6
    lwz r4, 0x1f0(r31)
    mr r30, r5
    stw r0, 0x50(r1)
    lwz r0, 0x204(r31)
    extsh r3, r4
    mr r29, r3
    stw r8, 0x3fc(r31)
    lwz r26, 0x1e8(r31)
    addi r3, r31, 0x14c
    stw r7, 0x6b8(r31)
    lwz r25, 0x1f4(r31)
    sth r6, 0x156(r31)
    lwz r18, 0x200(r31)
    sth r4, 0x158(r31)
    lwz r22, 0x1ec(r31)
    stw r8, 0x1e0(r31)
    stw r0, 0x48(r1)
    bl fn_800E0C10
    li r0, 0x0
    lwz r7, 0x4a0(r31)
    lwz r4, 0x4b8(r31)
    lwz r5, 0x4ac(r31)
    extsh r6, r7
    stw r0, 0x49c(r31)
    mr r28, r6
    lwz r0, 0x4b4(r31)
    mr r19, r4
    stw r3, 0x214(r31)
    extsh r3, r5
    mr r27, r3
    lwz r24, 0x4a4(r31)
    sth r7, 0x412(r31)
    addi r3, r31, 0x408
    lwz r23, 0x4b0(r31)
    sth r5, 0x414(r31)
    lwz r17, 0x4bc(r31)
    stw r4, 0x41c(r31)
    lwz r21, 0x4a8(r31)
    stw r0, 0x4c(r1)
    lwz r14, 0x4c0(r31)
    bl fn_800E0C10
    cmpwi r26, 0x0
    stw r3, 0x4d0(r31)
    bne lbl_800304C0
    lwz r3, 0x1e0(r31)
    addi r0, r3, 0x1
    stw r0, 0x1e0(r31)
lbl_800304C0:
    cmpwi r22, 0x0
    bne lbl_800304D4
    lwz r3, 0x1e0(r31)
    addi r0, r3, 0x1
    stw r0, 0x1e0(r31)
lbl_800304D4:
    cmpwi r24, 0x0
    bne lbl_800304E8
    lwz r3, 0x49c(r31)
    addi r0, r3, 0x1
    stw r0, 0x49c(r31)
lbl_800304E8:
    cmpwi r21, 0x0
    bne lbl_800304FC
    lwz r3, 0x49c(r31)
    addi r0, r3, 0x1
    stw r0, 0x49c(r31)
lbl_800304FC:
    lwz r0, 0x8(r31)
    oris r0, r0, 0x4000
    stw r0, 0x8(r31)
    b lbl_80030B10
lbl_8003050C:
    lha r30, 0x156(r31)
    lha r29, 0x158(r31)
    lwz r20, 0x160(r31)
    lha r28, 0x412(r31)
    lha r27, 0x414(r31)
    lwz r19, 0x41c(r31)
    lha r26, 0x6ce(r31)
    lha r25, 0x6d0(r31)
    lwz r18, 0x6d8(r31)
    lha r24, 0x98a(r31)
    lha r23, 0x98c(r31)
    lwz r17, 0x994(r31)
    b lbl_80030B10
    lha r0, 0x152(r31)
    li r4, 0x0
    li r3, 0x1
    stw r4, 0x3fc(r31)
    cmpwi r0, 0x2
    stw r3, 0x6b8(r31)
    bne lbl_800305AC
    lwz r0, 0x1fc(r31)
    lwz r6, 0x1e4(r31)
    mr r20, r0
    stw r0, 0x160(r31)
    lwz r0, 0x1f8(r31)
    extsh r5, r6
    lwz r4, 0x1f0(r31)
    mr r30, r5
    stw r0, 0x50(r1)
    lwz r0, 0x204(r31)
    extsh r3, r4
    sth r6, 0x156(r31)
    mr r29, r3
    lwz r26, 0x1e8(r31)
    sth r4, 0x158(r31)
    lwz r25, 0x1f4(r31)
    lwz r18, 0x200(r31)
    lwz r22, 0x1ec(r31)
    stw r0, 0x48(r1)
    b lbl_80030630
lbl_800305AC:
    lwz r10, 0xe8(r31)
    lwz r9, 0xf4(r31)
    lwz r8, 0x100(r31)
    mr r30, r10
    lwz r7, 0xec(r31)
    mr r29, r9
    lwz r6, 0xf8(r31)
    mr r20, r8
    lwz r5, 0x104(r31)
    mr r26, r7
    lwz r4, 0xf0(r31)
    mr r25, r6
    lwz r3, 0xfc(r31)
    mr r18, r5
    lwz r0, 0x108(r31)
    mr r22, r4
    stw r10, 0x1e4(r31)
    stw r3, 0x50(r1)
    stw r0, 0x48(r1)
    stw r9, 0x1f0(r31)
    stw r8, 0x1fc(r31)
    stw r7, 0x1e8(r31)
    stw r6, 0x1f4(r31)
    stw r5, 0x200(r31)
    stw r4, 0x1ec(r31)
    stw r3, 0x1f8(r31)
    stw r0, 0x204(r31)
    stw r10, 0x48(r31)
    sth r10, 0x156(r31)
    stw r9, 0x4c(r31)
    sth r9, 0x158(r31)
    stw r8, 0x58(r31)
    stw r8, 0x160(r31)
lbl_80030630:
    li r0, 0x0
    addi r3, r31, 0x14c
    stw r0, 0x1e0(r31)
    bl fn_800E0C10
    lha r0, 0x40e(r31)
    stw r3, 0x214(r31)
    cmpwi r0, 0x2
    bne lbl_8003069C
    lwz r0, 0x4b8(r31)
    lwz r6, 0x4a0(r31)
    lwz r4, 0x4ac(r31)
    mr r19, r0
    stw r0, 0x41c(r31)
    extsh r5, r6
    lwz r0, 0x4b4(r31)
    extsh r3, r4
    sth r6, 0x412(r31)
    mr r28, r5
    lwz r24, 0x4a4(r31)
    mr r27, r3
    sth r4, 0x414(r31)
    lwz r23, 0x4b0(r31)
    lwz r17, 0x4bc(r31)
    lwz r21, 0x4a8(r31)
    stw r0, 0x4c(r1)
    lwz r14, 0x4c0(r31)
    b lbl_80030720
lbl_8003069C:
    lwz r10, 0xe8(r31)
    lwz r9, 0xf4(r31)
    lwz r8, 0x100(r31)
    mr r28, r10
    lwz r7, 0xec(r31)
    mr r27, r9
    lwz r6, 0xf8(r31)
    mr r19, r8
    lwz r5, 0x104(r31)
    mr r24, r7
    lwz r4, 0xf0(r31)
    mr r23, r6
    lwz r3, 0xfc(r31)
    mr r17, r5
    lwz r0, 0x108(r31)
    mr r21, r4
    stw r10, 0x4a0(r31)
    mr r14, r0
    stw r3, 0x4c(r1)
    stw r9, 0x4ac(r31)
    stw r8, 0x4b8(r31)
    stw r7, 0x4a4(r31)
    stw r6, 0x4b0(r31)
    stw r5, 0x4bc(r31)
    stw r4, 0x4a8(r31)
    stw r3, 0x4b4(r31)
    stw r0, 0x4c0(r31)
    stw r10, 0x48(r31)
    sth r10, 0x412(r31)
    stw r9, 0x4c(r31)
    sth r9, 0x414(r31)
    stw r8, 0x58(r31)
    stw r8, 0x41c(r31)
lbl_80030720:
    li r0, 0x0
    addi r3, r31, 0x408
    stw r0, 0x49c(r31)
    bl fn_800E0C10
    cmpwi r26, 0x0
    stw r3, 0x4d0(r31)
    bne lbl_80030748
    lwz r3, 0x1e0(r31)
    addi r0, r3, 0x1
    stw r0, 0x1e0(r31)
lbl_80030748:
    cmpwi r22, 0x0
    bne lbl_8003075C
    lwz r3, 0x1e0(r31)
    addi r0, r3, 0x1
    stw r0, 0x1e0(r31)
lbl_8003075C:
    cmpwi r24, 0x0
    bne lbl_80030770
    lwz r3, 0x49c(r31)
    addi r0, r3, 0x1
    stw r0, 0x49c(r31)
lbl_80030770:
    cmpwi r21, 0x0
    bne lbl_80030784
    lwz r3, 0x49c(r31)
    addi r0, r3, 0x1
    stw r0, 0x49c(r31)
lbl_80030784:
    li r0, 0x3
    li r16, 0x4
    stw r0, 0x44(r1)
    b lbl_80030B10
    lha r0, 0x152(r31)
    cmpwi r0, 0x2
    bne lbl_800307B0
    lha r30, 0x156(r31)
    lha r29, 0x158(r31)
    lwz r20, 0x160(r31)
    b lbl_800307C8
lbl_800307B0:
    lha r0, 0x156(r31)
    cmpwi r0, -0x1
    beq lbl_800307C8
    lha r29, 0x158(r31)
    mr r30, r0
    lwz r20, 0x160(r31)
lbl_800307C8:
    lha r0, 0x40e(r31)
    cmpwi r0, 0x2
    bne lbl_800307E4
    lha r28, 0x412(r31)
    lha r27, 0x414(r31)
    lwz r19, 0x41c(r31)
    b lbl_800307FC
lbl_800307E4:
    lha r0, 0x412(r31)
    cmpwi r0, -0x1
    beq lbl_800307FC
    lha r27, 0x414(r31)
    mr r28, r0
    lwz r19, 0x41c(r31)
lbl_800307FC:
    lha r0, 0x6ca(r31)
    cmpwi r0, 0x2
    bne lbl_80030818
    lha r26, 0x6ce(r31)
    lha r25, 0x6d0(r31)
    lwz r18, 0x6d8(r31)
    b lbl_80030830
lbl_80030818:
    lha r0, 0x6ce(r31)
    cmpwi r0, -0x1
    beq lbl_80030830
    lha r25, 0x6d0(r31)
    mr r26, r0
    lwz r18, 0x6d8(r31)
lbl_80030830:
    lha r0, 0x986(r31)
    cmpwi r0, 0x2
    bne lbl_8003084C
    lha r24, 0x98a(r31)
    lha r23, 0x98c(r31)
    lwz r17, 0x994(r31)
    b lbl_80030864
lbl_8003084C:
    lha r0, 0x98a(r31)
    cmpwi r0, -0x1
    beq lbl_80030864
    lha r23, 0x98c(r31)
    mr r24, r0
    lwz r17, 0x994(r31)
lbl_80030864:
    li r0, 0x2
    stw r0, 0x44(r1)
    b lbl_80030B10
    lha r0, 0x152(r31)
    li r4, 0x0
    li r3, 0x1
    stw r4, 0x3fc(r31)
    cmpwi r0, 0x2
    stw r3, 0x6b8(r31)
    bne lbl_8003089C
    lha r30, 0x156(r31)
    lha r29, 0x158(r31)
    lwz r20, 0x160(r31)
    b lbl_800308B8
lbl_8003089C:
    li r0, 0x14
    stw r4, 0x4c(r31)
    li r30, 0x14
    li r29, 0x0
    stw r0, 0x48(r31)
    li r20, 0x0
    stw r4, 0x58(r31)
lbl_800308B8:
    lha r0, 0x40e(r31)
    cmpwi r0, 0x2
    bne lbl_800308D4
    lha r28, 0x412(r31)
    lha r27, 0x414(r31)
    lwz r19, 0x41c(r31)
    b lbl_800308F4
lbl_800308D4:
    li r0, 0x0
    li r3, 0x14
    stw r3, 0x48(r31)
    li r28, 0x14
    li r27, 0x0
    li r19, 0x0
    stw r0, 0x4c(r31)
    stw r0, 0x58(r31)
lbl_800308F4:
    li r0, 0x1
    li r16, 0x2
    stw r0, 0x44(r1)
    b lbl_80030B10
    li r0, 0x1
    lha r30, 0x156(r31)
    stw r0, 0x44(r1)
    lha r29, 0x158(r31)
    lwz r20, 0x160(r31)
    lha r28, 0x412(r31)
    lha r27, 0x414(r31)
    lwz r19, 0x41c(r31)
    b lbl_80030B10
    lwz r0, 0x1fc(r31)
    addi r3, r31, 0x14c
    lwz r7, 0x1e4(r31)
    mr r20, r0
    stw r0, 0x160(r31)
    lwz r0, 0x1f8(r31)
    extsh r6, r7
    lwz r5, 0x1f0(r31)
    mr r30, r6
    stw r0, 0x50(r1)
    lwz r0, 0x204(r31)
    extsh r4, r5
    sth r7, 0x156(r31)
    mr r29, r4
    lwz r26, 0x1e8(r31)
    sth r5, 0x158(r31)
    lwz r25, 0x1f4(r31)
    lwz r18, 0x200(r31)
    lwz r22, 0x1ec(r31)
    stw r0, 0x48(r1)
    bl fn_800E0C10
    lwz r0, 0x4b8(r31)
    lwz r6, 0x4a0(r31)
    lwz r4, 0x4ac(r31)
    mr r19, r0
    stw r0, 0x41c(r31)
    extsh r5, r6
    lwz r0, 0x4b4(r31)
    mr r28, r5
    stw r3, 0x214(r31)
    extsh r3, r4
    mr r27, r3
    lwz r24, 0x4a4(r31)
    sth r6, 0x412(r31)
    addi r3, r31, 0x408
    lwz r23, 0x4b0(r31)
    sth r4, 0x414(r31)
    lwz r17, 0x4bc(r31)
    lwz r21, 0x4a8(r31)
    stw r0, 0x4c(r1)
    lwz r14, 0x4c0(r31)
    bl fn_800E0C10
    li r0, 0x3
    stw r3, 0x4d0(r31)
    li r16, 0x4
    stw r0, 0x44(r1)
    b lbl_80030B10
    lwz r7, 0x84(r31)
    li r8, 0x0
    lwz r6, 0x7c(r31)
    li r5, 0x1
    lwz r4, 0x98(r31)
    mr r3, r15
    divw r0, r7, r6
    stw r8, 0x3fc(r31)
    lha r30, 0x156(r31)
    stw r8, 0x6b8(r31)
    lha r29, 0x158(r31)
    stw r5, 0x974(r31)
    mullw r0, r0, r6
    stw r4, 0x978(r31)
    lwz r20, 0x160(r31)
    lha r28, 0x412(r31)
    lha r27, 0x414(r31)
    lwz r19, 0x41c(r31)
    subf r0, r0, r7
    mulli r0, r0, 0x14
    add r6, r31, r0
    addi r7, r6, 0x218
    lha r0, 0x21e(r6)
    addi r6, r6, 0x4d4
    sth r0, 0x6ce(r31)
    sth r8, 0x6d0(r31)
    lwz r0, 0x10(r7)
    stw r0, 0x6d8(r31)
    stw r5, 0xc30(r31)
    stw r4, 0xc34(r31)
    lha r0, 0x6(r6)
    sth r0, 0x98a(r31)
    sth r8, 0x98c(r31)
    lwz r0, 0x10(r6)
    stw r0, 0x994(r31)
    bl fn_80030B94
    li r0, 0x2
    lha r26, 0x6ce(r31)
    stw r0, 0x44(r1)
    lha r25, 0x6d0(r31)
    lwz r18, 0x6d8(r31)
    lha r24, 0x98a(r31)
    lha r23, 0x98c(r31)
    lwz r17, 0x994(r31)
    b lbl_80030B10
lbl_80030A98:
    lha r0, 0x152(r31)
    li r4, 0x0
    li r3, 0x1
    stw r4, 0x3fc(r31)
    cmpwi r0, 0x2
    stw r3, 0x6b8(r31)
    bne lbl_80030AC4
    lha r30, 0x156(r31)
    lha r29, 0x158(r31)
    lwz r20, 0x160(r31)
    b lbl_80030AD8
lbl_80030AC4:
    mr r3, r15
    bl fn_80030B94
    lwz r30, 0x48(r31)
    lwz r29, 0x4c(r31)
    lwz r20, 0x58(r31)
lbl_80030AD8:
    lha r0, 0x40e(r31)
    cmpwi r0, 0x2
    bne lbl_80030AF4
    lha r28, 0x412(r31)
    lha r27, 0x414(r31)
    lwz r19, 0x41c(r31)
    b lbl_80030B08
lbl_80030AF4:
    mr r3, r15
    bl fn_80030B94
    lwz r28, 0x48(r31)
    lwz r27, 0x4c(r31)
    lwz r19, 0x58(r31)
lbl_80030B08:
    li r0, 0x1
    stw r0, 0x44(r1)
lbl_80030B10:
    stw r25, 0x8(r1)
    li r3, 0x2
    lwz r0, 0x50(r1)
    mr r4, r30
    stw r18, 0xc(r1)
    mr r5, r29
    mr r6, r20
    mr r7, r28
    stw r24, 0x10(r1)
    mr r8, r27
    mr r9, r19
    mr r10, r26
    stw r23, 0x14(r1)
    stw r17, 0x18(r1)
    stw r22, 0x1c(r1)
    stw r0, 0x20(r1)
    lwz r0, 0x48(r1)
    stw r0, 0x24(r1)
    lwz r0, 0x4c(r1)
    stw r21, 0x28(r1)
    stw r0, 0x2c(r1)
    stw r14, 0x30(r1)
    stw r16, 0x34(r1)
    lwz r0, 0x44(r1)
    stw r0, 0x38(r1)
    stw r3, 0x3c(r1)
    lwz r3, 0x80(r31)
    bl fn_80031120
    lmw r14, 0x58(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_80030B94() {
    nofralloc
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r4, 0x14(r3)
    subi r0, r4, 0x3
    cmplwi r0, 0x18
    bgt lbl_80030D80
    lis r4, jumptable_80208288@ha
    slwi r0, r0, 2
    addi r4, r4, jumptable_80208288@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    blr
    lha r0, 0x152(r3)
    cmpwi r0, 0x2
    bne lbl_80030BD8
    addi r7, r3, 0x14c
lbl_80030BD8:
    lha r0, 0x40e(r3)
    cmpwi r0, 0x2
    bne lbl_80030BE8
    addi r7, r3, 0x408
lbl_80030BE8:
    li r0, 0x3
    mr r6, r3
    mtctr r0
lbl_80030BF4:
    lwz r9, 0xe8(r6)
    addi r5, r6, 0xf4
    lwz r3, 0x98(r7)
    li r10, 0x0
    lwz r8, 0xa4(r7)
    li r0, 0x0
    cmpw r9, r3
    bne lbl_80030C24
    addi r0, r8, 0x1
    clrlwi r0, r0, 31
    stw r0, 0xf4(r6)
    b lbl_80030C94
lbl_80030C24:
    cmpwi r10, 0x2
    bne lbl_80030C30
    stw r0, 0x0(r5)
lbl_80030C30:
    addi r4, r7, 0x4
    li r10, 0x1
    lwz r3, 0x9c(r7)
    lwz r8, 0xa8(r7)
    cmpw r9, r3
    bne lbl_80030C58
    addi r0, r8, 0x1
    clrlwi r0, r0, 31
    stw r0, 0xf4(r6)
    b lbl_80030C94
lbl_80030C58:
    cmpwi r10, 0x2
    bne lbl_80030C64
    stw r0, 0x0(r5)
lbl_80030C64:
    lwz r3, 0x9c(r4)
    li r10, 0x2
    lwz r8, 0xa8(r4)
    cmpw r9, r3
    bne lbl_80030C88
    addi r0, r8, 0x1
    clrlwi r0, r0, 31
    stw r0, 0xf4(r6)
    b lbl_80030C94
lbl_80030C88:
    cmpwi r10, 0x2
    bne lbl_80030C94
    stw r0, 0x0(r5)
lbl_80030C94:
    addi r6, r6, 0x4
    bdnz lbl_80030BF4
    blr
    li r9, 0x2
    addi r7, r3, 0x578
lbl_80030CA8:
    li r0, 0x2
    mr r4, r3
    addi r5, r7, 0x156
    addi r6, r7, 0x158
    mtctr r0
lbl_80030CBC:
    lha r0, 0x152(r4)
    li r10, -0x1
    li r8, -0x1
    cmpwi r0, 0x2
    bne lbl_80030CD8
    lha r10, 0x156(r4)
    lha r8, 0x158(r4)
lbl_80030CD8:
    cmpwi r10, 0x11
    lha r0, 0x0(r5)
    lha r11, 0x0(r6)
    beq lbl_80030D0C
    bge lbl_80030CF8
    cmpwi r10, 0xf
    beq lbl_80030D04
    b lbl_80030D18
lbl_80030CF8:
    cmpwi r10, 0x29
    beq lbl_80030D14
    b lbl_80030D18
lbl_80030D04:
    li r10, 0xe
    b lbl_80030D18
lbl_80030D0C:
    li r10, 0x10
    b lbl_80030D18
lbl_80030D14:
    li r10, 0x23
lbl_80030D18:
    cmpwi r0, 0x11
    beq lbl_80030D44
    bge lbl_80030D30
    cmpwi r0, 0xf
    beq lbl_80030D3C
    b lbl_80030D50
lbl_80030D30:
    cmpwi r0, 0x29
    beq lbl_80030D4C
    b lbl_80030D50
lbl_80030D3C:
    li r0, 0xe
    b lbl_80030D50
lbl_80030D44:
    li r0, 0x10
    b lbl_80030D50
lbl_80030D4C:
    li r0, 0x23
lbl_80030D50:
    cmpw r0, r10
    bne lbl_80030D60
    addi r0, r8, 0x1
    clrlwi r11, r0, 31
lbl_80030D60:
    sth r11, 0x0(r6)
    addi r4, r4, 0x2bc
    bdnz lbl_80030CBC
    addi r9, r9, 0x1
    addi r7, r7, 0x2bc
    cmpwi r9, 0x4
    blt lbl_80030CA8
    blr
lbl_80030D80:
    lha r0, 0x152(r3)
    li r5, -0x1
    mr r6, r5
    cmpwi r0, 0x2
    bne lbl_80030D9C
    lha r5, 0x156(r3)
    lha r6, 0x158(r3)
lbl_80030D9C:
    lha r0, 0x40e(r3)
    cmpwi r0, 0x2
    bne lbl_80030DB0
    lha r5, 0x412(r3)
    lha r6, 0x414(r3)
lbl_80030DB0:
    cmpwi r5, 0x11
    lwz r0, 0x48(r3)
    beq lbl_80030DE0
    bge lbl_80030DCC
    cmpwi r5, 0xf
    beq lbl_80030DD8
    b lbl_80030DEC
lbl_80030DCC:
    cmpwi r5, 0x29
    beq lbl_80030DE8
    b lbl_80030DEC
lbl_80030DD8:
    li r5, 0xe
    b lbl_80030DEC
lbl_80030DE0:
    li r5, 0x10
    b lbl_80030DEC
lbl_80030DE8:
    li r5, 0x23
lbl_80030DEC:
    cmpwi r0, 0x11
    beq lbl_80030E18
    bge lbl_80030E04
    cmpwi r0, 0xf
    beq lbl_80030E10
    b lbl_80030E24
lbl_80030E04:
    cmpwi r0, 0x29
    beq lbl_80030E20
    b lbl_80030E24
lbl_80030E10:
    li r5, 0xe
    b lbl_80030E24
lbl_80030E18:
    li r5, 0x10
    b lbl_80030E24
lbl_80030E20:
    li r5, 0x23
lbl_80030E24:
    subf r4, r5, r0
    subf r0, r0, r5
    nor r4, r4, r0
    addi r0, r6, 0x1
    srawi r4, r4, 31
    clrlwi r0, r0, 31
    and r0, r0, r4
    stw r0, 0x4c(r3)
    blr
}

#else
/* …C del port… */
/* RKO (16/10/26 15:21) — T5.67: C del port de code_8002e6dc.c (trabajo «hilos»), desde el asm de GNT4: alta de los
 * personajes de un combate según el modo (GameCfg+0x14) y el tipo de cada jugador. Fichas de jugador p en GameCfg +0x14C +
 * p·0x2BC (PlayerCfg): +0x0 flags (u16; 0x4), +0x6 tipo (s16; 2 = con personaje elegido), +0xA personaje, +0xC
 * traje, +0x14 flags, +0x18 flags154, +0x38 vida (s16), +0x2B0 equipo, +0x2B4 unk980. Las altas son fn_8002AB2C/AD30,
 * fn_8002A854 e init_partner_chr (chr_obj.c); cnt (sp+0x18) cuenta los objetos extra que crean. */
#include "game/chr.h"
#include "guest/ppcint.h"

#define E6_CFG ((u8*)&lbl_802261D8)
#define E6_U32(o) (((gu32*)(E6_CFG + (o)))->v)
#define E6_S32(o) (((gs32*)(E6_CFG + (o)))->v)
#define E6_S16(o) (((gs16*)(E6_CFG + (o)))->v)
#define E6_U16(o) (((gu16*)(E6_CFG + (o)))->v)
#define E6_PL(o) ((PlayerCfg*)(void*)(E6_CFG + (o)))

ChrNode* fn_8002A854(PlayerCfg* pl, s32 team, s32 unk10, u32 flags, u32 flags154, s32 unk980, s32* cnt, s32 x);
ChrNode* fn_8002AB2C(s32 team, s32 slot, s32 unk10, s32 chr, s32 unk20, s32 unk124, s32 hp, u32 flags, u32 flags154,
                     s32 unk980, s32* cnt, s32 unkC);
ChrNode* fn_8002AD30(s32 team, s32 slot, s32 unk10, s32 chr, s32 unk20, s32 unk124, s32 hp, u32 flags, u32 flags154,
                     s32 unk980, s32* cnt, s32 unkC);
ChrNode* init_partner_chr(PlayerCfg* pl, s32 team, u32 flags, u32 flags154, s32 unk980, s32* cnt, s32 x);
void fn_8004E8CC(u8* pl);
void seq_init_game00(void);   /* el asm carga r3 = 0 antes de llamarla, pero no lo lee */
void fn_8002E6DC(s32 x);

/* personajes de los huecos 0-5 en +0x208-0x210 (equipo 0) y +0x4C4-0x4CC (equipo 1) */
static void e6_copy_slots(void) {
    u32 a = E6_U32(0x2220), b = E6_U32(0x2228), c = E6_U32(0x2230);
    u32 d = E6_U32(0x2224), e = E6_U32(0x222C), f = E6_U32(0x2234);

    E6_U32(0x208) = a;
    E6_U32(0x20C) = b;
    E6_U32(0x210) = c;
    E6_U32(0x4C4) = d;
    E6_U32(0x4C8) = e;
    E6_U32(0x4CC) = f;
}

/* personaje del hueco k: +0x124 |= 2 */
static void e6_flag2(s32 k) {
    u8* c = DP(u8, E6_U32(0x2220 + k * 4));

    ((gu32*)(c + 0x124))->v |= 2;
}

/* si el personaje de la ficha (+0xA) es 0, pasa a 1 */
static void e6_fix_chr(u32 b) {
    s16 v = E6_S16(b + 0xA);

    if (v == 0) E6_S16(b + 0xA) = (s16)(v + 1);
}

/* altas de las fichas 0 y 1 (p = jugador y hueco). Tipo 2: init_partner_chr (fn_8002A854 en los modos 24-25 si la ficha
 * no tiene el bit 0x4) y fn_8004E8CC. Si no: fn_8002A854 en los modos 4, 7, 12, 13, 26, 27 (y 18 con GameCfg+0x8 &
 * 0x40000000); en 18 (sin ese bit), 20, 22 y 28, la CPU: con personaje (+0xA ≠ -1), un fn_8002AB2C en el hueco p si
 * GameCfg+0x8 no tiene 0x8000000C; con 0x8, tres en los huecos 2-4 (vida 0x14); si no, siete en 2-8 con flags154 |
 * 0x02000000 */
static void e6_player01(s32 p, s32 mode, s32 u10, s32 x, s32* cnt) {
    u32 b = 0x14C + (u32)p * 0x2BC;
    s32 k;

    if (E6_S16(b + 0x6) == 2) {
        if ((mode == 24 || mode == 25) && !(E6_U16(b + 0x0) & 4)) {
            e6_fix_chr(b);
            fn_8002A854(E6_PL(b), E6_S32(b + 0x2B0), u10, E6_U32(b + 0x14), E6_U32(b + 0x18), E6_S32(0x98), cnt, x);
        } else {
            e6_fix_chr(b);
            init_partner_chr(E6_PL(b), E6_S32(b + 0x2B0), E6_U32(b + 0x14), E6_U32(b + 0x18), E6_S32(0x98), cnt, x);
        }
        fn_8004E8CC(E6_CFG + b);
        return;
    }
    switch (mode) {
    case 18:
        if (!(E6_U32(0x8) & 0x40000000)) break;
        /* fallthrough */
    case 4:
    case 7:
    case 12:
    case 13:
    case 26:
    case 27:
        fn_8002A854(E6_PL(b), E6_S32(b + 0x2B0), u10, E6_U32(b + 0x14), E6_U32(b + 0x18), E6_S32(0x98), cnt, x);
        return;
    case 20:
    case 22:
    case 28:
        break;
    default:
        return;
    }
    {
        s32 c = E6_S16(b + 0xA);
        u32 f8;

        if (c == -1) return;
        f8 = E6_U32(0x8);
        if (!(f8 & 0x8000000Cu)) {
            fn_8002AB2C(E6_S32(b + 0x2B0), p, u10, c, E6_S16(b + 0xC), E6_S32(0x50), E6_S16(b + 0x38), E6_U32(b + 0x14),
                        E6_U32(b + 0x18), E6_S32(b + 0x2B4), cnt, 0);
        } else if (f8 & 0x8) {
            for (k = 2; k <= 4; k++) {
                fn_8002AB2C(E6_S32(b + 0x2B0), k, u10, k == 2 ? c : E6_S16(b + 0xA), E6_S16(b + 0xC), E6_S32(0x50), 0x14,
                            E6_U32(b + 0x14), E6_U32(b + 0x18), E6_S32(b + 0x2B4), cnt, 0);
            }
        } else {
            for (k = 2; k <= 8; k++) {
                fn_8002AB2C(E6_S32(b + 0x2B0), k, u10, k == 2 ? c : E6_S16(b + 0xA), E6_S16(b + 0xC), E6_S32(0x50), 0x14,
                            E6_U32(b + 0x14), E6_U32(b + 0x18) | 0x02000000, E6_S32(b + 0x2B4), cnt, 0);
            }
        }
    }
}

/* fichas 2 y 3: tipo 2 → init_partner_chr y fn_8004E8CC; si no, en los modos 3, 18, 20, 23-25 y 28, fn_8002AB2C en el
 * hueco p si tiene personaje */
static void e6_player23(s32 p, s32 mode, s32 u10, s32 x, s32* cnt) {
    u32 b = 0x14C + (u32)p * 0x2BC;

    if (E6_S16(b + 0x6) == 2) {
        e6_fix_chr(b);
        init_partner_chr(E6_PL(b), E6_S32(b + 0x2B0), E6_U32(b + 0x14), E6_U32(b + 0x18), E6_S32(0x98), cnt, x);
        fn_8004E8CC(E6_CFG + b);
        return;
    }
    switch (mode) {
    case 3:
    case 18:
    case 20:
    case 23:
    case 24:
    case 25:
    case 28: {
        s32 c = E6_S16(b + 0xA);

        if (c == -1) return;
        fn_8002AB2C(E6_S32(b + 0x2B0), p, u10, c, E6_S16(b + 0xC), E6_S32(0x50), E6_S16(b + 0x38), E6_U32(b + 0x14),
                    E6_U32(b + 0x18), E6_S32(b + 0x2B4), cnt, 0);
        break;
    }
    default:
        break;
    }
}

/* acompañantes de las fichas 0 (huecos 2 y 4) y 1 (3 y 5): fn_8002AD30 con su personaje (+0x9C/+0xA0 de la ficha, si
 * no es 0); unk10 = 0 si la ficha es de tipo 2 */
static void e6_partners(s32 u10, s32 x, s32* cnt) {
    s32 u = E6_S16(0x152) == 2 ? 0 : u10;
    s32 c;

    if ((c = E6_S32(0x1E8)) != 0) {
        fn_8002AD30(0, 2, u, c, E6_S32(0x1F4), E6_S32(0x174), E6_S16(0x184), E6_U32(0x200), E6_U32(0x164), E6_S32(0x98),
                    cnt, x);
    }
    if ((c = E6_S32(0x1EC)) != 0) {
        fn_8002AD30(0, 4, u, c, E6_S32(0x1F8), E6_S32(0x174), E6_S16(0x184), E6_U32(0x204), E6_U32(0x164), E6_S32(0x98),
                    cnt, x);
    }
    u = E6_S16(0x40E) == 2 ? 0 : u10;
    if ((c = E6_S32(0x4A4)) != 0) {
        fn_8002AD30(1, 3, u, c, E6_S32(0x4B0), E6_S32(0x430), E6_S16(0x440), E6_U32(0x4BC), E6_U32(0x420), E6_S32(0x98),
                    cnt, x);
    }
    if ((c = E6_S32(0x4A8)) != 0) {
        fn_8002AD30(1, 5, u, c, E6_S32(0x4B4), E6_S32(0x430), E6_S16(0x440), E6_U32(0x4C0), E6_U32(0x420), E6_S32(0x98),
                    cnt, x);
    }
    e6_copy_slots();
}

/* alta de los personajes del combate (x pasa a las altas «de ficha»). unk10 = GameCfg+0x44, o 0x11 en los modos 6 y 7
 * (SCON4: 0x12, «Training Mode Default 2P Action: 2P Control») o con GameCfg+0x8 & 0x90. Modo 0xA: dos fn_8002AB2C;
 * 0xB: fichas 0-1 con fn_8002A854 y cuatro acompañantes. Si no: fichas 0-3, la CPU de las fichas 0-1 que no son de tipo 2
 * (salvo en 4, 7, 12, 13, 18, 20, 22, 26-28), acompañantes (4, 7, 12, 13, 26, 27 y 18 con 0x40000000) y el bit 0x2 de
 * +0x124 de los personajes en los modos 6, 7 y 0x12 */
void fn_8002E6DC(s32 x) {
    s32 cnt = 0;
    s32 u10 = E6_S32(0x44);
    s32 mode;

    if (E6_S32(0x14) == 6) u10 = SCON4() ? 0x12 : 0x11;
    if (E6_S32(0x14) == 7) u10 = SCON4() ? 0x12 : 0x11;
    if (E6_U32(0x8) & 0x90) u10 = 0x11;
    seq_init_game00();
    mode = E6_S32(0x14);
    if (mode == 0xA) {
        fn_8002AB2C(0, 0, 0x10, E6_S16(0x156), E6_S16(0x158), E6_S32(0x174), E6_S16(0x184), E6_U32(0x160),
                    E6_U32(0x164), E6_S32(0x98), &cnt, 0);
        fn_8002AB2C(1, 1, 0x10, E6_S16(0x412), E6_S16(0x414), E6_S32(0x430), E6_S16(0x440), E6_U32(0x41C),
                    E6_U32(0x420), E6_S32(0x98), &cnt, 0);
        return;
    }
    if (mode == 0xB) {
        fn_8002A854(E6_PL(0x14C), 0, 0x10, E6_U32(0x1FC), E6_U32(0x164), E6_S32(0x98), &cnt, 0);
        fn_8002A854(E6_PL(0x408), 1, 0x10, E6_U32(0x4B8), E6_U32(0x420), E6_S32(0x98), &cnt, 0);
        fn_8002AD30(0, 2, 0x10, E6_S32(0x1E8), E6_S32(0x1F4), E6_S32(0x174), E6_S16(0x184), E6_U32(0x200),
                    E6_U32(0x164), E6_S32(0x98), &cnt, 0);
        fn_8002AD30(1, 3, 0x10, E6_S32(0x4A4), E6_S32(0x4B0), E6_S32(0x430), E6_S16(0x440), E6_U32(0x4BC),
                    E6_U32(0x420), E6_S32(0x98), &cnt, 0);
        fn_8002AD30(0, 4, 0x10, E6_S32(0x1EC), E6_S32(0x1F8), E6_S32(0x174), E6_S16(0x184), E6_U32(0x204),
                    E6_U32(0x164), E6_S32(0x98), &cnt, 0);
        fn_8002AD30(1, 5, 0x10, E6_S32(0x4A8), E6_S32(0x4B4), E6_S32(0x430), E6_S16(0x440), E6_U32(0x4C0),
                    E6_U32(0x420), E6_S32(0x98), &cnt, 0);
        e6_copy_slots();
        return;
    }
    e6_player01(0, mode, u10, x, &cnt);
    e6_player01(1, E6_S32(0x14), u10, x, &cnt);
    e6_player23(2, E6_S32(0x14), u10, x, &cnt);
    e6_player23(3, E6_S32(0x14), u10, x, &cnt);
    switch (E6_S32(0x14)) {
    case 4:
    case 7:
    case 12:
    case 13:
    case 18:
    case 20:
    case 22:
    case 26:
    case 27:
    case 28:
        break;
    default:
        if (E6_S16(0x152) != 2) {
            fn_8002AB2C(0, 0, u10, E6_S32(0x48), E6_S32(0x4C), E6_S32(0x50), E6_S32(0x54), E6_U32(0x58), E6_U32(0x5C),
                        E6_S32(0x98), &cnt, 0);
        }
        if (E6_S16(0x40E) != 2) {
            fn_8002AB2C(1, 1, u10, E6_S32(0x48), E6_S32(0x4C), E6_S32(0x50), E6_S32(0x54), E6_U32(0x58), E6_U32(0x5C),
                        E6_S32(0x98), &cnt, 0);
        }
        break;
    }
    switch (E6_S32(0x14)) {
    case 18:
        if (!(E6_U32(0x8) & 0x40000000)) break;
        /* fallthrough */
    case 4:
    case 7:
    case 12:
    case 13:
    case 26:
    case 27:
        e6_partners(u10, x, &cnt);
        break;
    default:
        break;
    }
    switch (E6_S32(0x14)) {
    case 6:
        e6_flag2(0);
        e6_flag2(1);
        break;
    case 7:
        e6_flag2(0);
        e6_flag2(1);
        e6_flag2(2);
        e6_flag2(3);
        e6_flag2(4);
        e6_flag2(5);
        break;
    case 0x12:
        if (E6_U32(0x8) & 0x10) {
            e6_flag2(0);
            e6_flag2(1);
        }
        if (E6_U32(0x8) & 0x80) {
            e6_flag2(0);
            e6_flag2(1);
            e6_flag2(2);
            e6_flag2(4);
        }
        break;
    default:
        break;
    }
}

/* RKO (16/10/26 15:31) — T5.67: fn_80030B94, fn_8002F92C y fn_80030308 (trabajo «hilos»), desde el asm de GNT4: trajes
 * de la CPU, personajes de los 6 huecos (GameCfg+0x10C-0x13C) y precarga de sus ficheros (fn_80031120). Tabla por
 * jugador p en +0x1E4 + p·0x2BC (tb): +0 personaje, +4/+8 acompañantes 1/2, +0xC/+0x10/+0x14 trajes, +0x18/+0x1C/+0x20
 * flags. Huecos: 0/1 = fichas 0/1, 2/3 = acompañante 1 de 0/1 (o fichas 2/3), 4/5 = acompañante 2 de 0/1.
 * Sin ninguna ficha 0-1 de tipo 2, los modos 4, 26 y 27 de fn_8002F92C (y fn_80030B94, que llama) y el modo 2 usan en
 * el asm registros sin iniciar (r17/r18 y r7, del llamador): no pasa en el juego (son modos de un jugador); el port usa
 * la ficha 0. */
s32 fn_8004D05C(u8* pl, s32 b);
s32 fn_8005D2F4(s32 c);
s32 fn_800E0C10(void* p);
void fn_8005949C(void);
s32 fn_80059988(s32 x, void* sel, void* has);   /* escribe *sel y *has (s32 de consola) */
void fn_80031120(s32 stage, s32 c1, s32 cos1, s32 fl1, s32 c2, s32 cos2, s32 fl2, s32 c3, s32 cos3, s32 fl3, s32 c4,
                 s32 cos4, s32 fl4, s32 c5, s32 cos5, s32 fl5, s32 c6, s32 cos6, s32 fl6, s32 cmn, s32 variant,
                 s32 mode);
void fn_80030B94(void);
void fn_8002F92C(s32 x);
void fn_80030308(s32 x);

#define E6_W(a) (((gu32*)DP(u8, (a)))->v)   /* palabra de consola en la dirección a */
#define E6_H(a) (((gs16*)DP(u8, (a)))->v)   /* s16 de consola en la dirección a */

/* 0x11 → 0x10, 0xF → 0xE, 0x29 → 0x23 (personajes con dos formas) */
static s32 e6_canon(s32 c) {
    if (c == 0x11) return 0x10;
    if (c == 0xF) return 0xE;
    if (c == 0x29) return 0x23;
    return c;
}

/* fn_80030B94 con el r7 del llamador (la ficha de tipo 2 en los modos 4, 26 y 27) */
static void e6_b94(u32 pl) {
    s32 k, j, s, t;

    switch (E6_S32(0x14)) {
    case 6:
    case 7:
    case 19:
        return;
    case 4:
    case 26:
    case 27:
        /* trajes de los 3 personajes de la CPU (+0xE8 + 4k → +0xF4 + 4k): (traje de la ficha + 1) & 1 si coincide con
         * uno de sus 3 personajes (+0x98 + 4j, traje +0xA4 + 4j); si no, 0 */
        if (E6_S16(0x152) == 2) pl = GADDR(E6_CFG) + 0x14C;
        if (E6_S16(0x40E) == 2) pl = GADDR(E6_CFG) + 0x408;
        for (k = 0; k < 3; k++) {
            s32 v = E6_S32(0xE8 + k * 4);

            for (j = 0; j < 3; j++) {
                if ((s32)E6_W(pl + 0x98 + j * 4) == v) {
                    E6_U32(0xF4 + k * 4) = (E6_W(pl + 0xA4 + j * 4) + 1) & 1;
                    break;
                }
            }
            if (j == 3) E6_U32(0xF4 + k * 4) = 0;
        }
        return;
    case 3:
    case 23:
    case 24:
    case 25:
        /* fichas 2-3: si su personaje es el de una ficha 0-1 de tipo 2, traje = el de esa + 1 (& 1) */
        for (t = 2; t < 4; t++) {
            u32 tb = 0x14C + (u32)t * 0x2BC;

            for (s = 0; s < 2; s++) {
                u32 sb = 0x14C + (u32)s * 0x2BC;
                s32 c = -1, cos = -1, tc, tcos;

                if (E6_S16(sb + 0x6) == 2) {
                    c = E6_S16(sb + 0xA);
                    cos = E6_S16(sb + 0xC);
                }
                tc = E6_S16(tb + 0xA);
                tcos = E6_S16(tb + 0xC);
                c = e6_canon(c);
                tc = e6_canon(tc);
                if (tc == c) tcos = (cos + 1) & 1;
                E6_S16(tb + 0xC) = (s16)tcos;
            }
        }
        return;
    default: {
        /* traje de la CPU (+0x4C): el de la ficha de tipo 2 + 1 (& 1) si su personaje es GameCfg+0x48; si no, 0. El asm
         * normaliza +0x48 escribiendo el resultado en el personaje de la ficha (no en +0x48): se reproduce tal cual */
        s32 c = -1, cos = -1, m48;

        if (E6_S16(0x152) == 2) {
            c = E6_S16(0x156);
            cos = E6_S16(0x158);
        }
        if (E6_S16(0x40E) == 2) {
            c = E6_S16(0x412);
            cos = E6_S16(0x414);
        }
        m48 = E6_S32(0x48);
        c = e6_canon(c);
        if (m48 == 0x11) {
            c = 0x10;
        } else if (m48 == 0xF) {
            c = 0xE;
        } else if (m48 == 0x29) {
            c = 0x23;
        }
        E6_U32(0x4C) = m48 == c ? (u32)(cos + 1) & 1 : 0;
        return;
    }
    }
}

void fn_80030B94(void) {
    e6_b94(GADDR(E6_CFG) + 0x14C);
}

/* huecos de personaje: c = personaje, co = traje, fl = flags (fn_80030308) */
typedef struct E6Slots {
    s32 c[6], co[6], fl[6];
} E6Slots;

static void e6_slots_init(E6Slots* s) {
    s32 i;

    for (i = 0; i < 6; i++) s->c[i] = s->co[i] = s->fl[i] = -1;
}

/* ficha p (0-1) de tipo 2: su tabla pasa a la ficha (+0xA, +0xC, +0x14) y a los huecos p, 2 + p y 4 + p */
static void e6_load_tbl(E6Slots* s, s32 p) {
    u32 pb = 0x14C + (u32)p * 0x2BC;
    u32 tb = 0x1E4 + (u32)p * 0x2BC;
    u32 c = E6_U32(tb + 0x0), co = E6_U32(tb + 0xC), fl = E6_U32(tb + 0x18);

    s->c[p] = (s16)c;
    s->co[p] = (s16)co;
    s->fl[p] = fl;
    E6_S16(pb + 0xA) = (s16)c;
    E6_S16(pb + 0xC) = (s16)co;
    E6_U32(pb + 0x14) = fl;
    s->c[2 + p] = E6_S32(tb + 0x4);
    s->co[2 + p] = E6_S32(tb + 0x10);
    s->fl[2 + p] = E6_S32(tb + 0x1C);
    s->c[4 + p] = E6_S32(tb + 0x8);
    s->co[4 + p] = E6_S32(tb + 0x14);
    s->fl[4 + p] = E6_S32(tb + 0x20);
}

/* ficha p (0-1) sin tipo 2: los personajes de la CPU (+0xE8-0x108) pasan a su tabla, a +0x48/+0x4C/+0x58, a la ficha y a
 * los huecos */
static void e6_load_cpu(E6Slots* s, s32 p) {
    u32 pb = 0x14C + (u32)p * 0x2BC;
    u32 tb = 0x1E4 + (u32)p * 0x2BC;
    u32 c0 = E6_U32(0xE8), co0 = E6_U32(0xF4), fl0 = E6_U32(0x100);
    u32 c1 = E6_U32(0xEC), co1 = E6_U32(0xF8), fl1 = E6_U32(0x104);
    u32 c2 = E6_U32(0xF0), co2 = E6_U32(0xFC), fl2 = E6_U32(0x108);

    s->c[p] = c0;
    s->co[p] = co0;
    s->fl[p] = fl0;
    s->c[2 + p] = c1;
    s->co[2 + p] = co1;
    s->fl[2 + p] = fl1;
    s->c[4 + p] = c2;
    s->co[4 + p] = co2;
    s->fl[4 + p] = fl2;
    E6_U32(tb + 0x0) = c0;
    E6_U32(tb + 0xC) = co0;
    E6_U32(tb + 0x18) = fl0;
    E6_U32(tb + 0x4) = c1;
    E6_U32(tb + 0x10) = co1;
    E6_U32(tb + 0x1C) = fl1;
    E6_U32(tb + 0x8) = c2;
    E6_U32(tb + 0x14) = co2;
    E6_U32(tb + 0x20) = fl2;
    E6_U32(0x48) = c0;
    E6_S16(pb + 0xA) = (s16)c0;
    E6_U32(0x4C) = co0;
    E6_S16(pb + 0xC) = (s16)co0;
    E6_U32(0x58) = fl0;
    E6_U32(pb + 0x14) = fl0;
}

/* lectura de la ficha p (0-3) al hueco p: siempre con tipo 2; si no, solo si tiene personaje (≠ -1) */
static void e6_read_pl(E6Slots* s, s32 p) {
    u32 pb = 0x14C + (u32)p * 0x2BC;

    if (E6_S16(pb + 0x6) == 2) {
        s->c[p] = E6_S16(pb + 0xA);
        s->co[p] = E6_S16(pb + 0xC);
        s->fl[p] = E6_S32(pb + 0x14);
    } else {
        s32 c = E6_S16(pb + 0xA);

        if (c != -1) {
            s->co[p] = E6_S16(pb + 0xC);
            s->c[p] = c;
            s->fl[p] = E6_S32(pb + 0x14);
        }
    }
}

/* lectura directa de la ficha p (0-3) al hueco p */
static void e6_read_raw(E6Slots* s, s32 p) {
    u32 pb = 0x14C + (u32)p * 0x2BC;

    s->c[p] = E6_S16(pb + 0xA);
    s->co[p] = E6_S16(pb + 0xC);
    s->fl[p] = E6_S32(pb + 0x14);
}

/* acompañantes sin personaje: +0x94 de las fichas 0 y 1 (+0x1E0 / +0x49C) += 1 por cada uno */
static void e6_count_empty(E6Slots* s) {
    if (s->c[2] == 0) E6_U32(0x1E0) += 1;
    if (s->c[4] == 0) E6_U32(0x1E0) += 1;
    if (s->c[3] == 0) E6_U32(0x49C) += 1;
    if (s->c[5] == 0) E6_U32(0x49C) += 1;
}

/* fichas 0 y 1 desde su tabla (tipo 2) o desde la CPU, con fn_800E0C10 de cada una (+0x214 / +0x4D0) */
static void e6_both(E6Slots* s, s32 reset) {
    if (E6_S16(0x152) == 2) {
        e6_load_tbl(s, 0);
    } else {
        e6_load_cpu(s, 0);
    }
    if (reset) E6_S32(0x1E0) = 0;
    E6_S32(0x214) = fn_800E0C10((void*)(E6_CFG + 0x14C));
    if (E6_S16(0x40E) == 2) {
        e6_load_tbl(s, 1);
    } else {
        e6_load_cpu(s, 1);
    }
    if (reset) E6_S32(0x49C) = 0;
    E6_S32(0x4D0) = fn_800E0C10((void*)(E6_CFG + 0x408));
}

/* modo 18 con elección (fn_80059988): fichas 0-1 desde su tabla, acompañantes vacíos y GameCfg+0x8 |= 0x40000000 */
static void e6_mode18(E6Slots* s) {
    E6_S32(0x3FC) = 0;
    E6_S32(0x6B8) = 1;
    e6_load_tbl(s, 0);
    E6_S32(0x1E0) = 0;
    E6_S32(0x214) = fn_800E0C10((void*)(E6_CFG + 0x14C));
    E6_S32(0x49C) = 0;
    e6_load_tbl(s, 1);
    E6_S32(0x4D0) = fn_800E0C10((void*)(E6_CFG + 0x408));
    e6_count_empty(s);
    E6_U32(0x8) |= 0x40000000;
}

/* modos 3 y 23-25: fichas 2 y 3 con el personaje k = +0x84 % +0x7C de las tablas de la CPU (+0x218 / +0x4D4 + k·0x14),
 * equipos 0/0/1/1 y fn_80030B94 */
static void e6_tag(s32 x) {
    s32 k98 = E6_S32(0x98);
    s32 k = PPC_MODW(E6_S32(0x84), E6_S32(0x7C));
    u32 e;

    (void)x;
    E6_S32(0x3FC) = 0;
    E6_S32(0x6B8) = 0;
    E6_S32(0x974) = 1;
    E6_S32(0x978) = k98;
    e = GADDR(E6_CFG) + (u32)k * 0x14;
    E6_S16(0x6CE) = E6_H(e + 0x21E);
    E6_S16(0x6D0) = 0;
    E6_U32(0x6D8) = E6_W(e + 0x218 + 0x10);
    E6_S32(0xC30) = 1;
    E6_S32(0xC34) = k98;
    E6_S16(0x98A) = E6_H(e + 0x4D4 + 0x6);
    E6_S16(0x98C) = 0;
    E6_U32(0x994) = E6_W(e + 0x4D4 + 0x10);
    fn_80030B94();
}

/* fichas 0-1 de modo 22 (y otros): tipo 2 → la ficha; si no, personaje 0x14 sin traje (+0x48/+0x4C/+0x58) */
static void e6_mode22(E6Slots* s) {
    E6_S32(0x3FC) = 0;
    E6_S32(0x6B8) = 1;
    if (E6_S16(0x152) == 2) {
        s->c[0] = E6_S16(0x156);
        s->co[0] = E6_S16(0x158);
        s->fl[0] = E6_S32(0x160);
    } else {
        E6_S32(0x4C) = 0;
        s->c[0] = 0x14;
        s->co[0] = 0;
        E6_S32(0x48) = 0x14;
        s->fl[0] = 0;
        E6_S32(0x58) = 0;
    }
    if (E6_S16(0x40E) == 2) {
        s->c[1] = E6_S16(0x412);
        s->co[1] = E6_S16(0x414);
        s->fl[1] = E6_S32(0x41C);
    } else {
        E6_S32(0x48) = 0x14;
        s->c[1] = 0x14;
        s->co[1] = 0;
        s->fl[1] = 0;
        E6_S32(0x4C) = 0;
        E6_S32(0x58) = 0;
    }
}

/* modos sin elección especial: fichas 0-1 de tipo 2 → la ficha; si no, la CPU de fn_80030B94 (+0x48/+0x4C/+0x58) */
static void e6_default(E6Slots* s) {
    E6_S32(0x3FC) = 0;
    E6_S32(0x6B8) = 1;
    if (E6_S16(0x152) == 2) {
        s->c[0] = E6_S16(0x156);
        s->co[0] = E6_S16(0x158);
        s->fl[0] = E6_S32(0x160);
    } else {
        fn_80030B94();
        s->c[0] = E6_S32(0x48);
        s->co[0] = E6_S32(0x4C);
        s->fl[0] = E6_S32(0x58);
    }
    if (E6_S16(0x40E) == 2) {
        s->c[1] = E6_S16(0x412);
        s->co[1] = E6_S16(0x414);
        s->fl[1] = E6_S32(0x41C);
    } else {
        fn_80030B94();
        s->c[1] = E6_S32(0x48);
        s->co[1] = E6_S32(0x4C);
        s->fl[1] = E6_S32(0x58);
    }
}

/* personajes de los 6 huecos del combate → GameCfg+0x10C-0x120 (personaje), +0x124-0x138 (traje) y +0x13C (cuántos > 0).
 * Por modo: 18 → elección de fn_80059988 o las fichas; 4/26/27 → CPU del orden k = +0x84 % +0x7C (tablas +0x218/+0x4D4,
 * fn_8004D05C, fn_8005D2F4, fn_80030B94) y luego como 7/12/13 (fichas 0-1 desde su tabla o la CPU); 20/28 → fichas
 * 0-3; 22 → personaje 0x14 sin elegir; 10 → fichas 0-1; 11 → tablas de las fichas 0-1; 3/23-25 → fichas 2-3 del orden
 * k; 2 → misión: con GameCfg+0x8 & 0x20000000, +0x3C & 0x100 y el personaje +0x48 de la misión (+0x40) sin +0x8 & 0x20,
 * la CPU toma el rival de la ficha (+0x19A/+0xC/+0x1A4) y sigue como el resto; el resto → fichas o CPU (e6_default) */
void fn_8002F92C(s32 x) {
    E6Slots s;
    gs32 sel, has;
    s32 i;

    e6_slots_init(&s);
    sel.v = -1;
    has.v = 0;
    if (E6_U32(0x8) & 0x20000000) fn_8005949C();
    switch (E6_U32(0x14)) {
    case 18:
        fn_80059988(x, (void*)&sel, (void*)&has);
        if (has.v != 0) {
            e6_mode18(&s);
        } else {
            e6_read_raw(&s, 0);
            e6_read_raw(&s, 1);
            e6_read_raw(&s, 2);
            e6_read_raw(&s, 3);
        }
        break;
    case 4:
    case 26:
    case 27: {
        s32 k = PPC_MODW(E6_S32(0x84), E6_S32(0x7C));
        u32 pl = GADDR(E6_CFG) + 0x14C;     /* sin ficha de tipo 2: registro sin iniciar en el asm */
        u32 e = GADDR(E6_CFG) + 0x218 + (u32)k * 0x14;

        if (E6_S16(0x152) == 2) {
            pl = GADDR(E6_CFG) + 0x14C;
            e = GADDR(E6_CFG) + 0x218 + (u32)k * 0x14;
        }
        if (E6_S16(0x40E) == 2) {
            pl = GADDR(E6_CFG) + 0x408;
            e = GADDR(E6_CFG) + 0x4D4 + (u32)k * 0x14;
        }
        E6_S32(0xE8) = E6_H(e + 0x6);
        E6_S32(0xEC) = E6_H(e + 0x8);
        E6_S32(0xF0) = E6_H(e + 0xA);
        E6_S32(0xF4) = fn_8004D05C(DP(u8, pl), E6_H(e + 0x6));
        E6_S32(0xF8) = fn_8004D05C(DP(u8, pl), E6_H(e + 0x8));
        E6_S32(0xFC) = fn_8004D05C(DP(u8, pl), E6_H(e + 0xA));
        E6_S32(0x100) = fn_8005D2F4(E6_H(e + 0x6));
        E6_S32(0x104) = fn_8005D2F4(E6_H(e + 0x8));
        E6_S32(0x108) = fn_8005D2F4(E6_H(e + 0xA));
        e6_b94(pl);
    }
        /* fallthrough */
    case 7:
    case 12:
    case 13:
        E6_S32(0x3FC) = 0;
        E6_S32(0x6B8) = 1;
        e6_both(&s, 1);
        e6_count_empty(&s);
        break;
    case 20:
    case 28:
        e6_read_pl(&s, 0);
        e6_read_pl(&s, 1);
        e6_read_pl(&s, 2);
        e6_read_pl(&s, 3);
        break;
    case 22:
        e6_mode22(&s);
        break;
    case 10:
        s.c[0] = E6_S16(0x156);
        s.co[0] = E6_S16(0x158);
        s.c[1] = E6_S16(0x412);
        s.co[1] = E6_S16(0x414);
        break;
    case 11:
        e6_load_tbl(&s, 0);
        E6_S32(0x214) = fn_800E0C10((void*)(E6_CFG + 0x14C));
        e6_load_tbl(&s, 1);
        E6_S32(0x4D0) = fn_800E0C10((void*)(E6_CFG + 0x408));
        break;
    case 3:
    case 23:
    case 24:
    case 25:
        s.c[0] = E6_S16(0x156);
        s.co[0] = E6_S16(0x158);
        s.c[1] = E6_S16(0x412);
        s.co[1] = E6_S16(0x414);
        e6_tag(x);
        s.c[2] = E6_S16(0x6CE);
        s.co[2] = E6_S16(0x6D0);
        s.c[3] = E6_S16(0x98A);
        s.co[3] = E6_S16(0x98C);
        break;
    case 2:
        if ((E6_U32(0x8) & 0x20000000) && (E6_U32(0x3C) & 0x100)) {
            static const u8 rival[22] = {0x0B, 0x12, 0x02, 0x25, 0x06, 0x0D, 0x1C, 0x08, 0x26, 0x09, 0x24,
                                         0x20, 0x21, 0x22, 0x23, 0x1F, 0x1F, 0x13, 0x1E, 0x22, 0x23, 0x27};
            u32 m = E6_U32(0x40) - 0x143;
            s32 want = m <= 0x15 ? rival[m] : 0;

            if (E6_S32(0x48) == want && !(E6_U32(0x8) & 0x20)) {
                u32 pl = GADDR(E6_CFG) + 0x14C;   /* sin ficha de tipo 2: registro sin iniciar en el asm */
                s32 a, b, c;

                if (E6_S16(0x152) == 2) pl = GADDR(E6_CFG) + 0x14C;
                if (E6_S16(0x40E) == 2) pl = GADDR(E6_CFG) + 0x408;
                a = E6_H(pl + 0xA);
                b = E6_H(pl + 0x19A);
                c = E6_H(pl + 0xC);
                E6_S32(0x48) = b;
                if (a == b) E6_U32(0x4C) = (u32)(c + 1) & 1;
                E6_U32(0x58) = E6_W(pl + 0x1A4);
            }
        }
        e6_default(&s);
        break;
    default:
        e6_default(&s);
        break;
    }
    E6_S32(0x10C) = s.c[0];
    E6_S32(0x110) = s.c[1];
    E6_S32(0x114) = s.c[2];
    E6_S32(0x118) = s.c[3];
    E6_S32(0x11C) = s.c[4];
    E6_S32(0x120) = s.c[5];
    E6_S32(0x124) = s.co[0];
    E6_S32(0x128) = s.co[1];
    E6_S32(0x12C) = s.co[2];
    E6_S32(0x130) = s.co[3];
    E6_S32(0x134) = s.co[4];
    E6_S32(0x138) = s.co[5];
    E6_S32(0x13C) = 0;
    for (i = 0; i < 6; i++) {
        if (E6_S32(0x10C + i * 4) > 0) E6_U32(0x13C) += 1;
    }
}

/* precarga de los ficheros del combate: los mismos huecos que fn_8002F92C, con sus flags, y fn_80031120(escenario
 * +0x80, 6 × (personaje, traje, flags), comunes cmn, variante, 2). cmn = 1 salvo 18 (lo que devuelve fn_80059988), 22
 * (2) y 4/7/11-13/26/27 (4); variante = -1 en 18 sin elección (o lo que deje fn_80059988), 3 en 4/7/11-13/26/27, 2 en
 * 3/20/23-25/28 y 1 en el resto */
void fn_80030308(s32 x) {
    E6Slots s;
    gs32 var, has;
    s32 cmn = 1;

    e6_slots_init(&s);
    var.v = -1;
    has.v = 0;
    if (E6_U32(0x8) & 0x20000000) fn_8005949C();
    switch (E6_S32(0x14)) {
    case 18:
        cmn = fn_80059988(x, (void*)&var, (void*)&has);
        if (has.v != 0) {
            e6_mode18(&s);
        } else {
            e6_read_raw(&s, 0);
            e6_read_raw(&s, 1);
            e6_read_raw(&s, 2);
            e6_read_raw(&s, 3);
        }
        break;
    case 4:
    case 7:
    case 12:
    case 13:
    case 26:
    case 27:
        E6_S32(0x3FC) = 0;
        E6_S32(0x6B8) = 1;
        e6_both(&s, 1);
        e6_count_empty(&s);
        var.v = 3;
        cmn = 4;
        break;
    case 20:
    case 28:
        e6_read_pl(&s, 0);
        e6_read_pl(&s, 1);
        e6_read_pl(&s, 2);
        e6_read_pl(&s, 3);
        var.v = 2;
        break;
    case 22:
        e6_mode22(&s);
        var.v = 1;
        cmn = 2;
        break;
    case 10:
        var.v = 1;
        e6_read_raw(&s, 0);
        e6_read_raw(&s, 1);
        break;
    case 11:
        e6_load_tbl(&s, 0);
        E6_S32(0x214) = fn_800E0C10((void*)(E6_CFG + 0x14C));
        e6_load_tbl(&s, 1);
        E6_S32(0x4D0) = fn_800E0C10((void*)(E6_CFG + 0x408));
        var.v = 3;
        cmn = 4;
        break;
    case 3:
    case 23:
    case 24:
    case 25:
        e6_read_raw(&s, 0);
        e6_read_raw(&s, 1);
        e6_tag(x);
        var.v = 2;
        e6_read_raw(&s, 2);
        e6_read_raw(&s, 3);
        break;
    default:
        e6_default(&s);
        var.v = 1;
        break;
    }
    fn_80031120(E6_S32(0x80), s.c[0], s.co[0], s.fl[0], s.c[1], s.co[1], s.fl[1], s.c[2], s.co[2], s.fl[2], s.c[3],
                s.co[3], s.fl[3], s.c[4], s.co[4], s.fl[4], s.c[5], s.co[5], s.fl[5], cmn, var.v, 2);
}

#endif
