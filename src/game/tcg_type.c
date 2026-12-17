/* RKO (30/09/26 07:49) — T5.42: trozo sin nombre (0x800D868C-0x800D9434, G4NJDA; entre seq_scene.c y eft_main.c): tipos especiales de celda TCG que despacha TCG_UpdateCellData (fn_800D8B98 por defecto, fn_800D8D50, fn_800D8818, fn_800D874C…). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void F_LoadMalloc();
void GObj_CreateProcWithCallback();
void HSD_CObjAlloc();
void HSD_CObjGetScissor();
void HSD_CObjGetViewportf();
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
void fn_800430AC();
void fn_80064120();
void fn_8006BBF0();
void fn_8006BC48();
void fn_800828E8();
void fn_800849C0();
void fn_800849CC();
void fn_800849F4();
void fn_80084AB0();
void fn_80084B8C();
void fn_80084BB4();
void fn_80084C0C();
void fn_80084C84();
void fn_8009F5F0();
void fn_800D117C();
void fn_800D1380();
void fn_800D1640();
void fn_800D1CB8();
void fn_800D1DC0();
void fn_800D1E38();
void fn_800D1FE0();
void fn_800D2030();
void fn_800D2098();
void fn_800D227C();
void fn_800D2308();
void fn_800D255C();
void fn_800D25E8();
void fn_800D2728();
void fn_800D27E8();
void fn_800D29CC();
void fn_800D2A8C();
void fn_800D2BFC();
void fn_800D2CDC();
void fn_800D3354();
void fn_800D35C8();
void fn_800D3840();
void fn_800D3A90();
void fn_800D3B60();
void fn_800D4248();
void fn_800D47D0();
void fn_800D49A4();
void fn_800D4ACC();
void fn_800D4C54();
void fn_800D4DDC();
void fn_800D59B0();
void fn_800D9648();
void fn_800DD928();
void fn_800DDA34();
void fn_800DDCB0();
void fn_800DDFA0();
void fn_800DE140();
void fn_800DE2D0();
void fn_800DF52C();
void fn_800DFA70();
void fn_800DFBE8();
void fn_800DFCE4();
void fn_800E0034();
void fn_800E04B4();
void fn_800E06F0();
void fn_800E08B4();
void fn_800E0AB8();
void fn_800E0AF8();
void fn_800E0C0C();
void fn_801D7D88();
void fn_801D7E68();
void fn_801D8520();
void fn_801D86B8();
void fn_801D8E20();
void fn_801D8E70();
void fn_801D8F38();
void init_tpl();
extern u8 jumptable_80211244[];
extern u8 lbl_802021E0[];
extern u8 lbl_80211408[];
extern u8 lbl_80211DF8[];
extern u8 lbl_80222BA8[];
extern u8 lbl_802261D8[];
extern u8 lbl_80277AC2[1];
extern u8 lbl_80277AC3[5];
extern const gf32 lbl_80279D38;
extern const gf32 lbl_80279D3C;
extern const gf32 lbl_80279D40;
extern const gf32 lbl_80279D44;
extern const gf32 lbl_80279D48;
extern const gf32 lbl_80279D4C;
extern const gf32 lbl_80279D50;
extern const gf32 lbl_80279D54;
void memset();
void print_character_modifiers();
void print_character_modifiers_2();
void set_rgba();
void set_tex_stretch();
void sprintf();
void fn_800D868C();
void fn_800D874C();
void fn_800D8818();
void fn_800D8904();
void fn_800D8ABC();
void fn_800D8B98();
void fn_800D8D50();
void call_zz_8006bc48_3();
void fn_800D8E84();
void fn_800D8EF4();
void fn_800D8F20();
void fn_800D8F50();
void fn_800D8F54();
void fn_800D9068();
void fn_800D912C();
void fn_800D91F0();
void fn_800D9244();
void fn_800D9378();

asm void fn_800D868C() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    li r0, 0x0
    stfd f31, 0x28(r1)
    fmr f31, f3
    stfd f30, 0x20(r1)
    fmr f30, f2
    stfd f29, 0x18(r1)
    fmr f29, f1
    stw r31, 0x14(r1)
    stw r30, 0x10(r1)
    stw r29, 0xc(r1)
    stw r28, 0x8(r1)
    mr r28, r3
    lwz r29, 0xec(r3)
    lwz r4, 0xf0(r3)
    lwz r31, 0xc0(r3)
    lwz r30, 0xc(r3)
    stw r0, 0xc(r3)
    stw r4, 0xc0(r3)
    bl fn_800D9648
    stw r31, 0xc0(r28)
    cmpwi r29, 0x0
    stw r30, 0xc(r28)
    bge lbl_800D86F8
    li r29, 0x0
lbl_800D86F8:
    li r30, 0x0
    b lbl_800D8718
lbl_800D8700:
    fmr f1, f29
    mr r3, r28
    fmr f2, f30
    fmr f3, f31
    bl fn_800D9648
    addi r30, r30, 0x1
lbl_800D8718:
    cmpw r30, r29
    blt lbl_800D8700
    lwz r0, 0x34(r1)
    lfd f31, 0x28(r1)
    lfd f30, 0x20(r1)
    lfd f29, 0x18(r1)
    lwz r31, 0x14(r1)
    lwz r30, 0x10(r1)
    lwz r29, 0xc(r1)
    lwz r28, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800D874C() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stfd f31, 0x28(r1)
    fmr f31, f3
    stfd f30, 0x20(r1)
    fmr f30, f2
    stfd f29, 0x18(r1)
    fmr f29, f1
    stw r31, 0x14(r1)
    stw r30, 0x10(r1)
    stw r29, 0xc(r1)
    mr r29, r3
    lwz r30, 0xec(r3)
    lwz r0, 0xf0(r3)
    cmpwi r30, 0x0
    bgt lbl_800D8794
    li r30, 0x1
lbl_800D8794:
    cmpwi r0, 0x0
    bne lbl_800D87C8
    li r31, 0x0
    b lbl_800D87BC
lbl_800D87A4:
    fmr f1, f29
    mr r3, r29
    fmr f2, f30
    fmr f3, f31
    bl fn_8009F5F0
    addi r31, r31, 0x1
lbl_800D87BC:
    cmpw r31, r30
    blt lbl_800D87A4
    b lbl_800D87F0
lbl_800D87C8:
    li r31, 0x0
    b lbl_800D87E8
lbl_800D87D0:
    fmr f1, f29
    mr r3, r29
    fmr f2, f30
    fmr f3, f31
    bl fn_800D9648
    addi r31, r31, 0x1
lbl_800D87E8:
    cmpw r31, r30
    blt lbl_800D87D0
lbl_800D87F0:
    lwz r0, 0x34(r1)
    lfd f31, 0x28(r1)
    lfd f30, 0x20(r1)
    lfd f29, 0x18(r1)
    lwz r31, 0x14(r1)
    lwz r30, 0x10(r1)
    lwz r29, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800D8818() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stfd f30, 0x30(r1)
    psq_st f30, 0x38(r1), 0, 0
    stfd f29, 0x20(r1)
    psq_st f29, 0x28(r1), 0, 0
    stw r31, 0x1c(r1)
    mr r31, r3
    fmr f29, f1
    lwz r0, 0xec(r3)
    fmr f30, f2
    fmr f31, f3
    cmpwi r0, -0x1
    beq lbl_800D88D8
    mulli r0, r0, 0xf4
    add r3, r4, r0
    lfs f1, 0x3c(r3)
    lfs f0, 0x40(r3)
    fctiwz f1, f1
    lwz r6, 0x9c(r3)
    fctiwz f0, f0
    lwz r0, 0x98(r3)
    stfd f1, 0x8(r1)
    lwz r4, 0xc(r1)
    stfd f0, 0x10(r1)
    subf r3, r0, r4
    add r0, r4, r0
    lwz r7, 0x14(r1)
    extsh r3, r3
    extsh r4, r0
    subf r5, r6, r7
    add r0, r7, r6
    extsh r5, r5
    extsh r6, r0
    bl fn_800828E8
    fmr f1, f29
    mr r3, r31
    fmr f2, f30
    fmr f3, f31
    bl fn_8009F5F0
    li r3, 0x0
    li r4, 0x280
    li r5, 0x0
    li r6, 0x1e0
    bl fn_800828E8
lbl_800D88D8:
    psq_l f31, 0x48(r1), 0, 0
    lfd f31, 0x40(r1)
    psq_l f30, 0x38(r1), 0, 0
    lfd f30, 0x30(r1)
    psq_l f29, 0x28(r1), 0, 0
    lfd f29, 0x20(r1)
    lwz r0, 0x54(r1)
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_800D8904() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stfd f31, 0x28(r1)
    fmr f31, f3
    stfd f30, 0x20(r1)
    fmr f30, f2
    stfd f29, 0x18(r1)
    fmr f29, f1
    stw r31, 0x14(r1)
    stw r30, 0x10(r1)
    mr r30, r3
    lwz r0, 0x4(r3)
    lwz r31, 0xf0(r3)
    cmpwi r0, -0x1
    beq lbl_800D8A98
    lis r4, lbl_802261D8@ha
    lis r3, 0x8000
    addi r5, r4, lbl_802261D8@l
    lwz r4, 0x8(r5)
    addi r0, r3, 0xc
    and. r0, r4, r0
    bne lbl_800D8A54
    lwz r0, 0x34(r5)
    cmpwi r0, 0x3
    bge lbl_800D8978
    lwz r0, 0x14(r5)
    cmpwi r0, 0x14
    bne lbl_800D8A54
lbl_800D8978:
    lwz r0, 0xec(r30)
    cmpwi r0, 0x0
    bne lbl_800D899C
    li r3, 0x0
    li r4, 0x140
    li r5, 0x0
    li r6, 0xf0
    bl fn_800828E8
    b lbl_800D89F8
lbl_800D899C:
    cmpwi r0, 0x1
    bne lbl_800D89BC
    li r3, 0x140
    li r4, 0x280
    li r5, 0x0
    li r6, 0xf0
    bl fn_800828E8
    b lbl_800D89F8
lbl_800D89BC:
    cmpwi r0, 0x2
    bne lbl_800D89DC
    li r3, 0x0
    li r4, 0x140
    li r5, 0xf0
    li r6, 0x1e0
    bl fn_800828E8
    b lbl_800D89F8
lbl_800D89DC:
    cmpwi r0, 0x3
    bne lbl_800D89F8
    li r3, 0x140
    li r4, 0x280
    li r5, 0xf0
    li r6, 0x1e0
    bl fn_800828E8
lbl_800D89F8:
    fmr f1, f29
    mr r3, r30
    fmr f2, f30
    fmr f3, f31
    bl fn_8009F5F0
    cmpwi r31, 0x1
    bne lbl_800D8A3C
    fmr f1, f29
    mr r3, r30
    fmr f2, f30
    fmr f3, f31
    bl fn_8009F5F0
    fmr f1, f29
    mr r3, r30
    fmr f2, f30
    fmr f3, f31
    bl fn_8009F5F0
lbl_800D8A3C:
    li r3, 0x0
    li r4, 0x280
    li r5, 0x0
    li r6, 0x1e0
    bl fn_800828E8
    b lbl_800D8A98
lbl_800D8A54:
    fmr f1, f29
    mr r3, r30
    fmr f2, f30
    fmr f3, f31
    bl fn_8009F5F0
    cmpwi r31, 0x1
    bne lbl_800D8A98
    fmr f1, f29
    mr r3, r30
    fmr f2, f30
    fmr f3, f31
    bl fn_8009F5F0
    fmr f1, f29
    mr r3, r30
    fmr f2, f30
    fmr f3, f31
    bl fn_8009F5F0
lbl_800D8A98:
    lwz r0, 0x34(r1)
    lfd f31, 0x28(r1)
    lfd f30, 0x20(r1)
    lfd f29, 0x18(r1)
    lwz r31, 0x14(r1)
    lwz r30, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800D8ABC() {
    nofralloc
    stwu r1, -0xc0(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    lis r5, lbl_802021E0@ha
    stw r0, 0xc4(r1)
    addi r4, r4, lbl_802261D8@l
    stw r31, 0xbc(r1)
    addi r31, r5, lbl_802021E0@l
    stw r30, 0xb8(r1)
    stw r29, 0xb4(r1)
    lwz r30, 0x0(r3)
    addi r3, r1, 0x58
    lwz r29, 0x40(r4)
    addi r4, r31, 0x7c
    crclr 6
    bl sprintf
    addi r3, r1, 0x8
    li r4, 0x0
    li r5, 0x50
    bl memset
    lwz r7, 0xc0(r30)
    addi r8, r31, 0xa0
    li r3, 0x104
    li r4, 0x90
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl fn_800430AC
    lis r3, lbl_80211DF8@ha
    slwi r0, r29, 1
    addi r4, r3, lbl_80211DF8@l
    addi r3, r1, 0x8
    add r4, r4, r0
    lha r4, -0x238(r4)
    bl fn_800D4248
    addi r3, r1, 0x58
    addi r4, r31, 0xac
    addi r5, r1, 0x8
    crclr 6
    bl sprintf
    lwz r7, 0xc0(r30)
    addi r8, r1, 0x58
    li r3, 0x12f
    li r4, 0xc0
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl fn_800430AC
    lwz r0, 0xc4(r1)
    lwz r31, 0xbc(r1)
    lwz r30, 0xb8(r1)
    lwz r29, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0xc0
    blr
}

asm void fn_800D8B98() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r5, 0x0(r3)
    lwz r5, 0x14(r5)
    subi r0, r5, 0x64
    cmplwi r0, 0x64
    bgt lbl_800D8D3C
    lis r5, jumptable_80211244@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_80211244@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    bl fn_800D35C8
    b lbl_800D8D3C
    bl fn_800D1640
    b lbl_800D8D3C
    bl fn_800D2308
    b lbl_800D8D3C
    bl fn_800D1FE0
    b lbl_800D8D3C
    bl fn_800D1DC0
    b lbl_800D8D3C
    bl fn_800D27E8
    b lbl_800D8D3C
    bl fn_800D3B60
    li r3, 0x1
    b lbl_800D8D40
    bl fn_800D3A90
    li r3, 0x1
    b lbl_800D8D40
    bl fn_800D2A8C
    b lbl_800D8D3C
    bl fn_800D2098
    b lbl_800D8D3C
    bl fn_800D25E8
    b lbl_800D8D3C
    bl fn_800D117C
    b lbl_800D8D3C
    bl fn_800E08B4
    li r3, 0x1
    b lbl_800D8D40
    bl fn_800E06F0
    li r3, 0x1
    b lbl_800D8D40
    bl fn_800E04B4
    li r3, 0x1
    b lbl_800D8D40
    bl fn_800E0034
    li r3, 0x1
    b lbl_800D8D40
    bl fn_800DFCE4
    li r3, 0x1
    b lbl_800D8D40
    bl fn_800DE140
    li r3, 0x1
    b lbl_800D8D40
    bl fn_800DE2D0
    li r3, 0x1
    b lbl_800D8D40
    bl fn_800DF52C
    li r3, 0x1
    b lbl_800D8D40
    bl fn_800DFBE8
    li r3, 0x1
    b lbl_800D8D40
    bl fn_800D2CDC
    li r3, 0x1
    b lbl_800D8D40
    bl fn_800DFA70
    li r3, 0x1
    b lbl_800D8D40
    bl print_character_modifiers
    li r3, 0x1
    b lbl_800D8D40
    bl print_character_modifiers_2
    li r3, 0x1
    b lbl_800D8D40
    bl fn_800DDFA0
    li r3, 0x1
    b lbl_800D8D40
    bl fn_800DDCB0
    li r3, 0x1
    b lbl_800D8D40
    bl fn_800DDA34
    li r3, 0x1
    b lbl_800D8D40
    bl fn_800DD928
    li r3, 0x1
    b lbl_800D8D40
    bl fn_800E0AF8
    li r3, 0x1
    b lbl_800D8D40
    bl fn_800D47D0
    b lbl_800D8D3C
    bl fn_800D4DDC
    b lbl_800D8D3C
    bl fn_800D4C54
    b lbl_800D8D3C
    bl fn_800D4ACC
    b lbl_800D8D3C
    bl fn_800D49A4
    b lbl_800D8D3C
    bl fn_800D8ABC
lbl_800D8D3C:
    li r3, 0x0
lbl_800D8D40:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D8D50() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r5, 0x0(r3)
    lwz r0, 0x14(r5)
    cmpwi r0, 0x6e
    beq lbl_800D8E28
    bge lbl_800D8DAC
    cmpwi r0, 0x67
    beq lbl_800D8E18
    bge lbl_800D8D94
    cmpwi r0, 0x65
    beq lbl_800D8DF8
    bge lbl_800D8E00
    cmpwi r0, 0x64
    bge lbl_800D8DE8
    b lbl_800D8E54
lbl_800D8D94:
    cmpwi r0, 0x69
    beq lbl_800D8E08
    blt lbl_800D8E20
    cmpwi r0, 0x6d
    bge lbl_800D8DF0
    b lbl_800D8E54
lbl_800D8DAC:
    cmpwi r0, 0x7b
    beq lbl_800D8E10
    bge lbl_800D8DDC
    cmpwi r0, 0x71
    beq lbl_800D8E40
    bge lbl_800D8DD0
    cmpwi r0, 0x70
    bge lbl_800D8E38
    b lbl_800D8E30
lbl_800D8DD0:
    cmpwi r0, 0x73
    bge lbl_800D8E54
    b lbl_800D8E48
lbl_800D8DDC:
    cmpwi r0, 0xc8
    beq lbl_800D8E50
    b lbl_800D8E54
lbl_800D8DE8:
    bl fn_800D3840
    b lbl_800D8E54
lbl_800D8DF0:
    bl fn_800D1CB8
    b lbl_800D8E54
lbl_800D8DF8:
    bl fn_800D255C
    b lbl_800D8E54
lbl_800D8E00:
    bl fn_800D2030
    b lbl_800D8E54
lbl_800D8E08:
    bl fn_800D1E38
    b lbl_800D8E54
lbl_800D8E10:
    bl fn_800D3354
    b lbl_800D8E54
lbl_800D8E18:
    bl fn_800D29CC
    b lbl_800D8E54
lbl_800D8E20:
    bl fn_800D59B0
    b lbl_800D8E54
lbl_800D8E28:
    bl fn_800D2BFC
    b lbl_800D8E54
lbl_800D8E30:
    bl fn_800D227C
    b lbl_800D8E54
lbl_800D8E38:
    bl fn_800D2728
    b lbl_800D8E54
lbl_800D8E40:
    bl fn_800D1380
    b lbl_800D8E54
lbl_800D8E48:
    bl fn_800E0AB8
    b lbl_800D8E54
lbl_800D8E50:
    bl fn_800E0C0C
lbl_800D8E54:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void call_zz_8006bc48_3() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_8006BC48
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D8E84() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x6000
    li r4, 0xa
    stw r0, 0x14(r1)
    li r5, 0x80
    stw r31, 0xc(r1)
    bl fn_801D7D88
    lis r4, lbl_80211408@ha
    mr r31, r3
    addi r0, r4, lbl_80211408@l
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
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D8EF4() {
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

asm void fn_800D8F20() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x0
    stw r0, 0x14(r1)
    bl fn_801D8E20
    cmplwi r3, 0x0
    beq lbl_800D8F40
    bl fn_801D7E68
lbl_800D8F40:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D8F50() {
    nofralloc
    blr
}

asm void fn_800D8F54() {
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
    lfs f1, lbl_80279D38(r2)
    mr r3, r31
    lfs f2, lbl_80279D3C(r2)
    fmr f3, f1
    lfs f4, lbl_80279D40(r2)
    bl HSD_CObjSetViewportfx4
    mr r3, r31
    li r4, 0x0
    li r5, 0x280
    li r6, 0x0
    li r7, 0x1e0
    bl HSD_CObjSetScissorx4
    lfs f1, lbl_80279D38(r2)
    mr r3, r31
    lfs f0, lbl_80279D44(r2)
    addi r4, r1, 0x10
    stfs f1, 0x10(r1)
    stfs f1, 0x14(r1)
    stfs f0, 0x18(r1)
    bl HSD_CObjSetEyePosition
    lfs f0, lbl_80279D38(r2)
    mr r3, r31
    addi r4, r1, 0x10
    stfs f0, 0x10(r1)
    stfs f0, 0x14(r1)
    stfs f0, 0x18(r1)
    bl HSD_CObjSetInterest
    lfs f1, lbl_80279D38(r2)
    mr r3, r31
    bl HSD_CObjSetRoll
    lfs f1, lbl_80279D48(r2)
    mr r3, r31
    bl HSD_CObjSetNear
    lfs f1, lbl_80279D4C(r2)
    mr r3, r31
    bl HSD_CObjSetFar
    lfs f1, lbl_80279D38(r2)
    mr r3, r31
    lfs f2, lbl_80279D40(r2)
    fmr f3, f1
    lfs f4, lbl_80279D3C(r2)
    bl HSD_CObjSetOrtho
    lfs f1, lbl_80279D50(r2)
    mr r3, r31
    lfs f2, lbl_80279D54(r2)
    bl HSD_CObjSetPerspective
    lwz r0, 0x44(r1)
    mr r3, r31
    lwz r31, 0x3c(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_800D9068() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x0
    li r4, 0x0
    stw r0, 0x14(r1)
    li r5, 0x80
    stw r31, 0xc(r1)
    bl fn_801D7D88
    mr r31, r3
    bl fn_800D8F54
    lbz r4, lbl_80277AC3(r13)
    mr r5, r3
    mr r3, r31
    bl fn_801D8E70
    lis r4, fn_80064120@ha
    mr r3, r31
    addi r4, r4, fn_80064120@l
    li r5, 0x1e
    bl fn_801D86B8
    lis r4, 0x200
    li r0, 0x8
    addi r4, r4, 0x21
    lis r3, fn_800D8F50@ha
    stw r4, 0x24(r31)
    addi r4, r3, fn_800D8F50@l
    mr r3, r31
    li r5, 0x0
    stw r0, 0x20(r31)
    bl GObj_CreateProcWithCallback
    lis r3, lbl_80222BA8@ha
    li r4, 0x14
    addi r3, r3, lbl_80222BA8@l
    bl F_LoadMalloc
    lfs f0, lbl_80279D38(r2)
    mr r6, r3
    lis r3, fn_800D8EF4@ha
    li r0, 0x0
    stfs f0, 0x4(r6)
    addi r5, r3, fn_800D8EF4@l
    mr r3, r31
    li r4, 0x0
    stfs f0, 0x8(r6)
    stw r0, 0xc(r6)
    bl fn_801D8F38
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D912C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    beq lbl_800D9168
    clrlwi. r0, r4, 31
    beq lbl_800D9160
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x0(r31)
    b lbl_800D91DC
lbl_800D9160:
    li r3, 0x0
    b lbl_800D91DC
lbl_800D9168:
    lwz r0, 0x0(r31)
    cmpwi r0, 0xf0
    beq lbl_800D91B4
    bge lbl_800D9190
    cmpwi r0, 0x1
    beq lbl_800D91D8
    bge lbl_800D91D8
    cmpwi r0, 0x0
    bge lbl_800D919C
    b lbl_800D91D8
lbl_800D9190:
    cmpwi r0, 0xf2
    bge lbl_800D91D8
    b lbl_800D91C0
lbl_800D919C:
    bl fn_800D8E84
    bl fn_800D9068
    lwz r3, 0x0(r31)
    addi r0, r3, 0x1
    stw r0, 0x0(r31)
    b lbl_800D91D8
lbl_800D91B4:
    li r0, 0xf1
    stw r0, 0x0(r31)
    b lbl_800D91D8
lbl_800D91C0:
    li r0, -0x1
    stw r0, 0x0(r31)
    bl fn_800D8F20
    bl call_zz_8006bc48_3
    mr r3, r31
    bl TskFree
lbl_800D91D8:
    li r3, 0x0
lbl_800D91DC:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D91F0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, fn_800D912C@ha
    li r3, 0x6
    stw r0, 0x14(r1)
    addi r4, r4, fn_800D912C@l
    li r5, 0x4
    stw r31, 0xc(r1)
    bl TskSetPrevMalloc
    mr. r31, r3
    beq lbl_800D9230
    li r4, 0x0
    li r5, 0x4
    bl memset
    li r0, 0x0
    stw r0, 0x0(r31)
lbl_800D9230:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D9244() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lbz r3, 0x5(r3)
    lwz r4, 0xc(r31)
    bl init_tpl
    lwz r0, 0x20(r31)
    lhz r3, 0x6(r31)
    lbz r4, 0x8(r31)
    clrlwi r5, r0, 24
    clrlwi r3, r3, 24
    bl fn_80084C84
    lwz r3, 0x68(r31)
    lwz r0, 0x6c(r31)
    extsh r3, r3
    extsh r4, r0
    bl fn_80084BB4
    lha r3, 0x5c(r31)
    lha r4, 0x5e(r31)
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    lwz r3, 0x24(r31)
    bl set_rgba
    lfs f1, 0x28(r31)
    bl fn_80084AB0
    lfs f1, 0x2c(r31)
    li r3, 0x200
    bl fn_800849F4
    lfs f1, 0x30(r31)
    li r3, 0x400
    bl fn_800849F4
    lfs f1, 0x34(r31)
    li r3, 0x800
    bl fn_800849F4
    addi r3, r31, 0x38
    bl fn_800849CC
    lwz r0, 0x20(r31)
    rlwinm r0, r0, 0, 21, 23
    cmpwi r0, 0x300
    beq lbl_800D9338
    bge lbl_800D930C
    cmpwi r0, 0x200
    beq lbl_800D9328
    bge lbl_800D9358
    cmpwi r0, 0x100
    beq lbl_800D9318
    b lbl_800D9358
lbl_800D930C:
    cmpwi r0, 0x400
    beq lbl_800D9348
    b lbl_800D9358
lbl_800D9318:
    lwz r0, 0x58(r31)
    ori r3, r0, 0x26
    bl fn_80084C0C
    b lbl_800D9360
lbl_800D9328:
    lwz r0, 0x58(r31)
    ori r3, r0, 0x46
    bl fn_80084C0C
    b lbl_800D9360
lbl_800D9338:
    lwz r0, 0x58(r31)
    ori r3, r0, 0x36
    bl fn_80084C0C
    b lbl_800D9360
lbl_800D9348:
    lwz r0, 0x58(r31)
    ori r3, r0, 0x16
    bl fn_80084C0C
    b lbl_800D9360
lbl_800D9358:
    lwz r3, 0x58(r31)
    bl fn_80084C0C
lbl_800D9360:
    bl fn_800849C0
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D9378() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lbz r3, 0x5(r3)
    lwz r4, 0xc(r31)
    bl init_tpl
    lwz r0, 0x20(r31)
    lhz r3, 0x6(r31)
    lbz r4, 0x8(r31)
    clrlwi r5, r0, 24
    clrlwi r3, r3, 24
    bl fn_80084C84
    lwz r3, 0x68(r31)
    lwz r0, 0x6c(r31)
    extsh r3, r3
    extsh r4, r0
    bl fn_80084BB4
    lha r3, 0x5c(r31)
    lha r4, 0x5e(r31)
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    lwz r3, 0x24(r31)
    bl set_rgba
    lfs f1, 0x28(r31)
    bl fn_80084AB0
    lfs f1, 0x2c(r31)
    li r3, 0x200
    bl fn_800849F4
    lfs f1, 0x30(r31)
    li r3, 0x400
    bl fn_800849F4
    lfs f1, 0x34(r31)
    li r3, 0x800
    bl fn_800849F4
    addi r3, r31, 0x38
    bl fn_800849CC
    lwz r3, 0x58(r31)
    bl fn_80084C0C
    bl fn_800849C0
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* RKO (30/09/26 08:02) — T5.42: C del port, escrito desde el asm. Tipos especiales de celda TCG que despacha
 * TCG_UpdateCellData (tcg_upd.c): 20, 27, 28 y 32 (textura repetida o recortada), ≥ 100 (fn_800D8B98 dibuja y
 * fn_800D8D50 actualiza, cada tipo con su función), la condición de la misión (155), la tarea de la cámara y las luces
 * 2D de los menús (fn_800D91F0 → fn_800D912C) y dos sprites de los tipos ≥ 100 (fn_800D9244, fn_800D9378). */
#include "game/tcgseq.h"
#include "game/game.h"
#include "game/gobj.h"
#include "game/slib.h"
#include "game/tsk.h"
#include "guest/ppcfp.h"

extern char lbl_802021E0[];       /* textos Shift-JIS: +0x7C 17 espacios, +0xA0 «クリア条件»,
                                   * +0xAC «%s連弾以上の「連弾」をせよ！» */
extern gs16 lbl_80211DF8[];       /* golpes del combo de cada misión (índice GameCfg.unk40 - 0x11C) */
extern u8 lbl_80211408[];         /* descriptor de las luces de los menús (LObj) */
extern u8 lbl_80277AC2;           /* tipo de objeto de GObj para LObj */
extern u8 lbl_80277AC3;           /* tipo de objeto de GObj para CObj */
extern const gf32 lbl_80279D38;   /* 0.0 */
extern const gf32 lbl_80279D3C;   /* 640.0 */
extern const gf32 lbl_80279D40;   /* 480.0 */
extern const gf32 lbl_80279D44;   /* 64.0 */
extern const gf32 lbl_80279D48;   /* 0.1 */
extern const gf32 lbl_80279D4C;   /* 32768.0 */
extern const gf32 lbl_80279D50;   /* 25.0 */
extern const gf32 lbl_80279D54;   /* 1.27 */

/* primitivas 2D (tex2d.c): misma firma que allí */
void init_tpl(s32 id, u32 layer);
void fn_80084C84(s32 a, s32 b, s32 c);
void fn_80084BB4(s32 x, s32 y);
void set_tex_stretch(s32 w, s32 h);
void fn_80084B8C(s32 z);
void set_rgba(u32 c);
void fn_80084AB0(f32 v);
void fn_800849F4(s32 f, f32 v);
void fn_800849CC(void* uv);
void fn_80084C0C(s32 f);
void fn_800849C0(void);
/* GObj, CObj y luces (gobj*.c, cobj.c, scene_draw.c): misma firma que en stg_obj.c */
HSD_GObj* fn_801D8E20(u16 classifier);
void fn_801D8E70(HSD_GObj* gobj, u8 kind, void* obj);
void fn_801D8520(HSD_GObj* gobj, void* cb, u8 gx_link, u8 priority);
void fn_801D86B8(HSD_GObj* gobj, void* cb, u8 priority);
void fn_801D8F38(HSD_GObj* gobj, u8 kind, void* remove, void* data);
void* HSD_LObjLoadDesc(void* desc);
void fn_8006BBF0(void* gobj, int pass);
void fn_80064120(void* gobj, int pass);
s32 fn_8006BC48(void);                             /* borra todos los GObj de luces (clase 0x6000); devuelve cuántos */
void* HSD_CObjAlloc(void);
void HSD_CObjSetFlags(void* cobj, u32 f);
void HSD_CObjSetProjectionType(void* cobj, s32 t);
void HSD_CObjGetViewportf(void* cobj, void* v);
void HSD_CObjGetScissor(void* cobj, void* v);
void HSD_CObjSetViewportfx4(void* cobj, f32 l, f32 r, f32 t, f32 b);
void HSD_CObjSetScissorx4(void* cobj, u16 a, u16 b, u16 c, u16 d);
void HSD_CObjSetEyePosition(void* cobj, void* v);
void HSD_CObjSetInterest(void* cobj, void* v);
void HSD_CObjSetRoll(void* cobj, f32 x);
void HSD_CObjSetNear(void* cobj, f32 x);
void HSD_CObjSetFar(void* cobj, f32 x);
void HSD_CObjSetOrtho(void* cobj, f32 t, f32 b, f32 l, f32 r);
void HSD_CObjSetPerspective(void* cobj, f32 fov, f32 aspect);
/* sin portar */
void fn_800828E8(s16 x0, s16 x1, s16 y0, s16 y1);  /* recorte del texto 2D (orden 0x99 del búfer de texto) */
void fn_8009F5F0(void* c, f32 sx, f32 sy, f32 rot); /* textura de la celda (unk4) */
void fn_800D9648(void* c, f32 sx, f32 sy, f32 rot); /* otra variante (mira el bit 4 de unk10) */
void fn_800430AC(s32 x, s32 y, s32 w, s32 h, u32 rgba, char* fmt, ...);
void fn_800D4248(char* dst, s32 n);                /* n en cifras de ancho completo (Shift-JIS) */
/* RKO (22/10/26 11:00) — T5.73: el sprintf de MSL (port/src/os/osreport.c), no el del host (ADR 005) */
int msl_sprintf(char* s, const char* fmt, ...);
void* memset(void* dst, int c, GSIZE n);
/* tipos ≥ 100 (sin portar): reciben la dirección de la local celda de TCG_UpdateCellData (puntero del host) */
void fn_800D35C8(TcgCell** pc);
void fn_800D2308(TcgCell** pc);
void fn_800D1FE0(TcgCell** pc);
void fn_800D27E8(TcgCell** pc);
void fn_800D1DC0(TcgCell** pc);
void fn_800D3B60(TcgCell** pc);
void fn_800D3A90(TcgCell** pc);
void fn_800D1640(TcgCell** pc);
void fn_800D2A8C(TcgCell** pc);
void fn_800D2098(TcgCell** pc);
void fn_800D25E8(TcgCell** pc);
void fn_800D117C(TcgCell** pc);
void fn_800E08B4(TcgCell** pc);
void fn_800E06F0(TcgCell** pc);
void fn_800E0034(TcgCell** pc);
void fn_800DFCE4(TcgCell** pc);
void fn_800DE140(TcgCell** pc);
void fn_800E04B4(TcgCell** pc);
void fn_800DE2D0(TcgCell** pc);
void fn_800DF52C(TcgCell** pc);
void fn_800DFBE8(TcgCell** pc);
void fn_800D2CDC(TcgCell** pc);
void fn_800DFA70(TcgCell** pc);
void print_character_modifiers(TcgCell** pc);
void print_character_modifiers_2(TcgCell** pc);
void fn_800DDFA0(TcgCell** pc);
void fn_800DDCB0(TcgCell** pc);
void fn_800DDA34(TcgCell** pc);
void fn_800DD928(TcgCell** pc);
void fn_800E0AF8(TcgCell** pc, TcgExtra** pe);    /* también la zona extra (lee (*pe)->pos) */
void fn_800D47D0(TcgCell** pc);
void fn_800D4DDC(TcgCell** pc);
void fn_800D4C54(TcgCell** pc);
void fn_800D4ACC(TcgCell** pc);
void fn_800D49A4(TcgCell** pc);
void fn_800D3840(TcgCell** pc);
void fn_800D255C(TcgCell** pc);
void fn_800D2030(TcgCell** pc);
void fn_800D29CC(TcgCell** pc);
void fn_800D59B0(TcgCell** pc);
void fn_800D1E38(TcgCell** pc);
void fn_800D1CB8(TcgCell** pc);
void fn_800D2BFC(TcgCell** pc);
void fn_800D227C(TcgCell** pc);
void fn_800D2728(TcgCell** pc);
void fn_800E0AB8(TcgCell** pc);
void fn_800D3354(TcgCell** pc);
void fn_800D1380(void);                            /* estos dos no leen r3 */
void fn_800E0C0C(void);

/* sprite de los tipos ≥ 100 (sus funciones pasan su estado + 4): textura, capa, color, escala, giro, uv, flags del
 * objeto 2D, tamaño y posición */
typedef struct DISC_STRUCT TcgSpr {
    u8 unk0[5];
    u8 tex;                    /* 0x05 id de la textura */
    u16 img;                   /* 0x06 imagen (se pasa el byte bajo) */
    u8 unk8;                   /* 0x08 2.º dato de fn_80084C84 */
    u8 unk9[3];
    u32 layer;                 /* 0x0C capa */
    u8 unk10[0x10];
    u32 flags;                 /* 0x20 byte bajo: 3.er dato de fn_80084C84; 0x700: mezcla (fn_800D9244) */
    u32 rgba;                  /* 0x24 */
    f32 scale;                 /* 0x28 */
    f32 rot[3];                /* 0x2C giro x, y, z */
    u8 uv[0x20];               /* 0x38 8 floats (fn_800849CC guarda su dirección) */
    s32 fl;                    /* 0x58 flags del objeto 2D */
    s16 w;                     /* 0x5C */
    s16 h;                     /* 0x5E */
    u8 unk60[8];
    s32 x;                     /* 0x68 */
    s32 y;                     /* 0x6C */
} TcgSpr;
_Static_assert(__builtin_offsetof(TcgSpr, layer) == 0xC && __builtin_offsetof(TcgSpr, flags) == 0x20 &&
                   __builtin_offsetof(TcgSpr, uv) == 0x38 && __builtin_offsetof(TcgSpr, x) == 0x68,
               "campos de TcgSpr fuera de su sitio");

/* tipo especial 28: una pasada de fn_800D9648 con el color unkF0 y unkC a 0 (sin mezcla) y, con los de la celda
 * repuestos, unkEC pasadas más (ninguna si es negativo) */
void fn_800D868C(void* p, f32 sx, f32 sy, f32 rot) {
    TcgCell* c = (TcgCell*)p;
    s32 n = c->unkEC;
    s32 rgba = c->unkF0;
    s32 c0 = c->unkC0;
    s32 cc = c->unkC;
    s32 i;

    c->unkC = 0;
    c->unkC0 = rgba;
    fn_800D9648(p, sx, sy, rot);
    c->unkC0 = c0;
    c->unkC = cc;
    if (n < 0) {
        n = 0;
    }
    for (i = 0; i < n; i++) {
        fn_800D9648(p, sx, sy, rot);
    }
}

/* tipo especial 27: unkEC pasadas de la textura (al menos una), con fn_8009F5F0 si unkF0 es 0 y si no con
 * fn_800D9648 */
void fn_800D874C(void* p, f32 sx, f32 sy, f32 rot) {
    TcgCell* c = (TcgCell*)p;
    s32 n = c->unkEC;
    s32 m = c->unkF0;
    s32 i;

    if (n <= 0) {
        n = 1;
    }
    if (m == 0) {
        for (i = 0; i < n; i++) {
            fn_8009F5F0(p, sx, sy, rot);
        }
    } else {
        for (i = 0; i < n; i++) {
            fn_800D9648(p, sx, sy, rot);
        }
    }
}

/* tipo especial 32: textura recortada a la caja de la celda unkEC (su posición en pantalla ± su escala 98/9C) y
 * recorte de vuelta a 640 × 480; con unkEC = -1, nada */
void fn_800D8818(void* p, void* cells, f32 sx, f32 sy, f32 rot) {
    TcgCell* c = (TcgCell*)p;
    TcgCell* b;
    s32 k = c->unkEC;
    s32 x;
    s32 y;
    s32 w;
    s32 h;

    if (k == -1) {
        return;
    }
    b = &((TcgCell*)cells)[k];
    x = PPC_FCTIWZ(b->unk3C);
    y = PPC_FCTIWZ(b->unk40);
    h = b->unk9C;
    w = b->unk98;
    fn_800828E8((s16)(x - w), (s16)(x + w), (s16)(y - h), (s16)(y + h));
    fn_8009F5F0(p, sx, sy, rot);
    fn_800828E8(0, 0x280, 0, 0x1E0);
}

/* tipo especial 20: textura de la celda (tres veces si unkF0 es 1). Con pantalla partida (GameCfg.flags8 sin
 * 0x8000000C y unk34 ≥ 3 o modo de combate 20), recortada al cuarto unkEC (0-3) de 640 × 480 y luego a toda */
void fn_800D8904(void* p, f32 sx, f32 sy, f32 rot) {
    TcgCell* c = (TcgCell*)p;
    s32 m = c->unkF0;
    s32 k;

    if (c->unk4 == -1) {
        return;
    }
    if (!(lbl_802261D8.flags8 & 0x8000000C) && (lbl_802261D8.unk34 >= 3 || lbl_802261D8.battleMode == 20)) {
        k = c->unkEC;
        if (k == 0) {
            fn_800828E8(0, 0x140, 0, 0xF0);
        } else if (k == 1) {
            fn_800828E8(0x140, 0x280, 0, 0xF0);
        } else if (k == 2) {
            fn_800828E8(0, 0x140, 0xF0, 0x1E0);
        } else if (k == 3) {
            fn_800828E8(0x140, 0x280, 0xF0, 0x1E0);
        }
        fn_8009F5F0(p, sx, sy, rot);
        if (m == 1) {
            fn_8009F5F0(p, sx, sy, rot);
            fn_8009F5F0(p, sx, sy, rot);
        }
        fn_800828E8(0, 0x280, 0, 0x1E0);
        return;
    }
    fn_8009F5F0(p, sx, sy, rot);
    if (m == 1) {
        fn_8009F5F0(p, sx, sy, rot);
        fn_8009F5F0(p, sx, sy, rot);
    }
}

/* tipo especial 155: condición de la misión GameCfg.unk40 («クリア条件» y «N連弾以上の「連弾」をせよ！», N con los golpes de
 * la tabla en cifras de ancho completo) */
void fn_800D8ABC(TcgCell** pc) {
    char num[0x50];            /* sp+0x08 */
    char buf[0x5C];            /* sp+0x58 */
    TcgCell* c = *pc;
    s32 m = lbl_802261D8.unk40;

    msl_sprintf(buf, lbl_802021E0 + 0x7C); /* se pisa abajo (así en el original) */
    memset(num, 0, 0x50);
    fn_800430AC(0x104, 0x90, 0x18, 0x18, c->unkC0, lbl_802021E0 + 0xA0);
    fn_800D4248(num, lbl_80211DF8[m - 0x11C].v);
    msl_sprintf(buf, lbl_802021E0 + 0xAC, num);
    fn_800430AC(0x12F, 0xC0, 0x18, 0x18, c->unkC0, buf);
}

/* dibujo de los tipos especiales ≥ 100 (los > 48 de TCG_UpdateCellData). Devuelve 1 si ya no lleva texto ni textura
 * (107, 108, 114-130, 200) y 0 si sigue con ellos (el resto, también los que no existen) */
s32 fn_800D8B98(void* vpc, void* vpe) {
    TcgCell** pc = (TcgCell**)vpc;
    TcgExtra** pe = (TcgExtra**)vpe;

    switch ((*pc)->unk14) { /* el original compara unk14 - 100 sin signo con 100 (tabla de salto) */
    case 100:
        fn_800D35C8(pc);
        break;
    case 109:
        fn_800D1640(pc);
        break;
    case 101:
        fn_800D2308(pc);
        break;
    case 102:
        fn_800D1FE0(pc);
        break;
    case 105:
        fn_800D1DC0(pc);
        break;
    case 103:
        fn_800D27E8(pc);
        break;
    case 107:
        fn_800D3B60(pc);
        return 1;
    case 108:
        fn_800D3A90(pc);
        return 1;
    case 110:
        fn_800D2A8C(pc);
        break;
    case 111:
        fn_800D2098(pc);
        break;
    case 112:
        fn_800D25E8(pc);
        break;
    case 113:
        fn_800D117C(pc);
        break;
    case 114:
        fn_800E08B4(pc);
        return 1;
    case 115:
        fn_800E06F0(pc);
        return 1;
    case 119:
        fn_800E04B4(pc);
        return 1;
    case 116:
        fn_800E0034(pc);
        return 1;
    case 117:
        fn_800DFCE4(pc);
        return 1;
    case 118:
        fn_800DE140(pc);
        return 1;
    case 120:
        fn_800DE2D0(pc);
        return 1;
    case 121:
        fn_800DF52C(pc);
        return 1;
    case 122:
        fn_800DFBE8(pc);
        return 1;
    case 123:
        fn_800D2CDC(pc);
        return 1;
    case 124:
        fn_800DFA70(pc);
        return 1;
    case 125:
        print_character_modifiers(pc);
        return 1;
    case 126:
        print_character_modifiers_2(pc);
        return 1;
    case 127:
        fn_800DDFA0(pc);
        return 1;
    case 130:
        fn_800DDCB0(pc);
        return 1;
    case 128:
        fn_800DDA34(pc);
        return 1;
    case 129:
        fn_800DD928(pc);
        return 1;
    case 200: /* textura en 3D: también la zona extra */
        fn_800E0AF8(pc, pe);
        return 1;
    case 150:
        fn_800D47D0(pc);
        break;
    case 151:
        fn_800D4DDC(pc);
        break;
    case 152:
        fn_800D4C54(pc);
        break;
    case 153:
        fn_800D4ACC(pc);
        break;
    case 154:
        fn_800D49A4(pc);
        break;
    case 155:
        fn_800D8ABC(pc);
        break;
    }
    return 0;
}

/* actualización de los tipos especiales ≥ 100 (bit 5 de unk20, cada frame). Ninguna de estas lee la zona extra */
void fn_800D8D50(void* vpc, void* vpe) {
    TcgCell** pc = (TcgCell**)vpc;

    (void)vpe;
    switch ((*pc)->unk14) {
    case 100:
        fn_800D3840(pc);
        break;
    case 109:
        fn_800D1CB8(pc);
        break;
    case 101:
        fn_800D255C(pc);
        break;
    case 102:
        fn_800D2030(pc);
        break;
    case 105:
        fn_800D1E38(pc);
        break;
    case 123:
        fn_800D3354(pc);
        break;
    case 103:
        fn_800D29CC(pc);
        break;
    case 104:
        fn_800D59B0(pc);
        break;
    case 110:
        fn_800D2BFC(pc);
        break;
    case 111:
        fn_800D227C(pc);
        break;
    case 112:
        fn_800D2728(pc);
        break;
    case 113: /* no lee la celda */
        fn_800D1380();
        break;
    case 114:
        fn_800E0AB8(pc);
        break;
    case 200: /* vacía */
        fn_800E0C0C();
        break;
    }
}

/* borrar las luces de los menús (todas las de clase 0x6000) */
void call_zz_8006bc48_3(void) {
    fn_8006BC48();
}

/* GObj de las luces de los menús (clase 0x6000, descriptor lbl_80211408), dibujado por fn_8006BBF0 */
void fn_800D8E84(void) {
    HSD_GObj* g = fn_801D7D88(0x6000, 0xA, 0x80);
    void* l = HSD_LObjLoadDesc(lbl_80211408);

    fn_801D8E70(g, lbl_80277AC2, l);
    fn_801D8520(g, GFNP(fn_8006BBF0), 0, 0x80);
}

/* liberación de los datos del GObj de la cámara 2D */
void fn_800D8EF4(void* data) {
    SLIB_M_Free(GADDR(lbl_80222BA8), data);
}

/* borrar el GObj de la cámara 2D (el primero de clase 0) */
void fn_800D8F20(void) {
    HSD_GObj* g = fn_801D8E20(0);

    if (g != NULL) {
        fn_801D7E68(g);
    }
}

/* proceso del GObj de la cámara 2D: nada */
void fn_800D8F50(HSD_GObj* gobj) {
    (void)gobj;
}

/* CObj de los menús: viewport, scissor y ortográfica de 640 × 480, ojo en (0, 0, 64) mirando al origen, cerca 0,1,
 * lejos 32768 y perspectiva de 25° (1,27) */
void* fn_800D8F54(void) {
    void* c = HSD_CObjAlloc();
    u8 sc[8];                  /* sp+0x08 */
    gf32 v[3];                 /* sp+0x10 */
    u8 vp[0x10];               /* sp+0x1C */

    HSD_CObjSetFlags(c, 0);
    HSD_CObjSetProjectionType(c, 1);
    HSD_CObjGetViewportf(c, vp);
    HSD_CObjGetScissor(c, sc);
    HSD_CObjSetViewportfx4(c, lbl_80279D38.v, lbl_80279D3C.v, lbl_80279D38.v, lbl_80279D40.v);
    HSD_CObjSetScissorx4(c, 0, 0x280, 0, 0x1E0);
    v[0].v = lbl_80279D38.v;
    v[1].v = lbl_80279D38.v;
    v[2].v = lbl_80279D44.v;
    HSD_CObjSetEyePosition(c, (void*)v);
    v[0].v = lbl_80279D38.v;
    v[1].v = lbl_80279D38.v;
    v[2].v = lbl_80279D38.v;
    HSD_CObjSetInterest(c, (void*)v);
    HSD_CObjSetRoll(c, lbl_80279D38.v);
    HSD_CObjSetNear(c, lbl_80279D48.v);
    HSD_CObjSetFar(c, lbl_80279D4C.v);
    HSD_CObjSetOrtho(c, lbl_80279D38.v, lbl_80279D40.v, lbl_80279D38.v, lbl_80279D3C.v);
    HSD_CObjSetPerspective(c, lbl_80279D50.v, lbl_80279D54.v);
    return c;
}

/* GObj de la cámara 2D (clase 0): CObj de fn_800D8F54, dibujo por fn_80064120 con prioridad 0x1E, gx_links
 * 0x0000000802000021, proceso vacío y datos de 0x14 B (+4 y +8 a 0.0, +0xC a 0; el resto sin tocar) */
void fn_800D9068(void) {
    HSD_GObj* g = fn_801D7D88(0, 0, 0x80);
    void* cobj = fn_800D8F54();
    u8* d;

    fn_801D8E70(g, lbl_80277AC3, cobj);
    fn_801D86B8(g, GFNP(fn_80064120), 0x1E);
    g->gxlink_prios = ((u64)8 << 32) | 0x02000021; /* el original: 0x24 y luego 0x20 */
    GObj_CreateProcWithCallback(g, GFNP(fn_800D8F50), 0);
    d = (u8*)F_LoadMalloc(lbl_80222BA8, 0x14);
    ((gf32*)(d + 4))->v = lbl_80279D38.v;
    ((gf32*)(d + 8))->v = lbl_80279D38.v;
    ((gs32*)(d + 0xC))->v = 0;
    fn_801D8F38(g, 0, GFNP(fn_800D8EF4), d);
}

/* tarea de la cámara y las luces 2D de los menús: las crea (estado 0 → 1) y, al terminar (mensaje con el bit 0 →
 * 0xF0 → 0xF1), borra la cámara y las luces y se libera */
s32 fn_800D912C(gs32* t, u32 msg) {
    if (msg != 0) {
        if (msg & 1) {
            t->v = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (t->v) {
    case 0:
        fn_800D8E84();
        fn_800D9068();
        t->v++;
        break;
    case 1:
        break;
    case 0xF0:
        t->v = 0xF1;
        break;
    case 0xF1:
        t->v = -1;
        fn_800D8F20();
        call_zz_8006bc48_3();
        TskFree((void*)t);
        break;
    }
    return 0;
}

/* crear la tarea de fn_800D912C (prioridad 6, 4 B de estado a 0) */
void fn_800D91F0(void) {
    gs32* t = (gs32*)TskSetPrevMalloc(6, GFNP(fn_800D912C), 4);

    if (t != NULL) {
        memset(t, 0, 4);
        t->v = 0;
    }
}

/* sprite de un tipo ≥ 100 con la mezcla de los bits 0x700 de flags (0x100 → 0x26, 0x200 → 0x46, 0x300 → 0x36,
 * 0x400 → 0x16) */
void fn_800D9244(void* p) {
    TcgSpr* s = (TcgSpr*)p;

    init_tpl(s->tex, s->layer);
    fn_80084C84((u8)s->img, s->unk8, (u8)s->flags);
    fn_80084BB4((s16)s->x, (s16)s->y);
    set_tex_stretch(s->w, s->h);
    fn_80084B8C(0);
    set_rgba(s->rgba);
    fn_80084AB0(s->scale);
    fn_800849F4(0x200, s->rot[0]);
    fn_800849F4(0x400, s->rot[1]);
    fn_800849F4(0x800, s->rot[2]);
    fn_800849CC((void*)s->uv);
    switch (s->flags & 0x700) {
    case 0x100:
        fn_80084C0C(s->fl | 0x26);
        break;
    case 0x200:
        fn_80084C0C(s->fl | 0x46);
        break;
    case 0x300:
        fn_80084C0C(s->fl | 0x36);
        break;
    case 0x400:
        fn_80084C0C(s->fl | 0x16);
        break;
    default:
        fn_80084C0C(s->fl);
        break;
    }
    fn_800849C0();
}

/* lo mismo sin mezcla (flags del objeto 2D tal cual) */
void fn_800D9378(void* p) {
    TcgSpr* s = (TcgSpr*)p;

    init_tpl(s->tex, s->layer);
    fn_80084C84((u8)s->img, s->unk8, (u8)s->flags);
    fn_80084BB4((s16)s->x, (s16)s->y);
    set_tex_stretch(s->w, s->h);
    fn_80084B8C(0);
    set_rgba(s->rgba);
    fn_80084AB0(s->scale);
    fn_800849F4(0x200, s->rot[0]);
    fn_800849F4(0x400, s->rot[1]);
    fn_800849F4(0x800, s->rot[2]);
    fn_800849CC((void*)s->uv);
    fn_80084C0C(s->fl);
    fn_800849C0();
}
#endif
