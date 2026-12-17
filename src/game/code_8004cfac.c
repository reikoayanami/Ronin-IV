/* RKO (02/10/26 17:53) — T5.48: game/code_8004cfac.c (0x8004CFAC-0x80052A00, G4NJDA; trozo sin nombre en el hueco entre code_80042c40.c y chr_util.c, justo después de start_menu_debug, que lleva el último parche de SCON4 del hueco): arranque del menú de depuración, textos del combate (print_wins, print_streak_or_rival, print_battle_text…) y utilidades del personaje (fn_8004F3F0, play_hiki_or_hiki2_sound, karasu_logic…), fn_8004CFAC…fn_80051D94 (65 funciones). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void F_LoadMalloc();
void MATH_atan2();
void PSMTXMultVec();
void PSQUATScale();
void PSVECDistance();
void PSVECMag();
void PSVECNormalize();
void TskSendMsg();
void fn_80017664();
void fn_80017E9C();
void fn_8001B780();
void fn_8001BA68();
void fn_8001D520();
void fn_8002A414();
void fn_8002A574();
void fn_8002D7A0();
void fn_8002D8A0();
void fn_8002DA78();
void fn_8002DAB4();
void fn_8002DB2C();
void fn_8002DB54();
void fn_8002DDD8();
void fn_8002E03C();
void fn_80034320();
void fn_80041D10();
void fn_80041FF8();
void fn_80052A00();
void fn_80052B74();
void fn_80052BB0();
void fn_80052C00();
void fn_80052CF4();
void fn_80052D9C();
void fn_80052EA4();
void fn_80053070();
void fn_800533A8();
void fn_80053484();
void fn_80053680();
void fn_80059280();
void fn_8005ACFC();
void fn_8005D2F4();
void fn_800651D8();
void fn_800654B4();
void fn_800655C4();
void fn_8006593C();
void fn_80082EDC();
void fn_800D0AD0();
void fn_800D0DC0();
void fn_800D0E24();
void fn_8010CA24();
void get_options_unlocked();
extern u8 jumptable_80208D08[];
extern u8 jumptable_80208D7C[];
extern u8 jumptable_80208DF0[];
extern u8 jumptable_80208E60[];
extern u8 jumptable_80208ED4[];
extern u8 jumptable_80208F48[];
extern u8 jumptable_80208FF0[];
extern u8 jumptable_80209098[];
extern u8 lbl_80200A18[];
extern u8 lbl_80200A28[];
extern u8 lbl_80200A40[];
extern u8 lbl_80200A58[];
extern u8 lbl_80200A64[];
extern u8 lbl_80200A74[];
extern u8 lbl_80200A94[];
extern u8 lbl_80200AA0[];
extern u8 lbl_80222BA8[];
extern u8 lbl_80222EB0[];
extern u8 lbl_80222FB0[];
extern u8 lbl_802231E8[];
extern u8 lbl_8022342C[];
extern u8 lbl_802261C8[];
extern u8 lbl_802261D8[];
extern u8 lbl_8027703C[4];
extern const gf32 lbl_80278BD8;
extern const u8 lbl_80278BDC[3];
extern const gf64 lbl_80278BE0;
extern const gf32 lbl_80278BE8;
extern const gf64 lbl_80278BEC;
extern const u8 lbl_80278BF4[8];
extern const gf32 lbl_80278C00;
extern const gf32 lbl_80278C04;
extern const gf32 lbl_80278C08;
extern const gf64 lbl_80278C10;
extern const gf64 lbl_80278C18;
extern const gf32 lbl_80278C20;
extern const gf32 lbl_80278C24;
extern const gf32 lbl_80278C30;
extern const gf32 lbl_80278C34;
extern const gf32 lbl_80278C38;
extern const gf32 lbl_80278C3C;
extern const gf32 lbl_80278C40;
extern const gf32 lbl_80278C44;
extern const gf32 lbl_80278C48;
extern const gf32 lbl_80278C4C;
extern const gf32 lbl_80278C50;
extern const gf32 lbl_80278C54;
extern const gf32 lbl_80278C58;
extern const gf32 lbl_80278C5C;
extern const gf32 lbl_80278C60;
extern const gf32 lbl_80278C64;
extern const gf32 lbl_80278C68;
extern const gf32 lbl_80278C6C;
extern const gf32 lbl_80278C70;
extern const gf32 lbl_80278C74;
extern const gf32 lbl_80278C78;
extern const gf32 lbl_80278C7C;
extern const gf32 lbl_80278C80;
extern const gf32 lbl_80278C84;
extern const gf32 lbl_80278C88;
void movement_set_chr();
void print_text_to_screen();
void set_text();
void set_text_color();
void set_text_position();
void set_text_properties();
void set_text_size();
void sound_effect_randomize();
void sound_queue_add();
void sprintf();
void start_menu_debug();
void vsprintf();
void fn_8004CFAC();
void fn_8004CFFC();
void fn_8004D05C();
void fn_8004D098();
void fn_8004D13C();
void fn_8004D2E8();
void fn_8004D96C();
void fn_8004DA18();
void fn_8004DAE8();
void fn_8004DB7C();
void fn_8004DCBC();
void fn_8004DD60();
void fn_8004DE14();
void fn_8004DEF0();
void fn_8004E31C();
void fn_8004E320();
void fn_8004E370();
void print_wins();
void fn_8004E618();
void print_streak_or_rival();
void fn_8004E760();
void fn_8004E798();
void fn_8004E81C();
void fn_8004E8CC();
void fn_8004E8F0();
void fn_8004E8F4();
void fn_8004E9F0();
void fn_8004EB00();
void print_number_text();
void print_battle_text();
void print_text_to_screen2();
void fn_8004F03C();
void fn_8004F0D0();
void fn_8004F234();
void fn_8004F2D8();
void fn_8004F3F0();
void fn_8004F460();
void fn_8004F550();
void fn_8004F570();
void play_hiki_or_hiki2_sound();
void fn_8004F64C();
void fn_8004F6EC();
void fn_8004F71C();
void fn_8004F7E0();
void karasu_logic();
void fn_8004FB10();
void fn_8004FCDC();
void fn_8004FD24();
void fn_8004FEFC();
void fn_800500D4();
void fn_800502AC();
void fn_800502D8();
void fn_800502F4();
void fn_80050314();
void fn_800503EC();
void fn_800504C4();
void fn_8005058C();
void fn_8005079C();
void fn_8005086C();
void fn_80050A04();
void fn_80050AE0();
void fn_80050B64();
void fn_8005114C();
void fn_800517CC();
void fn_80051D94();

asm void fn_8004CFAC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_80222BA8@ha
    li r4, 0x28
    stw r0, 0x14(r1)
    addi r3, r3, lbl_80222BA8@l
    bl F_LoadMalloc
    lis r5, start_menu_debug@ha
    lis r4, lbl_80222FB0@ha
    addi r4, r4, lbl_80222FB0@l
    li r0, 0x0
    addi r5, r5, start_menu_debug@l
    stw r3, 0x10(r4)
    stw r5, 0x8(r4)
    stw r0, 0x1c(r3)
    li r3, 0x0
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8004CFFC() {
    nofralloc
    cmplwi r3, 0x0
    bne lbl_8004D00C
    li r3, 0x0
    blr
lbl_8004D00C:
    lwz r5, 0xbc(r3)
    lwz r0, 0x1c(r5)
    cmpw r0, r4
    bne lbl_8004D024
    mr r3, r5
    blr
lbl_8004D024:
    lwz r5, 0xc0(r3)
    lwz r0, 0x1c(r5)
    cmpw r0, r4
    bne lbl_8004D03C
    mr r3, r5
    blr
lbl_8004D03C:
    lwz r5, 0xc4(r3)
    lwz r0, 0x1c(r5)
    cmpw r0, r4
    bne lbl_8004D054
    mr r3, r5
    blr
lbl_8004D054:
    li r3, 0x0
    blr
}

asm void fn_8004D05C() {
    nofralloc
    lwz r0, 0x98(r3)
    cmpw r0, r4
    bne lbl_8004D070
    li r3, 0x1
    blr
lbl_8004D070:
    lwz r0, 0x9c(r3)
    cmpw r0, r4
    bne lbl_8004D084
    li r3, 0x1
    blr
lbl_8004D084:
    lwz r0, 0xa0(r3)
    subf r0, r0, r4
    cntlzw r0, r0
    srwi r3, r0, 5
    blr
}

asm void fn_8004D098() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    addi r30, r3, 0x4
    stw r29, 0x14(r1)
    li r29, 0x1
    stw r28, 0x10(r1)
    mr r28, r4
lbl_8004D0C0:
    lwz r31, 0xbc(r30)
    cmplwi r31, 0x0
    beq lbl_8004D10C
    lwz r3, 0x4(r31)
    mr r4, r28
    bl fn_800D0DC0
    lwz r0, 0x0(r31)
    mr r3, r31
    oris r0, r0, 0x2000
    stw r0, 0x0(r31)
    bl fn_8004F570
    mr. r31, r3
    beq lbl_8004D10C
    lwz r3, 0x4(r31)
    mr r4, r28
    bl fn_800D0DC0
    lwz r0, 0x0(r31)
    oris r0, r0, 0x2000
    stw r0, 0x0(r31)
lbl_8004D10C:
    addi r29, r29, 0x1
    addi r30, r30, 0x4
    cmpwi r29, 0x3
    blt lbl_8004D0C0
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8004D13C() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    lis r3, lbl_802261D8@ha
    stw r0, 0x44(r1)
    stmw r22, 0x18(r1)
    addi r31, r3, lbl_802261D8@l
    li r23, 0x0
    mr r27, r31
lbl_8004D15C:
    addi r26, r27, 0x14c
    li r0, 0x0
    stw r0, 0x1e0(r27)
    mr r30, r23
    mr r29, r26
    mr r28, r26
    lha r7, 0x18e(r27)
    slwi r22, r23, 2
    lha r6, 0x190(r27)
    li r24, 0x0
    lha r5, 0x192(r27)
    lha r4, 0x194(r27)
    lha r3, 0x196(r27)
    lha r0, 0x198(r27)
    sth r7, 0x10(r1)
    sth r6, 0x12(r1)
    sth r5, 0x14(r1)
    sth r4, 0x8(r1)
    sth r3, 0xa(r1)
    sth r0, 0xc(r1)
lbl_8004D1AC:
    add r3, r31, r22
    lwz r25, 0x2220(r3)
    cmplwi r25, 0x0
    bne lbl_8004D1CC
    lwz r3, 0x94(r26)
    addi r0, r3, 0x1
    stw r0, 0x94(r26)
    b lbl_8004D2A0
lbl_8004D1CC:
    stw r25, 0xbc(r29)
    lwz r0, 0x1c(r25)
    stw r0, 0x98(r29)
    lwz r0, 0x20(r25)
    stw r0, 0xa4(r29)
    lwz r3, 0x1c(r25)
    bl fn_8005D2F4
    stw r3, 0xb0(r29)
    addi r4, r1, 0x10
    addi r3, r1, 0x8
    cmpwi r24, 0x0
    lwz r0, 0x9f8(r25)
    slwi r0, r0, 1
    lhax r0, r4, r0
    sth r0, 0x42(r28)
    lwz r0, 0x9f8(r25)
    slwi r0, r0, 1
    lhax r0, r3, r0
    sth r0, 0x48(r28)
    stw r24, 0x9f8(r25)
    bne lbl_8004D23C
    lwz r3, 0x4(r25)
    li r4, 0x1
    bl fn_800D0E24
    lwz r0, 0x0(r25)
    rlwinm r0, r0, 0, 3, 1
    stw r0, 0x0(r25)
    b lbl_8004D254
lbl_8004D23C:
    lwz r3, 0x4(r25)
    li r4, 0x0
    bl fn_800D0E24
    lwz r0, 0x0(r25)
    oris r0, r0, 0x2000
    stw r0, 0x0(r25)
lbl_8004D254:
    mr r3, r25
    bl fn_8004F570
    mr. r25, r3
    beq lbl_8004D2A0
    cmpwi r24, 0x0
    bne lbl_8004D288
    lwz r3, 0x4(r25)
    li r4, 0x1
    bl fn_800D0DC0
    lwz r0, 0x0(r25)
    rlwinm r0, r0, 0, 3, 1
    stw r0, 0x0(r25)
    b lbl_8004D2A0
lbl_8004D288:
    lwz r3, 0x4(r25)
    li r4, 0x0
    bl fn_800D0DC0
    lwz r0, 0x0(r25)
    oris r0, r0, 0x2000
    stw r0, 0x0(r25)
lbl_8004D2A0:
    addi r24, r24, 0x1
    addi r22, r22, 0x8
    cmpwi r24, 0x3
    addi r29, r29, 0x4
    addi r28, r28, 0x2
    addi r30, r30, 0x2
    blt lbl_8004D1AC
    lwz r0, 0xbc(r26)
    addi r23, r23, 0x1
    cmpwi r23, 0x2
    addi r27, r27, 0x2bc
    stw r0, 0x34(r26)
    blt lbl_8004D15C
    lmw r22, 0x18(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8004D2E8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    addi r31, r4, lbl_802261D8@l
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    mr r28, r3
    lhz r0, 0x0(r3)
    lha r30, 0x4(r3)
    clrlwi. r0, r0, 31
    beq lbl_8004D94C
    lwz r4, 0x0(r31)
    rlwinm. r0, r4, 0, 25, 25
    bne lbl_8004D94C
    lha r0, 0x6(r28)
    cmpwi r0, 0x2
    beq lbl_8004D71C
    bge lbl_8004D34C
    cmpwi r0, 0x0
    beq lbl_8004D35C
    bge lbl_8004D6FC
    b lbl_8004D94C
lbl_8004D34C:
    cmpwi r0, 0x4
    beq lbl_8004D92C
    bge lbl_8004D94C
    b lbl_8004D744
lbl_8004D35C:
    lwz r3, 0x20(r28)
    addi r0, r3, 0x1
    stw r0, 0x20(r28)
    lhz r3, 0x0(r28)
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_8004D388
    lwz r0, 0x10(r31)
    cmpwi r0, 0x0
    bne lbl_8004D388
    rlwinm r0, r3, 0, 28, 26
    sth r0, 0x0(r28)
lbl_8004D388:
    lha r0, 0x4(r28)
    cmpwi r0, 0x2
    bge lbl_8004D94C
    li r3, 0x0
    bl fn_8002DA78
    cmpwi r3, 0x1
    beq lbl_8004D94C
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    bne lbl_8004D94C
    lwz r3, 0x0(r31)
    clrlwi. r0, r3, 31
    bne lbl_8004D94C
    lwz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 2, 2
    bne lbl_8004D94C
    lwz r0, 0x10(r31)
    cmpwi r0, 0x0
    bne lbl_8004D440
    rlwinm. r0, r3, 0, 17, 18
    beq lbl_8004D414
    cmpwi r30, 0x0
    bne lbl_8004D3F4
    rlwinm. r0, r3, 0, 18, 18
    beq lbl_8004D94C
    b lbl_8004D404
lbl_8004D3F4:
    cmpwi r30, 0x1
    bne lbl_8004D404
    rlwinm. r0, r3, 0, 17, 17
    beq lbl_8004D94C
lbl_8004D404:
    lwz r0, 0x0(r31)
    rlwinm r0, r0, 0, 19, 16
    stw r0, 0x0(r31)
    b lbl_8004D430
lbl_8004D414:
    lis r3, lbl_80222EB0@ha
    slwi r0, r30, 6
    addi r3, r3, lbl_80222EB0@l
    add r3, r3, r0
    lwz r0, 0x28(r3)
    andi. r0, r0, 0x1100
    beq lbl_8004D94C
lbl_8004D430:
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    bl fn_80034320
    b lbl_8004D45C
lbl_8004D440:
    lis r3, lbl_80222EB0@ha
    slwi r0, r30, 6
    addi r3, r3, lbl_80222EB0@l
    add r3, r3, r0
    lwz r0, 0x28(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_8004D94C
lbl_8004D45C:
    lwz r0, 0x14(r31)
    cmplwi r0, 0x1c
    bgt lbl_8004D94C
    lis r3, jumptable_80208D08@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80208D08@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8004D94C
    bl fn_8002DB54
    cmpwi r3, 0x0
    bne lbl_8004D94C
    bl fn_8002DB2C
    cmpwi r3, 0x0
    bne lbl_8004D94C
    mr r3, r28
    li r4, 0x0
    bl fn_8004DE14
    b lbl_8004D94C
    cmpwi r30, 0x0
    bne lbl_8004D94C
    lwz r0, 0x10(r31)
    cmpwi r0, 0x0
    bne lbl_8004D94C
    mr r3, r28
    li r4, 0x0
    bl fn_8004DE14
    b lbl_8004D94C
    cmpwi r30, 0x0
    bne lbl_8004D94C
    lwz r0, 0x10(r31)
    cmpwi r0, 0x0
    bne lbl_8004D94C
    mr r3, r28
    li r4, 0x0
    bl fn_8004DE14
    b lbl_8004D94C
    lwz r0, 0x10(r31)
    cmpwi r0, 0x0
    bne lbl_8004D94C
    li r0, 0x0
    mr r3, r28
    stw r0, 0xa0(r31)
    li r4, 0x0
    bl fn_8004DE14
    lha r0, 0x4(r28)
    li r4, 0x1
    xori r0, r0, 0x1
    mulli r3, r0, 0x2bc
    addi r3, r3, 0x14c
    add r3, r31, r3
    bl fn_8004DE14
    b lbl_8004D94C
    lwz r0, 0x10(r31)
    cmpwi r0, 0x0
    bne lbl_8004D94C
    li r0, 0x0
    mr r3, r28
    stw r0, 0xa0(r31)
    li r4, 0x0
    bl fn_8004DE14
    b lbl_8004D94C
    lwz r0, 0x10(r31)
    cmpwi r0, 0x0
    bne lbl_8004D94C
    mr r3, r28
    li r4, 0x0
    bl fn_8004DE14
    b lbl_8004D94C
    lwz r0, 0x10(r31)
    cmpwi r0, 0x0
    bne lbl_8004D94C
    mr r3, r28
    li r4, 0x0
    bl fn_8004DE14
    b lbl_8004D94C
    lwz r0, 0x10(r31)
    cmpwi r0, 0x0
    bne lbl_8004D94C
    li r0, 0x0
    mr r3, r28
    stw r0, 0xa0(r31)
    li r4, 0x0
    bl fn_8004DE14
    lha r0, 0x4(r28)
    li r4, 0x1
    xori r0, r0, 0x1
    mulli r3, r0, 0x2bc
    addi r3, r3, 0x14c
    add r3, r31, r3
    bl fn_8004DE14
    b lbl_8004D94C
    lwz r0, 0x10(r31)
    cmpwi r0, 0x0
    bne lbl_8004D94C
    mr r3, r28
    li r4, 0x0
    bl fn_8004DE14
    b lbl_8004D94C
    li r3, 0x1
    bl get_options_unlocked
    cmpwi r3, 0x0
    beq lbl_8004D94C
    lwz r0, 0x10(r31)
    cmpwi r0, 0x0
    bne lbl_8004D94C
    mr r3, r28
    li r4, 0x0
    bl fn_8004DE14
    b lbl_8004D94C
    li r0, 0x0
    mr r3, r28
    stw r0, 0xa0(r31)
    li r4, 0x0
    bl fn_8004DE14
    lha r0, 0x4(r28)
    li r4, 0x1
    xori r0, r0, 0x1
    mulli r3, r0, 0x2bc
    addi r3, r3, 0x14c
    add r3, r31, r3
    bl fn_8004DE14
    b lbl_8004D94C
    lwz r0, 0x10(r31)
    cmpwi r0, 0x0
    bne lbl_8004D94C
    li r0, 0x0
    mr r3, r28
    stw r0, 0xa0(r31)
    li r4, 0x0
    bl fn_8004DE14
    b lbl_8004D94C
    lwz r0, 0x10(r31)
    cmpwi r0, 0x0
    bne lbl_8004D94C
    mr r3, r28
    li r4, 0x0
    bl fn_8004DE14
    b lbl_8004D94C
    lwz r0, 0x10(r31)
    cmpwi r0, 0x0
    bne lbl_8004D94C
    lis r3, lbl_802231E8@ha
    li r0, 0x0
    addi r5, r3, lbl_802231E8@l
    stw r0, 0xa0(r31)
    mr r3, r28
    li r4, 0x0
    stw r0, 0x24(r5)
    bl fn_8005ACFC
    li r3, 0x0
    li r4, 0x0
    bl fn_8002E03C
    b lbl_8004D94C
    lwz r0, 0x10(r31)
    cmpwi r0, 0x0
    bne lbl_8004D94C
    mr r3, r28
    li r4, 0x0
    bl fn_8004DE14
    lis r3, lbl_802231E8@ha
    li r0, 0x0
    addi r3, r3, lbl_802231E8@l
    stw r0, 0x24(r3)
    b lbl_8004D94C
lbl_8004D6FC:
    rlwinm. r0, r4, 0, 30, 30
    beq lbl_8004D714
    lwz r3, 0x20(r28)
    addi r0, r3, 0x1
    stw r0, 0x20(r28)
    b lbl_8004D94C
lbl_8004D714:
    li r0, 0x2
    sth r0, 0x6(r28)
lbl_8004D71C:
    lwz r0, 0x10(r31)
    cmpwi r0, 0x3
    bne lbl_8004D734
    lwz r3, 0x1c(r28)
    addi r0, r3, 0x1
    stw r0, 0x1c(r28)
lbl_8004D734:
    lwz r3, 0x20(r28)
    addi r0, r3, 0x1
    stw r0, 0x20(r28)
    b lbl_8004D94C
lbl_8004D744:
    lwz r0, 0x14(r31)
    cmpwi r0, 0x12
    beq lbl_8004D788
    bge lbl_8004D774
    cmpwi r0, 0x9
    beq lbl_8004D788
    bge lbl_8004D7A4
    cmpwi r0, 0x5
    bge lbl_8004D7A4
    cmpwi r0, 0x2
    bge lbl_8004D788
    b lbl_8004D7A4
lbl_8004D774:
    cmpwi r0, 0x1d
    bge lbl_8004D7A4
    cmpwi r0, 0x1b
    bge lbl_8004D788
    b lbl_8004D7A4
lbl_8004D788:
    bl fn_8002DB2C
    cmpwi r3, 0x0
    beq lbl_8004D7B0
    mr r3, r28
    li r4, 0x1
    bl fn_8004DAE8
    b lbl_8004D7B0
lbl_8004D7A4:
    mr r3, r28
    li r4, 0x1
    bl fn_8004DAE8
lbl_8004D7B0:
    lwz r5, 0x20(r28)
    cmpwi r5, 0x0
    blt lbl_8004D94C
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    bne lbl_8004D94C
    lwz r0, 0x0(r31)
    clrlwi. r0, r0, 31
    bne lbl_8004D94C
    lwz r0, 0x14(r31)
    lis r3, lbl_80222EB0@ha
    addi r4, r3, lbl_80222EB0@l
    slwi r3, r30, 6
    addi r4, r4, 0x28
    cmpwi r0, 0x3
    lwzx r29, r4, r3
    bne lbl_8004D808
    xori r0, r30, 0x1
    slwi r0, r0, 6
    lwzx r0, r4, r0
    or r29, r29, r0
lbl_8004D808:
    cmpwi r5, 0x244
    bge lbl_8004D91C
    lis r3, 0x8
    addi r0, r3, 0x2
    and. r0, r29, r0
    beq lbl_8004D85C
    lwz r4, 0x24(r28)
    li r6, 0x1
    srawi r8, r6, 31
    li r3, 0x300
    addi r0, r4, 0x1
    li r4, 0x1
    srwi r7, r0, 31
    li r5, 0x7f00
    subfc r0, r0, r6
    li r6, 0x0
    adde r0, r8, r7
    li r7, 0x0
    stw r0, 0x24(r28)
    bl sound_queue_add
    b lbl_8004D894
lbl_8004D85C:
    lis r3, 0x4
    addi r0, r3, 0x1
    and. r0, r29, r0
    beq lbl_8004D894
    lwz r6, 0x24(r28)
    li r3, 0x300
    li r4, 0x1
    li r5, 0x7f00
    subi r0, r6, 0x1
    li r6, 0x0
    srwi r0, r0, 31
    li r7, 0x0
    stw r0, 0x24(r28)
    bl sound_queue_add
lbl_8004D894:
    andi. r0, r29, 0x1100
    beq lbl_8004D94C
    li r3, 0x300
    li r4, 0x1
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    lwz r0, 0x24(r28)
    cmpwi r0, 0x1
    bne lbl_8004D8F4
    lwz r0, 0x14(r31)
    cmpwi r0, 0x3
    bne lbl_8004D8D8
    li r3, 0x0
    bl fn_8004DCBC
    b lbl_8004D8E4
lbl_8004D8D8:
    mr r3, r28
    li r4, 0x0
    bl fn_8004DD60
lbl_8004D8E4:
    lwz r0, 0x0(r31)
    ori r0, r0, 0x1
    stw r0, 0x0(r31)
    b lbl_8004D94C
lbl_8004D8F4:
    lwz r0, 0x14(r31)
    cmpwi r0, 0x3
    bne lbl_8004D90C
    li r3, 0x1
    bl fn_8004DA18
    b lbl_8004D94C
lbl_8004D90C:
    mr r3, r28
    li r4, 0x1
    bl fn_8004DAE8
    b lbl_8004D94C
lbl_8004D91C:
    lwz r3, 0x20(r28)
    subi r0, r3, 0x1
    stw r0, 0x20(r28)
    b lbl_8004D94C
lbl_8004D92C:
    lwz r4, 0x20(r28)
    subi r0, r4, 0x1
    stw r0, 0x20(r28)
    lwz r0, 0x20(r28)
    cmpwi r0, 0x0
    bne lbl_8004D94C
    li r4, 0x0
    bl fn_8004DAE8
lbl_8004D94C:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8004D96C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    lis r3, lbl_802261D8@ha
    lhz r0, 0x0(r30)
    addi r3, r3, lbl_802261D8@l
    clrlwi. r0, r0, 31
    beq lbl_8004DA00
    lwz r0, 0x0(r3)
    clrlwi. r0, r0, 31
    bne lbl_8004D9DC
    lha r0, 0x6(r30)
    cmpwi r0, 0x3
    beq lbl_8004D9C4
    li r3, 0x0
    bl fn_8002DA78
    cmpwi r3, 0x1
    beq lbl_8004D9DC
lbl_8004D9C4:
    bl fn_8002DB54
    cmpwi r3, 0x0
    bne lbl_8004D9DC
    bl fn_8002DB2C
    cmpwi r3, 0x0
    beq lbl_8004D9F0
lbl_8004D9DC:
    mr r3, r30
    mr r5, r31
    li r4, 0x1
    bl fn_8004DEF0
    b lbl_8004DA00
lbl_8004D9F0:
    mr r3, r30
    mr r5, r31
    li r4, 0x0
    bl fn_8004DEF0
lbl_8004DA00:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8004DA18() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    addi r31, r4, lbl_802261D8@l
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    li r29, 0x0
    stw r28, 0x10(r1)
    mr r28, r3
lbl_8004DA44:
    addi r30, r31, 0x14c
    lha r0, 0x152(r31)
    cmpwi r0, 0x0
    beq lbl_8004DAC8
    mr r3, r30
    mr r4, r28
    bl fn_8001B780
    mr r3, r30
    mr r4, r28
    bl fn_8001BA68
    lhz r3, 0x0(r30)
    li r0, 0x0
    cmpwi r28, 0x0
    clrlwi r3, r3, 31
    sth r3, 0x0(r30)
    sth r0, 0x6(r30)
    stw r0, 0x20(r30)
    beq lbl_8004DA98
    lhz r0, 0x0(r30)
    ori r0, r0, 0x10
    sth r0, 0x0(r30)
lbl_8004DA98:
    addi r29, r29, 0x1
    addi r31, r31, 0x2bc
    cmpwi r29, 0x2
    blt lbl_8004DA44
    cmpwi r28, 0x0
    beq lbl_8004DAC8
    li r3, 0x0
    bl fn_8002D8A0
    cmpwi r3, 0x0
    bne lbl_8004DAC8
    li r3, 0x1
    bl fn_8002DDD8
lbl_8004DAC8:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8004DAE8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    lha r0, 0x6(r3)
    cmpwi r0, 0x0
    beq lbl_8004DB64
    bl fn_8001B780
    mr r3, r30
    mr r4, r31
    bl fn_8001BA68
    lhz r3, 0x0(r30)
    li r0, 0x0
    cmpwi r31, 0x0
    clrlwi r3, r3, 31
    sth r3, 0x0(r30)
    sth r0, 0x6(r30)
    stw r0, 0x20(r30)
    beq lbl_8004DB64
    lhz r0, 0x0(r30)
    li r3, 0x0
    ori r0, r0, 0x10
    sth r0, 0x0(r30)
    bl fn_8002D8A0
    cmpwi r3, 0x0
    bne lbl_8004DB64
    li r3, 0x1
    bl fn_8002DDD8
lbl_8004DB64:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8004DB7C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lis r3, lbl_802261D8@ha
    lha r0, 0x6(r31)
    addi r3, r3, lbl_802261D8@l
    cmpwi r0, 0x3
    beq lbl_8004DCA8
    bge lbl_8004DBB8
    cmpwi r0, 0x0
    beq lbl_8004DCA8
    b lbl_8004DBB8
    b lbl_8004DCA8
lbl_8004DBB8:
    lwz r0, 0x14(r3)
    cmplwi r0, 0x1c
    bgt lbl_8004DCA8
    lis r3, jumptable_80208D7C@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80208D7C@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    cmpwi r4, 0x1
    beq lbl_8004DC28
    bge lbl_8004DCA8
    cmpwi r4, 0x0
    bge lbl_8004DBF4
    b lbl_8004DCA8
lbl_8004DBF4:
    li r3, 0x3
    li r0, -0x1
    sth r3, 0x6(r31)
    li r3, 0x0
    stw r0, 0x20(r31)
    bl fn_8002DAB4
    cmpwi r3, 0x0
    beq lbl_8004DCA8
    li r3, 0x258
    li r0, 0x1
    stw r3, 0x20(r31)
    stw r0, 0x24(r31)
    b lbl_8004DCA8
lbl_8004DC28:
    mr r3, r31
    li r4, 0x1
    bl fn_8004DAE8
    b lbl_8004DCA8
    cmpwi r4, 0x1
    beq lbl_8004DC64
    bge lbl_8004DCA8
    cmpwi r4, 0x0
    bge lbl_8004DC50
    b lbl_8004DCA8
lbl_8004DC50:
    li r3, 0x3
    li r0, -0x1
    sth r3, 0x6(r31)
    stw r0, 0x20(r31)
    b lbl_8004DCA8
lbl_8004DC64:
    mr r3, r31
    li r4, 0x1
    bl fn_8004DAE8
    b lbl_8004DCA8
    li r3, 0x2
    li r0, 0x0
    sth r3, 0x6(r31)
    li r3, 0x1
    lhz r4, 0x0(r31)
    ori r4, r4, 0x10
    sth r4, 0x0(r31)
    stw r0, 0x20(r31)
    bl fn_8002DDD8
    b lbl_8004DCA8
    mr r3, r31
    li r4, 0x0
    bl fn_8004DAE8
lbl_8004DCA8:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8004DCBC() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    stw r0, 0x34(r1)
    stmw r25, 0x14(r1)
    addi r30, r4, lbl_802261D8@l
    mr r25, r3
    li r27, 0x0
    mr r29, r30
    li r31, 0x2
lbl_8004DCE4:
    addi r28, r29, 0x14c
    lha r0, 0x152(r29)
    cmpwi r0, 0x2
    beq lbl_8004DD4C
    mr r3, r28
    li r4, 0x1
    bl fn_8001D520
    mr r3, r28
    mr r4, r25
    bl fn_8001B780
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 30, 30
    bne lbl_8004DD1C
    sth r31, 0x6(r28)
lbl_8004DD1C:
    lwz r26, 0x84(r28)
    mr r3, r28
    mr r4, r25
    bl fn_8004E798
    addi r27, r27, 0x1
    stw r26, 0x84(r28)
    cmpwi r27, 0x2
    addi r29, r29, 0x2bc
    blt lbl_8004DCE4
    lha r3, 0x4(r28)
    li r4, 0x0
    bl fn_8002E03C
lbl_8004DD4C:
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8004DD60() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, lbl_802261D8@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    addi r31, r5, lbl_802261D8@l
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    mr r29, r3
    lha r0, 0x6(r3)
    cmpwi r0, 0x2
    beq lbl_8004DDF8
    li r4, 0x1
    bl fn_8001D520
    mr r3, r29
    mr r4, r30
    bl fn_8001B780
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 30, 30
    bne lbl_8004DDBC
    li r0, 0x2
    sth r0, 0x6(r29)
lbl_8004DDBC:
    lwz r31, 0x84(r29)
    mr r3, r29
    mr r4, r30
    bl fn_8004E798
    stw r31, 0x84(r29)
    li r4, 0x0
    lha r3, 0x4(r29)
    bl fn_8002E03C
    li r3, 0x1
    bl fn_8002DAB4
    cmpwi r3, 0x2
    bge lbl_8004DDF8
    li r3, -0x14
    li r4, 0x1
    bl fn_80059280
lbl_8004DDF8:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8004DE14() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, lbl_802261D8@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    addi r31, r5, lbl_802261D8@l
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    mr r29, r3
    lha r0, 0x6(r3)
    cmpwi r0, 0x2
    beq lbl_8004DED4
    li r4, 0x0
    bl fn_8001D520
    lhz r0, 0x0(r29)
    ori r0, r0, 0x2
    sth r0, 0x0(r29)
    lhz r0, 0x0(r29)
    rlwinm r0, r0, 0, 26, 23
    sth r0, 0x0(r29)
    lha r0, 0x4(r29)
    stw r0, 0x2b0(r29)
    lwz r0, 0x10(r31)
    cmpwi r0, 0x0
    bne lbl_8004DE88
    mr r3, r29
    li r4, 0x0
    bl fn_8002D7A0
lbl_8004DE88:
    lwz r0, 0x84(r31)
    cmpwi r0, 0x0
    beq lbl_8004DEA0
    lhz r0, 0x0(r29)
    ori r0, r0, 0x8
    sth r0, 0x0(r29)
lbl_8004DEA0:
    li r0, 0x1
    sth r0, 0x6(r29)
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 30, 30
    bne lbl_8004DEBC
    li r0, 0x2
    sth r0, 0x6(r29)
lbl_8004DEBC:
    mr r3, r29
    mr r4, r30
    bl fn_8004E81C
    lha r3, 0x4(r29)
    li r4, 0x0
    bl fn_8002E03C
lbl_8004DED4:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8004DEF0() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, lbl_802261D8@ha
    stw r0, 0x24(r1)
    stmw r26, 0x8(r1)
    addi r31, r5, lbl_802261D8@l
    mr r27, r3
    lwz r0, 0x18(r31)
    cmpwi r0, 0x0
    beq lbl_8004E308
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0xf
    beq lbl_8004E308
    lwz r0, 0x14(r31)
    cmplwi r0, 0x1b
    bgt lbl_8004E010
    lis r3, jumptable_80208DF0@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80208DF0@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lha r0, 0x4(r27)
    cmpwi r0, 0x2
    beq lbl_8004DF88
    bge lbl_8004DF6C
    cmpwi r0, 0x0
    beq lbl_8004DF78
    bge lbl_8004DF80
    b lbl_8004DF94
lbl_8004DF6C:
    cmpwi r0, 0x4
    bge lbl_8004DF94
    b lbl_8004DF90
lbl_8004DF78:
    li r30, 0xa
    b lbl_8004DF94
lbl_8004DF80:
    li r30, 0x8c
    b lbl_8004DF94
lbl_8004DF88:
    li r30, 0x17c
    b lbl_8004DF94
lbl_8004DF90:
    li r30, 0x1fc
lbl_8004DF94:
    li r29, 0x1ac
    b lbl_8004E030
    lha r0, 0x4(r27)
    li r5, 0x30
    cmpwi r0, 0x0
    beq lbl_8004DFB0
    li r5, 0x236
lbl_8004DFB0:
    lis r3, lbl_802261D8@ha
    mr r30, r5
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x10(r3)
    cmpwi r0, 0x6
    bne lbl_8004DFD0
    li r29, 0x1c
    b lbl_8004E030
lbl_8004DFD0:
    li r29, 0x1ac
    b lbl_8004E030
    lha r0, 0x4(r27)
    cmpwi r0, 0x0
    bne lbl_8004DFF0
    li r30, 0x30
    li r29, 0x1ac
    b lbl_8004E030
lbl_8004DFF0:
    li r30, 0x236
    li r29, 0x1ac
    b lbl_8004E030
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x10(r3)
    cmpwi r0, 0x6
    beq lbl_8004E308
lbl_8004E010:
    lha r0, 0x4(r27)
    cmpwi r0, 0x0
    bne lbl_8004E028
    li r30, 0x30
    li r29, 0x1ac
    b lbl_8004E030
lbl_8004E028:
    li r30, 0x236
    li r29, 0x1ac
lbl_8004E030:
    cmpwi r4, 0x0
    lha r28, 0x6(r27)
    beq lbl_8004E07C
    cmpwi r28, 0x2
    beq lbl_8004E060
    bge lbl_8004E054
    cmpwi r28, 0x0
    bge lbl_8004E078
    b lbl_8004E07C
lbl_8004E054:
    cmpwi r28, 0x4
    bge lbl_8004E07C
    b lbl_8004E078
lbl_8004E060:
    li r3, 0x0
    bl fn_8002DAB4
    cmpwi r3, 0x1
    beq lbl_8004E07C
    li r28, 0x1
    b lbl_8004E07C
lbl_8004E078:
    li r28, 0x1
lbl_8004E07C:
    lis r3, 0x8889
    lwz r5, 0x24(r31)
    subi r3, r3, 0x7777
    li r0, 0x3c
    mulhw r3, r3, r5
    add r3, r3, r5
    srawi r3, r3, 6
    srwi r4, r3, 31
    add r3, r3, r4
    mulli r3, r3, 0x78
    subf r4, r3, r5
    xor r0, r4, r0
    srawi r3, r0, 1
    and r0, r0, r4
    subf r0, r0, r3
    srwi. r26, r0, 31
    bne lbl_8004E1A4
    lwz r0, 0x18(r31)
    cmpwi r0, 0x4
    beq lbl_8004E0D8
    bge lbl_8004E1A4
    b lbl_8004E1A4
    b lbl_8004E1A4
lbl_8004E0D8:
    cmpwi r28, 0x2
    beq lbl_8004E124
    bge lbl_8004E1A4
    cmpwi r28, 0x0
    beq lbl_8004E170
    bge lbl_8004E0F8
    b lbl_8004E1A4
    b lbl_8004E1A4
lbl_8004E0F8:
    lwz r0, 0x14(r31)
    cmpwi r0, 0x2
    beq lbl_8004E10C
    cmpwi r0, 0x4
    bne lbl_8004E1A4
lbl_8004E10C:
    mr r3, r27
    mr r4, r30
    mr r5, r29
    li r6, 0x0
    bl fn_8004E31C
    b lbl_8004E1A4
lbl_8004E124:
    lwz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8004E1A4
    li r3, 0x0
    bl fn_8002DAB4
    cmpwi r3, 0x1
    bne lbl_8004E158
    mr r3, r27
    mr r4, r30
    mr r5, r29
    li r6, 0x0
    bl fn_8004E370
    b lbl_8004E1A4
lbl_8004E158:
    mr r3, r27
    mr r4, r30
    mr r5, r29
    li r6, 0x0
    bl print_wins
    b lbl_8004E1A4
lbl_8004E170:
    lwz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 2, 2
    bne lbl_8004E1A4
    lwz r0, 0x14(r31)
    cmpwi r0, 0x2
    beq lbl_8004E190
    cmpwi r0, 0x4
    bne lbl_8004E1A4
lbl_8004E190:
    mr r3, r27
    mr r4, r30
    mr r5, r29
    li r6, 0x0
    bl fn_8004E760
lbl_8004E1A4:
    cmpwi r26, 0x0
    beq lbl_8004E308
    lwz r0, 0x18(r31)
    cmpwi r0, 0x4
    beq lbl_8004E1C4
    bge lbl_8004E308
    b lbl_8004E308
    b lbl_8004E308
lbl_8004E1C4:
    cmpwi r28, 0x2
    beq lbl_8004E218
    bge lbl_8004E1E0
    cmpwi r28, 0x0
    beq lbl_8004E308
    bge lbl_8004E1EC
    b lbl_8004E308
lbl_8004E1E0:
    cmpwi r28, 0x4
    bge lbl_8004E308
    b lbl_8004E2E8
lbl_8004E1EC:
    lwz r0, 0x14(r31)
    cmpwi r0, 0x2
    beq lbl_8004E200
    cmpwi r0, 0x4
    bne lbl_8004E308
lbl_8004E200:
    mr r3, r27
    mr r4, r30
    mr r5, r29
    li r6, 0x0
    bl fn_8004E31C
    b lbl_8004E308
lbl_8004E218:
    lwz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_8004E23C
    mr r3, r27
    mr r4, r30
    mr r5, r29
    li r6, 0x0
    bl print_streak_or_rival
    b lbl_8004E308
lbl_8004E23C:
    li r3, 0x0
    bl fn_8002DAB4
    cmpwi r3, 0x1
    bne lbl_8004E264
    mr r3, r27
    mr r4, r30
    mr r5, r29
    li r6, 0x0
    bl fn_8004E370
    b lbl_8004E278
lbl_8004E264:
    mr r3, r27
    mr r4, r30
    mr r5, r29
    li r6, 0x0
    bl print_streak_or_rival
lbl_8004E278:
    lwz r0, 0x14(r31)
    cmpwi r0, 0x12
    beq lbl_8004E308
    li r3, 0x0
    bl fn_8002DAB4
    cmpwi r3, 0x1
    bne lbl_8004E2A8
    mr r3, r27
    mr r4, r30
    mr r5, r29
    li r6, 0x0
    bl fn_8004E618
lbl_8004E2A8:
    lwz r0, 0x14(r31)
    cmpwi r0, 0x17
    beq lbl_8004E2BC
    cmpwi r0, 0x3
    bne lbl_8004E308
lbl_8004E2BC:
    lha r0, 0x4(r27)
    cntlzw r0, r0
    srwi r0, r0, 5
    cmpwi r0, 0x1
    bne lbl_8004E308
    mr r3, r27
    mr r4, r30
    mr r5, r29
    li r6, 0x0
    bl fn_8004E618
    b lbl_8004E308
lbl_8004E2E8:
    lwz r0, 0x20(r27)
    cmpwi r0, 0x0
    blt lbl_8004E308
    mr r3, r27
    mr r4, r30
    mr r5, r29
    li r6, 0x0
    bl fn_8004E320
lbl_8004E308:
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8004E31C() {
    nofralloc
    blr
}

asm void fn_8004E320() {
    nofralloc
    stwu r1, -0x110(r1)
    mflr r0
    lis r4, 0x8889
    lis r6, lbl_80200A18@ha
    stw r0, 0x114(r1)
    subi r4, r4, 0x7777
    lwz r0, 0x20(r3)
    addi r3, r1, 0x8
    mulhw r5, r4, r0
    addi r4, r6, lbl_80200A18@l
    add r0, r5, r0
    srawi r0, r0, 5
    srwi r5, r0, 31
    add r5, r0, r5
    crclr 6
    bl sprintf
    lwz r0, 0x114(r1)
    mtlr r0
    addi r1, r1, 0x110
    blr
}

asm void fn_8004E370() {
    nofralloc
    stwu r1, -0x120(r1)
    mflr r0
    stw r0, 0x124(r1)
    stw r31, 0x11c(r1)
    mr r31, r5
    stw r30, 0x118(r1)
    mr r30, r4
    stw r29, 0x114(r1)
    mr r29, r3
    lhz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8004E544
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x10(r3)
    cmpwi r0, 0x6
    beq lbl_8004E544
    bl fn_8002DB54
    cmpwi r3, 0x0
    bne lbl_8004E544
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x14(r3)
    cmplwi r0, 0x1c
    bgt lbl_8004E41C
    lis r3, jumptable_80208E60@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80208E60@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    b lbl_8004E544
    b lbl_8004E544
    b lbl_8004E544
    b lbl_8004E544
    b lbl_8004E544
    b lbl_8004E544
    b lbl_8004E544
    b lbl_8004E544
    b lbl_8004E544
    b lbl_8004E544
    b lbl_8004E544
    b lbl_8004E544
lbl_8004E41C:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x221c(r3)
    cmplwi r3, 0x0
    beq lbl_8004E544
    lwz r0, 0x8(r3)
    cmpwi r0, 0x6
    bge lbl_8004E440
    b lbl_8004E44C
lbl_8004E440:
    cmpwi r0, 0xd
    bge lbl_8004E44C
    b lbl_8004E544
lbl_8004E44C:
    lwz r0, 0x84(r29)
    cmplwi r0, 0x0
    beq lbl_8004E544
    lis r4, 0x8889
    lis r3, 0x91a3
    subi r8, r4, 0x7777
    mulhw r4, r8, r0
    subi r3, r3, 0x4c3b
    add r5, r4, r0
    srawi r4, r5, 5
    srwi r6, r4, 31
    add r4, r4, r6
    mulli r4, r4, 0x3c
    subf r4, r4, r0
    mulli r4, r4, 0x64
    mulhw r6, r8, r4
    add r4, r6, r4
    srawi r7, r4, 5
    srawi r4, r5, 5
    srwi r5, r4, 31
    srwi r9, r7, 31
    add r6, r4, r5
    mulhw r4, r8, r6
    add r7, r7, r9
    mulhw r3, r3, r0
    add r4, r4, r6
    srawi r4, r4, 5
    add r0, r3, r0
    srwi r3, r4, 31
    srawi r0, r0, 11
    add r4, r4, r3
    srwi r3, r0, 31
    add. r3, r0, r3
    mulli r0, r4, 0x3c
    mr r5, r3
    subf r6, r0, r6
    bne lbl_8004E500
    lis r3, lbl_80200A28@ha
    mr r5, r6
    addi r4, r3, lbl_80200A28@l
    mr r6, r7
    addi r3, r1, 0x8
    crclr 6
    bl sprintf
    b lbl_8004E528
lbl_8004E500:
    cmpwi r3, 0x63
    ble lbl_8004E514
    li r7, 0x63
    li r5, 0x63
    li r6, 0x3b
lbl_8004E514:
    lis r3, lbl_80200A40@ha
    addi r4, r3, lbl_80200A40@l
    addi r3, r1, 0x8
    crclr 6
    bl sprintf
lbl_8004E528:
    lfs f1, lbl_80278BD8(r2)
    mr r3, r30
    lwz r7, 0x84(r29)
    mr r4, r31
    li r5, -0x1
    li r6, 0x1
    bl print_battle_text
lbl_8004E544:
    lwz r0, 0x124(r1)
    lwz r31, 0x11c(r1)
    lwz r30, 0x118(r1)
    lwz r29, 0x114(r1)
    mtlr r0
    addi r1, r1, 0x120
    blr
}

asm void print_wins() {
    nofralloc
    stwu r1, -0x120(r1)
    mflr r0
    stw r0, 0x124(r1)
    stw r31, 0x11c(r1)
    stw r30, 0x118(r1)
    mr r30, r5
    stw r29, 0x114(r1)
    mr r29, r4
    lwz r6, 0x60(r3)
    lwz r0, 0x64(r3)
    subf. r31, r6, r0
    bge lbl_8004E594
    li r31, 0x0
lbl_8004E594:
    cmpwi r31, 0x270f
    ble lbl_8004E5A0
    li r31, 0x270f
lbl_8004E5A0:
    cmpwi r31, 0x0
    ble lbl_8004E5FC
    cmpwi r31, 0x1
    bne lbl_8004E5C8
    lis r4, lbl_80200A58@ha
    addi r3, r1, 0x8
    addi r4, r4, lbl_80200A58@l
    crclr 6
    bl sprintf
    b lbl_8004E5E0
lbl_8004E5C8:
    lis r3, lbl_80200A64@ha
    mr r5, r31
    addi r4, r3, lbl_80200A64@l
    addi r3, r1, 0x8
    crclr 6
    bl sprintf
lbl_8004E5E0:
    lfs f1, lbl_80278BD8(r2)
    mr r3, r29
    mr r4, r30
    mr r7, r31
    li r5, -0x1
    li r6, 0x2
    bl print_battle_text
lbl_8004E5FC:
    lwz r0, 0x124(r1)
    lwz r31, 0x11c(r1)
    lwz r30, 0x118(r1)
    lwz r29, 0x114(r1)
    mtlr r0
    addi r1, r1, 0x120
    blr
}

asm void fn_8004E618() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r6, lbl_802261D8@ha
    stw r0, 0x14(r1)
    addi r6, r6, lbl_802261D8@l
    lwz r8, 0x221c(r6)
    lwz r6, 0x84(r6)
    cmplwi r8, 0x0
    addi r7, r6, 0x1
    beq lbl_8004E6AC
    lhz r0, 0x0(r3)
    lwz r3, 0x8(r8)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8004E6AC
    cmpwi r3, 0x7
    bge lbl_8004E65C
    b lbl_8004E668
lbl_8004E65C:
    cmpwi r3, 0xd
    bge lbl_8004E668
    b lbl_8004E6AC
lbl_8004E668:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x14(r3)
    cmplwi r0, 0x1c
    bgt lbl_8004E6AC
    lis r3, jumptable_80208ED4@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80208ED4@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lfs f1, lbl_80278BD8(r2)
    mr r3, r4
    mr r4, r5
    li r5, -0x1
    li r6, 0x5
    bl print_battle_text
lbl_8004E6AC:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void print_streak_or_rival() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lhz r6, 0x0(r3)
    rlwinm. r0, r6, 0, 26, 26
    bne lbl_8004E750
    rlwinm. r0, r6, 0, 29, 29
    bne lbl_8004E718
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x14(r3)
    cmpwi r0, 0x2
    beq lbl_8004E6F8
    cmpwi r0, 0x4
    bne lbl_8004E750
lbl_8004E6F8:
    lfs f1, lbl_80278BD8(r2)
    mr r3, r4
    mr r4, r5
    li r5, -0x1
    li r6, 0x0
    li r7, 0x0
    bl print_battle_text
    b lbl_8004E750
lbl_8004E718:
    lwz r7, 0x54(r3)
    cmpwi r7, 0x0
    beq lbl_8004E750
    cmpwi r7, 0x3e7
    ble lbl_8004E730
    li r7, 0x3e7
lbl_8004E730:
    cmpwi r7, 0x1
    beq lbl_8004E750
    lfs f1, lbl_80278BD8(r2)
    mr r3, r4
    mr r4, r5
    li r5, -0x1
    li r6, 0x3
    bl print_battle_text
lbl_8004E750:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8004E760() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r3, r4
    mr r4, r5
    stw r0, 0x14(r1)
    li r5, -0x1
    lfs f1, lbl_80278BD8(r2)
    li r6, 0x4
    li r7, 0x0
    bl print_battle_text
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8004E798() {
    nofralloc
    li r5, 0x0
    stw r5, 0x20(r3)
    stw r5, 0x50(r3)
    stw r5, 0x54(r3)
    stw r5, 0x58(r3)
    stw r5, 0x5c(r3)
    stw r5, 0x60(r3)
    stw r5, 0x64(r3)
    stw r5, 0x68(r3)
    stw r5, 0x6c(r3)
    lwz r4, 0x70(r3)
    addi r0, r4, 0x1
    stw r0, 0x70(r3)
    stw r5, 0x84(r3)
    stw r5, 0x88(r3)
    stw r5, 0x18(r3)
    lha r4, 0x10(r3)
    cmpwi r4, 0x7fff
    bge lbl_8004E7EC
    addi r0, r4, 0x1
    sth r0, 0x10(r3)
lbl_8004E7EC:
    lis r4, 0xcccd
    lwz r5, 0x2c(r3)
    subi r0, r4, 0x3333
    mulhwu r0, r0, r5
    srwi r0, r0, 3
    mulli r0, r0, 0xa
    subf r0, r0, r5
    cmplwi r0, 0x9
    beqlr
    addi r0, r5, 0x1
    stw r0, 0x2c(r3)
    blr
}

asm void fn_8004E81C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r5, 0x0
    stw r0, 0x14(r1)
    li r0, 0x1
    stw r5, 0x1c(r3)
    stw r5, 0x20(r3)
    sth r0, 0x10(r3)
    stw r5, 0x30(r3)
    stw r5, 0x2c(r3)
    stw r5, 0x30(r3)
    stw r5, 0x34(r3)
    stw r5, 0x18(r3)
    stw r5, 0x2b8(r3)
    sth r5, 0x40(r3)
    sth r5, 0x3a(r3)
    sth r5, 0x3c(r3)
    sth r5, 0x3e(r3)
    sth r5, 0x42(r3)
    sth r5, 0x44(r3)
    sth r5, 0x46(r3)
    sth r5, 0x48(r3)
    sth r5, 0x4a(r3)
    sth r5, 0x4c(r3)
    stw r5, 0x50(r3)
    stw r5, 0x54(r3)
    stw r5, 0x58(r3)
    stw r5, 0x5c(r3)
    stw r5, 0x60(r3)
    stw r5, 0x64(r3)
    stw r5, 0x68(r3)
    stw r5, 0x6c(r3)
    stw r5, 0x70(r3)
    stw r5, 0x74(r3)
    stw r5, 0x78(r3)
    stw r5, 0x7c(r3)
    stw r5, 0x80(r3)
    stw r5, 0x84(r3)
    stw r5, 0x88(r3)
    bl fn_8005ACFC
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8004E8CC() {
    nofralloc
    li r5, 0x0
    stw r5, 0x58(r3)
    lwz r4, 0x68(r3)
    addi r0, r4, 0x1
    stw r0, 0x68(r3)
    stw r5, 0x88(r3)
    lwz r0, 0x2c(r3)
    stw r0, 0x30(r3)
    blr
}

asm void fn_8004E8F0() {
    nofralloc
    blr
}

asm void fn_8004E8F4() {
    nofralloc
    lha r0, 0x4(r3)
    cmpwi r0, 0x0
    beq lbl_8004E904
    b lbl_8004E910
lbl_8004E904:
    li r11, 0x8
    li r12, 0x0
    b lbl_8004E918
lbl_8004E910:
    li r11, 0x4
    li r12, 0x0
lbl_8004E918:
    lis r4, 0x30c3
    sth r11, 0xa(r3)
    addi r9, r4, 0xc31
    addi r7, r11, 0x1
    mulhw r0, r9, r11
    sth r12, 0xc(r3)
    li r10, 0x0
    stw r10, 0x14(r3)
    addi r5, r11, 0x2
    sth r10, 0xe(r3)
    srawi r4, r0, 3
    stw r10, 0x94(r3)
    mulhw r0, r9, r7
    srwi r6, r4, 31
    stw r10, 0x90(r3)
    add r8, r4, r6
    srawi r4, r0, 3
    mulhw r0, r9, r5
    srwi r6, r4, 31
    add r4, r4, r6
    mulli r8, r8, 0x2a
    srawi r0, r0, 3
    mulli r6, r4, 0x2a
    srwi r4, r0, 31
    subf r8, r8, r11
    add r0, r0, r4
    stw r8, 0x98(r3)
    mulli r0, r0, 0x2a
    subf r4, r6, r7
    stw r4, 0x9c(r3)
    subf r0, r0, r5
    stw r0, 0xa0(r3)
    stw r12, 0xa4(r3)
    stw r12, 0xa8(r3)
    stw r12, 0xac(r3)
    stw r12, 0xa4(r3)
    stw r12, 0xa8(r3)
    stw r12, 0xac(r3)
    sth r10, 0x3a(r3)
    sth r10, 0x3c(r3)
    sth r10, 0x3e(r3)
    sth r10, 0x42(r3)
    sth r10, 0x44(r3)
    sth r10, 0x46(r3)
    sth r10, 0x48(r3)
    sth r10, 0x4a(r3)
    sth r10, 0x4c(r3)
    stw r10, 0x1c(r3)
    stw r10, 0x20(r3)
    stw r10, 0x84(r3)
    lwz r0, 0x28(r3)
    clrlwi r0, r0, 28
    stw r0, 0x28(r3)
    blr
}

asm void fn_8004E9F0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r4, 0x0
    stw r0, 0x14(r1)
    li r0, 0x0
    stw r31, 0xc(r1)
    mr r31, r3
    sth r0, 0x0(r3)
    bne lbl_8004EA20
    lhz r0, 0x0(r31)
    ori r0, r0, 0x1
    sth r0, 0x0(r31)
lbl_8004EA20:
    cmpwi r4, 0x1
    bne lbl_8004EA34
    lhz r0, 0x0(r31)
    ori r0, r0, 0x1
    sth r0, 0x0(r31)
lbl_8004EA34:
    cmpwi r4, 0x2
    bne lbl_8004EA48
    lhz r0, 0x0(r31)
    ori r0, r0, 0x1
    sth r0, 0x0(r31)
lbl_8004EA48:
    cmpwi r4, 0x3
    bne lbl_8004EA5C
    lhz r0, 0x0(r31)
    ori r0, r0, 0x1
    sth r0, 0x0(r31)
lbl_8004EA5C:
    sth r4, 0x4(r31)
    li r0, 0x0
    mr r3, r31
    stw r4, 0x2b0(r31)
    mr r4, r5
    sth r0, 0x6(r31)
    sth r0, 0x8(r31)
    bl fn_8004E8F4
    li r3, 0x0
    li r0, 0x4b
    stw r3, 0x1c(r31)
    stw r3, 0x20(r31)
    stw r3, 0x28(r31)
    sth r3, 0x10(r31)
    stw r3, 0x2c(r31)
    stw r3, 0x30(r31)
    stw r3, 0x34(r31)
    stw r3, 0x18(r31)
    sth r0, 0x38(r31)
    sth r3, 0x40(r31)
    stw r3, 0x2b8(r31)
    stw r3, 0x50(r31)
    stw r3, 0x54(r31)
    stw r3, 0x58(r31)
    stw r3, 0x5c(r31)
    stw r3, 0x60(r31)
    stw r3, 0x64(r31)
    stw r3, 0x68(r31)
    stw r3, 0x6c(r31)
    stw r3, 0x70(r31)
    stw r3, 0x74(r31)
    stw r3, 0x78(r31)
    stw r3, 0x7c(r31)
    stw r3, 0x80(r31)
    stw r3, 0x84(r31)
    stw r3, 0x88(r31)
    lwz r31, 0xc(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8004EB00() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r7, 0x8889
    lis r6, 0x91a3
    subi r9, r7, 0x7777
    stw r0, 0x14(r1)
    mulhw r7, r9, r5
    subi r0, r6, 0x4c3b
    add r7, r7, r5
    srawi r6, r7, 5
    srwi r8, r6, 31
    add r6, r6, r8
    mulli r6, r6, 0x3c
    subf r6, r6, r5
    mulli r6, r6, 0x64
    mulhw r8, r9, r6
    add r6, r8, r6
    srawi r8, r6, 5
    srawi r6, r7, 5
    srwi r7, r6, 31
    srwi r10, r8, 31
    add r7, r6, r7
    mulhw r6, r9, r7
    add r8, r8, r10
    mulhw r0, r0, r5
    add r6, r6, r7
    srawi r6, r6, 5
    add r0, r0, r5
    srwi r5, r6, 31
    srawi r0, r0, 11
    add r6, r6, r5
    srwi r5, r0, 31
    add r5, r0, r5
    mulli r0, r6, 0x3c
    cmpwi r5, 0x63
    mr r9, r5
    subf r10, r0, r7
    ble lbl_8004EBA4
    li r8, 0x63
    li r9, 0x63
    li r10, 0x3b
lbl_8004EBA4:
    lis r5, lbl_80200A74@ha
    stw r8, 0x8(r1)
    addi r8, r5, lbl_80200A74@l
    li r6, 0x16
    li r5, 0x16
    li r7, -0x1
    crclr 6
    bl print_text_to_screen
    lwz r0, 0x14(r1)
    li r3, 0x44
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void print_number_text() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    li r6, 0x16
    li r7, -0x1
    stw r0, 0x24(r1)
    la r8, lbl_80278BDC(r2)
    stw r31, 0x1c(r1)
    mr r31, r5
    li r5, 0x16
    mr r9, r31
    crclr 6
    bl print_text_to_screen
    mr r5, r31
    addi r3, r1, 0x8
    la r4, lbl_80278BDC(r2)
    crclr 6
    bl sprintf
    lwz r0, 0x24(r1)
    slwi r3, r3, 4
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void print_battle_text() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmpwi r6, 0x3
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r7
    stw r30, 0x18(r1)
    mr r30, r5
    stw r29, 0x14(r1)
    mr r29, r4
    stw r28, 0x10(r1)
    mr r28, r3
    beq lbl_8004EDB4
    bge lbl_8004EC84
    cmpwi r6, 0x1
    beq lbl_8004ECD8
    bge lbl_8004ED48
    cmpwi r6, 0x0
    bge lbl_8004EC94
    b lbl_8004EF3C
lbl_8004EC84:
    cmpwi r6, 0x5
    beq lbl_8004EECC
    bge lbl_8004EF3C
    b lbl_8004EE80
lbl_8004EC94:
    cmpwi r28, 0x236
    bne lbl_8004ECBC
    mr r7, r30
    subi r3, r28, 0x42
    li r5, 0x16
    li r6, 0x16
    la r8, lbl_80278BE0(r2)
    crclr 6
    bl print_text_to_screen
    b lbl_8004EF3C
lbl_8004ECBC:
    mr r7, r30
    li r5, 0x16
    li r6, 0x16
    la r8, lbl_80278BE0(r2)
    crclr 6
    bl print_text_to_screen
    b lbl_8004EF3C
lbl_8004ECD8:
    cmpwi r28, 0x236
    bne lbl_8004ED14
    lis r3, lbl_80200A94@ha
    mr r7, r30
    addi r8, r3, lbl_80200A94@l
    li r5, 0x16
    li r3, 0x16d
    li r6, 0x16
    crclr 6
    bl print_text_to_screen
    mr r4, r29
    mr r5, r31
    li r3, 0x16d
    bl fn_8004EB00
    b lbl_8004EF3C
lbl_8004ED14:
    lis r3, lbl_80200A94@ha
    mr r7, r30
    addi r8, r3, lbl_80200A94@l
    li r5, 0x16
    li r3, 0xf
    li r6, 0x16
    crclr 6
    bl print_text_to_screen
    mr r4, r29
    mr r5, r31
    li r3, 0xf
    bl fn_8004EB00
    b lbl_8004EF3C
lbl_8004ED48:
    cmpwi r28, 0x236
    bne lbl_8004ED84
    mr r5, r31
    subi r3, r28, 0x42
    bl print_number_text
    add r3, r3, r28
    mr r4, r29
    mr r7, r30
    li r5, 0x16
    subi r3, r3, 0x40
    li r6, 0x16
    la r8, lbl_80278BE8(r2)
    crclr 6
    bl print_text_to_screen
    b lbl_8004EF3C
lbl_8004ED84:
    mr r5, r31
    bl print_number_text
    add r3, r3, r28
    mr r4, r29
    mr r7, r30
    li r5, 0x16
    li r6, 0x16
    la r8, lbl_80278BE8(r2)
    crclr 6
    addi r3, r3, 0x2
    bl print_text_to_screen
    b lbl_8004EF3C
lbl_8004EDB4:
    cmpwi r28, 0x236
    bne lbl_8004EE20
    mr r5, r31
    subi r3, r28, 0x42
    bl print_number_text
    cmpwi r31, 0x1
    bne lbl_8004EDF8
    add r3, r3, r28
    mr r4, r29
    mr r7, r30
    li r5, 0x16
    subi r3, r3, 0x40
    li r6, 0x16
    la r8, lbl_80278BE8(r2)
    crclr 6
    bl print_text_to_screen
    b lbl_8004EF3C
lbl_8004EDF8:
    add r3, r3, r28
    mr r4, r29
    mr r7, r30
    li r5, 0x16
    subi r3, r3, 0x40
    li r6, 0x16
    la r8, lbl_80278BEC(r2)
    crclr 6
    bl print_text_to_screen
    b lbl_8004EF3C
lbl_8004EE20:
    mr r5, r31
    bl print_number_text
    cmpwi r31, 0x1
    bne lbl_8004EE58
    add r3, r3, r28
    mr r4, r29
    mr r7, r30
    li r5, 0x16
    li r6, 0x16
    la r8, lbl_80278BE8(r2)
    crclr 6
    addi r3, r3, 0x2
    bl print_text_to_screen
    b lbl_8004EF3C
lbl_8004EE58:
    add r3, r3, r28
    mr r4, r29
    mr r7, r30
    li r5, 0x16
    li r6, 0x16
    la r8, lbl_80278BEC(r2)
    crclr 6
    addi r3, r3, 0x2
    bl print_text_to_screen
    b lbl_8004EF3C
lbl_8004EE80:
    cmpwi r28, 0x236
    bne lbl_8004EEAC
    lis r3, lbl_80200AA0@ha
    mr r7, r30
    addi r8, r3, lbl_80200AA0@l
    li r5, 0x16
    subi r3, r28, 0x42
    li r6, 0x16
    crclr 6
    bl print_text_to_screen
    b lbl_8004EF3C
lbl_8004EEAC:
    lis r5, lbl_80200AA0@ha
    mr r7, r30
    addi r8, r5, lbl_80200AA0@l
    li r6, 0x16
    li r5, 0x16
    crclr 6
    bl print_text_to_screen
    b lbl_8004EF3C
lbl_8004EECC:
    cmpwi r28, 0x236
    bne lbl_8004EEE4
    mr r5, r31
    li r3, 0x30
    bl print_number_text
    b lbl_8004EEF0
lbl_8004EEE4:
    mr r5, r31
    li r3, 0x1f4
    bl print_number_text
lbl_8004EEF0:
    cmpwi r28, 0x236
    bne lbl_8004EF1C
    mr r4, r29
    mr r7, r30
    addi r3, r3, 0x32
    li r5, 0x16
    li r6, 0x16
    la r8, lbl_80278BF4(r2)
    crclr 6
    bl print_text_to_screen2
    b lbl_8004EF3C
lbl_8004EF1C:
    mr r4, r29
    mr r7, r30
    addi r3, r3, 0x1f6
    li r5, 0x16
    li r6, 0x16
    la r8, lbl_80278BF4(r2)
    crclr 6
    bl print_text_to_screen2
lbl_8004EF3C:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void print_text_to_screen2() {
    nofralloc
    stwu r1, -0x490(r1)
    mflr r0
    stw r0, 0x494(r1)
    stmw r26, 0x478(r1)
    mr r26, r3
    mr r27, r4
    mr r28, r5
    mr r29, r6
    mr r30, r7
    bne cr1, lbl_8004EFA4
    stfd f1, 0x28(r1)
    stfd f2, 0x30(r1)
    stfd f3, 0x38(r1)
    stfd f4, 0x40(r1)
    stfd f5, 0x48(r1)
    stfd f6, 0x50(r1)
    stfd f7, 0x58(r1)
    stfd f8, 0x60(r1)
lbl_8004EFA4:
    addi r11, r1, 0x498
    addi r0, r1, 0x8
    lis r12, 0x600
    stw r3, 0x8(r1)
    addi r31, r1, 0x68
    addi r3, r1, 0x74
    stw r4, 0xc(r1)
    mr r4, r8
    stw r5, 0x10(r1)
    mr r5, r31
    stw r6, 0x14(r1)
    stw r7, 0x18(r1)
    stw r8, 0x1c(r1)
    stw r9, 0x20(r1)
    stw r10, 0x24(r1)
    stw r12, 0x68(r1)
    stw r11, 0x6c(r1)
    stw r0, 0x70(r1)
    bl vsprintf
    mr r3, r30
    bl set_text_color
    li r3, 0x21
    bl set_text_properties
    clrlwi r3, r28, 24
    clrlwi r4, r29, 24
    bl set_text_size
    extsh r3, r26
    extsh r4, r27
    bl set_text_position
    addi r3, r1, 0x74
    bl set_text
    li r3, -0x22
    bl fn_80082EDC
    lmw r26, 0x478(r1)
    lwz r0, 0x494(r1)
    mtlr r0
    addi r1, r1, 0x490
    blr
}

asm void fn_8004F03C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r0, 0x0(r3)
    clrlwi r0, r0, 1
    stw r0, 0x0(r3)
    lwz r0, 0x150(r3)
    ori r0, r0, 0x4
    stw r0, 0x150(r3)
    bl fn_80017E9C
    mr r3, r31
    bl fn_8004F550
    lwz r0, 0x0(r3)
    rlwinm r0, r0, 0, 19, 17
    stw r0, 0x0(r3)
    lwz r0, 0x1c(r31)
    cmpwi r0, 0x8
    bne lbl_8004F0BC
    lis r4, lbl_8022342C@ha
    lis r3, 0x1
    addi r5, r4, lbl_8022342C@l
    li r0, 0x1
    stw r0, 0x60(r5)
    li r0, 0x30
    addi r3, r3, -0x8000
    lwz r4, 0x4(r31)
    stw r4, 0x64(r5)
    stw r0, 0x68(r5)
    bl TskSendMsg
lbl_8004F0BC:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8004F0D0() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stw r31, 0x3c(r1)
    stw r30, 0x38(r1)
    stw r29, 0x34(r1)
    stw r28, 0x30(r1)
    mr r31, r3
    lis r3, lbl_802261C8@ha
    lwz r4, 0x110(r31)
    addi r30, r3, lbl_802261C8@l
    fmr f31, f1
    lfs f0, lbl_80278C00(r2)
    lwz r3, 0x3c(r4)
    li r28, 0x0
    lwz r3, 0xa8(r3)
    lfs f1, 0x50(r3)
    stfs f1, 0x18(r1)
    lfs f1, 0x60(r3)
    stfs f1, 0x1c(r1)
    lfs f1, 0x70(r3)
    stfs f1, 0x20(r1)
    stfs f0, 0x1c(r1)
lbl_8004F134:
    lwz r0, 0x970(r31)
    lwz r3, 0x0(r30)
    cmplw r0, r3
    beq lbl_8004F1C0
    lwz r29, 0xc(r3)
    b lbl_8004F1B8
lbl_8004F14C:
    lwz r3, 0x0(r29)
    lwz r0, 0x128(r3)
    clrrwi. r0, r0, 31
    beq lbl_8004F1B4
    lwz r0, 0x2bc(r3)
    cmpwi r0, 0x0
    ble lbl_8004F1B4
    lwz r5, 0x110(r3)
    addi r3, r1, 0x18
    lfs f0, lbl_80278C00(r2)
    addi r4, r1, 0xc
    lwz r5, 0x3c(r5)
    lwz r5, 0xa8(r5)
    lfs f1, 0x50(r5)
    stfs f1, 0xc(r1)
    lfs f1, 0x60(r5)
    stfs f1, 0x10(r1)
    lfs f1, 0x70(r5)
    stfs f1, 0x14(r1)
    stfs f0, 0x10(r1)
    bl PSVECDistance
    fcmpo cr0, f1, f31
    cror eq, lt, eq
    bne lbl_8004F1B4
    li r3, 0x1
    b lbl_8004F20C
lbl_8004F1B4:
    lwz r29, 0xc(r29)
lbl_8004F1B8:
    cmplwi r29, 0x0
    bne lbl_8004F14C
lbl_8004F1C0:
    addi r28, r28, 0x1
    addi r30, r30, 0x4
    cmpwi r28, 0x4
    blt lbl_8004F134
    mr r3, r31
    addi r5, r1, 0x8
    li r4, 0x2
    bl fn_8010CA24
    lfs f0, lbl_80278C04(r2)
    fcmpu cr0, f0, f1
    bne lbl_8004F1F4
    li r3, 0x0
    b lbl_8004F20C
lbl_8004F1F4:
    lfs f0, lbl_80278C08(r2)
    fmuls f0, f0, f31
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    mfcr r0
    extrwi r3, r0, 1, 2
lbl_8004F20C:
    psq_l f31, 0x48(r1), 0, 0
    lwz r0, 0x54(r1)
    lfd f31, 0x40(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    lwz r29, 0x34(r1)
    lwz r28, 0x30(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_8004F234() {
    nofralloc
    lis r4, lbl_802261C8@ha
    li r0, 0x4
    addi r5, r4, lbl_802261C8@l
    mtctr r0
lbl_8004F244:
    lwz r4, 0x0(r5)
    lwz r7, 0xc(r4)
    b lbl_8004F2C0
lbl_8004F250:
    lwz r4, 0x0(r7)
    cmplw r4, r3
    beq lbl_8004F2BC
    lwz r6, 0x0(r4)
    clrlwi. r0, r6, 31
    beq lbl_8004F2BC
    rlwinm. r0, r6, 0, 2, 2
    bne lbl_8004F2BC
    lwz r0, 0x868(r4)
    cmpwi r0, 0x0
    bne lbl_8004F2BC
    lwz r0, 0x128(r4)
    clrrwi. r0, r0, 30
    beq lbl_8004F2BC
    lwz r0, 0x138(r4)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8004F2A8
    lwz r0, 0x148(r4)
    rlwinm. r0, r0, 0, 4, 4
    beq lbl_8004F2A8
    lwz r3, 0x1c(r4)
    blr
lbl_8004F2A8:
    lwz r0, 0x148(r4)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_8004F2BC
    lwz r3, 0x1c(r4)
    blr
lbl_8004F2BC:
    lwz r7, 0xc(r7)
lbl_8004F2C0:
    cmplwi r7, 0x0
    bne lbl_8004F250
    addi r5, r5, 0x4
    bdnz lbl_8004F244
    li r3, 0x0
    blr
}

asm void fn_8004F2D8() {
    nofralloc
    lis r4, lbl_802261C8@ha
    li r0, 0x2
    addi r5, r4, lbl_802261C8@l
    li r8, 0x0
    mtctr r0
lbl_8004F2EC:
    lwz r4, 0x0(r5)
    lwz r7, 0xc(r4)
    b lbl_8004F35C
lbl_8004F2F8:
    lwz r4, 0x0(r7)
    cmplw r4, r3
    beq lbl_8004F358
    lwz r6, 0x0(r4)
    clrlwi. r0, r6, 31
    beq lbl_8004F358
    rlwinm. r0, r6, 0, 2, 2
    bne lbl_8004F358
    lwz r0, 0x868(r4)
    cmpwi r0, 0x0
    bne lbl_8004F358
    lwz r0, 0x128(r4)
    clrrwi. r0, r0, 30
    beq lbl_8004F358
    lwz r0, 0x138(r4)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8004F344
    lwz r3, 0x1c(r4)
    blr
lbl_8004F344:
    lwz r0, 0x148(r4)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_8004F358
    lwz r3, 0x1c(r4)
    blr
lbl_8004F358:
    lwz r7, 0xc(r7)
lbl_8004F35C:
    cmplwi r7, 0x0
    bne lbl_8004F2F8
    lwzu r4, 0x4(r5)
    lwz r7, 0xc(r4)
    b lbl_8004F3D4
lbl_8004F370:
    lwz r4, 0x0(r7)
    cmplw r4, r3
    beq lbl_8004F3D0
    lwz r6, 0x0(r4)
    clrlwi. r0, r6, 31
    beq lbl_8004F3D0
    rlwinm. r0, r6, 0, 2, 2
    bne lbl_8004F3D0
    lwz r0, 0x868(r4)
    cmpwi r0, 0x0
    bne lbl_8004F3D0
    lwz r0, 0x128(r4)
    clrrwi. r0, r0, 30
    beq lbl_8004F3D0
    lwz r0, 0x138(r4)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8004F3BC
    lwz r3, 0x1c(r4)
    blr
lbl_8004F3BC:
    lwz r0, 0x148(r4)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_8004F3D0
    lwz r3, 0x1c(r4)
    blr
lbl_8004F3D0:
    lwz r7, 0xc(r7)
lbl_8004F3D4:
    cmplwi r7, 0x0
    bne lbl_8004F370
    addi r5, r5, 0x4
    addi r8, r8, 0x1
    bdnz lbl_8004F2EC
    li r3, 0x0
    blr
}

asm void fn_8004F3F0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r3
    beq lbl_8004F430
    bl fn_8004F460
    cmpwi r3, 0x0
    beq lbl_8004F448
    lwz r0, 0x86c(r31)
    cmpwi r0, 0x0
    ble lbl_8004F448
    cmpwi r0, 0x1d
    bgt lbl_8004F448
    li r3, 0x1
    b lbl_8004F44C
lbl_8004F430:
    li r3, 0x0
    bl fn_8004F460
    cmpwi r3, 0x0
    beq lbl_8004F448
    li r3, 0x1
    b lbl_8004F44C
lbl_8004F448:
    li r3, 0x0
lbl_8004F44C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8004F460() {
    nofralloc
    lis r4, lbl_802261C8@ha
    addi r5, r4, lbl_802261C8@l
    lwz r4, 0x0(r5)
    lwz r6, 0xc(r4)
    b lbl_8004F498
lbl_8004F474:
    lwz r4, 0x0(r6)
    cmplw r4, r3
    beq lbl_8004F494
    lwz r0, 0x148(r4)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_8004F494
    lwz r3, 0x1c(r4)
    blr
lbl_8004F494:
    lwz r6, 0xc(r6)
lbl_8004F498:
    cmplwi r6, 0x0
    bne lbl_8004F474
    lwzu r4, 0x4(r5)
    lwz r6, 0xc(r4)
    b lbl_8004F4D0
lbl_8004F4AC:
    lwz r4, 0x0(r6)
    cmplw r4, r3
    beq lbl_8004F4CC
    lwz r0, 0x148(r4)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_8004F4CC
    lwz r3, 0x1c(r4)
    blr
lbl_8004F4CC:
    lwz r6, 0xc(r6)
lbl_8004F4D0:
    cmplwi r6, 0x0
    bne lbl_8004F4AC
    lwzu r4, 0x4(r5)
    lwz r6, 0xc(r4)
    b lbl_8004F508
lbl_8004F4E4:
    lwz r4, 0x0(r6)
    cmplw r4, r3
    beq lbl_8004F504
    lwz r0, 0x148(r4)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_8004F504
    lwz r3, 0x1c(r4)
    blr
lbl_8004F504:
    lwz r6, 0xc(r6)
lbl_8004F508:
    cmplwi r6, 0x0
    bne lbl_8004F4E4
    lwz r4, 0x4(r5)
    lwz r6, 0xc(r4)
    b lbl_8004F540
lbl_8004F51C:
    lwz r4, 0x0(r6)
    cmplw r4, r3
    beq lbl_8004F53C
    lwz r0, 0x148(r4)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_8004F53C
    lwz r3, 0x1c(r4)
    blr
lbl_8004F53C:
    lwz r6, 0xc(r6)
lbl_8004F540:
    cmplwi r6, 0x0
    bne lbl_8004F51C
    li r3, 0x0
    blr
}

asm void fn_8004F550() {
    nofralloc
    lwz r3, 0x974(r3)
    lwz r3, 0x4(r3)
    cmplwi r3, 0x0
    bne lbl_8004F568
    li r3, 0x0
    blr
lbl_8004F568:
    lwz r3, 0x0(r3)
    blr
}

asm void fn_8004F570() {
    nofralloc
    lwz r3, 0x974(r3)
    lwz r3, 0x8(r3)
    cmplwi r3, 0x0
    bne lbl_8004F588
    li r3, 0x0
    blr
lbl_8004F588:
    lwz r3, 0x0(r3)
    blr
}

asm void play_hiki_or_hiki2_sound() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, lbl_802261D8@ha
    mr r8, r3
    stw r0, 0x14(r1)
    li r0, 0xc
    addi r5, r5, lbl_802261D8@l
    li r6, 0x0
    mtctr r0
lbl_8004F5B4:
    lwz r3, 0x2220(r5)
    cmplwi r3, 0x0
    beq lbl_8004F630
    lwz r0, 0x1c(r3)
    cmpw r0, r4
    bne lbl_8004F630
    rlwinm r0, r8, 0, 20, 23
    cmpwi r0, 0xb00
    bne lbl_8004F614
    lis r3, lbl_802261D8@ha
    slwi r0, r6, 2
    addi r4, r3, lbl_802261D8@l
    li r3, 0x300
    add r4, r4, r0
    li r5, 0x7f00
    lwz r4, 0x2220(r4)
    li r6, 0x0
    li r7, 0x0
    lwz r4, 0x844(r4)
    subi r0, r4, 0xb
    slwi r0, r0, 8
    add r4, r8, r0
    bl sound_queue_add
    b lbl_8004F63C
lbl_8004F614:
    mr r4, r8
    li r3, 0x30a
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_8004F63C
lbl_8004F630:
    addi r5, r5, 0x4
    addi r6, r6, 0x1
    bdnz lbl_8004F5B4
lbl_8004F63C:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8004F64C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r4
    stw r30, 0x18(r1)
    mr r30, r3
    lwz r3, 0x110(r4)
    addi r4, r1, 0x8
    bl movement_set_chr
    lwz r3, 0x110(r30)
    addi r4, r1, 0x8
    bl fn_800655C4
    lwz r4, 0x1b0(r31)
    mr r3, r31
    bl fn_80041FF8
    lwz r4, 0x1ac(r30)
    mr r5, r3
    lwz r0, 0x1b0(r30)
    lwz r3, 0x110(r30)
    subf r0, r4, r0
    subf r4, r0, r5
    bl fn_8006593C
    lwz r3, 0x110(r30)
    addi r4, r30, 0x19c
    bl movement_set_chr
    lwz r3, 0x110(r30)
    bl fn_800654B4
    stw r3, 0x1b0(r30)
    mr r3, r30
    lwz r4, 0x1b0(r30)
    bl fn_80041FF8
    stw r3, 0x1ac(r30)
    mr r3, r30
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8004F6EC() {
    nofralloc
    lwz r3, 0x970(r3)
    lwz r4, 0xc(r3)
    b lbl_8004F70C
lbl_8004F6F8:
    lwz r3, 0x0(r4)
    lwz r0, 0x1c(r3)
    cmpwi r0, 0x6
    beqlr
    lwz r4, 0xc(r4)
lbl_8004F70C:
    cmplwi r4, 0x0
    bne lbl_8004F6F8
    li r3, 0x0
    blr
}

asm void fn_8004F71C() {
    nofralloc
    lis r4, lbl_802261D8@ha
    lwz r5, 0x970(r3)
    addi r3, r4, lbl_802261D8@l
    lwz r0, 0x34(r3)
    cmpwi r0, 0x3
    beq lbl_8004F73C
    li r3, 0x0
    blr
lbl_8004F73C:
    lis r3, lbl_802261C8@ha
    li r0, 0x4
    addi r4, r3, lbl_802261C8@l
    mtctr r0
lbl_8004F74C:
    lwz r3, 0x0(r4)
    cmplw r5, r3
    beq lbl_8004F7D0
    lwz r7, 0xc(r3)
    b lbl_8004F7C8
lbl_8004F760:
    lwz r3, 0x0(r7)
    lwz r0, 0x1c(r3)
    cmpwi r0, 0x3
    bne lbl_8004F7C4
    lwz r6, 0x40(r3)
    cmplwi r6, 0x0
    beq lbl_8004F7C4
    lwz r0, 0x1c(r6)
    cmpwi r0, 0x6
    bne lbl_8004F7C4
    lwz r0, 0x128(r3)
    clrrwi. r0, r0, 31
    beq lbl_8004F7C4
    lwz r0, 0x138(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8004F7C4
    lwz r0, 0x2bc(r3)
    cmpwi r0, 0x0
    beq lbl_8004F7C4
    lwz r6, 0x114(r3)
    cmplwi r6, 0x0
    beq lbl_8004F7C4
    lwz r0, 0x20(r6)
    cmpwi r0, 0x1b2
    beqlr
lbl_8004F7C4:
    lwz r7, 0xc(r7)
lbl_8004F7C8:
    cmplwi r7, 0x0
    bne lbl_8004F760
lbl_8004F7D0:
    addi r4, r4, 0x4
    bdnz lbl_8004F74C
    li r3, 0x0
    blr
}

asm void fn_8004F7E0() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stfd f30, 0x30(r1)
    psq_st f30, 0x38(r1), 0, 0
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    mr r30, r3
    lwz r3, 0x974(r3)
    lwz r3, 0x4(r3)
    cmplwi r3, 0x0
    bne lbl_8004F820
    li r3, 0x1
    b lbl_8004F968
lbl_8004F820:
    lwz r31, 0x0(r3)
    addi r4, r1, 0x14
    lwz r3, 0x110(r30)
    bl movement_set_chr
    lwz r3, 0x110(r31)
    addi r4, r1, 0x8
    bl movement_set_chr
    lfs f5, 0x174(r30)
    addi r3, r1, 0x14
    lfs f2, 0x14(r1)
    stfs f5, 0x18(r1)
    lfs f0, 0x8(r1)
    lfs f4, 0x174(r31)
    lfs f1, 0x1c(r1)
    fsubs f3, f2, f0
    lfs f0, 0x10(r1)
    fsubs f2, f5, f4
    stfs f4, 0xc(r1)
    fsubs f0, f1, f0
    stfs f3, 0x14(r1)
    stfs f2, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl PSVECMag
    fmr f30, f1
    lwz r3, 0x110(r30)
    addi r4, r1, 0x14
    bl movement_set_chr
    lwz r3, 0x40(r30)
    addi r4, r1, 0x8
    lwz r3, 0x110(r3)
    bl movement_set_chr
    lfs f5, 0x174(r30)
    addi r3, r1, 0x14
    lfs f2, 0x14(r1)
    stfs f5, 0x18(r1)
    lfs f0, 0x8(r1)
    lwz r4, 0x40(r30)
    lfs f1, 0x1c(r1)
    fsubs f3, f2, f0
    lfs f4, 0x174(r4)
    lfs f0, 0x10(r1)
    fsubs f2, f5, f4
    stfs f4, 0xc(r1)
    fsubs f0, f1, f0
    stfs f3, 0x14(r1)
    stfs f2, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl PSVECMag
    fmr f31, f1
    fcmpo cr0, f30, f31
    bge lbl_8004F8F4
    li r3, 0x0
    b lbl_8004F968
lbl_8004F8F4:
    lwz r3, 0x110(r31)
    addi r4, r1, 0x14
    bl movement_set_chr
    lwz r3, 0x40(r30)
    addi r4, r1, 0x8
    lwz r3, 0x110(r3)
    bl movement_set_chr
    lfs f5, 0x174(r31)
    addi r3, r1, 0x14
    lfs f2, 0x14(r1)
    stfs f5, 0x18(r1)
    lfs f0, 0x8(r1)
    lwz r4, 0x40(r30)
    lfs f1, 0x1c(r1)
    fsubs f3, f2, f0
    lfs f4, 0x174(r4)
    lfs f0, 0x10(r1)
    fsubs f2, f5, f4
    stfs f4, 0xc(r1)
    fsubs f0, f1, f0
    stfs f3, 0x14(r1)
    stfs f2, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl PSVECMag
    fcmpo cr0, f1, f31
    mfcr r0
    srwi r0, r0, 31
    cntlzw r0, r0
    srwi r3, r0, 5
lbl_8004F968:
    psq_l f31, 0x48(r1), 0, 0
    lfd f31, 0x40(r1)
    psq_l f30, 0x38(r1), 0, 0
    lfd f30, 0x30(r1)
    lwz r31, 0x2c(r1)
    lwz r0, 0x54(r1)
    lwz r30, 0x28(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void karasu_logic() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    mr r31, r3
    stw r30, 0x38(r1)
    lwz r0, 0x1c(r3)
    cmpwi r0, 0xf
    bne lbl_8004FAF8
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_8004FAF8
    lwz r0, 0x868(r31)
    cmpwi r0, 0x0
    bne lbl_8004FAF8
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    bne lbl_8004FAF8
    lwz r0, 0x854(r31)
    rlwinm r0, r0, 0, 23, 21
    stw r0, 0x854(r31)
    lwz r0, 0x128(r31)
    andis. r0, r0, 0xc010
    bne lbl_8004FAF8
    lwz r0, 0x148(r31)
    rlwinm. r0, r0, 0, 8, 9
    bne lbl_8004FAF8
    lwz r0, 0x130(r31)
    clrlwi. r0, r0, 31
    bne lbl_8004FAF8
    lis r3, 0x200
    lwz r4, 0x0(r31)
    addi r0, r3, 0x1800
    and. r0, r4, r0
    bne lbl_8004FAF8
    lwz r3, 0x974(r31)
    lwz r3, 0x4(r3)
    cmplwi r3, 0x0
    beq lbl_8004FAF8
    lwz r30, 0x0(r3)
    lwz r0, 0x130(r30)
    clrlwi. r0, r0, 31
    bne lbl_8004FAF8
    lwz r0, 0x148(r30)
    rlwinm. r0, r0, 0, 8, 8
    bne lbl_8004FAF8
    lis r3, 0x11
    lwz r4, 0x128(r30)
    addi r0, r3, -0x8000
    and. r0, r4, r0
    bne lbl_8004FAF8
    lwz r3, 0x110(r31)
    addi r4, r1, 0x20
    bl movement_set_chr
    lwz r3, 0x110(r30)
    addi r4, r1, 0x14
    bl movement_set_chr
    lfs f5, 0x24(r1)
    addi r3, r1, 0x8
    lfs f0, 0x18(r1)
    lfs f4, 0x20(r1)
    fsubs f2, f5, f0
    lfs f3, 0x14(r1)
    lfs f1, 0x28(r1)
    lfs f0, 0x1c(r1)
    fsubs f3, f4, f3
    stfs f2, 0xc(r1)
    fsubs f0, f1, f0
    stfs f3, 0x8(r1)
    stfs f0, 0x10(r1)
    stfs f5, 0xc(r1)
    bl PSVECMag
    lfd f0, lbl_80278C10(r2)
    fcmpo cr0, f1, f0
    ble lbl_8004FAE0
    lwz r0, 0x23c(r31)
    cmpwi r0, 0x1
    bne lbl_8004FAE0
    li r0, 0xaf
    stw r0, 0x248(r31)
    lwz r0, 0x0(r31)
    ori r0, r0, 0x800
    stw r0, 0x0(r31)
lbl_8004FAE0:
    lfd f0, lbl_80278C10(r2)
    fcmpo cr0, f1, f0
    bge lbl_8004FAF8
    lwz r0, 0x14c(r31)
    ori r0, r0, 0x1000
    stw r0, 0x14c(r31)
lbl_8004FAF8:
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8004FB10() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stw r31, 0x3c(r1)
    stw r30, 0x38(r1)
    mr r31, r3
    lwz r0, 0x868(r3)
    cmpwi r0, 0x0
    bne lbl_8004FCBC
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    bne lbl_8004FCBC
    lwz r0, 0x854(r31)
    rlwinm r0, r0, 0, 23, 21
    stw r0, 0x854(r31)
    lwz r0, 0x128(r31)
    andis. r0, r0, 0xc010
    bne lbl_8004FCBC
    lwz r0, 0x148(r31)
    rlwinm. r0, r0, 0, 8, 9
    bne lbl_8004FCBC
    lwz r0, 0x130(r31)
    clrlwi. r0, r0, 31
    bne lbl_8004FCBC
    lwz r3, 0x974(r31)
    lwz r3, 0x4(r3)
    cmplwi r3, 0x0
    beq lbl_8004FCBC
    lwz r30, 0x0(r3)
    lwz r0, 0x130(r30)
    clrlwi. r0, r0, 31
    bne lbl_8004FCBC
    lwz r0, 0x148(r30)
    rlwinm. r0, r0, 0, 8, 8
    bne lbl_8004FCBC
    lis r3, 0x11
    lwz r4, 0x128(r30)
    addi r0, r3, -0x8000
    and. r0, r4, r0
    bne lbl_8004FCBC
    lis r3, 0x200
    lwz r4, 0x0(r31)
    addi r0, r3, 0x1800
    and. r0, r4, r0
    bne lbl_8004FCBC
    lwz r3, 0x110(r31)
    addi r4, r1, 0x20
    bl movement_set_chr
    lwz r3, 0x110(r30)
    addi r4, r1, 0x14
    bl movement_set_chr
    lfs f31, 0x24(r1)
    addi r3, r1, 0x8
    lfs f0, 0x18(r1)
    lfs f4, 0x20(r1)
    fsubs f2, f31, f0
    lfs f3, 0x14(r1)
    lfs f1, 0x28(r1)
    lfs f0, 0x1c(r1)
    fsubs f3, f4, f3
    stfs f2, 0xc(r1)
    fsubs f0, f1, f0
    stfs f3, 0x8(r1)
    stfs f0, 0x10(r1)
    stfs f31, 0xc(r1)
    bl PSVECMag
    lfd f0, lbl_80278C18(r2)
    fcmpo cr0, f1, f0
    ble lbl_8004FCBC
    addi r3, r1, 0x8
    mr r4, r3
    bl PSVECNormalize
    addi r3, r1, 0x8
    lfs f1, lbl_80278C20(r2)
    mr r4, r3
    bl PSQUATScale
    lfs f3, 0x8(r1)
    addi r4, r1, 0x20
    lfs f2, 0x14(r1)
    lfs f1, 0x10(r1)
    lfs f0, 0x1c(r1)
    fadds f5, f3, f2
    lfs f6, 0x20(r1)
    fadds f4, f1, f0
    lfs f7, 0x24(r1)
    lfs f8, 0x28(r1)
    fsubs f2, f5, f6
    lfs f3, lbl_80278C24(r2)
    fsubs f1, f31, f7
    fsubs f0, f4, f8
    stfs f5, 0x8(r1)
    fmadds f2, f3, f2, f6
    fmadds f1, f3, f1, f7
    stfs f31, 0xc(r1)
    fmadds f0, f3, f0, f8
    stfs f4, 0x10(r1)
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    lwz r3, 0x110(r31)
    bl fn_800655C4
    lwz r0, 0x854(r31)
    ori r0, r0, 0x200
    stw r0, 0x854(r31)
lbl_8004FCBC:
    psq_l f31, 0x48(r1), 0, 0
    lwz r0, 0x54(r1)
    lfd f31, 0x40(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_8004FCDC() {
    nofralloc
    lwz r5, 0x1b0(r3)
    lwz r6, lbl_8027703C(r13)
    addi r0, r5, 0x2
    lfs f0, lbl_80278C00(r2)
    rlwinm r0, r0, 0, 16, 29
    lfsx f1, r6, r0
    fneg f1, f1
    stfs f1, 0x0(r4)
    stfs f0, 0x4(r4)
    lwz r3, 0x1b0(r3)
    lwz r5, lbl_8027703C(r13)
    addi r0, r3, 0x2
    srawi r3, r0, 2
    addi r0, r3, 0x1000
    rlwinm r0, r0, 2, 16, 29
    lfsx f0, r5, r0
    stfs f0, 0x8(r4)
    blr
}

asm void fn_8004FD24() {
    nofralloc
    cmpwi r4, 0x2
    li r5, -0x1
    beq lbl_8004FD6C
    bge lbl_8004FD44
    cmpwi r4, 0x0
    beq lbl_8004FD54
    bge lbl_8004FD60
    b lbl_8004FD88
lbl_8004FD44:
    cmpwi r4, 0x4
    beq lbl_8004FD84
    bge lbl_8004FD88
    b lbl_8004FD78
lbl_8004FD54:
    lwz r3, 0x954(r3)
    lwz r5, 0x1c(r3)
    b lbl_8004FD88
lbl_8004FD60:
    lwz r3, 0x958(r3)
    lwz r5, 0x1c(r3)
    b lbl_8004FD88
lbl_8004FD6C:
    lwz r3, 0x95c(r3)
    lwz r5, 0x1c(r3)
    b lbl_8004FD88
lbl_8004FD78:
    lwz r3, 0x960(r3)
    lwz r5, 0x1c(r3)
    b lbl_8004FD88
lbl_8004FD84:
    lwz r5, 0x1c(r3)
lbl_8004FD88:
    cmplwi r5, 0x29
    bgt lbl_8004FEF4
    lis r3, jumptable_80208F48@ha
    slwi r0, r5, 2
    addi r3, r3, jumptable_80208F48@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r5, -0x1
    b lbl_8004FEF4
    li r5, 0x0
    b lbl_8004FEF4
    li r5, 0x0
    b lbl_8004FEF4
    li r5, 0x0
    b lbl_8004FEF4
    li r5, 0x0
    b lbl_8004FEF4
    li r5, 0x1
    b lbl_8004FEF4
    li r5, 0x1
    b lbl_8004FEF4
    li r5, 0x0
    b lbl_8004FEF4
    li r5, 0x0
    b lbl_8004FEF4
    li r5, 0x1
    b lbl_8004FEF4
    li r5, 0x0
    b lbl_8004FEF4
    li r5, 0x0
    b lbl_8004FEF4
    li r5, -0x1
    b lbl_8004FEF4
    li r5, 0x0
    b lbl_8004FEF4
    li r5, 0x0
    b lbl_8004FEF4
    li r5, 0x0
    b lbl_8004FEF4
    li r5, 0x0
    b lbl_8004FEF4
    li r5, 0x0
    b lbl_8004FEF4
    li r5, 0x0
    b lbl_8004FEF4
    li r5, 0x1
    b lbl_8004FEF4
    li r5, 0x0
    b lbl_8004FEF4
    li r5, 0x0
    b lbl_8004FEF4
    li r5, 0x1
    b lbl_8004FEF4
    li r5, 0x1
    b lbl_8004FEF4
    li r5, 0x0
    b lbl_8004FEF4
    li r5, 0x0
    b lbl_8004FEF4
    li r5, 0x1
    b lbl_8004FEF4
    li r5, 0x0
    b lbl_8004FEF4
    li r5, 0x0
    b lbl_8004FEF4
    li r5, 0x0
    b lbl_8004FEF4
    li r5, 0x0
    b lbl_8004FEF4
    li r5, 0x0
    b lbl_8004FEF4
    li r5, 0x0
    b lbl_8004FEF4
    li r5, 0x0
    b lbl_8004FEF4
    li r5, 0x0
    b lbl_8004FEF4
    li r5, 0x1
    b lbl_8004FEF4
    li r5, 0x0
    b lbl_8004FEF4
    li r5, 0x0
    b lbl_8004FEF4
    li r5, 0x0
    b lbl_8004FEF4
    li r5, 0x0
    b lbl_8004FEF4
    li r5, 0x1
    b lbl_8004FEF4
    li r5, 0x0
lbl_8004FEF4:
    mr r3, r5
    blr
}

asm void fn_8004FEFC() {
    nofralloc
    cmpwi r4, 0x2
    li r5, -0x1
    beq lbl_8004FF44
    bge lbl_8004FF1C
    cmpwi r4, 0x0
    beq lbl_8004FF2C
    bge lbl_8004FF38
    b lbl_8004FF60
lbl_8004FF1C:
    cmpwi r4, 0x4
    beq lbl_8004FF5C
    bge lbl_8004FF60
    b lbl_8004FF50
lbl_8004FF2C:
    lwz r3, 0x954(r3)
    lwz r5, 0x1c(r3)
    b lbl_8004FF60
lbl_8004FF38:
    lwz r3, 0x958(r3)
    lwz r5, 0x1c(r3)
    b lbl_8004FF60
lbl_8004FF44:
    lwz r3, 0x95c(r3)
    lwz r5, 0x1c(r3)
    b lbl_8004FF60
lbl_8004FF50:
    lwz r3, 0x960(r3)
    lwz r5, 0x1c(r3)
    b lbl_8004FF60
lbl_8004FF5C:
    lwz r5, 0x1c(r3)
lbl_8004FF60:
    cmplwi r5, 0x29
    bgt lbl_800500CC
    lis r3, jumptable_80208FF0@ha
    slwi r0, r5, 2
    addi r3, r3, jumptable_80208FF0@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r5, -0x1
    b lbl_800500CC
    li r5, 0x0
    b lbl_800500CC
    li r5, 0x0
    b lbl_800500CC
    li r5, 0x1
    b lbl_800500CC
    li r5, 0x1
    b lbl_800500CC
    li r5, 0x0
    b lbl_800500CC
    li r5, 0x0
    b lbl_800500CC
    li r5, 0x0
    b lbl_800500CC
    li r5, 0x0
    b lbl_800500CC
    li r5, 0x0
    b lbl_800500CC
    li r5, 0x1
    b lbl_800500CC
    li r5, 0x0
    b lbl_800500CC
    li r5, 0x1
    b lbl_800500CC
    li r5, 0x0
    b lbl_800500CC
    li r5, -0x1
    b lbl_800500CC
    li r5, 0x0
    b lbl_800500CC
    li r5, 0x0
    b lbl_800500CC
    li r5, 0x1
    b lbl_800500CC
    li r5, 0x1
    b lbl_800500CC
    li r5, 0x1
    b lbl_800500CC
    li r5, 0x1
    b lbl_800500CC
    li r5, 0x0
    b lbl_800500CC
    li r5, 0x0
    b lbl_800500CC
    li r5, 0x0
    b lbl_800500CC
    li r5, 0x0
    b lbl_800500CC
    li r5, 0x1
    b lbl_800500CC
    li r5, 0x1
    b lbl_800500CC
    li r5, 0x0
    b lbl_800500CC
    li r5, 0x0
    b lbl_800500CC
    li r5, 0x1
    b lbl_800500CC
    li r5, 0x0
    b lbl_800500CC
    li r5, 0x0
    b lbl_800500CC
    li r5, 0x1
    b lbl_800500CC
    li r5, 0x0
    b lbl_800500CC
    li r5, 0x0
    b lbl_800500CC
    li r5, 0x0
    b lbl_800500CC
    li r5, 0x1
    b lbl_800500CC
    li r5, 0x0
    b lbl_800500CC
    li r5, 0x0
    b lbl_800500CC
    li r5, 0x1
    b lbl_800500CC
    li r5, 0x0
    b lbl_800500CC
    li r5, 0x1
lbl_800500CC:
    mr r3, r5
    blr
}

asm void fn_800500D4() {
    nofralloc
    cmpwi r4, 0x2
    li r5, -0x1
    beq lbl_8005011C
    bge lbl_800500F4
    cmpwi r4, 0x0
    beq lbl_80050104
    bge lbl_80050110
    b lbl_80050138
lbl_800500F4:
    cmpwi r4, 0x4
    beq lbl_80050134
    bge lbl_80050138
    b lbl_80050128
lbl_80050104:
    lwz r3, 0x954(r3)
    lwz r5, 0x1c(r3)
    b lbl_80050138
lbl_80050110:
    lwz r3, 0x958(r3)
    lwz r5, 0x1c(r3)
    b lbl_80050138
lbl_8005011C:
    lwz r3, 0x95c(r3)
    lwz r5, 0x1c(r3)
    b lbl_80050138
lbl_80050128:
    lwz r3, 0x960(r3)
    lwz r5, 0x1c(r3)
    b lbl_80050138
lbl_80050134:
    lwz r5, 0x1c(r3)
lbl_80050138:
    cmplwi r5, 0x29
    bgt lbl_800502A4
    lis r3, jumptable_80209098@ha
    slwi r0, r5, 2
    addi r3, r3, jumptable_80209098@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r5, -0x1
    b lbl_800502A4
    li r5, 0x0
    b lbl_800502A4
    li r5, 0x0
    b lbl_800502A4
    li r5, 0x1
    b lbl_800502A4
    li r5, 0x1
    b lbl_800502A4
    li r5, 0x0
    b lbl_800502A4
    li r5, 0x0
    b lbl_800502A4
    li r5, 0x0
    b lbl_800502A4
    li r5, 0x0
    b lbl_800502A4
    li r5, 0x0
    b lbl_800502A4
    li r5, 0x1
    b lbl_800502A4
    li r5, 0x0
    b lbl_800502A4
    li r5, -0x1
    b lbl_800502A4
    li r5, 0x0
    b lbl_800502A4
    li r5, -0x1
    b lbl_800502A4
    li r5, 0x0
    b lbl_800502A4
    li r5, 0x0
    b lbl_800502A4
    li r5, 0x1
    b lbl_800502A4
    li r5, 0x1
    b lbl_800502A4
    li r5, 0x1
    b lbl_800502A4
    li r5, 0x1
    b lbl_800502A4
    li r5, 0x0
    b lbl_800502A4
    li r5, 0x0
    b lbl_800502A4
    li r5, 0x0
    b lbl_800502A4
    li r5, 0x0
    b lbl_800502A4
    li r5, 0x1
    b lbl_800502A4
    li r5, 0x1
    b lbl_800502A4
    li r5, 0x1
    b lbl_800502A4
    li r5, 0x0
    b lbl_800502A4
    li r5, 0x1
    b lbl_800502A4
    li r5, 0x0
    b lbl_800502A4
    li r5, 0x0
    b lbl_800502A4
    li r5, 0x0
    b lbl_800502A4
    li r5, 0x0
    b lbl_800502A4
    li r5, 0x0
    b lbl_800502A4
    li r5, 0x0
    b lbl_800502A4
    li r5, 0x1
    b lbl_800502A4
    li r5, 0x0
    b lbl_800502A4
    li r5, 0x0
    b lbl_800502A4
    li r5, 0x1
    b lbl_800502A4
    li r5, 0x0
    b lbl_800502A4
    li r5, 0x1
lbl_800502A4:
    mr r3, r5
    blr
}

asm void fn_800502AC() {
    nofralloc
    cmplwi r3, 0x0
    bne lbl_800502BC
    li r3, -0x1
    blr
lbl_800502BC:
    lwz r3, 0x34(r3)
    cmplwi r3, 0x0
    beq lbl_800502D0
    lwz r3, 0xc8(r3)
    blr
lbl_800502D0:
    li r3, -0x1
    blr
}

asm void fn_800502D8() {
    nofralloc
    li r0, -0x1
    stw r0, 0x9fc(r3)
    stw r4, 0xa00(r3)
    lwz r0, 0x0(r3)
    oris r0, r0, 0x4000
    stw r0, 0x0(r3)
    blr
}

asm void fn_800502F4() {
    nofralloc
    stw r4, 0x9fc(r3)
    li r0, -0x1
    stw r0, 0xa00(r3)
    stw r5, 0xa04(r3)
    lwz r0, 0x0(r3)
    oris r0, r0, 0x4000
    stw r0, 0x0(r3)
    blr
}

asm void fn_80050314() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_80050340
    lwz r0, 0x40(r31)
    cmplwi r0, 0x0
    bne lbl_800503D8
lbl_80050340:
    li r0, 0x0
    mr r3, r31
    stw r0, 0x40(r31)
    bl fn_80053070
    mr r4, r3
    mr r3, r31
    li r5, 0x1
    bl fn_80053680
    stw r3, 0x40(r31)
    lwz r0, 0x40(r31)
    cmplwi r0, 0x0
    bne lbl_8005039C
    mr r3, r31
    li r4, 0x0
    bl fn_80053484
    stw r3, 0x40(r31)
    lwz r0, 0x40(r31)
    cmplwi r0, 0x0
    bne lbl_8005039C
    mr r3, r31
    li r4, 0x0
    bl fn_800533A8
    stw r3, 0x40(r31)
lbl_8005039C:
    lwz r4, 0x40(r31)
    mr r3, r31
    bl fn_80052EA4
    stw r3, 0x9dc(r31)
    lwz r4, 0x974(r31)
    lwz r3, 0x8(r4)
    cmplwi r3, 0x0
    beq lbl_800503D8
    lwz r0, 0x40(r31)
    lwz r3, 0x0(r3)
    stw r0, 0x40(r3)
    lwz r3, 0x8(r4)
    lwz r0, 0x9dc(r31)
    lwz r3, 0x0(r3)
    stw r0, 0x9dc(r3)
lbl_800503D8:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800503EC() {
    nofralloc
    lis r3, lbl_802261D8@ha
    addi r5, r3, lbl_802261D8@l
    lwz r3, 0x221c(r5)
    lwz r0, 0x20(r3)
    cmpwi r0, -0x1
    bnelr
    lis r3, lbl_802261C8@ha
    li r0, 0x2
    addi r6, r3, lbl_802261C8@l
    li r8, 0x0
    li r4, 0x1
    mtctr r0
lbl_8005041C:
    lwz r3, 0x0(r6)
    lwz r7, 0xc(r3)
    cmplwi r7, 0x0
    beq lbl_80050468
    lwz r3, 0x0(r7)
    lwz r0, 0xa4(r5)
    lwz r3, 0x28(r3)
    cmpw r3, r0
    bge lbl_80050468
    b lbl_80050460
lbl_80050444:
    lwz r3, 0x0(r7)
    lwz r0, 0x0(r3)
    clrrwi r0, r0, 1
    stw r0, 0x0(r3)
    lwz r3, 0x0(r7)
    stw r4, 0x868(r3)
    lwz r7, 0xc(r7)
lbl_80050460:
    cmplwi r7, 0x0
    bne lbl_80050444
lbl_80050468:
    lwzu r3, 0x4(r6)
    lwz r7, 0xc(r3)
    cmplwi r7, 0x0
    beq lbl_800504B4
    lwz r3, 0x0(r7)
    lwz r0, 0xa4(r5)
    lwz r3, 0x28(r3)
    cmpw r3, r0
    bge lbl_800504B4
    b lbl_800504AC
lbl_80050490:
    lwz r3, 0x0(r7)
    lwz r0, 0x0(r3)
    clrrwi r0, r0, 1
    stw r0, 0x0(r3)
    lwz r3, 0x0(r7)
    stw r4, 0x868(r3)
    lwz r7, 0xc(r7)
lbl_800504AC:
    cmplwi r7, 0x0
    bne lbl_80050490
lbl_800504B4:
    addi r6, r6, 0x4
    addi r8, r8, 0x1
    bdnz lbl_8005041C
    blr
}

asm void fn_800504C4() {
    nofralloc
    lis r4, lbl_802261C8@ha
    li r0, 0x2
    addi r5, r4, lbl_802261C8@l
    li r7, 0x0
    mtctr r0
lbl_800504D8:
    lwz r4, 0x0(r5)
    lwz r6, 0xc(r4)
    b lbl_80050520
lbl_800504E4:
    lwz r4, 0x0(r6)
    cmplw r4, r3
    beq lbl_8005051C
    lwz r0, 0x0(r4)
    clrlwi. r0, r0, 31
    beq lbl_8005051C
    lwz r0, 0x868(r4)
    cmpwi r0, 0x0
    bne lbl_8005051C
    lwz r0, 0x130(r4)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_8005051C
    li r3, 0x1
    blr
lbl_8005051C:
    lwz r6, 0xc(r6)
lbl_80050520:
    cmplwi r6, 0x0
    bne lbl_800504E4
    lwzu r4, 0x4(r5)
    lwz r6, 0xc(r4)
    b lbl_80050570
lbl_80050534:
    lwz r4, 0x0(r6)
    cmplw r4, r3
    beq lbl_8005056C
    lwz r0, 0x0(r4)
    clrlwi. r0, r0, 31
    beq lbl_8005056C
    lwz r0, 0x868(r4)
    cmpwi r0, 0x0
    bne lbl_8005056C
    lwz r0, 0x130(r4)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_8005056C
    li r3, 0x1
    blr
lbl_8005056C:
    lwz r6, 0xc(r6)
lbl_80050570:
    cmplwi r6, 0x0
    bne lbl_80050534
    addi r5, r5, 0x4
    addi r7, r7, 0x1
    bdnz lbl_800504D8
    li r3, 0x0
    blr
}

asm void fn_8005058C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x0
    stw r0, 0x14(r1)
    bl fn_8004F234
    cmpwi r3, 0x0
    beq lbl_80050670
    lis r3, lbl_802261C8@ha
    li r0, 0x4
    addi r5, r3, lbl_802261C8@l
    mtctr r0
lbl_800505B8:
    lwz r3, 0x0(r5)
    lwz r7, 0xc(r3)
    b lbl_8005065C
lbl_800505C4:
    lwz r6, 0x0(r7)
    lwz r0, 0x0(r6)
    clrlwi. r0, r0, 31
    beq lbl_80050658
    lwz r0, 0x868(r6)
    cmpwi r0, 0x0
    bne lbl_80050658
    lwz r0, 0x128(r6)
    clrrwi. r0, r0, 30
    beq lbl_80050658
    lwz r3, 0x138(r6)
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_80050658
    rlwinm. r0, r3, 0, 13, 13
    bne lbl_80050658
    lis r3, 0x800
    lwz r4, 0x148(r6)
    addi r0, r3, 0x8
    and. r0, r4, r0
    beq lbl_80050658
    lwz r0, 0x14c(r6)
    rlwinm. r0, r0, 0, 13, 14
    bne lbl_80050650
    lwz r0, 0x1c(r6)
    cmpwi r0, 0x1c
    bge lbl_80050638
    cmpwi r0, 0xd
    beq lbl_80050640
    b lbl_80050648
lbl_80050638:
    cmpwi r0, 0x1e
    bge lbl_80050648
lbl_80050640:
    li r3, -0x1
    b lbl_8005078C
lbl_80050648:
    li r3, 0x1
    b lbl_8005078C
lbl_80050650:
    li r3, 0x1
    b lbl_8005078C
lbl_80050658:
    lwz r7, 0xc(r7)
lbl_8005065C:
    cmplwi r7, 0x0
    bne lbl_800505C4
    addi r5, r5, 0x4
    bdnz lbl_800505B8
    b lbl_80050788
lbl_80050670:
    li r3, 0x0
    bl fn_8004F2D8
    cmpwi r3, 0x0
    beq lbl_80050788
    lis r3, lbl_802261C8@ha
    li r0, 0x2
    addi r4, r3, lbl_802261C8@l
    li r6, 0x0
    mtctr r0
lbl_80050694:
    lwz r3, 0x0(r4)
    lwz r7, 0xc(r3)
    b lbl_80050700
lbl_800506A0:
    lwz r3, 0x0(r7)
    lwz r0, 0x0(r3)
    clrlwi. r0, r0, 31
    beq lbl_800506FC
    lwz r0, 0x868(r3)
    cmpwi r0, 0x0
    bne lbl_800506FC
    lwz r0, 0x128(r3)
    clrrwi. r0, r0, 30
    beq lbl_800506FC
    lwz r5, 0x138(r3)
    rlwinm. r0, r5, 0, 30, 30
    beq lbl_800506FC
    rlwinm. r0, r5, 0, 13, 13
    bne lbl_800506FC
    lwz r0, 0x1c(r3)
    cmpwi r0, 0xa
    beq lbl_800506EC
    b lbl_800506F4
lbl_800506EC:
    li r3, -0x1
    b lbl_8005078C
lbl_800506F4:
    li r3, 0x1
    b lbl_8005078C
lbl_800506FC:
    lwz r7, 0xc(r7)
lbl_80050700:
    cmplwi r7, 0x0
    bne lbl_800506A0
    lwzu r3, 0x4(r4)
    lwz r7, 0xc(r3)
    b lbl_80050774
lbl_80050714:
    lwz r3, 0x0(r7)
    lwz r0, 0x0(r3)
    clrlwi. r0, r0, 31
    beq lbl_80050770
    lwz r0, 0x868(r3)
    cmpwi r0, 0x0
    bne lbl_80050770
    lwz r0, 0x128(r3)
    clrrwi. r0, r0, 30
    beq lbl_80050770
    lwz r5, 0x138(r3)
    rlwinm. r0, r5, 0, 30, 30
    beq lbl_80050770
    rlwinm. r0, r5, 0, 13, 13
    bne lbl_80050770
    lwz r0, 0x1c(r3)
    cmpwi r0, 0xa
    beq lbl_80050760
    b lbl_80050768
lbl_80050760:
    li r3, -0x1
    b lbl_8005078C
lbl_80050768:
    li r3, 0x1
    b lbl_8005078C
lbl_80050770:
    lwz r7, 0xc(r7)
lbl_80050774:
    cmplwi r7, 0x0
    bne lbl_80050714
    addi r4, r4, 0x4
    addi r6, r6, 0x1
    bdnz lbl_80050694
lbl_80050788:
    li r3, 0x0
lbl_8005078C:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8005079C() {
    nofralloc
    lis r3, lbl_802261C8@ha
    li r0, 0x2
    addi r4, r3, lbl_802261C8@l
    li r6, 0x0
    mtctr r0
lbl_800507B0:
    lwz r3, 0x0(r4)
    lwz r5, 0xc(r3)
    b lbl_800507FC
lbl_800507BC:
    lwz r3, 0x0(r5)
    lwz r0, 0x0(r3)
    clrlwi. r0, r0, 31
    beq lbl_800507F8
    lwz r0, 0x868(r3)
    cmpwi r0, 0x0
    bne lbl_800507F8
    lwz r0, 0x128(r3)
    clrrwi. r0, r0, 30
    beq lbl_800507F8
    lwz r0, 0x138(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_800507F8
    li r3, 0x1
    blr
lbl_800507F8:
    lwz r5, 0xc(r5)
lbl_800507FC:
    cmplwi r5, 0x0
    bne lbl_800507BC
    lwzu r3, 0x4(r4)
    lwz r5, 0xc(r3)
    b lbl_80050850
lbl_80050810:
    lwz r3, 0x0(r5)
    lwz r0, 0x0(r3)
    clrlwi. r0, r0, 31
    beq lbl_8005084C
    lwz r0, 0x868(r3)
    cmpwi r0, 0x0
    bne lbl_8005084C
    lwz r0, 0x128(r3)
    clrrwi. r0, r0, 30
    beq lbl_8005084C
    lwz r0, 0x138(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8005084C
    li r3, 0x1
    blr
lbl_8005084C:
    lwz r5, 0xc(r5)
lbl_80050850:
    cmplwi r5, 0x0
    bne lbl_80050810
    addi r4, r4, 0x4
    addi r6, r6, 0x1
    bdnz lbl_800507B0
    li r3, 0x0
    blr
}

asm void fn_8005086C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x0
    li r4, 0x3
    stw r0, 0x14(r1)
    li r5, 0x200
    stw r31, 0xc(r1)
    bl fn_8002A414
    li r3, 0x1
    li r4, 0x3
    li r5, 0x200
    bl fn_8002A414
    li r3, 0x2
    li r4, 0x3
    li r5, 0x200
    bl fn_8002A414
    li r3, 0x3
    li r4, 0x3
    li r5, 0x200
    bl fn_8002A414
    lis r3, lbl_802261C8@ha
    li r0, 0x2
    addi r4, r3, lbl_802261C8@l
    li r7, 0x0
    li r31, 0x0
    li r6, 0x0
    mtctr r0
lbl_800508D8:
    lwz r3, 0x0(r4)
    lwz r5, 0xc(r3)
    b lbl_80050930
lbl_800508E4:
    lwz r3, 0x0(r5)
    lwz r0, 0x0(r3)
    clrlwi. r0, r0, 31
    beq lbl_8005092C
    lwz r0, 0x868(r3)
    cmpwi r0, 0x0
    bne lbl_8005092C
    lwz r0, 0x128(r3)
    clrrwi. r0, r0, 30
    beq lbl_8005091C
    lwz r0, 0x138(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8005091C
    li r7, 0x1
lbl_8005091C:
    lwz r0, 0x148(r3)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_8005092C
    li r31, 0x1
lbl_8005092C:
    lwz r5, 0xc(r5)
lbl_80050930:
    cmplwi r5, 0x0
    bne lbl_800508E4
    lwzu r3, 0x4(r4)
    lwz r5, 0xc(r3)
    b lbl_80050990
lbl_80050944:
    lwz r3, 0x0(r5)
    lwz r0, 0x0(r3)
    clrlwi. r0, r0, 31
    beq lbl_8005098C
    lwz r0, 0x868(r3)
    cmpwi r0, 0x0
    bne lbl_8005098C
    lwz r0, 0x128(r3)
    clrrwi. r0, r0, 30
    beq lbl_8005097C
    lwz r0, 0x138(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8005097C
    li r7, 0x1
lbl_8005097C:
    lwz r0, 0x148(r3)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_8005098C
    li r31, 0x1
lbl_8005098C:
    lwz r5, 0xc(r5)
lbl_80050990:
    cmplwi r5, 0x0
    bne lbl_80050944
    addi r4, r4, 0x4
    addi r6, r6, 0x1
    bdnz lbl_800508D8
    cmpwi r7, 0x0
    beq lbl_800509EC
    li r3, 0x0
    li r4, 0x3
    li r5, 0x200
    bl fn_8002A574
    li r3, 0x1
    li r4, 0x3
    li r5, 0x200
    bl fn_8002A574
    li r3, 0x2
    li r4, 0x3
    li r5, 0x200
    bl fn_8002A574
    li r3, 0x3
    li r4, 0x3
    li r5, 0x200
    bl fn_8002A574
lbl_800509EC:
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80050A04() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r26, 0x8(r1)
    mr r30, r3
    mr r31, r5
    mr r26, r6
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_80050A34
    li r3, 0x1
    b lbl_80050ACC
lbl_80050A34:
    lwz r3, 0x4(r30)
    li r4, 0x1
    bl fn_800D0DC0
    li r0, 0x0
    lis r3, lbl_802261D8@ha
    stw r0, 0x868(r30)
    li r0, -0x1
    addi r29, r3, lbl_802261D8@l
    cmplwi r26, 0x1
    stw r0, 0x240(r30)
    lwz r0, 0x130(r30)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x130(r30)
    lwz r3, 0x221c(r29)
    lwz r28, 0x64(r3)
    lwz r27, 0x5c(r3)
    lwz r26, 0x60(r3)
    bne lbl_80050A90
    mr r3, r30
    li r4, -0x100
    li r5, -0x100
    bl fn_80017664
    b lbl_80050AA0
lbl_80050A90:
    mr r3, r30
    li r4, 0x0
    li r5, 0x0
    bl fn_80017664
lbl_80050AA0:
    lwz r4, 0x221c(r29)
    li r3, 0x1
    stw r28, 0x64(r4)
    lwz r4, 0x221c(r29)
    stw r27, 0x5c(r4)
    lwz r4, 0x221c(r29)
    stw r26, 0x60(r4)
    lwz r0, 0x0(r30)
    ori r0, r0, 0x800
    stw r0, 0x0(r30)
    stw r31, 0x248(r30)
lbl_80050ACC:
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80050AE0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_80050B00
    li r3, 0x1
    b lbl_80050B54
lbl_80050B00:
    lwz r7, 0x34(r3)
    cmplwi r7, 0x0
    bne lbl_80050B14
    li r3, 0x0
    b lbl_80050B54
lbl_80050B14:
    slwi r0, r4, 2
    add r4, r7, r0
    lwz r0, 0xbc(r4)
    cmplwi r0, 0x0
    bne lbl_80050B30
    li r3, 0x0
    b lbl_80050B54
lbl_80050B30:
    cmplw r0, r3
    bne lbl_80050B40
    li r3, 0x0
    b lbl_80050B54
lbl_80050B40:
    mr r3, r0
    mr r4, r5
    mr r5, r6
    bl fn_800502F4
    li r3, 0x1
lbl_80050B54:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80050B64() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stmw r25, 0x24(r1)
    mr r25, r3
    mr r26, r4
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_80050B90
    li r3, 0x1
    b lbl_80051138
lbl_80050B90:
    lwz r30, 0x34(r25)
    cmplwi r30, 0x0
    bne lbl_80050BA4
    li r3, 0x0
    b lbl_80051138
lbl_80050BA4:
    lwz r0, 0x94(r30)
    cmpwi r0, 0x2
    blt lbl_80050BB8
    li r3, 0x0
    b lbl_80051138
lbl_80050BB8:
    lwz r27, 0x90(r30)
    subfic r28, r0, 0x3
    cmpwi r27, 0x0
    bne lbl_80050BD0
    lwz r31, 0xc0(r30)
    b lbl_80050BD4
lbl_80050BD0:
    lwz r31, 0xc4(r30)
lbl_80050BD4:
    cmplwi r31, 0x0
    beq lbl_80050BE8
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_80050C10
lbl_80050BE8:
    cmpwi r27, 0x1
    bne lbl_80050BF4
    lwz r31, 0xc0(r30)
lbl_80050BF4:
    cmplwi r31, 0x0
    beq lbl_80050C08
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_80050C10
lbl_80050C08:
    li r3, 0x0
    b lbl_80051138
lbl_80050C10:
    mr r3, r31
    mr r4, r25
    bl fn_8004F64C
    lwz r3, 0x110(r31)
    addi r4, r1, 0x8
    bl movement_set_chr
    lfs f0, 0x174(r31)
    addi r4, r1, 0x8
    stfs f0, 0xc(r1)
    lwz r3, 0x110(r31)
    bl fn_800655C4
    lwz r3, 0x110(r25)
    addi r4, r1, 0x8
    bl movement_set_chr
    lfs f0, 0x174(r25)
    addi r4, r1, 0x8
    stfs f0, 0xc(r1)
    lwz r3, 0x110(r25)
    bl fn_800655C4
    lfs f0, 0x8(r1)
    cmpwi r27, 0x0
    stfs f0, 0x19c(r25)
    lfs f0, 0xc(r1)
    stfs f0, 0x1a0(r25)
    lfs f0, 0x10(r1)
    stfs f0, 0x1a4(r25)
    stw r31, 0x34(r30)
    lwz r0, 0x98(r30)
    lwz r5, 0xa4(r30)
    lwz r6, 0xb0(r30)
    lwz r7, 0xbc(r30)
    beq lbl_80050D44
    subi r8, r28, 0x1
    li r29, 0x0
    li r3, 0x0
    li r4, -0x1
    b lbl_80050D38
lbl_80050CA4:
    cmpwi r4, 0x0
    bge lbl_80050CB0
    addi r4, r4, 0x3
lbl_80050CB0:
    slwi r9, r4, 2
    add r11, r30, r9
    lwz r9, 0xbc(r11)
    cmplwi r9, 0x0
    beq lbl_80050CD0
    lwz r9, 0x0(r9)
    rlwinm. r9, r9, 0, 27, 27
    beq lbl_80050CDC
lbl_80050CD0:
    subi r4, r4, 0x1
    subi r3, r3, 0x1
    b lbl_80050D34
lbl_80050CDC:
    slwi r9, r29, 2
    lwz r10, 0x98(r11)
    add r12, r30, r9
    subi r4, r4, 0x1
    stw r10, 0x98(r12)
    lwz r9, 0xa4(r11)
    stw r9, 0xa4(r12)
    lwz r9, 0xb0(r11)
    stw r9, 0xb0(r12)
    lwz r9, 0xbc(r11)
    stw r9, 0xbc(r12)
lbl_80050D08:
    subic. r29, r29, 0x1
    bge lbl_80050D14
    addi r29, r29, 0x3
lbl_80050D14:
    slwi r9, r29, 2
    addi r9, r9, 0xbc
    lwzx r9, r30, r9
    cmplwi r9, 0x0
    beq lbl_80050D08
    lwz r9, 0x0(r9)
    rlwinm. r9, r9, 0, 27, 27
    bne lbl_80050D08
lbl_80050D34:
    addi r3, r3, 0x1
lbl_80050D38:
    cmpw r3, r8
    blt lbl_80050CA4
    b lbl_80050ECC
lbl_80050D44:
    subic. r3, r28, 0x1
    li r29, 0x0
    ble lbl_80050ECC
    subi r3, r28, 0x1
    subi r8, r28, 0x9
    cmpwi r3, 0x8
    ble lbl_80050E84
    addi r4, r8, 0x7
    mr r3, r30
    srwi r4, r4, 3
    mtctr r4
    cmpwi r8, 0x0
    ble lbl_80050E84
lbl_80050D78:
    lwz r4, 0x9c(r3)
    addi r29, r29, 0x8
    stw r4, 0x98(r3)
    lwz r4, 0xa8(r3)
    stw r4, 0xa4(r3)
    lwz r4, 0xb4(r3)
    stw r4, 0xb0(r3)
    lwz r4, 0xc0(r3)
    stw r4, 0xbc(r3)
    lwz r4, 0xa0(r3)
    stw r4, 0x9c(r3)
    lwz r4, 0xac(r3)
    stw r4, 0xa8(r3)
    lwz r4, 0xb8(r3)
    stw r4, 0xb4(r3)
    lwz r4, 0xc4(r3)
    stw r4, 0xc0(r3)
    lwz r4, 0xa4(r3)
    stw r4, 0xa0(r3)
    lwz r4, 0xb0(r3)
    stw r4, 0xac(r3)
    lwz r4, 0xbc(r3)
    stw r4, 0xb8(r3)
    lwz r4, 0xc8(r3)
    stw r4, 0xc4(r3)
    lwz r4, 0xa8(r3)
    stw r4, 0xa4(r3)
    lwz r4, 0xb4(r3)
    stw r4, 0xb0(r3)
    lwz r4, 0xc0(r3)
    stw r4, 0xbc(r3)
    lwz r4, 0xcc(r3)
    stw r4, 0xc8(r3)
    lwz r4, 0xac(r3)
    stw r4, 0xa8(r3)
    lwz r4, 0xb8(r3)
    stw r4, 0xb4(r3)
    lwz r4, 0xc4(r3)
    stw r4, 0xc0(r3)
    lwz r4, 0xd0(r3)
    stw r4, 0xcc(r3)
    lwz r4, 0xb0(r3)
    stw r4, 0xac(r3)
    lwz r4, 0xbc(r3)
    stw r4, 0xb8(r3)
    lwz r4, 0xc8(r3)
    stw r4, 0xc4(r3)
    lwz r4, 0xd4(r3)
    stw r4, 0xd0(r3)
    lwz r4, 0xb4(r3)
    stw r4, 0xb0(r3)
    lwz r4, 0xc0(r3)
    stw r4, 0xbc(r3)
    lwz r4, 0xcc(r3)
    stw r4, 0xc8(r3)
    lwz r4, 0xd8(r3)
    stw r4, 0xd4(r3)
    lwz r4, 0xb8(r3)
    stw r4, 0xb4(r3)
    lwz r4, 0xc4(r3)
    stw r4, 0xc0(r3)
    lwz r4, 0xd0(r3)
    stw r4, 0xcc(r3)
    lwz r4, 0xdc(r3)
    stw r4, 0xd8(r3)
    addi r3, r3, 0x20
    bdnz lbl_80050D78
lbl_80050E84:
    subi r4, r28, 0x1
    slwi r8, r29, 2
    subf r3, r29, r4
    add r8, r30, r8
    mtctr r3
    cmpw r29, r4
    bge lbl_80050ECC
lbl_80050EA0:
    lwz r3, 0x9c(r8)
    addi r29, r29, 0x1
    stw r3, 0x98(r8)
    lwz r3, 0xa8(r8)
    stw r3, 0xa4(r8)
    lwz r3, 0xb4(r8)
    stw r3, 0xb0(r8)
    lwz r3, 0xc0(r8)
    stw r3, 0xbc(r8)
    addi r8, r8, 0x4
    bdnz lbl_80050EA0
lbl_80050ECC:
    slwi r4, r29, 2
    mr r3, r31
    add r4, r30, r4
    stw r0, 0x98(r4)
    stw r5, 0xa4(r4)
    stw r6, 0xb0(r4)
    stw r7, 0xbc(r4)
    lwz r0, 0x40(r25)
    stw r0, 0x40(r31)
    lwz r4, 0x40(r31)
    bl fn_80052EA4
    stw r3, 0x9dc(r31)
    mr r3, r31
    mr r4, r29
    li r5, 0x0
    bl fn_80053680
    stw r3, 0x40(r31)
    mr r3, r31
    lwz r4, 0x40(r31)
    bl fn_80052EA4
    stw r3, 0x9dc(r31)
    mr r3, r31
    li r4, 0x0
    bl fn_80041D10
    lis r3, lbl_8022342C@ha
    li r0, 0x1f
    addi r4, r3, lbl_8022342C@l
    li r3, 0x1000
    stw r0, 0x60(r4)
    lha r0, 0x4(r30)
    stw r0, 0x64(r4)
    stw r27, 0x68(r4)
    bl TskSendMsg
    lha r4, 0x4e(r30)
    li r5, 0x0
    lha r0, 0x166(r25)
    lha r3, 0x164(r25)
    add r0, r0, r4
    add r0, r3, r0
    sth r0, 0x4e(r30)
    lwz r3, 0xbc(r30)
    cmplwi r3, 0x0
    beq lbl_80050F7C
    stw r5, 0x9f8(r3)
lbl_80050F7C:
    lwz r3, 0xc0(r30)
    li r5, 0x1
    cmplwi r3, 0x0
    beq lbl_80050F90
    stw r5, 0x9f8(r3)
lbl_80050F90:
    lwz r3, 0xc4(r30)
    li r5, 0x2
    cmplwi r3, 0x0
    beq lbl_80050FA4
    stw r5, 0x9f8(r3)
lbl_80050FA4:
    cmplwi r26, 0x1
    beq lbl_80050FD4
    lwz r0, 0x0(r25)
    mr r3, r25
    oris r0, r0, 0x2000
    stw r0, 0x0(r25)
    bl fn_8004F570
    cmplwi r3, 0x0
    beq lbl_80050FD4
    lwz r0, 0x0(r3)
    oris r0, r0, 0x2000
    stw r0, 0x0(r3)
lbl_80050FD4:
    lwz r4, 0x34(r30)
    li r0, 0x0
    cmplwi r26, 0x0
    lwz r3, 0x0(r4)
    rlwinm r3, r3, 0, 3, 1
    stw r3, 0x0(r4)
    lwz r3, 0x34(r30)
    stw r0, 0x9f8(r3)
    lwz r3, 0x34(r30)
    stw r0, 0x9e4(r3)
    bne lbl_80051014
    lwz r3, 0x34(r30)
    li r4, 0xc8
    li r5, 0x1
    bl fn_800502F4
    b lbl_800510EC
lbl_80051014:
    cmplwi r26, 0x4
    bne lbl_80051030
    lwz r3, 0x34(r30)
    li r4, 0xc7
    li r5, 0x1
    bl fn_800502F4
    b lbl_800510EC
lbl_80051030:
    cmplwi r26, 0x2
    bne lbl_8005104C
    lwz r3, 0x34(r30)
    li r4, 0xca
    li r5, 0x1
    bl fn_800502F4
    b lbl_800510EC
lbl_8005104C:
    cmplwi r26, 0x5
    bne lbl_80051094
    lwz r3, 0x34(r30)
    li r4, 0xc7
    li r5, 0x1
    bl fn_800502F4
    lwz r3, 0x34(r30)
    li r4, 0xb44
    li r5, 0x0
    bl sound_effect_randomize
    cmpwi r3, 0x0
    blt lbl_800510EC
    lwz r4, 0x34(r30)
    li r0, 0x100
    stw r3, 0x828(r4)
    lwz r3, 0x34(r30)
    stw r0, 0x82c(r3)
    b lbl_800510EC
lbl_80051094:
    cmplwi r26, 0x6
    bne lbl_800510DC
    lwz r3, 0x34(r30)
    li r4, 0xc8
    li r5, 0x1
    bl fn_800502F4
    lwz r3, 0x34(r30)
    li r4, 0xb44
    li r5, 0x0
    bl sound_effect_randomize
    cmpwi r3, 0x0
    blt lbl_800510EC
    lwz r4, 0x34(r30)
    li r0, 0x100
    stw r3, 0x828(r4)
    lwz r3, 0x34(r30)
    stw r0, 0x82c(r3)
    b lbl_800510EC
lbl_800510DC:
    lwz r3, 0x34(r30)
    li r4, 0xcc
    li r5, 0x1
    bl fn_800502F4
lbl_800510EC:
    lwz r3, 0x34(r30)
    bl fn_8004F570
    mr. r25, r3
    bne lbl_80051104
    li r3, 0x1
    b lbl_80051138
lbl_80051104:
    lwz r3, 0x4(r25)
    li r4, 0x1
    bl fn_800D0DC0
    lwz r0, 0x0(r25)
    mr r3, r25
    li r4, 0x0
    rlwinm r0, r0, 0, 3, 1
    stw r0, 0x0(r25)
    lwz r0, 0x130(r25)
    oris r0, r0, 0x8
    stw r0, 0x130(r25)
    bl fn_80051D94
    li r3, 0x1
lbl_80051138:
    lmw r25, 0x24(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8005114C() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stmw r25, 0x24(r1)
    mr r25, r3
    mr r26, r4
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_80051178
    li r3, 0x1
    b lbl_800517B8
lbl_80051178:
    lwz r30, 0x34(r25)
    cmplwi r30, 0x0
    bne lbl_8005118C
    li r3, 0x0
    b lbl_800517B8
lbl_8005118C:
    lwz r0, 0x94(r30)
    cmpwi r0, 0x2
    blt lbl_800511A0
    li r3, 0x0
    b lbl_800517B8
lbl_800511A0:
    lwz r27, 0x90(r30)
    subfic r28, r0, 0x3
    cmpwi r27, 0x0
    bne lbl_800511B8
    lwz r31, 0xc0(r30)
    b lbl_800511BC
lbl_800511B8:
    lwz r31, 0xc4(r30)
lbl_800511BC:
    cmplwi r31, 0x0
    beq lbl_800511D0
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_800511F8
lbl_800511D0:
    cmpwi r27, 0x1
    bne lbl_800511DC
    lwz r31, 0xc0(r30)
lbl_800511DC:
    cmplwi r31, 0x0
    beq lbl_800511F0
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_800511F8
lbl_800511F0:
    li r3, 0x0
    b lbl_800517B8
lbl_800511F8:
    mr r3, r31
    mr r4, r25
    bl fn_8004F64C
    lwz r3, 0x110(r31)
    addi r4, r1, 0x8
    bl movement_set_chr
    lfs f0, 0x174(r31)
    addi r4, r1, 0x8
    stfs f0, 0xc(r1)
    lwz r3, 0x110(r31)
    bl fn_800655C4
    cmplwi r26, 0x1
    beq lbl_80051264
    lwz r3, 0x110(r25)
    addi r4, r1, 0x8
    bl movement_set_chr
    lfs f0, 0x174(r25)
    addi r4, r1, 0x8
    stfs f0, 0xc(r1)
    lwz r3, 0x110(r25)
    bl fn_800655C4
    lfs f0, 0x8(r1)
    stfs f0, 0x19c(r25)
    lfs f0, 0xc(r1)
    stfs f0, 0x1a0(r25)
    lfs f0, 0x10(r1)
    stfs f0, 0x1a4(r25)
lbl_80051264:
    li r0, 0x0
    lfs f0, lbl_80278C00(r2)
    stw r0, 0x1e4(r31)
    cmpwi r27, 0x0
    stfs f0, 0x1e8(r31)
    stfs f0, 0x1dc(r31)
    stfs f0, 0x1e0(r31)
    stfs f0, 0x1f4(r31)
    stw r0, 0x1d0(r31)
    stfs f0, 0x1d4(r31)
    stw r31, 0x34(r30)
    lwz r0, 0x98(r30)
    lwz r5, 0xa4(r30)
    lwz r6, 0xb0(r30)
    lwz r7, 0xbc(r30)
    beq lbl_80051358
    subi r8, r28, 0x1
    li r29, 0x0
    li r3, 0x0
    li r4, -0x1
    b lbl_8005134C
lbl_800512B8:
    cmpwi r4, 0x0
    bge lbl_800512C4
    addi r4, r4, 0x3
lbl_800512C4:
    slwi r9, r4, 2
    add r11, r30, r9
    lwz r9, 0xbc(r11)
    cmplwi r9, 0x0
    beq lbl_800512E4
    lwz r9, 0x0(r9)
    rlwinm. r9, r9, 0, 27, 27
    beq lbl_800512F0
lbl_800512E4:
    subi r4, r4, 0x1
    subi r3, r3, 0x1
    b lbl_80051348
lbl_800512F0:
    slwi r9, r29, 2
    lwz r10, 0x98(r11)
    add r12, r30, r9
    subi r4, r4, 0x1
    stw r10, 0x98(r12)
    lwz r9, 0xa4(r11)
    stw r9, 0xa4(r12)
    lwz r9, 0xb0(r11)
    stw r9, 0xb0(r12)
    lwz r9, 0xbc(r11)
    stw r9, 0xbc(r12)
lbl_8005131C:
    subic. r29, r29, 0x1
    bge lbl_80051328
    addi r29, r29, 0x3
lbl_80051328:
    slwi r9, r29, 2
    addi r9, r9, 0xbc
    lwzx r9, r30, r9
    cmplwi r9, 0x0
    beq lbl_8005131C
    lwz r9, 0x0(r9)
    rlwinm. r9, r9, 0, 27, 27
    bne lbl_8005131C
lbl_80051348:
    addi r3, r3, 0x1
lbl_8005134C:
    cmpw r3, r8
    blt lbl_800512B8
    b lbl_800514E0
lbl_80051358:
    subic. r3, r28, 0x1
    li r29, 0x0
    ble lbl_800514E0
    subi r3, r28, 0x1
    subi r8, r28, 0x9
    cmpwi r3, 0x8
    ble lbl_80051498
    addi r4, r8, 0x7
    mr r3, r30
    srwi r4, r4, 3
    mtctr r4
    cmpwi r8, 0x0
    ble lbl_80051498
lbl_8005138C:
    lwz r4, 0x9c(r3)
    addi r29, r29, 0x8
    stw r4, 0x98(r3)
    lwz r4, 0xa8(r3)
    stw r4, 0xa4(r3)
    lwz r4, 0xb4(r3)
    stw r4, 0xb0(r3)
    lwz r4, 0xc0(r3)
    stw r4, 0xbc(r3)
    lwz r4, 0xa0(r3)
    stw r4, 0x9c(r3)
    lwz r4, 0xac(r3)
    stw r4, 0xa8(r3)
    lwz r4, 0xb8(r3)
    stw r4, 0xb4(r3)
    lwz r4, 0xc4(r3)
    stw r4, 0xc0(r3)
    lwz r4, 0xa4(r3)
    stw r4, 0xa0(r3)
    lwz r4, 0xb0(r3)
    stw r4, 0xac(r3)
    lwz r4, 0xbc(r3)
    stw r4, 0xb8(r3)
    lwz r4, 0xc8(r3)
    stw r4, 0xc4(r3)
    lwz r4, 0xa8(r3)
    stw r4, 0xa4(r3)
    lwz r4, 0xb4(r3)
    stw r4, 0xb0(r3)
    lwz r4, 0xc0(r3)
    stw r4, 0xbc(r3)
    lwz r4, 0xcc(r3)
    stw r4, 0xc8(r3)
    lwz r4, 0xac(r3)
    stw r4, 0xa8(r3)
    lwz r4, 0xb8(r3)
    stw r4, 0xb4(r3)
    lwz r4, 0xc4(r3)
    stw r4, 0xc0(r3)
    lwz r4, 0xd0(r3)
    stw r4, 0xcc(r3)
    lwz r4, 0xb0(r3)
    stw r4, 0xac(r3)
    lwz r4, 0xbc(r3)
    stw r4, 0xb8(r3)
    lwz r4, 0xc8(r3)
    stw r4, 0xc4(r3)
    lwz r4, 0xd4(r3)
    stw r4, 0xd0(r3)
    lwz r4, 0xb4(r3)
    stw r4, 0xb0(r3)
    lwz r4, 0xc0(r3)
    stw r4, 0xbc(r3)
    lwz r4, 0xcc(r3)
    stw r4, 0xc8(r3)
    lwz r4, 0xd8(r3)
    stw r4, 0xd4(r3)
    lwz r4, 0xb8(r3)
    stw r4, 0xb4(r3)
    lwz r4, 0xc4(r3)
    stw r4, 0xc0(r3)
    lwz r4, 0xd0(r3)
    stw r4, 0xcc(r3)
    lwz r4, 0xdc(r3)
    stw r4, 0xd8(r3)
    addi r3, r3, 0x20
    bdnz lbl_8005138C
lbl_80051498:
    subi r4, r28, 0x1
    slwi r8, r29, 2
    subf r3, r29, r4
    add r8, r30, r8
    mtctr r3
    cmpw r29, r4
    bge lbl_800514E0
lbl_800514B4:
    lwz r3, 0x9c(r8)
    addi r29, r29, 0x1
    stw r3, 0x98(r8)
    lwz r3, 0xa8(r8)
    stw r3, 0xa4(r8)
    lwz r3, 0xb4(r8)
    stw r3, 0xb0(r8)
    lwz r3, 0xc0(r8)
    stw r3, 0xbc(r8)
    addi r8, r8, 0x4
    bdnz lbl_800514B4
lbl_800514E0:
    slwi r4, r29, 2
    mr r3, r31
    add r4, r30, r4
    stw r0, 0x98(r4)
    stw r5, 0xa4(r4)
    stw r6, 0xb0(r4)
    stw r7, 0xbc(r4)
    lwz r0, 0x40(r25)
    stw r0, 0x40(r31)
    lwz r4, 0x40(r31)
    bl fn_80052EA4
    stw r3, 0x9dc(r31)
    mr r3, r31
    mr r4, r29
    li r5, 0x0
    bl fn_80053680
    stw r3, 0x40(r31)
    mr r3, r31
    lwz r4, 0x40(r31)
    bl fn_80052EA4
    stw r3, 0x9dc(r31)
    mr r3, r31
    li r4, 0x0
    bl fn_80041D10
    lis r3, lbl_8022342C@ha
    li r0, 0x1f
    addi r4, r3, lbl_8022342C@l
    li r3, 0x1000
    stw r0, 0x60(r4)
    lha r0, 0x4(r30)
    stw r0, 0x64(r4)
    stw r27, 0x68(r4)
    bl TskSendMsg
    lha r4, 0x4e(r30)
    li r5, 0x0
    lha r0, 0x166(r25)
    lha r3, 0x164(r25)
    add r0, r0, r4
    add r0, r3, r0
    sth r0, 0x4e(r30)
    lwz r3, 0xbc(r30)
    cmplwi r3, 0x0
    beq lbl_80051590
    stw r5, 0x9f8(r3)
lbl_80051590:
    lwz r3, 0xc0(r30)
    li r5, 0x1
    cmplwi r3, 0x0
    beq lbl_800515A4
    stw r5, 0x9f8(r3)
lbl_800515A4:
    lwz r3, 0xc4(r30)
    li r5, 0x2
    cmplwi r3, 0x0
    beq lbl_800515B8
    stw r5, 0x9f8(r3)
lbl_800515B8:
    cmplwi r26, 0x1
    beq lbl_80051600
    lwz r3, 0x4(r25)
    li r4, 0x0
    bl fn_800D0DC0
    lwz r0, 0x0(r25)
    mr r3, r25
    oris r0, r0, 0x2000
    stw r0, 0x0(r25)
    bl fn_8004F570
    mr. r25, r3
    beq lbl_80051600
    lwz r3, 0x4(r25)
    li r4, 0x0
    bl fn_800D0DC0
    lwz r0, 0x0(r25)
    oris r0, r0, 0x2000
    stw r0, 0x0(r25)
lbl_80051600:
    lwz r3, 0x34(r30)
    li r4, 0x1
    lwz r3, 0x4(r3)
    bl fn_800D0DC0
    lwz r4, 0x34(r30)
    li r0, 0x0
    cmplwi r26, 0x2
    lwz r3, 0x0(r4)
    rlwinm r3, r3, 0, 3, 1
    stw r3, 0x0(r4)
    lwz r3, 0x34(r30)
    stw r0, 0x9f8(r3)
    lwz r3, 0x34(r30)
    stw r0, 0x9e4(r3)
    bne lbl_80051654
    lis r3, lbl_802261D8@ha
    li r0, 0xca
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x221c(r3)
    stw r0, 0x64(r3)
    b lbl_80051740
lbl_80051654:
    cmplwi r26, 0x3
    bne lbl_80051674
    lis r3, lbl_802261D8@ha
    li r0, 0xc3
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x221c(r3)
    stw r0, 0x64(r3)
    b lbl_80051740
lbl_80051674:
    cmplwi r26, 0x4
    bne lbl_80051694
    lis r3, lbl_802261D8@ha
    li r0, 0xc7
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x221c(r3)
    stw r0, 0x64(r3)
    b lbl_80051740
lbl_80051694:
    cmplwi r26, 0x5
    bne lbl_800516E0
    lis r3, lbl_802261D8@ha
    li r0, 0xca
    addi r3, r3, lbl_802261D8@l
    li r4, 0xb44
    lwz r3, 0x221c(r3)
    li r5, 0x0
    stw r0, 0x64(r3)
    lwz r3, 0x34(r30)
    bl sound_effect_randomize
    cmpwi r3, 0x0
    blt lbl_80051740
    lwz r4, 0x34(r30)
    li r0, 0x100
    stw r3, 0x828(r4)
    lwz r3, 0x34(r30)
    stw r0, 0x82c(r3)
    b lbl_80051740
lbl_800516E0:
    cmplwi r26, 0x6
    bne lbl_8005172C
    lis r3, lbl_802261D8@ha
    li r0, 0xc8
    addi r3, r3, lbl_802261D8@l
    li r4, 0xb44
    lwz r3, 0x221c(r3)
    li r5, 0x0
    stw r0, 0x64(r3)
    lwz r3, 0x34(r30)
    bl sound_effect_randomize
    cmpwi r3, 0x0
    blt lbl_80051740
    lwz r4, 0x34(r30)
    li r0, 0x100
    stw r3, 0x828(r4)
    lwz r3, 0x34(r30)
    stw r0, 0x82c(r3)
    b lbl_80051740
lbl_8005172C:
    lis r3, lbl_802261D8@ha
    li r0, 0xcc
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x221c(r3)
    stw r0, 0x64(r3)
lbl_80051740:
    lis r3, lbl_802261D8@ha
    li r0, 0x3
    addi r6, r3, lbl_802261D8@l
    li r3, 0x100
    lwz r4, 0x221c(r6)
    stw r0, 0x5c(r4)
    lwz r5, 0x34(r30)
    lwz r4, 0x221c(r6)
    lwz r0, 0x4(r5)
    stw r0, 0x60(r4)
    bl TskSendMsg
    lwz r3, 0x34(r30)
    bl fn_8004F570
    mr. r25, r3
    bne lbl_80051784
    li r3, 0x1
    b lbl_800517B8
lbl_80051784:
    lwz r3, 0x4(r25)
    li r4, 0x1
    bl fn_800D0DC0
    lwz r0, 0x0(r25)
    mr r3, r25
    li r4, 0x0
    rlwinm r0, r0, 0, 3, 1
    stw r0, 0x0(r25)
    lwz r0, 0x130(r25)
    oris r0, r0, 0x8
    stw r0, 0x130(r25)
    bl fn_80051D94
    li r3, 0x1
lbl_800517B8:
    lmw r25, 0x24(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_800517CC() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    stw r30, 0x18(r1)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_80051D7C
    li r0, 0x0
    stw r0, 0x868(r31)
    bl fn_80052CF4
    lis r4, lbl_802261D8@ha
    mr r30, r3
    addi r3, r4, lbl_802261D8@l
    lwz r0, 0x8(r3)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_8005181C
    lwz r3, 0x9f8(r31)
    b lbl_80051848
lbl_8005181C:
    lwz r3, 0x221c(r3)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_8005183C
    mr r3, r31
    li r4, 0x0
    bl fn_80052A00
    b lbl_80051848
lbl_8005183C:
    lwz r4, 0x970(r31)
    mr r3, r31
    bl fn_80052A00
lbl_80051848:
    cmpwi r30, 0x3
    beq lbl_800519D4
    bge lbl_80051B38
    cmpwi r30, 0x1
    beq lbl_80051868
    bge lbl_800518E4
    b lbl_80051B38
    b lbl_80051B38
lbl_80051868:
    lfs f0, lbl_80278C00(r2)
    lis r3, lbl_802261D8@ha
    addi r30, r3, lbl_802261D8@l
    addi r4, r1, 0x8
    stfs f0, 0x8(r1)
    mr r5, r4
    lwz r3, 0x221c(r30)
    stfs f0, 0xc(r1)
    stfs f0, 0x10(r1)
    lwz r3, 0x3c(r3)
    addi r3, r3, 0x7c
    bl PSMTXMultVec
    lfs f0, 0x174(r31)
    addi r4, r1, 0x8
    stfs f0, 0xc(r1)
    lwz r3, 0x110(r31)
    bl fn_800655C4
    lwz r3, 0x221c(r30)
    li r4, 0x0
    lfs f2, 0x8(r1)
    lwz r3, 0x3c(r3)
    lfs f1, 0x10(r1)
    lfs f0, 0x88(r3)
    fsubs f0, f2, f0
    stfs f0, 0x8(r1)
    lfs f0, 0xa8(r3)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    lwz r3, 0x110(r31)
    bl fn_8006593C
    b lbl_80051CF4
lbl_800518E4:
    cmpwi r3, 0x1
    beq lbl_80051968
    bge lbl_80051CF4
    cmpwi r3, 0x0
    bge lbl_800518FC
    b lbl_80051CF4
lbl_800518FC:
    lfs f2, lbl_80278C30(r2)
    addi r4, r1, 0x8
    lfs f1, lbl_80278C00(r2)
    lfs f0, lbl_80278C34(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    lfs f0, 0x174(r31)
    stfs f0, 0xc(r1)
    lwz r3, 0x110(r31)
    bl fn_800655C4
    lis r3, lbl_802261D8@ha
    lfs f2, 0x8(r1)
    addi r3, r3, lbl_802261D8@l
    lfs f1, 0x10(r1)
    lwz r3, 0x221c(r3)
    li r4, 0x0
    lwz r3, 0x3c(r3)
    lfs f0, 0x88(r3)
    fsubs f0, f2, f0
    stfs f0, 0x8(r1)
    lfs f0, 0xa8(r3)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    lwz r3, 0x110(r31)
    bl fn_8006593C
    b lbl_80051CF4
lbl_80051968:
    lfs f2, lbl_80278C38(r2)
    addi r4, r1, 0x8
    lfs f1, lbl_80278C00(r2)
    lfs f0, lbl_80278C3C(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    lfs f0, 0x174(r31)
    stfs f0, 0xc(r1)
    lwz r3, 0x110(r31)
    bl fn_800655C4
    lis r3, lbl_802261D8@ha
    lfs f2, 0x8(r1)
    addi r3, r3, lbl_802261D8@l
    lfs f1, 0x10(r1)
    lwz r3, 0x221c(r3)
    li r4, 0x0
    lwz r3, 0x3c(r3)
    lfs f0, 0x88(r3)
    fsubs f0, f2, f0
    stfs f0, 0x8(r1)
    lfs f0, 0xa8(r3)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    lwz r3, 0x110(r31)
    bl fn_8006593C
    b lbl_80051CF4
lbl_800519D4:
    cmpwi r3, 0x1
    beq lbl_80051A60
    bge lbl_800519EC
    cmpwi r3, 0x0
    bge lbl_800519F8
    b lbl_80051CF4
lbl_800519EC:
    cmpwi r3, 0x3
    bge lbl_80051CF4
    b lbl_80051ACC
lbl_800519F8:
    lfs f1, lbl_80278C00(r2)
    addi r4, r1, 0x8
    lfs f0, lbl_80278C34(r2)
    stfs f1, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    lfs f0, 0x174(r31)
    stfs f0, 0xc(r1)
    lwz r3, 0x110(r31)
    bl fn_800655C4
    lis r3, lbl_802261D8@ha
    lfs f2, 0x8(r1)
    addi r3, r3, lbl_802261D8@l
    lfs f1, 0x10(r1)
    lwz r3, 0x221c(r3)
    li r4, 0x0
    lwz r3, 0x3c(r3)
    lfs f0, 0x88(r3)
    fsubs f0, f2, f0
    stfs f0, 0x8(r1)
    lfs f0, 0xa8(r3)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    lwz r3, 0x110(r31)
    bl fn_8006593C
    b lbl_80051CF4
lbl_80051A60:
    lfs f2, lbl_80278C40(r2)
    addi r4, r1, 0x8
    lfs f1, lbl_80278C00(r2)
    lfs f0, lbl_80278C3C(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    lfs f0, 0x174(r31)
    stfs f0, 0xc(r1)
    lwz r3, 0x110(r31)
    bl fn_800655C4
    lis r3, lbl_802261D8@ha
    lfs f2, 0x8(r1)
    addi r3, r3, lbl_802261D8@l
    lfs f1, 0x10(r1)
    lwz r3, 0x221c(r3)
    li r4, 0x0
    lwz r3, 0x3c(r3)
    lfs f0, 0x88(r3)
    fsubs f0, f2, f0
    stfs f0, 0x8(r1)
    lfs f0, 0xa8(r3)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    lwz r3, 0x110(r31)
    bl fn_8006593C
    b lbl_80051CF4
lbl_80051ACC:
    lfs f2, lbl_80278C44(r2)
    addi r4, r1, 0x8
    lfs f1, lbl_80278C00(r2)
    lfs f0, lbl_80278C3C(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    lfs f0, 0x174(r31)
    stfs f0, 0xc(r1)
    lwz r3, 0x110(r31)
    bl fn_800655C4
    lis r3, lbl_802261D8@ha
    lfs f2, 0x8(r1)
    addi r3, r3, lbl_802261D8@l
    lfs f1, 0x10(r1)
    lwz r3, 0x221c(r3)
    li r4, 0x0
    lwz r3, 0x3c(r3)
    lfs f0, 0x88(r3)
    fsubs f0, f2, f0
    stfs f0, 0x8(r1)
    lfs f0, 0xa8(r3)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    lwz r3, 0x110(r31)
    bl fn_8006593C
    b lbl_80051CF4
lbl_80051B38:
    cmpwi r3, 0x2
    beq lbl_80051C28
    bge lbl_80051C90
    cmpwi r3, 0x0
    beq lbl_80051B58
    bge lbl_80051BC0
    b lbl_80051C90
    b lbl_80051C90
lbl_80051B58:
    lfs f0, lbl_80278C00(r2)
    addi r4, r1, 0x8
    lfs f1, lbl_80278C48(r2)
    stfs f0, 0xc(r1)
    stfs f1, 0x8(r1)
    stfs f0, 0x10(r1)
    lfs f0, 0x174(r31)
    stfs f0, 0xc(r1)
    lwz r3, 0x110(r31)
    bl fn_800655C4
    lis r3, lbl_802261D8@ha
    lfs f2, 0x8(r1)
    addi r3, r3, lbl_802261D8@l
    lfs f1, 0x10(r1)
    lwz r3, 0x221c(r3)
    li r4, 0x0
    lwz r3, 0x3c(r3)
    lfs f0, 0x88(r3)
    fsubs f0, f2, f0
    stfs f0, 0x8(r1)
    lfs f0, 0xa8(r3)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    lwz r3, 0x110(r31)
    bl fn_8006593C
    b lbl_80051CF4
lbl_80051BC0:
    lfs f0, lbl_80278C00(r2)
    addi r4, r1, 0x8
    lfs f1, lbl_80278C34(r2)
    stfs f0, 0xc(r1)
    stfs f1, 0x8(r1)
    stfs f0, 0x10(r1)
    lfs f0, 0x174(r31)
    stfs f0, 0xc(r1)
    lwz r3, 0x110(r31)
    bl fn_800655C4
    lis r3, lbl_802261D8@ha
    lfs f2, 0x8(r1)
    addi r3, r3, lbl_802261D8@l
    lfs f1, 0x10(r1)
    lwz r3, 0x221c(r3)
    li r4, 0x0
    lwz r3, 0x3c(r3)
    lfs f0, 0x88(r3)
    fsubs f0, f2, f0
    stfs f0, 0x8(r1)
    lfs f0, 0xa8(r3)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    lwz r3, 0x110(r31)
    bl fn_8006593C
    b lbl_80051CF4
lbl_80051C28:
    lfs f0, lbl_80278C00(r2)
    addi r4, r1, 0x8
    lfs f1, lbl_80278C4C(r2)
    stfs f0, 0xc(r1)
    stfs f1, 0x8(r1)
    stfs f0, 0x10(r1)
    lfs f0, 0x174(r31)
    stfs f0, 0xc(r1)
    lwz r3, 0x110(r31)
    bl fn_800655C4
    lis r3, lbl_802261D8@ha
    lfs f2, 0x8(r1)
    addi r3, r3, lbl_802261D8@l
    lfs f1, 0x10(r1)
    lwz r3, 0x221c(r3)
    li r4, 0x0
    lwz r3, 0x3c(r3)
    lfs f0, 0x88(r3)
    fsubs f0, f2, f0
    stfs f0, 0x8(r1)
    lfs f0, 0xa8(r3)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    lwz r3, 0x110(r31)
    bl fn_8006593C
    b lbl_80051CF4
lbl_80051C90:
    lfs f0, lbl_80278C00(r2)
    addi r4, r1, 0x8
    lfs f1, lbl_80278C50(r2)
    stfs f0, 0xc(r1)
    stfs f1, 0x8(r1)
    stfs f0, 0x10(r1)
    lfs f0, 0x174(r31)
    stfs f0, 0xc(r1)
    lwz r3, 0x110(r31)
    bl fn_800655C4
    lis r3, lbl_802261D8@ha
    lfs f2, 0x8(r1)
    addi r3, r3, lbl_802261D8@l
    lfs f1, 0x10(r1)
    lwz r3, 0x221c(r3)
    li r4, 0x0
    lwz r3, 0x3c(r3)
    lfs f0, 0x88(r3)
    fsubs f0, f2, f0
    stfs f0, 0x8(r1)
    lfs f0, 0xa8(r3)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    lwz r3, 0x110(r31)
    bl fn_8006593C
lbl_80051CF4:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_80051D54
    lwz r3, 0x974(r31)
    lwz r3, 0x8(r3)
    cmplwi r3, 0x0
    beq lbl_80051D54
    lwz r30, 0x0(r3)
    addi r4, r1, 0x8
    lwz r3, 0x110(r31)
    bl movement_set_chr
    lwz r3, 0x110(r30)
    addi r4, r1, 0x8
    bl fn_800655C4
    lwz r3, 0x110(r30)
    li r4, 0x0
    bl fn_8006593C
    lwz r3, 0x110(r30)
    bl fn_800654B4
    stw r3, 0x1b0(r30)
    mr r3, r30
    lwz r4, 0x1b0(r30)
    bl fn_80041FF8
    stw r3, 0x1ac(r30)
lbl_80051D54:
    lwz r3, 0x110(r31)
    bl fn_800654B4
    stw r3, 0x1b0(r31)
    mr r3, r31
    lwz r4, 0x1b0(r31)
    bl fn_80041FF8
    stw r3, 0x1ac(r31)
    addi r4, r31, 0x19c
    lwz r3, 0x110(r31)
    bl movement_set_chr
lbl_80051D7C:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80051D94() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    lis r6, lbl_802261D8@ha
    lis r5, 0x8000
    stw r0, 0x44(r1)
    addi r0, r5, 0xc
    stmw r25, 0x24(r1)
    addi r31, r6, lbl_802261D8@l
    mr r29, r3
    lwz r6, 0x8(r31)
    and. r5, r6, r0
    beq lbl_80051DE4
    lwz r0, 0x10(r29)
    cmpwi r0, 0x0
    beq lbl_80051DE4
    lwz r0, 0x0(r29)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_80051DE4
    bl fn_800D0AD0
    b lbl_800529EC
lbl_80051DE4:
    lwz r0, 0x0(r29)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_80052078
    lwz r3, 0x974(r29)
    lwz r3, 0x4(r3)
    cmplwi r3, 0x0
    beq lbl_800529EC
    lwz r26, 0x0(r3)
    addi r4, r1, 0x14
    lwz r3, 0x110(r26)
    bl movement_set_chr
    lwz r0, 0x1c(r29)
    cmpwi r0, 0x10
    beq lbl_80052048
    bge lbl_80051E2C
    cmpwi r0, 0xf
    bge lbl_80051F40
    b lbl_80052048
lbl_80051E2C:
    cmpwi r0, 0x12
    bge lbl_80052048
    lwz r4, 0x1b0(r26)
    addi r3, r1, 0x8
    lwz r5, lbl_8027703C(r13)
    addi r4, r4, 0x2
    lfs f0, lbl_80278C00(r2)
    rlwinm r0, r4, 0, 16, 29
    lfsx f1, r5, r0
    srawi r4, r4, 2
    addi r0, r4, 0x1000
    stfs f1, 0x8(r1)
    rlwinm r0, r0, 2, 16, 29
    stfs f0, 0xc(r1)
    lfsx f0, r5, r0
    stfs f0, 0x10(r1)
    bl PSVECMag
    lfs f0, lbl_80278C00(r2)
    fcmpu cr0, f0, f1
    beq lbl_80051EAC
    lfs f0, lbl_80278C54(r2)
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
    b lbl_80051EF0
lbl_80051EAC:
    lfs f1, 0x8(r1)
    addi r3, r1, 0x8
    lfs f0, lbl_80278C58(r2)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    bl PSVECMag
    lfs f0, lbl_80278C54(r2)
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
lbl_80051EF0:
    lfs f2, 0x8(r1)
    lfs f3, lbl_80278C08(r2)
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f5, f2, f3
    fmuls f4, f1, f3
    lfs f2, 0x14(r1)
    fmuls f3, f0, f3
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fadds f2, f2, f5
    fadds f1, f1, f4
    stfs f5, 0x8(r1)
    fadds f0, f0, f3
    stfs f4, 0xc(r1)
    stfs f3, 0x10(r1)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    b lbl_80052048
lbl_80051F40:
    lwz r4, 0x1b0(r26)
    addi r3, r1, 0x8
    lwz r5, lbl_8027703C(r13)
    addi r4, r4, 0x2
    lfs f0, lbl_80278C00(r2)
    rlwinm r0, r4, 0, 16, 29
    lfsx f1, r5, r0
    srawi r4, r4, 2
    addi r0, r4, 0x1000
    stfs f1, 0x8(r1)
    rlwinm r0, r0, 2, 16, 29
    stfs f0, 0xc(r1)
    lfsx f0, r5, r0
    stfs f0, 0x10(r1)
    bl PSVECMag
    lfs f0, lbl_80278C00(r2)
    fcmpu cr0, f0, f1
    beq lbl_80051FB8
    lfs f0, lbl_80278C54(r2)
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
    b lbl_80051FFC
lbl_80051FB8:
    lfs f1, 0x8(r1)
    addi r3, r1, 0x8
    lfs f0, lbl_80278C58(r2)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    bl PSVECMag
    lfs f0, lbl_80278C54(r2)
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
lbl_80051FFC:
    lfs f2, 0x8(r1)
    lfs f3, lbl_80278C48(r2)
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f5, f2, f3
    fmuls f4, f1, f3
    lfs f2, 0x14(r1)
    fmuls f3, f0, f3
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fadds f2, f2, f5
    fadds f1, f1, f4
    stfs f5, 0x8(r1)
    fadds f0, f0, f3
    stfs f4, 0xc(r1)
    stfs f3, 0x10(r1)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
lbl_80052048:
    lwz r3, 0x110(r29)
    addi r4, r1, 0x14
    bl fn_800655C4
    lwz r3, 0x110(r26)
    bl fn_800654B4
    mr r4, r3
    lwz r3, 0x110(r29)
    bl fn_8006593C
    lwz r3, 0x110(r29)
    addi r4, r29, 0x19c
    bl movement_set_chr
    b lbl_800529EC
lbl_80052078:
    cmplwi r5, 0x0
    beq lbl_8005209C
    lfs f0, lbl_80278C00(r2)
    li r30, -0x4000
    lfs f1, lbl_80278C3C(r2)
    stfs f0, 0x18(r1)
    stfs f1, 0x14(r1)
    stfs f0, 0x1c(r1)
    b lbl_8005299C
lbl_8005209C:
    mr r3, r29
    bl fn_80052D9C
    lis r4, lbl_802261D8@ha
    mr r26, r3
    addi r3, r4, lbl_802261D8@l
    lwz r0, 0x14(r3)
    cmpwi r0, 0x12
    beq lbl_8005234C
    bge lbl_8005234C
    cmpwi r0, 0x1
    beq lbl_800520CC
    b lbl_8005234C
lbl_800520CC:
    lwz r0, 0x34(r3)
    cmpwi r0, 0x2
    ble lbl_8005234C
    cmpwi r26, 0x2
    beq lbl_80052220
    bge lbl_800520F4
    cmpwi r26, 0x0
    beq lbl_80052100
    bge lbl_80052190
    b lbl_8005233C
lbl_800520F4:
    cmpwi r26, 0x4
    bge lbl_8005233C
    b lbl_800522B0
lbl_80052100:
    lfs f2, lbl_80278C00(r2)
    addi r4, r1, 0x14
    lfs f1, lbl_80278C60(r2)
    mr r5, r4
    lfs f3, lbl_80278C5C(r2)
    lfs f0, lbl_80278C64(r2)
    stfs f3, 0x14(r1)
    lwz r3, 0x221c(r3)
    stfs f2, 0x18(r1)
    stfs f1, 0x1c(r1)
    stfs f0, 0x8(r1)
    stfs f2, 0xc(r1)
    stfs f1, 0x10(r1)
    lwz r3, 0x3c(r3)
    addi r3, r3, 0x7c
    bl PSMTXMultVec
    lfs f0, 0x174(r29)
    addi r4, r1, 0x14
    stfs f0, 0x18(r1)
    lwz r3, 0x110(r29)
    bl fn_800655C4
    lfs f1, 0x14(r1)
    lfs f0, 0x8(r1)
    lfs f2, 0x1c(r1)
    fsubs f1, f1, f0
    lfs f0, 0xc(r1)
    fsubs f2, f2, f0
    stfs f1, 0x14(r1)
    stfs f2, 0x1c(r1)
    bl MATH_atan2
    mr r4, r3
    lwz r3, 0x110(r29)
    bl fn_8006593C
    lwz r3, 0x110(r29)
    bl fn_800651D8
    b lbl_8005233C
lbl_80052190:
    lfs f2, lbl_80278C00(r2)
    addi r4, r1, 0x14
    lfs f1, lbl_80278C60(r2)
    mr r5, r4
    lfs f3, lbl_80278C64(r2)
    lfs f0, lbl_80278C5C(r2)
    stfs f3, 0x14(r1)
    lwz r3, 0x221c(r3)
    stfs f2, 0x18(r1)
    stfs f1, 0x1c(r1)
    stfs f0, 0x8(r1)
    stfs f2, 0xc(r1)
    stfs f1, 0x10(r1)
    lwz r3, 0x3c(r3)
    addi r3, r3, 0x7c
    bl PSMTXMultVec
    lfs f0, 0x174(r29)
    addi r4, r1, 0x14
    stfs f0, 0x18(r1)
    lwz r3, 0x110(r29)
    bl fn_800655C4
    lfs f1, 0x14(r1)
    lfs f0, 0x8(r1)
    lfs f2, 0x1c(r1)
    fsubs f1, f1, f0
    lfs f0, 0xc(r1)
    fsubs f2, f2, f0
    stfs f1, 0x14(r1)
    stfs f2, 0x1c(r1)
    bl MATH_atan2
    mr r4, r3
    lwz r3, 0x110(r29)
    bl fn_8006593C
    lwz r3, 0x110(r29)
    bl fn_800651D8
    b lbl_8005233C
lbl_80052220:
    lfs f2, lbl_80278C00(r2)
    addi r4, r1, 0x14
    lfs f1, lbl_80278C68(r2)
    mr r5, r4
    lfs f3, lbl_80278C5C(r2)
    lfs f0, lbl_80278C64(r2)
    stfs f3, 0x14(r1)
    lwz r3, 0x221c(r3)
    stfs f2, 0x18(r1)
    stfs f1, 0x1c(r1)
    stfs f0, 0x8(r1)
    stfs f2, 0xc(r1)
    stfs f1, 0x10(r1)
    lwz r3, 0x3c(r3)
    addi r3, r3, 0x7c
    bl PSMTXMultVec
    lfs f0, 0x174(r29)
    addi r4, r1, 0x14
    stfs f0, 0x18(r1)
    lwz r3, 0x110(r29)
    bl fn_800655C4
    lfs f1, 0x14(r1)
    lfs f0, 0x8(r1)
    lfs f2, 0x1c(r1)
    fsubs f1, f1, f0
    lfs f0, 0xc(r1)
    fsubs f2, f2, f0
    stfs f1, 0x14(r1)
    stfs f2, 0x1c(r1)
    bl MATH_atan2
    mr r4, r3
    lwz r3, 0x110(r29)
    bl fn_8006593C
    lwz r3, 0x110(r29)
    bl fn_800651D8
    b lbl_8005233C
lbl_800522B0:
    lfs f2, lbl_80278C00(r2)
    addi r4, r1, 0x14
    lfs f1, lbl_80278C68(r2)
    mr r5, r4
    lfs f3, lbl_80278C64(r2)
    lfs f0, lbl_80278C5C(r2)
    stfs f3, 0x14(r1)
    lwz r3, 0x221c(r3)
    stfs f2, 0x18(r1)
    stfs f1, 0x1c(r1)
    stfs f0, 0x8(r1)
    stfs f2, 0xc(r1)
    stfs f1, 0x10(r1)
    lwz r3, 0x3c(r3)
    addi r3, r3, 0x7c
    bl PSMTXMultVec
    lfs f0, 0x174(r29)
    addi r4, r1, 0x14
    stfs f0, 0x18(r1)
    lwz r3, 0x110(r29)
    bl fn_800655C4
    lfs f1, 0x14(r1)
    lfs f0, 0x8(r1)
    lfs f2, 0x1c(r1)
    fsubs f1, f1, f0
    lfs f0, 0xc(r1)
    fsubs f2, f2, f0
    stfs f1, 0x14(r1)
    stfs f2, 0x1c(r1)
    bl MATH_atan2
    mr r4, r3
    lwz r3, 0x110(r29)
    bl fn_8006593C
    lwz r3, 0x110(r29)
    bl fn_800651D8
lbl_8005233C:
    lwz r3, 0x110(r29)
    addi r4, r29, 0x19c
    bl movement_set_chr
    b lbl_800529EC
lbl_8005234C:
    li r3, 0x0
    bl fn_80052C00
    mr r0, r3
    mr r3, r29
    mr r25, r0
    bl fn_80052C00
    mr r27, r3
    mr r3, r29
    bl fn_80052BB0
    mr r28, r3
    mr r3, r29
    bl fn_80052B74
    lwz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_8005238C
    li r25, 0x6
lbl_8005238C:
    cmpwi r25, 0x4
    beq lbl_800527BC
    bge lbl_800523A8
    cmpwi r25, 0x2
    beq lbl_800523B4
    bge lbl_80052600
    b lbl_8005299C
lbl_800523A8:
    cmpwi r25, 0x6
    beq lbl_80052858
    b lbl_8005299C
lbl_800523B4:
    cmpwi r3, 0x2
    beq lbl_80052428
    bge lbl_800523CC
    cmpwi r3, 0x1
    bge lbl_800523D8
    b lbl_8005299C
lbl_800523CC:
    cmpwi r3, 0x4
    bge lbl_8005299C
    b lbl_800524EC
lbl_800523D8:
    cmpwi r27, 0x1
    beq lbl_8005240C
    bge lbl_8005299C
    cmpwi r27, 0x0
    bge lbl_800523F0
    b lbl_8005299C
lbl_800523F0:
    lfs f0, lbl_80278C00(r2)
    li r30, -0x4000
    lfs f1, lbl_80278C3C(r2)
    stfs f0, 0x18(r1)
    stfs f1, 0x14(r1)
    stfs f0, 0x1c(r1)
    b lbl_8005299C
lbl_8005240C:
    lfs f0, lbl_80278C00(r2)
    li r30, 0x4000
    lfs f1, lbl_80278C6C(r2)
    stfs f0, 0x18(r1)
    stfs f1, 0x14(r1)
    stfs f0, 0x1c(r1)
    b lbl_8005299C
lbl_80052428:
    cmpwi r27, 0x1
    beq lbl_80052494
    bge lbl_8005299C
    cmpwi r27, 0x0
    bge lbl_80052440
    b lbl_8005299C
lbl_80052440:
    cmpwi r28, 0x1
    beq lbl_80052474
    bge lbl_8005299C
    cmpwi r28, 0x0
    bge lbl_80052458
    b lbl_8005299C
lbl_80052458:
    lfs f1, lbl_80278C3C(r2)
    li r30, -0x4000
    lfs f0, lbl_80278C00(r2)
    stfs f1, 0x14(r1)
    stfs f0, 0x18(r1)
    stfs f1, 0x1c(r1)
    b lbl_8005299C
lbl_80052474:
    lfs f2, lbl_80278C3C(r2)
    li r30, -0x4000
    lfs f1, lbl_80278C00(r2)
    lfs f0, lbl_80278C70(r2)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    b lbl_8005299C
lbl_80052494:
    cmpwi r28, 0x1
    beq lbl_800524CC
    bge lbl_8005299C
    cmpwi r28, 0x0
    bge lbl_800524AC
    b lbl_8005299C
lbl_800524AC:
    lfs f2, lbl_80278C6C(r2)
    li r30, 0x4000
    lfs f1, lbl_80278C00(r2)
    lfs f0, lbl_80278C3C(r2)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    b lbl_8005299C
lbl_800524CC:
    lfs f2, lbl_80278C6C(r2)
    li r30, 0x4000
    lfs f1, lbl_80278C00(r2)
    lfs f0, lbl_80278C70(r2)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    b lbl_8005299C
lbl_800524EC:
    cmpwi r27, 0x1
    beq lbl_80052580
    bge lbl_8005299C
    cmpwi r27, 0x0
    bge lbl_80052504
    b lbl_8005299C
lbl_80052504:
    cmpwi r28, 0x1
    beq lbl_80052544
    bge lbl_8005251C
    cmpwi r28, 0x0
    bge lbl_80052528
    b lbl_8005299C
lbl_8005251C:
    cmpwi r28, 0x3
    bge lbl_8005299C
    b lbl_80052560
lbl_80052528:
    lfs f0, lbl_80278C00(r2)
    li r30, -0x4000
    lfs f1, lbl_80278C74(r2)
    stfs f0, 0x18(r1)
    stfs f1, 0x14(r1)
    stfs f0, 0x1c(r1)
    b lbl_8005299C
lbl_80052544:
    lfs f1, lbl_80278C3C(r2)
    li r30, -0x4000
    lfs f0, lbl_80278C00(r2)
    stfs f1, 0x14(r1)
    stfs f0, 0x18(r1)
    stfs f1, 0x1c(r1)
    b lbl_8005299C
lbl_80052560:
    lfs f2, lbl_80278C3C(r2)
    li r30, -0x4000
    lfs f1, lbl_80278C00(r2)
    lfs f0, lbl_80278C70(r2)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    b lbl_8005299C
lbl_80052580:
    cmpwi r28, 0x1
    beq lbl_800525C0
    bge lbl_80052598
    cmpwi r28, 0x0
    bge lbl_800525A4
    b lbl_8005299C
lbl_80052598:
    cmpwi r28, 0x3
    bge lbl_8005299C
    b lbl_800525E0
lbl_800525A4:
    lfs f0, lbl_80278C00(r2)
    li r30, 0x4000
    lfs f1, lbl_80278C20(r2)
    stfs f0, 0x18(r1)
    stfs f1, 0x14(r1)
    stfs f0, 0x1c(r1)
    b lbl_8005299C
lbl_800525C0:
    lfs f2, lbl_80278C6C(r2)
    li r30, 0x4000
    lfs f1, lbl_80278C00(r2)
    lfs f0, lbl_80278C3C(r2)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    b lbl_8005299C
lbl_800525E0:
    lfs f2, lbl_80278C6C(r2)
    li r30, 0x4000
    lfs f1, lbl_80278C00(r2)
    lfs f0, lbl_80278C70(r2)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    b lbl_8005299C
lbl_80052600:
    cmpwi r3, 0x2
    beq lbl_80052690
    bge lbl_8005299C
    cmpwi r3, 0x1
    bge lbl_80052618
    b lbl_8005299C
lbl_80052618:
    cmpwi r27, 0x1
    beq lbl_80052658
    bge lbl_80052630
    cmpwi r27, 0x0
    bge lbl_8005263C
    b lbl_8005299C
lbl_80052630:
    cmpwi r27, 0x3
    bge lbl_8005299C
    b lbl_80052674
lbl_8005263C:
    lfs f0, lbl_80278C00(r2)
    li r30, -0x4000
    lfs f1, lbl_80278C78(r2)
    stfs f0, 0x18(r1)
    stfs f1, 0x14(r1)
    stfs f0, 0x1c(r1)
    b lbl_8005299C
lbl_80052658:
    lfs f1, lbl_80278C00(r2)
    li r30, 0x4000
    lfs f0, lbl_80278C3C(r2)
    stfs f1, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    b lbl_8005299C
lbl_80052674:
    lfs f0, lbl_80278C00(r2)
    li r30, 0x4000
    lfs f1, lbl_80278C7C(r2)
    stfs f0, 0x18(r1)
    stfs f1, 0x14(r1)
    stfs f0, 0x1c(r1)
    b lbl_8005299C
lbl_80052690:
    cmpwi r27, 0x1
    beq lbl_8005270C
    bge lbl_800526A8
    cmpwi r27, 0x0
    bge lbl_800526B4
    b lbl_8005299C
lbl_800526A8:
    cmpwi r27, 0x3
    bge lbl_8005299C
    b lbl_80052764
lbl_800526B4:
    cmpwi r28, 0x1
    beq lbl_800526EC
    bge lbl_8005299C
    cmpwi r28, 0x0
    bge lbl_800526CC
    b lbl_8005299C
lbl_800526CC:
    lfs f2, lbl_80278C78(r2)
    li r30, -0x4000
    lfs f1, lbl_80278C00(r2)
    lfs f0, lbl_80278C3C(r2)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    b lbl_8005299C
lbl_800526EC:
    lfs f2, lbl_80278C78(r2)
    li r30, -0x4000
    lfs f1, lbl_80278C00(r2)
    lfs f0, lbl_80278C70(r2)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    b lbl_8005299C
lbl_8005270C:
    cmpwi r28, 0x1
    beq lbl_80052744
    bge lbl_8005299C
    cmpwi r28, 0x0
    bge lbl_80052724
    b lbl_8005299C
lbl_80052724:
    lfs f2, lbl_80278C80(r2)
    li r30, -0x4000
    lfs f1, lbl_80278C00(r2)
    lfs f0, lbl_80278C3C(r2)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    b lbl_8005299C
lbl_80052744:
    lfs f2, lbl_80278C84(r2)
    li r30, 0x4000
    lfs f1, lbl_80278C00(r2)
    lfs f0, lbl_80278C70(r2)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    b lbl_8005299C
lbl_80052764:
    cmpwi r28, 0x1
    beq lbl_8005279C
    bge lbl_8005299C
    cmpwi r28, 0x0
    bge lbl_8005277C
    b lbl_8005299C
lbl_8005277C:
    lfs f2, lbl_80278C7C(r2)
    li r30, 0x4000
    lfs f1, lbl_80278C00(r2)
    lfs f0, lbl_80278C3C(r2)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    b lbl_8005299C
lbl_8005279C:
    lfs f2, lbl_80278C7C(r2)
    li r30, 0x4000
    lfs f1, lbl_80278C00(r2)
    lfs f0, lbl_80278C70(r2)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    b lbl_8005299C
lbl_800527BC:
    cmpwi r26, 0x2
    beq lbl_80052818
    bge lbl_80052838
    cmpwi r26, 0x0
    beq lbl_800527DC
    bge lbl_800527F8
    b lbl_80052838
    b lbl_80052838
lbl_800527DC:
    lfs f1, lbl_80278C5C(r2)
    li r30, -0x4000
    lfs f0, lbl_80278C00(r2)
    stfs f1, 0x14(r1)
    stfs f0, 0x18(r1)
    stfs f1, 0x1c(r1)
    b lbl_8005299C
lbl_800527F8:
    lfs f2, lbl_80278C64(r2)
    li r30, 0x4000
    lfs f1, lbl_80278C00(r2)
    lfs f0, lbl_80278C5C(r2)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    b lbl_8005299C
lbl_80052818:
    lfs f2, lbl_80278C5C(r2)
    li r30, -0x4000
    lfs f1, lbl_80278C00(r2)
    lfs f0, lbl_80278C60(r2)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    b lbl_8005299C
lbl_80052838:
    lfs f2, lbl_80278C64(r2)
    li r30, 0x4000
    lfs f1, lbl_80278C00(r2)
    lfs f0, lbl_80278C60(r2)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    b lbl_8005299C
lbl_80052858:
    lwz r3, 0x4(r29)
    cmpwi r3, 0x3
    beq lbl_80052900
    bge lbl_80052880
    cmpwi r3, 0x1
    beq lbl_800528B4
    bge lbl_800528D8
    cmpwi r3, 0x0
    bge lbl_80052890
    b lbl_80052978
lbl_80052880:
    cmpwi r3, 0x5
    beq lbl_80052950
    bge lbl_80052978
    b lbl_80052928
lbl_80052890:
    lfs f0, lbl_80278C00(r2)
    li r30, -0x4000
    lfs f1, lbl_80278C3C(r2)
    li r4, 0x1
    stfs f0, 0x18(r1)
    stfs f1, 0x14(r1)
    stfs f0, 0x1c(r1)
    bl fn_800D0DC0
    b lbl_8005299C
lbl_800528B4:
    lfs f0, lbl_80278C00(r2)
    li r30, 0x4000
    lfs f1, lbl_80278C6C(r2)
    li r4, 0x1
    stfs f0, 0x18(r1)
    stfs f1, 0x14(r1)
    stfs f0, 0x1c(r1)
    bl fn_800D0DC0
    b lbl_8005299C
lbl_800528D8:
    lfs f2, lbl_80278C78(r2)
    li r30, -0x4000
    lfs f1, lbl_80278C00(r2)
    li r4, 0x0
    lfs f0, lbl_80278C70(r2)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl fn_800D0DC0
    b lbl_8005299C
lbl_80052900:
    lfs f2, lbl_80278C7C(r2)
    li r30, 0x4000
    lfs f1, lbl_80278C00(r2)
    li r4, 0x0
    lfs f0, lbl_80278C88(r2)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl fn_800D0DC0
    b lbl_8005299C
lbl_80052928:
    lfs f2, lbl_80278C78(r2)
    li r30, -0x4000
    lfs f1, lbl_80278C00(r2)
    li r4, 0x0
    lfs f0, lbl_80278C88(r2)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl fn_800D0DC0
    b lbl_8005299C
lbl_80052950:
    lfs f2, lbl_80278C7C(r2)
    li r30, 0x4000
    lfs f1, lbl_80278C00(r2)
    li r4, 0x0
    lfs f0, lbl_80278C70(r2)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl fn_800D0DC0
    b lbl_8005299C
lbl_80052978:
    lfs f0, lbl_80278C00(r2)
    li r30, -0x4000
    lfs f1, lbl_80278C3C(r2)
    li r4, 0x0
    stfs f0, 0x18(r1)
    stfs f1, 0x14(r1)
    stfs f0, 0x1c(r1)
    lwz r3, 0x4(r29)
    bl fn_800D0DC0
lbl_8005299C:
    lfs f0, 0x174(r29)
    addi r4, r1, 0x14
    stfs f0, 0x18(r1)
    lwz r3, 0x110(r29)
    bl fn_800655C4
    lwz r3, 0x110(r29)
    mr r4, r30
    bl fn_8006593C
    lwz r3, 0x110(r29)
    bl fn_800651D8
    lwz r3, 0x110(r29)
    bl fn_800654B4
    stw r3, 0x1b0(r29)
    mr r3, r29
    lwz r4, 0x1b0(r29)
    bl fn_80041FF8
    stw r3, 0x1ac(r29)
    addi r4, r29, 0x19c
    lwz r3, 0x110(r29)
    bl movement_set_chr
lbl_800529EC:
    lmw r25, 0x24(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

#else
/* RKO (02/10/26 17:57) — T5.48: C del port de code_8004cfac.c. Los personajes (chr_p, include/game/chr.h) van como u8* del
 * host; las listas de equipo son lbl_802261C8[4] (centinelas ChrNode) y GameCfg.chr[12] (+0x2220). */
#include "game/chr.h"
#include "game/game.h"
#include "game/slib.h"
#include "guest/ppcfp.h"
#include "guest/ppcint.h"

/* vectores locales gf32[3] (big-endian) pasados a callees void* que los leen como RAM de consola */
#pragma GCC diagnostic ignored "-Wscalar-storage-order"

#define CU32(c, o) (((gu32*)((u8*)(c) + (o)))->v)
#define CS32(c, o) (((gs32*)((u8*)(c) + (o)))->v)
#define CU16(c, o) (((gu16*)((u8*)(c) + (o)))->v)
#define CS16(c, o) (((gs16*)((u8*)(c) + (o)))->v)
#define CF32(c, o) (((gf32*)((u8*)(c) + (o)))->v)
#define CP(c, o) DP(u8, CU32(c, o))
extern gu32 lbl_802261C8[4];        /* cabezas de las 4 listas de equipo */
#define FOR_LIST(t, n) for (n = DP(ChrNode, DP(ChrNode, lbl_802261C8[t].v)->next); n != NULL; n = DP(ChrNode, n->next))

extern const gf32 lbl_80278C00;     /* 0.0 */
extern const gf32 lbl_80278C04;     /* -1.0 */
extern const gf32 lbl_80278C08;     /* 2.0 */
extern const gf64 lbl_80278C10;     /* 35.0 */

void fn_80017E9C(u8* c, s32 x);
void TskSendMsg(int msg);
s32 sound_queue_add(s32 id, s32 snd, s32 vol, s32 delay, s32 extra);
void movement_set_chr(void* m, void* v);
void fn_800655C4(void* m, void* v);
s32 fn_800654B4(void* m);
void fn_8006593C(void* m, s32 ang);
s16 fn_80041FF8(u8* c, s32 a);
f32 PSVECMag(const void* v);
f32 PSVECDistance(const void* a, const void* b);
f32 fn_8010CA24(u8* c, s32 k, void* out);

u8* fn_8004F550(u8* c);
s32 fn_8004F460(s32 x);

/* RKO (02/10/26 18:06) — T5.48: entradas de jugador de GameCfg (PlayerCfg, +0x14C + n·0x2BC) vistas como bytes: pl es su
 * dirección de consola (así las declara seq9.c). Campos: +0x0 flags (u16), +0x4 equipo/puerto (s16), +0x6 estado del
 * marcador (s16), +0x20 contador, +0x24 opción, +0xBC… personajes, +0x2B0 copia del puerto. */
#define CFG ((u8*)&lbl_802261D8)
#define PLAYER(n) (GADDR(&lbl_802261D8) + 0x14Cu + (u32)(n) * 0x2BCu)
extern u8 lbl_80222EB0[];           /* mandos (0x40 B cada uno; +0x28 botones pulsados) */
#define PADTRIG(n) (DP(gu32, GADDR(lbl_80222EB0) + ((u32)(n) << 6) + 0x28u)->v)

void* F_LoadMalloc(void* pool, u32 size);
void start_menu_debug(s32 a, s32 b);
void fn_800D0DC0(s32 slot, s32 x);
void fn_800D0E24(s32 slot, s32 x);
s32 fn_8005D2F4(s32 c);
s32 fn_8002DA78(void);
s32 fn_8002DB54(void);
s32 fn_8002DB2C(void);
s32 fn_8002D8A0(void);
s32 fn_8002DAB4(s32 x);
void fn_8002DDD8(s32 x);
void fn_8002D7A0(u8* pl, s32 x);
void fn_8002E03C(s32 port, s32 x);
void fn_80034320(void* save);
void fn_8005ACFC(u8* pl, s32 x);
void fn_8001B780(u8* pl);
void fn_8001BA68(u8* pl, s32 x);
void fn_8001D520(void);
void fn_80059280(s32 a, s32 b);
u32 get_options_unlocked(u32 m);

u8* fn_8004F570(u8* c);
void fn_8004DE14(u32 a, u32 b);
void fn_8004DAE8(u8* pl, s32 k);
void fn_8004DA18(s32 k);
void fn_8004DCBC(s32 k);
void fn_8004DD60(u8* pl, s32 k);
void fn_8004DEF0(u8* pl, s32 k);
void fn_8004E798(u8* pl);
void fn_8004E81C(u8* pl, s32 k);
void fn_8004E8F4(u8* pl);

/* RKO (02/10/26 18:06) — T5.48: reserva el bloque del menú de depuración (0x28 B) y engancha start_menu_debug en la
 * pausa (lbl_80222FB0 +0x8 función, +0x10 bloque) */
s32 fn_8004CFAC(void) {
    u8* p = (u8*)F_LoadMalloc(lbl_80222BA8, 0x28);

    CU32(&lbl_80222FB0, 0x10) = GADDR(p);
    CU32(&lbl_80222FB0, 0x8) = GFNU(start_menu_debug);
    CU32(p, 0x1C) = 0;
    return 0;
}

/* RKO (02/10/26 18:06) — T5.48: personaje b (+0x1C) entre los tres de la entrada a (+0xBC/+0xC0/+0xC4); 0 si no */
s32 fn_8004CFFC(u32 a, u32 b) {
    u8* pl = DP(u8, a);
    u32 c;

    if (pl == NULL) return 0;
    c = CU32(pl, 0xBC);
    if (CS32(DP(u8, c), 0x1C) == (s32)b) return (s32)c;
    c = CU32(pl, 0xC0);
    if (CS32(DP(u8, c), 0x1C) == (s32)b) return (s32)c;
    c = CU32(pl, 0xC4);
    if (CS32(DP(u8, c), 0x1C) == (s32)b) return (s32)c;
    return 0;
}

/* RKO (02/10/26 18:06) — T5.48: ¿es b uno de los tres personajes elegidos de la entrada (+0x98/+0x9C/+0xA0)? */
s32 fn_8004D05C(u8* pl, s32 b) {
    if (CS32(pl, 0x98) == b) return 1;
    if (CS32(pl, 0x9C) == b) return 1;
    return CS32(pl, 0xA0) == b;
}

/* RKO (02/10/26 18:06) — T5.48: retira (flag 0x20000000) a los personajes 2º y 3º de la entrada a y a sus acompañantes,
 * avisando a fn_800D0DC0 con b */
void fn_8004D098(u32 a, u32 b) {
    s32 k;

    for (k = 1; k < 3; k++) {
        u8* c = DP(u8, CU32(DP(u8, a), 0xBC + k * 4));

        if (c == NULL) continue;
        fn_800D0DC0(CS32(c, 0x4), (s32)b);
        CU32(c, 0x0) |= 0x20000000u;
        c = fn_8004F570(c);
        if (c == NULL) continue;
        fn_800D0DC0(CS32(c, 0x4), (s32)b);
        CU32(c, 0x0) |= 0x20000000u;
    }
}

/* RKO (02/10/26 18:06) — T5.48: rellena las dos entradas de jugador con sus personajes de GameCfg.chr (equipo t: huecos
 * t, t+2, t+4): personaje, índice, +0x20, fn_8005D2F4, las dos tablas s16 por la posición +0x9F8 (que pasa a ser k); el
 * primero activo (flag 0x20000000 fuera) y el resto en reserva, igual que sus acompañantes. +0x34 = el primero. */
void fn_8004D13C(void) {
    s32 t, k;

    for (t = 0; t < 2; t++) {
        u8* pl = DP(u8, PLAYER(t));
        gs16 buf[8];             /* la pila del original: B en +0x8 (buf[0..2]), A en +0x10 (buf[4..6]) */

        CS32(pl, 0x94) = 0;
        buf[3].v = 0;
        buf[7].v = 0;
        buf[4].v = CS16(pl, 0x42);
        buf[5].v = CS16(pl, 0x44);
        buf[6].v = CS16(pl, 0x46);
        buf[0].v = CS16(pl, 0x48);
        buf[1].v = CS16(pl, 0x4A);
        buf[2].v = CS16(pl, 0x4C);
        for (k = 0; k < 3; k++) {
            u8* c = DP(u8, lbl_802261D8.chr[t + 2 * k]);
            u32 idx;

            if (c == NULL) {
                CS32(pl, 0x94) += 1;
                continue;
            }
            CU32(pl, 0xBC + k * 4) = GADDR(c);
            CS32(pl, 0x98 + k * 4) = CS32(c, 0x1C);
            CS32(pl, 0xA4 + k * 4) = CS32(c, 0x20);
            CS32(pl, 0xB0 + k * 4) = fn_8005D2F4(CS32(c, 0x1C));
            idx = CU32(c, 0x9F8);
            CS16(pl, 0x42 + k * 2) = buf[(4 + idx) & 7].v;
            idx = CU32(c, 0x9F8);
            CS16(pl, 0x48 + k * 2) = buf[idx & 7].v;
            CS32(c, 0x9F8) = k;
            if (k == 0) {
                fn_800D0E24(CS32(c, 0x4), 1);
                CU32(c, 0x0) &= ~0x20000000u;
            } else {
                fn_800D0E24(CS32(c, 0x4), 0);
                CU32(c, 0x0) |= 0x20000000u;
            }
            c = fn_8004F570(c);
            if (c == NULL) continue;
            if (k == 0) {
                fn_800D0DC0(CS32(c, 0x4), 1);
                CU32(c, 0x0) &= ~0x20000000u;
            } else {
                fn_800D0DC0(CS32(c, 0x4), 0);
                CU32(c, 0x0) |= 0x20000000u;
            }
        }
        CU32(pl, 0x34) = CU32(pl, 0xBC);
    }
}

/* la entrada del otro equipo (puerto +0x4 ^ 1) */
#define OTHER(pl) PLAYER(CS16(pl, 0x4) ^ 1)

/* RKO (02/10/26 18:06) — T5.48: marcador por frame de la entrada a (estado +0x6): 0 = esperando el botón de entrar
 * (según el modo +0x14 de GameCfg; tabla jumptable_80208D08), 1-2 = contando, 3 = elegir continuar (+0x24) con los
 * mandos, 4 = cuenta atrás hasta fn_8004DAE8. b no se usa. */
void fn_8004D2E8(u32 a, u32 b) {
    u8* pl = DP(u8, a);
    s32 port = CS16(pl, 0x4);
    u32 f;
    u32 bt;
    s32 n;

    (void)b;
    if (!(CU16(pl, 0x0) & 1)) return;
    f = lbl_802261D8.flags;
    if (f & 0x40) return;
    switch (CS16(pl, 0x6)) {
    case 0:
        CS32(pl, 0x20) += 1;
        if ((CU16(pl, 0x0) & 0x10) && lbl_802261D8.unk10 == 0) CU16(pl, 0x0) = CU16(pl, 0x0) & ~0x10;
        if (CS16(pl, 0x4) >= 2) return;
        if (fn_8002DA78() == 1) return;
        if (lbl_80222FB0.value != 0) return;
        f = lbl_802261D8.flags;
        if (f & 1) return;
        if (lbl_802261D8.flags8 & 0x20000000u) return;
        if (lbl_802261D8.unk10 == 0) {
            if (f & 0x6000) {
                if (port == 0) {
                    if (!(f & 0x2000)) return;
                } else if (port == 1) {
                    if (!(f & 0x4000)) return;
                }
                lbl_802261D8.flags &= ~0x6000u;
            } else if (!(PADTRIG(port) & 0x1100)) {
                return;
            }
            fn_80034320(lbl_802231E8);
        } else if (!(PADTRIG(port) & 0x1000)) {
            return;
        }
        switch ((u32)lbl_802261D8.battleMode) {
        case 2: case 4: /* +0x198 */
            if (lbl_802261D8.flags8 & 0x20) return;
            if (fn_8002DB54() != 0) return;
            if (fn_8002DB2C() != 0) return;
            fn_8004DE14(a, 0);
            return;
        case 18: case 28: /* +0x1F0 / +0x1CC */
            if (port != 0) return;
            if (lbl_802261D8.unk10 != 0) return;
            fn_8004DE14(a, 0);
            return;
        case 3: case 5: case 23: case 24: case 25: /* +0x2B0 / +0x214 */
            if (lbl_802261D8.unk10 != 0) return;
            CS32(CFG, 0xA0) = 0;
            fn_8004DE14(a, 0);
            fn_8004DE14(OTHER(pl), 1);
            return;
        case 12: /* +0x338 */
            CS32(CFG, 0xA0) = 0;
            fn_8004DE14(a, 0);
            fn_8004DE14(OTHER(pl), 1);
            return;
        case 13: case 19: /* +0x36C / +0x254 */
            if (lbl_802261D8.unk10 != 0) return;
            CS32(CFG, 0xA0) = 0;
            fn_8004DE14(a, 0);
            return;
        case 6: case 7: case 8: case 9: case 21: case 26: case 27: /* +0x278 / +0x294 / +0x2F0 / +0x390 */
            if (lbl_802261D8.unk10 != 0) return;
            fn_8004DE14(a, 0);
            return;
        case 10: case 11: /* +0x30C */
            if (get_options_unlocked(1) == 0) return;
            if (lbl_802261D8.unk10 != 0) return;
            fn_8004DE14(a, 0);
            return;
        case 20: /* +0x3AC */
            if (lbl_802261D8.unk10 != 0) return;
            CS32(CFG, 0xA0) = 0;
            CS32(lbl_802231E8, 0x24) = 0;
            fn_8005ACFC(pl, 0);
            fn_8002E03C(0, 0);
            return;
        case 22: /* +0x3E8 */
            if (lbl_802261D8.unk10 != 0) return;
            fn_8004DE14(a, 0);
            CS32(lbl_802231E8, 0x24) = 0;
            return;
        default: /* 0, 1, 14-17 y > 0x1C */
            return;
        }
    case 1:
        if (f & 2) {
            CS32(pl, 0x20) += 1;
            return;
        }
        CS16(pl, 0x6) = 2;
        /* sigue en 2 */
    case 2:
        if (lbl_802261D8.unk10 == 3) CS32(pl, 0x1C) += 1;
        CS32(pl, 0x20) += 1;
        return;
    case 3:
        switch (lbl_802261D8.battleMode) {
        case 2: case 3: case 4: case 9: case 0x12: case 0x1B: case 0x1C:
            if (fn_8002DB2C() != 0) fn_8004DAE8(pl, 1);
            break;
        default:
            fn_8004DAE8(pl, 1);
            break;
        }
        n = CS32(pl, 0x20);
        if (n < 0) return;
        if (lbl_80222FB0.value != 0) return;
        if (lbl_802261D8.flags & 1) return;
        bt = PADTRIG(port);
        if (lbl_802261D8.battleMode == 3) bt |= PADTRIG(port ^ 1);
        if (n >= 0x244) {
            CS32(pl, 0x20) -= 1;
            return;
        }
        if (bt & 0x80002) {
            CS32(pl, 0x24) = (s32)((u32)CS32(pl, 0x24) + 1u) <= 1;
            sound_queue_add(0x300, 1, 0x7F00, 0, 0);
        } else if (bt & 0x40001) {
            CU32(pl, 0x24) = ((u32)CS32(pl, 0x24) - 1u) >> 31;
            sound_queue_add(0x300, 1, 0x7F00, 0, 0);
        }
        if (!(bt & 0x1100)) return;
        sound_queue_add(0x300, 1, 0x7F00, 0, 0);
        if (CS32(pl, 0x24) == 1) {
            if (lbl_802261D8.battleMode == 3) fn_8004DCBC(0);
            else fn_8004DD60(pl, 0);
            lbl_802261D8.flags |= 1;
        } else if (lbl_802261D8.battleMode == 3) {
            fn_8004DA18(1);
        } else {
            fn_8004DAE8(pl, 1);
        }
        return;
    case 4:
        CS32(pl, 0x20) -= 1;
        if (CS32(pl, 0x20) == 0) fn_8004DAE8(pl, 0);
        return;
    default:
        return;
    }
}

/* RKO (02/10/26 18:06) — T5.48: textos del marcador de la entrada (fn_8004DEF0): forzados (1) con el flag 1 de GameCfg,
 * si el estado no es 3 y fn_8002DA78() == 1, o con fn_8002DB54/fn_8002DB2C */
void fn_8004D96C(u8* pl, s32 x) {
    (void)x;
    if (!(CU16(pl, 0x0) & 1)) return;
    if (!(lbl_802261D8.flags & 1)) {
        if (CS16(pl, 0x6) == 3 || fn_8002DA78() != 1) {
            if (fn_8002DB54() == 0 && fn_8002DB2C() == 0) {
                fn_8004DEF0(pl, 0);
                return;
            }
        }
    }
    fn_8004DEF0(pl, 1);
}

/* RKO (02/10/26 18:06) — T5.48: devuelve las dos entradas al estado 0 (para en la primera que ya lo esté); con k, marca
 * 0x10 y, si fn_8002D8A0() == 0, fn_8002DDD8(1) */
void fn_8004DA18(s32 k) {
    s32 t;

    for (t = 0; t < 2; t++) {
        u8* pl = DP(u8, PLAYER(t));

        if (CS16(pl, 0x6) == 0) return;
        fn_8001B780(pl);
        fn_8001BA68(pl, k);
        CU16(pl, 0x0) = CU16(pl, 0x0) & 1;
        CS16(pl, 0x6) = 0;
        CS32(pl, 0x20) = 0;
        if (k != 0) CU16(pl, 0x0) = CU16(pl, 0x0) | 0x10;
    }
    if (k == 0) return;
    if (fn_8002D8A0() != 0) return;
    fn_8002DDD8(1);
}

/* RKO (02/10/26 18:06) — T5.48: lo mismo para una sola entrada */
void fn_8004DAE8(u8* pl, s32 k) {
    if (CS16(pl, 0x6) == 0) return;
    fn_8001B780(pl);
    fn_8001BA68(pl, k);
    CU16(pl, 0x0) = CU16(pl, 0x0) & 1;
    CS16(pl, 0x6) = 0;
    CS32(pl, 0x20) = 0;
    if (k == 0) return;
    CU16(pl, 0x0) = CU16(pl, 0x0) | 0x10;
    if (fn_8002D8A0() != 0) return;
    fn_8002DDD8(1);
}

/* RKO (02/10/26 18:06) — T5.48: fin del combate para la entrada a según el modo (+0x14; jumptable_80208D7C) y b */
void fn_8004DB7C(u32 a, u32 b) {
    u8* pl = DP(u8, a);
    s32 k = (s32)b;

    if (CS16(pl, 0x6) == 3 || CS16(pl, 0x6) == 0) return;
    switch ((u32)lbl_802261D8.battleMode) {
    case 2: case 4: case 9: case 18: case 27: case 28: /* +0x60 */
        if (k == 1) {
            fn_8004DAE8(pl, 1);
        } else if (k == 0) {
            CS16(pl, 0x6) = 3;
            CS32(pl, 0x20) = -1;
            if (fn_8002DAB4(0) != 0) {
                CS32(pl, 0x20) = 0x258;
                CS32(pl, 0x24) = 1;
            }
        }
        return;
    case 3: /* +0xBC */
        if (k == 1) {
            fn_8004DAE8(pl, 1);
        } else if (k == 0) {
            CS16(pl, 0x6) = 3;
            CS32(pl, 0x20) = -1;
        }
        return;
    case 8: case 21: case 22: case 23: case 24: case 25: case 26: /* +0xF8 */
        CS16(pl, 0x6) = 2;
        CU16(pl, 0x0) = CU16(pl, 0x0) | 0x10;
        CS32(pl, 0x20) = 0;
        fn_8002DDD8(1);
        return;
    case 20: /* +0x120 */
        fn_8004DAE8(pl, 0);
        return;
    default:
        return;
    }
}

/* RKO (02/10/26 18:06) — T5.48: pasa las dos entradas al estado 2 (salvo con el flag 2 de GameCfg), conservando +0x84
 * a través de fn_8004E798; para en la primera que ya esté en 2. Luego fn_8002E03C con el puerto de la segunda. */
void fn_8004DCBC(s32 k) {
    s32 t;
    u8* pl = NULL;

    (void)k;
    for (t = 0; t < 2; t++) {
        u32 save;

        pl = DP(u8, PLAYER(t));
        if (CS16(pl, 0x6) == 2) return;
        fn_8001D520();
        fn_8001B780(pl);
        if (!(lbl_802261D8.flags & 2)) CS16(pl, 0x6) = 2;
        save = CU32(pl, 0x84);
        fn_8004E798(pl);
        CU32(pl, 0x84) = save;
    }
    fn_8002E03C(CS16(pl, 0x4), 0);
}

/* RKO (02/10/26 18:06) — T5.48: lo mismo para una entrada; si fn_8002DAB4(1) < 2, fn_80059280(-20, 1) (vacía) */
void fn_8004DD60(u8* pl, s32 k) {
    u32 save;

    (void)k;
    if (CS16(pl, 0x6) == 2) return;
    fn_8001D520();
    fn_8001B780(pl);
    if (!(lbl_802261D8.flags & 2)) CS16(pl, 0x6) = 2;
    save = CU32(pl, 0x84);
    fn_8004E798(pl);
    CU32(pl, 0x84) = save;
    fn_8002E03C(CS16(pl, 0x4), 0);
    if (fn_8002DAB4(1) < 2) fn_80059280(-20, 1);
}

/* RKO (02/10/26 18:06) — T5.48: la entrada a entra en juego: flag 2 (fuera 0xC0), +0x2B0 = puerto, fn_8002D7A0 si
 * GameCfg+0x10 == 0, flag 8 con GameCfg+0x84, estado 1 (2 sin el flag 2 de GameCfg), reinicio (fn_8004E81C) */
void fn_8004DE14(u32 a, u32 b) {
    u8* pl = DP(u8, a);

    if (CS16(pl, 0x6) == 2) return;
    fn_8001D520();
    CU16(pl, 0x0) = CU16(pl, 0x0) | 2;
    CU16(pl, 0x0) = CU16(pl, 0x0) & ~0xC0;
    CS32(pl, 0x2B0) = CS16(pl, 0x4);
    if (lbl_802261D8.unk10 == 0) fn_8002D7A0(pl, 0);
    if (CS32(CFG, 0x84) != 0) CU16(pl, 0x0) = CU16(pl, 0x0) | 8;
    CS16(pl, 0x6) = 1;
    if (!(lbl_802261D8.flags & 2)) CS16(pl, 0x6) = 2;
    fn_8004E81C(pl, (s32)b);
    fn_8002E03C(CS16(pl, 0x4), 0);
}

/* RKO (02/10/26 18:06) — T5.48: vacía (blr) */
void fn_8004E31C(void) {
}

/* RKO (02/10/26 18:06) — T5.48: reinicio de la ronda de la entrada (+0x10 sube hasta 0x7FFF; +0x2C sube salvo en las
 * x9) */
void fn_8004E798(u8* pl) {
    s32 o;
    u32 v;

    CS32(pl, 0x20) = 0;
    for (o = 0x50; o <= 0x6C; o += 4) CS32(pl, o) = 0;
    CS32(pl, 0x70) += 1;
    CS32(pl, 0x84) = 0;
    CS32(pl, 0x88) = 0;
    CS32(pl, 0x18) = 0;
    if (CS16(pl, 0x10) < 0x7FFF) CS16(pl, 0x10) = CS16(pl, 0x10) + 1;
    v = CU32(pl, 0x2C);
    if (v % 10u == 9) return;
    CU32(pl, 0x2C) = v + 1;
}

/* RKO (02/10/26 18:06) — T5.48: reinicio completo de la entrada; después fn_8005ACFC(pl, k) */
void fn_8004E81C(u8* pl, s32 k) {
    s32 o;

    CS32(pl, 0x1C) = 0;
    CS32(pl, 0x20) = 0;
    CS16(pl, 0x10) = 1;
    CS32(pl, 0x30) = 0;
    CS32(pl, 0x2C) = 0;
    CS32(pl, 0x34) = 0;
    CS32(pl, 0x18) = 0;
    CS32(pl, 0x2B8) = 0;
    CS16(pl, 0x40) = 0;
    for (o = 0x3A; o <= 0x3E; o += 2) CS16(pl, o) = 0;
    for (o = 0x42; o <= 0x4C; o += 2) CS16(pl, o) = 0;
    for (o = 0x50; o <= 0x88; o += 4) CS32(pl, o) = 0;
    fn_8005ACFC(pl, k);
}

/* RKO (02/10/26 18:06) — T5.48: fin de una partida de la entrada (+0x30 = +0x2C) */
void fn_8004E8CC(u8* pl) {
    CS32(pl, 0x58) = 0;
    CS32(pl, 0x68) += 1;
    CS32(pl, 0x88) = 0;
    CS32(pl, 0x30) = CS32(pl, 0x2C);
}

/* RKO (02/10/26 18:06) — T5.48: vacía (blr) */
void fn_8004E8F0(void) {
}

/* RKO (02/10/26 18:06) — T5.48: elección inicial de la entrada: cursor 8 (puerto 0) o 4, y los tres personajes
 * elegidos = cursor, +1, +2 (mod 42) */
void fn_8004E8F4(u8* pl) {
    s32 cur = CS16(pl, 0x4) == 0 ? 8 : 4;
    s32 o;

    CS16(pl, 0xA) = (s16)cur;
    CS16(pl, 0xC) = 0;
    CS32(pl, 0x14) = 0;
    CS16(pl, 0xE) = 0;
    CS32(pl, 0x94) = 0;
    CS32(pl, 0x90) = 0;
    CS32(pl, 0x98) = cur % 42;
    CS32(pl, 0x9C) = (cur + 1) % 42;
    CS32(pl, 0xA0) = (cur + 2) % 42;
    CS32(pl, 0xA4) = 0;
    CS32(pl, 0xA8) = 0;
    CS32(pl, 0xAC) = 0;
    for (o = 0x3A; o <= 0x3E; o += 2) CS16(pl, o) = 0;
    for (o = 0x42; o <= 0x4C; o += 2) CS16(pl, o) = 0;
    CS32(pl, 0x1C) = 0;
    CS32(pl, 0x20) = 0;
    CS32(pl, 0x84) = 0;
    CU32(pl, 0x28) &= 0xF;
}

/* RKO (02/10/26 18:06) — T5.48: alta de la entrada a con el puerto b (activa si b es 0-3); c no se usa */
void fn_8004E9F0(u32 a, u32 b, s32 c) {
    u8* pl = DP(u8, a);
    s32 o;

    (void)c;
    CU16(pl, 0x0) = 0;
    if ((s32)b == 0) CU16(pl, 0x0) = CU16(pl, 0x0) | 1;
    if ((s32)b == 1) CU16(pl, 0x0) = CU16(pl, 0x0) | 1;
    if ((s32)b == 2) CU16(pl, 0x0) = CU16(pl, 0x0) | 1;
    if ((s32)b == 3) CU16(pl, 0x0) = CU16(pl, 0x0) | 1;
    CS16(pl, 0x4) = (s16)b;
    CU32(pl, 0x2B0) = b;
    CS16(pl, 0x6) = 0;
    CS16(pl, 0x8) = 0;
    fn_8004E8F4(pl);
    CS32(pl, 0x1C) = 0;
    CS32(pl, 0x20) = 0;
    CS32(pl, 0x28) = 0;
    CS16(pl, 0x10) = 0;
    CS32(pl, 0x2C) = 0;
    CS32(pl, 0x30) = 0;
    CS32(pl, 0x34) = 0;
    CS32(pl, 0x18) = 0;
    CS16(pl, 0x38) = 0x4B;
    CS16(pl, 0x40) = 0;
    CS32(pl, 0x2B8) = 0;
    for (o = 0x50; o <= 0x88; o += 4) CS32(pl, o) = 0;
}

/* RKO (02/10/26 17:57) — T5.48: retira el personaje: quita el flag de vivo (bit 31), marca +0x150 |= 4, avisa
 * (fn_80017E9C), limpia el 0x2000 de su dueño y, si es el personaje 8, manda el mensaje 0x8000 con su hueco. */
void fn_8004F03C(u8* c) {
    u8* own;

    CU32(c, 0x0) &= 0x7FFFFFFFu;
    CU32(c, 0x150) |= 4;
    fn_80017E9C(c, 0);
    own = fn_8004F550(c);
    CU32(own, 0x0) &= ~0x2000u;
    if (CS32(c, 0x1C) == 8) {
        CS32(&lbl_8022342C, 0x60) = 1;
        CS32(&lbl_8022342C, 0x64) = CS32(c, 0x4);
        CS32(&lbl_8022342C, 0x68) = 0x30;
        TskSendMsg(0x8000);
    }
}

/* RKO (02/10/26 17:57) — T5.48: ¿hay un rival vivo (+0x128 bit 31, +0x2BC > 0) a distancia ≤ r en el plano XZ (de
 * la matriz del hueco -1 de cada modelo, +0x3C → +0xA8)? Si no, mira fn_8010CA24(c, 2): -1 = no; si no, ≤ 2·r. */
s32 fn_8004F0D0(u8* c, f32 r) {
    gf32 v[3], w[3], tmp[1];
    u8* m;
    s32 t;
    ChrNode* n;
    f32 d;

    m = CP(CP(CP(c, 0x110), 0x3C), 0xA8);
    v[0].v = CF32(m, 0x50);
    v[1].v = CF32(m, 0x60);
    v[2].v = CF32(m, 0x70);
    v[1].v = lbl_80278C00.v;
    for (t = 0; t < 4; t++) {
        if (CU32(c, 0x970) == lbl_802261C8[t].v) continue;
        FOR_LIST(t, n) {
            u8* o = DP(u8, n->chr);

            if (!(CU32(o, 0x128) & 0x80000000u)) continue;
            if (CS32(o, 0x2BC) <= 0) continue;
            m = CP(CP(CP(o, 0x110), 0x3C), 0xA8);
            w[0].v = CF32(m, 0x50);
            w[1].v = CF32(m, 0x60);
            w[2].v = CF32(m, 0x70);
            w[1].v = lbl_80278C00.v;
            if (PSVECDistance(v, w) <= r) return 1;
        }
    }
    d = fn_8010CA24(c, 2, tmp);
    if (lbl_80278C04.v == d) return 0;
    return d <= PPC_FMULS(lbl_80278C08.v, r);
}

/* RKO (02/10/26 17:57) — T5.48: personaje (+0x1C) de otro chr_p (x = dirección de consola) vivo, no 0x20000000, en
 * combate (+0x868 == 0), con +0x128 de los bits altos y con (+0x138 & 2 y +0x148 & 0x08000000) o +0x148 & 8; 0 si
 * no hay. RKO (02/10/26 18:40) — T5.48: fn_8004F2D8 (desenrollada de 2 en 2) no mira +0x148 & 0x08000000: le basta
 * +0x138 & 2 (strict = 0). */
static s32 chr_find_active(s32 x, int strict) {
    s32 t;
    ChrNode* n;

    for (t = 0; t < 4; t++) {
        FOR_LIST(t, n) {
            u8* o = DP(u8, n->chr);
            u32 f;

            if (n->chr == (u32)x) continue;
            f = CU32(o, 0x0);
            if (!(f & 1)) continue;
            if (f & 0x20000000u) continue;
            if (CS32(o, 0x868) != 0) continue;
            if (!(CU32(o, 0x128) & 0xC0000000u)) continue;
            if ((CU32(o, 0x138) & 2) && (!strict || (CU32(o, 0x148) & 0x08000000u))) return CS32(o, 0x1C);
            if (CU32(o, 0x148) & 8) return CS32(o, 0x1C);
        }
    }
    return 0;
}

s32 fn_8004F234(s32 x) {
    return chr_find_active(x, 1);
}

s32 fn_8004F2D8(s32 x) {
    return chr_find_active(x, 0);
}

/* RKO (02/10/26 17:57) — T5.48: ¿está activo el «modo especial» (fn_8004F460) para c? Con c, además +0x86C en 1..29. */
s32 fn_8004F3F0(u8* c) {
    if (c == NULL) return fn_8004F460(0) != 0;
    if (fn_8004F460((s32)GADDR(c)) == 0) return 0;
    if (CS32(c, 0x86C) <= 0) return 0;
    if (CS32(c, 0x86C) > 0x1D) return 0;
    return 1;
}

/* RKO (02/10/26 17:57) — T5.48: personaje (+0x1C) de otro chr_p con el flag 0x8000 de +0x148, en las 4 listas; 0 si no */
s32 fn_8004F460(s32 x) {
    s32 t;
    ChrNode* n;

    for (t = 0; t < 4; t++) {
        FOR_LIST(t, n) {
            u8* o = DP(u8, n->chr);

            if (n->chr == (u32)x) continue;
            if (CU32(o, 0x148) & 0x8000) return CS32(o, 0x1C);
        }
    }
    return 0;
}

/* RKO (02/10/26 17:57) — T5.48: dueño (acompañante anterior del nodo +0x974) y siguiente acompañante; NULL si no hay */
u8* fn_8004F550(u8* c) {
    ChrNode* p = DP(ChrNode, DP(ChrNode, CU32(c, 0x974))->prevPartner);

    if (p == NULL) return NULL;
    return DP(u8, p->chr);
}

u8* fn_8004F570(u8* c) {
    ChrNode* p = DP(ChrNode, DP(ChrNode, CU32(c, 0x974))->nextPartner);

    if (p == NULL) return NULL;
    return DP(u8, p->chr);
}

/* RKO (02/10/26 17:57) — T5.48: sonido x del primer personaje de GameCfg.chr[] que sea chr (+0x1C): los 0x0B00 llevan
 * su variante (+0x844 - 0xB) en el byte 1 (canal 0x300); el resto, tal cual por el canal 0x30A */
void play_hiki_or_hiki2_sound(u32 x, s32 chr) {
    s32 k;

    for (k = 0; k < 12; k++) {
        u8* c = DP(u8, lbl_802261D8.chr[k]);

        if (c == NULL) continue;
        if (CS32(c, 0x1C) != chr) continue;
        if ((x & 0xF00) == 0xB00) {
            sound_queue_add(0x300, (s32)(x + ((u32)(CS32(c, 0x844) - 0xB) << 8)), 0x7F00, 0, 0);
        } else {
            sound_queue_add(0x30A, (s32)x, 0x7F00, 0, 0);
        }
        return;
    }
}

/* RKO (02/10/26 17:57) — T5.48: coloca a a en la posición de b y le pasa su orientación (+0x1B0 de b, corregido con
 * la diferencia +0x1B0 - +0x1AC de a); después recalcula +0x1B0/+0x1AC de a desde su modelo */
void fn_8004F64C(u8* a, u8* b) {
    gf32 v[3];
    s32 ang;

    movement_set_chr(CP(b, 0x110), v);
    fn_800655C4(CP(a, 0x110), v);
    ang = fn_80041FF8(b, CS32(b, 0x1B0));
    fn_8006593C(CP(a, 0x110), (s32)((u32)ang - ((u32)CS32(a, 0x1B0) - (u32)CS32(a, 0x1AC))));
    movement_set_chr(CP(a, 0x110), a + 0x19C);
    CS32(a, 0x1B0) = fn_800654B4(CP(a, 0x110));
    CS32(a, 0x1AC) = fn_80041FF8(a, CS32(a, 0x1B0));
}

/* RKO (02/10/26 17:57) — T5.48: primer personaje 6 de la lista de equipo de c; NULL si no hay */
u8* fn_8004F6EC(u8* c) {
    ChrNode* n;

    for (n = DP(ChrNode, DP(ChrNode, CU32(c, 0x970))->next); n != NULL; n = DP(ChrNode, n->next)) {
        u8* o = DP(u8, n->chr);

        if (CS32(o, 0x1C) == 6) return o;
    }
    return NULL;
}

/* RKO (02/10/26 17:57) — T5.48: con GameCfg+0x34 == 3, primer personaje 3 de otro equipo cuyo +0x40 sea un personaje
 * 6, vivo (+0x128 bit 31), con +0x138 & 2, +0x2BC != 0 y la animación 0x1B2 (+0x114 → +0x20); NULL si no */
u8* fn_8004F71C(u8* c) {
    u32 team = CU32(c, 0x970);
    s32 t;
    ChrNode* n;

    if (lbl_802261D8.unk34 != 3) return NULL;
    for (t = 0; t < 4; t++) {
        if (team == lbl_802261C8[t].v) continue;
        FOR_LIST(t, n) {
            u8* o = DP(u8, n->chr);
            u8* p;

            if (CS32(o, 0x1C) != 3) continue;
            p = CP(o, 0x40);
            if (p == NULL) continue;
            if (CS32(p, 0x1C) != 6) continue;
            if (!(CU32(o, 0x128) & 0x80000000u)) continue;
            if (!(CU32(o, 0x138) & 2)) continue;
            if (CS32(o, 0x2BC) == 0) continue;
            p = CP(o, 0x114);
            if (p == NULL) continue;
            if (CS32(p, 0x20) == 0x1B2) return o;
        }
    }
    return NULL;
}

/* distancia entre los modelos de a y b, con las alturas +0x174 de cada uno en vez de la Y del modelo */
static f32 chr_dist174(u8* a, u8* b) {
    gf32 u[3], w[3];
    f32 ay, by, ux, uz;

    movement_set_chr(CP(a, 0x110), u);
    movement_set_chr(CP(b, 0x110), w);
    ay = CF32(a, 0x174);
    ux = u[0].v;
    u[1].v = ay;
    by = CF32(b, 0x174);
    uz = u[2].v;
    w[1].v = by;
    u[0].v = ux - w[0].v;
    u[1].v = ay - by;
    u[2].v = uz - w[2].v;
    return PSVECMag(u);
}

/* RKO (02/10/26 17:57) — T5.48: ¿está el dueño de c (fn_8004F550) más cerca del rival (+0x40) que c? (1 sin dueño o
 * si c no está más cerca del rival que de su dueño) */
s32 fn_8004F7E0(u8* c) {
    u8* own;
    f32 d1, d2, d3;

    if (DP(ChrNode, CU32(c, 0x974))->prevPartner == 0) return 1;
    own = DP(u8, DP(ChrNode, DP(ChrNode, CU32(c, 0x974))->prevPartner)->chr);
    d1 = chr_dist174(c, own);
    d2 = chr_dist174(c, CP(c, 0x40));
    if (!(d1 >= d2)) return 0;
    d3 = chr_dist174(own, CP(c, 0x40));
    return !(d3 < d2);
}

/* RKO (02/10/26 17:57) — T5.48: cuervo (personaje 0xF acompañante): con su dueño quieto, si se aleja más de 35 y
 * +0x23C == 1 pasa a la acción 0xAF (+0x248) con el flag 0x800; si está a menos de 35, +0x14C |= 0x1000 */
void karasu_logic(u8* c) {
    u8* own;
    ChrNode* p;
    gf32 a[3], b[3], d[3];
    f32 mag;

    if (CS32(c, 0x1C) != 0xF) return;
    if (!(CU32(c, 0x0) & 0x01000000u)) return;
    if (CS32(c, 0x868) != 0) return;
    if (lbl_80222FB0.value != 0) return;
    CU32(c, 0x854) &= ~0x200u;
    if (CU32(c, 0x128) & 0xC0100000u) return;
    if (CU32(c, 0x148) & 0x00C00000u) return;
    if (CU32(c, 0x130) & 1) return;
    if (CU32(c, 0x0) & 0x02001800u) return;
    p = DP(ChrNode, DP(ChrNode, CU32(c, 0x974))->prevPartner);
    if (p == NULL) return;
    own = DP(u8, p->chr);
    if (CU32(own, 0x130) & 1) return;
    if (CU32(own, 0x148) & 0x00800000u) return;
    if (CU32(own, 0x128) & 0x00108000u) return;
    movement_set_chr(CP(c, 0x110), a);
    movement_set_chr(CP(own, 0x110), b);
    d[1].v = a[1].v - b[1].v;
    d[0].v = a[0].v - b[0].v;
    d[2].v = a[2].v - b[2].v;
    d[1].v = a[1].v;
    mag = PSVECMag(d);
    if (!((f64)mag <= lbl_80278C10.v) && CS32(c, 0x23C) == 1) { /* ble: NaN entra */
        CS32(c, 0x248) = 0xAF;
        CU32(c, 0x0) |= 0x800;
    }
    if (!((f64)mag >= lbl_80278C10.v)) CU32(c, 0x14C) |= 0x1000; /* bge: NaN entra */
}

extern const gf64 lbl_80278C18;     /* 30.0 */
extern const gf32 lbl_80278C20;     /* 30.0f */
extern const gf32 lbl_80278C24;     /* 0.05f */
extern GPTR(f32) lbl_8027703C;      /* tabla de senos (0x4000 por vuelta) */
void PSVECNormalize(const void* s, void* d);
void PSQUATScale(const void* q, void* r, f32 scale);
void fn_80017664(u8* c, s32 x, s32 y);
s32 fn_80053070(s32 a);
u32 fn_80053680(void* c, s32 team, s32 x);
void* fn_80053484(s32 a, s32 b);
u32 fn_800533A8(u8* c, s32 x);
s32 fn_80052EA4(void* c, u32 foe);
void fn_800502F4(u8* c, s32 x, s32 y);

/* RKO (02/10/26 18:10) — T5.48: acompañante que sigue a su dueño: con los dos quietos, si se separan más de 30 en XZ
 * (o la distancia es NaN) se acerca un 5 % hacia el punto a 30 del dueño en esa dirección (+0x854 |= 0x200). El
 * original pasa el vector de 3 floats a PSQUATScale, que escribe 4: el 4º pisa la X del dueño (buf[3]). */
void fn_8004FB10(u8* c) {
    u8* own;
    ChrNode* p;
    gf32 buf[9];                 /* la pila del original: d en +0x8 (buf[0..2]), dueño en +0x14, c en +0x20 */
    gf32* d = &buf[0];
    gf32* b = &buf[3];
    gf32* a = &buf[6];
    f32 ay, sx, sz, k;

    if (CS32(c, 0x868) != 0) return;
    if (lbl_80222FB0.value != 0) return;
    CU32(c, 0x854) &= ~0x200u;
    if (CU32(c, 0x128) & 0xC0100000u) return;
    if (CU32(c, 0x148) & 0x00C00000u) return;
    if (CU32(c, 0x130) & 1) return;
    p = DP(ChrNode, DP(ChrNode, CU32(c, 0x974))->prevPartner);
    if (p == NULL) return;
    own = DP(u8, p->chr);
    if (CU32(own, 0x130) & 1) return;
    if (CU32(own, 0x148) & 0x00800000u) return;
    if (CU32(own, 0x128) & 0x00108000u) return;
    if (CU32(c, 0x0) & 0x02001800u) return;
    movement_set_chr(CP(c, 0x110), a);
    movement_set_chr(CP(own, 0x110), b);
    ay = a[1].v;
    d[1].v = ay - b[1].v;
    d[0].v = a[0].v - b[0].v;
    d[2].v = a[2].v - b[2].v;
    d[1].v = ay;
    if ((f64)PSVECMag(d) <= lbl_80278C18.v) return;
    PSVECNormalize(d, d);
    PSQUATScale(d, d, lbl_80278C20.v);
    sx = d[0].v + b[0].v;
    sz = d[2].v + b[2].v;
    k = lbl_80278C24.v;
    d[0].v = sx;
    d[1].v = ay;
    d[2].v = sz;
    {
        f32 ax = a[0].v, ayy = a[1].v, az = a[2].v;

        a[0].v = PPC_FMADDS(k, sx - ax, ax);
        a[1].v = PPC_FMADDS(k, ay - ayy, ayy);
        a[2].v = PPC_FMADDS(k, sz - az, az);
    }
    fn_800655C4(CP(c, 0x110), a);
    CU32(c, 0x854) |= 0x200;
}

/* RKO (02/10/26 18:10) — T5.48: dirección (-sen, 0, cos) del ángulo +0x1B0 del personaje (tabla de senos, redondeo +2) */
void fn_8004FCDC(u8* c, void* out) {
    gf32* o = (gf32*)out;
    gf32* tab = GVP(gf32, lbl_8027703C);

    o[0].v = -tab[(((u32)CS32(c, 0x1B0) + 2u) & 0xFFFCu) >> 2].v;
    o[1].v = lbl_80278C00.v;
    tab = GVP(gf32, lbl_8027703C);
    o[2].v = tab[(((u32)((s32)((u32)CS32(c, 0x1B0) + 2u) >> 2) + 0x1000u) << 2 & 0xFFFCu) >> 2].v;
}

/* personaje (+0x1C) del papel k: 0-3 = +0x954…+0x960, 4 = el propio; -1 con otro k */
static s32 chr_role_id(u8* c, s32 k) {
    switch (k) {
    case 0: return CS32(CP(c, 0x954), 0x1C);
    case 1: return CS32(CP(c, 0x958), 0x1C);
    case 2: return CS32(CP(c, 0x95C), 0x1C);
    case 3: return CS32(CP(c, 0x960), 0x1C);
    case 4: return CS32(c, 0x1C);
    default: return -1;
    }
}

/* RKO (02/10/26 18:10) — T5.48: tres propiedades por personaje (0-0x29; tablas de salto jumptable_80208F48/FF0/9098):
 * 1, 0 o -1; fuera de rango devuelve el propio índice */
static const s8 chr_prop_FD24[42] = {
    -1, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 1, 0, 0, -1, 0, 0, 0, 0, 0,
    0, 1, 0, 0, 1, 1, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
static const s8 chr_prop_FEFC[42] = {
    -1, 0, 0, 1, 0, 1, 1, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, -1, 0, 1, 0,
    1, 1, 1, 0, 0, 0, 0, 1, 1, 0, 0, 1, 0, 0, 0, 1, 0, 0, 1, 0, 1};
static const s8 chr_prop_500D4[42] = {
    -1, 0, 0, 1, 0, 1, 1, 0, 0, 0, 0, 0, 0, 1, 0, -1, 0, -1, 0, 1, 0,
    1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 1};

s32 fn_8004FD24(u8* c, s32 k) {
    s32 id = chr_role_id(c, k);

    if ((u32)id > 0x29) return id;
    return chr_prop_FD24[id];
}

s32 fn_8004FEFC(u8* c, s32 k) {
    s32 id = chr_role_id(c, k);

    if ((u32)id > 0x29) return id;
    return chr_prop_FEFC[id];
}

s32 fn_800500D4(u8* c, s32 k) {
    s32 id = chr_role_id(c, k);

    if ((u32)id > 0x29) return id;
    return chr_prop_500D4[id];
}

/* RKO (02/10/26 18:10) — T5.48: +0xC8 del jugador (+0x34) del personaje; -1 sin personaje o sin jugador */
s32 fn_800502AC(u8* c) {
    u8* pl;

    if (c == NULL) return -1;
    pl = CP(c, 0x34);
    if (pl == NULL) return -1;
    return CS32(pl, 0xC8);
}

/* RKO (02/10/26 18:10) — T5.48: pide un cambio diferido (flag 0x40000000; lo atiende chr_upd.c): +0xA00 = x */
void fn_800502D8(u8* c, s32 x) {
    CS32(c, 0x9FC) = -1;
    CS32(c, 0xA00) = x;
    CU32(c, 0x0) |= 0x40000000u;
}

/* RKO (02/10/26 18:10) — T5.48: lo mismo con +0x9FC = x y +0xA04 = y (fn_80050A04 lo aplica) */
void fn_800502F4(u8* c, s32 x, s32 y) {
    CS32(c, 0x9FC) = x;
    CS32(c, 0xA00) = -1;
    CS32(c, 0xA04) = y;
    CU32(c, 0x0) |= 0x40000000u;
}

/* RKO (02/10/26 18:10) — T5.48: elige rival (+0x40) si no es acompañante con rival: fn_80053680 del otro equipo, si no
 * fn_80053484, si no fn_800533A8; +0x9DC = fn_80052EA4; los copia a su siguiente acompañante */
void fn_80050314(u8* c) {
    ChrNode* n;

    if ((CU32(c, 0x0) & 0x01000000u) && CU32(c, 0x40) != 0) return;
    CU32(c, 0x40) = 0;
    CU32(c, 0x40) = fn_80053680(c, fn_80053070((s32)GADDR(c)), 1);
    if (CU32(c, 0x40) == 0) {
        CU32(c, 0x40) = GADDR(fn_80053484((s32)GADDR(c), 0));
        if (CU32(c, 0x40) == 0) CU32(c, 0x40) = fn_800533A8(c, 0);
    }
    CS32(c, 0x9DC) = fn_80052EA4(c, CU32(c, 0x40));
    n = DP(ChrNode, CU32(c, 0x974));
    if (n->nextPartner == 0) return;
    CU32(DP(u8, DP(ChrNode, n->nextPartner)->chr), 0x40) = CU32(c, 0x40);
    CU32(DP(u8, DP(ChrNode, n->nextPartner)->chr), 0x9DC) = CU32(c, 0x9DC);
}

/* RKO (02/10/26 18:10) — T5.48: con la escena en +0x20 == -1, deja fuera de combate (flag 1 fuera, +0x868 = 1) las
 * listas de equipo cuyo primer personaje tenga +0x28 < GameCfg+0xA4 */
void fn_800503EC(void) {
    s32 t;
    ChrNode* n;

    if (CS32(DP(u8, lbl_802261D8.sceneWork), 0x20) != -1) return;
    for (t = 0; t < 4; t++) {
        n = DP(ChrNode, DP(ChrNode, lbl_802261C8[t].v)->next);
        if (n == NULL) continue;
        if (CS32(DP(u8, n->chr), 0x28) >= CS32(CFG, 0xA4)) continue;
        for (; n != NULL; n = DP(ChrNode, n->next)) {
            CU32(DP(u8, n->chr), 0x0) &= ~1u;
            CS32(DP(u8, n->chr), 0x868) = 1;
        }
    }
}

/* RKO (02/10/26 18:10) — T5.48: ¿hay otro personaje (x = dirección de consola) vivo, en combate y con +0x130 & 0x400? */
s32 fn_800504C4(s32 x) {
    s32 t;
    ChrNode* n;

    for (t = 0; t < 4; t++) {
        FOR_LIST(t, n) {
            u8* o = DP(u8, n->chr);

            if (n->chr == (u32)x) continue;
            if (!(CU32(o, 0x0) & 1)) continue;
            if (CS32(o, 0x868) != 0) continue;
            if (CU32(o, 0x130) & 0x400) return 1;
        }
    }
    return 0;
}

/* RKO (02/10/26 18:10) — T5.48: aplica el cambio diferido de fn_800502F4 (chr_upd.c): fuera del flag de acompañante,
 * avisa a fn_800D0DC0, vuelve al combate (+0x868 = 0, +0x240 = -1, +0x130 sin 2), fn_80017664 (-0x100 con d == 1)
 * conservando +0x5C/+0x60/+0x64 de la escena, +0x0 |= 0x800 y la acción +0x248 = b. a no se usa. */
void fn_80050A04(void* cp, s32 a, s32 b, s32 d) {
    u8* c = (u8*)cp;
    u32 s64, s5C, s60;

    (void)a;
    if (CU32(c, 0x0) & 0x01000000u) return;
    fn_800D0DC0(CS32(c, 0x4), 1);
    CS32(c, 0x868) = 0;
    CS32(c, 0x240) = -1;
    CU32(c, 0x130) &= ~2u;
    s64 = CU32(DP(u8, lbl_802261D8.sceneWork), 0x64);
    s5C = CU32(DP(u8, lbl_802261D8.sceneWork), 0x5C);
    s60 = CU32(DP(u8, lbl_802261D8.sceneWork), 0x60);
    if ((u32)d == 1) fn_80017664(c, -0x100, -0x100);
    else fn_80017664(c, 0, 0);
    CU32(DP(u8, lbl_802261D8.sceneWork), 0x64) = s64;
    CU32(DP(u8, lbl_802261D8.sceneWork), 0x5C) = s5C;
    CU32(DP(u8, lbl_802261D8.sceneWork), 0x60) = s60;
    CU32(c, 0x0) |= 0x800;
    CS32(c, 0x248) = b;
}

/* RKO (02/10/26 18:10) — T5.48: pide a otro personaje k de su jugador (+0x34 → +0xBC + 4k) el cambio diferido (x, y);
 * 1 si se pidió o si c es acompañante, 0 si no hay o es el propio c */
s32 fn_80050AE0(u8* c, s32 k, s32 x, s32 y) {
    u8* pl;
    u32 o;

    if (CU32(c, 0x0) & 0x01000000u) return 1;
    pl = CP(c, 0x34);
    if (pl == NULL) return 0;
    o = CU32(DP(u8, GADDR(pl) + ((u32)k << 2)), 0xBC);
    if (o == 0) return 0;
    if (o == GADDR(c)) return 0;
    fn_800502F4(DP(u8, o), x, y);
    return 1;
}

void fn_8002A414(s32 a, s32 b, s32 c);
void fn_8002A574(s32 a, s32 b, s32 c);
s32 fn_8004F234(s32 x);
s32 fn_8004F2D8(s32 x);

/* personaje vivo, en combate (+0x868 == 0), con +0x128 de los bits altos y +0x138 & 2 */
static int chr_fighting(u8* o) {
    if (!(CU32(o, 0x0) & 1)) return 0;
    if (CS32(o, 0x868) != 0) return 0;
    if (!(CU32(o, 0x128) & 0xC0000000u)) return 0;
    return (CU32(o, 0x138) & 2) != 0;
}

/* RKO (02/10/26 18:13) — T5.48: signo del primer personaje activo (fn_8004F234 / fn_8004F2D8) sin +0x138 & 0x40000:
 * -1 para los personajes 0xD, 0x1C y 0x1D (o 0xA en el segundo caso), 1 para el resto; 0 si no hay */
s32 fn_8005058C(void) {
    s32 t;
    ChrNode* n;

    if (fn_8004F234(0) != 0) {
        for (t = 0; t < 4; t++) {
            FOR_LIST(t, n) {
                u8* o = DP(u8, n->chr);
                s32 id;

                if (!chr_fighting(o)) continue;
                if (CU32(o, 0x138) & 0x40000) continue;
                if (!(CU32(o, 0x148) & 0x08000008u)) continue;
                if (CU32(o, 0x14C) & 0x60000) return 1;
                id = CS32(o, 0x1C);
                if (id == 0xD || id == 0x1C || id == 0x1D) return -1;
                return 1;
            }
        }
        return 0;
    }
    if (fn_8004F2D8(0) == 0) return 0;
    for (t = 0; t < 4; t++) {
        FOR_LIST(t, n) {
            u8* o = DP(u8, n->chr);

            if (!chr_fighting(o)) continue;
            if (CU32(o, 0x138) & 0x40000) continue;
            return CS32(o, 0x1C) == 0xA ? -1 : 1;
        }
    }
    return 0;
}

/* RKO (02/10/26 18:13) — T5.48: ¿hay algún personaje en combate con +0x138 & 2? */
s32 fn_8005079C(void) {
    s32 t;
    ChrNode* n;

    for (t = 0; t < 4; t++) {
        FOR_LIST(t, n) {
            if (chr_fighting(DP(u8, n->chr))) return 1;
        }
    }
    return 0;
}

/* RKO (02/10/26 18:13) — T5.48: apaga el canal 0x200 de los 4 mandos (fn_8002A414) y lo vuelve a encender
 * (fn_8002A574) si hay algún personaje en combate con +0x138 & 2; devuelve si alguno vivo en combate tiene +0x148 &
 * 0x8000 */
s32 fn_8005086C(void) {
    s32 t, any = 0, ret = 0;
    ChrNode* n;

    fn_8002A414(0, 3, 0x200);
    fn_8002A414(1, 3, 0x200);
    fn_8002A414(2, 3, 0x200);
    fn_8002A414(3, 3, 0x200);
    for (t = 0; t < 4; t++) {
        FOR_LIST(t, n) {
            u8* o = DP(u8, n->chr);

            if (!(CU32(o, 0x0) & 1)) continue;
            if (CS32(o, 0x868) != 0) continue;
            if ((CU32(o, 0x128) & 0xC0000000u) && (CU32(o, 0x138) & 2)) any = 1;
            if (CU32(o, 0x148) & 0x8000) ret = 1;
        }
    }
    if (any != 0) {
        fn_8002A574(0, 3, 0x200);
        fn_8002A574(1, 3, 0x200);
        fn_8002A574(2, 3, 0x200);
        fn_8002A574(3, 3, 0x200);
    }
    return ret;
}

void fn_80041D10(void* c, s32 x);
s32 sound_effect_randomize(u8* c, s32 id, s32 x);
void fn_80051D94(u8* c, s32 x);

/* entrada k (0-2) de las tablas paralelas del jugador: +0x98 personaje, +0xA4, +0xB0, +0xBC chr_p */
#define PLE(pl, o, k) CU32(DP(u8, GADDR(pl) + ((u32)(k) << 2)), o)
/* ¿hueco k del jugador vacío o con el flag 0x10? */
static int pl_slot_out(u8* pl, s32 k) {
    u32 p = PLE(pl, 0xBC, k);

    return p == 0 || (CU32(DP(u8, p), 0x0) & 0x10);
}

/* RKO (02/10/26 18:17) — T5.48: rota las tablas paralelas del jugador al relevar (fn_80050B64/fn_8005114C): con dir,
 * hacia atrás saltando huecos vacíos; si no, todas un puesto adelante. La entrada 0 de antes queda en el hueco que
 * resulta, que se devuelve. Copia en el mismo orden que el original (las tablas se solapan si el índice pasa de 2). */
static s32 pl_rotate(u8* pl, s32 dir, s32 cnt) {
    u32 s98, sA4, sB0, sBC;
    s32 slot;

    s98 = CU32(pl, 0x98);
    sA4 = CU32(pl, 0xA4);
    sB0 = CU32(pl, 0xB0);
    sBC = CU32(pl, 0xBC);
    slot = 0;
    if (dir != 0) {
        s32 i = 0, j = -1;

        while (i < (s32)((u32)cnt - 1u)) {
            if (j < 0) j += 3;
            if (pl_slot_out(pl, j)) {
                j--;
                i--;
            } else {
                u32 src = GADDR(pl) + ((u32)j << 2);

                j--;
                PLE(pl, 0x98, slot) = CU32(DP(u8, src), 0x98);
                PLE(pl, 0xA4, slot) = CU32(DP(u8, src), 0xA4);
                PLE(pl, 0xB0, slot) = CU32(DP(u8, src), 0xB0);
                PLE(pl, 0xBC, slot) = CU32(DP(u8, src), 0xBC);
                do {
                    slot--;
                    if (slot < 0) slot += 3;
                } while (pl_slot_out(pl, slot));
            }
            i++;
        }
    } else {
        for (slot = 0; slot < (s32)((u32)cnt - 1u); slot++) {
            PLE(pl, 0x98, slot) = PLE(pl, 0x98, slot + 1);
            PLE(pl, 0xA4, slot) = PLE(pl, 0xA4, slot + 1);
            PLE(pl, 0xB0, slot) = PLE(pl, 0xB0, slot + 1);
            PLE(pl, 0xBC, slot) = PLE(pl, 0xBC, slot + 1);
        }
        if (slot < 0) slot = 0;  /* sin vueltas (cnt <= 1) el original deja 0 */
    }
    PLE(pl, 0x98, slot) = s98;
    PLE(pl, 0xA4, slot) = sA4;
    PLE(pl, 0xB0, slot) = sB0;
    PLE(pl, 0xBC, slot) = sBC;
    return slot;
}

/* RKO (02/10/26 18:16) — T5.48: relevo del personaje c por el siguiente compañero de su jugador (+0x34; +0x90 = sentido
 * de la rotación, +0x94 = huecos vacíos): coloca al nuevo en su sitio, rota las tablas paralelas (+0x98/+0xA4/+0xB0/
 * +0xBC), le da rival, avisa con el mensaje 0x1000, renumera +0x9F8 y lanza su entrada (fn_800502F4 0xC7-0xCC según el
 * modo; 5 y 6 con su voz 0xB44). El acompañante del nuevo vuelve con fn_80051D94. 1 si es acompañante o hubo relevo. */
s32 fn_80050B64(u8* c, u32 mode) {
    u8* pl;
    u8* nw;
    s32 n94, dir, cnt, slot;
    gf32 v[3];
    u8* q;

    if (CU32(c, 0x0) & 0x01000000u) return 1;
    pl = CP(c, 0x34);
    if (pl == NULL) return 0;
    n94 = CS32(pl, 0x94);
    if (n94 >= 2) return 0;
    dir = CS32(pl, 0x90);
    cnt = (s32)(3u - (u32)n94);
    nw = dir == 0 ? CP(pl, 0xC0) : CP(pl, 0xC4);
    if (nw == NULL || (CU32(nw, 0x0) & 0x10)) {
        if (dir == 1) nw = CP(pl, 0xC0);
        if (nw == NULL || (CU32(nw, 0x0) & 0x10)) return 0;
    }
    fn_8004F64C(nw, c);
    movement_set_chr(CP(nw, 0x110), v);
    v[1].v = CF32(nw, 0x174);
    fn_800655C4(CP(nw, 0x110), v);
    movement_set_chr(CP(c, 0x110), v);
    v[1].v = CF32(c, 0x174);
    fn_800655C4(CP(c, 0x110), v);
    CF32(c, 0x19C) = v[0].v;
    CF32(c, 0x1A0) = v[1].v;
    CF32(c, 0x1A4) = v[2].v;
    CU32(pl, 0x34) = GADDR(nw);
    slot = pl_rotate(pl, dir, cnt);
    CU32(nw, 0x40) = CU32(c, 0x40);
    CS32(nw, 0x9DC) = fn_80052EA4(nw, CU32(nw, 0x40));
    CU32(nw, 0x40) = fn_80053680(nw, slot, 0);
    CS32(nw, 0x9DC) = fn_80052EA4(nw, CU32(nw, 0x40));
    fn_80041D10(nw, 0);
    CS32(&lbl_8022342C, 0x60) = 0x1F;
    CS32(&lbl_8022342C, 0x64) = CS16(pl, 0x4);
    CS32(&lbl_8022342C, 0x68) = dir;
    TskSendMsg(0x1000);
    CS16(pl, 0x4E) = (s16)(CS16(c, 0x164) + (CS16(c, 0x166) + CS16(pl, 0x4E)));
    if (CU32(pl, 0xBC) != 0) CS32(CP(pl, 0xBC), 0x9F8) = 0;
    if (CU32(pl, 0xC0) != 0) CS32(CP(pl, 0xC0), 0x9F8) = 1;
    if (CU32(pl, 0xC4) != 0) CS32(CP(pl, 0xC4), 0x9F8) = 2;
    if (mode != 1) {
        CU32(c, 0x0) |= 0x20000000u;
        q = fn_8004F570(c);
        if (q != NULL) CU32(q, 0x0) |= 0x20000000u;
    }
    CU32(CP(pl, 0x34), 0x0) &= ~0x20000000u;
    CS32(CP(pl, 0x34), 0x9F8) = 0;
    CS32(CP(pl, 0x34), 0x9E4) = 0;
    if (mode == 0) {
        fn_800502F4(CP(pl, 0x34), 0xC8, 1);
    } else if (mode == 4) {
        fn_800502F4(CP(pl, 0x34), 0xC7, 1);
    } else if (mode == 2) {
        fn_800502F4(CP(pl, 0x34), 0xCA, 1);
    } else if (mode == 5 || mode == 6) {
        s32 r;

        fn_800502F4(CP(pl, 0x34), mode == 5 ? 0xC7 : 0xC8, 1);
        r = sound_effect_randomize(CP(pl, 0x34), 0xB44, 0);
        if (r >= 0) {
            CS32(CP(pl, 0x34), 0x828) = r;
            CS32(CP(pl, 0x34), 0x82C) = 0x100;
        }
    } else {
        fn_800502F4(CP(pl, 0x34), 0xCC, 1);
    }
    q = fn_8004F570(CP(pl, 0x34));
    if (q == NULL) return 1;
    fn_800D0DC0(CS32(q, 0x4), 1);
    CU32(q, 0x0) &= ~0x20000000u;
    CU32(q, 0x130) |= 0x80000;
    fn_80051D94(q, 0);
    return 1;
}

/* RKO (02/10/26 18:17) — T5.48: relevo como fn_80050B64, pero el nuevo empieza parado (+0x1D0…+0x1F4 a 0), c solo se
 * recoloca y se retira (fn_800D0DC0(…, 0)) si mode != 1, y la entrada va por la escena (+0x64 = 0xC3-0xCC según el
 * modo, +0x5C = 3, +0x60 = hueco del nuevo; mensaje 0x100) */
s32 fn_8005114C(u8* c, u32 mode) {
    u8* pl;
    u8* nw;
    u8* q;
    s32 n94, dir, cnt, slot;
    gf32 v[3];

    if (CU32(c, 0x0) & 0x01000000u) return 1;
    pl = CP(c, 0x34);
    if (pl == NULL) return 0;
    n94 = CS32(pl, 0x94);
    if (n94 >= 2) return 0;
    dir = CS32(pl, 0x90);
    cnt = (s32)(3u - (u32)n94);
    nw = dir == 0 ? CP(pl, 0xC0) : CP(pl, 0xC4);
    if (nw == NULL || (CU32(nw, 0x0) & 0x10)) {
        if (dir == 1) nw = CP(pl, 0xC0);
        if (nw == NULL || (CU32(nw, 0x0) & 0x10)) return 0;
    }
    fn_8004F64C(nw, c);
    movement_set_chr(CP(nw, 0x110), v);
    v[1].v = CF32(nw, 0x174);
    fn_800655C4(CP(nw, 0x110), v);
    if (mode != 1) {
        movement_set_chr(CP(c, 0x110), v);
        v[1].v = CF32(c, 0x174);
        fn_800655C4(CP(c, 0x110), v);
        CF32(c, 0x19C) = v[0].v;
        CF32(c, 0x1A0) = v[1].v;
        CF32(c, 0x1A4) = v[2].v;
    }
    CS32(nw, 0x1E4) = 0;
    CF32(nw, 0x1E8) = lbl_80278C00.v;
    CF32(nw, 0x1DC) = lbl_80278C00.v;
    CF32(nw, 0x1E0) = lbl_80278C00.v;
    CF32(nw, 0x1F4) = lbl_80278C00.v;
    CS32(nw, 0x1D0) = 0;
    CF32(nw, 0x1D4) = lbl_80278C00.v;
    CU32(pl, 0x34) = GADDR(nw);
    slot = pl_rotate(pl, dir, cnt);
    CU32(nw, 0x40) = CU32(c, 0x40);
    CS32(nw, 0x9DC) = fn_80052EA4(nw, CU32(nw, 0x40));
    CU32(nw, 0x40) = fn_80053680(nw, slot, 0);
    CS32(nw, 0x9DC) = fn_80052EA4(nw, CU32(nw, 0x40));
    fn_80041D10(nw, 0);
    CS32(&lbl_8022342C, 0x60) = 0x1F;
    CS32(&lbl_8022342C, 0x64) = CS16(pl, 0x4);
    CS32(&lbl_8022342C, 0x68) = dir;
    TskSendMsg(0x1000);
    CS16(pl, 0x4E) = (s16)(CS16(c, 0x164) + (CS16(c, 0x166) + CS16(pl, 0x4E)));
    if (CU32(pl, 0xBC) != 0) CS32(CP(pl, 0xBC), 0x9F8) = 0;
    if (CU32(pl, 0xC0) != 0) CS32(CP(pl, 0xC0), 0x9F8) = 1;
    if (CU32(pl, 0xC4) != 0) CS32(CP(pl, 0xC4), 0x9F8) = 2;
    if (mode != 1) {
        fn_800D0DC0(CS32(c, 0x4), 0);
        CU32(c, 0x0) |= 0x20000000u;
        q = fn_8004F570(c);
        if (q != NULL) {
            fn_800D0DC0(CS32(q, 0x4), 0);
            CU32(q, 0x0) |= 0x20000000u;
        }
    }
    fn_800D0DC0(CS32(CP(pl, 0x34), 0x4), 1);
    CU32(CP(pl, 0x34), 0x0) &= ~0x20000000u;
    CS32(CP(pl, 0x34), 0x9F8) = 0;
    CS32(CP(pl, 0x34), 0x9E4) = 0;
    if (mode == 2) {
        CS32(DP(u8, lbl_802261D8.sceneWork), 0x64) = 0xCA;
    } else if (mode == 3) {
        CS32(DP(u8, lbl_802261D8.sceneWork), 0x64) = 0xC3;
    } else if (mode == 4) {
        CS32(DP(u8, lbl_802261D8.sceneWork), 0x64) = 0xC7;
    } else if (mode == 5 || mode == 6) {
        s32 r;

        CS32(DP(u8, lbl_802261D8.sceneWork), 0x64) = mode == 5 ? 0xCA : 0xC8;
        r = sound_effect_randomize(CP(pl, 0x34), 0xB44, 0);
        if (r >= 0) {
            CS32(CP(pl, 0x34), 0x828) = r;
            CS32(CP(pl, 0x34), 0x82C) = 0x100;
        }
    } else {
        CS32(DP(u8, lbl_802261D8.sceneWork), 0x64) = 0xCC;
    }
    CS32(DP(u8, lbl_802261D8.sceneWork), 0x5C) = 3;
    CS32(DP(u8, lbl_802261D8.sceneWork), 0x60) = CS32(CP(pl, 0x34), 0x4);
    TskSendMsg(0x100);
    q = fn_8004F570(CP(pl, 0x34));
    if (q == NULL) return 1;
    fn_800D0DC0(CS32(q, 0x4), 1);
    CU32(q, 0x0) &= ~0x20000000u;
    CU32(q, 0x130) |= 0x80000;
    fn_80051D94(q, 0);
    return 1;
}

extern const gf32 lbl_80278C30;     /* -4.0 */
extern const gf32 lbl_80278C34;     /* 5.0 */
extern const gf32 lbl_80278C38;     /* 4.0 */
extern const gf32 lbl_80278C3C;     /* -10.0 */
extern const gf32 lbl_80278C40;     /* -8.0 */
extern const gf32 lbl_80278C44;     /* 8.0 */
extern const gf32 lbl_80278C48;     /* -5.0 */
extern const gf32 lbl_80278C4C;     /* -15.0 */
extern const gf32 lbl_80278C50;     /* 15.0 */
s32 fn_80052CF4(void);
s32 fn_80052A00(u8* c, u32 team);
void PSMTXMultVec(const f32* m, const void* src, void* dst);

/* coloca el modelo de c en (x, +0x174, z) y lo orienta a 0; el original deja en su pila (x, z) menos el centro de la
 * escena (+0x3C → +0x88/+0xA8), que no usa */
static void chr_place(u8* c, gf32* v) {
    u8* sc;

    v[1].v = CF32(c, 0x174);
    fn_800655C4(CP(c, 0x110), v);
    sc = CP(DP(u8, lbl_802261D8.sceneWork), 0x3C);
    v[0].v = v[0].v - CF32(sc, 0x88);
    v[2].v = v[2].v - CF32(sc, 0xA8);
    fn_8006593C(CP(c, 0x110), 0);
}

/* RKO (02/10/26 18:19) — T5.48: vuelve a poner al personaje en su sitio de salida según el formato (fn_80052CF4: 1 =
 * centro de la escena por su matriz +0x3C+0x7C; 2 y 3 = posiciones por puesto; el resto en una fila X = ±5/±15) y su
 * puesto (+0x9F8 con GameCfg+0x8 bit 30, o fn_80052A00); arrastra al acompañante (flag 0x00800000) y recalcula
 * +0x1B0/+0x1AC y +0x19C */
void fn_800517CC(u8* c) {
    s32 mode, idx;
    gf32 v[3];

    if (CU32(c, 0x0) & 0x01000000u) return;
    CS32(c, 0x868) = 0;
    mode = fn_80052CF4();
    if (lbl_802261D8.flags8 & 0x40000000u) {
        idx = CS32(c, 0x9F8);
    } else if (CU32(DP(u8, lbl_802261D8.sceneWork), 0x0) & 0x20000000u) {
        idx = fn_80052A00(c, 0);
    } else {
        idx = fn_80052A00(c, CU32(c, 0x970));
    }
    v[0].v = lbl_80278C00.v;
    v[1].v = lbl_80278C00.v;
    v[2].v = lbl_80278C00.v;
    if (mode == 1) {
        PSMTXMultVec(DP(f32, CU32(DP(u8, lbl_802261D8.sceneWork), 0x3C) + 0x7Cu), v, v);
        chr_place(c, v);
    } else if (mode == 2) {
        if (idx == 0) {
            v[0].v = lbl_80278C30.v;
            v[2].v = lbl_80278C34.v;
            chr_place(c, v);
        } else if (idx == 1) {
            v[0].v = lbl_80278C38.v;
            v[2].v = lbl_80278C3C.v;
            chr_place(c, v);
        }
    } else if (mode == 3) {
        if (idx == 0) {
            v[2].v = lbl_80278C34.v;
            chr_place(c, v);
        } else if (idx == 1) {
            v[0].v = lbl_80278C40.v;
            v[2].v = lbl_80278C3C.v;
            chr_place(c, v);
        } else if (idx == 2) {
            v[0].v = lbl_80278C44.v;
            v[2].v = lbl_80278C3C.v;
            chr_place(c, v);
        }
    } else {
        if (idx == 0) v[0].v = lbl_80278C48.v;
        else if (idx == 1) v[0].v = lbl_80278C34.v;
        else if (idx == 2) v[0].v = lbl_80278C4C.v;
        else v[0].v = lbl_80278C50.v;
        chr_place(c, v);
    }
    if (CU32(c, 0x0) & 0x00800000u) {
        ChrNode* q = DP(ChrNode, DP(ChrNode, CU32(c, 0x974))->nextPartner);

        if (q != NULL) {
            u8* o = DP(u8, q->chr);

            movement_set_chr(CP(c, 0x110), v);
            fn_800655C4(CP(o, 0x110), v);
            fn_8006593C(CP(o, 0x110), 0);
            CS32(o, 0x1B0) = fn_800654B4(CP(o, 0x110));
            CS32(o, 0x1AC) = fn_80041FF8(o, CS32(o, 0x1B0));
        }
    }
    CS32(c, 0x1B0) = fn_800654B4(CP(c, 0x110));
    CS32(c, 0x1AC) = fn_80041FF8(c, CS32(c, 0x1B0));
    movement_set_chr(CP(c, 0x110), c + 0x19C);
}

extern const gf32 lbl_80278C54;     /* 1.0 */
extern const gf32 lbl_80278C58;     /* 1e-5 */
extern const gf32 lbl_80278C5C;     /* -12.0 */
extern const gf32 lbl_80278C60;     /* 13.0 */
extern const gf32 lbl_80278C64;     /* 12.0 */
extern const gf32 lbl_80278C68;     /* -13.0 */
extern const gf32 lbl_80278C6C;     /* 10.0 */
extern const gf32 lbl_80278C70;     /* 11.0 */
extern const gf32 lbl_80278C74;     /* -30.0 */
extern const gf32 lbl_80278C78;     /* -20.0 */
extern const gf32 lbl_80278C7C;     /* 20.0 */
extern const gf32 lbl_80278C80;     /* 3.0 */
extern const gf32 lbl_80278C84;     /* -3.0 */
extern const gf32 lbl_80278C88;     /* -11.0 */
void fn_800D0AD0(u8* c, s32 x);
s32 fn_80052D9C(u8* c);
s32 fn_80052C00(u8* c);
s32 fn_80052BB0(u8* c);
s32 fn_80052B74(u8* c);
s32 MATH_atan2(f32 y, f32 x);
void fn_800651D8(void* m);

#define SETV(a, x, z) ((a)[0].v = (x), (a)[1].v = lbl_80278C00.v, (a)[2].v = (z))

/* RKO (02/10/26 18:32) — T5.48: coloca al personaje en su puesto de salida.
 *  - Con GameCfg+0x8 & 0x8000000C, +0x10 y sin ser acompañante: fn_800D0AD0.
 *  - Acompañante: junto a su dueño (cuervo 0xF a -5, 0x11 a 2 unidades en su dirección; el resto encima), con su
 *    orientación.
 *  - Modo 1 con más de 2 personajes: puesto fn_80052D9C transformado por la matriz de la escena, mirando a su pareja.
 *  - Si no, tabla por formato (fn_80052C00(0): 2, 3, 4; 6 con GameCfg+0x8 bit 30, por hueco), personas del equipo
 *    (fn_80052B74), lado (fn_80052C00) y puesto (fn_80052BB0): X/Z y mirada ±0x4000.
 * Los casos que el original no contempla usan su r30 y su pila sin inicializar; aquí, (0, 0) y 0. */
void fn_80051D94(u8* c, s32 x) {
    gf32 v[3], d[3];
    s32 ang = 0;
    u32 f8 = lbl_802261D8.flags8 & 0x8000000Cu;

    SETV(v, lbl_80278C00.v, lbl_80278C00.v);
    if (f8 != 0 && CS32(c, 0x10) != 0 && !(CU32(c, 0x0) & 0x01000000u)) {
        fn_800D0AD0(c, x);
        return;
    }
    if (CU32(c, 0x0) & 0x01000000u) {
        ChrNode* p = DP(ChrNode, DP(ChrNode, CU32(c, 0x974))->prevPartner);
        u8* o;
        s32 id;

        if (p == NULL) return;
        o = DP(u8, p->chr);
        movement_set_chr(CP(o, 0x110), v);
        id = CS32(c, 0x1C);
        if (id == 0xF || id == 0x11) {
            gf32* tab = GVP(gf32, lbl_8027703C);
            u32 r = (u32)CS32(o, 0x1B0) + 2u;
            f32 mag, k, fac;

            d[0].v = tab[(r & 0xFFFCu) >> 2].v;
            d[1].v = lbl_80278C00.v;
            d[2].v = tab[(((u32)((s32)r >> 2) + 0x1000u) << 2 & 0xFFFCu) >> 2].v;
            mag = PSVECMag(d);
            if (lbl_80278C00.v == mag) {
                d[0].v = d[0].v + lbl_80278C58.v;
                mag = PSVECMag(d);
            }
            k = lbl_80278C54.v / mag;
            d[0].v = PPC_FMULS(d[0].v, k);
            d[1].v = PPC_FMULS(d[1].v, k);
            d[2].v = PPC_FMULS(d[2].v, k);
            fac = id == 0x11 ? lbl_80278C08.v : lbl_80278C48.v;
            d[0].v = PPC_FMULS(d[0].v, fac);
            d[1].v = PPC_FMULS(d[1].v, fac);
            d[2].v = PPC_FMULS(d[2].v, fac);
            v[0].v = v[0].v + d[0].v;
            v[1].v = v[1].v + d[1].v;
            v[2].v = v[2].v + d[2].v;
        }
        fn_800655C4(CP(c, 0x110), v);
        fn_8006593C(CP(c, 0x110), fn_800654B4(CP(o, 0x110)));
        movement_set_chr(CP(c, 0x110), c + 0x19C);
        return;
    }
    if (f8 != 0) {
        SETV(v, lbl_80278C3C.v, lbl_80278C00.v);
        ang = -0x4000;
    } else {
        s32 pos = fn_80052D9C(c);

        if (lbl_802261D8.battleMode == 1 && lbl_802261D8.unk34 > 2) {
            if (pos >= 0 && pos <= 3) {
                f32 vx = (pos & 1) ? lbl_80278C64.v : lbl_80278C5C.v;
                f32 wx = (pos & 1) ? lbl_80278C5C.v : lbl_80278C64.v;
                f32 z = pos < 2 ? lbl_80278C60.v : lbl_80278C68.v;

                SETV(v, vx, z);
                SETV(d, wx, z);
                PSMTXMultVec(DP(f32, CU32(DP(u8, lbl_802261D8.sceneWork), 0x3C) + 0x7Cu), v, v);
                v[1].v = CF32(c, 0x174);
                fn_800655C4(CP(c, 0x110), v);
                v[0].v = v[0].v - d[0].v;
                v[2].v = v[2].v - d[1].v;  /* el original resta la Y (0) de la pareja, no su Z */
                fn_8006593C(CP(c, 0x110), MATH_atan2(v[0].v, v[2].v));
                fn_800651D8(CP(c, 0x110));
            }
            movement_set_chr(CP(c, 0x110), c + 0x19C);
            return;
        } else {
            s32 fmt = fn_80052C00(NULL);
            s32 side = fn_80052C00(c);
            s32 idx = fn_80052BB0(c);
            s32 n = fn_80052B74(c);

            if (lbl_802261D8.flags8 & 0x40000000u) fmt = 6;
            if (fmt == 2) {
                if (n == 1) {
                    if (side == 0) { SETV(v, lbl_80278C3C.v, lbl_80278C00.v); ang = -0x4000; }
                    else if (side == 1) { SETV(v, lbl_80278C6C.v, lbl_80278C00.v); ang = 0x4000; }
                } else if (n == 2) {
                    if (side == 0) {
                        if (idx == 0) { SETV(v, lbl_80278C3C.v, lbl_80278C3C.v); ang = -0x4000; }
                        else if (idx == 1) { SETV(v, lbl_80278C3C.v, lbl_80278C70.v); ang = -0x4000; }
                    } else if (side == 1) {
                        if (idx == 0) { SETV(v, lbl_80278C6C.v, lbl_80278C3C.v); ang = 0x4000; }
                        else if (idx == 1) { SETV(v, lbl_80278C6C.v, lbl_80278C70.v); ang = 0x4000; }
                    }
                } else if (n == 3) {
                    if (side == 0) {
                        if (idx == 0) { SETV(v, lbl_80278C74.v, lbl_80278C00.v); ang = -0x4000; }
                        else if (idx == 1) { SETV(v, lbl_80278C3C.v, lbl_80278C3C.v); ang = -0x4000; }
                        else if (idx == 2) { SETV(v, lbl_80278C3C.v, lbl_80278C70.v); ang = -0x4000; }
                    } else if (side == 1) {
                        if (idx == 0) { SETV(v, lbl_80278C20.v, lbl_80278C00.v); ang = 0x4000; }
                        else if (idx == 1) { SETV(v, lbl_80278C6C.v, lbl_80278C3C.v); ang = 0x4000; }
                        else if (idx == 2) { SETV(v, lbl_80278C6C.v, lbl_80278C70.v); ang = 0x4000; }
                    }
                }
            } else if (fmt == 3) {
                if (n == 1) {
                    if (side == 0) { SETV(v, lbl_80278C78.v, lbl_80278C00.v); ang = -0x4000; }
                    else if (side == 1) { SETV(v, lbl_80278C00.v, lbl_80278C3C.v); ang = 0x4000; }
                    else if (side == 2) { SETV(v, lbl_80278C7C.v, lbl_80278C00.v); ang = 0x4000; }
                } else if (n == 2) {
                    if (side == 0) {
                        if (idx == 0) { SETV(v, lbl_80278C78.v, lbl_80278C3C.v); ang = -0x4000; }
                        else if (idx == 1) { SETV(v, lbl_80278C78.v, lbl_80278C70.v); ang = -0x4000; }
                    } else if (side == 1) {
                        if (idx == 0) { SETV(v, lbl_80278C80.v, lbl_80278C3C.v); ang = -0x4000; }
                        else if (idx == 1) { SETV(v, lbl_80278C84.v, lbl_80278C70.v); ang = 0x4000; }
                    } else if (side == 2) {
                        if (idx == 0) { SETV(v, lbl_80278C7C.v, lbl_80278C3C.v); ang = 0x4000; }
                        else if (idx == 1) { SETV(v, lbl_80278C7C.v, lbl_80278C70.v); ang = 0x4000; }
                    }
                }
            } else if (fmt == 4) {
                if (pos == 0) { SETV(v, lbl_80278C5C.v, lbl_80278C5C.v); ang = -0x4000; }
                else if (pos == 1) { SETV(v, lbl_80278C64.v, lbl_80278C5C.v); ang = 0x4000; }
                else if (pos == 2) { SETV(v, lbl_80278C5C.v, lbl_80278C60.v); ang = -0x4000; }
                else { SETV(v, lbl_80278C64.v, lbl_80278C60.v); ang = 0x4000; }
            } else if (fmt == 6) {
                switch (CS32(c, 0x4)) {
                case 0: SETV(v, lbl_80278C3C.v, lbl_80278C00.v); ang = -0x4000; fn_800D0DC0(CS32(c, 0x4), 1); break;
                case 1: SETV(v, lbl_80278C6C.v, lbl_80278C00.v); ang = 0x4000; fn_800D0DC0(CS32(c, 0x4), 1); break;
                case 2: SETV(v, lbl_80278C78.v, lbl_80278C70.v); ang = -0x4000; fn_800D0DC0(CS32(c, 0x4), 0); break;
                case 3: SETV(v, lbl_80278C7C.v, lbl_80278C88.v); ang = 0x4000; fn_800D0DC0(CS32(c, 0x4), 0); break;
                case 4: SETV(v, lbl_80278C78.v, lbl_80278C88.v); ang = -0x4000; fn_800D0DC0(CS32(c, 0x4), 0); break;
                case 5: SETV(v, lbl_80278C7C.v, lbl_80278C70.v); ang = 0x4000; fn_800D0DC0(CS32(c, 0x4), 0); break;
                default: SETV(v, lbl_80278C3C.v, lbl_80278C00.v); ang = -0x4000; fn_800D0DC0(CS32(c, 0x4), 0); break;
                }
            }
        }
    }
    v[1].v = CF32(c, 0x174);
    fn_800655C4(CP(c, 0x110), v);
    fn_8006593C(CP(c, 0x110), ang);
    fn_800651D8(CP(c, 0x110));
    CS32(c, 0x1B0) = fn_800654B4(CP(c, 0x110));
    CS32(c, 0x1AC) = fn_80041FF8(c, CS32(c, 0x1B0));
    movement_set_chr(CP(c, 0x110), c + 0x19C);
}

void fn_8004E31C(void);
void fn_8004E320(u8* pl, s32 x, s32 y, s32 z);
void fn_8004E370(u8* pl, s32 x, s32 y, s32 z);
void print_wins(u8* pl, s32 x, s32 y, s32 z);
void fn_8004E618(u8* pl, s32 x, s32 y, s32 z);
void print_streak_or_rival(u8* pl, s32 x, s32 y, s32 z);
void fn_8004E760(u8* pl, s32 x, s32 y, s32 z);

/* RKO (02/10/26 18:43) — T5.48: textos del marcador de la entrada pl (posición x, y según el modo +0x14 y el puerto;
 * jumptable_80208DF0). Con GameCfg+0x18 == 4, alterna cada 60 frames (+0x24 % 120) entre dos grupos de textos según
 * el estado +0x6 (k fuerza el estado 1). En el modo 20 con puerto ≥ 4 el original usa r30 sin inicializar; aquí, 0. */
void fn_8004DEF0(u8* pl, s32 k) {
    s32 x = 0, y = 0x1AC, st, q, alt;
    u32 m;

    if (lbl_802261D8.unk18 == 0) return;
    if (lbl_80222FB0.value == 0xF) return;
    m = (u32)lbl_802261D8.battleMode;
    switch (m) {
    case 20: /* +0x5C */
        switch (CS16(pl, 0x4)) {
        case 0: x = 0xA; break;
        case 1: x = 0x8C; break;
        case 2: x = 0x17C; break;
        case 3: x = 0x1FC; break;
        default: break;
        }
        break;
    case 2: case 4: /* +0xAC */
        x = CS16(pl, 0x4) == 0 ? 0x30 : 0x236;
        y = lbl_802261D8.unk10 == 6 ? 0x1C : 0x1AC;
        break;
    case 8: case 9: case 26: case 27: /* +0x10C */
        if (lbl_802261D8.unk10 == 6) return;
        /* sigue */
    default: /* +0x120 (y > 0x1B); 3 y 23 (+0xE8) hacen lo mismo */
        x = CS16(pl, 0x4) == 0 ? 0x30 : 0x236;
        break;
    }
    st = CS16(pl, 0x6);
    if (k != 0) {
        if (st == 2) {
            if (fn_8002DAB4(0) != 1) st = 1;
        } else if (st >= 0 && st < 4) {
            st = 1;
        }
    }
    q = CS32(CFG, 0x24) % 120;
    alt = q > 60;
    if (!alt && lbl_802261D8.unk18 == 4) {
        if (st == 1) {
            if (lbl_802261D8.battleMode == 2 || lbl_802261D8.battleMode == 4) fn_8004E31C();
        } else if (st == 2) {
            if (!(lbl_802261D8.flags8 & 0x20)) {
                if (fn_8002DAB4(0) == 1) fn_8004E370(pl, x, y, 0);
                else print_wins(pl, x, y, 0);
            }
        } else if (st == 0) {
            if (!(lbl_802261D8.flags8 & 0x20000000u) &&
                (lbl_802261D8.battleMode == 2 || lbl_802261D8.battleMode == 4)) {
                fn_8004E760(pl, x, y, 0);
            }
        }
    }
    if (!alt) return;
    if (lbl_802261D8.unk18 != 4) return;
    if (st == 1) {
        if (lbl_802261D8.battleMode == 2 || lbl_802261D8.battleMode == 4) fn_8004E31C();
    } else if (st == 2) {
        if (lbl_802261D8.flags8 & 0x20) {
            print_streak_or_rival(pl, x, y, 0);
            return;
        }
        if (fn_8002DAB4(0) == 1) fn_8004E370(pl, x, y, 0);
        else print_streak_or_rival(pl, x, y, 0);
        if (lbl_802261D8.battleMode == 0x12) return;
        if (fn_8002DAB4(0) == 1) fn_8004E618(pl, x, y, 0);
        if (lbl_802261D8.battleMode == 0x17 || lbl_802261D8.battleMode == 3) {
            if (CS16(pl, 0x4) == 0) fn_8004E618(pl, x, y, 0);
        }
    } else if (st == 3) {
        if (CS32(pl, 0x20) >= 0) fn_8004E320(pl, x, y, 0);
    }
}

/* RKO (15/10/26 21:06) — T5.66: dos textos del marcador de fn_8004DEF0, desde el asm. Los pinta print_battle_text
 * (x, y, -1, tipo, valor; el asm carga 1.0 en f1, que el callee no lee). */
/* RKO (21/10/26 22:58) — T5.72: sprintf y vsprintf de esta sección son ya los de MSL (msl_sprintf/msl_vsprintf,
 * port/src/os/osreport.c), no los del host */
int msl_sprintf(char* s, const char* fmt, ...);
void print_battle_text(s32 x, s32 y, s32 a, s32 kind, s32 v);
extern char lbl_80200A28[];         /* "             %2d\"%02d" */
extern char lbl_80200A40[];         /* "          %2d'%02d\"%02d" */

/* tiempo de la entrada pl (+0x84, en frames; 0 = nada) en el tipo 1 de print_battle_text. Nada con el bit 0x20 de sus
 * flags, en el modo de juego 6, con fn_8002DB54() != 0, en los modos de combate 2-4, 8, 18, 20, 21, 23-26 y 28
 * (jumptable_80208E60), sin escena (+0x221C) o con su +0x8 en 6-12. El asm formatea antes el tiempo con sprintf en la
 * pila (m'ss"cc o ss"cc, m hasta 99'59"cc) y no usa la cadena: se conserva igual. Divisiones con signo, como el asm. */
void fn_8004E370(u8* pl, s32 x, s32 y, s32 z) {
    char buf[0x10C];
    s32 t, sec, cs, m, ss;
    u32 sw, mode;

    (void)z;
    if (CU16(pl, 0x0) & 0x20) return;
    if (CS32(CFG, 0x10) == 6) return;
    if (fn_8002DB54() != 0) return;
    mode = CU32(CFG, 0x14);
    if (mode <= 0x1C) {
        switch (mode) {
        case 2: case 3: case 4: case 8: case 18: case 20: case 21: case 23: case 24: case 25: case 26: case 28:
            return;
        default:
            break;
        }
    }
    sw = CU32(CFG, 0x221C);
    if (sw == 0) return;
    {
        s32 k = DP(gs32, sw + 8u)->v;

        if (k >= 6 && k < 0xD) return;
    }
    t = (s32)CU32(pl, 0x84);
    if (t == 0) return;
    sec = t / 60;
    cs = (t % 60) * 100 / 60;
    m = t / 3600;
    ss = sec % 60;
    if (m == 0) {
        msl_sprintf(buf, lbl_80200A28, ss, cs);
    } else {
        if (m > 99) {
            cs = 99;
            m = 99;
            ss = 59;
        }
        msl_sprintf(buf, lbl_80200A40, m, ss, cs);
    }
    print_battle_text(x, y, -1, 1, (s32)CU32(pl, 0x84));
}

/* capítulo siguiente (GameCfg+0x84 + 1) en el tipo 5 de print_battle_text, en los modos de combate 2-4, 8, 9, 18, 21 y
 * 23-27 (jumptable_80208ED4); nada sin escena (+0x221C), con el bit 0x20 de los flags de pl o con el +0x8 de la escena
 * en 7-12. El asm lee la escena +0x8 antes de mirar los flags. */
void fn_8004E618(u8* pl, s32 x, s32 y, s32 z) {
    u32 sw = CU32(CFG, 0x221C);
    s32 v = (s32)((u32)CS32(CFG, 0x84) + 1u);
    u32 mode;
    s32 k;

    (void)z;
    if (sw == 0) return;
    k = DP(gs32, sw + 8u)->v;
    if (CU16(pl, 0x0) & 0x20) return;
    if (k >= 7 && k < 0xD) return;
    mode = CU32(CFG, 0x14);
    if (mode > 0x1C) return;
    switch (mode) {
    case 2: case 3: case 4: case 8: case 9: case 18: case 21: case 23: case 24: case 25: case 26: case 27:
        print_battle_text(x, y, -1, 5, v);
        break;
    default:
        break;
    }
}

/* RKO (16/10/26 16:04) — T5.67 (trabajo «menu», bloque para code_8004cfac.c, fichero sin dueño en el tramo): los textos
 * del marcador que pide el segundo combate del escenario vscom (modo 2) en el modo híbrido, desde el asm. print_battle_text
 * pinta un rótulo según el tipo (0 «挑戦者», 1 «プレイ時間» + tiempo, 2/3 «n 勝»/«n 連勝中», 4 «対戦ＯＫ», 5 «n 戦目»); con
 * x = 0x236 (lado derecho) corre los textos a la izquierda. print_number_text y fn_8004EB00 devuelven el ancho que ocupan
 * (16 por cifra; 0x44 el tiempo). Las cadenas son de la RAM de consola (Shift-JIS, sin % salvo los formatos). */
#include <stdarg.h>
int msl_vsprintf(char* s, const char* fmt, va_list ap);
void set_text_color(u32 rgba);
void set_text_properties(s32 x);
void set_text_size(s32 w, s32 h);
void set_text_position(s32 x, s32 y);
void set_text(char* s);
void fn_80082EDC(s32 x);
void print_text_to_screen(s32 x, s32 y, s32 w, s32 h, u32 rgba, char* fmt, ...);
s32 print_number_text(s32 x, s32 y, s32 n);
s32 fn_8004EB00(s32 x, s32 y, s32 t);
void print_text_to_screen2(s32 x, s32 y, s32 w, s32 h, u32 rgba, char* fmt, ...);
extern char lbl_80200A74[];          /* "　　　　　%02d 分%02d 秒%02d" */
extern char lbl_80200A94[];          /* «プレイ時間» */
extern char lbl_80200AA0[];          /* «対戦ＯＫ» */
extern char lbl_80278BDC[4];         /* "%d" */
extern char lbl_80278BE0[8];         /* «挑戦者» */
extern char lbl_80278BE8[4];         /* «勝» */
extern char lbl_80278BEC[8];         /* «連勝中» */
extern char lbl_80278BF4[0xC];       /* «戦目» */

/* print_battle_text(x, y, -1, 4, 0) (el asm carga 1.0 en f1, que nadie lee) */
void fn_8004E760(u8* pl, s32 x, s32 y, s32 z) {
    (void)pl;
    (void)z;
    print_battle_text(x, y, -1, 4, 0);
}

/* el número n con "%d" en (x, y) a 0x16×0x16 en blanco; devuelve 16 por carácter (lo mide con sprintf en 20 B de la pila,
 * como el asm) */
s32 print_number_text(s32 x, s32 y, s32 n) {
    char buf[0x14];

    print_text_to_screen(x, y, 0x16, 0x16, 0xFFFFFFFFu, lbl_80278BDC, n);
    return msl_sprintf(buf, lbl_80278BDC, n) << 4;
}

/* tiempo t (frames) como «mm 分ss 秒cc» (cc = centésimas; desde 100 minutos, 99'59"99) en (x, y); devuelve 0x44.
 * Divisiones con signo, como el asm (mulhw + corrección del signo) */
s32 fn_8004EB00(s32 x, s32 y, s32 t) {
    s32 sec = t / 60;
    s32 cs = (t % 60) * 100 / 60;
    s32 m = t / 3600;
    s32 ss = sec - (sec / 60) * 60;

    if (m > 0x63) {
        cs = 0x63;
        m = 0x63;
        ss = 0x3B;
    }
    print_text_to_screen(x, y, 0x16, 0x16, 0xFFFFFFFFu, lbl_80200A74, m, ss, cs);
    return 0x44;
}

void print_battle_text(s32 x, s32 y, s32 a, s32 kind, s32 v) {
    s32 w;

    switch (kind) {
    case 0: /* «挑戦者» */
        print_text_to_screen(x == 0x236 ? x - 0x42 : x, y, 0x16, 0x16, (u32)a, lbl_80278BE0);
        break;
    case 1: /* «プレイ時間» y el tiempo */
        if (x == 0x236) {
            print_text_to_screen(0x16D, y, 0x16, 0x16, (u32)a, lbl_80200A94);
            fn_8004EB00(0x16D, y, v);
        } else {
            print_text_to_screen(0xF, y, 0x16, 0x16, (u32)a, lbl_80200A94);
            fn_8004EB00(0xF, y, v);
        }
        break;
    case 2: /* «n 勝» */
        if (x == 0x236) {
            w = print_number_text(x - 0x42, y, v);
            print_text_to_screen(w + x - 0x40, y, 0x16, 0x16, (u32)a, lbl_80278BE8);
        } else {
            w = print_number_text(x, y, v);
            print_text_to_screen(w + x + 2, y, 0x16, 0x16, (u32)a, lbl_80278BE8);
        }
        break;
    case 3: /* «n 勝» (1) o «n 連勝中» */
        if (x == 0x236) {
            w = print_number_text(x - 0x42, y, v);
            print_text_to_screen(w + x - 0x40, y, 0x16, 0x16, (u32)a, v == 1 ? lbl_80278BE8 : lbl_80278BEC);
        } else {
            w = print_number_text(x, y, v);
            print_text_to_screen(w + x + 2, y, 0x16, 0x16, (u32)a, v == 1 ? lbl_80278BE8 : lbl_80278BEC);
        }
        break;
    case 4: /* «対戦ＯＫ» */
        print_text_to_screen(x == 0x236 ? x - 0x42 : x, y, 0x16, 0x16, (u32)a, lbl_80200AA0);
        break;
    case 5: /* «n 戦目» (con propiedades 0x21) */
        w = print_number_text(x == 0x236 ? 0x30 : 0x1F4, y, v);
        print_text_to_screen2(w + (x == 0x236 ? 0x32 : 0x1F6), y, 0x16, 0x16, (u32)a, lbl_80278BF4);
        break;
    default:
        break;
    }
}

/* como print_text_to_screen (code_80042de8.c) con propiedades 0x21 y orden 0x90 con -0x22: vsprintf en 0x404 B de la pila
 * (el de MSL desde T5.72), color, propiedades, tamaño (u8), posición (s16), la cadena y fn_80082EDC */
void print_text_to_screen2(s32 x, s32 y, s32 w, s32 h, u32 rgba, char* fmt, ...) {
    char buf[0x404];
    va_list ap;

    va_start(ap, fmt);
    msl_vsprintf(buf, fmt, ap);
    va_end(ap);
    set_text_color(rgba);
    set_text_properties(0x21);
    set_text_size((u8)w, (u8)h);
    set_text_position((s16)x, (s16)y);
    set_text(buf);
    fn_80082EDC(-0x22);
}

/* RKO (16/10/26 19:07) — T5.68 (escenarios; bloque para empalmar en code_8004cfac.c antes del #endif final): fn_8004E320(pl, x, y,
 * z), el texto «CONTINUE? %d» de una entrada de jugador en estado 3 (la alcanza fn_8004DEF0 en vscom desde que
 * fn_8002D95C pone la cuenta atrás: 8968 llamadas), desde el asm: sprintf en un búfer de 0x108 B de la pila con
 * pl+0x20 / 60 (mulhw por 0x88888889: cociente con signo truncado) y nada más (el asm no usa el texto: no hay dibujo).
 * x, y y z no se leen. */
extern char lbl_80200A18[];   /* .data: «CONTINUE? %d» */

void fn_8004E320(u8* pl, s32 x, s32 y, s32 z) {
    char buf[0x108];

    (void)x;
    (void)y;
    (void)z;
    msl_sprintf(buf, lbl_80200A18, ((gs32*)(pl + 0x20))->v / 60);
}
/* RKO (21/10/26 22:58) — T5.72: print_wins y print_streak_or_rival (3660 y 3570 llamadas como stub en sg4_4p, el marcador de
 * 1人から4人), desde el asm.
 * print_wins: victorias de la entrada pl (+0x64 - +0x60, con signo; entre 0 y 9999); si hay alguna, «n 勝» con
 * print_battle_text tipo 2. Antes la formatea con sprintf en 0x108 B de la pila («TOTAL 1 WIN» o «TOTAL %u WINS») y no la
 * usa (como fn_8004E320); con una sola victoria el asm deja y en r5, que el formato no lee. */
extern char lbl_80200A58[];   /* .rodata: «TOTAL 1 WIN» */
extern char lbl_80200A64[];   /* .rodata: «TOTAL %u WINS» */

void print_wins(u8* pl, s32 x, s32 y, s32 z) {
    char buf[0x108];
    s32 n = (s32)((u32)CS32(pl, 0x64) - (u32)CS32(pl, 0x60));

    (void)z;
    if (n < 0) n = 0;
    if (n > 0x270F) n = 0x270F;
    if (n <= 0) return;
    if (n == 1) msl_sprintf(buf, lbl_80200A58);
    else msl_sprintf(buf, lbl_80200A64, n);
    print_battle_text(x, y, -1, 2, n);
}

/* print_streak_or_rival: nada con el bit 0x20 de los flags de pl; con el 0x4, la racha +0x54 (hasta 999; nada con 0 ni con 1,
 * negativa tal cual) como «n 連勝中» (print_battle_text tipo 3); sin él, «挑戦者» (tipo 0) en los modos de combate 2 y 4 */
void print_streak_or_rival(u8* pl, s32 x, s32 y, s32 z) {
    u32 f = CU16(pl, 0x0);
    s32 m;

    (void)z;
    if (f & 0x20) return;
    if (f & 0x4) {
        s32 v = CS32(pl, 0x54);

        if (v == 0) return;
        if (v > 0x3E7) v = 0x3E7;
        if (v == 1) return;
        print_battle_text(x, y, -1, 3, v);
        return;
    }
    m = CS32(CFG, 0x14);
    if (m == 2 || m == 4) print_battle_text(x, y, -1, 0, 0);
}
#endif
