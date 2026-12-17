/* RKO (04/10/26 08:54) — T5.53: game/code_800180e8.c (0x800180E8-0x8001AD0C, G4NJDA; trozo sin nombre en el hueco entre chr_act.c y chr_form.c, sin parches de SCON4; decomp propio desde el asm de GNT4): elección de la acción del personaje (get_chr_action, get_special_chr_action, substitution_check, get_roll, throw_check, defense_update y vecinas, 17 funciones). En el DOL, su asm original; en el port, C de lo que se alcanza. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void calculate_air_fall_1();
void calculate_air_fall_2();
void fn_80017664();
void fn_8001AD0C();
void fn_8001ADA4();
void fn_8001B09C();
void fn_8002C6E0();
void fn_80034808();
void fn_8003A138();
void fn_8003DC28();
void fn_8003DD34();
void fn_8003DDB0();
void fn_8003DE2C();
void fn_8003F1EC();
void fn_8003F4D4();
void fn_80042B30();
void fn_8004F550();
void fn_80052EA4();
void fn_80060A80();
void fn_80060AA0();
void fn_80060ABC();
void fn_80061970();
void fn_800D091C();
void fn_800D0E24();
void fn_800E6A94();
extern u8 lbl_802261D8[];
extern u8 lbl_80277058[4];
extern u8 lbl_8027705C[4];
extern u8 lbl_80277060[4];
extern u8 lbl_80277064[4];
extern u8 lbl_80277068[4];
extern u8 lbl_8027706C[4];
extern const gf64 lbl_802784B0;
extern const gf64 lbl_802784B8;
extern const gf32 lbl_802784C0;
extern const gf64 lbl_802784C8;
extern const gf64 lbl_802784D0;
extern const gf32 lbl_802784D8;
extern const gf32 lbl_802784DC;
extern const gf32 lbl_802784E0;
extern const gf32 lbl_802784E4;
void sound_effect_randomize();
void sound_queue_add();
void stats_update_total_num_of_sidesteps();
void stats_update_total_num_of_sub_jutsu();
void unused_7();
void get_chr_action();
void fn_800185D4();
void substitution_check();
void fn_8001900C();
void fn_80019270();
void fn_8001928C();
void set_pf_flag_normal();
void fn_80019464();
void fn_800194E0();
void fn_8001959C();
void fn_800199C4();
void fn_80019A5C();
void get_roll();
void get_special_chr_action();
void throw_check();
void defense_update();
void _defense_update();

asm void get_chr_action() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    li r0, -0x1
    stw r31, 0xc(r1)
    mr r31, r3
    stw r0, lbl_8027706C(r13)
    stw r0, lbl_80277068(r13)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_80018130
    bl fn_80060ABC
    mr r3, r31
    bl fn_8002C6E0
    mr r3, r31
    bl fn_80060A80
    mr r3, r31
    bl fn_80042B30
lbl_80018130:
    lhz r0, 0x3be(r31)
    clrlwi r0, r0, 28
    stw r0, lbl_80277064(r13)
    lhz r0, 0x3c8(r31)
    clrlwi r0, r0, 28
    stw r0, lbl_8027705C(r13)
    lhz r0, 0x3c6(r31)
    andi. r3, r0, 0x2b0
    stw r3, lbl_80277060(r13)
    lhz r0, 0x3c0(r31)
    andi. r0, r0, 0x2b0
    stw r0, lbl_80277058(r13)
    lwz r0, 0x154(r31)
    rlwinm. r0, r0, 0, 11, 11
    beq lbl_80018174
    rlwinm r0, r3, 0, 28, 26
    stw r0, lbl_80277060(r13)
lbl_80018174:
    lwz r0, 0x154(r31)
    rlwinm. r0, r0, 0, 10, 10
    beq lbl_8001818C
    lwz r0, lbl_80277060(r13)
    rlwinm r0, r0, 0, 27, 25
    stw r0, lbl_80277060(r13)
lbl_8001818C:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_800181B0
    lwz r0, 0x150(r31)
    rlwinm. r0, r0, 0, 18, 18
    beq lbl_800181B0
    lwz r0, lbl_80277060(r13)
    rlwinm r0, r0, 0, 28, 25
    stw r0, lbl_80277060(r13)
lbl_800181B0:
    lwz r3, 0x2ec(r31)
    cmpwi r3, 0x0
    ble lbl_800181DC
    lwz r0, 0x238(r31)
    subf r0, r0, r3
    stw r0, 0x2ec(r31)
    lwz r0, 0x2ec(r31)
    cmpwi r0, 0x0
    bge lbl_800181DC
    li r0, 0x0
    stw r0, 0x2ec(r31)
lbl_800181DC:
    li r3, 0x0
    bl fn_80061970
    cmpwi r3, 0x0
    beq lbl_80018204
    mr r3, r31
    bl fn_80060ABC
    mr r3, r31
    bl fn_8002C6E0
    mr r3, r31
    bl fn_80060A80
lbl_80018204:
    mr r3, r31
    li r4, 0x0
    bl fn_8001AD0C
    mr r3, r31
    li r4, 0x0
    bl throw_check
    cmpwi r3, -0x1
    blt lbl_80018228
    b lbl_800185C0
lbl_80018228:
    mr r3, r31
    li r4, 0x0
    bl get_special_chr_action
    cmpwi r3, -0x1
    blt lbl_80018240
    b lbl_800185C0
lbl_80018240:
    mr r3, r31
    li r4, 0x0
    bl get_roll
    cmpwi r3, -0x1
    blt lbl_80018258
    b lbl_800185C0
lbl_80018258:
    lwz r3, 0x128(r31)
    rlwinm. r0, r3, 0, 3, 3
    bne lbl_80018270
    lwz r0, 0x12c(r31)
    rlwinm. r0, r0, 0, 6, 6
    beq lbl_80018288
lbl_80018270:
    mr r3, r31
    li r4, 0x0
    bl fn_80019A5C
    cmpwi r3, -0x1
    blt lbl_8001850C
    b lbl_800185C0
lbl_80018288:
    rlwinm. r0, r3, 0, 25, 25
    beq lbl_800182A8
    mr r3, r31
    li r4, 0x0
    bl set_pf_flag_normal
    cmpwi r3, -0x1
    blt lbl_8001850C
    b lbl_800185C0
lbl_800182A8:
    rlwinm. r0, r3, 0, 13, 13
    bne lbl_8001850C
    rlwinm. r0, r3, 0, 5, 6
    beq lbl_800182E8
    mr r3, r31
    li r4, 0x0
    bl substitution_check
    cmpwi r3, -0x1
    blt lbl_800182D0
    b lbl_800185C0
lbl_800182D0:
    mr r3, r31
    li r4, 0x0
    bl fn_800199C4
    cmpwi r3, -0x1
    blt lbl_8001850C
    b lbl_800185C0
lbl_800182E8:
    rlwinm. r0, r3, 0, 14, 15
    beq lbl_8001837C
    lwz r0, 0x130(r31)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8001837C
    mr r3, r31
    li r4, 0x0
    bl substitution_check
    cmpwi r3, -0x1
    blt lbl_80018314
    b lbl_800185C0
lbl_80018314:
    lfs f2, 0x1a0(r31)
    lfs f1, 0x174(r31)
    lfd f0, lbl_802784B0(r2)
    fsubs f1, f2, f1
    fcmpo cr0, f1, f0
    ble lbl_80018364
    lis r3, 0xc010
    lwz r4, 0x128(r31)
    addi r0, r3, 0x1840
    and. r0, r4, r0
    bne lbl_80018364
    lwz r4, 0x12c(r31)
    li r3, 0x22
    li r0, -0x1
    rlwinm r4, r4, 0, 4, 2
    stw r4, 0x12c(r31)
    stw r3, 0x23c(r31)
    stw r0, 0x240(r31)
    lwz r3, lbl_8027706C(r13)
    b lbl_800185C0
lbl_80018364:
    mr r3, r31
    li r4, 0x0
    bl fn_8001959C
    cmpwi r3, -0x1
    blt lbl_8001850C
    b lbl_800185C0
lbl_8001837C:
    rlwinm. r0, r3, 0, 11, 11
    bne lbl_8001850C
    rlwinm. r0, r3, 0, 16, 16
    beq lbl_800183A4
    mr r3, r31
    li r4, 0x0
    bl substitution_check
    cmpwi r3, -0x1
    blt lbl_8001850C
    b lbl_800185C0
lbl_800183A4:
    rlwinm. r0, r3, 0, 12, 12
    bne lbl_8001850C
    rlwinm. r0, r3, 0, 7, 7
    bne lbl_8001850C
    clrrwi. r0, r3, 31
    bne lbl_8001850C
    rlwinm. r0, r3, 0, 19, 19
    beq lbl_80018478
    beq lbl_800183D0
    rlwinm. r0, r3, 0, 27, 27
    bne lbl_800184E8
lbl_800183D0:
    lwz r0, 0x154(r31)
    rlwinm. r0, r0, 0, 5, 5
    bne lbl_80018460
    andi. r0, r3, 0x41
    bne lbl_80018460
    lwz r3, 0x130(r31)
    rlwinm. r0, r3, 0, 28, 28
    bne lbl_80018460
    lwz r0, 0x2ec(r31)
    cmpwi r0, 0x0
    bgt lbl_80018460
    lhz r0, 0x3c0(r31)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80018460
    ori r0, r3, 0x8
    stw r0, 0x130(r31)
    lwz r0, lbl_80277064(r13)
    clrlwi r0, r0, 30
    cmpwi r0, 0x2
    beq lbl_80018440
    bge lbl_80018450
    cmpwi r0, 0x1
    bge lbl_80018430
    b lbl_80018450
lbl_80018430:
    li r0, 0x13
    li r3, 0x13
    stw r0, lbl_8027706C(r13)
    b lbl_800185C0
lbl_80018440:
    li r0, 0x13
    li r3, 0x13
    stw r0, lbl_8027706C(r13)
    b lbl_800185C0
lbl_80018450:
    li r0, 0x13
    li r3, 0x13
    stw r0, lbl_8027706C(r13)
    b lbl_800185C0
lbl_80018460:
    mr r3, r31
    li r4, 0x0
    bl fn_800194E0
    cmpwi r3, -0x1
    blt lbl_8001850C
    b lbl_800185C0
lbl_80018478:
    rlwinm. r0, r3, 0, 22, 22
    beq lbl_80018498
    mr r3, r31
    li r4, 0x0
    bl fn_80019464
    cmpwi r3, -0x1
    blt lbl_8001850C
    b lbl_800185C0
lbl_80018498:
    rlwinm. r0, r3, 0, 21, 21
    beq lbl_800184B8
    mr r3, r31
    li r4, 0x0
    bl fn_8001928C
    cmpwi r3, -0x1
    blt lbl_8001850C
    b lbl_800185C0
lbl_800184B8:
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_800184D8
    mr r3, r31
    li r4, 0x0
    bl fn_80019270
    cmpwi r3, -0x1
    blt lbl_8001850C
    b lbl_800185C0
lbl_800184D8:
    rlwinm. r0, r3, 0, 10, 10
    beq lbl_800184E8
    lwz r3, lbl_8027706C(r13)
    b lbl_800185C0
lbl_800184E8:
    lwz r0, 0x130(r31)
    mr r3, r31
    li r4, 0x0
    rlwinm r0, r0, 0, 29, 27
    stw r0, 0x130(r31)
    bl fn_8001900C
    cmpwi r3, -0x1
    blt lbl_8001850C
    b lbl_800185C0
lbl_8001850C:
    lfs f2, 0x1a0(r31)
    lfs f1, 0x174(r31)
    lfd f0, lbl_802784B0(r2)
    fsubs f1, f2, f1
    fcmpo cr0, f1, f0
    ble lbl_8001855C
    lis r3, 0xc010
    lwz r4, 0x128(r31)
    addi r0, r3, 0x1840
    and. r0, r4, r0
    bne lbl_8001855C
    lwz r4, 0x12c(r31)
    li r3, 0x22
    li r0, -0x1
    rlwinm r4, r4, 0, 4, 2
    stw r4, 0x12c(r31)
    stw r3, 0x23c(r31)
    stw r0, 0x240(r31)
    lwz r3, lbl_8027706C(r13)
    b lbl_800185C0
lbl_8001855C:
    lwz r0, 0x130(r31)
    rlwinm. r0, r0, 0, 15, 15
    beq lbl_80018580
    lwz r4, lbl_80277068(r13)
    lwz r3, lbl_8027706C(r13)
    cmpwi r4, 0x0
    blt lbl_800185C0
    addi r3, r4, 0xa0
    b lbl_800185C0
lbl_80018580:
    lwz r0, 0x2ec(r31)
    cmpwi r0, 0x0
    ble lbl_80018594
    lwz r3, lbl_8027706C(r13)
    b lbl_800185C0
lbl_80018594:
    mr r3, r31
    li r4, 0x0
    bl fn_800185D4
    cmpwi r3, -0x1
    blt lbl_800185AC
    b lbl_800185C0
lbl_800185AC:
    lwz r4, lbl_80277068(r13)
    lwz r3, lbl_8027706C(r13)
    cmpwi r4, 0x0
    blt lbl_800185C0
    addi r3, r4, 0xa0
lbl_800185C0:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800185D4() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    li r31, 0x0
    stw r30, 0x18(r1)
    li r30, 0x0
    stw r29, 0x14(r1)
    mr r29, r3
    lwz r5, 0x128(r3)
    clrrwi. r4, r5, 31
    beq lbl_8001862C
    lwz r3, 0x2b4(r29)
    lwz r0, 0x238(r29)
    cmpw r3, r0
    bne lbl_8001862C
    lwz r3, 0x138(r29)
    rlwinm. r0, r3, 0, 30, 30
    bne lbl_8001862C
    clrrwi. r0, r3, 31
    beq lbl_8001862C
    li r31, 0x1
lbl_8001862C:
    cmplwi r4, 0x0
    beq lbl_80018660
    lwz r3, 0x2b4(r29)
    lwz r0, 0x238(r29)
    cmpw r3, r0
    blt lbl_80018660
    mulli r0, r0, 0x6
    cmpw r3, r0
    bgt lbl_80018660
    lwz r0, 0x13c(r29)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_80018660
    li r30, 0x1
lbl_80018660:
    rlwinm. r0, r5, 0, 13, 13
    beq lbl_80018670
    li r3, -0x2
    b lbl_80018CB8
lbl_80018670:
    rlwinm. r3, r5, 0, 25, 25
    beq lbl_80018680
    li r3, -0x2
    b lbl_80018CB8
lbl_80018680:
    rlwinm. r0, r5, 0, 16, 16
    beq lbl_80018690
    li r3, -0x2
    b lbl_80018CB8
lbl_80018690:
    rlwinm. r0, r5, 0, 12, 12
    beq lbl_800186A8
    cmplwi r4, 0x0
    bne lbl_800186A8
    li r3, -0x2
    b lbl_80018CB8
lbl_800186A8:
    rlwinm. r0, r5, 0, 22, 22
    beq lbl_800186C0
    rlwinm. r0, r5, 0, 28, 28
    beq lbl_800186C0
    li r3, -0x2
    b lbl_80018CB8
lbl_800186C0:
    cmplwi r4, 0x0
    beq lbl_80018A24
    rlwinm r3, r5, 0, 31, 0
    addis r0, r3, 0x8000
    cmplwi r0, 0x1
    bne lbl_80018740
    rlwinm. r0, r5, 0, 20, 20
    bne lbl_80018740
    lha r0, 0x554(r29)
    cmpwi r0, 0x0
    blt lbl_80018740
    lwz r0, 0x550(r29)
    rlwinm. r0, r0, 0, 9, 9
    beq lbl_80018740
    lwz r3, 0x2b4(r29)
    lwz r0, 0x238(r29)
    cmpw r3, r0
    blt lbl_80018740
    mulli r0, r0, 0x6
    cmpw r3, r0
    bgt lbl_80018740
    mr r3, r29
    bl fn_8001B09C
    cmpwi r3, 0x0
    stw r3, lbl_80277068(r13)
    blt lbl_80018740
    lwz r0, 0x128(r29)
    clrrwi. r0, r0, 31
    beq lbl_80018CB8
    addis r3, r3, 0x1
    addi r3, r3, -0x8000
    b lbl_80018CB8
lbl_80018740:
    lha r0, 0x554(r29)
    lwz r5, 0x960(r29)
    cmpwi r0, 0x0
    blt lbl_80018800
    lis r3, 0x4
    lwz r4, 0x12c(r29)
    addi r0, r3, 0x80
    and. r0, r4, r0
    bne lbl_80018800
    rlwinm. r0, r4, 0, 28, 28
    beq lbl_80018800
    lis r3, 0x600
    lwz r4, 0x128(r5)
    addi r0, r3, 0x80
    and. r0, r4, r0
    beq lbl_80018800
    lwz r0, 0x550(r29)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_80018800
    lwz r3, 0x2b4(r29)
    lwz r0, 0x238(r29)
    cmpw r3, r0
    blt lbl_80018800
    mulli r0, r0, 0x6
    cmpw r3, r0
    bgt lbl_80018800
    lwz r3, 0x28c(r29)
    cmpwi r3, 0xf00
    blt lbl_80018800
    subi r3, r3, 0xf00
    li r0, 0x25
    stw r3, 0x28c(r29)
    mr r3, r29
    stw r0, lbl_8027706C(r13)
    lwz r0, 0x12c(r29)
    oris r0, r0, 0x8000
    stw r0, 0x12c(r29)
    bl fn_8002C6E0
    mr r3, r29
    bl fn_80060ABC
    mr r3, r29
    bl fn_80060AA0
    mr r3, r29
    bl fn_80060A80
    li r0, -0x1
    mr r3, r29
    stw r0, 0x24c(r29)
    bl fn_800E6A94
lbl_80018800:
    cmpwi r31, 0x0
    beq lbl_80018838
    lha r0, 0x554(r29)
    cmpwi r0, 0x0
    blt lbl_80018838
    lwz r0, 0x550(r29)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_80018838
    mr r3, r29
    bl fn_8001B09C
    cmpwi r3, 0x0
    stw r3, lbl_80277068(r13)
    blt lbl_80018838
    b lbl_80018CB8
lbl_80018838:
    cmpwi r30, 0x0
    beq lbl_8001884C
    lwz r0, 0x128(r29)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_80018B80
lbl_8001884C:
    lha r4, 0x7f4(r29)
    lha r0, 0x7f6(r29)
    cmpw r4, r0
    beq lbl_80018934
    lwz r5, 0x2b4(r29)
    cmpwi r5, 0x0
    ble lbl_80018934
    slwi r6, r4, 1
    add r3, r29, r6
    lha r0, 0x7e6(r3)
    cmpw r5, r0
    blt lbl_80018934
    slwi r0, r4, 2
    add r3, r29, r0
    lwz r5, 0x7ec(r3)
    cmplwi r5, 0x0
    beq lbl_800188DC
    lwz r0, 0x0(r29)
    lwz r7, 0x12c(r29)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_800188D4
    lwz r3, 0x974(r29)
    lwz r3, 0x8(r3)
    cmplwi r3, 0x0
    beq lbl_800188D4
    lwz r4, 0x0(r3)
    lwz r3, 0x150(r4)
    rlwinm. r0, r3, 0, 24, 24
    beq lbl_800188D4
    rlwinm. r0, r3, 0, 29, 29
    bne lbl_800188D4
    lwz r0, 0x12c(r4)
    andi. r0, r0, 0x28
    or r7, r7, r0
lbl_800188D4:
    and. r0, r7, r5
    beq lbl_80018934
lbl_800188DC:
    add r3, r29, r6
    lha r0, 0x7e2(r3)
    stw r0, lbl_80277068(r13)
    lha r3, 0x7f4(r29)
    lha r0, 0x7f8(r29)
    cmpw r3, r0
    bne lbl_80018900
    li r0, -0x1
    sth r0, 0x7f8(r29)
lbl_80018900:
    lha r3, 0x7f4(r29)
    li r0, -0x1
    addi r3, r3, 0x1
    srwi r4, r3, 31
    clrlwi r3, r3, 31
    xor r3, r3, r4
    subf r3, r4, r3
    sth r3, 0x7f4(r29)
    stw r0, 0x240(r29)
    lwz r3, lbl_80277068(r13)
    addis r3, r3, 0x1
    subi r3, r3, 0x7f60
    b lbl_80018CB8
lbl_80018934:
    lwz r0, 0x2b0(r29)
    cmpwi r0, 0x0
    ble lbl_80018CB4
    lis r3, 0x4
    lwz r4, 0x12c(r29)
    addi r0, r3, 0x80
    and. r0, r4, r0
    bne lbl_80018CB4
    lwz r3, 0x138(r29)
    rlwinm. r0, r3, 0, 1, 1
    beq lbl_80018CB4
    rlwinm. r0, r3, 0, 18, 18
    bne lbl_80018CB4
    lwz r3, 0x14c(r29)
    li r4, 0x0
    rlwinm. r0, r3, 0, 24, 24
    beq lbl_800189A8
    lhz r0, 0x3c0(r29)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_8001898C
    ori r0, r3, 0x200
    stw r0, 0x14c(r29)
lbl_8001898C:
    lwz r3, 0x14c(r29)
    rlwinm. r0, r3, 0, 22, 22
    beq lbl_800189B8
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_800189B8
    li r4, 0x1
    b lbl_800189B8
lbl_800189A8:
    lhz r0, 0x3c0(r29)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_800189B8
    li r4, 0x1
lbl_800189B8:
    cmpwi r4, 0x1
    bne lbl_80018CB4
    mr r3, r29
    bl fn_8002C6E0
    mr r3, r29
    bl fn_80060ABC
    mr r3, r29
    bl fn_80060AA0
    mr r3, r29
    bl fn_80060A80
    lwz r0, 0x128(r29)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_80018A08
    mr r3, r29
    bl unused_7
    li r3, 0xa00
    li r0, 0xb
    stw r3, 0x2ec(r29)
    stw r0, lbl_8027706C(r13)
    b lbl_80018CB4
lbl_80018A08:
    mr r3, r29
    bl unused_7
    li r3, 0xa00
    li r0, 0x1
    stw r3, 0x2ec(r29)
    stw r0, lbl_8027706C(r13)
    b lbl_80018CB4
lbl_80018A24:
    rlwinm. r0, r5, 0, 19, 19
    beq lbl_80018AFC
    rlwinm. r0, r5, 0, 27, 27
    bne lbl_80018B80
    cmplwi r3, 0x0
    bne lbl_80018CB4
    andi. r0, r5, 0x2800
    bne lbl_80018A68
    lha r0, 0x554(r29)
    cmpwi r0, 0x0
    blt lbl_80018A68
    mr r3, r29
    bl fn_8001B09C
    cmpwi r3, 0x0
    stw r3, lbl_80277068(r13)
    blt lbl_80018A68
    b lbl_80018CB8
lbl_80018A68:
    lwz r3, 0x80c(r29)
    rlwinm. r0, r3, 0, 14, 14
    beq lbl_80018A94
    lwz r0, 0x128(r29)
    andi. r0, r0, 0x2800
    bne lbl_80018CB4
    lha r3, 0x810(r29)
    li r0, -0x1
    stw r3, lbl_80277068(r13)
    sth r0, 0x810(r29)
    b lbl_80018CB4
lbl_80018A94:
    rlwinm. r0, r3, 0, 13, 13
    beq lbl_80018AB8
    lwz r0, 0x128(r29)
    andi. r0, r0, 0x2800
    cmplwi r0, 0x2000
    bne lbl_80018CB4
    li r0, -0x1
    sth r0, 0x810(r29)
    b lbl_80018CB4
lbl_80018AB8:
    lwz r0, 0x128(r29)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_80018CB4
    lwz r3, 0x110(r29)
    lfs f1, 0x174(r29)
    lwz r3, 0x3c(r3)
    lfs f0, 0x814(r29)
    lwz r3, 0x2c4(r3)
    fadds f0, f1, f0
    lfs f1, 0x60(r3)
    fcmpo cr0, f1, f0
    ble lbl_80018CB4
    lha r3, 0x810(r29)
    li r0, -0x1
    stw r3, lbl_80277068(r13)
    sth r0, 0x810(r29)
    b lbl_80018CB4
lbl_80018AFC:
    rlwinm. r0, r5, 0, 21, 21
    beq lbl_80018B80
    rlwinm. r0, r5, 0, 28, 28
    beq lbl_80018B4C
    rlwinm. r0, r5, 0, 30, 30
    beq lbl_80018B80
    lwz r0, lbl_80277064(r13)
    clrlwi. r0, r0, 31
    beq lbl_80018B80
    lwz r3, lbl_80277060(r13)
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_80018B38
    li r0, 0x5
    stw r0, lbl_80277068(r13)
    b lbl_80018CB4
lbl_80018B38:
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_80018CB4
    li r0, 0x15
    stw r0, lbl_80277068(r13)
    b lbl_80018CB4
lbl_80018B4C:
    rlwinm. r0, r5, 0, 30, 30
    beq lbl_80018CB4
    lwz r3, lbl_80277060(r13)
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_80018B6C
    li r0, 0x1
    stw r0, lbl_80277068(r13)
    b lbl_80018CB4
lbl_80018B6C:
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_80018CB4
    li r0, 0x11
    stw r0, lbl_80277068(r13)
    b lbl_80018CB4
lbl_80018B80:
    lha r0, 0x554(r29)
    cmpwi r0, 0x0
    blt lbl_80018BA4
    mr r3, r29
    bl fn_8001B09C
    cmpwi r3, 0x0
    stw r3, lbl_80277068(r13)
    blt lbl_80018BA4
    b lbl_80018CB8
lbl_80018BA4:
    lwz r0, 0x154(r29)
    rlwinm. r0, r0, 0, 5, 5
    beq lbl_80018BEC
    lwz r0, 0x80c(r29)
    rlwinm. r0, r0, 0, 14, 14
    beq lbl_80018BEC
    lwz r0, 0x128(r29)
    andi. r0, r0, 0x2800
    bne lbl_80018BEC
    lha r3, 0x810(r29)
    li r0, -0x1
    stw r3, lbl_80277068(r13)
    sth r0, 0x810(r29)
    lwz r0, lbl_80277068(r13)
    cmpwi r0, 0x0
    blt lbl_80018BEC
    li r3, -0x2
    b lbl_80018CB8
lbl_80018BEC:
    lwz r3, lbl_80277064(r13)
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_80018C24
    lwz r3, lbl_80277060(r13)
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_80018C10
    li r0, 0x3
    stw r0, lbl_80277068(r13)
    b lbl_80018CB4
lbl_80018C10:
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_80018CB4
    li r0, 0x13
    stw r0, lbl_80277068(r13)
    b lbl_80018CB4
lbl_80018C24:
    clrlwi. r0, r3, 31
    beq lbl_80018C58
    lwz r3, lbl_80277060(r13)
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_80018C44
    li r0, 0x1
    stw r0, lbl_80277068(r13)
    b lbl_80018CB4
lbl_80018C44:
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_80018CB4
    li r0, 0x11
    stw r0, lbl_80277068(r13)
    b lbl_80018CB4
lbl_80018C58:
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_80018C8C
    lwz r3, lbl_80277060(r13)
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_80018C78
    li r0, 0x2
    stw r0, lbl_80277068(r13)
    b lbl_80018CB4
lbl_80018C78:
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_80018CB4
    li r0, 0x12
    stw r0, lbl_80277068(r13)
    b lbl_80018CB4
lbl_80018C8C:
    lwz r3, lbl_80277060(r13)
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_80018CA4
    li r0, 0x0
    stw r0, lbl_80277068(r13)
    b lbl_80018CB4
lbl_80018CA4:
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_80018CB4
    li r0, 0x10
    stw r0, lbl_80277068(r13)
lbl_80018CB4:
    li r3, -0x2
lbl_80018CB8:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void substitution_check() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r0, 0x154(r3)
    rlwinm. r0, r0, 0, 13, 13
    beq lbl_80018CFC
    li r3, -0x2
    b lbl_80018FF8
lbl_80018CFC:
    lwz r0, 0x134(r31)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_80018D10
    li r3, -0x2
    b lbl_80018FF8
lbl_80018D10:
    lwz r0, 0x140(r31)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_80018D24
    li r3, -0x2
    b lbl_80018FF8
lbl_80018D24:
    lwz r0, 0x124(r31)
    rlwinm. r0, r0, 0, 30, 30
    bne lbl_80018D54
    lwz r3, 0x260(r31)
    lwz r0, 0x27c(r31)
    cmpw r3, r0
    bgt lbl_80018D4C
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_80018D54
lbl_80018D4C:
    li r3, -0x2
    b lbl_80018FF8
lbl_80018D54:
    lhz r0, 0x3c0(r31)
    rlwinm. r0, r0, 0, 19, 20
    bne lbl_80018D68
    li r3, -0x2
    b lbl_80018FF8
lbl_80018D68:
    lwz r0, 0x854(r31)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_80018EA8
    lwz r3, 0x128(r31)
    rlwinm. r0, r3, 0, 20, 20
    beq lbl_80018E08
    lwz r3, 0x95c(r31)
    cmplwi r3, 0x0
    beq lbl_80018DE4
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_80018DA0
    stw r3, 0x40(r31)
    b lbl_80018DA8
lbl_80018DA0:
    bl fn_8004F550
    stw r3, 0x40(r31)
lbl_80018DA8:
    lwz r4, 0x40(r31)
    mr r3, r31
    bl fn_80052EA4
    stw r3, 0x9dc(r31)
    lwz r4, 0x974(r31)
    lwz r3, 0x8(r4)
    cmplwi r3, 0x0
    beq lbl_80018DE4
    lwz r0, 0x40(r31)
    lwz r3, 0x0(r3)
    stw r0, 0x40(r3)
    lwz r3, 0x8(r4)
    lwz r0, 0x9dc(r31)
    lwz r3, 0x0(r3)
    stw r0, 0x9dc(r3)
lbl_80018DE4:
    mr r4, r31
    li r3, 0x1
    bl stats_update_total_num_of_sub_jutsu
    lhz r0, 0x3c0(r31)
    extrwi r0, r0, 1, 19
    neg r3, r0
    addi r3, r3, 0xc2
    stw r3, lbl_8027706C(r13)
    b lbl_80018FF8
lbl_80018E08:
    rlwinm. r0, r3, 0, 13, 13
    bne lbl_80018FF4
    lwz r3, 0x95c(r31)
    cmplwi r3, 0x0
    beq lbl_80018E74
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_80018E30
    stw r3, 0x40(r31)
    b lbl_80018E38
lbl_80018E30:
    bl fn_8004F550
    stw r3, 0x40(r31)
lbl_80018E38:
    lwz r4, 0x40(r31)
    mr r3, r31
    bl fn_80052EA4
    stw r3, 0x9dc(r31)
    lwz r4, 0x974(r31)
    lwz r3, 0x8(r4)
    cmplwi r3, 0x0
    beq lbl_80018E74
    lwz r0, 0x40(r31)
    lwz r3, 0x0(r3)
    stw r0, 0x40(r3)
    lwz r3, 0x8(r4)
    lwz r0, 0x9dc(r31)
    lwz r3, 0x0(r3)
    stw r0, 0x9dc(r3)
lbl_80018E74:
    mr r3, r31
    li r4, -0x2d00
    bl fn_8003F1EC
    mr r4, r31
    li r3, 0x1
    bl stats_update_total_num_of_sub_jutsu
    lhz r0, 0x3c0(r31)
    li r3, 0xc2
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80018EA0
    li r3, 0xc0
lbl_80018EA0:
    stw r3, lbl_8027706C(r13)
    b lbl_80018FF8
lbl_80018EA8:
    lwz r0, 0x28c(r31)
    cmpwi r0, 0x2d00
    blt lbl_80018FF4
    lwz r3, 0x128(r31)
    rlwinm. r0, r3, 0, 20, 20
    beq lbl_80018F54
    lwz r3, 0x95c(r31)
    cmplwi r3, 0x0
    beq lbl_80018F24
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_80018EE0
    stw r3, 0x40(r31)
    b lbl_80018EE8
lbl_80018EE0:
    bl fn_8004F550
    stw r3, 0x40(r31)
lbl_80018EE8:
    lwz r4, 0x40(r31)
    mr r3, r31
    bl fn_80052EA4
    stw r3, 0x9dc(r31)
    lwz r4, 0x974(r31)
    lwz r3, 0x8(r4)
    cmplwi r3, 0x0
    beq lbl_80018F24
    lwz r0, 0x40(r31)
    lwz r3, 0x0(r3)
    stw r0, 0x40(r3)
    lwz r3, 0x8(r4)
    lwz r0, 0x9dc(r31)
    lwz r3, 0x0(r3)
    stw r0, 0x9dc(r3)
lbl_80018F24:
    mr r3, r31
    li r4, -0x2d00
    bl fn_8003F1EC
    mr r4, r31
    li r3, 0x1
    bl stats_update_total_num_of_sub_jutsu
    lhz r0, 0x3c0(r31)
    extrwi r0, r0, 1, 19
    neg r3, r0
    addi r3, r3, 0xc2
    stw r3, lbl_8027706C(r13)
    b lbl_80018FF8
lbl_80018F54:
    rlwinm. r0, r3, 0, 13, 13
    bne lbl_80018FF4
    lwz r3, 0x95c(r31)
    cmplwi r3, 0x0
    beq lbl_80018FC0
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_80018F7C
    stw r3, 0x40(r31)
    b lbl_80018F84
lbl_80018F7C:
    bl fn_8004F550
    stw r3, 0x40(r31)
lbl_80018F84:
    lwz r4, 0x40(r31)
    mr r3, r31
    bl fn_80052EA4
    stw r3, 0x9dc(r31)
    lwz r4, 0x974(r31)
    lwz r3, 0x8(r4)
    cmplwi r3, 0x0
    beq lbl_80018FC0
    lwz r0, 0x40(r31)
    lwz r3, 0x0(r3)
    stw r0, 0x40(r3)
    lwz r3, 0x8(r4)
    lwz r0, 0x9dc(r31)
    lwz r3, 0x0(r3)
    stw r0, 0x9dc(r3)
lbl_80018FC0:
    mr r3, r31
    li r4, -0x2d00
    bl fn_8003F1EC
    mr r4, r31
    li r3, 0x1
    bl stats_update_total_num_of_sub_jutsu
    lhz r0, 0x3c0(r31)
    li r3, 0xc2
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80018FEC
    li r3, 0xc0
lbl_80018FEC:
    stw r3, lbl_8027706C(r13)
    b lbl_80018FF8
lbl_80018FF4:
    li r3, -0x2
lbl_80018FF8:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8001900C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r0, 0x12c(r3)
    oris r0, r0, 0x1000
    stw r0, 0x12c(r3)
    lwz r0, 0x130(r3)
    clrlwi. r0, r0, 31
    beq lbl_80019040
    li r3, -0x2
    b lbl_8001925C
lbl_80019040:
    lfs f2, 0x1a0(r31)
    lfs f1, 0x174(r31)
    lfd f0, lbl_802784B0(r2)
    fsubs f1, f2, f1
    fcmpo cr0, f1, f0
    ble lbl_80019090
    lis r3, 0x4010
    lwz r4, 0x128(r31)
    addi r0, r3, 0x1800
    and. r0, r4, r0
    bne lbl_80019090
    lwz r4, 0x12c(r31)
    li r3, 0x22
    li r0, -0x1
    rlwinm r4, r4, 0, 4, 2
    stw r4, 0x12c(r31)
    stw r3, 0x23c(r31)
    stw r0, 0x240(r31)
    lwz r3, lbl_8027706C(r13)
    b lbl_8001925C
lbl_80019090:
    lwz r0, 0x854(r31)
    rlwinm. r0, r0, 0, 20, 20
    bne lbl_800190B8
    lwz r3, 0x128(r31)
    rlwinm. r0, r3, 0, 19, 19
    beq lbl_800190B0
    rlwinm. r0, r3, 0, 27, 27
    bne lbl_800190B8
lbl_800190B0:
    li r0, 0x1
    stw r0, lbl_8027706C(r13)
lbl_800190B8:
    lwz r0, 0x2ec(r31)
    cmpwi r0, 0x0
    ble lbl_800190CC
    lwz r3, lbl_8027706C(r13)
    b lbl_8001925C
lbl_800190CC:
    lwz r0, 0x2dc(r31)
    cmpwi r0, 0x0
    ble lbl_800190E0
    li r0, 0x0
    stw r0, 0x2dc(r31)
lbl_800190E0:
    lwz r0, 0x12c(r31)
    ori r0, r0, 0x4000
    stw r0, 0x12c(r31)
    lwz r0, 0x128(r31)
    rlwinm. r0, r0, 0, 23, 23
    bne lbl_8001910C
    mr r3, r31
    bl defense_update
    cmpwi r3, 0x0
    blt lbl_8001910C
    b lbl_8001925C
lbl_8001910C:
    lwz r0, lbl_80277064(r13)
    cmpwi r0, 0x9
    beq lbl_80019140
    bge lbl_80019134
    cmpwi r0, 0x2
    beq lbl_8001914C
    bge lbl_80019168
    cmpwi r0, 0x1
    bge lbl_80019140
    b lbl_80019168
lbl_80019134:
    cmpwi r0, 0xb
    bge lbl_80019168
    b lbl_8001914C
lbl_80019140:
    li r0, 0x2
    stw r0, lbl_8027706C(r13)
    b lbl_80019168
lbl_8001914C:
    lwz r0, 0x12c(r31)
    rlwinm. r0, r0, 0, 11, 11
    beq lbl_80019160
    li r0, -0x1
    stw r0, 0x240(r31)
lbl_80019160:
    li r0, 0x3
    stw r0, lbl_8027706C(r13)
lbl_80019168:
    lwz r0, lbl_8027705C(r13)
    cmpwi r0, 0x2
    beq lbl_80019198
    bge lbl_800191A0
    cmpwi r0, 0x1
    bge lbl_80019184
    b lbl_800191A0
lbl_80019184:
    li r3, 0x4
    li r0, 0x5
    stw r3, lbl_8027706C(r13)
    stw r0, 0x244(r31)
    b lbl_800191A0
lbl_80019198:
    li r0, 0x7
    stw r0, lbl_8027706C(r13)
lbl_800191A0:
    lwz r4, 0x154(r31)
    rlwinm. r0, r4, 0, 5, 5
    bne lbl_80019204
    lwz r3, lbl_80277064(r13)
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_80019204
    clrlwi r0, r3, 30
    cmpwi r0, 0x2
    beq lbl_800191E4
    bge lbl_800191F4
    cmpwi r0, 0x1
    bge lbl_800191D4
    b lbl_800191F4
lbl_800191D4:
    li r0, 0x13
    li r3, 0x13
    stw r0, lbl_8027706C(r13)
    b lbl_8001925C
lbl_800191E4:
    li r0, 0x13
    li r3, 0x13
    stw r0, lbl_8027706C(r13)
    b lbl_8001925C
lbl_800191F4:
    li r0, 0x13
    li r3, 0x13
    stw r0, lbl_8027706C(r13)
    b lbl_8001925C
lbl_80019204:
    rlwinm. r0, r4, 0, 12, 12
    bne lbl_80019258
    lhz r3, 0x3c0(r31)
    rlwinm. r0, r3, 0, 19, 19
    beq lbl_80019234
    mr r4, r31
    li r3, 0x1
    bl stats_update_total_num_of_sidesteps
    li r0, 0x1e
    li r3, 0x1e
    stw r0, lbl_8027706C(r13)
    b lbl_8001925C
lbl_80019234:
    rlwinm. r0, r3, 0, 20, 20
    beq lbl_80019258
    mr r4, r31
    li r3, 0x1
    bl stats_update_total_num_of_sidesteps
    li r0, 0x1f
    li r3, 0x1f
    stw r0, lbl_8027706C(r13)
    b lbl_8001925C
lbl_80019258:
    li r3, -0x2
lbl_8001925C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80019270() {
    nofralloc
    lhz r0, 0x3be(r3)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_80019284
    li r0, 0x1
    stw r0, lbl_8027706C(r13)
lbl_80019284:
    li r3, -0x2
    blr
}

asm void fn_8001928C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r3, 0x128(r3)
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_80019404
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_800193D0
    lwz r0, lbl_80277064(r13)
    cmpwi r0, 0x4
    beq lbl_800192E0
    bge lbl_800192D0
    cmpwi r0, 0x1
    beq lbl_80019330
    b lbl_80019328
lbl_800192D0:
    cmpwi r0, 0x6
    beq lbl_80019310
    bge lbl_80019328
    b lbl_800192F8
lbl_800192E0:
    lwz r0, 0x154(r31)
    rlwinm. r0, r0, 0, 5, 5
    bne lbl_80019330
    li r0, 0x1a
    stw r0, lbl_8027706C(r13)
    b lbl_80019330
lbl_800192F8:
    lwz r0, 0x154(r31)
    rlwinm. r0, r0, 0, 5, 5
    bne lbl_80019330
    li r0, 0x1b
    stw r0, lbl_8027706C(r13)
    b lbl_80019330
lbl_80019310:
    lwz r0, 0x154(r31)
    rlwinm. r0, r0, 0, 5, 5
    bne lbl_80019330
    li r0, 0x1c
    stw r0, lbl_8027706C(r13)
    b lbl_80019330
lbl_80019328:
    li r0, 0x6
    stw r0, lbl_8027706C(r13)
lbl_80019330:
    lwz r0, 0x12c(r31)
    rlwinm. r0, r0, 0, 7, 8
    beq lbl_80019344
    li r0, 0x6
    stw r0, lbl_8027706C(r13)
lbl_80019344:
    lwz r0, 0x154(r31)
    rlwinm. r0, r0, 0, 12, 12
    bne lbl_800193F4
    lwz r0, 0x1c(r31)
    cmpwi r0, 0xf
    beq lbl_800193F4
    lhz r0, 0x3c0(r31)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80019394
    mr r4, r31
    li r3, 0x1
    bl stats_update_total_num_of_sidesteps
    lwz r0, 0x1c(r31)
    cmpwi r0, 0x11
    bne lbl_8001938C
    li r0, 0x1e
    stw r0, lbl_8027706C(r13)
    b lbl_80019394
lbl_8001938C:
    li r0, 0x20
    stw r0, lbl_8027706C(r13)
lbl_80019394:
    lhz r0, 0x3c0(r31)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_800193F4
    mr r4, r31
    li r3, 0x1
    bl stats_update_total_num_of_sidesteps
    lwz r0, 0x1c(r31)
    cmpwi r0, 0x11
    bne lbl_800193C4
    li r0, 0x1f
    stw r0, lbl_8027706C(r13)
    b lbl_800193F4
lbl_800193C4:
    li r0, 0x21
    stw r0, lbl_8027706C(r13)
    b lbl_800193F4
lbl_800193D0:
    lwz r0, 0x154(r31)
    rlwinm. r0, r0, 0, 5, 5
    bne lbl_800193F4
    lwz r0, lbl_80277064(r13)
    cmpwi r0, 0x4
    beq lbl_800193EC
    b lbl_800193F4
lbl_800193EC:
    li r0, 0x13
    stw r0, lbl_8027706C(r13)
lbl_800193F4:
    lwz r0, 0x12c(r31)
    ori r0, r0, 0x4000
    stw r0, 0x12c(r31)
    b lbl_80019418
lbl_80019404:
    lwz r0, lbl_80277064(r13)
    cmpwi r0, 0x1
    beq lbl_80019418
    li r0, 0x6
    stw r0, 0x244(r31)
lbl_80019418:
    lwz r0, 0x23c(r31)
    cmpwi r0, 0x6
    bne lbl_80019438
    mr r3, r31
    bl defense_update
    cmpwi r3, 0x0
    blt lbl_80019438
    b lbl_8001943C
lbl_80019438:
    li r3, -0x2
lbl_8001943C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void set_pf_flag_normal() {
    nofralloc
    lwz r0, 0x12c(r3)
    oris r0, r0, 0x1000
    stw r0, 0x12c(r3)
    li r3, -0x2
    blr
}

asm void fn_80019464() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r0, 0x12c(r3)
    oris r0, r0, 0x1000
    stw r0, 0x12c(r3)
    lwz r0, 0x138(r3)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_800194B8
    lwz r0, lbl_80277064(r13)
    cmpwi r0, 0x1
    beq lbl_80019498
    b lbl_800194B8
lbl_80019498:
    lfs f1, 0x1c4(r3)
    lfd f0, lbl_802784B8(r2)
    fcmpo cr0, f1, f0
    ble lbl_800194B8
    li r4, 0x4
    li r0, 0x5
    stw r4, lbl_8027706C(r13)
    stw r0, 0x244(r3)
lbl_800194B8:
    bl defense_update
    cmpwi r3, 0x0
    li r0, -0x2
    blt lbl_800194CC
    mr r0, r3
lbl_800194CC:
    mr r3, r0
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800194E0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r4, 0x128(r3)
    rlwinm. r0, r4, 0, 25, 25
    bne lbl_80019588
    andi. r0, r4, 0x2800
    cmpwi r0, 0x2000
    beq lbl_8001953C
    bge lbl_80019520
    cmpwi r0, 0x800
    beq lbl_80019564
    bge lbl_80019588
    cmpwi r0, 0x0
    beq lbl_8001952C
    b lbl_80019588
lbl_80019520:
    cmpwi r0, 0x2800
    beq lbl_80019564
    b lbl_80019588
lbl_8001952C:
    lwz r0, 0x12c(r3)
    ori r0, r0, 0x4000
    stw r0, 0x12c(r3)
    b lbl_80019588
lbl_8001953C:
    lwz r0, 0x12c(r3)
    ori r0, r0, 0x4000
    stw r0, 0x12c(r3)
    lwz r0, 0x128(r3)
    rlwinm. r0, r0, 0, 23, 23
    bne lbl_80019588
    bl defense_update
    cmpwi r3, 0x0
    blt lbl_80019588
    b lbl_8001958C
lbl_80019564:
    rlwinm. r0, r4, 0, 17, 17
    bne lbl_80019588
    lwz r0, 0x12c(r3)
    ori r0, r0, 0x4000
    stw r0, 0x12c(r3)
    bl defense_update
    cmpwi r3, 0x0
    blt lbl_80019588
    b lbl_8001958C
lbl_80019588:
    li r3, -0x2
lbl_8001958C:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8001959C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r3
    lwz r0, 0x128(r3)
    rlwinm. r0, r0, 0, 4, 4
    beq lbl_800195C8
    lwz r3, lbl_8027706C(r13)
    b lbl_800199AC
lbl_800195C8:
    lwz r0, 0x12c(r30)
    ori r0, r0, 0x8000
    stw r0, 0x12c(r30)
    lwz r3, 0x2dc(r30)
    cmpwi r3, 0x0
    ble lbl_8001963C
    lwz r0, 0x238(r30)
    subf r0, r0, r3
    stw r0, 0x2dc(r30)
    lwz r0, 0x2dc(r30)
    cmpwi r0, 0x0
    bge lbl_80019600
    li r0, 0x0
    stw r0, 0x2dc(r30)
lbl_80019600:
    lhz r0, 0x3c0(r30)
    clrlwi. r0, r0, 26
    beq lbl_8001975C
    lwz r3, 0x2dc(r30)
    cmpwi r3, 0x0
    beq lbl_80019624
    lwz r0, 0x238(r30)
    subf r0, r0, r3
    stw r0, 0x2dc(r30)
lbl_80019624:
    lwz r0, 0x2dc(r30)
    cmpwi r0, 0x0
    bge lbl_8001975C
    li r0, 0x0
    stw r0, 0x2dc(r30)
    b lbl_8001975C
lbl_8001963C:
    bne lbl_8001975C
    lhz r0, 0x3be(r30)
    lwz r3, lbl_80277064(r13)
    rlwinm. r0, r0, 0, 23, 23
    mr r4, r3
    beq lbl_80019670
    rlwinm. r0, r3, 0, 29, 29
    rlwinm r4, r3, 0, 30, 27
    beq lbl_80019664
    ori r4, r4, 0x8
lbl_80019664:
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_80019670
    ori r4, r4, 0x4
lbl_80019670:
    lwz r0, 0x140(r30)
    rlwinm r0, r0, 0, 8, 6
    stw r0, 0x140(r30)
    lwz r0, 0x128(r30)
    rlwinm. r0, r0, 0, 14, 14
    beq lbl_800196F4
    cmpwi r4, 0x4
    beq lbl_800196B8
    bge lbl_800196AC
    cmpwi r4, 0x2
    beq lbl_800196DC
    bge lbl_800196E8
    cmpwi r4, 0x1
    bge lbl_800196D0
    b lbl_800196E8
lbl_800196AC:
    cmpwi r4, 0x8
    beq lbl_800196C4
    b lbl_800196E8
lbl_800196B8:
    li r0, 0x76
    stw r0, lbl_8027706C(r13)
    b lbl_8001975C
lbl_800196C4:
    li r0, 0x75
    stw r0, lbl_8027706C(r13)
    b lbl_8001975C
lbl_800196D0:
    li r0, 0x73
    stw r0, lbl_8027706C(r13)
    b lbl_8001975C
lbl_800196DC:
    li r0, 0x74
    stw r0, lbl_8027706C(r13)
    b lbl_8001975C
lbl_800196E8:
    li r0, 0x71
    stw r0, lbl_8027706C(r13)
    b lbl_8001975C
lbl_800196F4:
    cmpwi r4, 0x4
    beq lbl_80019724
    bge lbl_80019718
    cmpwi r4, 0x2
    beq lbl_80019748
    bge lbl_80019754
    cmpwi r4, 0x1
    bge lbl_8001973C
    b lbl_80019754
lbl_80019718:
    cmpwi r4, 0x8
    beq lbl_80019730
    b lbl_80019754
lbl_80019724:
    li r0, 0x7c
    stw r0, lbl_8027706C(r13)
    b lbl_8001975C
lbl_80019730:
    li r0, 0x7b
    stw r0, lbl_8027706C(r13)
    b lbl_8001975C
lbl_8001973C:
    li r0, 0x79
    stw r0, lbl_8027706C(r13)
    b lbl_8001975C
lbl_80019748:
    li r0, 0x7a
    stw r0, lbl_8027706C(r13)
    b lbl_8001975C
lbl_80019754:
    li r0, 0x77
    stw r0, lbl_8027706C(r13)
lbl_8001975C:
    lis r4, lbl_802261D8@ha
    lis r3, 0x8000
    addi r31, r4, lbl_802261D8@l
    lwz r4, 0x8(r31)
    addi r0, r3, 0xc
    and. r0, r4, r0
    beq lbl_800197CC
    lwz r3, 0x0(r30)
    clrlwi. r0, r3, 31
    beq lbl_800199A8
    lwz r0, 0x10(r30)
    cmpwi r0, 0x0
    beq lbl_800199A8
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_800199A8
    li r0, 0x3
    mr r3, r30
    stw r0, 0x14(r1)
    addi r5, r1, 0x14
    li r4, 0x0
    li r6, 0x0
    lwz r0, 0x0(r30)
    clrrwi r0, r0, 1
    stw r0, 0x0(r30)
    bl fn_80034808
    mr r3, r30
    bl fn_800D091C
    b lbl_800199A8
lbl_800197CC:
    lwz r0, 0x34(r31)
    cmpwi r0, 0x2
    bgt lbl_800197E0
    rlwinm. r0, r4, 0, 1, 1
    beq lbl_800199A8
lbl_800197E0:
    lwz r4, 0x0(r30)
    rlwinm. r0, r4, 0, 27, 27
    beq lbl_800199A8
    lwz r0, 0x130(r30)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_800199A8
    lis r3, 0x200
    addi r0, r3, 0x1800
    and. r0, r4, r0
    bne lbl_800199A8
    lfs f0, lbl_802784C0(r2)
    li r0, 0x3
    stw r0, 0x10(r1)
    li r3, 0x300
    li r4, 0x223
    li r5, 0x7f00
    stfs f0, 0xc(r1)
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    mr r3, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    li r4, 0x0
    bl fn_80034808
    li r0, 0x96
    stw r0, 0x248(r30)
    lwz r0, 0x130(r30)
    ori r0, r0, 0x22
    stw r0, 0x130(r30)
    lwz r0, 0x130(r30)
    oris r0, r0, 0x4000
    ori r0, r0, 0x4
    stw r0, 0x130(r30)
    lwz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_80019880
    lwz r3, 0x4(r30)
    li r4, 0x0
    bl fn_800D0E24
lbl_80019880:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_800199A8
    lwz r3, 0x974(r30)
    li r5, 0x0
    lwz r30, 0x8(r3)
    cmplwi r30, 0x0
    beq lbl_800199A8
    lwz r4, 0x0(r30)
    lis r3, 0x200
    addi r0, r3, 0x1800
    lwz r3, 0x0(r4)
    and. r0, r3, r0
    beq lbl_800198E0
    lwz r0, 0x130(r4)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_800198E0
    lwz r0, 0x140(r4)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_800198E0
    lwz r0, 0x128(r4)
    rlwinm. r0, r0, 0, 11, 11
    bne lbl_800198E0
    li r5, 0x1
lbl_800198E0:
    lwz r0, 0x1c(r4)
    cmpwi r0, 0x11
    bne lbl_800198F0
    li r5, 0x1
lbl_800198F0:
    cmpwi r5, 0x0
    beq lbl_800199A8
    lwz r0, 0x150(r4)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_800199A8
    li r0, 0x3
    addi r5, r1, 0x8
    stw r0, 0x8(r1)
    addi r6, r1, 0xc
    li r4, 0x0
    lwz r3, 0x0(r30)
    bl fn_80034808
    lwz r5, 0x0(r30)
    li r4, 0x96
    li r0, -0x1
    lwz r3, 0x0(r5)
    ori r3, r3, 0x800
    stw r3, 0x0(r5)
    lwz r3, 0x0(r30)
    stw r4, 0x248(r3)
    lwz r3, 0x0(r30)
    stw r0, 0x260(r3)
    lwz r3, 0x0(r30)
    stw r0, 0x25c(r3)
    lwz r3, 0x0(r30)
    stw r0, 0x2dc(r3)
    lwz r3, 0x0(r30)
    lwz r0, 0x130(r3)
    oris r0, r0, 0x4000
    ori r0, r0, 0x4
    stw r0, 0x130(r3)
    lwz r3, 0x0(r30)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x10
    stw r0, 0x0(r3)
    lwz r3, 0x0(r30)
    lwz r0, 0x130(r3)
    ori r0, r0, 0x22
    stw r0, 0x130(r3)
    lwz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_800199A8
    lwz r3, 0x0(r30)
    li r4, 0x0
    lwz r3, 0x4(r3)
    bl fn_800D0E24
lbl_800199A8:
    li r3, -0x2
lbl_800199AC:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800199C4() {
    nofralloc
    lwz r5, 0x128(r3)
    rlwinm. r0, r5, 0, 20, 20
    bne lbl_800199D8
    lwz r3, lbl_8027706C(r13)
    blr
lbl_800199D8:
    lfs f1, 0x1dc(r3)
    lfd f0, lbl_802784C8(r2)
    fcmpo cr0, f1, f0
    bge lbl_80019A54
    rlwinm. r0, r5, 0, 14, 14
    beq lbl_80019A54
    lwz r4, 0x110(r3)
    lfd f1, lbl_802784D0(r2)
    lwz r6, 0x3c(r4)
    lfs f0, 0x174(r3)
    lwz r4, 0xc9c(r6)
    fadd f1, f1, f0
    lfs f0, 0x60(r4)
    fcmpo cr0, f0, f1
    blt lbl_80019A24
    lwz r4, 0xeb8(r6)
    lfs f0, 0x60(r4)
    fcmpo cr0, f0, f1
    bge lbl_80019A54
lbl_80019A24:
    rlwinm. r0, r5, 0, 5, 5
    beq lbl_80019A38
    lwz r3, 0x24c(r3)
    stw r3, lbl_8027706C(r13)
    blr
lbl_80019A38:
    lwz r0, 0x23c(r3)
    cmpwi r0, 0x5a
    beq lbl_80019A54
    li r0, 0x5a
    li r3, 0x5a
    stw r0, lbl_8027706C(r13)
    blr
lbl_80019A54:
    li r3, -0x2
    blr
}

asm void fn_80019A5C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r0, 0x128(r3)
    clrrwi. r0, r0, 31
    bne lbl_80019BFC
    lwz r0, 0x12c(r31)
    rlwinm. r0, r0, 0, 6, 6
    beq lbl_80019BD8
    li r4, 0x30
    li r0, -0x1
    stw r4, 0x23c(r31)
    stw r0, 0x240(r31)
    lwz r0, 0x128(r31)
    rlwinm. r0, r0, 0, 9, 9
    bne lbl_80019ACC
    lwz r5, 0x140(r31)
    rlwinm. r0, r5, 0, 20, 20
    beq lbl_80019AB8
    bl fn_8003DC28
    b lbl_80019ACC
lbl_80019AB8:
    lis r4, 0x800
    addi r0, r4, 0x4000
    and. r0, r5, r0
    beq lbl_80019ACC
    bl fn_8003DD34
lbl_80019ACC:
    lwz r0, 0x128(r31)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_80019B34
lbl_80019AD8:
    lfs f1, 0x1e0(r31)
    lfs f0, lbl_802784D8(r2)
    fcmpu cr0, f1, f0
    bne lbl_80019AF0
    lfs f0, lbl_802784DC(r2)
    stfs f0, 0x1e0(r31)
lbl_80019AF0:
    lis r3, 0x800
    lwz r4, 0x140(r31)
    addi r0, r3, 0x4000
    and. r0, r4, r0
    beq lbl_80019B10
    li r0, 0x94
    stw r0, lbl_8027706C(r13)
    b lbl_80019BD8
lbl_80019B10:
    lwz r0, 0x12c(r31)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80019B28
    li r0, 0x34
    stw r0, lbl_8027706C(r13)
    b lbl_80019BD8
lbl_80019B28:
    li r0, 0x33
    stw r0, lbl_8027706C(r13)
    b lbl_80019BD8
lbl_80019B34:
    lwz r3, 0x140(r31)
    rlwinm. r0, r3, 0, 20, 20
    beq lbl_80019B48
    rlwinm. r0, r3, 0, 12, 12
    bne lbl_80019AD8
lbl_80019B48:
    lwz r0, 0x12c(r31)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80019B98
    lfs f0, lbl_802784D8(r2)
    stfs f0, 0x1e0(r31)
    stfs f0, 0x1dc(r31)
    lwz r3, 0x140(r31)
    rlwinm. r0, r3, 0, 15, 15
    beq lbl_80019B78
    li r0, 0x38
    stw r0, lbl_8027706C(r13)
    b lbl_80019BD8
lbl_80019B78:
    rlwinm. r0, r3, 0, 13, 13
    beq lbl_80019B8C
    li r0, 0x36
    stw r0, lbl_8027706C(r13)
    b lbl_80019BD8
lbl_80019B8C:
    li r0, 0x37
    stw r0, lbl_8027706C(r13)
    b lbl_80019BD8
lbl_80019B98:
    lfs f0, lbl_802784D8(r2)
    stfs f0, 0x1e0(r31)
    stfs f0, 0x1dc(r31)
    lwz r3, 0x140(r31)
    rlwinm. r0, r3, 0, 15, 15
    beq lbl_80019BBC
    li r0, 0x32
    stw r0, lbl_8027706C(r13)
    b lbl_80019BD8
lbl_80019BBC:
    rlwinm. r0, r3, 0, 13, 13
    beq lbl_80019BD0
    li r0, 0x30
    stw r0, lbl_8027706C(r13)
    b lbl_80019BD8
lbl_80019BD0:
    li r0, 0x31
    stw r0, lbl_8027706C(r13)
lbl_80019BD8:
    lis r3, 0xfe00
    lwz r4, 0x12c(r31)
    subi r0, r3, 0x5
    mr r3, r31
    and r0, r4, r0
    stw r0, 0x12c(r31)
    bl _defense_update
    lwz r3, lbl_8027706C(r13)
    b lbl_80019C68
lbl_80019BFC:
    lis r3, 0xfe00
    lwz r4, 0x12c(r31)
    subi r0, r3, 0x5
    and r0, r4, r0
    stw r0, 0x12c(r31)
    lwz r0, 0x87c(r31)
    rlwinm r0, r0, 0, 29, 27
    stw r0, 0x87c(r31)
    lwz r0, 0x12c(r31)
    ori r0, r0, 0x1
    stw r0, 0x12c(r31)
    lwz r0, 0x130(r31)
    rlwinm. r0, r0, 0, 17, 17
    bne lbl_80019C40
    lwz r0, 0x87c(r31)
    ori r0, r0, 0x10
    stw r0, 0x87c(r31)
lbl_80019C40:
    lwz r0, 0x12c(r31)
    rlwinm. r0, r0, 0, 24, 24
    bne lbl_80019C58
    lwz r0, 0x14c(r31)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_80019C64
lbl_80019C58:
    lfs f0, lbl_802784D8(r2)
    stfs f0, 0x1f4(r31)
    stfs f0, 0x1f8(r31)
lbl_80019C64:
    li r3, -0x2
lbl_80019C68:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void get_roll() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    stw r30, 0x8(r1)
    lwz r4, 0x148(r3)
    rlwinm. r0, r4, 0, 12, 12
    bne lbl_80019CA8
    li r3, -0x2
    b lbl_80019E90
lbl_80019CA8:
    rlwinm r0, r4, 0, 13, 11
    stw r0, 0x148(r31)
    lwz r0, 0x128(r31)
    rlwinm r0, r0, 0, 18, 19
    cmplwi r0, 0x3000
    bne lbl_80019D08
    lwz r0, 0x12c(r31)
    ori r0, r0, 0x4000
    stw r0, 0x12c(r31)
    lwz r4, 0x128(r31)
    rlwinm. r0, r4, 0, 23, 23
    bne lbl_80019D08
    clrrwi. r0, r4, 31
    beq lbl_80019CF8
    andis. r0, r4, 0x1040
    beq lbl_80019D08
    bl defense_update
    cmpwi r3, 0x0
    blt lbl_80019D08
    b lbl_80019E90
lbl_80019CF8:
    bl defense_update
    cmpwi r3, 0x0
    blt lbl_80019D08
    b lbl_80019E90
lbl_80019D08:
    lwz r0, 0x134(r31)
    clrlwi. r0, r0, 31
    bne lbl_80019E8C
    lwz r3, 0x154(r31)
    rlwinm. r0, r3, 0, 14, 14
    bne lbl_80019E8C
    lwz r0, 0x128(r31)
    andi. r0, r0, 0x8800
    cmplwi r0, 0x8800
    bne lbl_80019E8C
    lwz r0, 0x140(r31)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_80019E8C
    lhz r0, 0x3c6(r31)
    rlwinm. r0, r0, 0, 26, 27
    bne lbl_80019D5C
    rlwinm. r0, r3, 0, 20, 20
    beq lbl_80019E8C
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_80019E8C
lbl_80019D5C:
    lhz r0, 0x3be(r31)
    lwz r3, lbl_80277064(r13)
    rlwinm. r0, r0, 0, 23, 23
    mr r30, r3
    beq lbl_80019D8C
    rlwinm. r0, r3, 0, 29, 29
    rlwinm r30, r3, 0, 30, 27
    beq lbl_80019D80
    ori r30, r30, 0x8
lbl_80019D80:
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_80019D8C
    ori r30, r30, 0x4
lbl_80019D8C:
    mr r3, r31
    li r4, 0xb1e
    li r5, 0x0
    bl sound_effect_randomize
    stw r3, 0x828(r31)
    li r0, 0x100
    mr r3, r31
    li r4, 0x5a0
    stw r0, 0x82c(r31)
    bl fn_8003F4D4
    lwz r0, 0x128(r31)
    ori r0, r0, 0x40
    stw r0, 0x128(r31)
    lwz r0, 0x128(r31)
    rlwinm. r0, r0, 0, 14, 14
    beq lbl_80019E2C
    lwz r0, 0x23c(r31)
    cmpwi r0, 0x46
    bne lbl_80019DE8
    li r0, 0x74
    li r3, 0x74
    stw r0, 0x24c(r31)
    b lbl_80019E90
lbl_80019DE8:
    cmpwi r30, 0x4
    beq lbl_80019E0C
    bge lbl_80019E00
    cmpwi r30, 0x2
    beq lbl_80019E1C
    b lbl_80019E24
lbl_80019E00:
    cmpwi r30, 0x8
    beq lbl_80019E14
    b lbl_80019E24
lbl_80019E0C:
    li r3, 0x76
    b lbl_80019E90
lbl_80019E14:
    li r3, 0x75
    b lbl_80019E90
lbl_80019E1C:
    li r3, 0x74
    b lbl_80019E90
lbl_80019E24:
    li r3, 0x74
    b lbl_80019E90
lbl_80019E2C:
    lwz r0, 0x23c(r31)
    cmpwi r0, 0x47
    bne lbl_80019E48
    li r0, 0x79
    li r3, 0x79
    stw r0, 0x24c(r31)
    b lbl_80019E90
lbl_80019E48:
    cmpwi r30, 0x4
    beq lbl_80019E6C
    bge lbl_80019E60
    cmpwi r30, 0x1
    beq lbl_80019E7C
    b lbl_80019E84
lbl_80019E60:
    cmpwi r30, 0x8
    beq lbl_80019E74
    b lbl_80019E84
lbl_80019E6C:
    li r3, 0x7c
    b lbl_80019E90
lbl_80019E74:
    li r3, 0x7b
    b lbl_80019E90
lbl_80019E7C:
    li r3, 0x79
    b lbl_80019E90
lbl_80019E84:
    li r3, 0x79
    b lbl_80019E90
lbl_80019E8C:
    lwz r3, 0x24c(r31)
lbl_80019E90:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void get_special_chr_action() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_80019F2C
    lis r3, 0x200
    lwz r4, 0x12c(r31)
    addi r0, r3, 0x4
    and. r0, r4, r0
    bne lbl_80019EF4
    lwz r0, 0x87c(r31)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_80019EF4
    lwz r0, 0x140(r31)
    rlwinm. r0, r0, 0, 11, 11
    beq lbl_80019F2C
lbl_80019EF4:
    lis r3, 0xfe00
    lwz r4, 0x12c(r31)
    subi r3, r3, 0x5
    li r0, 0x20d
    and r3, r4, r3
    stw r3, 0x12c(r31)
    lwz r3, 0x87c(r31)
    rlwinm r3, r3, 0, 29, 27
    stw r3, 0x87c(r31)
    lwz r3, 0x140(r31)
    rlwinm r3, r3, 0, 12, 10
    stw r3, 0x140(r31)
    stw r0, 0x830(r31)
    b lbl_80019F40
lbl_80019F2C:
    lwz r0, 0x12c(r31)
    rlwinm. r0, r0, 0, 5, 5
    bne lbl_80019F40
    li r3, -0x2
    b lbl_8001A8AC
lbl_80019F40:
    lwz r4, 0x12c(r31)
    lis r3, 0xfff8
    subi r0, r3, 0x1001
    rlwinm r3, r4, 0, 6, 4
    stw r3, 0x12c(r31)
    lwz r3, 0x148(r31)
    and r0, r3, r0
    stw r0, 0x148(r31)
    lwz r3, 0x0(r31)
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_80019FBC
    rlwinm. r0, r3, 0, 7, 7
    beq lbl_80019FBC
    rlwinm. r0, r3, 0, 3, 3
    beq lbl_80019FBC
    rlwinm r0, r3, 0, 4, 2
    stw r0, 0x0(r31)
    lwz r0, 0x1c(r31)
    cmpwi r0, 0xf
    bne lbl_80019FBC
    lwz r0, 0x12c(r31)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_80019FAC
    lis r3, 0x8
    addi r0, r3, 0x841
    stw r0, 0x140(r31)
    b lbl_80019FB4
lbl_80019FAC:
    li r0, 0x41
    stw r0, 0x140(r31)
lbl_80019FB4:
    li r0, 0x0
    stw r0, 0x144(r31)
lbl_80019FBC:
    lwz r5, 0x140(r31)
    rlwinm. r0, r5, 0, 7, 7
    bne lbl_8001A0D0
    lwz r0, 0x154(r31)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_80019FEC
    lwz r0, 0x13c(r31)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_80019FEC
    lwz r0, 0x854(r31)
    rlwinm. r0, r0, 0, 18, 18
    beq lbl_8001A0D0
lbl_80019FEC:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_8001A0D0
    lwz r0, 0x128(r31)
    rlwinm. r0, r0, 0, 16, 16
    bne lbl_8001A0D0
    lwz r4, 0x13c(r31)
    lis r3, 0x800
    addi r0, r3, 0x6d00
    rlwinm. r4, r4, 0, 26, 26
    and r0, r5, r0
    beq lbl_8001A024
    addi r0, r3, 0x4500
    and r0, r5, r0
lbl_8001A024:
    cmplwi r0, 0x0
    bne lbl_8001A0D0
    lwz r0, 0x144(r31)
    andi. r0, r0, 0x3e7
    bne lbl_8001A0D0
    lwz r0, 0x87c(r31)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_8001A05C
    lwz r4, 0x830(r31)
    li r3, 0x300
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
lbl_8001A05C:
    lwz r3, 0x87c(r31)
    li r0, 0xa
    lfs f0, lbl_802784D8(r2)
    rlwinm r3, r3, 0, 30, 28
    stw r3, 0x87c(r31)
    stfs f0, 0x1f4(r31)
    stfs f0, 0x1f8(r31)
    stw r0, 0x86c(r31)
    lwz r0, 0x1c(r31)
    cmpwi r0, 0x12
    beq lbl_8001A08C
    b lbl_8001A098
lbl_8001A08C:
    lis r3, 0xc896
    addi r0, r3, 0x64ff
    stw r0, 0x988(r31)
lbl_8001A098:
    lis r3, 0xc800
    li r6, 0xff
    addi r0, r3, 0xff
    li r5, 0xf
    stw r0, 0x988(r31)
    li r4, 0x0
    li r0, 0x1
    li r3, -0x2
    stw r6, 0x98c(r31)
    stw r5, 0x998(r31)
    stw r4, 0x994(r31)
    stw r0, 0x99c(r31)
    stw r4, 0x9a0(r31)
    b lbl_8001A8AC
lbl_8001A0D0:
    li r0, -0x1
    mr r3, r31
    stw r0, 0x240(r31)
    bl unused_7
    mr r3, r31
    bl fn_80060ABC
    mr r3, r31
    li r4, -0x100
    li r5, 0x0
    bl fn_80017664
    lwz r4, 0x140(r31)
    rlwinm. r0, r4, 0, 10, 10
    beq lbl_8001A138
    lwz r3, 0x128(r31)
    rlwinm. r0, r3, 0, 14, 14
    beq lbl_8001A120
    li r0, 0x69
    li r3, 0x69
    stw r0, lbl_8027706C(r13)
    b lbl_8001A8AC
lbl_8001A120:
    rlwinm. r0, r3, 0, 15, 15
    beq lbl_8001A138
    li r0, 0x6a
    li r3, 0x6a
    stw r0, lbl_8027706C(r13)
    b lbl_8001A8AC
lbl_8001A138:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_8001A288
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_8001A164
    lwz r0, 0x140(r31)
    mr r3, r31
    oris r0, r0, 0x8
    stw r0, 0x140(r31)
    bl calculate_air_fall_1
    b lbl_8001A38C
lbl_8001A164:
    rlwinm. r0, r4, 0, 23, 23
    beq lbl_8001A184
    lwz r0, 0x140(r31)
    mr r3, r31
    oris r0, r0, 0x8
    stw r0, 0x140(r31)
    bl calculate_air_fall_1
    b lbl_8001A38C
lbl_8001A184:
    rlwinm. r0, r4, 0, 18, 18
    beq lbl_8001A1A4
    lwz r0, 0x140(r31)
    mr r3, r31
    oris r0, r0, 0x8
    stw r0, 0x140(r31)
    bl fn_8003DE2C
    b lbl_8001A38C
lbl_8001A1A4:
    rlwinm. r0, r4, 0, 21, 21
    beq lbl_8001A1C4
    lwz r0, 0x140(r31)
    mr r3, r31
    oris r0, r0, 0x8
    stw r0, 0x140(r31)
    bl fn_8003DDB0
    b lbl_8001A38C
lbl_8001A1C4:
    lis r3, 0x800
    addi r0, r3, 0x4000
    and. r0, r4, r0
    beq lbl_8001A1EC
    lwz r0, 0x140(r31)
    mr r3, r31
    oris r0, r0, 0x8
    stw r0, 0x140(r31)
    bl fn_8003DD34
    b lbl_8001A38C
lbl_8001A1EC:
    lwz r0, 0x144(r31)
    rlwinm. r0, r0, 0, 29, 30
    beq lbl_8001A208
    lwz r0, 0x140(r31)
    oris r0, r0, 0x8
    stw r0, 0x140(r31)
    b lbl_8001A38C
lbl_8001A208:
    li r0, -0x1
    stw r0, 0x240(r31)
    lwz r0, 0x128(r31)
    rlwinm. r0, r0, 0, 20, 20
    bne lbl_8001A22C
    li r0, 0x6c
    stw r0, 0x24c(r31)
    stw r0, lbl_8027706C(r13)
    b lbl_8001A280
lbl_8001A22C:
    lwz r3, 0x140(r31)
    li r0, -0x362
    rlwinm r3, r3, 0, 23, 21
    stw r3, 0x140(r31)
    lwz r3, 0x144(r31)
    and r0, r3, r0
    stw r0, 0x144(r31)
    lwz r0, 0x140(r31)
    oris r0, r0, 0x8
    ori r0, r0, 0x880
    stw r0, 0x140(r31)
    lwz r0, 0x95c(r31)
    cmplwi r0, 0x0
    beq lbl_8001A26C
    mr r3, r0
    b lbl_8001A270
lbl_8001A26C:
    lwz r3, 0x40(r31)
lbl_8001A270:
    mr r4, r31
    bl calculate_air_fall_2
    li r0, 0x5b
    stw r0, lbl_8027706C(r13)
lbl_8001A280:
    lwz r3, lbl_8027706C(r13)
    b lbl_8001A8AC
lbl_8001A288:
    rlwinm. r0, r4, 0, 23, 23
    bne lbl_8001A2A0
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_8001A2AC
    rlwinm. r0, r4, 0, 12, 12
    beq lbl_8001A2AC
lbl_8001A2A0:
    mr r3, r31
    bl calculate_air_fall_1
    b lbl_8001A304
lbl_8001A2AC:
    rlwinm. r0, r4, 0, 18, 18
    beq lbl_8001A2C8
    rlwinm. r0, r4, 0, 12, 12
    beq lbl_8001A2C8
    mr r3, r31
    bl fn_8003DE2C
    b lbl_8001A304
lbl_8001A2C8:
    rlwinm. r0, r4, 0, 21, 21
    beq lbl_8001A2E4
    rlwinm. r0, r4, 0, 12, 12
    beq lbl_8001A2E4
    mr r3, r31
    bl fn_8003DDB0
    b lbl_8001A304
lbl_8001A2E4:
    lis r3, 0x800
    addi r0, r3, 0x4000
    and. r0, r4, r0
    beq lbl_8001A304
    rlwinm. r0, r4, 0, 12, 12
    beq lbl_8001A304
    mr r3, r31
    bl fn_8003DD34
lbl_8001A304:
    lwz r0, 0x128(r31)
    clrrwi. r0, r0, 31
    bne lbl_8001A338
    lwz r0, 0x124(r31)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8001A338
    lfs f0, 0x1f4(r31)
    lfs f1, lbl_802784E0(r2)
    fmuls f0, f0, f1
    stfs f0, 0x1f4(r31)
    lfs f0, 0x1e8(r31)
    fmuls f0, f0, f1
    stfs f0, 0x1e8(r31)
lbl_8001A338:
    lfs f0, lbl_802784D8(r2)
    lfs f1, 0x1f4(r31)
    fcmpu cr0, f0, f1
    beq lbl_8001A354
    fcmpo cr0, f1, f0
    bge lbl_8001A354
    stfs f0, 0x1f4(r31)
lbl_8001A354:
    lwz r0, 0x140(r31)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_8001A368
    lfs f0, lbl_802784D8(r2)
    stfs f0, 0x1f4(r31)
lbl_8001A368:
    lwz r0, 0x88c(r31)
    cmpwi r0, -0xb6
    bge lbl_8001A38C
    cmpwi r0, -0x7f49
    ble lbl_8001A38C
    lfs f1, 0x1e8(r31)
    lfs f0, lbl_802784E4(r2)
    fmuls f0, f1, f0
    stfs f0, 0x1e8(r31)
lbl_8001A38C:
    lwz r3, 0x140(r31)
    rlwinm. r0, r3, 0, 11, 11
    beq lbl_8001A410
    lwz r0, 0x128(r31)
    rlwinm. r0, r0, 0, 20, 20
    bne lbl_8001A3B0
    lwz r0, 0x12c(r31)
    rlwinm. r0, r0, 0, 13, 13
    beq lbl_8001A3DC
lbl_8001A3B0:
    mr r3, r31
    bl calculate_air_fall_1
    lwz r0, 0x140(r31)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_8001A3D0
    li r0, 0x64
    stw r0, lbl_8027706C(r13)
    b lbl_8001A408
lbl_8001A3D0:
    li r0, 0x65
    stw r0, lbl_8027706C(r13)
    b lbl_8001A408
lbl_8001A3DC:
    rlwinm. r0, r3, 0, 23, 23
    bne lbl_8001A3F4
    rlwinm. r0, r3, 0, 20, 20
    beq lbl_8001A400
    rlwinm. r0, r3, 0, 12, 12
    beq lbl_8001A400
lbl_8001A3F4:
    li r0, 0x65
    stw r0, lbl_8027706C(r13)
    b lbl_8001A408
lbl_8001A400:
    li r0, 0x6b
    stw r0, lbl_8027706C(r13)
lbl_8001A408:
    lwz r3, lbl_8027706C(r13)
    b lbl_8001A8AC
lbl_8001A410:
    clrlwi r0, r3, 30
    cmplwi r0, 0x2
    bne lbl_8001A434
    lhz r0, 0x3ca(r31)
    rlwinm. r0, r0, 0, 30, 30
    bne lbl_8001A434
    li r0, 0x45
    stw r0, lbl_8027706C(r13)
    b lbl_8001A4A0
lbl_8001A434:
    lwz r0, 0x128(r31)
    rlwinm. r0, r0, 0, 26, 27
    beq lbl_8001A468
    rlwinm. r0, r3, 0, 15, 15
    beq lbl_8001A454
    li r0, 0x44
    stw r0, lbl_8027706C(r13)
    b lbl_8001A4A0
lbl_8001A454:
    rlwinm. r0, r3, 0, 13, 14
    beq lbl_8001A4A0
    li r0, 0x43
    stw r0, lbl_8027706C(r13)
    b lbl_8001A4A0
lbl_8001A468:
    rlwinm. r0, r3, 0, 15, 15
    beq lbl_8001A47C
    li r0, 0x42
    stw r0, lbl_8027706C(r13)
    b lbl_8001A4A0
lbl_8001A47C:
    rlwinm. r0, r3, 0, 14, 14
    beq lbl_8001A490
    li r0, 0x41
    stw r0, lbl_8027706C(r13)
    b lbl_8001A4A0
lbl_8001A490:
    rlwinm. r0, r3, 0, 13, 13
    beq lbl_8001A4A0
    li r0, 0x40
    stw r0, lbl_8027706C(r13)
lbl_8001A4A0:
    lwz r3, 0x140(r31)
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_8001A51C
    lwz r0, 0x12c(r31)
    rlwinm. r0, r0, 0, 11, 11
    beq lbl_8001A4EC
    rlwinm r0, r3, 0, 28, 29
    cmpwi r0, 0x8
    beq lbl_8001A4D4
    bge lbl_8001A51C
    cmpwi r0, 0x4
    beq lbl_8001A4E0
    b lbl_8001A51C
lbl_8001A4D4:
    li r0, 0x59
    stw r0, lbl_8027706C(r13)
    b lbl_8001A51C
lbl_8001A4E0:
    li r0, 0x58
    stw r0, lbl_8027706C(r13)
    b lbl_8001A51C
lbl_8001A4EC:
    rlwinm r0, r3, 0, 28, 29
    cmpwi r0, 0x8
    beq lbl_8001A514
    bge lbl_8001A51C
    cmpwi r0, 0x4
    beq lbl_8001A508
    b lbl_8001A51C
lbl_8001A508:
    li r0, 0x59
    stw r0, lbl_8027706C(r13)
    b lbl_8001A51C
lbl_8001A514:
    li r0, 0x58
    stw r0, lbl_8027706C(r13)
lbl_8001A51C:
    lwz r3, 0x140(r31)
    rlwinm. r0, r3, 0, 22, 22
    beq lbl_8001A54C
    clrlwi r0, r3, 30
    cmpwi r0, 0x2
    beq lbl_8001A538
    b lbl_8001A544
lbl_8001A538:
    li r0, 0x53
    stw r0, lbl_8027706C(r13)
    b lbl_8001A54C
lbl_8001A544:
    li r0, 0x4f
    stw r0, lbl_8027706C(r13)
lbl_8001A54C:
    lwz r0, 0x144(r31)
    clrlwi. r0, r0, 31
    beq lbl_8001A560
    li r0, 0x4e
    stw r0, lbl_8027706C(r13)
lbl_8001A560:
    lwz r0, 0x144(r31)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_8001A574
    li r0, 0x52
    stw r0, lbl_8027706C(r13)
lbl_8001A574:
    lwz r0, 0x144(r31)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8001A588
    li r0, 0x4d
    stw r0, lbl_8027706C(r13)
lbl_8001A588:
    lwz r0, 0x144(r31)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8001A59C
    li r0, 0x4c
    stw r0, lbl_8027706C(r13)
lbl_8001A59C:
    lwz r0, 0x144(r31)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_8001A5B0
    li r0, 0x4b
    stw r0, lbl_8027706C(r13)
lbl_8001A5B0:
    lwz r0, 0x144(r31)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_8001A5C4
    li r0, 0x5d
    stw r0, lbl_8027706C(r13)
lbl_8001A5C4:
    lwz r0, 0x144(r31)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_8001A5D8
    li r0, 0x48
    stw r0, lbl_8027706C(r13)
lbl_8001A5D8:
    lwz r0, 0x144(r31)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_8001A5EC
    li r0, 0x61
    stw r0, lbl_8027706C(r13)
lbl_8001A5EC:
    lwz r3, 0x140(r31)
    rlwinm. r0, r3, 0, 21, 21
    beq lbl_8001A68C
    rlwinm. r0, r3, 0, 12, 12
    beq lbl_8001A628
    clrlwi r0, r3, 30
    cmpwi r0, 0x2
    beq lbl_8001A610
    b lbl_8001A61C
lbl_8001A610:
    li r0, 0x51
    stw r0, lbl_8027706C(r13)
    b lbl_8001A68C
lbl_8001A61C:
    li r0, 0x50
    stw r0, lbl_8027706C(r13)
    b lbl_8001A68C
lbl_8001A628:
    rlwinm r0, r3, 0, 28, 29
    cmpwi r0, 0x8
    beq lbl_8001A650
    bge lbl_8001A658
    cmpwi r0, 0x4
    beq lbl_8001A644
    b lbl_8001A658
lbl_8001A644:
    li r0, 0x84
    stw r0, lbl_8027706C(r13)
    b lbl_8001A658
lbl_8001A650:
    li r0, 0x85
    stw r0, lbl_8027706C(r13)
lbl_8001A658:
    lwz r0, 0x140(r31)
    clrlwi r0, r0, 30
    cmpwi r0, 0x2
    beq lbl_8001A684
    bge lbl_8001A68C
    cmpwi r0, 0x1
    bge lbl_8001A678
    b lbl_8001A68C
lbl_8001A678:
    li r0, 0x88
    stw r0, lbl_8027706C(r13)
    b lbl_8001A68C
lbl_8001A684:
    li r0, 0x89
    stw r0, lbl_8027706C(r13)
lbl_8001A68C:
    lwz r3, 0x140(r31)
    rlwinm. r0, r3, 0, 20, 20
    beq lbl_8001A6D0
    rlwinm. r0, r3, 0, 12, 12
    beq lbl_8001A6AC
    li r0, 0x5b
    stw r0, lbl_8027706C(r13)
    b lbl_8001A6D0
lbl_8001A6AC:
    clrlwi r0, r3, 30
    cmpwi r0, 0x2
    beq lbl_8001A6BC
    b lbl_8001A6C8
lbl_8001A6BC:
    li r0, 0x82
    stw r0, lbl_8027706C(r13)
    b lbl_8001A6D0
lbl_8001A6C8:
    li r0, 0x80
    stw r0, lbl_8027706C(r13)
lbl_8001A6D0:
    lwz r3, 0x140(r31)
    rlwinm. r0, r3, 0, 19, 19
    beq lbl_8001A720
    rlwinm r0, r3, 0, 28, 29
    cmpwi r0, 0x8
    beq lbl_8001A704
    bge lbl_8001A70C
    cmpwi r0, 0x4
    beq lbl_8001A6F8
    b lbl_8001A70C
lbl_8001A6F8:
    li r0, 0x5f
    stw r0, lbl_8027706C(r13)
    b lbl_8001A70C
lbl_8001A704:
    li r0, 0x5e
    stw r0, lbl_8027706C(r13)
lbl_8001A70C:
    lwz r0, 0x12c(r31)
    rlwinm. r0, r0, 0, 11, 11
    beq lbl_8001A720
    li r0, 0x53
    stw r0, lbl_8027706C(r13)
lbl_8001A720:
    lwz r3, 0x140(r31)
    rlwinm. r0, r3, 0, 18, 18
    beq lbl_8001A7E8
    rlwinm. r0, r3, 0, 12, 12
    beq lbl_8001A784
    rlwinm r0, r3, 0, 28, 29
    cmpwi r0, 0x8
    beq lbl_8001A75C
    bge lbl_8001A764
    cmpwi r0, 0x4
    beq lbl_8001A750
    b lbl_8001A764
lbl_8001A750:
    li r0, 0x55
    stw r0, lbl_8027706C(r13)
    b lbl_8001A764
lbl_8001A75C:
    li r0, 0x56
    stw r0, lbl_8027706C(r13)
lbl_8001A764:
    lwz r0, 0x140(r31)
    clrlwi r0, r0, 30
    cmpwi r0, 0x1
    beq lbl_8001A778
    b lbl_8001A7E8
lbl_8001A778:
    li r0, 0x60
    stw r0, lbl_8027706C(r13)
    b lbl_8001A7E8
lbl_8001A784:
    rlwinm r0, r3, 0, 28, 29
    cmpwi r0, 0x8
    beq lbl_8001A7AC
    bge lbl_8001A7B4
    cmpwi r0, 0x4
    beq lbl_8001A7A0
    b lbl_8001A7B4
lbl_8001A7A0:
    li r0, 0x87
    stw r0, lbl_8027706C(r13)
    b lbl_8001A7B4
lbl_8001A7AC:
    li r0, 0x86
    stw r0, lbl_8027706C(r13)
lbl_8001A7B4:
    lwz r0, 0x140(r31)
    clrlwi r0, r0, 30
    cmpwi r0, 0x2
    beq lbl_8001A7E0
    bge lbl_8001A7E8
    cmpwi r0, 0x1
    bge lbl_8001A7D4
    b lbl_8001A7E8
lbl_8001A7D4:
    li r0, 0x8c
    stw r0, lbl_8027706C(r13)
    b lbl_8001A7E8
lbl_8001A7E0:
    li r0, 0x8d
    stw r0, lbl_8027706C(r13)
lbl_8001A7E8:
    lwz r3, 0x140(r31)
    rlwinm. r0, r3, 0, 17, 17
    beq lbl_8001A848
    rlwinm. r0, r3, 0, 12, 12
    beq lbl_8001A824
    clrlwi r0, r3, 30
    cmpwi r0, 0x2
    beq lbl_8001A80C
    b lbl_8001A818
lbl_8001A80C:
    li r0, 0x57
    stw r0, lbl_8027706C(r13)
    b lbl_8001A848
lbl_8001A818:
    li r0, 0x54
    stw r0, lbl_8027706C(r13)
    b lbl_8001A848
lbl_8001A824:
    clrlwi r0, r3, 30
    cmpwi r0, 0x2
    beq lbl_8001A834
    b lbl_8001A840
lbl_8001A834:
    li r0, 0x83
    stw r0, lbl_8027706C(r13)
    b lbl_8001A848
lbl_8001A840:
    li r0, 0x81
    stw r0, lbl_8027706C(r13)
lbl_8001A848:
    lwz r3, 0x140(r31)
    rlwinm. r0, r3, 0, 4, 4
    beq lbl_8001A8A8
    rlwinm. r0, r3, 0, 12, 12
    beq lbl_8001A884
    clrlwi r0, r3, 30
    cmpwi r0, 0x2
    beq lbl_8001A86C
    b lbl_8001A878
lbl_8001A86C:
    li r0, 0x91
    stw r0, lbl_8027706C(r13)
    b lbl_8001A8A8
lbl_8001A878:
    li r0, 0x90
    stw r0, lbl_8027706C(r13)
    b lbl_8001A8A8
lbl_8001A884:
    clrlwi r0, r3, 30
    cmpwi r0, 0x2
    beq lbl_8001A894
    b lbl_8001A8A0
lbl_8001A894:
    li r0, 0x83
    stw r0, lbl_8027706C(r13)
    b lbl_8001A8A8
lbl_8001A8A0:
    li r0, 0x81
    stw r0, lbl_8027706C(r13)
lbl_8001A8A8:
    lwz r3, lbl_8027706C(r13)
lbl_8001A8AC:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void throw_check() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r5, 0x148(r3)
    rlwinm. r0, r5, 0, 9, 9
    beq lbl_8001A950
    rlwinm r0, r5, 0, 10, 8
    lis r5, 0xfff8
    stw r0, 0x148(r31)
    lis r4, 0xfe00
    subi r5, r5, 0x1001
    li r0, -0x1
    lwz r6, 0x148(r31)
    subi r4, r4, 0x5
    and r5, r6, r5
    stw r5, 0x148(r31)
    lwz r5, 0x12c(r31)
    and r4, r5, r4
    stw r4, 0x12c(r31)
    lwz r4, 0x0(r31)
    rlwinm r4, r4, 0, 7, 5
    stw r4, 0x0(r31)
    lha r4, 0x800(r31)
    stw r4, lbl_80277068(r13)
    sth r0, 0x800(r31)
    sth r0, 0x808(r31)
    bl fn_80060ABC
    mr r3, r31
    bl fn_8002C6E0
    li r0, 0x0
    stw r0, 0x22c(r31)
    lwz r3, lbl_80277068(r13)
    addi r3, r3, 0x20a0
    b lbl_8001ABCC
lbl_8001A950:
    rlwinm. r0, r5, 0, 8, 8
    beq lbl_8001A9E0
    li r5, 0x0
    lis r4, 0xfff8
    stw r5, 0x2f4(r31)
    subi r0, r4, 0x1001
    stw r5, 0x2f8(r31)
    stw r5, 0x96c(r31)
    lwz r4, 0x148(r31)
    rlwinm r4, r4, 0, 9, 7
    stw r4, 0x148(r31)
    lwz r4, 0x148(r31)
    and r0, r4, r0
    stw r0, 0x148(r31)
    lwz r0, 0x0(r31)
    rlwinm r0, r0, 0, 7, 5
    stw r0, 0x0(r31)
    lwz r0, 0x148(r31)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_8001A9B0
    li r4, 0x0
    li r5, 0x0
    bl fn_8001ADA4
    b lbl_8001A9BC
lbl_8001A9B0:
    bl fn_80060ABC
    mr r3, r31
    bl fn_8002C6E0
lbl_8001A9BC:
    mr r3, r31
    li r4, -0xa
    li r5, 0x0
    bl fn_80017664
    li r0, 0x0
    stw r0, 0x22c(r31)
    lha r3, 0x80a(r31)
    addi r3, r3, 0x10f0
    b lbl_8001ABCC
lbl_8001A9E0:
    rlwinm. r0, r5, 0, 23, 23
    beq lbl_8001AA2C
    rlwinm r0, r5, 0, 24, 22
    stw r0, 0x148(r31)
    lwz r0, 0x12c(r31)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_8001AA14
    lwz r0, 0x958(r31)
    cmplwi r0, 0x0
    beq lbl_8001AA0C
    bl calculate_air_fall_1
lbl_8001AA0C:
    li r3, 0x80
    b lbl_8001ABCC
lbl_8001AA14:
    lwz r0, 0x0(r31)
    li r3, 0x40
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_8001ABCC
    li r3, 0x6c
    b lbl_8001ABCC
lbl_8001AA2C:
    lwz r4, 0x128(r31)
    rlwinm. r0, r4, 0, 1, 1
    beq lbl_8001AAD4
    rlwinm. r0, r5, 0, 5, 5
    beq lbl_8001AA70
    rlwinm r0, r5, 0, 6, 4
    stw r0, 0x148(r31)
    lwz r0, 0x238(r31)
    mulli r0, r0, 0xa
    stw r0, 0x2ec(r31)
    bl fn_80060ABC
    mr r3, r31
    bl fn_80060AA0
    mr r3, r31
    bl fn_80060A80
    li r3, 0x7f
    b lbl_8001ABCC
lbl_8001AA70:
    rlwinm. r0, r5, 0, 12, 12
    beq lbl_8001AA8C
    rlwinm r0, r5, 0, 13, 11
    stw r0, 0x148(r31)
    lwz r3, 0x24c(r31)
    stw r3, lbl_8027706C(r13)
    b lbl_8001ABCC
lbl_8001AA8C:
    lwz r3, 0x12c(r31)
    rlwinm. r0, r3, 0, 5, 5
    beq lbl_8001AACC
    lwz r0, 0x138(r31)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8001AABC
    rlwinm r0, r3, 0, 6, 4
    stw r0, 0x12c(r31)
    lwz r0, 0x87c(r31)
    rlwinm r0, r0, 0, 30, 28
    stw r0, 0x87c(r31)
    b lbl_8001AACC
lbl_8001AABC:
    rlwinm r0, r4, 0, 2, 0
    li r3, -0x2
    stw r0, 0x128(r31)
    b lbl_8001ABCC
lbl_8001AACC:
    lwz r3, 0x23c(r31)
    b lbl_8001ABCC
lbl_8001AAD4:
    rlwinm. r0, r4, 0, 11, 11
    beq lbl_8001ABB8
    lwz r3, 0x2f8(r31)
    cmpwi r3, 0x0
    beq lbl_8001AB04
    subi r0, r3, 0x100
    stw r0, 0x2f8(r31)
    lwz r0, 0x2f8(r31)
    cmpwi r0, 0x0
    bge lbl_8001AB04
    li r0, 0x0
    stw r0, 0x2f8(r31)
lbl_8001AB04:
    lwz r3, 0x148(r31)
    rlwinm. r0, r3, 0, 5, 5
    beq lbl_8001AB44
    rlwinm r0, r3, 0, 6, 4
    mr r3, r31
    stw r0, 0x148(r31)
    lwz r0, 0x238(r31)
    mulli r0, r0, 0xa
    stw r0, 0x2ec(r31)
    bl fn_80060ABC
    mr r3, r31
    bl fn_80060AA0
    mr r3, r31
    bl fn_80060A80
    li r3, 0x7e
    b lbl_8001ABCC
lbl_8001AB44:
    rlwinm. r0, r3, 0, 12, 12
    beq lbl_8001AB60
    rlwinm r0, r3, 0, 13, 11
    stw r0, 0x148(r31)
    lwz r3, 0x24c(r31)
    stw r3, lbl_8027706C(r13)
    b lbl_8001ABCC
lbl_8001AB60:
    lwz r0, 0x12c(r31)
    rlwinm. r0, r0, 0, 5, 5
    beq lbl_8001ABB0
    lwz r0, 0x140(r31)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_8001AB9C
    mr r3, r31
    bl fn_8003A138
    lwz r0, 0x12c(r31)
    rlwinm r0, r0, 0, 6, 4
    stw r0, 0x12c(r31)
    lwz r0, 0x87c(r31)
    rlwinm r0, r0, 0, 30, 28
    stw r0, 0x87c(r31)
    b lbl_8001ABB0
lbl_8001AB9C:
    lwz r0, 0x128(r31)
    li r3, -0x2
    rlwinm r0, r0, 0, 12, 10
    stw r0, 0x128(r31)
    b lbl_8001ABCC
lbl_8001ABB0:
    lwz r3, 0x23c(r31)
    b lbl_8001ABCC
lbl_8001ABB8:
    lis r4, 0xffc0
    li r3, -0x2
    subi r0, r4, 0x101
    and r0, r5, r0
    stw r0, 0x148(r31)
lbl_8001ABCC:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void defense_update() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl _defense_update
    lwz r0, 0x14(r1)
    li r3, -0x1
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void _defense_update() {
    nofralloc
    lhz r0, 0x3be(r3)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_8001AC80
    lwz r0, 0x130(r3)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_8001AC80
    lwz r4, 0x12c(r3)
    rlwinm. r0, r4, 0, 19, 19
    beq lbl_8001AC80
    lwz r0, 0x128(r3)
    rlwinm. r0, r0, 0, 22, 22
    bne lbl_8001AC80
    lwz r0, lbl_80277064(r13)
    rlwinm. r5, r0, 0, 30, 30
    beq lbl_8001AC70
    lwz r0, 0x124(r3)
    clrlwi. r0, r0, 31
    bne lbl_8001AC54
    cmpwi r5, 0x0
    beq lbl_8001AC60
lbl_8001AC54:
    lwz r0, 0x12c(r3)
    ori r0, r0, 0x2
    stw r0, 0x12c(r3)
lbl_8001AC60:
    lwz r0, 0x12c(r3)
    ori r0, r0, 0x1
    stw r0, 0x12c(r3)
    b lbl_8001AC80
lbl_8001AC70:
    clrlwi. r0, r0, 31
    bne lbl_8001AC80
    ori r0, r4, 0x1
    stw r0, 0x12c(r3)
lbl_8001AC80:
    lhz r0, 0x3be(r3)
    rlwinm. r0, r0, 0, 21, 21
    beqlr
    lwz r4, 0x130(r3)
    rlwinm. r0, r4, 0, 7, 7
    bnelr
    rlwinm. r0, r4, 0, 17, 17
    bnelr
    lwz r0, 0x12c(r3)
    rlwinm. r0, r0, 0, 19, 19
    beqlr
    lwz r0, 0x128(r3)
    rlwinm. r0, r0, 0, 22, 22
    bnelr
    lwz r0, lbl_80277064(r13)
    rlwinm. r4, r0, 0, 30, 30
    beq lbl_8001ACF4
    lwz r0, 0x124(r3)
    clrlwi. r0, r0, 31
    bne lbl_8001ACD8
    cmpwi r4, 0x0
    beq lbl_8001ACE4
lbl_8001ACD8:
    lwz r0, 0x87c(r3)
    ori r0, r0, 0x10
    stw r0, 0x87c(r3)
lbl_8001ACE4:
    lwz r0, 0x87c(r3)
    ori r0, r0, 0x10
    stw r0, 0x87c(r3)
    blr
lbl_8001ACF4:
    clrlwi. r0, r0, 31
    bnelr
    lwz r0, 0x87c(r3)
    ori r0, r0, 0x10
    stw r0, 0x87c(r3)
    blr
}

#else
/* RKO (04/10/26 09:28) — T5.53: C del port de code_800180e8.c, escrito desde el asm de GNT4: get_chr_action, por ahora.
 * Las demás funciones de la TU siguen en stub; get_chr_action las llama con r4 = 0, que ninguna lee (argregs). */
#include "game/chr.h"

#define CU32(c, o) (((gu32*)((u8*)(c) + (o)))->v)
#define CS32(c, o) (((gs32*)((u8*)(c) + (o)))->v)
#define CU16(c, o) (((gu16*)((u8*)(c) + (o)))->v)
#define CF32(c, o) (((gf32*)((u8*)(c) + (o)))->v)
#define CS16(c, o) (((gs16*)((u8*)(c) + (o)))->v)

extern gs32 lbl_8027706C;          /* acción elegida (-1 = ninguna) */
extern gs32 lbl_80277068;          /* acción secundaria (-1; si ≥ 0 se devuelve + 0xA0) */
extern gu32 lbl_80277064;          /* +0x3BE & 0xF del frame */
extern gu32 lbl_80277060;          /* +0x3C6 & 0x2B0 (botones nuevos), con las máscaras de +0x154/+0x150 */
extern gu32 lbl_8027705C;          /* +0x3C8 & 0xF */
extern gu32 lbl_80277058;          /* +0x3C0 & 0x2B0 (botones pulsados) */
extern const gf64 lbl_802784B0;    /* umbral de altura (doble) */

void fn_80060ABC(void* c);
void fn_8002C6E0(void* c);
void fn_80060A80(void* c);
void fn_80042B30(void* c);
s32 fn_80061970(void);              /* el asm le pasa r3 = 0, que no lee */
s32 fn_8001AD0C(void* c);
s32 throw_check(void* c);
s32 get_special_chr_action(void* c);
s32 get_roll(void* c);
s32 fn_80019A5C(void* c);
s32 set_pf_flag_normal(void* c);
s32 substitution_check(void* c);
s32 fn_800199C4(void* c);
s32 fn_8001959C(void* c);
s32 fn_800194E0(void* c);
s32 fn_80019464(void* c);
s32 fn_8001928C(void* c);
s32 fn_80019270(void* c);
s32 fn_8001900C(void* c);
s32 fn_800185D4(void* c);

void fn_8001ADA4(void* c);           /* el asm le pasa también r4 = r5 = 0, que no lee */
void fn_80017664(void* c, s32 x, s32 y);
void calculate_air_fall_1(void* c);
void fn_8003A138(void* c);
void fn_80060AA0(void* c);

/* RKO (04/10/26 09:45) — T5.53: agarres pendientes del personaje (primera prueba de get_chr_action), desde el asm. Según
 * +0x148: 0x00400000 = se zafa (limpia bits, guarda +0x800 en lbl_80277068 y devuelve 0x20A0 + él); 0x00800000 = agarre
 * roto (reinicia +0x2F4/+0x2F8/+0x96C y devuelve 0x10F0 + +0x80A); 0x100 = lanzado (0x80, o 0x6C/0x40 según 0x10 de +0x0).
 * Si no, con 0x40000000 (agarrando) o 0x00100000 (agarrado) en +0x128: cancelación (0x7F/0x7E), acción pedida en +0x24C
 * (0x00080000 de +0x148) o fin del agarre (0x04000000 de +0x12C); sin nada, limpia 0x00400100 de +0x148 y devuelve -2
 * (= sin acción, sigue get_chr_action). Las máscaras con el valor de +0x148 leído al principio (r5), como el asm. */
s32 throw_check(void* cp) {
    u8* c = (u8*)cp;
    u32 f = CU32(c, 0x148);
    u32 g;

    if (f & 0x00400000) {
        CU32(c, 0x148) = f & ~0x00400000u;
        CU32(c, 0x148) = CU32(c, 0x148) & 0xFFF7EFFFu;
        CU32(c, 0x12C) = CU32(c, 0x12C) & 0xFDFFFFFBu;
        CU32(c, 0x0) = CU32(c, 0x0) & ~0x02000000u;
        lbl_80277068.v = CS16(c, 0x800);
        CS16(c, 0x800) = -1;
        CS16(c, 0x808) = -1;
        fn_80060ABC(c);
        fn_8002C6E0(c);
        CU32(c, 0x22C) = 0;
        return (s32)((u32)lbl_80277068.v + 0x20A0);
    }
    if (f & 0x00800000) {
        CU32(c, 0x2F4) = 0;
        CU32(c, 0x2F8) = 0;
        CU32(c, 0x96C) = 0;
        CU32(c, 0x148) = CU32(c, 0x148) & ~0x00800000u;
        CU32(c, 0x148) = CU32(c, 0x148) & 0xFFF7EFFFu;
        CU32(c, 0x0) = CU32(c, 0x0) & ~0x02000000u;
        if (CU32(c, 0x148) & 0x8000) {
            fn_8001ADA4(c);
        } else {
            fn_80060ABC(c);
            fn_8002C6E0(c);
        }
        fn_80017664(c, -0xA, 0);
        CU32(c, 0x22C) = 0;
        return CS16(c, 0x80A) + 0x10F0;
    }
    if (f & 0x100) {
        CU32(c, 0x148) = f & ~0x100u;
        if (CU32(c, 0x12C) & 0x80) {
            if (CU32(c, 0x958) != 0) calculate_air_fall_1(c);
            return 0x80;
        }
        return (CU32(c, 0x0) & 0x10) ? 0x6C : 0x40;
    }
    g = CU32(c, 0x128);
    if (g & 0x40000000) {
        u32 h;

        if (f & 0x04000000) {
            CU32(c, 0x148) = f & ~0x04000000u;
            CU32(c, 0x2EC) = CU32(c, 0x238) * 10;
            fn_80060ABC(c);
            fn_80060AA0(c);
            fn_80060A80(c);
            return 0x7F;
        }
        if (f & 0x00080000) {
            s32 a;

            CU32(c, 0x148) = f & ~0x00080000u;
            a = CS32(c, 0x24C);
            lbl_8027706C.v = a;
            return a;
        }
        h = CU32(c, 0x12C);
        if (h & 0x04000000) {
            if (!(CU32(c, 0x138) & 0x2)) {
                CU32(c, 0x128) = g & ~0x40000000u;
                return -2;
            }
            CU32(c, 0x12C) = h & ~0x04000000u;
            CU32(c, 0x87C) = CU32(c, 0x87C) & ~0x4u;
        }
        return CS32(c, 0x23C);
    }
    if (g & 0x00100000) {
        s32 t = CS32(c, 0x2F8);
        u32 k;

        if (t != 0) {
            CS32(c, 0x2F8) = (s32)((u32)t - 0x100);
            if (CS32(c, 0x2F8) < 0) CS32(c, 0x2F8) = 0;
        }
        k = CU32(c, 0x148);
        if (k & 0x04000000) {
            CU32(c, 0x148) = k & ~0x04000000u;
            CU32(c, 0x2EC) = CU32(c, 0x238) * 10;
            fn_80060ABC(c);
            fn_80060AA0(c);
            fn_80060A80(c);
            return 0x7E;
        }
        if (k & 0x00080000) {
            s32 a;

            CU32(c, 0x148) = k & ~0x00080000u;
            a = CS32(c, 0x24C);
            lbl_8027706C.v = a;
            return a;
        }
        if (CU32(c, 0x12C) & 0x04000000) {
            if (!(CU32(c, 0x140) & 0x01000000)) {
                CU32(c, 0x128) = CU32(c, 0x128) & ~0x00100000u;
                return -2;
            }
            fn_8003A138(c);
            CU32(c, 0x12C) = CU32(c, 0x12C) & ~0x04000000u;
            CU32(c, 0x87C) = CU32(c, 0x87C) & ~0x4u;
        }
        return CS32(c, 0x23C);
    }
    CU32(c, 0x148) = f & 0xFFBFFEFFu;
    return -2;
}

/* RKO (04/10/26 09:28) — T5.53: caída: si +0x1A0 − +0x174 (fsubs) supera el umbral (fcmpo + ble: con NaN no) y +0x128 no
 * tiene ninguno de 0xC0101840, quita 0x10000000 de +0x12C, +0x23C = 0x22, +0x240 = -1 y devuelve 1 (acción en
 * lbl_8027706C). */
static s32 t553_fall_check(u8* c) {
    f32 d = CF32(c, 0x1A0) - CF32(c, 0x174);

    if (!(d > lbl_802784B0.v)) return 0;
    if (CU32(c, 0x128) & 0xC0101840u) return 0;
    CU32(c, 0x12C) &= ~0x10000000u;
    CS32(c, 0x23C) = 0x22;
    CS32(c, 0x240) = -1;
    return 1;
}

/* RKO (04/10/26 09:28) — T5.53: acción del personaje en este frame (fn_80017B20 de chr_act.c). Pone lbl_8027706C y
 * lbl_80277068 a -1, reinicia el mando con 0x8 en +0x0 (o con fn_80061970), guarda los botones del frame en los globales
 * de arriba, descuenta +0x238 de +0x2EC (sin bajar de 0) y prueba, en orden: fn_8001AD0C; throw_check, la acción especial
 * y get_roll (cada una gana si devuelve ≥ -1); según los flags de +0x128 (0x10000000 o 0x02000000 en +0x12C, 0x40,
 * 0x40000, 0x06000000, 0x00030000 sin 0x20 en +0x130, 0x00100000, 0x8000, 0x00080000, 0x01000000, 0x80000000, 0x1000…),
 * la familia de funciones que toca (un resultado < -1 sigue por el final); con 0x1000 y botón 0x4, sin bloqueo, la
 * acción 0x13. Al final: la caída, y si no, lbl_80277068 + 0xA0 (o lbl_8027706C) según +0x130 (0x10000), +0x2EC y
 * fn_800185D4. */
s32 get_chr_action(void* cp) {
    u8* c = (u8*)cp;
    u32 f, t;
    s32 r, v;

    lbl_8027706C.v = -1;
    lbl_80277068.v = -1;
    if (CU32(c, 0x0) & 0x8) {
        fn_80060ABC(c);
        fn_8002C6E0(c);
        fn_80060A80(c);
        fn_80042B30(c);
    }
    lbl_80277064.v = CU16(c, 0x3BE) & 0xF;
    lbl_8027705C.v = CU16(c, 0x3C8) & 0xF;
    t = CU16(c, 0x3C6) & 0x2B0;
    lbl_80277060.v = t;
    lbl_80277058.v = CU16(c, 0x3C0) & 0x2B0;
    if (CU32(c, 0x154) & 0x00100000) lbl_80277060.v = t & ~0x10u;
    if (CU32(c, 0x154) & 0x00200000) lbl_80277060.v = lbl_80277060.v & ~0x20u;
    if ((CU32(c, 0x0) & 0x01000000) && (CU32(c, 0x150) & 0x2000)) lbl_80277060.v = lbl_80277060.v & ~0x30u;
    v = CS32(c, 0x2EC);
    if (v > 0) {
        CS32(c, 0x2EC) = (s32)((u32)v - CU32(c, 0x238));
        if (CS32(c, 0x2EC) < 0) CS32(c, 0x2EC) = 0;
    }
    if (fn_80061970() != 0) {
        fn_80060ABC(c);
        fn_8002C6E0(c);
        fn_80060A80(c);
    }
    fn_8001AD0C(c);
    if ((r = throw_check(c)) >= -1) return r;
    if ((r = get_special_chr_action(c)) >= -1) return r;
    if ((r = get_roll(c)) >= -1) return r;
    f = CU32(c, 0x128);
    if ((f & 0x10000000) || (CU32(c, 0x12C) & 0x02000000)) {
        if ((r = fn_80019A5C(c)) >= -1) return r;
        goto tail;
    }
    if (f & 0x40) {
        if ((r = set_pf_flag_normal(c)) >= -1) return r;
        goto tail;
    }
    if (f & 0x00040000) goto tail;
    if (f & 0x06000000) {
        if ((r = substitution_check(c)) >= -1) return r;
        if ((r = fn_800199C4(c)) >= -1) return r;
        goto tail;
    }
    if ((f & 0x00030000) && !(CU32(c, 0x130) & 0x20)) {
        if ((r = substitution_check(c)) >= -1) return r;
        if (t553_fall_check(c)) return lbl_8027706C.v;
        if ((r = fn_8001959C(c)) >= -1) return r;
        goto tail;
    }
    if (f & 0x00100000) goto tail;
    if (f & 0x8000) {
        if ((r = substitution_check(c)) >= -1) return r;
        goto tail;
    }
    if (f & 0x00080000) goto tail;
    if (f & 0x01000000) goto tail;
    if (f & 0x80000000) goto tail;
    if (f & 0x1000) {
        if (f & 0x10) goto clear;
        if (!(CU32(c, 0x154) & 0x04000000) && !(f & 0x41)) {
            u32 g = CU32(c, 0x130);

            if (!(g & 0x8) && CS32(c, 0x2EC) <= 0 && (CU16(c, 0x3C0) & 0x4)) {
                CU32(c, 0x130) = g | 0x8;
                /* switch sobre lbl_80277064 & 3: los tres casos dan 0x13 */
                lbl_8027706C.v = 0x13;
                return 0x13;
            }
        }
        if ((r = fn_800194E0(c)) >= -1) return r;
        goto tail;
    }
    if (f & 0x200) {
        if ((r = fn_80019464(c)) >= -1) return r;
        goto tail;
    }
    if (f & 0x400) {
        if ((r = fn_8001928C(c)) >= -1) return r;
        goto tail;
    }
    if (f & 0x20) {
        if ((r = fn_80019270(c)) >= -1) return r;
        goto tail;
    }
    if (f & 0x00200000) return lbl_8027706C.v;
clear:
    CU32(c, 0x130) &= ~0x8u;
    if ((r = fn_8001900C(c)) >= -1) return r;
tail:
    if (t553_fall_check(c)) return lbl_8027706C.v;
    if (CU32(c, 0x130) & 0x00010000) {
        s32 x = lbl_80277068.v;

        r = lbl_8027706C.v;
        return x < 0 ? r : (s32)((u32)x + 0xA0);
    }
    if (CS32(c, 0x2EC) > 0) return lbl_8027706C.v;
    if ((r = fn_800185D4(c)) >= -1) return r;
    {
        s32 x = lbl_80277068.v;

        r = lbl_8027706C.v;
        return x < 0 ? r : (s32)((u32)x + 0xA0);
    }
}


/* RKO (04/10/26 09:42) — T5.53 (trabajo «diag»): el resto de la TU, desde el asm de GNT4: los pasos de get_chr_action.
 * Devuelven una acción (>= 0), -1 (sin acción: get_chr_action la devuelve tal cual) o -2 (seguir con el siguiente).
 * Diagnóstico del cuelgue del frame 80 del combate: con estos pasos en stub (devolvían 0), get_chr_action daba 0 y
 * fn_80017B20 pedía la acción 0 de chr_tbl, que en hr/ita/0000.seq es un bucle sin ceder (+0xA118: r2 = -1, movimiento -1
 * en +0xC40, 13/06 no espera porque el reproductor no cambia, 09/14 salta a r17 = +0xA118). En el juego, el personaje en
 * reposo pide la 1 (fn_8001900C) y, pasados los 30 frames de +0x2EC, la de la tabla de entrada (fn_800185D4).
 * GCC ve la rama NULL de DP() en las cadenas personaje → nodo → personaje (-Warray-bounds) y avisa del orden de escalares
 * al pasar el float BE de la pila a fn_80034808 (void*; lo lee en BE): falsos positivos. */
#pragma GCC diagnostic ignored "-Warray-bounds"
#pragma GCC diagnostic ignored "-Wscalar-storage-order"
#ifndef CS16
#define CS16(c, o) (((gs16*)((u8*)(c) + (o)))->v)
#endif

extern const gf64 lbl_802784B8;
extern const gf32 lbl_802784C0;
extern const gf64 lbl_802784C8;
extern const gf64 lbl_802784D0;
extern const gf32 lbl_802784D8;     /* 0.0f */
extern const gf32 lbl_802784DC;
extern const gf32 lbl_802784E0;
extern const gf32 lbl_802784E4;

void fn_80060AA0(void* c);
void fn_80017664(void* c, s32 x, s32 y);
void fn_8001ADA4(void* c);          /* chr_form.c (el asm pasa r4 = r5 = 0, que no lee) */
void calculate_air_fall_1(void* c);
void calculate_air_fall_2(void* other, void* c);
void fn_8003A138(void* c);
void fn_8003DC28(void* c);
void fn_8003DD34(void* c);
void fn_8003DDB0(void* c);
void fn_8003DE2C(void* c);
void fn_8003F4D4(void* c, s32 x);
s32 sound_effect_randomize(u8* c, s32 id, s32 x);
/* RKO (10/10/26 08:16) — T5.58: el 5.º de sound_queue_add es un s32 (sound_q.c lo guarda en SoundQ.extra): las
 * direcciones van con GADDR y NULL como 0 (tools/protoxtu.py) */
void sound_queue_add(s32 kind, s32 id, s32 vol, s32 x, s32 extra);
void unused_7(void* c);
void stats_update_total_num_of_sidesteps(s32 n, void* c);
void stats_update_total_num_of_sub_jutsu(s32 n, void* c);
s32 fn_8001B09C(u8* c);             /* comando de la tabla de entrada del personaje (o < 0) */
void fn_800E6A94(void* c);
u8* fn_8004F550(u8* c);
s32 fn_80052EA4(void* c, u32 foe);
void fn_8003F1EC(void* c, s32 x);   /* chakra (+0x28C) += x */
void fn_80034808(u8* c, s32 a, gs32* state, void* f);   /* el asm pasa un float de la pila (o 0) en r6 */
void fn_800D091C(void* c);
void fn_800D0E24(s32 slot, s32 x);
s32 defense_update(void* c);
void _defense_update(void* c);

/* ¿en el aire y sin un estado que lo impida? → acción 0x22 (caer) */
static s32 t553_airborne(u8* c, u32 mask) {
    f32 h = CF32(c, 0x1A0) - CF32(c, 0x174);

    if (h > lbl_802784B0.v && !(CU32(c, 0x128) & mask)) {   /* fcmpo + ble: con NaN no entra */
        CU32(c, 0x12C) &= ~0x10000000u;
        CS32(c, 0x23C) = 0x22;
        CS32(c, 0x240) = -1;
        return 1;
    }
    return 0;
}

/* dirección de la entrada (+0x3BE & 0xF), con izquierda y derecha cambiadas si +0x3BE tiene 0x100 */
s32 get_roll(void* cp) {
    u8* c = (u8*)cp;
    u32 f = CU32(c, 0x148);
    u32 g;
    s32 in;
    s32 d;
    s32 s;

    if (!(f & 0x80000)) return -2;
    CU32(c, 0x148) = f & ~0x80000u;
    if ((CU32(c, 0x128) & 0x3000) == 0x3000) {
        CU32(c, 0x12C) |= 0x4000;
        g = CU32(c, 0x128);
        if (!(g & 0x100)) {
            if (!(g & 0x80000000)) {
                if ((s = defense_update(c)) >= 0) return s;
            } else if (g & 0x10400000) {
                if ((s = defense_update(c)) >= 0) return s;
            }
        }
    }
    if (CU32(c, 0x134) & 1) return CS32(c, 0x24C);
    g = CU32(c, 0x154);
    if (g & 0x20000) return CS32(c, 0x24C);
    if ((CU32(c, 0x128) & 0x8800) != 0x8800) return CS32(c, 0x24C);
    if (CU32(c, 0x140) & 0x01000000) return CS32(c, 0x24C);
    if (!(CU16(c, 0x3C6) & 0x30)) {
        if (!(g & 0x800)) return CS32(c, 0x24C);
        if (CU32(c, 0x0) & 0x10) return CS32(c, 0x24C);
    }
    in = lbl_80277064.v;
    d = in;
    if (CU16(c, 0x3BE) & 0x100) {
        d = in & ~0xC;
        if (in & 4) d |= 8;
        if (in & 8) d |= 4;
    }
    CS32(c, 0x828) = sound_effect_randomize(c, 0xB1E, 0);
    CS32(c, 0x82C) = 0x100;
    fn_8003F4D4(c, 0x5A0);
    CU32(c, 0x128) |= 0x40;
    if (CU32(c, 0x128) & 0x20000) {
        if (CS32(c, 0x23C) == 0x46) {
            CS32(c, 0x24C) = 0x74;
            return 0x74;
        }
        if (d == 4) return 0x76;
        if (d == 8) return 0x75;
        return 0x74;
    }
    if (CS32(c, 0x23C) == 0x47) {
        CS32(c, 0x24C) = 0x79;
        return 0x79;
    }
    if (d == 4) return 0x7C;
    if (d == 8) return 0x7B;
    return 0x79;
}

/* reacciones a golpes y caídas pendientes (+0x140/+0x144) */
s32 get_special_chr_action(void* cp) {
    u8* c = (u8*)cp;
    u32 v;
    u32 p;
    u32 k;

    if ((CU32(c, 0x0) & 0x10) &&
        ((CU32(c, 0x12C) & 0x02000004) || (CU32(c, 0x87C) & 8) || (CU32(c, 0x140) & 0x00100000))) {
        CU32(c, 0x12C) &= 0xFDFFFFFB;
        CU32(c, 0x87C) &= ~8u;
        CU32(c, 0x140) &= ~0x00100000u;
        CS32(c, 0x830) = 0x20D;
    } else if (!(CU32(c, 0x12C) & 0x04000000)) {
        return -2;
    }
    CU32(c, 0x12C) &= ~0x04000000u;
    CU32(c, 0x148) &= 0xFFF7EFFF;
    v = CU32(c, 0x0);
    if ((v & 0x10) && (v & 0x01000000) && (v & 0x10000000)) {
        CU32(c, 0x0) = v & ~0x10000000u;
        if (CS32(c, 0x1C) == 0xF) {
            CU32(c, 0x140) = (CU32(c, 0x12C) & 0x80) ? 0x80841 : 0x41;
            CS32(c, 0x144) = 0;
        }
    }
    p = CU32(c, 0x140);
    if (!(p & 0x01000000) &&
        ((CU32(c, 0x154) & 0x1000) || (CU32(c, 0x13C) & 0x20) || (CU32(c, 0x854) & 0x2000)) &&
        !(CU32(c, 0x0) & 0x10) && !(CU32(c, 0x128) & 0x8000)) {
        u32 m = (CU32(c, 0x13C) & 0x20) ? (p & 0x08004500) : (p & 0x08006D00);

        if (m == 0 && !(CU32(c, 0x144) & 0x3E7)) {   /* golpe resistido: sin reacción */
            if (!(CU32(c, 0x87C) & 4)) sound_queue_add(0x300, CS32(c, 0x830), 0x7F00, 0, 0);
            CU32(c, 0x87C) &= ~4u;
            CF32(c, 0x1F4) = lbl_802784D8.v;
            CF32(c, 0x1F8) = lbl_802784D8.v;
            CS32(c, 0x86C) = 10;
            if (CS32(c, 0x1C) == 0x12) CU32(c, 0x988) = 0xC89664FF;
            CU32(c, 0x988) = 0xC80000FF;
            CS32(c, 0x98C) = 0xFF;
            CS32(c, 0x998) = 0xF;
            CS32(c, 0x994) = 0;
            CS32(c, 0x99C) = 1;
            CS32(c, 0x9A0) = 0;
            return -2;
        }
    }
    CS32(c, 0x240) = -1;
    unused_7(c);
    fn_80060ABC(c);
    fn_80017664(c, -0x100, 0);
    p = CU32(c, 0x140);
    if (p & 0x00200000) {
        if (CU32(c, 0x128) & 0x20000) {
            lbl_8027706C.v = 0x69;
            return 0x69;
        }
        if (CU32(c, 0x128) & 0x10000) {
            lbl_8027706C.v = 0x6A;
            return 0x6A;
        }
    }
    if (CU32(c, 0x0) & 0x10) {
        if (p & 0x800) {
            CU32(c, 0x140) |= 0x80000;
            calculate_air_fall_1(c);
        } else if (p & 0x100) {
            CU32(c, 0x140) |= 0x80000;
            calculate_air_fall_1(c);
        } else if (p & 0x2000) {
            CU32(c, 0x140) |= 0x80000;
            fn_8003DE2C(c);
        } else if (p & 0x400) {
            CU32(c, 0x140) |= 0x80000;
            fn_8003DDB0(c);
        } else if (p & 0x08004000) {
            CU32(c, 0x140) |= 0x80000;
            fn_8003DD34(c);
        } else if (CU32(c, 0x144) & 6) {
            CU32(c, 0x140) |= 0x80000;
        } else {
            CS32(c, 0x240) = -1;
            if (!(CU32(c, 0x128) & 0x800)) {
                CS32(c, 0x24C) = 0x6C;
                lbl_8027706C.v = 0x6C;
            } else {
                CU32(c, 0x140) &= ~0x200u;
                CU32(c, 0x144) &= 0xFFFFFC9E;
                CU32(c, 0x140) |= 0x80880;
                /* el otro personaje solo se pasa (sin leerlo): GP_RAW */
                calculate_air_fall_2(CU32(c, 0x95C) != 0 ? GP_RAW(void, CU32(c, 0x95C)) : GP_RAW(void, CU32(c, 0x40)), c);
                lbl_8027706C.v = 0x5B;
            }
            return lbl_8027706C.v;
        }
    } else {
        if ((p & 0x100) || ((p & 0x800) && (p & 0x80000))) {
            calculate_air_fall_1(c);
        } else if ((p & 0x2000) && (p & 0x80000)) {
            fn_8003DE2C(c);
        } else if ((p & 0x400) && (p & 0x80000)) {
            fn_8003DDB0(c);
        } else if ((p & 0x08004000) && (p & 0x80000)) {
            fn_8003DD34(c);
        }
        if (!(CU32(c, 0x128) & 0x80000000) && (CU32(c, 0x124) & 4)) {
            CF32(c, 0x1F4) = CF32(c, 0x1F4) * lbl_802784E0.v;
            CF32(c, 0x1E8) = CF32(c, 0x1E8) * lbl_802784E0.v;
        }
        if (CF32(c, 0x1F4) < lbl_802784D8.v) {   /* fcmpu (beq) + fcmpo (bge): solo si es menor, sin NaN */
            CF32(c, 0x1F4) = lbl_802784D8.v;
        }
        if (CU32(c, 0x140) & 0x8000) CF32(c, 0x1F4) = lbl_802784D8.v;
        if (CS32(c, 0x88C) < -0xB6 && CS32(c, 0x88C) > -0x7F49) {
            CF32(c, 0x1E8) = CF32(c, 0x1E8) * lbl_802784E4.v;
        }
    }
    p = CU32(c, 0x140);
    if (p & 0x00100000) {
        if ((CU32(c, 0x128) & 0x800) || (CU32(c, 0x12C) & 0x40000)) {
            calculate_air_fall_1(c);
            lbl_8027706C.v = (CU32(c, 0x140) & 0x80) ? 0x64 : 0x65;
        } else if ((p & 0x100) || ((p & 0x800) && (p & 0x80000))) {
            lbl_8027706C.v = 0x65;
        } else {
            lbl_8027706C.v = 0x6B;
        }
        return lbl_8027706C.v;
    }
    if ((p & 3) == 2 && !(CU16(c, 0x3CA) & 2)) {
        lbl_8027706C.v = 0x45;
    } else if (CU32(c, 0x128) & 0x30) {
        if (p & 0x10000) {
            lbl_8027706C.v = 0x44;
        } else if (p & 0x60000) {
            lbl_8027706C.v = 0x43;
        }
    } else if (p & 0x10000) {
        lbl_8027706C.v = 0x42;
    } else if (p & 0x20000) {
        lbl_8027706C.v = 0x41;
    } else if (p & 0x40000) {
        lbl_8027706C.v = 0x40;
    }
    p = CU32(c, 0x140);
    if (p & 0x100) {
        k = p & 0xC;
        if (CU32(c, 0x12C) & 0x00100000) {
            if (k == 8) lbl_8027706C.v = 0x59;
            else if (k == 4) lbl_8027706C.v = 0x58;
        } else {
            if (k == 4) lbl_8027706C.v = 0x59;
            else if (k == 8) lbl_8027706C.v = 0x58;
        }
    }
    p = CU32(c, 0x140);
    if (p & 0x200) lbl_8027706C.v = (p & 3) == 2 ? 0x53 : 0x4F;
    if (CU32(c, 0x144) & 1) lbl_8027706C.v = 0x4E;
    if (CU32(c, 0x144) & 0x20) lbl_8027706C.v = 0x52;
    if (CU32(c, 0x144) & 2) lbl_8027706C.v = 0x4D;
    if (CU32(c, 0x144) & 4) lbl_8027706C.v = 0x4C;
    if (CU32(c, 0x144) & 0x40) lbl_8027706C.v = 0x4B;
    if (CU32(c, 0x144) & 0x80) lbl_8027706C.v = 0x5D;
    if (CU32(c, 0x144) & 0x100) lbl_8027706C.v = 0x48;
    if (CU32(c, 0x144) & 0x200) lbl_8027706C.v = 0x61;
    p = CU32(c, 0x140);
    if (p & 0x400) {
        if (p & 0x80000) {
            lbl_8027706C.v = (p & 3) == 2 ? 0x51 : 0x50;
        } else {
            k = p & 0xC;
            if (k == 8) lbl_8027706C.v = 0x85;
            else if (k == 4) lbl_8027706C.v = 0x84;
            k = CU32(c, 0x140) & 3;
            if (k == 2) lbl_8027706C.v = 0x89;
            else if (k == 1) lbl_8027706C.v = 0x88;
        }
    }
    p = CU32(c, 0x140);
    if (p & 0x800) {
        if (p & 0x80000) lbl_8027706C.v = 0x5B;
        else lbl_8027706C.v = (p & 3) == 2 ? 0x82 : 0x80;
    }
    p = CU32(c, 0x140);
    if (p & 0x1000) {
        k = p & 0xC;
        if (k == 8) lbl_8027706C.v = 0x5E;
        else if (k == 4) lbl_8027706C.v = 0x5F;
        if (CU32(c, 0x12C) & 0x00100000) lbl_8027706C.v = 0x53;
    }
    p = CU32(c, 0x140);
    if (p & 0x2000) {
        k = p & 0xC;
        if (p & 0x80000) {
            if (k == 8) lbl_8027706C.v = 0x56;
            else if (k == 4) lbl_8027706C.v = 0x55;
            if ((CU32(c, 0x140) & 3) == 1) lbl_8027706C.v = 0x60;
        } else {
            if (k == 8) lbl_8027706C.v = 0x86;
            else if (k == 4) lbl_8027706C.v = 0x87;
            k = CU32(c, 0x140) & 3;
            if (k == 2) lbl_8027706C.v = 0x8D;
            else if (k == 1) lbl_8027706C.v = 0x8C;
        }
    }
    p = CU32(c, 0x140);
    if (p & 0x4000) {
        if (p & 0x80000) lbl_8027706C.v = (p & 3) == 2 ? 0x57 : 0x54;
        else lbl_8027706C.v = (p & 3) == 2 ? 0x83 : 0x81;
    }
    p = CU32(c, 0x140);
    if (p & 0x08000000) {
        if (p & 0x80000) lbl_8027706C.v = (p & 3) == 2 ? 0x91 : 0x90;
        else lbl_8027706C.v = (p & 3) == 2 ? 0x83 : 0x81;
    }
    return lbl_8027706C.v;
}

/* de pie o andando: 1 (reposo), 2/3 (andar), 4/7 (agacharse), 0x13 (salto), 0x1E/0x1F (esquivas) */
s32 fn_8001900C(void* cp) {
    u8* c = (u8*)cp;
    u32 g;
    u32 h;
    u32 in;
    s32 s;

    CU32(c, 0x12C) |= 0x10000000;
    if (CU32(c, 0x130) & 1) return -2;
    if (t553_airborne(c, 0x40101800)) return lbl_8027706C.v;
    if (!(CU32(c, 0x854) & 0x800)) {
        g = CU32(c, 0x128);
        if (!(g & 0x1000) || !(g & 0x10)) lbl_8027706C.v = 1;
    }
    if (CS32(c, 0x2EC) > 0) return lbl_8027706C.v;
    if (CS32(c, 0x2DC) > 0) CS32(c, 0x2DC) = 0;
    CU32(c, 0x12C) |= 0x4000;
    if (!(CU32(c, 0x128) & 0x100)) {
        if ((s = defense_update(c)) >= 0) return s;
    }
    s = lbl_80277064.v;
    if (s == 1 || s == 9) {
        lbl_8027706C.v = 2;
    } else if (s == 2 || s == 10) {
        if (CU32(c, 0x12C) & 0x00100000) CS32(c, 0x240) = -1;
        lbl_8027706C.v = 3;
    }
    s = lbl_8027705C.v;
    if (s == 2) {
        lbl_8027706C.v = 7;
    } else if (s == 1) {
        lbl_8027706C.v = 4;
        CS32(c, 0x244) = 5;
    }
    h = CU32(c, 0x154);
    if (!(h & 0x04000000) && (lbl_80277064.v & 4)) {
        lbl_8027706C.v = 0x13;   /* las tres direcciones (& 3) dan la 0x13 */
        return 0x13;
    }
    if (h & 0x80000) return -2;
    in = CU16(c, 0x3C0);
    if (in & 0x1000) {
        stats_update_total_num_of_sidesteps(1, c);
        lbl_8027706C.v = 0x1E;
        return 0x1E;
    }
    if (in & 0x800) {
        stats_update_total_num_of_sidesteps(1, c);
        lbl_8027706C.v = 0x1F;
        return 0x1F;
    }
    return -2;
}

s32 fn_80019270(void* cp) {
    u8* c = (u8*)cp;
    if (!(CU16(c, 0x3BE) & 8)) lbl_8027706C.v = 1;
    return -2;
}

s32 set_pf_flag_normal(void* cp) {
    u8* c = (u8*)cp;
    CU32(c, 0x12C) |= 0x10000000;
    return -2;
}

s32 fn_80019464(void* cp) {
    u8* c = (u8*)cp;
    s32 s;

    CU32(c, 0x12C) |= 0x10000000;
    if ((CU32(c, 0x138) & 0x40000000) && lbl_80277064.v == 1 && CF32(c, 0x1C4) > lbl_802784B8.v) {
        lbl_8027706C.v = 4;
        CS32(c, 0x244) = 5;
    }
    s = defense_update(c);
    return s < 0 ? -2 : s;
}

s32 fn_800194E0(void* cp) {
    u8* c = (u8*)cp;
    u32 g = CU32(c, 0x128);
    s32 s;

    if (!(g & 0x40)) {
        switch (g & 0x2800) {
        case 0:
            CU32(c, 0x12C) |= 0x4000;
            break;
        case 0x2000:
            CU32(c, 0x12C) |= 0x4000;
            if (!(CU32(c, 0x128) & 0x100) && (s = defense_update(c)) >= 0) return s;
            break;
        default: /* 0x800, 0x2800 */
            if (!(g & 0x4000)) {
                CU32(c, 0x12C) |= 0x4000;
                if ((s = defense_update(c)) >= 0) return s;
            }
            break;
        }
    }
    return -2;
}

s32 fn_800199C4(void* cp) {
    u8* c = (u8*)cp;
    u32 g = CU32(c, 0x128);
    u8* s;
    f64 lim;

    if (!(g & 0x800)) return lbl_8027706C.v;
    if (!(CF32(c, 0x1DC) < lbl_802784C8.v)) return -2;   /* fcmpo + bge: con NaN, -2 */
    if (!(g & 0x20000)) return -2;
    s = DP(u8, CU32(DP(u8, CU32(c, 0x110)), 0x3C));
    lim = lbl_802784D0.v + (f64)CF32(c, 0x174);
    if (!((f64)CF32(DP(u8, CU32(s, 0xC9C)), 0x60) < lim) && !((f64)CF32(DP(u8, CU32(s, 0xEB8)), 0x60) < lim)) return -2;
    if (g & 0x04000000) {
        lbl_8027706C.v = CS32(c, 0x24C);
        return lbl_8027706C.v;
    }
    if (CS32(c, 0x23C) == 0x5A) return -2;
    lbl_8027706C.v = 0x5A;
    return 0x5A;
}

s32 fn_80019A5C(void* cp) {
    u8* c = (u8*)cp;
    u32 p;

    if (CU32(c, 0x128) & 0x80000000) {
        CU32(c, 0x12C) &= 0xFDFFFFFB;
        CU32(c, 0x87C) &= ~8u;
        CU32(c, 0x12C) |= 1;
        if (!(CU32(c, 0x130) & 0x4000)) CU32(c, 0x87C) |= 0x10;
        if ((CU32(c, 0x12C) & 0x80) || (CU32(c, 0x14C) & 0x8000)) {
            CF32(c, 0x1F4) = lbl_802784D8.v;
            CF32(c, 0x1F8) = lbl_802784D8.v;
        }
        return -2;
    }
    if (CU32(c, 0x12C) & 0x02000000) {
        CS32(c, 0x23C) = 0x30;
        CS32(c, 0x240) = -1;
        if (!(CU32(c, 0x128) & 0x00400000)) {
            p = CU32(c, 0x140);
            if (p & 0x800) fn_8003DC28(c);
            else if (p & 0x08004000) fn_8003DD34(c);
        }
        if ((CU32(c, 0x128) & 0x800) || ((p = CU32(c, 0x140)) & 0x800 && (p & 0x80000))) {
            if (CF32(c, 0x1E0) == lbl_802784D8.v) CF32(c, 0x1E0) = lbl_802784DC.v;
            if (CU32(c, 0x140) & 0x08004000) lbl_8027706C.v = 0x94;
            else if (CU32(c, 0x12C) & 4) lbl_8027706C.v = 0x34;
            else lbl_8027706C.v = 0x33;
        } else if (CU32(c, 0x12C) & 4) {
            CF32(c, 0x1E0) = lbl_802784D8.v;
            CF32(c, 0x1DC) = lbl_802784D8.v;
            p = CU32(c, 0x140);
            lbl_8027706C.v = (p & 0x10000) ? 0x38 : (p & 0x40000) ? 0x36 : 0x37;
        } else {
            CF32(c, 0x1E0) = lbl_802784D8.v;
            CF32(c, 0x1DC) = lbl_802784D8.v;
            p = CU32(c, 0x140);
            lbl_8027706C.v = (p & 0x10000) ? 0x32 : (p & 0x40000) ? 0x30 : 0x31;
        }
    }
    CU32(c, 0x12C) &= 0xFDFFFFFB;
    _defense_update(c);
    return lbl_8027706C.v;
}

/* siempre -1 (marca de guardia en +0x12C/+0x87C) */
s32 defense_update(void* cp) {
    u8* c = (u8*)cp;
    _defense_update(c);
    return -1;
}

/* guardia (+0x3BE & 0x400): bits 1/2 de +0x12C y 0x10 de +0x87C según la dirección */
void _defense_update(void* cp) {
    u8* c = (u8*)cp;
    u32 h;
    s32 b;

    if ((CU16(c, 0x3BE) & 0x400) && !(CU32(c, 0x130) & 0x01000000)) {
        h = CU32(c, 0x12C);
        if ((h & 0x1000) && !(CU32(c, 0x128) & 0x200)) {
            b = lbl_80277064.v & 2;
            if (b != 0) {
                if ((CU32(c, 0x124) & 1) || b != 0) CU32(c, 0x12C) |= 2;
                CU32(c, 0x12C) |= 1;
            } else if (!(lbl_80277064.v & 1)) {
                CU32(c, 0x12C) = h | 1;
            }
        }
    }
    if (!(CU16(c, 0x3BE) & 0x400)) return;
    h = CU32(c, 0x130);
    if (h & 0x01000000) return;
    if (h & 0x4000) return;
    if (!(CU32(c, 0x12C) & 0x1000)) return;
    if (CU32(c, 0x128) & 0x200) return;
    b = lbl_80277064.v & 2;
    if (b != 0) {
        if ((CU32(c, 0x124) & 1) || b != 0) CU32(c, 0x87C) |= 0x10;
        CU32(c, 0x87C) |= 0x10;
        return;
    }
    if (lbl_80277064.v & 1) return;
    CU32(c, 0x87C) |= 0x10;
}

/* ¿+0x2B4 entre 1 y 6 veces la velocidad de la acción (+0x238)? (mulli: u32 como el asm) */
static s32 cmd_window(u8* c) {
    return CS32(c, 0x2B4) >= CS32(c, 0x238) && CS32(c, 0x2B4) <= (s32)((u32)CS32(c, 0x238) * 6);
}

/* comandos de la entrada: lbl_80277068 = movimiento de la tabla (get_chr_action le suma 0xA0) o la acción directa */
s32 fn_800185D4(void* cp) {
    u8* c = (u8*)cp;
    s32 a = 0;
    s32 b = 0;
    u32 f = CU32(c, 0x128);
    u32 air = f & 0x80000000;
    s32 r;
    s32 in;

    if (air && CS32(c, 0x2B4) == CS32(c, 0x238)) {
        u32 t = CU32(c, 0x138);

        if (!(t & 2) && (t & 0x80000000)) a = 1;
    }
    if (air && cmd_window(c) && (CU32(c, 0x13C) & 0x80)) b = 1;
    if (f & 0x40000) return -2;
    if (f & 0x40) return -2;
    if (f & 0x8000) return -2;
    if ((f & 0x80000) && !air) return -2;
    if ((f & 0x200) && (f & 8)) return -2;
    if (air) {
        u32 o;

        if ((f & 0x80000001) == 0x80000001 && !(f & 0x800) && CS16(c, 0x554) >= 0 && (CU32(c, 0x550) & 0x00400000) &&
            cmd_window(c)) {
            r = fn_8001B09C(c);
            lbl_80277068.v = r;
            if (r >= 0) {
                if (!(CU32(c, 0x128) & 0x80000000)) return r;
                return r + 0x8000;
            }
        }
        o = CU32(c, 0x960);   /* el asm lo lee aquí y solo lo desreferencia si +0x12C tiene el bit 8 */
        if (CS16(c, 0x554) >= 0 && !(CU32(c, 0x12C) & 0x40080) && (CU32(c, 0x12C) & 8) &&
            (CU32(DP(u8, o), 0x128) & 0x06000080) && (CU32(c, 0x550) & 0x00800000) && cmd_window(c) &&
            CS32(c, 0x28C) >= 0xF00) {
            CS32(c, 0x28C) = CS32(c, 0x28C) - 0xF00;
            lbl_8027706C.v = 0x25;
            CU32(c, 0x12C) |= 0x80000000;
            fn_8002C6E0(c);
            fn_80060ABC(c);
            fn_80060AA0(c);
            fn_80060A80(c);
            CS32(c, 0x24C) = -1;
            fn_800E6A94(c);
        }
        if (a != 0 && CS16(c, 0x554) >= 0 && (CU32(c, 0x550) & 0x20)) {
            r = fn_8001B09C(c);
            lbl_80277068.v = r;
            if (r >= 0) return r;
        }
        if (b != 0 && !(CU32(c, 0x128) & 0x800)) goto table;
        {
            s32 i = CS16(c, 0x7F4);

            if (i != CS16(c, 0x7F6) && CS32(c, 0x2B4) > 0 && CS32(c, 0x2B4) >= CS16(c, 0x7E6 + i * 2)) {
                u32 m = CU32(c, 0x7EC + i * 4);
                s32 ok = 1;

                if (m != 0) {
                    u32 h = CU32(c, 0x12C);

                    if (CU32(c, 0x0) & 0x00800000) {
                        u32 n = CU32(DP(u8, CU32(c, 0x974)), 0x8);

                        if (n != 0) {
                            u8* p = DP(u8, CU32(DP(u8, n), 0x0));
                            u32 q = CU32(p, 0x150);

                            if ((q & 0x80) && !(q & 4)) h |= CU32(p, 0x12C) & 0x28;
                        }
                    }
                    ok = (h & m) != 0;
                }
                if (ok) {
                    lbl_80277068.v = CS16(c, 0x7E2 + i * 2);
                    if (CS16(c, 0x7F4) == CS16(c, 0x7F8)) CS16(c, 0x7F8) = -1;
                    CS16(c, 0x7F4) = (s16)((CS16(c, 0x7F4) + 1) % 2);   /* resto con signo, como el asm */
                    CS32(c, 0x240) = -1;
                    return lbl_80277068.v + 0x80A0;
                }
            }
        }
        if (CS32(c, 0x2B0) > 0 && !(CU32(c, 0x12C) & 0x40080)) {
            u32 t = CU32(c, 0x138);

            if ((t & 0x40000000) && !(t & 0x2000)) {
                u32 k = CU32(c, 0x14C);
                s32 go = 0;

                if (k & 0x80) {
                    if (CU16(c, 0x3C0) & 0x200) CU32(c, 0x14C) = k | 0x200;
                    k = CU32(c, 0x14C);
                    if ((k & 0x200) && (k & 0x100)) go = 1;
                } else if (CU16(c, 0x3C0) & 0x200) {
                    go = 1;
                }
                if (go == 1) {
                    u32 g;

                    fn_8002C6E0(c);
                    fn_80060ABC(c);
                    fn_80060AA0(c);
                    fn_80060A80(c);
                    g = CU32(c, 0x128);
                    unused_7(c);
                    CS32(c, 0x2EC) = 0xA00;
                    lbl_8027706C.v = (g & 0x10) ? 0xB : 1;
                }
            }
        }
        return -2;
    }
    if (f & 0x1000) {
        u32 w;

        if (f & 0x10) goto table;
        if (!(f & 0x2800) && CS16(c, 0x554) >= 0) {
            r = fn_8001B09C(c);
            lbl_80277068.v = r;
            if (r >= 0) return r;
        }
        w = CU32(c, 0x80C);
        if (w & 0x20000) {
            if (!(CU32(c, 0x128) & 0x2800)) {
                lbl_80277068.v = CS16(c, 0x810);
                CS16(c, 0x810) = -1;
            }
            return -2;
        }
        if (w & 0x40000) {
            if ((CU32(c, 0x128) & 0x2800) == 0x2000) CS16(c, 0x810) = -1;
            return -2;
        }
        if (CU32(c, 0x128) & 0x800) {
            u8* s = DP(u8, CU32(DP(u8, CU32(c, 0x110)), 0x3C));
            f32 lim;

            lim = CF32(c, 0x174) + CF32(c, 0x814);
            if (CF32(DP(u8, CU32(s, 0x2C4)), 0x60) > lim) {   /* fcmpo + ble: con NaN no entra */
                lbl_80277068.v = CS16(c, 0x810);
                CS16(c, 0x810) = -1;
            }
        }
        return -2;
    }
    if (f & 0x400) {
        if (f & 8) {
            if (!(f & 2) || !(lbl_80277064.v & 1)) goto table;
            if (lbl_80277060.v & 0x10) lbl_80277068.v = 5;
            else if (lbl_80277060.v & 0x20) lbl_80277068.v = 0x15;
            return -2;
        }
        if (!(f & 2)) return -2;
        if (lbl_80277060.v & 0x10) lbl_80277068.v = 1;
        else if (lbl_80277060.v & 0x20) lbl_80277068.v = 0x11;
        return -2;
    }
table:
    if (CS16(c, 0x554) >= 0) {
        r = fn_8001B09C(c);
        lbl_80277068.v = r;
        if (r >= 0) return r;
    }
    if ((CU32(c, 0x154) & 0x04000000) && (CU32(c, 0x80C) & 0x20000) && !(CU32(c, 0x128) & 0x2800)) {
        lbl_80277068.v = CS16(c, 0x810);
        CS16(c, 0x810) = -1;
        if (lbl_80277068.v >= 0) return -2;
    }
    in = lbl_80277064.v;
    if (in & 8) {
        if (lbl_80277060.v & 0x10) lbl_80277068.v = 3;
        else if (lbl_80277060.v & 0x20) lbl_80277068.v = 0x13;
    } else if (in & 1) {
        if (lbl_80277060.v & 0x10) lbl_80277068.v = 1;
        else if (lbl_80277060.v & 0x20) lbl_80277068.v = 0x11;
    } else if (in & 2) {
        if (lbl_80277060.v & 0x10) lbl_80277068.v = 2;
        else if (lbl_80277060.v & 0x20) lbl_80277068.v = 0x12;
    } else {
        if (lbl_80277060.v & 0x10) lbl_80277068.v = 0;
        else if (lbl_80277060.v & 0x20) lbl_80277068.v = 0x10;
    }
    return -2;
}

/* rival de la sustitución: +0x95C (o su dueño, fn_8004F550, si tiene el bit 0x01000000) → +0x40, +0x9DC, y lo mismo en el
 * compañero de la lista de equipo (+0x974 → +0x8) */
static void sub_retarget(u8* c) {
    u32 t = CU32(c, 0x95C);
    u8* l;
    u32 n;

    if (t == 0) return;
    if (!(CU32(DP(u8, t), 0x0) & 0x01000000)) {
        CU32(c, 0x40) = t;
    } else {
        CU32(c, 0x40) = GA_RAW(fn_8004F550(DP(u8, t)));
    }
    CS32(c, 0x9DC) = fn_80052EA4(c, CU32(c, 0x40));
    l = DP(u8, CU32(c, 0x974));
    n = CU32(l, 0x8);
    if (n != 0) {
        CU32(DP(u8, CU32(DP(u8, n), 0x0)), 0x40) = CU32(c, 0x40);
        n = CU32(l, 0x8);
        CU32(DP(u8, CU32(DP(u8, n), 0x0)), 0x9DC) = CU32(c, 0x9DC);
    }
}

/* sustitución (+0x3C0 & 0x1800): 0xC0-0xC2; cuesta 0x2D00 de chakra salvo con +0x854 & 8 en el aire */
s32 substitution_check(void* cp) {
    u8* c = (u8*)cp;
    u32 g;
    u32 e;

    if (CU32(c, 0x154) & 0x40000) return -2;
    if (CU32(c, 0x134) & 2) return -2;
    if (CU32(c, 0x140) & 0x01000000) return -2;
    if (!(CU32(c, 0x124) & 2)) {
        if (CS32(c, 0x260) > CS32(c, 0x27C)) return -2;
        if (CU32(c, 0x0) & 0x10) return -2;
    }
    if (!(CU16(c, 0x3C0) & 0x1800)) return -2;
    e = CU32(c, 0x854) & 8;   /* sin coste de chakra en el aire (+0x128 & 0x800) */
    if (e == 0 && CS32(c, 0x28C) < 0x2D00) return -2;
    g = CU32(c, 0x128);
    if (!(g & 0x800) && (g & 0x40000)) return -2;
    sub_retarget(c);
    if (e == 0 || !(g & 0x800)) fn_8003F1EC(c, -0x2D00);
    stats_update_total_num_of_sub_jutsu(1, c);
    if (g & 0x800) {
        lbl_8027706C.v = 0xC2 - ((CU16(c, 0x3C0) >> 12) & 1);
    } else {
        lbl_8027706C.v = (CU16(c, 0x3C0) & 0x1000) ? 0xC0 : 0xC2;
    }
    return lbl_8027706C.v;
}

/* agachado (+0x128 & 8): andar agachado / saltos / esquivas; si no, +0x244 = 6 salvo con la dirección 1 */
s32 fn_8001928C(void* cp) {
    u8* c = (u8*)cp;
    u32 g = CU32(c, 0x128);
    s32 in;
    s32 s;

    if (g & 8) {
        if (g & 2) {
            in = lbl_80277064.v;
            if (in == 4) {
                if (!(CU32(c, 0x154) & 0x04000000)) lbl_8027706C.v = 0x1A;
            } else if (in == 5) {
                if (!(CU32(c, 0x154) & 0x04000000)) lbl_8027706C.v = 0x1B;
            } else if (in == 6) {
                if (!(CU32(c, 0x154) & 0x04000000)) lbl_8027706C.v = 0x1C;
            } else if (in != 1) {
                lbl_8027706C.v = 6;
            }
            if (CU32(c, 0x12C) & 0x01800000) lbl_8027706C.v = 6;
            if (!(CU32(c, 0x154) & 0x80000) && CS32(c, 0x1C) != 0xF) {
                if (CU16(c, 0x3C0) & 0x1000) {
                    stats_update_total_num_of_sidesteps(1, c);
                    lbl_8027706C.v = CS32(c, 0x1C) == 0x11 ? 0x1E : 0x20;
                }
                if (CU16(c, 0x3C0) & 0x800) {
                    stats_update_total_num_of_sidesteps(1, c);
                    lbl_8027706C.v = CS32(c, 0x1C) == 0x11 ? 0x1F : 0x21;
                }
            }
        } else if (!(CU32(c, 0x154) & 0x04000000) && lbl_80277064.v == 4) {
            lbl_8027706C.v = 0x13;
        }
        CU32(c, 0x12C) |= 0x4000;
    } else if (lbl_80277064.v != 1) {
        CS32(c, 0x244) = 6;
    }
    if (CS32(c, 0x23C) == 6 && (s = defense_update(c)) >= 0) return s;
    return -2;
}

/* en el suelo (+0x2DC = espera para levantarse): rodar o levantarse según la dirección; con el equipo en modo
 * especial (GameCfg +0x8/+0x34) puede relevar al compañero */
s32 fn_8001959C(void* cp) {
    u8* c = (u8*)cp;
    u8* gc = (u8*)&lbl_802261D8;
    u32 m;
    u32 v;
    s32 t;

    if (CU32(c, 0x128) & 0x08000000) return lbl_8027706C.v;
    CU32(c, 0x12C) |= 0x8000;
    t = CS32(c, 0x2DC);
    if (t > 0) {
        CS32(c, 0x2DC) = t - CS32(c, 0x238);
        if (CS32(c, 0x2DC) < 0) CS32(c, 0x2DC) = 0;
        if (CU16(c, 0x3C0) & 0x3F) {
            t = CS32(c, 0x2DC);
            if (t != 0) CS32(c, 0x2DC) = t - CS32(c, 0x238);
            if (CS32(c, 0x2DC) < 0) CS32(c, 0x2DC) = 0;
        }
    } else if (t == 0) {
        s32 in = lbl_80277064.v;
        s32 d = in;

        if (CU16(c, 0x3BE) & 0x100) {
            d = in & ~0xC;
            if (in & 4) d |= 8;
            if (in & 8) d |= 4;
        }
        CU32(c, 0x140) &= ~0x01000000u;
        if (CU32(c, 0x128) & 0x20000) {
            lbl_8027706C.v = d == 4 ? 0x76 : d == 8 ? 0x75 : d == 2 ? 0x74 : d == 1 ? 0x73 : 0x71;
        } else {
            lbl_8027706C.v = d == 4 ? 0x7C : d == 8 ? 0x7B : d == 2 ? 0x7A : d == 1 ? 0x79 : 0x77;
        }
    }
    m = CU32(gc, 0x8);
    if (m & 0x8000000C) {
        v = CU32(c, 0x0);
        if ((v & 1) && CS32(c, 0x10) != 0 && (v & 0x10)) {
            gs32 st;

            st.v = 3;
            CU32(c, 0x0) &= ~1u;
            fn_80034808(c, 0, &st, NULL);
            fn_800D091C(c);
        }
        return -2;
    }
    if (CS32(gc, 0x34) <= 2 && !(m & 0x40000000)) return -2;
    v = CU32(c, 0x0);
    if (!(v & 0x10)) return -2;
    if (CU32(c, 0x130) & 0x20) return -2;
    if (v & 0x02001800) return -2;
    {
        gs32 st;
        gs32 st2;
        gf32 fl;
        u32 n;
        u8* o;
        s32 ok = 0;

        fl.v = lbl_802784C0.v;
        st.v = 3;
        sound_queue_add(0x300, 0x223, 0x7F00, 0, 0);
        fn_80034808(c, 0, &st, &fl);
        CS32(c, 0x248) = 0x96;
        CU32(c, 0x130) |= 0x22;
        CU32(c, 0x130) |= 0x40000004;
        if (CU32(gc, 0x8) & 0x40000000) fn_800D0E24(CS32(c, 0x4), 0);
        if (!(CU32(c, 0x0) & 0x00800000)) return -2;
        n = CU32(DP(u8, CU32(c, 0x974)), 0x8);
        if (n == 0) return -2;
        o = DP(u8, CU32(DP(u8, n), 0x0));
        if ((CU32(o, 0x0) & 0x02001800) && !(CU32(o, 0x130) & 0x20) && !(CU32(o, 0x140) & 0x01000000) &&
            !(CU32(o, 0x128) & 0x00100000)) {
            ok = 1;
        }
        if (CS32(o, 0x1C) == 0x11) ok = 1;
        if (ok == 0) return -2;
        if (CU32(o, 0x150) & 4) return -2;
        st2.v = 3;
        fn_80034808(DP(u8, CU32(DP(u8, n), 0x0)), 0, &st2, &fl);
#define NODE DP(u8, CU32(DP(u8, n), 0x0))   /* el asm relee el nodo antes de cada escritura */
        CU32(NODE, 0x0) |= 0x800;
        CS32(NODE, 0x248) = 0x96;
        CS32(NODE, 0x260) = -1;
        CS32(NODE, 0x25C) = -1;
        CS32(NODE, 0x2DC) = -1;
        CU32(NODE, 0x130) |= 0x40000004;
        CU32(NODE, 0x0) |= 0x10;
        CU32(NODE, 0x130) |= 0x22;
        if (CU32(gc, 0x8) & 0x40000000) fn_800D0E24(CS32(NODE, 0x4), 0);
#undef NODE
    }
    return -2;
}
#endif
