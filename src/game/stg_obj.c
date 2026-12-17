/* RKO (27/09/26 14:58) — RKO (27/09/26 14:58) — T5.36: trozo de una TU sin nombre (0x800D40B4-0x800D6670, G4NJDA; lo sigue seq_scene.c): cámaras de la escena (tabla lbl_80242D40, 0x18 B por cámara: CObj en +0x34, datos en +0x30), luces (GObj con LObj) y colocación de los personajes desde la VM (grupo 0x61). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void F_LoadMalloc();
void HSD_CObjAlloc();
void HSD_CObjGetScissor();
void HSD_CObjGetViewportf();
void HSD_CObjLoadDesc();
void HSD_CObjSetEyePosition();
void HSD_CObjSetFar();
void HSD_CObjSetFlags();
void HSD_CObjSetInterest();
void HSD_CObjSetNear();
void HSD_CObjSetOrtho();
void HSD_CObjSetPerspective();
void HSD_CObjSetProjectionType();
void HSD_CObjSetRoll();
void HSD_CObjSetScissorx4();
void HSD_CObjSetViewportfx4();
void HSD_LObjLoadDesc();
void SLIB_M_Free__FUlPv();
void TskFree();
void TskSetPrevMalloc();
void __shl2i();
void fn_8001D8E4();
void fn_8001EC94();
void fn_80020010();
void fn_8002009C();
void fn_80024530();
void fn_80024ADC();
void fn_80025EC8();
void fn_80026734();
void fn_80026B5C();
void fn_800290B8();
void fn_80056558();
void fn_80064120();
void fn_800655C4();
void fn_8006593C();
void fn_8006BBF0();
void fn_800828E8();
void fn_800A0504();
void fn_800D3CC0();
void fn_800D3F3C();
void fn_800DD254();
void fn_800DD49C();
void fn_800DD7F8();
void fn_801D7D88();
void fn_801D7E68();
void fn_801D8520();
void fn_801D86B8();
void fn_801D8E70();
void fn_801D8F38();
void get_lpCTD();
extern u8 jumptable_80211048[];
extern u8 jumptable_80211074[];
extern u8 lbl_80202128[];
extern u8 lbl_80210C88[];
extern u8 lbl_80210D84[];
extern u8 lbl_802110E0[];
extern u8 lbl_80222BA8[];
extern u8 lbl_80222EB0[];
extern u8 lbl_80222FB0[];
extern u8 lbl_80224B58[];
extern u8 lbl_802261D8[];
extern u8 lbl_80242BC8[];
extern u8 lbl_80242D40[];
extern u8 lbl_80277AC2[1];
extern u8 lbl_80277AC3[5];
extern const gf64 lbl_80279C48;
extern const gf32 lbl_80279C5C;
extern const gf32 lbl_80279C60;
extern const gf32 lbl_80279C64;
extern const u8 lbl_80279C68[3];
extern const gf32 lbl_80279C6C;
extern const gf32 lbl_80279C70;
extern const gf32 lbl_80279C74;
extern const gf64 lbl_80279C78;
extern const gf64 lbl_80279C80;
extern const gf64 lbl_80279C88;
extern const gf32 lbl_80279C90;
extern const gf64 lbl_80279C98;
extern const gf64 lbl_80279CA0;
extern const gf32 lbl_80279CA8;
extern const gf32 lbl_80279CAC;
extern const gf32 lbl_80279CB0;
extern const gf32 lbl_80279CB4;
extern const gf32 lbl_80279CB8;
extern const gf32 lbl_80279CBC;
extern const gf32 lbl_80279CC0;
extern const gf32 lbl_80279CC4;
void memset();
void print_text_to_screen();
void call_zz_80014968_1();
void fn_800D40D4();
void fn_800D41B8();
void fn_800D4248();
void fn_800D434C();
void fn_800D47A4();
void fn_800D47BC();
void fn_800D47D0();
void fn_800D49A4();
void fn_800D4ACC();
void fn_800D4C54();
void fn_800D4DDC();
void fn_800D4F64();
void fn_800D5198();
void fn_800D56C4();
void fn_800D5710();
void fn_800D577C();
void fn_800D57C8();
void fn_800D58E4();
void fn_800D59B0();
void fn_800D5A50();
void fn_800D5AF0();
void fn_800D5BA0();
void fn_800D5BC8();
void fn_800D5C3C();
void fn_800D5C54();
void fn_800D5C6C();
void fn_800D5CB0();
void fn_800D5CE4();
void fn_800D5D48();
void fn_800D5E14();
void fn_800D5F74();
void fn_800D605C();
void fn_800D6248();
void fn_800D6468();
void fn_800D6490();
void fn_800D64BC();
void fn_800D64E4();
void fn_800D65F8();

asm void call_zz_80014968_1() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl TskFree
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D40D4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    li r3, 0x0
    beq lbl_800D4114
    clrlwi. r0, r4, 31
    beq lbl_800D410C
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x0(r31)
    b lbl_800D41A4
lbl_800D410C:
    li r3, 0x0
    b lbl_800D41A4
lbl_800D4114:
    lwz r5, 0x0(r31)
    cmpwi r5, 0x1
    beq lbl_800D4134
    bge lbl_800D4128
    b lbl_800D414C
lbl_800D4128:
    cmpwi r5, 0xf2
    bge lbl_800D414C
    b lbl_800D414C
lbl_800D4134:
    lis r4, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r4)
    cmpwi r0, 0x0
    beq lbl_800D414C
    li r3, 0x0
    b lbl_800D41A4
lbl_800D414C:
    cmpwi r5, 0xf0
    beq lbl_800D4188
    bge lbl_800D4170
    cmpwi r5, 0x1
    beq lbl_800D41A4
    bge lbl_800D41A4
    cmpwi r5, 0x0
    bge lbl_800D417C
    b lbl_800D41A4
lbl_800D4170:
    cmpwi r5, 0xf2
    bge lbl_800D41A4
    b lbl_800D4190
lbl_800D417C:
    li r0, 0xf8
    stw r0, 0x0(r31)
    b lbl_800D41A4
lbl_800D4188:
    li r0, 0xf1
    stw r0, 0x0(r31)
lbl_800D4190:
    lwz r3, 0x4(r31)
    bl fn_801D7E68
    li r0, -0x1
    li r3, 0x1
    stw r0, 0x0(r31)
lbl_800D41A4:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D41B8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, fn_800D40D4@ha
    stw r0, 0x24(r1)
    addi r0, r5, fn_800D40D4@l
    li r5, 0xc
    stw r31, 0x1c(r1)
    mr r31, r3
    li r3, 0x5
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r4
    mr r4, r0
    bl TskSetPrevMalloc
    mr. r30, r3
    beq lbl_800D422C
    mr r4, r31
    bl fn_800D3F3C
    mr r31, r3
    li r3, 0x0
    bl fn_800D3CC0
    mr r3, r30
    li r4, 0x0
    li r5, 0xc
    bl memset
    li r0, 0x0
    stw r0, 0x0(r30)
    stw r31, 0x4(r30)
    stw r29, 0x8(r30)
lbl_800D422C:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800D4248() {
    nofralloc
    stwu r1, -0x20(r1)
    lis r5, 0x6666
    addi r7, r5, 0x6667
    li r9, 0x0
    addi r8, r1, 0x8
    b lbl_800D4290
lbl_800D4260:
    mulhw r0, r7, r4
    addi r9, r9, 0x1
    srawi r5, r0, 2
    srwi r6, r5, 31
    srawi r0, r0, 2
    add r5, r5, r6
    mulli r6, r5, 0xa
    srwi r5, r0, 31
    subf r6, r6, r4
    add r4, r0, r5
    stb r6, 0x0(r8)
    addi r8, r8, 0x1
lbl_800D4290:
    cmpwi r4, 0x0
    bgt lbl_800D4260
    subic. r4, r9, 0x1
    addi r8, r1, 0x8
    li r5, 0x82
    add r8, r8, r4
    addi r4, r4, 0x1
    blt lbl_800D4344
    srwi. r0, r4, 2
    mtctr r0
    beq lbl_800D4320
lbl_800D42BC:
    lbz r7, 0x0(r8)
    extsb r6, r7
    lbz r7, -0x1(r8)
    addi r0, r6, 0x4f
    stb r0, 0x1(r3)
    extsb r6, r7
    addi r0, r6, 0x4f
    lbz r7, -0x2(r8)
    stb r5, 0x0(r3)
    extsb r6, r7
    lbz r7, -0x3(r8)
    stb r0, 0x3(r3)
    addi r0, r6, 0x4f
    extsb r6, r7
    subi r8, r8, 0x4
    stb r5, 0x2(r3)
    stb r0, 0x5(r3)
    addi r0, r6, 0x4f
    stb r5, 0x4(r3)
    stb r0, 0x7(r3)
    stb r5, 0x6(r3)
    addi r3, r3, 0x8
    bdnz lbl_800D42BC
    andi. r4, r4, 0x3
    beq lbl_800D4344
lbl_800D4320:
    mtctr r4
lbl_800D4324:
    lbz r7, 0x0(r8)
    subi r8, r8, 0x1
    extsb r6, r7
    addi r0, r6, 0x4f
    stb r0, 0x1(r3)
    stb r5, 0x0(r3)
    addi r3, r3, 0x2
    bdnz lbl_800D4324
lbl_800D4344:
    addi r1, r1, 0x20
    blr
}

asm void fn_800D434C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, lbl_80210C88@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    addi r31, r5, lbl_80210C88@l
    stw r30, 0x8(r1)
    mr r30, r3
    mr r3, r4
    mr r4, r30
    bl fn_80056558
    cmplwi r30, 0xa
    li r5, 0x0
    bgt lbl_800D4788
    lis r4, jumptable_80211048@ha
    slwi r0, r30, 2
    addi r4, r4, jumptable_80211048@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    addi r4, r31, 0x24
    lwz r0, 0x10(r3)
    lwz r3, 0x0(r4)
    li r5, 0x0
    cmplw r3, r0
    ble lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x1
    cmplw r3, r0
    ble lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x2
    cmplw r3, r0
    ble lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x3
    cmplw r3, r0
    ble lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x4
    cmplw r3, r0
    ble lbl_800D4788
    lwz r3, 0x4(r4)
    li r5, 0x5
    cmplw r3, r0
    ble lbl_800D4788
    li r5, 0x6
    b lbl_800D4788
    addi r4, r31, 0x3c
    lwz r0, 0x1c(r3)
    lwz r3, 0x0(r4)
    li r5, 0x0
    cmpw r3, r0
    ble lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x1
    cmpw r3, r0
    ble lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x2
    cmpw r3, r0
    ble lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x3
    cmpw r3, r0
    ble lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x4
    cmpw r3, r0
    ble lbl_800D4788
    lwz r3, 0x4(r4)
    li r5, 0x5
    cmpw r3, r0
    ble lbl_800D4788
    li r5, 0x6
    b lbl_800D4788
    addi r4, r31, 0x54
    lwz r0, 0x1c(r3)
    lwz r3, 0x0(r4)
    li r5, 0x0
    cmpw r3, r0
    ble lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x1
    cmpw r3, r0
    ble lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x2
    cmpw r3, r0
    ble lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x3
    cmpw r3, r0
    ble lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x4
    cmpw r3, r0
    ble lbl_800D4788
    lwz r3, 0x4(r4)
    li r5, 0x5
    cmpw r3, r0
    ble lbl_800D4788
    li r5, 0x6
    b lbl_800D4788
    addi r4, r31, 0x6c
    lwz r0, 0x14(r3)
    lwz r3, 0x0(r4)
    li r5, 0x0
    cmpw r3, r0
    bgt lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x1
    cmpw r3, r0
    bgt lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x2
    cmpw r3, r0
    bgt lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x3
    cmpw r3, r0
    bgt lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x4
    cmpw r3, r0
    bgt lbl_800D4788
    lwz r3, 0x4(r4)
    li r5, 0x5
    cmpw r3, r0
    bgt lbl_800D4788
    li r5, 0x6
    b lbl_800D4788
    addi r4, r31, 0xcc
    lwz r0, 0x1c(r3)
    lwz r3, 0x0(r4)
    li r5, 0x0
    cmpw r3, r0
    ble lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x1
    cmpw r3, r0
    ble lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x2
    cmpw r3, r0
    ble lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x3
    cmpw r3, r0
    ble lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x4
    cmpw r3, r0
    ble lbl_800D4788
    lwz r3, 0x4(r4)
    li r5, 0x5
    cmpw r3, r0
    ble lbl_800D4788
    li r5, 0x6
    b lbl_800D4788
    addi r4, r31, 0x9c
    lwz r0, 0x10(r3)
    lwz r3, 0x0(r4)
    li r5, 0x0
    cmplw r3, r0
    ble lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x1
    cmplw r3, r0
    ble lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x2
    cmplw r3, r0
    ble lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x3
    cmplw r3, r0
    ble lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x4
    cmplw r3, r0
    ble lbl_800D4788
    lwz r3, 0x4(r4)
    li r5, 0x5
    cmplw r3, r0
    ble lbl_800D4788
    li r5, 0x6
    b lbl_800D4788
    addi r4, r31, 0xe4
    lwz r0, 0x1c(r3)
    lwz r3, 0x0(r4)
    li r5, 0x0
    cmpw r3, r0
    ble lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x1
    cmpw r3, r0
    ble lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x2
    cmpw r3, r0
    ble lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x3
    cmpw r3, r0
    ble lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x4
    cmpw r3, r0
    ble lbl_800D4788
    lwz r3, 0x4(r4)
    li r5, 0x5
    cmpw r3, r0
    ble lbl_800D4788
    li r5, 0x6
    b lbl_800D4788
    addi r4, r31, 0xb4
    lwz r0, 0x10(r3)
    lwz r3, 0x0(r4)
    li r5, 0x0
    cmplw r3, r0
    ble lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x1
    cmplw r3, r0
    ble lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x2
    cmplw r3, r0
    ble lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x3
    cmplw r3, r0
    ble lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x4
    cmplw r3, r0
    ble lbl_800D4788
    lwz r3, 0x4(r4)
    li r5, 0x5
    cmplw r3, r0
    ble lbl_800D4788
    li r5, 0x6
    b lbl_800D4788
    addi r4, r31, 0x84
    lwz r0, 0x14(r3)
    lwz r3, 0x0(r4)
    li r5, 0x0
    cmpw r3, r0
    bgt lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x1
    cmpw r3, r0
    bgt lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x2
    cmpw r3, r0
    bgt lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x3
    cmpw r3, r0
    bgt lbl_800D4788
    lwzu r3, 0x4(r4)
    li r5, 0x4
    cmpw r3, r0
    bgt lbl_800D4788
    lwz r3, 0x4(r4)
    li r5, 0x5
    cmpw r3, r0
    bgt lbl_800D4788
    li r5, 0x6
lbl_800D4788:
    lwz r0, 0x14(r1)
    mr r3, r5
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D47A4() {
    nofralloc
    lis r4, lbl_80242BC8@ha
    slwi r0, r3, 3
    addi r3, r4, lbl_80242BC8@l
    add r3, r3, r0
    lwz r3, 0x4(r3)
    blr
}

asm void fn_800D47BC() {
    nofralloc
    lis r4, lbl_80242BC8@ha
    slwi r0, r3, 3
    addi r3, r4, lbl_80242BC8@l
    lwzx r3, r3, r0
    blr
}

asm void fn_800D47D0() {
    nofralloc
    stwu r1, -0xc0(r1)
    mflr r0
    stw r0, 0xc4(r1)
    stfd f31, 0xb0(r1)
    psq_st f31, 0xb8(r1), 0, 0
    stfd f30, 0xa0(r1)
    psq_st f30, 0xa8(r1), 0, 0
    stfd f29, 0x90(r1)
    psq_st f29, 0x98(r1), 0, 0
    stfd f28, 0x80(r1)
    psq_st f28, 0x88(r1), 0, 0
    stfd f27, 0x70(r1)
    psq_st f27, 0x78(r1), 0, 0
    stmw r25, 0x54(r1)
    lwz r27, 0x0(r3)
    li r3, 0x50
    li r4, 0x230
    li r5, 0x50
    lwz r26, 0xec(r27)
    li r6, 0x190
    bl fn_800828E8
    lis r4, lbl_80242BC8@ha
    lis r3, lbl_80210D84@ha
    addi r4, r4, lbl_80242BC8@l
    lfs f29, lbl_80279C5C(r2)
    lfs f30, lbl_80279C60(r2)
    addi r29, r4, 0x8
    lfs f31, lbl_80279C64(r2)
    addi r31, r3, lbl_80210D84@l
    lfd f27, lbl_80279C48(r2)
    li r25, 0x1
    lfs f28, lbl_80279C6C(r2)
    li r28, 0x0
    lis r30, 0x4330
    b lbl_800D494C
lbl_800D485C:
    xoris r0, r28, 0x8000
    lfs f0, 0x40(r27)
    stw r0, 0x24(r1)
    li r5, 0x18
    fadds f1, f30, f0
    lfs f0, 0x3c(r27)
    stw r30, 0x20(r1)
    li r6, 0x18
    fadds f2, f29, f0
    lwz r0, 0x0(r29)
    lfd f0, 0x20(r1)
    fsubs f1, f1, f31
    fctiwz f2, f2
    slwi r0, r0, 2
    fsubs f0, f0, f27
    add r3, r31, r0
    lwz r9, -0x4(r3)
    stfd f2, 0x18(r1)
    fadds f0, f1, f0
    li r7, -0x1
    lwz r3, 0x1c(r1)
    la r8, lbl_80279C68(r2)
    fctiwz f0, f0
    stfd f0, 0x28(r1)
    lwz r4, 0x2c(r1)
    crclr 6
    bl print_text_to_screen
    lwz r3, 0x4(r29)
    xoris r0, r28, 0x8000
    li r5, 0x0
    li r4, 0x2
    stw r3, 0x8(r1)
    li r3, 0x8f
    li r6, 0x10
    li r7, 0x20
    stw r5, 0xc(r1)
    li r8, 0x64
    li r9, 0x64
    li r10, -0x1
    stw r5, 0x10(r1)
    stw r4, 0x14(r1)
    lfs f0, 0x40(r27)
    stw r0, 0x3c(r1)
    fadds f1, f30, f0
    lfs f0, 0x3c(r27)
    stw r30, 0x38(r1)
    fadds f2, f28, f0
    lfd f0, 0x38(r1)
    fsubs f0, f0, f27
    fctiwz f2, f2
    fadds f0, f1, f0
    stfd f2, 0x30(r1)
    fctiwz f0, f0
    lwz r4, 0x34(r1)
    stfd f0, 0x40(r1)
    lwz r5, 0x44(r1)
    bl fn_800DD49C
    addi r29, r29, 0x8
    addi r25, r25, 0x1
    addi r28, r28, 0x40
lbl_800D494C:
    cmplw r25, r26
    ble lbl_800D485C
    li r3, 0x0
    li r4, 0x280
    li r5, 0x0
    li r6, 0x1e0
    bl fn_800828E8
    psq_l f31, 0xb8(r1), 0, 0
    lfd f31, 0xb0(r1)
    psq_l f30, 0xa8(r1), 0, 0
    lfd f30, 0xa0(r1)
    psq_l f29, 0x98(r1), 0, 0
    lfd f29, 0x90(r1)
    psq_l f28, 0x88(r1), 0, 0
    lfd f28, 0x80(r1)
    psq_l f27, 0x78(r1), 0, 0
    lfd f27, 0x70(r1)
    lmw r25, 0x54(r1)
    lwz r0, 0xc4(r1)
    mtlr r0
    addi r1, r1, 0xc0
    blr
}

asm void fn_800D49A4() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    li r4, 0x230
    li r5, 0x50
    stw r0, 0x44(r1)
    li r6, 0x190
    stw r31, 0x3c(r1)
    stw r30, 0x38(r1)
    lwz r30, 0x0(r3)
    li r3, 0x50
    lwz r31, 0xec(r30)
    bl fn_800828E8
    mr r3, r31
    li r4, 0x3
    bl fn_80056558
    lfs f1, lbl_80279C60(r2)
    mr r31, r3
    lfs f0, 0x40(r30)
    lis r3, lbl_80210D84@ha
    lha r0, 0x20(r31)
    addi r3, r3, lbl_80210D84@l
    fadds f1, f1, f0
    lfs f0, lbl_80279C64(r2)
    lfs f3, lbl_80279C70(r2)
    slwi r0, r0, 2
    lfs f2, 0x3c(r30)
    add r3, r3, r0
    fadds f2, f3, f2
    lwz r9, -0x4(r3)
    fsubs f0, f1, f0
    li r5, 0x18
    li r6, 0x18
    li r7, -0x1
    fctiwz f1, f2
    la r8, lbl_80279C68(r2)
    fctiwz f0, f0
    stfd f1, 0x10(r1)
    stfd f0, 0x18(r1)
    lwz r3, 0x14(r1)
    lwz r4, 0x1c(r1)
    crclr 6
    bl print_text_to_screen
    li r0, 0x0
    lfs f3, lbl_80279C6C(r2)
    stw r0, 0x8(r1)
    li r3, 0x8f
    lfs f1, lbl_80279C60(r2)
    li r6, 0x10
    lfs f2, 0x3c(r30)
    li r7, 0x20
    lfs f0, 0x40(r30)
    li r8, -0x1
    fadds f2, f3, f2
    lwz r9, 0x14(r31)
    fadds f0, f1, f0
    li r10, 0x0
    fctiwz f1, f2
    fctiwz f0, f0
    stfd f1, 0x20(r1)
    stfd f0, 0x28(r1)
    lwz r4, 0x24(r1)
    lwz r5, 0x2c(r1)
    bl fn_800DD254
    li r3, 0x0
    li r4, 0x280
    li r5, 0x0
    li r6, 0x1e0
    bl fn_800828E8
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_800D4ACC() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    li r4, 0x230
    li r5, 0x50
    stw r0, 0x54(r1)
    li r6, 0x190
    stw r31, 0x4c(r1)
    stw r30, 0x48(r1)
    lwz r30, 0x0(r3)
    li r3, 0x50
    lwz r31, 0xec(r30)
    bl fn_800828E8
    mr r3, r31
    li r4, 0x5
    bl fn_80056558
    lfs f1, lbl_80279C60(r2)
    mr r31, r3
    lfs f0, 0x40(r30)
    lis r3, lbl_80210D84@ha
    lha r0, 0x20(r31)
    addi r3, r3, lbl_80210D84@l
    fadds f1, f1, f0
    lfs f0, lbl_80279C64(r2)
    lfs f3, lbl_80279C70(r2)
    slwi r0, r0, 2
    lfs f2, 0x3c(r30)
    add r3, r3, r0
    fadds f2, f3, f2
    lwz r9, -0x4(r3)
    fsubs f0, f1, f0
    li r5, 0x18
    li r6, 0x18
    li r7, -0x1
    fctiwz f1, f2
    la r8, lbl_80279C68(r2)
    fctiwz f0, f0
    stfd f1, 0x18(r1)
    stfd f0, 0x20(r1)
    lwz r3, 0x1c(r1)
    lwz r4, 0x24(r1)
    crclr 6
    bl print_text_to_screen
    lwz r4, 0x1c(r31)
    li r0, 0x0
    lfs f3, lbl_80279C6C(r2)
    li r3, 0x8f
    stw r4, 0x8(r1)
    li r6, 0x10
    lfs f1, lbl_80279C60(r2)
    li r7, 0x20
    stw r0, 0xc(r1)
    li r8, 0x64
    li r9, 0x64
    li r10, -0x1
    stw r0, 0x10(r1)
    lfs f2, 0x3c(r30)
    lfs f0, 0x40(r30)
    fadds f2, f3, f2
    fadds f0, f1, f0
    fctiwz f1, f2
    fctiwz f0, f0
    stfd f1, 0x28(r1)
    stfd f0, 0x30(r1)
    lwz r4, 0x2c(r1)
    lwz r5, 0x34(r1)
    bl fn_800DD7F8
    lfs f1, lbl_80279C60(r2)
    li r5, 0x18
    lfs f0, 0x40(r30)
    li r6, 0x18
    lfs f3, lbl_80279C74(r2)
    li r7, -0x1
    lfs f2, 0x3c(r30)
    fadds f1, f1, f0
    lfs f0, lbl_80279C64(r2)
    la r8, lbl_80279C68(r2)
    fadds f2, f3, f2
    la r9, lbl_80279C78(r2)
    fsubs f0, f1, f0
    fctiwz f1, f2
    fctiwz f0, f0
    stfd f1, 0x38(r1)
    stfd f0, 0x40(r1)
    lwz r3, 0x3c(r1)
    lwz r4, 0x44(r1)
    crclr 6
    bl print_text_to_screen
    li r3, 0x0
    li r4, 0x280
    li r5, 0x0
    li r6, 0x1e0
    bl fn_800828E8
    lwz r0, 0x54(r1)
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_800D4C54() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    li r4, 0x230
    li r5, 0x50
    stw r0, 0x54(r1)
    li r6, 0x190
    stw r31, 0x4c(r1)
    stw r30, 0x48(r1)
    lwz r30, 0x0(r3)
    li r3, 0x50
    lwz r31, 0xec(r30)
    bl fn_800828E8
    mr r3, r31
    li r4, 0x2
    bl fn_80056558
    lfs f1, lbl_80279C60(r2)
    mr r31, r3
    lfs f0, 0x40(r30)
    lis r3, lbl_80210D84@ha
    lha r0, 0x20(r31)
    addi r3, r3, lbl_80210D84@l
    fadds f1, f1, f0
    lfs f0, lbl_80279C64(r2)
    lfs f3, lbl_80279C70(r2)
    slwi r0, r0, 2
    lfs f2, 0x3c(r30)
    add r3, r3, r0
    fadds f2, f3, f2
    lwz r9, -0x4(r3)
    fsubs f0, f1, f0
    li r5, 0x18
    li r6, 0x18
    li r7, -0x1
    fctiwz f1, f2
    la r8, lbl_80279C68(r2)
    fctiwz f0, f0
    stfd f1, 0x18(r1)
    stfd f0, 0x20(r1)
    lwz r3, 0x1c(r1)
    lwz r4, 0x24(r1)
    crclr 6
    bl print_text_to_screen
    lwz r4, 0x1c(r31)
    li r0, 0x0
    lfs f3, lbl_80279C6C(r2)
    li r3, 0x8f
    stw r4, 0x8(r1)
    li r6, 0x10
    lfs f1, lbl_80279C60(r2)
    li r7, 0x20
    stw r0, 0xc(r1)
    li r8, 0x64
    li r9, 0x64
    li r10, -0x1
    stw r0, 0x10(r1)
    lfs f2, 0x3c(r30)
    lfs f0, 0x40(r30)
    fadds f2, f3, f2
    fadds f0, f1, f0
    fctiwz f1, f2
    fctiwz f0, f0
    stfd f1, 0x28(r1)
    stfd f0, 0x30(r1)
    lwz r4, 0x2c(r1)
    lwz r5, 0x34(r1)
    bl fn_800DD7F8
    lfs f1, lbl_80279C60(r2)
    li r5, 0x18
    lfs f0, 0x40(r30)
    li r6, 0x18
    lfs f3, lbl_80279C74(r2)
    li r7, -0x1
    lfs f2, 0x3c(r30)
    fadds f1, f1, f0
    lfs f0, lbl_80279C64(r2)
    la r8, lbl_80279C68(r2)
    fadds f2, f3, f2
    la r9, lbl_80279C80(r2)
    fsubs f0, f1, f0
    fctiwz f1, f2
    fctiwz f0, f0
    stfd f1, 0x38(r1)
    stfd f0, 0x40(r1)
    lwz r3, 0x3c(r1)
    lwz r4, 0x44(r1)
    crclr 6
    bl print_text_to_screen
    li r3, 0x0
    li r4, 0x280
    li r5, 0x0
    li r6, 0x1e0
    bl fn_800828E8
    lwz r0, 0x54(r1)
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_800D4DDC() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    li r4, 0x230
    li r5, 0x50
    stw r0, 0x54(r1)
    li r6, 0x190
    stw r31, 0x4c(r1)
    stw r30, 0x48(r1)
    lwz r30, 0x0(r3)
    li r3, 0x50
    lwz r31, 0xec(r30)
    bl fn_800828E8
    mr r3, r31
    li r4, 0x4
    bl fn_80056558
    lfs f1, lbl_80279C60(r2)
    mr r31, r3
    lfs f0, 0x40(r30)
    lis r3, lbl_80210D84@ha
    lha r0, 0x20(r31)
    addi r3, r3, lbl_80210D84@l
    fadds f1, f1, f0
    lfs f0, lbl_80279C64(r2)
    lfs f3, lbl_80279C70(r2)
    slwi r0, r0, 2
    lfs f2, 0x3c(r30)
    add r3, r3, r0
    fadds f2, f3, f2
    lwz r9, -0x4(r3)
    fsubs f0, f1, f0
    li r5, 0x18
    li r6, 0x18
    li r7, -0x1
    fctiwz f1, f2
    la r8, lbl_80279C68(r2)
    fctiwz f0, f0
    stfd f1, 0x18(r1)
    stfd f0, 0x20(r1)
    lwz r3, 0x1c(r1)
    lwz r4, 0x24(r1)
    crclr 6
    bl print_text_to_screen
    lwz r4, 0x10(r31)
    li r0, 0x0
    lfs f3, lbl_80279C6C(r2)
    li r3, 0x8f
    stw r4, 0x8(r1)
    li r6, 0x10
    lfs f1, lbl_80279C60(r2)
    li r7, 0x20
    stw r0, 0xc(r1)
    li r8, 0x64
    li r9, 0x64
    li r10, -0x1
    stw r0, 0x10(r1)
    lfs f2, 0x3c(r30)
    lfs f0, 0x40(r30)
    fadds f2, f3, f2
    fadds f0, f1, f0
    fctiwz f1, f2
    fctiwz f0, f0
    stfd f1, 0x28(r1)
    stfd f0, 0x30(r1)
    lwz r4, 0x2c(r1)
    lwz r5, 0x34(r1)
    bl fn_800DD7F8
    lfs f1, lbl_80279C60(r2)
    li r5, 0x18
    lfs f0, 0x40(r30)
    li r6, 0x18
    lfs f3, lbl_80279C74(r2)
    li r7, -0x1
    lfs f2, 0x3c(r30)
    fadds f1, f1, f0
    lfs f0, lbl_80279C64(r2)
    la r8, lbl_80279C68(r2)
    fadds f2, f3, f2
    la r9, lbl_80279C88(r2)
    fsubs f0, f1, f0
    fctiwz f1, f2
    fctiwz f0, f0
    stfd f1, 0x38(r1)
    stfd f0, 0x40(r1)
    lwz r3, 0x3c(r1)
    lwz r4, 0x44(r1)
    crclr 6
    bl print_text_to_screen
    li r3, 0x0
    li r4, 0x280
    li r5, 0x0
    li r6, 0x1e0
    bl fn_800828E8
    lwz r0, 0x54(r1)
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_800D4F64() {
    nofralloc
    stwu r1, -0x20(r1)
    lis r5, lbl_80210C88@ha
    addi r5, r5, lbl_80210C88@l
    li r8, 0x27
    stmw r27, 0xc(r1)
    addi r7, r5, 0x20c
    addi r6, r5, 0x158
    li r0, 0x0
    addi r7, r7, 0x4
    li r12, 0x1
    addi r6, r6, 0x4
    mr r10, r7
    mr r11, r6
    mtctr r8
lbl_800D4F9C:
    cmpwi r12, 0x21
    lwz r8, 0x0(r10)
    bge lbl_800D4FD0
    and. r8, r3, r8
    beq lbl_800D4FF4
    lwz r9, 0x0(r11)
    lis r8, lbl_80224B58@ha
    addi r8, r8, lbl_80224B58@l
    mulli r9, r9, 0xe
    add r8, r8, r9
    lhz r8, 0x1398(r8)
    add r0, r0, r8
    b lbl_800D4FF4
lbl_800D4FD0:
    and. r8, r4, r8
    beq lbl_800D4FF4
    lwz r9, 0x0(r11)
    lis r8, lbl_80224B58@ha
    addi r8, r8, lbl_80224B58@l
    mulli r9, r9, 0xe
    add r8, r8, r9
    lhz r8, 0x1398(r8)
    add r0, r0, r8
lbl_800D4FF4:
    addi r10, r10, 0x4
    addi r11, r11, 0x4
    addi r12, r12, 0x1
    bdnz lbl_800D4F9C
    li r9, 0x27
    li r8, 0x1
    li r10, 0x1
    li r11, 0x8
    mtctr r9
lbl_800D5018:
    cmpwi r8, 0x21
    lwz r9, 0x0(r6)
    lwz r12, 0x0(r7)
    bge lbl_800D506C
    and. r12, r3, r12
    beq lbl_800D50AC
    mulli r30, r9, 0xe
    lis r12, lbl_80224B58@ha
    lis r31, lbl_80242BC8@ha
    addi r12, r12, lbl_80224B58@l
    add r12, r12, r30
    addi r10, r10, 0x1
    addi r30, r31, lbl_80242BC8@l
    lhz r12, 0x1398(r12)
    add r30, r30, r11
    addi r11, r11, 0x8
    stw r9, 0x0(r30)
    mulli r9, r12, 0x2710
    divwu r9, r9, r0
    stw r9, 0x4(r30)
    b lbl_800D50AC
lbl_800D506C:
    and. r12, r4, r12
    beq lbl_800D50AC
    mulli r31, r9, 0xe
    lis r12, lbl_80224B58@ha
    lis r30, lbl_80242BC8@ha
    addi r12, r12, lbl_80224B58@l
    add r12, r12, r31
    addi r10, r10, 0x1
    addi r31, r30, lbl_80242BC8@l
    lhz r12, 0x1398(r12)
    add r30, r31, r11
    addi r11, r11, 0x8
    stw r9, 0x0(r30)
    mulli r9, r12, 0x2710
    divwu r9, r9, r0
    stw r9, 0x4(r30)
lbl_800D50AC:
    addi r6, r6, 0x4
    addi r7, r7, 0x4
    addi r8, r8, 0x1
    bdnz lbl_800D5018
    lis r4, lbl_80242BC8@ha
    subi r3, r10, 0x1
    addi r7, r4, lbl_80242BC8@l
    li r28, 0x1
    addi r11, r7, 0x8
    b lbl_800D516C
lbl_800D50D4:
    addi r27, r28, 0x1
    addi r9, r11, 0x4
    slwi r4, r27, 3
    subf r0, r27, r10
    add r8, r7, r4
    mtctr r0
    cmplw r27, r10
    bge lbl_800D5164
lbl_800D50F4:
    lwz r12, 0x0(r9)
    lwz r30, 0x4(r8)
    cmplw r12, r30
    bge lbl_800D5124
    lwz r4, 0x0(r11)
    lwz r0, 0x0(r8)
    stw r0, 0x0(r11)
    lwz r0, 0x4(r8)
    stw r0, 0x0(r9)
    stw r4, 0x0(r8)
    stw r12, 0x4(r8)
    b lbl_800D5158
lbl_800D5124:
    lwz r31, 0x0(r11)
    addi r6, r5, 0x2b8
    lwz r29, 0x0(r8)
    slwi r4, r31, 2
    slwi r0, r29, 2
    lwzx r4, r6, r4
    lwzx r0, r6, r0
    cmpw r4, r0
    ble lbl_800D5158
    cmplw r12, r30
    bne lbl_800D5158
    stw r29, 0x0(r11)
    stw r31, 0x0(r8)
lbl_800D5158:
    addi r8, r8, 0x8
    addi r27, r27, 0x1
    bdnz lbl_800D50F4
lbl_800D5164:
    addi r11, r11, 0x8
    addi r28, r28, 0x1
lbl_800D516C:
    cmplw r28, r3
    blt lbl_800D50D4
    li r3, 0x24
    subfic r0, r3, 0x28
    mtctr r0
    cmpwi r3, 0x28
    bge lbl_800D518C
lbl_800D5188:
    bdnz lbl_800D5188
lbl_800D518C:
    lmw r27, 0xc(r1)
    addi r1, r1, 0x20
    blr
}

asm void fn_800D5198() {
    nofralloc
    cmplwi r3, 0xa
    lis r4, lbl_80210C88@ha
    lis r5, lbl_802261D8@ha
    li r7, 0x0
    addi r4, r4, lbl_80210C88@l
    addi r6, r5, lbl_802261D8@l
    bgt lbl_800D56BC
    lis r5, jumptable_80211074@ha
    slwi r3, r3, 2
    addi r5, r5, jumptable_80211074@l
    lwzx r3, r5, r3
    mtctr r3
    bctr
    lha r3, 0x152(r6)
    cmpwi r3, 0x2
    bne lbl_800D51DC
    lwz r0, 0x17c(r6)
lbl_800D51DC:
    lha r3, 0x40e(r6)
    cmpwi r3, 0x2
    bne lbl_800D51EC
    lwz r0, 0x438(r6)
lbl_800D51EC:
    lwzu r3, 0x24(r4)
    li r5, 0x0
    cmplw r3, r0
    ble lbl_800D5250
    lwzu r3, 0x4(r4)
    li r5, 0x1
    cmplw r3, r0
    ble lbl_800D5250
    lwzu r3, 0x4(r4)
    li r5, 0x2
    cmplw r3, r0
    ble lbl_800D5250
    lwzu r3, 0x4(r4)
    li r5, 0x3
    cmplw r3, r0
    ble lbl_800D5250
    lwzu r3, 0x4(r4)
    li r5, 0x4
    cmplw r3, r0
    ble lbl_800D5250
    lwz r3, 0x4(r4)
    li r5, 0x5
    cmplw r3, r0
    ble lbl_800D5250
    li r5, 0x6
lbl_800D5250:
    mr r7, r5
    b lbl_800D56BC
    lha r3, 0x152(r6)
    cmpwi r3, 0x2
    bne lbl_800D5268
    lwz r0, 0x1b0(r6)
lbl_800D5268:
    lha r3, 0x40e(r6)
    cmpwi r3, 0x2
    bne lbl_800D5278
    lwz r0, 0x46c(r6)
lbl_800D5278:
    lwzu r3, 0x3c(r4)
    li r5, 0x0
    cmplw r3, r0
    ble lbl_800D52DC
    lwzu r3, 0x4(r4)
    li r5, 0x1
    cmplw r3, r0
    ble lbl_800D52DC
    lwzu r3, 0x4(r4)
    li r5, 0x2
    cmplw r3, r0
    ble lbl_800D52DC
    lwzu r3, 0x4(r4)
    li r5, 0x3
    cmplw r3, r0
    ble lbl_800D52DC
    lwzu r3, 0x4(r4)
    li r5, 0x4
    cmplw r3, r0
    ble lbl_800D52DC
    lwz r3, 0x4(r4)
    li r5, 0x5
    cmplw r3, r0
    ble lbl_800D52DC
    li r5, 0x6
lbl_800D52DC:
    mr r7, r5
    b lbl_800D56BC
    lha r3, 0x152(r6)
    cmpwi r3, 0x2
    bne lbl_800D52F4
    lwz r0, 0x1b0(r6)
lbl_800D52F4:
    lha r3, 0x40e(r6)
    cmpwi r3, 0x2
    bne lbl_800D5304
    lwz r0, 0x46c(r6)
lbl_800D5304:
    lwzu r3, 0x54(r4)
    li r5, 0x0
    cmplw r3, r0
    ble lbl_800D5368
    lwzu r3, 0x4(r4)
    li r5, 0x1
    cmplw r3, r0
    ble lbl_800D5368
    lwzu r3, 0x4(r4)
    li r5, 0x2
    cmplw r3, r0
    ble lbl_800D5368
    lwzu r3, 0x4(r4)
    li r5, 0x3
    cmplw r3, r0
    ble lbl_800D5368
    lwzu r3, 0x4(r4)
    li r5, 0x4
    cmplw r3, r0
    ble lbl_800D5368
    lwz r3, 0x4(r4)
    li r5, 0x5
    cmplw r3, r0
    ble lbl_800D5368
    li r5, 0x6
lbl_800D5368:
    mr r7, r5
    b lbl_800D56BC
    lha r3, 0x152(r6)
    cmpwi r3, 0x2
    bne lbl_800D5380
    lwz r0, 0x1d0(r6)
lbl_800D5380:
    lha r3, 0x40e(r6)
    cmpwi r3, 0x2
    bne lbl_800D5390
    lwz r0, 0x48c(r6)
lbl_800D5390:
    lwzu r3, 0x6c(r4)
    li r5, 0x0
    cmplw r3, r0
    bgt lbl_800D53F4
    lwzu r3, 0x4(r4)
    li r5, 0x1
    cmplw r3, r0
    bgt lbl_800D53F4
    lwzu r3, 0x4(r4)
    li r5, 0x2
    cmplw r3, r0
    bgt lbl_800D53F4
    lwzu r3, 0x4(r4)
    li r5, 0x3
    cmplw r3, r0
    bgt lbl_800D53F4
    lwzu r3, 0x4(r4)
    li r5, 0x4
    cmplw r3, r0
    bgt lbl_800D53F4
    lwz r3, 0x4(r4)
    li r5, 0x5
    cmplw r3, r0
    bgt lbl_800D53F4
    li r5, 0x6
lbl_800D53F4:
    mr r7, r5
    b lbl_800D56BC
    lha r3, 0x152(r6)
    cmpwi r3, 0x2
    bne lbl_800D540C
    lwz r0, 0x1b0(r6)
lbl_800D540C:
    lha r3, 0x40e(r6)
    cmpwi r3, 0x2
    bne lbl_800D541C
    lwz r0, 0x46c(r6)
lbl_800D541C:
    lwzu r3, 0xcc(r4)
    li r5, 0x0
    cmplw r3, r0
    ble lbl_800D5480
    lwzu r3, 0x4(r4)
    li r5, 0x1
    cmplw r3, r0
    ble lbl_800D5480
    lwzu r3, 0x4(r4)
    li r5, 0x2
    cmplw r3, r0
    ble lbl_800D5480
    lwzu r3, 0x4(r4)
    li r5, 0x3
    cmplw r3, r0
    ble lbl_800D5480
    lwzu r3, 0x4(r4)
    li r5, 0x4
    cmplw r3, r0
    ble lbl_800D5480
    lwz r3, 0x4(r4)
    li r5, 0x5
    cmplw r3, r0
    ble lbl_800D5480
    li r5, 0x6
lbl_800D5480:
    mr r7, r5
    b lbl_800D56BC
    lha r3, 0x152(r6)
    li r0, 0x0
    cmpwi r3, 0x2
    bne lbl_800D549C
    lwz r0, 0x17c(r6)
lbl_800D549C:
    lha r3, 0x40e(r6)
    cmpwi r3, 0x2
    bne lbl_800D54B0
    lwz r3, 0x438(r6)
    add r0, r0, r3
lbl_800D54B0:
    lwzu r3, 0x9c(r4)
    li r5, 0x0
    cmplw r3, r0
    ble lbl_800D5514
    lwzu r3, 0x4(r4)
    li r5, 0x1
    cmplw r3, r0
    ble lbl_800D5514
    lwzu r3, 0x4(r4)
    li r5, 0x2
    cmplw r3, r0
    ble lbl_800D5514
    lwzu r3, 0x4(r4)
    li r5, 0x3
    cmplw r3, r0
    ble lbl_800D5514
    lwzu r3, 0x4(r4)
    li r5, 0x4
    cmplw r3, r0
    ble lbl_800D5514
    lwz r3, 0x4(r4)
    li r5, 0x5
    cmplw r3, r0
    ble lbl_800D5514
    li r5, 0x6
lbl_800D5514:
    mr r7, r5
    b lbl_800D56BC
    lha r3, 0x152(r6)
    cmpwi r3, 0x2
    bne lbl_800D552C
    lwz r0, 0x1b0(r6)
lbl_800D552C:
    lha r3, 0x40e(r6)
    cmpwi r3, 0x2
    bne lbl_800D553C
    lwz r0, 0x46c(r6)
lbl_800D553C:
    lwzu r3, 0xe4(r4)
    li r5, 0x0
    cmplw r3, r0
    ble lbl_800D55A0
    lwzu r3, 0x4(r4)
    li r5, 0x1
    cmplw r3, r0
    ble lbl_800D55A0
    lwzu r3, 0x4(r4)
    li r5, 0x2
    cmplw r3, r0
    ble lbl_800D55A0
    lwzu r3, 0x4(r4)
    li r5, 0x3
    cmplw r3, r0
    ble lbl_800D55A0
    lwzu r3, 0x4(r4)
    li r5, 0x4
    cmplw r3, r0
    ble lbl_800D55A0
    lwz r3, 0x4(r4)
    li r5, 0x5
    cmplw r3, r0
    ble lbl_800D55A0
    li r5, 0x6
lbl_800D55A0:
    mr r7, r5
    b lbl_800D56BC
    lha r3, 0x152(r6)
    cmpwi r3, 0x2
    bne lbl_800D55B8
    lwz r0, 0x17c(r6)
lbl_800D55B8:
    lha r3, 0x40e(r6)
    cmpwi r3, 0x2
    bne lbl_800D55C8
    lwz r0, 0x438(r6)
lbl_800D55C8:
    lwzu r3, 0xb4(r4)
    li r5, 0x0
    cmplw r3, r0
    ble lbl_800D562C
    lwzu r3, 0x4(r4)
    li r5, 0x1
    cmplw r3, r0
    ble lbl_800D562C
    lwzu r3, 0x4(r4)
    li r5, 0x2
    cmplw r3, r0
    ble lbl_800D562C
    lwzu r3, 0x4(r4)
    li r5, 0x3
    cmplw r3, r0
    ble lbl_800D562C
    lwzu r3, 0x4(r4)
    li r5, 0x4
    cmplw r3, r0
    ble lbl_800D562C
    lwz r3, 0x4(r4)
    li r5, 0x5
    cmplw r3, r0
    ble lbl_800D562C
    li r5, 0x6
lbl_800D562C:
    mr r7, r5
    b lbl_800D56BC
    lha r3, 0x152(r6)
    cmpwi r3, 0x2
    bne lbl_800D5644
    lwz r0, 0x1d0(r6)
lbl_800D5644:
    lha r3, 0x40e(r6)
    cmpwi r3, 0x2
    bne lbl_800D5654
    lwz r0, 0x48c(r6)
lbl_800D5654:
    lwzu r3, 0x84(r4)
    li r5, 0x0
    cmplw r3, r0
    bgt lbl_800D56B8
    lwzu r3, 0x4(r4)
    li r5, 0x1
    cmplw r3, r0
    bgt lbl_800D56B8
    lwzu r3, 0x4(r4)
    li r5, 0x2
    cmplw r3, r0
    bgt lbl_800D56B8
    lwzu r3, 0x4(r4)
    li r5, 0x3
    cmplw r3, r0
    bgt lbl_800D56B8
    lwzu r3, 0x4(r4)
    li r5, 0x4
    cmplw r3, r0
    bgt lbl_800D56B8
    lwz r3, 0x4(r4)
    li r5, 0x5
    cmplw r3, r0
    bgt lbl_800D56B8
    li r5, 0x6
lbl_800D56B8:
    mr r7, r5
lbl_800D56BC:
    mr r3, r7
    blr
}

asm void fn_800D56C4() {
    nofralloc
    lis r5, lbl_80210C88@ha
    li r6, 0x0
    addi r5, r5, lbl_80210C88@l
    mtctr r4
    cmpwi r4, 0x0
    ble lbl_800D5708
lbl_800D56DC:
    lwz r0, 0x0(r5)
    divw. r0, r3, r0
    beq lbl_800D56F0
    addi r6, r6, 0x1
    b lbl_800D5700
lbl_800D56F0:
    cmpwi r3, 0x0
    bne lbl_800D5700
    addi r6, r6, 0x1
    b lbl_800D5708
lbl_800D5700:
    addi r5, r5, 0x4
    bdnz lbl_800D56DC
lbl_800D5708:
    mr r3, r6
    blr
}

asm void fn_800D5710() {
    nofralloc
    lhz r4, 0x0(r3)
    lhz r0, 0x2(r3)
    cmplw r4, r0
    bge lbl_800D5730
    lha r4, 0x8(r3)
    addi r0, r4, 0x1
    sth r0, 0x8(r3)
    b lbl_800D5740
lbl_800D5730:
    ble lbl_800D5740
    lha r4, 0x8(r3)
    subi r0, r4, 0x1
    sth r0, 0x8(r3)
lbl_800D5740:
    lha r4, 0x8(r3)
    lhz r0, 0x2(r3)
    cmpw r4, r0
    bne lbl_800D576C
    lbz r0, 0x6(r3)
    cmplwi r0, 0x0
    bne lbl_800D5764
    li r3, 0x0
    blr
lbl_800D5764:
    lhz r0, 0x0(r3)
    sth r0, 0x8(r3)
lbl_800D576C:
    lhz r0, 0x4(r3)
    sth r0, 0xa(r3)
    li r3, 0x1
    blr
}

asm void fn_800D577C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lha r4, 0xa(r3)
    cmpwi r4, 0x0
    bgt lbl_800D579C
    li r3, -0x1
    b lbl_800D57B8
lbl_800D579C:
    subi r4, r4, 0x1
    extsh. r0, r4
    sth r4, 0xa(r3)
    bgt lbl_800D57B4
    bl fn_800D5710
    b lbl_800D57B8
lbl_800D57B4:
    li r3, 0x1
lbl_800D57B8:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D57C8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    mr r29, r3
    bl get_lpCTD
    cmplwi r30, 0x0
    mr r31, r3
    beq lbl_800D5818
    clrlwi. r0, r30, 31
    beq lbl_800D5810
    li r0, 0xf0
    li r3, 0x1
    stb r0, 0x0(r29)
    b lbl_800D58C8
lbl_800D5810:
    li r3, 0x0
    b lbl_800D58C8
lbl_800D5818:
    lbz r0, 0x0(r29)
    cmpwi r0, 0xf0
    beq lbl_800D58A8
    bge lbl_800D5840
    cmpwi r0, 0x1
    beq lbl_800D5858
    bge lbl_800D58C4
    cmpwi r0, 0x0
    bge lbl_800D584C
    b lbl_800D58C4
lbl_800D5840:
    cmpwi r0, 0xf2
    bge lbl_800D58C4
    b lbl_800D58B4
lbl_800D584C:
    li r0, 0x1
    stb r0, 0x0(r29)
    b lbl_800D58C4
lbl_800D5858:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    bne lbl_800D58C4
    addi r3, r29, 0x4
    bl fn_800D577C
    cmpwi r3, 0x0
    beq lbl_800D589C
    lhz r3, 0x2(r29)
    lwz r4, 0x8(r31)
    mulli r3, r3, 0xf4
    lha r0, 0xc(r29)
    add r4, r4, r3
    lwz r3, 0x4(r4)
    rlwimi r0, r3, 0, 0, 15
    stw r0, 0x4(r4)
    b lbl_800D58C4
lbl_800D589C:
    li r0, 0xf1
    stb r0, 0x0(r29)
    b lbl_800D58C4
lbl_800D58A8:
    li r0, 0xf1
    stb r0, 0x0(r29)
    b lbl_800D58C4
lbl_800D58B4:
    li r0, 0xff
    mr r3, r29
    stb r0, 0x0(r29)
    bl TskFree
lbl_800D58C4:
    li r3, 0x0
lbl_800D58C8:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800D58E4() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r8, fn_800D57C8@ha
    stw r0, 0x24(r1)
    addi r0, r8, fn_800D57C8@l
    stmw r26, 0x8(r1)
    mr r26, r3
    mr r27, r4
    mr r28, r5
    mr r29, r6
    mr r30, r7
    mr r4, r0
    li r3, 0x6
    li r5, 0x12
    bl TskSetPrevMalloc
    mr. r31, r3
    beq lbl_800D597C
    li r4, 0x0
    li r5, 0x12
    bl memset
    li r0, 0x0
    clrlwi r3, r27, 16
    stb r0, 0x0(r31)
    clrlwi r0, r28, 16
    cmplw r3, r0
    sth r26, 0x2(r31)
    sth r27, 0xc(r31)
    sth r27, 0x4(r31)
    sth r28, 0x6(r31)
    sth r29, 0xe(r31)
    sth r29, 0x8(r31)
    stb r30, 0xa(r31)
    bgt lbl_800D5974
    li r0, 0x1
    stb r0, 0x10(r31)
    b lbl_800D597C
lbl_800D5974:
    li r0, -0x1
    stb r0, 0x10(r31)
lbl_800D597C:
    clrlwi r3, r27, 16
    clrlwi r0, r28, 16
    subf r0, r3, r0
    clrlwi r4, r29, 16
    srawi r3, r0, 31
    xor r0, r3, r0
    subf r0, r3, r0
    mullw r3, r4, r0
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800D59B0() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    lwz r31, 0x0(r3)
    lwz r30, 0xec(r31)
    lwz r0, 0x0(r30)
    sth r0, 0x8(r1)
    lwz r0, 0x4(r30)
    sth r0, 0xa(r1)
    lwz r0, 0x8(r30)
    sth r0, 0xc(r1)
    lwz r0, 0xc(r30)
    stb r0, 0xe(r1)
    lwz r0, 0x10(r30)
    sth r0, 0x10(r1)
    lwz r0, 0x14(r30)
    sth r0, 0x12(r1)
    lwz r0, 0x4(r31)
    cmpwi r0, -0x1
    beq lbl_800D5A38
    addi r3, r1, 0x8
    bl fn_800D577C
    cmpwi r3, 0x0
    beq lbl_800D5A38
    lwz r3, 0x4(r31)
    lha r0, 0x10(r1)
    rlwimi r0, r3, 0, 0, 15
    stw r0, 0x4(r31)
    lha r0, 0x10(r1)
    stw r0, 0x10(r30)
    lha r0, 0x12(r1)
    stw r0, 0x14(r30)
lbl_800D5A38:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800D5A50() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r7, lbl_802261D8@ha
    lis r5, lbl_80242D40@ha
    stw r0, 0x24(r1)
    mulli r0, r3, 0x18
    slwi r6, r3, 2
    stw r31, 0x1c(r1)
    addi r3, r5, lbl_80242D40@l
    addi r7, r7, lbl_802261D8@l
    stw r30, 0x18(r1)
    add r5, r7, r6
    add r3, r3, r0
    mr r30, r4
    lwz r5, 0x2220(r5)
    lwz r3, 0x30(r3)
    cmplwi r5, 0x0
    lwz r31, 0x2c(r3)
    beq lbl_800D5AD8
    lwz r3, 0x110(r5)
    bl fn_8006593C
    xoris r3, r30, 0x8000
    lis r0, 0x4330
    stw r3, 0xc(r1)
    lfd f1, lbl_80279C98(r2)
    stw r0, 0x8(r1)
    lfs f2, lbl_80279C90(r2)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r0, 0x14(r1)
    stw r0, 0xc(r31)
lbl_800D5AD8:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800D5AF0() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r7, lbl_802261D8@ha
    lis r5, lbl_80242D40@ha
    stw r0, 0x24(r1)
    mulli r0, r3, 0x18
    slwi r6, r3, 2
    stw r31, 0x1c(r1)
    addi r3, r5, lbl_80242D40@l
    addi r7, r7, lbl_802261D8@l
    stw r30, 0x18(r1)
    add r5, r7, r6
    add r3, r3, r0
    stw r29, 0x14(r1)
    mr r29, r4
    lwz r30, 0x2220(r5)
    lwz r3, 0x30(r3)
    cmplwi r30, 0x0
    lwz r31, 0x2c(r3)
    beq lbl_800D5B84
    lwz r3, 0x110(r30)
    bl fn_800655C4
    lfs f0, 0x4(r29)
    lfd f1, lbl_80279CA0(r2)
    stfs f0, 0x174(r30)
    lfs f0, 0x0(r29)
    fdiv f0, f0, f1
    frsp f0, f0
    stfs f0, 0x10(r31)
    lfs f0, 0x4(r29)
    fdiv f0, f0, f1
    frsp f0, f0
    stfs f0, 0x14(r31)
    lfs f0, 0x8(r29)
    fdiv f0, f0, f1
    frsp f0, f0
    stfs f0, 0x18(r31)
lbl_800D5B84:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800D5BA0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x0
    stw r0, 0x14(r1)
    beq lbl_800D5BB8
    bl fn_801D7E68
lbl_800D5BB8:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D5BC8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x6000
    li r4, 0xa
    stw r0, 0x14(r1)
    li r5, 0x80
    stw r31, 0xc(r1)
    bl fn_801D7D88
    lis r4, lbl_802110E0@ha
    mr r31, r3
    addi r0, r4, lbl_802110E0@l
    mr r3, r0
    bl HSD_LObjLoadDesc
    lbz r4, lbl_80277AC2(r13)
    mr r5, r3
    mr r3, r31
    bl fn_801D8E70
    lis r4, fn_8006BBF0@ha
    mr r3, r31
    addi r4, r4, fn_8006BBF0@l
    li r5, 0x0
    li r6, 0x80
    bl fn_801D8520
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D5C3C() {
    nofralloc
    lis r4, lbl_802261D8@ha
    slwi r0, r3, 2
    addi r3, r4, lbl_802261D8@l
    add r3, r3, r0
    lwz r3, 0x2220(r3)
    blr
}

asm void fn_800D5C54() {
    nofralloc
    mulli r4, r3, 0x18
    lis r3, lbl_80242D40@ha
    addi r0, r3, lbl_80242D40@l
    add r3, r0, r4
    lwz r3, 0x44(r3)
    blr
}

asm void fn_800D5C6C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mulli r8, r3, 0x18
    lis r3, lbl_80242D40@ha
    stw r0, 0x14(r1)
    clrlwi r4, r4, 16
    addi r0, r3, lbl_80242D40@l
    add r3, r0, r8
    lwz r3, 0x34(r3)
    clrlwi r5, r5, 16
    clrlwi r6, r6, 16
    clrlwi r7, r7, 16
    bl HSD_CObjSetScissorx4
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D5CB0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mulli r5, r3, 0x18
    lis r3, lbl_80242D40@ha
    stw r0, 0x14(r1)
    addi r0, r3, lbl_80242D40@l
    add r3, r0, r5
    lwz r3, 0x34(r3)
    bl HSD_CObjSetInterest
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D5CE4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mulli r5, r3, 0x18
    lis r3, lbl_80242D40@ha
    stw r0, 0x14(r1)
    addi r0, r3, lbl_80242D40@l
    stw r31, 0xc(r1)
    add r3, r0, r5
    addi r31, r3, 0x30
    stw r30, 0x8(r1)
    mr r30, r4
    lwz r3, 0x34(r3)
    bl HSD_CObjSetEyePosition
    lfs f0, 0x0(r30)
    stfs f0, 0x8(r31)
    lfs f0, 0x4(r30)
    stfs f0, 0xc(r31)
    lfs f0, 0x8(r30)
    stfs f0, 0x10(r31)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D5D48() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r0, 0x50(r3)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_800D5D88
    lwz r5, 0x24(r30)
    addi r4, r30, 0x21c
    lwz r6, 0x1c(r30)
    li r7, 0x1
    bl fn_8001D8E4
    b lbl_800D5D9C
lbl_800D5D88:
    lwz r5, 0x24(r30)
    addi r4, r30, 0x21c
    lwz r6, 0x1c(r30)
    li r7, 0x0
    bl fn_8001D8E4
lbl_800D5D9C:
    lwz r3, 0x50(r30)
    rlwinm. r0, r3, 0, 16, 16
    bne lbl_800D5DB0
    rlwinm. r0, r3, 0, 15, 15
    beq lbl_800D5DC0
lbl_800D5DB0:
    mr r3, r30
    mr r4, r31
    bl fn_80024ADC
    b lbl_800D5DFC
lbl_800D5DC0:
    rlwinm. r0, r3, 0, 22, 22
    beq lbl_800D5DD8
    mr r3, r30
    mr r4, r31
    bl fn_80026734
    b lbl_800D5DFC
lbl_800D5DD8:
    rlwinm. r0, r3, 0, 21, 21
    beq lbl_800D5DF0
    mr r3, r30
    mr r4, r31
    bl fn_80025EC8
    b lbl_800D5DFC
lbl_800D5DF0:
    mr r3, r30
    mr r4, r31
    bl fn_80026B5C
lbl_800D5DFC:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D5E14() {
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
    lwz r0, 0x4(r3)
    cmpwi r0, 0x3
    beq lbl_800D5E78
    bge lbl_800D5E54
    cmpwi r0, 0x2
    bge lbl_800D5E64
    b lbl_800D5E78
lbl_800D5E54:
    cmpwi r0, 0x5
    beq lbl_800D5E78
    bge lbl_800D5E78
    b lbl_800D5E70
lbl_800D5E64:
    li r5, 0x0
    bl fn_80024530
    b lbl_800D5E78
lbl_800D5E70:
    li r5, 0x0
    bl fn_80024530
lbl_800D5E78:
    cmpwi r31, 0x1
    bne lbl_800D5E94
    mr r3, r29
    mr r4, r30
    li r5, 0x0
    bl fn_800290B8
    b lbl_800D5F58
lbl_800D5E94:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    bne lbl_800D5F58
    lwz r0, 0x8(r29)
    cmpwi r0, 0x0
    beq lbl_800D5EBC
    lwz r0, 0x0(r29)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_800D5EF0
lbl_800D5EBC:
    lwz r3, 0x8(r29)
    addi r0, r3, 0x1
    stw r0, 0x8(r29)
    lwz r0, 0x4(r29)
    cmpwi r0, 0x5
    beq lbl_800D5EDC
    bge lbl_800D5EE4
    b lbl_800D5EE4
lbl_800D5EDC:
    li r0, 0x3
    stw r0, 0x4(r29)
lbl_800D5EE4:
    lwz r0, 0x0(r29)
    rlwinm r0, r0, 0, 25, 23
    stw r0, 0x0(r29)
lbl_800D5EF0:
    lwz r0, 0x4(r29)
    cmpwi r0, 0x3
    beq lbl_800D5F58
    bge lbl_800D5F18
    cmpwi r0, 0x1
    beq lbl_800D5F58
    bge lbl_800D5F3C
    cmpwi r0, 0x0
    bge lbl_800D5F28
    b lbl_800D5F58
lbl_800D5F18:
    cmpwi r0, 0x5
    beq lbl_800D5F58
    bge lbl_800D5F58
    b lbl_800D5F4C
lbl_800D5F28:
    mr r3, r29
    mr r4, r30
    li r5, 0x0
    bl fn_800290B8
    b lbl_800D5F58
lbl_800D5F3C:
    mr r3, r29
    mr r4, r30
    bl fn_800D5D48
    b lbl_800D5F58
lbl_800D5F4C:
    mr r3, r29
    mr r4, r30
    bl fn_8002009C
lbl_800D5F58:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800D5F74() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    beq lbl_800D5FB4
    clrlwi. r0, r4, 31
    beq lbl_800D5FAC
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x0(r30)
    b lbl_800D6044
lbl_800D5FAC:
    li r3, 0x0
    b lbl_800D6044
lbl_800D5FB4:
    lwz r0, 0x0(r30)
    cmpwi r0, 0xf0
    beq lbl_800D5FFC
    bge lbl_800D5FDC
    cmpwi r0, 0x1
    beq lbl_800D6040
    bge lbl_800D6040
    cmpwi r0, 0x0
    bge lbl_800D5FE8
    b lbl_800D6040
lbl_800D5FDC:
    cmpwi r0, 0xf2
    bge lbl_800D6040
    b lbl_800D6008
lbl_800D5FE8:
    li r0, 0x1
    stw r0, 0x0(r30)
    bl fn_800D5BC8
    stw r3, 0x688(r30)
    b lbl_800D6040
lbl_800D5FFC:
    li r0, 0xf1
    stw r0, 0x0(r30)
    b lbl_800D6040
lbl_800D6008:
    li r0, -0x1
    stw r0, 0x0(r30)
    lwz r3, 0x688(r30)
    bl fn_800D5BA0
    lis r3, lbl_802261D8@ha
    lis r4, lbl_80222BA8@ha
    addi r31, r3, lbl_802261D8@l
    addi r3, r4, lbl_80222BA8@l
    lwz r4, 0x221c(r31)
    bl SLIB_M_Free__FUlPv
    li r0, 0x0
    mr r3, r30
    stw r0, 0x221c(r31)
    bl TskFree
lbl_800D6040:
    li r3, 0x0
lbl_800D6044:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D605C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    beq lbl_800D6098
    clrlwi. r0, r4, 31
    beq lbl_800D6090
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x0(r31)
    b lbl_800D6234
lbl_800D6090:
    li r3, 0x0
    b lbl_800D6234
lbl_800D6098:
    lwz r0, 0x0(r31)
    cmpwi r0, 0xf0
    beq lbl_800D61F0
    bge lbl_800D60C0
    cmpwi r0, 0x1
    beq lbl_800D6194
    bge lbl_800D6230
    cmpwi r0, 0x0
    bge lbl_800D60CC
    b lbl_800D6230
lbl_800D60C0:
    cmpwi r0, 0xf2
    bge lbl_800D6230
    b lbl_800D61FC
lbl_800D60CC:
    li r0, 0x1
    li r3, 0x4
    stw r0, 0x0(r31)
    li r4, 0x0
    bl fn_800A0504
    lwz r3, 0x4(r31)
    bl fn_800D6248
    stw r3, 0x684(r31)
    lis r3, lbl_80242D40@ha
    addi r3, r3, lbl_80242D40@l
    lwz r0, 0x4(r31)
    lwz r4, 0x684(r31)
    mulli r0, r0, 0x18
    add r3, r3, r0
    stw r4, 0x30(r3)
    lwz r0, 0xc(r31)
    cmpwi r0, 0x0
    beq lbl_800D6174
    addi r3, r31, 0x10
    li r4, 0x0
    li r5, 0x674
    bl memset
    li r0, 0x93
    lfs f0, lbl_80279CAC(r2)
    stw r0, 0x10(r31)
    li r0, 0x438e
    addi r3, r31, 0x10
    li r4, 0x1
    stfs f0, 0x64(r31)
    stw r0, 0xe4(r31)
    bl fn_80020010
    lwz r4, 0x684(r31)
    addi r3, r31, 0x10
    lwz r4, 0x28(r4)
    bl fn_8001EC94
    lwz r0, 0x4(r31)
    lis r3, lbl_80242D40@ha
    addi r3, r3, lbl_80242D40@l
    addi r4, r31, 0x10
    mulli r0, r0, 0x18
    add r3, r3, r0
    stw r4, 0x44(r3)
lbl_800D6174:
    lwz r3, 0x4(r31)
    li r4, 0x0
    addi r0, r3, 0x1e
    clrlwi r3, r0, 24
    bl fn_800D41B8
    li r3, 0x1
    bl fn_800D3CC0
    b lbl_800D6230
lbl_800D6194:
    lwz r0, 0xc(r31)
    cmpwi r0, 0x0
    beq lbl_800D6230
    lwz r0, 0x4(r31)
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    slwi r0, r0, 6
    add r3, r3, r0
    lwz r0, 0x28(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_800D61CC
    lwz r0, 0x8(r31)
    xori r0, r0, 0x1
    stw r0, 0x8(r31)
lbl_800D61CC:
    lwz r5, 0x8(r31)
    addi r3, r31, 0x10
    li r4, 0x0
    bl fn_800D5E14
    lwz r4, 0x684(r31)
    addi r3, r31, 0x10
    lwz r4, 0x28(r4)
    bl fn_8001EC94
    b lbl_800D6230
lbl_800D61F0:
    li r0, 0xf1
    stw r0, 0x0(r31)
    b lbl_800D6230
lbl_800D61FC:
    li r0, -0x1
    stw r0, 0x0(r31)
    lwz r3, 0x684(r31)
    bl fn_800D64BC
    lwz r0, 0x4(r31)
    lis r3, lbl_80242D40@ha
    addi r4, r3, lbl_80242D40@l
    li r5, 0x0
    mulli r0, r0, 0x18
    mr r3, r31
    add r4, r4, r0
    stw r5, 0x30(r4)
    bl TskFree
lbl_800D6230:
    li r3, 0x0
lbl_800D6234:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D6248() {
    nofralloc
    stwu r1, -0xd0(r1)
    mflr r0
    lis r4, lbl_80202128@ha
    li r5, 0x80
    stw r0, 0xd4(r1)
    stmw r14, 0x88(r1)
    mr r29, r3
    addi r31, r4, lbl_80202128@l
    li r3, 0x0
    li r4, 0x0
    bl fn_801D7D88
    cmpwi r29, 0x63
    mr r30, r3
    bne lbl_800D6394
    lwz r15, 0x58(r31)
    addi r3, r1, 0x30
    lwz r0, 0x50(r31)
    addi r4, r1, 0x1c
    stw r15, 0x78(r1)
    addi r5, r1, 0x8
    lwz r15, 0x5c(r31)
    stw r0, 0x58(r1)
    lwz r0, 0x78(r1)
    stw r15, 0x70(r1)
    lwz r15, 0x60(r31)
    stw r0, 0x60(r1)
    lwz r0, 0x70(r1)
    stw r15, 0x74(r1)
    lwz r16, 0x0(r31)
    lwz r17, 0x4(r31)
    lwz r18, 0x8(r31)
    lwz r19, 0xc(r31)
    lwz r20, 0x10(r31)
    lwz r21, 0x14(r31)
    lwz r22, 0x18(r31)
    lwz r23, 0x1c(r31)
    lwz r24, 0x20(r31)
    lwz r25, 0x24(r31)
    lwz r26, 0x28(r31)
    lwz r27, 0x2c(r31)
    lwz r28, 0x30(r31)
    lwz r12, 0x34(r31)
    lwz r11, 0x38(r31)
    lwz r10, 0x3c(r31)
    lwz r9, 0x40(r31)
    lwz r8, 0x44(r31)
    lwz r7, 0x48(r31)
    lwz r6, 0x4c(r31)
    lwz r14, 0x54(r31)
    lwz r15, 0x64(r31)
    stw r0, 0x64(r1)
    lwz r0, 0x74(r1)
    stw r16, 0x1c(r1)
    stw r17, 0x20(r1)
    stw r18, 0x24(r1)
    stw r19, 0x28(r1)
    stw r20, 0x2c(r1)
    stw r21, 0x8(r1)
    stw r22, 0xc(r1)
    stw r23, 0x10(r1)
    stw r24, 0x14(r1)
    stw r25, 0x18(r1)
    stw r26, 0x30(r1)
    stw r27, 0x34(r1)
    stw r28, 0x38(r1)
    stw r12, 0x3c(r1)
    stw r11, 0x40(r1)
    stw r10, 0x44(r1)
    stw r9, 0x48(r1)
    stw r8, 0x4c(r1)
    stw r7, 0x50(r1)
    stw r6, 0x54(r1)
    stw r14, 0x5c(r1)
    stw r0, 0x68(r1)
    stw r15, 0x6c(r1)
    bl fn_800D6468
    mulli r0, r29, 0x18
    lis r4, lbl_80242D40@ha
    mr r5, r3
    addi r4, r4, lbl_80242D40@l
    add r3, r4, r0
    stw r5, 0x34(r3)
    b lbl_800D63B0
lbl_800D6394:
    bl fn_800D64E4
    mulli r0, r29, 0x18
    lis r4, lbl_80242D40@ha
    mr r5, r3
    addi r4, r4, lbl_80242D40@l
    add r3, r4, r0
    stw r5, 0x34(r3)
lbl_800D63B0:
    lbz r4, lbl_80277AC3(r13)
    mr r3, r30
    bl fn_801D8E70
    lis r3, fn_80064120@ha
    addi r0, r29, 0x1e
    addi r4, r3, fn_80064120@l
    mr r3, r30
    clrlwi r5, r0, 24
    bl fn_801D86B8
    addi r5, r29, 0x1a
    li r3, 0x0
    li r4, 0x1
    bl __shl2i
    ori r0, r4, 0x1
    lis r4, lbl_80222BA8@ha
    stw r0, 0x24(r30)
    addi r0, r4, lbl_80222BA8@l
    li r4, 0x28
    stw r3, 0x20(r30)
    mr r3, r0
    bl F_LoadMalloc
    stw r29, 0x0(r3)
    mr r6, r3
    li r0, 0x0
    lis r4, fn_800D6490@ha
    stw r0, 0x4(r6)
    addi r5, r4, fn_800D6490@l
    lfs f1, lbl_80279CA8(r2)
    mr r3, r30
    stw r0, 0x8(r6)
    li r4, 0x0
    lfs f0, lbl_80279CB0(r2)
    stw r0, 0xc(r6)
    stfs f1, 0x10(r6)
    stfs f1, 0x14(r6)
    stfs f0, 0x18(r6)
    stfs f1, 0x1c(r6)
    stfs f1, 0x20(r6)
    stfs f1, 0x24(r6)
    bl fn_801D8F38
    mr r3, r30
    lmw r14, 0x88(r1)
    lwz r0, 0xd4(r1)
    mtlr r0
    addi r1, r1, 0xd0
    blr
}

asm void fn_800D6468() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r4, 0x18(r3)
    stw r5, 0x1c(r3)
    bl HSD_CObjLoadDesc
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D6490() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, lbl_80222BA8@ha
    mr r4, r3
    stw r0, 0x14(r1)
    addi r3, r5, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D64BC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x0
    stw r0, 0x14(r1)
    beq lbl_800D64D4
    bl fn_801D7E68
lbl_800D64D4:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D64E4() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    bl HSD_CObjAlloc
    li r4, 0x0
    mr r31, r3
    bl HSD_CObjSetFlags
    mr r3, r31
    li r4, 0x1
    bl HSD_CObjSetProjectionType
    mr r3, r31
    addi r4, r1, 0x1c
    bl HSD_CObjGetViewportf
    mr r3, r31
    addi r4, r1, 0x8
    bl HSD_CObjGetScissor
    lfs f1, lbl_80279CA8(r2)
    mr r3, r31
    lfs f2, lbl_80279CB4(r2)
    fmr f3, f1
    lfs f4, lbl_80279CB8(r2)
    bl HSD_CObjSetViewportfx4
    mr r3, r31
    li r4, 0x0
    li r5, 0x280
    li r6, 0x0
    li r7, 0x1e0
    bl HSD_CObjSetScissorx4
    lfs f1, lbl_80279CA8(r2)
    mr r3, r31
    lfs f0, lbl_80279CB0(r2)
    addi r4, r1, 0x10
    stfs f1, 0x10(r1)
    stfs f1, 0x14(r1)
    stfs f0, 0x18(r1)
    bl HSD_CObjSetEyePosition
    lfs f0, lbl_80279CA8(r2)
    mr r3, r31
    addi r4, r1, 0x10
    stfs f0, 0x10(r1)
    stfs f0, 0x14(r1)
    stfs f0, 0x18(r1)
    bl HSD_CObjSetInterest
    lfs f1, lbl_80279CA8(r2)
    mr r3, r31
    bl HSD_CObjSetRoll
    lfs f1, lbl_80279CAC(r2)
    mr r3, r31
    bl HSD_CObjSetNear
    lfs f1, lbl_80279CBC(r2)
    mr r3, r31
    bl HSD_CObjSetFar
    lfs f1, lbl_80279CA8(r2)
    mr r3, r31
    lfs f2, lbl_80279CB8(r2)
    fmr f3, f1
    lfs f4, lbl_80279CB4(r2)
    bl HSD_CObjSetOrtho
    lfs f1, lbl_80279CC0(r2)
    mr r3, r31
    lfs f2, lbl_80279CC4(r2)
    bl HSD_CObjSetPerspective
    lwz r0, 0x44(r1)
    mr r3, r31
    lwz r31, 0x3c(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_800D65F8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, fn_800D605C@ha
    stw r0, 0x24(r1)
    addi r0, r5, fn_800D605C@l
    li r5, 0x68c
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r4
    mr r4, r0
    stw r29, 0x14(r1)
    mr r29, r3
    li r3, 0x5
    bl TskSetPrevMalloc
    mr. r31, r3
    beq lbl_800D6654
    li r4, 0x0
    li r5, 0x68c
    bl memset
    li r0, 0x0
    stw r0, 0x0(r31)
    stw r29, 0x4(r31)
    stw r30, 0xc(r31)
lbl_800D6654:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

#else
#include "game/gobj.h"
#include "game/slib.h"
#include "game/tsk.h"

#define CU32(c, o) (((gu32*)((u8*)(c) + (o)))->v)
#define CS32(c, o) (((gs32*)((u8*)(c) + (o)))->v)
#define CF32(c, o) (((gf32*)((u8*)(c) + (o)))->v)
extern u8 lbl_802261D8[];           /* GameCfg (chr[] en +0x2220, escenario en +0x221C) */
extern u8 lbl_80242D40[];           /* cámaras: 0x18 B cada una desde +0x30 */
extern u8 lbl_802110E0[];           /* descriptor de las luces de la escena */
extern u8 lbl_80277AC2;             /* tipo de objeto de GObj para LObj */
extern gf32 lbl_80279C90;           /* 360/65536 */
extern gf64 lbl_80279CA0;           /* 0.1 */
void* HSD_LObjLoadDesc(void* desc);
void fn_8006BBF0(void* gobj, int pass);
void fn_8006593C(void* m, s32 ang);
void fn_800655C4(void* m, void* v);
void HSD_CObjSetScissorx4(void* cobj, u16 a, u16 b, u16 c, u16 d);
void HSD_CObjSetInterest(void* cobj, void* v);
void HSD_CObjSetEyePosition(void* cobj, void* v);
void fn_801D8E70(HSD_GObj* gobj, u8 kind, void* obj);
void fn_801D8520(HSD_GObj* gobj, void* cb, u8 gx_link, u8 priority);
#define CAM(k) (lbl_80242D40 + (k) * 0x18)
#define CHR(k) DP(u8, ((gu32*)(lbl_802261D8 + 0x2220))[k].v)

void fn_800D5BA0(void* gobj) {
    if (gobj != NULL) fn_801D7E68((HSD_GObj*)gobj);
}

/* GObj con las luces de la escena, dibujado por fn_8006BBF0 */
void* fn_800D5BC8(void) {
    HSD_GObj* g = fn_801D7D88(0x6000, 0xA, 0x80);

    fn_801D8E70(g, lbl_80277AC2, HSD_LObjLoadDesc(lbl_802110E0));
    fn_801D8520(g, GFNP(fn_8006BBF0), 0, 0x80);
    return (void*)g;
}

u32 fn_800D5C3C(s32 k) {
    return ((gu32*)(lbl_802261D8 + 0x2220))[k].v;
}

s32 fn_800D5C54(s32 k) {
    return CS32(CAM(k), 0x44);
}

void fn_800D5C6C(s32 k, u16 a, u16 b, u16 c, u16 d) {
    HSD_CObjSetScissorx4(DP(void, CU32(CAM(k), 0x34)), a, b, c, d);
}

void fn_800D5CB0(s32 k, void* v) {
    HSD_CObjSetInterest(DP(void, CU32(CAM(k), 0x34)), v);
}

void fn_800D5CE4(s32 k, gf32* v) {
    u8* e = CAM(k);

    HSD_CObjSetEyePosition(DP(void, CU32(e, 0x34)), (void*)v);
    CF32(e, 0x38) = v[0].v;
    CF32(e, 0x3C) = v[1].v;
    CF32(e, 0x40) = v[2].v;
}

/* orientar al personaje k (ángulo en grados → 0x10000 por vuelta en los datos de su cámara) */
void fn_800D5A50(s32 k, s32 ang) {
    u8* c = CHR(k);
    u8* d = DP(u8, CU32(DP(u8, CU32(CAM(k), 0x30)), 0x2C));

    if (c == NULL) return;
    fn_8006593C(DP(void, CU32(c, 0x110)), ang);
    CS32(d, 0xC) = (s32)(lbl_80279C90.v * (f32)ang);
}

/* colocar al personaje k en v (el suelo a su altura; en los datos de la cámara, v / 0.1) */
void fn_800D5AF0(s32 k, gf32* v) {
    u8* c = CHR(k);
    u8* d = DP(u8, CU32(DP(u8, CU32(CAM(k), 0x30)), 0x2C));

    if (c == NULL) return;
    fn_800655C4(DP(void, CU32(c, 0x110)), (void*)v);
    CF32(c, 0x174) = v[1].v;
    CF32(d, 0x10) = (f32)((f64)v[0].v / lbl_80279CA0.v);
    CF32(d, 0x14) = (f32)((f64)v[1].v / lbl_80279CA0.v);
    CF32(d, 0x18) = (f32)((f64)v[2].v / lbl_80279CA0.v);
}

/* tarea de las luces de la escena: crearlas, esperar y, al terminar, liberarlas junto con el escenario */
s32 fn_800D5F74(gs32* t, u32 msg) {
    if (msg != 0) {
        if (msg & 1) {
            t->v = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (t->v) {
    case 0:
        t->v = 1;
        CU32(t, 0x688) = GADDR(fn_800D5BC8());
        break;
    case 0xF0:
        t->v = 0xF1;
        break;
    case 0xF1:
        t->v = -1;
        fn_800D5BA0(DP(void, CU32(t, 0x688)));
        SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, CU32(lbl_802261D8, 0x221C)));
        CU32(lbl_802261D8, 0x221C) = 0;
        TskFree((void*)t);
        break;
    }
    return 0;
}

/* RKO (T5.36) — cámaras de la escena: una tarea por cámara (fn_800D605C) que crea su GObj con un CObj */
void fn_801D86B8(HSD_GObj* gobj, void* cb, u8 priority);
void fn_801D8F38(HSD_GObj* gobj, u8 kind, void* remove, void* data);
void fn_80064120(void* gobj, int pass);
void fn_800A0504(s32 a, s32 b);
void fn_80020010(void* p, s32 x);
void fn_8001EC94(void* p, u32 cobj);
void fn_800D41B8(u8 link, s32 x);
void fn_800D3CC0(s32 x);
void fn_800D5E14(void* p, s32 a, s32 b);
void* HSD_CObjAlloc(void);
void HSD_CObjSetFlags(void* cobj, u32 f);
void HSD_CObjSetProjectionType(void* cobj, s32 t);
void HSD_CObjGetViewportf(void* cobj, void* v);
void HSD_CObjGetScissor(void* cobj, void* v);
void HSD_CObjSetViewportfx4(void* cobj, f32 l, f32 r, f32 t, f32 b);
void HSD_CObjSetRoll(void* cobj, f32 x);
void HSD_CObjSetNear(void* cobj, f32 x);
void HSD_CObjSetFar(void* cobj, f32 x);
void HSD_CObjSetOrtho(void* cobj, f32 t, f32 b, f32 l, f32 r);
void HSD_CObjSetPerspective(void* cobj, f32 fov, f32 aspect);
extern u8 lbl_80277AC3;             /* tipo de objeto de GObj para CObj */
extern u8 lbl_80222EB0[];           /* mandos (0x40 B cada uno) */
extern gf32 lbl_80279CA8, lbl_80279CAC, lbl_80279CB0, lbl_80279CB4, lbl_80279CB8, lbl_80279CBC, lbl_80279CC0,
    lbl_80279CC4;

void fn_800D6490(void* data) {
    SLIB_M_Free(GADDR(lbl_80222BA8), data);
}

void fn_800D64BC(void* gobj) {
    if (gobj != NULL) fn_801D7E68((HSD_GObj*)gobj);
}

/* CObj por defecto: perspectiva 25° (1,27), viewport 640×480, ojo en (0, 0, 64) mirando al origen */
void* fn_800D64E4(void) {
    void* c = HSD_CObjAlloc();
    gf32 v[3];
    u8 vp[0x10], sc[0x10];

    HSD_CObjSetFlags(c, 0);
    HSD_CObjSetProjectionType(c, 1);
    HSD_CObjGetViewportf(c, vp);
    HSD_CObjGetScissor(c, sc);
    HSD_CObjSetViewportfx4(c, lbl_80279CA8.v, lbl_80279CB4.v, lbl_80279CA8.v, lbl_80279CB8.v);
    HSD_CObjSetScissorx4(c, 0, 0x280, 0, 0x1E0);
    v[0].v = lbl_80279CA8.v;
    v[1].v = lbl_80279CA8.v;
    v[2].v = lbl_80279CB0.v;
    HSD_CObjSetEyePosition(c, (void*)v);
    v[0].v = lbl_80279CA8.v;
    v[1].v = lbl_80279CA8.v;
    v[2].v = lbl_80279CA8.v;
    HSD_CObjSetInterest(c, (void*)v);
    HSD_CObjSetRoll(c, lbl_80279CA8.v);
    HSD_CObjSetNear(c, lbl_80279CAC.v);
    HSD_CObjSetFar(c, lbl_80279CBC.v);
    HSD_CObjSetOrtho(c, lbl_80279CA8.v, lbl_80279CB8.v, lbl_80279CA8.v, lbl_80279CB4.v);
    HSD_CObjSetPerspective(c, lbl_80279CC0.v, lbl_80279CC4.v);
    return c;
}

/* GObj de la cámara k: su CObj, dibujo por fn_80064120 y máscara 1 << (k + 0x1A); datos de 0x28 B */
void* fn_800D6248(s32 k) {
    HSD_GObj* g = fn_801D7D88(0, 0, 0x80);
    u64 m = 1ull << (k + 0x1A);
    u8* d;

    /* k == 0x63 (cámara de depuración desde el descriptor lbl_80202128) no se usa en la escena: sin portar */
    CU32(CAM(k), 0x34) = GADDR(fn_800D64E4());
    fn_801D8E70(g, lbl_80277AC3, DP(void, CU32(CAM(k), 0x34)));
    fn_801D86B8(g, GFNP(fn_80064120), (u8)(k + 0x1E));
    CU32(g, 0x24) = (u32)m | 1;
    CU32(g, 0x20) = (u32)(m >> 32);
    d = (u8*)F_LoadMalloc(lbl_80222BA8, 0x28);
    CS32(d, 0x0) = k;
    CS32(d, 0x4) = 0;
    CS32(d, 0x8) = 0;
    CS32(d, 0xC) = 0;
    CF32(d, 0x10) = lbl_80279CA8.v;
    CF32(d, 0x14) = lbl_80279CA8.v;
    CF32(d, 0x18) = lbl_80279CB0.v;
    CF32(d, 0x1C) = lbl_80279CA8.v;
    CF32(d, 0x20) = lbl_80279CA8.v;
    CF32(d, 0x24) = lbl_80279CA8.v;
    fn_801D8F38(g, 0, GFNP(fn_800D6490), d);
    return (void*)g;
}

/* tarea de la cámara k (+4); con +0xC, además sigue a su personaje (estado de 0x674 B en +0x10) */
s32 fn_800D605C(gs32* t, u32 msg) {
    u8* w = (u8*)t;
    s32 k = CS32(w, 0x4);

    if (msg != 0) {
        if (msg & 1) {
            t->v = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (t->v) {
    case 0:
        t->v = 1;
        fn_800A0504(4, 0);
        CU32(w, 0x684) = GADDR(fn_800D6248(k));
        CU32(CAM(k), 0x30) = CU32(w, 0x684);
        if (CS32(w, 0xC) != 0) {
            memset(w + 0x10, 0, 0x674);
            CS32(w, 0x10) = 0x93;
            CF32(w, 0x64) = lbl_80279CAC.v;
            CS32(w, 0xE4) = 0x438E;
            fn_80020010(w + 0x10, 1);
            fn_8001EC94(w + 0x10, CU32(DP(u8, CU32(w, 0x684)), 0x28));
            CU32(CAM(k), 0x44) = GADDR(w + 0x10);
        }
        fn_800D41B8((u8)(k + 0x1E), 0);
        fn_800D3CC0(1);
        break;
    case 1:
        if (CS32(w, 0xC) != 0) {
            if (CU32(lbl_80222EB0 + (k << 6), 0x28) & 0x1000) CS32(w, 0x8) ^= 1;
            fn_800D5E14(w + 0x10, 0, CS32(w, 0x8));
            fn_8001EC94(w + 0x10, CU32(DP(u8, CU32(w, 0x684)), 0x28));
        }
        break;
    case 0xF0:
        t->v = 0xF1;
        break;
    case 0xF1:
        t->v = -1;
        fn_800D64BC(DP(void, CU32(w, 0x684)));
        CU32(CAM(k), 0x30) = 0;
        TskFree((void*)t);
        break;
    }
    return 0;
}

/* registrar la tarea de la cámara k (x = seguir al personaje) */
void fn_800D65F8(s32 k, s32 x) {
    u8* t = (u8*)TskSetPrevMalloc(5, GFNP(fn_800D605C), 0x68C);

    if (t != NULL) {
        memset(t, 0, 0x68C);
        CS32(t, 0x0) = 0;
        CS32(t, 0x4) = k;
        CS32(t, 0xC) = x;
    }
}

/* RKO (08/10/26 13:33) — T5.54: liberación de los datos de usuario del GObj de fn_800D3F3C (kind 2): los datos son la
 * propia tarea de fn_800D40D4, así que al destruir el GObj (estado 0xF1) la tarea sale de la lista. Con el stub UNIMPL
 * la tarea seguía viva con el GObj ya liberado: el siguiente TskSendMsg(1) la rearmaba y volvía a liberar ese GObj (ya
 * reasignado a otro dueño) → doble entrada en la lista libre de GObj y caída pasado el frame 3000. */
void call_zz_80014968_1(void* p) {
    TskFree(p);
}

/* RKO (02/10/26 14:25) — T5.47: tarea de 0xC B (estado, GObj de fn_800D3F3C, x) que registra fn_800D41B8 para el enlace
 * de GX link. Estado 0 → 0xF8 (queda parada); el 1 solo mira la pausa (lbl_80222FB0) y en los dos casos no hace nada;
 * con el mensaje de fin (bit 0) pasa a 0xF0 → 0xF1, que borra el GObj y la deja a -1. */
void* fn_800D3F3C(void* t, u8 link);
s32 fn_800D40D4(gs32* t, u32 msg);

s32 fn_800D40D4(gs32* t, u32 msg) {
    if (msg != 0) {
        if (msg & 1) {
            t->v = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (t->v) {
    case 0:
        t->v = 0xF8;
        break;
    case 0xF0:
        t->v = 0xF1;
        /* fall through */
    case 0xF1:
        fn_801D7E68(DP(HSD_GObj, CU32(t, 0x4)));
        t->v = -1;
        return 1;
    }
    return 0;
}

/* registrar la tarea anterior con el GObj del enlace link (prioridad 5) */
void fn_800D41B8(u8 link, s32 x) {
    u8* t = (u8*)TskSetPrevMalloc(5, GFNP(fn_800D40D4), 0xC);

    if (t != NULL) {
        u32 g = GADDR(fn_800D3F3C(t, link));

        fn_800D3CC0(0);
        memset(t, 0, 0xC);
        CS32(t, 0x0) = 0;
        CU32(t, 0x4) = g;
        CS32(t, 0x8) = x;
    }
}

/* RKO (29/10/26 11:11) — T5.77 (P2): C del port de fn_800D4F64 (0x61/2C: la ランキング de personajes) y fn_800D5198 (0x61/26 y
 * fn_8002E580: el puesto en una tabla de récords), desde el asm de GNT4 (SCON4 no parchea 0x800D4F64-0x800D56C4;
 * cmpver: iguales en las dos versiones). lbl_80210C88 (.data): +0x15C ids de los 39 personajes, +0x210 su bit en la
 * máscara de desbloqueo, +0x2B8 un orden de desempate por id; +0x24…+0xE4, tablas de récords de 6 palabras.
 * lbl_80224B58 (.bss, la partida): +0x1398 + id·0xE = veces que se ha elegido el personaje (u16). */
#include "guest/ppcint.h"
extern u8 lbl_80210C88[];
extern u8 lbl_80224B58[];
extern u8 lbl_80242BC8[];           /* lista de la ランキング: desde +0x8, 8 B por personaje (id, % · 100) */
/* direcciones en u32 como el asm (los índices vienen de datos) */
#define RK_TBL(o) (DP(gu32, GADDR(lbl_80210C88) + (u32)(o))->v)
#define RK_USE(id) (DP(gu16, GADDR(lbl_80224B58) + 0x1398u + (u32)(id) * 0xEu)->v)
#define RK_ID(i) CU32(lbl_80242BC8, (u32)(i) * 8u)
#define RK_PCT(i) CU32(lbl_80242BC8, (u32)(i) * 8u + 4u)
void fn_800D4F64(u32 a, u32 b);
s32 fn_800D5198(s32 k);

/* fn_800D4F64(a, b): de los personajes 1-39 desbloqueados (los 32 primeros con la máscara a, los demás con b), total de
 * elecciones; después la lista de lbl_80242BC8 (desde la entrada 1) con el id y elecciones·10000/total (divwu: 0 con
 * total 0, como Gekko), y la ordena de mayor a menor (intercambio en sitio contra cada entrada siguiente; con el mismo
 * porcentaje, el de menor +0x2B8[id] primero, intercambiando solo el id). El asm acaba con un bucle vacío de 4 vueltas
 * y deja 0x24 en r3 (seq8.c no lo lee). */
void fn_800D4F64(u32 a, u32 b) {
    u32 total = 0;
    u32 n = 1;
    u32 i;
    u32 j;
    s32 k;

    for (k = 1; k < 40; k++) {
        u32 w = RK_TBL(0x20C + (u32)k * 4u);

        if (k < 0x21 ? (a & w) : (b & w)) total += RK_USE(RK_TBL(0x158 + (u32)k * 4u));
    }
    for (k = 1; k < 40; k++) {
        u32 id = RK_TBL(0x158 + (u32)k * 4u);
        u32 w = RK_TBL(0x20C + (u32)k * 4u);

        if (k < 0x21 ? (a & w) : (b & w)) {
            RK_ID(n) = id;
            RK_PCT(n) = PPC_DIVWU(RK_USE(id) * 0x2710u, total);
            n++;
        }
    }
    for (i = 1; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            u32 pi = RK_PCT(i);
            u32 pj = RK_PCT(j);

            if (pi < pj) {
                u32 t = RK_ID(i);

                RK_ID(i) = RK_ID(j);
                RK_PCT(i) = RK_PCT(j);
                RK_ID(j) = t;
                RK_PCT(j) = pi;
            } else {
                u32 ii = RK_ID(i);
                u32 ij = RK_ID(j);

                if ((s32)RK_TBL(0x2B8 + ii * 4u) > (s32)RK_TBL(0x2B8 + ij * 4u) && pi == pj) {
                    RK_ID(i) = ij;
                    RK_ID(j) = ii;
                }
            }
        }
    }
}

/* fn_800D5198(k): puesto (0-6) del valor del jugador en la tabla de récords k: el valor es el campo del jugador en
 * estado 2 (la entrada 1 gana si las dos lo están); 6 si no entra. k (sin signo): 0, 1 y > 10 → 0; 2, 5, 6 y 8 → +0x64
 * de la entrada (tablas +0x3C, +0x54, +0xCC, +0xE4); 4 y 9 → +0x30 (tablas +0x24 y +0xB4); 7 → la suma de los +0x30
 * de las dos (tabla +0x9C): el puesto es el primero con tabla ≤ valor (sin signo). 3 y 10 → +0x84 (tiempo: tablas
 * +0x6C y +0x84), el primero con tabla > valor. Sin ninguna entrada en estado 2 (salvo en 7) el asm compara con el r0
 * de su llamador (sin iniciar): el port usa 0. */
static s32 rk_puesto(u32 tbl, u32 v, s32 mayor) {
    s32 i;

    for (i = 0; i < 6; i++) {
        u32 t = RK_TBL(tbl + (u32)i * 4u);

        if (mayor ? (t > v) : (t <= v)) return i;
    }
    return 6;
}

s32 fn_800D5198(s32 k) {
    u32 v = 0;
    u32 f;
    u32 tbl;
    s32 mayor = 0;

    switch ((u32)k) {
    case 2: f = 0x64; tbl = 0x3C; break;
    case 3: f = 0x84; tbl = 0x6C; mayor = 1; break;
    case 4: f = 0x30; tbl = 0x24; break;
    case 5: f = 0x64; tbl = 0x54; break;
    case 6: f = 0x64; tbl = 0xCC; break;
    case 7:
        if (((gs16*)(lbl_802261D8 + 0x152))->v == 2) v = CU32(lbl_802261D8, 0x17C);
        if (((gs16*)(lbl_802261D8 + 0x40E))->v == 2) v += CU32(lbl_802261D8, 0x438);
        return rk_puesto(0x9C, v, 0);
    case 8: f = 0x64; tbl = 0xE4; break;
    case 9: f = 0x30; tbl = 0xB4; break;
    case 10: f = 0x84; tbl = 0x84; mayor = 1; break;
    default: return 0;
    }
    if (((gs16*)(lbl_802261D8 + 0x152))->v == 2) v = CU32(lbl_802261D8, 0x14C + f);
    if (((gs16*)(lbl_802261D8 + 0x40E))->v == 2) v = CU32(lbl_802261D8, 0x408 + f);
    return rk_puesto(tbl, v, mayor);
}
#undef RK_PCT
#undef RK_ID
#undef RK_USE
#undef RK_TBL

/* RKO (29/10/26 11:40) — T5.77 (P2): fn_800D47A4 y fn_800D47BC (0x61/2B; y fn_80158710, el detalle de la ランキング, con el bit
 * 0x80000 de la celda), desde el asm: el % y el id de la entrada i de la lista de lbl_80242BC8 que llena fn_800D4F64. */
s32 fn_800D47A4(s32 i);
s32 fn_800D47BC(s32 i);

s32 fn_800D47A4(s32 i) {
    return (s32)(DP(gu32, GADDR(lbl_80242BC8) + (u32)i * 8u + 4u)->v);
}

s32 fn_800D47BC(s32 i) {
    return (s32)(DP(gu32, GADDR(lbl_80242BC8) + (u32)i * 8u)->v);
}

/* RKO (29/10/26 13:53) — T5.77 (P2): fn_800D434C(k, idx) (61/2E; y fn_80158710, el detalle de la ランキング: 4816 llamadas en
 * modo_reglas_ranking), desde el asm de GNT4 (SCON4 no la parchea; cmpver: igual en las dos versiones): el puesto (0-6)
 * del registro idx de la tabla de récords k (fn_80056558(idx, k), que el asm llama siempre, antes de mirar k) en las
 * mismas tablas de lbl_80210C88 que fn_800D5198 (jumptable_80211048, k sin signo): 0, 1 y > 10 → 0; 2, 5, 6 y 8 → +0x1C
 * del registro, con signo (tablas +0x3C, +0x54, +0xCC, +0xE4); 4, 7 y 9 → +0x10, sin signo (+0x24, +0x9C, +0xB4): el
 * primero con tabla ≤ valor; 3 y 10 → +0x14 con signo (tiempo: +0x6C, +0x84), el primero con tabla > valor. */
u8* fn_80056558(s32 i, s32 t);         /* code_8005633c.c */
s32 fn_800D434C(s32 k, s32 idx);

static s32 rk_puesto_reg(u32 tbl, u32 v, s32 con_signo, s32 mayor) {
    s32 i;

    for (i = 0; i < 6; i++) {
        u32 t = DP(gu32, GADDR(lbl_80210C88) + tbl + (u32)i * 4u)->v;
        s32 m = con_signo ? (mayor ? (s32)t > (s32)v : (s32)t <= (s32)v) : (t <= v);

        if (m) return i;
    }
    return 6;
}

s32 fn_800D434C(s32 k, s32 idx) {
    u8* r = fn_80056558(idx, k);

    switch ((u32)k) {
    case 2: return rk_puesto_reg(0x3C, CU32(r, 0x1C), 1, 0);
    case 3: return rk_puesto_reg(0x6C, CU32(r, 0x14), 1, 1);
    case 4: return rk_puesto_reg(0x24, CU32(r, 0x10), 0, 0);
    case 5: return rk_puesto_reg(0x54, CU32(r, 0x1C), 1, 0);
    case 6: return rk_puesto_reg(0xCC, CU32(r, 0x1C), 1, 0);
    case 7: return rk_puesto_reg(0x9C, CU32(r, 0x10), 0, 0);
    case 8: return rk_puesto_reg(0xE4, CU32(r, 0x1C), 1, 0);
    case 9: return rk_puesto_reg(0xB4, CU32(r, 0x10), 0, 0);
    case 10: return rk_puesto_reg(0x84, CU32(r, 0x14), 1, 1);
    default: return 0;
    }
}
/* RKO (30/10/26 08:07) — T5.79 (P2): las 15 funciones que quedaban sin C en la TU, desde el asm de GNT4. Tipos de celda de
 * los menús (fn_800D8B98/fn_800D8D50, tcg_type.c: reciben la DIRECCIÓN de la celda en curso, TcgCell**), la animación de
 * celdas de 0x61/06 (tarea fn_800D57C8), las cifras de 0x61/28, la cámara de la escena (fn_800D5E14 → fn_800D5D48) y la
 * cámara de depuración (fn_800D6468). Las sumas en coma flotante van con PPC_FADDS/PPC_FSUBS en el orden de frA/frB del
 * asm y las conversiones entero → float son con signo (0x4330…/0x80000000 + xoris, fsubs: en simple). */
#include "guest/ppcfp.h"
#include "game/tcgseq.h"
extern u8 lbl_80210D84[];           /* .data: nombre de cada personaje (char*, desde el id 1) */
extern char lbl_80279C68[];         /* "%s" */
extern char lbl_80279C78[];         /* unidad de las tablas de récords (Shift-JIS) de fn_800D4ACC */
extern char lbl_80279C80[];         /* ídem, fn_800D4C54 */
extern char lbl_80279C88[];         /* ídem, fn_800D4DDC */
extern const gf32 lbl_80279C5C;     /* 100.0 */
extern const gf32 lbl_80279C60;     /* 36.0 */
extern const gf32 lbl_80279C64;     /* 12.0 */
extern const gf32 lbl_80279C6C;     /* 380.0 */
extern const gf32 lbl_80279C70;     /* 20.0 */
extern const gf32 lbl_80279C74;     /* 404.0 */
void print_text_to_screen(s32 x, s32 y, s32 w, s32 h, u32 rgba, char* fmt, ...);
void fn_800828E8(s16 x0, s16 x1, s16 y0, s16 y1);                            /* code_8007f7e0.c */
void fn_800DD7F8(s32 tex, s32 x, s32 y, s32 a3, s32 a4, s32 w, s32 h, u32 rgba, s32 val, s32 n, s32 z);
void fn_800DD254(s32 tex, s32 x, s32 y, s32 a3, s32 a4, u32 rgba, s32 val, s32 n, s32 f);
void fn_800DD49C(s32 tex, s32 x, s32 y, s32 a3, s32 a4, s32 w, s32 h, u32 rgba, s32 val, s32 n, s32 z, s32 k);
void fn_8001D8E4(void* cam, void* mtx, void* chr, s32 x, s32 flag);         /* camera.c */
void fn_80024530(void* cam, u32 x, s32 n);                                   /* ídem (r4 no se lee) */
void fn_800290B8(void* cam, u32 x, s32 n);                                   /* ídem */
void fn_8002009C(void* cam);                                                 /* ídem (solo r3) */
void fn_80024ADC(void* cam);                                                 /* ídem */
void fn_80026734(void* cam);                                                 /* ídem */
void fn_80025EC8(void* cam);                                                 /* ídem */
void fn_80026B5C(void* cam);                                                 /* ídem */
void* HSD_CObjLoadDesc(void* desc);                                          /* cobj.c */
void fn_800D4248(char* dst, s32 n);
void fn_800D47D0(TcgCell** pc);
void fn_800D49A4(TcgCell** pc);
void fn_800D4ACC(TcgCell** pc);
void fn_800D4C54(TcgCell** pc);
void fn_800D4DDC(TcgCell** pc);
s32 fn_800D56C4(s32 x, s32 n);
s32 fn_800D5710(void* p);
s32 fn_800D577C(void* p);
s32 fn_800D57C8(u8* t, u32 msg);
s32 fn_800D58E4(u16 i, u16 a, u16 b, u16 c, s32 z);
void fn_800D59B0(TcgCell** pc);
void fn_800D5D48(void* cam, s32 x);
void* fn_800D6468(void* desc, u32 a, u32 b);

/* nombre del personaje id (tabla de lbl_80210D84 desde el id 1; índice en u32 como el asm) */
#define ST_NOMBRE(id) DP(char, DP(gu32, GADDR(lbl_80210D84) + ((u32)(id) << 2) - 4u)->v)

/* fn_800D4248(dst, n): n en cifras de ancho completo de Shift-JIS (0x82, 0x4F + cifra), de la más alta a la más baja, sin
 * terminador; con n ≤ 0, nada. Las cifras van antes a un búfer de la pila (de la más baja a la más alta, divw por 10) */
void fn_800D4248(char* dst, s32 n) {
    s8 d[0x18];
    s32 k = 0;

    while (n > 0) {
        s32 q = n / 10;

        d[k++] = (s8)(n - q * 10);
        n = q;
    }
    while (k > 0) {
        k--;
        dst[0] = (char)0x82;
        dst[1] = (char)(d[k] + 0x4F);
        dst += 2;
    }
}

/* fn_800D47D0 (tipo de celda de fn_800D8B98): la lista de la ランキング que llena fn_800D4F64 (lbl_80242BC8, desde la entrada
 * 1, unkEC entradas; cmplw: sin signo): por entrada, el nombre del personaje (print_text_to_screen "%s" en (unk3C + 100,
 * unk40 + 36 − 12 + 0x40·fila), 24 × 24) y su % (fn_800DD49C en (unk3C + 380, unk40 + 36 + 0x40·fila)), recortado a
 * x 0x50-0x230 / y 0x50-0x190 */
void fn_800D47D0(TcgCell** pc) {
    TcgCell* c = *pc;
    u32 n = (u32)c->unkEC;
    u32 e = GADDR(lbl_80242BC8) + 8u;
    u32 i;
    s32 dy = 0;

    fn_800828E8(0x50, 0x230, 0x50, 0x190);
    for (i = 1; i <= n; i++) {
        f32 y = PPC_FSUBS(PPC_FADDS(lbl_80279C60.v, c->unk40), lbl_80279C64.v);

        print_text_to_screen(PPC_FCTIWZ(PPC_FADDS(lbl_80279C5C.v, c->unk3C)), PPC_FCTIWZ(PPC_FADDS(y, (f32)dy)), 0x18, 0x18,
                             0xFFFFFFFFu, lbl_80279C68, ST_NOMBRE(DP(gu32, e)->v));
        fn_800DD49C(0x8F, PPC_FCTIWZ(PPC_FADDS(lbl_80279C6C.v, c->unk3C)),
                    PPC_FCTIWZ(PPC_FADDS(PPC_FADDS(lbl_80279C60.v, c->unk40), (f32)dy)), 0x10, 0x20, 0x64, 0x64, 0xFFFFFFFFu,
                    (s32)DP(gu32, e + 4u)->v, 0, 0, 2);
        e += 8u;
        dy += 0x40;
    }
    fn_800828E8(0, 0x280, 0, 0x1E0);
}

/* fn_800D49A4 (tipo de celda): el registro unkEC de la tabla de récords 3 (fn_80056558): nombre del personaje (s16 +0x20)
 * en (unk3C + 20, unk40 + 36 − 12) y su tiempo (+0x14, fn_800DD254) en (unk3C + 380, unk40 + 36) */
void fn_800D49A4(TcgCell** pc) {
    TcgCell* c = *pc;
    u8* r;

    fn_800828E8(0x50, 0x230, 0x50, 0x190);
    r = fn_80056558(c->unkEC, 3);
    print_text_to_screen(PPC_FCTIWZ(PPC_FADDS(lbl_80279C70.v, c->unk3C)),
                         PPC_FCTIWZ(PPC_FSUBS(PPC_FADDS(lbl_80279C60.v, c->unk40), lbl_80279C64.v)), 0x18, 0x18, 0xFFFFFFFFu,
                         lbl_80279C68, ST_NOMBRE((s32)((gs16*)(r + 0x20))->v));
    fn_800DD254(0x8F, PPC_FCTIWZ(PPC_FADDS(lbl_80279C6C.v, c->unk3C)), PPC_FCTIWZ(PPC_FADDS(lbl_80279C60.v, c->unk40)), 0x10,
                0x20, 0xFFFFFFFFu, CS32(r, 0x14), 0, 0);
    fn_800828E8(0, 0x280, 0, 0x1E0);
}

/* fn_800D4ACC / fn_800D4C54 / fn_800D4DDC (tipos de celda): el registro unkEC de la tabla de récords k (5, 2 y 4): nombre
 * del personaje como en fn_800D49A4, el valor (+0x1C, +0x1C y +0x10; fn_800DD7F8) en (unk3C + 380, unk40 + 36) y la unidad
 * ("%s" de .sdata2) en (unk3C + 404, unk40 + 36 − 12) */
static void st_record(TcgCell* c, s32 k, u32 off, char* unidad) {
    u8* r;

    fn_800828E8(0x50, 0x230, 0x50, 0x190);
    r = fn_80056558(c->unkEC, k);
    print_text_to_screen(PPC_FCTIWZ(PPC_FADDS(lbl_80279C70.v, c->unk3C)),
                         PPC_FCTIWZ(PPC_FSUBS(PPC_FADDS(lbl_80279C60.v, c->unk40), lbl_80279C64.v)), 0x18, 0x18, 0xFFFFFFFFu,
                         lbl_80279C68, ST_NOMBRE((s32)((gs16*)(r + 0x20))->v));
    fn_800DD7F8(0x8F, PPC_FCTIWZ(PPC_FADDS(lbl_80279C6C.v, c->unk3C)), PPC_FCTIWZ(PPC_FADDS(lbl_80279C60.v, c->unk40)), 0x10,
                0x20, 0x64, 0x64, 0xFFFFFFFFu, CS32(r, off), 0, 0);
    print_text_to_screen(PPC_FCTIWZ(PPC_FADDS(lbl_80279C74.v, c->unk3C)),
                         PPC_FCTIWZ(PPC_FSUBS(PPC_FADDS(lbl_80279C60.v, c->unk40), lbl_80279C64.v)), 0x18, 0x18, 0xFFFFFFFFu,
                         lbl_80279C68, unidad);
    fn_800828E8(0, 0x280, 0, 0x1E0);
}

void fn_800D4ACC(TcgCell** pc) {
    st_record(*pc, 5, 0x1C, lbl_80279C78);
}

void fn_800D4C54(TcgCell** pc) {
    st_record(*pc, 2, 0x1C, lbl_80279C80);
}

void fn_800D4DDC(TcgCell** pc) {
    st_record(*pc, 4, 0x10, lbl_80279C88);
}

/* fn_800D56C4(x, n) (0x61/28): cuántas de las n primeras potencias de 10 de lbl_80210C88 (1, 10, 100…) caben en x
 * (divw ≠ 0, con la semántica de Gekko); con x = 0, cuenta la primera y para. Es el número de cifras de x */
s32 fn_800D56C4(s32 x, s32 n) {
    u32 t = GADDR(lbl_80210C88);
    s32 k = 0;
    s32 i;

    for (i = 0; i < n; i++, t += 4u) {
        if (PPC_DIVW(x, (s32)DP(gu32, t)->v) != 0) {
            k++;
        } else if (x == 0) {
            k++;
            break;
        }
    }
    return k;
}

/* animación de una celda (0xC B; en la tarea de fn_800D58E4, en +0x4; en fn_800D59B0, en la pila): +0x0 (u16) primer
 * fotograma, +0x2 (u16) último, +0x4 (u16) frames por fotograma, +0x6 (u8) en bucle, +0x8 (s16) actual, +0xA (s16) frames
 * que le quedan */
#define AN_U16(a, o) (((gu16*)((u8*)(a) + (o)))->v)
#define AN_S16(a, o) (((gs16*)((u8*)(a) + (o)))->v)

/* fn_800D5710: un paso hacia el último (lhz: sin signo); al llegar (cmpw de lha con lhz), sin bucle devuelve 0 y con bucle
 * vuelve al primero; recarga el contador y devuelve 1 */
s32 fn_800D5710(void* p) {
    if (AN_U16(p, 0x0) < AN_U16(p, 0x2)) {
        AN_S16(p, 0x8) = (s16)(AN_S16(p, 0x8) + 1);
    } else if (AN_U16(p, 0x0) > AN_U16(p, 0x2)) {
        AN_S16(p, 0x8) = (s16)(AN_S16(p, 0x8) - 1);
    }
    if ((s32)AN_S16(p, 0x8) == (s32)AN_U16(p, 0x2)) {
        if (*((u8*)p + 0x6) == 0) return 0;
        AN_U16(p, 0x8) = AN_U16(p, 0x0);
    }
    AN_U16(p, 0xA) = AN_U16(p, 0x4);
    return 1;
}

/* fn_800D577C: -1 si el contador ya está a 0 (o negativo); si no, lo baja y, al llegar a 0, avanza (fn_800D5710); 1 si aún
 * quedan frames */
s32 fn_800D577C(void* p) {
    s32 t = AN_S16(p, 0xA);

    if (t <= 0) return -1;
    AN_S16(p, 0xA) = (s16)(t - 1);
    if ((s16)(t - 1) > 0) return 1;
    return fn_800D5710(p);
}

/* fn_800D57C8: tarea de 0x12 B de fn_800D58E4: +0x0 (u8) estado, +0x2 (u16) celda, +0x4 la animación. Estado 0 → 1; en el
 * 1, fuera de pausa (lbl_80222FB0), avanza la animación: mientras siga (≠ 0) pone el fotograma actual en los 16 bits bajos
 * de unk4 de la celda (de la celda en curso, get_lpCTD, que el asm pide siempre, también con mensaje) y, al acabar, 0xF1;
 * mensaje de fin (bit 0) → 0xF0 → 0xF1 → 0xFF y TskFree */
s32 fn_800D57C8(u8* t, u32 msg) {
    _TCGCELLDATA* cd = get_lpCTD();

    if (msg != 0) {
        if (msg & 1) {
            t[0] = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (t[0]) {
    case 0:
        t[0] = 1;
        break;
    case 1:
        if (lbl_80222FB0.value != 0) break;
        if (fn_800D577C(t + 4) != 0) {
            u32 ca = DP(gu32, GADDR(cd) + 0x8u)->v + (u32)AN_U16(t, 0x2) * 0xF4u;

            DP(gu32, ca + 0x4u)->v = (DP(gu32, ca + 0x4u)->v & 0xFFFF0000u) | ((u32)(s32)AN_S16(t, 0xC) & 0xFFFFu);
        } else {
            t[0] = 0xF1;
        }
        break;
    case 0xF0:
        t[0] = 0xF1;
        break;
    case 0xF1:
        t[0] = 0xFF;
        TskFree((void*)t);
        break;
    }
    return 0;
}

/* fn_800D58E4(i, a, b, c, z) (0x61/06): registra la tarea anterior (prioridad 6) para animar la celda i del fotograma a al b,
 * c frames por fotograma (z: en bucle); +0x10 = 1 si a ≤ b, -1 si no. Devuelve c·|b − a| (lo que dura), con o sin tarea */
s32 fn_800D58E4(u16 i, u16 a, u16 b, u16 c, s32 z) {
    u8* t = (u8*)TskSetPrevMalloc(6, GFNP(fn_800D57C8), 0x12);
    s32 d;

    if (t != NULL) {
        memset(t, 0, 0x12);
        t[0] = 0;
        AN_U16(t, 0x2) = i;
        AN_U16(t, 0xC) = a;
        AN_U16(t, 0x4) = a;
        AN_U16(t, 0x6) = b;
        AN_U16(t, 0xE) = c;
        AN_U16(t, 0x8) = c;
        t[0xA] = (u8)z;
        t[0x10] = a <= b ? 1 : 0xFF;
    }
    d = (s32)b - (s32)a;
    if (d < 0) d = -d;
    return (s32)((u32)c * (u32)d);
}

/* fn_800D59B0 (tipo de celda de fn_800D8D50): la animación de la celda en las 6 palabras de unkEC (+0x0 primero, +0x4
 * último, +0x8 frames por fotograma, +0xC en bucle, +0x10 actual, +0x14 frames que quedan), copiada a la pila con los
 * tamaños de fn_800D577C; si la celda tiene textura y la animación sigue, el fotograma va a los 16 bits bajos de unk4 y
 * actual y contador vuelven a unkEC (extendidos con signo) */
void fn_800D59B0(TcgCell** pc) {
    TcgCell* c = *pc;
    u32 e = (u32)c->unkEC;
    u8 a[0xC];

    AN_U16(a, 0x0) = (u16)DP(gu32, e + 0x0u)->v;
    AN_U16(a, 0x2) = (u16)DP(gu32, e + 0x4u)->v;
    AN_U16(a, 0x4) = (u16)DP(gu32, e + 0x8u)->v;
    a[0x6] = (u8)DP(gu32, e + 0xCu)->v;
    AN_U16(a, 0x8) = (u16)DP(gu32, e + 0x10u)->v;
    AN_U16(a, 0xA) = (u16)DP(gu32, e + 0x14u)->v;
    if (c->unk4 == -1) return;
    if (fn_800D577C(a) == 0) return;
    c->unk4 = (s32)(((u32)c->unk4 & 0xFFFF0000u) | ((u32)(s32)AN_S16(a, 0x8) & 0xFFFFu));
    DP(gs32, e + 0x10u)->v = AN_S16(a, 0x8);
    DP(gs32, e + 0x14u)->v = AN_S16(a, 0xA);
}
#undef AN_S16
#undef AN_U16

/* fn_800D5D48(cam, x) (modo 2 de fn_800D5E14): la matriz +0x21C sigue al hueco +0x1C del personaje +0x24 (fn_8001D8E4, con
 * el flag del bit 0x100 de +0x50) y después la cámara según +0x50: 0x8000 o 0x10000 → fn_80024ADC, 0x200 → fn_80026734,
 * 0x400 → fn_80025EC8, si no fn_80026B5C (x va en r4 y ninguna lo lee) */
void fn_800D5D48(void* cam, s32 x) {
    u8* p = (u8*)cam;
    u32 f;

    (void)x;
    fn_8001D8E4(p, p + 0x21C, DP(void, CU32(p, 0x24)), CS32(p, 0x1C), (CU32(p, 0x50) & 0x100) ? 1 : 0);
    f = CU32(p, 0x50);
    if ((f & 0x8000) || (f & 0x10000)) {
        fn_80024ADC(p);
    } else if (f & 0x200) {
        fn_80026734(p);
    } else if (f & 0x400) {
        fn_80025EC8(p);
    } else {
        fn_80026B5C(p);
    }
}

/* fn_800D5E14(cam, x, b) (cada frame de la tarea de cámara fn_800D605C): con el modo +0x4 = 2 o 4, fn_80024530; con b = 1,
 * fn_800290B8 y nada más; si no, fuera de pausa: la primera vez (+0x8 = 0) o con el bit 0x80 de +0x0, cuenta en +0x8, el
 * modo 5 pasa a 3 y se quita el bit; después, según el modo: 0 fn_800290B8, 2 fn_800D5D48, 4 fn_8002009C (1, 3 y el resto,
 * nada) */
void fn_800D5E14(void* p, s32 a, s32 b) {
    u8* c = (u8*)p;
    s32 m = CS32(c, 0x4);

    if (m == 2 || m == 4) fn_80024530(c, (u32)a, 0);
    if (b == 1) {
        fn_800290B8(c, (u32)a, 0);
        return;
    }
    if (lbl_80222FB0.value != 0) return;
    if (CS32(c, 0x8) == 0 || (CU32(c, 0x0) & 0x80)) {
        CS32(c, 0x8) = CS32(c, 0x8) + 1;
        if (CS32(c, 0x4) == 5) CS32(c, 0x4) = 3;
        CU32(c, 0x0) &= ~0x80u;
    }
    switch (CS32(c, 0x4)) {
    case 0:
        fn_800290B8(c, (u32)a, 0);
        break;
    case 2:
        fn_800D5D48(c, a);
        break;
    case 4:
        fn_8002009C(c);
        break;
    default:
        break;
    }
}

/* fn_800D6468(desc, a, b): +0x18/+0x1C del descriptor = a, b y el CObj de HSD_CObjLoadDesc (la cámara de depuración 0x63 de
 * fn_800D6248, que el port no crea) */
void* fn_800D6468(void* desc, u32 a, u32 b) {
    CU32(desc, 0x18) = a;
    CU32(desc, 0x1C) = b;
    return HSD_CObjLoadDesc(desc);
}
#undef ST_NOMBRE
#endif
