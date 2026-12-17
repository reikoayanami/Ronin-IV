/* RKO (16/10/26 14:34) — T5.67: game/code_800d6a94.c (0x800D6A94-0x800D868C, G4NJDA; el hueco entre seq_scene.c y tcg_type.c; sin parches de SCON4; decomp propio desde el asm de GNT4). En el DOL, su asm original; en el port, C de lo que se alcanza. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void fn_8000AAB8();
void fn_8000B0A8();
void fn_800D9AB0();
void fn_800D9BD8();
void fn_800DD000();
void fn_800DD6C4();
void get_chr_file_1();
void get_chr_file_2();
void get_chr_unlocked_1();
void get_chr_unlocked_2();
void get_options_unlocked();
void get_stg_unlocked();
void get_voice_samples_1();
void get_voice_samples_2();
extern u8 jumptable_80211100[];
extern u8 lbl_802021E0[];
extern u8 lbl_80211488[];
extern u8 lbl_8021166C[];
extern u8 lbl_802231E8[];
extern u8 lbl_80224B58[];
extern u8 lbl_802261D8[];
extern const gf32 lbl_80279CC8;
extern const gf32 lbl_80279CCC;
extern const gf32 lbl_80279CD0;
extern const gf32 lbl_80279CD4;
extern const gf32 lbl_80279CD8;
extern const gf32 lbl_80279CDC;
extern const gf64 lbl_80279CE0;
extern const gf64 lbl_80279CE8;
extern const gf32 lbl_80279CF0;
extern const gf32 lbl_80279CF4;
extern const gf32 lbl_80279CF8;
extern const gf32 lbl_80279CFC;
extern const gf32 lbl_80279D00;
extern const gf32 lbl_80279D04;
extern const u8 lbl_80279D08[3];
extern const gf32 lbl_80279D0C;
extern const gf32 lbl_80279D10;
extern const gf32 lbl_80279D14;
extern const gf32 lbl_80279D18;
extern const gf32 lbl_80279D1C;
extern const gf32 lbl_80279D20;
extern const gf32 lbl_80279D24;
extern const gf64 lbl_80279D28;
extern const gf64 lbl_80279D30;
void print_text_to_screen();
void fn_800D6A94();
void fn_800D7138();
void fn_800D7380();

asm void fn_800D6A94() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stfd f30, 0x30(r1)
    psq_st f30, 0x38(r1), 0, 0
    stmw r26, 0x18(r1)
    mr r31, r3
    lfs f0, lbl_80279CC8(r2)
    lfs f4, 0x3c(r3)
    lis r3, lbl_802261D8@ha
    lfs f3, 0x40(r31)
    lis r4, lbl_802021E0@ha
    lwz r0, 0xec(r31)
    fctiwz f4, f4
    fctiwz f3, f3
    addi r3, r3, lbl_802261D8@l
    mulli r0, r0, 0x2bc
    fmuls f31, f0, f2
    stfd f4, 0x8(r1)
    fmuls f30, f0, f1
    stfd f3, 0x10(r1)
    add r3, r3, r0
    lwz r27, 0xa0(r31)
    addi r30, r4, lbl_802021E0@l
    lwz r26, 0x180(r3)
    lwz r29, 0xc(r1)
    lwz r28, 0x14(r1)
    b lbl_800D7108
lbl_800D6B0C:
    subi r0, r3, 0xa
    cmplwi r0, 0x50
    bgt lbl_800D7104
    lis r3, jumptable_80211100@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80211100@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    fctiwz f1, f30
    lwz r4, 0x8(r31)
    fctiwz f0, f31
    lwz r7, 0xc0(r31)
    extsh r5, r29
    extsh r6, r28
    stfd f1, 0x10(r1)
    li r3, 0xd
    li r10, 0x0
    stfd f0, 0x8(r1)
    lwz r8, 0x14(r1)
    lwz r9, 0xc(r1)
    bl fn_800D9BD8
    addi r29, r29, 0x20
    b lbl_800D7104
    fctiwz f1, f30
    lwz r4, 0x8(r31)
    fctiwz f0, f31
    lwz r7, 0xc0(r31)
    extsh r5, r29
    extsh r6, r28
    stfd f1, 0x10(r1)
    li r3, 0xd
    li r10, 0x101
    stfd f0, 0x8(r1)
    lwz r8, 0x14(r1)
    lwz r9, 0xc(r1)
    bl fn_800D9BD8
    addi r29, r29, 0x20
    b lbl_800D7104
    fctiwz f1, f30
    lwz r4, 0x8(r31)
    fctiwz f0, f31
    lwz r7, 0xc0(r31)
    extsh r5, r29
    extsh r6, r28
    stfd f1, 0x10(r1)
    li r3, 0xd
    li r10, 0x202
    stfd f0, 0x8(r1)
    lwz r8, 0x14(r1)
    lwz r9, 0xc(r1)
    bl fn_800D9BD8
    addi r29, r29, 0x20
    b lbl_800D7104
    fctiwz f1, f30
    lwz r4, 0x8(r31)
    fctiwz f0, f31
    lwz r7, 0xc0(r31)
    extsh r5, r29
    extsh r6, r28
    stfd f1, 0x10(r1)
    li r3, 0xd
    li r10, 0x303
    stfd f0, 0x8(r1)
    lwz r8, 0x14(r1)
    lwz r9, 0xc(r1)
    bl fn_800D9BD8
    addi r29, r29, 0x20
    b lbl_800D7104
    fctiwz f1, f30
    lwz r4, 0x8(r31)
    fctiwz f0, f31
    lwz r7, 0xc0(r31)
    extsh r5, r29
    extsh r6, r28
    stfd f1, 0x10(r1)
    li r3, 0xd
    li r10, 0x404
    stfd f0, 0x8(r1)
    lwz r8, 0x14(r1)
    lwz r9, 0xc(r1)
    bl fn_800D9BD8
    addi r29, r29, 0x20
    b lbl_800D7104
    fctiwz f1, f30
    lwz r4, 0x8(r31)
    fctiwz f0, f31
    lwz r7, 0xc0(r31)
    extsh r5, r29
    extsh r6, r28
    stfd f1, 0x10(r1)
    li r3, 0xd
    li r10, 0x505
    stfd f0, 0x8(r1)
    lwz r8, 0x14(r1)
    lwz r9, 0xc(r1)
    bl fn_800D9BD8
    addi r29, r29, 0x20
    b lbl_800D7104
    fctiwz f1, f30
    lwz r4, 0x8(r31)
    fctiwz f0, f31
    lwz r7, 0xc0(r31)
    extsh r5, r29
    extsh r6, r28
    stfd f1, 0x10(r1)
    li r3, 0xd
    li r10, 0x606
    stfd f0, 0x8(r1)
    lwz r8, 0x14(r1)
    lwz r9, 0xc(r1)
    bl fn_800D9BD8
    addi r29, r29, 0x20
    b lbl_800D7104
    fctiwz f1, f30
    lwz r4, 0x8(r31)
    fctiwz f0, f31
    lwz r7, 0xc0(r31)
    extsh r5, r29
    extsh r6, r28
    stfd f1, 0x10(r1)
    li r3, 0xd
    lis r10, 0x1
    stfd f0, 0x8(r1)
    lwz r8, 0x14(r1)
    lwz r9, 0xc(r1)
    bl fn_800D9BD8
    addi r29, r29, 0x20
    b lbl_800D7104
    fctiwz f2, f30
    lwz r4, 0x8(r31)
    fctiwz f0, f31
    lfs f1, lbl_80279CCC(r2)
    lwz r7, 0xc0(r31)
    extsh r5, r29
    stfd f2, 0x10(r1)
    extsh r6, r28
    li r3, 0xd
    li r10, 0x707
    stfd f0, 0x8(r1)
    lwz r8, 0x14(r1)
    lwz r9, 0xc(r1)
    bl fn_800D9AB0
    addi r29, r29, 0x20
    b lbl_800D7104
    fctiwz f2, f30
    lwz r4, 0x8(r31)
    fctiwz f0, f31
    lfs f1, lbl_80279CD0(r2)
    lwz r7, 0xc0(r31)
    extsh r5, r29
    stfd f2, 0x10(r1)
    extsh r6, r28
    li r3, 0xd
    li r10, 0x707
    stfd f0, 0x8(r1)
    lwz r8, 0x14(r1)
    lwz r9, 0xc(r1)
    bl fn_800D9AB0
    addi r29, r29, 0x20
    b lbl_800D7104
    cmplwi r26, 0x0
    beq lbl_800D6E18
    lwz r0, 0x878(r26)
    clrlwi. r0, r0, 31
    beq lbl_800D6DE0
    fctiwz f2, f30
    lwz r4, 0x8(r31)
    fctiwz f0, f31
    lfs f1, lbl_80279CD4(r2)
    lwz r7, 0xc0(r31)
    extsh r5, r29
    stfd f2, 0x10(r1)
    extsh r6, r28
    li r3, 0xd
    li r10, 0x707
    stfd f0, 0x8(r1)
    lwz r8, 0x14(r1)
    lwz r9, 0xc(r1)
    bl fn_800D9AB0
    b lbl_800D6E18
lbl_800D6DE0:
    fctiwz f2, f30
    lwz r4, 0x8(r31)
    fctiwz f0, f31
    lfs f1, lbl_80279CD0(r2)
    lwz r7, 0xc0(r31)
    extsh r5, r29
    stfd f2, 0x10(r1)
    extsh r6, r28
    li r3, 0xd
    li r10, 0x707
    stfd f0, 0x8(r1)
    lwz r8, 0x14(r1)
    lwz r9, 0xc(r1)
    bl fn_800D9AB0
lbl_800D6E18:
    addi r29, r29, 0x20
    b lbl_800D7104
    fctiwz f2, f30
    lwz r4, 0x8(r31)
    fctiwz f0, f31
    lfs f1, lbl_80279CD8(r2)
    lwz r7, 0xc0(r31)
    extsh r5, r29
    stfd f2, 0x10(r1)
    extsh r6, r28
    li r3, 0xd
    li r10, 0x707
    stfd f0, 0x8(r1)
    lwz r8, 0x14(r1)
    lwz r9, 0xc(r1)
    bl fn_800D9AB0
    addi r29, r29, 0x20
    b lbl_800D7104
    fctiwz f2, f30
    lwz r4, 0x8(r31)
    fctiwz f0, f31
    lfs f1, lbl_80279CD4(r2)
    lwz r7, 0xc0(r31)
    extsh r5, r29
    stfd f2, 0x10(r1)
    extsh r6, r28
    li r3, 0xd
    li r10, 0x707
    stfd f0, 0x8(r1)
    lwz r8, 0x14(r1)
    lwz r9, 0xc(r1)
    bl fn_800D9AB0
    addi r29, r29, 0x20
    b lbl_800D7104
    cmplwi r26, 0x0
    beq lbl_800D6F28
    lwz r0, 0x878(r26)
    clrlwi. r0, r0, 31
    beq lbl_800D6EF0
    fctiwz f2, f30
    lwz r4, 0x8(r31)
    fctiwz f0, f31
    lfs f1, lbl_80279CD0(r2)
    lwz r7, 0xc0(r31)
    extsh r5, r29
    stfd f2, 0x10(r1)
    extsh r6, r28
    li r3, 0xd
    li r10, 0x707
    stfd f0, 0x8(r1)
    lwz r8, 0x14(r1)
    lwz r9, 0xc(r1)
    bl fn_800D9AB0
    b lbl_800D6F28
lbl_800D6EF0:
    fctiwz f2, f30
    lwz r4, 0x8(r31)
    fctiwz f0, f31
    lfs f1, lbl_80279CD4(r2)
    lwz r7, 0xc0(r31)
    extsh r5, r29
    stfd f2, 0x10(r1)
    extsh r6, r28
    li r3, 0xd
    li r10, 0x707
    stfd f0, 0x8(r1)
    lwz r8, 0x14(r1)
    lwz r9, 0xc(r1)
    bl fn_800D9AB0
lbl_800D6F28:
    addi r29, r29, 0x20
    b lbl_800D7104
    lwz r7, 0xc0(r31)
    subi r3, r29, 0x10
    subi r4, r28, 0xc
    addi r8, r30, 0x0
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    addi r29, r29, 0x78
    b lbl_800D7104
    lwz r7, 0xc0(r31)
    subi r3, r29, 0x10
    subi r4, r28, 0xc
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80279CDC(r2)
    crclr 6
    bl print_text_to_screen
    addi r29, r29, 0x18
    b lbl_800D7104
    addi r29, r29, 0x10
    b lbl_800D7104
    lfs f0, 0x3c(r31)
    addi r28, r28, 0x20
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r29, 0x14(r1)
    b lbl_800D7104
    lwz r7, 0xc0(r31)
    subi r3, r29, 0x10
    subi r4, r28, 0xc
    addi r8, r30, 0xc
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    addi r29, r29, 0x60
    b lbl_800D7104
    lwz r7, 0xc0(r31)
    subi r3, r29, 0x10
    subi r4, r28, 0xc
    addi r8, r30, 0x18
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    addi r29, r29, 0xa8
    b lbl_800D7104
    lwz r7, 0xc0(r31)
    subi r3, r29, 0x10
    subi r4, r28, 0xc
    addi r8, r30, 0x28
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    addi r29, r29, 0x90
    b lbl_800D7104
    lwz r7, 0xc0(r31)
    subi r3, r29, 0x10
    subi r4, r28, 0xc
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80279CE0(r2)
    crclr 6
    bl print_text_to_screen
    addi r29, r29, 0x48
    b lbl_800D7104
    lwz r7, 0xc0(r31)
    subi r3, r29, 0x10
    subi r4, r28, 0xc
    addi r8, r30, 0x38
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    addi r29, r29, 0xc0
    b lbl_800D7104
    lwz r7, 0xc0(r31)
    subi r3, r29, 0x10
    subi r4, r28, 0xc
    addi r8, r30, 0x4c
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    addi r29, r29, 0x90
    b lbl_800D7104
    lwz r7, 0xc0(r31)
    subi r3, r29, 0x10
    subi r4, r28, 0xc
    addi r8, r30, 0x5c
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    addi r29, r29, 0x90
    b lbl_800D7104
    lwz r7, 0xc0(r31)
    subi r3, r29, 0x10
    subi r4, r28, 0xc
    addi r8, r30, 0x6c
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    addi r29, r29, 0x90
    b lbl_800D7104
    lwz r7, 0xc0(r31)
    subi r3, r29, 0x10
    subi r4, r28, 0xc
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80279CE8(r2)
    crclr 6
    bl print_text_to_screen
    addi r29, r29, 0x30
lbl_800D7104:
    addi r27, r27, 0x1
lbl_800D7108:
    lbz r3, 0x0(r27)
    cmplwi r3, 0x45
    bne lbl_800D6B0C
    psq_l f31, 0x48(r1), 0, 0
    lfd f31, 0x40(r1)
    psq_l f30, 0x38(r1), 0, 0
    lfd f30, 0x30(r1)
    lmw r26, 0x18(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_800D7138() {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    stw r0, 0x84(r1)
    stfd f31, 0x70(r1)
    psq_st f31, 0x78(r1), 0, 0
    stfd f30, 0x60(r1)
    psq_st f30, 0x68(r1), 0, 0
    stmw r26, 0x48(r1)
    mr r31, r3
    fmr f30, f1
    lwz r4, 0x4(r3)
    fmr f31, f2
    lwz r26, 0xa0(r3)
    cmpwi r4, -0x1
    lwz r0, 0xec(r3)
    beq lbl_800D735C
    lfs f1, lbl_80279CF0(r2)
    slwi r30, r0, 2
    lfs f0, lbl_80279CF4(r2)
    lis r3, lbl_8021166C@ha
    fmuls f1, f1, f30
    lfs f3, 0x3c(r31)
    fmuls f0, f0, f31
    lfs f2, 0x40(r31)
    lwzx r0, r26, r30
    fctiwz f3, f3
    fctiwz f2, f2
    addi r3, r3, lbl_8021166C@l
    fctiwz f1, f1
    slwi r0, r0, 3
    fctiwz f0, f0
    add r3, r3, r0
    lwz r0, 0x4(r3)
    srwi r27, r4, 24
    stfd f3, 0x8(r1)
    mr r3, r27
    rlwinm r28, r0, 8, 16, 23
    lwz r4, 0x8(r31)
    stfd f2, 0x10(r1)
    mr r10, r28
    lwz r5, 0xc(r1)
    clrlwi r29, r0, 24
    stfd f1, 0x18(r1)
    rlwimi r10, r0, 0, 24, 31
    lwz r6, 0x14(r1)
    stfd f0, 0x20(r1)
    lwz r7, 0xc0(r31)
    lwz r8, 0x1c(r1)
    lwz r9, 0x24(r1)
    bl fn_800D9BD8
    lfs f0, lbl_80279CC8(r2)
    oris r0, r28, 0x1
    lfs f4, lbl_80279CF8(r2)
    mr r3, r27
    lfs f3, 0x3c(r31)
    fmuls f1, f0, f30
    fmuls f0, f0, f31
    lfs f2, 0x40(r31)
    fnmsubs f3, f4, f30, f3
    lwz r4, 0x8(r31)
    fctiwz f2, f2
    fctiwz f1, f1
    fctiwz f3, f3
    lwz r7, 0xc0(r31)
    fctiwz f0, f0
    stfd f2, 0x30(r1)
    or r10, r0, r29
    stfd f3, 0x28(r1)
    lwz r6, 0x34(r1)
    stfd f1, 0x38(r1)
    lwz r5, 0x2c(r1)
    stfd f0, 0x40(r1)
    lwz r8, 0x3c(r1)
    lwz r9, 0x44(r1)
    bl fn_800D9BD8
    lwzx r0, r26, r30
    cmpwi r0, 0x1f
    beq lbl_800D72E8
    lfs f0, lbl_80279D04(r2)
    lis r3, lbl_80211488@ha
    lfs f5, lbl_80279CFC(r2)
    slwi r0, r0, 2
    lfs f4, 0x3c(r31)
    fmuls f1, f0, f30
    fmuls f0, f0, f31
    lfs f3, lbl_80279D00(r2)
    lfs f2, 0x40(r31)
    fnmsubs f4, f5, f30, f4
    fctiwz f1, f1
    fnmsubs f2, f3, f31, f2
    fctiwz f3, f4
    addi r9, r3, lbl_80211488@l
    fctiwz f0, f0
    stfd f1, 0x30(r1)
    fctiwz f1, f2
    stfd f3, 0x40(r1)
    lwz r5, 0x34(r1)
    la r8, lbl_80279D08(r2)
    stfd f1, 0x38(r1)
    lwz r3, 0x44(r1)
    stfd f0, 0x28(r1)
    lwz r4, 0x3c(r1)
    lwz r6, 0x2c(r1)
    lwz r7, 0xc0(r31)
    lwzx r9, r9, r0
    crclr 6
    bl print_text_to_screen
    b lbl_800D735C
lbl_800D72E8:
    lfs f0, lbl_80279D0C(r2)
    lis r3, lbl_80211488@ha
    lfs f5, lbl_80279CFC(r2)
    slwi r0, r0, 2
    lfs f4, 0x3c(r31)
    fmuls f1, f0, f30
    fmuls f0, f0, f31
    lfs f3, lbl_80279D00(r2)
    lfs f2, 0x40(r31)
    fnmsubs f4, f5, f30, f4
    fctiwz f1, f1
    fnmsubs f2, f3, f31, f2
    fctiwz f3, f4
    addi r9, r3, lbl_80211488@l
    fctiwz f0, f0
    stfd f1, 0x30(r1)
    fctiwz f1, f2
    stfd f3, 0x40(r1)
    lwz r5, 0x34(r1)
    la r8, lbl_80279D08(r2)
    stfd f1, 0x38(r1)
    lwz r3, 0x44(r1)
    stfd f0, 0x28(r1)
    lwz r4, 0x3c(r1)
    lwz r6, 0x2c(r1)
    lwz r7, 0xc0(r31)
    lwzx r9, r9, r0
    crclr 6
    bl print_text_to_screen
lbl_800D735C:
    psq_l f31, 0x78(r1), 0, 0
    lfd f31, 0x70(r1)
    psq_l f30, 0x68(r1), 0, 0
    lfd f30, 0x60(r1)
    lmw r26, 0x48(r1)
    lwz r0, 0x84(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void fn_800D7380() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stfd f31, 0x90(r1)
    psq_st f31, 0x98(r1), 0, 0
    stmw r26, 0x78(r1)
    mr r27, r3
    fmr f31, f3
    lwz r3, 0x4(r3)
    cmpwi r3, -0x1
    beq lbl_800D8670
    lwz r0, 0xec(r27)
    srwi r30, r3, 24
    cmpwi r0, 0x0
    bne lbl_800D8300
    lfs f3, 0x3c(r27)
    mr r3, r30
    lfs f0, lbl_80279D10(r2)
    li r8, 0x118
    lfs f4, 0x40(r27)
    fctiwz f1, f3
    lfs f2, lbl_80279D14(r2)
    fsubs f3, f3, f0
    fctiwz f0, f4
    lwz r4, 0x8(r27)
    fsubs f2, f4, f2
    fctiwz f3, f3
    stfd f1, 0x28(r1)
    lwz r7, 0xc0(r27)
    fctiwz f1, f2
    stfd f0, 0x30(r1)
    lwz r5, 0x2c(r1)
    stfd f3, 0x18(r1)
    li r9, 0x168
    lwz r6, 0x34(r1)
    stfd f1, 0x20(r1)
    lis r10, 0x2
    lwz r28, 0x1c(r1)
    lwz r29, 0x24(r1)
    bl fn_800D9BD8
    lfs f2, 0x3c(r27)
    fmr f1, f31
    lfs f0, 0x40(r27)
    mr r3, r30
    fctiwz f2, f2
    lwz r4, 0x8(r27)
    fctiwz f0, f0
    li r7, -0x81
    li r8, 0xf6
    stfd f2, 0x38(r1)
    li r9, 0xf6
    lis r10, 0x3
    stfd f0, 0x40(r1)
    lwz r5, 0x3c(r1)
    lwz r6, 0x44(r1)
    bl fn_800D9AB0
    lfs f1, 0x3c(r27)
    mr r3, r30
    lfs f0, 0x40(r27)
    li r8, 0x118
    fctiwz f1, f1
    lwz r4, 0x8(r27)
    fctiwz f0, f0
    lwz r7, 0xc0(r27)
    li r9, 0x168
    lis r10, 0x5
    stfd f1, 0x48(r1)
    stfd f0, 0x50(r1)
    lwz r5, 0x4c(r1)
    lwz r6, 0x54(r1)
    bl fn_800D9BD8
    li r0, 0x4
    lis r4, lbl_80224B58@ha
    stw r0, 0x8(r1)
    li r0, 0x1000
    lis r3, 0x8889
    addi r4, r4, lbl_80224B58@l
    stw r0, 0xc(r1)
    subi r7, r3, 0x7777
    mr r31, r30
    mr r3, r30
    lwz r0, 0x1608(r4)
    addi r5, r28, 0x153
    lwz r4, 0x8(r27)
    addi r6, r29, 0x7d
    mulhwu r0, r7, r0
    lwz r9, 0xc0(r27)
    li r7, 0xe
    li r8, 0x14
    srwi r10, r0, 5
    bl fn_800DD000
    addi r5, r28, 0x137
    addi r0, r29, 0x7d
    lis r8, 0x4
    lwz r4, 0x8(r27)
    lwz r7, 0xc0(r27)
    mr r3, r30
    extsh r5, r5
    extsh r6, r0
    addi r10, r8, 0xa0a
    li r8, 0xe
    li r9, 0x14
    bl fn_800D9BD8
    addi r5, r28, 0x10d
    addi r0, r29, 0x7d
    lis r8, 0x4
    lwz r4, 0x8(r27)
    lwz r7, 0xc0(r27)
    mr r3, r30
    extsh r5, r5
    extsh r6, r0
    addi r10, r8, 0xa0a
    li r8, 0xe
    li r9, 0x14
    bl fn_800D9BD8
    lwz r0, 0xc0(r27)
    lis r3, lbl_80224B58@ha
    addi r6, r3, lbl_80224B58@l
    li r4, 0x4
    stw r0, 0x8(r1)
    li r0, 0x0
    mr r3, r30
    addi r5, r28, 0x137
    lwz r9, 0x160c(r6)
    addi r6, r29, 0xaa
    li r7, 0xe
    li r8, 0x14
    stw r9, 0xc(r1)
    li r9, 0x64
    li r10, 0x64
    stw r4, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r4, 0x8(r27)
    bl fn_800DD6C4
    lis r4, lbl_80224B58@ha
    li r3, 0x5
    addi r4, r4, lbl_80224B58@l
    li r6, 0x1
    addi r5, r4, 0xe
    li r0, 0x0
    mtctr r3
lbl_800D75B4:
    lhz r4, 0x1398(r5)
    addi r6, r6, 0x8
    lhz r3, 0x13a6(r5)
    add r0, r0, r4
    lhz r4, 0x13b4(r5)
    add r0, r0, r3
    lhz r3, 0x13c2(r5)
    add r0, r0, r4
    lhz r4, 0x13d0(r5)
    add r0, r0, r3
    lhz r3, 0x13de(r5)
    add r0, r0, r4
    lhz r4, 0x13ec(r5)
    add r0, r0, r3
    lhz r3, 0x13fa(r5)
    add r0, r0, r4
    addi r5, r5, 0x70
    add r0, r0, r3
    bdnz lbl_800D75B4
    mulli r5, r6, 0xe
    lis r4, lbl_80224B58@ha
    subfic r3, r6, 0x2a
    addi r4, r4, lbl_80224B58@l
    add r4, r4, r5
    mtctr r3
    cmpwi r6, 0x2a
    bge lbl_800D7630
lbl_800D7620:
    lhz r3, 0x1398(r4)
    addi r4, r4, 0xe
    add r0, r0, r3
    bdnz lbl_800D7620
lbl_800D7630:
    lwz r5, 0xc0(r27)
    li r11, 0x4
    li r4, 0x0
    mr r3, r31
    stw r5, 0x8(r1)
    addi r5, r28, 0x137
    addi r6, r29, 0xd8
    li r7, 0xe
    stw r0, 0xc(r1)
    li r8, 0x14
    li r9, 0x64
    li r10, 0x64
    stw r11, 0x10(r1)
    stw r4, 0x14(r1)
    lwz r4, 0x8(r27)
    bl fn_800DD6C4
    lwz r0, 0xc0(r27)
    lis r3, lbl_802231E8@ha
    addi r6, r3, lbl_802231E8@l
    li r4, 0x4
    stw r0, 0x8(r1)
    li r0, 0x0
    mr r3, r31
    addi r5, r28, 0x137
    lwz r9, 0x174(r6)
    addi r6, r29, 0x106
    li r7, 0xe
    li r8, 0x14
    stw r9, 0xc(r1)
    li r9, 0x64
    li r10, 0x64
    stw r4, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r4, 0x8(r27)
    bl fn_800DD6C4
    li r26, 0x0
    mr r30, r26
lbl_800D76C4:
    mr r3, r26
    bl fn_8000AAB8
    cmpwi r3, 0x0
    beq lbl_800D76D8
    addi r30, r30, 0x1
lbl_800D76D8:
    addi r26, r26, 0x1
    cmpwi r26, 0x168
    blt lbl_800D76C4
    xoris r0, r30, 0x8000
    lis r3, 0x4330
    stw r0, 0x54(r1)
    li r4, 0x4
    lwz r8, 0xc0(r27)
    li r0, 0x0
    stw r3, 0x50(r1)
    mr r3, r31
    lfd f2, lbl_80279D28(r2)
    addi r5, r28, 0x137
    lfd f1, 0x50(r1)
    addi r6, r29, 0x134
    lfs f0, lbl_80279D1C(r2)
    li r7, 0xe
    fsubs f1, f1, f2
    lfs f2, lbl_80279D18(r2)
    stw r8, 0x8(r1)
    li r8, 0x14
    li r9, 0x64
    li r10, 0x64
    fdivs f0, f1, f0
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x48(r1)
    lwz r11, 0x4c(r1)
    stw r11, 0xc(r1)
    stw r4, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r4, 0x8(r27)
    bl fn_800DD6C4
    li r30, 0x0
    li r3, 0x400
    bl fn_8000B0A8
    cmpwi r3, 0x0
    beq lbl_800D7774
    li r30, 0x1
lbl_800D7774:
    li r3, 0x800
    bl fn_8000B0A8
    cmpwi r3, 0x0
    beq lbl_800D7788
    addi r30, r30, 0x1
lbl_800D7788:
    li r3, 0x1000
    bl fn_8000B0A8
    cmpwi r3, 0x0
    beq lbl_800D779C
    addi r30, r30, 0x1
lbl_800D779C:
    li r3, 0x2000
    bl fn_8000B0A8
    cmpwi r3, 0x0
    beq lbl_800D77B0
    addi r30, r30, 0x1
lbl_800D77B0:
    xoris r0, r30, 0x8000
    lis r3, 0x4330
    stw r0, 0x44(r1)
    li r4, 0x4
    lwz r8, 0xc0(r27)
    li r0, 0x0
    stw r3, 0x40(r1)
    mr r3, r31
    lfd f2, lbl_80279D28(r2)
    addi r5, r28, 0x137
    lfd f1, 0x40(r1)
    addi r6, r29, 0x162
    lfs f0, lbl_80279D20(r2)
    li r7, 0xe
    fsubs f1, f1, f2
    lfs f2, lbl_80279D18(r2)
    stw r8, 0x8(r1)
    li r8, 0x14
    li r9, 0x64
    li r10, 0x64
    fmuls f0, f1, f0
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x38(r1)
    lwz r11, 0x3c(r1)
    stw r11, 0xc(r1)
    stw r4, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r4, 0x8(r27)
    bl fn_800DD6C4
    li r30, 0x0
    li r3, 0x1
    bl get_options_unlocked
    cmpwi r3, 0x0
    beq lbl_800D7840
    li r30, 0x1
lbl_800D7840:
    li r3, 0x400
    bl get_options_unlocked
    cmpwi r3, 0x0
    beq lbl_800D7854
    addi r30, r30, 0x1
lbl_800D7854:
    li r3, 0x2
    bl get_options_unlocked
    cmpwi r3, 0x0
    beq lbl_800D7868
    addi r30, r30, 0x1
lbl_800D7868:
    li r3, 0x4
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800D787C
    addi r30, r30, 0x1
lbl_800D787C:
    li r3, 0x8
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800D7890
    addi r30, r30, 0x1
lbl_800D7890:
    li r3, 0x20
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800D78A4
    addi r30, r30, 0x1
lbl_800D78A4:
    lis r3, 0x20
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800D78B8
    addi r30, r30, 0x1
lbl_800D78B8:
    lis r3, 0x2
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800D78CC
    addi r30, r30, 0x1
lbl_800D78CC:
    lis r3, 0x8000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800D78E0
    addi r30, r30, 0x1
lbl_800D78E0:
    lis r3, 0x1
    addi r3, r3, -0x8000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800D78F8
    addi r30, r30, 0x1
lbl_800D78F8:
    li r3, 0x4
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800D790C
    addi r30, r30, 0x1
lbl_800D790C:
    li r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800D7920
    addi r30, r30, 0x1
lbl_800D7920:
    lis r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800D7934
    addi r30, r30, 0x1
lbl_800D7934:
    li r3, 0x10
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800D7948
    addi r30, r30, 0x1
lbl_800D7948:
    lis r3, 0x1000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800D795C
    addi r30, r30, 0x1
lbl_800D795C:
    lis r3, 0x8
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800D7970
    addi r30, r30, 0x1
lbl_800D7970:
    lis r3, 0x2000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800D7984
    addi r30, r30, 0x1
lbl_800D7984:
    li r3, 0x80
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800D7998
    addi r30, r30, 0x1
lbl_800D7998:
    lis r3, 0x4000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800D79AC
    addi r30, r30, 0x1
lbl_800D79AC:
    li r3, 0x100
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800D79C0
    addi r30, r30, 0x1
lbl_800D79C0:
    li r3, 0x20
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800D79D4
    addi r30, r30, 0x1
lbl_800D79D4:
    li r3, 0x40
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800D79E8
    addi r30, r30, 0x1
lbl_800D79E8:
    lis r3, 0x2
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800D79FC
    addi r30, r30, 0x1
lbl_800D79FC:
    lis r3, 0x4
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800D7A10
    addi r30, r30, 0x1
lbl_800D7A10:
    lis r3, 0x100
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800D7A24
    addi r30, r30, 0x1
lbl_800D7A24:
    li r3, 0x1
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800D7A38
    addi r30, r30, 0x1
lbl_800D7A38:
    li r3, 0x2
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800D7A4C
    addi r30, r30, 0x1
lbl_800D7A4C:
    li r3, 0x400
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800D7A60
    addi r30, r30, 0x1
lbl_800D7A60:
    li r3, 0x40
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800D7A74
    addi r30, r30, 0x1
lbl_800D7A74:
    li r3, 0x800
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800D7A88
    addi r30, r30, 0x1
lbl_800D7A88:
    lis r3, 0x8
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800D7A9C
    addi r30, r30, 0x1
lbl_800D7A9C:
    lis r3, 0x400
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800D7AB0
    addi r30, r30, 0x1
lbl_800D7AB0:
    li r3, 0x10
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800D7AC4
    addi r30, r30, 0x1
lbl_800D7AC4:
    li r3, 0x20
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800D7AD8
    addi r30, r30, 0x1
lbl_800D7AD8:
    li r3, 0x100
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800D7AEC
    addi r30, r30, 0x1
lbl_800D7AEC:
    li r3, 0x4000
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800D7B00
    addi r30, r30, 0x1
lbl_800D7B00:
    li r3, 0x200
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800D7B14
    addi r30, r30, 0x1
lbl_800D7B14:
    lis r3, 0x10
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800D7B28
    addi r30, r30, 0x1
lbl_800D7B28:
    lis r3, 0x1000
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800D7B3C
    addi r30, r30, 0x1
lbl_800D7B3C:
    li r3, 0x4
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800D7B50
    addi r30, r30, 0x1
lbl_800D7B50:
    li r3, 0x8
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800D7B64
    addi r30, r30, 0x1
lbl_800D7B64:
    li r3, 0x1000
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800D7B78
    addi r30, r30, 0x1
lbl_800D7B78:
    lis r3, 0x1
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800D7B8C
    addi r30, r30, 0x1
lbl_800D7B8C:
    li r3, 0x2000
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800D7BA0
    addi r30, r30, 0x1
lbl_800D7BA0:
    lis r3, 0x20
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800D7BB4
    addi r30, r30, 0x1
lbl_800D7BB4:
    lis r3, 0x2000
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800D7BC8
    addi r30, r30, 0x1
lbl_800D7BC8:
    li r3, 0x4
    bl get_options_unlocked
    cmpwi r3, 0x0
    beq lbl_800D7BDC
    addi r30, r30, 0x1
lbl_800D7BDC:
    li r3, 0x8
    bl get_options_unlocked
    cmpwi r3, 0x0
    beq lbl_800D7BF0
    addi r30, r30, 0x1
lbl_800D7BF0:
    li r3, 0x800
    bl get_options_unlocked
    cmpwi r3, 0x0
    beq lbl_800D7C04
    addi r30, r30, 0x1
lbl_800D7C04:
    li r3, 0x10
    bl get_options_unlocked
    cmpwi r3, 0x0
    beq lbl_800D7C18
    addi r30, r30, 0x1
lbl_800D7C18:
    li r3, 0x80
    bl get_options_unlocked
    cmpwi r3, 0x0
    beq lbl_800D7C2C
    addi r30, r30, 0x1
lbl_800D7C2C:
    li r3, 0x20
    bl get_options_unlocked
    cmpwi r3, 0x0
    beq lbl_800D7C40
    addi r30, r30, 0x1
lbl_800D7C40:
    li r3, 0x40
    bl get_options_unlocked
    cmpwi r3, 0x0
    beq lbl_800D7C54
    addi r30, r30, 0x1
lbl_800D7C54:
    li r3, 0x100
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800D7C68
    addi r30, r30, 0x1
lbl_800D7C68:
    li r3, 0x2
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800D7C7C
    addi r30, r30, 0x1
lbl_800D7C7C:
    li r3, 0x80
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800D7C90
    addi r30, r30, 0x1
lbl_800D7C90:
    li r3, 0x8
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800D7CA4
    addi r30, r30, 0x1
lbl_800D7CA4:
    li r3, 0x800
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800D7CB8
    addi r30, r30, 0x1
lbl_800D7CB8:
    li r3, 0x10
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800D7CCC
    addi r30, r30, 0x1
lbl_800D7CCC:
    lis r3, 0x200
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800D7CE0
    addi r30, r30, 0x1
lbl_800D7CE0:
    li r3, 0x2000
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800D7CF4
    addi r30, r30, 0x1
lbl_800D7CF4:
    li r3, 0x400
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800D7D08
    addi r30, r30, 0x1
lbl_800D7D08:
    lis r3, 0x100
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800D7D1C
    addi r30, r30, 0x1
lbl_800D7D1C:
    li r3, 0x200
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800D7D30
    addi r30, r30, 0x1
lbl_800D7D30:
    lis r3, 0x800
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800D7D44
    addi r30, r30, 0x1
lbl_800D7D44:
    lis r3, 0x1
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800D7D58
    addi r30, r30, 0x1
lbl_800D7D58:
    li r3, 0x1000
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800D7D6C
    addi r30, r30, 0x1
lbl_800D7D6C:
    lis r3, 0x4
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800D7D80
    addi r30, r30, 0x1
lbl_800D7D80:
    li r3, 0x4000
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800D7D94
    addi r30, r30, 0x1
lbl_800D7D94:
    lis r3, 0x400
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800D7DA8
    addi r30, r30, 0x1
lbl_800D7DA8:
    li r3, 0x4
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800D7DBC
    addi r30, r30, 0x1
lbl_800D7DBC:
    li r3, 0x40
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800D7DD0
    addi r30, r30, 0x1
lbl_800D7DD0:
    li r3, 0x20
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800D7DE4
    addi r30, r30, 0x1
lbl_800D7DE4:
    lis r3, 0x20
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800D7DF8
    addi r30, r30, 0x1
lbl_800D7DF8:
    lis r3, 0x40
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800D7E0C
    addi r30, r30, 0x1
lbl_800D7E0C:
    lis r3, 0x4000
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800D7E20
    addi r30, r30, 0x1
lbl_800D7E20:
    lis r3, 0x80
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800D7E34
    addi r30, r30, 0x1
lbl_800D7E34:
    lis r3, 0x2000
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800D7E48
    addi r30, r30, 0x1
lbl_800D7E48:
    lis r3, 0x8
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800D7E5C
    addi r30, r30, 0x1
lbl_800D7E5C:
    li r3, 0x1
    bl get_chr_file_2
    cmpwi r3, 0x0
    beq lbl_800D7E70
    addi r30, r30, 0x1
lbl_800D7E70:
    li r3, 0x2
    bl get_chr_file_2
    cmpwi r3, 0x0
    beq lbl_800D7E84
    addi r30, r30, 0x1
lbl_800D7E84:
    li r3, 0x4
    bl get_chr_file_2
    cmpwi r3, 0x0
    beq lbl_800D7E98
    addi r30, r30, 0x1
lbl_800D7E98:
    li r3, 0x8
    bl get_chr_file_2
    cmpwi r3, 0x0
    beq lbl_800D7EAC
    addi r30, r30, 0x1
lbl_800D7EAC:
    lis r3, 0x8000
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800D7EC0
    addi r30, r30, 0x1
lbl_800D7EC0:
    li r3, 0x80
    bl get_chr_file_2
    cmpwi r3, 0x0
    beq lbl_800D7ED4
    addi r30, r30, 0x1
lbl_800D7ED4:
    lis r3, 0x1000
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800D7EE8
    addi r30, r30, 0x1
lbl_800D7EE8:
    li r3, 0x10
    bl get_chr_file_2
    cmpwi r3, 0x0
    beq lbl_800D7EFC
    addi r30, r30, 0x1
lbl_800D7EFC:
    li r3, 0x20
    bl get_chr_file_2
    cmpwi r3, 0x0
    beq lbl_800D7F10
    addi r30, r30, 0x1
lbl_800D7F10:
    li r3, 0x40
    bl get_chr_file_2
    cmpwi r3, 0x0
    beq lbl_800D7F24
    addi r30, r30, 0x1
lbl_800D7F24:
    li r3, 0x100
    bl get_chr_file_2
    cmpwi r3, 0x0
    beq lbl_800D7F38
    addi r30, r30, 0x1
lbl_800D7F38:
    li r3, 0x100
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800D7F4C
    addi r30, r30, 0x1
lbl_800D7F4C:
    li r3, 0x2
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800D7F60
    addi r30, r30, 0x1
lbl_800D7F60:
    li r3, 0x80
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800D7F74
    addi r30, r30, 0x1
lbl_800D7F74:
    li r3, 0x8
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800D7F88
    addi r30, r30, 0x1
lbl_800D7F88:
    li r3, 0x800
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800D7F9C
    addi r30, r30, 0x1
lbl_800D7F9C:
    li r3, 0x10
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800D7FB0
    addi r30, r30, 0x1
lbl_800D7FB0:
    lis r3, 0x200
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800D7FC4
    addi r30, r30, 0x1
lbl_800D7FC4:
    li r3, 0x2000
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800D7FD8
    addi r30, r30, 0x1
lbl_800D7FD8:
    li r3, 0x400
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800D7FEC
    addi r30, r30, 0x1
lbl_800D7FEC:
    lis r3, 0x100
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800D8000
    addi r30, r30, 0x1
lbl_800D8000:
    li r3, 0x200
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800D8014
    addi r30, r30, 0x1
lbl_800D8014:
    lis r3, 0x800
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800D8028
    addi r30, r30, 0x1
lbl_800D8028:
    lis r3, 0x1
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800D803C
    addi r30, r30, 0x1
lbl_800D803C:
    li r3, 0x1000
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800D8050
    addi r30, r30, 0x1
lbl_800D8050:
    lis r3, 0x4
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800D8064
    addi r30, r30, 0x1
lbl_800D8064:
    li r3, 0x4000
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800D8078
    addi r30, r30, 0x1
lbl_800D8078:
    lis r3, 0x400
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800D808C
    addi r30, r30, 0x1
lbl_800D808C:
    li r3, 0x4
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800D80A0
    addi r30, r30, 0x1
lbl_800D80A0:
    li r3, 0x40
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800D80B4
    addi r30, r30, 0x1
lbl_800D80B4:
    li r3, 0x20
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800D80C8
    addi r30, r30, 0x1
lbl_800D80C8:
    lis r3, 0x20
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800D80DC
    addi r30, r30, 0x1
lbl_800D80DC:
    lis r3, 0x40
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800D80F0
    addi r30, r30, 0x1
lbl_800D80F0:
    lis r3, 0x4000
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800D8104
    addi r30, r30, 0x1
lbl_800D8104:
    lis r3, 0x80
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800D8118
    addi r30, r30, 0x1
lbl_800D8118:
    lis r3, 0x2000
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800D812C
    addi r30, r30, 0x1
lbl_800D812C:
    lis r3, 0x8
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800D8140
    addi r30, r30, 0x1
lbl_800D8140:
    li r3, 0x1
    bl get_voice_samples_2
    cmpwi r3, 0x0
    beq lbl_800D8154
    addi r30, r30, 0x1
lbl_800D8154:
    li r3, 0x2
    bl get_voice_samples_2
    cmpwi r3, 0x0
    beq lbl_800D8168
    addi r30, r30, 0x1
lbl_800D8168:
    li r3, 0x4
    bl get_voice_samples_2
    cmpwi r3, 0x0
    beq lbl_800D817C
    addi r30, r30, 0x1
lbl_800D817C:
    li r3, 0x8
    bl get_voice_samples_2
    cmpwi r3, 0x0
    beq lbl_800D8190
    addi r30, r30, 0x1
lbl_800D8190:
    lis r3, 0x8000
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800D81A4
    addi r30, r30, 0x1
lbl_800D81A4:
    li r3, 0x80
    bl get_voice_samples_2
    cmpwi r3, 0x0
    beq lbl_800D81B8
    addi r30, r30, 0x1
lbl_800D81B8:
    lis r3, 0x1000
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800D81CC
    addi r30, r30, 0x1
lbl_800D81CC:
    li r3, 0x10
    bl get_voice_samples_2
    cmpwi r3, 0x0
    beq lbl_800D81E0
    addi r30, r30, 0x1
lbl_800D81E0:
    li r3, 0x20
    bl get_voice_samples_2
    cmpwi r3, 0x0
    beq lbl_800D81F4
    addi r30, r30, 0x1
lbl_800D81F4:
    li r3, 0x40
    bl get_voice_samples_2
    cmpwi r3, 0x0
    beq lbl_800D8208
    addi r30, r30, 0x1
lbl_800D8208:
    li r3, 0x100
    bl get_voice_samples_2
    cmpwi r3, 0x0
    beq lbl_800D821C
    addi r30, r30, 0x1
lbl_800D821C:
    li r3, 0x1000
    bl get_options_unlocked
    cmpwi r3, 0x0
    beq lbl_800D8230
    addi r30, r30, 0x1
lbl_800D8230:
    lis r3, 0x1
    addi r3, r3, -0x8000
    bl get_options_unlocked
    cmpwi r3, 0x0
    beq lbl_800D8248
    addi r30, r30, 0x1
lbl_800D8248:
    lis r3, 0x1
    bl get_options_unlocked
    cmpwi r3, 0x0
    beq lbl_800D825C
    addi r30, r30, 0x1
lbl_800D825C:
    lis r3, 0x2
    bl get_options_unlocked
    cmpwi r3, 0x0
    beq lbl_800D8270
    addi r30, r30, 0x1
lbl_800D8270:
    lis r3, 0x4
    bl get_options_unlocked
    cmpwi r3, 0x0
    beq lbl_800D8284
    addi r30, r30, 0x1
lbl_800D8284:
    xoris r0, r30, 0x8000
    lis r3, 0x4330
    stw r0, 0x34(r1)
    li r4, 0x4
    lwz r8, 0xc0(r27)
    li r0, 0x0
    stw r3, 0x30(r1)
    mr r3, r31
    lfd f2, lbl_80279D28(r2)
    addi r5, r28, 0x137
    lfd f1, 0x30(r1)
    addi r6, r29, 0x190
    lfs f0, lbl_80279D24(r2)
    li r7, 0xe
    fsubs f1, f1, f2
    lfs f2, lbl_80279D18(r2)
    stw r8, 0x8(r1)
    li r8, 0x14
    li r9, 0x64
    li r10, 0x64
    fdivs f0, f1, f0
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x28(r1)
    lwz r11, 0x2c(r1)
    stw r11, 0xc(r1)
    stw r4, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r4, 0x8(r27)
    bl fn_800DD6C4
    b lbl_800D8670
lbl_800D8300:
    lfs f3, 0x3c(r27)
    lis r6, 0x2
    lfs f0, lbl_80279D10(r2)
    mr r3, r30
    lfs f4, 0x40(r27)
    fctiwz f1, f3
    lfs f2, lbl_80279D14(r2)
    fsubs f3, f3, f0
    fctiwz f0, f4
    lwz r4, 0x8(r27)
    fsubs f2, f4, f2
    fctiwz f3, f3
    stfd f1, 0x40(r1)
    lwz r7, 0xc0(r27)
    fctiwz f1, f2
    stfd f0, 0x38(r1)
    lwz r5, 0x44(r1)
    stfd f3, 0x50(r1)
    addi r10, r6, 0x101
    lwz r6, 0x3c(r1)
    stfd f1, 0x48(r1)
    li r8, 0x118
    lwz r29, 0x54(r1)
    li r9, 0x168
    lwz r28, 0x4c(r1)
    bl fn_800D9BD8
    lfs f2, 0x3c(r27)
    fmr f1, f31
    lfs f0, 0x40(r27)
    mr r3, r30
    fctiwz f2, f2
    lwz r4, 0x8(r27)
    fctiwz f0, f0
    li r7, -0x81
    li r8, 0xf6
    stfd f2, 0x30(r1)
    li r9, 0xf6
    lis r10, 0x3
    stfd f0, 0x28(r1)
    lwz r5, 0x34(r1)
    lwz r6, 0x2c(r1)
    bl fn_800D9AB0
    lfs f1, 0x3c(r27)
    lis r5, 0x5
    lfs f0, 0x40(r27)
    mr r3, r30
    fctiwz f1, f1
    lwz r4, 0x8(r27)
    fctiwz f0, f0
    lwz r7, 0xc0(r27)
    addi r10, r5, 0x101
    li r8, 0x118
    stfd f1, 0x20(r1)
    li r9, 0x168
    stfd f0, 0x18(r1)
    lwz r5, 0x24(r1)
    lwz r6, 0x1c(r1)
    bl fn_800D9BD8
    li r0, 0x4
    lis r3, lbl_802231E8@ha
    stw r0, 0x8(r1)
    li r0, 0x100
    addi r10, r3, lbl_802231E8@l
    mr r3, r30
    stw r0, 0xc(r1)
    addi r5, r29, 0x153
    addi r6, r28, 0x7d
    li r7, 0xe
    lwz r4, 0x8(r27)
    li r8, 0x14
    lwz r9, 0xc0(r27)
    lwz r10, 0x178(r10)
    bl fn_800DD000
    addi r5, r29, 0x137
    addi r0, r28, 0x7d
    lis r8, 0x4
    lwz r4, 0x8(r27)
    lwz r7, 0xc0(r27)
    mr r3, r30
    extsh r5, r5
    extsh r6, r0
    addi r10, r8, 0xa0a
    li r8, 0x10
    li r9, 0x14
    bl fn_800D9BD8
    lwz r0, 0xc0(r27)
    lis r3, lbl_802231E8@ha
    addi r6, r3, lbl_802231E8@l
    li r4, 0x4
    stw r0, 0x8(r1)
    li r0, 0x0
    mr r3, r30
    addi r5, r29, 0x137
    lwz r9, 0x16c(r6)
    addi r6, r28, 0xaa
    li r7, 0xe
    li r8, 0x14
    stw r9, 0xc(r1)
    li r9, 0x64
    li r10, 0x64
    stw r4, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r4, 0x8(r27)
    bl fn_800DD6C4
    lwz r0, 0xc0(r27)
    lis r3, lbl_802231E8@ha
    addi r6, r3, lbl_802231E8@l
    li r4, 0x4
    stw r0, 0x8(r1)
    li r0, 0x0
    mr r3, r30
    addi r5, r29, 0x137
    lwz r9, 0x17c(r6)
    addi r6, r28, 0xd8
    li r7, 0xe
    li r8, 0x14
    stw r9, 0xc(r1)
    li r9, 0x64
    li r10, 0x64
    stw r4, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r4, 0x8(r27)
    bl fn_800DD6C4
    lwz r0, 0xc0(r27)
    lis r3, lbl_802231E8@ha
    addi r31, r3, lbl_802231E8@l
    li r4, 0x4
    stw r0, 0x8(r1)
    li r0, 0x0
    mr r3, r30
    addi r5, r29, 0x137
    lwz r9, 0x180(r31)
    addi r6, r28, 0x106
    li r7, 0xe
    li r8, 0x14
    stw r9, 0xc(r1)
    li r9, 0x64
    li r10, 0x64
    stw r4, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r4, 0x8(r27)
    bl fn_800DD6C4
    lwz r0, 0xc0(r27)
    lis r3, lbl_802231E8@ha
    addi r6, r3, lbl_802231E8@l
    li r4, 0x4
    stw r0, 0x8(r1)
    li r0, 0x0
    mr r3, r30
    addi r5, r29, 0x137
    lwz r9, 0x188(r6)
    addi r6, r28, 0x134
    li r7, 0xe
    li r8, 0x14
    stw r9, 0xc(r1)
    li r9, 0x64
    li r10, 0x64
    stw r4, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r4, 0x8(r27)
    bl fn_800DD6C4
    lwz r0, 0xc0(r27)
    lis r3, lbl_802231E8@ha
    addi r6, r3, lbl_802231E8@l
    li r4, 0x4
    stw r0, 0x8(r1)
    li r0, 0x0
    mr r3, r30
    addi r5, r29, 0x137
    lwz r9, 0x18c(r6)
    addi r6, r28, 0x162
    li r7, 0xe
    li r8, 0x14
    stw r9, 0xc(r1)
    li r9, 0x64
    li r10, 0x64
    stw r4, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r4, 0x8(r27)
    bl fn_800DD6C4
    lis r3, lbl_802231E8@ha
    lwz r0, 0x180(r31)
    addi r3, r3, lbl_802231E8@l
    lwz r4, 0x184(r3)
    add. r3, r0, r4
    bne lbl_800D85F0
    li r8, 0x0
    b lbl_800D8630
lbl_800D85F0:
    lis r0, 0x4330
    stw r4, 0x5c(r1)
    lfd f2, lbl_80279D30(r2)
    stw r0, 0x58(r1)
    lfs f3, lbl_80279D18(r2)
    lfd f0, 0x58(r1)
    stw r3, 0x64(r1)
    fsubs f1, f0, f2
    stw r0, 0x60(r1)
    lfd f0, 0x60(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    fmuls f0, f3, f0
    fctiwz f0, f0
    stfd f0, 0x68(r1)
    lwz r8, 0x6c(r1)
lbl_800D8630:
    lwz r5, 0xc0(r27)
    li r4, 0x4
    li r0, 0x0
    mr r3, r30
    stw r5, 0x8(r1)
    addi r5, r29, 0x137
    addi r6, r28, 0x190
    li r7, 0xe
    stw r8, 0xc(r1)
    li r8, 0x14
    li r9, 0x64
    li r10, 0x64
    stw r4, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r4, 0x8(r27)
    bl fn_800DD6C4
lbl_800D8670:
    psq_l f31, 0x98(r1), 0, 0
    lfd f31, 0x90(r1)
    lmw r26, 0x78(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

#else
/* RKO (16/10/26 15:08) — T5.67: C del port de code_800d6a94.c, escrito desde el asm. De momento, fn_800D6A94 (frontera
 * del modo híbrido de T5.66: 2003 llamadas en la partida real alineada), el tipo de celda 35 de TCG (lo llama el
 * despachador de tcg_upd.c con la celda, la escala y el giro, que no se mira): una línea de iconos de mando y textos.
 * La celda c lleva en +0xA0 la dirección (absoluta) de la cadena, terminada en 'E'; empieza en (fctiwz(+0x3C),
 * fctiwz(+0x40)) y cada carácter: 'A' 'B' 'C' 'X' 'Y' 'L' 'R' 'Z' → botón (fn_800D9BD8 con el id 0xD, la capa +0x8, la
 * posición en s16, el color +0xC0, el tamaño fctiwz(32·escala) y la celda de la textura 0x000/0x101/…/0x606/0x10000) y
 * x += 0x20; 'U' 'M' 'D' 'H' → flecha 0x707 girada 0/90/180/270 (fn_800D9AB0) y x += 0x20; 'N' e 'I' → flecha hacia
 * delante o hacia atrás según el bit 0 de +0x878 del personaje del equipo +0xEC (GameCfg +0x180 + 0x2BC·equipo; 270/90
 * con el bit, 90/270 sin él; sin personaje no dibuja, pero avanza igual); 'K' '.' 'O' 'P' 'Q' 'F' 'J' 'S' 'T' 'V' 'W'
 * → texto fijo de 24×24 (print_text_to_screen en (x − 16, y − 12), color +0xC0) y x += su ancho; '0' → x += 0x10;
 * salto de línea → y += 0x20 y x a la del principio; lo demás no hace nada. */
#include "guest/ppcfp.h"

#define D6_W(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define D6_F(p, o) (((gf32*)((u8*)(p) + (o)))->v)

extern u8 lbl_802261D8[];          /* GameCfg: +0x180 + 0x2BC·equipo = personaje */
extern u8 lbl_802021E0[];          /* .rodata: textos de las ayudas (Shift-JIS) */
extern u8 lbl_80279CDC[];          /* "・" */
extern u8 lbl_80279CE0[];          /* "（例）" */
extern u8 lbl_80279CE8[];          /* "又は" */
extern const gf32 lbl_80279CC8;    /* 32.0 */
extern const gf32 lbl_80279CCC;    /* 0.0 */
extern const gf32 lbl_80279CD0;    /* 90.0 */
extern const gf32 lbl_80279CD4;    /* 270.0 */
extern const gf32 lbl_80279CD8;    /* 180.0 */
void fn_800D9BD8(s32 id, u32 layer, s32 x, s32 y, u32 rgba, s32 w, s32 h, u32 uv);              /* code_800d9434.c */
void fn_800D9AB0(s32 id, u32 layer, s32 x, s32 y, u32 rgba, s32 w, s32 h, u32 uv, f32 rot);     /* code_800d9434.c */
void print_text_to_screen(s32 x, s32 y, s32 w, s32 h, u32 rgba, char* fmt, ...);               /* code_80042de8.c */
void fn_800D6A94(void* cp, f32 sx, f32 sy, f32 rot);

/* botón de la textura de iconos (celda uv) en (x, y) */
static void d6_btn(u8* c, u32 x, u32 y, f32 fx, f32 fy, u32 uv) {
    fn_800D9BD8(0xD, D6_W(c, 0x8), (s16)x, (s16)y, D6_W(c, 0xC0), PPC_FCTIWZ(fx), PPC_FCTIWZ(fy), uv);
}

/* flecha (celda 0x707) girada r grados */
static void d6_arrow(u8* c, u32 x, u32 y, f32 fx, f32 fy, f32 r) {
    fn_800D9AB0(0xD, D6_W(c, 0x8), (s16)x, (s16)y, D6_W(c, 0xC0), PPC_FCTIWZ(fx), PPC_FCTIWZ(fy), 0x707, r);
}

/* texto fijo de 24×24 con la esquina en (x − 16, y − 12) */
static void d6_text(u8* c, u32 x, u32 y, void* s) {
    print_text_to_screen((s32)(x - 0x10), (s32)(y - 0xC), 0x18, 0x18, D6_W(c, 0xC0), (char*)s);
}

void fn_800D6A94(void* cp, f32 sx, f32 sy, f32 rot) {
    u8* c = (u8*)cp;
    f32 fy = PPC_FMULS(lbl_80279CC8.v, sy);
    f32 fx = PPC_FMULS(lbl_80279CC8.v, sx);
    u32 x = (u32)PPC_FCTIWZ(D6_F(c, 0x3C));
    u32 y = (u32)PPC_FCTIWZ(D6_F(c, 0x40));
    u32 chr = DP(gu32, GADDR(lbl_802261D8) + D6_W(c, 0xEC) * 0x2BC + 0x180)->v;
    u32 p;
    u8 ch;

    (void)rot;
    for (p = D6_W(c, 0xA0); (ch = *DP(u8, p)) != 'E'; p++) {
        switch (ch) {
        case 'A': d6_btn(c, x, y, fx, fy, 0x000); x += 0x20; break;
        case 'B': d6_btn(c, x, y, fx, fy, 0x101); x += 0x20; break;
        case 'C': d6_btn(c, x, y, fx, fy, 0x202); x += 0x20; break;
        case 'X': d6_btn(c, x, y, fx, fy, 0x303); x += 0x20; break;
        case 'Y': d6_btn(c, x, y, fx, fy, 0x404); x += 0x20; break;
        case 'L': d6_btn(c, x, y, fx, fy, 0x505); x += 0x20; break;
        case 'R': d6_btn(c, x, y, fx, fy, 0x606); x += 0x20; break;
        case 'Z': d6_btn(c, x, y, fx, fy, 0x10000); x += 0x20; break;
        case 'U': d6_arrow(c, x, y, fx, fy, lbl_80279CCC.v); x += 0x20; break;
        case 'M': d6_arrow(c, x, y, fx, fy, lbl_80279CD0.v); x += 0x20; break;
        case 'N':
            if (chr != 0) {
                d6_arrow(c, x, y, fx, fy, (DP(gu32, chr + 0x878)->v & 1) ? lbl_80279CD4.v : lbl_80279CD0.v);
            }
            x += 0x20;
            break;
        case 'D': d6_arrow(c, x, y, fx, fy, lbl_80279CD8.v); x += 0x20; break;
        case 'H': d6_arrow(c, x, y, fx, fy, lbl_80279CD4.v); x += 0x20; break;
        case 'I':
            if (chr != 0) {
                d6_arrow(c, x, y, fx, fy, (DP(gu32, chr + 0x878)->v & 1) ? lbl_80279CD0.v : lbl_80279CD4.v);
            }
            x += 0x20;
            break;
        case 'K': d6_text(c, x, y, lbl_802021E0 + 0x0); x += 0x78; break;
        case '.': d6_text(c, x, y, lbl_80279CDC); x += 0x18; break;
        case '0': x += 0x10; break;
        case '\n':
            y += 0x20;
            x = (u32)PPC_FCTIWZ(D6_F(c, 0x3C));
            break;
        case 'O': d6_text(c, x, y, lbl_802021E0 + 0xC); x += 0x60; break;
        case 'P': d6_text(c, x, y, lbl_802021E0 + 0x18); x += 0xA8; break;
        case 'Q': d6_text(c, x, y, lbl_802021E0 + 0x28); x += 0x90; break;
        case 'F': d6_text(c, x, y, lbl_80279CE0); x += 0x48; break;
        case 'J': d6_text(c, x, y, lbl_802021E0 + 0x38); x += 0xC0; break;
        case 'S': d6_text(c, x, y, lbl_802021E0 + 0x4C); x += 0x90; break;
        case 'T': d6_text(c, x, y, lbl_802021E0 + 0x5C); x += 0x90; break;
        case 'V': d6_text(c, x, y, lbl_802021E0 + 0x6C); x += 0x90; break;
        case 'W': d6_text(c, x, y, lbl_80279CE8); x += 0x30; break;
        default: break;
        }
    }
}

/* RKO (29/10/26 17:10) — T5.78 (P2): fn_800D7138 y fn_800D7380, los otros dos tipos de celda de TCG de esta TU (los llama el
 * despachador de tcg_upd.c como fn_800D6A94: celda, escala x/y y giro), desde el asm de GNT4 (sin parches de SCON4;
 * cmpver: iguales en código y datos). Las dos salen sin dibujar nada si la celda tiene +0x4 = -1; el id de la textura
 * es +0x4 >> 24, la capa +0x8, la posición fctiwz(+0x3C/+0x40) y el color +0xC0. */
extern gu32 lbl_80211488[];        /* .data: dirección del texto de cada elemento */
extern u8 lbl_8021166C[];          /* .data: 8 B por elemento; +0x4 = celda de la textura (fila << 8 | columna) */
extern u8 lbl_80224B58[];          /* datos de partida: +0x1398 + 0xE·i (u16), +0x1608 tiempo (frames), +0x160C */
extern u8 lbl_802231E8[];          /* récords de SCON4: +0x16C … +0x18C */
extern char lbl_80279D08[];        /* "%s" */
extern const gf32 lbl_80279CF0;    /* 340.0 */
extern const gf32 lbl_80279CF4;    /* 68.0 */
extern const gf32 lbl_80279CF8;    /* 120.0 */
extern const gf32 lbl_80279CFC;    /* 96.0 */
extern const gf32 lbl_80279D00;    /* 12.0 */
extern const gf32 lbl_80279D04;    /* 24.0 */
extern const gf32 lbl_80279D0C;    /* 22.0 */
extern const gf32 lbl_80279D10;    /* 238.0 */
extern const gf32 lbl_80279D14;    /* 254.0 */
extern const gf32 lbl_80279D18;    /* 100.0 */
extern const gf32 lbl_80279D1C;    /* 360.0 */
extern const gf32 lbl_80279D20;    /* 0.25 */
extern const gf32 lbl_80279D24;    /* 132.0 (las 132 comprobaciones de la cadena) */
void fn_800DD000(s32 tex, s32 b, s32 x, s32 y, s32 a3, s32 a4, u32 rgba, s32 val, s32 n, s32 f);           /* code_800d9434.c */
void fn_800DD6C4(s32 tex, s32 b, s32 x, s32 y, s32 a3, s32 a4, s32 w, s32 h, u32 rgba, s32 val, s32 n, s32 z); /* ídem */
u32 fn_8000AAB8(s32 k);                                                          /* save_data.c */
u32 fn_8000B0A8(u32 m);                                                          /* ídem */
u32 get_options_unlocked(u32 m);                                                 /* code_8004cfac.c */
s32 get_chr_unlocked_1(u32 mask);                                                /* chr_tbl.c */
s32 get_chr_unlocked_2(u32 mask);                                                /* ídem */
u32 get_stg_unlocked(u32 m);                                                     /* code_800d9434.c */
u32 get_chr_file_1(u32 m);                                                       /* save_data.c */
u32 get_chr_file_2(u32 m);                                                       /* code_800bba48.c */
u32 get_voice_samples_1(u32 m);                                                  /* ídem */
u32 get_voice_samples_2(u32 m);                                                  /* save_data.c */
void fn_800D7138(void* cp, f32 sx, f32 sy, f32 rot);
void fn_800D7380(void* cp, f32 sx, f32 sy, f32 rot);

/* fn_800D7138: un elemento de una lista (+0xA0 = tabla de índices, +0xEC = posición en ella; índice k): su icono con
 * la celda lbl_8021166C[k]+0x4 en (x, y) a 340·sx × 68·sy, el mismo icono en la columna siguiente (bit 0x10000 de la
 * celda) en (x − 120·sx, y) a 32·sx × 32·sy, y el texto lbl_80211488[k] («%s») en (x − 96·sx, y − 12·sy) a 24·sx × 24·sy
 * (22 con k = 0x1F). Las restas son fnmsubs, como el asm. El índice se relee tras los dos dibujos, como el asm. */
void fn_800D7138(void* cp, f32 sx, f32 sy, f32 rot) {
    u8* c = (u8*)cp;
    u32 tbl, off, k, v, hi, lo, id;
    f32 t;

    (void)rot;
    if ((s32)D6_W(c, 0x4) == -1) return;
    tbl = D6_W(c, 0xA0);
    off = D6_W(c, 0xEC) << 2;
    k = DP(gu32, tbl + off)->v;
    v = DP(gu32, GADDR(lbl_8021166C) + (k << 3) + 4)->v;
    id = D6_W(c, 0x4) >> 24;
    hi = (v << 8) & 0xFF00;
    lo = v & 0xFF;
    fn_800D9BD8(id, D6_W(c, 0x8), PPC_FCTIWZ(D6_F(c, 0x3C)), PPC_FCTIWZ(D6_F(c, 0x40)), D6_W(c, 0xC0),
                PPC_FCTIWZ(PPC_FMULS(lbl_80279CF0.v, sx)), PPC_FCTIWZ(PPC_FMULS(lbl_80279CF4.v, sy)), hi | lo);
    fn_800D9BD8(id, D6_W(c, 0x8), PPC_FCTIWZ(PPC_FNMSUBS(lbl_80279CF8.v, sx, D6_F(c, 0x3C))),
                PPC_FCTIWZ(D6_F(c, 0x40)), D6_W(c, 0xC0), PPC_FCTIWZ(PPC_FMULS(lbl_80279CC8.v, sx)),
                PPC_FCTIWZ(PPC_FMULS(lbl_80279CC8.v, sy)), hi | 0x10000 | lo);
    k = DP(gu32, tbl + off)->v;
    t = (k != 0x1F) ? lbl_80279D04.v : lbl_80279D0C.v;
    print_text_to_screen(PPC_FCTIWZ(PPC_FNMSUBS(lbl_80279CFC.v, sx, D6_F(c, 0x3C))),
                         PPC_FCTIWZ(PPC_FNMSUBS(lbl_80279D00.v, sy, D6_F(c, 0x40))), PPC_FCTIWZ(PPC_FMULS(t, sx)),
                         PPC_FCTIWZ(PPC_FMULS(t, sy)), D6_W(c, 0xC0), lbl_80279D08,
                         DP(char, DP(gu32, GADDR(lbl_80211488) + (k << 2))->v));
}

/* fn_800D7380: la ficha del Registry de Extra (SCON4; en G4NJDA, la misma pantalla de récords). Fondo (celda 0x2/0x0 o
 * 0x2/0x101 según la página), el disco que gira (fn_800D9AB0, celda 0x30000, 0xF6×0xF6, color 0xFFFFFF7F, giro = rot) y
 * el marco (0x5/0x0 o 0x5/0x101); con (x0, y0) = fctiwz(+0x3C − 238), fctiwz(+0x40 − 254), las cifras en x0 + 0x137 y las
 * filas y0 + 0x7D, 0xAA, 0xD8, 0x106, 0x134, 0x162 y 0x190 (fn_800DD000 / fn_800DD6C4, de code_800d9434.c).
 * Página 0 (+0xEC = 0): tiempo de juego +0x1608 / 60 (sin signo) con dos separadores (celda 0x40A0A); +0x160C; la suma
 * de los 41 u16 de +0x1398 + 0xE·i (i = 1…41; el asm la desenrolla de 8 en 8); lbl_802231E8+0x174; el % de las 360
 * entradas de fn_8000AAB8; el % (25 por cada uno) de los 4 bits 0x400-0x2000 de fn_8000B0A8; y el % de las 132
 * comprobaciones de desbloqueo (tabla rg_tab, en el orden del asm). Página ≠ 0: lbl_802231E8 +0x178 (fn_800DD000 con el
 * formato 0x100), +0x16C, +0x17C, +0x180, +0x188, +0x18C y 100·+0x184 / (+0x180 + +0x184) (0 si la suma es 0; u32 a
 * float sin signo). Los % son fctiwz(100·(n / d)) en simple, con los operandos en el orden del asm. */
enum { RG_OPT, RG_CHR1, RG_CHR2, RG_STG, RG_FIL1, RG_FIL2, RG_VOZ1, RG_VOZ2 };
static const struct { u8 f; u32 m; } rg_tab[132] = {
    {RG_OPT, 0x1}, {RG_OPT, 0x400}, {RG_OPT, 0x2}, {RG_CHR2, 0x4}, {RG_CHR2, 0x8}, {RG_CHR1, 0x20}, {RG_CHR1, 0x200000},
    {RG_CHR1, 0x20000}, {RG_CHR1, 0x80000000}, {RG_CHR1, 0x8000}, {RG_CHR1, 0x4}, {RG_CHR1, 0x40}, {RG_CHR1, 0x400000},
    {RG_CHR2, 0x10}, {RG_CHR1, 0x10000000}, {RG_CHR1, 0x80000}, {RG_CHR1, 0x20000000}, {RG_CHR2, 0x80},
    {RG_CHR1, 0x40000000}, {RG_CHR2, 0x100}, {RG_CHR2, 0x20}, {RG_CHR2, 0x40}, {RG_STG, 0x20000}, {RG_STG, 0x40000},
    {RG_STG, 0x1000000}, {RG_STG, 0x1}, {RG_STG, 0x2}, {RG_STG, 0x400}, {RG_STG, 0x40}, {RG_STG, 0x800}, {RG_STG, 0x80000},
    {RG_STG, 0x4000000}, {RG_STG, 0x10}, {RG_STG, 0x20}, {RG_STG, 0x100}, {RG_STG, 0x4000}, {RG_STG, 0x200},
    {RG_STG, 0x100000}, {RG_STG, 0x10000000}, {RG_STG, 0x4}, {RG_STG, 0x8}, {RG_STG, 0x1000}, {RG_STG, 0x10000},
    {RG_STG, 0x2000}, {RG_STG, 0x200000}, {RG_STG, 0x20000000}, {RG_OPT, 0x4}, {RG_OPT, 0x8}, {RG_OPT, 0x800},
    {RG_OPT, 0x10}, {RG_OPT, 0x80}, {RG_OPT, 0x20}, {RG_OPT, 0x40}, {RG_FIL1, 0x100}, {RG_FIL1, 0x2}, {RG_FIL1, 0x80},
    {RG_FIL1, 0x8}, {RG_FIL1, 0x800}, {RG_FIL1, 0x10}, {RG_FIL1, 0x2000000}, {RG_FIL1, 0x2000}, {RG_FIL1, 0x400},
    {RG_FIL1, 0x1000000}, {RG_FIL1, 0x200}, {RG_FIL1, 0x8000000}, {RG_FIL1, 0x10000}, {RG_FIL1, 0x1000},
    {RG_FIL1, 0x40000}, {RG_FIL1, 0x4000}, {RG_FIL1, 0x4000000}, {RG_FIL1, 0x4}, {RG_FIL1, 0x40}, {RG_FIL1, 0x20},
    {RG_FIL1, 0x200000}, {RG_FIL1, 0x400000}, {RG_FIL1, 0x40000000}, {RG_FIL1, 0x800000}, {RG_FIL1, 0x20000000},
    {RG_FIL1, 0x80000}, {RG_FIL2, 0x1}, {RG_FIL2, 0x2}, {RG_FIL2, 0x4}, {RG_FIL2, 0x8}, {RG_FIL1, 0x80000000},
    {RG_FIL2, 0x80}, {RG_FIL1, 0x10000000}, {RG_FIL2, 0x10}, {RG_FIL2, 0x20}, {RG_FIL2, 0x40}, {RG_FIL2, 0x100},
    {RG_VOZ1, 0x100}, {RG_VOZ1, 0x2}, {RG_VOZ1, 0x80}, {RG_VOZ1, 0x8}, {RG_VOZ1, 0x800}, {RG_VOZ1, 0x10},
    {RG_VOZ1, 0x2000000}, {RG_VOZ1, 0x2000}, {RG_VOZ1, 0x400}, {RG_VOZ1, 0x1000000}, {RG_VOZ1, 0x200},
    {RG_VOZ1, 0x8000000}, {RG_VOZ1, 0x10000}, {RG_VOZ1, 0x1000}, {RG_VOZ1, 0x40000}, {RG_VOZ1, 0x4000},
    {RG_VOZ1, 0x4000000}, {RG_VOZ1, 0x4}, {RG_VOZ1, 0x40}, {RG_VOZ1, 0x20}, {RG_VOZ1, 0x200000}, {RG_VOZ1, 0x400000},
    {RG_VOZ1, 0x40000000}, {RG_VOZ1, 0x800000}, {RG_VOZ1, 0x20000000}, {RG_VOZ1, 0x80000}, {RG_VOZ2, 0x1}, {RG_VOZ2, 0x2},
    {RG_VOZ2, 0x4}, {RG_VOZ2, 0x8}, {RG_VOZ1, 0x80000000}, {RG_VOZ2, 0x80}, {RG_VOZ1, 0x10000000}, {RG_VOZ2, 0x10},
    {RG_VOZ2, 0x20}, {RG_VOZ2, 0x40}, {RG_VOZ2, 0x100}, {RG_OPT, 0x1000}, {RG_OPT, 0x8000}, {RG_OPT, 0x10000},
    {RG_OPT, 0x20000}, {RG_OPT, 0x40000}
};

static u32 rg_check(u32 f, u32 m) {
    switch (f) {
    case RG_OPT: return get_options_unlocked(m);
    case RG_CHR1: return (u32)get_chr_unlocked_1(m);
    case RG_CHR2: return (u32)get_chr_unlocked_2(m);
    case RG_STG: return get_stg_unlocked(m);
    case RG_FIL1: return get_chr_file_1(m);
    case RG_FIL2: return get_chr_file_2(m);
    case RG_VOZ1: return get_voice_samples_1(m);
    default: return get_voice_samples_2(m);
    }
}

/* una cifra de la ficha: fn_800DD6C4 con el valor val en la fila y0 + dy */
static void rg_num(u8* c, u32 id, s32 x0, s32 y, s32 val) {
    fn_800DD6C4((s32)id, (s32)D6_W(c, 0x8), x0 + 0x137, y, 0xE, 0x14, 0x64, 0x64, D6_W(c, 0xC0), val, 4, 0);
}

void fn_800D7380(void* cp, f32 sx, f32 sy, f32 rot) {
    u8* c = (u8*)cp;
    u32 id, s;
    s32 x0, y0, n, i;
    u32 page;

    (void)sx;
    (void)sy;
    if ((s32)D6_W(c, 0x4) == -1) return;
    id = D6_W(c, 0x4) >> 24;
    page = (D6_W(c, 0xEC) != 0) ? 0x101 : 0;
    x0 = PPC_FCTIWZ(PPC_FSUBS(D6_F(c, 0x3C), lbl_80279D10.v));
    y0 = PPC_FCTIWZ(PPC_FSUBS(D6_F(c, 0x40), lbl_80279D14.v));
    fn_800D9BD8(id, D6_W(c, 0x8), PPC_FCTIWZ(D6_F(c, 0x3C)), PPC_FCTIWZ(D6_F(c, 0x40)), D6_W(c, 0xC0), 0x118, 0x168,
                0x20000 | page);
    fn_800D9AB0(id, D6_W(c, 0x8), PPC_FCTIWZ(D6_F(c, 0x3C)), PPC_FCTIWZ(D6_F(c, 0x40)), 0xFFFFFF7Fu, 0xF6, 0xF6, 0x30000,
                rot);
    fn_800D9BD8(id, D6_W(c, 0x8), PPC_FCTIWZ(D6_F(c, 0x3C)), PPC_FCTIWZ(D6_F(c, 0x40)), D6_W(c, 0xC0), 0x118, 0x168,
                0x50000 | page);
    if (page == 0) {
        fn_800DD000((s32)id, (s32)D6_W(c, 0x8), x0 + 0x153, y0 + 0x7D, 0xE, 0x14, D6_W(c, 0xC0),
                    (s32)(DP(gu32, GADDR(lbl_80224B58) + 0x1608)->v / 60u), 4, 0x1000);
        fn_800D9BD8(id, D6_W(c, 0x8), (s16)(x0 + 0x137), (s16)(y0 + 0x7D), D6_W(c, 0xC0), 0xE, 0x14, 0x40A0A);
        fn_800D9BD8(id, D6_W(c, 0x8), (s16)(x0 + 0x10D), (s16)(y0 + 0x7D), D6_W(c, 0xC0), 0xE, 0x14, 0x40A0A);
        rg_num(c, id, x0, y0 + 0xAA, (s32)DP(gu32, GADDR(lbl_80224B58) + 0x160C)->v);
        s = 0;
        for (i = 1; i < 0x2A; i++) s += DP(gu16, GADDR(lbl_80224B58) + 0x1398 + 0xE * i)->v;
        rg_num(c, id, x0, y0 + 0xD8, (s32)s);
        rg_num(c, id, x0, y0 + 0x106, (s32)DP(gu32, GADDR(lbl_802231E8) + 0x174)->v);
        n = 0;
        for (i = 0; i < 0x168; i++) {
            if (fn_8000AAB8(i) != 0) n++;
        }
        rg_num(c, id, x0, y0 + 0x134, PPC_FCTIWZ(PPC_FMULS(lbl_80279D18.v, PPC_FDIVS((f32)n, lbl_80279D1C.v))));
        n = 0;
        if (fn_8000B0A8(0x400) != 0) n = 1;
        if (fn_8000B0A8(0x800) != 0) n++;
        if (fn_8000B0A8(0x1000) != 0) n++;
        if (fn_8000B0A8(0x2000) != 0) n++;
        rg_num(c, id, x0, y0 + 0x162, PPC_FCTIWZ(PPC_FMULS(lbl_80279D18.v, PPC_FMULS((f32)n, lbl_80279D20.v))));
        n = 0;
        for (i = 0; i < 132; i++) {
            if (rg_check(rg_tab[i].f, rg_tab[i].m) != 0) n++;
        }
        rg_num(c, id, x0, y0 + 0x190, PPC_FCTIWZ(PPC_FMULS(lbl_80279D18.v, PPC_FDIVS((f32)n, lbl_80279D24.v))));
    } else {
        u32 a, b;

        fn_800DD000((s32)id, (s32)D6_W(c, 0x8), x0 + 0x153, y0 + 0x7D, 0xE, 0x14, D6_W(c, 0xC0),
                    (s32)DP(gu32, GADDR(lbl_802231E8) + 0x178)->v, 4, 0x100);
        fn_800D9BD8(id, D6_W(c, 0x8), (s16)(x0 + 0x137), (s16)(y0 + 0x7D), D6_W(c, 0xC0), 0x10, 0x14, 0x40A0A);
        rg_num(c, id, x0, y0 + 0xAA, (s32)DP(gu32, GADDR(lbl_802231E8) + 0x16C)->v);
        rg_num(c, id, x0, y0 + 0xD8, (s32)DP(gu32, GADDR(lbl_802231E8) + 0x17C)->v);
        rg_num(c, id, x0, y0 + 0x106, (s32)DP(gu32, GADDR(lbl_802231E8) + 0x180)->v);
        rg_num(c, id, x0, y0 + 0x134, (s32)DP(gu32, GADDR(lbl_802231E8) + 0x188)->v);
        rg_num(c, id, x0, y0 + 0x162, (s32)DP(gu32, GADDR(lbl_802231E8) + 0x18C)->v);
        a = DP(gu32, GADDR(lbl_802231E8) + 0x180)->v;
        b = DP(gu32, GADDR(lbl_802231E8) + 0x184)->v;
        n = 0;
        if (a + b != 0) n = PPC_FCTIWZ(PPC_FMULS(lbl_80279D18.v, PPC_FDIVS((f32)b, (f32)(a + b))));
        rg_num(c, id, x0, y0 + 0x190, n);
    }
}
#undef D6_W
#undef D6_F
#endif
