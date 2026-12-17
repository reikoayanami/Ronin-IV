/* RKO (27/09/26 14:51) — RKO (27/09/26 14:51) — T5.35: game/save_data.c (0x800056C0-0x8000B420, G4NJDA): partida guardada (lbl_802231E8) y desbloqueos. SG4JDA parchea get_stg_unlocked / get_chr_unlocked_1 / get_chr_unlocked_2 (+0xC: and → li r3, 1: todo desbloqueado, no documentado) y GAME_InitSave (C2 «Background Month Defaults to February» + un sth) → MatchingFor(G4NJDA). En el DOL, su asm original; en el port, C (los desbloqueos tras SCON4()). */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void F_LoadMalloc();
void HSD_Rand();
void OSGetSoundMode();
void SLIB_M_Free__FUlPv();
void fn_80034320();
void fn_80042DE8();
void fn_8004F550();
void fn_800CFF38();
void fn_800CFFA4();
extern u8 jumptable_80205C40[];
extern u8 lbl_80222BA8[];
extern u8 lbl_802231E8[];
extern u8 lbl_80224B58[];
extern u8 lbl_802261D8[];
void load_all_high_scores();
void memset();
void set_rumble();
void set_sound_mode();
void main_menu_show_unlock();
void fn_800057F0();
void get_all_unlocks();
void unlock_checks();
void stats_update_total_num_of_sub_jutsu();
void stats_update_total_num_of_sidesteps();
void stats_update_total_throw_cancel_rate();
void stats_update_total_num_of_throws();
void stats_update_total_projectiles_thrown();
void stats_update_fastest_win_time();
void stats_update_longest_combo();
void stats_update_total_special_jutsu_kos();
void fn_8000A898();
void fn_8000A8C8();
void fn_8000A8FC();
void fn_8000A930();
void fn_8000A960();
void fn_8000A994();
void mission_mode_check_data();
void fn_8000A9F8();
void fn_8000AA2C();
void fn_8000AA60();
void fn_8000AAB8();
void fn_8000AAE8();
void fn_8000AB1C();
void fn_8000AB50();
void save_update_total_matches();
void fn_8000ABA8();
void fn_8000ABBC();
void fn_8000ABD4();
void fn_8000ABE8();
void fn_8000ABFC();
void fn_8000AC14();
void get_voice_samples_2();
void get_voice_samples_1();
void set_voice_samples_2();
void set_voice_samples_1();
void get_chr_file_2();
void get_chr_file_1();
void set_chr_file_2();
void set_chr_file_1();
void fn_8000ACDC();
void fn_8000ACF0();
void fn_8000AD04();
void fn_8000AD18();
void fn_8000AD30();
void fn_8000AD48();
void fn_8000AD60();
void get_stg_unlocked();
void fn_8000AD88();
void fn_8000ADA0();
void get_chr_unlocked_2();
void get_chr_unlocked_1();
void set_chr_unlocked_2();
void set_chr_unlocked_1();
void fn_8000AE10();
void get_options_unlocked();
void fn_8000AE38();
void set_options_unlocked();
void fn_8000AE68();
void fn_8000AE7C();
void fn_8000AE90();
void fn_8000AEA8();
void fn_8000AEC0();
void fn_8000AED4();
void fn_8000AEE8();
void fn_8000AF00();
void fn_8000AF18();
void fn_8000B010();
void fn_8000B024();
void fn_8000B038();
void fn_8000B04C();
void fn_8000B064();
void fn_8000B07C();
void fn_8000B094();
void fn_8000B0A8();
void fn_8000B0BC();
void fn_8000B0D4();
void fn_8000B0EC();
void fn_8000B154();
void GAME_InitSave();

asm void main_menu_show_unlock() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    bl get_all_unlocks
    lis r3, lbl_802261D8@ha
    addi r31, r3, lbl_802261D8@l
    lwz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 23, 23
    bne lbl_80005718
    bl HSD_Rand
    clrlwi r0, r3, 16
    mulli r0, r0, 0x64
    srawi r0, r0, 16
    addze r0, r0
    cmpwi r0, 0x14
    ble lbl_80005718
    li r3, -0x1
    b lbl_800057D0
lbl_80005718:
    lwz r0, 0x8(r31)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    li r4, 0x2d0
    rlwinm r0, r0, 0, 24, 22
    stw r0, 0x8(r31)
    bl F_LoadMalloc
    li r4, 0x0
    mr r30, r3
    li r5, 0x2d0
    bl memset
    mr r31, r30
    li r29, 0x0
    li r28, 0x0
lbl_80005750:
    mr r3, r29
    bl fn_8000A930
    cmpwi r3, 0x0
    beq lbl_8000576C
    sth r29, 0x0(r31)
    addi r31, r31, 0x2
    addi r28, r28, 0x1
lbl_8000576C:
    addi r29, r29, 0x1
    cmpwi r29, 0x168
    blt lbl_80005750
    cmpwi r28, 0x0
    bne lbl_80005798
    lis r3, lbl_80222BA8@ha
    mr r4, r30
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    li r3, -0x1
    b lbl_800057D0
lbl_80005798:
    bl HSD_Rand
    clrlwi r0, r3, 16
    lis r3, lbl_80222BA8@ha
    mullw r0, r28, r0
    mr r4, r30
    addi r3, r3, lbl_80222BA8@l
    srawi r0, r0, 16
    addze r0, r0
    slwi r0, r0, 1
    lhax r31, r30, r0
    bl SLIB_M_Free__FUlPv
    mr r3, r31
    bl fn_8000AA2C
    mr r3, r31
lbl_800057D0:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800057F0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_802231E8@ha
    stw r0, 0x14(r1)
    li r0, 0x0
    stw r31, 0xc(r1)
    addi r31, r3, lbl_802231E8@l
    stw r30, 0x8(r1)
    li r30, 0x0
    stw r0, 0x3c(r31)
lbl_80005818:
    mr r3, r30
    bl fn_8000AAB8
    cmpwi r3, 0x0
    beq lbl_80005834
    lwz r3, 0x3c(r31)
    addi r0, r3, 0x1
    stw r0, 0x3c(r31)
lbl_80005834:
    addi r30, r30, 0x1
    cmpwi r30, 0x168
    blt lbl_80005818
    lwz r0, 0x14(r1)
    lwz r3, 0x3c(r31)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void get_all_unlocks() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_802231E8@ha
    stw r0, 0x14(r1)
    addi r4, r3, lbl_802231E8@l
    li r0, 0x0
    li r3, 0x1
    stw r0, 0xa0(r4)
    stw r0, 0xa4(r4)
    stw r0, 0xa8(r4)
    stw r0, 0xac(r4)
    stw r0, 0xb0(r4)
    stw r0, 0xb4(r4)
    stw r0, 0xb8(r4)
    stw r0, 0xbc(r4)
    stw r0, 0xc0(r4)
    stw r0, 0xc4(r4)
    stw r0, 0xc8(r4)
    stw r0, 0xcc(r4)
    bl fn_8000B0A8
    cmpwi r3, 0x0
    beq lbl_8000851C
    li r3, 0x0
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800058CC
    li r3, 0x0
    bl fn_8000A994
lbl_800058CC:
    li r3, 0x1
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800058E4
    li r3, 0x1
    bl fn_8000A994
lbl_800058E4:
    li r3, 0x2
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800058FC
    li r3, 0x2
    bl fn_8000A994
lbl_800058FC:
    li r3, 0x3
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005914
    li r3, 0x3
    bl fn_8000A994
lbl_80005914:
    li r3, 0x4
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_8000592C
    li r3, 0x4
    bl fn_8000A994
lbl_8000592C:
    li r3, 0x5
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005944
    li r3, 0x5
    bl fn_8000A994
lbl_80005944:
    li r3, 0x6
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_8000595C
    li r3, 0x6
    bl fn_8000A994
lbl_8000595C:
    li r3, 0x7
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005974
    li r3, 0x7
    bl fn_8000A994
lbl_80005974:
    li r3, 0x8
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_8000598C
    li r3, 0x8
    bl fn_8000A994
lbl_8000598C:
    li r3, 0x9
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800059A4
    li r3, 0x9
    bl fn_8000A994
lbl_800059A4:
    li r3, 0xa
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800059BC
    li r3, 0xa
    bl fn_8000A994
lbl_800059BC:
    li r3, 0xb
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800059D4
    li r3, 0xb
    bl fn_8000A994
lbl_800059D4:
    li r3, 0xc
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800059EC
    li r3, 0xc
    bl fn_8000A994
lbl_800059EC:
    li r3, 0xd
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005A04
    li r3, 0xd
    bl fn_8000A994
lbl_80005A04:
    li r3, 0xe
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005A1C
    li r3, 0xe
    bl fn_8000A994
lbl_80005A1C:
    li r3, 0xf
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005A34
    li r3, 0xf
    bl fn_8000A994
lbl_80005A34:
    li r3, 0x20
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80005A5C
    li r3, 0x10
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005A5C
    li r3, 0x10
    bl fn_8000A994
lbl_80005A5C:
    li r3, 0x11
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005A74
    li r3, 0x11
    bl fn_8000A994
lbl_80005A74:
    lis r3, 0x20
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80005A9C
    li r3, 0x12
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005A9C
    li r3, 0x12
    bl fn_8000A994
lbl_80005A9C:
    lis r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80005AC4
    li r3, 0x13
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005AC4
    li r3, 0x13
    bl fn_8000A994
lbl_80005AC4:
    li r3, 0x4
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80005AEC
    li r3, 0x14
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005AEC
    li r3, 0x14
    bl fn_8000A994
lbl_80005AEC:
    li r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80005B14
    li r3, 0x15
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005B14
    li r3, 0x15
    bl fn_8000A994
lbl_80005B14:
    li r3, 0x16
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005B2C
    li r3, 0x16
    bl fn_8000A994
lbl_80005B2C:
    lis r3, 0x2000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80005B54
    li r3, 0x17
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005B54
    li r3, 0x17
    bl fn_8000A994
lbl_80005B54:
    lis r3, 0x8
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80005B7C
    li r3, 0x18
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005B7C
    li r3, 0x18
    bl fn_8000A994
lbl_80005B7C:
    lis r3, 0x4000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80005BA4
    li r3, 0x19
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005BA4
    li r3, 0x19
    bl fn_8000A994
lbl_80005BA4:
    lis r3, 0x1000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80005BCC
    li r3, 0x1a
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005BCC
    li r3, 0x1a
    bl fn_8000A994
lbl_80005BCC:
    li r3, 0x10
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80005BF4
    li r3, 0x1b
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005BF4
    li r3, 0x1b
    bl fn_8000A994
lbl_80005BF4:
    li r3, 0x1c
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005C0C
    li r3, 0x1c
    bl fn_8000A994
lbl_80005C0C:
    li r3, 0x1d
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005C24
    li r3, 0x1d
    bl fn_8000A994
lbl_80005C24:
    li r3, 0x4
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80005C4C
    li r3, 0x1e
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005C4C
    li r3, 0x1e
    bl fn_8000A994
lbl_80005C4C:
    li r3, 0x8
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80005C74
    li r3, 0x1f
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005C74
    li r3, 0x1f
    bl fn_8000A994
lbl_80005C74:
    lis r3, 0x8000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80005C9C
    li r3, 0x20
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005C9C
    li r3, 0x20
    bl fn_8000A994
lbl_80005C9C:
    li r3, 0x20
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80005CC4
    li r3, 0x21
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005CC4
    li r3, 0x21
    bl fn_8000A994
lbl_80005CC4:
    li r3, 0x40
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80005CEC
    li r3, 0x22
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005CEC
    li r3, 0x22
    bl fn_8000A994
lbl_80005CEC:
    li r3, 0x80
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80005D14
    li r3, 0x23
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005D14
    li r3, 0x23
    bl fn_8000A994
lbl_80005D14:
    li r3, 0x0
    li r4, 0x23
    bl fn_8000AA60
    cmpwi r3, 0x0
    beq lbl_80005D40
    li r3, 0x24
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005D40
    li r3, 0x24
    bl fn_8000A994
lbl_80005D40:
    li r3, 0x24
    bl fn_8000AAB8
    cmpwi r3, 0x0
    beq lbl_80005D68
    li r3, 0x25
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005D68
    li r3, 0x25
    bl fn_8000A994
lbl_80005D68:
    li r3, 0x25
    bl fn_8000AAB8
    cmpwi r3, 0x0
    beq lbl_80005D90
    li r3, 0x26
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005D90
    li r3, 0x26
    bl fn_8000A994
lbl_80005D90:
    li r3, 0x27
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005DA8
    li r3, 0x27
    bl fn_8000A994
lbl_80005DA8:
    li r3, 0x28
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005DC0
    li r3, 0x28
    bl fn_8000A994
lbl_80005DC0:
    li r3, 0x29
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005DD8
    li r3, 0x29
    bl fn_8000A994
lbl_80005DD8:
    li r3, 0x2a
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005DF0
    li r3, 0x2a
    bl fn_8000A994
lbl_80005DF0:
    li r3, 0x2b
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005E08
    li r3, 0x2b
    bl fn_8000A994
lbl_80005E08:
    li r3, 0x2c
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005E20
    li r3, 0x2c
    bl fn_8000A994
lbl_80005E20:
    li r3, 0x2d
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005E38
    li r3, 0x2d
    bl fn_8000A994
lbl_80005E38:
    li r3, 0x2e
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005E50
    li r3, 0x2e
    bl fn_8000A994
lbl_80005E50:
    li r3, 0x2f
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005E68
    li r3, 0x2f
    bl fn_8000A994
lbl_80005E68:
    li r3, 0x30
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005E80
    li r3, 0x30
    bl fn_8000A994
lbl_80005E80:
    li r3, 0x31
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005E98
    li r3, 0x31
    bl fn_8000A994
lbl_80005E98:
    li r3, 0x32
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005EB0
    li r3, 0x32
    bl fn_8000A994
lbl_80005EB0:
    li r3, 0x33
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005EC8
    li r3, 0x33
    bl fn_8000A994
lbl_80005EC8:
    li r3, 0x34
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005EE0
    li r3, 0x34
    bl fn_8000A994
lbl_80005EE0:
    li r3, 0x35
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005EF8
    li r3, 0x35
    bl fn_8000A994
lbl_80005EF8:
    li r3, 0x36
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005F10
    li r3, 0x36
    bl fn_8000A994
lbl_80005F10:
    li r3, 0x20
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80005F38
    li r3, 0x37
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005F38
    li r3, 0x37
    bl fn_8000A994
lbl_80005F38:
    li r3, 0x38
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005F50
    li r3, 0x38
    bl fn_8000A994
lbl_80005F50:
    lis r3, 0x20
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80005F78
    li r3, 0x39
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005F78
    li r3, 0x39
    bl fn_8000A994
lbl_80005F78:
    lis r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80005FA0
    li r3, 0x3a
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005FA0
    li r3, 0x3a
    bl fn_8000A994
lbl_80005FA0:
    li r3, 0x4
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80005FC8
    li r3, 0x3b
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005FC8
    li r3, 0x3b
    bl fn_8000A994
lbl_80005FC8:
    li r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80005FF0
    li r3, 0x3c
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80005FF0
    li r3, 0x3c
    bl fn_8000A994
lbl_80005FF0:
    li r3, 0x3d
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006008
    li r3, 0x3d
    bl fn_8000A994
lbl_80006008:
    lis r3, 0x2000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80006030
    li r3, 0x3e
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006030
    li r3, 0x3e
    bl fn_8000A994
lbl_80006030:
    lis r3, 0x8
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80006058
    li r3, 0x3f
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006058
    li r3, 0x3f
    bl fn_8000A994
lbl_80006058:
    lis r3, 0x4000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80006080
    li r3, 0x40
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006080
    li r3, 0x40
    bl fn_8000A994
lbl_80006080:
    lis r3, 0x1000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800060A8
    li r3, 0x41
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800060A8
    li r3, 0x41
    bl fn_8000A994
lbl_800060A8:
    li r3, 0x10
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800060D0
    li r3, 0x42
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800060D0
    li r3, 0x42
    bl fn_8000A994
lbl_800060D0:
    li r3, 0x43
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800060E8
    li r3, 0x43
    bl fn_8000A994
lbl_800060E8:
    li r3, 0x44
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006100
    li r3, 0x44
    bl fn_8000A994
lbl_80006100:
    li r3, 0x4
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80006128
    li r3, 0x45
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006128
    li r3, 0x45
    bl fn_8000A994
lbl_80006128:
    li r3, 0x8
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80006150
    li r3, 0x46
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006150
    li r3, 0x46
    bl fn_8000A994
lbl_80006150:
    lis r3, 0x8000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80006178
    li r3, 0x47
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006178
    li r3, 0x47
    bl fn_8000A994
lbl_80006178:
    li r3, 0x20
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800061A0
    li r3, 0x48
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800061A0
    li r3, 0x48
    bl fn_8000A994
lbl_800061A0:
    li r3, 0x40
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800061C8
    li r3, 0x49
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800061C8
    li r3, 0x49
    bl fn_8000A994
lbl_800061C8:
    li r3, 0x80
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800061F0
    li r3, 0x4a
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800061F0
    li r3, 0x4a
    bl fn_8000A994
lbl_800061F0:
    li r3, 0x8
    bl get_options_unlocked
    cmpwi r3, 0x0
    beq lbl_80006218
    li r3, 0x4b
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006218
    li r3, 0x4b
    bl fn_8000A994
lbl_80006218:
    li r3, 0x4c
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006230
    li r3, 0x4c
    bl fn_8000A994
lbl_80006230:
    li r3, 0x4d
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006248
    li r3, 0x4d
    bl fn_8000A994
lbl_80006248:
    li r3, 0x4e
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006260
    li r3, 0x4e
    bl fn_8000A994
lbl_80006260:
    li r3, 0x4f
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006278
    li r3, 0x4f
    bl fn_8000A994
lbl_80006278:
    li r3, 0x50
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006290
    li r3, 0x50
    bl fn_8000A994
lbl_80006290:
    li r3, 0x51
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800062A8
    li r3, 0x51
    bl fn_8000A994
lbl_800062A8:
    li r3, 0x52
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800062C0
    li r3, 0x52
    bl fn_8000A994
lbl_800062C0:
    li r3, 0x53
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800062D8
    li r3, 0x53
    bl fn_8000A994
lbl_800062D8:
    li r3, 0x54
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800062F0
    li r3, 0x54
    bl fn_8000A994
lbl_800062F0:
    li r3, 0x55
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006308
    li r3, 0x55
    bl fn_8000A994
lbl_80006308:
    li r3, 0x56
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006320
    li r3, 0x56
    bl fn_8000A994
lbl_80006320:
    li r3, 0x57
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006338
    li r3, 0x57
    bl fn_8000A994
lbl_80006338:
    li r3, 0x58
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006350
    li r3, 0x58
    bl fn_8000A994
lbl_80006350:
    li r3, 0x59
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006368
    li r3, 0x59
    bl fn_8000A994
lbl_80006368:
    li r3, 0x5a
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006380
    li r3, 0x5a
    bl fn_8000A994
lbl_80006380:
    li r3, 0x5b
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006398
    li r3, 0x5b
    bl fn_8000A994
lbl_80006398:
    li r3, 0x20
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800063C0
    li r3, 0x5c
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800063C0
    li r3, 0x5c
    bl fn_8000A994
lbl_800063C0:
    li r3, 0x5d
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800063D8
    li r3, 0x5d
    bl fn_8000A994
lbl_800063D8:
    lis r3, 0x20
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80006400
    li r3, 0x5e
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006400
    li r3, 0x5e
    bl fn_8000A994
lbl_80006400:
    lis r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80006428
    li r3, 0x5f
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006428
    li r3, 0x5f
    bl fn_8000A994
lbl_80006428:
    li r3, 0x4
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80006450
    li r3, 0x60
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006450
    li r3, 0x60
    bl fn_8000A994
lbl_80006450:
    li r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80006478
    li r3, 0x61
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006478
    li r3, 0x61
    bl fn_8000A994
lbl_80006478:
    li r3, 0x62
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006490
    li r3, 0x62
    bl fn_8000A994
lbl_80006490:
    lis r3, 0x2000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800064B8
    li r3, 0x63
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800064B8
    li r3, 0x63
    bl fn_8000A994
lbl_800064B8:
    lis r3, 0x8
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800064E0
    li r3, 0x64
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800064E0
    li r3, 0x64
    bl fn_8000A994
lbl_800064E0:
    lis r3, 0x4000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80006508
    li r3, 0x65
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006508
    li r3, 0x65
    bl fn_8000A994
lbl_80006508:
    lis r3, 0x1000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80006530
    li r3, 0x66
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006530
    li r3, 0x66
    bl fn_8000A994
lbl_80006530:
    li r3, 0x10
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80006558
    li r3, 0x67
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006558
    li r3, 0x67
    bl fn_8000A994
lbl_80006558:
    li r3, 0x68
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006570
    li r3, 0x68
    bl fn_8000A994
lbl_80006570:
    li r3, 0x69
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006588
    li r3, 0x69
    bl fn_8000A994
lbl_80006588:
    li r3, 0x4
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800065B0
    li r3, 0x6a
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800065B0
    li r3, 0x6a
    bl fn_8000A994
lbl_800065B0:
    li r3, 0x8
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800065D8
    li r3, 0x6b
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800065D8
    li r3, 0x6b
    bl fn_8000A994
lbl_800065D8:
    lis r3, 0x8000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80006600
    li r3, 0x6c
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006600
    li r3, 0x6c
    bl fn_8000A994
lbl_80006600:
    li r3, 0x20
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80006628
    li r3, 0x6d
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006628
    li r3, 0x6d
    bl fn_8000A994
lbl_80006628:
    li r3, 0x40
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80006650
    li r3, 0x6e
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006650
    li r3, 0x6e
    bl fn_8000A994
lbl_80006650:
    li r3, 0x80
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80006678
    li r3, 0x6f
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006678
    li r3, 0x6f
    bl fn_8000A994
lbl_80006678:
    li r3, 0x8
    bl get_options_unlocked
    cmpwi r3, 0x0
    beq lbl_800066A0
    li r3, 0x70
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800066A0
    li r3, 0x70
    bl fn_8000A994
lbl_800066A0:
    li r3, 0x71
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800066B8
    li r3, 0x71
    bl fn_8000A994
lbl_800066B8:
    li r3, 0x72
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800066D0
    li r3, 0x72
    bl fn_8000A994
lbl_800066D0:
    li r3, 0x73
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800066E8
    li r3, 0x73
    bl fn_8000A994
lbl_800066E8:
    li r3, 0x74
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006700
    li r3, 0x74
    bl fn_8000A994
lbl_80006700:
    li r3, 0x75
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006718
    li r3, 0x75
    bl fn_8000A994
lbl_80006718:
    li r3, 0x76
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006730
    li r3, 0x76
    bl fn_8000A994
lbl_80006730:
    li r3, 0x77
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006748
    li r3, 0x77
    bl fn_8000A994
lbl_80006748:
    li r3, 0x78
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006760
    li r3, 0x78
    bl fn_8000A994
lbl_80006760:
    li r3, 0x79
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006778
    li r3, 0x79
    bl fn_8000A994
lbl_80006778:
    li r3, 0x7a
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006790
    li r3, 0x7a
    bl fn_8000A994
lbl_80006790:
    li r3, 0x7b
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800067A8
    li r3, 0x7b
    bl fn_8000A994
lbl_800067A8:
    li r3, 0x7c
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800067C0
    li r3, 0x7c
    bl fn_8000A994
lbl_800067C0:
    li r3, 0x7d
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800067D8
    li r3, 0x7d
    bl fn_8000A994
lbl_800067D8:
    li r3, 0x7e
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800067F0
    li r3, 0x7e
    bl fn_8000A994
lbl_800067F0:
    li r3, 0x7f
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006808
    li r3, 0x7f
    bl fn_8000A994
lbl_80006808:
    li r3, 0x80
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006820
    li r3, 0x80
    bl fn_8000A994
lbl_80006820:
    li r3, 0x20
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80006848
    li r3, 0x81
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006848
    li r3, 0x81
    bl fn_8000A994
lbl_80006848:
    li r3, 0x82
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006860
    li r3, 0x82
    bl fn_8000A994
lbl_80006860:
    lis r3, 0x20
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80006888
    li r3, 0x83
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006888
    li r3, 0x83
    bl fn_8000A994
lbl_80006888:
    lis r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800068B0
    li r3, 0x84
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800068B0
    li r3, 0x84
    bl fn_8000A994
lbl_800068B0:
    li r3, 0x4
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800068D8
    li r3, 0x85
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800068D8
    li r3, 0x85
    bl fn_8000A994
lbl_800068D8:
    li r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80006900
    li r3, 0x86
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006900
    li r3, 0x86
    bl fn_8000A994
lbl_80006900:
    li r3, 0x87
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006918
    li r3, 0x87
    bl fn_8000A994
lbl_80006918:
    lis r3, 0x2000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80006940
    li r3, 0x88
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006940
    li r3, 0x88
    bl fn_8000A994
lbl_80006940:
    lis r3, 0x8
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80006968
    li r3, 0x89
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006968
    li r3, 0x89
    bl fn_8000A994
lbl_80006968:
    lis r3, 0x4000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80006990
    li r3, 0x8a
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006990
    li r3, 0x8a
    bl fn_8000A994
lbl_80006990:
    lis r3, 0x1000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800069B8
    li r3, 0x8b
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800069B8
    li r3, 0x8b
    bl fn_8000A994
lbl_800069B8:
    li r3, 0x10
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800069E0
    li r3, 0x8c
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800069E0
    li r3, 0x8c
    bl fn_8000A994
lbl_800069E0:
    li r3, 0x8d
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800069F8
    li r3, 0x8d
    bl fn_8000A994
lbl_800069F8:
    li r3, 0x8e
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006A10
    li r3, 0x8e
    bl fn_8000A994
lbl_80006A10:
    li r3, 0x4
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80006A38
    li r3, 0x8f
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006A38
    li r3, 0x8f
    bl fn_8000A994
lbl_80006A38:
    li r3, 0x8
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80006A60
    li r3, 0x90
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006A60
    li r3, 0x90
    bl fn_8000A994
lbl_80006A60:
    lis r3, 0x8000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80006A88
    li r3, 0x91
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006A88
    li r3, 0x91
    bl fn_8000A994
lbl_80006A88:
    li r3, 0x20
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80006AB0
    li r3, 0x92
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006AB0
    li r3, 0x92
    bl fn_8000A994
lbl_80006AB0:
    li r3, 0x40
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80006AD8
    li r3, 0x93
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006AD8
    li r3, 0x93
    bl fn_8000A994
lbl_80006AD8:
    li r3, 0x80
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80006B00
    li r3, 0x94
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006B00
    li r3, 0x94
    bl fn_8000A994
lbl_80006B00:
    li r3, 0x71
    li r4, 0x94
    bl fn_8000AA60
    cmpwi r3, 0x0
    beq lbl_80006B2C
    li r3, 0x95
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006B2C
    li r3, 0x95
    bl fn_8000A994
lbl_80006B2C:
    li r3, 0x95
    bl fn_8000AAB8
    cmpwi r3, 0x0
    beq lbl_80006B54
    li r3, 0x96
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006B54
    li r3, 0x96
    bl fn_8000A994
lbl_80006B54:
    li r3, 0x97
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006B6C
    li r3, 0x97
    bl fn_8000A994
lbl_80006B6C:
    li r3, 0x98
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006B84
    li r3, 0x98
    bl fn_8000A994
lbl_80006B84:
    li r3, 0x99
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006B9C
    li r3, 0x99
    bl fn_8000A994
lbl_80006B9C:
    li r3, 0x9a
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006BB4
    li r3, 0x9a
    bl fn_8000A994
lbl_80006BB4:
    li r3, 0x9b
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006BCC
    li r3, 0x9b
    bl fn_8000A994
lbl_80006BCC:
    li r3, 0x9c
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006BE4
    li r3, 0x9c
    bl fn_8000A994
lbl_80006BE4:
    li r3, 0x9d
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006BFC
    li r3, 0x9d
    bl fn_8000A994
lbl_80006BFC:
    li r3, 0x9e
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006C14
    li r3, 0x9e
    bl fn_8000A994
lbl_80006C14:
    li r3, 0x9f
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006C2C
    li r3, 0x9f
    bl fn_8000A994
lbl_80006C2C:
    li r3, 0xa0
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006C44
    li r3, 0xa0
    bl fn_8000A994
lbl_80006C44:
    li r3, 0xa1
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006C5C
    li r3, 0xa1
    bl fn_8000A994
lbl_80006C5C:
    li r3, 0xa2
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006C74
    li r3, 0xa2
    bl fn_8000A994
lbl_80006C74:
    li r3, 0xa3
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006C8C
    li r3, 0xa3
    bl fn_8000A994
lbl_80006C8C:
    li r3, 0xa4
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006CA4
    li r3, 0xa4
    bl fn_8000A994
lbl_80006CA4:
    li r3, 0xa5
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006CBC
    li r3, 0xa5
    bl fn_8000A994
lbl_80006CBC:
    li r3, 0xa6
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006CD4
    li r3, 0xa6
    bl fn_8000A994
lbl_80006CD4:
    li r3, 0x20
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80006CFC
    li r3, 0xa7
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006CFC
    li r3, 0xa7
    bl fn_8000A994
lbl_80006CFC:
    li r3, 0xa8
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006D14
    li r3, 0xa8
    bl fn_8000A994
lbl_80006D14:
    lis r3, 0x20
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80006D3C
    li r3, 0xa9
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006D3C
    li r3, 0xa9
    bl fn_8000A994
lbl_80006D3C:
    lis r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80006D64
    li r3, 0xaa
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006D64
    li r3, 0xaa
    bl fn_8000A994
lbl_80006D64:
    li r3, 0x4
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80006D8C
    li r3, 0xab
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006D8C
    li r3, 0xab
    bl fn_8000A994
lbl_80006D8C:
    li r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80006DB4
    li r3, 0xac
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006DB4
    li r3, 0xac
    bl fn_8000A994
lbl_80006DB4:
    li r3, 0xad
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006DCC
    li r3, 0xad
    bl fn_8000A994
lbl_80006DCC:
    lis r3, 0x2000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80006DF4
    li r3, 0xae
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006DF4
    li r3, 0xae
    bl fn_8000A994
lbl_80006DF4:
    lis r3, 0x8
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80006E1C
    li r3, 0xaf
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006E1C
    li r3, 0xaf
    bl fn_8000A994
lbl_80006E1C:
    lis r3, 0x4000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80006E44
    li r3, 0xb0
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006E44
    li r3, 0xb0
    bl fn_8000A994
lbl_80006E44:
    lis r3, 0x1000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80006E6C
    li r3, 0xb1
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006E6C
    li r3, 0xb1
    bl fn_8000A994
lbl_80006E6C:
    li r3, 0x10
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80006E94
    li r3, 0xb2
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006E94
    li r3, 0xb2
    bl fn_8000A994
lbl_80006E94:
    li r3, 0xb3
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006EAC
    li r3, 0xb3
    bl fn_8000A994
lbl_80006EAC:
    li r3, 0xb4
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006EC4
    li r3, 0xb4
    bl fn_8000A994
lbl_80006EC4:
    li r3, 0x4
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80006EEC
    li r3, 0xb5
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006EEC
    li r3, 0xb5
    bl fn_8000A994
lbl_80006EEC:
    li r3, 0x8
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80006F14
    li r3, 0xb6
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006F14
    li r3, 0xb6
    bl fn_8000A994
lbl_80006F14:
    lis r3, 0x8000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80006F3C
    li r3, 0xb7
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006F3C
    li r3, 0xb7
    bl fn_8000A994
lbl_80006F3C:
    li r3, 0x20
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80006F64
    li r3, 0xb8
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006F64
    li r3, 0xb8
    bl fn_8000A994
lbl_80006F64:
    li r3, 0x40
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80006F8C
    li r3, 0xb9
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006F8C
    li r3, 0xb9
    bl fn_8000A994
lbl_80006F8C:
    li r3, 0x80
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80006FB4
    li r3, 0xba
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006FB4
    li r3, 0xba
    bl fn_8000A994
lbl_80006FB4:
    li r3, 0x97
    li r4, 0xba
    bl fn_8000AA60
    cmpwi r3, 0x0
    beq lbl_80006FE0
    li r3, 0xbb
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80006FE0
    li r3, 0xbb
    bl fn_8000A994
lbl_80006FE0:
    li r3, 0xbb
    bl fn_8000AAB8
    cmpwi r3, 0x0
    beq lbl_80007008
    li r3, 0xbc
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007008
    li r3, 0xbc
    bl fn_8000A994
lbl_80007008:
    li r3, 0xbd
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007020
    li r3, 0xbd
    bl fn_8000A994
lbl_80007020:
    li r3, 0xbe
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007038
    li r3, 0xbe
    bl fn_8000A994
lbl_80007038:
    li r3, 0xbf
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007050
    li r3, 0xbf
    bl fn_8000A994
lbl_80007050:
    li r3, 0xc0
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007068
    li r3, 0xc0
    bl fn_8000A994
lbl_80007068:
    li r3, 0xc1
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007080
    li r3, 0xc1
    bl fn_8000A994
lbl_80007080:
    li r3, 0xc2
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007098
    li r3, 0xc2
    bl fn_8000A994
lbl_80007098:
    li r3, 0xc3
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800070B0
    li r3, 0xc3
    bl fn_8000A994
lbl_800070B0:
    li r3, 0xc4
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800070C8
    li r3, 0xc4
    bl fn_8000A994
lbl_800070C8:
    li r3, 0xc5
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800070E0
    li r3, 0xc5
    bl fn_8000A994
lbl_800070E0:
    li r3, 0xc6
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800070F8
    li r3, 0xc6
    bl fn_8000A994
lbl_800070F8:
    li r3, 0xc7
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007110
    li r3, 0xc7
    bl fn_8000A994
lbl_80007110:
    li r3, 0xc8
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007128
    li r3, 0xc8
    bl fn_8000A994
lbl_80007128:
    li r3, 0xc9
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007140
    li r3, 0xc9
    bl fn_8000A994
lbl_80007140:
    li r3, 0xca
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007158
    li r3, 0xca
    bl fn_8000A994
lbl_80007158:
    li r3, 0xcb
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007170
    li r3, 0xcb
    bl fn_8000A994
lbl_80007170:
    li r3, 0xcc
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007188
    li r3, 0xcc
    bl fn_8000A994
lbl_80007188:
    li r3, 0x20
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800071B0
    li r3, 0xcd
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800071B0
    li r3, 0xcd
    bl fn_8000A994
lbl_800071B0:
    li r3, 0xce
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800071C8
    li r3, 0xce
    bl fn_8000A994
lbl_800071C8:
    lis r3, 0x20
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800071F0
    li r3, 0xcf
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800071F0
    li r3, 0xcf
    bl fn_8000A994
lbl_800071F0:
    lis r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80007218
    li r3, 0xd0
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007218
    li r3, 0xd0
    bl fn_8000A994
lbl_80007218:
    li r3, 0x4
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80007240
    li r3, 0xd1
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007240
    li r3, 0xd1
    bl fn_8000A994
lbl_80007240:
    li r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80007268
    li r3, 0xd2
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007268
    li r3, 0xd2
    bl fn_8000A994
lbl_80007268:
    li r3, 0xd3
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007280
    li r3, 0xd3
    bl fn_8000A994
lbl_80007280:
    lis r3, 0x2000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800072A8
    li r3, 0xd4
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800072A8
    li r3, 0xd4
    bl fn_8000A994
lbl_800072A8:
    lis r3, 0x8
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800072D0
    li r3, 0xd5
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800072D0
    li r3, 0xd5
    bl fn_8000A994
lbl_800072D0:
    lis r3, 0x4000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800072F8
    li r3, 0xd6
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800072F8
    li r3, 0xd6
    bl fn_8000A994
lbl_800072F8:
    lis r3, 0x1000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80007320
    li r3, 0xd7
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007320
    li r3, 0xd7
    bl fn_8000A994
lbl_80007320:
    li r3, 0x10
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80007348
    li r3, 0xd8
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007348
    li r3, 0xd8
    bl fn_8000A994
lbl_80007348:
    li r3, 0xd9
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007360
    li r3, 0xd9
    bl fn_8000A994
lbl_80007360:
    li r3, 0xda
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007378
    li r3, 0xda
    bl fn_8000A994
lbl_80007378:
    li r3, 0x4
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800073A0
    li r3, 0xdb
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800073A0
    li r3, 0xdb
    bl fn_8000A994
lbl_800073A0:
    li r3, 0x8
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800073C8
    li r3, 0xdc
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800073C8
    li r3, 0xdc
    bl fn_8000A994
lbl_800073C8:
    lis r3, 0x8000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800073F0
    li r3, 0xdd
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800073F0
    li r3, 0xdd
    bl fn_8000A994
lbl_800073F0:
    li r3, 0x20
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80007418
    li r3, 0xde
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007418
    li r3, 0xde
    bl fn_8000A994
lbl_80007418:
    li r3, 0x40
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80007440
    li r3, 0xdf
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007440
    li r3, 0xdf
    bl fn_8000A994
lbl_80007440:
    li r3, 0x80
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80007468
    li r3, 0xe0
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007468
    li r3, 0xe0
    bl fn_8000A994
lbl_80007468:
    li r3, 0xbd
    li r4, 0xe0
    bl fn_8000AA60
    cmpwi r3, 0x0
    beq lbl_80007494
    li r3, 0xe1
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007494
    li r3, 0xe1
    bl fn_8000A994
lbl_80007494:
    li r3, 0xe1
    bl fn_8000AAB8
    cmpwi r3, 0x0
    beq lbl_800074BC
    li r3, 0xe2
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800074BC
    li r3, 0xe2
    bl fn_8000A994
lbl_800074BC:
    li r3, 0x2
    bl get_options_unlocked
    cmpwi r3, 0x0
    beq lbl_800079A8
    li r3, 0xe3
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800074E4
    li r3, 0xe3
    bl fn_8000A994
lbl_800074E4:
    li r3, 0xe4
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800074FC
    li r3, 0xe4
    bl fn_8000A994
lbl_800074FC:
    li r3, 0xe5
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007514
    li r3, 0xe5
    bl fn_8000A994
lbl_80007514:
    li r3, 0xe6
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_8000752C
    li r3, 0xe6
    bl fn_8000A994
lbl_8000752C:
    li r3, 0xe7
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007544
    li r3, 0xe7
    bl fn_8000A994
lbl_80007544:
    li r3, 0xe8
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_8000755C
    li r3, 0xe8
    bl fn_8000A994
lbl_8000755C:
    li r3, 0xe9
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007574
    li r3, 0xe9
    bl fn_8000A994
lbl_80007574:
    li r3, 0xea
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_8000758C
    li r3, 0xea
    bl fn_8000A994
lbl_8000758C:
    li r3, 0xeb
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800075A4
    li r3, 0xeb
    bl fn_8000A994
lbl_800075A4:
    li r3, 0xec
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800075BC
    li r3, 0xec
    bl fn_8000A994
lbl_800075BC:
    li r3, 0xed
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800075D4
    li r3, 0xed
    bl fn_8000A994
lbl_800075D4:
    li r3, 0xee
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800075EC
    li r3, 0xee
    bl fn_8000A994
lbl_800075EC:
    li r3, 0xef
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007604
    li r3, 0xef
    bl fn_8000A994
lbl_80007604:
    li r3, 0xf0
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_8000761C
    li r3, 0xf0
    bl fn_8000A994
lbl_8000761C:
    li r3, 0xf1
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007634
    li r3, 0xf1
    bl fn_8000A994
lbl_80007634:
    li r3, 0xf2
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_8000764C
    li r3, 0xf2
    bl fn_8000A994
lbl_8000764C:
    li r3, 0x20
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80007674
    li r3, 0xf3
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007674
    li r3, 0xf3
    bl fn_8000A994
lbl_80007674:
    li r3, 0xf4
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_8000768C
    li r3, 0xf4
    bl fn_8000A994
lbl_8000768C:
    lis r3, 0x20
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800076B4
    li r3, 0xf5
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800076B4
    li r3, 0xf5
    bl fn_8000A994
lbl_800076B4:
    lis r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800076DC
    li r3, 0xf6
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800076DC
    li r3, 0xf6
    bl fn_8000A994
lbl_800076DC:
    li r3, 0x4
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80007704
    li r3, 0xf7
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007704
    li r3, 0xf7
    bl fn_8000A994
lbl_80007704:
    li r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_8000772C
    li r3, 0xf8
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_8000772C
    li r3, 0xf8
    bl fn_8000A994
lbl_8000772C:
    li r3, 0xf9
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007744
    li r3, 0xf9
    bl fn_8000A994
lbl_80007744:
    lis r3, 0x2000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_8000776C
    li r3, 0xfa
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_8000776C
    li r3, 0xfa
    bl fn_8000A994
lbl_8000776C:
    lis r3, 0x8
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80007794
    li r3, 0xfb
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007794
    li r3, 0xfb
    bl fn_8000A994
lbl_80007794:
    lis r3, 0x4000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800077BC
    li r3, 0xfc
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800077BC
    li r3, 0xfc
    bl fn_8000A994
lbl_800077BC:
    lis r3, 0x1000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800077E4
    li r3, 0xfd
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800077E4
    li r3, 0xfd
    bl fn_8000A994
lbl_800077E4:
    li r3, 0x10
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_8000780C
    li r3, 0xfe
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_8000780C
    li r3, 0xfe
    bl fn_8000A994
lbl_8000780C:
    li r3, 0xff
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007824
    li r3, 0xff
    bl fn_8000A994
lbl_80007824:
    li r3, 0x100
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_8000783C
    li r3, 0x100
    bl fn_8000A994
lbl_8000783C:
    li r3, 0x4
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80007864
    li r3, 0x101
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007864
    li r3, 0x101
    bl fn_8000A994
lbl_80007864:
    li r3, 0x8
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_8000788C
    li r3, 0x102
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_8000788C
    li r3, 0x102
    bl fn_8000A994
lbl_8000788C:
    lis r3, 0x8000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800078B4
    li r3, 0x103
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800078B4
    li r3, 0x103
    bl fn_8000A994
lbl_800078B4:
    li r3, 0x20
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800078DC
    li r3, 0x104
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800078DC
    li r3, 0x104
    bl fn_8000A994
lbl_800078DC:
    li r3, 0x40
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80007904
    li r3, 0x105
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007904
    li r3, 0x105
    bl fn_8000A994
lbl_80007904:
    li r3, 0x80
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_8000792C
    li r3, 0x106
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_8000792C
    li r3, 0x106
    bl fn_8000A994
lbl_8000792C:
    li r3, 0xe3
    li r4, 0x106
    bl fn_8000AA60
    cmpwi r3, 0x0
    beq lbl_80007958
    li r3, 0x107
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007958
    li r3, 0x107
    bl fn_8000A994
lbl_80007958:
    li r3, 0x107
    bl fn_8000AAB8
    cmpwi r3, 0x0
    beq lbl_80007980
    li r3, 0x108
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007980
    li r3, 0x108
    bl fn_8000A994
lbl_80007980:
    li r3, 0x108
    bl fn_8000AAB8
    cmpwi r3, 0x0
    beq lbl_800079A8
    li r3, 0x109
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800079A8
    li r3, 0x109
    bl fn_8000A994
lbl_800079A8:
    li r3, 0x10a
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800079C0
    li r3, 0x10a
    bl fn_8000A994
lbl_800079C0:
    li r3, 0x10a
    bl fn_8000AAB8
    cmpwi r3, 0x0
    beq lbl_800079E8
    li r3, 0x10b
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800079E8
    li r3, 0x10b
    bl fn_8000A994
lbl_800079E8:
    li r3, 0x10b
    bl fn_8000AAB8
    cmpwi r3, 0x0
    beq lbl_80007A10
    li r3, 0x10c
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007A10
    li r3, 0x10c
    bl fn_8000A994
lbl_80007A10:
    li r3, 0x10c
    bl fn_8000AAB8
    cmpwi r3, 0x0
    beq lbl_80007A38
    li r3, 0x10d
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007A38
    li r3, 0x10d
    bl fn_8000A994
lbl_80007A38:
    li r3, 0x10e
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007A50
    li r3, 0x10e
    bl fn_8000A994
lbl_80007A50:
    li r3, 0x8
    bl get_options_unlocked
    cmpwi r3, 0x0
    beq lbl_80007A78
    li r3, 0x10f
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007A78
    li r3, 0x10f
    bl fn_8000A994
lbl_80007A78:
    li r3, 0x110
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007A90
    li r3, 0x110
    bl fn_8000A994
lbl_80007A90:
    li r3, 0x111
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007AA8
    li r3, 0x111
    bl fn_8000A994
lbl_80007AA8:
    li r3, 0x111
    bl fn_8000AAB8
    cmpwi r3, 0x0
    beq lbl_80007AD0
    li r3, 0x112
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007AD0
    li r3, 0x112
    bl fn_8000A994
lbl_80007AD0:
    li r3, 0x112
    bl fn_8000AAB8
    cmpwi r3, 0x0
    beq lbl_80007AF8
    li r3, 0x113
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007AF8
    li r3, 0x113
    bl fn_8000A994
lbl_80007AF8:
    li r3, 0x114
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007B10
    li r3, 0x114
    bl fn_8000A994
lbl_80007B10:
    li r3, 0x114
    bl fn_8000AAB8
    cmpwi r3, 0x0
    beq lbl_80007B38
    li r3, 0x115
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007B38
    li r3, 0x115
    bl fn_8000A994
lbl_80007B38:
    li r3, 0x115
    bl fn_8000AAB8
    cmpwi r3, 0x0
    beq lbl_80007B60
    li r3, 0x116
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007B60
    li r3, 0x116
    bl fn_8000A994
lbl_80007B60:
    li r3, 0x116
    bl fn_8000AAB8
    cmpwi r3, 0x0
    beq lbl_80007B88
    li r3, 0x117
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007B88
    li r3, 0x117
    bl fn_8000A994
lbl_80007B88:
    li r3, 0x118
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007BA0
    li r3, 0x118
    bl fn_8000A994
lbl_80007BA0:
    li r3, 0x118
    bl fn_8000AAB8
    cmpwi r3, 0x0
    beq lbl_80007BC8
    li r3, 0x119
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007BC8
    li r3, 0x119
    bl fn_8000A994
lbl_80007BC8:
    li r3, 0x119
    bl fn_8000AAB8
    cmpwi r3, 0x0
    beq lbl_80007BF0
    li r3, 0x11a
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007BF0
    li r3, 0x11a
    bl fn_8000A994
lbl_80007BF0:
    li r3, 0x11a
    bl fn_8000AAB8
    cmpwi r3, 0x0
    beq lbl_80007C18
    li r3, 0x11b
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007C18
    li r3, 0x11b
    bl fn_8000A994
lbl_80007C18:
    li r3, 0x11c
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007C30
    li r3, 0x11c
    bl fn_8000A994
lbl_80007C30:
    li r3, 0x11d
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007C48
    li r3, 0x11d
    bl fn_8000A994
lbl_80007C48:
    li r3, 0x11e
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007C60
    li r3, 0x11e
    bl fn_8000A994
lbl_80007C60:
    li r3, 0x11f
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007C78
    li r3, 0x11f
    bl fn_8000A994
lbl_80007C78:
    li r3, 0x120
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007C90
    li r3, 0x120
    bl fn_8000A994
lbl_80007C90:
    li r3, 0x121
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007CA8
    li r3, 0x121
    bl fn_8000A994
lbl_80007CA8:
    li r3, 0x122
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007CC0
    li r3, 0x122
    bl fn_8000A994
lbl_80007CC0:
    li r3, 0x123
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007CD8
    li r3, 0x123
    bl fn_8000A994
lbl_80007CD8:
    li r3, 0x124
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007CF0
    li r3, 0x124
    bl fn_8000A994
lbl_80007CF0:
    li r3, 0x125
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007D08
    li r3, 0x125
    bl fn_8000A994
lbl_80007D08:
    li r3, 0x126
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007D20
    li r3, 0x126
    bl fn_8000A994
lbl_80007D20:
    li r3, 0x127
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007D38
    li r3, 0x127
    bl fn_8000A994
lbl_80007D38:
    li r3, 0x128
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007D50
    li r3, 0x128
    bl fn_8000A994
lbl_80007D50:
    li r3, 0x129
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007D68
    li r3, 0x129
    bl fn_8000A994
lbl_80007D68:
    li r3, 0x12a
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007D80
    li r3, 0x12a
    bl fn_8000A994
lbl_80007D80:
    li r3, 0x12b
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007D98
    li r3, 0x12b
    bl fn_8000A994
lbl_80007D98:
    li r3, 0x20
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80007DC0
    li r3, 0x12c
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007DC0
    li r3, 0x12c
    bl fn_8000A994
lbl_80007DC0:
    li r3, 0x12d
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007DD8
    li r3, 0x12d
    bl fn_8000A994
lbl_80007DD8:
    lis r3, 0x20
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80007E00
    li r3, 0x12e
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007E00
    li r3, 0x12e
    bl fn_8000A994
lbl_80007E00:
    lis r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80007E28
    li r3, 0x12f
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007E28
    li r3, 0x12f
    bl fn_8000A994
lbl_80007E28:
    li r3, 0x4
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80007E50
    li r3, 0x130
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007E50
    li r3, 0x130
    bl fn_8000A994
lbl_80007E50:
    li r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80007E78
    li r3, 0x131
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007E78
    li r3, 0x131
    bl fn_8000A994
lbl_80007E78:
    li r3, 0x132
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007E90
    li r3, 0x132
    bl fn_8000A994
lbl_80007E90:
    lis r3, 0x2000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80007EB8
    li r3, 0x133
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007EB8
    li r3, 0x133
    bl fn_8000A994
lbl_80007EB8:
    lis r3, 0x8
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80007EE0
    li r3, 0x134
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007EE0
    li r3, 0x134
    bl fn_8000A994
lbl_80007EE0:
    lis r3, 0x4000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80007F08
    li r3, 0x135
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007F08
    li r3, 0x135
    bl fn_8000A994
lbl_80007F08:
    lis r3, 0x1000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80007F30
    li r3, 0x136
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007F30
    li r3, 0x136
    bl fn_8000A994
lbl_80007F30:
    li r3, 0x10
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80007F58
    li r3, 0x137
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007F58
    li r3, 0x137
    bl fn_8000A994
lbl_80007F58:
    li r3, 0x138
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007F70
    li r3, 0x138
    bl fn_8000A994
lbl_80007F70:
    li r3, 0x139
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007F88
    li r3, 0x139
    bl fn_8000A994
lbl_80007F88:
    li r3, 0x4
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80007FB0
    li r3, 0x13a
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007FB0
    li r3, 0x13a
    bl fn_8000A994
lbl_80007FB0:
    li r3, 0x8
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80007FD8
    li r3, 0x13b
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80007FD8
    li r3, 0x13b
    bl fn_8000A994
lbl_80007FD8:
    lis r3, 0x8000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80008000
    li r3, 0x13c
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80008000
    li r3, 0x13c
    bl fn_8000A994
lbl_80008000:
    li r3, 0x20
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80008028
    li r3, 0x13d
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80008028
    li r3, 0x13d
    bl fn_8000A994
lbl_80008028:
    li r3, 0x40
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80008050
    li r3, 0x13e
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80008050
    li r3, 0x13e
    bl fn_8000A994
lbl_80008050:
    li r3, 0x80
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80008078
    li r3, 0x13f
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80008078
    li r3, 0x13f
    bl fn_8000A994
lbl_80008078:
    li r3, 0x11c
    li r4, 0x13f
    bl fn_8000AA60
    cmpwi r3, 0x0
    beq lbl_800080A4
    li r3, 0x140
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800080A4
    li r3, 0x140
    bl fn_8000A994
lbl_800080A4:
    li r3, 0x140
    bl fn_8000AAB8
    cmpwi r3, 0x0
    beq lbl_800080CC
    li r3, 0x141
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800080CC
    li r3, 0x141
    bl fn_8000A994
lbl_800080CC:
    li r3, 0x141
    bl fn_8000AAB8
    cmpwi r3, 0x0
    beq lbl_800080F4
    li r3, 0x142
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800080F4
    li r3, 0x142
    bl fn_8000A994
lbl_800080F4:
    li r3, 0x143
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_8000810C
    li r3, 0x143
    bl fn_8000A994
lbl_8000810C:
    li r3, 0x144
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80008124
    li r3, 0x144
    bl fn_8000A994
lbl_80008124:
    li r3, 0x145
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_8000813C
    li r3, 0x145
    bl fn_8000A994
lbl_8000813C:
    li r3, 0x40
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80008164
    li r3, 0x146
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80008164
    li r3, 0x146
    bl fn_8000A994
lbl_80008164:
    li r3, 0x147
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_8000817C
    li r3, 0x147
    bl fn_8000A994
lbl_8000817C:
    li r3, 0x148
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80008194
    li r3, 0x148
    bl fn_8000A994
lbl_80008194:
    li r3, 0x149
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800081AC
    li r3, 0x149
    bl fn_8000A994
lbl_800081AC:
    li r3, 0x20
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800081D4
    li r3, 0x14a
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800081D4
    li r3, 0x14a
    bl fn_8000A994
lbl_800081D4:
    li r3, 0x20
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800081FC
    li r3, 0x14b
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800081FC
    li r3, 0x14b
    bl fn_8000A994
lbl_800081FC:
    li r3, 0x14c
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80008214
    li r3, 0x14c
    bl fn_8000A994
lbl_80008214:
    lis r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_8000823C
    li r3, 0x14d
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_8000823C
    li r3, 0x14d
    bl fn_8000A994
lbl_8000823C:
    li r3, 0x14e
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80008254
    li r3, 0x14e
    bl fn_8000A994
lbl_80008254:
    li r3, 0x14f
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_8000826C
    li r3, 0x14f
    bl fn_8000A994
lbl_8000826C:
    li r3, 0x150
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80008284
    li r3, 0x150
    bl fn_8000A994
lbl_80008284:
    li r3, 0x151
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_8000829C
    li r3, 0x151
    bl fn_8000A994
lbl_8000829C:
    li r3, 0x152
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800082B4
    li r3, 0x152
    bl fn_8000A994
lbl_800082B4:
    li r3, 0x153
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800082CC
    li r3, 0x153
    bl fn_8000A994
lbl_800082CC:
    li r3, 0x154
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800082E4
    li r3, 0x154
    bl fn_8000A994
lbl_800082E4:
    lis r3, 0x8
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_8000830C
    li r3, 0x155
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_8000830C
    li r3, 0x155
    bl fn_8000A994
lbl_8000830C:
    li r3, 0x156
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80008324
    li r3, 0x156
    bl fn_8000A994
lbl_80008324:
    li r3, 0x157
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_8000833C
    li r3, 0x157
    bl fn_8000A994
lbl_8000833C:
    lis r3, 0x2000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_80008364
    li r3, 0x158
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80008364
    li r3, 0x158
    bl fn_8000A994
lbl_80008364:
    li r3, 0x159
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_8000837C
    li r3, 0x159
    bl fn_8000A994
lbl_8000837C:
    li r3, 0x15a
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80008394
    li r3, 0x15a
    bl fn_8000A994
lbl_80008394:
    li r3, 0x15b
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800083AC
    li r3, 0x15b
    bl fn_8000A994
lbl_800083AC:
    li r3, 0x15c
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800083C4
    li r3, 0x15c
    bl fn_8000A994
lbl_800083C4:
    li r3, 0x15d
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800083DC
    li r3, 0x15d
    bl fn_8000A994
lbl_800083DC:
    li r3, 0x80
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_80008404
    li r3, 0x15e
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80008404
    li r3, 0x15e
    bl fn_8000A994
lbl_80008404:
    li r3, 0x15f
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_8000841C
    li r3, 0x15f
    bl fn_8000A994
lbl_8000841C:
    li r3, 0x160
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80008434
    li r3, 0x160
    bl fn_8000A994
lbl_80008434:
    li r3, 0x161
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_8000844C
    li r3, 0x161
    bl fn_8000A994
lbl_8000844C:
    li r3, 0x162
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_80008464
    li r3, 0x162
    bl fn_8000A994
lbl_80008464:
    li r3, 0x80
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_8000848C
    li r3, 0x163
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_8000848C
    li r3, 0x163
    bl fn_8000A994
lbl_8000848C:
    lis r3, 0x4000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800084B4
    li r3, 0x164
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800084B4
    li r3, 0x164
    bl fn_8000A994
lbl_800084B4:
    li r3, 0x165
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800084CC
    li r3, 0x165
    bl fn_8000A994
lbl_800084CC:
    li r3, 0x20
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800084F4
    li r3, 0x166
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_800084F4
    li r3, 0x166
    bl fn_8000A994
lbl_800084F4:
    li r3, 0x40
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_8000851C
    li r3, 0x167
    bl mission_mode_check_data
    cmpwi r3, 0x0
    bne lbl_8000851C
    li r3, 0x167
    bl fn_8000A994
lbl_8000851C:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void unlock_checks() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_800057F0
    li r3, 0x1
    bl get_options_unlocked
    cmpwi r3, 0x0
    bne lbl_80008578
    lis r4, lbl_80224B58@ha
    lis r3, 0x21
    addi r4, r4, lbl_80224B58@l
    lwz r4, 0x1608(r4)
    subi r0, r3, 0xa80
    cmplw r4, r0
    blt lbl_80008578
    li r3, 0x1
    bl set_options_unlocked
    li r3, 0x0
    b lbl_8000A324
lbl_80008578:
    li r3, 0x400
    bl get_options_unlocked
    cmpwi r3, 0x0
    bne lbl_800085B4
    lis r3, lbl_802231E8@ha
    addi r4, r3, lbl_802231E8@l
    lwz r3, 0x170(r4)
    lwz r0, 0x16c(r4)
    add r0, r3, r0
    cmplwi r0, 0x32
    blt lbl_800085B4
    li r3, 0x400
    bl set_options_unlocked
    li r3, 0x1
    b lbl_8000A324
lbl_800085B4:
    li r3, 0x2
    bl get_options_unlocked
    cmpwi r3, 0x0
    bne lbl_800085E8
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1624(r3)
    cmplwi r0, 0x14
    blt lbl_800085E8
    li r3, 0x2
    bl set_options_unlocked
    li r3, 0x2
    b lbl_8000A324
lbl_800085E8:
    li r3, 0x100
    bl fn_8000B0A8
    cmpwi r3, 0x0
    bne lbl_8000868C
    li r3, 0x40
    bl fn_8000B0A8
    cmpwi r3, 0x0
    beq lbl_8000868C
    li r3, 0x1
    bl fn_8000AC14
    li r3, 0x2
    bl fn_8000AC14
    li r3, 0x8
    bl fn_8000AC14
    li r3, 0x10
    bl fn_8000AC14
    li r3, 0x20
    bl fn_8000AC14
    lis r3, 0x2000
    bl fn_8000AC14
    lis r3, 0x4000
    bl fn_8000AC14
    lis r3, 0x8000
    bl fn_8000AC14
    li r3, 0x100
    bl fn_8000AC14
    li r3, 0x200
    bl fn_8000AC14
    li r3, 0x1000
    bl fn_8000AC14
    li r3, 0x2000
    bl fn_8000AC14
    lis r3, 0x1
    addi r3, r3, -0x8000
    bl fn_8000AC14
    li r3, 0x1000
    bl set_options_unlocked
    li r3, 0x100
    bl fn_8000B0D4
    li r3, 0x8b
    b lbl_8000A324
lbl_8000868C:
    li r3, 0x1
    bl fn_8000B0A8
    cmpwi r3, 0x0
    bne lbl_800086A4
    li r3, -0x1
    b lbl_8000A324
lbl_800086A4:
    li r3, 0x4
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    bne lbl_800086EC
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x5
    bge lbl_800086DC
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0x32
    blt lbl_800086EC
lbl_800086DC:
    li r3, 0x4
    bl set_chr_unlocked_2
    li r3, 0x3
    b lbl_8000A324
lbl_800086EC:
    li r3, 0x8
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    bne lbl_80008734
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0xa
    bge lbl_80008724
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0x64
    blt lbl_80008734
lbl_80008724:
    li r3, 0x8
    bl set_chr_unlocked_2
    li r3, 0x4
    b lbl_8000A324
lbl_80008734:
    li r3, 0x20
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    bne lbl_8000877C
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0xf
    bge lbl_8000876C
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0x96
    blt lbl_8000877C
lbl_8000876C:
    li r3, 0x20
    bl set_chr_unlocked_1
    li r3, 0x5
    b lbl_8000A324
lbl_8000877C:
    lis r3, 0x20
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    bne lbl_800087C4
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x14
    bge lbl_800087B4
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0xc8
    blt lbl_800087C4
lbl_800087B4:
    lis r3, 0x20
    bl set_chr_unlocked_1
    li r3, 0x6
    b lbl_8000A324
lbl_800087C4:
    lis r3, 0x2
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    bne lbl_8000880C
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x19
    bge lbl_800087FC
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0xfa
    blt lbl_8000880C
lbl_800087FC:
    lis r3, 0x2
    bl set_chr_unlocked_1
    li r3, 0x7
    b lbl_8000A324
lbl_8000880C:
    lis r3, 0x8000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    bne lbl_80008854
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x1e
    bge lbl_80008844
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0x12c
    blt lbl_80008854
lbl_80008844:
    lis r3, 0x8000
    bl set_chr_unlocked_1
    li r3, 0x8
    b lbl_8000A324
lbl_80008854:
    lis r3, 0x1
    addi r3, r3, -0x8000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    bne lbl_800088A4
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x23
    bge lbl_80008890
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0x15e
    blt lbl_800088A4
lbl_80008890:
    lis r3, 0x1
    addi r3, r3, -0x8000
    bl set_chr_unlocked_1
    li r3, 0x9
    b lbl_8000A324
lbl_800088A4:
    li r3, 0x4
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    bne lbl_800088EC
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x28
    bge lbl_800088DC
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0x190
    blt lbl_800088EC
lbl_800088DC:
    li r3, 0x4
    bl set_chr_unlocked_1
    li r3, 0xa
    b lbl_8000A324
lbl_800088EC:
    li r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    bne lbl_80008934
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x2d
    bge lbl_80008924
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0x1c2
    blt lbl_80008934
lbl_80008924:
    li r3, 0x40
    bl set_chr_unlocked_1
    li r3, 0xb
    b lbl_8000A324
lbl_80008934:
    lis r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    bne lbl_8000897C
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x32
    bge lbl_8000896C
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0x1f4
    blt lbl_8000897C
lbl_8000896C:
    lis r3, 0x40
    bl set_chr_unlocked_1
    li r3, 0xc
    b lbl_8000A324
lbl_8000897C:
    li r3, 0x10
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    bne lbl_800089AC
    li r3, 0x14d
    bl fn_8000AAB8
    cmpwi r3, 0x0
    beq lbl_800089AC
    li r3, 0x10
    bl set_chr_unlocked_2
    li r3, 0xd
    b lbl_8000A324
lbl_800089AC:
    lis r3, 0x1000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    bne lbl_800089F4
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x37
    bge lbl_800089E4
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0x226
    blt lbl_800089F4
lbl_800089E4:
    lis r3, 0x1000
    bl set_chr_unlocked_1
    li r3, 0xe
    b lbl_8000A324
lbl_800089F4:
    lis r3, 0x8
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    bne lbl_80008A3C
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x41
    bge lbl_80008A2C
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0x258
    blt lbl_80008A3C
lbl_80008A2C:
    lis r3, 0x8
    bl set_chr_unlocked_1
    li r3, 0xf
    b lbl_8000A324
lbl_80008A3C:
    lis r3, 0x2000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    bne lbl_80008A84
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x4b
    bge lbl_80008A74
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0x28a
    blt lbl_80008A84
lbl_80008A74:
    lis r3, 0x2000
    bl set_chr_unlocked_1
    li r3, 0x10
    b lbl_8000A324
lbl_80008A84:
    li r3, 0x80
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    bne lbl_80008AB4
    li r3, 0x158
    bl fn_8000AAB8
    cmpwi r3, 0x0
    beq lbl_80008AB4
    li r3, 0x80
    bl set_chr_unlocked_2
    li r3, 0x11
    b lbl_8000A324
lbl_80008AB4:
    lis r3, 0x4000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    bne lbl_80008AFC
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x55
    bge lbl_80008AEC
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0x2bc
    blt lbl_80008AFC
lbl_80008AEC:
    lis r3, 0x4000
    bl set_chr_unlocked_1
    li r3, 0x12
    b lbl_8000A324
lbl_80008AFC:
    li r3, 0x100
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    bne lbl_80008B30
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x64
    blt lbl_80008B30
    li r3, 0x100
    bl set_chr_unlocked_2
    li r3, 0x13
    b lbl_8000A324
lbl_80008B30:
    li r3, 0x20
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    bne lbl_80008B64
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x78
    blt lbl_80008B64
    li r3, 0x20
    bl set_chr_unlocked_2
    li r3, 0x14
    b lbl_8000A324
lbl_80008B64:
    li r3, 0x40
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    bne lbl_80008B94
    li r3, 0x14b
    bl fn_8000AAB8
    cmpwi r3, 0x0
    beq lbl_80008B94
    li r3, 0x40
    bl set_chr_unlocked_2
    li r3, 0x15
    b lbl_8000A324
lbl_80008B94:
    lis r3, 0x2
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_80008BDC
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x3
    bge lbl_80008BCC
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0xa
    blt lbl_80008BDC
lbl_80008BCC:
    lis r3, 0x2
    bl fn_8000ADA0
    li r3, 0x16
    b lbl_8000A324
lbl_80008BDC:
    lis r3, 0x4
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_80008C24
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x6
    bge lbl_80008C14
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0x14
    blt lbl_80008C24
lbl_80008C14:
    lis r3, 0x4
    bl fn_8000ADA0
    li r3, 0x17
    b lbl_8000A324
lbl_80008C24:
    lis r3, 0x100
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_80008C6C
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x9
    bge lbl_80008C5C
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0x1e
    blt lbl_80008C6C
lbl_80008C5C:
    lis r3, 0x100
    bl fn_8000ADA0
    li r3, 0x18
    b lbl_8000A324
lbl_80008C6C:
    li r3, 0x1
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_80008CB4
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0xc
    bge lbl_80008CA4
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0x28
    blt lbl_80008CB4
lbl_80008CA4:
    li r3, 0x1
    bl fn_8000ADA0
    li r3, 0x19
    b lbl_8000A324
lbl_80008CB4:
    li r3, 0x2
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_80008CFC
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0xf
    bge lbl_80008CEC
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0x32
    blt lbl_80008CFC
lbl_80008CEC:
    li r3, 0x2
    bl fn_8000ADA0
    li r3, 0x1a
    b lbl_8000A324
lbl_80008CFC:
    li r3, 0x400
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_80008D44
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x12
    bge lbl_80008D34
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0x3c
    blt lbl_80008D44
lbl_80008D34:
    li r3, 0x400
    bl fn_8000ADA0
    li r3, 0x1b
    b lbl_8000A324
lbl_80008D44:
    li r3, 0x40
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_80008D8C
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x15
    bge lbl_80008D7C
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0x46
    blt lbl_80008D8C
lbl_80008D7C:
    li r3, 0x40
    bl fn_8000ADA0
    li r3, 0x1c
    b lbl_8000A324
lbl_80008D8C:
    li r3, 0x800
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_80008DD4
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x18
    bge lbl_80008DC4
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0x50
    blt lbl_80008DD4
lbl_80008DC4:
    li r3, 0x800
    bl fn_8000ADA0
    li r3, 0x1d
    b lbl_8000A324
lbl_80008DD4:
    lis r3, 0x8
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_80008E1C
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x1b
    bge lbl_80008E0C
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0x5a
    blt lbl_80008E1C
lbl_80008E0C:
    lis r3, 0x8
    bl fn_8000ADA0
    li r3, 0x1e
    b lbl_8000A324
lbl_80008E1C:
    lis r3, 0x400
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_80008E64
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x1e
    bge lbl_80008E54
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0x64
    blt lbl_80008E64
lbl_80008E54:
    lis r3, 0x400
    bl fn_8000ADA0
    li r3, 0x1f
    b lbl_8000A324
lbl_80008E64:
    li r3, 0x10
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_80008EAC
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x21
    bge lbl_80008E9C
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0x6e
    blt lbl_80008EAC
lbl_80008E9C:
    li r3, 0x10
    bl fn_8000ADA0
    li r3, 0x20
    b lbl_8000A324
lbl_80008EAC:
    li r3, 0x20
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_80008EF4
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x24
    bge lbl_80008EE4
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0x78
    blt lbl_80008EF4
lbl_80008EE4:
    li r3, 0x20
    bl fn_8000ADA0
    li r3, 0x21
    b lbl_8000A324
lbl_80008EF4:
    li r3, 0x100
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_80008F3C
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x27
    bge lbl_80008F2C
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0x82
    blt lbl_80008F3C
lbl_80008F2C:
    li r3, 0x100
    bl fn_8000ADA0
    li r3, 0x22
    b lbl_8000A324
lbl_80008F3C:
    li r3, 0x4000
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_80008F84
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x2a
    bge lbl_80008F74
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0x8c
    blt lbl_80008F84
lbl_80008F74:
    li r3, 0x4000
    bl fn_8000ADA0
    li r3, 0x23
    b lbl_8000A324
lbl_80008F84:
    li r3, 0x200
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_80008FCC
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x2d
    bge lbl_80008FBC
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0x96
    blt lbl_80008FCC
lbl_80008FBC:
    li r3, 0x200
    bl fn_8000ADA0
    li r3, 0x24
    b lbl_8000A324
lbl_80008FCC:
    lis r3, 0x10
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_80009014
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x30
    bge lbl_80009004
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0xa0
    blt lbl_80009014
lbl_80009004:
    lis r3, 0x10
    bl fn_8000ADA0
    li r3, 0x25
    b lbl_8000A324
lbl_80009014:
    lis r3, 0x1000
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_8000905C
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x33
    bge lbl_8000904C
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0xaa
    blt lbl_8000905C
lbl_8000904C:
    lis r3, 0x1000
    bl fn_8000ADA0
    li r3, 0x26
    b lbl_8000A324
lbl_8000905C:
    li r3, 0x4
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_800090A4
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x36
    bge lbl_80009094
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0xb4
    blt lbl_800090A4
lbl_80009094:
    li r3, 0x4
    bl fn_8000ADA0
    li r3, 0x27
    b lbl_8000A324
lbl_800090A4:
    li r3, 0x8
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_800090EC
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x39
    bge lbl_800090DC
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0xbe
    blt lbl_800090EC
lbl_800090DC:
    li r3, 0x8
    bl fn_8000ADA0
    li r3, 0x28
    b lbl_8000A324
lbl_800090EC:
    li r3, 0x1000
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_80009134
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x3c
    bge lbl_80009124
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0xc8
    blt lbl_80009134
lbl_80009124:
    li r3, 0x1000
    bl fn_8000ADA0
    li r3, 0x29
    b lbl_8000A324
lbl_80009134:
    lis r3, 0x1
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_8000917C
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x3f
    bge lbl_8000916C
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0xd2
    blt lbl_8000917C
lbl_8000916C:
    lis r3, 0x1
    bl fn_8000ADA0
    li r3, 0x2a
    b lbl_8000A324
lbl_8000917C:
    li r3, 0x2000
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_800091C4
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x42
    bge lbl_800091B4
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0xdc
    blt lbl_800091C4
lbl_800091B4:
    li r3, 0x2000
    bl fn_8000ADA0
    li r3, 0x2b
    b lbl_8000A324
lbl_800091C4:
    lis r3, 0x20
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_8000920C
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x45
    bge lbl_800091FC
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0xe6
    blt lbl_8000920C
lbl_800091FC:
    lis r3, 0x20
    bl fn_8000ADA0
    li r3, 0x2c
    b lbl_8000A324
lbl_8000920C:
    lis r3, 0x2000
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_80009254
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x48
    bge lbl_80009244
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    lwz r0, 0x1610(r3)
    cmplwi r0, 0xf0
    blt lbl_80009254
lbl_80009244:
    lis r3, 0x2000
    bl fn_8000ADA0
    li r3, 0x2d
    b lbl_8000A324
lbl_80009254:
    li r3, 0x4
    bl get_options_unlocked
    cmpwi r3, 0x0
    bne lbl_80009284
    li r3, 0x96
    bl fn_8000AAB8
    cmpwi r3, 0x0
    beq lbl_80009284
    li r3, 0x4
    bl set_options_unlocked
    li r3, 0x2e
    b lbl_8000A324
lbl_80009284:
    li r3, 0x8
    bl get_options_unlocked
    cmpwi r3, 0x0
    bne lbl_800092B4
    li r3, 0x109
    bl fn_8000AAB8
    cmpwi r3, 0x0
    beq lbl_800092B4
    li r3, 0x8
    bl set_options_unlocked
    li r3, 0x2f
    b lbl_8000A324
lbl_800092B4:
    li r3, 0x800
    bl get_options_unlocked
    cmpwi r3, 0x0
    bne lbl_800092E4
    li r3, 0x400
    bl fn_8000ABA8
    cmpwi r3, 0x0
    beq lbl_800092E4
    li r3, 0x800
    bl set_options_unlocked
    li r3, 0x3b
    b lbl_8000A324
lbl_800092E4:
    li r3, 0x10
    bl get_options_unlocked
    cmpwi r3, 0x0
    bne lbl_8000931C
    lis r3, 0x353f
    addi r3, r3, 0x7f7f
    bl get_stg_unlocked
    subis r0, r3, 0x353f
    cmplwi r0, 0x7f7f
    bne lbl_8000931C
    li r3, 0x10
    bl set_options_unlocked
    li r3, 0x3c
    b lbl_8000A324
lbl_8000931C:
    li r3, 0x80
    bl get_options_unlocked
    cmpwi r3, 0x0
    bne lbl_80009358
    lis r4, lbl_80224B58@ha
    lis r3, 0xa
    addi r4, r4, lbl_80224B58@l
    lwz r4, 0x1608(r4)
    subi r0, r3, 0x1cc0
    cmplw r4, r0
    blt lbl_80009358
    li r3, 0x80
    bl set_options_unlocked
    li r3, 0x3d
    b lbl_8000A324
lbl_80009358:
    li r3, 0x20
    bl get_options_unlocked
    cmpwi r3, 0x0
    bne lbl_80009390
    lis r3, 0x353f
    addi r3, r3, 0x7f7f
    bl get_stg_unlocked
    subis r0, r3, 0x353f
    cmplwi r0, 0x7f7f
    bne lbl_80009390
    li r3, 0x20
    bl set_options_unlocked
    li r3, 0x3e
    b lbl_8000A324
lbl_80009390:
    li r3, 0x40
    bl get_options_unlocked
    cmpwi r3, 0x0
    bne lbl_800093C0
    lis r3, 0x1
    bl fn_8000B0A8
    cmpwi r3, 0x0
    beq lbl_800093C0
    li r3, 0x40
    bl set_options_unlocked
    li r3, 0x3f
    b lbl_8000A324
lbl_800093C0:
    li r3, 0x100
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800093F0
    li r3, 0x100
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800093F0
    li r3, 0x100
    bl set_chr_file_1
    li r3, 0x40
    b lbl_8000A324
lbl_800093F0:
    li r3, 0x2
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_80009420
    li r3, 0x2
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_80009420
    li r3, 0x2
    bl set_chr_file_1
    li r3, 0x41
    b lbl_8000A324
lbl_80009420:
    li r3, 0x80
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_80009450
    li r3, 0x80
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_80009450
    li r3, 0x80
    bl set_chr_file_1
    li r3, 0x42
    b lbl_8000A324
lbl_80009450:
    li r3, 0x8
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_80009480
    li r3, 0x8
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_80009480
    li r3, 0x8
    bl set_chr_file_1
    li r3, 0x43
    b lbl_8000A324
lbl_80009480:
    li r3, 0x800
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800094B0
    li r3, 0x800
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800094B0
    li r3, 0x800
    bl set_chr_file_1
    li r3, 0x44
    b lbl_8000A324
lbl_800094B0:
    li r3, 0x10
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800094E0
    li r3, 0x10
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800094E0
    li r3, 0x10
    bl set_chr_file_1
    li r3, 0x45
    b lbl_8000A324
lbl_800094E0:
    lis r3, 0x200
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_80009510
    lis r3, 0x200
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_80009510
    lis r3, 0x200
    bl set_chr_file_1
    li r3, 0x46
    b lbl_8000A324
lbl_80009510:
    li r3, 0x2000
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_80009540
    li r3, 0x2000
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_80009540
    li r3, 0x2000
    bl set_chr_file_1
    li r3, 0x47
    b lbl_8000A324
lbl_80009540:
    li r3, 0x400
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_80009570
    li r3, 0x400
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_80009570
    li r3, 0x400
    bl set_chr_file_1
    li r3, 0x48
    b lbl_8000A324
lbl_80009570:
    lis r3, 0x100
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800095A0
    lis r3, 0x100
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800095A0
    lis r3, 0x100
    bl set_chr_file_1
    li r3, 0x49
    b lbl_8000A324
lbl_800095A0:
    li r3, 0x200
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800095D0
    li r3, 0x200
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800095D0
    li r3, 0x200
    bl set_chr_file_1
    li r3, 0x4a
    b lbl_8000A324
lbl_800095D0:
    lis r3, 0x800
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_80009600
    lis r3, 0x800
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_80009600
    lis r3, 0x800
    bl set_chr_file_1
    li r3, 0x4b
    b lbl_8000A324
lbl_80009600:
    lis r3, 0x1
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_80009630
    lis r3, 0x1
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_80009630
    lis r3, 0x1
    bl set_chr_file_1
    li r3, 0x4c
    b lbl_8000A324
lbl_80009630:
    li r3, 0x1000
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_80009660
    li r3, 0x1000
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_80009660
    li r3, 0x1000
    bl set_chr_file_1
    li r3, 0x4d
    b lbl_8000A324
lbl_80009660:
    lis r3, 0x4
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_80009690
    lis r3, 0x4
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_80009690
    lis r3, 0x4
    bl set_chr_file_1
    li r3, 0x4e
    b lbl_8000A324
lbl_80009690:
    li r3, 0x4000
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800096C0
    li r3, 0x4000
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800096C0
    li r3, 0x4000
    bl set_chr_file_1
    li r3, 0x4f
    b lbl_8000A324
lbl_800096C0:
    lis r3, 0x400
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800096F0
    lis r3, 0x400
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800096F0
    lis r3, 0x400
    bl set_chr_file_1
    li r3, 0x50
    b lbl_8000A324
lbl_800096F0:
    li r3, 0x4
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_80009720
    li r3, 0x4
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_80009720
    li r3, 0x4
    bl set_chr_file_1
    li r3, 0x51
    b lbl_8000A324
lbl_80009720:
    li r3, 0x40
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_80009750
    li r3, 0x40
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_80009750
    li r3, 0x40
    bl set_chr_file_1
    li r3, 0x52
    b lbl_8000A324
lbl_80009750:
    li r3, 0x20
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_80009780
    li r3, 0x20
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_80009780
    li r3, 0x20
    bl set_chr_file_1
    li r3, 0x53
    b lbl_8000A324
lbl_80009780:
    lis r3, 0x20
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800097B0
    lis r3, 0x20
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800097B0
    lis r3, 0x20
    bl set_chr_file_1
    li r3, 0x54
    b lbl_8000A324
lbl_800097B0:
    lis r3, 0x40
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800097E0
    lis r3, 0x40
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800097E0
    lis r3, 0x40
    bl set_chr_file_1
    li r3, 0x55
    b lbl_8000A324
lbl_800097E0:
    lis r3, 0x4000
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_80009810
    lis r3, 0x4000
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_80009810
    lis r3, 0x4000
    bl set_chr_file_1
    li r3, 0x56
    b lbl_8000A324
lbl_80009810:
    lis r3, 0x80
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_80009840
    lis r3, 0x80
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_80009840
    lis r3, 0x80
    bl set_chr_file_1
    li r3, 0x57
    b lbl_8000A324
lbl_80009840:
    lis r3, 0x2000
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_80009870
    lis r3, 0x2000
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_80009870
    lis r3, 0x2000
    bl set_chr_file_1
    li r3, 0x58
    b lbl_8000A324
lbl_80009870:
    lis r3, 0x8
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800098A0
    lis r3, 0x8
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800098A0
    lis r3, 0x8
    bl set_chr_file_1
    li r3, 0x59
    b lbl_8000A324
lbl_800098A0:
    li r3, 0x1
    bl get_chr_file_2
    cmpwi r3, 0x0
    bne lbl_800098D0
    li r3, 0x1
    bl fn_8000AEC0
    cmpwi r3, 0x0
    beq lbl_800098D0
    li r3, 0x1
    bl set_chr_file_2
    li r3, 0x5a
    b lbl_8000A324
lbl_800098D0:
    li r3, 0x2
    bl get_chr_file_2
    cmpwi r3, 0x0
    bne lbl_80009900
    li r3, 0x2
    bl fn_8000AEC0
    cmpwi r3, 0x0
    beq lbl_80009900
    li r3, 0x2
    bl set_chr_file_2
    li r3, 0x5b
    b lbl_8000A324
lbl_80009900:
    li r3, 0x4
    bl get_chr_file_2
    cmpwi r3, 0x0
    bne lbl_80009930
    li r3, 0x4
    bl fn_8000AEC0
    cmpwi r3, 0x0
    beq lbl_80009930
    li r3, 0x4
    bl set_chr_file_2
    li r3, 0x5c
    b lbl_8000A324
lbl_80009930:
    li r3, 0x8
    bl get_chr_file_2
    cmpwi r3, 0x0
    bne lbl_80009960
    li r3, 0x8
    bl fn_8000AEC0
    cmpwi r3, 0x0
    beq lbl_80009960
    li r3, 0x8
    bl set_chr_file_2
    li r3, 0x5d
    b lbl_8000A324
lbl_80009960:
    lis r3, 0x8000
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_80009990
    lis r3, 0x8000
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_80009990
    lis r3, 0x8000
    bl set_chr_file_1
    li r3, 0x5e
    b lbl_8000A324
lbl_80009990:
    li r3, 0x80
    bl get_chr_file_2
    cmpwi r3, 0x0
    bne lbl_800099C0
    li r3, 0x80
    bl fn_8000AEC0
    cmpwi r3, 0x0
    beq lbl_800099C0
    li r3, 0x80
    bl set_chr_file_2
    li r3, 0x5f
    b lbl_8000A324
lbl_800099C0:
    lis r3, 0x1000
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800099F0
    lis r3, 0x1000
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800099F0
    lis r3, 0x1000
    bl set_chr_file_1
    li r3, 0x60
    b lbl_8000A324
lbl_800099F0:
    li r3, 0x10
    bl get_chr_file_2
    cmpwi r3, 0x0
    bne lbl_80009A20
    li r3, 0x10
    bl fn_8000AEC0
    cmpwi r3, 0x0
    beq lbl_80009A20
    li r3, 0x10
    bl set_chr_file_2
    li r3, 0x61
    b lbl_8000A324
lbl_80009A20:
    li r3, 0x20
    bl get_chr_file_2
    cmpwi r3, 0x0
    bne lbl_80009A50
    li r3, 0x20
    bl fn_8000AEC0
    cmpwi r3, 0x0
    beq lbl_80009A50
    li r3, 0x20
    bl set_chr_file_2
    li r3, 0x62
    b lbl_8000A324
lbl_80009A50:
    li r3, 0x40
    bl get_chr_file_2
    cmpwi r3, 0x0
    bne lbl_80009A80
    li r3, 0x40
    bl fn_8000AEC0
    cmpwi r3, 0x0
    beq lbl_80009A80
    li r3, 0x40
    bl set_chr_file_2
    li r3, 0x63
    b lbl_8000A324
lbl_80009A80:
    li r3, 0x100
    bl get_chr_file_2
    cmpwi r3, 0x0
    bne lbl_80009AB0
    li r3, 0x100
    bl fn_8000AEC0
    cmpwi r3, 0x0
    beq lbl_80009AB0
    li r3, 0x100
    bl set_chr_file_2
    li r3, 0x64
    b lbl_8000A324
lbl_80009AB0:
    li r3, 0x100
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_80009AE0
    li r3, 0x100
    bl fn_8000AE7C
    cmpwi r3, 0x0
    beq lbl_80009AE0
    li r3, 0x100
    bl set_voice_samples_1
    li r3, 0x65
    b lbl_8000A324
lbl_80009AE0:
    li r3, 0x2
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_80009B10
    li r3, 0x2
    bl fn_8000AE7C
    cmpwi r3, 0x0
    beq lbl_80009B10
    li r3, 0x2
    bl set_voice_samples_1
    li r3, 0x66
    b lbl_8000A324
lbl_80009B10:
    li r3, 0x80
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_80009B40
    li r3, 0x80
    bl fn_8000AE7C
    cmpwi r3, 0x0
    beq lbl_80009B40
    li r3, 0x80
    bl set_voice_samples_1
    li r3, 0x67
    b lbl_8000A324
lbl_80009B40:
    li r3, 0x8
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_80009B70
    li r3, 0x8
    bl fn_8000AE7C
    cmpwi r3, 0x0
    beq lbl_80009B70
    li r3, 0x8
    bl set_voice_samples_1
    li r3, 0x68
    b lbl_8000A324
lbl_80009B70:
    li r3, 0x800
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_80009BA0
    li r3, 0x800
    bl fn_8000AE7C
    cmpwi r3, 0x0
    beq lbl_80009BA0
    li r3, 0x800
    bl set_voice_samples_1
    li r3, 0x69
    b lbl_8000A324
lbl_80009BA0:
    li r3, 0x10
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_80009BD0
    li r3, 0x10
    bl fn_8000AE7C
    cmpwi r3, 0x0
    beq lbl_80009BD0
    li r3, 0x10
    bl set_voice_samples_1
    li r3, 0x6a
    b lbl_8000A324
lbl_80009BD0:
    lis r3, 0x200
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_80009C00
    lis r3, 0x200
    bl fn_8000AE7C
    cmpwi r3, 0x0
    beq lbl_80009C00
    lis r3, 0x200
    bl set_voice_samples_1
    li r3, 0x6b
    b lbl_8000A324
lbl_80009C00:
    li r3, 0x2000
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_80009C30
    li r3, 0x2000
    bl fn_8000AE7C
    cmpwi r3, 0x0
    beq lbl_80009C30
    li r3, 0x2000
    bl set_voice_samples_1
    li r3, 0x6c
    b lbl_8000A324
lbl_80009C30:
    li r3, 0x400
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_80009C60
    li r3, 0x400
    bl fn_8000AE7C
    cmpwi r3, 0x0
    beq lbl_80009C60
    li r3, 0x400
    bl set_voice_samples_1
    li r3, 0x6d
    b lbl_8000A324
lbl_80009C60:
    lis r3, 0x100
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_80009C90
    lis r3, 0x100
    bl fn_8000AE7C
    cmpwi r3, 0x0
    beq lbl_80009C90
    lis r3, 0x100
    bl set_voice_samples_1
    li r3, 0x6e
    b lbl_8000A324
lbl_80009C90:
    li r3, 0x200
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_80009CC0
    li r3, 0x200
    bl fn_8000AE7C
    cmpwi r3, 0x0
    beq lbl_80009CC0
    li r3, 0x200
    bl set_voice_samples_1
    li r3, 0x6f
    b lbl_8000A324
lbl_80009CC0:
    lis r3, 0x800
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_80009CF0
    lis r3, 0x800
    bl fn_8000AE7C
    cmpwi r3, 0x0
    beq lbl_80009CF0
    lis r3, 0x800
    bl set_voice_samples_1
    li r3, 0x70
    b lbl_8000A324
lbl_80009CF0:
    lis r3, 0x1
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_80009D20
    lis r3, 0x1
    bl fn_8000AE7C
    cmpwi r3, 0x0
    beq lbl_80009D20
    lis r3, 0x1
    bl set_voice_samples_1
    li r3, 0x71
    b lbl_8000A324
lbl_80009D20:
    li r3, 0x1000
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_80009D50
    li r3, 0x1000
    bl fn_8000AE7C
    cmpwi r3, 0x0
    beq lbl_80009D50
    li r3, 0x1000
    bl set_voice_samples_1
    li r3, 0x72
    b lbl_8000A324
lbl_80009D50:
    lis r3, 0x4
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_80009D80
    lis r3, 0x4
    bl fn_8000AE7C
    cmpwi r3, 0x0
    beq lbl_80009D80
    lis r3, 0x4
    bl set_voice_samples_1
    li r3, 0x73
    b lbl_8000A324
lbl_80009D80:
    li r3, 0x4000
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_80009DB0
    li r3, 0x4000
    bl fn_8000AE7C
    cmpwi r3, 0x0
    beq lbl_80009DB0
    li r3, 0x4000
    bl set_voice_samples_1
    li r3, 0x74
    b lbl_8000A324
lbl_80009DB0:
    lis r3, 0x400
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_80009DE0
    lis r3, 0x400
    bl fn_8000AE7C
    cmpwi r3, 0x0
    beq lbl_80009DE0
    lis r3, 0x400
    bl set_voice_samples_1
    li r3, 0x75
    b lbl_8000A324
lbl_80009DE0:
    li r3, 0x4
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_80009E10
    li r3, 0x4
    bl fn_8000AE7C
    cmpwi r3, 0x0
    beq lbl_80009E10
    li r3, 0x4
    bl set_voice_samples_1
    li r3, 0x76
    b lbl_8000A324
lbl_80009E10:
    li r3, 0x40
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_80009E40
    li r3, 0x40
    bl fn_8000AE7C
    cmpwi r3, 0x0
    beq lbl_80009E40
    li r3, 0x40
    bl set_voice_samples_1
    li r3, 0x77
    b lbl_8000A324
lbl_80009E40:
    li r3, 0x20
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_80009E70
    li r3, 0x20
    bl fn_8000AE7C
    cmpwi r3, 0x0
    beq lbl_80009E70
    li r3, 0x20
    bl set_voice_samples_1
    li r3, 0x78
    b lbl_8000A324
lbl_80009E70:
    lis r3, 0x20
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_80009EA0
    lis r3, 0x20
    bl fn_8000AE7C
    cmpwi r3, 0x0
    beq lbl_80009EA0
    lis r3, 0x20
    bl set_voice_samples_1
    li r3, 0x79
    b lbl_8000A324
lbl_80009EA0:
    lis r3, 0x40
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_80009ED0
    lis r3, 0x40
    bl fn_8000AE7C
    cmpwi r3, 0x0
    beq lbl_80009ED0
    lis r3, 0x40
    bl set_voice_samples_1
    li r3, 0x7a
    b lbl_8000A324
lbl_80009ED0:
    lis r3, 0x4000
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_80009F00
    lis r3, 0x4000
    bl fn_8000AE7C
    cmpwi r3, 0x0
    beq lbl_80009F00
    lis r3, 0x4000
    bl set_voice_samples_1
    li r3, 0x7b
    b lbl_8000A324
lbl_80009F00:
    lis r3, 0x80
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_80009F30
    lis r3, 0x80
    bl fn_8000AE7C
    cmpwi r3, 0x0
    beq lbl_80009F30
    lis r3, 0x80
    bl set_voice_samples_1
    li r3, 0x7c
    b lbl_8000A324
lbl_80009F30:
    lis r3, 0x2000
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_80009F60
    lis r3, 0x2000
    bl fn_8000AE7C
    cmpwi r3, 0x0
    beq lbl_80009F60
    lis r3, 0x2000
    bl set_voice_samples_1
    li r3, 0x7d
    b lbl_8000A324
lbl_80009F60:
    lis r3, 0x8
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_80009F90
    lis r3, 0x8
    bl fn_8000AE7C
    cmpwi r3, 0x0
    beq lbl_80009F90
    lis r3, 0x8
    bl set_voice_samples_1
    li r3, 0x7e
    b lbl_8000A324
lbl_80009F90:
    li r3, 0x1
    bl get_voice_samples_2
    cmpwi r3, 0x0
    bne lbl_80009FC0
    li r3, 0x1
    bl fn_8000AE68
    cmpwi r3, 0x0
    beq lbl_80009FC0
    li r3, 0x1
    bl set_voice_samples_2
    li r3, 0x7f
    b lbl_8000A324
lbl_80009FC0:
    li r3, 0x2
    bl get_voice_samples_2
    cmpwi r3, 0x0
    bne lbl_80009FF0
    li r3, 0x2
    bl fn_8000AE68
    cmpwi r3, 0x0
    beq lbl_80009FF0
    li r3, 0x2
    bl set_voice_samples_2
    li r3, 0x80
    b lbl_8000A324
lbl_80009FF0:
    li r3, 0x4
    bl get_voice_samples_2
    cmpwi r3, 0x0
    bne lbl_8000A020
    li r3, 0x4
    bl fn_8000AE68
    cmpwi r3, 0x0
    beq lbl_8000A020
    li r3, 0x4
    bl set_voice_samples_2
    li r3, 0x81
    b lbl_8000A324
lbl_8000A020:
    li r3, 0x8
    bl get_voice_samples_2
    cmpwi r3, 0x0
    bne lbl_8000A050
    li r3, 0x8
    bl fn_8000AE68
    cmpwi r3, 0x0
    beq lbl_8000A050
    li r3, 0x8
    bl set_voice_samples_2
    li r3, 0x82
    b lbl_8000A324
lbl_8000A050:
    lis r3, 0x8000
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_8000A080
    lis r3, 0x8000
    bl fn_8000AE7C
    cmpwi r3, 0x0
    beq lbl_8000A080
    lis r3, 0x8000
    bl set_voice_samples_1
    li r3, 0x83
    b lbl_8000A324
lbl_8000A080:
    li r3, 0x80
    bl get_voice_samples_2
    cmpwi r3, 0x0
    bne lbl_8000A0B0
    li r3, 0x80
    bl fn_8000AE68
    cmpwi r3, 0x0
    beq lbl_8000A0B0
    li r3, 0x80
    bl set_voice_samples_2
    li r3, 0x84
    b lbl_8000A324
lbl_8000A0B0:
    lis r3, 0x1000
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_8000A0E0
    lis r3, 0x1000
    bl fn_8000AE7C
    cmpwi r3, 0x0
    beq lbl_8000A0E0
    lis r3, 0x1000
    bl set_voice_samples_1
    li r3, 0x85
    b lbl_8000A324
lbl_8000A0E0:
    li r3, 0x10
    bl get_voice_samples_2
    cmpwi r3, 0x0
    bne lbl_8000A110
    li r3, 0x10
    bl fn_8000AE68
    cmpwi r3, 0x0
    beq lbl_8000A110
    li r3, 0x10
    bl set_voice_samples_2
    li r3, 0x86
    b lbl_8000A324
lbl_8000A110:
    li r3, 0x20
    bl get_voice_samples_2
    cmpwi r3, 0x0
    bne lbl_8000A140
    li r3, 0x20
    bl fn_8000AE68
    cmpwi r3, 0x0
    beq lbl_8000A140
    li r3, 0x20
    bl set_voice_samples_2
    li r3, 0x87
    b lbl_8000A324
lbl_8000A140:
    li r3, 0x40
    bl get_voice_samples_2
    cmpwi r3, 0x0
    bne lbl_8000A170
    li r3, 0x40
    bl fn_8000AE68
    cmpwi r3, 0x0
    beq lbl_8000A170
    li r3, 0x40
    bl set_voice_samples_2
    li r3, 0x88
    b lbl_8000A324
lbl_8000A170:
    li r3, 0x100
    bl get_voice_samples_2
    cmpwi r3, 0x0
    bne lbl_8000A1A0
    li r3, 0x100
    bl fn_8000AE68
    cmpwi r3, 0x0
    beq lbl_8000A1A0
    li r3, 0x100
    bl set_voice_samples_2
    li r3, 0x89
    b lbl_8000A324
lbl_8000A1A0:
    li r3, 0x1000
    bl get_options_unlocked
    cmpwi r3, 0x0
    beq lbl_8000A1C0
    li r3, 0x100
    bl fn_8000B0A8
    cmpwi r3, 0x0
    bne lbl_8000A258
lbl_8000A1C0:
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x14
    blt lbl_8000A258
    li r3, 0x1
    bl fn_8000AC14
    li r3, 0x2
    bl fn_8000AC14
    li r3, 0x8
    bl fn_8000AC14
    li r3, 0x10
    bl fn_8000AC14
    li r3, 0x20
    bl fn_8000AC14
    lis r3, 0x2000
    bl fn_8000AC14
    lis r3, 0x4000
    bl fn_8000AC14
    lis r3, 0x8000
    bl fn_8000AC14
    li r3, 0x100
    bl fn_8000AC14
    li r3, 0x200
    bl fn_8000AC14
    li r3, 0x1000
    bl fn_8000AC14
    li r3, 0x2000
    bl fn_8000AC14
    lis r3, 0x1
    addi r3, r3, -0x8000
    bl fn_8000AC14
    li r3, 0x1000
    bl set_options_unlocked
    li r3, 0x100
    bl fn_8000B0D4
    li r3, 0x8a
    b lbl_8000A324
lbl_8000A258:
    lis r3, 0x1
    addi r3, r3, -0x8000
    bl get_options_unlocked
    cmpwi r3, 0x0
    bne lbl_8000A290
    li r3, 0x400
    bl fn_8000B0A8
    cmpwi r3, 0x0
    beq lbl_8000A290
    lis r3, 0x1
    addi r3, r3, -0x8000
    bl set_options_unlocked
    li r3, 0x8c
    b lbl_8000A324
lbl_8000A290:
    lis r3, 0x1
    bl get_options_unlocked
    cmpwi r3, 0x0
    bne lbl_8000A2C0
    li r3, 0x400
    bl fn_8000B0A8
    cmpwi r3, 0x0
    beq lbl_8000A2C0
    lis r3, 0x1
    bl set_options_unlocked
    li r3, 0x8d
    b lbl_8000A324
lbl_8000A2C0:
    lis r3, 0x2
    bl get_options_unlocked
    cmpwi r3, 0x0
    bne lbl_8000A2F0
    li r3, 0x800
    bl fn_8000B0A8
    cmpwi r3, 0x0
    beq lbl_8000A2F0
    lis r3, 0x2
    bl set_options_unlocked
    li r3, 0x8e
    b lbl_8000A324
lbl_8000A2F0:
    lis r3, 0x4
    bl get_options_unlocked
    cmpwi r3, 0x0
    bne lbl_8000A320
    li r3, 0x1000
    bl fn_8000B0A8
    cmpwi r3, 0x0
    beq lbl_8000A320
    lis r3, 0x4
    bl set_options_unlocked
    li r3, 0x8f
    b lbl_8000A324
lbl_8000A320:
    li r3, -0x1
lbl_8000A324:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void stats_update_total_num_of_sub_jutsu() {
    nofralloc
    cmplwi r4, 0x0
    beqlr
    lwz r0, 0x10(r4)
    cmpwi r0, 0x0
    bnelr
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x14(r4)
    cmpwi r0, 0x8
    bge lbl_8000A374
    cmpwi r0, 0x1
    beqlr
    blt lbl_8000A38C
    cmpwi r0, 0x6
    bgelr
    b lbl_8000A38C
lbl_8000A374:
    cmpwi r0, 0xc
    bge lbl_8000A38C
    cmpwi r0, 0xa
    bgelr
    b lbl_8000A38C
    blr
lbl_8000A38C:
    lis r5, lbl_802231E8@ha
    lis r4, 0xf
    addi r6, r5, lbl_802231E8@l
    lwz r5, 0x18c(r6)
    addi r0, r4, 0x423f
    add r3, r5, r3
    cmplw r3, r0
    stw r3, 0x18c(r6)
    blelr
    stw r0, 0x18c(r6)
    blr
}

asm void stats_update_total_num_of_sidesteps() {
    nofralloc
    cmplwi r4, 0x0
    beqlr
    lwz r0, 0x10(r4)
    cmpwi r0, 0x0
    bnelr
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x14(r4)
    cmpwi r0, 0x8
    bge lbl_8000A3F8
    cmpwi r0, 0x1
    beqlr
    blt lbl_8000A410
    cmpwi r0, 0x6
    bgelr
    b lbl_8000A410
lbl_8000A3F8:
    cmpwi r0, 0xc
    bge lbl_8000A410
    cmpwi r0, 0xa
    bgelr
    b lbl_8000A410
    blr
lbl_8000A410:
    lis r5, lbl_802231E8@ha
    lis r4, 0xf
    addi r6, r5, lbl_802231E8@l
    lwz r5, 0x188(r6)
    addi r0, r4, 0x423f
    add r3, r5, r3
    cmplw r3, r0
    stw r3, 0x188(r6)
    blelr
    stw r0, 0x188(r6)
    blr
}

asm void stats_update_total_throw_cancel_rate() {
    nofralloc
    cmplwi r4, 0x0
    beqlr
    lwz r0, 0x10(r4)
    cmpwi r0, 0x0
    bnelr
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x14(r4)
    cmpwi r0, 0x8
    bge lbl_8000A47C
    cmpwi r0, 0x1
    beqlr
    blt lbl_8000A494
    cmpwi r0, 0x6
    bgelr
    b lbl_8000A494
lbl_8000A47C:
    cmpwi r0, 0xc
    bge lbl_8000A494
    cmpwi r0, 0xa
    bgelr
    b lbl_8000A494
    blr
lbl_8000A494:
    lis r5, lbl_802231E8@ha
    lis r4, 0xf
    addi r6, r5, lbl_802231E8@l
    lwz r5, 0x184(r6)
    addi r0, r4, 0x423f
    add r3, r5, r3
    cmplw r3, r0
    stw r3, 0x184(r6)
    blelr
    stw r0, 0x184(r6)
    blr
}

asm void stats_update_total_num_of_throws() {
    nofralloc
    cmplwi r4, 0x0
    beqlr
    lwz r0, 0x10(r4)
    cmpwi r0, 0x0
    bnelr
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x14(r4)
    cmpwi r0, 0x8
    bge lbl_8000A500
    cmpwi r0, 0x1
    beqlr
    blt lbl_8000A518
    cmpwi r0, 0x6
    bgelr
    b lbl_8000A518
lbl_8000A500:
    cmpwi r0, 0xc
    bge lbl_8000A518
    cmpwi r0, 0xa
    bgelr
    b lbl_8000A518
    blr
lbl_8000A518:
    lis r5, lbl_802231E8@ha
    lis r4, 0xf
    addi r6, r5, lbl_802231E8@l
    lwz r5, 0x180(r6)
    addi r0, r4, 0x423f
    add r3, r5, r3
    cmplw r3, r0
    stw r3, 0x180(r6)
    blelr
    stw r0, 0x180(r6)
    blr
}

asm void stats_update_total_projectiles_thrown() {
    nofralloc
    cmplwi r4, 0x0
    beqlr
    lwz r0, 0x10(r4)
    cmpwi r0, 0x0
    bnelr
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x14(r4)
    cmpwi r0, 0x8
    bge lbl_8000A584
    cmpwi r0, 0x1
    beqlr
    blt lbl_8000A59C
    cmpwi r0, 0x6
    bgelr
    b lbl_8000A59C
lbl_8000A584:
    cmpwi r0, 0xc
    bge lbl_8000A59C
    cmpwi r0, 0xa
    bgelr
    b lbl_8000A59C
    blr
lbl_8000A59C:
    lis r5, lbl_802231E8@ha
    lis r4, 0xf
    addi r6, r5, lbl_802231E8@l
    lwz r5, 0x17c(r6)
    addi r0, r4, 0x423f
    add r3, r5, r3
    cmplw r3, r0
    stw r3, 0x17c(r6)
    blelr
    stw r0, 0x17c(r6)
    blr
}

asm void stats_update_fastest_win_time() {
    nofralloc
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0xac(r4)
    cmpwi r0, 0x3
    beqlr
    bge lbl_8000A5F8
    cmpwi r0, 0x1
    beq lbl_8000A610
    bge lbl_8000A618
    cmpwi r0, 0x0
    bge lbl_8000A608
    b lbl_8000A630
lbl_8000A5F8:
    cmpwi r0, 0x5
    beq lbl_8000A62C
    bge lbl_8000A630
    b lbl_8000A624
lbl_8000A608:
    li r5, 0x708
    b lbl_8000A630
lbl_8000A610:
    li r5, 0xe10
    b lbl_8000A630
lbl_8000A618:
    li r5, 0x1518
    b lbl_8000A630
    blr
lbl_8000A624:
    li r5, 0x3c
    b lbl_8000A630
lbl_8000A62C:
    li r5, 0x2a30
lbl_8000A630:
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x14(r4)
    cmpwi r0, 0x12
    beq lbl_8000A660
    bge lbl_8000A654
    cmpwi r0, 0x9
    beq lbl_8000A660
    b lbl_8000A66C
lbl_8000A654:
    cmpwi r0, 0x1b
    beq lbl_8000A668
    b lbl_8000A66C
lbl_8000A660:
    li r5, 0xe10
    b lbl_8000A66C
lbl_8000A668:
    li r5, 0x2a30
lbl_8000A66C:
    cmplwi r0, 0x1a
    subf r4, r3, r5
    bgt lbl_8000A694
    lis r3, jumptable_80205C40@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80205C40@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    blr
lbl_8000A694:
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x178(r3)
    cmplw r4, r0
    bgelr
    stw r4, 0x178(r3)
    blr
}

asm void stats_update_longest_combo() {
    nofralloc
    cmplwi r4, 0x0
    beqlr
    lwz r0, 0x10(r4)
    cmpwi r0, 0x0
    bnelr
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x34(r4)
    cmpwi r0, 0x2
    bgtlr
    lwz r0, 0x14(r4)
    cmpwi r0, 0x8
    bge lbl_8000A6FC
    cmpwi r0, 0x1
    beqlr
    blt lbl_8000A714
    cmpwi r0, 0x6
    bgelr
    b lbl_8000A714
lbl_8000A6FC:
    cmpwi r0, 0xc
    bge lbl_8000A714
    cmpwi r0, 0xa
    bgelr
    b lbl_8000A714
    blr
lbl_8000A714:
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x174(r4)
    cmplw r3, r0
    blelr
    stw r3, 0x174(r4)
    blr
}

asm void stats_update_total_special_jutsu_kos() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    beq lbl_8000A884
    lwz r0, 0x10(r4)
    cmpwi r0, 0x0
    beq lbl_8000A778
    mr r3, r4
    bl fn_8004F550
    cmplwi r3, 0x0
    beq lbl_8000A884
    lwz r0, 0x10(r3)
    cmpwi r0, 0x0
    beq lbl_8000A77C
    b lbl_8000A884
lbl_8000A778:
    mr r3, r4
lbl_8000A77C:
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x14(r4)
    cmpwi r0, 0x8
    bge lbl_8000A7A8
    cmpwi r0, 0x1
    beq lbl_8000A884
    blt lbl_8000A7C0
    cmpwi r0, 0x6
    bge lbl_8000A884
    b lbl_8000A7C0
lbl_8000A7A8:
    cmpwi r0, 0xc
    bge lbl_8000A7C0
    cmpwi r0, 0xa
    bge lbl_8000A884
    b lbl_8000A7C0
    b lbl_8000A884
lbl_8000A7C0:
    lwz r6, 0x34(r3)
    cmplwi r6, 0x0
    beq lbl_8000A824
    lwz r0, 0x14c(r3)
    rlwinm. r0, r0, 0, 13, 13
    beq lbl_8000A800
    lwz r5, 0x80(r6)
    lis r4, 0xf
    addi r0, r4, 0x423f
    add r4, r5, r31
    stw r4, 0x80(r6)
    lwz r4, 0x80(r6)
    cmpw r4, r0
    ble lbl_8000A824
    stw r0, 0x80(r6)
    b lbl_8000A824
lbl_8000A800:
    lwz r5, 0x7c(r6)
    lis r4, 0xf
    addi r0, r4, 0x423f
    add r4, r5, r31
    stw r4, 0x7c(r6)
    lwz r4, 0x7c(r6)
    cmpw r4, r0
    ble lbl_8000A824
    stw r0, 0x7c(r6)
lbl_8000A824:
    lwz r0, 0x14c(r3)
    rlwinm. r0, r0, 0, 13, 13
    beq lbl_8000A85C
    lis r4, lbl_802231E8@ha
    lis r3, 0xf
    addi r5, r4, lbl_802231E8@l
    lwz r4, 0x170(r5)
    addi r0, r3, 0x423f
    add r3, r4, r31
    cmplw r3, r0
    stw r3, 0x170(r5)
    ble lbl_8000A884
    stw r0, 0x170(r5)
    b lbl_8000A884
lbl_8000A85C:
    lis r4, lbl_802231E8@ha
    lis r3, 0xf
    addi r5, r4, lbl_802231E8@l
    lwz r4, 0x16c(r5)
    addi r0, r3, 0x423f
    add r3, r4, r31
    cmplw r3, r0
    stw r3, 0x16c(r5)
    ble lbl_8000A884
    stw r0, 0x16c(r5)
lbl_8000A884:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8000A898() {
    nofralloc
    srawi r0, r3, 5
    lis r5, lbl_802231E8@ha
    addze r4, r0
    clrlwi r0, r3, 27
    addi r5, r5, lbl_802231E8@l
    li r3, 0x1
    slwi r4, r4, 2
    add r4, r5, r4
    slw r0, r3, r0
    lwz r3, 0xd0(r4)
    and r3, r3, r0
    blr
}

asm void fn_8000A8C8() {
    nofralloc
    srawi r0, r3, 5
    lis r5, lbl_802231E8@ha
    addze r4, r0
    addi r5, r5, lbl_802231E8@l
    clrlwi r0, r3, 27
    slwi r4, r4, 2
    li r3, 0x1
    add r4, r5, r4
    slw r0, r3, r0
    lwz r3, 0xd0(r4)
    andc r0, r3, r0
    stw r0, 0xd0(r4)
    blr
}

asm void fn_8000A8FC() {
    nofralloc
    srawi r0, r3, 5
    lis r5, lbl_802231E8@ha
    addze r4, r0
    clrlwi r0, r3, 27
    addi r5, r5, lbl_802231E8@l
    li r3, 0x1
    slwi r4, r4, 2
    add r4, r5, r4
    slw r0, r3, r0
    lwz r3, 0xd0(r4)
    or r0, r3, r0
    stw r0, 0xd0(r4)
    blr
}

asm void fn_8000A930() {
    nofralloc
    srawi r0, r3, 5
    lis r5, lbl_802231E8@ha
    addze r4, r0
    clrlwi r0, r3, 27
    addi r5, r5, lbl_802231E8@l
    li r3, 0x1
    slwi r4, r4, 2
    add r4, r5, r4
    slw r0, r3, r0
    lwz r3, 0xa0(r4)
    and r3, r3, r0
    blr
}

asm void fn_8000A960() {
    nofralloc
    srawi r0, r3, 5
    lis r5, lbl_802231E8@ha
    addze r4, r0
    addi r5, r5, lbl_802231E8@l
    clrlwi r0, r3, 27
    slwi r4, r4, 2
    li r3, 0x1
    add r4, r5, r4
    slw r0, r3, r0
    lwz r3, 0xa0(r4)
    andc r0, r3, r0
    stw r0, 0xa0(r4)
    blr
}

asm void fn_8000A994() {
    nofralloc
    srawi r0, r3, 5
    lis r5, lbl_802231E8@ha
    addze r4, r0
    clrlwi r0, r3, 27
    addi r5, r5, lbl_802231E8@l
    li r3, 0x1
    slwi r4, r4, 2
    add r4, r5, r4
    slw r0, r3, r0
    lwz r3, 0xa0(r4)
    or r0, r3, r0
    stw r0, 0xa0(r4)
    blr
}

asm void mission_mode_check_data() {
    nofralloc
    srawi r0, r3, 5
    lis r5, lbl_802231E8@ha
    addze r4, r0
    clrlwi r0, r3, 27
    addi r5, r5, lbl_802231E8@l
    li r3, 0x1
    slwi r4, r4, 2
    add r4, r5, r4
    slw r0, r3, r0
    lwz r3, 0x70(r4)
    and r3, r3, r0
    blr
}

asm void fn_8000A9F8() {
    nofralloc
    srawi r0, r3, 5
    lis r5, lbl_802231E8@ha
    addze r4, r0
    addi r5, r5, lbl_802231E8@l
    clrlwi r0, r3, 27
    slwi r4, r4, 2
    li r3, 0x1
    add r4, r5, r4
    slw r0, r3, r0
    lwz r3, 0x70(r4)
    andc r0, r3, r0
    stw r0, 0x70(r4)
    blr
}

asm void fn_8000AA2C() {
    nofralloc
    srawi r0, r3, 5
    lis r5, lbl_802231E8@ha
    addze r4, r0
    clrlwi r0, r3, 27
    addi r5, r5, lbl_802231E8@l
    li r3, 0x1
    slwi r4, r4, 2
    add r4, r5, r4
    slw r0, r3, r0
    lwz r3, 0x70(r4)
    or r0, r3, r0
    stw r0, 0x70(r4)
    blr
}

asm void fn_8000AA60() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    li r3, 0x0
    stw r30, 0x8(r1)
    mr r30, r4
    b lbl_8000AA98
lbl_8000AA84:
    mr r3, r31
    bl fn_8000AAB8
    cmpwi r3, 0x0
    bne lbl_8000AAA0
    addi r31, r31, 0x1
lbl_8000AA98:
    cmpw r31, r30
    ble lbl_8000AA84
lbl_8000AAA0:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8000AAB8() {
    nofralloc
    srawi r0, r3, 5
    lis r5, lbl_802231E8@ha
    addze r4, r0
    clrlwi r0, r3, 27
    addi r5, r5, lbl_802231E8@l
    li r3, 0x1
    slwi r4, r4, 2
    add r4, r5, r4
    slw r0, r3, r0
    lwz r3, 0x40(r4)
    and r3, r3, r0
    blr
}

asm void fn_8000AAE8() {
    nofralloc
    srawi r0, r3, 5
    lis r5, lbl_802231E8@ha
    addze r4, r0
    addi r5, r5, lbl_802231E8@l
    clrlwi r0, r3, 27
    slwi r4, r4, 2
    li r3, 0x1
    add r4, r5, r4
    slw r0, r3, r0
    lwz r3, 0x40(r4)
    andc r0, r3, r0
    stw r0, 0x40(r4)
    blr
}

asm void fn_8000AB1C() {
    nofralloc
    srawi r0, r3, 5
    lis r5, lbl_802231E8@ha
    addze r4, r0
    clrlwi r0, r3, 27
    addi r5, r5, lbl_802231E8@l
    li r3, 0x1
    slwi r4, r4, 2
    add r4, r5, r4
    slw r0, r3, r0
    lwz r3, 0x40(r4)
    or r0, r3, r0
    stw r0, 0x40(r4)
    blr
}

asm void fn_8000AB50() {
    nofralloc
    lis r5, lbl_802231E8@ha
    lis r4, 0xf
    addi r6, r5, lbl_802231E8@l
    lwz r5, 0x24(r6)
    addi r0, r4, 0x423f
    add r3, r5, r3
    cmplw r3, r0
    stw r3, 0x24(r6)
    blelr
    stw r0, 0x24(r6)
    blr
}

asm void save_update_total_matches() {
    nofralloc
    lis r5, lbl_802231E8@ha
    lis r4, 0xf
    addi r6, r5, lbl_802231E8@l
    lwz r5, 0x20(r6)
    addi r0, r4, 0x423f
    add r3, r5, r3
    cmplw r3, r0
    stw r3, 0x20(r6)
    blelr
    stw r0, 0x20(r6)
    blr
}

asm void fn_8000ABA8() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x160(r4)
    and r3, r0, r3
    blr
}

asm void fn_8000ABBC() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x160(r4)
    or r0, r0, r3
    stw r0, 0x160(r4)
    blr
}

asm void fn_8000ABD4() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x15c(r4)
    and r3, r0, r3
    blr
}

asm void fn_8000ABE8() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x158(r4)
    and r3, r0, r3
    blr
}

asm void fn_8000ABFC() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x15c(r4)
    or r0, r0, r3
    stw r0, 0x15c(r4)
    blr
}

asm void fn_8000AC14() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x158(r4)
    or r0, r0, r3
    stw r0, 0x158(r4)
    blr
}

asm void get_voice_samples_2() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x154(r4)
    and r3, r0, r3
    blr
}

asm void get_voice_samples_1() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x150(r4)
    and r3, r0, r3
    blr
}

asm void set_voice_samples_2() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x154(r4)
    or r0, r0, r3
    stw r0, 0x154(r4)
    blr
}

asm void set_voice_samples_1() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x150(r4)
    or r0, r0, r3
    stw r0, 0x150(r4)
    blr
}

asm void get_chr_file_2() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x14c(r4)
    and r3, r0, r3
    blr
}

asm void get_chr_file_1() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x148(r4)
    and r3, r0, r3
    blr
}

asm void set_chr_file_2() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x14c(r4)
    or r0, r0, r3
    stw r0, 0x14c(r4)
    blr
}

asm void set_chr_file_1() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x148(r4)
    or r0, r0, r3
    stw r0, 0x148(r4)
    blr
}

asm void fn_8000ACDC() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x144(r4)
    and r3, r0, r3
    blr
}

asm void fn_8000ACF0() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x140(r4)
    and r3, r0, r3
    blr
}

asm void fn_8000AD04() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x13c(r4)
    and r3, r0, r3
    blr
}

asm void fn_8000AD18() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x144(r4)
    or r0, r0, r3
    stw r0, 0x144(r4)
    blr
}

asm void fn_8000AD30() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x140(r4)
    or r0, r0, r3
    stw r0, 0x140(r4)
    blr
}

asm void fn_8000AD48() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x13c(r4)
    or r0, r0, r3
    stw r0, 0x13c(r4)
    blr
}

asm void fn_8000AD60() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x138(r4)
    and r3, r0, r3
    blr
}

asm void get_stg_unlocked() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x134(r4)
    and r3, r0, r3
    blr
}

asm void fn_8000AD88() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x138(r4)
    or r0, r0, r3
    stw r0, 0x138(r4)
    blr
}

asm void fn_8000ADA0() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x134(r4)
    or r0, r0, r3
    stw r0, 0x134(r4)
    blr
}

asm void get_chr_unlocked_2() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x130(r4)
    and r3, r0, r3
    blr
}

asm void get_chr_unlocked_1() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x12c(r4)
    and r3, r0, r3
    blr
}

asm void set_chr_unlocked_2() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x130(r4)
    or r0, r0, r3
    stw r0, 0x130(r4)
    blr
}

asm void set_chr_unlocked_1() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x12c(r4)
    or r0, r0, r3
    stw r0, 0x12c(r4)
    blr
}

asm void fn_8000AE10() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x128(r4)
    and r3, r0, r3
    blr
}

asm void get_options_unlocked() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x124(r4)
    and r3, r0, r3
    blr
}

asm void fn_8000AE38() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x128(r4)
    or r0, r0, r3
    stw r0, 0x128(r4)
    blr
}

asm void set_options_unlocked() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x124(r4)
    or r0, r0, r3
    stw r0, 0x124(r4)
    blr
}

asm void fn_8000AE68() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x120(r4)
    and r3, r0, r3
    blr
}

asm void fn_8000AE7C() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x11c(r4)
    and r3, r0, r3
    blr
}

asm void fn_8000AE90() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x120(r4)
    or r0, r0, r3
    stw r0, 0x120(r4)
    blr
}

asm void fn_8000AEA8() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x11c(r4)
    or r0, r0, r3
    stw r0, 0x11c(r4)
    blr
}

asm void fn_8000AEC0() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x118(r4)
    and r3, r0, r3
    blr
}

asm void fn_8000AED4() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x114(r4)
    and r3, r0, r3
    blr
}

asm void fn_8000AEE8() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x118(r4)
    or r0, r0, r3
    stw r0, 0x118(r4)
    blr
}

asm void fn_8000AF00() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x114(r4)
    or r0, r0, r3
    stw r0, 0x114(r4)
    blr
}

asm void fn_8000AF18() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    li r29, 0x0
lbl_8000AF34:
    cmpwi r29, 0x1
    beq lbl_8000AF88
    bge lbl_8000AF4C
    cmpwi r29, 0x0
    bge lbl_8000AF58
    b lbl_8000AFE4
lbl_8000AF4C:
    cmpwi r29, 0x3
    bge lbl_8000AFE4
    b lbl_8000AFB8
lbl_8000AF58:
    li r30, 0x0
    li r31, 0x1
lbl_8000AF60:
    slw r3, r31, r30
    bl fn_8000B038
    cmpwi r3, 0x0
    bne lbl_8000AF78
    li r3, 0x0
    b lbl_8000AFF4
lbl_8000AF78:
    addi r30, r30, 0x1
    cmpwi r30, 0x18
    blt lbl_8000AF60
    b lbl_8000AFE4
lbl_8000AF88:
    li r30, 0x0
    li r31, 0x1
lbl_8000AF90:
    slw r3, r31, r30
    bl fn_8000B024
    cmpwi r3, 0x0
    bne lbl_8000AFA8
    li r3, 0x0
    b lbl_8000AFF4
lbl_8000AFA8:
    addi r30, r30, 0x1
    cmpwi r30, 0x18
    blt lbl_8000AF90
    b lbl_8000AFE4
lbl_8000AFB8:
    li r30, 0x0
    li r31, 0x1
lbl_8000AFC0:
    slw r3, r31, r30
    bl fn_8000B010
    cmpwi r3, 0x0
    bne lbl_8000AFD8
    li r3, 0x0
    b lbl_8000AFF4
lbl_8000AFD8:
    addi r30, r30, 0x1
    cmpwi r30, 0x18
    blt lbl_8000AFC0
lbl_8000AFE4:
    addi r29, r29, 0x1
    cmpwi r29, 0x3
    blt lbl_8000AF34
    li r3, 0x1
lbl_8000AFF4:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8000B010() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x110(r4)
    and r3, r0, r3
    blr
}

asm void fn_8000B024() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x10c(r4)
    and r3, r0, r3
    blr
}

asm void fn_8000B038() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x108(r4)
    and r3, r0, r3
    blr
}

asm void fn_8000B04C() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x110(r4)
    or r0, r0, r3
    stw r0, 0x110(r4)
    blr
}

asm void fn_8000B064() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x10c(r4)
    or r0, r0, r3
    stw r0, 0x10c(r4)
    blr
}

asm void fn_8000B07C() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x108(r4)
    or r0, r0, r3
    stw r0, 0x108(r4)
    blr
}

asm void fn_8000B094() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x104(r4)
    and r3, r0, r3
    blr
}

asm void fn_8000B0A8() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x100(r4)
    and r3, r0, r3
    blr
}

asm void fn_8000B0BC() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x104(r4)
    or r0, r0, r3
    stw r0, 0x104(r4)
    blr
}

asm void fn_8000B0D4() {
    nofralloc
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lwz r0, 0x100(r4)
    or r0, r0, r3
    stw r0, 0x100(r4)
    blr
}

asm void fn_8000B0EC() {
    nofralloc
    li r4, 0x2
    li r0, 0xb
    sth r4, 0x0(r3)
    li r6, 0x0
    li r5, 0x1fc
    li r4, 0xa
    stb r0, 0x2(r3)
    li r0, 0x1
    stb r6, 0x3(r3)
    stw r5, 0x4(r3)
    sth r6, 0x8(r3)
    sth r4, 0xa(r3)
    sth r6, 0x24(r3)
    sth r6, 0x26(r3)
    sth r6, 0x28(r3)
    sth r6, 0x2a(r3)
    sth r6, 0x1c(r3)
    sth r6, 0x1e(r3)
    sth r6, 0x20(r3)
    sth r6, 0x22(r3)
    sth r0, 0x14(r3)
    sth r0, 0x16(r3)
    sth r0, 0x18(r3)
    sth r0, 0x1a(r3)
    sth r0, 0x2e(r3)
    blr
}

asm void fn_8000B154() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bl fn_80034320
    lha r4, 0x1aa(r31)
    li r3, 0x0
    bl set_rumble
    lha r4, 0x1ac(r31)
    li r3, 0x1
    bl set_rumble
    lha r3, 0xe(r31)
    bl fn_800CFFA4
    lha r3, 0xc(r31)
    bl fn_800CFF38
    bl OSGetSoundMode
    sth r3, 0x8(r31)
    lha r0, 0x8(r31)
    cmpwi r0, 0x1
    beq lbl_8000B1C4
    bge lbl_8000B1CC
    cmpwi r0, 0x0
    bge lbl_8000B1B8
    b lbl_8000B1CC
lbl_8000B1B8:
    li r0, 0x0
    sth r0, 0x8(r31)
    b lbl_8000B1CC
lbl_8000B1C4:
    li r0, 0x1
    sth r0, 0x8(r31)
lbl_8000B1CC:
    lha r3, 0x8(r31)
    bl set_sound_mode
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void GAME_InitSave() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r8, 0x0
    li r7, 0x1
    stw r0, 0x14(r1)
    li r6, 0x64
    li r5, 0xe0f
    li r4, 0x2
    stw r31, 0xc(r1)
    mr r31, r3
    li r0, 0x80
    stb r8, 0x0(r3)
    mr r9, r31
    stb r8, 0x1(r3)
    li r3, 0x3
    stb r8, 0x2(r31)
    stb r8, 0x3(r31)
    sth r7, 0x4(r31)
    sth r7, 0x8(r31)
    sth r6, 0xa(r31)
    sth r6, 0xc(r31)
    sth r6, 0xe(r31)
    sth r7, 0x10(r31)
    sth r7, 0x12(r31)
    sth r7, 0x14(r31)
    sth r7, 0x16(r31)
    sth r7, 0x18(r31)
    sth r7, 0x1a(r31)
    sth r7, 0x1c(r31)
    sth r8, 0x1e(r31)
    stw r8, 0x28(r31)
    stw r8, 0x20(r31)
    stw r8, 0x24(r31)
    stw r8, 0x2c(r31)
    stw r8, 0x30(r31)
    stw r8, 0x34(r31)
    stw r8, 0x38(r31)
    stw r8, 0x100(r31)
    stw r8, 0x104(r31)
    stw r8, 0x108(r31)
    stw r8, 0x10c(r31)
    stw r8, 0x110(r31)
    stw r8, 0x114(r31)
    stw r8, 0x118(r31)
    stw r8, 0x124(r31)
    stw r8, 0x128(r31)
    stw r8, 0x12c(r31)
    stw r8, 0x130(r31)
    stw r8, 0x134(r31)
    stw r8, 0x138(r31)
    stw r8, 0x13c(r31)
    stw r8, 0x140(r31)
    stw r8, 0x148(r31)
    stw r8, 0x14c(r31)
    stw r8, 0x150(r31)
    stw r8, 0x154(r31)
    stw r8, 0x158(r31)
    stw r8, 0x15c(r31)
    stw r8, 0x160(r31)
    stw r8, 0x16c(r31)
    stw r8, 0x170(r31)
    stw r8, 0x174(r31)
    stw r5, 0x178(r31)
    stw r8, 0x17c(r31)
    stw r8, 0x180(r31)
    stw r8, 0x184(r31)
    stw r8, 0x188(r31)
    stw r8, 0x18c(r31)
    sth r7, 0x190(r31)
    sth r4, 0x192(r31)
    sth r3, 0x194(r31)
    sth r7, 0x196(r31)
    sth r3, 0x19a(r31)
    sth r7, 0x19c(r31)
    sth r0, 0x19e(r31)
    sth r7, 0x1a0(r31)
    sth r7, 0x1a2(r31)
    sth r7, 0x1a4(r31)
    sth r7, 0x1a6(r31)
    sth r7, 0x1a8(r31)
    sth r7, 0x1aa(r31)
    sth r7, 0x1ac(r31)
    sth r7, 0x1ae(r31)
    sth r7, 0x1b0(r31)
    sth r8, 0x1b2(r31)
    sth r8, 0x1b4(r31)
    stw r8, 0x1b8(r31)
    sth r8, 0x1bc(r31)
    sth r8, 0x1be(r31)
    mtctr r4
lbl_8000B350:
    li r0, 0x0
    stw r0, 0x40(r9)
    stw r0, 0x70(r9)
    stw r0, 0xa0(r9)
    stw r0, 0xd0(r9)
    stw r0, 0x44(r9)
    stw r0, 0x74(r9)
    stw r0, 0xa4(r9)
    stw r0, 0xd4(r9)
    stw r0, 0x48(r9)
    stw r0, 0x78(r9)
    stw r0, 0xa8(r9)
    stw r0, 0xd8(r9)
    stw r0, 0x4c(r9)
    stw r0, 0x7c(r9)
    stw r0, 0xac(r9)
    stw r0, 0xdc(r9)
    stw r0, 0x50(r9)
    stw r0, 0x80(r9)
    stw r0, 0xb0(r9)
    stw r0, 0xe0(r9)
    stw r0, 0x54(r9)
    stw r0, 0x84(r9)
    stw r0, 0xb4(r9)
    stw r0, 0xe4(r9)
    addi r9, r9, 0x18
    bdnz lbl_8000B350
    li r3, 0x0
    bl fn_80042DE8
    li r3, 0x0
    bl load_all_high_scores
    bl OSGetSoundMode
    sth r3, 0x8(r31)
    lha r0, 0x8(r31)
    cmpwi r0, 0x1
    beq lbl_8000B3FC
    bge lbl_8000B404
    cmpwi r0, 0x0
    bge lbl_8000B3F0
    b lbl_8000B404
lbl_8000B3F0:
    li r0, 0x0
    sth r0, 0x8(r31)
    b lbl_8000B404
lbl_8000B3FC:
    li r0, 0x1
    sth r0, 0x8(r31)
lbl_8000B404:
    lha r3, 0x8(r31)
    bl set_sound_mode
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
extern u8 lbl_802231E8[];           /* partida guardada */
#define SAVE_U32(o) (((gu32*)(lbl_802231E8 + (o)))->v)

/* desbloqueos y marcas de la partida (+0x114…+0x144): consultar (campo & m) y marcar (campo |= m). En SCON4 las
 * consultas de escenarios y personajes devuelven siempre 1 (parche no documentado en +0xC) */
u32 fn_8000AD04(u32 m) {
    return SAVE_U32(0x13C) & m;
}

void fn_8000AD18(u32 m) {
    SAVE_U32(0x144) |= m;
}

void fn_8000AD30(u32 m) {
    SAVE_U32(0x140) |= m;
}

void fn_8000AD48(u32 m) {
    SAVE_U32(0x13C) |= m;
}

u32 fn_8000AD60(u32 m) {
    return SAVE_U32(0x138) & m;
}

u32 get_stg_unlocked(u32 m) {
    if (SCON4()) return 1;
    return SAVE_U32(0x134) & m;
}

void fn_8000AD88(u32 m) {
    SAVE_U32(0x138) |= m;
}

void fn_8000ADA0(u32 m) {
    SAVE_U32(0x134) |= m;
}

u32 get_chr_unlocked_2(u32 m) {
    if (SCON4()) return 1;
    return SAVE_U32(0x130) & m;
}

u32 get_chr_unlocked_1(u32 m) {
    if (SCON4()) return 1;
    return SAVE_U32(0x12C) & m;
}

void set_chr_unlocked_2(u32 m) {
    SAVE_U32(0x130) |= m;
}

void set_chr_unlocked_1(u32 m) {
    SAVE_U32(0x12C) |= m;
}

u32 fn_8000AE10(u32 m) {
    return SAVE_U32(0x128) & m;
}

u32 get_options_unlocked(u32 m) {
    return SAVE_U32(0x124) & m;
}

void fn_8000AE38(u32 m) {
    SAVE_U32(0x128) |= m;
}

void set_options_unlocked(u32 m) {
    SAVE_U32(0x124) |= m;
}

u32 fn_8000AE68(u32 m) {
    return SAVE_U32(0x120) & m;
}

u32 fn_8000AE7C(u32 m) {
    return SAVE_U32(0x11C) & m;
}

void fn_8000AE90(u32 m) {
    SAVE_U32(0x120) |= m;
}

void fn_8000AEA8(u32 m) {
    SAVE_U32(0x11C) |= m;
}

u32 fn_8000AEC0(u32 m) {
    return SAVE_U32(0x118) & m;
}

u32 fn_8000AED4(u32 m) {
    return SAVE_U32(0x114) & m;
}

void fn_8000AEE8(u32 m) {
    SAVE_U32(0x118) |= m;
}

void fn_8000AF00(u32 m) {
    SAVE_U32(0x114) |= m;
}

/* RKO (02/10/26 17:53) — T5.48: bitsets de la partida indexados por número de bit k (palabra k/32 con el cociente
 * truncado hacia 0, como srawi+addze; bit k & 31). +0x40 (fn_8000AAB8), +0x70 (mission_mode_check_data) y +0xA0
 * (fn_8000A994, lo marca get_all_unlocks). La dirección se calcula en u32, como el asm. */
#define SAVE_BIT(base, k) DP(gu32, GADDR(lbl_802231E8) + ((u32)((k) / 32) << 2) + (base))->v

u32 mission_mode_check_data(s32 k) {
    return SAVE_BIT(0x70, k) & (1u << (k & 31));
}

void fn_8000A994(s32 k) {
    SAVE_BIT(0xA0, k) |= 1u << (k & 31);
}

u32 fn_8000AAB8(s32 k) {
    return SAVE_BIT(0x40, k) & (1u << (k & 31));
}

/* RKO (02/10/26 17:53) — T5.48: primer bit de +0x40 puesto entre a y b (inclusive); 0 si ninguno */
u32 fn_8000AA60(s32 a, s32 b) {
    u32 r = 0;

    while (a <= b) {
        r = fn_8000AAB8(a);
        if (r != 0) break;
        a = (s32)((u32)a + 1);
    }
    return r;
}

/* RKO (02/10/26 17:53) — T5.48: consulta de la palabra +0x100 de la partida */
u32 fn_8000B0A8(u32 m) {
    return SAVE_U32(0x100) & m;
}

/* RKO (02/10/26 17:53) — T5.48: valores por defecto de un cursor de menú (m_main.c le pasa lbl_802233A8) */
#define CUR_U8(o)  (((gu8*)((u8*)p + (o)))->v)
#define CUR_S16(o) (((gs16*)((u8*)p + (o)))->v)
#define CUR_U32(o) (((gu32*)((u8*)p + (o)))->v)
void fn_8000B0EC(void* p) {
    CUR_S16(0x0) = 2;
    CUR_U8(0x2) = 0xB;
    CUR_U8(0x3) = 0;
    CUR_U32(0x4) = 0x1FC;
    CUR_S16(0x8) = 0;
    CUR_S16(0xA) = 0xA;
    CUR_S16(0x24) = 0;
    CUR_S16(0x26) = 0;
    CUR_S16(0x28) = 0;
    CUR_S16(0x2A) = 0;
    CUR_S16(0x1C) = 0;
    CUR_S16(0x1E) = 0;
    CUR_S16(0x20) = 0;
    CUR_S16(0x22) = 0;
    CUR_S16(0x14) = 1;
    CUR_S16(0x16) = 1;
    CUR_S16(0x18) = 1;
    CUR_S16(0x1A) = 1;
    CUR_S16(0x2E) = 1;
}
#undef CUR_U8
#undef CUR_S16
#undef CUR_U32

/* RKO (02/10/26 17:53) — T5.48: partida nueva con los valores por defecto. SCON4 parchea dos palabras (inventory.csv):
 * +0x114 (sth r4 → sth r3: +0x192 = 3 en vez de 2) y el gancho C2 «Background Month Defaults to February» en +0x154,
 * que cambia el sth 0 de +0x1B4 por un stw 1 (palabra +0x1B4 = 1, que pisa también +0x1B6). */
void fn_80042DE8(void);             /* el asm pone r3 = 0, pero el callee no lo lee */
void load_all_high_scores(void);    /* ídem */
u32 OSGetSoundMode(void);           /* SDK (OSRtc): sin shim en port/src/os todavía */
void set_sound_mode(s32 mode);
#define SV_U8(o)  (((gu8*)(s + (o)))->v)
#define SV_S16(o) (((gs16*)(s + (o)))->v)
#define SV_U32(o) (((gu32*)(s + (o)))->v)
void GAME_InitSave(void* save) {
    u8* s = (u8*)save;
    s32 o;

    SV_U8(0x0) = 0;
    SV_U8(0x1) = 0;
    SV_U8(0x2) = 0;
    SV_U8(0x3) = 0;
    SV_S16(0x4) = 1;
    SV_S16(0x8) = 1;
    SV_S16(0xA) = 100;
    SV_S16(0xC) = 100;
    SV_S16(0xE) = 100;
    SV_S16(0x10) = 1;
    SV_S16(0x12) = 1;
    SV_S16(0x14) = 1;
    SV_S16(0x16) = 1;
    SV_S16(0x18) = 1;
    SV_S16(0x1A) = 1;
    SV_S16(0x1C) = 1;
    SV_S16(0x1E) = 0;
    SV_U32(0x28) = 0;
    SV_U32(0x20) = 0;
    SV_U32(0x24) = 0;
    SV_U32(0x2C) = 0;
    SV_U32(0x30) = 0;
    SV_U32(0x34) = 0;
    SV_U32(0x38) = 0;
    SV_U32(0x100) = 0;
    SV_U32(0x104) = 0;
    SV_U32(0x108) = 0;
    SV_U32(0x10C) = 0;
    SV_U32(0x110) = 0;
    SV_U32(0x114) = 0;
    SV_U32(0x118) = 0;
    SV_U32(0x124) = 0;
    SV_U32(0x128) = 0;
    SV_U32(0x12C) = 0;
    SV_U32(0x130) = 0;
    SV_U32(0x134) = 0;
    SV_U32(0x138) = 0;
    SV_U32(0x13C) = 0;
    SV_U32(0x140) = 0;
    SV_U32(0x148) = 0;
    SV_U32(0x14C) = 0;
    SV_U32(0x150) = 0;
    SV_U32(0x154) = 0;
    SV_U32(0x158) = 0;
    SV_U32(0x15C) = 0;
    SV_U32(0x160) = 0;
    SV_U32(0x16C) = 0;
    SV_U32(0x170) = 0;
    SV_U32(0x174) = 0;
    SV_U32(0x178) = 0xE0F;
    SV_U32(0x17C) = 0;
    SV_U32(0x180) = 0;
    SV_U32(0x184) = 0;
    SV_U32(0x188) = 0;
    SV_U32(0x18C) = 0;
    SV_S16(0x190) = 1;
    SV_S16(0x192) = SCON4() ? 3 : 2;
    SV_S16(0x194) = 3;
    SV_S16(0x196) = 1;
    SV_S16(0x19A) = 3;
    SV_S16(0x19C) = 1;
    SV_S16(0x19E) = 0x80;
    SV_S16(0x1A0) = 1;
    SV_S16(0x1A2) = 1;
    SV_S16(0x1A4) = 1;
    SV_S16(0x1A6) = 1;
    SV_S16(0x1A8) = 1;
    SV_S16(0x1AA) = 1;
    SV_S16(0x1AC) = 1;
    SV_S16(0x1AE) = 1;
    SV_S16(0x1B0) = 1;
    SV_S16(0x1B2) = 0;
    if (SCON4()) {
        SV_U32(0x1B4) = 1;          /* cueva scon4_c2_background_month_defaults_to_february_1 */
    } else {
        SV_S16(0x1B4) = 0;
    }
    SV_U32(0x1B8) = 0;
    SV_S16(0x1BC) = 0;
    SV_S16(0x1BE) = 0;
    for (o = 0x40; o < 0x100; o += 4) SV_U32(o) = 0;   /* bucle de 2 × 24 palabras: +0x40…+0xFC */
    fn_80042DE8();
    load_all_high_scores();
    SV_S16(0x8) = (s16)OSGetSoundMode();
    switch (SV_S16(0x8)) {
    case 0:
        SV_S16(0x8) = 0;
        break;
    case 1:
        SV_S16(0x8) = 1;
        break;
    }
    set_sound_mode(SV_S16(0x8));
}
#undef SV_U8
#undef SV_S16
#undef SV_U32

/* RKO (02/10/26 17:53) — T5.48: recalcula el bitset +0xA0 de la partida: si la palabra +0x100 tiene el bit 0, marca cada
 * k de 0 a 0x167 que no esté en +0x70, con las condiciones de desbloqueo (personajes, opciones, rangos de +0x40) del
 * original. Traducción mecánica del asm (un if por bloque; mismo orden de llamadas). */
static void mark_mission(s32 k) {
    if (!mission_mode_check_data(k)) fn_8000A994(k);
}

void get_all_unlocks(void) {
    SAVE_U32(0xA0) = 0;
    SAVE_U32(0xA4) = 0;
    SAVE_U32(0xA8) = 0;
    SAVE_U32(0xAC) = 0;
    SAVE_U32(0xB0) = 0;
    SAVE_U32(0xB4) = 0;
    SAVE_U32(0xB8) = 0;
    SAVE_U32(0xBC) = 0;
    SAVE_U32(0xC0) = 0;
    SAVE_U32(0xC4) = 0;
    SAVE_U32(0xC8) = 0;
    SAVE_U32(0xCC) = 0;
    if (!fn_8000B0A8(1)) return;
    mark_mission(0x0);
    mark_mission(0x1);
    mark_mission(0x2);
    mark_mission(0x3);
    mark_mission(0x4);
    mark_mission(0x5);
    mark_mission(0x6);
    mark_mission(0x7);
    mark_mission(0x8);
    mark_mission(0x9);
    mark_mission(0xA);
    mark_mission(0xB);
    mark_mission(0xC);
    mark_mission(0xD);
    mark_mission(0xE);
    mark_mission(0xF);
    if (get_chr_unlocked_1(0x20)) mark_mission(0x10);
    mark_mission(0x11);
    if (get_chr_unlocked_1(0x200000)) mark_mission(0x12);
    if (get_chr_unlocked_1(0x400000)) mark_mission(0x13);
    if (get_chr_unlocked_1(0x4)) mark_mission(0x14);
    if (get_chr_unlocked_1(0x40)) mark_mission(0x15);
    mark_mission(0x16);
    if (get_chr_unlocked_1(0x20000000)) mark_mission(0x17);
    if (get_chr_unlocked_1(0x80000)) mark_mission(0x18);
    if (get_chr_unlocked_1(0x40000000)) mark_mission(0x19);
    if (get_chr_unlocked_1(0x10000000)) mark_mission(0x1A);
    if (get_chr_unlocked_2(0x10)) mark_mission(0x1B);
    mark_mission(0x1C);
    mark_mission(0x1D);
    if (get_chr_unlocked_2(0x4)) mark_mission(0x1E);
    if (get_chr_unlocked_2(0x8)) mark_mission(0x1F);
    if (get_chr_unlocked_1(0x80000000)) mark_mission(0x20);
    if (get_chr_unlocked_2(0x20)) mark_mission(0x21);
    if (get_chr_unlocked_2(0x40)) mark_mission(0x22);
    if (get_chr_unlocked_2(0x80)) mark_mission(0x23);
    if (fn_8000AA60(0x0, 0x23)) mark_mission(0x24);
    if (fn_8000AAB8(0x24)) mark_mission(0x25);
    if (fn_8000AAB8(0x25)) mark_mission(0x26);
    mark_mission(0x27);
    mark_mission(0x28);
    mark_mission(0x29);
    mark_mission(0x2A);
    mark_mission(0x2B);
    mark_mission(0x2C);
    mark_mission(0x2D);
    mark_mission(0x2E);
    mark_mission(0x2F);
    mark_mission(0x30);
    mark_mission(0x31);
    mark_mission(0x32);
    mark_mission(0x33);
    mark_mission(0x34);
    mark_mission(0x35);
    mark_mission(0x36);
    if (get_chr_unlocked_1(0x20)) mark_mission(0x37);
    mark_mission(0x38);
    if (get_chr_unlocked_1(0x200000)) mark_mission(0x39);
    if (get_chr_unlocked_1(0x400000)) mark_mission(0x3A);
    if (get_chr_unlocked_1(0x4)) mark_mission(0x3B);
    if (get_chr_unlocked_1(0x40)) mark_mission(0x3C);
    mark_mission(0x3D);
    if (get_chr_unlocked_1(0x20000000)) mark_mission(0x3E);
    if (get_chr_unlocked_1(0x80000)) mark_mission(0x3F);
    if (get_chr_unlocked_1(0x40000000)) mark_mission(0x40);
    if (get_chr_unlocked_1(0x10000000)) mark_mission(0x41);
    if (get_chr_unlocked_2(0x10)) mark_mission(0x42);
    mark_mission(0x43);
    mark_mission(0x44);
    if (get_chr_unlocked_2(0x4)) mark_mission(0x45);
    if (get_chr_unlocked_2(0x8)) mark_mission(0x46);
    if (get_chr_unlocked_1(0x80000000)) mark_mission(0x47);
    if (get_chr_unlocked_2(0x20)) mark_mission(0x48);
    if (get_chr_unlocked_2(0x40)) mark_mission(0x49);
    if (get_chr_unlocked_2(0x80)) mark_mission(0x4A);
    if (get_options_unlocked(0x8)) mark_mission(0x4B);
    mark_mission(0x4C);
    mark_mission(0x4D);
    mark_mission(0x4E);
    mark_mission(0x4F);
    mark_mission(0x50);
    mark_mission(0x51);
    mark_mission(0x52);
    mark_mission(0x53);
    mark_mission(0x54);
    mark_mission(0x55);
    mark_mission(0x56);
    mark_mission(0x57);
    mark_mission(0x58);
    mark_mission(0x59);
    mark_mission(0x5A);
    mark_mission(0x5B);
    if (get_chr_unlocked_1(0x20)) mark_mission(0x5C);
    mark_mission(0x5D);
    if (get_chr_unlocked_1(0x200000)) mark_mission(0x5E);
    if (get_chr_unlocked_1(0x400000)) mark_mission(0x5F);
    if (get_chr_unlocked_1(0x4)) mark_mission(0x60);
    if (get_chr_unlocked_1(0x40)) mark_mission(0x61);
    mark_mission(0x62);
    if (get_chr_unlocked_1(0x20000000)) mark_mission(0x63);
    if (get_chr_unlocked_1(0x80000)) mark_mission(0x64);
    if (get_chr_unlocked_1(0x40000000)) mark_mission(0x65);
    if (get_chr_unlocked_1(0x10000000)) mark_mission(0x66);
    if (get_chr_unlocked_2(0x10)) mark_mission(0x67);
    mark_mission(0x68);
    mark_mission(0x69);
    if (get_chr_unlocked_2(0x4)) mark_mission(0x6A);
    if (get_chr_unlocked_2(0x8)) mark_mission(0x6B);
    if (get_chr_unlocked_1(0x80000000)) mark_mission(0x6C);
    if (get_chr_unlocked_2(0x20)) mark_mission(0x6D);
    if (get_chr_unlocked_2(0x40)) mark_mission(0x6E);
    if (get_chr_unlocked_2(0x80)) mark_mission(0x6F);
    if (get_options_unlocked(0x8)) mark_mission(0x70);
    mark_mission(0x71);
    mark_mission(0x72);
    mark_mission(0x73);
    mark_mission(0x74);
    mark_mission(0x75);
    mark_mission(0x76);
    mark_mission(0x77);
    mark_mission(0x78);
    mark_mission(0x79);
    mark_mission(0x7A);
    mark_mission(0x7B);
    mark_mission(0x7C);
    mark_mission(0x7D);
    mark_mission(0x7E);
    mark_mission(0x7F);
    mark_mission(0x80);
    if (get_chr_unlocked_1(0x20)) mark_mission(0x81);
    mark_mission(0x82);
    if (get_chr_unlocked_1(0x200000)) mark_mission(0x83);
    if (get_chr_unlocked_1(0x400000)) mark_mission(0x84);
    if (get_chr_unlocked_1(0x4)) mark_mission(0x85);
    if (get_chr_unlocked_1(0x40)) mark_mission(0x86);
    mark_mission(0x87);
    if (get_chr_unlocked_1(0x20000000)) mark_mission(0x88);
    if (get_chr_unlocked_1(0x80000)) mark_mission(0x89);
    if (get_chr_unlocked_1(0x40000000)) mark_mission(0x8A);
    if (get_chr_unlocked_1(0x10000000)) mark_mission(0x8B);
    if (get_chr_unlocked_2(0x10)) mark_mission(0x8C);
    mark_mission(0x8D);
    mark_mission(0x8E);
    if (get_chr_unlocked_2(0x4)) mark_mission(0x8F);
    if (get_chr_unlocked_2(0x8)) mark_mission(0x90);
    if (get_chr_unlocked_1(0x80000000)) mark_mission(0x91);
    if (get_chr_unlocked_2(0x20)) mark_mission(0x92);
    if (get_chr_unlocked_2(0x40)) mark_mission(0x93);
    if (get_chr_unlocked_2(0x80)) mark_mission(0x94);
    if (fn_8000AA60(0x71, 0x94)) mark_mission(0x95);
    if (fn_8000AAB8(0x95)) mark_mission(0x96);
    mark_mission(0x97);
    mark_mission(0x98);
    mark_mission(0x99);
    mark_mission(0x9A);
    mark_mission(0x9B);
    mark_mission(0x9C);
    mark_mission(0x9D);
    mark_mission(0x9E);
    mark_mission(0x9F);
    mark_mission(0xA0);
    mark_mission(0xA1);
    mark_mission(0xA2);
    mark_mission(0xA3);
    mark_mission(0xA4);
    mark_mission(0xA5);
    mark_mission(0xA6);
    if (get_chr_unlocked_1(0x20)) mark_mission(0xA7);
    mark_mission(0xA8);
    if (get_chr_unlocked_1(0x200000)) mark_mission(0xA9);
    if (get_chr_unlocked_1(0x400000)) mark_mission(0xAA);
    if (get_chr_unlocked_1(0x4)) mark_mission(0xAB);
    if (get_chr_unlocked_1(0x40)) mark_mission(0xAC);
    mark_mission(0xAD);
    if (get_chr_unlocked_1(0x20000000)) mark_mission(0xAE);
    if (get_chr_unlocked_1(0x80000)) mark_mission(0xAF);
    if (get_chr_unlocked_1(0x40000000)) mark_mission(0xB0);
    if (get_chr_unlocked_1(0x10000000)) mark_mission(0xB1);
    if (get_chr_unlocked_2(0x10)) mark_mission(0xB2);
    mark_mission(0xB3);
    mark_mission(0xB4);
    if (get_chr_unlocked_2(0x4)) mark_mission(0xB5);
    if (get_chr_unlocked_2(0x8)) mark_mission(0xB6);
    if (get_chr_unlocked_1(0x80000000)) mark_mission(0xB7);
    if (get_chr_unlocked_2(0x20)) mark_mission(0xB8);
    if (get_chr_unlocked_2(0x40)) mark_mission(0xB9);
    if (get_chr_unlocked_2(0x80)) mark_mission(0xBA);
    if (fn_8000AA60(0x97, 0xBA)) mark_mission(0xBB);
    if (fn_8000AAB8(0xBB)) mark_mission(0xBC);
    mark_mission(0xBD);
    mark_mission(0xBE);
    mark_mission(0xBF);
    mark_mission(0xC0);
    mark_mission(0xC1);
    mark_mission(0xC2);
    mark_mission(0xC3);
    mark_mission(0xC4);
    mark_mission(0xC5);
    mark_mission(0xC6);
    mark_mission(0xC7);
    mark_mission(0xC8);
    mark_mission(0xC9);
    mark_mission(0xCA);
    mark_mission(0xCB);
    mark_mission(0xCC);
    if (get_chr_unlocked_1(0x20)) mark_mission(0xCD);
    mark_mission(0xCE);
    if (get_chr_unlocked_1(0x200000)) mark_mission(0xCF);
    if (get_chr_unlocked_1(0x400000)) mark_mission(0xD0);
    if (get_chr_unlocked_1(0x4)) mark_mission(0xD1);
    if (get_chr_unlocked_1(0x40)) mark_mission(0xD2);
    mark_mission(0xD3);
    if (get_chr_unlocked_1(0x20000000)) mark_mission(0xD4);
    if (get_chr_unlocked_1(0x80000)) mark_mission(0xD5);
    if (get_chr_unlocked_1(0x40000000)) mark_mission(0xD6);
    if (get_chr_unlocked_1(0x10000000)) mark_mission(0xD7);
    if (get_chr_unlocked_2(0x10)) mark_mission(0xD8);
    mark_mission(0xD9);
    mark_mission(0xDA);
    if (get_chr_unlocked_2(0x4)) mark_mission(0xDB);
    if (get_chr_unlocked_2(0x8)) mark_mission(0xDC);
    if (get_chr_unlocked_1(0x80000000)) mark_mission(0xDD);
    if (get_chr_unlocked_2(0x20)) mark_mission(0xDE);
    if (get_chr_unlocked_2(0x40)) mark_mission(0xDF);
    if (get_chr_unlocked_2(0x80)) mark_mission(0xE0);
    if (fn_8000AA60(0xBD, 0xE0)) mark_mission(0xE1);
    if (fn_8000AAB8(0xE1)) mark_mission(0xE2);
    if (get_options_unlocked(0x2)) {
        mark_mission(0xE3);
        mark_mission(0xE4);
        mark_mission(0xE5);
        mark_mission(0xE6);
        mark_mission(0xE7);
        mark_mission(0xE8);
        mark_mission(0xE9);
        mark_mission(0xEA);
        mark_mission(0xEB);
        mark_mission(0xEC);
        mark_mission(0xED);
        mark_mission(0xEE);
        mark_mission(0xEF);
        mark_mission(0xF0);
        mark_mission(0xF1);
        mark_mission(0xF2);
        if (get_chr_unlocked_1(0x20)) mark_mission(0xF3);
        mark_mission(0xF4);
        if (get_chr_unlocked_1(0x200000)) mark_mission(0xF5);
        if (get_chr_unlocked_1(0x400000)) mark_mission(0xF6);
        if (get_chr_unlocked_1(0x4)) mark_mission(0xF7);
        if (get_chr_unlocked_1(0x40)) mark_mission(0xF8);
        mark_mission(0xF9);
        if (get_chr_unlocked_1(0x20000000)) mark_mission(0xFA);
        if (get_chr_unlocked_1(0x80000)) mark_mission(0xFB);
        if (get_chr_unlocked_1(0x40000000)) mark_mission(0xFC);
        if (get_chr_unlocked_1(0x10000000)) mark_mission(0xFD);
        if (get_chr_unlocked_2(0x10)) mark_mission(0xFE);
        mark_mission(0xFF);
        mark_mission(0x100);
        if (get_chr_unlocked_2(0x4)) mark_mission(0x101);
        if (get_chr_unlocked_2(0x8)) mark_mission(0x102);
        if (get_chr_unlocked_1(0x80000000)) mark_mission(0x103);
        if (get_chr_unlocked_2(0x20)) mark_mission(0x104);
        if (get_chr_unlocked_2(0x40)) mark_mission(0x105);
        if (get_chr_unlocked_2(0x80)) mark_mission(0x106);
        if (fn_8000AA60(0xE3, 0x106)) mark_mission(0x107);
        if (fn_8000AAB8(0x107)) mark_mission(0x108);
        if (fn_8000AAB8(0x108)) mark_mission(0x109);
    }
    mark_mission(0x10A);
    if (fn_8000AAB8(0x10A)) mark_mission(0x10B);
    if (fn_8000AAB8(0x10B)) mark_mission(0x10C);
    if (fn_8000AAB8(0x10C)) mark_mission(0x10D);
    mark_mission(0x10E);
    if (get_options_unlocked(0x8)) mark_mission(0x10F);
    mark_mission(0x110);
    mark_mission(0x111);
    if (fn_8000AAB8(0x111)) mark_mission(0x112);
    if (fn_8000AAB8(0x112)) mark_mission(0x113);
    mark_mission(0x114);
    if (fn_8000AAB8(0x114)) mark_mission(0x115);
    if (fn_8000AAB8(0x115)) mark_mission(0x116);
    if (fn_8000AAB8(0x116)) mark_mission(0x117);
    mark_mission(0x118);
    if (fn_8000AAB8(0x118)) mark_mission(0x119);
    if (fn_8000AAB8(0x119)) mark_mission(0x11A);
    if (fn_8000AAB8(0x11A)) mark_mission(0x11B);
    mark_mission(0x11C);
    mark_mission(0x11D);
    mark_mission(0x11E);
    mark_mission(0x11F);
    mark_mission(0x120);
    mark_mission(0x121);
    mark_mission(0x122);
    mark_mission(0x123);
    mark_mission(0x124);
    mark_mission(0x125);
    mark_mission(0x126);
    mark_mission(0x127);
    mark_mission(0x128);
    mark_mission(0x129);
    mark_mission(0x12A);
    mark_mission(0x12B);
    if (get_chr_unlocked_1(0x20)) mark_mission(0x12C);
    mark_mission(0x12D);
    if (get_chr_unlocked_1(0x200000)) mark_mission(0x12E);
    if (get_chr_unlocked_1(0x400000)) mark_mission(0x12F);
    if (get_chr_unlocked_1(0x4)) mark_mission(0x130);
    if (get_chr_unlocked_1(0x40)) mark_mission(0x131);
    mark_mission(0x132);
    if (get_chr_unlocked_1(0x20000000)) mark_mission(0x133);
    if (get_chr_unlocked_1(0x80000)) mark_mission(0x134);
    if (get_chr_unlocked_1(0x40000000)) mark_mission(0x135);
    if (get_chr_unlocked_1(0x10000000)) mark_mission(0x136);
    if (get_chr_unlocked_2(0x10)) mark_mission(0x137);
    mark_mission(0x138);
    mark_mission(0x139);
    if (get_chr_unlocked_2(0x4)) mark_mission(0x13A);
    if (get_chr_unlocked_2(0x8)) mark_mission(0x13B);
    if (get_chr_unlocked_1(0x80000000)) mark_mission(0x13C);
    if (get_chr_unlocked_2(0x20)) mark_mission(0x13D);
    if (get_chr_unlocked_2(0x40)) mark_mission(0x13E);
    if (get_chr_unlocked_2(0x80)) mark_mission(0x13F);
    if (fn_8000AA60(0x11C, 0x13F)) mark_mission(0x140);
    if (fn_8000AAB8(0x140)) mark_mission(0x141);
    if (fn_8000AAB8(0x141)) mark_mission(0x142);
    mark_mission(0x143);
    mark_mission(0x144);
    mark_mission(0x145);
    if (get_chr_unlocked_2(0x40)) mark_mission(0x146);
    mark_mission(0x147);
    mark_mission(0x148);
    mark_mission(0x149);
    if (get_chr_unlocked_2(0x20)) mark_mission(0x14A);
    if (get_chr_unlocked_2(0x20)) mark_mission(0x14B);
    mark_mission(0x14C);
    if (get_chr_unlocked_1(0x400000)) mark_mission(0x14D);
    mark_mission(0x14E);
    mark_mission(0x14F);
    mark_mission(0x150);
    mark_mission(0x151);
    mark_mission(0x152);
    mark_mission(0x153);
    mark_mission(0x154);
    if (get_chr_unlocked_1(0x80000)) mark_mission(0x155);
    mark_mission(0x156);
    mark_mission(0x157);
    if (get_chr_unlocked_1(0x20000000)) mark_mission(0x158);
    mark_mission(0x159);
    mark_mission(0x15A);
    mark_mission(0x15B);
    mark_mission(0x15C);
    mark_mission(0x15D);
    if (get_chr_unlocked_2(0x80)) mark_mission(0x15E);
    mark_mission(0x15F);
    mark_mission(0x160);
    mark_mission(0x161);
    mark_mission(0x162);
    if (get_chr_unlocked_2(0x80)) mark_mission(0x163);
    if (get_chr_unlocked_1(0x40000000)) mark_mission(0x164);
    mark_mission(0x165);
    if (get_chr_unlocked_2(0x20)) mark_mission(0x166);
    if (get_chr_unlocked_2(0x40)) mark_mission(0x167);
}

/* RKO (09/10/26 22:07) — T5.58: el resto de marcas de la partida (+0x100…+0x160) que usa el grupo 0x44 de la VM
 * (code_800bba48.c): consultar (campo & m) y marcar (campo |= m). Ninguna la parchea SCON4. */
u32 fn_8000ABA8(u32 m) {
    return SAVE_U32(0x160) & m;
}

void fn_8000ABBC(u32 m) {
    SAVE_U32(0x160) |= m;
}

u32 fn_8000ABD4(u32 m) {
    return SAVE_U32(0x15C) & m;
}

u32 fn_8000ABE8(u32 m) {
    return SAVE_U32(0x158) & m;
}

void fn_8000ABFC(u32 m) {
    SAVE_U32(0x15C) |= m;
}

void fn_8000AC14(u32 m) {
    SAVE_U32(0x158) |= m;
}

u32 get_voice_samples_2(u32 m) {
    return SAVE_U32(0x154) & m;
}

u32 get_voice_samples_1(u32 m) {
    return SAVE_U32(0x150) & m;
}

void set_voice_samples_2(u32 m) {
    SAVE_U32(0x154) |= m;
}

void set_voice_samples_1(u32 m) {
    SAVE_U32(0x150) |= m;
}

u32 get_chr_file_2(u32 m) {
    return SAVE_U32(0x14C) & m;
}

u32 get_chr_file_1(u32 m) {
    return SAVE_U32(0x148) & m;
}

void set_chr_file_2(u32 m) {
    SAVE_U32(0x14C) |= m;
}

void set_chr_file_1(u32 m) {
    SAVE_U32(0x148) |= m;
}

u32 fn_8000ACDC(u32 m) {
    return SAVE_U32(0x144) & m;
}

u32 fn_8000ACF0(u32 m) {
    return SAVE_U32(0x140) & m;
}

u32 fn_8000B010(u32 m) {
    return SAVE_U32(0x110) & m;
}

u32 fn_8000B024(u32 m) {
    return SAVE_U32(0x10C) & m;
}

u32 fn_8000B038(u32 m) {
    return SAVE_U32(0x108) & m;
}

void fn_8000B04C(u32 m) {
    SAVE_U32(0x110) |= m;
}

void fn_8000B064(u32 m) {
    SAVE_U32(0x10C) |= m;
}

void fn_8000B07C(u32 m) {
    SAVE_U32(0x108) |= m;
}

u32 fn_8000B094(u32 m) {
    return SAVE_U32(0x104) & m;
}

void fn_8000B0BC(u32 m) {
    SAVE_U32(0x104) |= m;
}

void fn_8000B0D4(u32 m) {
    SAVE_U32(0x100) |= m;
}

/* RKO (09/10/26 22:07) — T5.58: 1 si están puestos los 24 bits bajos de +0x108, +0x10C y +0x110 (en ese orden, con
 * las consultas de la TU); 0 en cuanto falta uno */
u32 fn_8000AF18(void) {
    s32 i, k;

    for (i = 0; i < 3; i++) {
        switch (i) {
        case 0:
            for (k = 0; k < 0x18; k++) {
                if (fn_8000B038(1u << k) == 0) return 0;
            }
            break;
        case 1:
            for (k = 0; k < 0x18; k++) {
                if (fn_8000B024(1u << k) == 0) return 0;
            }
            break;
        case 2:
            for (k = 0; k < 0x18; k++) {
                if (fn_8000B010(1u << k) == 0) return 0;
            }
            break;
        }
    }
    return 1;
}

/* RKO (09/10/26 22:07) — T5.58: el resto de bitsets por número de bit k (como SAVE_BIT): marcar (|=), quitar (andc) y
 * consultar en +0x40, +0x70, +0xA0 y +0xD0 */
u32 fn_8000A898(s32 k) {
    return SAVE_BIT(0xD0, k) & (1u << (k & 31));
}

void fn_8000A8C8(s32 k) {
    SAVE_BIT(0xD0, k) &= ~(1u << (k & 31));
}

void fn_8000A8FC(s32 k) {
    SAVE_BIT(0xD0, k) |= 1u << (k & 31);
}

u32 fn_8000A930(s32 k) {
    return SAVE_BIT(0xA0, k) & (1u << (k & 31));
}

void fn_8000A960(s32 k) {
    SAVE_BIT(0xA0, k) &= ~(1u << (k & 31));
}

void fn_8000A9F8(s32 k) {
    SAVE_BIT(0x70, k) &= ~(1u << (k & 31));
}

void fn_8000AA2C(s32 k) {
    SAVE_BIT(0x70, k) |= 1u << (k & 31);
}

void fn_8000AAE8(s32 k) {
    SAVE_BIT(0x40, k) &= ~(1u << (k & 31));
}

void fn_8000AB1C(s32 k) {
    SAVE_BIT(0x40, k) |= 1u << (k & 31);
}

/* RKO (09/10/26 22:07) — T5.58: contadores de la partida. Se suma n (en u32) y, si pasa de 999999 sin signo (cmplw),
 * se deja en 999999; el asm guarda la suma y después el tope. */
#define SAVE_TOP 999999u
static void save_add_capped(s32 o, s32 n) {
    u32 v = SAVE_U32(o) + (u32)n;

    SAVE_U32(o) = v;
    if (v > SAVE_TOP) SAVE_U32(o) = SAVE_TOP;
}

void fn_8000AB50(s32 n) {
    save_add_capped(0x24, n);
}

/* m_game2.c la declara con tres argumentos; el asm solo lee r3 */
void save_update_total_matches(s32 n) {
    save_add_capped(0x20, n);
}

/* RKO (09/10/26 22:07) — T5.58: estadísticas de la partida que suma el juego (y el 0x44/00 de la VM). Solo cuentan el
 * personaje c con c+0x10 == 0 (el jugador; NULL no cuenta) y los modos de combate (GameCfg+0x14, cmpwi) distintos de 1,
 * 6, 7, 10 y 11. Personaje: +0x10 (0 = jugador), +0x34 su PlayerCfg, +0x14C bit 0x40000. */
extern u8 lbl_802261D8[];           /* GameCfg (game.h); aquí por desplazamiento */
#define CFG_S32(o)  (((gs32*)(lbl_802261D8 + (o)))->v)
#define CFG_U32(o)  (((gu32*)(lbl_802261D8 + (o)))->v)
#define CH_S32(p, o) (((gs32*)((u8*)(p) + (o)))->v)
#define CH_U32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
u8* fn_8004F550(u8* c);             /* code_8004cfac.c: el compañero de c (o NULL) */

static int stats_mode_counts(void) {
    switch (CFG_S32(0x14)) {
    case 1:
    case 6:
    case 7:
    case 10:
    case 11:
        return 0;
    }
    return 1;
}

static int stats_counts(void* c) {
    if (c == NULL || CH_S32(c, 0x10) != 0) return 0;
    return stats_mode_counts();
}

void stats_update_total_num_of_sub_jutsu(s32 n, void* c) {
    if (stats_counts(c)) save_add_capped(0x18C, n);
}

void stats_update_total_num_of_sidesteps(s32 n, void* c) {
    if (stats_counts(c)) save_add_capped(0x188, n);
}

void stats_update_total_throw_cancel_rate(s32 n, void* c) {
    if (stats_counts(c)) save_add_capped(0x184, n);
}

void stats_update_total_num_of_throws(s32 n, void* c) {
    if (stats_counts(c)) save_add_capped(0x180, n);
}

void stats_update_total_projectiles_thrown(s32 n, void* c) {
    if (stats_counts(c)) save_add_capped(0x17C, n);
}

/* el mejor tiempo (+0x178, menor es mejor) es el límite del combate menos t: el límite sale de la dificultad
 * (GameCfg+0xAC: 0 → 1800, 1 → 3600, 2 → 5400, 3 no cuenta, 4 → 60, 5 → 10800) y los modos 9 y 0x12 (3600) y 0x1B
 * (10800) lo cambian. Con una dificultad fuera de 0-5 el asm usa el r5 que deja el llamador: aquí 0 (no ocurre en el
 * juego). No cuentan los modos 1, 6-8, 10-13, 21, 23, 24 y 26 (jumptable_80205C40; > 26 sin signo sí cuentan). */
void stats_update_fastest_win_time(s32 t) {
    u32 lim = 0;
    s32 mode;
    u32 d;

    switch (CFG_S32(0xAC)) {
    case 0: lim = 0x708; break;
    case 1: lim = 0xE10; break;
    case 2: lim = 0x1518; break;
    case 3: return;
    case 4: lim = 0x3C; break;
    case 5: lim = 0x2A30; break;
    }
    mode = CFG_S32(0x14);
    if (mode == 0x12 || mode == 0x9) lim = 0xE10;
    else if (mode == 0x1B) lim = 0x2A30;
    d = lim - (u32)t;
    switch (mode) {
    case 1: case 6: case 7: case 8: case 10: case 11: case 12: case 13: case 21: case 23: case 24: case 26:
        return;
    }
    if (d < SAVE_U32(0x178)) SAVE_U32(0x178) = d;
}

/* el combo más largo (+0x174, sin signo): además, GameCfg+0x34 ≤ 2 */
void stats_update_longest_combo(s32 n, void* c) {
    if (c == NULL || CH_S32(c, 0x10) != 0) return;
    if (CFG_S32(0x34) > 2) return;
    if (!stats_mode_counts()) return;
    if ((u32)n > SAVE_U32(0x174)) SAVE_U32(0x174) = (u32)n;
}

/* KO con técnica especial: si c no es el jugador (+0x10 != 0) cuenta su compañero (fn_8004F550), si lo es. Suma n en
 * su PlayerCfg (+0x80 con el bit 0x40000 de +0x14C, +0x7C sin él; tope 999999 con signo, releyendo el campo) y en la
 * partida (+0x170 / +0x16C, tope sin signo). El asm relee +0x14C tras escribir en el PlayerCfg. */
void stats_update_total_special_jutsu_kos(s32 n, void* chr) {
    u8* c = (u8*)chr;
    u8* pl;

    if (c == NULL) return;
    if (CH_S32(c, 0x10) != 0) {
        c = fn_8004F550(c);
        if (c == NULL || CH_S32(c, 0x10) != 0) return;
    }
    if (!stats_mode_counts()) return;
    pl = DP(u8, CH_U32(c, 0x34));
    if (pl != NULL) {
        if (CH_U32(c, 0x14C) & 0x40000) {
            CH_S32(pl, 0x80) = (s32)((u32)CH_S32(pl, 0x80) + (u32)n);
            if (CH_S32(pl, 0x80) > (s32)SAVE_TOP) CH_S32(pl, 0x80) = (s32)SAVE_TOP;
        } else {
            CH_S32(pl, 0x7C) = (s32)((u32)CH_S32(pl, 0x7C) + (u32)n);
            if (CH_S32(pl, 0x7C) > (s32)SAVE_TOP) CH_S32(pl, 0x7C) = (s32)SAVE_TOP;
        }
    }
    if (CH_U32(c, 0x14C) & 0x40000) save_add_capped(0x170, n);
    else save_add_capped(0x16C, n);
}

/* RKO (09/10/26 22:07) — T5.58: número de bits puestos en +0x40 (k de 0 a 0x167), guardado en +0x3C y devuelto. SCON4
 * cambia el stwu del prólogo por un psq_stu f1 (inventory.csv, no documentado): el marco es el mismo y el port no lo ve. */
u32 fn_800057F0(void) {
    s32 k;

    SAVE_U32(0x3C) = 0;
    for (k = 0; k < 0x168; k++) {
        if (fn_8000AAB8(k) != 0) SAVE_U32(0x3C) = SAVE_U32(0x3C) + 1;
    }
    return SAVE_U32(0x3C);
}

/* RKO (09/10/26 22:07) — T5.58: desbloqueo que anuncia el menú principal (0x44/03 de la VM). Recalcula +0xA0
 * (get_all_unlocks); sin el bit 0x100 de GameCfg+0x8 solo sigue si (HSD_Rand() & 0xFFFF)·100 / 0x10000 ≤ 20 (un 21 %); el
 * bit se quita siempre. Elige al azar uno de los k de 0 a 0x167 marcados en +0xA0 (lista de s16 en un bloque de 0x2D0 B del pool
 * lbl_80222BA8), lo marca en +0x70 y lo devuelve; -1 si no hay ninguno o no toca. */
#include <string.h>
u32 HSD_Rand(void);
void* F_LoadMalloc(void* pool, u32 size);
void SLIB_M_Free__FUlPv(unsigned long pool, void* block);
extern u8 lbl_80222BA8[];
u32 main_menu_show_unlock(void) {
    gs16* buf;
    gs16* p;
    s32 k, n, v;

    get_all_unlocks();
    if ((CFG_U32(0x8) & 0x100) == 0) {
        if ((s32)((HSD_Rand() & 0xFFFF) * 100) / 0x10000 > 20) return (u32)-1;
    }
    CFG_U32(0x8) &= ~0x100u;
    buf = (gs16*)F_LoadMalloc(lbl_80222BA8, 0x2D0);
    memset((void*)buf, 0, 0x2D0);
    p = buf;
    n = 0;
    for (k = 0; k < 0x168; k++) {
        if (fn_8000A930(k) != 0) {
            p->v = (s16)k;
            p++;
            n++;
        }
    }
    if (n == 0) {
        SLIB_M_Free__FUlPv(GADDR(lbl_80222BA8), (void*)buf);
        return (u32)-1;
    }
    v = buf[(s32)((u32)n * (HSD_Rand() & 0xFFFF)) / 0x10000].v;
    SLIB_M_Free__FUlPv(GADDR(lbl_80222BA8), (void*)buf);
    fn_8000AA2C(v);
    return (u32)v;
}

/* RKO (09/10/26 23:03) — T5.58: comprobación de desbloqueos (0x44/04 de la VM, 0x8000852C, 0x1E08 B). Recalcula +0x3C
 * (fn_800057F0) y prueba en el orden del original cada desbloqueo aún sin marcar; el primero que cumple su condición se
 * marca y se devuelve su número (0-0x8F, sin 0x30-0x3A); -1 si ninguno, o si la partida no tiene el bit 1 de +0x100 (ese
 * corte va tras los cuatro primeros). Condiciones: lbl_80224B58+0x1608 (¿tiempo de juego en frames? 0x20F580 = 10 h y
 * 0x9E340 = 3 h a 60 Hz), los contadores +0x1610 y +0x1624, la cuenta +0x3C de bits de +0x40, bits sueltos de +0x40
 * (fn_8000AAB8) y las marcas de +0x100/+0x114…+0x120. Comparaciones sin signo (cmplwi/cmplw), como el asm. En SCON4 los get_*_unlocked de
 * personajes y escenarios devuelven 1, así que esos desbloqueos (y los dos que piden get_stg_unlocked(0x353F7F7F) ==
 * 0x353F7F7F) no saltan nunca: sale solo de llamar a esas funciones. Traducción mecánica del asm (un if por bloque, mismo
 * orden de llamadas y cortocircuitos). */
extern u8 lbl_80224B58[];           /* datos guardados (contadores, horas de juego…) */
#define REC_U32(o) (((gu32*)(lbl_80224B58 + (o)))->v)
u32 unlock_checks(void) {
    fn_800057F0();
    if (!get_options_unlocked(0x1) && REC_U32(0x1608) >= 0x20F580) {
        set_options_unlocked(0x1);
        return 0x0;
    }
    if (!get_options_unlocked(0x400) && SAVE_U32(0x170) + SAVE_U32(0x16C) >= 0x32) {
        set_options_unlocked(0x400);
        return 0x1;
    }
    if (!get_options_unlocked(0x2) && REC_U32(0x1624) >= 0x14) {
        set_options_unlocked(0x2);
        return 0x2;
    }
    if (!fn_8000B0A8(0x100) && fn_8000B0A8(0x40)) {
        fn_8000AC14(0x1);
        fn_8000AC14(0x2);
        fn_8000AC14(0x8);
        fn_8000AC14(0x10);
        fn_8000AC14(0x20);
        fn_8000AC14(0x20000000);
        fn_8000AC14(0x40000000);
        fn_8000AC14(0x80000000);
        fn_8000AC14(0x100);
        fn_8000AC14(0x200);
        fn_8000AC14(0x1000);
        fn_8000AC14(0x2000);
        fn_8000AC14(0x8000);
        set_options_unlocked(0x1000);
        fn_8000B0D4(0x100);
        return 0x8B;
    }
    if (!fn_8000B0A8(0x1)) {
        return (u32)-1;
    }
    if (!get_chr_unlocked_2(0x4) && (SAVE_U32(0x3C) >= 0x5 || REC_U32(0x1610) >= 0x32)) {
        set_chr_unlocked_2(0x4);
        return 0x3;
    }
    if (!get_chr_unlocked_2(0x8) && (SAVE_U32(0x3C) >= 0xA || REC_U32(0x1610) >= 0x64)) {
        set_chr_unlocked_2(0x8);
        return 0x4;
    }
    if (!get_chr_unlocked_1(0x20) && (SAVE_U32(0x3C) >= 0xF || REC_U32(0x1610) >= 0x96)) {
        set_chr_unlocked_1(0x20);
        return 0x5;
    }
    if (!get_chr_unlocked_1(0x200000) && (SAVE_U32(0x3C) >= 0x14 || REC_U32(0x1610) >= 0xC8)) {
        set_chr_unlocked_1(0x200000);
        return 0x6;
    }
    if (!get_chr_unlocked_1(0x20000) && (SAVE_U32(0x3C) >= 0x19 || REC_U32(0x1610) >= 0xFA)) {
        set_chr_unlocked_1(0x20000);
        return 0x7;
    }
    if (!get_chr_unlocked_1(0x80000000) && (SAVE_U32(0x3C) >= 0x1E || REC_U32(0x1610) >= 0x12C)) {
        set_chr_unlocked_1(0x80000000);
        return 0x8;
    }
    if (!get_chr_unlocked_1(0x8000) && (SAVE_U32(0x3C) >= 0x23 || REC_U32(0x1610) >= 0x15E)) {
        set_chr_unlocked_1(0x8000);
        return 0x9;
    }
    if (!get_chr_unlocked_1(0x4) && (SAVE_U32(0x3C) >= 0x28 || REC_U32(0x1610) >= 0x190)) {
        set_chr_unlocked_1(0x4);
        return 0xA;
    }
    if (!get_chr_unlocked_1(0x40) && (SAVE_U32(0x3C) >= 0x2D || REC_U32(0x1610) >= 0x1C2)) {
        set_chr_unlocked_1(0x40);
        return 0xB;
    }
    if (!get_chr_unlocked_1(0x400000) && (SAVE_U32(0x3C) >= 0x32 || REC_U32(0x1610) >= 0x1F4)) {
        set_chr_unlocked_1(0x400000);
        return 0xC;
    }
    if (!get_chr_unlocked_2(0x10) && fn_8000AAB8(0x14D)) {
        set_chr_unlocked_2(0x10);
        return 0xD;
    }
    if (!get_chr_unlocked_1(0x10000000) && (SAVE_U32(0x3C) >= 0x37 || REC_U32(0x1610) >= 0x226)) {
        set_chr_unlocked_1(0x10000000);
        return 0xE;
    }
    if (!get_chr_unlocked_1(0x80000) && (SAVE_U32(0x3C) >= 0x41 || REC_U32(0x1610) >= 0x258)) {
        set_chr_unlocked_1(0x80000);
        return 0xF;
    }
    if (!get_chr_unlocked_1(0x20000000) && (SAVE_U32(0x3C) >= 0x4B || REC_U32(0x1610) >= 0x28A)) {
        set_chr_unlocked_1(0x20000000);
        return 0x10;
    }
    if (!get_chr_unlocked_2(0x80) && fn_8000AAB8(0x158)) {
        set_chr_unlocked_2(0x80);
        return 0x11;
    }
    if (!get_chr_unlocked_1(0x40000000) && (SAVE_U32(0x3C) >= 0x55 || REC_U32(0x1610) >= 0x2BC)) {
        set_chr_unlocked_1(0x40000000);
        return 0x12;
    }
    if (!get_chr_unlocked_2(0x100) && SAVE_U32(0x3C) >= 0x64) {
        set_chr_unlocked_2(0x100);
        return 0x13;
    }
    if (!get_chr_unlocked_2(0x20) && SAVE_U32(0x3C) >= 0x78) {
        set_chr_unlocked_2(0x20);
        return 0x14;
    }
    if (!get_chr_unlocked_2(0x40) && fn_8000AAB8(0x14B)) {
        set_chr_unlocked_2(0x40);
        return 0x15;
    }
    if (!get_stg_unlocked(0x20000) && (SAVE_U32(0x3C) >= 0x3 || REC_U32(0x1610) >= 0xA)) {
        fn_8000ADA0(0x20000);
        return 0x16;
    }
    if (!get_stg_unlocked(0x40000) && (SAVE_U32(0x3C) >= 0x6 || REC_U32(0x1610) >= 0x14)) {
        fn_8000ADA0(0x40000);
        return 0x17;
    }
    if (!get_stg_unlocked(0x1000000) && (SAVE_U32(0x3C) >= 0x9 || REC_U32(0x1610) >= 0x1E)) {
        fn_8000ADA0(0x1000000);
        return 0x18;
    }
    if (!get_stg_unlocked(0x1) && (SAVE_U32(0x3C) >= 0xC || REC_U32(0x1610) >= 0x28)) {
        fn_8000ADA0(0x1);
        return 0x19;
    }
    if (!get_stg_unlocked(0x2) && (SAVE_U32(0x3C) >= 0xF || REC_U32(0x1610) >= 0x32)) {
        fn_8000ADA0(0x2);
        return 0x1A;
    }
    if (!get_stg_unlocked(0x400) && (SAVE_U32(0x3C) >= 0x12 || REC_U32(0x1610) >= 0x3C)) {
        fn_8000ADA0(0x400);
        return 0x1B;
    }
    if (!get_stg_unlocked(0x40) && (SAVE_U32(0x3C) >= 0x15 || REC_U32(0x1610) >= 0x46)) {
        fn_8000ADA0(0x40);
        return 0x1C;
    }
    if (!get_stg_unlocked(0x800) && (SAVE_U32(0x3C) >= 0x18 || REC_U32(0x1610) >= 0x50)) {
        fn_8000ADA0(0x800);
        return 0x1D;
    }
    if (!get_stg_unlocked(0x80000) && (SAVE_U32(0x3C) >= 0x1B || REC_U32(0x1610) >= 0x5A)) {
        fn_8000ADA0(0x80000);
        return 0x1E;
    }
    if (!get_stg_unlocked(0x4000000) && (SAVE_U32(0x3C) >= 0x1E || REC_U32(0x1610) >= 0x64)) {
        fn_8000ADA0(0x4000000);
        return 0x1F;
    }
    if (!get_stg_unlocked(0x10) && (SAVE_U32(0x3C) >= 0x21 || REC_U32(0x1610) >= 0x6E)) {
        fn_8000ADA0(0x10);
        return 0x20;
    }
    if (!get_stg_unlocked(0x20) && (SAVE_U32(0x3C) >= 0x24 || REC_U32(0x1610) >= 0x78)) {
        fn_8000ADA0(0x20);
        return 0x21;
    }
    if (!get_stg_unlocked(0x100) && (SAVE_U32(0x3C) >= 0x27 || REC_U32(0x1610) >= 0x82)) {
        fn_8000ADA0(0x100);
        return 0x22;
    }
    if (!get_stg_unlocked(0x4000) && (SAVE_U32(0x3C) >= 0x2A || REC_U32(0x1610) >= 0x8C)) {
        fn_8000ADA0(0x4000);
        return 0x23;
    }
    if (!get_stg_unlocked(0x200) && (SAVE_U32(0x3C) >= 0x2D || REC_U32(0x1610) >= 0x96)) {
        fn_8000ADA0(0x200);
        return 0x24;
    }
    if (!get_stg_unlocked(0x100000) && (SAVE_U32(0x3C) >= 0x30 || REC_U32(0x1610) >= 0xA0)) {
        fn_8000ADA0(0x100000);
        return 0x25;
    }
    if (!get_stg_unlocked(0x10000000) && (SAVE_U32(0x3C) >= 0x33 || REC_U32(0x1610) >= 0xAA)) {
        fn_8000ADA0(0x10000000);
        return 0x26;
    }
    if (!get_stg_unlocked(0x4) && (SAVE_U32(0x3C) >= 0x36 || REC_U32(0x1610) >= 0xB4)) {
        fn_8000ADA0(0x4);
        return 0x27;
    }
    if (!get_stg_unlocked(0x8) && (SAVE_U32(0x3C) >= 0x39 || REC_U32(0x1610) >= 0xBE)) {
        fn_8000ADA0(0x8);
        return 0x28;
    }
    if (!get_stg_unlocked(0x1000) && (SAVE_U32(0x3C) >= 0x3C || REC_U32(0x1610) >= 0xC8)) {
        fn_8000ADA0(0x1000);
        return 0x29;
    }
    if (!get_stg_unlocked(0x10000) && (SAVE_U32(0x3C) >= 0x3F || REC_U32(0x1610) >= 0xD2)) {
        fn_8000ADA0(0x10000);
        return 0x2A;
    }
    if (!get_stg_unlocked(0x2000) && (SAVE_U32(0x3C) >= 0x42 || REC_U32(0x1610) >= 0xDC)) {
        fn_8000ADA0(0x2000);
        return 0x2B;
    }
    if (!get_stg_unlocked(0x200000) && (SAVE_U32(0x3C) >= 0x45 || REC_U32(0x1610) >= 0xE6)) {
        fn_8000ADA0(0x200000);
        return 0x2C;
    }
    if (!get_stg_unlocked(0x20000000) && (SAVE_U32(0x3C) >= 0x48 || REC_U32(0x1610) >= 0xF0)) {
        fn_8000ADA0(0x20000000);
        return 0x2D;
    }
    if (!get_options_unlocked(0x4) && fn_8000AAB8(0x96)) {
        set_options_unlocked(0x4);
        return 0x2E;
    }
    if (!get_options_unlocked(0x8) && fn_8000AAB8(0x109)) {
        set_options_unlocked(0x8);
        return 0x2F;
    }
    if (!get_options_unlocked(0x800) && fn_8000ABA8(0x400)) {
        set_options_unlocked(0x800);
        return 0x3B;
    }
    if (!get_options_unlocked(0x10) && get_stg_unlocked(0x353F7F7F) == 0x353F7F7F) {
        set_options_unlocked(0x10);
        return 0x3C;
    }
    if (!get_options_unlocked(0x80) && REC_U32(0x1608) >= 0x9E340) {
        set_options_unlocked(0x80);
        return 0x3D;
    }
    if (!get_options_unlocked(0x20) && get_stg_unlocked(0x353F7F7F) == 0x353F7F7F) {
        set_options_unlocked(0x20);
        return 0x3E;
    }
    if (!get_options_unlocked(0x40) && fn_8000B0A8(0x10000)) {
        set_options_unlocked(0x40);
        return 0x3F;
    }
    if (!get_chr_file_1(0x100) && fn_8000AED4(0x100)) {
        set_chr_file_1(0x100);
        return 0x40;
    }
    if (!get_chr_file_1(0x2) && fn_8000AED4(0x2)) {
        set_chr_file_1(0x2);
        return 0x41;
    }
    if (!get_chr_file_1(0x80) && fn_8000AED4(0x80)) {
        set_chr_file_1(0x80);
        return 0x42;
    }
    if (!get_chr_file_1(0x8) && fn_8000AED4(0x8)) {
        set_chr_file_1(0x8);
        return 0x43;
    }
    if (!get_chr_file_1(0x800) && fn_8000AED4(0x800)) {
        set_chr_file_1(0x800);
        return 0x44;
    }
    if (!get_chr_file_1(0x10) && fn_8000AED4(0x10)) {
        set_chr_file_1(0x10);
        return 0x45;
    }
    if (!get_chr_file_1(0x2000000) && fn_8000AED4(0x2000000)) {
        set_chr_file_1(0x2000000);
        return 0x46;
    }
    if (!get_chr_file_1(0x2000) && fn_8000AED4(0x2000)) {
        set_chr_file_1(0x2000);
        return 0x47;
    }
    if (!get_chr_file_1(0x400) && fn_8000AED4(0x400)) {
        set_chr_file_1(0x400);
        return 0x48;
    }
    if (!get_chr_file_1(0x1000000) && fn_8000AED4(0x1000000)) {
        set_chr_file_1(0x1000000);
        return 0x49;
    }
    if (!get_chr_file_1(0x200) && fn_8000AED4(0x200)) {
        set_chr_file_1(0x200);
        return 0x4A;
    }
    if (!get_chr_file_1(0x8000000) && fn_8000AED4(0x8000000)) {
        set_chr_file_1(0x8000000);
        return 0x4B;
    }
    if (!get_chr_file_1(0x10000) && fn_8000AED4(0x10000)) {
        set_chr_file_1(0x10000);
        return 0x4C;
    }
    if (!get_chr_file_1(0x1000) && fn_8000AED4(0x1000)) {
        set_chr_file_1(0x1000);
        return 0x4D;
    }
    if (!get_chr_file_1(0x40000) && fn_8000AED4(0x40000)) {
        set_chr_file_1(0x40000);
        return 0x4E;
    }
    if (!get_chr_file_1(0x4000) && fn_8000AED4(0x4000)) {
        set_chr_file_1(0x4000);
        return 0x4F;
    }
    if (!get_chr_file_1(0x4000000) && fn_8000AED4(0x4000000)) {
        set_chr_file_1(0x4000000);
        return 0x50;
    }
    if (!get_chr_file_1(0x4) && fn_8000AED4(0x4)) {
        set_chr_file_1(0x4);
        return 0x51;
    }
    if (!get_chr_file_1(0x40) && fn_8000AED4(0x40)) {
        set_chr_file_1(0x40);
        return 0x52;
    }
    if (!get_chr_file_1(0x20) && fn_8000AED4(0x20)) {
        set_chr_file_1(0x20);
        return 0x53;
    }
    if (!get_chr_file_1(0x200000) && fn_8000AED4(0x200000)) {
        set_chr_file_1(0x200000);
        return 0x54;
    }
    if (!get_chr_file_1(0x400000) && fn_8000AED4(0x400000)) {
        set_chr_file_1(0x400000);
        return 0x55;
    }
    if (!get_chr_file_1(0x40000000) && fn_8000AED4(0x40000000)) {
        set_chr_file_1(0x40000000);
        return 0x56;
    }
    if (!get_chr_file_1(0x800000) && fn_8000AED4(0x800000)) {
        set_chr_file_1(0x800000);
        return 0x57;
    }
    if (!get_chr_file_1(0x20000000) && fn_8000AED4(0x20000000)) {
        set_chr_file_1(0x20000000);
        return 0x58;
    }
    if (!get_chr_file_1(0x80000) && fn_8000AED4(0x80000)) {
        set_chr_file_1(0x80000);
        return 0x59;
    }
    if (!get_chr_file_2(0x1) && fn_8000AEC0(0x1)) {
        set_chr_file_2(0x1);
        return 0x5A;
    }
    if (!get_chr_file_2(0x2) && fn_8000AEC0(0x2)) {
        set_chr_file_2(0x2);
        return 0x5B;
    }
    if (!get_chr_file_2(0x4) && fn_8000AEC0(0x4)) {
        set_chr_file_2(0x4);
        return 0x5C;
    }
    if (!get_chr_file_2(0x8) && fn_8000AEC0(0x8)) {
        set_chr_file_2(0x8);
        return 0x5D;
    }
    if (!get_chr_file_1(0x80000000) && fn_8000AED4(0x80000000)) {
        set_chr_file_1(0x80000000);
        return 0x5E;
    }
    if (!get_chr_file_2(0x80) && fn_8000AEC0(0x80)) {
        set_chr_file_2(0x80);
        return 0x5F;
    }
    if (!get_chr_file_1(0x10000000) && fn_8000AED4(0x10000000)) {
        set_chr_file_1(0x10000000);
        return 0x60;
    }
    if (!get_chr_file_2(0x10) && fn_8000AEC0(0x10)) {
        set_chr_file_2(0x10);
        return 0x61;
    }
    if (!get_chr_file_2(0x20) && fn_8000AEC0(0x20)) {
        set_chr_file_2(0x20);
        return 0x62;
    }
    if (!get_chr_file_2(0x40) && fn_8000AEC0(0x40)) {
        set_chr_file_2(0x40);
        return 0x63;
    }
    if (!get_chr_file_2(0x100) && fn_8000AEC0(0x100)) {
        set_chr_file_2(0x100);
        return 0x64;
    }
    if (!get_voice_samples_1(0x100) && fn_8000AE7C(0x100)) {
        set_voice_samples_1(0x100);
        return 0x65;
    }
    if (!get_voice_samples_1(0x2) && fn_8000AE7C(0x2)) {
        set_voice_samples_1(0x2);
        return 0x66;
    }
    if (!get_voice_samples_1(0x80) && fn_8000AE7C(0x80)) {
        set_voice_samples_1(0x80);
        return 0x67;
    }
    if (!get_voice_samples_1(0x8) && fn_8000AE7C(0x8)) {
        set_voice_samples_1(0x8);
        return 0x68;
    }
    if (!get_voice_samples_1(0x800) && fn_8000AE7C(0x800)) {
        set_voice_samples_1(0x800);
        return 0x69;
    }
    if (!get_voice_samples_1(0x10) && fn_8000AE7C(0x10)) {
        set_voice_samples_1(0x10);
        return 0x6A;
    }
    if (!get_voice_samples_1(0x2000000) && fn_8000AE7C(0x2000000)) {
        set_voice_samples_1(0x2000000);
        return 0x6B;
    }
    if (!get_voice_samples_1(0x2000) && fn_8000AE7C(0x2000)) {
        set_voice_samples_1(0x2000);
        return 0x6C;
    }
    if (!get_voice_samples_1(0x400) && fn_8000AE7C(0x400)) {
        set_voice_samples_1(0x400);
        return 0x6D;
    }
    if (!get_voice_samples_1(0x1000000) && fn_8000AE7C(0x1000000)) {
        set_voice_samples_1(0x1000000);
        return 0x6E;
    }
    if (!get_voice_samples_1(0x200) && fn_8000AE7C(0x200)) {
        set_voice_samples_1(0x200);
        return 0x6F;
    }
    if (!get_voice_samples_1(0x8000000) && fn_8000AE7C(0x8000000)) {
        set_voice_samples_1(0x8000000);
        return 0x70;
    }
    if (!get_voice_samples_1(0x10000) && fn_8000AE7C(0x10000)) {
        set_voice_samples_1(0x10000);
        return 0x71;
    }
    if (!get_voice_samples_1(0x1000) && fn_8000AE7C(0x1000)) {
        set_voice_samples_1(0x1000);
        return 0x72;
    }
    if (!get_voice_samples_1(0x40000) && fn_8000AE7C(0x40000)) {
        set_voice_samples_1(0x40000);
        return 0x73;
    }
    if (!get_voice_samples_1(0x4000) && fn_8000AE7C(0x4000)) {
        set_voice_samples_1(0x4000);
        return 0x74;
    }
    if (!get_voice_samples_1(0x4000000) && fn_8000AE7C(0x4000000)) {
        set_voice_samples_1(0x4000000);
        return 0x75;
    }
    if (!get_voice_samples_1(0x4) && fn_8000AE7C(0x4)) {
        set_voice_samples_1(0x4);
        return 0x76;
    }
    if (!get_voice_samples_1(0x40) && fn_8000AE7C(0x40)) {
        set_voice_samples_1(0x40);
        return 0x77;
    }
    if (!get_voice_samples_1(0x20) && fn_8000AE7C(0x20)) {
        set_voice_samples_1(0x20);
        return 0x78;
    }
    if (!get_voice_samples_1(0x200000) && fn_8000AE7C(0x200000)) {
        set_voice_samples_1(0x200000);
        return 0x79;
    }
    if (!get_voice_samples_1(0x400000) && fn_8000AE7C(0x400000)) {
        set_voice_samples_1(0x400000);
        return 0x7A;
    }
    if (!get_voice_samples_1(0x40000000) && fn_8000AE7C(0x40000000)) {
        set_voice_samples_1(0x40000000);
        return 0x7B;
    }
    if (!get_voice_samples_1(0x800000) && fn_8000AE7C(0x800000)) {
        set_voice_samples_1(0x800000);
        return 0x7C;
    }
    if (!get_voice_samples_1(0x20000000) && fn_8000AE7C(0x20000000)) {
        set_voice_samples_1(0x20000000);
        return 0x7D;
    }
    if (!get_voice_samples_1(0x80000) && fn_8000AE7C(0x80000)) {
        set_voice_samples_1(0x80000);
        return 0x7E;
    }
    if (!get_voice_samples_2(0x1) && fn_8000AE68(0x1)) {
        set_voice_samples_2(0x1);
        return 0x7F;
    }
    if (!get_voice_samples_2(0x2) && fn_8000AE68(0x2)) {
        set_voice_samples_2(0x2);
        return 0x80;
    }
    if (!get_voice_samples_2(0x4) && fn_8000AE68(0x4)) {
        set_voice_samples_2(0x4);
        return 0x81;
    }
    if (!get_voice_samples_2(0x8) && fn_8000AE68(0x8)) {
        set_voice_samples_2(0x8);
        return 0x82;
    }
    if (!get_voice_samples_1(0x80000000) && fn_8000AE7C(0x80000000)) {
        set_voice_samples_1(0x80000000);
        return 0x83;
    }
    if (!get_voice_samples_2(0x80) && fn_8000AE68(0x80)) {
        set_voice_samples_2(0x80);
        return 0x84;
    }
    if (!get_voice_samples_1(0x10000000) && fn_8000AE7C(0x10000000)) {
        set_voice_samples_1(0x10000000);
        return 0x85;
    }
    if (!get_voice_samples_2(0x10) && fn_8000AE68(0x10)) {
        set_voice_samples_2(0x10);
        return 0x86;
    }
    if (!get_voice_samples_2(0x20) && fn_8000AE68(0x20)) {
        set_voice_samples_2(0x20);
        return 0x87;
    }
    if (!get_voice_samples_2(0x40) && fn_8000AE68(0x40)) {
        set_voice_samples_2(0x40);
        return 0x88;
    }
    if (!get_voice_samples_2(0x100) && fn_8000AE68(0x100)) {
        set_voice_samples_2(0x100);
        return 0x89;
    }
    if ((!get_options_unlocked(0x1000) || !fn_8000B0A8(0x100)) && SAVE_U32(0x3C) >= 0x14) {
        fn_8000AC14(0x1);
        fn_8000AC14(0x2);
        fn_8000AC14(0x8);
        fn_8000AC14(0x10);
        fn_8000AC14(0x20);
        fn_8000AC14(0x20000000);
        fn_8000AC14(0x40000000);
        fn_8000AC14(0x80000000);
        fn_8000AC14(0x100);
        fn_8000AC14(0x200);
        fn_8000AC14(0x1000);
        fn_8000AC14(0x2000);
        fn_8000AC14(0x8000);
        set_options_unlocked(0x1000);
        fn_8000B0D4(0x100);
        return 0x8A;
    }
    if (!get_options_unlocked(0x8000) && fn_8000B0A8(0x400)) {
        set_options_unlocked(0x8000);
        return 0x8C;
    }
    if (!get_options_unlocked(0x10000) && fn_8000B0A8(0x400)) {
        set_options_unlocked(0x10000);
        return 0x8D;
    }
    if (!get_options_unlocked(0x20000) && fn_8000B0A8(0x800)) {
        set_options_unlocked(0x20000);
        return 0x8E;
    }
    if (!get_options_unlocked(0x40000) && fn_8000B0A8(0x1000)) {
        set_options_unlocked(0x40000);
        return 0x8F;
    }
    return (u32)-1;
}
#undef REC_U32

/* RKO (16/11/26 17:24) — T8.6 (B): aplica las opciones de una partida cargada (save_data_process, camera.c), desde el asm:
 * fn_80034320 (code_80033cd0.c) con la partida, la vibración de los mandos 0 y 1 (+0x1AA, +0x1AC), los volúmenes (+0xE y +0xC) y el
 * modo de sonido: +0x8 = OSGetSoundMode() (sth: 16 bits), que se reescribe igual si es 0 o 1, y set_sound_mode(+0x8). */
void fn_80034320(void* save);       /* code_80033cd0.c */
void set_rumble(s32 pad, s32 mode); /* pad0.c */
void fn_800CFFA4(s32 vol);          /* code_800cf300.c */
void fn_800CFF38(s32 vol);          /* code_800cf300.c */
void fn_8000B154(void* save);
#define OP_S16(o) (((gs16*)((u8*)save + (o)))->v)
void fn_8000B154(void* save) {
    fn_80034320(save);
    set_rumble(0, OP_S16(0x1AA));
    set_rumble(1, OP_S16(0x1AC));
    fn_800CFFA4(OP_S16(0xE));
    fn_800CFF38(OP_S16(0xC));
    OP_S16(0x8) = (s16)OSGetSoundMode();
    switch (OP_S16(0x8)) {
    case 0:
        OP_S16(0x8) = 0;
        break;
    case 1:
        OP_S16(0x8) = 1;
        break;
    default:
        break;
    }
    set_sound_mode(OP_S16(0x8));
}
#undef OP_S16

#endif
