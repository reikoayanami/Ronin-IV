/* RKO (16/10/26 18:06) — T5.68: game/code_8005633c.c (0x8005633C-0x80057144, G4NJDA; el hueco entre chr_init.c y code_80057144.c; decomp propio desde el asm de GNT4). En el DOL, su asm original; en el port, C de lo que se alcanza. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void GLIB_DPrintf();
extern u8 jumptable_80209418[];
extern u8 jumptable_80209444[];
extern u8 jumptable_80209470[];
extern u8 jumptable_8020949C[];
extern u8 lbl_80200FE0[];
extern u8 lbl_80200FF8[];
extern u8 lbl_80209370[];
extern u8 lbl_80224B58[];
extern u8 lbl_802261D8[];
extern u8 lbl_80277090[4];
extern u8 lbl_80277094[4];
void fn_8005633C();
void fn_80056540();
void fn_80056558();
void fn_80056630();
void fn_80056858();
void fn_80056AC8();
void fn_80056D28();

asm void fn_8005633C() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    cmplwi r3, 0xa
    stw r0, 0x34(r1)
    stmw r22, 0x8(r1)
    bgt lbl_80056418
    lis r4, jumptable_80209418@ha
    slwi r0, r3, 2
    addi r3, r4, jumptable_80209418@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    addi r8, r3, 0x268
    b lbl_80056418
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    addi r8, r3, 0x3f8
    b lbl_80056418
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    addi r8, r3, 0x718
    b lbl_80056418
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    addi r8, r3, 0x588
    b lbl_80056418
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    addi r8, r3, 0x8a8
    b lbl_80056418
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    addi r8, r3, 0xa38
    b lbl_80056418
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    addi r8, r3, 0xbc8
    b lbl_80056418
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    addi r8, r3, 0xd58
    b lbl_80056418
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    addi r8, r3, 0xee8
    b lbl_80056418
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    addi r8, r3, 0x1078
    b lbl_80056418
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    addi r8, r3, 0x1208
lbl_80056418:
    lis r7, 0x8889
    lis r6, 0x91a3
    lis r5, lbl_80200FE0@ha
    lis r4, lbl_80209370@ha
    lis r3, lbl_80200FF8@ha
    mr r30, r8
    subi r31, r7, 0x7777
    subi r24, r6, 0x4c3b
    addi r25, r5, lbl_80200FE0@l
    addi r26, r4, lbl_80209370@l
    addi r27, r3, lbl_80200FF8@l
    li r29, 0x0
    b lbl_80056520
lbl_8005644C:
    lwz r7, 0x14(r30)
    mulhw r0, r31, r7
    add r3, r0, r7
    srawi r0, r3, 5
    srwi r4, r0, 31
    add r0, r0, r4
    mulli r0, r0, 0x3c
    subf r0, r0, r7
    mulli r0, r0, 0x64
    mulhw r4, r31, r0
    add r0, r4, r0
    srawi r4, r0, 5
    srawi r0, r3, 5
    srwi r3, r0, 31
    srwi r6, r4, 31
    add r5, r0, r3
    mulhw r3, r31, r5
    add r28, r4, r6
    mulhw r0, r24, r7
    add r3, r3, r5
    srawi r3, r3, 5
    add r0, r0, r7
    srwi r4, r3, 31
    srawi r0, r0, 11
    add r4, r3, r4
    srwi r3, r0, 31
    add r3, r0, r3
    mulli r0, r4, 0x3c
    cmpwi r3, 0x63
    mr r23, r3
    subf r22, r0, r5
    ble lbl_800564D8
    li r28, 0x63
    li r23, 0x63
    li r22, 0x3b
lbl_800564D8:
    lha r0, 0x20(r30)
    mr r3, r25
    mr r5, r30
    addi r4, r29, 0x1
    slwi r0, r0, 2
    lwzx r6, r26, r0
    crclr 6
    bl GLIB_DPrintf
    lwz r7, 0x18(r30)
    mr r3, r27
    lwz r8, 0x1c(r30)
    mr r4, r23
    mr r5, r22
    mr r6, r28
    crclr 6
    bl GLIB_DPrintf
    addi r30, r30, 0x28
    addi r29, r29, 0x1
lbl_80056520:
    lwz r0, lbl_80277094(r13)
    cmpw r29, r0
    blt lbl_8005644C
    lmw r22, 0x8(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_80056540() {
    nofralloc
    lwz r0, lbl_80277094(r13)
    mtctr r0
    cmpwi r0, 0x0
    blelr
lbl_80056550:
    bdnz lbl_80056550
    blr
}

asm void fn_80056558() {
    nofralloc
    cmplwi r4, 0xa
    bgt lbl_80056624
    lis r5, jumptable_80209444@ha
    slwi r0, r4, 2
    addi r4, r5, jumptable_80209444@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    lis r4, lbl_80224B58@ha
    addi r4, r4, lbl_80224B58@l
    addi r6, r4, 0x268
    b lbl_80056624
    lis r4, lbl_80224B58@ha
    addi r4, r4, lbl_80224B58@l
    addi r6, r4, 0x3f8
    b lbl_80056624
    lis r4, lbl_80224B58@ha
    addi r4, r4, lbl_80224B58@l
    addi r6, r4, 0x718
    b lbl_80056624
    lis r4, lbl_80224B58@ha
    addi r4, r4, lbl_80224B58@l
    addi r6, r4, 0x588
    b lbl_80056624
    lis r4, lbl_80224B58@ha
    addi r4, r4, lbl_80224B58@l
    addi r6, r4, 0x8a8
    b lbl_80056624
    lis r4, lbl_80224B58@ha
    addi r4, r4, lbl_80224B58@l
    addi r6, r4, 0xa38
    b lbl_80056624
    lis r4, lbl_80224B58@ha
    addi r4, r4, lbl_80224B58@l
    addi r6, r4, 0xbc8
    b lbl_80056624
    lis r4, lbl_80224B58@ha
    addi r4, r4, lbl_80224B58@l
    addi r6, r4, 0xd58
    b lbl_80056624
    lis r4, lbl_80224B58@ha
    addi r4, r4, lbl_80224B58@l
    addi r6, r4, 0xee8
    b lbl_80056624
    lis r4, lbl_80224B58@ha
    addi r4, r4, lbl_80224B58@l
    addi r6, r4, 0x1078
    b lbl_80056624
    lis r4, lbl_80224B58@ha
    addi r4, r4, lbl_80224B58@l
    addi r6, r4, 0x1208
lbl_80056624:
    mulli r0, r3, 0x28
    add r3, r6, r0
    blr
}

asm void fn_80056630() {
    nofralloc
    cmpwi r6, 0x9
    lis r7, lbl_802261D8@ha
    addi r8, r7, lbl_802261D8@l
    beq lbl_8005666C
    bge lbl_80056650
    cmpwi r6, 0x8
    bge lbl_8005665C
    blr
lbl_80056650:
    cmpwi r6, 0xb
    bgelr
    b lbl_8005667C
lbl_8005665C:
    lis r6, lbl_80224B58@ha
    addi r6, r6, lbl_80224B58@l
    addi r10, r6, 0xee8
    b lbl_80056690
lbl_8005666C:
    lis r6, lbl_80224B58@ha
    addi r6, r6, lbl_80224B58@l
    addi r10, r6, 0x1078
    b lbl_80056690
lbl_8005667C:
    lis r6, lbl_80224B58@ha
    addi r6, r6, lbl_80224B58@l
    addi r10, r6, 0x1208
    b lbl_80056690
    blr
lbl_80056690:
    lwz r0, lbl_80277094(r13)
    mulli r6, r3, 0x28
    lwz r7, lbl_80277090(r13)
    add r9, r0, r7
    cmpw r3, r9
    add r6, r10, r6
    bgelr
    cmpw r3, r7
    opword 0x40800008 /* bge +8: MWCC lo juntaría con el blr */
    blr
lbl_800566B8:
    subi r7, r9, 0x2
    mulli r0, r7, 0x28
    cmpw r7, r3
    addi r7, r7, 0x1
    add r9, r10, r0
    subf r7, r3, r7
    blt lbl_800567EC
    srwi. r0, r7, 1
    mtctr r0
    beq lbl_80056790
lbl_800566E0:
    lwz r3, 0x0(r9)
    lwz r0, 0x4(r9)
    stw r3, 0x28(r9)
    stw r0, 0x2c(r9)
    lwz r3, 0x8(r9)
    lwz r0, 0xc(r9)
    stw r3, 0x30(r9)
    stw r0, 0x34(r9)
    lwz r3, 0x10(r9)
    lwz r0, 0x14(r9)
    stw r3, 0x38(r9)
    stw r0, 0x3c(r9)
    lwz r3, 0x18(r9)
    lwz r0, 0x1c(r9)
    stw r3, 0x40(r9)
    stw r0, 0x44(r9)
    lwz r3, 0x20(r9)
    lwz r0, 0x24(r9)
    stw r3, 0x48(r9)
    stw r0, 0x4c(r9)
    lwz r3, -0x28(r9)
    lwz r0, -0x24(r9)
    stw r3, 0x0(r9)
    stw r0, 0x4(r9)
    lwz r3, -0x20(r9)
    lwz r0, -0x1c(r9)
    stw r3, 0x8(r9)
    stw r0, 0xc(r9)
    lwz r3, -0x18(r9)
    lwz r0, -0x14(r9)
    stw r3, 0x10(r9)
    stw r0, 0x14(r9)
    lwz r3, -0x10(r9)
    lwz r0, -0xc(r9)
    stw r3, 0x18(r9)
    stw r0, 0x1c(r9)
    lwz r3, -0x8(r9)
    lwz r0, -0x4(r9)
    stw r3, 0x20(r9)
    stw r0, 0x24(r9)
    subi r9, r9, 0x50
    bdnz lbl_800566E0
    andi. r7, r7, 0x1
    beq lbl_800567EC
lbl_80056790:
    mtctr r7
lbl_80056794:
    lwz r3, 0x0(r9)
    lwz r0, 0x4(r9)
    stw r3, 0x28(r9)
    stw r0, 0x2c(r9)
    lwz r3, 0x8(r9)
    lwz r0, 0xc(r9)
    stw r3, 0x30(r9)
    stw r0, 0x34(r9)
    lwz r3, 0x10(r9)
    lwz r0, 0x14(r9)
    stw r3, 0x38(r9)
    stw r0, 0x3c(r9)
    lwz r3, 0x18(r9)
    lwz r0, 0x1c(r9)
    stw r3, 0x40(r9)
    stw r0, 0x44(r9)
    lwz r3, 0x20(r9)
    lwz r0, 0x24(r9)
    stw r3, 0x48(r9)
    stw r0, 0x4c(r9)
    subi r9, r9, 0x28
    bdnz lbl_80056794
lbl_800567EC:
    lbz r3, 0x0(r5)
    lwz r0, 0x14(r8)
    stb r3, 0x0(r6)
    lbz r3, 0x1(r5)
    stb r3, 0x1(r6)
    lbz r3, 0x2(r5)
    stb r3, 0x2(r6)
    lbz r3, 0x3(r5)
    stb r3, 0x3(r6)
    lbz r3, 0x4(r5)
    stb r3, 0x4(r6)
    lwz r3, 0x98(r4)
    sth r3, 0x20(r6)
    lwz r3, 0x9c(r4)
    sth r3, 0x22(r6)
    lwz r3, 0xa0(r4)
    sth r3, 0x24(r6)
    lwz r3, 0x30(r4)
    stw r3, 0x10(r6)
    sth r0, 0x26(r6)
    lwz r0, 0x84(r4)
    stw r0, 0x14(r6)
    lwz r0, 0x54(r4)
    stw r0, 0x18(r6)
    lwz r0, 0x64(r4)
    stw r0, 0x1c(r6)
    blr
}

asm void fn_80056858() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r8, 0x7
    lis r9, lbl_802261D8@ha
    stw r0, 0x14(r1)
    addi r9, r9, lbl_802261D8@l
    beq lbl_800568A8
    bge lbl_8005688C
    cmpwi r8, 0x6
    bge lbl_80056898
    cmpwi r8, 0x0
    bge lbl_800568B8
    b lbl_80056AB8
lbl_8005688C:
    cmpwi r8, 0xb
    bge lbl_80056AB8
    b lbl_800568B8
lbl_80056898:
    lis r8, lbl_80224B58@ha
    addi r8, r8, lbl_80224B58@l
    addi r12, r8, 0xbc8
    b lbl_800568CC
lbl_800568A8:
    lis r8, lbl_80224B58@ha
    addi r8, r8, lbl_80224B58@l
    addi r12, r8, 0xd58
    b lbl_800568CC
lbl_800568B8:
    mr r5, r6
    mr r6, r8
    bl fn_80056AC8
    b lbl_80056AB8
    b lbl_80056AB8
lbl_800568CC:
    lwz r0, lbl_80277094(r13)
    mulli r8, r3, 0x28
    lwz r10, lbl_80277090(r13)
    add r11, r0, r10
    cmpw r3, r11
    add r8, r12, r8
    bge lbl_80056AB8
    cmpw r3, r10
    bge lbl_800568F4
    b lbl_80056AB8
lbl_800568F4:
    subi r10, r11, 0x2
    mulli r0, r10, 0x28
    cmpw r10, r3
    addi r10, r10, 0x1
    add r11, r12, r0
    subf r10, r3, r10
    blt lbl_80056A28
    srwi. r0, r10, 1
    mtctr r0
    beq lbl_800569CC
lbl_8005691C:
    lwz r3, 0x0(r11)
    lwz r0, 0x4(r11)
    stw r3, 0x28(r11)
    stw r0, 0x2c(r11)
    lwz r3, 0x8(r11)
    lwz r0, 0xc(r11)
    stw r3, 0x30(r11)
    stw r0, 0x34(r11)
    lwz r3, 0x10(r11)
    lwz r0, 0x14(r11)
    stw r3, 0x38(r11)
    stw r0, 0x3c(r11)
    lwz r3, 0x18(r11)
    lwz r0, 0x1c(r11)
    stw r3, 0x40(r11)
    stw r0, 0x44(r11)
    lwz r3, 0x20(r11)
    lwz r0, 0x24(r11)
    stw r3, 0x48(r11)
    stw r0, 0x4c(r11)
    lwz r3, -0x28(r11)
    lwz r0, -0x24(r11)
    stw r3, 0x0(r11)
    stw r0, 0x4(r11)
    lwz r3, -0x20(r11)
    lwz r0, -0x1c(r11)
    stw r3, 0x8(r11)
    stw r0, 0xc(r11)
    lwz r3, -0x18(r11)
    lwz r0, -0x14(r11)
    stw r3, 0x10(r11)
    stw r0, 0x14(r11)
    lwz r3, -0x10(r11)
    lwz r0, -0xc(r11)
    stw r3, 0x18(r11)
    stw r0, 0x1c(r11)
    lwz r3, -0x8(r11)
    lwz r0, -0x4(r11)
    stw r3, 0x20(r11)
    stw r0, 0x24(r11)
    subi r11, r11, 0x50
    bdnz lbl_8005691C
    andi. r10, r10, 0x1
    beq lbl_80056A28
lbl_800569CC:
    mtctr r10
lbl_800569D0:
    lwz r3, 0x0(r11)
    lwz r0, 0x4(r11)
    stw r3, 0x28(r11)
    stw r0, 0x2c(r11)
    lwz r3, 0x8(r11)
    lwz r0, 0xc(r11)
    stw r3, 0x30(r11)
    stw r0, 0x34(r11)
    lwz r3, 0x10(r11)
    lwz r0, 0x14(r11)
    stw r3, 0x38(r11)
    stw r0, 0x3c(r11)
    lwz r3, 0x18(r11)
    lwz r0, 0x1c(r11)
    stw r3, 0x40(r11)
    stw r0, 0x44(r11)
    lwz r3, 0x20(r11)
    lwz r0, 0x24(r11)
    stw r3, 0x48(r11)
    stw r0, 0x4c(r11)
    subi r11, r11, 0x28
    bdnz lbl_800569D0
lbl_80056A28:
    lbz r3, 0x0(r6)
    lwz r0, 0x14(r9)
    stb r3, 0x0(r8)
    lbz r3, 0x1(r6)
    stb r3, 0x1(r8)
    lbz r3, 0x2(r6)
    stb r3, 0x2(r8)
    lbz r3, 0x3(r6)
    stb r3, 0x3(r8)
    lbz r3, 0x4(r6)
    stb r3, 0x4(r8)
    lbz r3, 0x0(r7)
    stb r3, 0x5(r8)
    lbz r3, 0x1(r7)
    stb r3, 0x6(r8)
    lbz r3, 0x2(r7)
    stb r3, 0x7(r8)
    lbz r3, 0x3(r7)
    stb r3, 0x8(r8)
    lbz r3, 0x4(r7)
    stb r3, 0x9(r8)
    lha r3, 0xa(r4)
    sth r3, 0x20(r8)
    lha r3, 0xa(r5)
    sth r3, 0x22(r8)
    lwz r6, 0x30(r4)
    lwz r3, 0x30(r5)
    add r3, r6, r3
    stw r3, 0x10(r8)
    sth r0, 0x26(r8)
    lwz r0, 0x84(r4)
    stw r0, 0x14(r8)
    lwz r0, 0x54(r4)
    stw r0, 0x18(r8)
    lwz r0, 0x64(r4)
    stw r0, 0x1c(r8)
lbl_80056AB8:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80056AC8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r6, 0xa
    lis r7, lbl_802261D8@ha
    stw r0, 0x14(r1)
    addi r7, r7, lbl_802261D8@l
    bgt lbl_80056B64
    lis r8, jumptable_80209470@ha
    slwi r0, r6, 2
    addi r8, r8, jumptable_80209470@l
    lwzx r0, r8, r0
    mtctr r0
    bctr
    lis r6, lbl_80224B58@ha
    addi r6, r6, lbl_80224B58@l
    addi r10, r6, 0x268
    b lbl_80056B64
    lis r6, lbl_80224B58@ha
    addi r6, r6, lbl_80224B58@l
    addi r10, r6, 0x3f8
    b lbl_80056B64
    lis r6, lbl_80224B58@ha
    addi r6, r6, lbl_80224B58@l
    addi r10, r6, 0x718
    b lbl_80056B64
    lis r6, lbl_80224B58@ha
    addi r6, r6, lbl_80224B58@l
    addi r10, r6, 0x588
    b lbl_80056B64
    lis r6, lbl_80224B58@ha
    addi r6, r6, lbl_80224B58@l
    addi r10, r6, 0x8a8
    b lbl_80056B64
    lis r6, lbl_80224B58@ha
    addi r6, r6, lbl_80224B58@l
    addi r10, r6, 0xa38
    b lbl_80056B64
    bl fn_80056630
    b lbl_80056D18
lbl_80056B64:
    lwz r0, lbl_80277094(r13)
    mulli r6, r3, 0x28
    lwz r8, lbl_80277090(r13)
    add r9, r0, r8
    cmpw r3, r9
    add r6, r10, r6
    bge lbl_80056D18
    cmpw r3, r8
    bge lbl_80056B8C
    b lbl_80056D18
lbl_80056B8C:
    subi r8, r9, 0x2
    mulli r0, r8, 0x28
    cmpw r8, r3
    addi r8, r8, 0x1
    add r9, r10, r0
    subf r8, r3, r8
    blt lbl_80056CC0
    srwi. r0, r8, 1
    mtctr r0
    beq lbl_80056C64
lbl_80056BB4:
    lwz r3, 0x0(r9)
    lwz r0, 0x4(r9)
    stw r3, 0x28(r9)
    stw r0, 0x2c(r9)
    lwz r3, 0x8(r9)
    lwz r0, 0xc(r9)
    stw r3, 0x30(r9)
    stw r0, 0x34(r9)
    lwz r3, 0x10(r9)
    lwz r0, 0x14(r9)
    stw r3, 0x38(r9)
    stw r0, 0x3c(r9)
    lwz r3, 0x18(r9)
    lwz r0, 0x1c(r9)
    stw r3, 0x40(r9)
    stw r0, 0x44(r9)
    lwz r3, 0x20(r9)
    lwz r0, 0x24(r9)
    stw r3, 0x48(r9)
    stw r0, 0x4c(r9)
    lwz r3, -0x28(r9)
    lwz r0, -0x24(r9)
    stw r3, 0x0(r9)
    stw r0, 0x4(r9)
    lwz r3, -0x20(r9)
    lwz r0, -0x1c(r9)
    stw r3, 0x8(r9)
    stw r0, 0xc(r9)
    lwz r3, -0x18(r9)
    lwz r0, -0x14(r9)
    stw r3, 0x10(r9)
    stw r0, 0x14(r9)
    lwz r3, -0x10(r9)
    lwz r0, -0xc(r9)
    stw r3, 0x18(r9)
    stw r0, 0x1c(r9)
    lwz r3, -0x8(r9)
    lwz r0, -0x4(r9)
    stw r3, 0x20(r9)
    stw r0, 0x24(r9)
    subi r9, r9, 0x50
    bdnz lbl_80056BB4
    andi. r8, r8, 0x1
    beq lbl_80056CC0
lbl_80056C64:
    mtctr r8
lbl_80056C68:
    lwz r3, 0x0(r9)
    lwz r0, 0x4(r9)
    stw r3, 0x28(r9)
    stw r0, 0x2c(r9)
    lwz r3, 0x8(r9)
    lwz r0, 0xc(r9)
    stw r3, 0x30(r9)
    stw r0, 0x34(r9)
    lwz r3, 0x10(r9)
    lwz r0, 0x14(r9)
    stw r3, 0x38(r9)
    stw r0, 0x3c(r9)
    lwz r3, 0x18(r9)
    lwz r0, 0x1c(r9)
    stw r3, 0x40(r9)
    stw r0, 0x44(r9)
    lwz r3, 0x20(r9)
    lwz r0, 0x24(r9)
    stw r3, 0x48(r9)
    stw r0, 0x4c(r9)
    subi r9, r9, 0x28
    bdnz lbl_80056C68
lbl_80056CC0:
    lbz r3, 0x0(r5)
    lwz r0, 0x14(r7)
    stb r3, 0x0(r6)
    lbz r3, 0x1(r5)
    stb r3, 0x1(r6)
    lbz r3, 0x2(r5)
    stb r3, 0x2(r6)
    lbz r3, 0x3(r5)
    stb r3, 0x3(r6)
    lbz r3, 0x4(r5)
    stb r3, 0x4(r6)
    lha r3, 0xa(r4)
    sth r3, 0x20(r6)
    lwz r3, 0x30(r4)
    stw r3, 0x10(r6)
    sth r0, 0x26(r6)
    lwz r0, 0x84(r4)
    stw r0, 0x14(r6)
    lwz r0, 0x54(r4)
    stw r0, 0x18(r6)
    lwz r0, 0x64(r4)
    stw r0, 0x1c(r6)
lbl_80056D18:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80056D28() {
    nofralloc
    cmplwi r4, 0xa
    bgt lbl_8005713C
    lis r5, jumptable_8020949C@ha
    slwi r0, r4, 2
    addi r4, r5, jumptable_8020949C@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    lwz r7, lbl_80277090(r13)
    lis r4, lbl_80224B58@ha
    lwz r0, lbl_80277094(r13)
    addi r5, r4, lbl_80224B58@l
    mulli r4, r7, 0x28
    add r6, r0, r7
    subf r0, r7, r6
    add r5, r5, r4
    mtctr r0
    cmpw r7, r6
    addi r5, r5, 0x268
    bge lbl_8005713C
lbl_80056D78:
    lwz r4, 0x84(r3)
    lwz r0, 0x14(r5)
    cmplw r4, r0
    bgt lbl_80056D90
    mr r3, r7
    blr
lbl_80056D90:
    addi r5, r5, 0x28
    addi r7, r7, 0x1
    bdnz lbl_80056D78
    b lbl_8005713C
    lwz r7, lbl_80277090(r13)
    lis r4, lbl_80224B58@ha
    lwz r0, lbl_80277094(r13)
    addi r5, r4, lbl_80224B58@l
    mulli r4, r7, 0x28
    add r6, r0, r7
    subf r0, r7, r6
    add r5, r5, r4
    mtctr r0
    cmpw r7, r6
    addi r5, r5, 0x3f8
    bge lbl_8005713C
lbl_80056DD0:
    lwz r4, 0x54(r3)
    lwz r0, 0x18(r5)
    cmpw r4, r0
    blt lbl_80056DE8
    mr r3, r7
    blr
lbl_80056DE8:
    addi r5, r5, 0x28
    addi r7, r7, 0x1
    bdnz lbl_80056DD0
    b lbl_8005713C
    lwz r7, lbl_80277090(r13)
    lis r4, lbl_80224B58@ha
    lwz r0, lbl_80277094(r13)
    addi r5, r4, lbl_80224B58@l
    mulli r4, r7, 0x28
    add r6, r0, r7
    subf r0, r7, r6
    add r5, r5, r4
    mtctr r0
    cmpw r7, r6
    addi r5, r5, 0x718
    bge lbl_8005713C
lbl_80056E28:
    lwz r4, 0x64(r3)
    lwz r0, 0x1c(r5)
    cmpw r4, r0
    blt lbl_80056E40
    mr r3, r7
    blr
lbl_80056E40:
    addi r5, r5, 0x28
    addi r7, r7, 0x1
    bdnz lbl_80056E28
    b lbl_8005713C
    lwz r7, lbl_80277090(r13)
    lis r4, lbl_80224B58@ha
    lwz r0, lbl_80277094(r13)
    addi r5, r4, lbl_80224B58@l
    mulli r4, r7, 0x28
    add r6, r0, r7
    subf r0, r7, r6
    add r5, r5, r4
    mtctr r0
    cmpw r7, r6
    addi r5, r5, 0x588
    bge lbl_8005713C
lbl_80056E80:
    lwz r4, 0x84(r3)
    lwz r0, 0x14(r5)
    cmplw r4, r0
    bgt lbl_80056E98
    mr r3, r7
    blr
lbl_80056E98:
    addi r5, r5, 0x28
    addi r7, r7, 0x1
    bdnz lbl_80056E80
    b lbl_8005713C
    lwz r7, lbl_80277090(r13)
    lis r4, lbl_80224B58@ha
    lwz r0, lbl_80277094(r13)
    addi r5, r4, lbl_80224B58@l
    mulli r4, r7, 0x28
    add r6, r0, r7
    subf r0, r7, r6
    add r5, r5, r4
    mtctr r0
    cmpw r7, r6
    addi r5, r5, 0x8a8
    bge lbl_8005713C
lbl_80056ED8:
    lwz r4, 0x30(r3)
    lwz r0, 0x10(r5)
    cmplw r4, r0
    blt lbl_80056EF0
    mr r3, r7
    blr
lbl_80056EF0:
    addi r5, r5, 0x28
    addi r7, r7, 0x1
    bdnz lbl_80056ED8
    b lbl_8005713C
    lwz r7, lbl_80277090(r13)
    lis r4, lbl_80224B58@ha
    lwz r0, lbl_80277094(r13)
    addi r5, r4, lbl_80224B58@l
    mulli r4, r7, 0x28
    add r6, r0, r7
    subf r0, r7, r6
    add r5, r5, r4
    mtctr r0
    cmpw r7, r6
    addi r5, r5, 0xa38
    bge lbl_8005713C
lbl_80056F30:
    lwz r4, 0x64(r3)
    lwz r0, 0x1c(r5)
    cmpw r4, r0
    blt lbl_80056F48
    mr r3, r7
    blr
lbl_80056F48:
    addi r5, r5, 0x28
    addi r7, r7, 0x1
    bdnz lbl_80056F30
    b lbl_8005713C
    lwz r7, lbl_80277090(r13)
    lis r4, lbl_80224B58@ha
    lwz r0, lbl_80277094(r13)
    addi r5, r4, lbl_80224B58@l
    mulli r4, r7, 0x28
    add r6, r0, r7
    subf r0, r7, r6
    add r5, r5, r4
    mtctr r0
    cmpw r7, r6
    addi r5, r5, 0xbc8
    bge lbl_8005713C
lbl_80056F88:
    lwz r4, 0x64(r3)
    lwz r0, 0x1c(r5)
    cmpw r4, r0
    blt lbl_80056FA0
    mr r3, r7
    blr
lbl_80056FA0:
    addi r5, r5, 0x28
    addi r7, r7, 0x1
    bdnz lbl_80056F88
    b lbl_8005713C
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lha r0, 0x152(r3)
    cmpwi r0, 0x0
    beq lbl_80056FC8
    addi r8, r3, 0x14c
lbl_80056FC8:
    lha r0, 0x40e(r3)
    cmpwi r0, 0x0
    beq lbl_80056FE0
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    addi r9, r3, 0x408
lbl_80056FE0:
    lwz r3, lbl_80277090(r13)
    lis r4, lbl_80224B58@ha
    lwz r0, lbl_80277094(r13)
    addi r7, r4, lbl_80224B58@l
    mulli r6, r3, 0x28
    lwz r5, 0x30(r8)
    add r8, r0, r3
    lwz r4, 0x30(r9)
    subf r0, r3, r8
    add r4, r5, r4
    add r6, r7, r6
    mtctr r0
    cmpw r3, r8
    addi r6, r6, 0xd58
    bge lbl_8005713C
lbl_8005701C:
    lwz r0, 0x10(r6)
    cmplw r4, r0
    bgelr
    addi r6, r6, 0x28
    addi r3, r3, 0x1
    bdnz lbl_8005701C
    b lbl_8005713C
    lwz r7, lbl_80277090(r13)
    lis r4, lbl_80224B58@ha
    lwz r0, lbl_80277094(r13)
    addi r5, r4, lbl_80224B58@l
    mulli r4, r7, 0x28
    add r6, r0, r7
    subf r0, r7, r6
    add r5, r5, r4
    mtctr r0
    cmpw r7, r6
    addi r5, r5, 0xee8
    bge lbl_8005713C
lbl_80057068:
    lwz r4, 0x64(r3)
    lwz r0, 0x1c(r5)
    cmpw r4, r0
    blt lbl_80057080
    mr r3, r7
    blr
lbl_80057080:
    addi r5, r5, 0x28
    addi r7, r7, 0x1
    bdnz lbl_80057068
    b lbl_8005713C
    lwz r7, lbl_80277090(r13)
    lis r4, lbl_80224B58@ha
    lwz r0, lbl_80277094(r13)
    addi r5, r4, lbl_80224B58@l
    mulli r4, r7, 0x28
    add r6, r0, r7
    subf r0, r7, r6
    add r5, r5, r4
    mtctr r0
    cmpw r7, r6
    addi r5, r5, 0x1078
    bge lbl_8005713C
lbl_800570C0:
    lwz r4, 0x30(r3)
    lwz r0, 0x10(r5)
    cmplw r4, r0
    blt lbl_800570D8
    mr r3, r7
    blr
lbl_800570D8:
    addi r5, r5, 0x28
    addi r7, r7, 0x1
    bdnz lbl_800570C0
    b lbl_8005713C
    lwz r7, lbl_80277090(r13)
    lis r4, lbl_80224B58@ha
    lwz r0, lbl_80277094(r13)
    addi r5, r4, lbl_80224B58@l
    mulli r4, r7, 0x28
    add r6, r0, r7
    subf r0, r7, r6
    add r5, r5, r4
    mtctr r0
    cmpw r7, r6
    addi r5, r5, 0x1208
    bge lbl_8005713C
lbl_80057118:
    lwz r4, 0x84(r3)
    lwz r0, 0x14(r5)
    cmplw r4, r0
    bgt lbl_80057130
    mr r3, r7
    blr
lbl_80057130:
    addi r5, r5, 0x28
    addi r7, r7, 0x1
    bdnz lbl_80057118
lbl_8005713C:
    li r3, -0x1
    blr
}

#else
/* RKO (29/10/26 11:35) — T5.77 (P1): C del port de code_8005633c.c, escrito desde el asm: las tablas de récords de las
 * スコアアタック/タイムアタック/サバイバル y de la ランキング. La partida guardada lbl_80224B58 tiene 11 tablas de entradas de 0x28 B
 * (desplazamientos en ms_rk_off: 0 0x268, 1 0x3F8, 2 0x718, 3 0x588, 4 0x8A8, 5 0xA38, 6 0xBC8, 7 0xD58 —la de dos
 * jugadores—, 8 0xEE8, 9 0x1078, 10 0x1208); cada tabla usa las entradas [lbl_80277090, lbl_80277090 + lbl_80277094).
 * Entrada: +0x0 nombre (5 B; en la 7, +0x5 el del segundo), +0x10 puntos, +0x14 tiempo (frames), +0x18 victorias, +0x1C
 * otra cuenta, +0x20 personaje (s16; en la 7, +0x22 el del segundo; en las 8-10, +0x20/+0x22/+0x24 los tres del equipo),
 * +0x26 modo (GameCfg +0x14). Del jugador (entrada de 0x2BC B de GameCfg): +0xA personaje, +0x30 puntos, +0x84 tiempo,
 * +0x54 y +0x64 las cuentas, +0x98/+0x9C/+0xA0 el equipo.
 * - fn_80056540 (61/20): una espera activa de lbl_80277094 vueltas (mtctr/bdnz): no escribe nada.
 * - fn_80056558(i, t): la dirección de la entrada i de la tabla t (sin comprobar ventana, como el asm). Con t > 10 el asm
 *   usa el r6 del llamador sin iniciar: aquí 0 (la entrada i desde la dirección 0).
 * - fn_80056D28(pl, k) (61/1F; camera.c): el primer puesto i de la tabla k en el que entra el jugador pl (0, 3 y 10: tiempo
 *   +0x84 ≤ el de la entrada, sin signo; 4 y 9: puntos +0x30 ≥, sin signo; 1: +0x54 ≥, con signo; 2, 5, 6 y 8: +0x64 ≥,
 *   con signo; 7: la suma de los puntos de los dos jugadores, +0x14C y +0x408 de GameCfg, ≥ +0x10, sin signo), o -1. En
 *   la 7, el asm toma cada jugador solo si su +0x152/+0x40E no es 0 y, si no, el r8/r9 del llamador sin iniciar: aquí se
 *   toma el jugador siempre.
 * - fn_80056AC8(pos, pl, nombre, t) (61/1E), fn_80056630 (las tablas de equipo 8-10) y fn_80056858(pos, p1, p2, n1, n2, t)
 *   (61/25; la 6 y la 7 de dos jugadores; las demás pasan a fn_80056AC8 con p1 y n1): si pos está en el rango usado,
 *   bajan una posición las entradas pos..n−2 (la última se pierde) y escriben la entrada pos. En fn_80056AC8, las tablas 6
 *   y 7 y las de fuera de 0..10 usan el r10 del llamador sin iniciar: aquí no se hace nada.
 * - fn_8005633C(k): muerta (nadie la llama ni guarda su dirección): imprime con GLIB_DPrintf la tabla k entera (desde la
 *   entrada 0) con el tiempo en minutos, segundos y centésimas (99'59"99 como mucho). Con k > 10, el r8 del llamador sin
 *   iniciar: aquí nada. */
extern u8 lbl_80224B58[];          /* partida guardada: tablas de récords */
extern u8 lbl_802261D8[];          /* GameCfg */
extern u8 lbl_80209370[];          /* .data: nombre de cada personaje (punteros) */
extern u8 lbl_80200FE0[];          /* "No%02d name%s chr%s " */
extern u8 lbl_80200FF8[];          /* "time%02u'%02u\"%02u win%d" */
extern gs32 lbl_80277090;          /* .sbss: primera entrada usada de las tablas */
extern gs32 lbl_80277094;          /* .sbss: número de entradas */
void GLIB_DPrintf(char* fmt, ...);
void fn_8005633C(s32 k);
void fn_80056540(void);
u8* fn_80056558(s32 i, s32 t);
void fn_80056630(s32 pos, void* pl, const u8* name, s32 t);
void fn_80056858(s32 pos, void* p1, void* p2, const u8* n1, const u8* n2, s32 t);
void fn_80056AC8(s32 pos, void* pl, const u8* name, s32 t);
s32 fn_80056D28(void* pl, s32 k);

#define RK_W(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define RK_S(p, o) (((gs32*)((u8*)(p) + (o)))->v)
#define RK_H(p, o) (((gs16*)((u8*)(p) + (o)))->v)

static const u16 ms_rk_off[11] = {0x268, 0x3F8, 0x718, 0x588, 0x8A8, 0xA38, 0xBC8, 0xD58, 0xEE8, 0x1078, 0x1208};

void fn_8005633C(s32 k) {
    u32 e;
    s32 i;

    if ((u32)k > 10) return;
    e = GADDR(lbl_80224B58) + ms_rk_off[k];
    for (i = 0; i < lbl_80277094.v; i++, e += 0x28) {
        u8* p = DP(u8, e);
        s32 t = RK_S(p, 0x14);
        s32 s = t / 60;                     /* mulhw 0x88888889: división con signo */
        s32 cs = (t - s * 60) * 100 / 60;
        s32 mn = t / 3600;
        s32 sc = s - s / 60 * 60;

        if (mn > 99) {
            cs = 99;
            mn = 99;
            sc = 59;
        }
        GLIB_DPrintf((char*)lbl_80200FE0, i + 1, (char*)p,
                     GP_RAW(char, RK_W(DP(u8, GADDR(lbl_80209370) + ((u32)RK_H(p, 0x20) << 2)), 0)));
        GLIB_DPrintf((char*)lbl_80200FF8, mn, sc, cs, RK_S(p, 0x18), RK_S(p, 0x1C));
    }
}

void fn_80056540(void) {}

u8* fn_80056558(s32 i, s32 t) {
    u32 b = (u32)t <= 10 ? GADDR(lbl_80224B58) + ms_rk_off[t] : 0;

    return GP_RAW(u8, b + (u32)i * 0x28);
}

/* hace sitio en la entrada pos de la tabla que empieza en b: 0 si pos no está en [lbl_80277090, lbl_80277090 +
 * lbl_80277094); si no, baja una posición las entradas pos..n−2 (10 palabras cada una, desde el final) y devuelve 1 */
static int rk_hueco(u32 b, s32 pos) {
    s32 n = (s32)((u32)lbl_80277094.v + (u32)lbl_80277090.v), i;

    if (pos >= n) return 0;
    if (pos < lbl_80277090.v) return 0;
    for (i = (s32)((u32)n - 2); i >= pos; i--) {   /* subi en 32 bits */
        u8* s = DP(u8, b + (u32)i * 0x28);
        s32 k;

        for (k = 0; k < 0x28; k += 4) RK_W(s, 0x28 + k) = RK_W(s, k);
    }
    return 1;
}

/* el nombre de 5 bytes en d */
static void rk_nombre(u8* d, const u8* n) {
    d[0] = n[0];
    d[1] = n[1];
    d[2] = n[2];
    d[3] = n[3];
    d[4] = n[4];
}

/* la cola común de las entradas: +0x26 modo, +0x14/+0x18/+0x1C de pl */
static void rk_cola(u8* e, u8* pl, u32 modo) {
    RK_H(e, 0x26) = (s16)modo;
    RK_W(e, 0x14) = RK_W(pl, 0x84);
    RK_W(e, 0x18) = RK_W(pl, 0x54);
    RK_W(e, 0x1C) = RK_W(pl, 0x64);
}

void fn_80056630(s32 pos, void* pl, const u8* name, s32 t) {
    u32 b;
    u8* e;
    u32 modo;

    if (t < 8 || t >= 0xB) return;
    b = GADDR(lbl_80224B58) + ms_rk_off[t];
    if (!rk_hueco(b, pos)) return;
    e = DP(u8, b + (u32)pos * 0x28);
    modo = RK_W(lbl_802261D8, 0x14);
    rk_nombre(e, name);
    RK_H(e, 0x20) = (s16)RK_W(pl, 0x98);
    RK_H(e, 0x22) = (s16)RK_W(pl, 0x9C);
    RK_H(e, 0x24) = (s16)RK_W(pl, 0xA0);
    RK_W(e, 0x10) = RK_W(pl, 0x30);
    rk_cola(e, (u8*)pl, modo);
}

void fn_80056AC8(s32 pos, void* pl, const u8* name, s32 t) {
    u32 b;
    u8* e;
    u32 modo;

    if ((u32)t > 10 || t == 6 || t == 7) return;   /* el r10 del llamador (ver arriba) */
    if (t >= 8) {
        fn_80056630(pos, pl, name, t);
        return;
    }
    b = GADDR(lbl_80224B58) + ms_rk_off[t];
    if (!rk_hueco(b, pos)) return;
    e = DP(u8, b + (u32)pos * 0x28);
    modo = RK_W(lbl_802261D8, 0x14);
    rk_nombre(e, name);
    RK_H(e, 0x20) = RK_H(pl, 0xA);
    RK_W(e, 0x10) = RK_W(pl, 0x30);
    rk_cola(e, (u8*)pl, modo);
}

void fn_80056858(s32 pos, void* p1, void* p2, const u8* n1, const u8* n2, s32 t) {
    u32 b;
    u8* e;
    u32 modo;

    if (t < 0 || t >= 0xB) return;
    if (t != 6 && t != 7) {
        fn_80056AC8(pos, p1, n1, t);
        return;
    }
    b = GADDR(lbl_80224B58) + ms_rk_off[t];
    if (!rk_hueco(b, pos)) return;
    e = DP(u8, b + (u32)pos * 0x28);
    modo = RK_W(lbl_802261D8, 0x14);
    rk_nombre(e, n1);
    rk_nombre(e + 5, n2);
    RK_H(e, 0x20) = RK_H(p1, 0xA);
    RK_H(e, 0x22) = RK_H(p2, 0xA);
    RK_W(e, 0x10) = RK_W(p1, 0x30) + RK_W(p2, 0x30);
    rk_cola(e, (u8*)p1, modo);
}

s32 fn_80056D28(void* pl, s32 k) {
    s32 st = lbl_80277090.v;
    s32 end = (s32)((u32)lbl_80277094.v + (u32)st);
    u32 e, n, j;
    u32 sum = 0;

    if ((u32)k > 10) return -1;
    if (k == 7) {
        u8* g = lbl_802261D8;

        sum = RK_W(g, 0x14C + 0x30) + RK_W(g, 0x408 + 0x30);   /* ver arriba: los dos jugadores siempre */
    }
    if (st >= end) return -1;
    e = GADDR(lbl_80224B58) + (u32)st * 0x28 + ms_rk_off[k];
    n = (u32)(end - st);
    for (j = 0; j < n; j++, e += 0x28) {
        u8* p = DP(u8, e);
        int ok;

        switch (k) {
        case 0: case 3: case 10: ok = RK_W(pl, 0x84) <= RK_W(p, 0x14); break;
        case 4: case 9: ok = RK_W(pl, 0x30) >= RK_W(p, 0x10); break;
        case 1: ok = RK_S(pl, 0x54) >= RK_S(p, 0x18); break;
        case 7: ok = sum >= RK_W(p, 0x10); break;
        default: ok = RK_S(pl, 0x64) >= RK_S(p, 0x1C); break;
        }
        if (ok) return (s32)((u32)st + j);
    }
    return -1;
}
#undef RK_W
#undef RK_S
#undef RK_H
#endif
