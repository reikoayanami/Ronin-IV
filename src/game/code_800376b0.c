/* RKO (03/10/26 14:38) — T5.51: game/code_800376b0.c (0x800376B0-0x8003A350, G4NJDA; trozo sin nombre en el hueco entre seq_game.c y battle.c; decomp propio desde el asm de GNT4): lógica de combate por frame (game_display_touch_update, check_chrs_touching y vecinas, 18 funciones). SG4JDA cambia constantes sin documentar en fn_8003779C (inventory.csv: 0x708→0xE10…) → MatchingFor(G4NJDA); en el port, if (SCON4()) donde toque. En el DOL, su asm original; en el port, C de lo que se alcanza. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void GLIB_DPrintf();
void MATH_vec_zx_atan2();
void PSMTXConcat();
void PSMTXRotRad();
void PSVECMag();
void counter_hit_check();
void damage_stuff();
void fn_8001E990();
void fn_8002A0F4();
void fn_8002B498();
void fn_8002B6D8();
void fn_8003C6E4();
void fn_8003C7DC();
void fn_8003CA2C();
void fn_8003CB3C();
void fn_8003D548();
void fn_8003D6CC();
void fn_8003DA84();
void fn_8003FF30();
void fn_8004189C();
void fn_80041B18();
void fn_8004E8F0();
void fn_80052C00();
void fn_80059284();
void fn_80062090();
void fn_800651D8();
void fn_80065500();
void fn_80067444();
void fn_8006764C();
void fn_800676DC();
void fn_80067B10();
void fn_80067C50();
void fn_8006B114();
void fn_8006B5AC();
void fn_8007BAB4();
void fn_8007BCD8();
void fn_8007BD98();
void fn_80087FF4();
void fn_8008808C();
void fn_800880B8();
void fn_800883BC();
void fn_800D0E68();
void fn_8010D7BC();
void fn_801130D0();
extern u8 jumptable_802085EC[];
extern u8 jumptable_80208644[];
extern u8 jumptable_80208694[];
extern u8 lbl_801FE750[];
extern u8 lbl_802233A8[];
extern u8 lbl_8022342C[];
extern u8 lbl_802261C8[];
extern u8 lbl_802261D8[];
extern u8 lbl_80228F28[];
extern const gf32 lbl_80278738;
extern const gf32 lbl_8027873C;
extern const gf32 lbl_80278740;
extern const gf32 lbl_80278744;
extern const gf32 lbl_80278748;
extern const gf32 lbl_8027874C;
extern const gf64 lbl_80278750;
extern const gf64 lbl_80278758;
extern const gf32 lbl_80278760;
extern const gf32 lbl_80278764;
extern const gf64 lbl_80278768;
extern const gf32 lbl_80278770;
extern const gf64 lbl_80278778;
extern const gf32 lbl_80278780;
extern const gf32 lbl_80278784;
extern const gf32 lbl_80278788;
extern const gf64 lbl_80278790;
extern const gf32 lbl_80278798;
extern const gf32 lbl_8027879C;
extern const gf32 lbl_802787A0;
extern const gf32 lbl_802787A4;
extern const gf32 lbl_802787A8;
extern const gf32 lbl_802787AC;
extern const gf32 lbl_802787B0;
extern const gf32 lbl_802787B4;
extern const gf32 lbl_802787B8;
extern const gf32 lbl_802787BC;
extern const gf32 lbl_802787C0;
extern const gf64 lbl_802787C8;
extern const gf32 lbl_802787D0;
void sound_queue_add();
void fn_800376B0();
void fn_8003779C();
void game_display_touch_update();
void fn_8003807C();
void fn_800380BC();
void fn_80038828();
void fn_80038988();
void fn_80038A10();
void fn_80039048();
void check_chrs_touching();
void fn_800398C4();
void fn_8003995C();
void fn_80039A7C();
void fn_8003A0CC();
void fn_8003A0D0();
void fn_8003A138();
void fn_8003A1B4();
void fn_8003A1DC();

asm void fn_800376B0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r5, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    stw r5, 0x4(r3)
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    stw r5, 0x8(r30)
    stw r5, 0x10(r30)
    lwz r0, 0x84(r3)
    stw r0, 0x1c(r30)
    stw r5, 0x20(r30)
    stw r5, 0x2c(r30)
    lwz r0, 0x14(r3)
    cmpwi r0, 0xe
    bge lbl_80037718
    cmpwi r0, 0x4
    beq lbl_8003772C
    blt lbl_80037750
    cmpwi r0, 0xb
    bge lbl_8003772C
    b lbl_80037750
lbl_80037718:
    cmpwi r0, 0x1c
    bge lbl_80037750
    cmpwi r0, 0x1a
    bge lbl_8003772C
    b lbl_80037750
lbl_8003772C:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0xc0(r3)
    stw r0, 0x20(r30)
    lwz r0, 0x20(r30)
    cmpwi r0, 0x0
    bge lbl_80037750
    li r0, 0x3
    stw r0, 0x2c(r30)
lbl_80037750:
    mr r3, r30
    mr r4, r31
    bl fn_8003779C
    li r0, 0x0
    lis r3, lbl_802261D8@ha
    stw r0, 0x3c(r30)
    addi r5, r3, lbl_802261D8@l
    mr r3, r30
    mr r4, r31
    stw r0, 0x40(r30)
    lwz r0, 0xb8(r5)
    stw r0, 0x30(r30)
    bl fn_8003FF30
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8003779C() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r5, lbl_802261D8@ha
    stw r0, 0x34(r1)
    stmw r25, 0x14(r1)
    addi r31, r5, lbl_802261D8@l
    mr r25, r3
    mr r26, r4
    lwz r0, 0x14(r31)
    cmplwi r0, 0x1b
    bgt lbl_800377EC
    lis r3, jumptable_80208694@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80208694@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r4, 0x20(r25)
    li r3, 0x0
    bl fn_80059284
lbl_800377EC:
    lwz r0, 0x14(r31)
    cmpwi r0, 0xe
    bge lbl_80037810
    cmpwi r0, 0x4
    beq lbl_80037824
    blt lbl_800378F4
    cmpwi r0, 0xc
    bge lbl_80037824
    b lbl_800378F4
lbl_80037810:
    cmpwi r0, 0x1c
    bge lbl_800378F4
    cmpwi r0, 0x1a
    bge lbl_80037824
    b lbl_800378F4
lbl_80037824:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x49c(r3)
    lwz r4, 0x2220(r3)
    stw r0, 0x28(r4)
    lwz r0, 0x1e0(r3)
    lwz r4, 0x2224(r3)
    stw r0, 0x28(r4)
    lwz r0, 0x1e0(r3)
    lwz r4, 0x2220(r3)
    stw r0, 0x2c(r4)
    lwz r0, 0x49c(r3)
    lwz r4, 0x2224(r3)
    stw r0, 0x2c(r4)
    lwz r0, 0x20(r25)
    cmpwi r0, 0x0
    beq lbl_800378D4
    lwz r4, 0xbc(r3)
    clrlwi r0, r4, 30
    cmpwi r0, 0x3
    bne lbl_8003789C
    lwz r4, 0x2220(r3)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 6, 4
    stw r0, 0x0(r4)
    lwz r3, 0x2224(r3)
    lwz r0, 0x0(r3)
    rlwinm r0, r0, 0, 6, 4
    stw r0, 0x0(r3)
    b lbl_800378F4
lbl_8003789C:
    clrlwi. r0, r4, 31
    beq lbl_800378B4
    lwz r4, 0x2220(r3)
    lwz r0, 0x0(r4)
    oris r0, r0, 0x400
    stw r0, 0x0(r4)
lbl_800378B4:
    lwz r0, 0xbc(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_800378F4
    lwz r3, 0x2224(r3)
    lwz r0, 0x0(r3)
    oris r0, r0, 0x400
    stw r0, 0x0(r3)
    b lbl_800378F4
lbl_800378D4:
    lwz r4, 0x2220(r3)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 6, 4
    stw r0, 0x0(r4)
    lwz r3, 0x2224(r3)
    lwz r0, 0x0(r3)
    rlwinm r0, r0, 0, 6, 4
    stw r0, 0x0(r3)
lbl_800378F4:
    lwz r0, 0x14(r31)
    lwz r3, 0x0(r25)
    cmpwi r0, 0x8
    rlwinm r4, r3, 0, 9, 9
    bge lbl_80037920
    cmpwi r0, 0x6
    bge lbl_80037914
    b lbl_80037920
lbl_80037914:
    rlwinm r0, r3, 0, 8, 9
    stw r0, 0x0(r25)
    b lbl_80037928
lbl_80037920:
    li r0, 0x0
    stw r0, 0x0(r25)
lbl_80037928:
    li r0, 0x0
    cmpwi r26, 0x0
    stw r0, 0x10(r25)
    beq lbl_80037940
    cmpwi r4, 0x0
    beq lbl_8003794C
lbl_80037940:
    lwz r0, 0x0(r25)
    oris r0, r0, 0x40
    stw r0, 0x0(r25)
lbl_8003794C:
    lwz r0, 0x14(r31)
    cmpwi r0, 0xc
    bge lbl_80037970
    cmpwi r0, 0x3
    beq lbl_80037994
    blt lbl_800379BC
    cmpwi r0, 0xa
    bge lbl_80037984
    b lbl_800379BC
lbl_80037970:
    cmpwi r0, 0x1a
    bge lbl_800379BC
    cmpwi r0, 0x17
    bge lbl_80037994
    b lbl_800379BC
lbl_80037984:
    lwz r0, 0x0(r25)
    oris r0, r0, 0x4
    stw r0, 0x0(r25)
    b lbl_80037AEC
lbl_80037994:
    lwz r0, 0x0(r25)
    ori r0, r0, 0x10
    stw r0, 0x0(r25)
    lwz r0, 0x0(r25)
    ori r0, r0, 0x20
    stw r0, 0x0(r25)
    lwz r0, 0x0(r25)
    oris r0, r0, 0x8
    stw r0, 0x0(r25)
    b lbl_80037AEC
lbl_800379BC:
    lis r3, lbl_802261D8@ha
    addi r6, r3, lbl_802261D8@l
    lha r3, 0x152(r6)
    lha r0, 0x40e(r6)
    subfic r5, r3, 0x2
    lha r3, 0x6ca(r6)
    subfic r4, r0, 0x2
    lha r0, 0x986(r6)
    subfic r3, r3, 0x2
    cntlzw r5, r5
    subfic r0, r0, 0x2
    cntlzw r4, r4
    cntlzw r3, r3
    srwi. r30, r5, 5
    cntlzw r0, r0
    srwi r29, r4, 5
    srwi r28, r3, 5
    srwi r27, r0, 5
    beq lbl_80037A14
    lwz r0, 0x0(r25)
    ori r0, r0, 0x10
    stw r0, 0x0(r25)
lbl_80037A14:
    cmpwi r29, 0x0
    beq lbl_80037A28
    lwz r0, 0x0(r25)
    ori r0, r0, 0x20
    stw r0, 0x0(r25)
lbl_80037A28:
    cmpwi r28, 0x0
    beq lbl_80037A3C
    lwz r0, 0x0(r25)
    ori r0, r0, 0x40
    stw r0, 0x0(r25)
lbl_80037A3C:
    cmpwi r27, 0x0
    beq lbl_80037A50
    lwz r0, 0x0(r25)
    ori r0, r0, 0x80
    stw r0, 0x0(r25)
lbl_80037A50:
    cmpwi r30, 0x0
    beq lbl_80037A6C
    cmpwi r29, 0x0
    bne lbl_80037A6C
    lwz r0, 0x0(r25)
    ori r0, r0, 0x8000
    stw r0, 0x0(r25)
lbl_80037A6C:
    cmpwi r30, 0x0
    bne lbl_80037A88
    cmpwi r29, 0x0
    beq lbl_80037A88
    lwz r0, 0x0(r25)
    oris r0, r0, 0x1
    stw r0, 0x0(r25)
lbl_80037A88:
    cmpwi r30, 0x0
    bne lbl_80037AB4
    cmpwi r29, 0x0
    bne lbl_80037AB4
    cmpwi r28, 0x0
    bne lbl_80037AB4
    cmpwi r27, 0x0
    bne lbl_80037AB4
    lwz r0, 0x0(r25)
    oris r0, r0, 0x4
    stw r0, 0x0(r25)
lbl_80037AB4:
    lwz r0, 0x14(r31)
    cmpwi r0, 0x14
    bne lbl_80037ACC
    lwz r0, 0x0(r25)
    oris r0, r0, 0x2
    stw r0, 0x0(r25)
lbl_80037ACC:
    add r0, r29, r28
    add r0, r0, r27
    add r0, r30, r0
    cmpwi r0, 0x1
    ble lbl_80037AEC
    lwz r0, 0x0(r25)
    oris r0, r0, 0x2
    stw r0, 0x0(r25)
lbl_80037AEC:
    li r3, 0x0
    bl fn_80052C00
    lis r4, lbl_802261D8@ha
    lwz r5, 0x20(r25)
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0xa4(r4)
    addi r4, r5, 0x1
    mullw r3, r0, r3
    subi r0, r3, 0x1
    cmpw r4, r0
    blt lbl_80037B24
    lwz r0, 0x0(r25)
    oris r0, r0, 0x10
    stw r0, 0x0(r25)
lbl_80037B24:
    lwz r0, 0x20(r25)
    cmpwi r0, 0x0
    bge lbl_80037B3C
    lwz r0, 0x0(r25)
    oris r0, r0, 0x20
    stw r0, 0x0(r25)
lbl_80037B3C:
    cmpwi r30, 0x0
    beq lbl_80037B58
    lis r3, lbl_802261D8@ha
    li r4, 0x0
    addi r3, r3, lbl_802261D8@l
    addi r3, r3, 0x14c
    bl fn_8004E8F0
lbl_80037B58:
    cmpwi r29, 0x0
    beq lbl_80037B74
    lis r3, lbl_802261D8@ha
    li r4, 0x0
    addi r3, r3, lbl_802261D8@l
    addi r3, r3, 0x408
    bl fn_8004E8F0
lbl_80037B74:
    cmpwi r28, 0x0
    beq lbl_80037B90
    lis r3, lbl_802261D8@ha
    li r4, 0x0
    addi r3, r3, lbl_802261D8@l
    addi r3, r3, 0x6c4
    bl fn_8004E8F0
lbl_80037B90:
    cmpwi r27, 0x0
    beq lbl_80037BAC
    lis r3, lbl_802261D8@ha
    li r4, 0x0
    addi r3, r3, lbl_802261D8@l
    addi r3, r3, 0x980
    bl fn_8004E8F0
lbl_80037BAC:
    lwz r0, 0x0(r25)
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    oris r0, r0, 0x1e00
    stw r0, 0x0(r25)
    lwz r0, 0xac(r3)
    cmpwi r0, 0x3
    beq lbl_80037C1C
    bge lbl_80037BE8
    cmpwi r0, 0x1
    beq lbl_80037C04
    bge lbl_80037C10
    cmpwi r0, 0x0
    bge lbl_80037BF8
    b lbl_80037C3C
lbl_80037BE8:
    cmpwi r0, 0x5
    beq lbl_80037C34
    bge lbl_80037C3C
    b lbl_80037C28
lbl_80037BF8:
    li r0, 0x708
    stw r0, 0x14(r25)
    b lbl_80037C3C
lbl_80037C04:
    li r0, 0xe10
    stw r0, 0x14(r25)
    b lbl_80037C3C
lbl_80037C10:
    li r0, 0x1518
    stw r0, 0x14(r25)
    b lbl_80037C3C
lbl_80037C1C:
    li r0, -0x1
    stw r0, 0x14(r25)
    b lbl_80037C3C
lbl_80037C28:
    li r0, 0x3c
    stw r0, 0x14(r25)
    b lbl_80037C3C
lbl_80037C34:
    li r0, 0x2a30
    stw r0, 0x14(r25)
lbl_80037C3C:
    lwz r3, 0x14(r31)
    subi r0, r3, 0x8
    cmplwi r0, 0x13
    bgt lbl_80037CC8
    lis r3, jumptable_80208644@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80208644@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r0, 0xe10
    stw r0, 0x14(r25)
    b lbl_80037CC8
    li r0, 0x2a30
    stw r0, 0x14(r25)
    b lbl_80037CC8
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x84(r3)
    cmplwi r0, 0x15
    bgt lbl_80037CC0
    lis r3, jumptable_802085EC@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_802085EC@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r0, -0x1
    stw r0, 0x14(r25)
    b lbl_80037CC8
    li r0, 0x2a30
    stw r0, 0x14(r25)
    b lbl_80037CC8
lbl_80037CC0:
    li r0, 0xe10
    stw r0, 0x14(r25)
lbl_80037CC8:
    li r0, 0x0
    stw r0, 0x18(r25)
    lwz r0, 0x14(r31)
    cmpwi r0, 0x6
    beq lbl_80037CF4
    cmpwi r0, 0x7
    beq lbl_80037CF4
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x98(r3)
    stw r0, 0x24(r25)
lbl_80037CF4:
    lis r3, lbl_802261D8@ha
    li r0, 0x0
    addi r5, r3, lbl_802261D8@l
    li r3, 0x0
    lwz r4, 0xb4(r5)
    stw r4, 0x28(r25)
    lwz r4, 0x221c(r5)
    stw r0, 0x38(r4)
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void game_display_touch_update() {
    nofralloc
    stwu r1, -0xe0(r1)
    mflr r0
    stw r0, 0xe4(r1)
    stfd f31, 0xd0(r1)
    psq_st f31, 0xd8(r1), 0, 0
    stw r31, 0xcc(r1)
    stw r30, 0xc8(r1)
    stw r29, 0xc4(r1)
    mr r30, r3
    li r31, 0x0
    lwz r0, 0x4(r3)
    cmpwi r0, 0x0
    bne lbl_80037D68
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lha r31, 0x1c(r3)
lbl_80037D68:
    cmpwi r0, 0x1
    bne lbl_80037D7C
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lha r31, 0x1e(r3)
lbl_80037D7C:
    cmpwi r0, 0x2
    bne lbl_80037D90
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lha r31, 0x20(r3)
lbl_80037D90:
    cmpwi r0, 0x3
    bne lbl_80037DA4
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lha r31, 0x22(r3)
lbl_80037DA4:
    cmpwi r0, 0x0
    bne lbl_80037E38
    lis r3, lbl_802233A8@ha
    addi r29, r3, lbl_802233A8@l
    lha r0, 0x30(r29)
    clrlwi. r0, r0, 31
    beq lbl_80037DE0
    lis r3, lbl_80228F28@ha
    lis r4, 0x4081
    addi r6, r3, lbl_80228F28@l
    li r3, 0x2
    subi r5, r4, 0x7f38
    li r4, 0x0
    addi r6, r6, 0x18
    bl fn_8006764C
lbl_80037DE0:
    lha r0, 0x30(r29)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_80037E0C
    lis r3, lbl_80228F28@ha
    lis r4, 0x8080
    addi r6, r3, lbl_80228F28@l
    li r3, 0x1000
    addi r5, r4, 0x40c8
    li r4, 0x0
    addi r6, r6, 0x18
    bl fn_8006764C
lbl_80037E0C:
    lha r0, 0x30(r29)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80037E38
    lis r3, lbl_80228F28@ha
    lis r4, 0x8081
    addi r6, r3, lbl_80228F28@l
    li r3, 0x4
    subi r5, r4, 0x7f38
    li r4, 0x0
    addi r6, r6, 0x18
    bl fn_8006764C
lbl_80037E38:
    cmpwi r31, 0x0
    beq lbl_80038058
    clrlwi. r0, r31, 31
    beq lbl_80038028
    lwz r4, 0x40(r30)
    mr r3, r30
    bl fn_8003D548
    cmpwi r3, 0x0
    beq lbl_80037E6C
    lis r4, 0xff40
    lwz r3, 0x168(r30)
    addi r4, r4, 0x40c8
    bl fn_800676DC
lbl_80037E6C:
    lwz r3, 0x110(r30)
    addi r4, r1, 0x68
    lwz r3, 0x3c(r3)
    lwz r3, 0xa8(r3)
    addi r3, r3, 0x44
    bl fn_8008808C
    lis r3, 0xff00
    lfs f1, lbl_80278738(r2)
    lfs f2, lbl_8027873C(r2)
    addi r4, r1, 0x68
    addi r5, r3, 0xc8
    li r3, 0x0
    bl fn_8007BCD8
    lwz r5, 0x1b0(r30)
    lis r0, 0x4330
    lwz r4, 0x2b8(r30)
    li r3, 0x2
    stw r0, 0x98(r1)
    add r0, r5, r4
    lfd f2, lbl_80278768(r2)
    xoris r0, r0, 0x8000
    lfs f0, lbl_80278740(r2)
    stw r0, 0x9c(r1)
    lfd f1, 0x98(r1)
    fsubs f1, f1, f2
    fdivs f1, f1, f0
    fneg f1, f1
    bl fn_80087FF4
    lfs f0, lbl_80278744(r2)
    addi r3, r1, 0x38
    li r4, 0x79
    fmuls f1, f0, f1
    bl PSMTXRotRad
    lwz r4, 0x2c0(r30)
    lis r0, 0x4330
    stw r0, 0xa0(r1)
    li r3, 0x2
    subfic r0, r4, 0x4000
    lfd f2, lbl_80278768(r2)
    xoris r0, r0, 0x8000
    lfs f0, lbl_80278740(r2)
    stw r0, 0xa4(r1)
    lfd f1, 0xa0(r1)
    fsubs f1, f1, f2
    fdivs f1, f1, f0
    bl fn_80087FF4
    lfs f0, lbl_80278744(r2)
    addi r3, r1, 0x8
    li r4, 0x78
    fmuls f1, f0, f1
    bl PSMTXRotRad
    addi r4, r1, 0x8
    addi r3, r1, 0x38
    mr r5, r4
    bl PSMTXConcat
    addi r3, r1, 0x68
    addi r4, r1, 0x38
    bl fn_800880B8
    addi r3, r1, 0x68
    addi r4, r1, 0x8
    bl fn_800880B8
    lis r3, 0xff
    lfs f1, lbl_80278748(r2)
    lfs f2, lbl_8027874C(r2)
    addi r4, r1, 0x38
    addi r5, r3, 0xc8
    li r3, 0x0
    bl fn_8007BD98
    lwz r4, 0x2c8(r30)
    lis r6, 0x4330
    lwz r0, 0x2bc(r30)
    lis r3, 0xff
    xoris r4, r4, 0x8000
    stw r6, 0xa8(r1)
    xoris r0, r0, 0x8000
    lfd f4, lbl_80278768(r2)
    stw r4, 0xac(r1)
    addi r4, r1, 0x8
    lfd f5, lbl_80278758(r2)
    addi r5, r3, 0xc8
    lfd f0, 0xa8(r1)
    li r3, 0x0
    stw r0, 0xb4(r1)
    fsubs f3, f0, f4
    lfd f1, lbl_80278750(r2)
    stw r6, 0xb0(r1)
    lfs f2, lbl_8027873C(r2)
    lfd f0, 0xb0(r1)
    fmadd f31, f5, f3, f1
    fsubs f0, f0, f4
    frsp f31, f31
    fmadd f1, f5, f0, f1
    frsp f1, f1
    bl fn_8007BCD8
    fmr f1, f31
    lis r3, 0x1
    lfs f2, lbl_80278760(r2)
    addi r4, r1, 0x8
    subi r5, r3, 0x38
    li r3, 0x0
    bl fn_8007BCD8
    lis r5, 0x4040
    lis r3, 0x8081
    lfs f1, lbl_80278764(r2)
    addi r4, r1, 0x68
    addi r5, r5, 0x40c8
    subi r6, r3, 0x7f38
    li r3, 0x0
    bl fn_8007BAB4
    mr r3, r30
    bl fn_8010D7BC
lbl_80038028:
    rlwinm. r0, r31, 0, 30, 30
    beq lbl_80038040
    lis r4, 0x4041
    lwz r3, 0x16c(r30)
    subi r4, r4, 0x38
    bl fn_800676DC
lbl_80038040:
    rlwinm. r0, r31, 0, 29, 29
    beq lbl_80038058
    lis r4, 0x40ff
    lwz r3, 0x170(r30)
    addi r4, r4, 0x40c8
    bl fn_800676DC
lbl_80038058:
    psq_l f31, 0xd8(r1), 0, 0
    lwz r0, 0xe4(r1)
    lfd f31, 0xd0(r1)
    lwz r31, 0xcc(r1)
    lwz r30, 0xc8(r1)
    lwz r29, 0xc4(r1)
    mtlr r0
    addi r1, r1, 0xe0
    blr
}

asm void fn_8003807C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r7, r3
    lis r3, lbl_801FE750@ha
    stw r0, 0x14(r1)
    addi r3, r3, lbl_801FE750@l
    lwz r4, 0x15c(r7)
    lwz r5, 0x160(r7)
    lha r6, 0x164(r7)
    lha r7, 0x166(r7)
    crclr 6
    bl GLIB_DPrintf
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800380BC() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    lis r3, lbl_802261C8@ha
    stw r0, 0x64(r1)
    stmw r21, 0x34(r1)
    addi r26, r3, lbl_802261C8@l
    lwz r3, 0x0(r26)
    lwz r5, 0xc(r3)
    b lbl_80038104
lbl_800380E0:
    lwz r3, 0x0(r5)
    lwz r0, 0x12c(r3)
    rlwinm r0, r0, 0, 8, 6
    stw r0, 0x12c(r3)
    lwz r3, 0x0(r5)
    lwz r0, 0x148(r3)
    clrrwi r0, r0, 3
    stw r0, 0x148(r3)
    lwz r5, 0xc(r5)
lbl_80038104:
    cmplwi r5, 0x0
    bne lbl_800380E0
    addi r4, r26, 0x4
    lwz r3, 0x4(r26)
    lwz r5, 0xc(r3)
    b lbl_80038140
lbl_8003811C:
    lwz r3, 0x0(r5)
    lwz r0, 0x12c(r3)
    rlwinm r0, r0, 0, 8, 6
    stw r0, 0x12c(r3)
    lwz r3, 0x0(r5)
    lwz r0, 0x148(r3)
    clrrwi r0, r0, 3
    stw r0, 0x148(r3)
    lwz r5, 0xc(r5)
lbl_80038140:
    cmplwi r5, 0x0
    bne lbl_8003811C
    lwzu r3, 0x4(r4)
    lwz r5, 0xc(r3)
    b lbl_80038178
lbl_80038154:
    lwz r3, 0x0(r5)
    lwz r0, 0x12c(r3)
    rlwinm r0, r0, 0, 8, 6
    stw r0, 0x12c(r3)
    lwz r3, 0x0(r5)
    lwz r0, 0x148(r3)
    clrrwi r0, r0, 3
    stw r0, 0x148(r3)
    lwz r5, 0xc(r5)
lbl_80038178:
    cmplwi r5, 0x0
    bne lbl_80038154
    lwz r3, 0x4(r4)
    lwz r5, 0xc(r3)
    b lbl_800381B0
lbl_8003818C:
    lwz r3, 0x0(r5)
    lwz r0, 0x12c(r3)
    rlwinm r0, r0, 0, 8, 6
    stw r0, 0x12c(r3)
    lwz r3, 0x0(r5)
    lwz r0, 0x148(r3)
    clrrwi r0, r0, 3
    stw r0, 0x148(r3)
    lwz r5, 0xc(r5)
lbl_800381B0:
    cmplwi r5, 0x0
    bne lbl_8003818C
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x221c(r3)
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x0
    beq lbl_80038814
    li r25, 0x0
    mr r31, r25
lbl_800381D8:
    lwz r3, 0x0(r26)
    lwz r24, 0xc(r3)
    bl fn_8002B498
    mr r28, r3
    b lbl_800387F8
lbl_800381EC:
    cmpwi r28, 0x0
    beq lbl_80038218
    lwz r3, 0x0(r24)
    lwz r0, 0x868(r3)
    cmpwi r0, 0x0
    bne lbl_80038210
    lwz r0, 0x150(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80038218
lbl_80038210:
    lwz r24, 0xc(r24)
    b lbl_800387F8
lbl_80038218:
    lis r3, lbl_802261C8@ha
    mr r22, r25
    addi r0, r3, lbl_802261C8@l
    add r27, r0, r31
    b lbl_800387E4
lbl_8003822C:
    cmpw r25, r22
    beq lbl_800387DC
    lwz r3, 0x0(r27)
    lwz r21, 0xc(r3)
    b lbl_800387D4
lbl_80038240:
    lwz r4, 0x0(r21)
    lwz r0, 0x150(r4)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80038258
    lwz r21, 0xc(r21)
    b lbl_800387D4
lbl_80038258:
    lfs f0, lbl_80278770(r2)
    addi r5, r1, 0x14
    stfs f0, 0x14(r1)
    stfs f0, 0x18(r1)
    stfs f0, 0x1c(r1)
    stfs f0, 0x8(r1)
    stfs f0, 0xc(r1)
    stfs f0, 0x10(r1)
    lwz r3, 0x0(r24)
    bl fn_80038A10
    mr r29, r3
    lwz r3, 0x0(r21)
    lwz r4, 0x0(r24)
    addi r5, r1, 0x8
    bl fn_80038A10
    cmpwi r29, 0x0
    mr r30, r3
    bne lbl_800382B0
    cmpwi r30, 0x0
    bne lbl_800382B0
    lwz r21, 0xc(r21)
    b lbl_800387D4
lbl_800382B0:
    lwz r3, 0x0(r24)
    li r6, 0x0
    lwz r5, 0x128(r3)
    rlwinm. r0, r5, 0, 1, 1
    beq lbl_800382FC
    lwz r4, 0x0(r21)
    lwz r0, 0x128(r4)
    rlwinm. r0, r0, 0, 11, 11
    beq lbl_800382FC
    lwz r0, 0x954(r3)
    cmplwi r0, 0x0
    beq lbl_800382FC
    cmplw r0, r4
    bne lbl_80038338
    lwz r0, 0x958(r4)
    cmplw r3, r0
    bne lbl_80038338
    li r6, 0x1
    b lbl_80038338
lbl_800382FC:
    lwz r4, 0x0(r21)
    lwz r0, 0x128(r4)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_80038338
    rlwinm. r0, r5, 0, 11, 11
    beq lbl_80038338
    lwz r0, 0x954(r4)
    cmplwi r0, 0x0
    beq lbl_80038338
    cmplw r0, r3
    bne lbl_80038338
    lwz r0, 0x958(r3)
    cmplw r4, r0
    bne lbl_80038338
    li r6, 0x1
lbl_80038338:
    cmpwi r6, 0x0
    beq lbl_800383C8
    lfs f1, 0x14(r1)
    addi r4, r1, 0x14
    lfs f0, 0x8(r1)
    lfs f3, 0x18(r1)
    lfs f2, 0xc(r1)
    fadds f4, f1, f0
    lfs f1, 0x1c(r1)
    lfs f0, 0x10(r1)
    fadds f2, f3, f2
    stfs f4, 0x14(r1)
    fadds f0, f1, f0
    stfs f2, 0x18(r1)
    stfs f0, 0x1c(r1)
    lwz r3, 0x0(r24)
    lwz r3, 0x110(r3)
    bl fn_80065500
    lwz r3, 0x0(r24)
    lwz r3, 0x110(r3)
    bl fn_800651D8
    mr r3, r24
    addi r4, r1, 0x14
    bl fn_80038988
    lwz r3, 0x0(r21)
    addi r4, r1, 0x14
    lwz r3, 0x110(r3)
    bl fn_80065500
    lwz r3, 0x0(r21)
    lwz r3, 0x110(r3)
    bl fn_800651D8
    mr r3, r21
    addi r4, r1, 0x14
    bl fn_80038988
    lwz r21, 0xc(r21)
    b lbl_800387D4
lbl_800383C8:
    andis. r0, r5, 0x4010
    bne lbl_80038768
    lwz r4, 0x0(r21)
    lwz r0, 0x128(r4)
    andis. r0, r0, 0x4010
    bne lbl_80038768
    lwz r0, 0x868(r3)
    cmpwi r0, 0x0
    bne lbl_80038768
    lwz r0, 0x868(r4)
    cmpwi r0, 0x0
    bne lbl_80038768
    li r23, 0x0
    li r5, 0x1
    bl fn_80041B18
    lfd f0, lbl_80278778(r2)
    fcmpo cr0, f1, f0
    bge lbl_800384B8
    cmpwi r29, 0x0
    beq lbl_80038464
    lwz r3, 0x0(r24)
    li r23, 0x0
    lwz r0, 0x128(r3)
    rlwinm. r0, r0, 0, 16, 16
    bne lbl_80038438
    lwz r0, 0x12c(r3)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_8003843C
lbl_80038438:
    li r23, 0x1
lbl_8003843C:
    cmpwi r23, 0x0
    beq lbl_80038464
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_80038464
    lwz r3, 0x0(r21)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 15, 15
    beq lbl_80038464
    li r23, 0x0
lbl_80038464:
    cmpwi r30, 0x0
    beq lbl_800384B8
    lwz r3, 0x0(r21)
    li r23, 0x0
    lwz r0, 0x128(r3)
    rlwinm. r0, r0, 0, 16, 16
    bne lbl_8003848C
    lwz r0, 0x12c(r3)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_80038490
lbl_8003848C:
    li r23, 0x1
lbl_80038490:
    cmpwi r23, 0x0
    beq lbl_800384B8
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_800384B8
    lwz r3, 0x0(r24)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 15, 15
    beq lbl_800384B8
    li r23, 0x0
lbl_800384B8:
    cmpwi r23, 0x0
    beq lbl_80038768
    cmpwi r29, 0x0
    bne lbl_800384D8
    lfs f0, lbl_80278770(r2)
    stfs f0, 0x14(r1)
    stfs f0, 0x18(r1)
    stfs f0, 0x1c(r1)
lbl_800384D8:
    cmpwi r30, 0x0
    bne lbl_800384F0
    lfs f0, lbl_80278770(r2)
    stfs f0, 0x8(r1)
    stfs f0, 0xc(r1)
    stfs f0, 0x10(r1)
lbl_800384F0:
    lwz r3, 0x0(r24)
    lwz r0, 0x128(r3)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_8003851C
    lwz r3, 0x110(r3)
    addi r4, r1, 0x14
    bl fn_80065500
    lwz r3, 0x0(r24)
    lwz r3, 0x110(r3)
    bl fn_800651D8
    b lbl_80038628
lbl_8003851C:
    lwz r3, 0x0(r21)
    lwz r3, 0x128(r3)
    rlwinm. r4, r3, 0, 16, 16
    beq lbl_80038568
    rlwinm. r0, r3, 0, 20, 20
    beq lbl_80038568
    rlwinm. r0, r3, 0, 5, 5
    beq lbl_80038568
    lfs f2, 0x8(r1)
    lfs f3, lbl_80278780(r2)
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    b lbl_800385CC
lbl_80038568:
    cmplwi r4, 0x0
    beq lbl_800385A4
    rlwinm. r0, r3, 0, 20, 20
    beq lbl_800385A4
    lfs f2, 0x14(r1)
    lfs f3, lbl_80278784(r2)
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    b lbl_800385CC
lbl_800385A4:
    lfs f2, 0x8(r1)
    lfs f3, lbl_80278788(r2)
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
lbl_800385CC:
    lfs f1, 0x20(r1)
    addi r4, r1, 0x20
    lfs f0, 0x14(r1)
    lfs f3, 0x24(r1)
    lfs f2, 0x18(r1)
    fadds f4, f1, f0
    lfs f1, 0x28(r1)
    lfs f0, 0x1c(r1)
    fadds f2, f3, f2
    stfs f4, 0x20(r1)
    fadds f0, f1, f0
    stfs f2, 0x24(r1)
    stfs f0, 0x28(r1)
    lwz r3, 0x0(r24)
    lwz r3, 0x110(r3)
    bl fn_80065500
    lwz r3, 0x0(r24)
    lwz r3, 0x110(r3)
    bl fn_800651D8
    mr r3, r24
    mr r4, r21
    addi r5, r1, 0x20
    bl fn_80038828
lbl_80038628:
    lwz r3, 0x0(r21)
    lwz r0, 0x128(r3)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_80038654
    lwz r3, 0x110(r3)
    addi r4, r1, 0x8
    bl fn_80065500
    lwz r3, 0x0(r21)
    lwz r3, 0x110(r3)
    bl fn_800651D8
    b lbl_80038760
lbl_80038654:
    lwz r3, 0x0(r24)
    lwz r3, 0x128(r3)
    rlwinm. r4, r3, 0, 16, 16
    beq lbl_800386A0
    rlwinm. r0, r3, 0, 20, 20
    beq lbl_800386A0
    rlwinm. r0, r3, 0, 5, 5
    beq lbl_800386A0
    lfs f2, 0x14(r1)
    lfs f3, lbl_80278780(r2)
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    b lbl_80038704
lbl_800386A0:
    cmplwi r4, 0x0
    beq lbl_800386DC
    rlwinm. r0, r3, 0, 20, 20
    beq lbl_800386DC
    lfs f2, 0x8(r1)
    lfs f3, lbl_80278784(r2)
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    b lbl_80038704
lbl_800386DC:
    lfs f2, 0x14(r1)
    lfs f3, lbl_80278788(r2)
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
lbl_80038704:
    lfs f1, 0x20(r1)
    addi r4, r1, 0x20
    lfs f0, 0x8(r1)
    lfs f3, 0x24(r1)
    lfs f2, 0xc(r1)
    fadds f4, f1, f0
    lfs f1, 0x28(r1)
    lfs f0, 0x10(r1)
    fadds f2, f3, f2
    stfs f4, 0x20(r1)
    fadds f0, f1, f0
    stfs f2, 0x24(r1)
    stfs f0, 0x28(r1)
    lwz r3, 0x0(r21)
    lwz r3, 0x110(r3)
    bl fn_80065500
    lwz r3, 0x0(r21)
    lwz r3, 0x110(r3)
    bl fn_800651D8
    mr r3, r21
    mr r4, r24
    addi r5, r1, 0x20
    bl fn_80038828
lbl_80038760:
    lwz r21, 0xc(r21)
    b lbl_800387D4
lbl_80038768:
    cmpwi r29, 0x0
    beq lbl_8003879C
    mr r3, r24
    mr r4, r21
    addi r5, r1, 0x14
    bl fn_80038828
    lwz r3, 0x0(r24)
    addi r4, r1, 0x14
    lwz r3, 0x110(r3)
    bl fn_80065500
    lwz r3, 0x0(r24)
    lwz r3, 0x110(r3)
    bl fn_800651D8
lbl_8003879C:
    cmpwi r30, 0x0
    beq lbl_800387D0
    mr r3, r21
    mr r4, r24
    addi r5, r1, 0x8
    bl fn_80038828
    lwz r3, 0x0(r21)
    addi r4, r1, 0x8
    lwz r3, 0x110(r3)
    bl fn_80065500
    lwz r3, 0x0(r21)
    lwz r3, 0x110(r3)
    bl fn_800651D8
lbl_800387D0:
    lwz r21, 0xc(r21)
lbl_800387D4:
    cmplwi r21, 0x0
    bne lbl_80038240
lbl_800387DC:
    addi r27, r27, 0x4
    addi r22, r22, 0x1
lbl_800387E4:
    cmpwi r22, 0x4
    blt lbl_8003822C
    cmpwi r28, 0x0
    beq lbl_80038800
    lwz r24, 0xc(r24)
lbl_800387F8:
    cmplwi r24, 0x0
    bne lbl_800381EC
lbl_80038800:
    addi r25, r25, 0x1
    addi r31, r31, 0x4
    cmpwi r25, 0x4
    addi r26, r26, 0x4
    blt lbl_800381D8
lbl_80038814:
    lmw r21, 0x34(r1)
    lwz r0, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_80038828() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r3, 0x0(r3)
    lwz r0, 0x128(r3)
    rlwinm. r6, r0, 0, 1, 1
    beq lbl_800388B8
    lwz r5, 0x954(r3)
    cmplwi r5, 0x0
    beq lbl_800388B8
    lwz r0, 0x0(r4)
    cmplw r5, r0
    beq lbl_80038924
    lwz r0, 0x128(r5)
    rlwinm. r0, r0, 0, 11, 11
    beq lbl_80038924
    lwz r0, 0x958(r5)
    cmplw r3, r0
    bne lbl_80038924
    lwz r3, 0x110(r5)
    mr r4, r31
    bl fn_80065500
    lwz r3, 0x0(r30)
    lwz r3, 0x954(r3)
    lwz r3, 0x110(r3)
    bl fn_800651D8
    lwz r3, 0x0(r30)
    mr r4, r31
    lwz r3, 0x954(r3)
    lwz r3, 0x974(r3)
    bl fn_80038988
    b lbl_80038970
lbl_800388B8:
    rlwinm. r0, r0, 0, 11, 11
    beq lbl_80038924
    lwz r5, 0x958(r3)
    cmplwi r5, 0x0
    beq lbl_80038924
    lwz r0, 0x0(r4)
    cmplw r5, r0
    beq lbl_80038924
    lwz r0, 0x128(r5)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_80038924
    lwz r0, 0x954(r5)
    cmplw r3, r0
    bne lbl_80038924
    lwz r3, 0x110(r5)
    mr r4, r31
    bl fn_80065500
    lwz r3, 0x0(r30)
    lwz r3, 0x958(r3)
    lwz r3, 0x110(r3)
    bl fn_800651D8
    lwz r3, 0x0(r30)
    mr r4, r31
    lwz r3, 0x958(r3)
    lwz r3, 0x974(r3)
    bl fn_80038988
    b lbl_80038970
lbl_80038924:
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_80038970
    lwz r3, 0x954(r3)
    cmplwi r3, 0x0
    beq lbl_80038970
    cmplwi r6, 0x0
    beq lbl_80038970
    lwz r3, 0x110(r3)
    mr r4, r31
    bl fn_80065500
    lwz r3, 0x0(r30)
    lwz r3, 0x954(r3)
    lwz r3, 0x110(r3)
    bl fn_800651D8
    lwz r3, 0x0(r30)
    mr r4, r31
    lwz r3, 0x974(r3)
    bl fn_80038988
lbl_80038970:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80038988() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    lwz r5, 0x0(r3)
    lwz r5, 0x0(r5)
    rlwinm. r0, r5, 0, 8, 8
    beq lbl_800389D0
    lwz r31, 0x8(r3)
    cmplwi r31, 0x0
    beq lbl_800389FC
    lwz r3, 0x0(r31)
    lwz r3, 0x110(r3)
    bl fn_80065500
    lwz r3, 0x0(r31)
    lwz r3, 0x110(r3)
    bl fn_800651D8
    b lbl_800389FC
lbl_800389D0:
    rlwinm. r0, r5, 0, 7, 7
    beq lbl_800389FC
    lwz r31, 0x4(r3)
    cmplwi r31, 0x0
    beq lbl_800389FC
    lwz r3, 0x0(r31)
    lwz r3, 0x110(r3)
    bl fn_80065500
    lwz r3, 0x0(r31)
    lwz r3, 0x110(r3)
    bl fn_800651D8
lbl_800389FC:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80038A10() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stfd f31, 0x50(r1)
    psq_st f31, 0x58(r1), 0, 0
    stmw r23, 0x2c(r1)
    mr. r28, r3
    mr r29, r5
    bne lbl_80038A3C
    li r3, 0x0
    b lbl_8003902C
lbl_80038A3C:
    lwz r0, 0x868(r28)
    cmpwi r0, 0x0
    beq lbl_80038A50
    li r3, 0x0
    b lbl_8003902C
lbl_80038A50:
    lwz r0, 0x130(r28)
    rlwinm. r0, r0, 0, 11, 11
    beq lbl_80038A64
    li r3, 0x0
    b lbl_8003902C
lbl_80038A64:
    lis r3, lbl_802261D8@ha
    addi r31, r3, lbl_802261D8@l
    lwz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_80038B68
    lwz r0, 0x0(r28)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_80038AEC
    lwz r3, 0x221c(r31)
    li r4, 0x3
    li r5, 0x4000
    lwz r3, 0x3c(r3)
    lwz r3, 0x48(r3)
    bl fn_80067B10
    lwz r6, 0x221c(r31)
    lis r3, 0x1
    addi r5, r3, -0x8000
    li r4, 0x2
    lwz r3, 0x3c(r6)
    lwz r3, 0x48(r3)
    bl fn_80067B10
    lwz r3, 0x221c(r31)
    li r4, 0x3
    li r5, 0x4000
    lwz r3, 0x3c(r3)
    lwz r3, 0x4c(r3)
    bl fn_80067B10
    lwz r6, 0x221c(r31)
    lis r3, 0x1
    addi r5, r3, -0x8000
    li r4, 0x2
    lwz r3, 0x3c(r6)
    lwz r3, 0x4c(r3)
    bl fn_80067B10
lbl_80038AEC:
    lwz r0, 0x0(r28)
    rlwinm. r0, r0, 0, 15, 15
    beq lbl_80038B68
    lis r3, lbl_802261D8@ha
    li r4, 0x2
    addi r27, r3, lbl_802261D8@l
    li r5, 0x4000
    lwz r3, 0x221c(r27)
    lwz r3, 0x3c(r3)
    lwz r3, 0x48(r3)
    bl fn_80067B10
    lwz r6, 0x221c(r27)
    lis r3, 0x1
    addi r5, r3, -0x8000
    li r4, 0x3
    lwz r3, 0x3c(r6)
    lwz r3, 0x48(r3)
    bl fn_80067B10
    lwz r3, 0x221c(r27)
    li r4, 0x2
    li r5, 0x4000
    lwz r3, 0x3c(r3)
    lwz r3, 0x4c(r3)
    bl fn_80067B10
    lwz r6, 0x221c(r27)
    lis r3, 0x1
    addi r5, r3, -0x8000
    li r4, 0x3
    lwz r3, 0x3c(r6)
    lwz r3, 0x4c(r3)
    bl fn_80067B10
lbl_80038B68:
    lis r3, lbl_802261D8@ha
    li r4, 0x2
    addi r27, r3, lbl_802261D8@l
    lis r5, 0x8000
    lwz r3, 0x221c(r27)
    lwz r3, 0x3c(r3)
    lwz r3, 0x48(r3)
    bl fn_80067B10
    lwz r3, 0x221c(r27)
    li r4, 0x2
    lis r5, 0x8000
    lwz r3, 0x3c(r3)
    lwz r3, 0x4c(r3)
    bl fn_80067B10
    lwz r5, 0x170(r28)
    lis r3, lbl_80228F28@ha
    addi r3, r3, lbl_80228F28@l
    li r4, 0x4
    lwz r8, 0x3c(r5)
    addi r30, r3, 0x18
    mr r7, r30
    li r5, 0x2
    lwz r0, 0x100(r8)
    li r6, 0x0
    clrrwi r0, r0, 1
    stw r0, 0x100(r8)
    lwz r3, 0x170(r28)
    bl fn_8006B5AC
    cmplwi r3, 0x0
    beq lbl_80038C28
    mr r3, r30
    bl fn_80067444
    lis r3, lbl_8022342C@ha
    lfd f1, lbl_80278790(r2)
    addi r3, r3, lbl_8022342C@l
    lfs f0, 0xae0(r3)
    fabs f0, f0
    frsp f0, f0
    fcmpo cr0, f0, f1
    bge lbl_80038C1C
    lfs f0, 0xae8(r3)
    fabs f0, f0
    frsp f0, f0
    fcmpo cr0, f0, f1
    blt lbl_80038C28
lbl_80038C1C:
    lwz r0, 0x148(r28)
    ori r0, r0, 0x2
    stw r0, 0x148(r28)
lbl_80038C28:
    lfs f0, lbl_80278770(r2)
    lwz r0, 0x128(r28)
    fmr f31, f0
    stfs f0, 0x14(r1)
    andi. r0, r0, 0x11
    stfs f0, 0x18(r1)
    stfs f0, 0x1c(r1)
    beq lbl_80038C54
    li r24, 0x0
    li r23, 0x1
    b lbl_80038C5C
lbl_80038C54:
    li r24, 0x1
    li r23, 0x4
lbl_80038C5C:
    lis r3, lbl_8022342C@ha
    slwi r26, r24, 6
    addi r27, r3, lbl_8022342C@l
    addi r25, r27, 0xae0
    b lbl_80038D14
lbl_80038C70:
    lwz r3, 0x170(r28)
    mr r4, r24
    mr r7, r30
    li r5, 0x2
    lwz r3, 0x3c(r3)
    li r6, 0x0
    lwzx r0, r3, r26
    clrrwi r0, r0, 1
    stwx r0, r3, r26
    lwz r3, 0x170(r28)
    bl fn_8006B5AC
    cmplwi r3, 0x0
    beq lbl_80038D0C
    mr r3, r30
    bl fn_80067444
    lfs f0, 0x0(r25)
    lfs f2, lbl_80278770(r2)
    fabs f0, f0
    lfd f1, lbl_80278790(r2)
    stfs f2, 0xae4(r27)
    frsp f0, f0
    fcmpo cr0, f0, f1
    bge lbl_80038CE0
    lfs f0, 0xae8(r27)
    fabs f0, f0
    frsp f0, f0
    fcmpo cr0, f0, f1
    blt lbl_80038D0C
lbl_80038CE0:
    mr r3, r25
    bl PSVECMag
    fcmpo cr0, f31, f1
    bge lbl_80038D0C
    lfs f2, 0x0(r25)
    fmr f31, f1
    lfs f1, 0x4(r25)
    lfs f0, 0x8(r25)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
lbl_80038D0C:
    addi r26, r26, 0x40
    addi r24, r24, 0x1
lbl_80038D14:
    cmpw r24, r23
    blt lbl_80038C70
    lfs f0, lbl_80278770(r2)
    fcmpu cr0, f0, f31
    beq lbl_80039010
    lwz r0, 0x134(r28)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_80038D3C
    li r3, 0x0
    b lbl_8003902C
lbl_80038D3C:
    lwz r0, 0x148(r28)
    mr r3, r29
    lfs f2, 0x14(r1)
    ori r0, r0, 0x1
    lfs f1, 0x18(r1)
    stw r0, 0x148(r28)
    lfs f0, 0x1c(r1)
    lfs f3, 0x0(r29)
    fadds f2, f3, f2
    stfs f2, 0x0(r29)
    lfs f2, 0x4(r29)
    fadds f1, f2, f1
    stfs f1, 0x4(r29)
    lfs f1, 0x8(r29)
    fadds f0, f1, f0
    stfs f0, 0x8(r29)
    bl PSVECMag
    lfs f0, lbl_80278770(r2)
    fcmpu cr0, f0, f1
    beq lbl_80038DBC
    lfs f2, lbl_8027873C(r2)
    lfs f0, 0x0(r29)
    fdivs f1, f2, f1
    fmuls f0, f0, f1
    stfs f0, 0x188(r28)
    lfs f0, 0x4(r29)
    fmuls f0, f0, f1
    stfs f0, 0x18c(r28)
    lfs f0, 0x8(r29)
    fmuls f0, f0, f1
    stfs f0, 0x190(r28)
    b lbl_80038E00
lbl_80038DBC:
    lfs f1, 0x0(r29)
    mr r3, r29
    lfs f0, lbl_80278798(r2)
    fadds f0, f1, f0
    stfs f0, 0x0(r29)
    bl PSVECMag
    lfs f2, lbl_8027873C(r2)
    lfs f0, 0x0(r29)
    fdivs f1, f2, f1
    fmuls f0, f0, f1
    stfs f0, 0x188(r28)
    lfs f0, 0x4(r29)
    fmuls f0, f0, f1
    stfs f0, 0x18c(r28)
    lfs f0, 0x8(r29)
    fmuls f0, f0, f1
    stfs f0, 0x190(r28)
lbl_80038E00:
    lfs f0, 0x0(r29)
    lfs f5, lbl_8027879C(r2)
    stfs f0, 0x178(r28)
    lfd f1, lbl_80278790(r2)
    lfs f0, 0x4(r29)
    stfs f0, 0x17c(r28)
    lfs f0, 0x8(r29)
    stfs f0, 0x180(r28)
    lfs f0, 0x188(r28)
    lfs f3, 0x18c(r28)
    fmuls f4, f0, f5
    lfs f0, 0x178(r28)
    lfs f2, 0x190(r28)
    fmuls f3, f3, f5
    fadds f0, f0, f4
    stfs f4, 0x14(r1)
    fmuls f2, f2, f5
    stfs f3, 0x18(r1)
    stfs f0, 0x178(r28)
    lfs f0, 0x17c(r28)
    stfs f2, 0x1c(r1)
    fadds f0, f0, f3
    stfs f0, 0x17c(r28)
    lfs f0, 0x180(r28)
    fadds f0, f0, f2
    stfs f0, 0x180(r28)
    lwz r3, 0x110(r28)
    lfs f2, 0x178(r28)
    lwz r3, 0x3c(r3)
    lwz r3, 0x2c4(r3)
    lfs f0, 0x50(r3)
    fadds f0, f2, f0
    stfs f0, 0x178(r28)
    lwz r3, 0x110(r28)
    lfs f2, 0x17c(r28)
    lwz r3, 0x3c(r3)
    lwz r3, 0x2c4(r3)
    lfs f0, 0x60(r3)
    fadds f0, f2, f0
    stfs f0, 0x17c(r28)
    lwz r3, 0x110(r28)
    lfs f2, 0x180(r28)
    lwz r3, 0x3c(r3)
    lwz r3, 0x2c4(r3)
    lfs f0, 0x70(r3)
    fadds f0, f2, f0
    stfs f0, 0x180(r28)
    lfs f0, 0x21c(r28)
    fabs f0, f0
    frsp f0, f0
    fcmpo cr0, f0, f1
    bge lbl_80038EE4
    lfs f0, 0x224(r28)
    fabs f0, f0
    frsp f0, f0
    fcmpo cr0, f0, f1
    blt lbl_80039008
lbl_80038EE4:
    lfs f1, 0x21c(r28)
    addi r3, r1, 0x8
    lfs f0, lbl_80278770(r2)
    stfs f1, 0x8(r1)
    stfs f0, 0xc(r1)
    lfs f0, 0x224(r28)
    stfs f0, 0x10(r1)
    bl PSVECMag
    lfs f0, lbl_80278770(r2)
    fcmpu cr0, f0, f1
    beq lbl_80038F40
    lfs f0, lbl_8027873C(r2)
    lfs f2, 0x8(r1)
    fdivs f3, f0, f1
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80038F84
lbl_80038F40:
    lfs f1, 0x8(r1)
    addi r3, r1, 0x8
    lfs f0, lbl_80278798(r2)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    bl PSVECMag
    lfs f0, lbl_8027873C(r2)
    lfs f2, 0x8(r1)
    fdivs f3, f0, f1
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
lbl_80038F84:
    lfs f1, 0xc(r1)
    lis r3, 0x8000
    lfs f0, 0x18c(r28)
    addi r0, r3, 0xc
    lwz r3, 0x8(r31)
    fmuls f0, f1, f0
    lfs f2, 0x8(r1)
    lfs f1, 0x188(r28)
    and. r0, r3, r0
    lfs f3, 0x10(r1)
    fmadds f0, f2, f1, f0
    lfs f1, 0x190(r28)
    fmadds f31, f3, f1, f0
    beq lbl_80038FC8
    bl fn_800D0E68
    cmpwi r3, 0x0
    bne lbl_80038FE0
lbl_80038FC8:
    lfs f0, lbl_802787A0(r2)
    fcmpo cr0, f31, f0
    bge lbl_80038FE0
    lwz r0, 0x12c(r28)
    oris r0, r0, 0x100
    stw r0, 0x12c(r28)
lbl_80038FE0:
    addi r3, r28, 0x188
    bl MATH_vec_zx_atan2
    addis r4, r3, 0x1
    addi r3, r1, 0x8
    addi r29, r4, -0x8000
    bl MATH_vec_zx_atan2
    subf r0, r3, r29
    slwi r0, r0, 16
    srawi r0, r0, 16
    stw r0, 0x198(r28)
lbl_80039008:
    li r3, 0x1
    b lbl_8003902C
lbl_80039010:
    lwz r0, 0x134(r28)
    li r3, 0x0
    rlwinm r0, r0, 0, 21, 19
    stw r0, 0x134(r28)
    lwz r0, 0x148(r28)
    rlwinm r0, r0, 0, 30, 28
    stw r0, 0x148(r28)
lbl_8003902C:
    psq_l f31, 0x58(r1), 0, 0
    lfd f31, 0x50(r1)
    lmw r23, 0x2c(r1)
    lwz r0, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_80039048() {
    nofralloc
    stwu r1, -0xb0(r1)
    mflr r0
    stw r0, 0xb4(r1)
    stfd f31, 0xa0(r1)
    psq_st f31, 0xa8(r1), 0, 0
    stfd f30, 0x90(r1)
    psq_st f30, 0x98(r1), 0, 0
    stfd f29, 0x80(r1)
    psq_st f29, 0x88(r1), 0, 0
    stfd f28, 0x70(r1)
    psq_st f28, 0x78(r1), 0, 0
    stmw r23, 0x4c(r1)
    bl fn_8002B6D8
    lis r4, lbl_802261C8@ha
    mr r31, r3
    addi r29, r4, lbl_802261C8@l
    lwz r3, 0x0(r29)
    lwz r5, 0xc(r3)
    b lbl_800390A8
lbl_80039094:
    lwz r3, 0x0(r5)
    lwz r0, 0x12c(r3)
    rlwinm r0, r0, 0, 9, 7
    stw r0, 0x12c(r3)
    lwz r5, 0xc(r5)
lbl_800390A8:
    cmplwi r5, 0x0
    bne lbl_80039094
    addi r4, r29, 0x4
    lwz r3, 0x4(r29)
    lwz r5, 0xc(r3)
    b lbl_800390D4
lbl_800390C0:
    lwz r3, 0x0(r5)
    lwz r0, 0x12c(r3)
    rlwinm r0, r0, 0, 9, 7
    stw r0, 0x12c(r3)
    lwz r5, 0xc(r5)
lbl_800390D4:
    cmplwi r5, 0x0
    bne lbl_800390C0
    lwzu r3, 0x4(r4)
    lwz r5, 0xc(r3)
    b lbl_800390FC
lbl_800390E8:
    lwz r3, 0x0(r5)
    lwz r0, 0x12c(r3)
    rlwinm r0, r0, 0, 9, 7
    stw r0, 0x12c(r3)
    lwz r5, 0xc(r5)
lbl_800390FC:
    cmplwi r5, 0x0
    bne lbl_800390E8
    lwz r3, 0x4(r4)
    lwz r5, 0xc(r3)
    b lbl_80039124
lbl_80039110:
    lwz r3, 0x0(r5)
    lwz r0, 0x12c(r3)
    rlwinm r0, r0, 0, 9, 7
    stw r0, 0x12c(r3)
    lwz r5, 0xc(r5)
lbl_80039124:
    cmplwi r5, 0x0
    bne lbl_80039110
    li r28, 0x0
    mr r23, r28
lbl_80039134:
    lwz r3, 0x0(r29)
    lwz r27, 0xc(r3)
    b lbl_800397A4
lbl_80039140:
    lwz r3, 0x0(r27)
    lwz r0, 0x868(r3)
    cmpwi r0, 0x0
    bne lbl_80039168
    lwz r0, 0x150(r3)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_80039168
    lwz r0, 0x854(r3)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_80039170
lbl_80039168:
    lwz r27, 0xc(r27)
    b lbl_800397A4
lbl_80039170:
    lis r3, lbl_802261C8@ha
    mr r25, r28
    addi r0, r3, lbl_802261C8@l
    add r30, r0, r23
    b lbl_80039798
lbl_80039184:
    cmpw r28, r25
    beq lbl_80039790
    lwz r3, 0x0(r30)
    lwz r26, 0xc(r3)
    b lbl_80039788
lbl_80039198:
    lwz r3, 0x0(r26)
    lwz r0, 0x868(r3)
    cmpwi r0, 0x0
    bne lbl_800391B4
    lwz r0, 0x150(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_800391BC
lbl_800391B4:
    lwz r26, 0xc(r26)
    b lbl_80039788
lbl_800391BC:
    lwz r4, 0x0(r27)
    lwz r5, 0x130(r4)
    rlwinm. r0, r5, 0, 10, 10
    bne lbl_800391D8
    lwz r6, 0x130(r3)
    rlwinm. r0, r6, 0, 10, 10
    beq lbl_800391E0
lbl_800391D8:
    lwz r26, 0xc(r26)
    b lbl_80039788
lbl_800391E0:
    rlwinm. r0, r5, 0, 30, 30
    bne lbl_800391F0
    rlwinm. r0, r6, 0, 30, 30
    beq lbl_800391F8
lbl_800391F0:
    lwz r26, 0xc(r26)
    b lbl_80039788
lbl_800391F8:
    lwz r0, 0x854(r3)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_8003920C
    lwz r26, 0xc(r26)
    b lbl_80039788
lbl_8003920C:
    lwz r5, 0x128(r4)
    rlwinm. r7, r5, 0, 14, 15
    beq lbl_80039220
    rlwinm. r0, r5, 0, 4, 4
    beq lbl_80039234
lbl_80039220:
    lwz r6, 0x128(r3)
    rlwinm. r0, r6, 0, 14, 15
    beq lbl_800392E8
    rlwinm. r0, r6, 0, 4, 4
    bne lbl_800392E8
lbl_80039234:
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_80039278
    cmpwi r31, 0x2
    ble lbl_80039278
    lwz r6, 0x128(r3)
    rlwinm. r0, r6, 0, 13, 13
    bne lbl_80039270
    rlwinm. r0, r6, 0, 14, 15
    beq lbl_80039278
    rlwinm. r0, r6, 0, 4, 4
    bne lbl_80039278
    lwz r0, 0x12c(r3)
    rlwinm. r0, r0, 0, 24, 24
    bne lbl_80039278
lbl_80039270:
    lwz r26, 0xc(r26)
    b lbl_80039788
lbl_80039278:
    lwz r0, 0x0(r4)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_800392B8
    cmpwi r31, 0x2
    ble lbl_800392B8
    rlwinm. r0, r5, 0, 13, 13
    bne lbl_800392B0
    cmplwi r7, 0x0
    beq lbl_800392B8
    rlwinm. r0, r5, 0, 4, 4
    bne lbl_800392B8
    lwz r0, 0x12c(r4)
    rlwinm. r0, r0, 0, 24, 24
    bne lbl_800392B8
lbl_800392B0:
    lwz r26, 0xc(r26)
    b lbl_80039788
lbl_800392B8:
    lwz r3, 0x170(r4)
    lwz r3, 0x3c(r3)
    lwz r0, 0x180(r3)
    clrrwi r0, r0, 1
    stw r0, 0x180(r3)
    lwz r3, 0x0(r26)
    lwz r3, 0x170(r3)
    lwz r3, 0x3c(r3)
    lwz r0, 0x180(r3)
    clrrwi r0, r0, 1
    stw r0, 0x180(r3)
    b lbl_80039314
lbl_800392E8:
    lwz r3, 0x170(r4)
    lwz r3, 0x3c(r3)
    lwz r0, 0x180(r3)
    ori r0, r0, 0x1
    stw r0, 0x180(r3)
    lwz r3, 0x0(r26)
    lwz r3, 0x170(r3)
    lwz r3, 0x3c(r3)
    lwz r0, 0x180(r3)
    ori r0, r0, 0x1
    stw r0, 0x180(r3)
lbl_80039314:
    lwz r5, 0x0(r27)
    lfs f28, lbl_80278770(r2)
    lwz r0, 0x12c(r5)
    fmr f29, f28
    rlwinm. r3, r0, 0, 16, 16
    bne lbl_8003933C
    lwz r6, 0x0(r26)
    lwz r0, 0x12c(r6)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_80039360
lbl_8003933C:
    cmplwi r3, 0x0
    beq lbl_80039348
    lfs f28, lbl_8027873C(r2)
lbl_80039348:
    lwz r3, 0x0(r26)
    lwz r0, 0x12c(r3)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_80039398
    lfs f29, lbl_8027873C(r2)
    b lbl_80039398
lbl_80039360:
    lwz r4, 0x858(r5)
    lis r3, 0x4330
    lwz r0, 0x858(r6)
    xoris r4, r4, 0x8000
    stw r3, 0x30(r1)
    xoris r0, r0, 0x8000
    lfd f1, lbl_80278768(r2)
    stw r4, 0x34(r1)
    lfd f0, 0x30(r1)
    stw r0, 0x3c(r1)
    fsubs f28, f0, f1
    stw r3, 0x38(r1)
    lfd f0, 0x38(r1)
    fsubs f29, f0, f1
lbl_80039398:
    lwz r3, 0x170(r5)
    fadds f30, f29, f28
    li r5, 0x0
    lwz r3, 0x3c(r3)
    lwz r0, 0x140(r3)
    ori r0, r0, 0x1
    stw r0, 0x140(r3)
    lwz r3, 0x0(r26)
    lwz r3, 0x170(r3)
    lwz r3, 0x3c(r3)
    lwz r0, 0x140(r3)
    ori r0, r0, 0x1
    stw r0, 0x140(r3)
    lwz r3, 0x0(r27)
    lwz r4, 0x0(r26)
    bl check_chrs_touching
    fmr f31, f1
    lfs f0, lbl_80278770(r2)
    fcmpo cr0, f31, f0
    ble lbl_80039784
    lwz r4, 0x0(r26)
    lwz r3, 0x0(r27)
    lfs f0, 0x19c(r4)
    lfs f1, 0x19c(r3)
    fsubs f0, f1, f0
    stfs f0, 0x20(r1)
    lfs f1, 0x1a0(r3)
    lfs f0, 0x1a0(r4)
    fsubs f0, f1, f0
    stfs f0, 0x24(r1)
    lfs f1, 0x1a4(r3)
    lfs f0, 0x1a4(r4)
    fsubs f0, f1, f0
    stfs f0, 0x28(r1)
    lwz r5, 0x128(r3)
    rlwinm. r0, r5, 0, 12, 12
    bne lbl_80039438
    lwz r0, 0x128(r4)
    rlwinm. r0, r0, 0, 12, 12
    beq lbl_80039540
lbl_80039438:
    lfs f1, lbl_80278770(r2)
    lfs f0, 0x20(r1)
    fcmpu cr0, f1, f0
    bne lbl_80039454
    lfs f0, 0x28(r1)
    fcmpu cr0, f1, f0
    beq lbl_80039540
lbl_80039454:
    lfs f0, lbl_80278770(r2)
    addi r3, r1, 0x20
    stfs f0, 0x24(r1)
    bl PSVECMag
    lfs f0, lbl_80278770(r2)
    fcmpu cr0, f0, f1
    beq lbl_800394A0
    lfs f0, lbl_8027873C(r2)
    lfs f2, 0x20(r1)
    fdivs f3, f0, f1
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    b lbl_800394E4
lbl_800394A0:
    lfs f1, 0x20(r1)
    addi r3, r1, 0x20
    lfs f0, lbl_80278798(r2)
    fadds f0, f1, f0
    stfs f0, 0x20(r1)
    bl PSVECMag
    lfs f0, lbl_8027873C(r2)
    lfs f2, 0x20(r1)
    fdivs f3, f0, f1
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
lbl_800394E4:
    fdivs f0, f29, f30
    lfs f7, 0x20(r1)
    lfs f4, 0x24(r1)
    lfs f3, 0x28(r1)
    fmul f1, f31, f0
    fdivs f0, f28, f30
    frsp f6, f1
    fneg f1, f31
    fmuls f5, f7, f6
    fmul f0, f1, f0
    fmuls f2, f4, f6
    stfs f5, 0x14(r1)
    fmuls f1, f3, f6
    frsp f0, f0
    stfs f2, 0x18(r1)
    fmuls f2, f7, f0
    stfs f1, 0x1c(r1)
    fmuls f1, f4, f0
    fmuls f0, f3, f0
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_8003971C
lbl_80039540:
    rlwinm. r0, r5, 0, 1, 1
    beq lbl_80039558
    lwz r4, 0x954(r3)
    lwz r0, 0x0(r26)
    cmplw r4, r0
    beq lbl_80039580
lbl_80039558:
    rlwinm. r0, r5, 0, 11, 11
    beq lbl_80039570
    lwz r4, 0x958(r3)
    lwz r0, 0x0(r26)
    cmplw r4, r0
    beq lbl_80039580
lbl_80039570:
    andis. r0, r5, 0x4010
    beq lbl_80039580
    fmr f28, f30
    lfs f29, lbl_80278770(r2)
lbl_80039580:
    lwz r0, 0x134(r3)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_80039594
    fmr f28, f30
    lfs f29, lbl_80278770(r2)
lbl_80039594:
    lwz r4, 0x0(r26)
    lwz r5, 0x128(r4)
    rlwinm. r0, r5, 0, 1, 1
    beq lbl_800395B0
    lwz r0, 0x954(r4)
    cmplw r0, r3
    beq lbl_800395D4
lbl_800395B0:
    rlwinm. r0, r5, 0, 11, 11
    beq lbl_800395C4
    lwz r0, 0x958(r4)
    cmplw r0, r3
    beq lbl_800395D4
lbl_800395C4:
    andis. r0, r5, 0x4010
    beq lbl_800395D4
    fmr f29, f30
    lfs f28, lbl_80278770(r2)
lbl_800395D4:
    lwz r0, 0x134(r4)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_800395E8
    fmr f29, f30
    lfs f28, lbl_80278770(r2)
lbl_800395E8:
    lwz r3, 0x110(r3)
    li r24, 0x0
    lfs f0, lbl_80278770(r2)
    li r5, 0x1
    lwz r3, 0x3c(r3)
    lwz r3, 0xa8(r3)
    lfs f1, 0x6c(r3)
    stfs f1, 0x20(r1)
    stfs f0, 0x24(r1)
    lwz r3, 0x0(r27)
    lwz r4, 0x110(r3)
    lwz r4, 0x3c(r4)
    lwz r4, 0xa8(r4)
    lfs f0, 0x4c(r4)
    fneg f0, f0
    stfs f0, 0x28(r1)
    lwz r4, 0x0(r26)
    bl fn_8004189C
    srawi r4, r3, 31
    xor r0, r4, r3
    subf r0, r4, r0
    cmpwi r0, 0x4000
    ble lbl_80039648
    lis r24, 0x40
lbl_80039648:
    rlwinm. r0, r24, 0, 9, 9
    beq lbl_80039658
    lfs f0, lbl_802787A4(r2)
    fmuls f29, f29, f0
lbl_80039658:
    fdivs f0, f29, f30
    lfs f3, 0x20(r1)
    lfs f2, 0x24(r1)
    li r24, 0x0
    lfs f1, 0x28(r1)
    li r5, 0x1
    fmul f4, f31, f0
    lfs f0, lbl_80278770(r2)
    frsp f4, f4
    fmuls f3, f3, f4
    fmuls f2, f2, f4
    fmuls f1, f1, f4
    stfs f3, 0x14(r1)
    stfs f2, 0x18(r1)
    stfs f1, 0x1c(r1)
    lwz r3, 0x0(r26)
    lwz r4, 0x110(r3)
    lwz r4, 0x3c(r4)
    lwz r4, 0xa8(r4)
    lfs f1, 0x6c(r4)
    stfs f1, 0x20(r1)
    stfs f0, 0x24(r1)
    lfs f0, 0x4c(r4)
    fneg f0, f0
    stfs f0, 0x28(r1)
    lwz r4, 0x0(r27)
    bl fn_8004189C
    srawi r4, r3, 31
    xor r0, r4, r3
    subf r0, r4, r0
    cmpwi r0, 0x4000
    ble lbl_800396DC
    lis r24, 0x40
lbl_800396DC:
    rlwinm. r0, r24, 0, 9, 9
    beq lbl_800396EC
    lfs f0, lbl_802787A4(r2)
    fmuls f28, f28, f0
lbl_800396EC:
    fdivs f2, f28, f30
    lfs f4, 0x20(r1)
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fmul f2, f31, f2
    frsp f3, f2
    fmuls f2, f4, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
lbl_8003971C:
    lwz r3, 0x0(r27)
    lwz r0, 0x128(r3)
    andis. r0, r0, 0x4010
    bne lbl_80039750
    lwz r0, 0x134(r3)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_80039750
    lwz r3, 0x110(r3)
    addi r4, r1, 0x14
    bl fn_80065500
    lwz r3, 0x0(r27)
    lwz r3, 0x110(r3)
    bl fn_800651D8
lbl_80039750:
    lwz r3, 0x0(r26)
    lwz r0, 0x128(r3)
    andis. r0, r0, 0x4010
    bne lbl_80039784
    lwz r0, 0x134(r3)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_80039784
    lwz r3, 0x110(r3)
    addi r4, r1, 0x8
    bl fn_80065500
    lwz r3, 0x0(r26)
    lwz r3, 0x110(r3)
    bl fn_800651D8
lbl_80039784:
    lwz r26, 0xc(r26)
lbl_80039788:
    cmplwi r26, 0x0
    bne lbl_80039198
lbl_80039790:
    addi r30, r30, 0x4
    addi r25, r25, 0x1
lbl_80039798:
    cmpwi r25, 0x4
    blt lbl_80039184
    lwz r27, 0xc(r27)
lbl_800397A4:
    cmplwi r27, 0x0
    bne lbl_80039140
    addi r28, r28, 0x1
    addi r23, r23, 0x4
    cmpwi r28, 0x4
    addi r29, r29, 0x4
    blt lbl_80039134
    psq_l f31, 0xa8(r1), 0, 0
    lfd f31, 0xa0(r1)
    psq_l f30, 0x98(r1), 0, 0
    lfd f30, 0x90(r1)
    psq_l f29, 0x88(r1), 0, 0
    lfd f29, 0x80(r1)
    psq_l f28, 0x78(r1), 0, 0
    lfd f28, 0x70(r1)
    lmw r23, 0x4c(r1)
    lwz r0, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void check_chrs_touching() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stfd f31, 0x20(r1)
    psq_st f31, 0x28(r1), 0, 0
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    lfs f31, lbl_80278770(r2)
    mr r28, r3
    mr r29, r4
    li r30, 0x0
    li r31, 0x0
    b lbl_80039888
lbl_80039830:
    lwz r0, 0x3c(r4)
    add r5, r0, r31
    lwz r0, 0x0(r5)
    clrlwi. r0, r0, 30
    bne lbl_80039880
    lwz r3, 0x170(r29)
    bl fn_8006B114
    cmpwi r3, 0x0
    beq lbl_80039880
    lwz r0, 0x12c(r28)
    oris r0, r0, 0x80
    stw r0, 0x12c(r28)
    lwz r0, 0x12c(r29)
    oris r0, r0, 0x80
    stw r0, 0x12c(r29)
    lwz r3, 0x170(r29)
    bl fn_8003CA2C
    fcmpo cr0, f31, f1
    bge lbl_80039880
    fmr f31, f1
lbl_80039880:
    addi r31, r31, 0x40
    addi r30, r30, 0x1
lbl_80039888:
    lwz r4, 0x170(r28)
    lwz r0, 0x34(r4)
    cmpw r30, r0
    blt lbl_80039830
    fmr f1, f31
    psq_l f31, 0x28(r1), 0, 0
    lwz r0, 0x34(r1)
    lfd f31, 0x20(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800398C4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r4, 0x1
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r3, 0x170(r3)
    bl fn_80067C50
    lwz r3, 0x170(r31)
    lwz r3, 0x3c(r3)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x1
    stw r0, 0x0(r3)
    lwz r3, 0x170(r31)
    lwz r3, 0x3c(r3)
    lwz r0, 0x40(r3)
    ori r0, r0, 0x1
    stw r0, 0x40(r3)
    lwz r3, 0x170(r31)
    lwz r3, 0x3c(r3)
    lwz r0, 0x80(r3)
    ori r0, r0, 0x1
    stw r0, 0x80(r3)
    lwz r3, 0x170(r31)
    lwz r3, 0x3c(r3)
    lwz r0, 0xc0(r3)
    ori r0, r0, 0x1
    stw r0, 0xc0(r3)
    lwz r3, 0x170(r31)
    lwz r3, 0x3c(r3)
    lwz r0, 0x100(r3)
    ori r0, r0, 0x1
    stw r0, 0x100(r3)
    lwz r31, 0xc(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8003995C() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r4, lbl_802261C8@ha
    lis r3, 0x5
    stw r0, 0x34(r1)
    stmw r24, 0x10(r1)
    addi r29, r4, lbl_802261C8@l
    li r28, 0x0
    addi r31, r3, -0x8000
    mr r30, r29
lbl_80039984:
    lwz r3, 0x0(r30)
    lwz r27, 0xc(r3)
    b lbl_80039A50
lbl_80039990:
    lwz r4, 0x0(r27)
    lwz r0, 0x128(r4)
    and. r0, r0, r31
    bne lbl_800399B4
    lwz r3, 0x12c(r4)
    rlwinm. r0, r3, 0, 5, 5
    bne lbl_800399B4
    rlwinm r0, r3, 0, 3, 1
    stw r0, 0x12c(r4)
lbl_800399B4:
    lwz r5, 0x0(r27)
    lwz r0, 0x128(r5)
    rlwinm. r0, r0, 0, 3, 3
    bne lbl_800399E0
    lwz r4, 0x12c(r5)
    rlwinm. r0, r4, 0, 6, 6
    bne lbl_800399E0
    lis r3, 0xc000
    subi r0, r3, 0x2001
    and r0, r4, r0
    stw r0, 0x12c(r5)
lbl_800399E0:
    mr r26, r29
    li r24, 0x0
    li r25, 0x0
lbl_800399EC:
    lwz r3, 0x0(r27)
    lwz r0, 0x0(r26)
    lwz r3, 0x970(r3)
    cmplw r3, r0
    beq lbl_80039A20
    mr r3, r25
    li r4, 0x2
    lis r5, 0x6000
    bl fn_8002A0F4
    cmpwi r3, 0x0
    beq lbl_80039A20
    li r24, 0x1
    b lbl_80039A30
lbl_80039A20:
    addi r25, r25, 0x1
    addi r26, r26, 0x4
    cmpwi r25, 0x4
    blt lbl_800399EC
lbl_80039A30:
    cmpwi r24, 0x0
    bne lbl_80039A4C
    lwz r3, 0x0(r27)
    li r0, 0x0
    sth r0, 0x164(r3)
    lwz r3, 0x0(r27)
    sth r0, 0x166(r3)
lbl_80039A4C:
    lwz r27, 0xc(r27)
lbl_80039A50:
    cmplwi r27, 0x0
    bne lbl_80039990
    addi r28, r28, 0x1
    addi r30, r30, 0x4
    cmpwi r28, 0x4
    blt lbl_80039984
    lmw r24, 0x10(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_80039A7C() {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    lis r4, lbl_802261C8@ha
    stw r0, 0x84(r1)
    stmw r16, 0x40(r1)
    addi r17, r4, lbl_802261C8@l
    mr r29, r3
    li r18, 0x0
    mr r16, r17
lbl_80039AA0:
    lwz r3, 0x0(r16)
    lwz r19, 0xc(r3)
    b lbl_80039AD8
lbl_80039AAC:
    lwz r3, 0x0(r19)
    lwz r0, 0x128(r3)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_80039AC8
    lwz r0, 0x12c(r3)
    ori r0, r0, 0x2002
    stw r0, 0x12c(r3)
lbl_80039AC8:
    lwz r3, 0x0(r19)
    li r4, 0x0
    bl fn_8003CB3C
    lwz r19, 0xc(r19)
lbl_80039AD8:
    cmplwi r19, 0x0
    bne lbl_80039AAC
    addi r18, r18, 0x1
    addi r16, r16, 0x4
    cmpwi r18, 0x4
    blt lbl_80039AA0
    li r20, 0x0
    lis r3, lbl_802261C8@ha
    mr r19, r20
    addi r18, r3, lbl_802261C8@l
lbl_80039B00:
    lwz r3, 0x0(r17)
    lwz r28, 0xc(r3)
    b lbl_8003A098
lbl_80039B0C:
    mr r31, r20
    add r21, r18, r19
    b lbl_8003A08C
lbl_80039B18:
    cmpw r20, r31
    beq lbl_8003A084
    lwz r3, 0x0(r21)
    lwz r30, 0xc(r3)
    b lbl_8003A07C
lbl_80039B2C:
    lwz r3, 0x0(r28)
    lwz r4, 0x0(r30)
    bl fn_8003D548
    mr r0, r3
    lwz r3, 0x0(r30)
    lwz r4, 0x0(r28)
    mr r23, r0
    bl fn_8003D548
    cmplwi r23, 0x0
    mr r22, r3
    beq lbl_80039DBC
    cmplwi r22, 0x0
    beq lbl_80039DBC
    lwz r3, 0x0(r28)
    lwz r0, 0x14c(r3)
    rlwinm. r0, r0, 0, 15, 15
    bne lbl_80039DBC
    lwz r4, 0x0(r30)
    lwz r0, 0x14c(r4)
    rlwinm. r0, r0, 0, 15, 15
    bne lbl_80039DBC
    addi r5, r1, 0x18
    bl fn_8003C6E4
    cmpwi r3, 0x0
    beq lbl_80039DBC
    lwz r3, 0x0(r28)
    lwz r4, 0x0(r30)
    bl counter_hit_check
    mr r0, r3
    lwz r3, 0x0(r30)
    lwz r4, 0x0(r28)
    mr r25, r0
    bl counter_hit_check
    lwz r4, 0x0(r30)
    mr r24, r3
    lwz r6, 0x0(r28)
    li r0, 0x19
    lwz r4, 0x2bc(r4)
    lwz r3, 0x2bc(r6)
    stw r0, 0x870(r6)
    mullw r5, r3, r25
    lwz r3, 0x0(r30)
    stw r0, 0x870(r3)
    mullw r0, r4, r24
    srawi r5, r5, 7
    addze r27, r5
    srawi r0, r0, 7
    addze r26, r0
    add r0, r27, r26
    mulli r16, r0, 0x3
    cmpwi r16, 0x19
    bge lbl_80039C00
    li r16, 0x19
lbl_80039C00:
    mr r3, r16
    li r4, 0x4
    bl fn_8001E990
    slwi r3, r16, 1
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    lfs f2, lbl_802787A8(r2)
    stw r3, 0x2c(r1)
    addi r4, r1, 0x18
    lfd f1, lbl_80278768(r2)
    fmr f3, f2
    stw r0, 0x28(r1)
    li r3, 0x1000
    lfd f4, lbl_80278758(r2)
    li r5, 0x0
    lfd f0, 0x28(r1)
    fsubs f0, f0, f1
    fmul f1, f4, f0
    frsp f1, f1
    bl fn_800883BC
    srawi r3, r16, 1
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    lfs f2, lbl_802787AC(r2)
    stw r3, 0x34(r1)
    addi r4, r1, 0x18
    lfd f1, lbl_80278768(r2)
    fmr f3, f2
    stw r0, 0x30(r1)
    li r3, 0x413
    lfd f4, lbl_80278758(r2)
    li r5, 0x0
    lfd f0, 0x30(r1)
    fsubs f0, f0, f1
    fmul f1, f4, f0
    frsp f1, f1
    bl fn_800883BC
    xoris r3, r16, 0x8000
    lis r0, 0x4330
    stw r3, 0x3c(r1)
    addi r4, r1, 0x18
    lfs f2, lbl_802787AC(r2)
    li r3, 0x181
    stw r0, 0x38(r1)
    li r5, 0x0
    lfd f1, lbl_80278768(r2)
    fmr f3, f2
    lfd f0, 0x38(r1)
    lfd f4, lbl_80278758(r2)
    fsubs f0, f0, f1
    fmul f1, f4, f0
    frsp f1, f1
    bl fn_800883BC
    lwz r3, 0x0(r28)
    mr r5, r25
    lwz r4, 0x0(r30)
    mr r6, r23
    addi r7, r1, 0x18
    bl fn_8003A1DC
    lwz r3, 0x0(r30)
    mr r5, r24
    lwz r4, 0x0(r28)
    mr r6, r22
    addi r7, r1, 0x18
    bl fn_8003A1DC
    lfs f1, lbl_8027873C(r2)
    mr r3, r29
    lfs f2, lbl_802787B0(r2)
    addi r4, r1, 0x18
    li r5, 0x20
    bl fn_801130D0
    li r3, 0x300
    li r4, 0x21f
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    lwz r3, 0x0(r28)
    li r22, 0x0
    li r23, 0x0
    lwz r0, 0x12c(r3)
    ori r0, r0, 0x20
    stw r0, 0x12c(r3)
    lwz r3, 0x0(r30)
    lwz r0, 0x12c(r3)
    ori r0, r0, 0x20
    stw r0, 0x12c(r3)
    lwz r3, 0x0(r28)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_80039D8C
    lwz r3, 0x974(r3)
    lwz r3, 0x4(r3)
    cmplwi r3, 0x0
    beq lbl_80039D8C
    lwz r3, 0x0(r3)
    lwz r0, 0x12c(r3)
    ori r0, r0, 0x20
    stw r0, 0x12c(r3)
lbl_80039D8C:
    lwz r3, 0x0(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_80039DBC
    lwz r3, 0x974(r3)
    lwz r3, 0x4(r3)
    cmplwi r3, 0x0
    beq lbl_80039DBC
    lwz r3, 0x0(r3)
    lwz r0, 0x12c(r3)
    ori r0, r0, 0x20
    stw r0, 0x12c(r3)
lbl_80039DBC:
    cmplwi r23, 0x0
    beq lbl_80039E14
    lwz r3, 0x0(r28)
    addi r5, r1, 0x18
    lwz r4, 0x0(r30)
    bl fn_8003C7DC
    mr. r23, r3
    beq lbl_80039E14
    lwz r3, 0x0(r28)
    lwz r4, 0x0(r30)
    bl fn_8003DA84
    lwz r4, 0x0(r30)
    stw r3, 0x140(r4)
    lwz r3, 0x0(r28)
    lwz r4, 0x0(r30)
    bl counter_hit_check
    lwz r4, 0x0(r28)
    mr r25, r3
    lwz r0, 0x2bc(r4)
    mullw r0, r0, r25
    srawi r0, r0, 7
    addze r27, r0
lbl_80039E14:
    cmplwi r22, 0x0
    beq lbl_80039E6C
    lwz r3, 0x0(r30)
    addi r5, r1, 0x8
    lwz r4, 0x0(r28)
    bl fn_8003C7DC
    mr. r22, r3
    beq lbl_80039E6C
    lwz r3, 0x0(r30)
    lwz r4, 0x0(r28)
    bl fn_8003DA84
    lwz r4, 0x0(r28)
    stw r3, 0x140(r4)
    lwz r3, 0x0(r30)
    lwz r4, 0x0(r28)
    bl counter_hit_check
    lwz r4, 0x0(r30)
    mr r24, r3
    lwz r0, 0x2bc(r4)
    mullw r0, r0, r24
    srawi r0, r0, 7
    addze r26, r0
lbl_80039E6C:
    lwz r5, 0x0(r28)
    lwz r0, 0x14c(r5)
    rlwinm. r0, r0, 0, 15, 15
    bne lbl_8003A038
    lwz r3, 0x0(r30)
    lwz r0, 0x14c(r3)
    rlwinm. r0, r0, 0, 15, 15
    bne lbl_8003A038
    cmplwi r23, 0x0
    beq lbl_8003A038
    cmplwi r22, 0x0
    beq lbl_8003A038
    li r22, 0x0
    li r23, 0x0
    cmplwi r22, 0x0
    bne lbl_8003A038
    li r4, 0x19
    add r0, r27, r26
    stw r4, 0x870(r5)
    mulli r16, r0, 0x3
    li r0, -0x1
    lwz r3, 0x0(r30)
    cmpwi r16, 0x19
    stw r4, 0x870(r3)
    lwz r3, 0x0(r28)
    stw r0, 0x15c(r3)
    lwz r3, 0x0(r30)
    stw r0, 0x15c(r3)
    bge lbl_80039EE4
    li r16, 0x19
lbl_80039EE4:
    mr r3, r16
    li r4, 0x4
    bl fn_8001E990
    slwi r3, r16, 1
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    lfs f2, lbl_802787A8(r2)
    stw r3, 0x3c(r1)
    addi r4, r1, 0x18
    lfd f1, lbl_80278768(r2)
    fmr f3, f2
    stw r0, 0x38(r1)
    addi r5, r1, 0x8
    lfd f4, lbl_80278758(r2)
    li r3, 0x1000
    lfd f0, 0x38(r1)
    fsubs f0, f0, f1
    fmul f1, f4, f0
    frsp f1, f1
    bl fn_800883BC
    srawi r3, r16, 1
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    lfs f2, lbl_802787AC(r2)
    stw r3, 0x34(r1)
    addi r4, r1, 0x18
    lfd f1, lbl_80278768(r2)
    fmr f3, f2
    stw r0, 0x30(r1)
    addi r5, r1, 0x8
    lfd f4, lbl_80278758(r2)
    li r3, 0x413
    lfd f0, 0x30(r1)
    fsubs f0, f0, f1
    fmul f1, f4, f0
    frsp f1, f1
    bl fn_800883BC
    xoris r3, r16, 0x8000
    lis r0, 0x4330
    stw r3, 0x2c(r1)
    addi r4, r1, 0x18
    lfs f2, lbl_802787AC(r2)
    addi r5, r1, 0x8
    stw r0, 0x28(r1)
    li r3, 0x181
    lfd f1, lbl_80278768(r2)
    fmr f3, f2
    lfd f0, 0x28(r1)
    lfd f4, lbl_80278758(r2)
    fsubs f0, f0, f1
    fmul f1, f4, f0
    frsp f1, f1
    bl fn_800883BC
    lwz r3, 0x0(r28)
    mr r5, r25
    lwz r4, 0x0(r30)
    addi r7, r1, 0x18
    li r6, 0x0
    bl fn_8003A1DC
    lwz r3, 0x0(r30)
    mr r5, r24
    lwz r4, 0x0(r28)
    addi r7, r1, 0x8
    li r6, 0x0
    bl fn_8003A1DC
    lfs f1, lbl_8027873C(r2)
    mr r3, r29
    lfs f2, lbl_802787B0(r2)
    addi r4, r1, 0x18
    li r5, 0x20
    bl fn_801130D0
    li r3, 0x300
    li r4, 0x21f
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    lwz r3, 0x0(r28)
    lwz r0, 0x12c(r3)
    ori r0, r0, 0x20
    stw r0, 0x12c(r3)
    lwz r3, 0x0(r30)
    lwz r0, 0x12c(r3)
    ori r0, r0, 0x20
    stw r0, 0x12c(r3)
lbl_8003A038:
    cmplwi r23, 0x0
    beq lbl_8003A058
    lwz r3, 0x0(r28)
    mr r5, r25
    lwz r4, 0x0(r30)
    mr r6, r23
    addi r7, r1, 0x18
    bl damage_stuff
lbl_8003A058:
    cmplwi r22, 0x0
    beq lbl_8003A078
    lwz r3, 0x0(r30)
    mr r5, r24
    lwz r4, 0x0(r28)
    mr r6, r22
    addi r7, r1, 0x8
    bl damage_stuff
lbl_8003A078:
    lwz r30, 0xc(r30)
lbl_8003A07C:
    cmplwi r30, 0x0
    bne lbl_80039B2C
lbl_8003A084:
    addi r21, r21, 0x4
    addi r31, r31, 0x1
lbl_8003A08C:
    cmpwi r31, 0x4
    blt lbl_80039B18
    lwz r28, 0xc(r28)
lbl_8003A098:
    cmplwi r28, 0x0
    bne lbl_80039B0C
    addi r20, r20, 0x1
    addi r19, r19, 0x4
    cmpwi r20, 0x4
    addi r17, r17, 0x4
    blt lbl_80039B00
    lmw r16, 0x40(r1)
    li r3, 0x1
    lwz r0, 0x84(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void fn_8003A0CC() {
    nofralloc
    blr
}

asm void fn_8003A0D0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    li r0, -0x1
    stw r31, 0xc(r1)
    mr r31, r3
    stw r0, 0x15c(r3)
    li r3, 0x0
    stw r3, 0x160(r31)
    sth r3, 0x164(r31)
    sth r3, 0x166(r31)
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_8003A110
    stw r3, 0x16c(r31)
    stw r3, 0x170(r31)
lbl_8003A110:
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0x174(r31)
    mr r3, r31
    bl fn_8003A1B4
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8003A138() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r0, 0x87c(r3)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_8003A1A4
    lwz r4, 0x830(r3)
    cmpwi r4, -0x1
    beq lbl_8003A1A4
    rlwinm r0, r4, 0, 20, 23
    cmpwi r0, 0xb00
    bne lbl_8003A190
    lwz r7, 0x844(r3)
    li r3, 0x300
    li r5, 0x7f00
    li r6, 0x0
    subi r0, r7, 0xb
    li r7, 0x0
    slwi r0, r0, 8
    add r4, r4, r0
    bl sound_queue_add
    b lbl_8003A1A4
lbl_8003A190:
    li r3, 0x30a
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
lbl_8003A1A4:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8003A1B4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r4, 0x2
    stw r0, 0x14(r1)
    lwz r3, 0x168(r3)
    bl fn_80067C50
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8003A1DC() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r6
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    mr r29, r5
    li r5, 0x1
    stw r28, 0x10(r1)
    mr r28, r3
    bl fn_8004189C
    lwz r4, 0x2c8(r28)
    lwz r0, 0x1b0(r28)
    mullw r4, r4, r29
    add r0, r0, r3
    slwi r0, r0, 16
    srawi r3, r4, 7
    addze r29, r3
    srawi r0, r0, 16
    stw r0, 0x1f0(r30)
    lwz r0, 0x2c0(r28)
    cmpwi r0, 0x0
    bne lbl_8003A248
    li r0, 0x4000
    stw r0, 0x2c0(r28)
lbl_8003A248:
    lwz r5, 0x140(r28)
    li r0, -0x1
    mr r3, r28
    li r4, 0x1e
    oris r5, r5, 0x4000
    stw r5, 0x140(r28)
    stw r0, 0x15c(r28)
    bl fn_8003D6CC
    slwi r3, r29, 7
    lis r0, 0x4330
    addi r3, r3, 0x500
    stw r0, 0x8(r1)
    xoris r0, r3, 0x8000
    lfd f2, lbl_80278768(r2)
    stw r0, 0xc(r1)
    lfs f0, lbl_802787B8(r2)
    lfd f1, 0x8(r1)
    lfs f3, lbl_802787B4(r2)
    fsubs f2, f1, f2
    lfd f4, lbl_80278758(r2)
    lfs f1, lbl_80278770(r2)
    fdivs f0, f2, f0
    fmuls f0, f3, f0
    fmul f0, f4, f0
    frsp f0, f0
    stfs f0, 0x1f4(r30)
    lfs f0, 0x1f4(r30)
    fcmpu cr0, f1, f0
    beq lbl_8003A2C4
    lfs f0, lbl_802787BC(r2)
    stfs f0, 0x1f8(r30)
lbl_8003A2C4:
    lfs f0, lbl_80278770(r2)
    lfs f1, 0x1f4(r30)
    fcmpu cr0, f0, f1
    beq lbl_8003A32C
    fcmpo cr0, f1, f0
    bge lbl_8003A2E0
    stfs f0, 0x1f4(r30)
lbl_8003A2E0:
    lwz r3, 0x858(r30)
    lis r0, 0x4330
    stw r0, 0x8(r1)
    xoris r0, r3, 0x8000
    lfs f3, lbl_802787C0(r2)
    stw r0, 0xc(r1)
    lfs f0, 0x1f4(r30)
    lfd f2, lbl_80278768(r2)
    lfd f1, 0x8(r1)
    fmuls f3, f3, f0
    lfd f0, lbl_802787C8(r2)
    fsubs f1, f1, f2
    fdivs f1, f3, f1
    stfs f1, 0x1f4(r30)
    lfs f1, 0x1f4(r30)
    fcmpo cr0, f1, f0
    ble lbl_8003A32C
    lfs f0, lbl_802787D0(r2)
    stfs f0, 0x1f4(r30)
lbl_8003A32C:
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

#else
/* RKO (03/10/26 14:48) — T5.51: C del port de code_800376b0.c, escrito desde el asm de GNT4. Personajes de combate (ChrP,
 * include/game/chr.h) por desplazamiento con CU32/CS32/CF32 y las 4 listas de equipo de lbl_802261C8 (centinela → +0xC
 * primer nodo; nodo +0x0 personaje, +0xC siguiente). El personaje de un nodo se relee en cada uso, como el asm (NCHR). */
#include "game/chr.h"
#include "guest/ppcfp.h"
#include <math.h>

/* vectores locales gf32[4] (big-endian) pasados a callees void*: el aviso de orden de escalares no aplica */
#pragma GCC diagnostic ignored "-Wscalar-storage-order"

#define CU32(c, o) (((gu32*)((u8*)(c) + (o)))->v)
#define CS32(c, o) (((gs32*)((u8*)(c) + (o)))->v)
#define CS16(c, o) (((gs16*)((u8*)(c) + (o)))->v)
#define CF32(c, o) (((gf32*)((u8*)(c) + (o)))->v)
#define NCHR(n) DP(u8, CU32(n, 0x0))                                  /* nodo de equipo → personaje */
#define NNEXT(n) DP(u8, CU32(n, 0xC))                                 /* nodo siguiente */
#define TEAM_FIRST(t) DP(u8, CU32(DP(u8, lbl_802261C8[t].v), 0xC))    /* primer nodo del equipo t */
#define SLOTS170(c) DP(u8, CU32(DP(u8, CU32(c, 0x170)), 0x3C))        /* entradas (0x40 B) del nodo de +0x170 */
#define SLOTS110(c) DP(u8, CU32(DP(u8, CU32(c, 0x110)), 0x3C))        /* huecos (0xB4 B) del modelo de +0x110 */
#define JOBJ0(c) CU32(DP(u8, CU32(DP(u8, CU32(c, 0x110)), 0x3C)), 0xA8)   /* JObj del hueco 0 del modelo (dirección) */

extern gu32 lbl_802261C8[4];        /* cabezas de las 4 listas de equipo (ChrNode) */
extern char lbl_801FE750[];         /* formato del volcado de depuración */
extern const gf32 lbl_80278738;     /* 5.0 */
extern const gf32 lbl_8027873C;     /* 1.0 */
extern const gf32 lbl_80278740;     /* 182.04 (unidades de ángulo por grado) */
extern const gf32 lbl_80278744;     /* π/180 */
extern const gf32 lbl_80278748;     /* 6.0 */
extern const gf32 lbl_8027874C;     /* 0.01 */
extern const gf64 lbl_80278750;     /* 5.0 */
extern const gf64 lbl_80278758;     /* 0.1 */
extern const gf32 lbl_80278760;     /* 0.5 */
extern const gf32 lbl_80278764;     /* 0.2 */
extern const gf32 lbl_80278770;     /* 0.0 */
extern const gf64 lbl_80278778;     /* 20.0 */
extern const gf32 lbl_80278780;     /* 0.15 */
extern const gf32 lbl_80278784;     /* 0.45 */
extern const gf32 lbl_80278788;     /* 0.75 */
extern const gf32 lbl_80278798;     /* 1e-5 */
extern const gf32 lbl_8027879C;     /* -2.0 */
extern const gf64 lbl_80278790;     /* 0.001 (doble) */
extern const gf32 lbl_802787A0;     /* -0.2 */
extern const gf32 lbl_802787A4;     /* -1.0 */
extern const gf32 lbl_802787A8;     /* 1.05 */
extern const gf32 lbl_802787AC;     /* 0.9 */
extern const gf32 lbl_802787B0;     /* 0.1 */
extern const gf32 lbl_802787B4;     /* 100.0 */
extern const gf32 lbl_802787B8;     /* 32768.0 */
extern const gf32 lbl_802787BC;     /* 0.8125 */
extern const gf32 lbl_802787C0;     /* 500.0 */
extern const gf64 lbl_802787C8;     /* 7.5 */
extern const gf32 lbl_802787D0;     /* 7.5 */

static u8* t551_menu(void) { return (u8*)&lbl_802233A8; }   /* MenuCursor por bytes (evita -Warray-bounds) */

void fn_8006764C(u32 mask, u32 excl, u32 color, void* list);
void fn_800676DC(void* node, u32 color);
u32 fn_8003D548(void* a, void* b);
void fn_8008808C(f32* src, f32* dst);
void fn_800880B8(f32* src, f32* dst);
void fn_8007BCD8(s32 a, f32* m, u32 color, f32 x, f32 y);
void fn_8007BD98(s32 a, f32* m, u32 color, f32 x, f32 y);
void fn_8007BAB4(s32 a, f32* m, u32 c1, u32 c2, f32 x);
f32 fn_80087FF4(u32 mode, f32 x);
void PSMTXRotRad(f32* m, char axis, f32 rad);
void PSMTXConcat(const f32* a, const f32* b, f32* ab);
void fn_8010D7BC(void* c);
void fn_80067C50(u8* node, int mode);
s32 fn_8002A0F4(s32 team, s32 a, u32 mask);
u32 fn_8006B114(void* a, void* b, void* e);
f32 fn_8003CA2C(void* node);
void GLIB_DPrintf(char* fmt, ...);
void fn_8003CB3C(void* c, s32 x);
u32 fn_8003C6E4(void* a, void* b, void* v);
s32 counter_hit_check(void* a, void* b);
void fn_8001E990(s32 x, s32 y);
void fn_800883BC(s32 id, void* v, void* w, f32 s, f32 a, f32 b);
u32 fn_8003A1DC(void* a, void* b, s32 k, u32 hit, void* v);
void fn_801130D0(void* c, void* v, s32 n, f32 a, f32 b);
s32 sound_queue_add(s32 id, s32 snd, s32 vol, s32 delay, s32 extra);
u32 fn_8003C7DC(void* a, void* b, void* v);
u32 fn_8003DA84(void* a, void* b);
void damage_stuff(void* a, void* b, s32 k, u32 hit, void* v);
s32 fn_8002B6D8(void);
f32 check_chrs_touching(void* a, void* b);
f32 PSVECMag(const void* v);
s32 fn_8004189C(void* a, void* b, s32 x);
void fn_80065500(u8* m, gf32* v);
void fn_800651D8(u8* m);
s32 fn_80038A10(void* a, void* b, gf32* v);
void fn_80038828(void* na, void* nb, gf32* v);
void fn_80038988(void* n, gf32* v);
int fn_8002B498(ChrNode* head);
f32 fn_80041B18(void* a, void* b, s32 x);
f32 fn_80062090(void);
void fn_8003D6CC(void* c, s32 x);
void fn_8003A1B4(void* c);
void fn_80067B10(void* node, s32 mode, u32 mask);
u32 fn_8006B5AC(void* node, s32 i, s32 a, s32 b, void* list);
f32 fn_80067444(void* list); /* RKO (07/11/26 13:56) — T7.12b (A): f32, como su definición (model1.c); con void, en i386 el float se quedaba en la pila del x87 */
s32 fn_800D0E68(void);
s32 MATH_vec_zx_atan2(void* v);
s32 fn_8003779C(u32 a, u32 b);
void* fn_8003FF30(void* base, s32 x);
void fn_80059284(void);        /* el asm le pasa 0 y +0x20 del trabajo, que no lee */
s32 fn_80052C00(u8* c);
void fn_8004E8F0(void);        /* solo blr (el asm le pasa un PlayerCfg y 0) */

/* RKO (03/10/26 14:48) — T5.51: HUD de depuración de colisiones de un personaje. El nivel sale del MenuCursor según su
 * puerto (+0x4 → +0x1C…+0x22); el jugador 0 además resalta grupos de nodos de lbl_80228F28+0x18 según +0x30. Bit 0:
 * resalta el nodo de +0x168 si fn_8003D548 (¿golpe al rival?), y dibuja ejes y círculos con la matriz del hueco 0 y los
 * ángulos +0x1B0+0x2B8 (Y) y 0x4000-+0x2C0 (X) cuantizados por fn_80087FF4; bits 1/2: nodos de +0x16C/+0x170.
 * Los punteros que el asm solo pasa a los callees (sin leerlos) van con GP_RAW, sin comprobar la ventana. */
void game_display_touch_update(void* cp) {
    u8* c = (u8*)cp;
    u8* mc = t551_menu();
    s32 port = CS32(c, 0x4);
    s32 lv = 0;
    gf32 my[12], mx[12], m[12];   /* sp+0x38, sp+0x8, sp+0x68 */
    f32 r, w;

    if (port == 0) lv = CS16(mc, 0x1C);
    if (port == 1) lv = CS16(mc, 0x1E);
    if (port == 2) lv = CS16(mc, 0x20);
    if (port == 3) lv = CS16(mc, 0x22);
    if (port == 0) {
        if (CS16(mc, 0x30) & 1) fn_8006764C(2, 0, 0x408080C8, lbl_80228F28 + 0x18);
        if (CS16(mc, 0x30) & 2) fn_8006764C(0x1000, 0, 0x808040C8, lbl_80228F28 + 0x18);
        if (CS16(mc, 0x30) & 4) fn_8006764C(4, 0, 0x808080C8, lbl_80228F28 + 0x18);
    }
    if (lv == 0) return;
    if (lv & 1) {
        if (fn_8003D548(c, GP_RAW(void, CU32(c, 0x40))) != 0) fn_800676DC(GP_RAW(void, CU32(c, 0x168)), 0xFF4040C8);
        fn_8008808C(GP_RAW(f32, JOBJ0(c) + 0x44), (f32*)m);   /* el asm solo suma 0x44: sin comprobar la ventana */
        fn_8007BCD8(0, (f32*)m, 0xFF0000C8, lbl_80278738.v, lbl_8027873C.v);
        r = fn_80087FF4(2, -((f32)(s32)((u32)CS32(c, 0x1B0) + (u32)CS32(c, 0x2B8)) / lbl_80278740.v));
        PSMTXRotRad((f32*)my, 'y', lbl_80278744.v * r);
        r = fn_80087FF4(2, (f32)(s32)(0x4000u - CU32(c, 0x2C0)) / lbl_80278740.v);
        PSMTXRotRad((f32*)mx, 'x', lbl_80278744.v * r);
        PSMTXConcat((f32*)my, (f32*)mx, (f32*)mx);
        fn_800880B8((f32*)m, (f32*)my);
        fn_800880B8((f32*)m, (f32*)mx);
        fn_8007BD98(0, (f32*)my, 0x00FF00C8, lbl_80278748.v, lbl_8027874C.v);
        /* fmadd en doble (0.1 · x + 5.0) y frsp */
        w = PPC_FRSP(PPC_FMADD(lbl_80278758.v, (f32)CS32(c, 0x2C8), lbl_80278750.v));
        fn_8007BCD8(0, (f32*)mx, 0x00FF00C8, PPC_FRSP(PPC_FMADD(lbl_80278758.v, (f32)CS32(c, 0x2BC), lbl_80278750.v)),
                    lbl_8027873C.v);
        fn_8007BCD8(0, (f32*)mx, 0x0000FFC8, w, lbl_80278760.v);
        fn_8007BAB4(0, (f32*)m, 0x404040C8, 0x808080C8, lbl_80278764.v);
        fn_8010D7BC(c);
    }
    if (lv & 2) fn_800676DC(GP_RAW(void, CU32(c, 0x16C)), 0x4040FFC8);
    if (lv & 4) fn_800676DC(GP_RAW(void, CU32(c, 0x170)), 0x40FF40C8);
}

/* RKO (03/10/26 14:48) — T5.51: volcado de depuración de +0x15C, +0x160, +0x164 y +0x166 (s16) */
void fn_8003807C(void* cp, s32 x) {
    u8* c = (u8*)cp;

    (void)x;
    GLIB_DPrintf(lbl_801FE750, CU32(c, 0x15C), CU32(c, 0x160), (s32)CS16(c, 0x164), (s32)CS16(c, 0x166));
}

/* RKO (03/10/26 14:48) — T5.51: máximo de fn_8003CA2C (0 si no hay ninguno) sobre las entradas de colisión de a
 * (+0x170: +0x34 cuenta, +0x3C tabla de 0x40 B) que tocan el nodo de b; las que tocan marcan 0x00800000 en +0x12C de
 * los dos. fcmpo + bge: solo sube si best < f (con NaN no). */
f32 check_chrs_touching(void* ap, void* bp) {
    u8* a = (u8*)ap;
    u8* b = (u8*)bp;
    f32 best = lbl_80278770.v;
    s32 i;
    u32 off;

    for (i = 0, off = 0;; i++, off += 0x40) {
        u8* na = DP(u8, CU32(a, 0x170));
        u8* e;
        f32 f;

        if (!(i < CS32(na, 0x34))) break;
        e = DP(u8, CU32(na, 0x3C) + off);
        if (CU32(e, 0x0) & 3) continue;
        if (fn_8006B114(GP_RAW(void, CU32(b, 0x170)), na, e) == 0) continue;
        CU32(a, 0x12C) |= 0x00800000;
        CU32(b, 0x12C) |= 0x00800000;
        f = fn_8003CA2C(GP_RAW(void, CU32(b, 0x170)));
        if (best < f) best = f;
    }
    return best;
}

/* RKO (03/10/26 14:48) — T5.51: fn_80067C50(nodo de +0x170, 1) y bit 0 en las 5 primeras entradas de colisión */
void fn_800398C4(void* cp, s32 x) {
    u8* c = (u8*)cp;

    (void)x;
    fn_80067C50(DP(u8, CU32(c, 0x170)), 1);
    CU32(SLOTS170(c), 0x0) |= 1;
    CU32(SLOTS170(c), 0x40) |= 1;
    CU32(SLOTS170(c), 0x80) |= 1;
    CU32(SLOTS170(c), 0xC0) |= 1;
    CU32(SLOTS170(c), 0x100) |= 1;
}

/* RKO (03/10/26 14:48) — T5.51: por cada personaje de los 4 equipos: limpia 0x20000000 de +0x12C (salvo con 0x48000
 * en +0x128 o 0x04000000 en +0x12C) y 0x40002000 (salvo con 0x10000000 en +0x128 o 0x02000000 en +0x12C); si
 * fn_8002A0F4(i, 2, 0x60000000) no da nada para ningún equipo i distinto del suyo (+0x970), pone a 0 +0x164/+0x166. */
void fn_8003995C(void) {
    s32 t, i, found;
    u8* n;

    for (t = 0; t < 4; t++) {
        for (n = TEAM_FIRST(t); n != NULL; n = NNEXT(n)) {
            u8* c = NCHR(n);

            if (!(CU32(c, 0x128) & 0x48000)) {
                u32 f = CU32(c, 0x12C);

                if (!(f & 0x04000000)) CU32(c, 0x12C) = f & ~0x20000000u;
            }
            c = NCHR(n);
            if (!(CU32(c, 0x128) & 0x10000000)) {
                u32 f = CU32(c, 0x12C);

                if (!(f & 0x02000000)) CU32(c, 0x12C) = f & 0xBFFFDFFFu;
            }
            found = 0;
            for (i = 0; i < 4; i++) {
                if (CU32(NCHR(n), 0x970) != lbl_802261C8[i].v && fn_8002A0F4(i, 2, 0x60000000) != 0) {
                    found = 1;
                    break;
                }
            }
            if (found == 0) {
                CS16(NCHR(n), 0x164) = 0;
                CS16(NCHR(n), 0x166) = 0;
            }
        }
    }
}

/* RKO (03/10/26 14:48) — T5.51: efectos del choque de golpes: 3 partículas con escala 0.1·(2p), 0.1·(p/2) y 0.1·p
 * (fmul en doble + frsp) */
static void t551_clash_fx(s32 p, void* va, void* vb) {
    fn_800883BC(0x1000, va, vb, PPC_FRSP(lbl_80278758.v * (f64)(f32)(s32)((u32)p << 1)), lbl_802787A8.v,
                lbl_802787A8.v);
    fn_800883BC(0x413, va, vb, PPC_FRSP(lbl_80278758.v * (f64)(f32)(p >> 1)), lbl_802787AC.v, lbl_802787AC.v);
    fn_800883BC(0x181, va, vb, PPC_FRSP(lbl_80278758.v * (f64)(f32)p), lbl_802787AC.v, lbl_802787AC.v);
}

/* fuerza de un golpe: +0x2BC · k / 128 (mullw; srawi + addze = división con signo hacia 0) */
static s32 t551_pow(u8* c, s32 k) { return (s32)((u32)CS32(c, 0x2BC) * (u32)k) / 128; }

/* compañero (+0x974 → nodo +0x4 → personaje) de un personaje con 0x01000000: también 0x20 en +0x12C */
static void t551_partner_clash(u8* c) {
    if (CU32(c, 0x0) & 0x01000000) {
        u8* p = DP(u8, CU32(DP(u8, CU32(c, 0x974)), 0x4));

        if (p != NULL) CU32(NCHR(p), 0x12C) |= 0x20;
    }
}

/* RKO (03/10/26 14:48) — T5.51: golpes entre personajes de equipos distintos (pares de equipos t < u). Primero, 0x2002
 * en +0x12C de los que tienen 0x00800000 en +0x128 y fn_8003CB3C de todos. Por cada par (a, b): si los dos se golpean
 * (fn_8003D548) sin 0x10000 en +0x14C y fn_8003C6E4 confirma, choque: +0x870 = 25, fuerza (pa + pb)·3 (mínimo 25),
 * temblor, efectos, fn_8003A1DC, sonido 0x21F y 0x20 en +0x12C (también al compañero); los golpes se anulan. Si no,
 * cada golpe que confirma fn_8003C7DC deja fn_8003DA84 en +0x140 del otro; si al final los dos siguen (y sin 0x10000),
 * es un choque con +0x15C = -1 y sin daño; si no, damage_stuff. Devuelve 1. */
s32 fn_80039A7C(void* self, s32 x) {
    s32 t, u, ca = 0, cb = 0, pa = 0, pb = 0, p;
    u32 ha, hb;
    u8 *n, *na, *nb;
    gf32 va[4], vb[4];   /* sp+0x18, sp+0x8 */

    (void)x;
    for (t = 0; t < 4; t++) {
        for (n = TEAM_FIRST(t); n != NULL; n = NNEXT(n)) {
            u8* c = NCHR(n);

            if (CU32(c, 0x128) & 0x00800000) CU32(c, 0x12C) |= 0x2002;
            fn_8003CB3C(NCHR(n), 0);
        }
    }
    /* (ca, cb, pa y pb: el asm solo los usa en la vuelta en que los calcula) */
    for (t = 0; t < 4; t++) {
        for (na = TEAM_FIRST(t); na != NULL; na = NNEXT(na)) {
            for (u = t; u < 4; u++) {
                if (t == u) continue;
                for (nb = TEAM_FIRST(u); nb != NULL; nb = NNEXT(nb)) {
                    ha = fn_8003D548(NCHR(na), NCHR(nb));
                    hb = fn_8003D548(NCHR(nb), NCHR(na));
                    if (ha != 0 && hb != 0 && !(CU32(NCHR(na), 0x14C) & 0x10000) &&
                        !(CU32(NCHR(nb), 0x14C) & 0x10000) && fn_8003C6E4(NCHR(na), NCHR(nb), va) != 0) {
                        u8* a;
                        s32 a2bc, b2bc;

                        ca = counter_hit_check(NCHR(na), NCHR(nb));
                        cb = counter_hit_check(NCHR(nb), NCHR(na));
                        a = NCHR(na);
                        b2bc = CS32(NCHR(nb), 0x2BC);
                        a2bc = CS32(a, 0x2BC);
                        CS32(a, 0x870) = 0x19;
                        CS32(NCHR(nb), 0x870) = 0x19;
                        pa = (s32)((u32)a2bc * (u32)ca) / 128;
                        pb = (s32)((u32)b2bc * (u32)cb) / 128;
                        p = (s32)(((u32)pa + (u32)pb) * 3u);
                        if (p < 0x19) p = 0x19;
                        fn_8001E990(p, 4);
                        t551_clash_fx(p, va, NULL);
                        fn_8003A1DC(NCHR(na), NCHR(nb), ca, ha, va);
                        fn_8003A1DC(NCHR(nb), NCHR(na), cb, hb, va);
                        fn_801130D0(self, va, 0x20, lbl_8027873C.v, lbl_802787B0.v);
                        sound_queue_add(0x300, 0x21F, 0x7F00, 0, 0);
                        hb = 0;
                        ha = 0;
                        CU32(NCHR(na), 0x12C) |= 0x20;
                        CU32(NCHR(nb), 0x12C) |= 0x20;
                        t551_partner_clash(NCHR(na));
                        t551_partner_clash(NCHR(nb));
                    }
                    if (ha != 0) {
                        ha = fn_8003C7DC(NCHR(na), NCHR(nb), va);
                        if (ha != 0) {
                            u32 r = fn_8003DA84(NCHR(na), NCHR(nb));

                            CU32(NCHR(nb), 0x140) = r;
                            ca = counter_hit_check(NCHR(na), NCHR(nb));
                            pa = t551_pow(NCHR(na), ca);
                        }
                    }
                    if (hb != 0) {
                        hb = fn_8003C7DC(NCHR(nb), NCHR(na), vb);
                        if (hb != 0) {
                            u32 r = fn_8003DA84(NCHR(nb), NCHR(na));

                            CU32(NCHR(na), 0x140) = r;
                            cb = counter_hit_check(NCHR(nb), NCHR(na));
                            pb = t551_pow(NCHR(nb), cb);
                        }
                    }
                    {
                        u8* a = NCHR(na);

                        if (!(CU32(a, 0x14C) & 0x10000) && !(CU32(NCHR(nb), 0x14C) & 0x10000) && ha != 0 && hb != 0) {
                            hb = 0;
                            ha = 0;
                            CS32(a, 0x870) = 0x19;
                            p = (s32)(((u32)pa + (u32)pb) * 3u);
                            CS32(NCHR(nb), 0x870) = 0x19;
                            CS32(NCHR(na), 0x15C) = -1;
                            CS32(NCHR(nb), 0x15C) = -1;
                            if (p < 0x19) p = 0x19;
                            fn_8001E990(p, 4);
                            t551_clash_fx(p, va, vb);
                            fn_8003A1DC(NCHR(na), NCHR(nb), ca, 0, va);
                            fn_8003A1DC(NCHR(nb), NCHR(na), cb, 0, vb);
                            fn_801130D0(self, va, 0x20, lbl_8027873C.v, lbl_802787B0.v);
                            sound_queue_add(0x300, 0x21F, 0x7F00, 0, 0);
                            CU32(NCHR(na), 0x12C) |= 0x20;
                            CU32(NCHR(nb), 0x12C) |= 0x20;
                        }
                    }
                    if (ha != 0) damage_stuff(NCHR(na), NCHR(nb), ca, ha, va);
                    if (hb != 0) damage_stuff(NCHR(nb), NCHR(na), cb, hb, vb);
                }
            }
        }
    }
    return 1;
}

#define MODELP(n) GP_RAW(u8, CU32(NCHR(n), 0x110))   /* modelo del personaje de un nodo (el asm solo lo pasa) */
#define V3SET(d, a, b, c) ((d)[0].v = (a), (d)[1].v = (b), (d)[2].v = (c))

/* |k| como el asm (srawi 31; xor; subf): |0x80000000| sigue siendo negativo */
static s32 t551_abs(s32 k) {
    u32 s = (u32)(k >> 31);

    return (s32)(((u32)k ^ s) - s);
}

/* RKO (03/10/26 15:10) — T5.51: separación de personajes de equipos distintos que se tocan (pares t < u, vivos: +0x868
 * = 0 y sin el bit 4 de +0x150; a sin 0x200 en +0x854). Se saltan los que tienen 0x200000 o 2 en +0x130 o b con 0x200
 * en +0x854. Si alguno está en guardia (0x30000 de +0x128 sin 0x08000000) se limpia el bit 0 de la entrada 6 de
 * colisión de los dos, salvo excepciones con más de 2 vivos (bit 0x10 de +0x0: 0x40000 o guardia sin 0x80 en +0x12C);
 * si no, se pone. Pesos: 1 a quien tenga 0x8000 en +0x12C o, si nadie, +0x858. Con check_chrs_touching = d > 0, el
 * empuje: si alguno tiene 0x80000 en +0x128 y la distancia (+0x19C/+0x1A4) no es vertical, a lo largo de la
 * diferencia de posiciones normalizada (con 1e-5 si mide 0); si no, en X/Z según los JObj del hueco 0 (+0x6C, -+0x4C),
 * con el peso del otro negado si fn_8004189C da |ángulo| > 0x4000; agarres (0x40000000 / 0x100000 con +0x954/+0x958),
 * 0x40100000 y el bit 8 de +0x134 dejan quieto a uno. Se aplica con fn_80065500 + fn_800651D8 al modelo de +0x110. */
void fn_80039048(void* cp, s32 x) {
    s32 nlive = fn_8002B6D8();
    s32 t, u, k;
    u8 *n, *na, *nb;
    gf32 dv[3], fa[3], fb[3];   /* sp+0x20, sp+0x14, sp+0x8 */

    (void)cp;
    (void)x;
    for (t = 0; t < 4; t++) {
        for (n = TEAM_FIRST(t); n != NULL; n = NNEXT(n)) CU32(NCHR(n), 0x12C) &= ~0x00800000u;
    }
    for (t = 0; t < 4; t++) {
        for (na = TEAM_FIRST(t); na != NULL; na = NNEXT(na)) {
            u8* a = NCHR(na);

            if (CS32(a, 0x868) != 0 || (CU32(a, 0x150) & 4) || (CU32(a, 0x854) & 0x200)) continue;
            for (u = t; u < 4; u++) {
                if (t == u) continue;
                for (nb = TEAM_FIRST(u); nb != NULL; nb = NNEXT(nb)) {
                    u8* b = NCHR(nb);
                    u32 a128, f, ua;
                    f32 wa, wb, ws, d, q, s;

                    if (CS32(b, 0x868) != 0 || (CU32(b, 0x150) & 4)) continue;
                    a = NCHR(na);
                    {
                        u32 a130 = CU32(a, 0x130), b130;

                        if (a130 & 0x200000) continue;
                        b130 = CU32(b, 0x130);
                        if (b130 & 0x200000) continue;
                        if ((a130 & 2) || (b130 & 2)) continue;
                    }
                    if (CU32(b, 0x854) & 0x200) continue;
                    a128 = CU32(a, 0x128);
                    if (((a128 & 0x30000) && !(a128 & 0x08000000)) ||
                        (((f = CU32(b, 0x128)) & 0x30000) && !(f & 0x08000000))) {
                        if ((CU32(b, 0x0) & 0x10) && nlive > 2) {
                            f = CU32(b, 0x128);
                            if ((f & 0x40000) || ((f & 0x30000) && !(f & 0x08000000) && !(CU32(b, 0x12C) & 0x80))) continue;
                        }
                        if ((CU32(a, 0x0) & 0x10) && nlive > 2) {
                            if ((a128 & 0x40000) || ((a128 & 0x30000) && !(a128 & 0x08000000) && !(CU32(a, 0x12C) & 0x80)))
                                continue;
                        }
                        CU32(SLOTS170(a), 0x180) &= ~1u;
                        CU32(SLOTS170(NCHR(nb)), 0x180) &= ~1u;
                    } else {
                        CU32(SLOTS170(a), 0x180) |= 1;
                        CU32(SLOTS170(NCHR(nb)), 0x180) |= 1;
                    }
                    a = NCHR(na);
                    {
                        u32 a8000 = CU32(a, 0x12C) & 0x8000;

                        wa = lbl_80278770.v;
                        wb = wa;
                        if (a8000 != 0 || (CU32(NCHR(nb), 0x12C) & 0x8000)) {
                            if (a8000 != 0) wa = lbl_8027873C.v;
                            if (CU32(NCHR(nb), 0x12C) & 0x8000) wb = lbl_8027873C.v;
                        } else {
                            wa = (f32)CS32(a, 0x858);
                            wb = (f32)CS32(NCHR(nb), 0x858);
                        }
                    }
                    ws = wb + wa;
                    CU32(SLOTS170(a), 0x140) |= 1;
                    CU32(SLOTS170(NCHR(nb)), 0x140) |= 1;
                    d = check_chrs_touching(NCHR(na), NCHR(nb));
                    if (!(d > lbl_80278770.v)) continue;   /* fcmpo + ble: sigue solo si d > 0 (con NaN no) */
                    ua = CU32(na, 0x0);
                    a = DP(u8, ua);
                    b = NCHR(nb);
                    dv[0].v = CF32(a, 0x19C) - CF32(b, 0x19C);
                    dv[1].v = CF32(a, 0x1A0) - CF32(b, 0x1A0);
                    dv[2].v = CF32(a, 0x1A4) - CF32(b, 0x1A4);
                    a128 = CU32(a, 0x128);
                    if (((a128 & 0x80000) || (CU32(b, 0x128) & 0x80000)) &&
                        (dv[0].v != lbl_80278770.v || dv[2].v != lbl_80278770.v)) {
                        f32 m;

                        dv[1].v = lbl_80278770.v;
                        m = PSVECMag(dv);
                        if (lbl_80278770.v == m) {
                            dv[0].v = dv[0].v + lbl_80278798.v;
                            m = PSVECMag(dv);
                        }
                        m = lbl_8027873C.v / m;
                        V3SET(dv, dv[0].v * m, dv[1].v * m, dv[2].v * m);
                        q = wb / ws;
                        s = PPC_FRSP((f64)d * q);
                        q = wa / ws;
                        q = PPC_FRSP((f64)-d * q);
                        V3SET(fa, dv[0].v * s, dv[1].v * s, dv[2].v * s);
                        V3SET(fb, dv[0].v * q, dv[1].v * q, dv[2].v * q);
                    } else {
                        u8* j;

                        if (!(((a128 & 0x40000000) && CU32(a, 0x954) == CU32(nb, 0x0)) ||
                              ((a128 & 0x00100000) && CU32(a, 0x958) == CU32(nb, 0x0)))) {
                            if (a128 & 0x40100000) {
                                wa = ws;
                                wb = lbl_80278770.v;
                            }
                        }
                        if (CU32(a, 0x134) & 8) {
                            wa = ws;
                            wb = lbl_80278770.v;
                        }
                        b = NCHR(nb);
                        f = CU32(b, 0x128);
                        if (!(((f & 0x40000000) && CU32(b, 0x954) == ua) || ((f & 0x00100000) && CU32(b, 0x958) == ua))) {
                            if (f & 0x40100000) {
                                wb = ws;
                                wa = lbl_80278770.v;
                            }
                        }
                        if (CU32(b, 0x134) & 8) {
                            wb = ws;
                            wa = lbl_80278770.v;
                        }
                        dv[0].v = CF32(DP(u8, JOBJ0(a)), 0x6C);
                        dv[1].v = lbl_80278770.v;
                        dv[2].v = -CF32(DP(u8, JOBJ0(NCHR(na))), 0x4C);
                        k = fn_8004189C(NCHR(na), NCHR(nb), 1);
                        if (t551_abs(k) > 0x4000) wb = wb * lbl_802787A4.v;
                        s = PPC_FRSP((f64)d * (wb / ws));
                        V3SET(fa, dv[0].v * s, dv[1].v * s, dv[2].v * s);
                        j = DP(u8, JOBJ0(NCHR(nb)));
                        dv[0].v = CF32(j, 0x6C);
                        dv[1].v = lbl_80278770.v;
                        dv[2].v = -CF32(j, 0x4C);
                        k = fn_8004189C(NCHR(nb), NCHR(na), 1);
                        if (t551_abs(k) > 0x4000) wa = wa * lbl_802787A4.v;
                        s = PPC_FRSP((f64)d * (wa / ws));
                        V3SET(fb, dv[0].v * s, dv[1].v * s, dv[2].v * s);
                    }
                    a = NCHR(na);
                    if (!(CU32(a, 0x128) & 0x40100000) && !(CU32(a, 0x134) & 8)) {
                        fn_80065500(GP_RAW(u8, CU32(a, 0x110)), fa);
                        fn_800651D8(MODELP(na));
                    }
                    b = NCHR(nb);
                    if (!(CU32(b, 0x128) & 0x40100000) && !(CU32(b, 0x134) & 8)) {
                        fn_80065500(GP_RAW(u8, CU32(b, 0x110)), fb);
                        fn_800651D8(MODELP(nb));
                    }
                }
            }
        }
    }
}

/* RKO (03/10/26 15:10) — T5.51: contacto por equipos (pares t < u) con el escenario activo (GameCfg.sceneWork +0x3C).
 * Antes, en todos: quita 0x01000000 de +0x12C y los 3 bits bajos de +0x148. Si fn_8002B498 (vivos del equipo) es 0,
 * solo cuenta el primero del equipo t (y aunque esté «muerto»). Por cada par, fn_80038A10 da el empuje de cada uno (va,
 * vb); si se agarran mutuamente (0x40000000/0x100000 con +0x954/+0x958 cruzados) los dos reciben va + vb. Si no y
 * nadie está agarrado (0x40100000) ni muerto (+0x868) y fn_80041B18 < 20: si quien empuja tiene 0x8000 en +0x128 o
 * 0x00800000 en +0x12C (salvo 0x8000 en +0x0 frente a 0x10000 del otro), reparto: quien tiene 0x8000 en +0x128 recibe
 * su empuje entero; si no, su empuje más el del otro escalado (0.15 / 0.45 / 0.75 según 0x8000, 0x800 y 0x04000000 del
 * otro) y fn_80038828. Si no, cada empuje con fn_80038828 y luego al modelo. Los callees de la TU reciben NODOS. */
void fn_800380BC(void* cp, s32 x) {
    s32 t, u, alive;
    u8 *n, *na, *nb;
    gf32 va[3], vb[3], vs[3];   /* sp+0x14, sp+0x8, sp+0x20 */

    (void)cp;
    (void)x;
    for (t = 0; t < 4; t++) {
        for (n = TEAM_FIRST(t); n != NULL; n = NNEXT(n)) {
            CU32(NCHR(n), 0x12C) &= ~0x01000000u;
            CU32(NCHR(n), 0x148) &= ~7u;
        }
    }
    if (CU32(DP(u8, lbl_802261D8.sceneWork), 0x3C) == 0) return;
    for (t = 0; t < 4; t++) {
        ChrNode* head = DP(ChrNode, lbl_802261C8[t].v);

        na = DP(u8, CU32(head, 0xC));
        alive = fn_8002B498(head);
        while (na != NULL) {
            if (alive != 0) {
                u8* a = NCHR(na);

                if (CS32(a, 0x868) != 0 || (CU32(a, 0x150) & 4)) {
                    na = NNEXT(na);
                    continue;
                }
            }
            for (u = t; u < 4; u++) {
                if (t == u) continue;
                for (nb = TEAM_FIRST(u); nb != NULL; nb = NNEXT(nb)) {
                    s32 ha, hb, mutual, push;
                    u32 ua, ub, f;
                    u8 *a, *b;

                    if (CU32(NCHR(nb), 0x150) & 4) continue;
                    V3SET(va, lbl_80278770.v, lbl_80278770.v, lbl_80278770.v);
                    V3SET(vb, lbl_80278770.v, lbl_80278770.v, lbl_80278770.v);
                    ha = fn_80038A10(NCHR(na), NCHR(nb), va);
                    hb = fn_80038A10(NCHR(nb), NCHR(na), vb);
                    if (ha == 0 && hb == 0) continue;
                    ua = CU32(na, 0x0);
                    a = DP(u8, ua);
                    f = CU32(a, 0x128);
                    mutual = 0;
                    ub = CU32(nb, 0x0);
                    if ((f & 0x40000000) && (CU32(DP(u8, ub), 0x128) & 0x00100000) && CU32(a, 0x954) != 0) {
                        if (CU32(a, 0x954) == ub && ua == CU32(DP(u8, ub), 0x958)) mutual = 1;
                    } else {
                        ub = CU32(nb, 0x0);
                        b = DP(u8, ub);
                        if ((CU32(b, 0x128) & 0x40000000) && (f & 0x00100000) && CU32(b, 0x954) != 0 &&
                            CU32(b, 0x954) == ua && ub == CU32(a, 0x958))
                            mutual = 1;
                    }
                    if (mutual != 0) {
                        V3SET(va, va[0].v + vb[0].v, va[1].v + vb[1].v, va[2].v + vb[2].v);
                        fn_80065500(MODELP(na), va);
                        fn_800651D8(MODELP(na));
                        fn_80038988(na, va);
                        fn_80065500(MODELP(nb), va);
                        fn_800651D8(MODELP(nb));
                        fn_80038988(nb, va);
                        continue;
                    }
                    push = 0;
                    if (!(f & 0x40100000) && !(CU32(NCHR(nb), 0x128) & 0x40100000) && CS32(a, 0x868) == 0 &&
                        CS32(NCHR(nb), 0x868) == 0) {
                        /* fcmpo + bge: sigue solo si la distancia < 20 (con NaN no) */
                        if ((f64)fn_80041B18(a, NCHR(nb), 1) < lbl_80278778.v) {
                            if (ha != 0) {
                                u8* p = NCHR(na);

                                push = 0;
                                if ((CU32(p, 0x128) & 0x8000) || (CU32(p, 0x12C) & 0x00800000)) push = 1;
                                if (push != 0 && (CU32(p, 0x0) & 0x8000) && (CU32(NCHR(nb), 0x0) & 0x10000)) push = 0;
                            }
                            if (hb != 0) {
                                u8* p = NCHR(nb);

                                push = 0;
                                if ((CU32(p, 0x128) & 0x8000) || (CU32(p, 0x12C) & 0x00800000)) push = 1;
                                if (push != 0 && (CU32(p, 0x0) & 0x8000) && (CU32(NCHR(na), 0x0) & 0x10000)) push = 0;
                            }
                        }
                    }
                    if (push != 0) {
                        if (ha == 0) V3SET(va, lbl_80278770.v, lbl_80278770.v, lbl_80278770.v);
                        if (hb == 0) V3SET(vb, lbl_80278770.v, lbl_80278770.v, lbl_80278770.v);
                        if (CU32(NCHR(na), 0x128) & 0x8000) {
                            fn_80065500(MODELP(na), va);
                            fn_800651D8(MODELP(na));
                        } else {
                            u32 g = CU32(NCHR(nb), 0x128);

                            if ((g & 0x8000) && (g & 0x800) && (g & 0x04000000)) {
                                f32 c = lbl_80278780.v;

                                V3SET(vs, vb[0].v * c, vb[1].v * c, vb[2].v * c);
                            } else if ((g & 0x8000) && (g & 0x800)) {
                                f32 c = lbl_80278784.v;

                                V3SET(vs, va[0].v * c, va[1].v * c, va[2].v * c);
                            } else {
                                f32 c = lbl_80278788.v;

                                V3SET(vs, vb[0].v * c, vb[1].v * c, vb[2].v * c);
                            }
                            V3SET(vs, vs[0].v + va[0].v, vs[1].v + va[1].v, vs[2].v + va[2].v);
                            fn_80065500(MODELP(na), vs);
                            fn_800651D8(MODELP(na));
                            fn_80038828(na, nb, vs);
                        }
                        if (CU32(NCHR(nb), 0x128) & 0x8000) {
                            fn_80065500(MODELP(nb), vb);
                            fn_800651D8(MODELP(nb));
                        } else {
                            u32 g = CU32(NCHR(na), 0x128);

                            if ((g & 0x8000) && (g & 0x800) && (g & 0x04000000)) {
                                f32 c = lbl_80278780.v;

                                V3SET(vs, va[0].v * c, va[1].v * c, va[2].v * c);
                            } else if ((g & 0x8000) && (g & 0x800)) {
                                f32 c = lbl_80278784.v;

                                V3SET(vs, vb[0].v * c, vb[1].v * c, vb[2].v * c);
                            } else {
                                f32 c = lbl_80278788.v;

                                V3SET(vs, va[0].v * c, va[1].v * c, va[2].v * c);
                            }
                            V3SET(vs, vs[0].v + vb[0].v, vs[1].v + vb[1].v, vs[2].v + vb[2].v);
                            fn_80065500(MODELP(nb), vs);
                            fn_800651D8(MODELP(nb));
                            fn_80038828(nb, na, vs);
                        }
                        continue;
                    }
                    if (ha != 0) {
                        fn_80038828(na, nb, va);
                        fn_80065500(MODELP(na), va);
                        fn_800651D8(MODELP(na));
                    }
                    if (hb != 0) {
                        fn_80038828(nb, na, vb);
                        fn_80065500(MODELP(nb), vb);
                        fn_800651D8(MODELP(nb));
                    }
                }
            }
            if (alive == 0) break;
            na = NNEXT(na);
        }
    }
}

/* RKO (03/10/26 15:25) — T5.51: empuje a los compañeros del nodo n (agarre): con 0x00800000 en +0x0 del personaje, al
 * de +0x8; si no, con 0x01000000, al de +0x4. Mueve su modelo (+0x110) por v. */
void fn_80038988(void* np, gf32* v) {
    u8* n = (u8*)np;
    u32 f = CU32(NCHR(n), 0x0);
    u8* p;

    if (f & 0x00800000) {
        p = DP(u8, CU32(n, 0x8));
        if (p == NULL) return;
    } else {
        if (!(f & 0x01000000)) return;
        p = DP(u8, CU32(n, 0x4));
        if (p == NULL) return;
    }
    fn_80065500(MODELP(p), v);
    fn_800651D8(MODELP(p));
}

/* RKO (03/10/26 15:25) — T5.51: el empuje v de a (nodo na) arrastra a quien a tiene agarrado: si a agarra (0x40000000,
 * +0x954 = p) a otro que no es b, que se deja agarrar (0x00100000) y cuyo +0x958 es a, o al revés (0x00100000, +0x958
 * con 0x40000000 y +0x954 = a), mueve el modelo de p y sus compañeros (fn_80038988 con el nodo de p). Si no, con
 * 0x01000000 en +0x0, +0x954 y 0x40000000, mueve el de +0x954 y los compañeros de a. */
void fn_80038828(void* nap, void* nbp, gf32* v) {
    u8* na = (u8*)nap;
    u8* nb = (u8*)nbp;
    u8* a = NCHR(na);
    u32 f = CU32(a, 0x128);
    u32 grab = f & 0x40000000;
    u32 p;

    if (grab != 0 && (p = CU32(a, 0x954)) != 0) {
        if (p != CU32(nb, 0x0) && (CU32(DP(u8, p), 0x128) & 0x00100000) && GADDR(a) == CU32(DP(u8, p), 0x958)) {
            fn_80065500(GP_RAW(u8, CU32(DP(u8, p), 0x110)), v);
            fn_800651D8(GP_RAW(u8, CU32(DP(u8, CU32(NCHR(na), 0x954)), 0x110)));
            fn_80038988(DP(void, CU32(DP(u8, CU32(NCHR(na), 0x954)), 0x974)), v);
            return;
        }
    } else if ((f & 0x00100000) && (p = CU32(a, 0x958)) != 0 && p != CU32(nb, 0x0) &&
               (CU32(DP(u8, p), 0x128) & 0x40000000) && GADDR(a) == CU32(DP(u8, p), 0x954)) {
        fn_80065500(GP_RAW(u8, CU32(DP(u8, p), 0x110)), v);
        fn_800651D8(GP_RAW(u8, CU32(DP(u8, CU32(NCHR(na), 0x958)), 0x110)));
        fn_80038988(DP(void, CU32(DP(u8, CU32(NCHR(na), 0x958)), 0x974)), v);
        return;
    }
    if ((CU32(a, 0x0) & 0x01000000) && (p = CU32(a, 0x954)) != 0 && grab != 0) {
        fn_80065500(GP_RAW(u8, CU32(DP(u8, p), 0x110)), v);
        fn_800651D8(GP_RAW(u8, CU32(DP(u8, CU32(NCHR(na), 0x954)), 0x110)));
        fn_80038988(DP(void, CU32(NCHR(na), 0x974)), v);
    }
}

#define SCN3C() DP(u8, CU32(DP(u8, lbl_802261D8.sceneWork), 0x3C))   /* objeto del escenario (se relee) */
static u8* t551_gs(void) { return (u8*)&lbl_8022342C; }   /* GameState por bytes: +0xAE0 vector de fn_80067444 */

/* |x| < 0.001 de los dos (fabs + frsp; fcmpo en doble: con NaN, no) */
static int t551_small2(f32 a, f32 b) { return (f64)fabsf(a) < lbl_80278790.v && (f64)fabsf(b) < lbl_80278790.v; }

/* normaliza v (3 gf32): 1/|v| con fdivs y tres fmuls; si |v| = 0, suma 1e-5 a x y vuelve a medir */
static f32 t551_inv_mag(gf32* v) {
    f32 m = PSVECMag(v);

    if (lbl_80278770.v == m) {
        v[0].v = v[0].v + lbl_80278798.v;
        m = PSVECMag(v);
    }
    return lbl_8027873C.v / m;
}

/* RKO (03/10/26 15:34) — T5.51: empuje de c al tocar el escenario (el 2.º argumento no se lee). Nada si c es NULL,
 * está muerto (+0x868) o tiene 0x100000 en +0x130. Activa grupos de los nodos +0x48/+0x4C del escenario según los bits
 * 0x8000/0x10000 de +0x0 (salvo con el bit 4 de GameCfg+0x8). Entrada 4 de colisión (fn_8006B5AC + fn_80067444): si el
 * vector de GameState+0xAE0 no es ~0 en X o Z, bit 2 en +0x148. Entradas 0 (con 0x11 en +0x128) o 1-3: se queda el
 * vector de mayor módulo. Si ninguno, quita 0x800 de +0x134 y 4 de +0x148 y devuelve 0. Si no (y sin 0x800 en +0x134):
 * bit 1 en +0x148, v += mejor, +0x188 = v normalizado, +0x178 = v - 2·normal + traslación del JObj de la cadera
 * (hueco 3: +0x50/+0x60/+0x70); con velocidad horizontal (+0x21C/+0x224), si su dirección va contra la normal
 * (< -0.2, salvo fn_800D0E68 en modo 0x8000000C) 0x01000000 en +0x12C, y +0x198 = (s16)(ángulo de la normal + 0x8000 -
 * ángulo de la velocidad). Devuelve 1. */
s32 fn_80038A10(void* cp, void* other, gf32* v) {
    u8* c = (u8*)cp;
    u8* g = (u8*)&lbl_802261D8;
    u8* gs = t551_gs();
    u8* lst = lbl_80228F28 + 0x18;
    gf32 best[3], w[3];   /* sp+0x14, sp+0x8 */
    f32 bm, m, dot;
    s32 i, n;
    u32 off;

    (void)other;
    if (c == NULL) return 0;
    if (CS32(c, 0x868) != 0) return 0;
    if (CU32(c, 0x130) & 0x00100000) return 0;
    if (!(CU32(g, 0x8) & 4)) {
        if (CU32(c, 0x0) & 0x8000) {
            fn_80067B10(GP_RAW(void, CU32(SCN3C(), 0x48)), 3, 0x4000);
            fn_80067B10(GP_RAW(void, CU32(SCN3C(), 0x48)), 2, 0x8000);
            fn_80067B10(GP_RAW(void, CU32(SCN3C(), 0x4C)), 3, 0x4000);
            fn_80067B10(GP_RAW(void, CU32(SCN3C(), 0x4C)), 2, 0x8000);
        }
        if (CU32(c, 0x0) & 0x10000) {
            fn_80067B10(GP_RAW(void, CU32(SCN3C(), 0x48)), 2, 0x4000);
            fn_80067B10(GP_RAW(void, CU32(SCN3C(), 0x48)), 3, 0x8000);
            fn_80067B10(GP_RAW(void, CU32(SCN3C(), 0x4C)), 2, 0x4000);
            fn_80067B10(GP_RAW(void, CU32(SCN3C(), 0x4C)), 3, 0x8000);
        }
    }
    fn_80067B10(GP_RAW(void, CU32(SCN3C(), 0x48)), 2, 0x80000000);
    fn_80067B10(GP_RAW(void, CU32(SCN3C(), 0x4C)), 2, 0x80000000);
    CU32(SLOTS170(c), 0x100) &= ~1u;
    if (fn_8006B5AC(GP_RAW(void, CU32(c, 0x170)), 4, 2, 0, lst) != 0) {
        fn_80067444(lst);
        if (!t551_small2(CF32(gs, 0xAE0), CF32(gs, 0xAE8))) CU32(c, 0x148) |= 2;
    }
    bm = lbl_80278770.v;
    V3SET(best, bm, bm, bm);
    if (CU32(c, 0x128) & 0x11) {
        i = 0;
        n = 1;
    } else {
        i = 1;
        n = 4;
    }
    for (off = (u32)i << 6; i < n; i++, off += 0x40) {
        CU32(SLOTS170(c), off) &= ~1u;
        if (fn_8006B5AC(GP_RAW(void, CU32(c, 0x170)), i, 2, 0, lst) == 0) continue;
        fn_80067444(lst);
        {
            f32 x = CF32(gs, 0xAE0);

            CF32(gs, 0xAE4) = lbl_80278770.v;
            if (t551_small2(x, CF32(gs, 0xAE8))) continue;
        }
        m = PSVECMag(gs + 0xAE0);
        if (bm < m) {   /* fcmpo + bge: con NaN no */
            bm = m;
            V3SET(best, CF32(gs, 0xAE0), CF32(gs, 0xAE4), CF32(gs, 0xAE8));
        }
    }
    if (lbl_80278770.v == bm) {
        CU32(c, 0x134) &= ~0x800u;
        CU32(c, 0x148) &= ~4u;
        return 0;
    }
    if (CU32(c, 0x134) & 0x800) return 0;
    CU32(c, 0x148) |= 1;
    v[0].v = v[0].v + best[0].v;
    v[1].v = v[1].v + best[1].v;
    v[2].v = v[2].v + best[2].v;
    m = t551_inv_mag(v);
    CF32(c, 0x188) = v[0].v * m;
    CF32(c, 0x18C) = v[1].v * m;
    CF32(c, 0x190) = v[2].v * m;
    CF32(c, 0x178) = v[0].v;
    CF32(c, 0x17C) = v[1].v;
    CF32(c, 0x180) = v[2].v;
    {
        f32 k = lbl_8027879C.v;
        f32 nx = CF32(c, 0x188) * k, ny = CF32(c, 0x18C) * k, nz = CF32(c, 0x190) * k;

        V3SET(best, nx, ny, nz);
        CF32(c, 0x178) = CF32(c, 0x178) + nx;
        CF32(c, 0x17C) = CF32(c, 0x17C) + ny;
        CF32(c, 0x180) = CF32(c, 0x180) + nz;
    }
    CF32(c, 0x178) = CF32(c, 0x178) + CF32(DP(u8, CU32(SLOTS110(c), 0x2C4)), 0x50);
    CF32(c, 0x17C) = CF32(c, 0x17C) + CF32(DP(u8, CU32(SLOTS110(c), 0x2C4)), 0x60);
    CF32(c, 0x180) = CF32(c, 0x180) + CF32(DP(u8, CU32(SLOTS110(c), 0x2C4)), 0x70);
    if (!t551_small2(CF32(c, 0x21C), CF32(c, 0x224))) {
        s32 a1;

        V3SET(w, CF32(c, 0x21C), lbl_80278770.v, CF32(c, 0x224));
        m = t551_inv_mag(w);
        V3SET(w, w[0].v * m, w[1].v * m, w[2].v * m);
        dot = w[1].v * CF32(c, 0x18C);
        dot = PPC_FMADDS(w[0].v, CF32(c, 0x188), dot);
        dot = PPC_FMADDS(w[2].v, CF32(c, 0x190), dot);
        if (!((CU32(g, 0x8) & 0x8000000C) && fn_800D0E68() != 0)) {
            if (dot < lbl_802787A0.v) CU32(c, 0x12C) |= 0x01000000;   /* fcmpo + bge: con NaN no */
        }
        a1 = MATH_vec_zx_atan2(c + 0x188);
        a1 = (s32)((u32)a1 + 0x8000);
        CS32(c, 0x198) = (s16)((u32)a1 - (u32)MATH_vec_zx_atan2(w));
    }
    return 1;
}

/* RKO (03/10/26 15:45) — T5.51: configuración de la ronda en el trabajo a (VM 0x1E/06 y desde fn_800376B0), según el
 * modo de combate (GameCfg+0x14):
 *  - modos de la tabla jumptable_80208694: fn_80059284;
 *  - modos 4, 0xC-0xD y 0x1A-0x1B: cruza +0x1E0/+0x49C en +0x28/+0x2C de los personajes 0 y 1 y ajusta su bit
 *    0x04000000 según GameCfg+0xBC (si a+0x20 no es 0);
 *  - flags de a+0x0 (0x00C00000 se conserva en los modos 6-7; 0x00400000 si b = 0), jugadores humanos (PlayerCfg +0x6 = 2,
 *    s16 en GameCfg+0x152/+0x40E/+0x6CA/+0x986) → bits 0x10-0x80 y combinaciones, fn_8004E8F0 de cada uno;
 *  - +0x14 = tiempo de ronda por GameCfg+0xAC (0x708/0xE10/0x1518/-1/0x3C/0x2A30; SCON4 los cambia: 0xE10/0x1518/0x1C20
 *    /—/—/0x3F48, parche sin documentar en +0x45C/+0x468/+0x474/+0x498) y por modo (tablas jumptable_80208644 y
 *    jumptable_802085EC con GameCfg+0x84);
 *  - +0x18 = 0, +0x24 = GameCfg+0x98 (salvo modos 6-7), +0x28 = GameCfg+0xB4, sceneWork+0x38 = 0. Devuelve 0.
 * En los modos 0xA-0xB, 3 y 0x17-0x19 el asm no calcula los 4 humanos (r27-r30) y los usa después con la basura del
 * llamante para llamar a fn_8004E8F0 (que es solo blr): en C valen 0. */
s32 fn_8003779C(u32 ap, u32 b) {
    u8* a = DP(u8, ap);
    u8* g = (u8*)&lbl_802261D8;
    s32 m = CS32(g, 0x14);
    s32 h0 = 0, h1 = 0, h2 = 0, h3 = 0;
    u32 f;

    if ((u32)m <= 0x1B && ((0x0FBC2F1Cu >> m) & 1)) fn_80059284();
    m = CS32(g, 0x14);
    if (m == 4 || m == 0xC || m == 0xD || m == 0x1A || m == 0x1B) {
        CU32(DP(u8, CU32(g, 0x2220)), 0x28) = CU32(g, 0x49C);
        CU32(DP(u8, CU32(g, 0x2224)), 0x28) = CU32(g, 0x1E0);
        CU32(DP(u8, CU32(g, 0x2220)), 0x2C) = CU32(g, 0x1E0);
        CU32(DP(u8, CU32(g, 0x2224)), 0x2C) = CU32(g, 0x49C);
        if (CS32(a, 0x20) != 0) {
            u32 bc = CU32(g, 0xBC);

            if ((bc & 3) == 3) {
                CU32(DP(u8, CU32(g, 0x2220)), 0x0) &= ~0x04000000u;
                CU32(DP(u8, CU32(g, 0x2224)), 0x0) &= ~0x04000000u;
            } else {
                if (bc & 1) CU32(DP(u8, CU32(g, 0x2220)), 0x0) |= 0x04000000;
                if (CU32(g, 0xBC) & 2) CU32(DP(u8, CU32(g, 0x2224)), 0x0) |= 0x04000000;
            }
        } else {
            CU32(DP(u8, CU32(g, 0x2220)), 0x0) &= ~0x04000000u;
            CU32(DP(u8, CU32(g, 0x2224)), 0x0) &= ~0x04000000u;
        }
    }
    m = CS32(g, 0x14);
    f = CU32(a, 0x0);
    if (m < 8 && m >= 6) CU32(a, 0x0) = f & 0x00C00000;
    else CU32(a, 0x0) = 0;
    CU32(a, 0x10) = 0;
    if (b == 0 || (f & 0x00400000)) CU32(a, 0x0) |= 0x00400000;
    m = CS32(g, 0x14);
    if (m == 0xA || m == 0xB) {
        CU32(a, 0x0) |= 0x00040000;
    } else if (m == 3 || (m >= 0x17 && m < 0x1A)) {
        CU32(a, 0x0) |= 0x10;
        CU32(a, 0x0) |= 0x20;
        CU32(a, 0x0) |= 0x00080000;
    } else {
        h0 = CS16(g, 0x152) == 2;
        h1 = CS16(g, 0x40E) == 2;
        h2 = CS16(g, 0x6CA) == 2;
        h3 = CS16(g, 0x986) == 2;
        if (h0) CU32(a, 0x0) |= 0x10;
        if (h1) CU32(a, 0x0) |= 0x20;
        if (h2) CU32(a, 0x0) |= 0x40;
        if (h3) CU32(a, 0x0) |= 0x80;
        if (h0 && !h1) CU32(a, 0x0) |= 0x8000;
        if (!h0 && h1) CU32(a, 0x0) |= 0x10000;
        if (!h0 && !h1 && !h2 && !h3) CU32(a, 0x0) |= 0x40000;
        if (CS32(g, 0x14) == 0x14) CU32(a, 0x0) |= 0x20000;
        if (h0 + (h1 + h2 + h3) > 1) CU32(a, 0x0) |= 0x20000;
    }
    {
        s32 n = fn_80052C00(NULL);

        if ((s32)((u32)CS32(a, 0x20) + 1) >= (s32)((u32)CS32(g, 0xA4) * (u32)n - 1)) CU32(a, 0x0) |= 0x00100000;
    }
    if (CS32(a, 0x20) < 0) CU32(a, 0x0) |= 0x00200000;
    if (h0) fn_8004E8F0();
    if (h1) fn_8004E8F0();
    if (h2) fn_8004E8F0();
    if (h3) fn_8004E8F0();
    CU32(a, 0x0) |= 0x1E000000;
    switch (CS32(g, 0xAC)) {   /* SCON4: tiempos de ronda más largos (inventory.csv, fn_8003779C+0x45C…+0x498) */
    case 0: CS32(a, 0x14) = SCON4() ? 0xE10 : 0x708; break;
    case 1: CS32(a, 0x14) = SCON4() ? 0x1518 : 0xE10; break;
    case 2: CS32(a, 0x14) = SCON4() ? 0x1C20 : 0x1518; break;
    case 3: CS32(a, 0x14) = -1; break;
    case 4: CS32(a, 0x14) = 0x3C; break;
    case 5: CS32(a, 0x14) = SCON4() ? 0x3F48 : 0x2A30; break;
    }
    switch (CS32(g, 0x14)) {
    case 8: case 9: case 0x15: case 0x17: case 0x18:
        CS32(a, 0x14) = 0xE10;
        break;
    case 0x1A: case 0x1B:
        CS32(a, 0x14) = 0x2A30;
        break;
    case 0x12: {
        u32 k = CU32(g, 0x84);

        if (k == 0) CS32(a, 0x14) = -1;
        else if (k <= 0x15 && ((0x31C23Cu >> k) & 1)) CS32(a, 0x14) = 0x2A30;
        else CS32(a, 0x14) = 0xE10;
        break;
    }
    }
    CU32(a, 0x18) = 0;
    m = CS32(g, 0x14);
    if (m != 6 && m != 7) CU32(a, 0x24) = CU32(g, 0x98);
    CU32(a, 0x28) = CU32(g, 0xB4);
    CU32(DP(u8, lbl_802261D8.sceneWork), 0x38) = 0;
    return 0;
}

/* RKO (03/10/26 15:42) — T5.51: inicio de la ronda en el trabajo a (VM 0x1F): limpia +0x4/+0x8/+0x10/+0x20/+0x2C,
 * +0x1C = GameCfg+0x84; en los modos (GameCfg+0x14) 4, 0xB-0xD y 0x1A-0x1B, +0x20 = GameCfg+0xC0 y, si es negativo,
 * +0x2C = 3. Luego fn_8003779C, +0x3C/+0x40 = 0, +0x30 = GameCfg+0xB8, y devuelve fn_8003FF30(a, b). */
s32 fn_800376B0(u32 a, u32 b) {
    u8* p = DP(u8, a);
    u8* g = (u8*)&lbl_802261D8;
    s32 m;

    CU32(p, 0x4) = 0;
    CU32(p, 0x8) = 0;
    CU32(p, 0x10) = 0;
    CU32(p, 0x1C) = CU32(g, 0x84);
    CU32(p, 0x20) = 0;
    CU32(p, 0x2C) = 0;
    m = CS32(g, 0x14);
    if (m == 4 || (m >= 0xB && m < 0xE) || (m >= 0x1A && m < 0x1C)) {
        CS32(p, 0x20) = CS32(g, 0xC0);
        if (CS32(p, 0x20) < 0) CS32(p, 0x2C) = 3;
    }
    fn_8003779C(a, b);
    CU32(p, 0x3C) = 0;
    CU32(p, 0x40) = 0;
    CU32(p, 0x30) = CU32(g, 0xB8);
    return (s32)GA_RAW(fn_8003FF30(GP_RAW(void, a), (s32)b));
}

/* RKO (03/10/26 15:25) — T5.51: vacía (solo blr) */
void fn_8003A0CC(void* c) {
    (void)c;
}

/* RKO (03/10/26 15:25) — T5.51: reinicio del estado de golpes del personaje: +0x15C = -1, +0x160/+0x164/+0x166 = 0,
 * los nodos de +0x16C/+0x170 a 0 si no tiene el bit 4 de +0x0, +0x174 = fn_80062090() y fn_8003A1B4 */
void fn_8003A0D0(ChrP* cp, s32 reset) {
    u8* c = (u8*)cp;

    (void)reset;
    CS32(c, 0x15C) = -1;
    CU32(c, 0x160) = 0;
    CS16(c, 0x164) = 0;
    CS16(c, 0x166) = 0;
    if (!(CU32(c, 0x0) & 4)) {
        CU32(c, 0x16C) = 0;
        CU32(c, 0x170) = 0;
    }
    CF32(c, 0x174) = fn_80062090();
    fn_8003A1B4(c);
}

/* RKO (03/10/26 15:25) — T5.51: sonido del golpe (+0x830; -1 = ninguno; bit 4 de +0x87C lo calla): los 0xBxx van al
 * canal 0x300 desplazados por (+0x844 - 0xB)·0x100; el resto, al 0x30A */
void fn_8003A138(void* cp) {
    u8* c = (u8*)cp;
    s32 snd;

    if (CU32(c, 0x87C) & 4) return;
    snd = CS32(c, 0x830);
    if (snd == -1) return;
    if ((snd & 0xF00) == 0xB00)
        sound_queue_add(0x300, (s32)((u32)snd + ((u32)(CS32(c, 0x844) - 0xB) << 8)), 0x7F00, 0, 0);
    else
        sound_queue_add(0x30A, snd, 0x7F00, 0, 0);
}

/* RKO (03/10/26 15:25) — T5.51: fn_80067C50(nodo de +0x168, 2) */
void fn_8003A1B4(void* cp) {
    fn_80067C50(GP_RAW(u8, CU32(cp, 0x168)), 2);   /* el asm solo lo pasa */
}

/* RKO (03/10/26 15:25) — T5.51: retroceso de b por el golpe de a (fuerza k): ángulo +0x1F0 de b = (s16)(+0x1B0 de a +
 * fn_8004189C(a, b, 1)); a: +0x2C0 = 0x4000 si era 0, bit 0x40000000 en +0x140, +0x15C = -1, fn_8003D6CC(a, 30).
 * Velocidad +0x1F4 de b = 0.1·100·((p·128 + 0x500) / 32768) con p = +0x2C8·k/128 (fmul en doble + frsp); si no es 0,
 * +0x1F8 = 0.8125, y se pasa a 500·v / +0x858 (≥ 0 y ≤ 7.5). Devuelve hit (r6 intacto). */
u32 fn_8003A1DC(void* ap, void* bp, s32 k, u32 hit, void* v) {
    u8* a = (u8*)ap;
    u8* b = (u8*)bp;
    s32 ang = fn_8004189C(a, b, 1);
    s32 p = (s32)((u32)CS32(a, 0x2C8) * (u32)k) / 128;
    f32 f;

    (void)v;
    CS32(b, 0x1F0) = (s16)((u32)CS32(a, 0x1B0) + (u32)ang);
    if (CS32(a, 0x2C0) == 0) CS32(a, 0x2C0) = 0x4000;
    CU32(a, 0x140) |= 0x40000000;
    CS32(a, 0x15C) = -1;
    fn_8003D6CC(a, 0x1E);
    f = (f32)(s32)(((u32)p << 7) + 0x500) / lbl_802787B8.v;
    f = lbl_802787B4.v * f;
    CF32(b, 0x1F4) = PPC_FRSP(lbl_80278758.v * f);
    if (lbl_80278770.v != CF32(b, 0x1F4)) CF32(b, 0x1F8) = lbl_802787BC.v;
    f = CF32(b, 0x1F4);
    if (lbl_80278770.v != f) {
        if (f < lbl_80278770.v) CF32(b, 0x1F4) = lbl_80278770.v;   /* fcmpo + bge: con NaN no */
        CF32(b, 0x1F4) = lbl_802787C0.v * CF32(b, 0x1F4) / (f32)CS32(b, 0x858);
        if ((f64)CF32(b, 0x1F4) > lbl_802787C8.v) CF32(b, 0x1F4) = lbl_802787D0.v;   /* fcmpo + ble: con NaN no */
    }
    return hit;
}
#endif
