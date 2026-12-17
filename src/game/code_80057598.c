/* RKO (16/10/26 14:34) — T5.67: game/code_80057598.c (0x80057598-0x8005CEAC, G4NJDA; el resto del hueco entre code_80057144.c y chr_tbl.c: misiones y vecinos; sin parches de SCON4; decomp propio desde el asm de GNT4). En el DOL, su asm original; en el port, C de lo que se alcanza. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void F_LoadMalloc();
void HSD_Rand();
void M_Alloc_Full();
void PadFlushQueue();
void SLIB_GetHeapSize();
void SLIB_M_Free__FUlPv();
void TskFree();
void TskSetPrevMalloc();
void call_zz_8005d1d0_2();
void call_zz_8005d1d0_3();
void call_zz_8005d1d0_4();
void call_zz_8005d1d0_5();
void call_zz_8005d1d0_6();
void call_zz_8005d1d0_7();
void call_zz_8005d218_2();
void call_zz_8005d218_3();
void call_zz_8005d218_4();
void call_zz_8005d218_5();
void call_zz_8005d218_6();
void call_zz_8005d218_7();
void fn_80029B54();
void fn_8002DB14();
void fn_8002DB80();
void fn_80030B94();
void fn_80054E84();
void fn_8005D164();
void fn_8005D1D0();
void fn_8005D218();
void fn_8005D2F4();
void fn_8005D328();
void fn_8005D33C();
void fn_80063DE4();
void fn_80065C18();
void fn_80067C50();
void fn_800D04FC();
extern u8 jumptable_802097F0[];
extern u8 jumptable_8020985C[];
extern u8 jumptable_802098A8[];
extern u8 jumptable_80209E0C[];
extern u8 jumptable_80209E8C[];
extern u8 jumptable_80209ED8[];
extern u8 jumptable_80209F24[];
extern u8 jumptable_80209F98[];
extern u8 jumptable_80209FB4[];
extern u8 jumptable_80209FD0[];
extern u8 lbl_80201020[];
extern u8 lbl_80201140[];
extern u8 lbl_80201240[];
extern u8 lbl_8020133C[];
extern u8 lbl_802094C8[];
extern u8 lbl_80209640[];
extern u8 lbl_80209684[];
extern u8 lbl_80209710[];
extern u8 lbl_8020973C[];
extern u8 lbl_80222BA8[];
extern u8 lbl_80222FB0[];
extern u8 lbl_802231E8[];
extern u8 lbl_802233A8[];
extern u8 lbl_802261D8[];
extern u8 lbl_80228A28[];
extern u8 lbl_80228A5C[];
extern u8 lbl_80277098[8];
extern const gf32 lbl_80278D58;
extern const gf32 lbl_80278D5C;
extern const gf32 lbl_80278D60;
extern const gf64 lbl_80278D68;
void memcpy();
void fn_80057598();
void fn_800575A0();
void fn_800575A8();
void fn_800575C8();
void fn_800575E8();
void fn_80057634();
void fn_80057644();
void fn_80057734();
void fn_80057844();
void fn_80057854();
void fn_80057864();
void fn_80057874();
void fn_800578E4();
void fn_80057A0C();
void fn_80057F10();
void fn_800581D8();
void fn_80058408();
void fn_80058A00();
void fn_80058B78();
void memcpy_dupe1();
void memcpy_dupe2();
void memcpy_dupe3();
void fn_80058E50();
void fn_80058F0C();
void fn_80058F14();
void fn_800590BC();
void fn_80059224();
void fn_80059280();
void fn_80059284();
void fn_800593FC();
void fn_8005949C();
void GAME_Mission__Fi();
void fn_80059988();
void fn_8005A9A4();
void fn_8005ABA0();
void fn_8005AC08();
void fn_8005ACFC();
void fn_8005AE6C();
void fn_8005AE8C();
void fn_8005AF08();
void fn_8005B0DC();
void fn_8005B298();
void fn_8005B2BC();
void fn_8005B530();
void fn_8005BE48();
void fn_8005C000();
void fn_8005C19C();
void fn_8005C304();
void fn_8005C3F4();
void call_zz_8005c414_();
void fn_8005C590();
void fn_8005C70C();
void fn_8005C888();
void fn_8005CA20();
void call_zz_8005cb18_();
void fn_8005CB18();
void fn_8005CCE0();

asm void fn_80057598() {
    nofralloc
    lwz r3, lbl_80277098(r13)
    blr
}

asm void fn_800575A0() {
    nofralloc
    stw r3, lbl_80277098(r13)
    blr
}

asm void fn_800575A8() {
    nofralloc
    cmpwi r3, 0x0
    lis r4, lbl_80228A28@ha
    addi r4, r4, lbl_80228A28@l
    bge lbl_800575C0
    lwz r3, 0x14(r4)
    blr
lbl_800575C0:
    stw r3, 0x14(r4)
    blr
}

asm void fn_800575C8() {
    nofralloc
    cmpwi r3, 0x0
    lis r4, lbl_80228A28@ha
    addi r4, r4, lbl_80228A28@l
    bge lbl_800575E0
    lwz r3, 0x0(r4)
    blr
lbl_800575E0:
    stw r3, 0x0(r4)
    blr
}

asm void fn_800575E8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_80228A28@ha
    stw r0, 0x14(r1)
    addi r4, r3, lbl_80228A28@l
    li r0, 0x0
    li r3, 0x4
    stw r0, 0x0(r4)
    li r4, 0x0
    bl fn_80057F10
    lis r4, lbl_80228A28@ha
    addi r4, r4, lbl_80228A28@l
    stw r3, 0xc(r4)
    li r3, 0x0
    bl PadFlushQueue
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80057634() {
    nofralloc
    lis r3, lbl_80228A28@ha
    li r0, 0x0
    stw r0, lbl_80228A28@l(r3)
    blr
}

asm void fn_80057644() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_80228A28@ha
    cmpwi r3, 0x0
    stw r0, 0x14(r1)
    li r0, 0x3
    stw r31, 0xc(r1)
    addi r31, r4, lbl_80228A28@l
    stw r0, 0x0(r31)
    bge lbl_80057690
    li r3, 0x3
    li r4, 0x0
    bl fn_80058408
    cmpwi r3, 0x0
    stw r3, 0xc(r31)
    bge lbl_80057718
    li r0, 0x707
    stw r0, 0xc(r31)
    b lbl_80057718
lbl_80057690:
    addic. r0, r3, 0x1
    lwz r3, 0x4(r31)
    mtctr r0
    ble lbl_800576B0
lbl_800576A0:
    subic. r3, r3, 0x1
    bge lbl_800576AC
    li r3, 0x2
lbl_800576AC:
    bdnz lbl_800576A0
lbl_800576B0:
    mulli r5, r3, 0xd0
    lis r4, lbl_80228A5C@ha
    addi r0, r4, lbl_80228A5C@l
    add r4, r0, r5
    mtctr r3
    cmpwi r3, 0x0
    ble lbl_800576E4
lbl_800576CC:
    lha r0, 0x4(r4)
    cmpwi r0, 0x0
    bge lbl_800576E4
    subi r4, r4, 0xd0
    subi r3, r3, 0x1
    bdnz lbl_800576CC
lbl_800576E4:
    li r4, 0x0
    bl fn_80058408
    addi r0, r3, 0x1
    lwz r4, 0x30(r31)
    stw r0, 0xc(r31)
    lwz r3, 0x14(r4)
    subi r0, r3, 0x1
    stw r0, 0x14(r4)
    lwz r0, 0xc(r31)
    cmpwi r0, 0x0
    bge lbl_80057718
    li r0, 0x707
    stw r0, 0xc(r31)
lbl_80057718:
    li r3, 0x0
    bl PadFlushQueue
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80057734() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_80228A28@ha
    li r5, 0x0
    stw r0, 0x14(r1)
    li r0, 0x3
    li r6, 0x0
    stw r31, 0xc(r1)
    addi r31, r4, lbl_80228A28@l
    stw r30, 0x8(r1)
    mr r30, r3
    li r3, 0x4
    stw r0, 0x0(r31)
    lwz r4, 0xc(r31)
    bl fn_800581D8
    cmpwi r30, 0x0
    bge lbl_8005779C
    li r3, 0x3
    li r4, 0x0
    bl fn_80058408
    cmpwi r3, 0x0
    stw r3, 0xc(r31)
    bge lbl_80057824
    li r0, 0x707
    stw r0, 0xc(r31)
    b lbl_80057824
lbl_8005779C:
    addic. r0, r30, 0x1
    lwz r3, 0x4(r31)
    mtctr r0
    ble lbl_800577BC
lbl_800577AC:
    subic. r3, r3, 0x1
    bge lbl_800577B8
    li r3, 0x2
lbl_800577B8:
    bdnz lbl_800577AC
lbl_800577BC:
    mulli r5, r3, 0xd0
    lis r4, lbl_80228A5C@ha
    addi r0, r4, lbl_80228A5C@l
    add r4, r0, r5
    mtctr r3
    cmpwi r3, 0x0
    ble lbl_800577F0
lbl_800577D8:
    lha r0, 0x4(r4)
    cmpwi r0, 0x0
    bge lbl_800577F0
    subi r4, r4, 0xd0
    subi r3, r3, 0x1
    bdnz lbl_800577D8
lbl_800577F0:
    li r4, 0x0
    bl fn_80058408
    addi r0, r3, 0x1
    lwz r4, 0x30(r31)
    stw r0, 0xc(r31)
    lwz r3, 0x14(r4)
    subi r0, r3, 0x1
    stw r0, 0x14(r4)
    lwz r0, 0xc(r31)
    cmpwi r0, 0x0
    bge lbl_80057824
    li r0, 0x707
    stw r0, 0xc(r31)
lbl_80057824:
    li r3, 0x0
    bl PadFlushQueue
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80057844() {
    nofralloc
    lis r3, lbl_80228A28@ha
    li r0, 0x0
    stw r0, lbl_80228A28@l(r3)
    blr
}

asm void fn_80057854() {
    nofralloc
    lis r3, lbl_80228A28@ha
    li r0, 0x2
    stw r0, lbl_80228A28@l(r3)
    blr
}

asm void fn_80057864() {
    nofralloc
    lis r3, lbl_80228A28@ha
    li r0, 0x1
    stw r0, lbl_80228A28@l(r3)
    blr
}

asm void fn_80057874() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_80228A28@ha
    li r4, 0x2
    stw r0, 0x14(r1)
    li r0, 0x0
    stw r31, 0xc(r1)
    addi r31, r3, lbl_80228A28@l
    li r3, 0x0
    stw r4, 0x0(r31)
    stw r0, 0x4(r31)
    stw r0, 0x8(r31)
    stw r0, 0x10(r31)
    stw r0, 0xc(r31)
    stw r0, 0x14(r31)
    stw r0, 0x18(r31)
    stw r0, 0x1c(r31)
    bl fn_80057A0C
    lwz r4, 0xc(r31)
    li r3, 0x3
    li r5, 0x0
    li r6, 0x0
    bl fn_800581D8
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800578E4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_80228A28@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    addi r31, r3, lbl_80228A28@l
    lwz r0, 0x0(r31)
    cmpwi r0, 0x2
    beq lbl_8005798C
    bge lbl_8005791C
    cmpwi r0, 0x0
    beq lbl_800579F8
    bge lbl_8005792C
    b lbl_800579F8
lbl_8005791C:
    cmpwi r0, 0x6
    beq lbl_800579AC
    bge lbl_800579F8
    b lbl_8005799C
lbl_8005792C:
    lwz r3, 0x10(r31)
    cmpwi r3, 0x0
    bne lbl_80057974
    lwz r3, 0x4(r31)
    li r5, 0x0
    lwz r4, 0xc(r31)
    li r6, 0x0
    bl fn_80058B78
    lwz r3, 0x4(r31)
    li r0, 0x14
    stw r0, 0x10(r31)
    addi r0, r3, 0x1
    cmpwi r0, 0x3
    stw r0, 0x4(r31)
    blt lbl_8005797C
    li r0, 0x0
    stw r0, 0x4(r31)
    b lbl_8005797C
lbl_80057974:
    subi r0, r3, 0x1
    stw r0, 0x10(r31)
lbl_8005797C:
    lwz r3, 0xc(r31)
    addi r0, r3, 0x1
    stw r0, 0xc(r31)
    b lbl_800579F8
lbl_8005798C:
    lwz r3, 0xc(r31)
    addi r0, r3, 0x1
    stw r0, 0xc(r31)
    b lbl_800579F8
lbl_8005799C:
    lwz r3, 0xc(r31)
    addi r0, r3, 0x1
    stw r0, 0xc(r31)
    b lbl_800579F8
lbl_800579AC:
    lwz r3, 0x4(r31)
    li r5, 0x0
    lwz r4, 0xc(r31)
    li r6, 0x1
    bl fn_80058B78
    lwz r3, 0x4(r31)
    li r0, 0x168
    stw r0, 0x10(r31)
    addi r0, r3, 0x1
    cmpwi r0, 0x3
    stw r0, 0x4(r31)
    blt lbl_800579E4
    li r0, 0x0
    stw r0, 0x4(r31)
lbl_800579E4:
    lwz r3, 0xc(r31)
    li r0, 0x1
    stw r0, 0x0(r31)
    addi r0, r3, 0x1
    stw r0, 0xc(r31)
lbl_800579F8:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80057A0C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_80228A28@ha
    lis r5, lbl_802261D8@ha
    stw r0, 0x24(r1)
    addi r4, r3, lbl_80228A28@l
    addi r5, r5, lbl_802261D8@l
    lis r3, lbl_80228A5C@ha
    stmw r27, 0xc(r1)
    addi r31, r3, lbl_80228A5C@l
    li r27, 0x0
    lwz r4, 0x30(r4)
    lwz r29, 0x2220(r5)
    lwz r30, 0x2224(r5)
    lwz r28, 0x3c(r4)
lbl_80057A48:
    li r0, -0x1
    sth r0, 0x4(r31)
    lwz r0, 0x8(r31)
    cmplwi r0, 0x0
    bne lbl_80057A88
    lwz r4, 0x38(r29)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    lwz r4, 0x1c(r4)
    bl SLIB_GetHeapSize
    stw r3, 0xc(r31)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    lwz r4, 0xc(r31)
    bl M_Alloc_Full
    stw r3, 0x8(r31)
lbl_80057A88:
    lwz r0, 0x10(r31)
    cmplwi r0, 0x0
    bne lbl_80057ABC
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x50(r29)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_GetHeapSize
    stw r3, 0x1c(r31)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    lwz r4, 0x1c(r31)
    bl M_Alloc_Full
    stw r3, 0x10(r31)
lbl_80057ABC:
    lwz r0, 0x14(r31)
    cmplwi r0, 0x0
    bne lbl_80057AF0
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x80(r29)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_GetHeapSize
    stw r3, 0x20(r31)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    lwz r4, 0x20(r31)
    bl M_Alloc_Full
    stw r3, 0x14(r31)
lbl_80057AF0:
    lwz r0, 0x18(r31)
    cmplwi r0, 0x0
    bne lbl_80057B38
    lwz r4, 0xe0(r29)
    cmplwi r4, 0x0
    beq lbl_80057B38
    lwz r0, 0x50(r29)
    cmplw r4, r0
    beq lbl_80057B38
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_GetHeapSize
    stw r3, 0x24(r31)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    lwz r4, 0x24(r31)
    bl M_Alloc_Full
    stw r3, 0x18(r31)
lbl_80057B38:
    lwz r0, 0x28(r31)
    cmplwi r0, 0x0
    bne lbl_80057B6C
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x58(r29)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_GetHeapSize
    stw r3, 0x34(r31)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    lwz r4, 0x34(r31)
    bl M_Alloc_Full
    stw r3, 0x28(r31)
lbl_80057B6C:
    lwz r0, 0x2c(r31)
    cmplwi r0, 0x0
    bne lbl_80057BA0
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x88(r29)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_GetHeapSize
    stw r3, 0x38(r31)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    lwz r4, 0x38(r31)
    bl M_Alloc_Full
    stw r3, 0x2c(r31)
lbl_80057BA0:
    lwz r0, 0x30(r31)
    cmplwi r0, 0x0
    bne lbl_80057BE8
    lwz r4, 0xe8(r29)
    cmplwi r4, 0x0
    beq lbl_80057BE8
    lwz r0, 0x58(r29)
    cmplw r4, r0
    beq lbl_80057BE8
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_GetHeapSize
    stw r3, 0x3c(r31)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    lwz r4, 0x3c(r31)
    bl M_Alloc_Full
    stw r3, 0x30(r31)
lbl_80057BE8:
    lwz r0, 0x40(r31)
    cmplwi r0, 0x0
    bne lbl_80057C1C
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x168(r29)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_GetHeapSize
    stw r3, 0x4c(r31)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    lwz r4, 0x4c(r31)
    bl M_Alloc_Full
    stw r3, 0x40(r31)
lbl_80057C1C:
    lwz r0, 0x58(r31)
    cmplwi r0, 0x0
    bne lbl_80057C54
    lwz r4, 0x38(r30)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    lwz r4, 0x1c(r4)
    bl SLIB_GetHeapSize
    stw r3, 0x5c(r31)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    lwz r4, 0x5c(r31)
    bl M_Alloc_Full
    stw r3, 0x58(r31)
lbl_80057C54:
    lwz r0, 0x60(r31)
    cmplwi r0, 0x0
    bne lbl_80057C88
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x50(r30)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_GetHeapSize
    stw r3, 0x6c(r31)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    lwz r4, 0x6c(r31)
    bl M_Alloc_Full
    stw r3, 0x60(r31)
lbl_80057C88:
    lwz r0, 0x64(r31)
    cmplwi r0, 0x0
    bne lbl_80057CBC
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x80(r30)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_GetHeapSize
    stw r3, 0x70(r31)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    lwz r4, 0x70(r31)
    bl M_Alloc_Full
    stw r3, 0x64(r31)
lbl_80057CBC:
    lwz r0, 0x68(r31)
    cmplwi r0, 0x0
    bne lbl_80057D04
    lwz r4, 0xe0(r30)
    cmplwi r4, 0x0
    beq lbl_80057D04
    lwz r0, 0x50(r30)
    cmplw r4, r0
    beq lbl_80057D04
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_GetHeapSize
    stw r3, 0x74(r31)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    lwz r4, 0x74(r31)
    bl M_Alloc_Full
    stw r3, 0x68(r31)
lbl_80057D04:
    lwz r0, 0x78(r31)
    cmplwi r0, 0x0
    bne lbl_80057D38
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x58(r30)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_GetHeapSize
    stw r3, 0x84(r31)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    lwz r4, 0x84(r31)
    bl M_Alloc_Full
    stw r3, 0x78(r31)
lbl_80057D38:
    lwz r0, 0x7c(r31)
    cmplwi r0, 0x0
    bne lbl_80057D6C
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x88(r30)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_GetHeapSize
    stw r3, 0x88(r31)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    lwz r4, 0x88(r31)
    bl M_Alloc_Full
    stw r3, 0x7c(r31)
lbl_80057D6C:
    lwz r0, 0x80(r31)
    cmplwi r0, 0x0
    bne lbl_80057DB4
    lwz r4, 0xe8(r30)
    cmplwi r4, 0x0
    beq lbl_80057DB4
    lwz r0, 0x58(r30)
    cmplw r4, r0
    beq lbl_80057DB4
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_GetHeapSize
    stw r3, 0x8c(r31)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    lwz r4, 0x8c(r31)
    bl M_Alloc_Full
    stw r3, 0x80(r31)
lbl_80057DB4:
    lwz r0, 0x90(r31)
    cmplwi r0, 0x0
    bne lbl_80057DE8
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x168(r30)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_GetHeapSize
    stw r3, 0x9c(r31)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    lwz r4, 0x9c(r31)
    bl M_Alloc_Full
    stw r3, 0x90(r31)
lbl_80057DE8:
    cmplwi r28, 0x0
    beq lbl_80057EE8
    lwz r0, 0xa8(r31)
    cmplwi r0, 0x0
    bne lbl_80057E28
    lwz r4, 0xc(r28)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    lwz r4, 0x1c(r4)
    bl SLIB_GetHeapSize
    stw r3, 0xac(r31)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    lwz r4, 0xac(r31)
    bl M_Alloc_Full
    stw r3, 0xa8(r31)
lbl_80057E28:
    lwz r0, 0xb0(r31)
    cmplwi r0, 0x0
    bne lbl_80057E54
    lwz r0, 0x38(r28)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    slwi r0, r0, 4
    stw r0, 0xb8(r31)
    lwz r4, 0xb8(r31)
    bl M_Alloc_Full
    stw r3, 0xb0(r31)
lbl_80057E54:
    lwz r0, 0xb4(r31)
    cmplwi r0, 0x0
    bne lbl_80057E80
    lwz r0, 0x40(r28)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    mulli r0, r0, 0x34
    stw r0, 0xbc(r31)
    lwz r4, 0xbc(r31)
    bl M_Alloc_Full
    stw r3, 0xb4(r31)
lbl_80057E80:
    lwz r0, 0xc0(r31)
    cmplwi r0, 0x0
    bne lbl_80057EB4
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x48(r28)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_GetHeapSize
    stw r3, 0xc8(r31)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    lwz r4, 0xc8(r31)
    bl M_Alloc_Full
    stw r3, 0xc0(r31)
lbl_80057EB4:
    lwz r0, 0xc4(r31)
    cmplwi r0, 0x0
    bne lbl_80057EE8
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x4c(r28)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_GetHeapSize
    stw r3, 0xcc(r31)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    lwz r4, 0xcc(r31)
    bl M_Alloc_Full
    stw r3, 0xc4(r31)
lbl_80057EE8:
    addi r27, r27, 0x1
    addi r31, r31, 0xd0
    cmpwi r27, 0x5
    blt lbl_80057A48
    lmw r27, 0xc(r1)
    li r3, 0x0
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80057F10() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    lis r7, lbl_80228A28@ha
    stw r0, 0x24(r1)
    lis r6, lbl_80228A5C@ha
    addi r5, r4, lbl_802261D8@l
    stmw r27, 0xc(r1)
    addi r31, r7, lbl_80228A28@l
    mulli r7, r3, 0xd0
    addi r0, r6, lbl_80228A5C@l
    add r30, r0, r7
    lwz r29, 0x2220(r5)
    lwz r4, 0x30(r31)
    lwz r3, 0x16c(r29)
    lwz r28, 0x2224(r5)
    cmplwi r3, 0x0
    lwz r27, 0x3c(r4)
    beq lbl_80057F64
    li r4, 0x0
    bl fn_80067C50
lbl_80057F64:
    lwz r3, 0x170(r29)
    cmplwi r3, 0x0
    beq lbl_80057F78
    li r4, 0x0
    bl fn_80067C50
lbl_80057F78:
    lwz r3, 0x38(r29)
    lwz r4, 0x8(r30)
    lwz r3, 0x1c(r3)
    lwz r5, 0xc(r30)
    bl memcpy_dupe1
    lwz r3, 0x50(r29)
    lwz r4, 0x10(r30)
    lwz r5, 0x1c(r30)
    bl memcpy_dupe1
    lwz r3, 0x80(r29)
    lwz r4, 0x14(r30)
    lwz r5, 0x20(r30)
    bl memcpy_dupe1
    lwz r3, 0xe0(r29)
    cmplwi r3, 0x0
    beq lbl_80057FD0
    lwz r0, 0x50(r29)
    cmplw r3, r0
    beq lbl_80057FD0
    lwz r4, 0x18(r30)
    lwz r5, 0x24(r30)
    bl memcpy_dupe1
lbl_80057FD0:
    lwz r3, 0x58(r29)
    lwz r4, 0x28(r30)
    lwz r5, 0x34(r30)
    bl memcpy_dupe1
    lwz r3, 0x88(r29)
    lwz r4, 0x2c(r30)
    lwz r5, 0x38(r30)
    bl memcpy_dupe1
    lwz r3, 0xe8(r29)
    cmplwi r3, 0x0
    beq lbl_80058014
    lwz r0, 0x58(r29)
    cmplw r3, r0
    beq lbl_80058014
    lwz r4, 0x30(r30)
    lwz r5, 0x3c(r30)
    bl memcpy_dupe1
lbl_80058014:
    lwz r3, 0x168(r29)
    lwz r4, 0x40(r30)
    lwz r5, 0x4c(r30)
    bl memcpy_dupe1
    lwz r3, 0x16c(r29)
    cmplwi r3, 0x0
    beq lbl_80058038
    li r4, 0x1
    bl fn_80067C50
lbl_80058038:
    lwz r3, 0x170(r29)
    cmplwi r3, 0x0
    beq lbl_8005804C
    li r4, 0x1
    bl fn_80067C50
lbl_8005804C:
    lwz r3, 0x16c(r28)
    cmplwi r3, 0x0
    beq lbl_80058060
    li r4, 0x0
    bl fn_80067C50
lbl_80058060:
    lwz r3, 0x170(r28)
    cmplwi r3, 0x0
    beq lbl_80058074
    li r4, 0x0
    bl fn_80067C50
lbl_80058074:
    lwz r3, 0x38(r28)
    lwz r4, 0x58(r30)
    lwz r3, 0x1c(r3)
    lwz r5, 0x5c(r30)
    bl memcpy_dupe1
    lwz r3, 0x50(r28)
    lwz r4, 0x60(r30)
    lwz r5, 0x6c(r30)
    bl memcpy_dupe1
    lwz r3, 0x80(r28)
    lwz r4, 0x64(r30)
    lwz r5, 0x70(r30)
    bl memcpy_dupe1
    lwz r3, 0xe0(r28)
    cmplwi r3, 0x0
    beq lbl_800580CC
    lwz r0, 0x50(r28)
    cmplw r3, r0
    beq lbl_800580CC
    lwz r4, 0x68(r30)
    lwz r5, 0x74(r30)
    bl memcpy_dupe1
lbl_800580CC:
    lwz r3, 0x58(r28)
    lwz r4, 0x78(r30)
    lwz r5, 0x84(r30)
    bl memcpy_dupe1
    lwz r3, 0x88(r28)
    lwz r4, 0x7c(r30)
    lwz r5, 0x88(r30)
    bl memcpy_dupe1
    lwz r3, 0xe8(r28)
    cmplwi r3, 0x0
    beq lbl_80058110
    lwz r0, 0x58(r28)
    cmplw r3, r0
    beq lbl_80058110
    lwz r4, 0x80(r30)
    lwz r5, 0x8c(r30)
    bl memcpy_dupe1
lbl_80058110:
    lwz r3, 0x168(r28)
    lwz r4, 0x90(r30)
    lwz r5, 0x9c(r30)
    bl memcpy_dupe1
    lwz r3, 0x16c(r28)
    cmplwi r3, 0x0
    beq lbl_80058134
    li r4, 0x1
    bl fn_80067C50
lbl_80058134:
    lwz r3, 0x170(r28)
    cmplwi r3, 0x0
    beq lbl_80058148
    li r4, 0x1
    bl fn_80067C50
lbl_80058148:
    cmplwi r27, 0x0
    beq lbl_800581A4
    lwz r3, 0xc(r27)
    lwz r4, 0xa8(r30)
    lwz r3, 0x1c(r3)
    lwz r5, 0xac(r30)
    bl memcpy_dupe1
    lwz r3, 0x3c(r27)
    lwz r4, 0xb0(r30)
    lwz r5, 0xb8(r30)
    bl memcpy_dupe1
    lwz r3, 0x44(r27)
    lwz r4, 0xb4(r30)
    lwz r5, 0xbc(r30)
    bl memcpy_dupe1
    lwz r3, 0x48(r27)
    lwz r4, 0xc0(r30)
    lwz r5, 0xc8(r30)
    bl memcpy_dupe1
    lwz r3, 0x4c(r27)
    lwz r4, 0xc4(r30)
    lwz r5, 0xcc(r30)
    bl memcpy_dupe1
lbl_800581A4:
    mr r3, r29
    mr r4, r28
    mr r5, r27
    bl fn_80058A00
    lha r0, 0x6(r30)
    lwz r3, 0x30(r31)
    stw r0, 0x14(r3)
    lha r3, 0x4(r30)
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800581D8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, lbl_80228A28@ha
    lis r8, lbl_80228A5C@ha
    stw r0, 0x24(r1)
    addi r5, r5, lbl_80228A28@l
    mulli r9, r3, 0xd0
    lis r7, lbl_802261D8@ha
    stw r31, 0x1c(r1)
    addi r0, r8, lbl_80228A5C@l
    addi r3, r7, lbl_802261D8@l
    stw r30, 0x18(r1)
    add r30, r0, r9
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    lwz r5, 0x30(r5)
    lwz r29, 0x2220(r3)
    lwz r31, 0x3c(r5)
    lwz r28, 0x2224(r3)
    stw r6, 0x0(r30)
    sth r4, 0x4(r30)
    lwz r0, 0x14(r5)
    sth r0, 0x6(r30)
    lwz r4, 0x38(r29)
    lwz r3, 0x8(r30)
    lwz r4, 0x1c(r4)
    lwz r5, 0xc(r30)
    bl memcpy_dupe1
    lwz r3, 0x10(r30)
    lwz r4, 0x50(r29)
    lwz r5, 0x1c(r30)
    bl memcpy_dupe1
    lwz r3, 0x14(r30)
    lwz r4, 0x80(r29)
    lwz r5, 0x20(r30)
    bl memcpy_dupe1
    lwz r4, 0xe0(r29)
    cmplwi r4, 0x0
    beq lbl_8005828C
    lwz r0, 0x50(r29)
    cmplw r4, r0
    beq lbl_8005828C
    lwz r3, 0x18(r30)
    lwz r5, 0x24(r30)
    bl memcpy_dupe1
lbl_8005828C:
    lwz r3, 0x28(r30)
    lwz r4, 0x58(r29)
    lwz r5, 0x34(r30)
    bl memcpy_dupe1
    lwz r3, 0x2c(r30)
    lwz r4, 0x88(r29)
    lwz r5, 0x38(r30)
    bl memcpy_dupe1
    lwz r4, 0xe8(r29)
    cmplwi r4, 0x0
    beq lbl_800582D0
    lwz r0, 0x58(r29)
    cmplw r4, r0
    beq lbl_800582D0
    lwz r3, 0x30(r30)
    lwz r5, 0x3c(r30)
    bl memcpy_dupe1
lbl_800582D0:
    lwz r3, 0x40(r30)
    lwz r4, 0x168(r29)
    lwz r5, 0x4c(r30)
    bl memcpy_dupe1
    lwz r4, 0x38(r28)
    lwz r3, 0x58(r30)
    lwz r4, 0x1c(r4)
    lwz r5, 0x5c(r30)
    bl memcpy_dupe1
    lwz r3, 0x60(r30)
    lwz r4, 0x50(r28)
    lwz r5, 0x6c(r30)
    bl memcpy_dupe1
    lwz r3, 0x64(r30)
    lwz r4, 0x80(r28)
    lwz r5, 0x70(r30)
    bl memcpy_dupe1
    lwz r4, 0xe0(r28)
    cmplwi r4, 0x0
    beq lbl_80058338
    lwz r0, 0x50(r28)
    cmplw r4, r0
    beq lbl_80058338
    lwz r3, 0x68(r30)
    lwz r5, 0x74(r30)
    bl memcpy_dupe1
lbl_80058338:
    lwz r3, 0x78(r30)
    lwz r4, 0x58(r28)
    lwz r5, 0x84(r30)
    bl memcpy_dupe1
    lwz r3, 0x7c(r30)
    lwz r4, 0x88(r28)
    lwz r5, 0x88(r30)
    bl memcpy_dupe1
    lwz r4, 0xe8(r28)
    cmplwi r4, 0x0
    beq lbl_8005837C
    lwz r0, 0x58(r28)
    cmplw r4, r0
    beq lbl_8005837C
    lwz r3, 0x80(r30)
    lwz r5, 0x8c(r30)
    bl memcpy_dupe1
lbl_8005837C:
    lwz r3, 0x90(r30)
    lwz r4, 0x168(r28)
    lwz r5, 0x9c(r30)
    bl memcpy_dupe1
    cmplwi r31, 0x0
    beq lbl_800583E8
    lwz r4, 0xc(r31)
    lwz r3, 0xa8(r30)
    lwz r4, 0x1c(r4)
    lwz r5, 0xac(r30)
    bl memcpy_dupe1
    lwz r3, 0xb0(r30)
    lwz r4, 0x3c(r31)
    lwz r5, 0xb8(r30)
    bl memcpy_dupe1
    lwz r3, 0xb4(r30)
    lwz r4, 0x44(r31)
    lwz r5, 0xbc(r30)
    bl memcpy_dupe1
    lwz r3, 0xc0(r30)
    lwz r4, 0x48(r31)
    lwz r5, 0xc8(r30)
    bl memcpy_dupe1
    lwz r3, 0xc4(r30)
    lwz r4, 0x4c(r31)
    lwz r5, 0xcc(r30)
    bl memcpy_dupe1
lbl_800583E8:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80058408() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    lis r7, lbl_80228A28@ha
    stw r0, 0x24(r1)
    lis r6, lbl_80228A5C@ha
    addi r5, r4, lbl_802261D8@l
    stmw r27, 0xc(r1)
    addi r27, r7, lbl_80228A28@l
    mulli r7, r3, 0xd0
    addi r0, r6, lbl_80228A5C@l
    add r31, r0, r7
    lwz r30, 0x2220(r5)
    lwz r4, 0x30(r27)
    lwz r3, 0x16c(r30)
    lwz r29, 0x2224(r5)
    cmplwi r3, 0x0
    lwz r28, 0x3c(r4)
    beq lbl_8005845C
    li r4, 0x0
    bl fn_80067C50
lbl_8005845C:
    lwz r3, 0x170(r30)
    cmplwi r3, 0x0
    beq lbl_80058470
    li r4, 0x0
    bl fn_80067C50
lbl_80058470:
    lwz r3, 0x38(r30)
    lwz r4, 0x8(r31)
    lwz r3, 0x1c(r3)
    lwz r5, 0xc(r31)
    bl memcpy_dupe1
    lwz r0, 0x24(r30)
    clrlwi. r0, r0, 28
    bne lbl_80058528
    lwz r3, 0x50(r30)
    lwz r4, 0x10(r31)
    lwz r5, 0x1c(r31)
    bl memcpy_dupe3
    lwz r3, 0x58(r30)
    lwz r4, 0x28(r31)
    lwz r5, 0x34(r31)
    bl memcpy_dupe2
    lis r4, lbl_80228A5C@ha
    lwz r3, 0x80(r30)
    addi r4, r4, lbl_80228A5C@l
    lwz r5, 0x20(r31)
    lwz r4, 0x284(r4)
    bl memcpy_dupe3
    lis r4, lbl_80228A5C@ha
    lwz r3, 0x88(r30)
    addi r4, r4, lbl_80228A5C@l
    lwz r5, 0x38(r31)
    lwz r4, 0x29c(r4)
    bl memcpy_dupe2
    lwz r3, 0xe0(r30)
    cmplwi r3, 0x0
    beq lbl_800586A4
    lwz r0, 0x50(r30)
    cmplw r0, r3
    beq lbl_800586A4
    lis r4, lbl_80228A5C@ha
    lwz r5, 0x24(r31)
    addi r4, r4, lbl_80228A5C@l
    lwz r4, 0x288(r4)
    bl memcpy_dupe3
    lis r4, lbl_80228A5C@ha
    lwz r3, 0xe8(r30)
    addi r4, r4, lbl_80228A5C@l
    lwz r5, 0x3c(r31)
    lwz r4, 0x2a0(r4)
    bl memcpy_dupe2
    b lbl_800586A4
lbl_80058528:
    lwz r4, 0x110(r30)
    lwz r3, 0x50(r30)
    cmplw r4, r3
    bne lbl_80058588
    lwz r4, 0x10(r31)
    lwz r5, 0x1c(r31)
    bl memcpy_dupe3
    lwz r3, 0x58(r30)
    lwz r4, 0x28(r31)
    lwz r5, 0x34(r31)
    bl memcpy_dupe2
    lis r4, lbl_80228A5C@ha
    lwz r3, 0x80(r30)
    addi r4, r4, lbl_80228A5C@l
    lwz r5, 0x20(r31)
    lwz r4, 0x284(r4)
    bl memcpy_dupe3
    lis r4, lbl_80228A5C@ha
    lwz r3, 0x88(r30)
    addi r4, r4, lbl_80228A5C@l
    lwz r5, 0x38(r31)
    lwz r4, 0x29c(r4)
    bl memcpy_dupe2
    b lbl_800586A4
lbl_80058588:
    lwz r0, 0x80(r30)
    cmplw r4, r0
    bne lbl_80058628
    lis r4, lbl_80228A5C@ha
    lwz r5, 0x1c(r31)
    addi r4, r4, lbl_80228A5C@l
    lwz r4, 0x280(r4)
    bl memcpy_dupe3
    lis r4, lbl_80228A5C@ha
    lwz r3, 0x58(r30)
    addi r4, r4, lbl_80228A5C@l
    lwz r5, 0x34(r31)
    lwz r4, 0x298(r4)
    bl memcpy_dupe2
    lwz r3, 0x80(r30)
    lwz r4, 0x14(r31)
    lwz r5, 0x20(r31)
    bl memcpy_dupe3
    lwz r3, 0x88(r30)
    lwz r4, 0x2c(r31)
    lwz r5, 0x38(r31)
    bl memcpy_dupe2
    lwz r3, 0xe0(r30)
    cmplwi r3, 0x0
    beq lbl_800586A4
    lwz r0, 0x50(r30)
    cmplw r0, r3
    beq lbl_800586A4
    lis r4, lbl_80228A5C@ha
    lwz r5, 0x24(r31)
    addi r4, r4, lbl_80228A5C@l
    lwz r4, 0x288(r4)
    bl memcpy_dupe3
    lis r4, lbl_80228A5C@ha
    lwz r3, 0xe8(r30)
    addi r4, r4, lbl_80228A5C@l
    lwz r5, 0x3c(r31)
    lwz r4, 0x2a0(r4)
    bl memcpy_dupe2
    b lbl_800586A4
lbl_80058628:
    lis r4, lbl_80228A5C@ha
    lwz r5, 0x1c(r31)
    addi r4, r4, lbl_80228A5C@l
    lwz r4, 0x280(r4)
    bl memcpy_dupe3
    lis r4, lbl_80228A5C@ha
    lwz r3, 0x58(r30)
    addi r4, r4, lbl_80228A5C@l
    lwz r5, 0x34(r31)
    lwz r4, 0x298(r4)
    bl memcpy_dupe2
    lis r4, lbl_80228A5C@ha
    lwz r3, 0x80(r30)
    addi r4, r4, lbl_80228A5C@l
    lwz r5, 0x20(r31)
    lwz r4, 0x284(r4)
    bl memcpy_dupe3
    lis r4, lbl_80228A5C@ha
    lwz r3, 0x88(r30)
    addi r4, r4, lbl_80228A5C@l
    lwz r5, 0x38(r31)
    lwz r4, 0x29c(r4)
    bl memcpy_dupe2
    lwz r3, 0xe0(r30)
    lwz r4, 0x18(r31)
    lwz r5, 0x24(r31)
    bl memcpy_dupe3
    lwz r3, 0xe8(r30)
    lwz r4, 0x30(r31)
    lwz r5, 0x3c(r31)
    bl memcpy_dupe2
lbl_800586A4:
    lwz r3, 0x168(r30)
    lwz r4, 0x40(r31)
    lwz r5, 0x4c(r31)
    bl memcpy_dupe1
    lwz r3, 0x16c(r30)
    cmplwi r3, 0x0
    beq lbl_800586C8
    li r4, 0x1
    bl fn_80067C50
lbl_800586C8:
    lwz r3, 0x170(r30)
    cmplwi r3, 0x0
    beq lbl_800586DC
    li r4, 0x1
    bl fn_80067C50
lbl_800586DC:
    lwz r3, 0x16c(r29)
    cmplwi r3, 0x0
    beq lbl_800586F0
    li r4, 0x0
    bl fn_80067C50
lbl_800586F0:
    lwz r3, 0x170(r29)
    cmplwi r3, 0x0
    beq lbl_80058704
    li r4, 0x0
    bl fn_80067C50
lbl_80058704:
    lwz r3, 0x38(r29)
    lwz r4, 0x58(r31)
    lwz r3, 0x1c(r3)
    lwz r5, 0x5c(r31)
    bl memcpy_dupe1
    lwz r0, 0x24(r29)
    clrlwi. r0, r0, 28
    bne lbl_800587BC
    lwz r3, 0x50(r29)
    lwz r4, 0x60(r31)
    lwz r5, 0x6c(r31)
    bl memcpy_dupe3
    lwz r3, 0x58(r29)
    lwz r4, 0x78(r31)
    lwz r5, 0x84(r31)
    bl memcpy_dupe2
    lis r4, lbl_80228A5C@ha
    lwz r3, 0x80(r29)
    addi r4, r4, lbl_80228A5C@l
    lwz r5, 0x70(r31)
    lwz r4, 0x2d4(r4)
    bl memcpy_dupe3
    lis r4, lbl_80228A5C@ha
    lwz r3, 0x88(r29)
    addi r4, r4, lbl_80228A5C@l
    lwz r5, 0x88(r31)
    lwz r4, 0x2ec(r4)
    bl memcpy_dupe2
    lwz r3, 0xe0(r29)
    cmplwi r3, 0x0
    beq lbl_80058938
    lwz r0, 0x50(r29)
    cmplw r0, r3
    beq lbl_80058938
    lis r4, lbl_80228A5C@ha
    lwz r5, 0x74(r31)
    addi r4, r4, lbl_80228A5C@l
    lwz r4, 0x2d8(r4)
    bl memcpy_dupe3
    lis r4, lbl_80228A5C@ha
    lwz r3, 0xe8(r29)
    addi r4, r4, lbl_80228A5C@l
    lwz r5, 0x8c(r31)
    lwz r4, 0x2f0(r4)
    bl memcpy_dupe2
    b lbl_80058938
lbl_800587BC:
    lwz r4, 0x110(r29)
    lwz r3, 0x50(r29)
    cmplw r4, r3
    bne lbl_8005881C
    lwz r4, 0x60(r31)
    lwz r5, 0x6c(r31)
    bl memcpy_dupe3
    lwz r3, 0x58(r29)
    lwz r4, 0x78(r31)
    lwz r5, 0x84(r31)
    bl memcpy_dupe2
    lis r4, lbl_80228A5C@ha
    lwz r3, 0x80(r29)
    addi r4, r4, lbl_80228A5C@l
    lwz r5, 0x70(r31)
    lwz r4, 0x2d4(r4)
    bl memcpy_dupe3
    lis r4, lbl_80228A5C@ha
    lwz r3, 0x88(r29)
    addi r4, r4, lbl_80228A5C@l
    lwz r5, 0x88(r31)
    lwz r4, 0x2ec(r4)
    bl memcpy_dupe2
    b lbl_80058938
lbl_8005881C:
    lwz r0, 0x80(r29)
    cmplw r4, r0
    bne lbl_800588BC
    lis r4, lbl_80228A5C@ha
    lwz r5, 0x6c(r31)
    addi r4, r4, lbl_80228A5C@l
    lwz r4, 0x2d0(r4)
    bl memcpy_dupe3
    lis r4, lbl_80228A5C@ha
    lwz r3, 0x58(r29)
    addi r4, r4, lbl_80228A5C@l
    lwz r5, 0x84(r31)
    lwz r4, 0x2e8(r4)
    bl memcpy_dupe2
    lwz r3, 0x80(r29)
    lwz r4, 0x64(r31)
    lwz r5, 0x70(r31)
    bl memcpy_dupe3
    lwz r3, 0x88(r29)
    lwz r4, 0x7c(r31)
    lwz r5, 0x88(r31)
    bl memcpy_dupe2
    lwz r3, 0xe0(r29)
    cmplwi r3, 0x0
    beq lbl_80058938
    lwz r0, 0x50(r29)
    cmplw r0, r3
    beq lbl_80058938
    lis r4, lbl_80228A5C@ha
    lwz r5, 0x74(r31)
    addi r4, r4, lbl_80228A5C@l
    lwz r4, 0x2d8(r4)
    bl memcpy_dupe3
    lis r4, lbl_80228A5C@ha
    lwz r3, 0xe8(r29)
    addi r4, r4, lbl_80228A5C@l
    lwz r5, 0x8c(r31)
    lwz r4, 0x2f0(r4)
    bl memcpy_dupe2
    b lbl_80058938
lbl_800588BC:
    lis r4, lbl_80228A5C@ha
    lwz r5, 0x6c(r31)
    addi r4, r4, lbl_80228A5C@l
    lwz r4, 0x2d0(r4)
    bl memcpy_dupe3
    lis r4, lbl_80228A5C@ha
    lwz r3, 0x58(r29)
    addi r4, r4, lbl_80228A5C@l
    lwz r5, 0x84(r31)
    lwz r4, 0x2e8(r4)
    bl memcpy_dupe2
    lis r4, lbl_80228A5C@ha
    lwz r3, 0x80(r29)
    addi r4, r4, lbl_80228A5C@l
    lwz r5, 0x70(r31)
    lwz r4, 0x2d4(r4)
    bl memcpy_dupe3
    lis r4, lbl_80228A5C@ha
    lwz r3, 0x88(r29)
    addi r4, r4, lbl_80228A5C@l
    lwz r5, 0x88(r31)
    lwz r4, 0x2ec(r4)
    bl memcpy_dupe2
    lwz r3, 0xe0(r29)
    lwz r4, 0x68(r31)
    lwz r5, 0x74(r31)
    bl memcpy_dupe3
    lwz r3, 0xe8(r29)
    lwz r4, 0x80(r31)
    lwz r5, 0x8c(r31)
    bl memcpy_dupe2
lbl_80058938:
    lwz r3, 0x168(r29)
    lwz r4, 0x90(r31)
    lwz r5, 0x9c(r31)
    bl memcpy_dupe1
    lwz r3, 0x16c(r29)
    cmplwi r3, 0x0
    beq lbl_8005895C
    li r4, 0x1
    bl fn_80067C50
lbl_8005895C:
    lwz r3, 0x170(r29)
    cmplwi r3, 0x0
    beq lbl_80058970
    li r4, 0x1
    bl fn_80067C50
lbl_80058970:
    cmplwi r28, 0x0
    beq lbl_800589CC
    lwz r3, 0xc(r28)
    lwz r4, 0xa8(r31)
    lwz r3, 0x1c(r3)
    lwz r5, 0xac(r31)
    bl memcpy_dupe1
    lwz r3, 0x3c(r28)
    lwz r4, 0xb0(r31)
    lwz r5, 0xb8(r31)
    bl memcpy_dupe1
    lwz r3, 0x44(r28)
    lwz r4, 0xb4(r31)
    lwz r5, 0xbc(r31)
    bl memcpy_dupe1
    lwz r3, 0x48(r28)
    lwz r4, 0xc0(r31)
    lwz r5, 0xc8(r31)
    bl memcpy_dupe1
    lwz r3, 0x4c(r28)
    lwz r4, 0xc4(r31)
    lwz r5, 0xcc(r31)
    bl memcpy_dupe1
lbl_800589CC:
    mr r3, r30
    mr r4, r29
    mr r5, r28
    bl fn_80058A00
    lha r0, 0x6(r31)
    lwz r3, 0x30(r27)
    stw r0, 0x14(r3)
    lha r3, 0x4(r31)
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80058A00() {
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
    li r3, -0x1
    bl fn_800D04FC
    cmplwi r29, 0x0
    beq lbl_80058A80
    lwz r3, 0x50(r29)
    cmplwi r3, 0x0
    beq lbl_80058A44
    bl fn_80065C18
lbl_80058A44:
    lwz r3, 0x80(r29)
    cmplwi r3, 0x0
    beq lbl_80058A54
    bl fn_80065C18
lbl_80058A54:
    lwz r3, 0xb0(r29)
    cmplwi r3, 0x0
    beq lbl_80058A64
    bl fn_80065C18
lbl_80058A64:
    lwz r3, 0xe0(r29)
    cmplwi r3, 0x0
    beq lbl_80058A74
    bl fn_80065C18
lbl_80058A74:
    mr r3, r29
    li r4, 0x0
    bl fn_80054E84
lbl_80058A80:
    cmplwi r30, 0x0
    beq lbl_80058AD4
    lwz r3, 0x50(r30)
    cmplwi r3, 0x0
    beq lbl_80058A98
    bl fn_80065C18
lbl_80058A98:
    lwz r3, 0x80(r30)
    cmplwi r3, 0x0
    beq lbl_80058AA8
    bl fn_80065C18
lbl_80058AA8:
    lwz r3, 0xb0(r30)
    cmplwi r3, 0x0
    beq lbl_80058AB8
    bl fn_80065C18
lbl_80058AB8:
    lwz r3, 0xe0(r30)
    cmplwi r3, 0x0
    beq lbl_80058AC8
    bl fn_80065C18
lbl_80058AC8:
    mr r3, r30
    li r4, 0x0
    bl fn_80054E84
lbl_80058AD4:
    cmplwi r31, 0x0
    beq lbl_80058B54
    lwz r3, 0x10(r31)
    cmplwi r3, 0x0
    beq lbl_80058B04
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_80058AFC
    lfs f1, 0xac(r31)
    bl fn_80063DE4
lbl_80058AFC:
    lwz r3, 0x10(r31)
    bl fn_80065C18
lbl_80058B04:
    lwz r3, 0x14(r31)
    cmplwi r3, 0x0
    beq lbl_80058B14
    bl fn_80065C18
lbl_80058B14:
    lwz r3, 0x18(r31)
    cmplwi r3, 0x0
    beq lbl_80058B24
    bl fn_80065C18
lbl_80058B24:
    lwz r3, 0x1c(r31)
    cmplwi r3, 0x0
    beq lbl_80058B34
    bl fn_80065C18
lbl_80058B34:
    lwz r3, 0x20(r31)
    cmplwi r3, 0x0
    beq lbl_80058B44
    bl fn_80065C18
lbl_80058B44:
    lwz r3, 0x24(r31)
    cmplwi r3, 0x0
    beq lbl_80058B54
    bl fn_80065C18
lbl_80058B54:
    li r3, 0x0
    bl fn_800D04FC
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80058B78() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, lbl_80228A28@ha
    lis r8, lbl_80228A5C@ha
    stw r0, 0x24(r1)
    addi r5, r5, lbl_80228A28@l
    mulli r9, r3, 0xd0
    lis r7, lbl_802261D8@ha
    stw r31, 0x1c(r1)
    addi r0, r8, lbl_80228A5C@l
    addi r3, r7, lbl_802261D8@l
    stw r30, 0x18(r1)
    add r30, r0, r9
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    lwz r5, 0x30(r5)
    lwz r29, 0x2220(r3)
    lwz r31, 0x3c(r5)
    lwz r28, 0x2224(r3)
    stw r6, 0x0(r30)
    sth r4, 0x4(r30)
    lwz r0, 0x14(r5)
    sth r0, 0x6(r30)
    lwz r4, 0x38(r29)
    lwz r3, 0x8(r30)
    lwz r4, 0x1c(r4)
    lwz r5, 0xc(r30)
    bl memcpy_dupe1
    lwz r0, 0x24(r29)
    clrlwi. r0, r0, 28
    bne lbl_80058C18
    lwz r3, 0x10(r30)
    lwz r4, 0x50(r29)
    lwz r5, 0x1c(r30)
    bl memcpy_dupe3
    lwz r3, 0x28(r30)
    lwz r4, 0x58(r29)
    lwz r5, 0x34(r30)
    bl memcpy_dupe2
    b lbl_80058C94
lbl_80058C18:
    lwz r0, 0x110(r29)
    lwz r4, 0x50(r29)
    cmplw r0, r4
    bne lbl_80058C48
    lwz r3, 0x10(r30)
    lwz r5, 0x1c(r30)
    bl memcpy_dupe3
    lwz r3, 0x28(r30)
    lwz r4, 0x58(r29)
    lwz r5, 0x34(r30)
    bl memcpy_dupe2
    b lbl_80058C94
lbl_80058C48:
    lwz r4, 0x80(r29)
    cmplw r0, r4
    bne lbl_80058C74
    lwz r3, 0x14(r30)
    lwz r5, 0x20(r30)
    bl memcpy_dupe3
    lwz r3, 0x2c(r30)
    lwz r4, 0x88(r29)
    lwz r5, 0x38(r30)
    bl memcpy_dupe2
    b lbl_80058C94
lbl_80058C74:
    lwz r3, 0x18(r30)
    lwz r4, 0xe0(r29)
    lwz r5, 0x24(r30)
    bl memcpy_dupe3
    lwz r3, 0x30(r30)
    lwz r4, 0xe8(r29)
    lwz r5, 0x3c(r30)
    bl memcpy_dupe2
lbl_80058C94:
    lwz r3, 0x40(r30)
    lwz r4, 0x168(r29)
    lwz r5, 0x4c(r30)
    bl memcpy_dupe1
    lwz r4, 0x38(r28)
    lwz r3, 0x58(r30)
    lwz r4, 0x1c(r4)
    lwz r5, 0x5c(r30)
    bl memcpy_dupe1
    lwz r0, 0x24(r28)
    clrlwi. r0, r0, 28
    bne lbl_80058CE8
    lwz r3, 0x60(r30)
    lwz r4, 0x50(r28)
    lwz r5, 0x6c(r30)
    bl memcpy_dupe3
    lwz r3, 0x78(r30)
    lwz r4, 0x58(r28)
    lwz r5, 0x84(r30)
    bl memcpy_dupe2
    b lbl_80058D64
lbl_80058CE8:
    lwz r0, 0x110(r28)
    lwz r4, 0x50(r28)
    cmplw r0, r4
    bne lbl_80058D18
    lwz r3, 0x60(r30)
    lwz r5, 0x6c(r30)
    bl memcpy_dupe3
    lwz r3, 0x78(r30)
    lwz r4, 0x58(r28)
    lwz r5, 0x84(r30)
    bl memcpy_dupe2
    b lbl_80058D64
lbl_80058D18:
    lwz r4, 0x80(r28)
    cmplw r0, r4
    bne lbl_80058D44
    lwz r3, 0x64(r30)
    lwz r5, 0x70(r30)
    bl memcpy_dupe3
    lwz r3, 0x7c(r30)
    lwz r4, 0x88(r28)
    lwz r5, 0x88(r30)
    bl memcpy_dupe2
    b lbl_80058D64
lbl_80058D44:
    lwz r3, 0x68(r30)
    lwz r4, 0xe0(r28)
    lwz r5, 0x74(r30)
    bl memcpy_dupe3
    lwz r3, 0x80(r30)
    lwz r4, 0xe8(r28)
    lwz r5, 0x8c(r30)
    bl memcpy_dupe2
lbl_80058D64:
    lwz r3, 0x90(r30)
    lwz r4, 0x168(r28)
    lwz r5, 0x9c(r30)
    bl memcpy_dupe1
    cmplwi r31, 0x0
    beq lbl_80058DD0
    lwz r4, 0xc(r31)
    lwz r3, 0xa8(r30)
    lwz r4, 0x1c(r4)
    lwz r5, 0xac(r30)
    bl memcpy_dupe1
    lwz r3, 0xb0(r30)
    lwz r4, 0x3c(r31)
    lwz r5, 0xb8(r30)
    bl memcpy_dupe1
    lwz r3, 0xb4(r30)
    lwz r4, 0x44(r31)
    lwz r5, 0xbc(r30)
    bl memcpy_dupe1
    lwz r3, 0xc0(r30)
    lwz r4, 0x48(r31)
    lwz r5, 0xc8(r30)
    bl memcpy_dupe1
    lwz r3, 0xc4(r30)
    lwz r4, 0x4c(r31)
    lwz r5, 0xcc(r30)
    bl memcpy_dupe1
lbl_80058DD0:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void memcpy_dupe1() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl memcpy
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void memcpy_dupe2() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl memcpy
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void memcpy_dupe3() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl memcpy
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80058E50() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    mr r5, r3
    stw r0, 0x14(r1)
    beq lbl_80058E88
    clrlwi. r0, r4, 31
    beq lbl_80058E80
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x0(r5)
    b lbl_80058EFC
lbl_80058E80:
    li r3, 0x0
    b lbl_80058EFC
lbl_80058E88:
    lwz r3, 0x0(r5)
    cmpwi r3, 0xf0
    beq lbl_80058EE8
    bge lbl_80058EB0
    cmpwi r3, 0x1
    beq lbl_80058EC4
    bge lbl_80058EF8
    cmpwi r3, 0x0
    bge lbl_80058EBC
    b lbl_80058EF8
lbl_80058EB0:
    cmpwi r3, 0xf2
    bge lbl_80058EF8
    b lbl_80058EF0
lbl_80058EBC:
    addi r0, r3, 0x1
    stw r0, 0x0(r5)
lbl_80058EC4:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    bne lbl_80058EDC
    lwz r3, 0x4(r5)
    bl fn_800578E4
lbl_80058EDC:
    li r3, 0x0
    bl fn_80058F0C
    b lbl_80058EF8
lbl_80058EE8:
    li r0, 0xf1
    stw r0, 0x0(r5)
lbl_80058EF0:
    mr r3, r5
    bl TskFree
lbl_80058EF8:
    li r3, 0x0
lbl_80058EFC:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80058F0C() {
    nofralloc
    li r3, 0x0
    blr
}

asm void fn_80058F14() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r4, lbl_80228A28@ha
    lis r3, lbl_80222BA8@ha
    stw r0, 0x34(r1)
    li r0, 0x0
    stmw r24, 0x10(r1)
    addi r28, r4, lbl_80228A28@l
    addi r31, r3, lbl_80222BA8@l
    li r29, 0x0
    addi r30, r28, 0x34
    stw r0, 0x0(r28)
lbl_80058F44:
    lwz r4, 0xa8(r30)
    cmplwi r4, 0x0
    beq lbl_80058F5C
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
lbl_80058F5C:
    lwz r4, 0xb0(r30)
    cmplwi r4, 0x0
    beq lbl_80058F74
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
lbl_80058F74:
    lwz r4, 0xb4(r30)
    cmplwi r4, 0x0
    beq lbl_80058F8C
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
lbl_80058F8C:
    lwz r4, 0xc0(r30)
    cmplwi r4, 0x0
    beq lbl_80058FA4
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
lbl_80058FA4:
    lwz r4, 0xc4(r30)
    cmplwi r4, 0x0
    beq lbl_80058FBC
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
lbl_80058FBC:
    li r26, 0x0
    mr r27, r30
lbl_80058FC4:
    lwz r4, 0x8(r27)
    cmplwi r4, 0x0
    beq lbl_80058FDC
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
lbl_80058FDC:
    lwz r4, 0x40(r27)
    cmplwi r4, 0x0
    beq lbl_80058FF4
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
lbl_80058FF4:
    lwz r4, 0x44(r27)
    cmplwi r4, 0x0
    beq lbl_8005900C
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
lbl_8005900C:
    lwz r4, 0x48(r27)
    cmplwi r4, 0x0
    beq lbl_80059024
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
lbl_80059024:
    li r24, 0x0
    mr r25, r27
lbl_8005902C:
    lwz r4, 0x10(r25)
    cmplwi r4, 0x0
    beq lbl_80059040
    mr r3, r31
    bl SLIB_M_Free__FUlPv
lbl_80059040:
    lwz r4, 0x28(r25)
    cmplwi r4, 0x0
    beq lbl_80059054
    mr r3, r31
    bl SLIB_M_Free__FUlPv
lbl_80059054:
    addi r24, r24, 0x1
    addi r25, r25, 0x4
    cmpwi r24, 0x3
    blt lbl_8005902C
    addi r26, r26, 0x1
    addi r27, r27, 0x50
    cmpwi r26, 0x2
    blt lbl_80058FC4
    addi r29, r29, 0x1
    addi r30, r30, 0xd0
    cmpwi r29, 0x5
    blt lbl_80058F44
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x444(r28)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    addi r4, r28, 0x444
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x4(r4)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    lmw r24, 0x10(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800590BC() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, lbl_80228A28@ha
    stw r0, 0x24(r1)
    li r0, 0x0
    stw r31, 0x1c(r1)
    addi r31, r5, lbl_80228A28@l
    stw r30, 0x18(r1)
    addi r30, r31, 0x0
    stw r29, 0x14(r1)
    mr r29, r4
    stw r28, 0x10(r1)
    mr. r28, r3
    stw r0, 0x0(r31)
    stw r0, 0x4(r30)
    stw r0, 0x8(r30)
    stw r0, 0xc(r30)
    stw r0, 0x10(r30)
    stw r0, 0x14(r30)
    stw r0, 0x18(r30)
    stw r0, 0x1c(r30)
    stw r28, 0x30(r30)
    beq lbl_80059204
    lis r4, fn_80058E50@ha
    li r3, 0x13
    addi r4, r4, fn_80058E50@l
    li r5, 0x8
    bl TskSetPrevMalloc
    li r4, 0x0
    li r0, 0x5
    stw r4, 0x0(r3)
    addi r5, r31, 0x34
    stw r29, 0x4(r3)
    lwz r3, 0x1c(r28)
    stw r3, 0x24(r30)
    lwz r3, 0x20(r28)
    stw r3, 0x28(r30)
    lwz r3, 0x24(r28)
    stw r3, 0x2c(r30)
    mtctr r0
lbl_8005915C:
    li r3, 0x0
    li r0, -0x1
    stw r3, 0x0(r5)
    sth r0, 0x4(r5)
    stw r3, 0xa8(r5)
    stw r3, 0xb0(r5)
    stw r3, 0xb4(r5)
    stw r3, 0xc0(r5)
    stw r3, 0xc4(r5)
    stw r3, 0x8(r5)
    stw r3, 0x40(r5)
    stw r3, 0x44(r5)
    stw r3, 0x48(r5)
    stw r3, 0x10(r5)
    stw r3, 0x28(r5)
    stw r3, 0x14(r5)
    stw r3, 0x2c(r5)
    stw r3, 0x18(r5)
    stw r3, 0x30(r5)
    stw r3, 0x58(r5)
    stw r3, 0x90(r5)
    stw r3, 0x94(r5)
    stw r3, 0x98(r5)
    stw r3, 0x60(r5)
    stw r3, 0x78(r5)
    stw r3, 0x64(r5)
    stw r3, 0x7c(r5)
    stw r3, 0x68(r5)
    stw r3, 0x80(r5)
    addi r5, r5, 0xd0
    bdnz lbl_8005915C
    lis r3, lbl_80222BA8@ha
    li r4, 0xe10
    addi r3, r3, lbl_80222BA8@l
    bl F_LoadMalloc
    lis r4, lbl_80222BA8@ha
    stw r3, 0x444(r31)
    addi r3, r4, lbl_80222BA8@l
    li r4, 0xe10
    bl F_LoadMalloc
    addi r4, r31, 0x444
    stw r3, 0x4(r4)
lbl_80059204:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80059224() {
    nofralloc
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x400(r3)
    cmpwi r0, 0xff
    ble lbl_80059240
    li r0, 0xff
    stw r0, 0x400(r3)
lbl_80059240:
    lwz r0, 0x6bc(r3)
    cmpwi r0, 0xff
    ble lbl_80059254
    li r0, 0xff
    stw r0, 0x6bc(r3)
lbl_80059254:
    lwz r0, 0x978(r3)
    cmpwi r0, 0xff
    ble lbl_80059268
    li r0, 0xff
    stw r0, 0x978(r3)
lbl_80059268:
    lwz r0, 0xc34(r3)
    cmpwi r0, 0xff
    blelr
    li r0, 0xff
    stw r0, 0xc34(r3)
    blr
}

asm void fn_80059280() {
    nofralloc
    blr
}

asm void fn_80059284() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_802261D8@ha
    stw r0, 0x24(r1)
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x14(r3)
    cmplwi r0, 0x1a
    bgt lbl_80059394
    lis r4, jumptable_802097F0@ha
    slwi r0, r0, 2
    addi r4, r4, jumptable_802097F0@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    lwz r0, 0x84(r3)
    slwi r0, r0, 2
    stw r0, 0x98(r3)
    b lbl_800593A0
    lwz r4, 0x84(r3)
    lis r0, 0x4330
    stw r0, 0x8(r1)
    xoris r0, r4, 0x8000
    lfd f1, lbl_80278D68(r2)
    stw r0, 0xc(r1)
    lfs f2, lbl_80278D60(r2)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r0, 0x14(r1)
    stw r0, 0x98(r3)
    b lbl_800593A0
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lha r0, 0x4(r4)
    mulli r0, r0, 0x55
    stw r0, 0x98(r3)
    b lbl_800593A0
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lha r0, 0x4(r4)
    mulli r0, r0, 0x55
    stw r0, 0x98(r3)
    b lbl_800593A0
    lwz r4, 0x148(r3)
    lha r0, 0xc(r4)
    stw r0, 0x98(r3)
    b lbl_800593A0
    lwz r0, 0x8(r3)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_80059360
    lwz r0, 0x40(r3)
    cmpwi r0, 0x10f
    beq lbl_800593EC
lbl_80059360:
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x8(r4)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_80059388
    lwz r0, 0x40(r3)
    cmpwi r0, 0x4b
    beq lbl_800593EC
    cmpwi r0, 0x70
    beq lbl_800593EC
lbl_80059388:
    lwz r0, 0x8(r3)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_800593EC
lbl_80059394:
    lwz r4, 0x148(r3)
    lha r0, 0xc(r4)
    stw r0, 0x98(r3)
lbl_800593A0:
    lwz r0, 0x98(r3)
    cmpwi r0, 0x0
    bge lbl_800593B4
    li r0, 0x0
    stw r0, 0x98(r3)
lbl_800593B4:
    lwz r0, 0x98(r3)
    cmpwi r0, 0xff
    ble lbl_800593C8
    li r0, 0xff
    stw r0, 0x98(r3)
lbl_800593C8:
    lwz r0, 0x14(r3)
    cmpwi r0, 0x16
    beq lbl_800593EC
    bge lbl_800593E8
    cmpwi r0, 0x12
    beq lbl_800593EC
    b lbl_800593E8
    b lbl_800593EC
lbl_800593E8:
    bl fn_80029B54
lbl_800593EC:
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800593FC() {
    nofralloc
    lis r3, lbl_802261D8@ha
    addi r4, r3, lbl_802261D8@l
    lwz r3, 0x14(r4)
    subi r0, r3, 0x8
    cmplwi r0, 0x12
    bgt lbl_80059464
    lis r3, jumptable_8020985C@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020985C@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r0, 0x84(r4)
    mulli r0, r0, 0xc
    stw r0, 0x98(r4)
    b lbl_80059470
    lwz r0, 0x84(r4)
    mulli r0, r0, 0xc
    stw r0, 0x98(r4)
    b lbl_80059470
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x4(r3)
    mulli r0, r0, 0x55
    stw r0, 0x98(r4)
    b lbl_80059470
lbl_80059464:
    lwz r3, 0x148(r4)
    lha r0, 0xc(r3)
    stw r0, 0x98(r4)
lbl_80059470:
    lwz r0, 0x98(r4)
    cmpwi r0, 0x0
    bge lbl_80059484
    li r0, 0x0
    stw r0, 0x98(r4)
lbl_80059484:
    lwz r0, 0x98(r4)
    cmpwi r0, 0xff
    blelr
    li r0, 0xff
    stw r0, 0x98(r4)
    blr
}

asm void fn_8005949C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_802261D8@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    addi r31, r3, lbl_802261D8@l
    stw r30, 0x8(r1)
    lwz r0, 0x3c(r31)
    lwz r3, 0x40(r31)
    clrlwi r0, r0, 2
    cmpwi r3, 0x4b
    stw r0, 0x3c(r31)
    beq lbl_800594D8
    cmpwi r3, 0x70
    bne lbl_80059508
lbl_800594D8:
    lwz r0, 0x84(r31)
    lis r3, lbl_80201020@ha
    addi r3, r3, lbl_80201020@l
    slwi r0, r0, 1
    add r3, r3, r0
    lha r0, 0xf0(r3)
    slwi r0, r0, 4
    stw r0, 0x6bc(r31)
    bl fn_80059224
    lwz r0, 0x6bc(r31)
    stw r0, 0x98(r31)
    b lbl_800596B4
lbl_80059508:
    cmpwi r3, 0x10f
    bne lbl_80059540
    lwz r0, 0x84(r31)
    lis r3, lbl_80201020@ha
    addi r3, r3, lbl_80201020@l
    slwi r0, r0, 1
    add r3, r3, r0
    lha r0, 0xc0(r3)
    slwi r0, r0, 4
    stw r0, 0x6bc(r31)
    bl fn_80059224
    lwz r0, 0x6bc(r31)
    stw r0, 0x98(r31)
    b lbl_800596B4
lbl_80059540:
    cmpwi r3, 0x11c
    blt lbl_80059594
    cmpwi r3, 0x143
    bge lbl_80059594
    lha r0, 0x156(r31)
    li r3, 0x5
    stw r3, 0x48(r31)
    cmpwi r0, 0x5
    bne lbl_80059570
    li r0, 0x1
    stw r0, 0x4c(r31)
    b lbl_80059578
lbl_80059570:
    li r0, 0x0
    stw r0, 0x4c(r31)
lbl_80059578:
    lwz r3, 0x48(r31)
    bl fn_8005D2F4
    lwz r0, 0x8(r31)
    stw r3, 0x58(r31)
    ori r0, r0, 0x10
    stw r0, 0x8(r31)
    b lbl_800596B4
lbl_80059594:
    cmpwi r3, 0x143
    blt lbl_800595B0
    cmpwi r3, 0x159
    bge lbl_800595B0
    lwz r0, 0x6c(r31)
    stw r0, 0x6bc(r31)
    b lbl_800596B4
lbl_800595B0:
    cmpwi r3, 0x159
    blt lbl_800596B4
    subi r0, r3, 0x159
    lis r3, lbl_8020973C@ha
    mulli r30, r0, 0xc
    addi r3, r3, lbl_8020973C@l
    li r0, 0x5
    lbzx r3, r3, r30
    stw r0, 0x80(r31)
    li r0, 0x0
    sth r0, 0x158(r31)
    extsb r0, r3
    sth r0, 0x156(r31)
    bl fn_8005D2F4
    lis r4, lbl_8020973C@ha
    li r0, 0x0
    addi r4, r4, lbl_8020973C@l
    stw r3, 0x160(r31)
    add r4, r4, r30
    lbz r3, 0x3(r4)
    lbz r6, 0x1(r4)
    lbz r5, 0x2(r4)
    extsb r4, r3
    stw r6, 0x3fc(r31)
    stw r5, 0x400(r31)
    sth r4, 0x412(r31)
    sth r0, 0x414(r31)
    bl fn_8005D2F4
    lis r4, lbl_8020973C@ha
    li r0, 0x0
    addi r4, r4, lbl_8020973C@l
    stw r3, 0x41c(r31)
    add r4, r4, r30
    lbz r3, 0x6(r4)
    lbz r6, 0x4(r4)
    lbz r5, 0x5(r4)
    extsb r4, r3
    stw r6, 0x6b8(r31)
    stw r5, 0x6bc(r31)
    sth r4, 0x6ce(r31)
    sth r0, 0x6d0(r31)
    bl fn_8005D2F4
    lis r4, lbl_8020973C@ha
    li r0, 0x0
    addi r4, r4, lbl_8020973C@l
    stw r3, 0x6d8(r31)
    add r4, r4, r30
    lbz r3, 0x9(r4)
    lbz r6, 0x7(r4)
    lbz r5, 0x8(r4)
    extsb r4, r3
    stw r6, 0x974(r31)
    stw r5, 0x978(r31)
    sth r4, 0x98a(r31)
    sth r0, 0x98c(r31)
    bl fn_8005D2F4
    lis r4, lbl_8020973C@ha
    stw r3, 0x994(r31)
    addi r0, r4, lbl_8020973C@l
    add r4, r0, r30
    lbz r3, 0xa(r4)
    lbz r0, 0xb(r4)
    stw r3, 0xc30(r31)
    stw r0, 0xc34(r31)
    bl fn_80059224
lbl_800596B4:
    lwz r0, 0x14(r1)
    li r3, 0x1
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void GAME_Mission__Fi() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_802261D8@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    addi r31, r3, lbl_802261D8@l
    stw r30, 0x8(r1)
    lwz r3, 0x3c(r31)
    lwz r0, 0x40(r31)
    clrlwi r3, r3, 2
    cmplwi r0, 0x158
    stw r3, 0x3c(r31)
    bgt lbl_800598CC
    lis r3, jumptable_802098A8@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_802098A8@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r0, 0x8
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0x1
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0x7
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0xb
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0x4
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0x19
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0xa
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0x18
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0x9
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0x1b
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0x10
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0xc
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0x12
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0xe
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0x1a
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0x3
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0x5
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0xd
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0x15
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0x16
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0x2
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0x6
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0x17
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0x1d
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0x13
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0x1e
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0x1c
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0x24
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0x20
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0x21
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0x22
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0x23
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0x1f
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0x25
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0x26
    sth r0, 0x156(r31)
    b lbl_800598D4
    li r0, 0x27
    sth r0, 0x156(r31)
    b lbl_800598D4
lbl_800598CC:
    li r3, 0x1
    b lbl_80059970
lbl_800598D4:
    lwz r3, 0x40(r31)
    cmpwi r3, 0x143
    blt lbl_80059950
    cmpwi r3, 0x159
    bge lbl_80059950
    subi r0, r3, 0x143
    lis r3, lbl_80209710@ha
    slwi r30, r0, 1
    li r4, 0x0
    addi r3, r3, lbl_80209710@l
    li r0, 0x64
    lbzx r3, r3, r30
    stw r4, 0x64(r31)
    stw r3, 0x60(r31)
    stw r0, 0x68(r31)
    bl fn_8005D2F4
    lis r4, lbl_80209710@ha
    li r0, 0x78
    addi r4, r4, lbl_80209710@l
    stw r3, 0x70(r31)
    add r3, r4, r30
    lbz r3, 0x1(r3)
    stw r0, 0x74(r31)
    stw r3, 0x6c(r31)
    bl HSD_Rand
    clrlwi r0, r3, 16
    mulli r0, r0, 0x7
    srawi r0, r0, 16
    addze r3, r0
    addi r0, r3, 0x1
    stw r0, 0x78(r31)
lbl_80059950:
    li r0, 0x0
    lha r3, 0x156(r31)
    sth r0, 0x158(r31)
    bl fn_8005D2F4
    li r0, 0x0
    stw r3, 0x160(r31)
    li r3, 0x1
    stw r0, 0x3fc(r31)
lbl_80059970:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80059988() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    lis r3, lbl_802231E8@ha
    lis r6, lbl_802261D8@ha
    stw r0, 0x54(r1)
    addi r3, r3, lbl_802231E8@l
    stmw r22, 0x28(r1)
    addi r31, r6, lbl_802261D8@l
    mr r28, r4
    mr r29, r5
    lwz r12, 0x84(r31)
    lha r11, 0x4(r3)
    cmpwi r12, 0x20
    blt lbl_800599C4
    li r12, 0x1f
lbl_800599C4:
    lis r3, 0x4000
    lwz r5, 0x8(r31)
    subi r4, r3, 0x9f
    li r0, 0x64
    li r9, 0x0
    li r3, -0x1
    and r4, r5, r4
    sth r3, 0x412(r31)
    li r8, 0x1
    li r30, 0x1
    stw r4, 0x8(r31)
    sth r3, 0x6ce(r31)
    sth r3, 0x98a(r31)
    sth r0, 0x184(r31)
    sth r0, 0x440(r31)
    sth r0, 0x6fc(r31)
    sth r0, 0x9b8(r31)
    stw r9, 0x164(r31)
    stw r9, 0x420(r31)
    stw r9, 0x6dc(r31)
    stw r9, 0x998(r31)
    stw r9, 0x0(r29)
    stw r8, 0x0(r28)
    lwz r0, 0x84(r31)
    cmplwi r0, 0x1f
    bgt lbl_8005A98C
    lis r3, jumptable_80209E0C@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80209E0C@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r11, 0xd
    li r10, 0x8
    lis r7, 0x80
    li r6, 0x2
    li r5, 0x7
    li r4, 0x5
    li r3, 0xc8
    li r0, 0x80
    stw r11, 0x80(r31)
    stw r10, 0x1e4(r31)
    stw r9, 0x1f0(r31)
    stw r7, 0x1fc(r31)
    stw r8, 0x1e8(r31)
    stw r6, 0x1f4(r31)
    stw r9, 0x200(r31)
    stw r5, 0x1ec(r31)
    stw r9, 0x1f8(r31)
    stw r9, 0x204(r31)
    stw r4, 0x4a0(r31)
    stw r9, 0x4ac(r31)
    stw r9, 0x4b8(r31)
    stw r9, 0x4a4(r31)
    stw r9, 0x4b0(r31)
    stw r9, 0x4bc(r31)
    stw r9, 0x4a8(r31)
    stw r9, 0x4b4(r31)
    stw r9, 0x4c0(r31)
    sth r3, 0x440(r31)
    stw r0, 0x6bc(r31)
    bl fn_80059224
    li r3, 0x1
    li r0, 0x3
    stw r3, 0x0(r29)
    li r30, 0x3
    stw r0, 0x0(r28)
    lwz r0, 0x8(r31)
    ori r0, r0, 0x80
    stw r0, 0x8(r31)
    b lbl_8005A98C
    li r5, 0x1c
    li r4, 0x2
    li r3, 0x22
    li r0, 0x90
    stw r5, 0x80(r31)
    sth r8, 0x156(r31)
    sth r4, 0x158(r31)
    stw r9, 0x160(r31)
    stw r9, 0x3fc(r31)
    sth r3, 0x412(r31)
    sth r9, 0x414(r31)
    stw r9, 0x41c(r31)
    stw r8, 0x6b8(r31)
    stw r0, 0x6bc(r31)
    bl fn_80059224
    b lbl_8005A98C
    li r10, 0x10
    lis r6, 0x80
    li r7, 0x8
    li r5, 0x7
    li r4, 0x1b
    li r3, 0xc
    li r0, 0x40
    stw r10, 0x80(r31)
    stw r7, 0x1e4(r31)
    stw r9, 0x1f0(r31)
    stw r6, 0x1fc(r31)
    stw r8, 0x1e8(r31)
    stw r8, 0x1f4(r31)
    stw r9, 0x200(r31)
    stw r5, 0x1ec(r31)
    stw r9, 0x1f8(r31)
    stw r9, 0x204(r31)
    stw r10, 0x4a0(r31)
    stw r9, 0x4ac(r31)
    stw r6, 0x4b8(r31)
    stw r4, 0x4a4(r31)
    stw r9, 0x4b0(r31)
    stw r9, 0x4bc(r31)
    stw r3, 0x4a8(r31)
    stw r9, 0x4b4(r31)
    stw r9, 0x4c0(r31)
    stw r0, 0x6bc(r31)
    bl fn_80059224
    li r3, 0x1
    li r0, 0x3
    stw r3, 0x0(r29)
    li r30, 0x4
    stw r0, 0x0(r28)
    b lbl_8005A98C
    li r11, 0x10
    li r10, 0x8
    lis r7, 0x80
    li r6, 0x7
    li r5, 0xa
    li r4, 0x9
    li r3, 0x18
    li r0, 0x60
    stw r11, 0x80(r31)
    stw r10, 0x1e4(r31)
    stw r9, 0x1f0(r31)
    stw r7, 0x1fc(r31)
    stw r8, 0x1e8(r31)
    stw r8, 0x1f4(r31)
    stw r9, 0x200(r31)
    stw r6, 0x1ec(r31)
    stw r9, 0x1f8(r31)
    stw r9, 0x204(r31)
    stw r5, 0x4a0(r31)
    stw r9, 0x4ac(r31)
    stw r9, 0x4b8(r31)
    stw r4, 0x4a4(r31)
    stw r9, 0x4b0(r31)
    stw r9, 0x4bc(r31)
    stw r3, 0x4a8(r31)
    stw r9, 0x4b4(r31)
    stw r9, 0x4c0(r31)
    stw r0, 0x6bc(r31)
    bl fn_80059224
    li r3, 0x1
    li r0, 0x3
    stw r3, 0x0(r29)
    li r30, 0x4
    stw r0, 0x0(r28)
    b lbl_8005A98C
    li r11, 0x10
    li r10, 0x8
    lis r7, 0x80
    li r6, 0x7
    li r5, 0x4
    li r4, 0xb
    li r3, 0x19
    li r0, 0x80
    stw r11, 0x80(r31)
    stw r10, 0x1e4(r31)
    stw r9, 0x1f0(r31)
    stw r7, 0x1fc(r31)
    stw r8, 0x1e8(r31)
    stw r8, 0x1f4(r31)
    stw r9, 0x200(r31)
    stw r6, 0x1ec(r31)
    stw r9, 0x1f8(r31)
    stw r9, 0x204(r31)
    stw r5, 0x4a0(r31)
    stw r9, 0x4ac(r31)
    stw r9, 0x4b8(r31)
    stw r4, 0x4a4(r31)
    stw r9, 0x4b0(r31)
    stw r9, 0x4bc(r31)
    stw r3, 0x4a8(r31)
    stw r9, 0x4b4(r31)
    stw r9, 0x4c0(r31)
    stw r0, 0x6bc(r31)
    bl fn_80059224
    li r3, 0x1
    li r0, 0x3
    stw r3, 0x0(r29)
    li r30, 0x4
    stw r0, 0x0(r28)
    b lbl_8005A98C
    li r11, 0x10
    li r10, 0x8
    lis r7, 0x80
    li r6, 0x7
    li r5, 0x22
    li r4, 0x21
    li r3, 0x20
    li r0, 0x90
    stw r11, 0x80(r31)
    stw r10, 0x1e4(r31)
    stw r9, 0x1f0(r31)
    stw r7, 0x1fc(r31)
    stw r8, 0x1e8(r31)
    stw r8, 0x1f4(r31)
    stw r9, 0x200(r31)
    stw r6, 0x1ec(r31)
    stw r9, 0x1f8(r31)
    stw r9, 0x204(r31)
    stw r5, 0x4a0(r31)
    stw r9, 0x4ac(r31)
    stw r9, 0x4b8(r31)
    stw r4, 0x4a4(r31)
    stw r9, 0x4b0(r31)
    stw r9, 0x4bc(r31)
    stw r3, 0x4a8(r31)
    stw r9, 0x4b4(r31)
    stw r9, 0x4c0(r31)
    stw r0, 0x6bc(r31)
    bl fn_80059224
    li r3, 0x1
    li r0, 0x3
    stw r3, 0x0(r29)
    li r30, 0x4
    stw r0, 0x0(r28)
    b lbl_8005A98C
    li r5, 0x10
    li r4, 0x8
    lis r3, 0x80
    li r0, 0x90
    stw r5, 0x80(r31)
    sth r4, 0x156(r31)
    sth r9, 0x158(r31)
    stw r3, 0x160(r31)
    stw r9, 0x3fc(r31)
    sth r8, 0x412(r31)
    sth r8, 0x414(r31)
    stw r9, 0x41c(r31)
    stw r8, 0x6b8(r31)
    stw r0, 0x6bc(r31)
    bl fn_80059224
    b lbl_8005A98C
    li r5, 0xe
    li r4, 0x18
    li r3, 0x20
    li r0, 0x80
    stw r5, 0x80(r31)
    sth r4, 0x156(r31)
    sth r9, 0x158(r31)
    stw r9, 0x160(r31)
    stw r9, 0x3fc(r31)
    sth r3, 0x412(r31)
    sth r9, 0x414(r31)
    stw r9, 0x41c(r31)
    stw r8, 0x6b8(r31)
    stw r0, 0x6bc(r31)
    bl fn_80059224
    b lbl_8005A98C
    li r5, 0xe
    li r4, 0xb
    li r3, 0x21
    li r0, 0x80
    stw r5, 0x80(r31)
    sth r4, 0x156(r31)
    sth r9, 0x158(r31)
    stw r9, 0x160(r31)
    stw r9, 0x3fc(r31)
    sth r3, 0x412(r31)
    sth r9, 0x414(r31)
    stw r9, 0x41c(r31)
    stw r8, 0x6b8(r31)
    stw r0, 0x6bc(r31)
    bl fn_80059224
    b lbl_8005A98C
    li r10, 0x1f
    lis r6, 0x80
    li r8, 0x12
    li r7, 0xe
    li r5, 0x1a
    li r4, 0x22
    li r3, 0x23
    li r0, 0xa0
    stw r10, 0x80(r31)
    stw r8, 0x1e4(r31)
    stw r9, 0x1f0(r31)
    stw r9, 0x1fc(r31)
    stw r7, 0x1e8(r31)
    stw r9, 0x1f4(r31)
    stw r6, 0x200(r31)
    stw r5, 0x1ec(r31)
    stw r9, 0x1f8(r31)
    stw r9, 0x204(r31)
    stw r10, 0x4a0(r31)
    stw r9, 0x4ac(r31)
    stw r9, 0x4b8(r31)
    stw r4, 0x4a4(r31)
    stw r9, 0x4b0(r31)
    stw r9, 0x4bc(r31)
    stw r3, 0x4a8(r31)
    stw r9, 0x4b4(r31)
    stw r6, 0x4c0(r31)
    stw r0, 0x6bc(r31)
    bl fn_80059224
    li r3, 0x1
    li r0, 0x3
    stw r3, 0x0(r29)
    li r30, 0x4
    stw r0, 0x0(r28)
    b lbl_8005A98C
    lwz r11, 0x8c(r31)
    li r6, 0x20
    lwz r10, lbl_80278D58(r2)
    li r0, 0xb0
    addi r5, r11, 0x1
    lwz r7, lbl_80278D5C(r2)
    subfc r3, r5, r8
    stw r10, 0x8(r1)
    srwi r3, r8, 31
    srwi r4, r5, 31
    subfe r3, r3, r4
    stw r7, 0xc(r1)
    andc r3, r5, r3
    slwi r4, r11, 2
    addi r5, r1, 0x8
    stw r6, 0x80(r31)
    slwi r3, r3, 2
    lwzx r4, r5, r4
    lwzx r3, r5, r3
    sth r4, 0x156(r31)
    sth r9, 0x158(r31)
    stw r9, 0x160(r31)
    stw r9, 0x3fc(r31)
    sth r3, 0x412(r31)
    sth r9, 0x414(r31)
    stw r9, 0x41c(r31)
    stw r8, 0x6b8(r31)
    stw r0, 0x6bc(r31)
    bl fn_80059224
    b lbl_8005A98C
    li r5, 0xe
    lis r4, 0x80
    li r3, 0x21
    li r0, 0x80
    stw r5, 0x80(r31)
    sth r5, 0x156(r31)
    sth r9, 0x158(r31)
    stw r4, 0x160(r31)
    stw r9, 0x3fc(r31)
    sth r3, 0x412(r31)
    sth r9, 0x414(r31)
    stw r9, 0x41c(r31)
    stw r8, 0x6b8(r31)
    stw r0, 0x6bc(r31)
    bl fn_80059224
    b lbl_8005A98C
    li r6, 0xe
    li r5, 0x1a
    li r4, 0x23
    lis r3, 0x80
    li r0, 0x80
    stw r6, 0x80(r31)
    sth r5, 0x156(r31)
    sth r9, 0x158(r31)
    stw r9, 0x160(r31)
    stw r9, 0x3fc(r31)
    sth r4, 0x412(r31)
    sth r9, 0x414(r31)
    stw r3, 0x41c(r31)
    stw r8, 0x6b8(r31)
    stw r0, 0x6bc(r31)
    bl fn_80059224
    b lbl_8005A98C
    li r5, 0xe
    li r4, 0x12
    li r3, 0x20
    li r0, 0x80
    stw r5, 0x80(r31)
    sth r4, 0x156(r31)
    sth r9, 0x158(r31)
    stw r9, 0x160(r31)
    stw r9, 0x3fc(r31)
    sth r3, 0x412(r31)
    sth r9, 0x414(r31)
    stw r9, 0x41c(r31)
    stw r8, 0x6b8(r31)
    stw r0, 0x6bc(r31)
    bl fn_80059224
    b lbl_8005A98C
    lis r7, 0x80
    li r11, 0x1f
    li r10, 0x12
    li r8, 0xe
    li r6, 0x1a
    li r5, 0x21
    li r4, 0x23
    li r3, 0x20
    li r0, 0x80
    stw r11, 0x80(r31)
    stw r10, 0x1e4(r31)
    stw r9, 0x1f0(r31)
    stw r9, 0x1fc(r31)
    stw r8, 0x1e8(r31)
    stw r9, 0x1f4(r31)
    stw r7, 0x200(r31)
    stw r6, 0x1ec(r31)
    stw r9, 0x1f8(r31)
    stw r9, 0x204(r31)
    stw r5, 0x4a0(r31)
    stw r9, 0x4ac(r31)
    stw r9, 0x4b8(r31)
    stw r4, 0x4a4(r31)
    stw r9, 0x4b0(r31)
    stw r7, 0x4bc(r31)
    stw r3, 0x4a8(r31)
    stw r9, 0x4b4(r31)
    stw r9, 0x4c0(r31)
    stw r0, 0x6bc(r31)
    bl fn_80059224
    li r3, 0x1
    li r0, 0x3
    stw r3, 0x0(r29)
    li r30, 0x4
    stw r0, 0x0(r28)
    b lbl_8005A98C
    li r10, 0x4
    li r8, 0x12
    li r7, 0xe
    lis r6, 0x80
    li r5, 0x1a
    li r4, 0x13
    li r3, 0xfa
    li r0, 0xc0
    stw r10, 0x80(r31)
    stw r8, 0x1e4(r31)
    stw r9, 0x1f0(r31)
    stw r9, 0x1fc(r31)
    stw r7, 0x1e8(r31)
    stw r9, 0x1f4(r31)
    stw r6, 0x200(r31)
    stw r5, 0x1ec(r31)
    stw r9, 0x1f8(r31)
    stw r9, 0x204(r31)
    stw r4, 0x4a0(r31)
    stw r9, 0x4ac(r31)
    stw r9, 0x4b8(r31)
    stw r9, 0x4a4(r31)
    stw r9, 0x4b0(r31)
    stw r9, 0x4bc(r31)
    stw r9, 0x4a8(r31)
    stw r9, 0x4b4(r31)
    stw r9, 0x4c0(r31)
    sth r3, 0x440(r31)
    stw r0, 0x6bc(r31)
    bl fn_80059224
    li r3, 0x1
    li r0, 0x3
    stw r3, 0x0(r29)
    li r30, 0x4
    stw r0, 0x0(r28)
    b lbl_8005A98C
    li r10, 0x10
    li r8, 0x12
    li r7, 0xe
    lis r6, 0x80
    li r5, 0x1a
    li r4, 0x1d
    li r3, 0xfa
    li r0, 0xa0
    stw r10, 0x80(r31)
    stw r8, 0x1e4(r31)
    stw r9, 0x1f0(r31)
    stw r9, 0x1fc(r31)
    stw r7, 0x1e8(r31)
    stw r9, 0x1f4(r31)
    stw r6, 0x200(r31)
    stw r5, 0x1ec(r31)
    stw r9, 0x1f8(r31)
    stw r9, 0x204(r31)
    stw r4, 0x4a0(r31)
    stw r9, 0x4ac(r31)
    stw r9, 0x4b8(r31)
    stw r9, 0x4a4(r31)
    stw r9, 0x4b0(r31)
    stw r9, 0x4bc(r31)
    stw r9, 0x4a8(r31)
    stw r9, 0x4b4(r31)
    stw r9, 0x4c0(r31)
    sth r3, 0x440(r31)
    stw r0, 0x6bc(r31)
    bl fn_80059224
    li r3, 0x1
    li r0, 0x3
    stw r3, 0x0(r29)
    li r30, 0x4
    stw r0, 0x0(r28)
    b lbl_8005A98C
    li r3, 0x70
    li r7, 0x4
    li r6, 0x1c
    lis r5, 0x80
    li r4, 0x22
    li r0, 0x21
    stw r7, 0x80(r31)
    sth r6, 0x156(r31)
    sth r9, 0x158(r31)
    stw r5, 0x160(r31)
    stw r9, 0x3fc(r31)
    sth r4, 0x412(r31)
    sth r9, 0x414(r31)
    stw r9, 0x41c(r31)
    stw r8, 0x6b8(r31)
    stw r3, 0x6bc(r31)
    sth r0, 0x6ce(r31)
    sth r9, 0x6d0(r31)
    stw r9, 0x6d8(r31)
    stw r8, 0x974(r31)
    stw r3, 0x978(r31)
    bl fn_80059224
    li r0, 0x2
    stw r0, 0x0(r28)
    b lbl_8005A98C
    li r3, 0x70
    li r7, 0x4
    li r6, 0x24
    li r5, 0x23
    lis r4, 0x80
    li r0, 0x20
    stw r7, 0x80(r31)
    sth r6, 0x156(r31)
    sth r9, 0x158(r31)
    stw r9, 0x160(r31)
    stw r9, 0x3fc(r31)
    sth r5, 0x412(r31)
    sth r9, 0x414(r31)
    stw r4, 0x41c(r31)
    stw r8, 0x6b8(r31)
    stw r3, 0x6bc(r31)
    sth r0, 0x6ce(r31)
    sth r9, 0x6d0(r31)
    stw r9, 0x6d8(r31)
    stw r8, 0x974(r31)
    stw r3, 0x978(r31)
    bl fn_80059224
    li r0, 0x2
    stw r0, 0x0(r28)
    b lbl_8005A98C
    li r6, 0x11
    li r5, 0x1c
    lis r4, 0x80
    li r3, 0x5
    li r0, 0x70
    stw r6, 0x80(r31)
    sth r5, 0x156(r31)
    sth r9, 0x158(r31)
    stw r4, 0x160(r31)
    stw r9, 0x3fc(r31)
    sth r3, 0x412(r31)
    sth r9, 0x414(r31)
    stw r9, 0x41c(r31)
    stw r8, 0x6b8(r31)
    stw r0, 0x6bc(r31)
    bl fn_80059224
    b lbl_8005A98C
    li r3, 0x80
    li r11, 0x11
    li r10, 0x1c
    lis r7, 0x80
    li r6, 0x24
    li r5, 0x40
    li r4, 0x17
    li r0, 0x5
    stw r11, 0x80(r31)
    sth r10, 0x156(r31)
    sth r9, 0x158(r31)
    stw r7, 0x160(r31)
    stw r9, 0x3fc(r31)
    sth r6, 0x412(r31)
    sth r9, 0x414(r31)
    stw r9, 0x41c(r31)
    stw r9, 0x6b8(r31)
    stw r5, 0x6bc(r31)
    sth r4, 0x6ce(r31)
    sth r9, 0x6d0(r31)
    stw r9, 0x6d8(r31)
    stw r8, 0x974(r31)
    stw r3, 0x978(r31)
    sth r0, 0x98a(r31)
    sth r9, 0x98c(r31)
    stw r9, 0x994(r31)
    stw r8, 0xc30(r31)
    stw r3, 0xc34(r31)
    bl fn_80059224
    li r0, 0x2
    stw r0, 0x0(r28)
    b lbl_8005A98C
    li r10, 0xe
    li r8, 0x1c
    lis r7, 0x80
    li r6, 0x24
    li r5, 0x17
    li r4, 0x3
    li r3, 0xd
    li r0, 0x9f
    stw r10, 0x80(r31)
    stw r8, 0x1e4(r31)
    stw r9, 0x1f0(r31)
    stw r7, 0x1fc(r31)
    stw r6, 0x1e8(r31)
    stw r9, 0x1f4(r31)
    stw r9, 0x200(r31)
    stw r9, 0x1ec(r31)
    stw r9, 0x1f8(r31)
    stw r9, 0x204(r31)
    stw r5, 0x4a0(r31)
    stw r9, 0x4ac(r31)
    stw r9, 0x4b8(r31)
    stw r4, 0x4a4(r31)
    stw r9, 0x4b0(r31)
    stw r9, 0x4bc(r31)
    stw r3, 0x4a8(r31)
    stw r9, 0x4b4(r31)
    stw r9, 0x4c0(r31)
    stw r0, 0x6bc(r31)
    bl fn_80059224
    li r3, 0x1
    li r0, 0x3
    stw r3, 0x0(r29)
    li r30, 0x4
    stw r0, 0x0(r28)
    b lbl_8005A98C
    li r5, 0xe
    li r4, 0x24
    li r3, 0xd
    li r0, 0xa0
    stw r5, 0x80(r31)
    sth r4, 0x156(r31)
    sth r9, 0x158(r31)
    stw r9, 0x160(r31)
    stw r9, 0x3fc(r31)
    sth r3, 0x412(r31)
    sth r9, 0x414(r31)
    stw r9, 0x41c(r31)
    stw r8, 0x6b8(r31)
    stw r0, 0x6bc(r31)
    bl fn_80059224
    b lbl_8005A98C
    li r6, 0xe
    li r5, 0x1c
    lis r4, 0x80
    li r3, 0x3
    li r0, 0xb0
    stw r6, 0x80(r31)
    sth r5, 0x156(r31)
    sth r9, 0x158(r31)
    stw r4, 0x160(r31)
    stw r9, 0x3fc(r31)
    sth r3, 0x412(r31)
    sth r9, 0x414(r31)
    stw r9, 0x41c(r31)
    stw r8, 0x6b8(r31)
    stw r0, 0x6bc(r31)
    bl fn_80059224
    b lbl_8005A98C
    lwz r29, 0x8c(r31)
    li r3, 0x3
    lis r7, lbl_8020133C@ha
    lis r24, lbl_80201140@ha
    addi r6, r29, 0x1
    li r4, 0xd
    subfc r0, r6, r3
    addi r23, r7, lbl_8020133C@l
    srwi r0, r3, 31
    srwi r5, r6, 31
    subfe r5, r0, r5
    lwz r22, 0x0(r23)
    andc r10, r6, r5
    lwz r7, 0x4(r23)
    addi r26, r10, 0x1
    lwz r6, 0x8(r23)
    subfc r5, r26, r3
    lwz r5, 0xc(r23)
    srwi r23, r26, 31
    li r27, 0x2
    subfe r25, r0, r23
    addi r24, r24, lbl_80201140@l
    slwi r23, r11, 6
    slwi r12, r12, 1
    add r24, r24, r23
    andc r11, r26, r25
    addi r25, r11, 0x1
    stw r6, 0x18(r1)
    subfc r26, r25, r3
    lhax r12, r24, r12
    srwi r26, r25, 31
    stw r7, 0x14(r1)
    slwi r7, r12, 4
    slwi r23, r29, 2
    subfe r0, r0, r26
    stw r22, 0x10(r1)
    andc r0, r25, r0
    addi r12, r1, 0x10
    stw r5, 0x1c(r1)
    slwi r6, r11, 2
    slwi r10, r10, 2
    slwi r0, r0, 2
    lwzx r11, r12, r23
    lwzx r10, r12, r10
    lwzx r5, r12, r6
    lwzx r0, r12, r0
    stw r4, 0x80(r31)
    sth r11, 0x156(r31)
    sth r9, 0x158(r31)
    stw r9, 0x160(r31)
    stw r9, 0x3fc(r31)
    sth r10, 0x412(r31)
    sth r9, 0x414(r31)
    stw r9, 0x41c(r31)
    stw r8, 0x6b8(r31)
    stw r7, 0x6bc(r31)
    sth r5, 0x6ce(r31)
    sth r9, 0x6d0(r31)
    stw r9, 0x6d8(r31)
    stw r27, 0x974(r31)
    stw r7, 0x978(r31)
    sth r0, 0x98a(r31)
    sth r9, 0x98c(r31)
    stw r9, 0x994(r31)
    stw r3, 0xc30(r31)
    stw r7, 0xc34(r31)
    bl fn_80059224
    li r0, 0x2
    stw r0, 0x0(r28)
    b lbl_8005A98C
    lis r3, lbl_80201140@ha
    li r5, 0x14
    slwi r4, r11, 6
    li r7, 0x12
    addi r3, r3, lbl_80201140@l
    slwi r0, r12, 1
    add r3, r3, r4
    li r6, 0x1a
    lhax r0, r3, r0
    li r4, 0xe
    lis r3, 0x80
    stw r5, 0x80(r31)
    slwi r5, r0, 4
    extrwi r0, r0, 1, 4
    add r0, r0, r5
    sth r7, 0x156(r31)
    srawi r5, r0, 1
    srawi r0, r0, 1
    sth r9, 0x158(r31)
    stw r9, 0x160(r31)
    stw r9, 0x3fc(r31)
    sth r6, 0x412(r31)
    sth r9, 0x414(r31)
    stw r9, 0x41c(r31)
    stw r8, 0x6b8(r31)
    stw r5, 0x6bc(r31)
    sth r4, 0x6ce(r31)
    sth r9, 0x6d0(r31)
    stw r3, 0x6d8(r31)
    stw r8, 0x974(r31)
    stw r0, 0x978(r31)
    bl fn_80059224
    li r0, 0x2
    stw r0, 0x0(r28)
    b lbl_8005A98C
    lis r3, lbl_80201140@ha
    li r6, 0x3
    slwi r4, r11, 6
    li r5, 0x4
    addi r3, r3, lbl_80201140@l
    slwi r0, r12, 1
    add r3, r3, r4
    li r4, 0x19
    lhax r0, r3, r0
    stw r6, 0x80(r31)
    slwi r0, r0, 4
    sth r5, 0x156(r31)
    sth r9, 0x158(r31)
    stw r9, 0x160(r31)
    stw r9, 0x3fc(r31)
    sth r4, 0x412(r31)
    sth r9, 0x414(r31)
    stw r9, 0x41c(r31)
    stw r8, 0x6b8(r31)
    stw r0, 0x6bc(r31)
    bl fn_80059224
    b lbl_8005A98C
    lis r3, lbl_80201140@ha
    li r6, 0x8
    slwi r4, r11, 6
    li r5, 0x2
    addi r3, r3, lbl_80201140@l
    slwi r0, r12, 1
    add r3, r3, r4
    li r4, 0x6
    lhax r0, r3, r0
    stw r6, 0x80(r31)
    slwi r0, r0, 4
    sth r5, 0x156(r31)
    sth r9, 0x158(r31)
    stw r9, 0x160(r31)
    stw r9, 0x3fc(r31)
    sth r4, 0x412(r31)
    sth r8, 0x414(r31)
    stw r9, 0x41c(r31)
    stw r8, 0x6b8(r31)
    stw r0, 0x6bc(r31)
    bl fn_80059224
    lwz r3, 0x8(r31)
    lis r0, 0x4200
    stw r0, 0x420(r31)
    li r0, 0x1
    ori r3, r3, 0x8
    stw r3, 0x8(r31)
    stw r0, 0x0(r28)
    b lbl_8005A98C
    lis r4, lbl_80201140@ha
    lis r3, 0x5555
    slwi r5, r11, 6
    li r10, 0x5
    addi r4, r4, lbl_80201140@l
    slwi r0, r12, 1
    add r4, r4, r5
    li r7, 0xd
    lhax r0, r4, r0
    li r6, 0x4
    addi r5, r3, 0x5556
    li r3, 0x19
    slwi r4, r0, 4
    li r0, 0xb
    mulhw r5, r5, r4
    stw r10, 0x80(r31)
    sth r7, 0x156(r31)
    sth r9, 0x158(r31)
    srwi r4, r5, 31
    add r4, r5, r4
    stw r9, 0x160(r31)
    stw r9, 0x3fc(r31)
    sth r6, 0x412(r31)
    sth r9, 0x414(r31)
    stw r9, 0x41c(r31)
    stw r8, 0x6b8(r31)
    stw r4, 0x6bc(r31)
    sth r3, 0x6ce(r31)
    sth r9, 0x6d0(r31)
    stw r9, 0x6d8(r31)
    stw r8, 0x974(r31)
    stw r4, 0x978(r31)
    sth r0, 0x98a(r31)
    sth r9, 0x98c(r31)
    stw r9, 0x994(r31)
    stw r8, 0xc30(r31)
    stw r4, 0xc34(r31)
    bl fn_80059224
    li r0, 0x2
    stw r0, 0x0(r28)
    b lbl_8005A98C
    lis r4, lbl_80201140@ha
    lis r3, 0x5555
    slwi r5, r11, 6
    li r10, 0x13
    addi r4, r4, lbl_80201140@l
    slwi r0, r12, 1
    add r4, r4, r5
    li r7, 0x17
    lhax r0, r4, r0
    li r6, 0x7
    addi r5, r3, 0x5556
    li r3, 0x9
    slwi r4, r0, 4
    li r0, 0xc
    mulhw r5, r5, r4
    stw r10, 0x80(r31)
    sth r7, 0x156(r31)
    sth r9, 0x158(r31)
    srwi r4, r5, 31
    add r4, r5, r4
    stw r9, 0x160(r31)
    stw r9, 0x3fc(r31)
    sth r6, 0x412(r31)
    sth r9, 0x414(r31)
    stw r9, 0x41c(r31)
    stw r8, 0x6b8(r31)
    stw r4, 0x6bc(r31)
    sth r3, 0x6ce(r31)
    sth r9, 0x6d0(r31)
    stw r9, 0x6d8(r31)
    stw r8, 0x974(r31)
    stw r4, 0x978(r31)
    sth r0, 0x98a(r31)
    sth r9, 0x98c(r31)
    stw r9, 0x994(r31)
    stw r8, 0xc30(r31)
    stw r4, 0xc34(r31)
    bl fn_80059224
    li r0, 0x2
    stw r0, 0x0(r28)
    b lbl_8005A98C
    lis r4, lbl_80201140@ha
    lis r3, 0x5555
    slwi r5, r11, 6
    li r11, 0x6
    addi r4, r4, lbl_80201140@l
    slwi r0, r12, 1
    add r4, r4, r5
    li r10, 0x13
    lhax r0, r4, r0
    li r7, 0x2
    addi r5, r3, 0x5556
    li r4, 0x8
    slwi r0, r0, 4
    lis r3, 0x80
    mulhw r6, r5, r0
    li r0, 0x7
    stw r11, 0x80(r31)
    sth r10, 0x156(r31)
    srwi r5, r6, 31
    sth r9, 0x158(r31)
    add r5, r6, r5
    stw r9, 0x160(r31)
    stw r9, 0x3fc(r31)
    sth r8, 0x412(r31)
    sth r7, 0x414(r31)
    stw r9, 0x41c(r31)
    stw r8, 0x6b8(r31)
    stw r5, 0x6bc(r31)
    sth r4, 0x6ce(r31)
    sth r9, 0x6d0(r31)
    stw r3, 0x6d8(r31)
    stw r8, 0x974(r31)
    stw r5, 0x978(r31)
    sth r0, 0x98a(r31)
    sth r9, 0x98c(r31)
    stw r9, 0x994(r31)
    stw r8, 0xc30(r31)
    stw r5, 0xc34(r31)
    bl fn_80059224
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x1
    beq lbl_8005A8B8
    bge lbl_8005A890
    b lbl_8005A89C
lbl_8005A890:
    cmpwi r0, 0x3
    bge lbl_8005A89C
    b lbl_8005A8D4
lbl_8005A89C:
    li r0, 0x46
    lis r3, 0x40
    stw r3, 0x420(r31)
    sth r0, 0x440(r31)
    sth r0, 0x6fc(r31)
    sth r0, 0x9b8(r31)
    b lbl_8005A8DC
lbl_8005A8B8:
    li r0, 0x55
    lis r3, 0x40
    stw r3, 0x420(r31)
    sth r0, 0x440(r31)
    sth r0, 0x6fc(r31)
    sth r0, 0x9b8(r31)
    b lbl_8005A8DC
lbl_8005A8D4:
    lis r0, 0x40
    stw r0, 0x420(r31)
lbl_8005A8DC:
    li r0, 0x2
    stw r0, 0x0(r28)
    b lbl_8005A98C
    lis r3, lbl_80201140@ha
    li r6, 0xc
    slwi r4, r11, 6
    li r5, 0x1c
    addi r3, r3, lbl_80201140@l
    slwi r0, r12, 1
    add r3, r3, r4
    lis r4, 0x80
    lhax r0, r3, r0
    stw r6, 0x80(r31)
    slwi r0, r0, 4
    sth r8, 0x156(r31)
    sth r9, 0x158(r31)
    stw r9, 0x160(r31)
    stw r9, 0x3fc(r31)
    sth r5, 0x412(r31)
    sth r9, 0x414(r31)
    stw r4, 0x41c(r31)
    stw r8, 0x6b8(r31)
    stw r0, 0x6bc(r31)
    bl fn_80059224
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r0, 0x6(r3)
    cmpwi r0, 0x1
    beq lbl_8005A970
    bge lbl_8005A958
    b lbl_8005A964
lbl_8005A958:
    cmpwi r0, 0x3
    bge lbl_8005A964
    b lbl_8005A980
lbl_8005A964:
    lis r3, 0x1
    addi r0, r3, -0x8000
    stw r0, 0x420(r31)
lbl_8005A970:
    lis r3, 0x1
    subi r0, r3, 0x7fff
    stw r0, 0x420(r31)
    b lbl_8005A98C
lbl_8005A980:
    lis r3, 0x1
    subi r0, r3, 0x7ffe
    stw r0, 0x420(r31)
lbl_8005A98C:
    mr r3, r30
    lmw r22, 0x28(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_8005A9A4() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r3
    addi r3, r4, lbl_802261D8@l
    lwz r0, 0x14(r3)
    mr r31, r3
    cmpwi r0, 0x17
    bge lbl_8005A9E4
    cmpwi r0, 0x3
    beq lbl_8005A9EC
    b lbl_8005AA24
lbl_8005A9E4:
    cmpwi r0, 0x1a
    bge lbl_8005AA24
lbl_8005A9EC:
    lis r3, lbl_802261D8@ha
    mr r4, r31
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x9c(r3)
    mtctr r0
    cmpwi r0, 0x0
    ble lbl_8005AA44
lbl_8005AA08:
    lhz r0, 0x14c(r4)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8005AA18
    addi r30, r4, 0x14c
lbl_8005AA18:
    addi r4, r4, 0x2bc
    bdnz lbl_8005AA08
    b lbl_8005AA44
lbl_8005AA24:
    lha r0, 0x152(r31)
    cmpwi r0, 0x2
    bne lbl_8005AA34
    addi r30, r31, 0x14c
lbl_8005AA34:
    lha r0, 0x40e(r31)
    cmpwi r0, 0x2
    bne lbl_8005AA44
    addi r30, r31, 0x408
lbl_8005AA44:
    lwz r3, 0x14(r31)
    subi r0, r3, 0x8
    cmplwi r0, 0x12
    bgt lbl_8005AB24
    lis r3, jumptable_80209ED8@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80209ED8@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    bl fn_8002DB80
    cmpwi r3, 0x0
    beq lbl_8005AA8C
    lwz r0, 0x144(r31)
    li r3, 0x1
    ori r0, r0, 0x4
    stw r0, 0x144(r31)
    b lbl_8005AB84
lbl_8005AA8C:
    bl fn_8002DB14
    cmpwi r3, 0x0
    beq lbl_8005AB00
    lwz r3, 0x14(r31)
    subi r0, r3, 0x8
    cmplwi r0, 0x12
    bgt lbl_8005AB00
    lis r3, jumptable_80209E8C@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80209E8C@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    mr r3, r30
    mr r4, r29
    bl fn_8005C590
    b lbl_8005AB00
    mr r3, r30
    mr r4, r29
    bl fn_8005C70C
    b lbl_8005AB00
    mr r4, r29
    addi r3, r31, 0x14c
    bl call_zz_8005c414_
    mr r4, r29
    addi r3, r31, 0x408
    bl call_zz_8005c414_
    li r3, 0x0
    bl fn_8005B2BC
lbl_8005AB00:
    lha r4, 0x40(r30)
    mr r3, r30
    addi r0, r4, 0x1
    sth r0, 0x40(r30)
    bl fn_8005ABA0
    mr r3, r29
    bl fn_8005AC08
    li r3, 0x0
    b lbl_8005AB84
lbl_8005AB24:
    bl fn_8002DB80
    cmpwi r3, 0x0
    beq lbl_8005AB64
    lha r4, 0x40(r30)
    mr r3, r30
    addi r0, r4, 0x1
    sth r0, 0x40(r30)
    lwz r4, 0x84(r31)
    addi r0, r4, 0x1
    stw r0, 0x84(r31)
    bl fn_8005ABA0
    lwz r0, 0x144(r31)
    li r3, 0x1
    ori r0, r0, 0x4
    stw r0, 0x144(r31)
    b lbl_8005AB84
lbl_8005AB64:
    lha r4, 0x40(r30)
    mr r3, r30
    addi r0, r4, 0x1
    sth r0, 0x40(r30)
    bl fn_8005ABA0
    mr r3, r29
    bl fn_8005AC08
    li r3, 0x0
lbl_8005AB84:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8005ABA0() {
    nofralloc
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x14(r4)
    cmpwi r0, 0x17
    bge lbl_8005ABC0
    cmpwi r0, 0x3
    beq lbl_8005ABC8
    blr
lbl_8005ABC0:
    cmpwi r0, 0x1a
    bgelr
lbl_8005ABC8:
    lis r4, lbl_802261D8@ha
    li r6, 0x0
    addi r4, r4, lbl_802261D8@l
    mr r5, r4
    b lbl_8005ABF8
lbl_8005ABDC:
    lha r0, 0x152(r5)
    cmpwi r0, 0x2
    bne lbl_8005ABF0
    lha r0, 0x40(r3)
    sth r0, 0x18c(r5)
lbl_8005ABF0:
    addi r5, r5, 0x2bc
    addi r6, r6, 0x1
lbl_8005ABF8:
    lwz r0, 0x9c(r4)
    cmpw r6, r0
    blt lbl_8005ABDC
    blr
}

asm void fn_8005AC08() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    li r7, 0x0
    stw r0, 0x14(r1)
    addi r4, r4, lbl_802261D8@l
    mr r6, r4
    lwz r0, 0x14(r4)
    cmpwi r0, 0x17
    bge lbl_8005AC3C
    cmpwi r0, 0x3
    beq lbl_8005AC44
    b lbl_8005AC7C
lbl_8005AC3C:
    cmpwi r0, 0x1a
    bge lbl_8005AC7C
lbl_8005AC44:
    lis r4, lbl_802261D8@ha
    mr r5, r6
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x9c(r4)
    mtctr r0
    cmpwi r0, 0x0
    ble lbl_8005AC9C
lbl_8005AC60:
    lhz r0, 0x14c(r5)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8005AC70
    addi r7, r5, 0x14c
lbl_8005AC70:
    addi r5, r5, 0x2bc
    bdnz lbl_8005AC60
    b lbl_8005AC9C
lbl_8005AC7C:
    lha r0, 0x152(r6)
    cmpwi r0, 0x2
    bne lbl_8005AC8C
    addi r7, r6, 0x14c
lbl_8005AC8C:
    lha r0, 0x40e(r6)
    cmpwi r0, 0x2
    bne lbl_8005AC9C
    addi r7, r6, 0x408
lbl_8005AC9C:
    cmplwi r7, 0x0
    bne lbl_8005ACA8
    addi r7, r6, 0x14c
lbl_8005ACA8:
    lha r5, 0x40(r7)
    lwz r4, 0x7c(r6)
    stw r5, 0x84(r6)
    divw r0, r5, r4
    mullw r0, r0, r4
    subf r0, r0, r5
    mulli r4, r0, 0x14
    addi r0, r4, 0xcc
    add r4, r7, r0
    stw r4, 0x148(r6)
    lha r0, 0x4(r4)
    stw r0, 0x80(r6)
    lha r0, 0x6(r4)
    stw r0, 0x48(r6)
    lwz r0, 0x10(r4)
    stw r0, 0x58(r6)
    bl fn_80030B94
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8005ACFC() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, lbl_802233A8@ha
    lis r6, lbl_802261D8@ha
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r27, r3
    mr r28, r4
    addi r31, r6, lbl_802261D8@l
    lha r0, lbl_802233A8@l(r5)
    cmpwi r0, 0x3
    ble lbl_8005AD34
    li r0, 0x0
    stw r0, 0x7c(r31)
lbl_8005AD34:
    li r29, 0x0
    mr r30, r27
lbl_8005AD3C:
    mr r4, r28
    addi r3, r30, 0xcc
    bl fn_8005AE6C
    addi r29, r29, 0x1
    addi r30, r30, 0x14
    cmpwi r29, 0x18
    blt lbl_8005AD3C
    lwz r0, 0x14(r31)
    cmplwi r0, 0x1c
    bgt lbl_8005AE4C
    lis r3, jumptable_80209F24@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80209F24@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    mr r3, r27
    mr r4, r28
    bl fn_8005CCE0
    b lbl_8005AE58
    mr r3, r27
    mr r4, r28
    bl fn_8005CB18
    b lbl_8005AE58
    mr r3, r27
    mr r4, r28
    bl call_zz_8005cb18_
    b lbl_8005AE58
    mr r3, r27
    mr r4, r28
    bl fn_8005CA20
    b lbl_8005AE58
    mr r3, r27
    mr r4, r28
    bl fn_8005C590
    b lbl_8005AE58
    mr r3, r27
    mr r4, r28
    bl fn_8005C70C
    b lbl_8005AE58
    mr r3, r27
    mr r4, r28
    bl call_zz_8005c414_
    b lbl_8005AE58
    mr r3, r27
    mr r4, r28
    bl fn_8005C3F4
    b lbl_8005AE58
    mr r3, r27
    mr r4, r28
    bl fn_8005C19C
    b lbl_8005AE58
    mr r3, r27
    mr r4, r28
    bl fn_8005C888
    b lbl_8005AE58
    mr r3, r27
    mr r4, r28
    bl fn_8005B0DC
    b lbl_8005AE58
    mr r3, r27
    mr r4, r28
    bl fn_8005C000
    b lbl_8005AE58
    mr r3, r27
    mr r4, r28
    bl fn_8005BE48
    b lbl_8005AE58
lbl_8005AE4C:
    mr r3, r27
    mr r4, r28
    bl fn_8005AF08
lbl_8005AE58:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8005AE6C() {
    nofralloc
    li r0, 0x0
    stw r0, 0x0(r3)
    sth r0, 0x4(r3)
    sth r0, 0x6(r3)
    sth r0, 0xc(r3)
    sth r0, 0xe(r3)
    stw r0, 0x10(r3)
    blr
}

asm void fn_8005AE8C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r27, r3
    mr r28, r4
    li r29, 0x0
    mr r30, r27
    subi r31, r28, 0x1
    b lbl_8005AEEC
lbl_8005AEB4:
    bl HSD_Rand
    srawi r4, r3, 8
    subf r3, r29, r28
    divw r0, r4, r3
    lha r5, 0x0(r30)
    mullw r0, r0, r3
    subf r0, r0, r4
    add r0, r29, r0
    addi r29, r29, 0x1
    slwi r3, r0, 1
    lhax r0, r27, r3
    sth r0, 0x0(r30)
    addi r30, r30, 0x2
    sthx r5, r27, r3
lbl_8005AEEC:
    cmpw r29, r31
    blt lbl_8005AEB4
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8005AF08() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    lis r5, lbl_802261D8@ha
    lis r4, lbl_802231E8@ha
    stw r0, 0x44(r1)
    li r0, 0x4
    addi r5, r5, lbl_802261D8@l
    stmw r20, 0x10(r1)
    mr r24, r3
    addi r3, r4, lbl_802231E8@l
    cmpwi r0, 0x0
    mr r27, r5
    stw r0, 0x7c(r5)
    lha r22, 0x4(r3)
    b lbl_8005AF4C
    stw r0, 0x7c(r5)
    b lbl_8005AF50
lbl_8005AF4C:
    stw r0, 0x7c(r5)
lbl_8005AF50:
    cmpwi r22, 0x4
    blt lbl_8005AF5C
    li r22, 0x3
lbl_8005AF5C:
    lis r3, lbl_80209640@ha
    li r4, 0x21
    addi r3, r3, lbl_80209640@l
    li r5, 0x0
    bl fn_8005AE8C
    lis r3, lbl_80209684@ha
    li r4, 0x2f
    addi r3, r3, lbl_80209684@l
    li r5, 0x0
    bl fn_8005AE8C
    lis r3, lbl_80209684@ha
    lis r4, lbl_80201020@ha
    addi r30, r3, lbl_80209684@l
    lis r3, 0xae4c
    lha r7, 0x5c(r30)
    mulli r6, r22, 0x30
    addi r0, r4, lbl_80201020@l
    lis r5, 0x3e10
    stw r7, 0x2ac(r24)
    lis r4, lbl_80209640@ha
    mr r29, r24
    add r28, r0, r6
    addi r23, r3, 0x415d
    subi r31, r5, 0x7c1f
    addi r22, r4, lbl_80209640@l
    li r24, 0x0
    b lbl_8005B084
lbl_8005AFC8:
    subi r0, r3, 0x1
    cmpw r24, r0
    bne lbl_8005AFE4
    lwz r0, 0xcc(r29)
    ori r0, r0, 0x6
    stw r0, 0xcc(r29)
    b lbl_8005AFF8
lbl_8005AFE4:
    cmpwi r24, 0x0
    bne lbl_8005AFF8
    lwz r0, 0xcc(r29)
    ori r0, r0, 0x1
    stw r0, 0xcc(r29)
lbl_8005AFF8:
    addi r3, r26, 0x1
    mulhwu r0, r31, r3
    srwi r0, r0, 3
    mulli r0, r0, 0x21
    subf r26, r0, r3
    slwi r0, r26, 1
    lhax r21, r22, r0
    mr r3, r21
    bl call_zz_8005d1d0_2
    cmpwi r3, 0x0
    beq lbl_8005AFF8
lbl_8005B024:
    addi r3, r25, 0x1
    mulhwu r0, r23, r3
    srwi r0, r0, 5
    mulli r0, r0, 0x2f
    subf r25, r0, r3
    slwi r0, r25, 1
    lhax r20, r30, r0
    mr r3, r20
    bl call_zz_8005d218_2
    cmpwi r3, 0x0
    beq lbl_8005B024
    sth r21, 0xd0(r29)
    mr r3, r20
    bl fn_8005D33C
    sth r3, 0xd2(r29)
    mr r3, r20
    bl fn_8005D328
    lha r0, 0x0(r28)
    addi r28, r28, 0x2
    stw r3, 0xdc(r29)
    addi r24, r24, 0x1
    slwi r0, r0, 4
    sth r0, 0xd8(r29)
    addi r29, r29, 0x14
lbl_8005B084:
    lwz r3, 0x7c(r27)
    cmpw r24, r3
    blt lbl_8005AFC8
    lis r3, lbl_80209684@ha
    mr r23, r27
    addi r22, r3, lbl_80209684@l
    li r24, 0x0
    b lbl_8005B0BC
lbl_8005B0A4:
    lha r3, 0x0(r22)
    bl fn_8005D33C
    stw r3, 0xe8(r23)
    addi r22, r22, 0x2
    addi r23, r23, 0x4
    addi r24, r24, 0x1
lbl_8005B0BC:
    lwz r0, 0xa8(r27)
    cmpw r24, r0
    blt lbl_8005B0A4
    lmw r20, 0x10(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8005B0DC() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    lis r6, lbl_802261D8@ha
    lis r5, lbl_802231E8@ha
    stw r0, 0x44(r1)
    stmw r19, 0xc(r1)
    addi r31, r6, lbl_802261D8@l
    mr r24, r3
    addi r3, r5, lbl_802231E8@l
    mr r25, r4
    lwz r0, 0x7c(r31)
    lha r20, 0x4(r3)
    cmpwi r0, 0x0
    bne lbl_8005B120
    li r0, 0x2
    stw r0, 0x7c(r31)
    b lbl_8005B128
lbl_8005B120:
    li r0, 0x8
    stw r0, 0x7c(r31)
lbl_8005B128:
    cmpwi r20, 0x4
    blt lbl_8005B134
    li r20, 0x3
lbl_8005B134:
    lis r3, lbl_80209640@ha
    li r4, 0x21
    addi r3, r3, lbl_80209640@l
    li r5, 0x0
    bl fn_8005AE8C
    lis r3, lbl_80209684@ha
    li r4, 0x2f
    addi r3, r3, lbl_80209684@l
    li r5, 0x0
    bl fn_8005AE8C
    mulli r5, r20, 0x30
    lis r3, lbl_80201020@ha
    lis r4, 0x3e10
    addi r0, r3, lbl_80201020@l
    lis r3, lbl_80209640@ha
    mr r30, r24
    add r29, r0, r5
    subi r22, r4, 0x7c1f
    addi r23, r3, lbl_80209640@l
    li r26, 0x0
    b lbl_8005B26C
lbl_8005B188:
    subi r0, r3, 0x1
    cmpw r26, r0
    bne lbl_8005B1BC
    li r3, 0x25
    bl fn_8005D33C
    sth r3, 0xd2(r30)
    li r3, 0x25
    bl fn_8005D328
    stw r3, 0xdc(r30)
    lwz r0, 0xcc(r30)
    ori r0, r0, 0x6
    stw r0, 0xcc(r30)
    b lbl_8005B224
lbl_8005B1BC:
    lis r4, 0xae4c
    lis r3, lbl_80209684@ha
    addi r20, r4, 0x415d
    addi r21, r3, lbl_80209684@l
lbl_8005B1CC:
    addi r3, r27, 0x1
    mulhwu r0, r20, r3
    srwi r0, r0, 5
    mulli r0, r0, 0x2f
    subf r27, r0, r3
    slwi r0, r27, 1
    lhax r19, r21, r0
    mr r3, r19
    bl call_zz_8005d218_3
    cmpwi r3, 0x0
    beq lbl_8005B1CC
    mr r3, r19
    bl fn_8005D33C
    sth r3, 0xd2(r30)
    mr r3, r19
    bl fn_8005D328
    cmpwi r26, 0x0
    stw r3, 0xdc(r30)
    bne lbl_8005B224
    lwz r0, 0xcc(r30)
    ori r0, r0, 0x1
    stw r0, 0xcc(r30)
lbl_8005B224:
    addi r3, r28, 0x1
    mulhwu r0, r22, r3
    srwi r0, r0, 3
    mulli r0, r0, 0x21
    subf r28, r0, r3
    slwi r0, r28, 1
    lhax r20, r23, r0
    mr r3, r20
    bl call_zz_8005d1d0_3
    cmpwi r3, 0x0
    beq lbl_8005B224
    lha r0, 0x0(r29)
    addi r29, r29, 0x2
    sth r20, 0xd0(r30)
    addi r26, r26, 0x1
    slwi r0, r0, 4
    sth r0, 0xd8(r30)
    addi r30, r30, 0x14
lbl_8005B26C:
    lwz r3, 0x7c(r31)
    cmpw r26, r3
    blt lbl_8005B188
    mr r3, r24
    mr r4, r25
    bl fn_8005B298
    lmw r19, 0xc(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8005B298() {
    nofralloc
    lis r3, lbl_802261D8@ha
    li r0, 0x8
    addi r3, r3, lbl_802261D8@l
    stw r0, 0xe8(r3)
    stw r0, 0xec(r3)
    stw r0, 0xf0(r3)
    stw r0, 0xf4(r3)
    stw r0, 0xf8(r3)
    blr
}

asm void fn_8005B2BC() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    lis r3, lbl_802261D8@ha
    stw r0, 0x44(r1)
    stmw r21, 0x14(r1)
    addi r31, r3, lbl_802261D8@l
    addi r28, r31, 0x14c
    addi r27, r31, 0x408
    lhz r0, 0x14c(r31)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8005B344
    mr r3, r28
    mr r4, r27
    li r5, 0x0
    b lbl_8005B334
lbl_8005B2F8:
    lwz r0, 0xcc(r3)
    addi r5, r5, 0x1
    stw r0, 0xcc(r4)
    lha r0, 0xd0(r3)
    sth r0, 0xd0(r4)
    lha r0, 0xd2(r3)
    sth r0, 0xd2(r4)
    lha r0, 0xd8(r3)
    sth r0, 0xd8(r4)
    lha r0, 0xda(r3)
    sth r0, 0xda(r4)
    lwz r0, 0xdc(r3)
    addi r3, r3, 0x14
    stw r0, 0xdc(r4)
    addi r4, r4, 0x14
lbl_8005B334:
    lwz r0, 0x7c(r31)
    cmpw r5, r0
    blt lbl_8005B2F8
    b lbl_8005B39C
lbl_8005B344:
    mr r3, r27
    mr r4, r28
    li r5, 0x0
    b lbl_8005B390
lbl_8005B354:
    lwz r0, 0xcc(r3)
    addi r5, r5, 0x1
    stw r0, 0xcc(r4)
    lha r0, 0xd0(r3)
    sth r0, 0xd0(r4)
    lha r0, 0xd2(r3)
    sth r0, 0xd2(r4)
    lha r0, 0xd8(r3)
    sth r0, 0xd8(r4)
    lha r0, 0xda(r3)
    sth r0, 0xda(r4)
    lwz r0, 0xdc(r3)
    addi r3, r3, 0x14
    stw r0, 0xdc(r4)
    addi r4, r4, 0x14
lbl_8005B390:
    lwz r0, 0x7c(r31)
    cmpw r5, r0
    blt lbl_8005B354
lbl_8005B39C:
    lis r3, lbl_80209684@ha
    li r4, 0x2f
    addi r3, r3, lbl_80209684@l
    li r5, 0x0
    bl fn_8005AE8C
    lis r4, 0xae4c
    lis r3, lbl_80209684@ha
    mr r29, r28
    li r21, -0x1
    addi r26, r4, 0x415d
    addi r25, r3, lbl_80209684@l
    li r23, 0x0
    b lbl_8005B43C
lbl_8005B3D0:
    addi r3, r21, 0x1
    mulhwu r0, r26, r3
    srwi r0, r0, 5
    mulli r0, r0, 0x2f
    subf r21, r0, r3
    slwi r0, r21, 1
    lhax r22, r25, r0
    mr r3, r22
    bl call_zz_8005d218_7
    cmpwi r3, 0x0
    beq lbl_8005B3D0
    mr r3, r22
    bl fn_8005D33C
    lha r0, 0xa(r28)
    cmpw r0, r3
    beq lbl_8005B3D0
    lha r0, 0xa(r27)
    cmpw r0, r3
    beq lbl_8005B3D0
    mr r3, r22
    bl fn_8005D33C
    sth r3, 0xd2(r29)
    mr r3, r22
    bl fn_8005D328
    stw r3, 0xdc(r29)
    addi r29, r29, 0x14
    addi r23, r23, 0x1
lbl_8005B43C:
    lwz r0, 0x7c(r31)
    cmpw r23, r0
    blt lbl_8005B3D0
    lis r3, lbl_80209684@ha
    li r4, 0x2f
    addi r3, r3, lbl_80209684@l
    li r5, 0x0
    bl fn_8005AE8C
    lis r4, 0xae4c
    lis r3, lbl_80209684@ha
    mr r30, r28
    mr r29, r27
    addi r25, r4, 0x415d
    addi r26, r3, lbl_80209684@l
    li r22, -0x1
    li r23, 0x0
    b lbl_8005B510
lbl_8005B480:
    addi r24, r30, 0xd2
lbl_8005B484:
    lha r3, 0x0(r24)
    bl fn_8005B530
    mr. r21, r3
    bne lbl_8005B4B0
    addi r3, r22, 0x1
    mulhwu r0, r25, r3
    srwi r0, r0, 5
    mulli r0, r0, 0x2f
    subf r22, r0, r3
    slwi r0, r22, 1
    lhax r21, r26, r0
lbl_8005B4B0:
    mr r3, r21
    bl call_zz_8005d218_7
    cmpwi r3, 0x0
    beq lbl_8005B484
    mr r3, r21
    bl fn_8005D33C
    lha r0, 0xa(r28)
    cmpw r0, r3
    beq lbl_8005B484
    lha r0, 0xa(r27)
    cmpw r0, r3
    beq lbl_8005B484
    lha r0, 0x0(r24)
    cmpw r0, r3
    beq lbl_8005B484
    mr r3, r21
    bl fn_8005D33C
    sth r3, 0xd2(r29)
    mr r3, r21
    bl fn_8005D328
    stw r3, 0xdc(r29)
    addi r30, r30, 0x14
    addi r29, r29, 0x14
    addi r23, r23, 0x1
lbl_8005B510:
    lwz r0, 0x7c(r31)
    cmpw r23, r0
    blt lbl_8005B480
    lmw r21, 0x14(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8005B530() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x25
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    li r31, 0x0
    bgt lbl_8005BE30
    lis r4, jumptable_80209FD0@ha
    slwi r0, r3, 2
    addi r3, r4, jumptable_80209FD0@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    bl HSD_Rand
    rlwinm r0, r3, 1, 15, 30
    srawi r0, r0, 16
    addze. r0, r0
    beq lbl_8005B57C
    b lbl_8005BE30
lbl_8005B57C:
    li r31, 0x6
    b lbl_8005BE30
    bl HSD_Rand
    rlwinm r0, r3, 3, 13, 28
    srawi r0, r0, 16
    addze r0, r0
    cmpwi r0, 0x2
    beq lbl_8005B5CC
    bge lbl_8005B5B0
    cmpwi r0, 0x0
    beq lbl_8005B5BC
    bge lbl_8005B5C4
    b lbl_8005BE30
lbl_8005B5B0:
    cmpwi r0, 0x4
    bge lbl_8005BE30
    b lbl_8005B5D4
lbl_8005B5BC:
    li r31, 0xb
    b lbl_8005BE30
lbl_8005B5C4:
    li r31, 0xd
    b lbl_8005BE30
lbl_8005B5CC:
    li r31, 0x12
    b lbl_8005BE30
lbl_8005B5D4:
    li r31, 0x19
    b lbl_8005BE30
    bl HSD_Rand
    rlwinm r0, r3, 2, 14, 29
    srawi r0, r0, 16
    addze r0, r0
    cmpwi r0, 0x1
    beq lbl_8005B60C
    bge lbl_8005BE30
    cmpwi r0, 0x0
    bge lbl_8005B604
    b lbl_8005BE30
lbl_8005B604:
    li r31, 0x15
    b lbl_8005BE30
lbl_8005B60C:
    li r31, 0x8
    b lbl_8005BE30
    bl HSD_Rand
    rlwinm r0, r3, 1, 15, 30
    srawi r0, r0, 16
    addze. r0, r0
    beq lbl_8005B62C
    b lbl_8005BE30
lbl_8005B62C:
    li r31, 0x2
    b lbl_8005BE30
    bl HSD_Rand
    clrlwi r0, r3, 16
    mulli r0, r0, 0x6
    srawi r0, r0, 16
    addze r0, r0
    cmpwi r0, 0x1
    beq lbl_8005B674
    bge lbl_8005B660
    cmpwi r0, 0x0
    bge lbl_8005B66C
    b lbl_8005BE30
lbl_8005B660:
    cmpwi r0, 0x3
    bge lbl_8005BE30
    b lbl_8005B67C
lbl_8005B66C:
    li r31, 0x9
    b lbl_8005BE30
lbl_8005B674:
    li r31, 0x1
    b lbl_8005BE30
lbl_8005B67C:
    li r31, 0x8
    b lbl_8005BE30
    bl HSD_Rand
    clrlwi r0, r3, 16
    mulli r0, r0, 0x6
    srawi r0, r0, 16
    addze r0, r0
    cmpwi r0, 0x1
    beq lbl_8005B6C4
    bge lbl_8005B6B0
    cmpwi r0, 0x0
    bge lbl_8005B6BC
    b lbl_8005BE30
lbl_8005B6B0:
    cmpwi r0, 0x3
    bge lbl_8005BE30
    b lbl_8005B6CC
lbl_8005B6BC:
    li r31, 0x7
    b lbl_8005BE30
lbl_8005B6C4:
    li r31, 0xa
    b lbl_8005BE30
lbl_8005B6CC:
    li r31, 0x18
    b lbl_8005BE30
    bl HSD_Rand
    clrlwi r0, r3, 16
    mulli r0, r0, 0x6
    srawi r0, r0, 16
    addze r0, r0
    cmpwi r0, 0x1
    beq lbl_8005B714
    bge lbl_8005B700
    cmpwi r0, 0x0
    bge lbl_8005B70C
    b lbl_8005BE30
lbl_8005B700:
    cmpwi r0, 0x3
    bge lbl_8005BE30
    b lbl_8005B71C
lbl_8005B70C:
    li r31, 0x9
    b lbl_8005BE30
lbl_8005B714:
    li r31, 0x18
    b lbl_8005BE30
lbl_8005B71C:
    li r31, 0x1a
    b lbl_8005BE30
    bl HSD_Rand
    rlwinm r0, r3, 3, 13, 28
    srawi r0, r0, 16
    addze r0, r0
    cmpwi r0, 0x2
    beq lbl_8005B76C
    bge lbl_8005B750
    cmpwi r0, 0x0
    beq lbl_8005B75C
    bge lbl_8005B764
    b lbl_8005BE30
lbl_8005B750:
    cmpwi r0, 0x4
    bge lbl_8005BE30
    b lbl_8005B774
lbl_8005B75C:
    li r31, 0x4
    b lbl_8005BE30
lbl_8005B764:
    li r31, 0xc
    b lbl_8005BE30
lbl_8005B76C:
    li r31, 0xd
    b lbl_8005BE30
lbl_8005B774:
    li r31, 0x19
    b lbl_8005BE30
    bl HSD_Rand
    clrlwi r0, r3, 16
    mulli r0, r0, 0x6
    srawi r0, r0, 16
    addze r0, r0
    cmpwi r0, 0x1
    beq lbl_8005B7BC
    bge lbl_8005B7A8
    cmpwi r0, 0x0
    bge lbl_8005B7B4
    b lbl_8005BE30
lbl_8005B7A8:
    cmpwi r0, 0x3
    bge lbl_8005BE30
    b lbl_8005B7C4
lbl_8005B7B4:
    li r31, 0xb
    b lbl_8005BE30
lbl_8005B7BC:
    li r31, 0x10
    b lbl_8005BE30
lbl_8005B7C4:
    li r31, 0x1b
    b lbl_8005BE30
    bl HSD_Rand
    rlwinm r0, r3, 1, 15, 30
    srawi r0, r0, 16
    addze. r0, r0
    beq lbl_8005B7E4
    b lbl_8005BE30
lbl_8005B7E4:
    li r31, 0x4
    b lbl_8005BE30
    bl HSD_Rand
    rlwinm r0, r3, 1, 15, 30
    srawi r0, r0, 16
    addze. r0, r0
    beq lbl_8005B804
    b lbl_8005BE30
lbl_8005B804:
    li r31, 0x1a
    b lbl_8005BE30
    bl HSD_Rand
    rlwinm r0, r3, 1, 15, 30
    srawi r0, r0, 16
    addze. r0, r0
    beq lbl_8005B824
    b lbl_8005BE30
lbl_8005B824:
    li r31, 0x11
    b lbl_8005BE30
    bl HSD_Rand
    clrlwi r0, r3, 16
    mulli r0, r0, 0x6
    srawi r0, r0, 16
    addze r0, r0
    cmpwi r0, 0x1
    beq lbl_8005B86C
    bge lbl_8005B858
    cmpwi r0, 0x0
    bge lbl_8005B864
    b lbl_8005BE30
lbl_8005B858:
    cmpwi r0, 0x3
    bge lbl_8005BE30
    b lbl_8005B874
lbl_8005B864:
    li r31, 0xc
    b lbl_8005BE30
lbl_8005B86C:
    li r31, 0xe
    b lbl_8005BE30
lbl_8005B874:
    li r31, 0x1b
    b lbl_8005BE30
    bl HSD_Rand
    rlwinm r0, r3, 1, 15, 30
    srawi r0, r0, 16
    addze. r0, r0
    beq lbl_8005B894
    b lbl_8005BE30
lbl_8005B894:
    li r31, 0xf
    b lbl_8005BE30
    bl HSD_Rand
    clrlwi r0, r3, 16
    mulli r0, r0, 0x6
    srawi r0, r0, 16
    addze r0, r0
    cmpwi r0, 0x1
    beq lbl_8005B8DC
    bge lbl_8005B8C8
    cmpwi r0, 0x0
    bge lbl_8005B8D4
    b lbl_8005BE30
lbl_8005B8C8:
    cmpwi r0, 0x3
    bge lbl_8005BE30
    b lbl_8005B8E4
lbl_8005B8D4:
    li r31, 0xe
    b lbl_8005BE30
lbl_8005B8DC:
    li r31, 0xf
    b lbl_8005BE30
lbl_8005B8E4:
    li r31, 0x1a
    b lbl_8005BE30
    bl HSD_Rand
    rlwinm r0, r3, 1, 15, 30
    srawi r0, r0, 16
    addze. r0, r0
    beq lbl_8005B904
    b lbl_8005BE30
lbl_8005B904:
    li r31, 0x1c
    b lbl_8005BE30
    bl HSD_Rand
    rlwinm r0, r3, 1, 15, 30
    srawi r0, r0, 16
    addze. r0, r0
    beq lbl_8005B924
    b lbl_8005BE30
lbl_8005B924:
    li r31, 0x13
    b lbl_8005BE30
    bl HSD_Rand
    rlwinm r0, r3, 2, 14, 29
    srawi r0, r0, 16
    addze r0, r0
    cmpwi r0, 0x1
    beq lbl_8005B95C
    bge lbl_8005BE30
    cmpwi r0, 0x0
    bge lbl_8005B954
    b lbl_8005BE30
lbl_8005B954:
    li r31, 0x1d
    b lbl_8005BE30
lbl_8005B95C:
    li r31, 0x1e
    b lbl_8005BE30
    bl HSD_Rand
    rlwinm r0, r3, 2, 14, 29
    srawi r0, r0, 16
    addze r0, r0
    cmpwi r0, 0x1
    beq lbl_8005B994
    bge lbl_8005BE30
    cmpwi r0, 0x0
    bge lbl_8005B98C
    b lbl_8005BE30
lbl_8005B98C:
    li r31, 0x9
    b lbl_8005BE30
lbl_8005B994:
    li r31, 0xa
    b lbl_8005BE30
    bl HSD_Rand
    clrlwi r0, r3, 16
    mulli r0, r0, 0x6
    srawi r0, r0, 16
    addze r0, r0
    cmpwi r0, 0x1
    beq lbl_8005B9DC
    bge lbl_8005B9C8
    cmpwi r0, 0x0
    bge lbl_8005B9D4
    b lbl_8005BE30
lbl_8005B9C8:
    cmpwi r0, 0x3
    bge lbl_8005BE30
    b lbl_8005B9E4
lbl_8005B9D4:
    li r31, 0x4
    b lbl_8005BE30
lbl_8005B9DC:
    li r31, 0xb
    b lbl_8005BE30
lbl_8005B9E4:
    li r31, 0xd
    b lbl_8005BE30
    bl HSD_Rand
    rlwinm r0, r3, 2, 14, 29
    srawi r0, r0, 16
    addze r0, r0
    cmpwi r0, 0x1
    beq lbl_8005BA1C
    bge lbl_8005BE30
    cmpwi r0, 0x0
    bge lbl_8005BA14
    b lbl_8005BE30
lbl_8005BA14:
    li r31, 0xe
    b lbl_8005BE30
lbl_8005BA1C:
    li r31, 0xf
    b lbl_8005BE30
    bl HSD_Rand
    rlwinm r0, r3, 2, 14, 29
    srawi r0, r0, 16
    addze r0, r0
    cmpwi r0, 0x1
    beq lbl_8005BA54
    bge lbl_8005BE30
    cmpwi r0, 0x0
    bge lbl_8005BA4C
    b lbl_8005BE30
lbl_8005BA4C:
    li r31, 0xc
    b lbl_8005BE30
lbl_8005BA54:
    li r31, 0x10
    b lbl_8005BE30
    bl HSD_Rand
    rlwinm r0, r3, 1, 15, 30
    srawi r0, r0, 16
    addze. r0, r0
    beq lbl_8005BA74
    b lbl_8005BE30
lbl_8005BA74:
    li r31, 0x13
    b lbl_8005BE30
    bl HSD_Rand
    clrlwi r0, r3, 16
    mulli r0, r0, 0x6
    srawi r0, r0, 16
    addze r0, r0
    cmpwi r0, 0x1
    beq lbl_8005BABC
    bge lbl_8005BAA8
    cmpwi r0, 0x0
    bge lbl_8005BAB4
    b lbl_8005BE30
lbl_8005BAA8:
    cmpwi r0, 0x3
    bge lbl_8005BE30
    b lbl_8005BAC4
lbl_8005BAB4:
    li r31, 0x17
    b lbl_8005BE30
lbl_8005BABC:
    li r31, 0x1e
    b lbl_8005BE30
lbl_8005BAC4:
    li r31, 0x8
    b lbl_8005BE30
    bl HSD_Rand
    clrlwi r0, r3, 16
    mulli r0, r0, 0x6
    srawi r0, r0, 16
    addze r0, r0
    cmpwi r0, 0x1
    beq lbl_8005BB0C
    bge lbl_8005BAF8
    cmpwi r0, 0x0
    bge lbl_8005BB04
    b lbl_8005BE30
lbl_8005BAF8:
    cmpwi r0, 0x3
    bge lbl_8005BE30
    b lbl_8005BB14
lbl_8005BB04:
    li r31, 0x13
    b lbl_8005BE30
lbl_8005BB0C:
    li r31, 0x17
    b lbl_8005BE30
lbl_8005BB14:
    li r31, 0x1d
    b lbl_8005BE30
    bl HSD_Rand
    clrlwi r0, r3, 16
    mulli r0, r0, 0xe
    srawi r0, r0, 16
    addze r0, r0
    cmplwi r0, 0x6
    bgt lbl_8005BE30
    lis r3, jumptable_80209FB4@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80209FB4@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r31, 0x7
    b lbl_8005BE30
    li r31, 0x9
    b lbl_8005BE30
    li r31, 0x12
    b lbl_8005BE30
    li r31, 0x13
    b lbl_8005BE30
    li r31, 0x1c
    b lbl_8005BE30
    li r31, 0x3
    b lbl_8005BE30
    li r31, 0x8
    b lbl_8005BE30
    bl HSD_Rand
    rlwinm r0, r3, 2, 14, 29
    srawi r0, r0, 16
    addze r0, r0
    cmpwi r0, 0x1
    beq lbl_8005BBB8
    bge lbl_8005BE30
    cmpwi r0, 0x0
    bge lbl_8005BBB0
    b lbl_8005BE30
lbl_8005BBB0:
    li r31, 0xd
    b lbl_8005BE30
lbl_8005BBB8:
    li r31, 0x1c
    b lbl_8005BE30
    bl HSD_Rand
    clrlwi r0, r3, 16
    mulli r0, r0, 0xc
    srawi r0, r0, 16
    addze r0, r0
    cmpwi r0, 0x3
    beq lbl_8005BC20
    bge lbl_8005BBF8
    cmpwi r0, 0x1
    beq lbl_8005BC10
    bge lbl_8005BC18
    cmpwi r0, 0x0
    bge lbl_8005BC08
    b lbl_8005BE30
lbl_8005BBF8:
    cmpwi r0, 0x5
    beq lbl_8005BC30
    bge lbl_8005BE30
    b lbl_8005BC28
lbl_8005BC08:
    li r31, 0x5
    b lbl_8005BE30
lbl_8005BC10:
    li r31, 0x7
    b lbl_8005BE30
lbl_8005BC18:
    li r31, 0xc
    b lbl_8005BE30
lbl_8005BC20:
    li r31, 0x12
    b lbl_8005BE30
lbl_8005BC28:
    li r31, 0x17
    b lbl_8005BE30
lbl_8005BC30:
    li r31, 0x1
    b lbl_8005BE30
    bl HSD_Rand
    rlwinm r0, r3, 2, 14, 29
    srawi r0, r0, 16
    addze r0, r0
    cmpwi r0, 0x1
    beq lbl_8005BC68
    bge lbl_8005BE30
    cmpwi r0, 0x0
    bge lbl_8005BC60
    b lbl_8005BE30
lbl_8005BC60:
    li r31, 0xd
    b lbl_8005BE30
lbl_8005BC68:
    li r31, 0x1c
    b lbl_8005BE30
    bl HSD_Rand
    rlwinm r0, r3, 2, 14, 29
    srawi r0, r0, 16
    addze r0, r0
    cmpwi r0, 0x1
    beq lbl_8005BCA0
    bge lbl_8005BE30
    cmpwi r0, 0x0
    bge lbl_8005BC98
    b lbl_8005BE30
lbl_8005BC98:
    li r31, 0xd
    b lbl_8005BE30
lbl_8005BCA0:
    li r31, 0x1c
    b lbl_8005BE30
    bl HSD_Rand
    clrlwi r0, r3, 16
    mulli r0, r0, 0x6
    srawi r0, r0, 16
    addze r0, r0
    cmpwi r0, 0x1
    beq lbl_8005BCE8
    bge lbl_8005BCD4
    cmpwi r0, 0x0
    bge lbl_8005BCE0
    b lbl_8005BE30
lbl_8005BCD4:
    cmpwi r0, 0x3
    bge lbl_8005BE30
    b lbl_8005BCF0
lbl_8005BCE0:
    li r31, 0x9
    b lbl_8005BE30
lbl_8005BCE8:
    li r31, 0x18
    b lbl_8005BE30
lbl_8005BCF0:
    li r31, 0x1a
    b lbl_8005BE30
    bl HSD_Rand
    rlwinm r0, r3, 3, 13, 28
    srawi r0, r0, 16
    addze r0, r0
    cmpwi r0, 0x2
    beq lbl_8005BD40
    bge lbl_8005BD24
    cmpwi r0, 0x0
    beq lbl_8005BD30
    bge lbl_8005BD38
    b lbl_8005BE30
lbl_8005BD24:
    cmpwi r0, 0x4
    bge lbl_8005BE30
    b lbl_8005BD48
lbl_8005BD30:
    li r31, 0x4
    b lbl_8005BE30
lbl_8005BD38:
    li r31, 0xc
    b lbl_8005BE30
lbl_8005BD40:
    li r31, 0xd
    b lbl_8005BE30
lbl_8005BD48:
    li r31, 0x19
    b lbl_8005BE30
    bl HSD_Rand
    rlwinm r0, r3, 3, 13, 28
    srawi r0, r0, 16
    addze r0, r0
    cmpwi r0, 0x2
    beq lbl_8005BD98
    bge lbl_8005BD7C
    cmpwi r0, 0x0
    beq lbl_8005BD88
    bge lbl_8005BD90
    b lbl_8005BE30
lbl_8005BD7C:
    cmpwi r0, 0x4
    bge lbl_8005BE30
    b lbl_8005BDA0
lbl_8005BD88:
    li r31, 0x4
    b lbl_8005BE30
lbl_8005BD90:
    li r31, 0xc
    b lbl_8005BE30
lbl_8005BD98:
    li r31, 0xd
    b lbl_8005BE30
lbl_8005BDA0:
    li r31, 0x19
    b lbl_8005BE30
    bl HSD_Rand
    rlwinm r0, r3, 1, 15, 30
    srawi r0, r0, 16
    addze. r0, r0
    beq lbl_8005BDC0
    b lbl_8005BE30
lbl_8005BDC0:
    li r31, 0x2
    b lbl_8005BE30
    bl HSD_Rand
    clrlwi r0, r3, 16
    mulli r0, r0, 0xe
    srawi r0, r0, 16
    addze r0, r0
    cmplwi r0, 0x6
    bgt lbl_8005BE30
    lis r3, jumptable_80209F98@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80209F98@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r31, 0x7
    b lbl_8005BE30
    li r31, 0x9
    b lbl_8005BE30
    li r31, 0x12
    b lbl_8005BE30
    li r31, 0x13
    b lbl_8005BE30
    li r31, 0x1c
    b lbl_8005BE30
    li r31, 0x3
    b lbl_8005BE30
    li r31, 0x8
lbl_8005BE30:
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8005BE48() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    lis r4, lbl_802231E8@ha
    lis r5, lbl_802261D8@ha
    stw r0, 0x54(r1)
    addi r4, r4, lbl_802231E8@l
    stmw r21, 0x24(r1)
    addi r29, r5, lbl_802261D8@l
    lis r5, lbl_802094C8@ha
    mr r21, r3
    addi r24, r5, lbl_802094C8@l
    lwz r0, 0x7c(r29)
    lha r22, 0x4(r4)
    cmpwi r0, 0x0
    bne lbl_8005BE90
    li r0, 0x2
    stw r0, 0x7c(r29)
    b lbl_8005BE98
lbl_8005BE90:
    li r0, 0x5
    stw r0, 0x7c(r29)
lbl_8005BE98:
    cmpwi r22, 0x4
    blt lbl_8005BEA4
    li r22, 0x3
lbl_8005BEA4:
    addi r3, r24, 0x178
    li r4, 0x21
    li r5, 0x0
    bl fn_8005AE8C
    addi r3, r24, 0x1bc
    li r4, 0x2f
    li r5, 0x0
    bl fn_8005AE8C
    addi r3, r24, 0x21c
    li r4, 0x15
    li r5, 0x0
    bl fn_8005AE8C
    mulli r5, r22, 0x30
    lis r4, lbl_80201020@ha
    lis r3, 0x3e10
    addi r0, r4, lbl_80201020@l
    lis r4, 0xae4c
    mr r28, r21
    add r27, r0, r5
    subi r22, r3, 0x7c1f
    addi r23, r24, 0x178
    addi r30, r4, 0x415d
    addi r31, r24, 0x21c
    li r26, -0x1
    li r25, -0x1
    li r24, 0x0
    b lbl_8005BFE0
lbl_8005BF10:
    subi r0, r3, 0x1
    cmpw r24, r0
    bne lbl_8005BF28
    lwz r0, 0xcc(r28)
    ori r0, r0, 0x6
    stw r0, 0xcc(r28)
lbl_8005BF28:
    addi r3, r25, 0x1
    mulhwu r0, r30, r3
    srwi r0, r0, 5
    mulli r0, r0, 0x2f
    subf r25, r0, r3
    slwi r0, r25, 1
    lhax r21, r31, r0
    mr r3, r21
    bl fn_8005D164
    cmpwi r3, 0x0
    beq lbl_8005BF28
    mr r4, r21
    addi r3, r1, 0x8
    bl fn_8005C304
    lwz r3, 0x8(r1)
    bl fn_8005D33C
    sth r3, 0xd2(r28)
    lwz r3, 0xc(r1)
    bl fn_8005D33C
    sth r3, 0xd4(r28)
    lwz r3, 0x10(r1)
    bl fn_8005D33C
    cmpwi r24, 0x0
    sth r3, 0xd6(r28)
    bne lbl_8005BF98
    lwz r0, 0xcc(r28)
    ori r0, r0, 0x1
    stw r0, 0xcc(r28)
lbl_8005BF98:
    addi r3, r26, 0x1
    mulhwu r0, r22, r3
    srwi r0, r0, 3
    mulli r0, r0, 0x21
    subf r26, r0, r3
    slwi r0, r26, 1
    lhax r21, r23, r0
    mr r3, r21
    bl call_zz_8005d1d0_6
    cmpwi r3, 0x0
    beq lbl_8005BF98
    lha r0, 0x0(r27)
    addi r27, r27, 0x2
    sth r21, 0xd0(r28)
    addi r24, r24, 0x1
    slwi r0, r0, 4
    sth r0, 0xd8(r28)
    addi r28, r28, 0x14
lbl_8005BFE0:
    lwz r3, 0x7c(r29)
    cmpw r24, r3
    blt lbl_8005BF10
    lmw r21, 0x24(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_8005C000() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    lis r5, lbl_802094C8@ha
    stw r0, 0x54(r1)
    stmw r21, 0x24(r1)
    addi r29, r4, lbl_802261D8@l
    mr r21, r3
    addi r24, r5, lbl_802094C8@l
    lwz r0, 0x7c(r29)
    cmpwi r0, 0x0
    bne lbl_8005C03C
    li r0, 0x2
    stw r0, 0x7c(r29)
    b lbl_8005C044
lbl_8005C03C:
    li r0, 0x5
    stw r0, 0x7c(r29)
lbl_8005C044:
    addi r3, r24, 0x1bc
    li r4, 0x2f
    li r5, 0x0
    bl fn_8005AE8C
    addi r3, r24, 0x178
    li r4, 0x21
    li r5, 0x0
    bl fn_8005AE8C
    addi r3, r24, 0x21c
    li r4, 0x15
    li r5, 0x0
    bl fn_8005AE8C
    lis r4, lbl_80201020@ha
    lis r3, 0x3e10
    addi r5, r4, lbl_80201020@l
    lis r4, 0xae4c
    mr r28, r21
    subi r22, r3, 0x7c1f
    addi r27, r5, 0x60
    addi r23, r24, 0x178
    addi r30, r4, 0x415d
    addi r31, r24, 0x21c
    li r26, -0x1
    li r25, -0x1
    li r24, 0x0
    b lbl_8005C17C
lbl_8005C0AC:
    subi r0, r3, 0x1
    cmpw r24, r0
    bne lbl_8005C0C4
    lwz r0, 0xcc(r28)
    ori r0, r0, 0x6
    stw r0, 0xcc(r28)
lbl_8005C0C4:
    addi r3, r25, 0x1
    mulhwu r0, r30, r3
    srwi r0, r0, 5
    mulli r0, r0, 0x2f
    subf r25, r0, r3
    slwi r0, r25, 1
    lhax r21, r31, r0
    mr r3, r21
    bl fn_8005D164
    cmpwi r3, 0x0
    beq lbl_8005C0C4
    mr r4, r21
    addi r3, r1, 0x8
    bl fn_8005C304
    lwz r3, 0x8(r1)
    bl fn_8005D33C
    sth r3, 0xd2(r28)
    lwz r3, 0xc(r1)
    bl fn_8005D33C
    sth r3, 0xd4(r28)
    lwz r3, 0x10(r1)
    bl fn_8005D33C
    cmpwi r24, 0x0
    sth r3, 0xd6(r28)
    bne lbl_8005C134
    lwz r0, 0xcc(r28)
    ori r0, r0, 0x1
    stw r0, 0xcc(r28)
lbl_8005C134:
    addi r3, r26, 0x1
    mulhwu r0, r22, r3
    srwi r0, r0, 3
    mulli r0, r0, 0x21
    subf r26, r0, r3
    slwi r0, r26, 1
    lhax r21, r23, r0
    mr r3, r21
    bl call_zz_8005d1d0_5
    cmpwi r3, 0x0
    beq lbl_8005C134
    lha r0, 0x0(r27)
    addi r27, r27, 0x2
    sth r21, 0xd0(r28)
    addi r24, r24, 0x1
    slwi r0, r0, 4
    sth r0, 0xd8(r28)
    addi r28, r28, 0x14
lbl_8005C17C:
    lwz r3, 0x7c(r29)
    cmpw r24, r3
    blt lbl_8005C0AC
    lmw r21, 0x24(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_8005C19C() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    lis r5, lbl_802094C8@ha
    stw r0, 0x44(r1)
    stmw r22, 0x18(r1)
    addi r31, r4, lbl_802261D8@l
    mr r22, r3
    addi r26, r5, lbl_802094C8@l
    lwz r0, 0x7c(r31)
    cmpwi r0, 0x0
    bne lbl_8005C1D8
    li r0, 0x2
    stw r0, 0x7c(r31)
    b lbl_8005C1E0
lbl_8005C1D8:
    li r0, 0xf
    stw r0, 0x7c(r31)
lbl_8005C1E0:
    addi r3, r26, 0x178
    li r4, 0x21
    li r5, 0x0
    bl fn_8005AE8C
    addi r3, r26, 0x1bc
    li r4, 0x2f
    li r5, 0x0
    bl fn_8005AE8C
    addi r3, r26, 0x21c
    li r4, 0x15
    li r5, 0x0
    bl fn_8005AE8C
    lis r3, 0x3e10
    lis r4, 0xae4c
    mr r30, r22
    addi r28, r26, 0x178
    subi r27, r3, 0x7c1f
    addi r25, r4, 0x415d
    addi r26, r26, 0x21c
    li r24, -0x1
    li r23, -0x1
    li r29, 0x0
    b lbl_8005C2E4
lbl_8005C23C:
    addi r3, r23, 0x1
    mulhwu r0, r25, r3
    srwi r0, r0, 5
    mulli r0, r0, 0x2f
    subf r23, r0, r3
    slwi r0, r23, 1
    lhax r22, r26, r0
    mr r3, r22
    bl fn_8005D164
    cmpwi r3, 0x0
    beq lbl_8005C23C
    mr r4, r22
    addi r3, r1, 0x8
    bl fn_8005C304
    lwz r3, 0x8(r1)
    bl fn_8005D33C
    sth r3, 0xd2(r30)
    lwz r3, 0xc(r1)
    bl fn_8005D33C
    sth r3, 0xd4(r30)
    lwz r3, 0x10(r1)
    bl fn_8005D33C
    cmpwi r29, 0x0
    sth r3, 0xd6(r30)
    bne lbl_8005C2AC
    lwz r0, 0xcc(r30)
    ori r0, r0, 0x1
    stw r0, 0xcc(r30)
lbl_8005C2AC:
    addi r3, r24, 0x1
    mulhwu r0, r27, r3
    srwi r0, r0, 3
    mulli r0, r0, 0x21
    subf r24, r0, r3
    slwi r0, r24, 1
    lhax r22, r28, r0
    mr r3, r22
    bl call_zz_8005d1d0_7
    cmpwi r3, 0x0
    beq lbl_8005C2AC
    sth r22, 0xd0(r30)
    addi r30, r30, 0x14
    addi r29, r29, 0x1
lbl_8005C2E4:
    lwz r0, 0x7c(r31)
    cmpw r29, r0
    blt lbl_8005C23C
    lmw r22, 0x18(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8005C304() {
    nofralloc
    stwu r1, -0x110(r1)
    mflr r0
    lis r5, lbl_80201240@ha
    stw r0, 0x114(r1)
    addi r5, r5, lbl_80201240@l
    li r0, 0x1f
    addi r6, r1, 0x4
    stw r31, 0x10c(r1)
    mr r31, r3
    subi r5, r5, 0x4
    stw r30, 0x108(r1)
    mtctr r0
lbl_8005C334:
    lwz r3, 0x4(r5)
    lwzu r0, 0x8(r5)
    stw r3, 0x4(r6)
    stwu r0, 0x8(r6)
    bdnz lbl_8005C334
    lwz r0, 0x4(r5)
    mulli r7, r4, 0xc
    addi r5, r1, 0x8
    stw r0, 0x4(r6)
    addi r4, r1, 0xc
    addi r3, r1, 0x10
    lwzx r0, r5, r7
    lwzx r4, r4, r7
    stw r0, 0x0(r31)
    lwzx r0, r3, r7
    stw r4, 0x4(r31)
    stw r0, 0x8(r31)
    lwz r0, 0x8(r31)
    cmpwi r0, 0x0
    bne lbl_8005C3DC
    lis r3, lbl_80209684@ha
    addi r30, r3, lbl_80209684@l
lbl_8005C38C:
    bl HSD_Rand
    clrlwi r0, r3, 16
    mulli r0, r0, 0x2e
    srawi r0, r0, 16
    addze r3, r0
    addi r0, r3, 0x1
    slwi r0, r0, 1
    lhax r0, r30, r0
    stw r0, 0x8(r31)
    lwz r3, 0x8(r31)
    bl call_zz_8005d218_7
    cmpwi r3, 0x0
    beq lbl_8005C38C
    lwz r3, 0x8(r31)
    lwz r0, 0x0(r31)
    cmpw r3, r0
    beq lbl_8005C38C
    lwz r0, 0x4(r31)
    cmpw r3, r0
    beq lbl_8005C38C
lbl_8005C3DC:
    lwz r0, 0x114(r1)
    lwz r31, 0x10c(r1)
    lwz r30, 0x108(r1)
    mtlr r0
    addi r1, r1, 0x110
    blr
}

asm void fn_8005C3F4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl call_zz_8005c414_
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void call_zz_8005c414_() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    stw r0, 0x34(r1)
    stmw r22, 0x8(r1)
    addi r31, r4, lbl_802261D8@l
    mr r22, r3
    lwz r0, 0x7c(r31)
    cmpwi r0, 0x0
    bne lbl_8005C448
    li r0, 0x2
    stw r0, 0x7c(r31)
    b lbl_8005C450
lbl_8005C448:
    li r0, 0xa
    stw r0, 0x7c(r31)
lbl_8005C450:
    lis r3, lbl_80209640@ha
    li r4, 0x21
    addi r3, r3, lbl_80209640@l
    li r5, 0x0
    bl fn_8005AE8C
    lis r3, lbl_80209684@ha
    li r4, 0x2f
    addi r3, r3, lbl_80209684@l
    li r5, 0x0
    bl fn_8005AE8C
    lis r4, 0x3e10
    lis r3, lbl_80209640@ha
    mr r30, r22
    li r29, -0x1
    subi r25, r4, 0x7c1f
    addi r26, r3, lbl_80209640@l
    li r28, -0x1
    li r27, 0x0
    b lbl_8005C570
lbl_8005C49C:
    subi r0, r3, 0x1
    cmpw r27, r0
    bne lbl_8005C4D0
    li r3, 0x25
    bl fn_8005D33C
    sth r3, 0xd2(r30)
    li r3, 0x25
    bl fn_8005D328
    stw r3, 0xdc(r30)
    lwz r0, 0xcc(r30)
    ori r0, r0, 0x2
    stw r0, 0xcc(r30)
    b lbl_8005C538
lbl_8005C4D0:
    lis r4, 0xae4c
    lis r3, lbl_80209684@ha
    addi r23, r4, 0x415d
    addi r24, r3, lbl_80209684@l
lbl_8005C4E0:
    addi r3, r28, 0x1
    mulhwu r0, r23, r3
    srwi r0, r0, 5
    mulli r0, r0, 0x2f
    subf r28, r0, r3
    slwi r0, r28, 1
    lhax r22, r24, r0
    mr r3, r22
    bl call_zz_8005d218_7
    cmpwi r3, 0x0
    beq lbl_8005C4E0
    mr r3, r22
    bl fn_8005D33C
    sth r3, 0xd2(r30)
    mr r3, r22
    bl fn_8005D328
    cmpwi r27, 0x0
    stw r3, 0xdc(r30)
    bne lbl_8005C538
    lwz r0, 0xcc(r30)
    ori r0, r0, 0x1
    stw r0, 0xcc(r30)
lbl_8005C538:
    addi r3, r29, 0x1
    mulhwu r0, r25, r3
    srwi r0, r0, 3
    mulli r0, r0, 0x21
    subf r29, r0, r3
    slwi r0, r29, 1
    lhax r23, r26, r0
    mr r3, r23
    bl call_zz_8005d1d0_7
    cmpwi r3, 0x0
    beq lbl_8005C538
    sth r23, 0xd0(r30)
    addi r30, r30, 0x14
    addi r27, r27, 0x1
lbl_8005C570:
    lwz r3, 0x7c(r31)
    cmpw r27, r3
    blt lbl_8005C49C
    lmw r22, 0x8(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8005C590() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    stw r0, 0x34(r1)
    stmw r22, 0x8(r1)
    addi r31, r4, lbl_802261D8@l
    mr r22, r3
    lwz r0, 0x7c(r31)
    cmpwi r0, 0x0
    bne lbl_8005C5C4
    li r0, 0x2
    stw r0, 0x7c(r31)
    b lbl_8005C5CC
lbl_8005C5C4:
    li r0, 0xf
    stw r0, 0x7c(r31)
lbl_8005C5CC:
    lis r3, lbl_80209640@ha
    li r4, 0x21
    addi r3, r3, lbl_80209640@l
    li r5, 0x0
    bl fn_8005AE8C
    lis r3, lbl_80209684@ha
    li r4, 0x2f
    addi r3, r3, lbl_80209684@l
    li r5, 0x0
    bl fn_8005AE8C
    lis r4, 0x3e10
    lis r3, lbl_80209640@ha
    mr r30, r22
    li r29, -0x1
    subi r25, r4, 0x7c1f
    addi r26, r3, lbl_80209640@l
    li r28, -0x1
    li r27, 0x0
    b lbl_8005C6EC
lbl_8005C618:
    subi r0, r3, 0x1
    cmpw r27, r0
    bne lbl_8005C64C
    li r3, 0x25
    bl fn_8005D33C
    sth r3, 0xd2(r30)
    li r3, 0x25
    bl fn_8005D328
    stw r3, 0xdc(r30)
    lwz r0, 0xcc(r30)
    ori r0, r0, 0x2
    stw r0, 0xcc(r30)
    b lbl_8005C6B4
lbl_8005C64C:
    lis r4, 0xae4c
    lis r3, lbl_80209684@ha
    addi r23, r4, 0x415d
    addi r24, r3, lbl_80209684@l
lbl_8005C65C:
    addi r3, r28, 0x1
    mulhwu r0, r23, r3
    srwi r0, r0, 5
    mulli r0, r0, 0x2f
    subf r28, r0, r3
    slwi r0, r28, 1
    lhax r22, r24, r0
    mr r3, r22
    bl fn_8005D218
    cmpwi r3, 0x0
    beq lbl_8005C65C
    mr r3, r22
    bl fn_8005D33C
    sth r3, 0xd2(r30)
    mr r3, r22
    bl fn_8005D328
    cmpwi r27, 0x0
    stw r3, 0xdc(r30)
    bne lbl_8005C6B4
    lwz r0, 0xcc(r30)
    ori r0, r0, 0x1
    stw r0, 0xcc(r30)
lbl_8005C6B4:
    addi r3, r29, 0x1
    mulhwu r0, r25, r3
    srwi r0, r0, 3
    mulli r0, r0, 0x21
    subf r29, r0, r3
    slwi r0, r29, 1
    lhax r23, r26, r0
    mr r3, r23
    bl fn_8005D1D0
    cmpwi r3, 0x0
    beq lbl_8005C6B4
    sth r23, 0xd0(r30)
    addi r30, r30, 0x14
    addi r27, r27, 0x1
lbl_8005C6EC:
    lwz r3, 0x7c(r31)
    cmpw r27, r3
    blt lbl_8005C618
    lmw r22, 0x8(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8005C70C() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    stw r0, 0x34(r1)
    stmw r22, 0x8(r1)
    addi r31, r4, lbl_802261D8@l
    mr r22, r3
    lwz r0, 0x7c(r31)
    cmpwi r0, 0x0
    bne lbl_8005C740
    li r0, 0x2
    stw r0, 0x7c(r31)
    b lbl_8005C748
lbl_8005C740:
    li r0, 0x17
    stw r0, 0x7c(r31)
lbl_8005C748:
    lis r3, lbl_80209640@ha
    li r4, 0x21
    addi r3, r3, lbl_80209640@l
    li r5, 0x0
    bl fn_8005AE8C
    lis r3, lbl_80209684@ha
    li r4, 0x2f
    addi r3, r3, lbl_80209684@l
    li r5, 0x0
    bl fn_8005AE8C
    lis r4, 0x3e10
    lis r3, lbl_80209640@ha
    mr r30, r22
    li r29, -0x1
    subi r25, r4, 0x7c1f
    addi r26, r3, lbl_80209640@l
    li r28, -0x1
    li r27, 0x0
    b lbl_8005C868
lbl_8005C794:
    subi r0, r3, 0x1
    cmpw r27, r0
    bne lbl_8005C7C8
    li r3, 0x25
    bl fn_8005D33C
    sth r3, 0xd2(r30)
    li r3, 0x25
    bl fn_8005D328
    stw r3, 0xdc(r30)
    lwz r0, 0xcc(r30)
    ori r0, r0, 0x2
    stw r0, 0xcc(r30)
    b lbl_8005C830
lbl_8005C7C8:
    lis r4, 0xae4c
    lis r3, lbl_80209684@ha
    addi r23, r4, 0x415d
    addi r24, r3, lbl_80209684@l
lbl_8005C7D8:
    addi r3, r28, 0x1
    mulhwu r0, r23, r3
    srwi r0, r0, 5
    mulli r0, r0, 0x2f
    subf r28, r0, r3
    slwi r0, r28, 1
    lhax r22, r24, r0
    mr r3, r22
    bl call_zz_8005d218_4
    cmpwi r3, 0x0
    beq lbl_8005C7D8
    mr r3, r22
    bl fn_8005D33C
    sth r3, 0xd2(r30)
    mr r3, r22
    bl fn_8005D328
    cmpwi r27, 0x0
    stw r3, 0xdc(r30)
    bne lbl_8005C830
    lwz r0, 0xcc(r30)
    ori r0, r0, 0x1
    stw r0, 0xcc(r30)
lbl_8005C830:
    addi r3, r29, 0x1
    mulhwu r0, r25, r3
    srwi r0, r0, 3
    mulli r0, r0, 0x21
    subf r29, r0, r3
    slwi r0, r29, 1
    lhax r23, r26, r0
    mr r3, r23
    bl call_zz_8005d1d0_4
    cmpwi r3, 0x0
    beq lbl_8005C830
    sth r23, 0xd0(r30)
    addi r30, r30, 0x14
    addi r27, r27, 0x1
lbl_8005C868:
    lwz r3, 0x7c(r31)
    cmpw r27, r3
    blt lbl_8005C794
    lmw r22, 0x8(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8005C888() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    stw r0, 0x44(r1)
    stmw r21, 0x14(r1)
    addi r31, r4, lbl_802261D8@l
    mr r21, r3
    lwz r0, 0x7c(r31)
    cmpwi r0, 0x0
    bne lbl_8005C8BC
    li r0, 0x2
    stw r0, 0x7c(r31)
    b lbl_8005C8C4
lbl_8005C8BC:
    li r0, 0xa
    stw r0, 0x7c(r31)
lbl_8005C8C4:
    lis r3, lbl_80209684@ha
    li r4, 0x2f
    addi r3, r3, lbl_80209684@l
    li r5, 0x0
    bl fn_8005AE8C
    lis r3, lbl_80209640@ha
    li r4, 0x21
    addi r3, r3, lbl_80209640@l
    li r5, 0x0
    bl fn_8005AE8C
    lis r3, lbl_80201020@ha
    lis r4, 0x3e10
    addi r5, r3, lbl_80201020@l
    lis r3, lbl_80209640@ha
    mr r30, r21
    subi r24, r4, 0x7c1f
    addi r29, r5, 0x30
    addi r25, r3, lbl_80209640@l
    li r28, -0x1
    li r27, -0x1
    li r26, 0x0
    b lbl_8005CA00
lbl_8005C91C:
    subi r0, r3, 0x1
    cmpw r26, r0
    bne lbl_8005C950
    li r3, 0x25
    bl fn_8005D33C
    sth r3, 0xd2(r30)
    li r3, 0x25
    bl fn_8005D328
    stw r3, 0xdc(r30)
    lwz r0, 0xcc(r30)
    ori r0, r0, 0x6
    stw r0, 0xcc(r30)
    b lbl_8005C9B8
lbl_8005C950:
    lis r4, 0xae4c
    lis r3, lbl_80209684@ha
    addi r22, r4, 0x415d
    addi r23, r3, lbl_80209684@l
lbl_8005C960:
    addi r3, r27, 0x1
    mulhwu r0, r22, r3
    srwi r0, r0, 5
    mulli r0, r0, 0x2f
    subf r27, r0, r3
    slwi r0, r27, 1
    lhax r21, r23, r0
    mr r3, r21
    bl call_zz_8005d218_5
    cmpwi r3, 0x0
    beq lbl_8005C960
    mr r3, r21
    bl fn_8005D33C
    sth r3, 0xd2(r30)
    mr r3, r21
    bl fn_8005D328
    cmpwi r26, 0x0
    stw r3, 0xdc(r30)
    bne lbl_8005C9B8
    lwz r0, 0xcc(r30)
    ori r0, r0, 0x1
    stw r0, 0xcc(r30)
lbl_8005C9B8:
    addi r3, r28, 0x1
    mulhwu r0, r24, r3
    srwi r0, r0, 3
    mulli r0, r0, 0x21
    subf r28, r0, r3
    slwi r0, r28, 1
    lhax r22, r25, r0
    mr r3, r22
    bl call_zz_8005d1d0_5
    cmpwi r3, 0x0
    beq lbl_8005C9B8
    lha r0, 0x0(r29)
    addi r29, r29, 0x2
    sth r22, 0xd0(r30)
    addi r26, r26, 0x1
    slwi r0, r0, 4
    sth r0, 0xd8(r30)
    addi r30, r30, 0x14
lbl_8005CA00:
    lwz r3, 0x7c(r31)
    cmpw r26, r3
    blt lbl_8005C91C
    lmw r21, 0x14(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8005CA20() {
    nofralloc
    lis r5, lbl_802261D8@ha
    lis r4, lbl_802231E8@ha
    addi r6, r5, lbl_802261D8@l
    lwz r0, 0x7c(r6)
    addi r4, r4, lbl_802231E8@l
    lha r5, 0x6(r4)
    cmpwi r0, 0x0
    bne lbl_8005CA4C
    li r0, 0x2
    stw r0, 0x7c(r6)
    b lbl_8005CA54
lbl_8005CA4C:
    li r0, 0x18
    stw r0, 0x7c(r6)
lbl_8005CA54:
    cmpwi r5, 0x3
    blt lbl_8005CA60
    li r5, 0x2
lbl_8005CA60:
    lis r4, lbl_80201140@ha
    slwi r5, r5, 6
    addi r0, r4, lbl_80201140@l
    add r4, r0, r5
    li r5, 0x0
    b lbl_8005CAE8
lbl_8005CA78:
    cmpwi r5, 0xa
    bne lbl_8005CA90
    lwz r0, 0xcc(r3)
    ori r0, r0, 0x6
    stw r0, 0xcc(r3)
    b lbl_8005CAA4
lbl_8005CA90:
    cmpwi r5, 0x0
    bne lbl_8005CAA4
    lwz r0, 0xcc(r3)
    ori r0, r0, 0x1
    stw r0, 0xcc(r3)
lbl_8005CAA4:
    cmpwi r5, 0x6
    beq lbl_8005CAC4
    cmpwi r5, 0xa
    beq lbl_8005CAC4
    cmpwi r5, 0x10
    beq lbl_8005CAC4
    cmpwi r5, 0x17
    bne lbl_8005CAD0
lbl_8005CAC4:
    lwz r0, 0xcc(r3)
    ori r0, r0, 0x80
    stw r0, 0xcc(r3)
lbl_8005CAD0:
    lha r0, 0x0(r4)
    addi r4, r4, 0x2
    addi r5, r5, 0x1
    slwi r0, r0, 4
    sth r0, 0xd8(r3)
    addi r3, r3, 0x14
lbl_8005CAE8:
    lwz r0, 0x7c(r6)
    cmpw r5, r0
    blt lbl_8005CA78
    blr
}

asm void call_zz_8005cb18_() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_8005CB18
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8005CB18() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    lis r5, lbl_802261D8@ha
    lis r4, lbl_802231E8@ha
    stw r0, 0x44(r1)
    stmw r21, 0x14(r1)
    addi r31, r5, lbl_802261D8@l
    mr r26, r3
    addi r3, r4, lbl_802231E8@l
    lwz r0, 0x7c(r31)
    lha r22, 0x4(r3)
    cmpwi r0, 0x0
    bne lbl_8005CB58
    li r0, 0x2
    stw r0, 0x7c(r31)
    b lbl_8005CB60
lbl_8005CB58:
    li r0, 0xa
    stw r0, 0x7c(r31)
lbl_8005CB60:
    cmpwi r22, 0x4
    blt lbl_8005CB6C
    li r22, 0x3
lbl_8005CB6C:
    lis r3, lbl_80209640@ha
    li r4, 0x21
    addi r3, r3, lbl_80209640@l
    li r5, 0x0
    bl fn_8005AE8C
    lis r3, lbl_80209684@ha
    li r4, 0x2f
    addi r3, r3, lbl_80209684@l
    li r5, 0x0
    bl fn_8005AE8C
    lis r3, lbl_80209684@ha
    addi r3, r3, lbl_80209684@l
    lha r3, 0x5c(r3)
    bl fn_8005D33C
    mulli r6, r22, 0x30
    lis r5, lbl_80201020@ha
    lis r4, 0x3e10
    stw r3, 0x2ac(r26)
    addi r0, r5, lbl_80201020@l
    lis r3, lbl_80209640@ha
    mr r30, r26
    add r29, r0, r6
    subi r24, r4, 0x7c1f
    addi r25, r3, lbl_80209640@l
    li r28, -0x1
    li r27, -0x1
    li r26, 0x0
    b lbl_8005CCC0
lbl_8005CBDC:
    subi r0, r3, 0x1
    cmpw r26, r0
    bne lbl_8005CC10
    li r3, 0x25
    bl fn_8005D33C
    sth r3, 0xd2(r30)
    li r3, 0x25
    bl fn_8005D328
    stw r3, 0xdc(r30)
    lwz r0, 0xcc(r30)
    ori r0, r0, 0x6
    stw r0, 0xcc(r30)
    b lbl_8005CC78
lbl_8005CC10:
    lis r4, 0xae4c
    lis r3, lbl_80209684@ha
    addi r22, r4, 0x415d
    addi r23, r3, lbl_80209684@l
lbl_8005CC20:
    addi r3, r27, 0x1
    mulhwu r0, r22, r3
    srwi r0, r0, 5
    mulli r0, r0, 0x2f
    subf r27, r0, r3
    slwi r0, r27, 1
    lhax r21, r23, r0
    mr r3, r21
    bl call_zz_8005d218_6
    cmpwi r3, 0x0
    beq lbl_8005CC20
    mr r3, r21
    bl fn_8005D33C
    sth r3, 0xd2(r30)
    mr r3, r21
    bl fn_8005D328
    cmpwi r26, 0x0
    stw r3, 0xdc(r30)
    bne lbl_8005CC78
    lwz r0, 0xcc(r30)
    ori r0, r0, 0x1
    stw r0, 0xcc(r30)
lbl_8005CC78:
    addi r3, r28, 0x1
    mulhwu r0, r24, r3
    srwi r0, r0, 3
    mulli r0, r0, 0x21
    subf r28, r0, r3
    slwi r0, r28, 1
    lhax r22, r25, r0
    mr r3, r22
    bl call_zz_8005d1d0_6
    cmpwi r3, 0x0
    beq lbl_8005CC78
    lha r0, 0x0(r29)
    addi r29, r29, 0x2
    sth r22, 0xd0(r30)
    addi r26, r26, 0x1
    slwi r0, r0, 4
    sth r0, 0xd8(r30)
    addi r30, r30, 0x14
lbl_8005CCC0:
    lwz r3, 0x7c(r31)
    cmpw r26, r3
    blt lbl_8005CBDC
    lmw r21, 0x14(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8005CCE0() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    lis r5, lbl_802261D8@ha
    lis r4, lbl_802231E8@ha
    stw r0, 0x44(r1)
    stmw r21, 0x14(r1)
    addi r31, r5, lbl_802261D8@l
    mr r26, r3
    addi r3, r4, lbl_802231E8@l
    lwz r0, 0x7c(r31)
    lha r22, 0x4(r3)
    cmpwi r0, 0x0
    bne lbl_8005CD20
    li r0, 0x2
    stw r0, 0x7c(r31)
    b lbl_8005CD28
lbl_8005CD20:
    li r0, 0xa
    stw r0, 0x7c(r31)
lbl_8005CD28:
    cmpwi r22, 0x4
    blt lbl_8005CD34
    li r22, 0x3
lbl_8005CD34:
    lis r3, lbl_80209640@ha
    li r4, 0x21
    addi r3, r3, lbl_80209640@l
    li r5, 0x0
    bl fn_8005AE8C
    lis r3, lbl_80209684@ha
    li r4, 0x2f
    addi r3, r3, lbl_80209684@l
    li r5, 0x0
    bl fn_8005AE8C
    lis r3, lbl_80209684@ha
    addi r3, r3, lbl_80209684@l
    lha r3, 0x5c(r3)
    bl fn_8005D33C
    mulli r6, r22, 0x30
    lis r5, lbl_80201020@ha
    lis r4, 0x3e10
    stw r3, 0x2ac(r26)
    addi r0, r5, lbl_80201020@l
    lis r3, lbl_80209640@ha
    mr r30, r26
    add r29, r0, r6
    subi r24, r4, 0x7c1f
    addi r25, r3, lbl_80209640@l
    li r28, -0x1
    li r27, -0x1
    li r26, 0x0
    b lbl_8005CE88
lbl_8005CDA4:
    subi r0, r3, 0x1
    cmpw r26, r0
    bne lbl_8005CDD8
    li r3, 0x25
    bl fn_8005D33C
    sth r3, 0xd2(r30)
    li r3, 0x25
    bl fn_8005D328
    stw r3, 0xdc(r30)
    lwz r0, 0xcc(r30)
    ori r0, r0, 0x6
    stw r0, 0xcc(r30)
    b lbl_8005CE40
lbl_8005CDD8:
    lis r4, 0xae4c
    lis r3, lbl_80209684@ha
    addi r22, r4, 0x415d
    addi r23, r3, lbl_80209684@l
lbl_8005CDE8:
    addi r3, r27, 0x1
    mulhwu r0, r22, r3
    srwi r0, r0, 5
    mulli r0, r0, 0x2f
    subf r27, r0, r3
    slwi r0, r27, 1
    lhax r21, r23, r0
    mr r3, r21
    bl call_zz_8005d218_6
    cmpwi r3, 0x0
    beq lbl_8005CDE8
    mr r3, r21
    bl fn_8005D33C
    sth r3, 0xd2(r30)
    mr r3, r21
    bl fn_8005D328
    cmpwi r26, 0x0
    stw r3, 0xdc(r30)
    bne lbl_8005CE40
    lwz r0, 0xcc(r30)
    ori r0, r0, 0x1
    stw r0, 0xcc(r30)
lbl_8005CE40:
    addi r3, r28, 0x1
    mulhwu r0, r24, r3
    srwi r0, r0, 3
    mulli r0, r0, 0x21
    subf r28, r0, r3
    slwi r0, r28, 1
    lhax r22, r25, r0
    mr r3, r22
    bl call_zz_8005d1d0_6
    cmpwi r3, 0x0
    beq lbl_8005CE40
    lha r0, 0x0(r29)
    addi r29, r29, 0x2
    sth r22, 0xd0(r30)
    addi r26, r26, 0x1
    slwi r0, r0, 4
    sth r0, 0xd8(r30)
    addi r30, r30, 0x14
lbl_8005CE88:
    lwz r3, 0x7c(r31)
    addi r0, r3, 0x1
    cmpw r26, r0
    blt lbl_8005CDA4
    lmw r21, 0x14(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

#else
/* RKO (16/10/26 15:28) — T5.67: C del port de code_80057598.c, escrito desde el asm. De momento, lo que alcanza el modo
 * híbrido de T5.66 (vscom, entreno y la partida real) en la preparación de los combates de modo y misión: el modo de
 * partida es GameCfg +0x14 (lbl_802261D8; entradas de jugador de 0x2BC B desde +0x14C, nº en +0x9C), el número de
 * rondas o rivales +0x7C, la ronda +0x84, el rival actual +0x148 (entrada de 0x14 B de la lista +0xCC de un jugador),
 * el nivel de la CPU +0x98 (0..255) y la partida guardada lbl_802231E8 (+0x4/+0x6 s16: dificultad).
 * - fn_800575A0(x): guarda x en lbl_80277098.
 * - fn_8005AE6C(e): entrada de rival a 0 (+0x0 y +0x10 palabras, +0x4/+0x6/+0xC/+0xE medias).
 * - fn_80059224: los +0x400 de las cuatro entradas de jugador (0x400 + 0x2BC·k) a 255 como mucho (con signo).
 * - fn_800593FC / fn_80059284: nivel de la CPU +0x98 según el modo (ronda·0xC o ·4, ronda·8.8 con fctiwz, dificultad
 *   guardada·0x55 o el +0xC del rival actual), recortado a 0..255; fn_80059284 además llama a fn_80029B54 salvo en los
 *   modos 0x12 y 0x16, y en el modo 4 (y el 2 desde su segunda comprobación) sale sin hacer nada con el bit 0x20000000
 *   de +0x8 y el escenario +0x40 = 0x10F (o 0x4B/0x70), o con el bit 0x20 de +0x8.
 * - fn_8005AE8C(a, n): baraja los n s16 de a (para i < n − 1, intercambia a[i] con a[i + (HSD_Rand() >> 8) mod (n − i)],
 *   divw de Gekko).
 * - fn_8005ABA0(p): en los modos 3 y 0x17-0x19, el +0x40 de p en el +0x18C de cada jugador con +0x152 = 2.
 * - fn_8005AC08: jugador de referencia (en los modos 3 y 0x17-0x19, el último con el bit 0x4 de +0x14C; si no, el que
 *   tenga +0x152 = 2, o el segundo si su +0x40E = 2; por defecto el primero), ronda = su +0x40, rival = su lista +0xCC
 *   en (ronda mod +0x7C), y sus +0x4/+0x6/+0x10 en +0x80/+0x48/+0x58; después fn_80030B94.
 * - fn_8005ACFC(pl, x): con el nivel de depuración (MenuCursor +0x0, s16) > 3, +0x7C = 0; las 24 entradas de rival de pl a
 *   0 y el reparto de rivales del modo (tabla de salto: 2 fn_8005CCE0, 3 fn_8005CB18, 4 fn_8005BE48, 8 fn_8005C590,
 *   9 fn_8005C888, 13 fn_8005B0DC, 18 fn_8005CA20, 21 fn_8005C70C, 23 call_zz_8005c414_, 24 fn_8005C3F4,
 *   25 call_zz_8005cb18_, 26 fn_8005C19C, 27 fn_8005C000; el resto, fn_8005AF08).
 * - fn_8005CA20(pl, x): 2 rondas (o 24 si +0x7C no era 0), y por ronda i el escenario de la tabla lbl_80201140 de la
 *   dificultad guardada +0x6 (como mucho 2; s16·16 en +0xD8), con los bits 0x1 en la primera, 0x6 en la 11.ª y 0x80
 *   en las 7.ª, 11.ª, 17.ª y 24.ª.
 * - fn_8005AF08(pl, x): 4 rondas (dificultad guardada +0x4, como mucho 3); baraja los 33 escenarios lbl_80209640 y los
 *   47 personajes lbl_80209684, +0x2AC de pl = el último personaje; por ronda, los bits 0x1 / 0x6 (primera / última),
 *   el siguiente escenario elegible (call_zz_8005d1d0_2) en +0xD0, el siguiente personaje elegible (call_zz_8005d218_2)
 *   con su traje (fn_8005D33C) en +0xD2 y el alternativo (fn_8005D328) en +0xDC, y el +0xD8 = tabla lbl_80201020 de la
 *   dificultad·16; después, el traje de los +0xA8 primeros personajes de la lista en GameCfg +0xE8 + 4·i. Los índices
 *   de las dos búsquedas en anillo salen de r25/r26 sin iniciar (los del llamador): aquí empiezan en 0, como en el
 *   arnés de ppcdiff (la lista ya está barajada, así que solo cambia cuál se elige).
 *   RKO (29/10/26 17:17) — T5.78 (P5): r26 ya no empieza en 0: es el que deja la VM (seq_exec_r26; ver fn_8005AF08). */
extern u32 seq_exec_r26;           /* seq_main.c: r26 de la consola (0x802103A0 dentro de SEQ_Exec, 0 fuera) */
#include "guest/ppcfp.h"
#include "guest/ppcint.h"

#define MS_W(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define MS_S(p, o) (((gs32*)((u8*)(p) + (o)))->v)
#define MS_H(p, o) (((gs16*)((u8*)(p) + (o)))->v)
#define MS_A(a)    DP(u8, (a))

extern u8 lbl_802261D8[];          /* GameCfg */
extern u8 lbl_802231E8[];          /* partida guardada */
extern u8 lbl_802233A8[];          /* MenuCursor: +0x0 nivel de depuración */
extern u8 lbl_80201020[];          /* .data: escenarios por ronda (s16, 0x30 B por dificultad) */
extern u8 lbl_80201140[];          /* .data: escenarios por ronda (s16, 0x40 B por dificultad) */
extern u8 lbl_80209640[];          /* .data: 33 escenarios (s16) */
extern u8 lbl_80209684[];          /* .data: 47 personajes (s16) */
extern gu32 lbl_80277098;          /* .sbss */
extern const gf32 lbl_80278D60;    /* 8.8 */
u32 HSD_Rand(void);
void fn_80029B54(void);                    /* camera.c */
void fn_80030B94(void);                    /* code_8002e6dc.c */
s32 call_zz_8005d1d0_2(s32 x);             /* chr_tbl.c: escenario elegible */
s32 call_zz_8005d218_2(s32 x);             /* chr_tbl.c: personaje elegible */
s32 fn_8005D328(s32 c);                    /* chr_tbl.c: traje alternativo */
s32 fn_8005D33C(s32 c);                    /* chr_tbl.c: traje por defecto */
void fn_800575A0(int x);
void fn_80059224(void);
void fn_80059284(void);
void fn_800593FC(void);
void fn_8005ABA0(void* p);
void fn_8005AC08(void);
void fn_8005ACFC(u8* pl, s32 x);
void fn_8005AE6C(void* e);
void fn_8005AE8C(void* a, s32 n);
void fn_8005AF08(u8* pl, s32 x);
void fn_8005CA20(u8* pl, s32 x);
void fn_8005CCE0(u8* pl, s32 x);
void fn_8005CB18(u8* pl, s32 x);
void call_zz_8005cb18_(u8* pl, s32 x);
void fn_8005C590(u8* pl, s32 x);
void fn_8005C70C(u8* pl, s32 x);
void call_zz_8005c414_(u8* pl, s32 x);
void fn_8005C3F4(u8* pl, s32 x);
void fn_8005C19C(u8* pl, s32 x);
void fn_8005C888(u8* pl, s32 x);
void fn_8005B0DC(u8* pl, s32 x);
void fn_8005C000(u8* pl, s32 x);
void fn_8005BE48(u8* pl, s32 x);

void fn_800575A0(int x) { lbl_80277098.v = (u32)x; }

void fn_8005AE6C(void* e) {
    MS_W(e, 0x0) = 0;
    MS_H(e, 0x4) = 0;
    MS_H(e, 0x6) = 0;
    MS_H(e, 0xC) = 0;
    MS_H(e, 0xE) = 0;
    MS_W(e, 0x10) = 0;
}

void fn_80059224(void) {
    u8* g = lbl_802261D8;

    if (MS_S(g, 0x400) > 0xFF) MS_S(g, 0x400) = 0xFF;
    if (MS_S(g, 0x6BC) > 0xFF) MS_S(g, 0x6BC) = 0xFF;
    if (MS_S(g, 0x978) > 0xFF) MS_S(g, 0x978) = 0xFF;
    if (MS_S(g, 0xC34) > 0xFF) MS_S(g, 0xC34) = 0xFF;
}

/* +0x98 = el +0xC (s16) del rival actual +0x148 */
static void ms_lvl_rival(u8* g) { MS_S(g, 0x98) = MS_H(MS_A(MS_W(g, 0x148)), 0xC); }

/* +0x98 recortado a 0..255 (con signo; relee el campo) */
static void ms_lvl_clamp(u8* g) {
    if (MS_S(g, 0x98) < 0) MS_S(g, 0x98) = 0;
    if (MS_S(g, 0x98) > 0xFF) MS_S(g, 0x98) = 0xFF;
}

void fn_80059284(void) {
    u8* g = lbl_802261D8;

    switch ((u32)MS_W(g, 0x14)) {
    case 8: case 21: case 23: case 24:
        MS_W(g, 0x98) = MS_W(g, 0x84) << 2;
        break;
    case 26:
        MS_S(g, 0x98) = PPC_FCTIWZ(PPC_FMULS(lbl_80278D60.v, (f32)MS_S(g, 0x84)));
        break;
    case 19: case 20:
    case 10: case 11:
        MS_S(g, 0x98) = MS_H(lbl_802231E8, 0x4) * 0x55;
        break;
    case 18:
        ms_lvl_rival(g);
        break;
    case 4:
        if ((MS_W(g, 0x8) & 0x20000000) && MS_S(g, 0x40) == 0x10F) return;
        /* fallthrough */
    case 2:
        if ((MS_W(g, 0x8) & 0x20000000) && (MS_S(g, 0x40) == 0x4B || MS_S(g, 0x40) == 0x70)) return;
        if (MS_W(g, 0x8) & 0x20) return;
        /* fallthrough */
    default:
        ms_lvl_rival(g);
        break;
    }
    ms_lvl_clamp(g);
    if (MS_S(g, 0x14) == 0x16 || MS_S(g, 0x14) == 0x12) return;
    fn_80029B54();
}

void fn_800593FC(void) {
    u8* g = lbl_802261D8;

    switch ((u32)MS_W(g, 0x14)) {
    case 8: case 21: case 23: case 24: case 26:
        MS_W(g, 0x98) = MS_W(g, 0x84) * 0xC;
        break;
    case 19: case 20:
        MS_S(g, 0x98) = MS_H(lbl_802231E8, 0x4) * 0x55;
        break;
    default:
        ms_lvl_rival(g);
        break;
    }
    ms_lvl_clamp(g);
}

void fn_8005AE8C(void* a, s32 n) {
    u32 b = GADDR(a);
    s32 i;

    for (i = 0; i < n - 1; i++) {
        s32 r = (s32)HSD_Rand() >> 8;
        u32 j = (u32)(i + PPC_MODW(r, n - i));
        s16 t = MS_H(MS_A(b), (u32)i << 1);

        MS_H(MS_A(b), (u32)i << 1) = MS_H(MS_A(b + (j << 1)), 0);
        MS_H(MS_A(b + (j << 1)), 0) = t;
    }
}

/* ¿modo 3 o 0x17-0x19? (cmpwi) */
static int ms_mode_team(u8* g) {
    s32 m = MS_S(g, 0x14);

    if (m >= 0x17) return m < 0x1A;
    return m == 3;
}

void fn_8005ABA0(void* p) {
    u8* g = lbl_802261D8;
    s32 i;
    u32 e;

    if (!ms_mode_team(g)) return;
    for (i = 0, e = GADDR(g); i < MS_S(g, 0x9C); i++, e += 0x2BC) {
        if (MS_H(MS_A(e), 0x152) == 2) MS_H(MS_A(e), 0x18C) = MS_H(p, 0x40);
    }
}

void fn_8005AC08(void) {
    u8* g = lbl_802261D8;
    u32 base = GADDR(g), r = 0, e;
    s32 n, k;

    if (ms_mode_team(g)) {
        n = MS_S(g, 0x9C);
        for (k = 0, e = base; k < n; k++, e += 0x2BC) {
            if (DP(gu16, e + 0x14C)->v & 4) r = e + 0x14C;
        }
    } else {
        if (MS_H(g, 0x152) == 2) r = base + 0x14C;
        if (MS_H(g, 0x40E) == 2) r = base + 0x408;
    }
    if (r == 0) r = base + 0x14C;
    {
        s32 rd = MS_H(MS_A(r), 0x40);
        u32 ent;

        MS_S(g, 0x84) = rd;
        ent = r + (u32)PPC_MODW(rd, MS_S(g, 0x7C)) * 0x14 + 0xCC;
        MS_W(g, 0x148) = ent;
        MS_S(g, 0x80) = MS_H(MS_A(ent), 0x4);
        MS_S(g, 0x48) = MS_H(MS_A(ent), 0x6);
        MS_W(g, 0x58) = MS_W(MS_A(ent), 0x10);
    }
    fn_80030B94();
}

/* RKO (16/10/26 15:52) — T5.67: fn_8005A9A4(x) (1 llamada en el modo híbrido de vscom; la llaman los resultados de
 * combate de code_80033cd0.c), desde el asm: fin de una ronda. Jugador de referencia como en fn_8005AC08 pero sin el
 * valor por defecto (si no hay ninguno, el asm usa el r30 del llamador sin iniciar: aquí 0, y el +0x40 falla igual que en
 * el arnés). En los modos 8, 21, 23, 24 y 26: con fn_8002DB80 ≠ 0, +0x144 |= 4 (y 1); si no, con fn_8002DB14 ≠ 0, el
 * reparto de la ronda siguiente (8 y 26 fn_8005C590, 21 fn_8005C70C, 23-24 call_zz_8005c414_ de los dos primeros
 * jugadores y fn_8005B2BC), y después la ronda del jugador (+0x40, s16) + 1, fn_8005ABA0, fn_8005AC08 (y 0). En los
 * demás: con fn_8002DB80 ≠ 0, ronda del jugador + 1, GameCfg +0x84 + 1, fn_8005ABA0 y +0x144 |= 4 (y 1); si no, ronda
 * + 1, fn_8005ABA0 y fn_8005AC08 (y 0). Ningún llamador lee el 1/0 que deja en r3: la firma es void, como la declara
 * code_80033cd0.c. */
s32 fn_8002DB80(void);                     /* chr_obj.c */
s32 fn_8002DB14(void);                     /* chr_obj.c */
void fn_8005B2BC(void);                    /* el asm le pone r3 = 0, que no lee */
void fn_8005A9A4(s32 x);

/* ronda del jugador r (+0x40, s16) + 1 */
static void ms_round_inc(u32 r) { MS_H(MS_A(r), 0x40) = (s16)(MS_H(MS_A(r), 0x40) + 1); }

void fn_8005A9A4(s32 x) {
    u8* g = lbl_802261D8;
    u32 base = GADDR(g), r = 0, e, m;
    s32 n, k;

    if (ms_mode_team(g)) {
        n = MS_S(g, 0x9C);
        for (k = 0, e = base; k < n; k++, e += 0x2BC) {
            if (DP(gu16, e + 0x14C)->v & 4) r = e + 0x14C;
        }
    } else {
        if (MS_H(g, 0x152) == 2) r = base + 0x14C;
        if (MS_H(g, 0x40E) == 2) r = base + 0x408;
    }
    m = MS_W(g, 0x14);
    if (m == 8 || m == 21 || m == 23 || m == 24 || m == 26) {
        if (fn_8002DB80() != 0) {
            MS_W(g, 0x144) |= 4;
            return;
        }
        if (fn_8002DB14() != 0) {
            switch (MS_W(g, 0x14)) {
            case 8: case 26:
                fn_8005C590(MS_A(r), x);
                break;
            case 21:
                fn_8005C70C(MS_A(r), x);
                break;
            case 23: case 24:
                call_zz_8005c414_(g + 0x14C, x);
                call_zz_8005c414_(g + 0x408, x);
                fn_8005B2BC();
                break;
            default:
                break;
            }
        }
        ms_round_inc(r);
        fn_8005ABA0(MS_A(r));
        fn_8005AC08();
        return;
    }
    if (fn_8002DB80() != 0) {
        ms_round_inc(r);
        MS_W(g, 0x84) += 1;
        fn_8005ABA0(MS_A(r));
        MS_W(g, 0x144) |= 4;
        return;
    }
    ms_round_inc(r);
    fn_8005ABA0(MS_A(r));
    fn_8005AC08();
}

void fn_8005ACFC(u8* pl, s32 x) {
    u8* g = lbl_802261D8;
    s32 i;

    if (MS_H(lbl_802233A8, 0x0) > 3) MS_W(g, 0x7C) = 0;
    for (i = 0; i < 0x18; i++) fn_8005AE6C(pl + 0xCC + i * 0x14);
    switch ((u32)MS_W(g, 0x14)) {
    case 2: fn_8005CCE0(pl, x); break;
    case 3: fn_8005CB18(pl, x); break;
    case 25: call_zz_8005cb18_(pl, x); break;
    case 18: fn_8005CA20(pl, x); break;
    case 8: fn_8005C590(pl, x); break;
    case 21: fn_8005C70C(pl, x); break;
    case 23: call_zz_8005c414_(pl, x); break;
    case 24: fn_8005C3F4(pl, x); break;
    case 26: fn_8005C19C(pl, x); break;
    case 9: fn_8005C888(pl, x); break;
    case 13: fn_8005B0DC(pl, x); break;
    case 27: fn_8005C000(pl, x); break;
    case 4: fn_8005BE48(pl, x); break;
    default: fn_8005AF08(pl, x); break;
    }
}

void fn_8005CA20(u8* pl, s32 x) {
    u8* g = lbl_802261D8;
    s32 d = MS_H(lbl_802231E8, 0x6), i;
    u32 tb, e;

    (void)x;
    MS_W(g, 0x7C) = (MS_W(g, 0x7C) == 0) ? 2 : 0x18;
    if (d >= 3) d = 2;
    tb = GADDR(lbl_80201140) + ((u32)d << 6);
    for (i = 0, e = GADDR(pl); i < MS_S(g, 0x7C); i++, e += 0x14, tb += 2) {
        if (i == 10) {
            MS_W(MS_A(e), 0xCC) |= 6;
        } else if (i == 0) {
            MS_W(MS_A(e), 0xCC) |= 1;
        }
        if (i == 6 || i == 10 || i == 0x10 || i == 0x17) MS_W(MS_A(e), 0xCC) |= 0x80;
        MS_H(MS_A(e), 0xD8) = (s16)((u32)MS_H(MS_A(tb), 0) << 4);
    }
}

void fn_8005AF08(u8* pl, s32 x) {
    u8* g = lbl_802261D8;
    s32 d, i;
    u32 e, tb, st = GADDR(lbl_80209640), ch = GADDR(lbl_80209684);
    u32 ks = seq_exec_r26, kc = 0;   /* r26 / r25 del llamador en el asm (ver abajo) */
    /* RKO (29/10/26 15:09) — T5.77 (R): qué valen en la consola (subiendo por los llamadores en el asm): r25 = 0 siempre (lo
     * pone __start en 0x80003308 y nadie hasta aquí lo cambia); r26 = 0 si se llega por la tarea fn_8002D464 (menu_values_init
     * → TskExecFunc/TskExec), pero 0x802103A0 (la tabla de opcodes que SEQ_Exec deja en r26 al despachar) si se llega por la VM
     * (0x1D: 0x800BB690 → fn_8004D2E8 y 0x800BB934 → fn_8002D460): el primer escenario es entonces el 7 del anillo, no el 1.
     * Sin arreglar (hace falta saber en el C por qué camino se llega); ver el informe de la revisión de T5.77.
     * RKO (29/10/26 17:17) — T5.78 (P5): arreglado. Los caminos, del asm (build/t578/p5/origen.py, definiciones que llegan
     * subiendo por los bl y los despachos por tabla): fn_8005AF08 ← fn_8005ACFC (default) ← fn_8004D2E8 (0x8004D6BC) o
     * fn_8004E81C (0x8004E8B8) ← fn_8004DE14; y a fn_8004D2E8/fn_8004DE14 se llega por la tarea fn_8002D464 (TskExec ← TsksExec
     * ← main: r26 = 0) o por el grupo 1E de la VM (subopcodes 01 y 04, 0x800BB690 y 0x800BB714; SEQ_Exec: r26 = 0x802103A0).
     * Ninguna función del camino escribe r26, así que es el r26 que deja la VM: seq_exec_r26 (seq_main.c), que SEQ_Exec pone
     * a la tabla mientras despacha y repone al volver. En los guiones solo se usa 1E/04 (4 veces, maki/charsel4.seq: la
     * selección del modo 20, 4人で対戦, cuando entra un jugador): ahí el anillo empieza en (0x802103A0 + 1) mod 33 = 7. El modo
     * 19 (VS COM) llega por la tarea (r26 = 0: el 1). r25: 0 por los dos caminos (SEQ_Exec solo guarda r26-r31; sus tareas,
     * TCGSEQ_Task y SEQ_Task, no tocan r25). Quedan fuera dos contextos anidados sin uso conocido: un TsksExec dentro de un
     * manejador (story_ending ← 1D) solo cambia r26 si lo despacha SEQ_Exec (y entonces el global ya vale la tabla), y
     * fn_80106E90 llamado desde fn_801074C0, que usa r25/r26 como locales (ahí la consola vería esos valores; el port, el
     * global). Validado: ppcdiff con r26 = 0 (2000 casos, 0 DISTINTOS) y, con una copia que fija ks = 0x802103A0 y el asm
     * arrancado con r26 = 0x802103A0 (arnés privado, PD_NVREG), 0 DISTINTOS (control: el C con 0 da DISTINTOS); en los
     * escenarios del modo 20 solo cambian los +0xD0 de las rondas de cada entrada (el anillo empieza en el 7 en vez de en el 1;
     * build/t578/p5/esc), y vscom (modo 19, por la tarea) sale idéntico. */

    (void)x;
    MS_W(g, 0x7C) = 4;
    d = MS_H(lbl_802231E8, 0x4);
    if (d >= 4) d = 3;
    fn_8005AE8C(lbl_80209640, 0x21);
    fn_8005AE8C(lbl_80209684, 0x2F);
    MS_S(pl, 0x2AC) = MS_H(lbl_80209684, 0x5C);
    tb = GADDR(lbl_80201020) + (u32)d * 0x30;
    for (i = 0, e = GADDR(pl); i < MS_S(g, 0x7C); i++, e += 0x14, tb += 2) {
        s32 s, c;

        if (i == MS_S(g, 0x7C) - 1) {
            MS_W(MS_A(e), 0xCC) |= 6;
        } else if (i == 0) {
            MS_W(MS_A(e), 0xCC) |= 1;
        }
        do {
            ks = (ks + 1) % 0x21;
            s = MS_H(MS_A(st + (ks << 1)), 0);
        } while (call_zz_8005d1d0_2(s) == 0);
        do {
            kc = (kc + 1) % 0x2F;
            c = MS_H(MS_A(ch + (kc << 1)), 0);
        } while (call_zz_8005d218_2(c) == 0);
        MS_H(MS_A(e), 0xD0) = (s16)s;
        MS_H(MS_A(e), 0xD2) = (s16)fn_8005D33C(c);
        MS_W(MS_A(e), 0xDC) = (u32)fn_8005D328(c);
        MS_H(MS_A(e), 0xD8) = (s16)((u32)MS_H(MS_A(tb), 0) << 4);
    }
    for (i = 0; i < MS_S(g, 0xA8); i++) MS_W(g, 0xE8 + 4 * i) = (u32)fn_8005D33C(MS_H(MS_A(ch + ((u32)i << 1)), 0));
}

/* RKO (16/10/26 15:37) — T5.67: fn_80059988 (x, sel, has) (2 llamadas en el modo híbrido de la partida real; la llaman
 * los preparativos de combate de code_8002e6dc.c en el modo 18), desde el asm: la configuración de la ronda +0x84 de la
 * misión. Prólogo: +0x8 &= 0x3FFFFF61, los +0x412/+0x6CE/+0x98A (personaje de los jugadores 2-4) a -1, los +0x184/
 * +0x440/+0x6FC/+0x9B8 a 100, los +0x164/+0x420/+0x6DC/+0x998 a 0, *has = 0, *sel = 1 y devuelve 1; después, por
 * ronda (0..31; otra, nada), una tabla de valores fijos (rivales, trajes, flags, CPU) y fn_80059224, y a veces *has,
 * *sel, el retorno o el bit 0x80/0x8 de +0x8. Los casos lineales (todos salvo 10, 24 y las colas de 30 y 31) salieron de
 * un traductor del asm (build/t567/resto/gen/m59988.py) con el orden de escrituras del asm; d = dificultad guardada
 * (lbl_802231E8 +0x4, s16) y rd = la ronda recortada a 31 indexan la tabla de escenarios lbl_80201140 (s16·16, en
 * algunos /2 o /3 con la división de Gekko por constante: mulhw 0x55555556 + srwi + add, srawi). Los casos 10 y 24
 * eligen los personajes de una tabla de 2 (lbl_80278D58/D5C) o 4 palabras (lbl_8020133C) desde +0x8C y los siguientes
 * en anillo; el asm copia la tabla a su pila y la indexa sin comprobar: fuera de rango leería su pila, aquí 0
 * (ms_pick). Las colas de 30 y 31 dependen de la dificultad +0x6. */
extern u8 lbl_8020133C[];          /* .data: 4 personajes de la ronda 24 */
extern const gu32 lbl_80278D58;    /* 0x26 */
extern const gu32 lbl_80278D5C;    /* 0x25 */
s32 fn_80059988(s32 x, void* sel, void* has);

/* mulhw de Gekko */
static s32 ms_mulhw(s32 a, s32 b) { return (s32)(((s64)a * (s64)b) >> 32); }

/* entrada k de la tabla t de n palabras (fuera de rango, 0: ver arriba) */
static u32 ms_pick(const u32* t, s32 n, s32 k) { return (k >= 0 && k < n) ? t[k] : 0; }

s32 fn_80059988(s32 x, void* sel, void* has) {
    u8* g = lbl_802261D8;
    gs32* a = (gs32*)sel;
    gs32* b = (gs32*)has;
    s32 rd = MS_S(g, 0x84), d = MS_H(lbl_802231E8, 0x4), ret = 1, t1, t2;

    (void)x;
    if (rd >= 0x20) rd = 0x1F;
    MS_H(g, 0x412) = -1;
    MS_W(g, 0x8) = MS_W(g, 0x8) & 0x3FFFFF61;
    MS_H(g, 0x6CE) = -1;
    MS_H(g, 0x98A) = -1;
    MS_H(g, 0x184) = 100;
    MS_H(g, 0x440) = 100;
    MS_H(g, 0x6FC) = 100;
    MS_H(g, 0x9B8) = 100;
    MS_W(g, 0x164) = 0;
    MS_W(g, 0x420) = 0;
    MS_W(g, 0x6DC) = 0;
    MS_W(g, 0x998) = 0;
    b->v = 0;
    a->v = 1;
    switch (MS_W(g, 0x84)) {
    case 0:
        MS_W(g, 0x80) = 0xD;
        MS_W(g, 0x1E4) = 0x8;
        MS_W(g, 0x1F0) = 0x0;
        MS_W(g, 0x1FC) = 0x800000;
        MS_W(g, 0x1E8) = 0x1;
        MS_W(g, 0x1F4) = 0x2;
        MS_W(g, 0x200) = 0x0;
        MS_W(g, 0x1EC) = 0x7;
        MS_W(g, 0x1F8) = 0x0;
        MS_W(g, 0x204) = 0x0;
        MS_W(g, 0x4A0) = 0x5;
        MS_W(g, 0x4AC) = 0x0;
        MS_W(g, 0x4B8) = 0x0;
        MS_W(g, 0x4A4) = 0x0;
        MS_W(g, 0x4B0) = 0x0;
        MS_W(g, 0x4BC) = 0x0;
        MS_W(g, 0x4A8) = 0x0;
        MS_W(g, 0x4B4) = 0x0;
        MS_W(g, 0x4C0) = 0x0;
        MS_H(g, 0x440) = (s16)0xC8;
        MS_W(g, 0x6BC) = 0x80;
        fn_80059224();
        b->v = 0x1;
        a->v = 0x3;
        MS_W(g, 0x8) = (MS_W(g, 0x8) | 0x80);
        ret = 0x3;
        break;
    case 1:
        MS_W(g, 0x80) = 0x1C;
        MS_H(g, 0x156) = (s16)0x1;
        MS_H(g, 0x158) = (s16)0x2;
        MS_W(g, 0x160) = 0x0;
        MS_W(g, 0x3FC) = 0x0;
        MS_H(g, 0x412) = (s16)0x22;
        MS_H(g, 0x414) = (s16)0x0;
        MS_W(g, 0x41C) = 0x0;
        MS_W(g, 0x6B8) = 0x1;
        MS_W(g, 0x6BC) = 0x90;
        fn_80059224();
        break;
    case 2:
        MS_W(g, 0x80) = 0x10;
        MS_W(g, 0x1E4) = 0x8;
        MS_W(g, 0x1F0) = 0x0;
        MS_W(g, 0x1FC) = 0x800000;
        MS_W(g, 0x1E8) = 0x1;
        MS_W(g, 0x1F4) = 0x1;
        MS_W(g, 0x200) = 0x0;
        MS_W(g, 0x1EC) = 0x7;
        MS_W(g, 0x1F8) = 0x0;
        MS_W(g, 0x204) = 0x0;
        MS_W(g, 0x4A0) = 0x10;
        MS_W(g, 0x4AC) = 0x0;
        MS_W(g, 0x4B8) = 0x800000;
        MS_W(g, 0x4A4) = 0x1B;
        MS_W(g, 0x4B0) = 0x0;
        MS_W(g, 0x4BC) = 0x0;
        MS_W(g, 0x4A8) = 0xC;
        MS_W(g, 0x4B4) = 0x0;
        MS_W(g, 0x4C0) = 0x0;
        MS_W(g, 0x6BC) = 0x40;
        fn_80059224();
        b->v = 0x1;
        a->v = 0x3;
        ret = 0x4;
        break;
    case 3:
        MS_W(g, 0x80) = 0x10;
        MS_W(g, 0x1E4) = 0x8;
        MS_W(g, 0x1F0) = 0x0;
        MS_W(g, 0x1FC) = 0x800000;
        MS_W(g, 0x1E8) = 0x1;
        MS_W(g, 0x1F4) = 0x1;
        MS_W(g, 0x200) = 0x0;
        MS_W(g, 0x1EC) = 0x7;
        MS_W(g, 0x1F8) = 0x0;
        MS_W(g, 0x204) = 0x0;
        MS_W(g, 0x4A0) = 0xA;
        MS_W(g, 0x4AC) = 0x0;
        MS_W(g, 0x4B8) = 0x0;
        MS_W(g, 0x4A4) = 0x9;
        MS_W(g, 0x4B0) = 0x0;
        MS_W(g, 0x4BC) = 0x0;
        MS_W(g, 0x4A8) = 0x18;
        MS_W(g, 0x4B4) = 0x0;
        MS_W(g, 0x4C0) = 0x0;
        MS_W(g, 0x6BC) = 0x60;
        fn_80059224();
        b->v = 0x1;
        a->v = 0x3;
        ret = 0x4;
        break;
    case 4:
        MS_W(g, 0x80) = 0x10;
        MS_W(g, 0x1E4) = 0x8;
        MS_W(g, 0x1F0) = 0x0;
        MS_W(g, 0x1FC) = 0x800000;
        MS_W(g, 0x1E8) = 0x1;
        MS_W(g, 0x1F4) = 0x1;
        MS_W(g, 0x200) = 0x0;
        MS_W(g, 0x1EC) = 0x7;
        MS_W(g, 0x1F8) = 0x0;
        MS_W(g, 0x204) = 0x0;
        MS_W(g, 0x4A0) = 0x4;
        MS_W(g, 0x4AC) = 0x0;
        MS_W(g, 0x4B8) = 0x0;
        MS_W(g, 0x4A4) = 0xB;
        MS_W(g, 0x4B0) = 0x0;
        MS_W(g, 0x4BC) = 0x0;
        MS_W(g, 0x4A8) = 0x19;
        MS_W(g, 0x4B4) = 0x0;
        MS_W(g, 0x4C0) = 0x0;
        MS_W(g, 0x6BC) = 0x80;
        fn_80059224();
        b->v = 0x1;
        a->v = 0x3;
        ret = 0x4;
        break;
    case 5:
        MS_W(g, 0x80) = 0x10;
        MS_W(g, 0x1E4) = 0x8;
        MS_W(g, 0x1F0) = 0x0;
        MS_W(g, 0x1FC) = 0x800000;
        MS_W(g, 0x1E8) = 0x1;
        MS_W(g, 0x1F4) = 0x1;
        MS_W(g, 0x200) = 0x0;
        MS_W(g, 0x1EC) = 0x7;
        MS_W(g, 0x1F8) = 0x0;
        MS_W(g, 0x204) = 0x0;
        MS_W(g, 0x4A0) = 0x22;
        MS_W(g, 0x4AC) = 0x0;
        MS_W(g, 0x4B8) = 0x0;
        MS_W(g, 0x4A4) = 0x21;
        MS_W(g, 0x4B0) = 0x0;
        MS_W(g, 0x4BC) = 0x0;
        MS_W(g, 0x4A8) = 0x20;
        MS_W(g, 0x4B4) = 0x0;
        MS_W(g, 0x4C0) = 0x0;
        MS_W(g, 0x6BC) = 0x90;
        fn_80059224();
        b->v = 0x1;
        a->v = 0x3;
        ret = 0x4;
        break;
    case 6:
        MS_W(g, 0x80) = 0x10;
        MS_H(g, 0x156) = (s16)0x8;
        MS_H(g, 0x158) = (s16)0x0;
        MS_W(g, 0x160) = 0x800000;
        MS_W(g, 0x3FC) = 0x0;
        MS_H(g, 0x412) = (s16)0x1;
        MS_H(g, 0x414) = (s16)0x1;
        MS_W(g, 0x41C) = 0x0;
        MS_W(g, 0x6B8) = 0x1;
        MS_W(g, 0x6BC) = 0x90;
        fn_80059224();
        break;
    case 7:
        MS_W(g, 0x80) = 0xE;
        MS_H(g, 0x156) = (s16)0x18;
        MS_H(g, 0x158) = (s16)0x0;
        MS_W(g, 0x160) = 0x0;
        MS_W(g, 0x3FC) = 0x0;
        MS_H(g, 0x412) = (s16)0x20;
        MS_H(g, 0x414) = (s16)0x0;
        MS_W(g, 0x41C) = 0x0;
        MS_W(g, 0x6B8) = 0x1;
        MS_W(g, 0x6BC) = 0x80;
        fn_80059224();
        break;
    case 8:
        MS_W(g, 0x80) = 0xE;
        MS_H(g, 0x156) = (s16)0xB;
        MS_H(g, 0x158) = (s16)0x0;
        MS_W(g, 0x160) = 0x0;
        MS_W(g, 0x3FC) = 0x0;
        MS_H(g, 0x412) = (s16)0x21;
        MS_H(g, 0x414) = (s16)0x0;
        MS_W(g, 0x41C) = 0x0;
        MS_W(g, 0x6B8) = 0x1;
        MS_W(g, 0x6BC) = 0x80;
        fn_80059224();
        break;
    case 9:
        MS_W(g, 0x80) = 0x1F;
        MS_W(g, 0x1E4) = 0x12;
        MS_W(g, 0x1F0) = 0x0;
        MS_W(g, 0x1FC) = 0x0;
        MS_W(g, 0x1E8) = 0xE;
        MS_W(g, 0x1F4) = 0x0;
        MS_W(g, 0x200) = 0x800000;
        MS_W(g, 0x1EC) = 0x1A;
        MS_W(g, 0x1F8) = 0x0;
        MS_W(g, 0x204) = 0x0;
        MS_W(g, 0x4A0) = 0x1F;
        MS_W(g, 0x4AC) = 0x0;
        MS_W(g, 0x4B8) = 0x0;
        MS_W(g, 0x4A4) = 0x22;
        MS_W(g, 0x4B0) = 0x0;
        MS_W(g, 0x4BC) = 0x0;
        MS_W(g, 0x4A8) = 0x23;
        MS_W(g, 0x4B4) = 0x0;
        MS_W(g, 0x4C0) = 0x800000;
        MS_W(g, 0x6BC) = 0xA0;
        fn_80059224();
        b->v = 0x1;
        a->v = 0x3;
        ret = 0x4;
        break;
    case 10:
        {
            u32 t10[2];
            s32 k = MS_S(g, 0x8C), nx = k + 1;

            t10[0] = lbl_80278D58.v;
            t10[1] = lbl_80278D5C.v;
            if (nx > 1) nx = 0;   /* subfc/subfe/andc: (1 >= k + 1) ? k + 1 : 0 */
            MS_W(g, 0x80) = 0x20;
            MS_H(g, 0x156) = (s16)ms_pick(t10, 2, k);
            MS_H(g, 0x158) = (s16)0x0;
            MS_W(g, 0x160) = 0x0;
            MS_W(g, 0x3FC) = 0x0;
            MS_H(g, 0x412) = (s16)ms_pick(t10, 2, nx);
            MS_H(g, 0x414) = (s16)0x0;
            MS_W(g, 0x41C) = 0x0;
            MS_W(g, 0x6B8) = 0x1;
            MS_W(g, 0x6BC) = 0xB0;
            fn_80059224();
        }
        break;
    case 11:
        MS_W(g, 0x80) = 0xE;
        MS_H(g, 0x156) = (s16)0xE;
        MS_H(g, 0x158) = (s16)0x0;
        MS_W(g, 0x160) = 0x800000;
        MS_W(g, 0x3FC) = 0x0;
        MS_H(g, 0x412) = (s16)0x21;
        MS_H(g, 0x414) = (s16)0x0;
        MS_W(g, 0x41C) = 0x0;
        MS_W(g, 0x6B8) = 0x1;
        MS_W(g, 0x6BC) = 0x80;
        fn_80059224();
        break;
    case 12:
        MS_W(g, 0x80) = 0xE;
        MS_H(g, 0x156) = (s16)0x1A;
        MS_H(g, 0x158) = (s16)0x0;
        MS_W(g, 0x160) = 0x0;
        MS_W(g, 0x3FC) = 0x0;
        MS_H(g, 0x412) = (s16)0x23;
        MS_H(g, 0x414) = (s16)0x0;
        MS_W(g, 0x41C) = 0x800000;
        MS_W(g, 0x6B8) = 0x1;
        MS_W(g, 0x6BC) = 0x80;
        fn_80059224();
        break;
    case 13:
        MS_W(g, 0x80) = 0xE;
        MS_H(g, 0x156) = (s16)0x12;
        MS_H(g, 0x158) = (s16)0x0;
        MS_W(g, 0x160) = 0x0;
        MS_W(g, 0x3FC) = 0x0;
        MS_H(g, 0x412) = (s16)0x20;
        MS_H(g, 0x414) = (s16)0x0;
        MS_W(g, 0x41C) = 0x0;
        MS_W(g, 0x6B8) = 0x1;
        MS_W(g, 0x6BC) = 0x80;
        fn_80059224();
        break;
    case 14:
        MS_W(g, 0x80) = 0x1F;
        MS_W(g, 0x1E4) = 0x12;
        MS_W(g, 0x1F0) = 0x0;
        MS_W(g, 0x1FC) = 0x0;
        MS_W(g, 0x1E8) = 0xE;
        MS_W(g, 0x1F4) = 0x0;
        MS_W(g, 0x200) = 0x800000;
        MS_W(g, 0x1EC) = 0x1A;
        MS_W(g, 0x1F8) = 0x0;
        MS_W(g, 0x204) = 0x0;
        MS_W(g, 0x4A0) = 0x21;
        MS_W(g, 0x4AC) = 0x0;
        MS_W(g, 0x4B8) = 0x0;
        MS_W(g, 0x4A4) = 0x23;
        MS_W(g, 0x4B0) = 0x0;
        MS_W(g, 0x4BC) = 0x800000;
        MS_W(g, 0x4A8) = 0x20;
        MS_W(g, 0x4B4) = 0x0;
        MS_W(g, 0x4C0) = 0x0;
        MS_W(g, 0x6BC) = 0x80;
        fn_80059224();
        b->v = 0x1;
        a->v = 0x3;
        ret = 0x4;
        break;
    case 15:
        MS_W(g, 0x80) = 0x4;
        MS_W(g, 0x1E4) = 0x12;
        MS_W(g, 0x1F0) = 0x0;
        MS_W(g, 0x1FC) = 0x0;
        MS_W(g, 0x1E8) = 0xE;
        MS_W(g, 0x1F4) = 0x0;
        MS_W(g, 0x200) = 0x800000;
        MS_W(g, 0x1EC) = 0x1A;
        MS_W(g, 0x1F8) = 0x0;
        MS_W(g, 0x204) = 0x0;
        MS_W(g, 0x4A0) = 0x13;
        MS_W(g, 0x4AC) = 0x0;
        MS_W(g, 0x4B8) = 0x0;
        MS_W(g, 0x4A4) = 0x0;
        MS_W(g, 0x4B0) = 0x0;
        MS_W(g, 0x4BC) = 0x0;
        MS_W(g, 0x4A8) = 0x0;
        MS_W(g, 0x4B4) = 0x0;
        MS_W(g, 0x4C0) = 0x0;
        MS_H(g, 0x440) = (s16)0xFA;
        MS_W(g, 0x6BC) = 0xC0;
        fn_80059224();
        b->v = 0x1;
        a->v = 0x3;
        ret = 0x4;
        break;
    case 16:
        MS_W(g, 0x80) = 0x10;
        MS_W(g, 0x1E4) = 0x12;
        MS_W(g, 0x1F0) = 0x0;
        MS_W(g, 0x1FC) = 0x0;
        MS_W(g, 0x1E8) = 0xE;
        MS_W(g, 0x1F4) = 0x0;
        MS_W(g, 0x200) = 0x800000;
        MS_W(g, 0x1EC) = 0x1A;
        MS_W(g, 0x1F8) = 0x0;
        MS_W(g, 0x204) = 0x0;
        MS_W(g, 0x4A0) = 0x1D;
        MS_W(g, 0x4AC) = 0x0;
        MS_W(g, 0x4B8) = 0x0;
        MS_W(g, 0x4A4) = 0x0;
        MS_W(g, 0x4B0) = 0x0;
        MS_W(g, 0x4BC) = 0x0;
        MS_W(g, 0x4A8) = 0x0;
        MS_W(g, 0x4B4) = 0x0;
        MS_W(g, 0x4C0) = 0x0;
        MS_H(g, 0x440) = (s16)0xFA;
        MS_W(g, 0x6BC) = 0xA0;
        fn_80059224();
        b->v = 0x1;
        a->v = 0x3;
        ret = 0x4;
        break;
    case 17:
        MS_W(g, 0x80) = 0x4;
        MS_H(g, 0x156) = (s16)0x1C;
        MS_H(g, 0x158) = (s16)0x0;
        MS_W(g, 0x160) = 0x800000;
        MS_W(g, 0x3FC) = 0x0;
        MS_H(g, 0x412) = (s16)0x22;
        MS_H(g, 0x414) = (s16)0x0;
        MS_W(g, 0x41C) = 0x0;
        MS_W(g, 0x6B8) = 0x1;
        MS_W(g, 0x6BC) = 0x70;
        MS_H(g, 0x6CE) = (s16)0x21;
        MS_H(g, 0x6D0) = (s16)0x0;
        MS_W(g, 0x6D8) = 0x0;
        MS_W(g, 0x974) = 0x1;
        MS_W(g, 0x978) = 0x70;
        fn_80059224();
        a->v = 0x2;
        break;
    case 18:
        MS_W(g, 0x80) = 0x4;
        MS_H(g, 0x156) = (s16)0x24;
        MS_H(g, 0x158) = (s16)0x0;
        MS_W(g, 0x160) = 0x0;
        MS_W(g, 0x3FC) = 0x0;
        MS_H(g, 0x412) = (s16)0x23;
        MS_H(g, 0x414) = (s16)0x0;
        MS_W(g, 0x41C) = 0x800000;
        MS_W(g, 0x6B8) = 0x1;
        MS_W(g, 0x6BC) = 0x70;
        MS_H(g, 0x6CE) = (s16)0x20;
        MS_H(g, 0x6D0) = (s16)0x0;
        MS_W(g, 0x6D8) = 0x0;
        MS_W(g, 0x974) = 0x1;
        MS_W(g, 0x978) = 0x70;
        fn_80059224();
        a->v = 0x2;
        break;
    case 19:
        MS_W(g, 0x80) = 0x11;
        MS_H(g, 0x156) = (s16)0x1C;
        MS_H(g, 0x158) = (s16)0x0;
        MS_W(g, 0x160) = 0x800000;
        MS_W(g, 0x3FC) = 0x0;
        MS_H(g, 0x412) = (s16)0x5;
        MS_H(g, 0x414) = (s16)0x0;
        MS_W(g, 0x41C) = 0x0;
        MS_W(g, 0x6B8) = 0x1;
        MS_W(g, 0x6BC) = 0x70;
        fn_80059224();
        break;
    case 20:
        MS_W(g, 0x80) = 0x11;
        MS_H(g, 0x156) = (s16)0x1C;
        MS_H(g, 0x158) = (s16)0x0;
        MS_W(g, 0x160) = 0x800000;
        MS_W(g, 0x3FC) = 0x0;
        MS_H(g, 0x412) = (s16)0x24;
        MS_H(g, 0x414) = (s16)0x0;
        MS_W(g, 0x41C) = 0x0;
        MS_W(g, 0x6B8) = 0x0;
        MS_W(g, 0x6BC) = 0x40;
        MS_H(g, 0x6CE) = (s16)0x17;
        MS_H(g, 0x6D0) = (s16)0x0;
        MS_W(g, 0x6D8) = 0x0;
        MS_W(g, 0x974) = 0x1;
        MS_W(g, 0x978) = 0x80;
        MS_H(g, 0x98A) = (s16)0x5;
        MS_H(g, 0x98C) = (s16)0x0;
        MS_W(g, 0x994) = 0x0;
        MS_W(g, 0xC30) = 0x1;
        MS_W(g, 0xC34) = 0x80;
        fn_80059224();
        a->v = 0x2;
        break;
    case 21:
        MS_W(g, 0x80) = 0xE;
        MS_W(g, 0x1E4) = 0x1C;
        MS_W(g, 0x1F0) = 0x0;
        MS_W(g, 0x1FC) = 0x800000;
        MS_W(g, 0x1E8) = 0x24;
        MS_W(g, 0x1F4) = 0x0;
        MS_W(g, 0x200) = 0x0;
        MS_W(g, 0x1EC) = 0x0;
        MS_W(g, 0x1F8) = 0x0;
        MS_W(g, 0x204) = 0x0;
        MS_W(g, 0x4A0) = 0x17;
        MS_W(g, 0x4AC) = 0x0;
        MS_W(g, 0x4B8) = 0x0;
        MS_W(g, 0x4A4) = 0x3;
        MS_W(g, 0x4B0) = 0x0;
        MS_W(g, 0x4BC) = 0x0;
        MS_W(g, 0x4A8) = 0xD;
        MS_W(g, 0x4B4) = 0x0;
        MS_W(g, 0x4C0) = 0x0;
        MS_W(g, 0x6BC) = 0x9F;
        fn_80059224();
        b->v = 0x1;
        a->v = 0x3;
        ret = 0x4;
        break;
    case 22:
        MS_W(g, 0x80) = 0xE;
        MS_H(g, 0x156) = (s16)0x24;
        MS_H(g, 0x158) = (s16)0x0;
        MS_W(g, 0x160) = 0x0;
        MS_W(g, 0x3FC) = 0x0;
        MS_H(g, 0x412) = (s16)0xD;
        MS_H(g, 0x414) = (s16)0x0;
        MS_W(g, 0x41C) = 0x0;
        MS_W(g, 0x6B8) = 0x1;
        MS_W(g, 0x6BC) = 0xA0;
        fn_80059224();
        break;
    case 23:
        MS_W(g, 0x80) = 0xE;
        MS_H(g, 0x156) = (s16)0x1C;
        MS_H(g, 0x158) = (s16)0x0;
        MS_W(g, 0x160) = 0x800000;
        MS_W(g, 0x3FC) = 0x0;
        MS_H(g, 0x412) = (s16)0x3;
        MS_H(g, 0x414) = (s16)0x0;
        MS_W(g, 0x41C) = 0x0;
        MS_W(g, 0x6B8) = 0x1;
        MS_W(g, 0x6BC) = 0xB0;
        fn_80059224();
        break;
    case 24:
        {
            u32 t24[4];
            s32 k = MS_S(g, 0x8C), i1, i2, i3;
            u32 lv;

            t24[0] = MS_W(lbl_8020133C, 0x0);
            t24[1] = MS_W(lbl_8020133C, 0x4);
            t24[2] = MS_W(lbl_8020133C, 0x8);
            t24[3] = MS_W(lbl_8020133C, 0xC);
            i1 = k + 1;
            if (i1 > 3) i1 = 0;   /* subfc/subfe/andc: (3 >= x) ? x : 0 */
            i2 = i1 + 1;
            if (i2 > 3) i2 = 0;
            i3 = i2 + 1;
            if (i3 > 3) i3 = 0;
            t1 = MS_H(MS_A((GADDR(lbl_80201140) + ((u32)d << 6)) + ((u32)rd << 1)), 0);
            lv = (u32)t1 << 4;
            MS_W(g, 0x80) = 0xD;
            MS_H(g, 0x156) = (s16)ms_pick(t24, 4, k);
            MS_H(g, 0x158) = (s16)0x0;
            MS_W(g, 0x160) = 0x0;
            MS_W(g, 0x3FC) = 0x0;
            MS_H(g, 0x412) = (s16)ms_pick(t24, 4, i1);
            MS_H(g, 0x414) = (s16)0x0;
            MS_W(g, 0x41C) = 0x0;
            MS_W(g, 0x6B8) = 0x1;
            MS_W(g, 0x6BC) = lv;
            MS_H(g, 0x6CE) = (s16)ms_pick(t24, 4, i2);
            MS_H(g, 0x6D0) = (s16)0x0;
            MS_W(g, 0x6D8) = 0x0;
            MS_W(g, 0x974) = 0x2;
            MS_W(g, 0x978) = lv;
            MS_H(g, 0x98A) = (s16)ms_pick(t24, 4, i3);
            MS_H(g, 0x98C) = (s16)0x0;
            MS_W(g, 0x994) = 0x0;
            MS_W(g, 0xC30) = 0x3;
            MS_W(g, 0xC34) = lv;
            fn_80059224();
            a->v = 0x2;
        }
        break;
    case 25:
        t1 = MS_H(MS_A((GADDR(lbl_80201140) + ((u32)d << 6)) + ((u32)rd << 1)), 0);
        MS_W(g, 0x80) = 0x14;
        MS_H(g, 0x156) = (s16)0x12;
        MS_H(g, 0x158) = (s16)0x0;
        MS_W(g, 0x160) = 0x0;
        MS_W(g, 0x3FC) = 0x0;
        MS_H(g, 0x412) = (s16)0x1A;
        MS_H(g, 0x414) = (s16)0x0;
        MS_W(g, 0x41C) = 0x0;
        MS_W(g, 0x6B8) = 0x1;
        MS_W(g, 0x6BC) = ((s32)((((u32)t1 >> 27) & 0x1) + ((u32)t1 << 4)) >> 1);
        MS_H(g, 0x6CE) = (s16)0xE;
        MS_H(g, 0x6D0) = (s16)0x0;
        MS_W(g, 0x6D8) = 0x800000;
        MS_W(g, 0x974) = 0x1;
        MS_W(g, 0x978) = ((s32)((((u32)t1 >> 27) & 0x1) + ((u32)t1 << 4)) >> 1);
        fn_80059224();
        a->v = 0x2;
        break;
    case 26:
        t1 = MS_H(MS_A((GADDR(lbl_80201140) + ((u32)d << 6)) + ((u32)rd << 1)), 0);
        MS_W(g, 0x80) = 0x3;
        MS_H(g, 0x156) = (s16)0x4;
        MS_H(g, 0x158) = (s16)0x0;
        MS_W(g, 0x160) = 0x0;
        MS_W(g, 0x3FC) = 0x0;
        MS_H(g, 0x412) = (s16)0x19;
        MS_H(g, 0x414) = (s16)0x0;
        MS_W(g, 0x41C) = 0x0;
        MS_W(g, 0x6B8) = 0x1;
        MS_W(g, 0x6BC) = ((u32)t1 << 4);
        fn_80059224();
        break;
    case 27:
        t1 = MS_H(MS_A((GADDR(lbl_80201140) + ((u32)d << 6)) + ((u32)rd << 1)), 0);
        MS_W(g, 0x80) = 0x8;
        MS_H(g, 0x156) = (s16)0x2;
        MS_H(g, 0x158) = (s16)0x0;
        MS_W(g, 0x160) = 0x0;
        MS_W(g, 0x3FC) = 0x0;
        MS_H(g, 0x412) = (s16)0x6;
        MS_H(g, 0x414) = (s16)0x1;
        MS_W(g, 0x41C) = 0x0;
        MS_W(g, 0x6B8) = 0x1;
        MS_W(g, 0x6BC) = ((u32)t1 << 4);
        fn_80059224();
        MS_W(g, 0x420) = 0x42000000;
        MS_W(g, 0x8) = (MS_W(g, 0x8) | 0x8);
        a->v = 0x1;
        break;
    case 28:
        t1 = MS_H(MS_A((GADDR(lbl_80201140) + ((u32)d << 6)) + ((u32)rd << 1)), 0);
        t2 = ms_mulhw(0x55555556, ((u32)t1 << 4));
        MS_W(g, 0x80) = 0x5;
        MS_H(g, 0x156) = (s16)0xD;
        MS_H(g, 0x158) = (s16)0x0;
        MS_W(g, 0x160) = 0x0;
        MS_W(g, 0x3FC) = 0x0;
        MS_H(g, 0x412) = (s16)0x4;
        MS_H(g, 0x414) = (s16)0x0;
        MS_W(g, 0x41C) = 0x0;
        MS_W(g, 0x6B8) = 0x1;
        MS_W(g, 0x6BC) = (t2 + ((u32)t2 >> 31));
        MS_H(g, 0x6CE) = (s16)0x19;
        MS_H(g, 0x6D0) = (s16)0x0;
        MS_W(g, 0x6D8) = 0x0;
        MS_W(g, 0x974) = 0x1;
        MS_W(g, 0x978) = (t2 + ((u32)t2 >> 31));
        MS_H(g, 0x98A) = (s16)0xB;
        MS_H(g, 0x98C) = (s16)0x0;
        MS_W(g, 0x994) = 0x0;
        MS_W(g, 0xC30) = 0x1;
        MS_W(g, 0xC34) = (t2 + ((u32)t2 >> 31));
        fn_80059224();
        a->v = 0x2;
        break;
    case 29:
        t1 = MS_H(MS_A((GADDR(lbl_80201140) + ((u32)d << 6)) + ((u32)rd << 1)), 0);
        t2 = ms_mulhw(0x55555556, ((u32)t1 << 4));
        MS_W(g, 0x80) = 0x13;
        MS_H(g, 0x156) = (s16)0x17;
        MS_H(g, 0x158) = (s16)0x0;
        MS_W(g, 0x160) = 0x0;
        MS_W(g, 0x3FC) = 0x0;
        MS_H(g, 0x412) = (s16)0x7;
        MS_H(g, 0x414) = (s16)0x0;
        MS_W(g, 0x41C) = 0x0;
        MS_W(g, 0x6B8) = 0x1;
        MS_W(g, 0x6BC) = (t2 + ((u32)t2 >> 31));
        MS_H(g, 0x6CE) = (s16)0x9;
        MS_H(g, 0x6D0) = (s16)0x0;
        MS_W(g, 0x6D8) = 0x0;
        MS_W(g, 0x974) = 0x1;
        MS_W(g, 0x978) = (t2 + ((u32)t2 >> 31));
        MS_H(g, 0x98A) = (s16)0xC;
        MS_H(g, 0x98C) = (s16)0x0;
        MS_W(g, 0x994) = 0x0;
        MS_W(g, 0xC30) = 0x1;
        MS_W(g, 0xC34) = (t2 + ((u32)t2 >> 31));
        fn_80059224();
        a->v = 0x2;
        break;
    case 30:
        t1 = MS_H(MS_A((GADDR(lbl_80201140) + ((u32)d << 6)) + ((u32)rd << 1)), 0);
        t2 = ms_mulhw(0x55555556, ((u32)t1 << 4));
        MS_W(g, 0x80) = 0x6;
        MS_H(g, 0x156) = (s16)0x13;
        MS_H(g, 0x158) = (s16)0x0;
        MS_W(g, 0x160) = 0x0;
        MS_W(g, 0x3FC) = 0x0;
        MS_H(g, 0x412) = (s16)0x1;
        MS_H(g, 0x414) = (s16)0x2;
        MS_W(g, 0x41C) = 0x0;
        MS_W(g, 0x6B8) = 0x1;
        MS_W(g, 0x6BC) = (t2 + ((u32)t2 >> 31));
        MS_H(g, 0x6CE) = (s16)0x8;
        MS_H(g, 0x6D0) = (s16)0x0;
        MS_W(g, 0x6D8) = 0x800000;
        MS_W(g, 0x974) = 0x1;
        MS_W(g, 0x978) = (t2 + ((u32)t2 >> 31));
        MS_H(g, 0x98A) = (s16)0x7;
        MS_H(g, 0x98C) = (s16)0x0;
        MS_W(g, 0x994) = 0x0;
        MS_W(g, 0xC30) = 0x1;
        MS_W(g, 0xC34) = (t2 + ((u32)t2 >> 31));
        fn_80059224();
        {
            s32 d6 = MS_H(lbl_802231E8, 0x6);

            if (d6 == 1) {
                MS_W(g, 0x420) = 0x400000;
                MS_H(g, 0x440) = (s16)0x55;
                MS_H(g, 0x6FC) = (s16)0x55;
                MS_H(g, 0x9B8) = (s16)0x55;
            } else if (d6 == 2) {
                MS_W(g, 0x420) = 0x400000;
            } else {
                MS_W(g, 0x420) = 0x400000;
                MS_H(g, 0x440) = (s16)0x46;
                MS_H(g, 0x6FC) = (s16)0x46;
                MS_H(g, 0x9B8) = (s16)0x46;
            }
        }
        a->v = 0x2;
        break;
    case 31:
        t1 = MS_H(MS_A((GADDR(lbl_80201140) + ((u32)d << 6)) + ((u32)rd << 1)), 0);
        MS_W(g, 0x80) = 0xC;
        MS_H(g, 0x156) = (s16)0x1;
        MS_H(g, 0x158) = (s16)0x0;
        MS_W(g, 0x160) = 0x0;
        MS_W(g, 0x3FC) = 0x0;
        MS_H(g, 0x412) = (s16)0x1C;
        MS_H(g, 0x414) = (s16)0x0;
        MS_W(g, 0x41C) = 0x800000;
        MS_W(g, 0x6B8) = 0x1;
        MS_W(g, 0x6BC) = ((u32)t1 << 4);
        fn_80059224();
        {
            s32 d6 = MS_H(lbl_802231E8, 0x6);

            if (d6 == 2) {
                MS_W(g, 0x420) = 0x8002;
            } else {
                if (d6 != 1) MS_W(g, 0x420) = 0x8000;   /* el asm la escribe y cae en la del 1 */
                MS_W(g, 0x420) = 0x8001;
            }
        }
        break;
    default:
        break;
    }
    (void)t2;
    return ret;
}
#undef MS_W
#undef MS_S
#undef MS_H
#undef MS_A

/* RKO (16/10/26 16:20) — T5.67 (trabajo «menu», bloque para code_80057598.c del trabajo «resto», con sus declaraciones:
 * fn_8005AE8C(a, n), lbl_80209640/lbl_80209684/lbl_80201020 como u8[]): fn_8005CCE0, el reparto del modo de combate 2
 * (jumptable_80209F24), que pide el segundo combate del escenario vscom. GameCfg+0x7C = 2 la primera vez (10 si ya
 * tenía rondas); baraja escenarios y personajes; ficha +0x2AC = fn_8005D33C(personaje [0x2E]); 7C + 1 rondas (el bucle
 * llega a 7C incluido, como el asm): la penúltima (i == 7C - 1) es el personaje fijo 0x25 con flags 6; las demás, el
 * siguiente personaje elegible (call_zz_8005d218_6), flag 1 en la primera; en todas, el siguiente escenario elegible
 * (call_zz_8005d1d0_6) en +0xD0 y +0xD8 = lbl_80201020[dif][i] << 4. Los cursores empiezan en -1 (aquí sí se inician)
 * y avanzan sin signo (mulhwu). */
s32 call_zz_8005d1d0_6(s32 x);
s32 call_zz_8005d218_6(s32 x);

void fn_8005CCE0(u8* pl, s32 x) {
    u8* g = (u8*)&lbl_802261D8;
    u8* p = pl;
    gs16* st = (gs16*)(void*)lbl_80209640;
    gs16* chs = (gs16*)(void*)lbl_80209684;
    gs16* row;
    s32 dif;
    s32 i;
    u32 c28 = 0xFFFFFFFFu;
    u32 c27 = 0xFFFFFFFFu;

    (void)x;
    dif = ((gs16*)(lbl_802231E8 + 0x4))->v;
    if (((gs32*)(g + 0x7C))->v == 0) {
        ((gs32*)(g + 0x7C))->v = 2;
    } else {
        ((gs32*)(g + 0x7C))->v = 0xA;
    }
    if (dif >= 4) dif = 3;
    fn_8005AE8C(lbl_80209640, 0x21);
    fn_8005AE8C(lbl_80209684, 0x2F);
    ((gs32*)(pl + 0x2AC))->v = fn_8005D33C(chs[0x2E].v);
    row = (gs16*)(void*)(lbl_80201020 + dif * 0x30);
    for (i = 0; i < ((gs32*)(g + 0x7C))->v + 1; i++) {
        s32 n = ((gs32*)(g + 0x7C))->v;
        s32 s;

        if (i == n - 1) {
            ((gs16*)(p + 0xD2))->v = (s16)fn_8005D33C(0x25);
            ((gs32*)(p + 0xDC))->v = fn_8005D328(0x25);
            ((gu32*)(p + 0xCC))->v |= 6;
        } else {
            s32 c;

            do {
                c27 = (c27 + 1) % 0x2Fu;
                c = chs[c27].v;
            } while (call_zz_8005d218_6(c) == 0);
            ((gs16*)(p + 0xD2))->v = (s16)fn_8005D33C(c);
            ((gs32*)(p + 0xDC))->v = fn_8005D328(c);
            if (i == 0) ((gu32*)(p + 0xCC))->v |= 1;
        }
        do {
            c28 = (c28 + 1) % 0x21u;
            s = st[c28].v;
        } while (call_zz_8005d1d0_6(s) == 0);
        ((gs16*)(p + 0xD0))->v = (s16)s;
        ((gs16*)(p + 0xD8))->v = (s16)(row->v << 4);
        row++;
        p += 0x14;
    }
}
/* RKO (16/10/26 18:55) — T5.68 (personajes): el reparto de rivales del modo 27 (三人一組 contra equipos de la CPU) y su
 * ayudante, desde el asm. Con el stick corregido (pad0.c, T5.68), el entreno.pad de HEAD entra en este modo y, con
 * fn_8005C000 en stub, las entradas de rival quedaban vacías y el combate caía en fn_8009F5F0 (textura NULL).
 * - fn_8005C304(out, c): los tres personajes del equipo c de la tabla lbl_80201240 (21 × 3 palabras; el asm la copia a su
 *   pila y la indexa sin comprobar: fuera de 0..20 leería su pila, aquí 0, como ms_pick; fn_8005C000 solo pasa equipos
 *   válidos). Sin tercero (0), uno al azar de los 46 últimos de lbl_80209684 (HSD_Rand & 0xFFFF · 46 >> 16, + 1) que sea
 *   elegible (call_zz_8005d218_7) y distinto de los otros dos. out es el vector local del llamador (puntero del host);
 *   sus otros llamadores (fn_8005BE48, modo 4, y fn_8005C19C, modo 26) siguen en asm y, al portarlos, también lo pasan así.
 *   RKO (21/10/26 23:08) — T5.72 (grandes): fn_8005BE48 ya tiene C (al final del fichero) y lo pasa así.
 * - fn_8005C000(pl, x): 2 rivales (5 si +0x7C no era 0); baraja los 47 personajes lbl_80209684, los 33 escenarios
 *   lbl_80209640 y los 21 equipos de lbl_80209684 + 0x60; por rival i: bit 0x6 de +0xCC en el último, el siguiente equipo
 *   elegible (fn_8005D164; el anillo es de 47, así que pasa también por las 26 medias que siguen a los 21 equipos y que
 *   fn_8005D164 rechaza, salvo el 0 de la 22.ª), sus tres trajes por defecto (fn_8005D33C) en +0xD2/+0xD4/+0xD6, el bit
 *   0x1 de +0xCC en el primero, el siguiente escenario elegible (call_zz_8005d1d0_5) en +0xD0 y lbl_80201020 + 0x60 + 2·i
 *   (s16) · 16 en +0xD8. Los dos índices de anillo empiezan en -1 (r25/r26 = -1). */
#define MS_W(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define MS_S(p, o) (((gs32*)((u8*)(p) + (o)))->v)
#define MS_H(p, o) (((gs16*)((u8*)(p) + (o)))->v)
#define MS_A(a)    DP(u8, (a))
extern u8 lbl_80201240[];          /* .rodata: 21 equipos de 3 personajes (s32) */
s32 fn_8005D164(u32 s);                    /* chr_tbl.c: equipo elegible */
s32 call_zz_8005d1d0_5(s32 x);             /* chr_tbl.c: escenario elegible */
s32 call_zz_8005d218_7(s32 x);             /* chr_tbl.c: personaje elegible */
void fn_8005C304(void* out, s32 c);

void fn_8005C304(void* out, s32 c) {
    u8* o = (u8*)out;   /* vector local del llamador (en el port, en la pila del host) */
    u32 t = GADDR(lbl_80201240) + (u32)c * 12;
    s32 ok = (u32)c < 21;

    MS_W(o, 0x0) = ok ? MS_W(MS_A(t), 0x0) : 0;
    MS_W(o, 0x4) = ok ? MS_W(MS_A(t), 0x4) : 0;
    MS_W(o, 0x8) = ok ? MS_W(MS_A(t), 0x8) : 0;
    if (MS_S(o, 0x8) != 0) return;
    do {
        s32 k = (s32)((HSD_Rand() & 0xFFFF) * 0x2E) >> 16;   /* srawi 16 + addze: nunca negativo */

        MS_S(o, 0x8) = MS_H(lbl_80209684, (u32)(k + 1) << 1);
    } while (call_zz_8005d218_7(MS_S(o, 0x8)) == 0 || MS_S(o, 0x8) == MS_S(o, 0x0) || MS_S(o, 0x8) == MS_S(o, 0x4));
}

void fn_8005C000(u8* pl, s32 x) {
    u8* g = lbl_802261D8;
    u32 e = GADDR(pl), tb = GADDR(lbl_80201020) + 0x60;
    u32 eq = GADDR(lbl_80209684) + 0x60, st = GADDR(lbl_80209640);
    u32 kc = 0xFFFFFFFFu, ks = 0xFFFFFFFFu;
    s32 i, n;

    (void)x;
    MS_W(g, 0x7C) = MS_S(g, 0x7C) == 0 ? 2 : 5;
    fn_8005AE8C(lbl_80209684, 0x2F);
    fn_8005AE8C(lbl_80209640, 0x21);
    fn_8005AE8C(lbl_80209684 + 0x60, 0x15);
    for (i = 0; i < (n = MS_S(g, 0x7C)); i++, e += 0x14, tb += 2) {
        gs32 tm[3];
        s32 c, s;

        if (i == n - 1) MS_W(MS_A(e), 0xCC) |= 6;
        do {
            kc = (kc + 1) % 0x2F;
            c = MS_H(MS_A(eq + (kc << 1)), 0);
        } while (fn_8005D164((u32)c) == 0);
        fn_8005C304((void*)tm, c);
        MS_H(MS_A(e), 0xD2) = (s16)fn_8005D33C(tm[0].v);
        MS_H(MS_A(e), 0xD4) = (s16)fn_8005D33C(tm[1].v);
        MS_H(MS_A(e), 0xD6) = (s16)fn_8005D33C(tm[2].v);
        if (i == 0) MS_W(MS_A(e), 0xCC) |= 1;
        do {
            ks = (ks + 1) % 0x21;
            s = MS_H(MS_A(st + (ks << 1)), 0);
        } while (call_zz_8005d1d0_5(s) == 0);
        MS_H(MS_A(e), 0xD0) = (s16)s;
        MS_H(MS_A(e), 0xD8) = (s16)((u32)MS_H(MS_A(tb), 0) << 4);
    }
}

/* RKO (21/10/26 22:29) — T5.72 (grandes): fn_8005BE48(pl, x), el reparto de rivales del modo 4 (fn_8005ACFC), desde el
 * asm. Era la frontera de la partida real alineada (build/t566/pad/play/p889.tsv, desde fn_8004DE14, hacia el frame
 * 8214). Es fn_8005C000 con tres cambios: la fila de lbl_80201020 es la de la dificultad guardada (lbl_802231E8 +0x4,
 * lha: como mucho 3; una negativa no se recorta y la fila sale por delante, en 32 bits), las barajas van en otro orden
 * (los 33 escenarios, los 47 personajes y los 21 equipos de lbl_80209684 + 0x60) y el escenario elegible es
 * call_zz_8005d1d0_6. 2 rivales (5 si +0x7C no era 0); por rival i: bit 0x6 de +0xCC en el último, el siguiente equipo
 * elegible (fn_8005D164, anillo de 47), sus tres trajes por defecto (fn_8005D33C) en +0xD2/+0xD4/+0xD6, bit 0x1 en el
 * primero, el siguiente escenario elegible en +0xD0 (anillo de 33) y la fila (s16) · 16 en +0xD8. Los dos índices de
 * anillo empiezan en -1 y avanzan sin signo (mulhwu). x no se lee (el asm pisa r4). */
void fn_8005BE48(u8* pl, s32 x) {
    u8* g = lbl_802261D8;
    s32 d = MS_H(lbl_802231E8, 0x4), i, n;
    u32 e = GADDR(pl), tb, eq = GADDR(lbl_80209684) + 0x60, st = GADDR(lbl_80209640);
    u32 kc = 0xFFFFFFFFu, ks = 0xFFFFFFFFu;

    (void)x;
    MS_W(g, 0x7C) = MS_S(g, 0x7C) == 0 ? 2 : 5;
    if (d >= 4) d = 3;
    fn_8005AE8C(lbl_80209640, 0x21);
    fn_8005AE8C(lbl_80209684, 0x2F);
    fn_8005AE8C(lbl_80209684 + 0x60, 0x15);
    tb = GADDR(lbl_80201020) + (u32)d * 0x30u;
    for (i = 0; i < (n = MS_S(g, 0x7C)); i++, e += 0x14, tb += 2) {
        gs32 tm[3];
        s32 c, s;

        if (i == n - 1) MS_W(MS_A(e), 0xCC) |= 6;
        do {
            kc = (kc + 1) % 0x2F;
            c = MS_H(MS_A(eq + (kc << 1)), 0);
        } while (fn_8005D164((u32)c) == 0);
        fn_8005C304((void*)tm, c);
        MS_H(MS_A(e), 0xD2) = (s16)fn_8005D33C(tm[0].v);
        MS_H(MS_A(e), 0xD4) = (s16)fn_8005D33C(tm[1].v);
        MS_H(MS_A(e), 0xD6) = (s16)fn_8005D33C(tm[2].v);
        if (i == 0) MS_W(MS_A(e), 0xCC) |= 1;
        do {
            ks = (ks + 1) % 0x21;
            s = MS_H(MS_A(st + (ks << 1)), 0);
        } while (call_zz_8005d1d0_6(s) == 0);
        MS_H(MS_A(e), 0xD0) = (s16)s;
        MS_H(MS_A(e), 0xD8) = (s16)((u32)MS_H(MS_A(tb), 0) << 4);
    }
}
/* RKO (29/10/26 11:06) — T5.77 (P1): los repartos de rivales que faltaban de fn_8005ACFC (inicios de modo) y la elección
 * del rival de la CPU de 2人で遊ぶ, desde el asm. Sin ellos, タイムアタック 1P (modo 9), サバイバル 1P (8) y 3MC (26) caían al
 * empezar el primer combate (el HUD sin preparar: fn_8009F5F0 leía una textura sin cargar) y 2人で遊ぶ (3), con chr = 0, en
 * fn_8002B140. Todos empiezan igual: GameCfg +0x7C = 2 rivales la primera vez (si ya tenía, el número del modo), barajan
 * los 33 escenarios lbl_80209640 y los 47 personajes lbl_80209684 (fn_8005AE8C) y, por rival i (entrada de 0x14 B desde
 * pl+0xCC; el bucle relee +0x7C), buscan en anillo (índices sin signo: mulhwu) el siguiente personaje y el siguiente
 * escenario elegibles. Cambian el número de rivales, la pareja de elegibles de chr_tbl.c, el bit del último (0x2 o 0x6:
 * rival final fijo, el personaje 0x25) y si hay fila de la tabla lbl_80201020 (s16 · 16 en +0xD8):
 * - fn_8005C888 (modo 9): 2/10 rivales, primero baraja los personajes, call_zz_8005d218_5/d1d0_5, último 0x25 con 0x6, fila
 *   lbl_80201020 + 0x30 (dificultad 1, fija).
 * - fn_8005C590 (modos 8 y 26 desde fn_8005A9A4): 2/15, fn_8005D218/fn_8005D1D0 directas, último 0x25 con 0x2, sin fila.
 * - fn_8005C70C (21): 2/23, call_zz_8005d218_4/d1d0_4; call_zz_8005c414_ (23; fn_8005C3F4, modo 24, solo lo llama): 2/10,
 *   call_zz_8005d218_7/d1d0_7. Los dos, último 0x25 con 0x2 y sin fila.
 * - fn_8005CB18 (3; call_zz_8005cb18_, modo 25, solo lo llama): 2/10, dificultad guardada (lbl_802231E8 +0x4, lha; como
 *   mucho 3) para la fila, ficha +0x2AC = traje del personaje [0x2E] de la baraja, call_zz_8005d218_6/d1d0_6, 0x25 con 0x6.
 * - fn_8005B0DC (13): 2/8, dificultad guardada como fn_8005CB18 pero sin ficha, call_zz_8005d218_3/d1d0_3, 0x25 con 0x6, y
 *   al final fn_8005B298 (trajes +0xE8..+0xF8 de GameCfg a 8). OJO: sus dos índices de anillo no se inician: son el r27 y
 *   el r28 del llamador, que en el único (fn_8005ACFC) valen pl y x (x = 0 en los dos llamadores de fn_8005ACFC). Aquí se
 *   RKO (29/10/26 15:09) — T5.77 (R): x no siempre es 0: fn_8004D2E8 pasa 0, pero fn_8004E81C pasa su propio r4 (el r30 de
 *   fn_8004DE14). El C ya toma x, como la consola; solo el comentario de arriba se quedaba corto.
 *   toman así (GADDR(pl) y x), como en la consola; el arnés de ppcdiff arranca con los no volátiles a 0, así que se valida
 *   con una copia que pasa 0 y 0 a ms_b0dc (la orden está en build/t577/p1/pd/fn_8005B0DC.orden).
 * - fn_8005C19C (26): 2/15 equipos de la CPU; baraja también los 21 equipos (lbl_80209684 + 0x60), el siguiente equipo
 *   elegible (fn_8005D164, anillo de 47) y sus tres trajes por defecto (fn_8005C304) en +0xD2/+0xD4/+0xD6, bit 0x1 en el
 *   primero, call_zz_8005d1d0_7 para el escenario; sin bit del último ni fila.
 * - fn_8005B2BC (61/F4, modos 3 y 0x17-0x19): copia los rivales del jugador que tenga el bit 0x4 de +0x14C (si no, del
 *   segundo, +0x408) al otro (+0xCC palabra, +0xD0/+0xD2/+0xD8/+0xDA medias, +0xDC palabra; +0x7C entradas); después baraja
 *   los 47 personajes y, para cada combate i, elige el personaje de la entrada i de P1 (la primera CPU, +0xD2/+0xDC: el
 *   siguiente elegible con call_zz_8005d218_7 cuyo traje no sea el de ningún jugador, +0x156/+0x412) y, con otra baraja,
 *   el de la entrada i de P2 (la segunda CPU): la pareja de fn_8005B530 de la primera o, si no tiene (0), el siguiente del
 *   anillo; además distinto de la primera CPU (se relee su +0xD2).
 * - fn_8005B530(c): pareja al azar del personaje c (0..0x25): k = ((HSD_Rand() & 0xFFFF) · N) >> 16 y el valor k de su
 *   lista (0 = sin pareja). El asm es un switch de 38 casos con tres tablas de salto internas; la tabla de abajo sale de
 *   ejecutar ese asm con todos los valores de los 16 bits bajos de HSD_Rand (build/t577/p1/gen/b530.py): cada caso llama
 *   a HSD_Rand una vez (los 0, 0x14 y 0x15 y los de fuera de 0..0x25, ninguna) y el resultado solo depende de k. */
s32 fn_8005D218(u32 chr);                  /* chr_tbl.c: personaje elegible */
s32 fn_8005D1D0(s32 stage);                /* chr_tbl.c: escenario elegible */
s32 call_zz_8005d218_3(s32 x);
s32 call_zz_8005d1d0_3(s32 x);
s32 call_zz_8005d218_4(s32 x);
s32 call_zz_8005d1d0_4(s32 x);
s32 call_zz_8005d218_5(s32 x);
s32 call_zz_8005d1d0_5(s32 x);
s32 call_zz_8005d1d0_7(s32 x);
void fn_8005B298(void);                    /* el asm le pasa pl y x, que no lee */
s32 fn_8005B530(s32 c);

/* siguiente de un anillo de n s16 desde la dirección t (índice k sin signo; -1 = antes del primero) */
static s32 ms_ring(u32* k, u32 t, u32 n) {
    *k = (*k + 1) % n;
    return MS_H(MS_A(t + (*k << 1)), 0);
}

/* el rival final fijo (personaje 0x25) en la entrada e, con los bits fl de +0xCC */
static void ms_last_0x25(u32 e, u32 fl) {
    MS_H(MS_A(e), 0xD2) = (s16)fn_8005D33C(0x25);
    MS_W(MS_A(e), 0xDC) = (u32)fn_8005D328(0x25);
    MS_W(MS_A(e), 0xCC) |= fl;
}

/* el personaje c en la entrada e (traje por defecto y alternativo); bit 0x1 en la primera */
static void ms_set_chr(u32 e, s32 c, s32 i) {
    MS_H(MS_A(e), 0xD2) = (s16)fn_8005D33C(c);
    MS_W(MS_A(e), 0xDC) = (u32)fn_8005D328(c);
    if (i == 0) MS_W(MS_A(e), 0xCC) |= 1;
}

void fn_8005C888(u8* pl, s32 x) {
    u8* g = lbl_802261D8;
    u32 e = GADDR(pl), tb = GADDR(lbl_80201020) + 0x30;
    u32 st = GADDR(lbl_80209640), ch = GADDR(lbl_80209684);
    u32 kc = 0xFFFFFFFFu, ks = 0xFFFFFFFFu;
    s32 i, n;

    (void)x;
    MS_W(g, 0x7C) = MS_S(g, 0x7C) == 0 ? 2 : 0xA;
    fn_8005AE8C(lbl_80209684, 0x2F);
    fn_8005AE8C(lbl_80209640, 0x21);
    for (i = 0; i < (n = MS_S(g, 0x7C)); i++, e += 0x14, tb += 2) {
        s32 c, s;

        if (i == n - 1) {
            ms_last_0x25(e, 6);
        } else {
            do c = ms_ring(&kc, ch, 0x2F); while (call_zz_8005d218_5(c) == 0);
            ms_set_chr(e, c, i);
        }
        do s = ms_ring(&ks, st, 0x21); while (call_zz_8005d1d0_5(s) == 0);
        MS_H(MS_A(e), 0xD0) = (s16)s;
        MS_H(MS_A(e), 0xD8) = (s16)((u32)MS_H(MS_A(tb), 0) << 4);
    }
}

void fn_8005C590(u8* pl, s32 x) {
    u8* g = lbl_802261D8;
    u32 e = GADDR(pl), st = GADDR(lbl_80209640), ch = GADDR(lbl_80209684);
    u32 kc = 0xFFFFFFFFu, ks = 0xFFFFFFFFu;
    s32 i, n;

    (void)x;
    MS_W(g, 0x7C) = MS_S(g, 0x7C) == 0 ? 2 : 0xF;
    fn_8005AE8C(lbl_80209640, 0x21);
    fn_8005AE8C(lbl_80209684, 0x2F);
    for (i = 0; i < (n = MS_S(g, 0x7C)); i++, e += 0x14) {
        s32 c, s;

        if (i == n - 1) {
            ms_last_0x25(e, 2);
        } else {
            do c = ms_ring(&kc, ch, 0x2F); while (fn_8005D218((u32)c) == 0);
            ms_set_chr(e, c, i);
        }
        do s = ms_ring(&ks, st, 0x21); while (fn_8005D1D0(s) == 0);
        MS_H(MS_A(e), 0xD0) = (s16)s;
    }
}

void fn_8005C70C(u8* pl, s32 x) {
    u8* g = lbl_802261D8;
    u32 e = GADDR(pl), st = GADDR(lbl_80209640), ch = GADDR(lbl_80209684);
    u32 kc = 0xFFFFFFFFu, ks = 0xFFFFFFFFu;
    s32 i, n;

    (void)x;
    MS_W(g, 0x7C) = MS_S(g, 0x7C) == 0 ? 2 : 0x17;
    fn_8005AE8C(lbl_80209640, 0x21);
    fn_8005AE8C(lbl_80209684, 0x2F);
    for (i = 0; i < (n = MS_S(g, 0x7C)); i++, e += 0x14) {
        s32 c, s;

        if (i == n - 1) {
            ms_last_0x25(e, 2);
        } else {
            do c = ms_ring(&kc, ch, 0x2F); while (call_zz_8005d218_4(c) == 0);
            ms_set_chr(e, c, i);
        }
        do s = ms_ring(&ks, st, 0x21); while (call_zz_8005d1d0_4(s) == 0);
        MS_H(MS_A(e), 0xD0) = (s16)s;
    }
}

void call_zz_8005c414_(u8* pl, s32 x) {
    u8* g = lbl_802261D8;
    u32 e = GADDR(pl), st = GADDR(lbl_80209640), ch = GADDR(lbl_80209684);
    u32 kc = 0xFFFFFFFFu, ks = 0xFFFFFFFFu;
    s32 i, n;

    (void)x;
    MS_W(g, 0x7C) = MS_S(g, 0x7C) == 0 ? 2 : 0xA;
    fn_8005AE8C(lbl_80209640, 0x21);
    fn_8005AE8C(lbl_80209684, 0x2F);
    for (i = 0; i < (n = MS_S(g, 0x7C)); i++, e += 0x14) {
        s32 c, s;

        if (i == n - 1) {
            ms_last_0x25(e, 2);
        } else {
            do c = ms_ring(&kc, ch, 0x2F); while (call_zz_8005d218_7(c) == 0);
            ms_set_chr(e, c, i);
        }
        do s = ms_ring(&ks, st, 0x21); while (call_zz_8005d1d0_7(s) == 0);
        MS_H(MS_A(e), 0xD0) = (s16)s;
    }
}

void fn_8005C3F4(u8* pl, s32 x) { call_zz_8005c414_(pl, x); }

void fn_8005CB18(u8* pl, s32 x) {
    u8* g = lbl_802261D8;
    s32 d = MS_H(lbl_802231E8, 0x4), i, n;
    u32 e = GADDR(pl), tb, st = GADDR(lbl_80209640), ch = GADDR(lbl_80209684);
    u32 kc = 0xFFFFFFFFu, ks = 0xFFFFFFFFu;

    (void)x;
    MS_W(g, 0x7C) = MS_S(g, 0x7C) == 0 ? 2 : 0xA;
    if (d >= 4) d = 3;
    fn_8005AE8C(lbl_80209640, 0x21);
    fn_8005AE8C(lbl_80209684, 0x2F);
    MS_W(pl, 0x2AC) = (u32)fn_8005D33C(MS_H(lbl_80209684, 0x5C));
    tb = GADDR(lbl_80201020) + (u32)d * 0x30u;
    for (i = 0; i < (n = MS_S(g, 0x7C)); i++, e += 0x14, tb += 2) {
        s32 c, s;

        if (i == n - 1) {
            ms_last_0x25(e, 6);
        } else {
            do c = ms_ring(&kc, ch, 0x2F); while (call_zz_8005d218_6(c) == 0);
            ms_set_chr(e, c, i);
        }
        do s = ms_ring(&ks, st, 0x21); while (call_zz_8005d1d0_6(s) == 0);
        MS_H(MS_A(e), 0xD0) = (s16)s;
        MS_H(MS_A(e), 0xD8) = (s16)((u32)MS_H(MS_A(tb), 0) << 4);
    }
}

void call_zz_8005cb18_(u8* pl, s32 x) { fn_8005CB18(pl, x); }

/* fn_8005B0DC con los índices de anillo de entrada kc/ks (ver arriba) */
static void ms_b0dc(u8* pl, s32 x, u32 kc, u32 ks) {
    u8* g = lbl_802261D8;
    s32 d = MS_H(lbl_802231E8, 0x4), i, n;
    u32 e = GADDR(pl), tb, st = GADDR(lbl_80209640), ch = GADDR(lbl_80209684);

    MS_W(g, 0x7C) = MS_S(g, 0x7C) == 0 ? 2 : 8;
    if (d >= 4) d = 3;
    fn_8005AE8C(lbl_80209640, 0x21);
    fn_8005AE8C(lbl_80209684, 0x2F);
    tb = GADDR(lbl_80201020) + (u32)d * 0x30u;
    for (i = 0; i < (n = MS_S(g, 0x7C)); i++, e += 0x14, tb += 2) {
        s32 c, s;

        if (i == n - 1) {
            ms_last_0x25(e, 6);
        } else {
            do c = ms_ring(&kc, ch, 0x2F); while (call_zz_8005d218_3(c) == 0);
            ms_set_chr(e, c, i);
        }
        do s = ms_ring(&ks, st, 0x21); while (call_zz_8005d1d0_3(s) == 0);
        MS_H(MS_A(e), 0xD0) = (s16)s;
        MS_H(MS_A(e), 0xD8) = (s16)((u32)MS_H(MS_A(tb), 0) << 4);
    }
    (void)x;
    fn_8005B298();
}

void fn_8005B0DC(u8* pl, s32 x) { ms_b0dc(pl, x, GADDR(pl), (u32)x); }

void fn_8005B298(void) {
    u8* g = lbl_802261D8;

    MS_W(g, 0xE8) = 8;
    MS_W(g, 0xEC) = 8;
    MS_W(g, 0xF0) = 8;
    MS_W(g, 0xF4) = 8;
    MS_W(g, 0xF8) = 8;
}

void fn_8005C19C(u8* pl, s32 x) {
    u8* g = lbl_802261D8;
    u32 e = GADDR(pl), st = GADDR(lbl_80209640), eq = GADDR(lbl_80209684) + 0x60;
    u32 kc = 0xFFFFFFFFu, ks = 0xFFFFFFFFu;
    s32 i;

    (void)x;
    MS_W(g, 0x7C) = MS_S(g, 0x7C) == 0 ? 2 : 0xF;
    fn_8005AE8C(lbl_80209640, 0x21);
    fn_8005AE8C(lbl_80209684, 0x2F);
    fn_8005AE8C(lbl_80209684 + 0x60, 0x15);
    for (i = 0; i < MS_S(g, 0x7C); i++, e += 0x14) {
        gs32 tm[3];
        s32 c, s;

        do c = ms_ring(&kc, eq, 0x2F); while (fn_8005D164((u32)c) == 0);
        fn_8005C304((void*)tm, c);
        MS_H(MS_A(e), 0xD2) = (s16)fn_8005D33C(tm[0].v);
        MS_H(MS_A(e), 0xD4) = (s16)fn_8005D33C(tm[1].v);
        MS_H(MS_A(e), 0xD6) = (s16)fn_8005D33C(tm[2].v);
        if (i == 0) MS_W(MS_A(e), 0xCC) |= 1;
        do s = ms_ring(&ks, st, 0x21); while (call_zz_8005d1d0_7(s) == 0);
        MS_H(MS_A(e), 0xD0) = (s16)s;
    }
}

/* copia las n = +0x7C (relee) entradas de rival de a a b */
static void ms_copy_rivals(u32 a, u32 b) {
    u8* g = lbl_802261D8;
    s32 i;

    for (i = 0; i < MS_S(g, 0x7C); i++, a += 0x14, b += 0x14) {
        MS_W(MS_A(b), 0xCC) = MS_W(MS_A(a), 0xCC);
        MS_H(MS_A(b), 0xD0) = MS_H(MS_A(a), 0xD0);
        MS_H(MS_A(b), 0xD2) = MS_H(MS_A(a), 0xD2);
        MS_H(MS_A(b), 0xD8) = MS_H(MS_A(a), 0xD8);
        MS_H(MS_A(b), 0xDA) = MS_H(MS_A(a), 0xDA);
        MS_W(MS_A(b), 0xDC) = MS_W(MS_A(a), 0xDC);
    }
}

void fn_8005B2BC(void) {
    u8* g = lbl_802261D8;
    u32 p1 = GADDR(g) + 0x14C, p2 = GADDR(g) + 0x408, ch = GADDR(lbl_80209684), e1, e2;
    u32 k = 0xFFFFFFFFu;
    s32 i;

    if (((gu16*)(g + 0x14C))->v & 4) {
        ms_copy_rivals(p1, p2);
    } else {
        ms_copy_rivals(p2, p1);
    }
    fn_8005AE8C(lbl_80209684, 0x2F);
    for (i = 0, e1 = p1; i < MS_S(g, 0x7C); i++, e1 += 0x14) {
        s32 c;

        for (;;) {
            s32 t;

            c = ms_ring(&k, ch, 0x2F);
            if (call_zz_8005d218_7(c) == 0) continue;
            t = fn_8005D33C(c);
            if (MS_H(MS_A(p1), 0xA) == t || MS_H(MS_A(p2), 0xA) == t) continue;
            break;
        }
        MS_H(MS_A(e1), 0xD2) = (s16)fn_8005D33C(c);
        MS_W(MS_A(e1), 0xDC) = (u32)fn_8005D328(c);
    }
    fn_8005AE8C(lbl_80209684, 0x2F);
    k = 0xFFFFFFFFu;
    for (i = 0, e1 = p1, e2 = p2; i < MS_S(g, 0x7C); i++, e1 += 0x14, e2 += 0x14) {
        s32 c;

        for (;;) {
            s32 t;

            c = fn_8005B530(MS_H(MS_A(e1), 0xD2));
            if (c == 0) c = ms_ring(&k, ch, 0x2F);
            if (call_zz_8005d218_7(c) == 0) continue;
            t = fn_8005D33C(c);
            if (MS_H(MS_A(p1), 0xA) == t || MS_H(MS_A(p2), 0xA) == t) continue;
            if (MS_H(MS_A(e1), 0xD2) == t) continue;
            break;
        }
        MS_H(MS_A(e2), 0xD2) = (s16)fn_8005D33C(c);
        MS_W(MS_A(e2), 0xDC) = (u32)fn_8005D328(c);
    }
}

/* fn_8005B530: N y la lista de cada personaje (build/t577/p1/gen/b530.py) */
static const struct {
    u8 n;
    u8 v[14];
} ms_b530[0x26] = {
    /* 00 */ {0, {0}},
    /* 01 */ {14, {0x7, 0x9, 0x12, 0x13, 0x1C, 0x3, 0x8, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}},
    /* 02 */ {2, {0x6, 0x0}},
    /* 03 */ {4, {0xD, 0x1C, 0x0, 0x0}},
    /* 04 */ {8, {0xB, 0xD, 0x12, 0x19, 0x0, 0x0, 0x0, 0x0}},
    /* 05 */ {4, {0x15, 0x8, 0x0, 0x0}},
    /* 06 */ {2, {0x2, 0x0}},
    /* 07 */ {6, {0x9, 0x1, 0x8, 0x0, 0x0, 0x0}},
    /* 08 */ {12, {0x5, 0x7, 0xC, 0x12, 0x17, 0x1, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}},
    /* 09 */ {6, {0x7, 0xA, 0x18, 0x0, 0x0, 0x0}},
    /* 0A */ {6, {0x9, 0x18, 0x1A, 0x0, 0x0, 0x0}},
    /* 0B */ {8, {0x4, 0xC, 0xD, 0x19, 0x0, 0x0, 0x0, 0x0}},
    /* 0C */ {6, {0xB, 0x10, 0x1B, 0x0, 0x0, 0x0}},
    /* 0D */ {2, {0x4, 0x0}},
    /* 0E */ {2, {0x1A, 0x0}},
    /* 0F */ {2, {0x11, 0x0}},
    /* 10 */ {6, {0xC, 0xE, 0x1B, 0x0, 0x0, 0x0}},
    /* 11 */ {2, {0xF, 0x0}},
    /* 12 */ {6, {0xE, 0xF, 0x1A, 0x0, 0x0, 0x0}},
    /* 13 */ {2, {0x1C, 0x0}},
    /* 14 */ {0, {0}},
    /* 15 */ {0, {0}},
    /* 16 */ {2, {0x13, 0x0}},
    /* 17 */ {4, {0x1D, 0x1E, 0x0, 0x0}},
    /* 18 */ {4, {0x9, 0xA, 0x0, 0x0}},
    /* 19 */ {6, {0x4, 0xB, 0xD, 0x0, 0x0, 0x0}},
    /* 1A */ {4, {0xE, 0xF, 0x0, 0x0}},
    /* 1B */ {4, {0xC, 0x10, 0x0, 0x0}},
    /* 1C */ {2, {0x13, 0x0}},
    /* 1D */ {6, {0x17, 0x1E, 0x8, 0x0, 0x0, 0x0}},
    /* 1E */ {6, {0x13, 0x17, 0x1D, 0x0, 0x0, 0x0}},
    /* 1F */ {4, {0xD, 0x1C, 0x0, 0x0}},
    /* 20 */ {4, {0xD, 0x1C, 0x0, 0x0}},
    /* 21 */ {6, {0x9, 0x18, 0x1A, 0x0, 0x0, 0x0}},
    /* 22 */ {8, {0x4, 0xC, 0xD, 0x19, 0x0, 0x0, 0x0, 0x0}},
    /* 23 */ {8, {0x4, 0xC, 0xD, 0x19, 0x0, 0x0, 0x0, 0x0}},
    /* 24 */ {2, {0x2, 0x0}},
    /* 25 */ {14, {0x7, 0x9, 0x12, 0x13, 0x1C, 0x3, 0x8, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}},
};

s32 fn_8005B530(s32 c) {
    u32 k;

    if ((u32)c > 0x25 || ms_b530[c].n == 0) return 0;
    k = ((HSD_Rand() & 0xFFFF) * ms_b530[c].n) >> 16;   /* srawi 16 + addze: nunca negativo */
    return ms_b530[c].v[k];
}
/* RKO (29/10/26 11:28) — T5.77 (P1): el resto de lo alcanzado de code_80057598.c, desde el asm.
 * - fn_80057598(): devuelve lbl_80277098 (el tramo de tiempo que guarda fn_800575A0; camera.c, premios).
 * - fn_80059280(a, b): vacía (blr) en el DOL; la llaman los resultados de code_8004cfac.c al acabar cada combate.
 * - fn_8005949C (preparativos de combate de code_8002e6dc.c con el bit 0x20000000 de +0x8): GameCfg +0x3C &= 0x3FFFFFFF y,
 *   según el escenario +0x40: 0x4B/0x70 o 0x10F, +0x6BC = lbl_80201020[+0x84] (s16, filas +0xF0 o +0xC0) · 16, fn_80059224
 *   y +0x98 = +0x6BC; 0x11C-0x142, +0x48 = 5, +0x4C = (+0x156 == 5), +0x58 = fn_8005D2F4(+0x48) y +0x8 |= 0x10;
 *   0x143-0x158, +0x6BC = +0x6C; desde 0x159, la fila (escenario − 0x159) de 12 bytes de lbl_8020973C: personajes de los
 *   jugadores 1-3 (s8, en +0x156/+0x412/+0x6CE, con su fn_8005D2F4 en +0x160/+0x41C/+0x6D8 y +0x158/+0x414/+0x6D0 a 0;
 *   OJO: fn_8005D2F4 recibe el byte sin signo, como el lbz del asm) y sus dos bytes (+0x2B0/+0x2B4 de cada jugador: +0x3FC/+0x400,
 *   +0x6B8/+0x6BC, +0x974/+0x978, +0xC30/+0xC34), +0x80 = 5 y fn_80059224. Devuelve 1 en r3, que nadie lee.
 * - GAME_Mission (main, escena de misión): +0x3C &= 0x3FFFFFFF y, con el escenario +0x40 en 0..0x158, el personaje del
 *   jugador +0x156 de la tabla de salto del asm (jumptable_802098A8, 37 bloques; aquí ms_mis_chr, generada con
 *   build/t577/p1/gen/mision_tabla.c; 0 = el bloque que sale sin más, como los escenarios > 0x158). En 0x143-0x158,
 *   además, la fila de 2 bytes de lbl_80209710: +0x60 = personaje rival y +0x70 su fn_8005D2F4, +0x6C = el segundo byte,
 *   +0x64 = 0, +0x68 = 100, +0x74 = 0x78 y +0x78 = 1..7 al azar (HSD_Rand & 0xFFFF · 7 >> 16, + 1). Después +0x158 = 0,
 *   +0x160 = fn_8005D2F4(+0x156) y +0x3FC = 0. Devuelve 1, que main no lee.
 * - 25/00 (las dos palabras a y b de RegCMD2; los guiones de cada personaje, 0000.seq): fn_800590BC(a, b) vacía la
 *   grabación lbl_80228A28 (+0x0-+0x1C a 0, +0x30 = a) y, si a ≠ 0, crea la tarea fn_80058E50 (prioridad 0x13, 8 B: +0x0
 *   estado 0, +0x4 = b), copia +0x1C/+0x20/+0x24 de a en +0x24/+0x28/+0x2C, prepara las 5 ranuras de 0xD0 B desde +0x34
 *   (punteros y tamaños a 0, +0x4 = -1) y pide dos bloques de 0xE10 B (F_LoadMalloc) en +0x444/+0x448.
 * - fn_80058E50(t, msg): la tarea. Con mensaje: bit 0 → estado 0xF0 y devuelve 1; si no, 0. Sin mensaje: 0 → 1 y sigue;
 *   1 → si no hay pausa (lbl_80222FB0, s16), fn_800578E4, y fn_80058F0C; 0xF0 → 0xF1 y TskFree; 0xF1 → TskFree.
 * - fn_800578E4: el paso de la grabación por estado (+0x0): 1, cada 20 frames (+0x10 cuenta atrás) fn_80058B78 de la ranura
 *   +0x4 (0..2, en anillo) con el frame +0xC; 2-5, solo +0xC++; 6, fn_80058B78 con la marca 1, +0x10 = 360 y estado 1.
 * - fn_80058B78(ranura, frame, -, marca): copia (memcpy_dupe1/2/3) a los búferes de la ranura lo que apunta el personaje
 *   0 (GameCfg +0x2220) y el 1 (+0x2224) y, si a (+0x30) tiene +0x3C, cinco bloques más de ahí; el bloque de cada personaje
 *   depende de su forma (+0x24 & 0xF y +0x110 frente a +0x50/+0x80). El tercer argumento (r5) no se lee.
 * - memcpy_dupe1/2/3: memcpy (con n = 0 no toca nada: aquí sin llamar a memcpy, que pide punteros no nulos). */
#include <string.h>
extern u8 lbl_80209710[];          /* .data: misiones 0x143-0x158 (2 B: rival, ?) */
extern u8 lbl_8020973C[];          /* .data: misiones desde 0x159 (12 B por fila) */
extern u8 lbl_80228A28[];          /* .bss: la grabación de 25/00 (ranuras de 0xD0 B desde +0x34 = lbl_80228A5C) */
extern u8 lbl_80222FB0[];          /* SlibPause: +0x0 (s16) pausa */
extern u8 lbl_80222BA8[];          /* pool de F_LoadMalloc */
s32 fn_8005D2F4(s32 c);                    /* chr_tbl.c */
void* TskSetPrevMalloc(int prio, void* fn, u32 size);
void TskFree(void* data);
void* F_LoadMalloc(void* pool, u32 size);
s32 fn_80057598(void);
void fn_80059280(s32 a, s32 b);
void fn_8005949C(void);
void GAME_Mission__Fi(int mode);
void fn_800590BC(u32 a, u32 b);
s32 fn_80058E50(void* t, u32 msg);
s32 fn_80058F0C(void);
void fn_800578E4(void);
void fn_80058B78(s32 slot, s32 frame, s32 r5, s32 mark);
void* memcpy_dupe1(void* d, const void* s, u32 n);
void* memcpy_dupe2(void* d, const void* s, u32 n);
void* memcpy_dupe3(void* d, const void* s, u32 n);

s32 fn_80057598(void) { return (s32)lbl_80277098.v; }

void fn_80059280(s32 a, s32 b) {
    (void)a;
    (void)b;
}

void fn_8005949C(void) {
    u8* g = lbl_802261D8;
    u32 v = MS_W(g, 0x3C);
    s32 s = MS_S(g, 0x40);

    MS_W(g, 0x3C) = v & 0x3FFFFFFF;
    if (s == 0x4B || s == 0x70 || s == 0x10F) {
        u32 a = GADDR(lbl_80201020) + (MS_W(g, 0x84) << 1) + (s == 0x10F ? 0xC0 : 0xF0);

        MS_W(g, 0x6BC) = (u32)MS_H(MS_A(a), 0) << 4;
        fn_80059224();
        MS_W(g, 0x98) = MS_W(g, 0x6BC);
    } else if (s >= 0x11C && s < 0x143) {
        s32 c = MS_H(g, 0x156);

        MS_W(g, 0x48) = 5;
        MS_W(g, 0x4C) = c == 5 ? 1 : 0;
        MS_W(g, 0x58) = (u32)fn_8005D2F4(MS_S(g, 0x48));
        MS_W(g, 0x8) |= 0x10;
    } else if (s >= 0x143 && s < 0x159) {
        MS_W(g, 0x6BC) = MS_W(g, 0x6C);
    } else if (s >= 0x159) {
        u32 t = GADDR(lbl_8020973C) + (u32)(s - 0x159) * 12;
        u8* r = MS_A(t);

        MS_W(g, 0x80) = 5;
        MS_H(g, 0x158) = 0;
        MS_H(g, 0x156) = (s8)r[0];
        MS_W(g, 0x160) = (u32)fn_8005D2F4(r[0]);
        MS_W(g, 0x3FC) = r[1];
        MS_W(g, 0x400) = r[2];
        MS_H(g, 0x412) = (s8)r[3];
        MS_H(g, 0x414) = 0;
        MS_W(g, 0x41C) = (u32)fn_8005D2F4(r[3]);
        MS_W(g, 0x6B8) = r[4];
        MS_W(g, 0x6BC) = r[5];
        MS_H(g, 0x6CE) = (s8)r[6];
        MS_H(g, 0x6D0) = 0;
        MS_W(g, 0x6D8) = (u32)fn_8005D2F4(r[6]);
        MS_W(g, 0x974) = r[7];
        MS_W(g, 0x978) = r[8];
        MS_H(g, 0x98A) = (s8)r[9];
        MS_H(g, 0x98C) = 0;
        MS_W(g, 0x994) = (u32)fn_8005D2F4(r[9]);
        MS_W(g, 0xC30) = r[10];
        MS_W(g, 0xC34) = r[11];
        fn_80059224();
    }
}

/* GAME_Mission: personaje de +0x156 por escenario 0..0x158 (0 = sale sin más) */
static const u8 ms_mis_chr[0x159] = {
    0x08, 0x01, 0x07, 0x0B, 0x04, 0x19, 0x0A, 0x18, 0x09, 0x1B, 0x10, 0x0C, 0x12, 0x0E, 0x1A, 0x03,
    0x05, 0x0D, 0x15, 0x16, 0x02, 0x06, 0x17, 0x1D, 0x13, 0x1E, 0x1C, 0x24, 0x20, 0x21, 0x22, 0x23,
    0x1F, 0x25, 0x26, 0x27, 0x00, 0x00, 0x00, 0x08, 0x01, 0x07, 0x0B, 0x04, 0x19, 0x0A, 0x18, 0x09,
    0x1B, 0x10, 0x0C, 0x12, 0x0E, 0x1A, 0x03, 0x05, 0x0D, 0x15, 0x16, 0x02, 0x06, 0x17, 0x1D, 0x13,
    0x1E, 0x1C, 0x24, 0x20, 0x21, 0x22, 0x23, 0x1F, 0x25, 0x26, 0x27, 0x00, 0x08, 0x01, 0x07, 0x0B,
    0x04, 0x19, 0x0A, 0x18, 0x09, 0x1B, 0x10, 0x0C, 0x12, 0x0E, 0x1A, 0x03, 0x05, 0x0D, 0x15, 0x16,
    0x02, 0x06, 0x17, 0x1D, 0x13, 0x1E, 0x1C, 0x24, 0x20, 0x21, 0x22, 0x23, 0x1F, 0x25, 0x26, 0x27,
    0x00, 0x08, 0x01, 0x07, 0x0B, 0x04, 0x19, 0x0A, 0x18, 0x09, 0x1B, 0x10, 0x0C, 0x12, 0x0E, 0x1A,
    0x03, 0x05, 0x0D, 0x15, 0x16, 0x02, 0x06, 0x17, 0x1D, 0x13, 0x1E, 0x1C, 0x24, 0x20, 0x21, 0x22,
    0x23, 0x1F, 0x25, 0x26, 0x27, 0x00, 0x00, 0x08, 0x01, 0x07, 0x0B, 0x04, 0x19, 0x0A, 0x18, 0x09,
    0x1B, 0x10, 0x0C, 0x12, 0x0E, 0x1A, 0x03, 0x05, 0x0D, 0x15, 0x16, 0x02, 0x06, 0x17, 0x1D, 0x13,
    0x1E, 0x1C, 0x24, 0x20, 0x21, 0x22, 0x23, 0x1F, 0x25, 0x26, 0x27, 0x00, 0x00, 0x08, 0x01, 0x07,
    0x0B, 0x04, 0x19, 0x0A, 0x18, 0x09, 0x1B, 0x10, 0x0C, 0x12, 0x0E, 0x1A, 0x03, 0x05, 0x0D, 0x15,
    0x16, 0x02, 0x06, 0x17, 0x1D, 0x13, 0x1E, 0x1C, 0x24, 0x20, 0x21, 0x22, 0x23, 0x1F, 0x25, 0x26,
    0x27, 0x00, 0x00, 0x08, 0x01, 0x07, 0x0B, 0x04, 0x19, 0x0A, 0x18, 0x09, 0x1B, 0x10, 0x0C, 0x12,
    0x0E, 0x1A, 0x03, 0x05, 0x0D, 0x15, 0x16, 0x02, 0x06, 0x17, 0x1D, 0x13, 0x1E, 0x1C, 0x24, 0x20,
    0x21, 0x22, 0x23, 0x1F, 0x25, 0x26, 0x27, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x01, 0x07, 0x0B,
    0x04, 0x19, 0x0A, 0x18, 0x09, 0x1B, 0x10, 0x0C, 0x12, 0x0E, 0x1A, 0x03, 0x05, 0x0D, 0x15, 0x16,
    0x02, 0x06, 0x17, 0x1D, 0x13, 0x1E, 0x1C, 0x24, 0x20, 0x21, 0x22, 0x23, 0x1F, 0x25, 0x26, 0x27,
    0x00, 0x00, 0x00, 0x08, 0x08, 0x08, 0x26, 0x03, 0x03, 0x01, 0x25, 0x25, 0x07, 0x0D, 0x18, 0x0B,
    0x10, 0x0A, 0x12, 0x04, 0x17, 0x13, 0x0E, 0x1A, 0x1D,
};

void GAME_Mission__Fi(int mode) {
    u8* g = lbl_802261D8;
    u32 v = MS_W(g, 0x3C), s = MS_W(g, 0x40);
    s32 r;

    (void)mode;
    MS_W(g, 0x3C) = v & 0x3FFFFFFF;
    if (s > 0x158 || ms_mis_chr[s] == 0) return;
    MS_H(g, 0x156) = ms_mis_chr[s];
    r = MS_S(g, 0x40);
    if (r >= 0x143 && r < 0x159) {
        u32 t = GADDR(lbl_80209710) + ((u32)(r - 0x143) << 1);
        u32 c = MS_A(t)[0];

        MS_W(g, 0x64) = 0;
        MS_W(g, 0x60) = c;
        MS_W(g, 0x68) = 0x64;
        MS_W(g, 0x70) = (u32)fn_8005D2F4((s32)c);
        MS_W(g, 0x74) = 0x78;
        MS_W(g, 0x6C) = MS_A(t)[1];
        MS_W(g, 0x78) = (u32)((s32)(((HSD_Rand() & 0xFFFF) * 7) >> 16) + 1);
    }
    {
        s32 c = MS_H(g, 0x156);

        MS_H(g, 0x158) = 0;
        MS_W(g, 0x160) = (u32)fn_8005D2F4(c);
        MS_W(g, 0x3FC) = 0;
    }
}

void fn_800590BC(u32 a, u32 b) {
    u8* w = lbl_80228A28;
    u32 e;
    s32 k;

    MS_W(w, 0x0) = 0;
    MS_W(w, 0x4) = 0;
    MS_W(w, 0x8) = 0;
    MS_W(w, 0xC) = 0;
    MS_W(w, 0x10) = 0;
    MS_W(w, 0x14) = 0;
    MS_W(w, 0x18) = 0;
    MS_W(w, 0x1C) = 0;
    MS_W(w, 0x30) = a;
    if (a == 0) return;
    {
        u8* t = (u8*)TskSetPrevMalloc(0x13, GFNP(fn_80058E50), 8);

        MS_W(t, 0x0) = 0;
        MS_W(t, 0x4) = b;
    }
    MS_W(w, 0x24) = MS_W(MS_A(a), 0x1C);
    MS_W(w, 0x28) = MS_W(MS_A(a), 0x20);
    MS_W(w, 0x2C) = MS_W(MS_A(a), 0x24);
    for (k = 0, e = GADDR(w) + 0x34; k < 5; k++, e += 0xD0) {
        u8* p = MS_A(e);

        MS_W(p, 0x0) = 0;
        MS_H(p, 0x4) = -1;
        MS_W(p, 0xA8) = 0;
        MS_W(p, 0xB0) = 0;
        MS_W(p, 0xB4) = 0;
        MS_W(p, 0xC0) = 0;
        MS_W(p, 0xC4) = 0;
        MS_W(p, 0x8) = 0;
        MS_W(p, 0x40) = 0;
        MS_W(p, 0x44) = 0;
        MS_W(p, 0x48) = 0;
        MS_W(p, 0x10) = 0;
        MS_W(p, 0x28) = 0;
        MS_W(p, 0x14) = 0;
        MS_W(p, 0x2C) = 0;
        MS_W(p, 0x18) = 0;
        MS_W(p, 0x30) = 0;
        MS_W(p, 0x58) = 0;
        MS_W(p, 0x90) = 0;
        MS_W(p, 0x94) = 0;
        MS_W(p, 0x98) = 0;
        MS_W(p, 0x60) = 0;
        MS_W(p, 0x78) = 0;
        MS_W(p, 0x64) = 0;
        MS_W(p, 0x7C) = 0;
        MS_W(p, 0x68) = 0;
        MS_W(p, 0x80) = 0;
    }
    MS_W(w, 0x444) = GADDR(F_LoadMalloc(lbl_80222BA8, 0xE10));
    MS_W(w, 0x448) = GADDR(F_LoadMalloc(lbl_80222BA8, 0xE10));
}

s32 fn_80058E50(void* t, u32 msg) {
    s32 s;

    if (msg != 0) {
        if (msg & 1) {
            MS_W(t, 0x0) = 0xF0;
            return 1;
        }
        return 0;
    }
    s = MS_S(t, 0x0);
    switch (s) {
    case 0xF0:
        MS_W(t, 0x0) = 0xF1;
        /* fallthrough */
    case 0xF1:
        TskFree(t);
        break;
    case 0:
        MS_W(t, 0x0) = (u32)(s + 1);
        /* fallthrough */
    case 1:
        if (MS_H(lbl_80222FB0, 0x0) == 0) fn_800578E4();
        fn_80058F0C();
        break;
    default:
        break;
    }
    return 0;
}

s32 fn_80058F0C(void) { return 0; }

void fn_800578E4(void) {
    u8* w = lbl_80228A28;
    s32 s = MS_S(w, 0x0);

    if (s == 1) {
        s32 n = MS_S(w, 0x10);

        if (n == 0) {
            fn_80058B78(MS_S(w, 0x4), MS_S(w, 0xC), 0, 0);
            {
                s32 k = MS_S(w, 0x4);

                MS_W(w, 0x10) = 0x14;
                MS_S(w, 0x4) = k + 1;
                if (k + 1 >= 3) MS_W(w, 0x4) = 0;
            }
        } else {
            MS_S(w, 0x10) = n - 1;
        }
        MS_S(w, 0xC) += 1;
    } else if (s >= 2 && s <= 5) {
        MS_S(w, 0xC) += 1;
    } else if (s == 6) {
        fn_80058B78(MS_S(w, 0x4), MS_S(w, 0xC), 0, 1);
        {
            s32 k = MS_S(w, 0x4);
            s32 c;

            MS_W(w, 0x10) = 0x168;
            MS_S(w, 0x4) = k + 1;
            if (k + 1 >= 3) MS_W(w, 0x4) = 0;
            c = MS_S(w, 0xC);
            MS_W(w, 0x0) = 1;
            MS_S(w, 0xC) = c + 1;
        }
    }
}

/* memcpy_dupeN de los búferes de una ranura: direcciones de consola (sin comprobar: con n = 0 el asm no las toca) */
static void ms_cpy(void* (*f)(void*, const void*, u32), u32 d, u32 s, u32 n) {
    f(GP_RAW(void, d), GP_RAW(const void, s), n);
}

/* el bloque de forma del personaje c a los búferes de la ranura e (desplazamientos de e: o3 para memcpy_dupe3, o2 para
 * memcpy_dupe2; tamaños en +0xC) */
static void ms_rec_form(u32 e, u8* c, u32 o3, u32 o2) {
    u32 k;

    if ((MS_W(c, 0x24) & 0xF) == 0) {
        k = 0;
    } else if (MS_W(c, 0x110) == MS_W(c, 0x50)) {
        k = 0;
    } else if (MS_W(c, 0x110) == MS_W(c, 0x80)) {
        k = 1;
    } else {
        k = 2;
    }
    /* el origen de la segunda copia se lee después de la primera, como el asm */
    ms_cpy(memcpy_dupe3, MS_W(MS_A(e), o3 + 4 * k), MS_W(c, k == 0 ? 0x50 : k == 1 ? 0x80 : 0xE0),
           MS_W(MS_A(e), o3 + 0xC + 4 * k));
    ms_cpy(memcpy_dupe2, MS_W(MS_A(e), o2 + 4 * k), MS_W(c, k == 0 ? 0x58 : k == 1 ? 0x88 : 0xE8),
           MS_W(MS_A(e), o2 + 0xC + 4 * k));
}

void fn_80058B78(s32 slot, s32 frame, s32 r5, s32 mark) {
    u8* g = lbl_802261D8;
    u8* w = lbl_80228A28;
    u32 e = GADDR(w) + 0x34 + (u32)slot * 0xD0;
    u32 a = MS_W(w, 0x30);
    u8* c0 = MS_A(MS_W(g, 0x2220));
    u32 x = MS_W(MS_A(a), 0x3C);
    u8* c1 = MS_A(MS_W(g, 0x2224));

    (void)r5;
    MS_W(MS_A(e), 0x0) = (u32)mark;
    MS_H(MS_A(e), 0x4) = (s16)frame;
    MS_H(MS_A(e), 0x6) = (s16)MS_W(MS_A(a), 0x14);
    ms_cpy(memcpy_dupe1, MS_W(MS_A(e), 0x8), MS_W(MS_A(MS_W(c0, 0x38)), 0x1C), MS_W(MS_A(e), 0xC));
    ms_rec_form(e, c0, 0x10, 0x28);
    ms_cpy(memcpy_dupe1, MS_W(MS_A(e), 0x40), MS_W(c0, 0x168), MS_W(MS_A(e), 0x4C));
    ms_cpy(memcpy_dupe1, MS_W(MS_A(e), 0x58), MS_W(MS_A(MS_W(c1, 0x38)), 0x1C), MS_W(MS_A(e), 0x5C));
    ms_rec_form(e, c1, 0x60, 0x78);
    ms_cpy(memcpy_dupe1, MS_W(MS_A(e), 0x90), MS_W(c1, 0x168), MS_W(MS_A(e), 0x9C));
    if (x != 0) {
        ms_cpy(memcpy_dupe1, MS_W(MS_A(e), 0xA8), MS_W(MS_A(MS_W(MS_A(x), 0xC)), 0x1C), MS_W(MS_A(e), 0xAC));
        ms_cpy(memcpy_dupe1, MS_W(MS_A(e), 0xB0), MS_W(MS_A(x), 0x3C), MS_W(MS_A(e), 0xB8));
        ms_cpy(memcpy_dupe1, MS_W(MS_A(e), 0xB4), MS_W(MS_A(x), 0x44), MS_W(MS_A(e), 0xBC));
        ms_cpy(memcpy_dupe1, MS_W(MS_A(e), 0xC0), MS_W(MS_A(x), 0x48), MS_W(MS_A(e), 0xC8));
        ms_cpy(memcpy_dupe1, MS_W(MS_A(e), 0xC4), MS_W(MS_A(x), 0x4C), MS_W(MS_A(e), 0xCC));
    }
}

void* memcpy_dupe1(void* d, const void* s, u32 n) { return n ? memcpy(d, s, n) : d; }
void* memcpy_dupe2(void* d, const void* s, u32 n) { return n ? memcpy(d, s, n) : d; }
void* memcpy_dupe3(void* d, const void* s, u32 n) { return n ? memcpy(d, s, n) : d; }
/* RKO (29/10/26 13:25) — T5.77 (P1): los manejadores de 25/01-0C, sin uso en los guiones (0 palabras en los .seq de las
 * dos ISO): la grabación y repetición de la partida de lbl_80228A28 (ranuras de 0xD0 B desde +0x34; la 3 guarda el estado
 * de partida y la 4 se usa al volver a jugar). Desde el asm; solo validados con ppcdiff.
 * - fn_800575A8(v) / fn_800575C8(v) (25/0B, 25/0A): con v ≥ 0, +0x14 / +0x0 = v y devuelven v; si no, devuelven el campo.
 * - fn_80057634, fn_80057844 (25/08, 25/05): estado +0x0 = 0; fn_80057854 (25/04) = 2; fn_80057864 (25/03) = 1.
 * - fn_80057874 (25/02): estado 2, +0x4..+0x1C a 0, fn_80057A0C (reserva) y fn_800581D8 de la ranura 3 con el frame +0xC.
 * - fn_80057A0C (25/0C): para cada una de las 5 ranuras, +0x4 = -1 y, si sus búferes están vacíos, los reserva
 *   (M_Alloc_Full) del tamaño del bloque de montón de lo que guardan (SLIB_GetHeapSize): de cada personaje (+0x2220,
 *   +0x2224), el de +0x38→+0x1C, +0x50, +0x80, +0xE0 (si lo hay y no es +0x50), +0x58, +0x88, +0xE8 (si lo hay y no es
 *   +0x58) y +0x168; de x (+0x30→+0x3C), si lo hay, +0xC→+0x1C, +0x38·16, +0x40·0x34, +0x48 y +0x4C. Devuelve 0.
 * - fn_800581D8(ranura, frame, -, marca): guarda (memcpy_dupe1) todo eso en la ranura, como fn_80058B78 pero con todas
 *   las formas. El tercer argumento no se lee.
 * - fn_80057F10(ranura): lo devuelve todo a su sitio (alrededor de cada personaje, fn_80067C50 de +0x16C/+0x170 con 0 y
 *   con 1), fn_80058A00, a+0x14 = la media +0x6 de la ranura (a se relee) y devuelve su +0x4 (s16).
 * - fn_80058408(ranura): como fn_80057F10, pero cada personaje solo recupera su forma actual de la ranura y las demás de la
 *   ranura 3 (según +0x24 & 0xF y +0x110 frente a +0x50/+0x80; memcpy_dupe3/2).
 * - fn_80058A00(c0, c1, x): fn_800D04FC(-1), recalcula los modelos (fn_80065C18) de +0x50/+0x80/+0xB0/+0xE0 de cada
 *   personaje y fn_80054E84(c, 0); los de x +0x10 (antes, si su palabra +0x0 tiene el bit 0x40, fn_80063DE4 con el frame
 *   +0xAC), +0x14…+0x24; y fn_800D04FC(0).
 * - fn_800575E8 (25/09): estado 0, +0xC = fn_80057F10(4) y PadFlushQueue(0).
 * - fn_80057644(v) / fn_80057734(v) (25/07, 25/06; la segunda guarda antes la ranura 4 con fn_800581D8): estado 3; con
 *   v < 0, +0xC = fn_80058408(3) (0x707 si es negativo); si no, la ranura +0x4 retrocede v + 1 veces en anillo (2, 1, 0),
 *   después hacia atrás mientras su +0x4 sea negativo (sin pasar de la 0), +0xC = fn_80058408(ranura) + 1, a+0x14 -= 1
 *   y 0x707 si +0xC < 0; al final, PadFlushQueue(0).
 * - fn_80058F14 (25/01): estado 0 y libera (SLIB_M_Free) los búferes de las 5 ranuras (+0xA8, +0xB0, +0xB4, +0xC0, +0xC4;
 *   de cada personaje +0x8, +0x40, +0x44, +0x48 y los tres de +0x10 y de +0x28; sin ponerlos a 0) y los dos bloques de
 *   +0x444/+0x448 (estos sin mirar si son 0). */
u32 SLIB_GetHeapSize(void* pool, void* block);
void* M_Alloc_Full(void* pool, u32 size);
void SLIB_M_Free__FUlPv(unsigned long pool, void* block);
void PadFlushQueue(int x);
void fn_80067C50(u8* node, int mode);      /* model1.c */
void fn_800D04FC(s32 x);                   /* code_800cf300.c */
void fn_80065C18(void* m);                 /* model_pos.c */
void fn_80054E84(u8* c, s32 x);            /* chr_upd.c */
s32 fn_80063DE4(void* m, f32 frame);       /* scene_draw.c */
s32 fn_800575A8(s32 v);
s32 fn_800575C8(s32 v);
void fn_800575E8(void);
void fn_80057634(void);
void fn_80057644(u32 v);
void fn_80057734(u32 v);
void fn_80057844(void);
void fn_80057854(void);
void fn_80057864(void);
void fn_80057874(void);
s32 fn_80057A0C(void);
s32 fn_80057F10(s32 slot);
void fn_800581D8(s32 slot, s32 frame, s32 r5, s32 mark);
s32 fn_80058408(s32 slot);
void fn_80058A00(void* c0, void* c1, void* x);
void fn_80058F14(void);

/* palabra o de la ranura e (dirección de consola) */
#define MS_EW(e, o) MS_W(MS_A(e), (o))

s32 fn_800575A8(s32 v) {
    if (v < 0) return MS_S(lbl_80228A28, 0x14);
    MS_S(lbl_80228A28, 0x14) = v;
    return v;
}

s32 fn_800575C8(s32 v) {
    if (v < 0) return MS_S(lbl_80228A28, 0x0);
    MS_S(lbl_80228A28, 0x0) = v;
    return v;
}

void fn_80057634(void) { MS_W(lbl_80228A28, 0x0) = 0; }
void fn_80057844(void) { MS_W(lbl_80228A28, 0x0) = 0; }
void fn_80057854(void) { MS_W(lbl_80228A28, 0x0) = 2; }
void fn_80057864(void) { MS_W(lbl_80228A28, 0x0) = 1; }

void fn_80057874(void) {
    u8* w = lbl_80228A28;

    MS_W(w, 0x0) = 2;
    MS_W(w, 0x4) = 0;
    MS_W(w, 0x8) = 0;
    MS_W(w, 0x10) = 0;
    MS_W(w, 0xC) = 0;
    MS_W(w, 0x14) = 0;
    MS_W(w, 0x18) = 0;
    MS_W(w, 0x1C) = 0;
    fn_80057A0C();
    fn_800581D8(3, MS_S(w, 0xC), 0, 0);
}

/* búfer od de la ranura e (tamaño en os) para un bloque de montón b, si está vacío */
static void ms_rec_alloc(u32 e, u32 od, u32 os, u32 b) {
    MS_EW(e, os) = SLIB_GetHeapSize(lbl_80222BA8, DP(void, b));
    MS_EW(e, od) = GADDR(M_Alloc_Full(lbl_80222BA8, MS_EW(e, os)));
}

/* los ocho búferes del personaje c en la ranura e (o = 0 el personaje 0, 0x50 el 1) */
static void ms_rec_alloc_chr(u32 e, u8* c, u32 o) {
    u32 b;

    if (MS_EW(e, 0x8 + o) == 0) ms_rec_alloc(e, 0x8 + o, 0xC + o, MS_W(MS_A(MS_W(c, 0x38)), 0x1C));
    if (MS_EW(e, 0x10 + o) == 0) ms_rec_alloc(e, 0x10 + o, 0x1C + o, MS_W(c, 0x50));
    if (MS_EW(e, 0x14 + o) == 0) ms_rec_alloc(e, 0x14 + o, 0x20 + o, MS_W(c, 0x80));
    if (MS_EW(e, 0x18 + o) == 0 && (b = MS_W(c, 0xE0)) != 0 && b != MS_W(c, 0x50)) ms_rec_alloc(e, 0x18 + o, 0x24 + o, b);
    if (MS_EW(e, 0x28 + o) == 0) ms_rec_alloc(e, 0x28 + o, 0x34 + o, MS_W(c, 0x58));
    if (MS_EW(e, 0x2C + o) == 0) ms_rec_alloc(e, 0x2C + o, 0x38 + o, MS_W(c, 0x88));
    if (MS_EW(e, 0x30 + o) == 0 && (b = MS_W(c, 0xE8)) != 0 && b != MS_W(c, 0x58)) ms_rec_alloc(e, 0x30 + o, 0x3C + o, b);
    if (MS_EW(e, 0x40 + o) == 0) ms_rec_alloc(e, 0x40 + o, 0x4C + o, MS_W(c, 0x168));
}

s32 fn_80057A0C(void) {
    u8* g = lbl_802261D8;
    u8* w = lbl_80228A28;
    u32 e = GADDR(w) + 0x34, a = MS_W(w, 0x30);
    u8* c0 = MS_A(MS_W(g, 0x2220));
    u8* c1 = MS_A(MS_W(g, 0x2224));
    u32 x = MS_W(MS_A(a), 0x3C);
    s32 k;

    for (k = 0; k < 5; k++, e += 0xD0) {
        MS_H(MS_A(e), 0x4) = -1;
        ms_rec_alloc_chr(e, c0, 0);
        ms_rec_alloc_chr(e, c1, 0x50);
        if (x == 0) continue;
        if (MS_EW(e, 0xA8) == 0) ms_rec_alloc(e, 0xA8, 0xAC, MS_W(MS_A(MS_W(MS_A(x), 0xC)), 0x1C));
        if (MS_EW(e, 0xB0) == 0) {
            MS_EW(e, 0xB8) = MS_W(MS_A(x), 0x38) << 4;
            MS_EW(e, 0xB0) = GADDR(M_Alloc_Full(lbl_80222BA8, MS_EW(e, 0xB8)));
        }
        if (MS_EW(e, 0xB4) == 0) {
            MS_EW(e, 0xBC) = MS_W(MS_A(x), 0x40) * 0x34;
            MS_EW(e, 0xB4) = GADDR(M_Alloc_Full(lbl_80222BA8, MS_EW(e, 0xBC)));
        }
        if (MS_EW(e, 0xC0) == 0) ms_rec_alloc(e, 0xC0, 0xC8, MS_W(MS_A(x), 0x48));
        if (MS_EW(e, 0xC4) == 0) ms_rec_alloc(e, 0xC4, 0xCC, MS_W(MS_A(x), 0x4C));
    }
    return 0;
}

/* guarda el personaje c en la ranura e, todas las formas */
static void ms_rec_save_chr(u32 e, u8* c, u32 o) {
    u32 b;

    ms_cpy(memcpy_dupe1, MS_EW(e, 0x8 + o), MS_W(MS_A(MS_W(c, 0x38)), 0x1C), MS_EW(e, 0xC + o));
    ms_cpy(memcpy_dupe1, MS_EW(e, 0x10 + o), MS_W(c, 0x50), MS_EW(e, 0x1C + o));
    ms_cpy(memcpy_dupe1, MS_EW(e, 0x14 + o), MS_W(c, 0x80), MS_EW(e, 0x20 + o));
    if ((b = MS_W(c, 0xE0)) != 0 && b != MS_W(c, 0x50)) ms_cpy(memcpy_dupe1, MS_EW(e, 0x18 + o), b, MS_EW(e, 0x24 + o));
    ms_cpy(memcpy_dupe1, MS_EW(e, 0x28 + o), MS_W(c, 0x58), MS_EW(e, 0x34 + o));
    ms_cpy(memcpy_dupe1, MS_EW(e, 0x2C + o), MS_W(c, 0x88), MS_EW(e, 0x38 + o));
    if ((b = MS_W(c, 0xE8)) != 0 && b != MS_W(c, 0x58)) ms_cpy(memcpy_dupe1, MS_EW(e, 0x30 + o), b, MS_EW(e, 0x3C + o));
    ms_cpy(memcpy_dupe1, MS_EW(e, 0x40 + o), MS_W(c, 0x168), MS_EW(e, 0x4C + o));
}

void fn_800581D8(s32 slot, s32 frame, s32 r5, s32 mark) {
    u8* g = lbl_802261D8;
    u8* w = lbl_80228A28;
    u32 e = GADDR(w) + 0x34 + (u32)slot * 0xD0;
    u32 a = MS_W(w, 0x30);
    u8* c0 = MS_A(MS_W(g, 0x2220));
    u32 x = MS_W(MS_A(a), 0x3C);
    u8* c1 = MS_A(MS_W(g, 0x2224));

    (void)r5;
    MS_EW(e, 0x0) = (u32)mark;
    MS_H(MS_A(e), 0x4) = (s16)frame;
    MS_H(MS_A(e), 0x6) = (s16)MS_W(MS_A(a), 0x14);
    ms_rec_save_chr(e, c0, 0);
    ms_rec_save_chr(e, c1, 0x50);
    if (x != 0) {
        ms_cpy(memcpy_dupe1, MS_EW(e, 0xA8), MS_W(MS_A(MS_W(MS_A(x), 0xC)), 0x1C), MS_EW(e, 0xAC));
        ms_cpy(memcpy_dupe1, MS_EW(e, 0xB0), MS_W(MS_A(x), 0x3C), MS_EW(e, 0xB8));
        ms_cpy(memcpy_dupe1, MS_EW(e, 0xB4), MS_W(MS_A(x), 0x44), MS_EW(e, 0xBC));
        ms_cpy(memcpy_dupe1, MS_EW(e, 0xC0), MS_W(MS_A(x), 0x48), MS_EW(e, 0xC8));
        ms_cpy(memcpy_dupe1, MS_EW(e, 0xC4), MS_W(MS_A(x), 0x4C), MS_EW(e, 0xCC));
    }
}

/* fn_80067C50 de los dos nodos +0x16C/+0x170 del personaje c (los que haya) */
static void ms_rec_nodes(u8* c, int mode) {
    if (MS_W(c, 0x16C) != 0) fn_80067C50(MS_A(MS_W(c, 0x16C)), mode);
    if (MS_W(c, 0x170) != 0) fn_80067C50(MS_A(MS_W(c, 0x170)), mode);
}

/* devuelve x desde la ranura e */
static void ms_rec_load_x(u32 e, u32 x) {
    if (x == 0) return;
    ms_cpy(memcpy_dupe1, MS_W(MS_A(MS_W(MS_A(x), 0xC)), 0x1C), MS_EW(e, 0xA8), MS_EW(e, 0xAC));
    ms_cpy(memcpy_dupe1, MS_W(MS_A(x), 0x3C), MS_EW(e, 0xB0), MS_EW(e, 0xB8));
    ms_cpy(memcpy_dupe1, MS_W(MS_A(x), 0x44), MS_EW(e, 0xB4), MS_EW(e, 0xBC));
    ms_cpy(memcpy_dupe1, MS_W(MS_A(x), 0x48), MS_EW(e, 0xC0), MS_EW(e, 0xC8));
    ms_cpy(memcpy_dupe1, MS_W(MS_A(x), 0x4C), MS_EW(e, 0xC4), MS_EW(e, 0xCC));
}

/* el final común de fn_80057F10 y fn_80058408: fn_80058A00, a+0x14 = +0x6 (a releído) y devuelve +0x4 */
static s32 ms_rec_end(u32 e, u8* c0, u8* c1, u32 x) {
    fn_80058A00(c0, c1, GP_RAW(void, x));
    MS_S(MS_A(MS_W(lbl_80228A28, 0x30)), 0x14) = MS_H(MS_A(e), 0x6);
    return MS_H(MS_A(e), 0x4);
}

/* devuelve el personaje c desde la ranura e, todas las formas */
static void ms_rec_load_chr(u32 e, u8* c, u32 o) {
    u32 b;

    ms_rec_nodes(c, 0);
    ms_cpy(memcpy_dupe1, MS_W(MS_A(MS_W(c, 0x38)), 0x1C), MS_EW(e, 0x8 + o), MS_EW(e, 0xC + o));
    ms_cpy(memcpy_dupe1, MS_W(c, 0x50), MS_EW(e, 0x10 + o), MS_EW(e, 0x1C + o));
    ms_cpy(memcpy_dupe1, MS_W(c, 0x80), MS_EW(e, 0x14 + o), MS_EW(e, 0x20 + o));
    if ((b = MS_W(c, 0xE0)) != 0 && b != MS_W(c, 0x50)) ms_cpy(memcpy_dupe1, b, MS_EW(e, 0x18 + o), MS_EW(e, 0x24 + o));
    ms_cpy(memcpy_dupe1, MS_W(c, 0x58), MS_EW(e, 0x28 + o), MS_EW(e, 0x34 + o));
    ms_cpy(memcpy_dupe1, MS_W(c, 0x88), MS_EW(e, 0x2C + o), MS_EW(e, 0x38 + o));
    if ((b = MS_W(c, 0xE8)) != 0 && b != MS_W(c, 0x58)) ms_cpy(memcpy_dupe1, b, MS_EW(e, 0x30 + o), MS_EW(e, 0x3C + o));
    ms_cpy(memcpy_dupe1, MS_W(c, 0x168), MS_EW(e, 0x40 + o), MS_EW(e, 0x4C + o));
    ms_rec_nodes(c, 1);
}

s32 fn_80057F10(s32 slot) {
    u8* g = lbl_802261D8;
    u8* w = lbl_80228A28;
    u32 e = GADDR(w) + 0x34 + (u32)slot * 0xD0;
    u8* c0 = MS_A(MS_W(g, 0x2220));
    u32 a = MS_W(w, 0x30);
    u8* c1 = MS_A(MS_W(g, 0x2224));
    u32 x = MS_W(MS_A(a), 0x3C);

    ms_rec_load_chr(e, c0, 0);
    ms_rec_load_chr(e, c1, 0x50);
    ms_rec_load_x(e, x);
    return ms_rec_end(e, c0, c1, x);
}

/* una copia de forma de fn_80058408: el búfer de la ranura e (propia) o de la 3 (s), con el tamaño de la ranura e */
static void ms_rec_form1(void* (*f)(void*, const void*, u32), u32 dst, u32 e, u32 s, int propia, u32 ob, u32 os) {
    ms_cpy(f, dst, MS_EW(propia ? e : s, ob), MS_EW(e, os));
}

/* devuelve el personaje c desde la ranura e: su forma actual de e y las demás de la ranura 3 */
static void ms_rec_load_form(u32 e, u8* c, u32 o) {
    u32 s = GADDR(lbl_80228A28) + 0x34 + 3 * 0xD0;
    u32 b;

    ms_rec_nodes(c, 0);
    ms_cpy(memcpy_dupe1, MS_W(MS_A(MS_W(c, 0x38)), 0x1C), MS_EW(e, 0x8 + o), MS_EW(e, 0xC + o));
    if ((MS_W(c, 0x24) & 0xF) == 0 || MS_W(c, 0x110) == MS_W(c, 0x50)) {
        int sinforma = (MS_W(c, 0x24) & 0xF) == 0;

        ms_rec_form1(memcpy_dupe3, MS_W(c, 0x50), e, s, 1, 0x10 + o, 0x1C + o);
        ms_rec_form1(memcpy_dupe2, MS_W(c, 0x58), e, s, 1, 0x28 + o, 0x34 + o);
        ms_rec_form1(memcpy_dupe3, MS_W(c, 0x80), e, s, 0, 0x14 + o, 0x20 + o);
        ms_rec_form1(memcpy_dupe2, MS_W(c, 0x88), e, s, 0, 0x2C + o, 0x38 + o);
        if (sinforma && (b = MS_W(c, 0xE0)) != 0 && MS_W(c, 0x50) != b) {
            ms_rec_form1(memcpy_dupe3, b, e, s, 0, 0x18 + o, 0x24 + o);
            ms_rec_form1(memcpy_dupe2, MS_W(c, 0xE8), e, s, 0, 0x30 + o, 0x3C + o);
        }
    } else {
        int f80 = MS_W(c, 0x110) == MS_W(c, 0x80);

        ms_rec_form1(memcpy_dupe3, MS_W(c, 0x50), e, s, 0, 0x10 + o, 0x1C + o);
        ms_rec_form1(memcpy_dupe2, MS_W(c, 0x58), e, s, 0, 0x28 + o, 0x34 + o);
        ms_rec_form1(memcpy_dupe3, MS_W(c, 0x80), e, s, f80, 0x14 + o, 0x20 + o);
        ms_rec_form1(memcpy_dupe2, MS_W(c, 0x88), e, s, f80, 0x2C + o, 0x38 + o);
        if (!f80) {
            ms_rec_form1(memcpy_dupe3, MS_W(c, 0xE0), e, s, 1, 0x18 + o, 0x24 + o);
            ms_rec_form1(memcpy_dupe2, MS_W(c, 0xE8), e, s, 1, 0x30 + o, 0x3C + o);
        } else if ((b = MS_W(c, 0xE0)) != 0 && MS_W(c, 0x50) != b) {
            ms_rec_form1(memcpy_dupe3, b, e, s, 0, 0x18 + o, 0x24 + o);
            ms_rec_form1(memcpy_dupe2, MS_W(c, 0xE8), e, s, 0, 0x30 + o, 0x3C + o);
        }
    }
    ms_cpy(memcpy_dupe1, MS_W(c, 0x168), MS_EW(e, 0x40 + o), MS_EW(e, 0x4C + o));
    ms_rec_nodes(c, 1);
}

s32 fn_80058408(s32 slot) {
    u8* g = lbl_802261D8;
    u8* w = lbl_80228A28;
    u32 e = GADDR(w) + 0x34 + (u32)slot * 0xD0;
    u8* c0 = MS_A(MS_W(g, 0x2220));
    u32 a = MS_W(w, 0x30);
    u8* c1 = MS_A(MS_W(g, 0x2224));
    u32 x = MS_W(MS_A(a), 0x3C);

    ms_rec_load_form(e, c0, 0);
    ms_rec_load_form(e, c1, 0x50);
    ms_rec_load_x(e, x);
    return ms_rec_end(e, c0, c1, x);
}

/* los cuatro modelos de forma del personaje c y su visibilidad */
static void ms_rec_models(u8* c) {
    if (MS_W(c, 0x50) != 0) fn_80065C18(MS_A(MS_W(c, 0x50)));
    if (MS_W(c, 0x80) != 0) fn_80065C18(MS_A(MS_W(c, 0x80)));
    if (MS_W(c, 0xB0) != 0) fn_80065C18(MS_A(MS_W(c, 0xB0)));
    if (MS_W(c, 0xE0) != 0) fn_80065C18(MS_A(MS_W(c, 0xE0)));
    fn_80054E84(c, 0);
}

void fn_80058A00(void* c0, void* c1, void* x) {
    u8* p = (u8*)x;
    s32 k;

    fn_800D04FC(-1);
    if (c0 != NULL) ms_rec_models((u8*)c0);
    if (c1 != NULL) ms_rec_models((u8*)c1);
    if (p != NULL) {
        if (MS_W(p, 0x10) != 0) {
            if (MS_W(MS_A(MS_W(p, 0x10)), 0x0) & 0x40) fn_80063DE4(MS_A(MS_W(p, 0x10)), ((gf32*)(p + 0xAC))->v);
            fn_80065C18(MS_A(MS_W(p, 0x10)));
        }
        for (k = 0x14; k <= 0x24; k += 4) {
            if (MS_W(p, k) != 0) fn_80065C18(MS_A(MS_W(p, k)));
        }
    }
    fn_800D04FC(0);
}

void fn_800575E8(void) {
    u8* w = lbl_80228A28;

    MS_W(w, 0x0) = 0;
    MS_S(w, 0xC) = fn_80057F10(4);
    PadFlushQueue(0);
}

/* el cuerpo común de fn_80057644 y fn_80057734 tras poner el estado 3 */
static void ms_rec_back(s32 v) {
    u8* w = lbl_80228A28;

    if (v < 0) {
        s32 r = fn_80058408(3);

        MS_S(w, 0xC) = r;
        if (r < 0) MS_W(w, 0xC) = 0x707;
    } else {
        s32 k = MS_S(w, 0x4);
        u32 n = (u32)v + 1, e;

        if ((s32)n > 0) {
            do {
                if (--k < 0) k = 2;
            } while (--n != 0);
        }
        for (e = GADDR(w) + 0x34 + (u32)k * 0xD0; k > 0 && MS_H(MS_A(e), 0x4) < 0; e -= 0xD0) k--;
        MS_S(w, 0xC) = fn_80058408(k) + 1;
        MS_S(MS_A(MS_W(w, 0x30)), 0x14) -= 1;
        if (MS_S(w, 0xC) < 0) MS_W(w, 0xC) = 0x707;
    }
    PadFlushQueue(0);
}

void fn_80057644(u32 v) {
    MS_W(lbl_80228A28, 0x0) = 3;
    ms_rec_back((s32)v);
}

void fn_80057734(u32 v) {
    u8* w = lbl_80228A28;

    MS_W(w, 0x0) = 3;
    fn_800581D8(4, MS_S(w, 0xC), 0, 0);
    ms_rec_back((s32)v);
}

void fn_80058F14(void) {
    u8* w = lbl_80228A28;
    unsigned long pool = GADDR(lbl_80222BA8);
    u32 e = GADDR(w) + 0x34;
    s32 k, j, i;

    MS_W(w, 0x0) = 0;
    for (k = 0; k < 5; k++, e += 0xD0) {
        static const u8 xo[5] = {0xA8, 0xB0, 0xB4, 0xC0, 0xC4};
        static const u8 co[4] = {0x8, 0x40, 0x44, 0x48};

        for (i = 0; i < 5; i++) {
            if (MS_EW(e, xo[i]) != 0) SLIB_M_Free__FUlPv(pool, MS_A(MS_EW(e, xo[i])));
        }
        for (j = 0; j < 2; j++) {
            u32 f = e + (u32)j * 0x50;

            for (i = 0; i < 4; i++) {
                if (MS_EW(f, co[i]) != 0) SLIB_M_Free__FUlPv(pool, MS_A(MS_EW(f, co[i])));
            }
            for (i = 0; i < 3; i++) {
                if (MS_EW(f, 0x10 + 4 * i) != 0) SLIB_M_Free__FUlPv(pool, MS_A(MS_EW(f, 0x10 + 4 * i)));
                if (MS_EW(f, 0x28 + 4 * i) != 0) SLIB_M_Free__FUlPv(pool, MS_A(MS_EW(f, 0x28 + 4 * i)));
            }
        }
    }
    SLIB_M_Free__FUlPv(pool, MS_A(MS_W(w, 0x444)));
    SLIB_M_Free__FUlPv(pool, MS_A(MS_W(w, 0x448)));
}
#undef MS_EW
#undef MS_W
#undef MS_S
#undef MS_H
#undef MS_A
#endif
