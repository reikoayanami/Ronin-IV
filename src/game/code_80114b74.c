/* RKO (09/10/26 22:08) — T5.58: game/code_80114b74.c (0x80114B74-0x80115DBC, G4NJDA; primer tramo del hueco entre code_8010a6ac.c y PPCArch.c, hasta el último manejador de eventos de escena seguido; sin parches de SCON4 en el tramo; decomp propio desde el asm de GNT4): manejadores de lbl_80212868 (eventos de escena del 0x2A/00: fn_80115BF0, fn_80115CD8 y vecinas), 23 funciones. En el DOL, su asm original; en el port, C de lo que se alcanza. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void PSMTXConcat();
void PSMTXCopy();
void PSMTXIdentity();
void PSMTXMultVec();
void PSMTXRotTrig();
void PSMTXTrans();
void TskSendMsgTOT();
void fn_80062090();
void fn_80063EE4();
void fn_80114B0C();
extern u8 lbl_8022342C[];
extern u8 lbl_8027703C[4];
extern const gf32 lbl_8027A580;
extern const gf32 lbl_8027A584;
extern const gf64 lbl_8027A588;
extern const gf32 lbl_8027A590;
extern const gf32 lbl_8027A594;
extern const gf64 lbl_8027A598;
extern const gf64 lbl_8027A5A0;
extern const gf64 lbl_8027A5A8;
extern const gf32 lbl_8027A5B0;
extern const gf32 lbl_8027A5B4;
extern const gf64 lbl_8027A5B8;
void psAddGeneratorAppSRT();
void psCreateGeneratorID();
void fn_80114B74();
void fn_80114C60();
void fn_80114F4C();
void fn_8011505C();
void fn_80115150();
void fn_8011528C();
void fn_801153C4();
void fn_801154F4();
void fn_8011563C();
void fn_80115774();
void fn_801157D4();
void fn_801157D8();
void fn_801157DC();
void fn_801157E0();
void fn_801157E4();
void fn_80115834();
void fn_80115898();
void fn_80115AE4();
void fn_80115BF0();
void fn_80115C64();
void fn_80115CD8();
void fn_80115DB4();
void fn_80115DB8();

asm void fn_80114B74() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    mr r5, r4
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    stw r30, 0x38(r1)
    stw r29, 0x34(r1)
    mr r29, r3
    lwz r30, 0xc8(r3)
    lbz r4, 0xcc(r3)
    lwz r3, 0x978(r30)
    addi r4, r4, 0x4
    bl psCreateGeneratorID
    mr. r31, r3
    beq lbl_80114C44
    li r4, 0x1
    bl psAddGeneratorAppSRT
    lfs f1, 0x100(r29)
    lis r0, 0x4330
    lfs f0, lbl_8027A584(r2)
    stfs f1, 0x8(r3)
    lfd f3, lbl_8027A588(r2)
    lfs f1, 0x104(r29)
    stw r0, 0x18(r1)
    lfs f4, lbl_8027A580(r2)
    stfs f1, 0xc(r3)
    lfs f1, 0x108(r29)
    stw r0, 0x20(r1)
    stfs f1, 0x10(r3)
    lwz r0, 0xec(r29)
    lwz r5, 0x1b0(r30)
    subfic r0, r0, 0x4000
    lwz r4, 0xe8(r29)
    xoris r0, r0, 0x8000
    stfs f0, 0x10(r1)
    subf r4, r5, r4
    stw r0, 0x1c(r1)
    xoris r0, r4, 0x8000
    stw r0, 0x24(r1)
    lfd f2, 0x18(r1)
    lfd f1, 0x20(r1)
    fsubs f2, f2, f3
    fsubs f1, f1, f3
    fmuls f2, f4, f2
    fmuls f1, f4, f1
    stfs f2, 0x14(r3)
    stfs f1, 0x18(r3)
    stfs f0, 0x1c(r3)
    stw r31, 0x158(r29)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stw r3, 0x160(r29)
lbl_80114C44:
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    lwz r29, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_80114C60() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stmw r25, 0x84(r1)
    mr r27, r3
    li r31, 0x0
    lwz r0, 0xb8(r3)
    cmpwi r0, 0x3c
    beq lbl_80114F34
    bge lbl_80114CB8
    cmpwi r0, 0x28
    beq lbl_80114F34
    bge lbl_80114CAC
    cmpwi r0, 0xa
    beq lbl_80114EE4
    bge lbl_80114F34
    cmpwi r0, 0x0
    beq lbl_80114CE4
    b lbl_80114F34
lbl_80114CAC:
    cmpwi r0, 0x32
    beq lbl_80114F34
    b lbl_80114F34
lbl_80114CB8:
    cmpwi r0, 0xef
    beq lbl_80114F04
    bge lbl_80114CD4
    cmpwi r0, 0x50
    beq lbl_80114F34
    blt lbl_80114F34
    b lbl_80114F34
lbl_80114CD4:
    cmpwi r0, 0xf1
    beq lbl_80114F28
    bge lbl_80114F34
    b lbl_80114F20
lbl_80114CE4:
    lwz r30, 0xc8(r27)
    addi r3, r1, 0x44
    lwz r0, 0xec(r27)
    lwz r5, 0x1b0(r30)
    lwz r4, 0xe8(r27)
    subfic r25, r0, 0x4000
    lwz r29, 0xd8(r27)
    subf r28, r5, r4
    bl PSMTXIdentity
    addi r0, r25, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x58
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    addi r0, r28, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r26, r5, 2, 16, 29
    rlwinm r25, r0, 2, 16, 29
    lfsx f1, r6, r26
    lfsx f2, r6, r25
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lwz r3, 0x114(r30)
    lha r5, 0xe0(r27)
    lwz r4, 0x3c(r3)
    lha r6, 0xe2(r27)
    bl fn_80114B0C
    lwz r4, lbl_8027703C(r13)
    lfs f5, 0xc(r3)
    lfs f1, 0x138(r27)
    lfsx f0, r4, r26
    lfs f4, 0x1c(r3)
    fmuls f0, f1, f0
    lfs f2, 0x130(r27)
    lfsx f1, r4, r25
    lfs f3, 0x2c(r3)
    li r3, 0x0
    fmadds f0, f2, f1, f0
    stfs f5, 0x8(r1)
    fadds f0, f5, f0
    stfs f4, 0xc(r1)
    stfs f3, 0x10(r1)
    stfs f0, 0x8(r1)
    bl fn_80062090
    lwz r4, lbl_8027703C(r13)
    frsp f2, f1
    stfs f1, 0xc(r1)
    addi r3, r1, 0x14
    lfsx f4, r4, r26
    lfs f3, 0x138(r27)
    lfsx f0, r4, r25
    fneg f4, f4
    lfs f5, 0x130(r27)
    fmuls f0, f3, f0
    lfs f3, 0x10(r1)
    lfs f1, 0x8(r1)
    fmadds f0, f5, f4, f0
    fadds f3, f3, f0
    stfs f3, 0x10(r1)
    bl PSMTXTrans
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lfs f0, 0x8(r1)
    addi r3, r1, 0x44
    lfs f1, 0xc(r1)
    stfs f0, 0x100(r27)
    lfs f0, 0x10(r1)
    stfs f1, 0x104(r27)
    stfs f0, 0x108(r27)
    lwz r4, 0x3c(r29)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r3, 0x3c(r29)
    li r4, 0x0
    li r5, 0x0
    lwz r0, 0x0(r3)
    ori r0, r0, 0x20
    stw r0, 0x0(r3)
    stw r28, 0xf0(r27)
    lwz r0, 0xec(r27)
    stw r0, 0xf4(r27)
    lwz r0, 0xf0(r27)
    neg r0, r0
    stw r0, 0x30(r27)
    stw r4, 0x34(r27)
    stw r4, 0x38(r27)
    lwz r0, 0x0(r29)
    ori r0, r0, 0x40
    stw r0, 0x0(r29)
    b lbl_80114EB0
lbl_80114E98:
    lwz r3, 0x3c(r29)
    addi r5, r5, 0x1
    lwzx r0, r3, r4
    ori r0, r0, 0x2
    stwx r0, r3, r4
    addi r4, r4, 0xb4
lbl_80114EB0:
    lwz r0, 0x38(r29)
    cmpw r5, r0
    blt lbl_80114E98
    lwz r4, 0x3c(r29)
    mr r3, r29
    lfs f1, lbl_8027A584(r2)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x0(r4)
    bl fn_80063EE4
    li r0, 0x1
    stw r0, 0x180(r27)
    b lbl_80114F34
lbl_80114EE4:
    lwz r0, 0x180(r27)
    cmpwi r0, 0x0
    beq lbl_80114F34
    li r4, 0x0
    bl fn_80114B74
    li r0, 0x0
    stw r0, 0x180(r27)
    b lbl_80114F34
lbl_80114F04:
    lwz r3, 0xc0(r27)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r27)
    bgt lbl_80114F34
    lwz r0, 0xbc(r27)
    stw r0, 0xb8(r27)
    b lbl_80114F34
lbl_80114F20:
    li r0, 0xf1
    stw r0, 0xb8(r27)
lbl_80114F28:
    li r0, -0x1
    li r31, 0x1
    stw r0, 0xb8(r27)
lbl_80114F34:
    mr r3, r31
    lmw r25, 0x84(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_80114F4C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x24(r1)
    addi r3, r3, lbl_8022342C@l
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r4, 0x860(r3)
    lwz r0, 0x0(r5)
    stw r0, 0x60(r3)
    lwz r3, 0x114(r4)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80114F9C
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r4)
    slwi r0, r0, 4
    add r0, r3, r0
    neg r0, r0
    b lbl_80114FAC
lbl_80114F9C:
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r4)
    slwi r0, r0, 4
    subf r0, r3, r0
lbl_80114FAC:
    lwz r5, 0x8(r31)
    lis r4, 0x4330
    xoris r0, r0, 0x8000
    lis r3, lbl_8022342C@ha
    slwi r5, r5, 4
    stw r4, 0x8(r1)
    subi r5, r5, 0x4000
    lfd f3, lbl_8027A598(r2)
    xoris r5, r5, 0x8000
    stw r0, 0x14(r1)
    lfs f4, lbl_8027A590(r2)
    addi r6, r3, lbl_8022342C@l
    stw r5, 0xc(r1)
    li r0, 0x6
    lfs f0, lbl_8027A594(r2)
    li r3, 0x10
    stw r4, 0x10(r1)
    li r4, 0x800
    lfd f2, 0x8(r1)
    li r5, 0x1
    lfd f1, 0x10(r1)
    fsubs f2, f2, f3
    stfs f0, 0xaf8(r6)
    fsubs f0, f1, f3
    fmuls f1, f4, f2
    fmuls f0, f4, f0
    stfs f1, 0xaf0(r6)
    stfs f0, 0xaf4(r6)
    lfs f0, 0xc(r31)
    stfs f0, 0x460(r6)
    lfs f2, 0x18(r31)
    lfs f1, 0x14(r31)
    lfs f0, 0x10(r31)
    stfs f0, 0xae0(r6)
    stfs f1, 0xae4(r6)
    stfs f2, 0xae8(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r31, 0x1c
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8011505C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    beq lbl_80115090
    lwz r3, 0x114(r4)
    mr r29, r4
    lwz r4, 0x3c(r3)
    b lbl_801150A8
lbl_80115090:
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r5, 0x888(r3)
    lwz r29, 0x88c(r3)
    lwz r4, 0x3c(r5)
    mr r3, r5
lbl_801150A8:
    lwz r30, 0x954(r29)
    cmplwi r30, 0x0
    bne lbl_801150B8
    lwz r30, 0x40(r29)
lbl_801150B8:
    lwz r5, 0x0(r31)
    li r6, -0x1
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    lfd f1, lbl_8027A5A0(r2)
    addi r7, r4, lbl_8022342C@l
    li r0, 0x5
    stw r3, 0x868(r7)
    li r3, 0x10
    li r4, 0x800
    li r5, 0x1
    lfs f0, 0xc(r31)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0xaf0(r7)
    stfs f0, 0xaf4(r7)
    stfs f0, 0xaf8(r7)
    lwz r6, 0x4(r31)
    slwi r6, r6, 4
    stw r6, 0x64(r7)
    lwz r6, 0x8(r31)
    slwi r6, r6, 4
    stw r29, 0x860(r7)
    stw r6, 0x68(r7)
    stw r30, 0x864(r7)
    lwz r6, 0x4(r29)
    addi r6, r6, 0x1
    stw r0, 0x58(r7)
    stw r6, 0x54(r7)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r31, 0x10
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80115150() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    li r6, -0x1
    stw r0, 0x24(r1)
    addi r3, r3, lbl_8022342C@l
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    stw r30, 0x860(r3)
    lwz r0, 0x0(r5)
    stw r0, 0x60(r3)
    lwz r3, 0x114(r4)
    lwz r5, 0x4(r5)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    addi r4, r4, lbl_8022342C@l
    stw r3, 0x864(r4)
    lwz r3, 0x114(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_801151C8
    lwz r0, 0x8(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    add r0, r3, r0
    neg r0, r0
    b lbl_801151D8
lbl_801151C8:
    lwz r0, 0x8(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    subf r0, r3, r0
lbl_801151D8:
    lwz r5, 0xc(r31)
    lis r4, 0x4330
    xoris r0, r0, 0x8000
    lis r3, lbl_8022342C@ha
    slwi r5, r5, 4
    stw r4, 0x8(r1)
    subi r5, r5, 0x4000
    lfd f3, lbl_8027A598(r2)
    xoris r5, r5, 0x8000
    stw r0, 0x14(r1)
    lfs f4, lbl_8027A590(r2)
    addi r6, r3, lbl_8022342C@l
    stw r5, 0xc(r1)
    li r0, 0x4
    lfs f0, lbl_8027A594(r2)
    li r3, 0x10
    stw r4, 0x10(r1)
    li r4, 0x800
    lfd f2, 0x8(r1)
    li r5, 0x1
    lfd f1, 0x10(r1)
    fsubs f2, f2, f3
    stfs f0, 0xaf8(r6)
    fsubs f0, f1, f3
    fmuls f1, f4, f2
    fmuls f0, f4, f0
    stfs f1, 0xaf0(r6)
    stfs f0, 0xaf4(r6)
    lfs f0, 0x10(r31)
    stfs f0, 0x460(r6)
    lfs f2, 0x1c(r31)
    lfs f1, 0x18(r31)
    lfs f0, 0x14(r31)
    stfs f0, 0xae0(r6)
    stfs f1, 0xae4(r6)
    stfs f2, 0xae8(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r31, 0x20
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8011528C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    li r6, -0x1
    stw r0, 0x24(r1)
    addi r3, r3, lbl_8022342C@l
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    lwz r0, 0x0(r5)
    stw r0, 0x60(r3)
    stw r30, 0x860(r3)
    lwz r3, 0x114(r4)
    lwz r5, 0x4(r5)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    lfs f0, 0xc(r3)
    addi r4, r4, lbl_8022342C@l
    stfs f0, 0xae0(r4)
    lfs f0, 0x1c(r3)
    stfs f0, 0xae4(r4)
    lfs f0, 0x2c(r3)
    stfs f0, 0xae8(r4)
    lwz r3, 0x114(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80115318
    lwz r0, 0x8(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    add r0, r3, r0
    neg r0, r0
    b lbl_80115328
lbl_80115318:
    lwz r0, 0x8(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    subf r0, r3, r0
lbl_80115328:
    lwz r5, 0xc(r31)
    lis r4, 0x4330
    xoris r0, r0, 0x8000
    lis r3, lbl_8022342C@ha
    slwi r5, r5, 4
    stw r4, 0x8(r1)
    subi r5, r5, 0x4000
    lfd f3, lbl_8027A598(r2)
    xoris r5, r5, 0x8000
    stw r0, 0x14(r1)
    lfs f4, lbl_8027A590(r2)
    addi r6, r3, lbl_8022342C@l
    stw r5, 0xc(r1)
    li r0, 0x3
    lfs f0, lbl_8027A594(r2)
    li r3, 0x10
    stw r4, 0x10(r1)
    li r4, 0x800
    lfd f2, 0x8(r1)
    li r5, 0x1
    lfd f1, 0x10(r1)
    fsubs f2, f2, f3
    stfs f0, 0xaf8(r6)
    fsubs f0, f1, f3
    fmuls f1, f4, f2
    fmuls f0, f4, f0
    stfs f1, 0xaf0(r6)
    stfs f0, 0xaf4(r6)
    lfs f0, 0x10(r31)
    stfs f0, 0x460(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r31, 0x14
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_801153C4() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    li r6, -0x1
    stw r0, 0x24(r1)
    addi r3, r3, lbl_8022342C@l
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    stw r30, 0x860(r3)
    lwz r3, 0x114(r4)
    lwz r5, 0x0(r5)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    lfs f0, 0xc(r3)
    addi r4, r4, lbl_8022342C@l
    stfs f0, 0xae0(r4)
    lfs f0, 0x1c(r3)
    stfs f0, 0xae4(r4)
    lfs f0, 0x2c(r3)
    stfs f0, 0xae8(r4)
    lwz r3, 0x114(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80115448
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    add r0, r3, r0
    neg r0, r0
    b lbl_80115458
lbl_80115448:
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    subf r0, r3, r0
lbl_80115458:
    lwz r5, 0x8(r31)
    lis r4, 0x4330
    xoris r0, r0, 0x8000
    lis r3, lbl_8022342C@ha
    slwi r5, r5, 4
    stw r4, 0x8(r1)
    subi r5, r5, 0x4000
    lfd f3, lbl_8027A598(r2)
    xoris r5, r5, 0x8000
    stw r0, 0x14(r1)
    lfs f4, lbl_8027A5A8(r2)
    addi r6, r3, lbl_8022342C@l
    stw r5, 0xc(r1)
    li r0, 0x2
    lfs f0, lbl_8027A594(r2)
    li r3, 0x10
    stw r4, 0x10(r1)
    li r4, 0x800
    lfd f2, 0x8(r1)
    li r5, 0x1
    lfd f1, 0x10(r1)
    fsubs f2, f2, f3
    stfs f0, 0xaf8(r6)
    fsubs f0, f1, f3
    fmuls f1, f4, f2
    fmuls f0, f4, f0
    stfs f1, 0xaf0(r6)
    stfs f0, 0xaf4(r6)
    lfs f0, 0xc(r31)
    stfs f0, 0x460(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r31, 0x10
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_801154F4() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stfd f31, 0x30(r1)
    psq_st f31, 0x38(r1), 0, 0
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    stw r29, 0x24(r1)
    lis r7, lbl_8022342C@ha
    mr r31, r3
    addi r3, r7, lbl_8022342C@l
    mr r29, r5
    stw r31, 0x860(r3)
    mr r30, r6
    fmr f31, f1
    mr r5, r4
    lwz r3, 0x114(r31)
    li r6, -0x1
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    lfs f0, 0xc(r3)
    addi r4, r4, lbl_8022342C@l
    stfs f0, 0xae0(r4)
    lfs f0, 0x1c(r3)
    stfs f0, 0xae4(r4)
    lfs f0, 0x2c(r3)
    stfs f0, 0xae8(r4)
    lwz r3, 0x114(r31)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80115588
    lwz r3, 0x1b0(r31)
    slwi r0, r29, 4
    add r0, r3, r0
    neg r4, r0
    b lbl_80115594
lbl_80115588:
    lwz r3, 0x1b0(r31)
    slwi r0, r29, 4
    subf r4, r3, r0
lbl_80115594:
    slwi r3, r30, 4
    lis r8, 0x4330
    subi r0, r3, 0x4000
    xoris r6, r4, 0x8000
    xoris r0, r0, 0x8000
    lis r3, lbl_8022342C@ha
    stw r0, 0xc(r1)
    addi r7, r3, lbl_8022342C@l
    lfs f0, lbl_8027A594(r2)
    li r0, 0x1
    stw r8, 0x8(r1)
    li r3, 0x10
    lfd f3, lbl_8027A598(r2)
    li r4, 0x800
    lfd f1, 0x8(r1)
    li r5, 0x1
    stw r6, 0x14(r1)
    fsubs f2, f1, f3
    lfs f4, lbl_8027A590(r2)
    stw r8, 0x10(r1)
    lfd f1, 0x10(r1)
    fmuls f2, f4, f2
    stfs f0, 0xaf8(r7)
    fsubs f0, f1, f3
    stfs f2, 0xaf0(r7)
    fmuls f0, f4, f0
    stfs f31, 0x460(r7)
    stfs f0, 0xaf4(r7)
    lwz r6, 0x4(r31)
    addi r6, r6, 0x1
    stw r0, 0x58(r7)
    stw r6, 0x54(r7)
    bl TskSendMsgTOT
    psq_l f31, 0x38(r1), 0, 0
    lwz r0, 0x44(r1)
    lfd f31, 0x30(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8011563C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    li r6, -0x1
    stw r0, 0x24(r1)
    addi r3, r3, lbl_8022342C@l
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    lwz r0, 0x0(r5)
    stw r0, 0x60(r3)
    stw r30, 0x860(r3)
    lwz r3, 0x114(r4)
    lwz r5, 0x4(r5)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    lfs f0, 0xc(r3)
    addi r4, r4, lbl_8022342C@l
    stfs f0, 0xae0(r4)
    lfs f0, 0x1c(r3)
    stfs f0, 0xae4(r4)
    lfs f0, 0x2c(r3)
    stfs f0, 0xae8(r4)
    lwz r3, 0x114(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_801156C8
    lwz r0, 0x8(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    add r0, r3, r0
    neg r0, r0
    b lbl_801156D8
lbl_801156C8:
    lwz r0, 0x8(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    subf r0, r3, r0
lbl_801156D8:
    lwz r5, 0xc(r31)
    lis r4, 0x4330
    xoris r0, r0, 0x8000
    lis r3, lbl_8022342C@ha
    slwi r5, r5, 4
    stw r4, 0x8(r1)
    subi r5, r5, 0x4000
    lfd f3, lbl_8027A598(r2)
    xoris r5, r5, 0x8000
    stw r0, 0x14(r1)
    lfs f4, lbl_8027A590(r2)
    addi r6, r3, lbl_8022342C@l
    stw r5, 0xc(r1)
    li r0, 0x1
    lfs f0, lbl_8027A594(r2)
    li r3, 0x10
    stw r4, 0x10(r1)
    li r4, 0x800
    lfd f2, 0x8(r1)
    li r5, 0x1
    lfd f1, 0x10(r1)
    fsubs f2, f2, f3
    stfs f0, 0xaf8(r6)
    fsubs f0, f1, f3
    fmuls f1, f4, f2
    fmuls f0, f4, f0
    stfs f1, 0xaf0(r6)
    stfs f0, 0xaf4(r6)
    lfs f0, 0x10(r31)
    stfs f0, 0x460(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r31, 0x14
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80115774() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r7, r3, lbl_8022342C@l
    li r0, 0x0
    li r3, 0x10
    stw r31, 0xc(r1)
    mr r31, r5
    li r5, 0x1
    stw r4, 0x860(r7)
    li r4, 0x800
    lwz r6, 0x0(r31)
    stw r6, 0x60(r7)
    lwz r6, 0x4(r31)
    stw r6, 0x64(r7)
    stw r0, 0x58(r7)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0x8
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801157D4() {
    nofralloc
    blr
}

asm void fn_801157D8() {
    nofralloc
    blr
}

asm void fn_801157DC() {
    nofralloc
    blr
}

asm void fn_801157E0() {
    nofralloc
    blr
}

asm void fn_801157E4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r6, r3, lbl_8022342C@l
    li r0, 0x6
    li r3, 0x10
    stw r31, 0xc(r1)
    mr r31, r5
    li r5, 0x1
    stw r4, 0x860(r6)
    li r4, 0x800
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80115834() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r7, 0x954(r4)
    cmplwi r7, 0x0
    bne lbl_80115858
    lwz r7, 0x40(r4)
lbl_80115858:
    lis r3, lbl_8022342C@ha
    li r0, 0x5
    addi r6, r3, lbl_8022342C@l
    li r3, 0x10
    stw r4, 0x860(r6)
    li r4, 0x800
    li r5, 0x1
    stw r7, 0x864(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80115898() {
    nofralloc
    stwu r1, -0x120(r1)
    mflr r0
    stw r0, 0x124(r1)
    stfd f31, 0x110(r1)
    psq_st f31, 0x118(r1), 0, 0
    stfd f30, 0x100(r1)
    psq_st f30, 0x108(r1), 0, 0
    stfd f29, 0xf0(r1)
    psq_st f29, 0xf8(r1), 0, 0
    stfd f28, 0xe0(r1)
    psq_st f28, 0xe8(r1), 0, 0
    stfd f27, 0xd0(r1)
    psq_st f27, 0xd8(r1), 0, 0
    stfd f26, 0xc0(r1)
    psq_st f26, 0xc8(r1), 0, 0
    stw r31, 0xbc(r1)
    stw r30, 0xb8(r1)
    stw r29, 0xb4(r1)
    mr r30, r4
    mr r31, r5
    lwz r29, 0x954(r4)
    cmplwi r29, 0x0
    bne lbl_801158F8
    lwz r29, 0x40(r30)
lbl_801158F8:
    addi r3, r1, 0x74
    bl PSMTXIdentity
    lwz r5, lbl_8027703C(r13)
    addi r3, r1, 0x44
    li r4, 0x59
    lfs f1, 0x1778(r5)
    lfs f2, 0x5778(r5)
    bl PSMTXRotTrig
    addi r4, r1, 0x74
    addi r3, r1, 0x44
    mr r5, r4
    bl PSMTXConcat
    lwz r5, 0x110(r30)
    li r3, 0x0
    lwz r4, 0x110(r29)
    lwz r5, 0x3c(r5)
    lwz r4, 0x3c(r4)
    lwz r7, 0x4e0(r5)
    lwz r6, 0x2c4(r5)
    lwz r5, 0x4e0(r4)
    lwz r4, 0x2c4(r4)
    lfs f4, 0x50(r7)
    lfs f27, 0x50(r6)
    lfs f26, 0x60(r7)
    lfs f28, 0x60(r6)
    fsubs f2, f4, f27
    lfs f3, 0x70(r7)
    lfs f29, 0x70(r6)
    fsubs f1, f26, f28
    lfs f30, lbl_8027A5B0(r2)
    fsubs f0, f3, f29
    lfs f11, 0x50(r5)
    lfs f8, 0x50(r4)
    fmadds f31, f30, f2, f27
    fmadds f13, f30, f1, f28
    lfs f10, 0x60(r5)
    lfs f7, 0x60(r4)
    fsubs f1, f11, f8
    fmadds f12, f30, f0, f29
    stfs f4, 0x38(r1)
    fsubs f0, f10, f7
    lfs f9, 0x70(r5)
    fmadds f5, f30, f1, f8
    lfs f6, 0x70(r4)
    fmadds f4, f30, f0, f7
    stfs f26, 0x3c(r1)
    fsubs f2, f9, f6
    fsubs f1, f31, f5
    stfs f3, 0x40(r1)
    fsubs f0, f13, f4
    fmadds f3, f30, f2, f6
    stfs f27, 0x2c(r1)
    fmadds f2, f30, f1, f5
    fmadds f1, f30, f0, f4
    stfs f28, 0x30(r1)
    fsubs f0, f12, f3
    stfs f29, 0x34(r1)
    fmadds f0, f30, f0, f3
    stfs f31, 0x20(r1)
    stfs f13, 0x24(r1)
    stfs f12, 0x28(r1)
    stfs f11, 0x38(r1)
    stfs f10, 0x3c(r1)
    stfs f9, 0x40(r1)
    stfs f8, 0x2c(r1)
    stfs f7, 0x30(r1)
    stfs f6, 0x34(r1)
    stfs f5, 0x14(r1)
    stfs f4, 0x18(r1)
    stfs f3, 0x1c(r1)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    bl fn_80062090
    fmr f0, f1
    lfs f1, 0x8(r1)
    lfs f3, 0x10(r1)
    addi r3, r1, 0x44
    frsp f2, f0
    stfs f0, 0xc(r1)
    bl PSMTXTrans
    addi r4, r1, 0x74
    addi r3, r1, 0x44
    mr r5, r4
    bl PSMTXConcat
    lis r4, lbl_8022342C@ha
    addi r3, r1, 0x74
    addi r4, r4, lbl_8022342C@l
    addi r29, r4, 0x960
    mr r4, r29
    bl PSMTXCopy
    lis r3, lbl_8022342C@ha
    li r0, 0x4
    addi r7, r3, lbl_8022342C@l
    li r3, 0x10
    stw r29, 0x864(r7)
    li r4, 0x800
    li r5, 0x1
    lwz r6, 0x0(r31)
    stw r6, 0x64(r7)
    stw r30, 0x860(r7)
    stw r0, 0x58(r7)
    bl TskSendMsgTOT
    addi r3, r31, 0x4
    psq_l f31, 0x118(r1), 0, 0
    lfd f31, 0x110(r1)
    psq_l f30, 0x108(r1), 0, 0
    lfd f30, 0x100(r1)
    psq_l f29, 0xf8(r1), 0, 0
    lfd f29, 0xf0(r1)
    psq_l f28, 0xe8(r1), 0, 0
    lfd f28, 0xe0(r1)
    psq_l f27, 0xd8(r1), 0, 0
    lfd f27, 0xd0(r1)
    psq_l f26, 0xc8(r1), 0, 0
    lfd f26, 0xc0(r1)
    lwz r31, 0xbc(r1)
    lwz r30, 0xb8(r1)
    lwz r0, 0x124(r1)
    lwz r29, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0x120
    blr
}

asm void fn_80115AE4() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stw r31, 0x4c(r1)
    mr r31, r5
    stw r30, 0x48(r1)
    mr r30, r4
    lwz r3, 0x114(r4)
    lwz r5, 0x0(r5)
    lwz r4, 0x3c(r3)
    lwz r6, 0x4(r31)
    bl fn_80114B0C
    lis r5, lbl_8022342C@ha
    addi r4, r1, 0x14
    addi r5, r5, lbl_8022342C@l
    stw r3, 0x864(r5)
    bl PSMTXCopy
    lfs f0, lbl_8027A5B4(r2)
    addi r4, r1, 0x8
    lfd f3, lbl_8027A5B8(r2)
    mr r5, r4
    stfs f0, 0x20(r1)
    addi r3, r1, 0x14
    stfs f0, 0x30(r1)
    stfs f0, 0x40(r1)
    lfs f2, 0x10(r31)
    lfs f1, 0xc(r31)
    lfs f0, 0x8(r31)
    fmul f2, f3, f2
    fmul f1, f3, f1
    fmul f0, f3, f0
    frsp f2, f2
    frsp f1, f1
    frsp f0, f0
    stfs f2, 0x10(r1)
    stfs f0, 0x8(r1)
    stfs f1, 0xc(r1)
    bl PSMTXMultVec
    lis r3, lbl_8022342C@ha
    lfs f2, 0x8(r1)
    addi r7, r3, lbl_8022342C@l
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    li r0, 0x3
    stfs f2, 0xaf0(r7)
    li r3, 0x10
    li r4, 0x800
    li r5, 0x1
    stfs f1, 0xaf4(r7)
    stfs f0, 0xaf8(r7)
    lwz r6, 0x14(r31)
    slwi r6, r6, 4
    stw r6, 0x64(r7)
    lwz r6, 0x18(r31)
    slwi r6, r6, 4
    stw r30, 0x860(r7)
    neg r6, r6
    stw r6, 0x68(r7)
    stw r0, 0x58(r7)
    bl TskSendMsgTOT
    lwz r0, 0x54(r1)
    addi r3, r31, 0x1c
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_80115BF0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r6, -0x1
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    stw r30, 0x8(r1)
    mr r30, r4
    lwz r3, 0x114(r4)
    lwz r5, 0x0(r5)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    li r0, 0x2
    addi r6, r4, lbl_8022342C@l
    li r4, 0x800
    stw r3, 0x864(r6)
    li r3, 0x10
    li r5, 0x1
    stw r30, 0x860(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0x4
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80115C64() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r6, -0x1
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    stw r30, 0x8(r1)
    mr r30, r4
    lwz r3, 0x114(r4)
    lwz r5, 0x0(r5)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    li r0, 0x1
    addi r6, r4, lbl_8022342C@l
    li r4, 0x800
    stw r3, 0x864(r6)
    li r3, 0x10
    li r5, 0x1
    stw r30, 0x860(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0x4
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80115CD8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r6, -0x1
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    stw r30, 0x8(r1)
    mr r30, r4
    lwz r3, 0x114(r4)
    lwz r5, 0x4(r5)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    addi r4, r4, lbl_8022342C@l
    stw r3, 0x864(r4)
    lwz r0, 0x8(r31)
    stw r0, 0x64(r4)
    lwz r0, 0x0(r31)
    cmpwi r0, 0x0
    bne lbl_80115D50
    lwz r3, 0x114(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80115D44
    li r0, 0x1
    stw r0, 0x68(r4)
    b lbl_80115D74
lbl_80115D44:
    li r0, 0x0
    stw r0, 0x68(r4)
    b lbl_80115D74
lbl_80115D50:
    lwz r3, 0x114(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80115D6C
    li r0, 0x0
    stw r0, 0x68(r4)
    b lbl_80115D74
lbl_80115D6C:
    li r0, 0x1
    stw r0, 0x68(r4)
lbl_80115D74:
    lis r3, lbl_8022342C@ha
    li r0, 0x0
    addi r6, r3, lbl_8022342C@l
    li r3, 0x10
    stw r30, 0x860(r6)
    li r4, 0x800
    li r5, 0x1
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0xc
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80115DB4() {
    nofralloc
    blr
}

asm void fn_80115DB8() {
    nofralloc
    blr
}

#else
/* RKO (09/10/26 22:21) — T5.58: C del port de code_80114b74.c, escrito desde el asm. De momento, lo que alcanza la
 * ejecución larga:
 *  - manejadores de lbl_80212868 (eventos de escena del 0x2A/00, despachados por fn_800E9518 con (seq, b, pc); devuelven
 *    el pc): fn_80115BF0 y fn_80115CD8 (los dos con más de 1000 llamadas como stub, que devolvía NULL y hacía repetir el
 *    0x2A/00 cada pasada) y fn_80115C64, de la misma forma;
 *  - entradas vacías (blr) de las tablas por personaje lbl_802135C8 y lbl_80213670 (void (*)(void), como fn_801148F8).
 * GameState (lbl_8022342C): +0x58 id del evento, +0x60/+0x64/+0x68 parámetros, +0x860 personaje, +0x864 matriz. */
#include "guest/ppcfp.h"

struct _SEQ_T;
extern u8 lbl_8022342C[];   /* GameState */
int TskSendMsgTOT(int prio, int msg, int cnt);
void* fn_80114B0C(void* ap, void* mp, s32 i, s32 alt); /* code_8010a6ac.c: matriz del hueco i */
unsigned int* fn_80115BF0(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80115C64(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80115CD8(struct _SEQ_T* seq, void* b, unsigned int* pc);
void fn_801157D4(void);
void fn_801157D8(void);
void fn_801157DC(void);
void fn_801157E0(void);
void fn_80115DB4(void);
void fn_80115DB8(void);

#define W32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define S32(p, o) (((gs32*)((u8*)(p) + (o)))->v)
#define PC(i)     (((gu32*)pc)[i].v)

/* entradas vacías de lbl_80213670 (fn_801157D4, fn_801157DC, fn_80115DB4) y de lbl_802135C8 (fn_801157D8, fn_801157E0,
 * fn_80115DB8): blr */
void fn_801157D4(void) {
}

void fn_801157D8(void) {
}

void fn_801157DC(void) {
}

void fn_801157E0(void) {
}

/* matriz del hueco pc[0] del personaje b (fn_80114B0C con su +0x114 y el +0x3C de este, sin alternativa; en crudo) en
 * GameState +0x864, b en +0x860 y el evento k en +0x58; mensaje 0x800 a las tareas de prioridad 0x10, una vez. Sigue en
 * pc + 1. El asm lee el +0x114 de b, pc[0] y el +0x3C antes de la llamada. */
static unsigned int* scene_ev_mtx(void* b, unsigned int* pc, s32 k) {
    u8* a = DP(u8, W32(b, 0x114));
    u32 m;

    m = GA_RAW(fn_80114B0C(a, DP(void, W32(a, 0x3C)), (s32)PC(0), -1));
    W32(lbl_8022342C, 0x864) = m;
    W32(lbl_8022342C, 0x860) = GADDR(b);
    S32(lbl_8022342C, 0x58) = k;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 1;
}

/* RKO (09/10/26 23:20) — T5.58: fn_80115150 y fn_8011563C, desde el asm: dos manejadores de cámara de lbl_80212868 que
 * aparecieron en la ejecución larga en cuanto los de arriba dejaron de repetir el 0x2A/00 (1244 y 94 llamadas como
 * stub). Ángulos de la cámara: +0xAF0 = K·((pc[3] << 4) - 0x4000) y +0xAF4 = K·r (K = 2π/65536; r = -(+0x1B0 de b +
 * (pc[2] << 4)) con el bit 0x4 del +0x114 de b y (pc[2] << 4) - +0x1B0 sin él; enteros → float con signo y fmuls),
 * +0xAF8 = 0, +0x460 = pc[4] (float copiado como palabra). */
extern const gf32 lbl_8027A590;   /* 2π/65536 */
extern const gf32 lbl_8027A594;   /* 0.0 */
unsigned int* fn_80115150(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_8011563C(struct _SEQ_T* seq, void* b, unsigned int* pc);

/* el asm lee el bit, +0x1B0 y pc[2..3] antes de escribir; luego +0xAF8, +0xAF0, +0xAF4 y +0x460 */
static void scene_ev_cam(void* b, unsigned int* pc) {
    u32 r, y;

    if (W32(DP(u8, W32(b, 0x114)), 0x0) & 4) {
        r = -(W32(b, 0x1B0) + (PC(2) << 4));
    } else {
        r = (PC(2) << 4) - W32(b, 0x1B0);
    }
    y = (PC(3) << 4) - 0x4000;
    W32(lbl_8022342C, 0xAF8) = ((const gu32*)&lbl_8027A594)->v;
    ((gf32*)(lbl_8022342C + 0xAF0))->v = PPC_FMULS(lbl_8027A590.v, (f32)(s32)y);
    ((gf32*)(lbl_8022342C + 0xAF4))->v = PPC_FMULS(lbl_8027A590.v, (f32)(s32)r);
    W32(lbl_8022342C, 0x460) = PC(4);
}

/* evento 4: b en +0x860, pc[0] en +0x60, matriz del hueco pc[1] en +0x864 (como scene_ev_mtx), ángulos, posición
 * pc[5..7] en +0xAE0-+0xAE8 (copiada como palabras) y mensaje 0x800 a las tareas de prioridad 0x10, una vez. Sigue en
 * pc + 8. */
unsigned int* fn_80115150(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* a;
    u32 x, y, z;

    (void)seq;
    W32(lbl_8022342C, 0x860) = GADDR(b);
    W32(lbl_8022342C, 0x60) = PC(0);
    a = DP(u8, W32(b, 0x114));
    W32(lbl_8022342C, 0x864) = GA_RAW(fn_80114B0C(a, DP(void, W32(a, 0x3C)), (s32)PC(1), -1));
    scene_ev_cam(b, pc);
    z = PC(7);
    y = PC(6);
    x = PC(5);
    W32(lbl_8022342C, 0xAE0) = x;
    W32(lbl_8022342C, 0xAE4) = y;
    W32(lbl_8022342C, 0xAE8) = z;
    S32(lbl_8022342C, 0x58) = 4;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 8;
}

/* evento 1 con cámara: pc[0] en +0x60, b en +0x860, la traslación (+0xC/+0x1C/+0x2C) de la matriz del hueco pc[1] en
 * +0xAE0-+0xAE8 (sin comprobar NULL, como el asm; no se guarda en +0x864), ángulos y mensaje 0x800 a las tareas de
 * prioridad 0x10, una vez. Sigue en pc + 5. */
unsigned int* fn_8011563C(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* a;
    u8* m;

    (void)seq;
    W32(lbl_8022342C, 0x60) = PC(0);
    W32(lbl_8022342C, 0x860) = GADDR(b);
    a = DP(u8, W32(b, 0x114));
    m = (u8*)fn_80114B0C(a, DP(void, W32(a, 0x3C)), (s32)PC(1), -1);
    m = DP(u8, GA_RAW(m));
    W32(lbl_8022342C, 0xAE0) = W32(m, 0xC);
    W32(lbl_8022342C, 0xAE4) = W32(m, 0x1C);
    W32(lbl_8022342C, 0xAE8) = W32(m, 0x2C);
    scene_ev_cam(b, pc);
    S32(lbl_8022342C, 0x58) = 1;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 5;
}

/* manejador de lbl_80212868: evento 2 */
unsigned int* fn_80115BF0(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    return scene_ev_mtx(b, pc, 2);
}

/* manejador de lbl_80212868: evento 1 */
unsigned int* fn_80115C64(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    return scene_ev_mtx(b, pc, 1);
}

/* manejador de lbl_80212868: matriz del hueco pc[1] (como scene_ev_mtx) en +0x864, pc[2] en +0x64 y en +0x68 el lado:
 * con pc[0] = 0 (cmpwi), 1 si el +0x0 del +0x114 de b tiene el bit 0x4 y 0 si no; con pc[0] ≠ 0, al revés (el asm relee
 * el +0x114 y pc[0] tras las escrituras). Después b en +0x860, evento 0 en +0x58 y mensaje 0x800 a las tareas de
 * prioridad 0x10, una vez. Sigue en pc + 3. */
unsigned int* fn_80115CD8(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* a = DP(u8, W32(b, 0x114));
    u32 m;

    (void)seq;
    m = GA_RAW(fn_80114B0C(a, DP(void, W32(a, 0x3C)), (s32)PC(1), -1));
    W32(lbl_8022342C, 0x864) = m;
    W32(lbl_8022342C, 0x64) = PC(2);
    if ((s32)PC(0) == 0) {
        S32(lbl_8022342C, 0x68) = (W32(DP(u8, W32(b, 0x114)), 0x0) & 4) ? 1 : 0;
    } else {
        S32(lbl_8022342C, 0x68) = (W32(DP(u8, W32(b, 0x114)), 0x0) & 4) ? 0 : 1;
    }
    W32(lbl_8022342C, 0x860) = GADDR(b);
    S32(lbl_8022342C, 0x58) = 0;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 3;
}

void fn_80115DB4(void) {
}

void fn_80115DB8(void) {
}

/* RKO (15/10/26 16:32) — T5.65: fn_801157E4, desde el asm: manejador de lbl_80212868 (evento 6 sin operandos; 330 llamadas
 * como stub en la ejecución larga del árbol privado de T5.65, que llega más lejos): b en +0x860, evento 6 en +0x58 y
 * mensaje 0x800 a las tareas de prioridad 0x10, una vez. Sigue en el mismo pc. */
unsigned int* fn_801157E4(struct _SEQ_T* seq, void* b, unsigned int* pc);

unsigned int* fn_801157E4(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    W32(lbl_8022342C, 0x860) = GADDR(b);
    S32(lbl_8022342C, 0x58) = 6;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc;
}

/* RKO (15/10/26 17:00) — T5.65: fn_8011528C, desde el asm: manejador de lbl_80212868 (96 llamadas como stub en la ejecución
 * larga con todo T5.65 integrado): como fn_8011563C pero con el evento 3. pc[0] en +0x60, b en +0x860, la
 * traslación (+0xC/+0x1C/+0x2C) de la matriz del hueco pc[1] en +0xAE0-+0xAE8 (copia de palabras, sin comprobar NULL),
 * ángulos (scene_ev_cam: pc[2] y pc[3] en radianes, +0xAF8 = 0, pc[4] en +0x460), evento 3 en +0x58 y mensaje 0x800 a
 * las tareas de prioridad 0x10, una vez. Sigue en pc + 5. */
unsigned int* fn_8011528C(struct _SEQ_T* seq, void* b, unsigned int* pc);

unsigned int* fn_8011528C(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* a;
    u8* m;

    (void)seq;
    W32(lbl_8022342C, 0x60) = PC(0);
    W32(lbl_8022342C, 0x860) = GADDR(b);
    a = DP(u8, W32(b, 0x114));
    m = (u8*)fn_80114B0C(a, DP(void, W32(a, 0x3C)), (s32)PC(1), -1);
    m = DP(u8, GA_RAW(m));
    W32(lbl_8022342C, 0xAE0) = W32(m, 0xC);
    W32(lbl_8022342C, 0xAE4) = W32(m, 0x1C);
    W32(lbl_8022342C, 0xAE8) = W32(m, 0x2C);
    scene_ev_cam(b, pc);
    S32(lbl_8022342C, 0x58) = 3;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 5;
}
/* RKO (14/10/26 19:27) — T5.64 (diagnostico): fn_801153C4, desde el asm: manejador de lbl_80212868 (evento 2 con cámara;
 * 32 llamadas como stub en la ejecución larga). b en +0x860 (antes de la llamada), la traslación (+0xC/+0x1C/+0x2C) de la
 * matriz del hueco pc[0] (fn_80114B0C con el +0x114 de b y su +0x3C, sin alternativa) en +0xAE0-+0xAE8 (copiada como
 * palabras y sin comprobar NULL, como el asm), ángulos en grados: +0xAF0 = K·((pc[2] << 4) - 0x4000) y +0xAF4 = K·r
 * (K = 360/65536, lbl_8027A5A8; r = -(+0x1B0 de b + (pc[1] << 4)) con el bit 0x4 del +0x114 de b y (pc[1] << 4) - +0x1B0
 * sin él; enteros → float con signo y fmuls), +0xAF8 = 0, +0x460 = pc[3] (float copiado como palabra), evento 2 en +0x58
 * y mensaje 0x800 a las tareas de prioridad 0x10, una vez. Sigue en pc + 4. */
extern const gf32 lbl_8027A5A8;   /* 360/65536 */
unsigned int* fn_801153C4(struct _SEQ_T* seq, void* b, unsigned int* pc);

unsigned int* fn_801153C4(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* a;
    u8* m;
    u32 r, y;

    (void)seq;
    W32(lbl_8022342C, 0x860) = GADDR(b);
    a = DP(u8, W32(b, 0x114));
    m = (u8*)fn_80114B0C(a, DP(void, W32(a, 0x3C)), (s32)PC(0), -1);
    m = DP(u8, GA_RAW(m));
    W32(lbl_8022342C, 0xAE0) = W32(m, 0xC);
    W32(lbl_8022342C, 0xAE4) = W32(m, 0x1C);
    W32(lbl_8022342C, 0xAE8) = W32(m, 0x2C);
    if (W32(DP(u8, W32(b, 0x114)), 0x0) & 4) {
        r = -(W32(b, 0x1B0) + (PC(1) << 4));
    } else {
        r = (PC(1) << 4) - W32(b, 0x1B0);
    }
    y = (PC(2) << 4) - 0x4000;
    W32(lbl_8022342C, 0xAF8) = ((const gu32*)&lbl_8027A594)->v;
    ((gf32*)(lbl_8022342C + 0xAF0))->v = PPC_FMULS(lbl_8027A5A8.v, (f32)(s32)y);
    ((gf32*)(lbl_8022342C + 0xAF4))->v = PPC_FMULS(lbl_8027A5A8.v, (f32)(s32)r);
    W32(lbl_8022342C, 0x460) = PC(3);
    S32(lbl_8022342C, 0x58) = 2;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 4;
}

/* RKO (15/10/26 14:30) — T5.65: fn_80114C60 (entrada de lbl_80213490, manejadores por tipo de proyectil; 56 llamadas como
 * stub en la ejecución larga) y fn_80114B74, desde el asm. Proyectil p (+0xB8 estado, +0xC8 dueño c, +0xD8 modelo):
 *  - 0: matriz con giros X (0x4000 - p+0xEC) e Y (a1 = p+0xE8 - c+0x1B0) y traslación a la posición (x del hueco (p+0xE0,
 *    alternativo p+0xE2; lha) del modelo de c + p+0x130·cos a1 + p+0x138·sen a1, suelo (fn_80062090), z del hueco +
 *    p+0x130·(-sen a1) + p+0x138·cos a1), guardada en p+0x100..0x108; matriz copiada al primer hueco del modelo (+0x74 del
 *    +0x3C) con su bit 0x20; p+0xF0 = a1, p+0xF4 = p+0xEC, p+0x30 = -p+0xF0, p+0x34/0x38 = 0; bit 0x40 del modelo, bit
 *    0x2 en cada hueco (+0x38 huecos de 0xB4 B; recuento y base releídos en cada vuelta, cmpw) salvo el primero,
 *    fn_80063EE4(modelo, 0) y p+0x180 = 1;
 *  - 0xA: con p+0x180, el generador de fn_80114B74(p, 0) y p+0x180 = 0;
 *  - 0xEF: espera p+0xC0 (decrece; al llegar a ≤ 0, estado p+0xBC); 0xF0 → 0xF1; 0xF1 → -1 y devuelve 1. Lo demás, 0.
 * fn_80114B74(p, id): generador id del banco p+0xCC + 4 de la familia c+0x978; con él, su SRT (billboard 1) en la
 * posición p+0x100..0x108 (copia exacta), giro (K·(0x4000 - p+0xEC), K·(p+0xE8 - c+0x1B0), 0) con K = 2π/65536, y p+0x158
 * = generador, p+0x160 = SRT. */
extern gu32 lbl_8027703C;          /* tabla de senos (f32, 0x4000 por vuelta; coseno = +0x1000) */
extern const gf32 lbl_8027A580;    /* 2π/65536 */
extern const gf32 lbl_8027A584;    /* 0.0 */
void PSMTXIdentity(f32* m);
void PSMTXCopy(const f32* src, f32* dst);
void PSMTXConcat(const f32* a, const f32* b, f32* ab);
void PSMTXRotTrig(f32* m, char axis, f32 sinA, f32 cosA);
void PSMTXTrans(f32* m, f32 x, f32 y, f32 z);
f32 fn_80062090(void);                          /* stage.c: y del suelo */
void fn_80063EE4(void* m, f32 frame);           /* scene_draw.c */
void* psCreateGeneratorID(s32 link, s32 bank, s32 id);
void* psAddGeneratorAppSRT(void* gp, s32 billboard);
void fn_80114B74(void* proj, s32 id);
s32 fn_80114C60(void* proj);

#define PB_U32(a) (DP(gu32, (a))->v)
#define PB_S32(a) (DP(gs32, (a))->v)
#define PB_S16(a) (DP(gs16, (a))->v)
#define PB_U8(a)  (DP(gu8, (a))->v)
#define PB_F32(a) (DP(gf32, (a))->v)
/* seno y coseno de la tabla: índice (a + 2) >> 2 con signo, rlwinm 2,16,29 */
#define PB_SIN(t, a) PB_F32((t) + (((u32)((s32)((u32)(a) + 2u) >> 2) << 2) & 0xFFFC))
#define PB_COS(t, a) PB_F32((t) + ((((u32)((s32)((u32)(a) + 2u) >> 2) + 0x1000u) << 2) & 0xFFFC))

void fn_80114B74(void* proj, s32 id) {
    u32 p = GADDR(proj);
    u32 c = PB_U32(p + 0xC8);
    void* g = psCreateGeneratorID(PB_S32(c + 0x978), (s32)PB_U8(p + 0xCC) + 4, id);
    u32 srt;
    f32 rx, ry;

    if (g == NULL) return;
    srt = GADDR(psAddGeneratorAppSRT(g, 1));
    PB_U32(srt + 0x8) = PB_U32(p + 0x100);
    PB_U32(srt + 0xC) = PB_U32(p + 0x104);
    PB_U32(srt + 0x10) = PB_U32(p + 0x108);
    rx = PPC_FMULS(lbl_8027A580.v, (f32)(s32)(0x4000u - PB_U32(p + 0xEC)));
    ry = PPC_FMULS(lbl_8027A580.v, (f32)(s32)(PB_U32(p + 0xE8) - PB_U32(c + 0x1B0)));
    PB_F32(srt + 0x14) = rx;
    PB_F32(srt + 0x18) = ry;
    PB_F32(srt + 0x1C) = lbl_8027A584.v;
    PB_U32(p + 0x158) = GADDR(g);
    PB_U32(p + 0x160) = srt;
}

s32 fn_80114C60(void* proj) {
    u32 p = GADDR(proj);

    switch (PB_S32(p + 0xB8)) {
    case 0: {
        u32 c = PB_U32(p + 0xC8);
        u32 a2 = 0x4000u - PB_U32(p + 0xEC);
        u32 mdl = PB_U32(p + 0xD8);
        u32 a1 = PB_U32(p + 0xE8) - PB_U32(c + 0x1B0);
        u32 tb, ap, m, i, o;
        f32 m44[12], m14[12];
        f32 x, y, z, mz;

        PSMTXIdentity(m44);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x58, PB_SIN(tb, a2), PB_COS(tb, a2));
        PSMTXConcat(m14, m44, m44);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x59, PB_SIN(tb, a1), PB_COS(tb, a1));
        PSMTXConcat(m14, m44, m44);
        ap = PB_U32(c + 0x114);
        m = GADDR(fn_80114B0C(DP(void, ap), DP(void, PB_U32(ap + 0x3C)), PB_S16(p + 0xE0), PB_S16(p + 0xE2)));
        tb = lbl_8027703C.v;
        x = PPC_FADDS(PB_F32(m + 0xC), PPC_FMADDS(PB_F32(p + 0x130), PB_COS(tb, a1),
                                                  PPC_FMULS(PB_F32(p + 0x138), PB_SIN(tb, a1))));
        mz = PB_F32(m + 0x2C);
        y = fn_80062090();
        tb = lbl_8027703C.v;
        z = PPC_FADDS(mz, PPC_FMADDS(PB_F32(p + 0x130), -PB_SIN(tb, a1), PPC_FMULS(PB_F32(p + 0x138), PB_COS(tb, a1))));
        PSMTXTrans(m14, x, y, z);
        PSMTXConcat(m14, m44, m44);
        PB_F32(p + 0x100) = x;
        PB_F32(p + 0x104) = y;
        PB_F32(p + 0x108) = z;
        PSMTXCopy(m44, DP(f32, PB_U32(mdl + 0x3C) + 0x74));
        PB_U32(PB_U32(mdl + 0x3C) + 0x0) |= 0x20;
        PB_U32(p + 0xF0) = a1;
        PB_U32(p + 0xF4) = PB_U32(p + 0xEC);
        PB_U32(p + 0x30) = 0u - PB_U32(p + 0xF0);
        PB_U32(p + 0x34) = 0;
        PB_U32(p + 0x38) = 0;
        PB_U32(mdl + 0x0) |= 0x40;
        for (i = 0, o = 0; (s32)i < PB_S32(mdl + 0x38); i++, o += 0xB4) {
            PB_U32(PB_U32(mdl + 0x3C) + o) |= 0x2;
        }
        PB_U32(PB_U32(mdl + 0x3C) + 0x0) &= ~0x2u;
        fn_80063EE4(DP(void, mdl), lbl_8027A584.v);
        PB_S32(p + 0x180) = 1;
        break;
    }
    case 0xA:
        if (PB_S32(p + 0x180) == 0) break;
        fn_80114B74(proj, 0);
        PB_S32(p + 0x180) = 0;
        break;
    case 0xEF: {
        s32 n = PB_S32(p + 0xC0) - 1;

        PB_S32(p + 0xC0) = n;
        if (n > 0) break;
        PB_U32(p + 0xB8) = PB_U32(p + 0xBC);
        break;
    }
    case 0xF0:
        PB_S32(p + 0xB8) = 0xF1;
        /* fallthrough */
    case 0xF1:
        PB_S32(p + 0xB8) = -1;
        return 1;
    default:
        break;
    }
    return 0;
}
#undef PB_U32
#undef PB_S32
#undef PB_S16
#undef PB_U8
#undef PB_F32
#undef PB_SIN
#undef PB_COS

/* RKO (15/10/26 20:20) — T5.66: los cinco manejadores de lbl_80212868 (eventos de escena del 0x2A/00) de esta TU que
 * seguían en stub, desde el asm: fn_80114F4C (evento 6 con cámara), fn_8011505C (5 con ángulo), fn_80115834 (5 sin
 * operandos), fn_80115898 (4 en el punto medio de los dos personajes) y fn_80115AE4 (3 con vector girado). Como stub
 * devolvían NULL y repetían el 0x2A/00 en cada pasada (T5.56). Todos acaban con el mensaje 0x800 a las tareas de
 * prioridad 0x10, una vez, y devuelven el pc tras sus palabras en línea. «El otro» es el +0x954 del personaje o, si es 0,
 * su +0x40. */
extern const gf64 lbl_8027A5A0;    /* 0.1 */
extern const gf32 lbl_8027A5B0;    /* 0.5 */
extern const gf32 lbl_8027A5B4;    /* 0.0 */
extern const gf64 lbl_8027A5B8;    /* 0.1 */
void PSMTXMultVec(const f32* m, const void* src, void* dst);
unsigned int* fn_80114F4C(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_8011505C(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80115834(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80115898(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80115AE4(struct _SEQ_T* seq, void* b, unsigned int* pc);

#define GS_U32(o) (((gu32*)(lbl_8022342C + (o)))->v)
#define GS_F32(o) (((gf32*)(lbl_8022342C + (o)))->v)

/* fmul en doble con el NaN de frA (Gekko) y frsp */
static f32 sev_dmul_rsp(f64 a, f64 c) { return PPC_FRSP(ppcfp_nan2(a * c, a, c)); }

/* evento 6 con cámara: b en +0x860, pc[0] en +0x60, ángulos como scene_ev_cam con pc[1] y pc[2] (+0xAF8 = 0; enteros
 * << 4 → float con signo y fmuls por 2π/65536), pc[3] en +0x460 (float copiado como palabra), pc[4..6] en +0xAE0-+0xAE8
 * y evento 6 en +0x58. Sigue en pc + 7. */
unsigned int* fn_80114F4C(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 r, y, x, yy, z;

    (void)seq;
    GS_U32(0x860) = GADDR(b);
    GS_U32(0x60) = PC(0);
    if (W32(DP(u8, W32(b, 0x114)), 0x0) & 4) {
        r = -(W32(b, 0x1B0) + (PC(1) << 4));
    } else {
        r = (PC(1) << 4) - W32(b, 0x1B0);
    }
    y = (PC(2) << 4) - 0x4000;
    GS_U32(0xAF8) = ((const gu32*)&lbl_8027A594)->v;
    GS_F32(0xAF0) = PPC_FMULS(lbl_8027A590.v, (f32)(s32)y);
    GS_F32(0xAF4) = PPC_FMULS(lbl_8027A590.v, (f32)(s32)r);
    GS_U32(0x460) = PC(3);
    z = PC(6);
    yy = PC(5);
    x = PC(4);
    GS_U32(0xAE0) = x;
    GS_U32(0xAE4) = yy;
    GS_U32(0xAE8) = z;
    S32(lbl_8022342C, 0x58) = 6;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 7;
}

/* evento 5 con ángulo: personaje c = b (descriptor = su +0x114) o, sin b, c = GameState +0x88C con el descriptor +0x888;
 * la matriz del hueco pc[0] (fn_80114B0C con el descriptor y el +0x3C de este, sin alternativa; en crudo) en +0x868, el
 * float pc[3]·0.1 (en doble y frsp) en los tres ángulos +0xAF0/+0xAF4/+0xAF8, pc[1] << 4 en +0x64, c en +0x860, pc[2]
 * << 4 en +0x68, el otro de c en +0x864, evento 5 en +0x58 y el +0x4 de c más 1 en +0x54. Sigue en pc + 4. */
unsigned int* fn_8011505C(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* a;
    u8* c;
    u32 mp, o, m, v;
    f32 f;

    (void)seq;
    if (b != NULL) {
        a = DP(u8, W32(b, 0x114));
        c = (u8*)b;
        mp = W32(a, 0x3C);
    } else {
        a = DP(u8, GS_U32(0x888));
        c = DP(u8, GS_U32(0x88C));
        mp = W32(a, 0x3C);
    }
    o = W32(c, 0x954);
    if (o == 0) o = W32(c, 0x40);
    m = GA_RAW(fn_80114B0C(a, DP(void, mp), (s32)PC(0), -1));
    GS_U32(0x868) = m;
    f = sev_dmul_rsp(lbl_8027A5A0.v, ((gf32*)pc)[3].v);
    GS_F32(0xAF0) = f;
    GS_F32(0xAF4) = f;
    GS_F32(0xAF8) = f;
    GS_U32(0x64) = PC(1) << 4;
    v = PC(2) << 4;
    GS_U32(0x860) = GADDR(c);
    GS_U32(0x68) = v;
    GS_U32(0x864) = o;
    v = W32(c, 0x4) + 1;
    S32(lbl_8022342C, 0x58) = 5;
    GS_U32(0x54) = v;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 4;
}

/* evento 5 sin operandos: b en +0x860 y su otro en +0x864. Sigue en el mismo pc. */
unsigned int* fn_80115834(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 o = W32(b, 0x954);

    (void)seq;
    if (o == 0) o = W32(b, 0x40);
    GS_U32(0x860) = GADDR(b);
    GS_U32(0x864) = o;
    S32(lbl_8022342C, 0x58) = 5;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc;
}

/* evento 4 entre los dos personajes: matriz = giro Y (seno y coseno de la entrada 0x5DE de la tabla) y traslación al
 * punto medio (K = 0.5) de los puntos de cada personaje (de la cadera, hueco 3, hacia la cabeza, hueco 6: JObj +0x50/
 * +0x60/+0x70 de los huecos de 0xB4 B de +0x3C del modelo +0x110; fmadds K·(cabeza − cadera) + cadera), con la y del
 * suelo (fn_80062090); copiada en GameState +0x960, que va en +0x864; pc[0] en +0x64, b en +0x860 y evento 4 en +0x58.
 * Sigue en pc + 1. */
unsigned int* fn_80115898(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* c = (u8*)b;
    u32 o = W32(c, 0x954), tb, h1, h2, j6a, j3a, j6b, j3b;
    gf32 m74[12], m44[12];   /* sp+0x74 y sp+0x44 */
    f32 k, ax, az, bx, bz, mx, mz, y;

    (void)seq;
    if (o == 0) o = W32(c, 0x40);
    PSMTXIdentity((f32*)(void*)m74);
    tb = lbl_8027703C.v;
    PSMTXRotTrig((f32*)(void*)m44, 0x59, DP(gf32, tb + 0x1778)->v, DP(gf32, tb + 0x5778)->v);
    PSMTXConcat((f32*)(void*)m44, (f32*)(void*)m74, (f32*)(void*)m74);
    h1 = W32(DP(u8, W32(c, 0x110)), 0x3C);
    h2 = W32(DP(u8, W32(DP(u8, o), 0x110)), 0x3C);
    j6a = DP(gu32, h1 + 0x4E0)->v;
    j3a = DP(gu32, h1 + 0x2C4)->v;
    j6b = DP(gu32, h2 + 0x4E0)->v;
    j3b = DP(gu32, h2 + 0x2C4)->v;
    k = lbl_8027A5B0.v;
    ax = PPC_FMADDS(k, PPC_FSUBS(DP(gf32, j6a + 0x50)->v, DP(gf32, j3a + 0x50)->v), DP(gf32, j3a + 0x50)->v);
    az = PPC_FMADDS(k, PPC_FSUBS(DP(gf32, j6a + 0x70)->v, DP(gf32, j3a + 0x70)->v), DP(gf32, j3a + 0x70)->v);
    bx = PPC_FMADDS(k, PPC_FSUBS(DP(gf32, j6b + 0x50)->v, DP(gf32, j3b + 0x50)->v), DP(gf32, j3b + 0x50)->v);
    bz = PPC_FMADDS(k, PPC_FSUBS(DP(gf32, j6b + 0x70)->v, DP(gf32, j3b + 0x70)->v), DP(gf32, j3b + 0x70)->v);
    mx = PPC_FMADDS(k, PPC_FSUBS(ax, bx), bx);
    mz = PPC_FMADDS(k, PPC_FSUBS(az, bz), bz);
    y = fn_80062090();
    PSMTXTrans((f32*)(void*)m44, mx, y, mz);
    PSMTXConcat((f32*)(void*)m44, (f32*)(void*)m74, (f32*)(void*)m74);
    PSMTXCopy((const f32*)(void*)m74, (f32*)(void*)(lbl_8022342C + 0x960));
    GS_U32(0x864) = GADDR(lbl_8022342C) + 0x960;
    GS_U32(0x64) = PC(0);
    GS_U32(0x860) = GADDR(b);
    S32(lbl_8022342C, 0x58) = 4;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 1;
}

/* evento 3 con vector: la matriz del hueco pc[0] (alternativa pc[1]; fn_80114B0C con el +0x114 de b y su +0x3C, en
 * crudo) en +0x864; sin su traslación, gira el vector pc[2..4]·0.1 (en doble y frsp) y lo deja en +0xAF0-+0xAF8; pc[5]
 * << 4 en +0x64, b en +0x860, −(pc[6] << 4) en +0x68 y evento 3 en +0x58. Sigue en pc + 7. */
unsigned int* fn_80115AE4(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* a = DP(u8, W32(b, 0x114));
    u32 m, v;
    gf32 mt[12], vc[3];   /* sp+0x14 y sp+0x8 */
    f32 x, y, z;

    (void)seq;
    m = GA_RAW(fn_80114B0C(a, DP(void, W32(a, 0x3C)), (s32)PC(0), (s32)PC(1)));
    GS_U32(0x864) = m;
    PSMTXCopy(DP(f32, m), (f32*)(void*)mt);
    mt[3].v = lbl_8027A5B4.v;
    mt[7].v = lbl_8027A5B4.v;
    mt[11].v = lbl_8027A5B4.v;
    z = ((gf32*)pc)[4].v;
    y = ((gf32*)pc)[3].v;
    x = ((gf32*)pc)[2].v;
    vc[2].v = sev_dmul_rsp(lbl_8027A5B8.v, z);
    vc[0].v = sev_dmul_rsp(lbl_8027A5B8.v, x);
    vc[1].v = sev_dmul_rsp(lbl_8027A5B8.v, y);
    PSMTXMultVec((const f32*)(void*)mt, (const void*)vc, (void*)vc);
    GS_U32(0xAF0) = ((gu32*)(void*)vc)[0].v;
    GS_U32(0xAF4) = ((gu32*)(void*)vc)[1].v;
    GS_U32(0xAF8) = ((gu32*)(void*)vc)[2].v;
    GS_U32(0x64) = PC(5) << 4;
    v = PC(6) << 4;
    GS_U32(0x860) = GADDR(b);
    GS_U32(0x68) = 0u - v;
    S32(lbl_8022342C, 0x58) = 3;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 7;
}
#undef GS_U32
#undef GS_F32

#undef PC
/* RKO (16/10/26 19:17) — T5.68 (personajes): fn_801154F4(c, i, a, e, f), desde el asm (una llamada desde transform_chr_model al
 * cambiar de forma, en tools/pad/chr_vs_kak_nej.pad y chr_vs_sik_cho.pad): evento 1 con cámara como scene_ev_cam pero con
 * argumentos en vez de operandos. GameState +0x860 = c; posición +0xAE0..+0xAE8 = traslación de la matriz del hueco i de c
 * (fn_80114B0C con su +0x114 y el +0x3C de este, sin alternativa; copias en crudo, sin comprobar NULL); ángulos
 * +0xAF8 = 0.0, +0xAF0 = K·(f32)(e·16 − 0x4000), +0xAF4 = K·(f32)r (K = 2π/65536; r = −(+0x1B0 de c + a·16) con el bit
 * 0x4 de la palabra 0 de su +0x114, y a·16 − +0x1B0 sin él); +0x460 = f; evento 1 en +0x58 con +0x54 = +0x4 de c + 1 y
 * mensaje 0x800 a las tareas de prioridad 0x10, una vez. */
void fn_801154F4(u8* c, s32 i, s32 a, s32 e, f32 f);

void fn_801154F4(u8* c, s32 i, s32 a, s32 e, f32 f) {
    u8* g = lbl_8022342C;
    u8* ap;
    u32 j, r, y;

    ((gu32*)(g + 0x860))->v = GADDR(c);
    ap = DP(u8, ((gu32*)(c + 0x114))->v);
    j = GADDR(fn_80114B0C(ap, DP(void, ((gu32*)(ap + 0x3C))->v), i, -1));
    ((gu32*)(g + 0xAE0))->v = DP(gu32, j + 0xC)->v;
    ((gu32*)(g + 0xAE4))->v = DP(gu32, j + 0x1C)->v;
    ((gu32*)(g + 0xAE8))->v = DP(gu32, j + 0x2C)->v;
    if (DP(gu32, ((gu32*)(c + 0x114))->v)->v & 4)
        r = 0u - (((gu32*)(c + 0x1B0))->v + ((u32)a << 4));
    else
        r = ((u32)a << 4) - ((gu32*)(c + 0x1B0))->v;
    y = ((u32)e << 4) - 0x4000u;
    ((gu32*)(g + 0xAF8))->v = ((const gu32*)(const void*)&lbl_8027A594)->v;
    ((gf32*)(g + 0xAF0))->v = PPC_FMULS(lbl_8027A590.v, (f32)(s32)y);
    ((gf32*)(g + 0x460))->v = f;
    ((gf32*)(g + 0xAF4))->v = PPC_FMULS(lbl_8027A590.v, (f32)(s32)r);
    ((gs32*)(g + 0x58))->v = 1;
    ((gu32*)(g + 0x54))->v = ((gu32*)(c + 0x4))->v + 1;
    TskSendMsgTOT(0x10, 0x800, 1);
}
#endif
