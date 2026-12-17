/* RKO (02/10/26 20:56) — T5.50: game/code_800bba48.c (0x800BBA48-0x800C5124, G4NJDA; trozo de seq.c sin fuente hasta ahora, dtk enlazaba su asm extraído; decomp propio desde el asm de GNT4): lógica del modo entrenamiento, grupos 0x5C, 0x5B, 0x26, 0x44 y 0x43 de la VM y vecinas (19 funciones). En el DOL, su asm original; en el port, C de lo que se alcanza. */
#include "guest/gmem.h"
#include "game/seq.h"

EXTERN_C_BEGIN
seqw* seq_opcode_group_26(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_5C(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_5B(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_44(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_43(_SEQ_T* seq, SREG_T* r, seqw* pc);
EXTERN_C_END

#if defined(__MWERKS__)
void PSVECDistance();
void SLIB_M_Free__FUlPv();
void chakra_meter_add();
void finish_recording();
void fn_8000A898();
void fn_8000A8C8();
void fn_8000A8FC();
void fn_8000A930();
void fn_8000A960();
void fn_8000A994();
void fn_8000A9F8();
void fn_8000AA2C();
void fn_8000AAB8();
void fn_8000AAE8();
void fn_8000AB1C();
void fn_8000ABA8();
void fn_8000ABBC();
void fn_8000ABD4();
void fn_8000ABE8();
void fn_8000ABFC();
void fn_8000AC14();
void fn_8000ACDC();
void fn_8000ACF0();
void fn_8000AD04();
void fn_8000AD18();
void fn_8000AD30();
void fn_8000AD48();
void fn_8000AD60();
void fn_8000AD88();
void fn_8000ADA0();
void fn_8000AE10();
void fn_8000AE38();
void fn_8000AE68();
void fn_8000AE7C();
void fn_8000AE90();
void fn_8000AEA8();
void fn_8000AEC0();
void fn_8000AED4();
void fn_8000AEE8();
void fn_8000AF00();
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
void fn_8001D71C();
void fn_8002B6D8();
void fn_8002C794();
void fn_8002C7D0();
void fn_8003E3A8();
void fn_8003F54C();
void fn_80041B18();
void fn_80042254();
void fn_80052EA4();
void fn_8007A6F4();
void fn_8007A788();
void fn_80086E8C();
void fn_800B02F8();
void fn_800B0310();
void fn_800B7D1C();
void fn_800D0DC0();
void fn_800D0E24();
void fn_800D0E68();
void fn_800D0EF4();
void fn_800D10E8();
void fn_800D1160();
void fn_8010C5EC();
void fn_8010CA24();
void fn_8010CD0C();
void fn_8010D864();
void get_all_unlocks();
void get_chr_file_1();
void get_chr_file_2();
void get_chr_unlocked_1();
void get_chr_unlocked_2();
void get_distance_between_players();
void get_options_unlocked();
void get_recording_percent();
void get_stg_unlocked();
void get_voice_samples_1();
void get_voice_samples_2();
void handle_playback();
void handle_record();
void heal_chr();
void init_recording();
extern u8 jumptable_8020F820[];
extern u8 jumptable_8020F848[];
extern u8 jumptable_8020F9B0[];
extern u8 jumptable_8020F9D8[];
extern u8 jumptable_8020FA0C[];
extern u8 jumptable_8020FA40[];
extern u8 jumptable_8020FA74[];
extern u8 jumptable_8020FE60[];
extern u8 jumptable_8020FEA0[];
extern u8 lbl_8020F5A8[];
extern u8 lbl_8020F5C8[];
extern u8 lbl_80222BA8[];
extern u8 lbl_80222EB0[];
extern u8 lbl_802261C8[];
extern u8 lbl_802261D8[];
extern u8 lbl_802431D0[];
extern u8 lbl_80277230[4];
extern u8 lbl_80277234[4];
extern u8 lbl_80277238[4];
extern u8 lbl_8027723C[4];
extern u8 lbl_80277240[4];
extern u8 lbl_80277244[4];
extern u8 lbl_80277248[4];
extern u8 lbl_8027724C[4];
extern u8 lbl_80277250[8];
extern const gf32 lbl_80279890;
extern const gf32 lbl_80279894;
extern const gf32 lbl_80279898;
extern const gf32 lbl_8027989C;
extern const gf32 lbl_802798A0;
extern const gf64 lbl_802798A8;
extern const gf32 lbl_802798B0;
extern const gf32 lbl_802798B4;
extern const gf32 lbl_802798B8;
extern const gf64 lbl_802798C0;
extern const gf64 lbl_802798C8;
extern const gf64 lbl_802798D0;
extern const gf32 lbl_802798D8;
extern const gf64 lbl_802798E0;
extern const gf64 lbl_802798E8;
extern const gf32 lbl_802798F0;
extern const gf32 lbl_802798F4;
extern const gf32 lbl_802798F8;
extern const gf64 lbl_80279900;
extern const gf32 lbl_80279908;
extern const gf64 lbl_80279910;
extern const gf32 lbl_80279918;
extern const gf64 lbl_80279920;
void logical_and_flags();
void main_menu_show_unlock();
void mission_mode_check_data();
void reset_recording();
void return_FLOAT_802773d0();
void return_FLOAT_802773d4();
void save_update_total_matches();
void set_chr_file_1();
void set_chr_file_2();
void set_chr_unlocked_1();
void set_chr_unlocked_2();
void set_options_unlocked();
void set_voice_samples_1();
void set_voice_samples_2();
void stats_update_fastest_win_time();
void stats_update_longest_combo();
void stats_update_total_num_of_sidesteps();
void stats_update_total_num_of_sub_jutsu();
void stats_update_total_num_of_throws();
void stats_update_total_projectiles_thrown();
void stats_update_total_special_jutsu_kos();
void stats_update_total_throw_cancel_rate();
void unlock_checks();
void fn_800BBA48();
void training_mode_logic();
void fn_800BC304();
void fn_800BC6D8();
void fn_800BC8A8();
void fn_800BE530();
void fn_800BE578();
void fn_800BE8FC();
void fn_800BE968();
void call_PSVECDistance();
void fn_800C42F4();
void fn_800C430C();
void fn_800C4334();
void fn_800C4474();

asm void fn_800BBA48() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stfd f31, 0x30(r1)
    psq_st f31, 0x38(r1), 0, 0
    stfd f30, 0x20(r1)
    psq_st f30, 0x28(r1), 0, 0
    fmr f30, f1
    bl return_FLOAT_802773d4
    fmr f31, f1
    bl return_FLOAT_802773d0
    fsubs f3, f31, f1
    lfs f0, lbl_80279890(r2)
    fcmpo cr0, f3, f0
    bge lbl_800BBA90
    lfs f0, lbl_80279894(r2)
    fadds f3, f3, f0
    b lbl_800BBAA8
lbl_800BBA90:
    lfs f0, lbl_80279898(r2)
    fcmpo cr0, f3, f0
    cror eq, gt, eq
    bne lbl_800BBAA8
    lfs f0, lbl_80279894(r2)
    fsubs f3, f3, f0
lbl_800BBAA8:
    lfs f0, lbl_802798A0(r2)
    lis r0, 0x4330
    stw r0, 0x10(r1)
    fmuls f0, f0, f30
    lfd f1, lbl_802798A8(r2)
    lfs f2, lbl_8027989C(r2)
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fcmpo cr0, f3, f0
    cror eq, lt, eq
    bne lbl_800BBB04
    fneg f0, f0
    fcmpo cr0, f3, f0
    cror eq, gt, eq
    bne lbl_800BBB04
    li r3, 0x1
    b lbl_800BBB08
lbl_800BBB04:
    li r3, 0x0
lbl_800BBB08:
    psq_l f31, 0x38(r1), 0, 0
    lfd f31, 0x30(r1)
    psq_l f30, 0x28(r1), 0, 0
    lwz r0, 0x44(r1)
    lfd f30, 0x20(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void training_mode_logic() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    stw r0, 0x34(r1)
    addi r4, r4, lbl_802261D8@l
    stmw r25, 0x14(r1)
    lwz r5, 0x14(r3)
    lwz r0, 0x14(r4)
    lwz r29, 0x38(r5)
    cmpwi r0, 0x6
    lwz r28, 0x18(r3)
    lwz r30, 0x40(r29)
    beq lbl_800BBB64
    cmpwi r0, 0x7
    bne lbl_800BC2F0
lbl_800BBB64:
    lwz r0, 0x0(r29)
    rlwinm. r0, r0, 0, 2, 2
    bne lbl_800BC2F0
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    bne lbl_800BC2F0
    lwz r4, 0x4(r28)
    rlwinm. r0, r4, 0, 28, 28
    beq lbl_800BBCCC
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x8(r3)
    rlwinm. r0, r0, 0, 1, 1
    bne lbl_800BBBF4
    lwz r0, 0x128(r29)
    rlwinm. r0, r0, 0, 16, 16
    bne lbl_800BBBCC
    rlwinm. r0, r4, 0, 12, 12
    beq lbl_800BBBC0
    lwz r0, 0x10(r29)
    cmpwi r0, 0x13
    beq lbl_800BBBCC
lbl_800BBBC0:
    mr r3, r29
    li r4, 0x2
    bl heal_chr
lbl_800BBBCC:
    lwz r0, 0x128(r30)
    rlwinm. r0, r0, 0, 16, 16
    bne lbl_800BBCCC
    lwz r0, 0x4(r28)
    rlwinm. r0, r0, 0, 12, 12
    bne lbl_800BBCCC
    mr r3, r30
    li r4, 0x2
    bl heal_chr
    b lbl_800BBCCC
lbl_800BBBF4:
    lwz r0, 0x34(r29)
    cmplwi r0, 0x0
    beq lbl_800BBC68
    li r27, 0x0
    mr r26, r0
lbl_800BBC08:
    lwz r3, 0xbc(r26)
    cmplwi r3, 0x0
    beq lbl_800BBC58
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_800BBC2C
    li r4, 0x2
    bl fn_8003E3A8
    b lbl_800BBC58
lbl_800BBC2C:
    lwz r0, 0x128(r3)
    rlwinm. r0, r0, 0, 16, 16
    bne lbl_800BBC58
    lwz r0, 0x4(r28)
    rlwinm. r0, r0, 0, 12, 12
    beq lbl_800BBC50
    lwz r0, 0x10(r3)
    cmpwi r0, 0x13
    beq lbl_800BBC58
lbl_800BBC50:
    li r4, 0x2
    bl heal_chr
lbl_800BBC58:
    addi r27, r27, 0x1
    addi r26, r26, 0x4
    cmpwi r27, 0x3
    blt lbl_800BBC08
lbl_800BBC68:
    lwz r26, 0x34(r30)
    cmplwi r26, 0x0
    beq lbl_800BBCCC
    li r27, 0x0
lbl_800BBC78:
    lwz r3, 0xbc(r26)
    cmplwi r3, 0x0
    beq lbl_800BBCBC
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_800BBC9C
    li r4, 0x2
    bl fn_8003E3A8
    b lbl_800BBCBC
lbl_800BBC9C:
    lwz r0, 0x128(r3)
    rlwinm. r0, r0, 0, 16, 16
    bne lbl_800BBCBC
    lwz r0, 0x4(r28)
    rlwinm. r0, r0, 0, 12, 12
    bne lbl_800BBCBC
    li r4, 0x2
    bl heal_chr
lbl_800BBCBC:
    addi r27, r27, 0x1
    addi r26, r26, 0x4
    cmpwi r27, 0x3
    blt lbl_800BBC78
lbl_800BBCCC:
    lwz r0, 0x4(r28)
    rlwinm. r0, r0, 0, 12, 12
    beq lbl_800BBD44
    lwz r4, 0x27c(r29)
    lis r3, 0x51ec
    lwz r0, 0x10(r29)
    subi r5, r3, 0x7ae1
    mulli r3, r4, 0x3c
    cmpwi r0, 0x13
    mulhw r0, r5, r3
    srawi r0, r0, 5
    srwi r3, r0, 31
    add r3, r0, r3
    bne lbl_800BBD14
    lwz r0, 0x260(r29)
    cmpw r3, r0
    ble lbl_800BBD14
    stw r3, 0x260(r29)
lbl_800BBD14:
    lwz r4, 0x27c(r30)
    lis r3, 0x51ec
    subi r5, r3, 0x7ae1
    lwz r0, 0x260(r30)
    mulli r3, r4, 0x3c
    mulhw r3, r5, r3
    srawi r3, r3, 5
    srwi r4, r3, 31
    add r3, r3, r4
    cmpw r3, r0
    ble lbl_800BBD44
    stw r3, 0x260(r30)
lbl_800BBD44:
    lwz r4, 0x4(r28)
    rlwinm. r5, r4, 0, 16, 17
    beq lbl_800BC2F0
    lis r3, 0x1
    addi r0, r3, -0x8000
    cmpw r5, r0
    beq lbl_800BBD9C
    bge lbl_800BBD70
    cmpwi r5, 0x4000
    beq lbl_800BBD80
    b lbl_800BC2F0
lbl_800BBD70:
    subi r0, r3, 0x4000
    cmpw r5, r0
    beq lbl_800BBDB8
    b lbl_800BC2F0
lbl_800BBD80:
    lwz r0, 0x24(r30)
    cmpwi r0, 0x0
    bne lbl_800BC2F0
    mr r3, r30
    li r4, 0x1e0
    bl chakra_meter_add
    b lbl_800BC2F0
lbl_800BBD9C:
    lwz r0, 0x24(r29)
    cmpwi r0, 0x0
    bne lbl_800BC2F0
    mr r3, r29
    li r4, 0x1e0
    bl chakra_meter_add
    b lbl_800BC2F0
lbl_800BBDB8:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x8(r3)
    rlwinm. r0, r0, 0, 1, 1
    bne lbl_800BC024
    lwz r0, 0x24(r29)
    cmpwi r0, 0x0
    bne lbl_800BBEF4
    lwz r0, 0x28c(r29)
    cmpwi r0, 0x3c00
    bge lbl_800BBEBC
    lwz r0, 0x0(r29)
    li r31, 0x1
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_800BBE44
    lwz r3, 0x974(r29)
    lwz r3, 0x8(r3)
    cmplwi r3, 0x0
    beq lbl_800BBE44
    lwz r3, 0x0(r3)
    lwz r0, 0x150(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_800BBE24
    lwz r0, 0x128(r3)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_800BBE24
    li r31, 0x0
lbl_800BBE24:
    lwz r0, 0x138(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_800BBE34
    li r31, 0x0
lbl_800BBE34:
    bl fn_8010D864
    cmpwi r3, 0x0
    beq lbl_800BBE44
    li r31, 0x0
lbl_800BBE44:
    lis r3, 0x1001
    lwz r4, 0x128(r29)
    addi r0, r3, -0x8000
    li r26, 0x1
    and. r0, r4, r0
    beq lbl_800BBE60
    li r26, 0x0
lbl_800BBE60:
    lwz r0, 0x138(r29)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_800BBE70
    li r26, 0x0
lbl_800BBE70:
    lis r3, 0x8
    lwz r4, 0x130(r29)
    addi r0, r3, 0x2
    and. r0, r4, r0
    beq lbl_800BBE88
    li r26, 0x0
lbl_800BBE88:
    mr r3, r29
    bl fn_8010D864
    cmpwi r3, 0x0
    beq lbl_800BBE9C
    li r26, 0x0
lbl_800BBE9C:
    cmpwi r26, 0x0
    beq lbl_800BBEC4
    cmpwi r31, 0x0
    beq lbl_800BBEC4
    lwz r0, 0x4(r28)
    oris r0, r0, 0x2
    stw r0, 0x4(r28)
    b lbl_800BBEC4
lbl_800BBEBC:
    rlwinm r0, r4, 0, 15, 13
    stw r0, 0x4(r28)
lbl_800BBEC4:
    lwz r0, 0x4(r28)
    rlwinm. r0, r0, 0, 14, 14
    beq lbl_800BBEF4
    mr r3, r29
    li r4, 0x1e0
    bl chakra_meter_add
    lwz r0, 0x28c(r29)
    cmpwi r0, 0x3c00
    blt lbl_800BBEF4
    lwz r0, 0x4(r28)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x4(r28)
lbl_800BBEF4:
    lwz r0, 0x24(r30)
    cmpwi r0, 0x0
    bne lbl_800BC2F0
    lwz r0, 0x28c(r30)
    cmpwi r0, 0x3c00
    bge lbl_800BBFE4
    lwz r0, 0x0(r30)
    li r29, 0x1
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_800BBF6C
    lwz r3, 0x974(r30)
    lwz r3, 0x8(r3)
    cmplwi r3, 0x0
    beq lbl_800BBF6C
    lwz r3, 0x0(r3)
    lwz r0, 0x150(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_800BBF4C
    lwz r0, 0x128(r3)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_800BBF4C
    li r29, 0x0
lbl_800BBF4C:
    lwz r0, 0x138(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_800BBF5C
    li r29, 0x0
lbl_800BBF5C:
    bl fn_8010D864
    cmpwi r3, 0x0
    beq lbl_800BBF6C
    li r29, 0x0
lbl_800BBF6C:
    lis r3, 0x1001
    lwz r4, 0x128(r30)
    addi r0, r3, -0x8000
    li r26, 0x1
    and. r0, r4, r0
    beq lbl_800BBF88
    li r26, 0x0
lbl_800BBF88:
    lwz r0, 0x138(r30)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_800BBF98
    li r26, 0x0
lbl_800BBF98:
    lis r3, 0x8
    lwz r4, 0x130(r30)
    addi r0, r3, 0x2
    and. r0, r4, r0
    beq lbl_800BBFB0
    li r26, 0x0
lbl_800BBFB0:
    mr r3, r30
    bl fn_8010D864
    cmpwi r3, 0x0
    beq lbl_800BBFC4
    li r26, 0x0
lbl_800BBFC4:
    cmpwi r26, 0x0
    beq lbl_800BBFF0
    cmpwi r29, 0x0
    beq lbl_800BBFF0
    lwz r0, 0x4(r28)
    oris r0, r0, 0x4
    stw r0, 0x4(r28)
    b lbl_800BBFF0
lbl_800BBFE4:
    lwz r0, 0x4(r28)
    rlwinm r0, r0, 0, 14, 12
    stw r0, 0x4(r28)
lbl_800BBFF0:
    lwz r0, 0x4(r28)
    rlwinm. r0, r0, 0, 13, 13
    beq lbl_800BC2F0
    mr r3, r30
    li r4, 0x1e0
    bl chakra_meter_add
    lwz r0, 0x28c(r30)
    cmpwi r0, 0x3c00
    blt lbl_800BC2F0
    lwz r0, 0x4(r28)
    rlwinm r0, r0, 0, 14, 12
    stw r0, 0x4(r28)
    b lbl_800BC2F0
lbl_800BC024:
    lwz r0, 0x34(r29)
    cmplwi r0, 0x0
    beq lbl_800BC18C
    li r27, 0x0
    mr r31, r0
lbl_800BC038:
    lwz r29, 0xbc(r31)
    cmplwi r29, 0x0
    beq lbl_800BC17C
    lwz r0, 0x24(r29)
    cmpwi r0, 0x0
    bne lbl_800BC17C
    lwz r0, 0x28c(r29)
    cmpwi r0, 0x3c00
    bge lbl_800BC140
    lwz r0, 0x0(r29)
    li r26, 0x1
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_800BC0BC
    lwz r3, 0x974(r29)
    lwz r3, 0x8(r3)
    cmplwi r3, 0x0
    beq lbl_800BC0BC
    lwz r3, 0x0(r3)
    lwz r0, 0x150(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_800BC09C
    lwz r0, 0x128(r3)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_800BC09C
    li r26, 0x0
lbl_800BC09C:
    lwz r0, 0x138(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_800BC0AC
    li r26, 0x0
lbl_800BC0AC:
    bl fn_8010D864
    cmpwi r3, 0x0
    beq lbl_800BC0BC
    li r26, 0x0
lbl_800BC0BC:
    lis r3, 0x1001
    lwz r4, 0x128(r29)
    addi r0, r3, -0x8000
    li r25, 0x1
    and. r0, r4, r0
    beq lbl_800BC0D8
    li r25, 0x0
lbl_800BC0D8:
    lwz r0, 0x138(r29)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_800BC0E8
    li r25, 0x0
lbl_800BC0E8:
    lwz r0, 0x0(r29)
    rlwinm. r0, r0, 0, 2, 2
    bne lbl_800BC10C
    lis r3, 0x8
    lwz r4, 0x130(r29)
    addi r0, r3, 0x2
    and. r0, r4, r0
    beq lbl_800BC10C
    li r25, 0x0
lbl_800BC10C:
    mr r3, r29
    bl fn_8010D864
    cmpwi r3, 0x0
    beq lbl_800BC120
    li r25, 0x0
lbl_800BC120:
    cmpwi r25, 0x0
    beq lbl_800BC14C
    cmpwi r26, 0x0
    beq lbl_800BC14C
    lwz r0, 0x4(r28)
    oris r0, r0, 0x2
    stw r0, 0x4(r28)
    b lbl_800BC14C
lbl_800BC140:
    lwz r0, 0x4(r28)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x4(r28)
lbl_800BC14C:
    lwz r0, 0x4(r28)
    rlwinm. r0, r0, 0, 14, 14
    beq lbl_800BC17C
    mr r3, r29
    li r4, 0x1e0
    bl chakra_meter_add
    lwz r0, 0x28c(r29)
    cmpwi r0, 0x3c00
    blt lbl_800BC17C
    lwz r0, 0x4(r28)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x4(r28)
lbl_800BC17C:
    addi r27, r27, 0x1
    addi r31, r31, 0x4
    cmpwi r27, 0x3
    blt lbl_800BC038
lbl_800BC18C:
    lwz r31, 0x34(r30)
    cmplwi r31, 0x0
    beq lbl_800BC2F0
    li r30, 0x0
lbl_800BC19C:
    lwz r29, 0xbc(r31)
    cmplwi r29, 0x0
    beq lbl_800BC2E0
    lwz r0, 0x24(r29)
    cmpwi r0, 0x0
    bne lbl_800BC2E0
    lwz r0, 0x28c(r29)
    cmpwi r0, 0x3c00
    bge lbl_800BC2A4
    lwz r0, 0x0(r29)
    li r26, 0x1
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_800BC220
    lwz r3, 0x974(r29)
    lwz r3, 0x8(r3)
    cmplwi r3, 0x0
    beq lbl_800BC220
    lwz r3, 0x0(r3)
    lwz r0, 0x150(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_800BC200
    lwz r0, 0x128(r3)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_800BC200
    li r26, 0x0
lbl_800BC200:
    lwz r0, 0x138(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_800BC210
    li r26, 0x0
lbl_800BC210:
    bl fn_8010D864
    cmpwi r3, 0x0
    beq lbl_800BC220
    li r26, 0x0
lbl_800BC220:
    lis r3, 0x1001
    lwz r4, 0x128(r29)
    addi r0, r3, -0x8000
    li r25, 0x1
    and. r0, r4, r0
    beq lbl_800BC23C
    li r25, 0x0
lbl_800BC23C:
    lwz r0, 0x138(r29)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_800BC24C
    li r25, 0x0
lbl_800BC24C:
    lwz r0, 0x0(r29)
    rlwinm. r0, r0, 0, 2, 2
    bne lbl_800BC270
    lis r3, 0x8
    lwz r4, 0x130(r29)
    addi r0, r3, 0x2
    and. r0, r4, r0
    beq lbl_800BC270
    li r25, 0x0
lbl_800BC270:
    mr r3, r29
    bl fn_8010D864
    cmpwi r3, 0x0
    beq lbl_800BC284
    li r25, 0x0
lbl_800BC284:
    cmpwi r25, 0x0
    beq lbl_800BC2B0
    cmpwi r26, 0x0
    beq lbl_800BC2B0
    lwz r0, 0x4(r28)
    oris r0, r0, 0x4
    stw r0, 0x4(r28)
    b lbl_800BC2B0
lbl_800BC2A4:
    lwz r0, 0x4(r28)
    rlwinm r0, r0, 0, 14, 12
    stw r0, 0x4(r28)
lbl_800BC2B0:
    lwz r0, 0x4(r28)
    rlwinm. r0, r0, 0, 13, 13
    beq lbl_800BC2E0
    mr r3, r29
    li r4, 0x1e0
    bl chakra_meter_add
    lwz r0, 0x28c(r29)
    cmpwi r0, 0x3c00
    blt lbl_800BC2E0
    lwz r0, 0x4(r28)
    rlwinm r0, r0, 0, 14, 12
    stw r0, 0x4(r28)
lbl_800BC2E0:
    addi r30, r30, 0x1
    addi r31, r31, 0x4
    cmpwi r30, 0x3
    blt lbl_800BC19C
lbl_800BC2F0:
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800BC304() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stmw r24, 0x10(r1)
    mr r24, r3
    lis r3, lbl_80222FB0@ha
    mr r25, r4
    mr r26, r5
    lwz r6, 0x14(r24)
    lha r0, lbl_80222FB0@l(r3)
    lwz r31, 0x38(r6)
    cmpwi r0, 0x0
    lwz r29, 0x18(r24)
    lwz r30, 0x40(r31)
    bne lbl_800BC6C4
    cmpwi r26, 0x0
    beq lbl_800BC350
    lwz r28, 0x14(r29)
    b lbl_800BC354
lbl_800BC350:
    li r28, 0x0
lbl_800BC354:
    lwz r0, 0x128(r31)
    clrrwi. r0, r0, 30
    bne lbl_800BC5EC
    lhz r0, 0x3be(r30)
    andi. r0, r0, 0x1a00
    cmpwi r0, 0x1a00
    bne lbl_800BC38C
    lwz r5, 0x44(r30)
    mr r3, r30
    mr r4, r31
    lwz r5, 0x14(r5)
    bl fn_80086E8C
    clrlwi r0, r3, 30
    or r28, r28, r0
lbl_800BC38C:
    lwz r0, 0x10(r31)
    cmpwi r0, 0x15
    beq lbl_800BC59C
    lwz r3, 0x128(r31)
    rlwinm. r0, r3, 0, 16, 16
    beq lbl_800BC59C
    rlwinm. r0, r3, 0, 4, 4
    bne lbl_800BC3E0
    rlwinm. r0, r3, 0, 14, 15
    beq lbl_800BC3E0
    lwz r0, 0x4(r29)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_800BC3E0
    lha r0, 0x1a(r29)
    clrlwi. r0, r0, 31
    beq lbl_800BC3D0
    li r28, 0x20
lbl_800BC3D0:
    lwz r0, 0x4(r29)
    oris r0, r0, 0x2000
    stw r0, 0x4(r29)
    b lbl_800BC6B4
lbl_800BC3E0:
    lwz r3, 0x4(r29)
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_800BC42C
    lwz r0, 0x2f4(r31)
    cmpwi r0, 0x0
    ble lbl_800BC42C
    lwz r0, 0x0(r29)
    li r3, 0x88
    rlwinm. r0, r0, 0, 17, 17
    beq lbl_800BC40C
    li r3, 0x82
lbl_800BC40C:
    lwz r0, 0x0(r29)
    mr r28, r3
    xori r0, r0, 0x4000
    stw r0, 0x0(r29)
    lwz r0, 0x4(r29)
    oris r0, r0, 0x2000
    stw r0, 0x4(r29)
    b lbl_800BC6B4
lbl_800BC42C:
    rlwinm. r0, r3, 0, 18, 20
    beq lbl_800BC588
    lwz r0, 0x128(r30)
    extrwi r27, r3, 3, 18
    rlwinm. r0, r0, 0, 2, 2
    bne lbl_800BC4CC
    lwz r0, 0x2f8(r31)
    cmpwi r0, 0x800
    bne lbl_800BC4CC
    lbz r3, 0xb(r29)
    cmpwi r27, 0x5
    addi r0, r3, 0x1
    stb r0, 0xb(r29)
    bne lbl_800BC488
    mr r3, r29
    bl fn_8002C7D0
    clrlwi r0, r3, 24
    cmpwi r0, 0x40
    bge lbl_800BC480
    li r0, 0x1
    b lbl_800BC4A0
lbl_800BC480:
    li r0, 0x0
    b lbl_800BC4A0
lbl_800BC488:
    lbz r0, 0xb(r29)
    cmpw r27, r0
    bgt lbl_800BC49C
    li r0, 0x1
    b lbl_800BC4A0
lbl_800BC49C:
    li r0, 0x0
lbl_800BC4A0:
    cmpwi r0, 0x0
    beq lbl_800BC4CC
    li r0, 0x0
    mr r3, r31
    stb r0, 0xb(r29)
    bl fn_800BE530
    lwz r0, 0x4(r29)
    mr r28, r3
    oris r0, r0, 0x2000
    stw r0, 0x4(r29)
    b lbl_800BC6B4
lbl_800BC4CC:
    lwz r0, 0x128(r31)
    rlwinm. r0, r0, 0, 11, 11
    beq lbl_800BC59C
    lwz r0, 0x148(r31)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_800BC570
    lwz r0, 0x4(r29)
    rlwinm. r0, r0, 0, 1, 1
    bne lbl_800BC59C
    lbz r3, 0xb(r29)
    cmpwi r27, 0x5
    addi r0, r3, 0x1
    stb r0, 0xb(r29)
    lwz r0, 0x4(r29)
    oris r0, r0, 0x4000
    stw r0, 0x4(r29)
    bne lbl_800BC534
    mr r3, r29
    bl fn_8002C7D0
    clrlwi r0, r3, 24
    cmpwi r0, 0x80
    bge lbl_800BC52C
    li r0, 0x1
    b lbl_800BC54C
lbl_800BC52C:
    li r0, 0x0
    b lbl_800BC54C
lbl_800BC534:
    lbz r0, 0xb(r29)
    cmpw r27, r0
    bgt lbl_800BC548
    li r0, 0x1
    b lbl_800BC54C
lbl_800BC548:
    li r0, 0x0
lbl_800BC54C:
    cmpwi r0, 0x0
    beq lbl_800BC59C
    li r0, 0x0
    li r28, 0x30
    stb r0, 0xb(r29)
    lwz r0, 0x4(r29)
    oris r0, r0, 0x2000
    stw r0, 0x4(r29)
    b lbl_800BC6B4
lbl_800BC570:
    lwz r3, 0x4(r29)
    rlwinm. r0, r3, 0, 1, 1
    beq lbl_800BC59C
    rlwinm r0, r3, 0, 2, 0
    stw r0, 0x4(r29)
    b lbl_800BC59C
lbl_800BC588:
    lbz r0, 0xb(r29)
    cmplwi r0, 0x0
    beq lbl_800BC59C
    li r0, 0x0
    stb r0, 0xb(r29)
lbl_800BC59C:
    lwz r0, 0x128(r30)
    clrrwi. r0, r0, 31
    beq lbl_800BC5EC
    lwz r0, 0x138(r30)
    rlwinm. r0, r0, 0, 14, 14
    beq lbl_800BC5EC
    lwz r0, 0x238(r30)
    lwz r3, 0x2b0(r30)
    slwi r0, r0, 1
    cmpw r3, r0
    bgt lbl_800BC5EC
    lwz r0, 0x2b4(r30)
    cmpwi r0, 0x0
    bgt lbl_800BC5EC
    lwz r0, 0x124(r31)
    clrlwi. r0, r0, 31
    beq lbl_800BC5E8
    ori r28, r28, 0x80
    b lbl_800BC5EC
lbl_800BC5E8:
    ori r28, r28, 0x82
lbl_800BC5EC:
    mr r3, r24
    mr r4, r25
    mr r5, r26
    bl training_mode_logic
    lwz r3, 0x4(r29)
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_800BC670
    lwz r0, 0x128(r31)
    rlwinm. r0, r0, 0, 16, 16
    bne lbl_800BC660
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_800BC634
    lwz r3, 0x140(r31)
    rlwinm. r0, r3, 0, 2, 2
    bne lbl_800BC684
    oris r0, r3, 0x2000
    stw r0, 0x140(r31)
    b lbl_800BC684
lbl_800BC634:
    lwz r3, 0x140(r31)
    rlwinm. r0, r3, 0, 2, 2
    beq lbl_800BC648
    rlwinm r0, r3, 0, 3, 1
    stw r0, 0x140(r31)
lbl_800BC648:
    lwz r3, 0x140(r31)
    rlwinm. r0, r3, 0, 3, 3
    bne lbl_800BC684
    oris r0, r3, 0x1000
    stw r0, 0x140(r31)
    b lbl_800BC684
lbl_800BC660:
    lwz r0, 0x140(r31)
    rlwinm r0, r0, 0, 4, 1
    stw r0, 0x140(r31)
    b lbl_800BC684
lbl_800BC670:
    lwz r3, 0x140(r31)
    rlwinm. r0, r3, 0, 2, 3
    beq lbl_800BC684
    rlwinm r0, r3, 0, 4, 1
    stw r0, 0x140(r31)
lbl_800BC684:
    lwz r3, 0x4(r29)
    ori r28, r28, 0x400
    clrlwi. r0, r3, 31
    beq lbl_800BC6A0
    li r0, -0x481
    and r28, r28, r0
    b lbl_800BC6B4
lbl_800BC6A0:
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_800BC6B4
    rlwinm. r0, r28, 0, 22, 22
    bne lbl_800BC6B4
    rlwinm r28, r28, 0, 25, 23
lbl_800BC6B4:
    stw r28, 0x14(r29)
    lha r3, 0x1a(r29)
    addi r0, r3, 0x1
    sth r0, 0x1a(r29)
lbl_800BC6C4:
    lmw r24, 0x10(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800BC6D8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r4
    stw r28, 0x10(r1)
    mr r28, r3
    lwz r3, 0x14(r3)
    lwz r30, 0x18(r28)
    lwz r31, 0x38(r3)
    cmplwi r31, 0x0
    bne lbl_800BC71C
    li r0, 0x0
    stw r0, 0x8(r29)
    b lbl_800BC888
lbl_800BC71C:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    beq lbl_800BC738
    li r0, 0x0
    stw r0, 0x8(r29)
    b lbl_800BC888
lbl_800BC738:
    lis r3, 0x8002   /* máscara 0x80018000 (dtk la tomó por fn_80017FCC+0x34) */
    lwz r4, 0x130(r31)
    addi r0, r3, -0x8000
    and. r0, r4, r0
    beq lbl_800BC7B0
    mr r3, r31
    bl fn_800C4474
    lha r0, 0x8(r30)
    cmpwi r0, 0x5
    beq lbl_800BC794
    bge lbl_800BC888
    cmpwi r0, 0x0
    beq lbl_800BC770
    b lbl_800BC888
lbl_800BC770:
    li r3, 0x0
    sth r3, 0x1a(r30)
    lwz r0, 0x0(r30)
    rlwinm r0, r0, 0, 25, 23
    stw r0, 0x0(r30)
    sth r3, 0x8(r30)
    stw r3, 0x14(r30)
    stw r3, 0x8(r29)
    b lbl_800BC888
lbl_800BC794:
    lwz r3, 0x14(r28)
    lwz r0, 0x238(r3)
    cmplwi r0, 0x0
    bne lbl_800BC888
    li r0, 0x0
    sth r0, 0x8(r30)
    b lbl_800BC888
lbl_800BC7B0:
    mr r3, r31
    bl fn_800C4474
    lha r0, 0x8(r30)
    cmpwi r0, 0x2
    beq lbl_800BC874
    bge lbl_800BC7D4
    cmpwi r0, 0x0
    beq lbl_800BC7E0
    b lbl_800BC874
lbl_800BC7D4:
    cmpwi r0, 0x5
    beq lbl_800BC83C
    b lbl_800BC874
lbl_800BC7E0:
    li r0, 0x5
    sth r0, 0x8(r30)
    lwz r0, 0x128(r31)
    rlwinm. r0, r0, 0, 14, 16
    beq lbl_800BC800
    li r0, 0x0
    sth r0, 0x20(r30)
    b lbl_800BC808
lbl_800BC800:
    li r0, 0x3
    sth r0, 0x20(r30)
lbl_800BC808:
    lwz r4, 0x0(r30)
    lis r3, 0xffe0
    subi r0, r3, 0x103
    ori r3, r4, 0x10
    stw r3, 0x0(r30)
    lwz r3, 0x0(r30)
    rlwinm r3, r3, 0, 29, 27
    stw r3, 0x0(r30)
    lwz r3, 0x0(r30)
    and r0, r3, r0
    stw r0, 0x0(r30)
    lha r0, 0x20(r30)
    stw r0, 0x8(r29)
lbl_800BC83C:
    lwz r3, 0x14(r28)
    lwz r0, 0x238(r3)
    cmplwi r0, 0x0
    bne lbl_800BC854
    li r0, 0x0
    sth r0, 0x8(r30)
lbl_800BC854:
    lwz r0, 0x128(r31)
    rlwinm. r0, r0, 0, 14, 16
    beq lbl_800BC874
    lwz r3, 0x0(r30)
    li r0, 0x0
    ori r3, r3, 0x10
    stw r3, 0x0(r30)
    sth r0, 0x8(r30)
lbl_800BC874:
    li r0, 0x0
    stw r0, 0x14(r30)
    lha r3, 0x1a(r30)
    addi r0, r3, 0x1
    sth r0, 0x1a(r30)
lbl_800BC888:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800BC8A8() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stmw r21, 0x14(r1)
    mr r30, r3
    li r0, 0x0
    lwz r3, 0x14(r3)
    mr r22, r4
    lwz r26, 0x18(r30)
    li r27, 0x0
    lwz r29, 0x38(r3)
    li r24, 0x0
    li r23, 0x0
    lwz r28, 0x40(r29)
    stw r0, 0x8(r1)
    lwz r3, 0x974(r28)
    cmplwi r3, 0x0
    beq lbl_800BC908
    lwz r3, 0x8(r3)
    cmplwi r3, 0x0
    beq lbl_800BC908
    lwz r27, 0x0(r3)
lbl_800BC908:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    bne lbl_800BE514
    lwz r0, 0x868(r29)
    cmpwi r0, 0x0
    bne lbl_800BE514
    mr r3, r30
    mr r4, r22
    li r5, 0x0
    bl training_mode_logic
    lis r3, 0x8002   /* máscara 0x80018000 (dtk la tomó por fn_80017FCC+0x34) */
    lwz r4, 0x130(r29)
    addi r0, r3, -0x8000
    and. r0, r4, r0
    beq lbl_800BC980
    li r0, 0x0
    sth r0, 0x1a(r26)
    lwz r0, 0x0(r26)
    rlwinm r0, r0, 0, 25, 23
    stw r0, 0x0(r26)
    lwz r3, 0x0(r26)
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_800BC970
    ori r0, r3, 0x10
    stw r0, 0x0(r26)
lbl_800BC970:
    li r0, 0x0
    sth r0, 0x8(r26)
    stw r0, 0x14(r26)
    b lbl_800BE514
lbl_800BC980:
    lwz r0, 0x14c(r29)
    rlwinm. r0, r0, 0, 4, 4
    beq lbl_800BC994
    li r0, 0x0
    sth r0, 0x20(r26)
lbl_800BC994:
    mr r3, r29
    addi r5, r1, 0x8
    li r4, 0x0
    bl fn_8010CA24
    fmr f31, f1
    lfs f0, lbl_802798B0(r2)
    fcmpo cr0, f31, f0
    bge lbl_800BC9BC
    lfs f1, lbl_802798B4(r2)
    bl fn_8010CD0C
lbl_800BC9BC:
    lwz r0, 0x8(r1)
    cmplwi r0, 0x0
    beq lbl_800BC9E4
    lfs f1, lbl_802798B8(r2)
    bl fn_800BBA48
    cmpwi r3, 0x0
    beq lbl_800BC9E0
    li r23, 0x1
    b lbl_800BC9E4
lbl_800BC9E0:
    li r23, 0x0
lbl_800BC9E4:
    mr r3, r29
    bl fn_800C4334
    lha r0, 0x8(r26)
    li r25, 0x0
    cmplwi r0, 0x9
    bgt lbl_800BE4A0
    lis r3, jumptable_8020F820@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020F820@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x14(r3)
    cmpwi r3, 0x1
    bne lbl_800BCA30
    li r21, 0xf
    b lbl_800BCA38
lbl_800BCA30:
    lwz r0, 0x980(r29)
    srawi r21, r0, 4
lbl_800BCA38:
    cmpwi r3, 0x1
    bne lbl_800BCA48
    li r30, 0xf
    b lbl_800BCA50
lbl_800BCA48:
    lwz r0, 0x980(r29)
    srawi r30, r0, 4
lbl_800BCA50:
    cmpwi r3, 0x1
    bne lbl_800BCA60
    li r31, 0xf
    b lbl_800BCA68
lbl_800BCA60:
    lwz r0, 0x980(r29)
    srawi r31, r0, 4
lbl_800BCA68:
    mr r3, r26
    bl fn_8002C7D0
    lwz r9, 0x38(r26)
    slwi r4, r30, 2
    slwi r6, r31, 2
    clrlwi r8, r3, 24
    add r5, r9, r4
    lhzx r7, r9, r6
    lhz r6, 0x2(r5)
    slwi r0, r21, 2
    lhzx r5, r9, r0
    lis r4, 0xffe0
    subf r6, r7, r6
    li r3, -0x1
    addi r6, r6, 0x1
    subi r4, r4, 0x103
    mullw r6, r8, r6
    li r0, 0x1
    srawi r6, r6, 8
    addze r6, r6
    add r5, r5, r6
    sth r5, 0x1c(r26)
    lwz r5, 0x60(r26)
    clrrwi r5, r5, 1
    stw r5, 0x60(r26)
    lha r5, 0x1c(r26)
    srawi r5, r5, 1
    sth r5, 0x1e(r26)
    lwz r5, 0x0(r26)
    and r4, r5, r4
    stw r4, 0x0(r26)
    lwz r4, 0x0(r26)
    ori r4, r4, 0x1
    stw r4, 0x0(r26)
    sth r3, 0x20(r26)
    sth r0, 0x8(r26)
    lwz r0, 0x14c(r29)
    lwz r30, 0x128(r29)
    rlwinm. r0, r0, 0, 4, 4
    beq lbl_800BCB28
    li r0, 0x1e
    sth r0, 0x20(r26)
    lha r0, 0x20(r26)
    lha r3, 0x22(r26)
    slwi r0, r0, 2
    add r0, r3, r0
    stw r0, 0x8(r22)
    b lbl_800BD9E8
lbl_800BCB28:
    clrrwi. r0, r30, 30
    bne lbl_800BE4A0
    rlwinm. r0, r30, 0, 3, 3
    beq lbl_800BCC48
    lwz r0, 0x128(r28)
    clrrwi. r0, r0, 31
    beq lbl_800BCC0C
    lwz r0, 0x14c(r28)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_800BCC0C
    lwz r0, 0x138(r28)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_800BCC0C
    lwz r0, 0x238(r28)
    lwz r3, 0x2b0(r28)
    mulli r0, r0, 0x5
    cmpw r3, r0
    bgt lbl_800BCC0C
    cmpwi r3, 0x0
    blt lbl_800BCC0C
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r21, r3, 24
    mr r3, r26
    mr r5, r29
    li r4, 0x1
    bl fn_800BE578
    cmpw r3, r21
    blt lbl_800BCC0C
    lwz r0, 0x1c(r28)
    cmpwi r0, 0xe
    bne lbl_800BD584
    cmplwi r27, 0x0
    beq lbl_800BD584
    lwz r0, 0x128(r27)
    clrrwi. r0, r0, 31
    beq lbl_800BCC48
    lwz r0, 0x138(r27)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_800BCC48
    lwz r0, 0x238(r27)
    lwz r3, 0x2b0(r27)
    mulli r0, r0, 0x5
    cmpw r3, r0
    bgt lbl_800BCC48
    cmpwi r3, 0x0
    blt lbl_800BCC48
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r21, r3, 24
    mr r3, r26
    mr r5, r29
    li r4, 0x1
    bl fn_800BE578
    cmpw r3, r21
    bge lbl_800BD584
    b lbl_800BCC48
lbl_800BCC0C:
    lwz r0, 0x87c(r28)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_800BCC48
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r21, r3, 24
    mr r3, r26
    mr r5, r29
    li r4, 0x1
    bl fn_800BE578
    cmpw r3, r21
    bge lbl_800BD584
    lwz r0, 0x980(r29)
    cmpwi r0, 0xa0
    bge lbl_800BD584
lbl_800BCC48:
    rlwinm. r0, r30, 0, 16, 16
    beq lbl_800BCE28
    li r0, 0x0
    li r31, 0x0
    stb r0, 0xa(r26)
    lwz r0, 0x0(r26)
    rlwinm r0, r0, 0, 26, 24
    stw r0, 0x0(r26)
    lwz r0, 0x128(r28)
    rlwinm. r0, r0, 0, 2, 2
    bne lbl_800BCCC0
    lwz r0, 0x2f8(r29)
    cmpwi r0, 0x0
    ble lbl_800BCCC0
    lwz r0, 0x0(r26)
    rlwinm. r0, r0, 0, 24, 24
    bne lbl_800BCC94
    li r31, 0x1
    b lbl_800BCD28
lbl_800BCC94:
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r21, r3, 24
    mr r3, r26
    mr r5, r29
    li r4, 0x80
    bl fn_800BE578
    cmpw r3, r21
    blt lbl_800BCD28
    li r31, 0x1
    b lbl_800BCD28
lbl_800BCCC0:
    lwz r0, 0x1c(r28)
    cmpwi r0, 0xe
    bne lbl_800BCD28
    cmplwi r27, 0x0
    beq lbl_800BCD28
    lwz r0, 0x128(r27)
    rlwinm. r0, r0, 0, 2, 2
    bne lbl_800BCD28
    lwz r0, 0x2f8(r29)
    cmpwi r0, 0x0
    ble lbl_800BCD28
    lwz r0, 0x0(r26)
    rlwinm. r0, r0, 0, 24, 24
    bne lbl_800BCD00
    li r31, 0x1
    b lbl_800BCD28
lbl_800BCD00:
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r21, r3, 24
    mr r3, r26
    mr r5, r29
    li r4, 0x80
    bl fn_800BE578
    cmpw r3, r21
    blt lbl_800BCD28
    li r31, 0x1
lbl_800BCD28:
    rlwinm. r0, r30, 0, 11, 11
    beq lbl_800BCD68
    lwz r0, 0x148(r29)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_800BCD68
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r21, r3, 24
    mr r3, r26
    mr r5, r29
    li r4, 0x80
    bl fn_800BE578
    cmpw r3, r21
    blt lbl_800BCD68
    li r25, 0x30
    b lbl_800BE4A0
lbl_800BCD68:
    cmpwi r31, 0x0
    beq lbl_800BCDC0
    lwz r3, 0x0(r26)
    rlwinm. r0, r3, 0, 16, 16
    bne lbl_800BCDC0
    ori r0, r3, 0x80
    stw r0, 0x0(r26)
    lwz r3, 0x0(r26)
    addis r0, r3, 0x1
    stw r0, 0x0(r26)
    lwz r4, 0x0(r26)
    rlwinm r3, r4, 0, 13, 15
    subis r0, r3, 0x7
    cmplwi r0, 0x0
    bne lbl_800BCDB0
    rlwinm r0, r4, 0, 16, 12
    stw r0, 0x0(r26)
    b lbl_800BCDC0
lbl_800BCDB0:
    mr r3, r29
    bl fn_800BE530
    mr r25, r3
    b lbl_800BE4A0
lbl_800BCDC0:
    lwz r0, 0x0(r26)
    ori r0, r0, 0x8000
    stw r0, 0x0(r26)
    lwz r0, 0x128(r28)
    clrrwi. r0, r0, 31
    beq lbl_800BCE1C
    lwz r3, 0x138(r28)
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_800BCE1C
    rlwinm. r0, r3, 0, 17, 17
    bne lbl_800BCE10
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r21, r3, 24
    mr r3, r26
    mr r5, r29
    li r4, 0x2
    bl fn_800BE578
    cmpw r3, r21
    ble lbl_800BD4D4
lbl_800BCE10:
    li r0, 0x1a
    sth r0, 0x20(r26)
    b lbl_800BD9E8
lbl_800BCE1C:
    li r0, 0x0
    sth r0, 0x20(r26)
    b lbl_800BD9E8
lbl_800BCE28:
    lwz r3, 0x0(r26)
    rlwinm. r0, r3, 0, 16, 16
    beq lbl_800BCE3C
    rlwinm r0, r3, 0, 17, 15
    stw r0, 0x0(r26)
lbl_800BCE3C:
    rlwinm. r0, r30, 0, 20, 20
    beq lbl_800BCF80
    lwz r0, 0x12c(r29)
    rlwinm. r0, r0, 0, 13, 13
    beq lbl_800BCF80
    lwz r0, 0x128(r28)
    clrrwi. r0, r0, 31
    beq lbl_800BCEA4
    lwz r0, 0x14c(r28)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_800BCEA4
    lwz r0, 0x2b4(r28)
    cmpwi r0, 0x0
    bgt lbl_800BCEA4
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r21, r3, 24
    mr r3, r26
    mr r5, r29
    li r4, 0x2
    bl fn_800BE578
    cmpw r3, r21
    blt lbl_800BCEA4
    lwz r0, 0x138(r28)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_800BD584
lbl_800BCEA4:
    lwz r0, 0x124(r29)
    li r3, 0x82
    clrlwi. r0, r0, 31
    beq lbl_800BCEB8
    li r3, 0x80
lbl_800BCEB8:
    lwz r0, 0x87c(r28)
    mr r25, r3
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_800BCEEC
    lwz r0, 0x148(r28)
    rlwinm. r0, r0, 0, 6, 6
    bne lbl_800BE4A0
    lwz r0, 0x128(r28)
    clrrwi. r0, r0, 31
    beq lbl_800BE4A0
    lwz r0, 0x2b4(r28)
    cmpwi r0, 0x0
    ble lbl_800BE4A0
lbl_800BCEEC:
    lfs f1, 0x1c8(r29)
    lfd f0, lbl_802798C0(r2)
    fcmpo cr0, f1, f0
    bge lbl_800BE4A0
    lfd f0, lbl_802798C8(r2)
    fcmpo cr0, f1, f0
    ble lbl_800BE4A0
    lfs f1, 0x1c4(r29)
    lfd f0, lbl_802798D0(r2)
    fcmpo cr0, f1, f0
    bge lbl_800BE4A0
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r21, r3, 24
    mr r3, r26
    mr r5, r29
    li r4, 0x100
    bl fn_800BE578
    cmpw r3, r21
    blt lbl_800BE4A0
    li r5, 0x0
    li r3, 0x1c
    sth r5, 0x22(r26)
    li r0, -0x10b
    sth r3, 0x20(r26)
    lha r3, 0x20(r26)
    lha r4, 0x22(r26)
    slwi r3, r3, 2
    add r3, r4, r3
    stw r3, 0x8(r22)
    lwz r3, 0x0(r26)
    and r0, r3, r0
    stw r0, 0x0(r26)
    lwz r0, 0x0(r26)
    ori r0, r0, 0x10
    stw r0, 0x0(r26)
    b lbl_800BE3EC
lbl_800BCF80:
    lwz r0, 0x12c(r29)
    rlwinm. r0, r0, 0, 6, 6
    beq lbl_800BCF98
    lbz r3, 0xa(r26)
    addi r0, r3, 0x1
    stb r0, 0xa(r26)
lbl_800BCF98:
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    lwz r0, 0x28(r3)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_800BCFF8
    lwz r0, 0x28c(r28)
    cmpwi r0, 0x3c00
    bne lbl_800BCFF8
    lwz r0, 0x138(r28)
    li r24, 0x1
    rlwinm. r0, r0, 0, 17, 17
    bne lbl_800BCFEC
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r21, r3, 24
    mr r3, r26
    mr r5, r29
    li r4, 0x2
    bl fn_800BE578
    cmpw r3, r21
    ble lbl_800BD4D4
lbl_800BCFEC:
    li r0, 0x1a
    sth r0, 0x20(r26)
    b lbl_800BD9E8
lbl_800BCFF8:
    cmpwi r23, 0x0
    lwz r30, 0x128(r28)
    beq lbl_800BD068
    lwz r0, 0x980(r29)
    cmpwi r0, 0xff
    beq lbl_800BD05C
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r21, r3, 24
    mr r3, r26
    mr r5, r29
    li r4, 0x2
    bl fn_800BE578
    cmpw r3, r21
    bgt lbl_800BD05C
    lfs f0, lbl_802798D8(r2)
    fcmpo cr0, f31, f0
    cror eq, lt, eq
    bne lbl_800BD068
    lwz r0, 0x1c(r28)
    cmpwi r0, 0x19
    beq lbl_800BD068
    cmpwi r0, 0x21
    bne lbl_800BD4D4
    b lbl_800BD068
lbl_800BD05C:
    li r0, 0x19
    sth r0, 0x20(r26)
    b lbl_800BD9E8
lbl_800BD068:
    lwz r3, 0x1bc(r29)
    srawi r0, r3, 31
    xor r3, r0, r3
    subf r3, r0, r3
    cmpwi r3, 0x6000
    ble lbl_800BD08C
    li r0, 0x1
    sth r0, 0x20(r26)
    b lbl_800BD9E8
lbl_800BD08C:
    cmpwi r3, 0x2000
    ble lbl_800BD0A0
    li r0, 0x2
    sth r0, 0x20(r26)
    b lbl_800BD9E8
lbl_800BD0A0:
    lha r3, 0x1c(r26)
    cmpwi r3, 0x0
    beq lbl_800BD0BC
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0x1c(r26)
    bgt lbl_800BD0C8
lbl_800BD0BC:
    li r0, 0x3
    sth r0, 0x20(r26)
    b lbl_800BD9E8
lbl_800BD0C8:
    clrrwi. r31, r30, 31
    beq lbl_800BD0DC
    lwz r3, 0x138(r28)
    rlwinm. r0, r3, 0, 30, 30
    bne lbl_800BD354
lbl_800BD0DC:
    cmpwi r31, 0x0
    beq lbl_800BD0EC
    rlwinm. r0, r30, 0, 28, 28
    bne lbl_800BD2D0
lbl_800BD0EC:
    lwz r0, 0x1c(r28)
    cmpwi r0, 0xe
    beq lbl_800BD1D8
    cmpwi r31, 0x0
    beq lbl_800BD10C
    lwz r0, 0x14c(r28)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_800BD1CC
lbl_800BD10C:
    cmpwi r31, 0x0
    beq lbl_800BD38C
    lwz r3, 0x138(r28)
    rlwinm. r0, r3, 0, 29, 29
    bne lbl_800BD38C
    rlwinm. r0, r3, 0, 16, 16
    bne lbl_800BD38C
    rlwinm. r0, r3, 0, 6, 6
    bne lbl_800BD140
    lfs f1, 0x1c4(r29)
    lfd f0, lbl_802798E0(r2)
    fcmpo cr0, f1, f0
    bge lbl_800BD38C
lbl_800BD140:
    rlwinm. r0, r3, 0, 30, 30
    bne lbl_800BD1C0
    lwz r0, 0x2b4(r28)
    cmpwi r0, 0x0
    bgt lbl_800BD1C0
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r21, r3, 24
    mr r3, r26
    mr r5, r29
    li r4, 0x1
    bl fn_800BE578
    cmpw r3, r21
    blt lbl_800BD4D4
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r21, r3, 24
    mr r3, r26
    mr r5, r29
    li r4, 0x2
    bl fn_800BE578
    cmpw r3, r21
    blt lbl_800BD1B4
    lwz r0, 0x12c(r28)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_800BD584
    lwz r0, 0x128(r28)
    rlwinm. r0, r0, 0, 12, 12
    bne lbl_800BD584
lbl_800BD1B4:
    li r0, 0x4
    sth r0, 0x20(r26)
    b lbl_800BD9E8
lbl_800BD1C0:
    li r0, 0x5
    sth r0, 0x20(r26)
    b lbl_800BD9E8
lbl_800BD1CC:
    li r0, 0x4
    sth r0, 0x20(r26)
    b lbl_800BD9E8
lbl_800BD1D8:
    cmplwi r27, 0x0
    beq lbl_800BD38C
    cmpwi r31, 0x0
    beq lbl_800BD38C
    lwz r3, 0x138(r28)
    rlwinm. r0, r3, 0, 29, 29
    bne lbl_800BD38C
    lwz r0, 0x2bc(r28)
    cmpwi r0, 0x0
    bgt lbl_800BD38C
    lwz r0, 0x128(r27)
    clrrwi. r0, r0, 31
    beq lbl_800BD38C
    lwz r4, 0x138(r27)
    rlwinm. r0, r4, 0, 29, 29
    bne lbl_800BD38C
    lwz r0, 0x2bc(r27)
    cmpwi r0, 0x0
    bgt lbl_800BD38C
    rlwinm. r0, r3, 0, 16, 16
    bne lbl_800BD38C
    rlwinm. r0, r4, 0, 6, 6
    bne lbl_800BD244
    lfs f1, 0x1c4(r29)
    lfd f0, lbl_802798E0(r2)
    fcmpo cr0, f1, f0
    bge lbl_800BD38C
lbl_800BD244:
    rlwinm. r0, r3, 0, 30, 30
    bne lbl_800BD2C4
    lwz r0, 0x2b4(r28)
    cmpwi r0, 0x0
    bgt lbl_800BD2C4
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r21, r3, 24
    mr r3, r26
    mr r5, r29
    li r4, 0x1
    bl fn_800BE578
    cmpw r3, r21
    blt lbl_800BD4D4
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r21, r3, 24
    mr r3, r26
    mr r5, r29
    li r4, 0x2
    bl fn_800BE578
    cmpw r3, r21
    blt lbl_800BD2B8
    lwz r0, 0x12c(r28)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_800BD584
    lwz r0, 0x128(r28)
    rlwinm. r0, r0, 0, 12, 12
    bne lbl_800BD584
lbl_800BD2B8:
    li r0, 0x4
    sth r0, 0x20(r26)
    b lbl_800BD9E8
lbl_800BD2C4:
    li r0, 0x5
    sth r0, 0x20(r26)
    b lbl_800BD9E8
lbl_800BD2D0:
    cmpwi r31, 0x0
    bne lbl_800BD2EC
    cmpwi r0, 0x0
    beq lbl_800BD2EC
    li r0, 0x6
    sth r0, 0x20(r26)
    b lbl_800BD9E8
lbl_800BD2EC:
    cmpwi r31, 0x0
    beq lbl_800BD38C
    cmpwi r0, 0x0
    beq lbl_800BD38C
    lwz r0, 0x980(r29)
    cmpwi r0, 0xff
    beq lbl_800BD33C
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r21, r3, 24
    mr r3, r26
    mr r5, r29
    li r4, 0x2
    bl fn_800BE578
    cmpw r3, r21
    bgt lbl_800BD33C
    lwz r0, 0x12c(r28)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_800BD4D4
    b lbl_800BD38C
lbl_800BD33C:
    lwz r0, 0x12c(r28)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_800BD38C
    li r0, 0x6
    sth r0, 0x20(r26)
    b lbl_800BD9E8
lbl_800BD354:
    rlwinm. r0, r3, 0, 17, 17
    bne lbl_800BD380
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r27, r3, 24
    mr r3, r26
    mr r5, r29
    li r4, 0x2
    bl fn_800BE578
    cmpw r3, r27
    ble lbl_800BD4D4
lbl_800BD380:
    li r0, 0x1a
    sth r0, 0x20(r26)
    b lbl_800BD9E8
lbl_800BD38C:
    cmpwi r31, 0x0
    beq lbl_800BD3C4
    lwz r0, 0x138(r28)
    rlwinm r0, r0, 0, 29, 29
    cmplwi r0, 0x4
    bne lbl_800BD3C4
    lwz r0, 0x8(r1)
    cmplwi r0, 0x0
    beq lbl_800BD3C4
    cmpwi r23, 0x0
    beq lbl_800BD3C4
    li r0, 0x19
    sth r0, 0x20(r26)
    b lbl_800BD9C4
lbl_800BD3C4:
    lwz r3, 0x1c(r28)
    cmpwi r3, 0x11
    bne lbl_800BD3F4
    cmpwi r31, 0x0
    beq lbl_800BD3F4
    lwz r0, 0x138(r28)
    rlwinm r0, r0, 0, 29, 29
    cmplwi r0, 0x4
    bne lbl_800BD3F4
    li r0, 0x19
    sth r0, 0x20(r26)
    b lbl_800BD9C4
lbl_800BD3F4:
    cmpwi r3, 0xe
    bne lbl_800BD440
    cmplwi r27, 0x0
    beq lbl_800BD440
    lwz r0, 0x128(r27)
    clrrwi. r0, r0, 31
    beq lbl_800BD440
    lwz r0, 0x138(r27)
    rlwinm r0, r0, 0, 29, 29
    cmplwi r0, 0x4
    bne lbl_800BD440
    lwz r0, 0x8(r1)
    cmplwi r0, 0x0
    beq lbl_800BD440
    cmpwi r23, 0x0
    beq lbl_800BD440
    li r0, 0x19
    sth r0, 0x20(r26)
    b lbl_800BD9C4
lbl_800BD440:
    lis r3, lbl_8020F5C8@ha
    li r0, 0xb
    addi r3, r3, lbl_8020F5C8@l
    li r5, 0x6
    addi r3, r3, 0x30
    mtctr r0
lbl_800BD458:
    lwz r0, 0x0(r3)
    cmpwi r0, 0x0
    beq lbl_800BD488
    and r4, r0, r30
    cmpw r0, r4
    bne lbl_800BD488
    bne lbl_800BD488
    lwz r0, 0x4(r3)
    and. r0, r30, r0
    bne lbl_800BD488
    sth r5, 0x20(r26)
    b lbl_800BD9C4
lbl_800BD488:
    lwzu r0, 0x8(r3)
    addi r5, r5, 0x1
    cmpwi r0, 0x0
    beq lbl_800BD4BC
    and r4, r0, r30
    cmpw r0, r4
    bne lbl_800BD4BC
    bne lbl_800BD4BC
    lwz r0, 0x4(r3)
    and. r0, r30, r0
    bne lbl_800BD4BC
    sth r5, 0x20(r26)
    b lbl_800BD9C4
lbl_800BD4BC:
    addi r3, r3, 0x8
    addi r5, r5, 0x1
    bdnz lbl_800BD458
    li r0, -0x1
    sth r0, 0x20(r26)
    b lbl_800BE4A0
lbl_800BD4D4:
    li r0, 0x2
    sth r0, 0x8(r26)
    lwz r0, 0x87c(r28)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_800BD50C
    cmpwi r23, 0x0
    bne lbl_800BD4FC
    li r0, 0x0
    sth r0, 0x8(r26)
    b lbl_800BE4A0
lbl_800BD4FC:
    lwz r0, 0x0(r26)
    clrrwi r0, r0, 1
    stw r0, 0x0(r26)
    b lbl_800BE4A0
lbl_800BD50C:
    cmpwi r23, 0x0
    beq lbl_800BD534
    lfs f0, lbl_802798D8(r2)
    fcmpo cr0, f31, f0
    cror eq, lt, eq
    bne lbl_800BD534
    lwz r0, 0x0(r26)
    clrrwi r0, r0, 1
    stw r0, 0x0(r26)
    b lbl_800BE4A0
lbl_800BD534:
    lwz r0, 0x128(r28)
    rlwinm. r0, r0, 0, 16, 16
    bne lbl_800BD54C
    lwz r0, 0x2ac(r28)
    cmpwi r0, 0x0
    bne lbl_800BD558
lbl_800BD54C:
    li r0, 0x0
    sth r0, 0x8(r26)
    b lbl_800BE4A0
lbl_800BD558:
    lwz r0, 0x12c(r29)
    rlwinm. r0, r0, 0, 13, 13
    beq lbl_800BD574
    lwz r0, 0x0(r26)
    clrrwi r0, r0, 1
    stw r0, 0x0(r26)
    b lbl_800BE4A0
lbl_800BD574:
    lwz r0, 0x0(r26)
    clrrwi r0, r0, 1
    stw r0, 0x0(r26)
    b lbl_800BE4A0
lbl_800BD584:
    li r3, 0x3
    li r0, 0x0
    sth r3, 0x8(r26)
    lwz r3, 0x0(r26)
    rlwinm r3, r3, 0, 22, 20
    stw r3, 0x0(r26)
    sth r0, 0x1c(r26)
    lwz r3, 0x12c(r29)
    rlwinm. r0, r3, 0, 6, 6
    beq lbl_800BD5E8
    lwz r0, 0x980(r29)
    cmpwi r0, 0xff
    bne lbl_800BD5D0
    lwz r0, 0x87c(r28)
    rlwinm. r0, r0, 0, 30, 30
    bne lbl_800BD670
    li r0, 0x0
    sth r0, 0x1c(r26)
    b lbl_800BD670
lbl_800BD5D0:
    lbz r3, 0xa(r26)
    li r0, 0x0
    addi r3, r3, 0x1
    stb r3, 0xa(r26)
    sth r0, 0x1c(r26)
    b lbl_800BD670
lbl_800BD5E8:
    rlwinm. r0, r3, 0, 1, 1
    beq lbl_800BD60C
    lwz r0, 0x124(r29)
    clrlwi. r0, r0, 31
    beq lbl_800BD604
    ori r25, r25, 0x80
    b lbl_800BD670
lbl_800BD604:
    ori r25, r25, 0x80
    b lbl_800BD670
lbl_800BD60C:
    lwz r3, 0x128(r28)
    rlwinm. r0, r3, 0, 3, 3
    beq lbl_800BD62C
    clrrwi. r0, r3, 31
    beq lbl_800BD62C
    lwz r0, 0x130(r28)
    rlwinm. r0, r0, 0, 17, 17
    bne lbl_800BD64C
lbl_800BD62C:
    clrrwi. r0, r3, 31
    beq lbl_800BD658
    lwz r0, 0x130(r28)
    rlwinm. r0, r0, 0, 17, 17
    beq lbl_800BD658
    lwz r0, 0x1c(r28)
    cmpwi r0, 0x1e
    bne lbl_800BD658
lbl_800BD64C:
    li r0, 0x11
    sth r0, 0x20(r26)
    b lbl_800BD9C4
lbl_800BD658:
    lwz r0, 0x124(r29)
    clrlwi. r0, r0, 31
    beq lbl_800BD66C
    ori r25, r25, 0x80
    b lbl_800BD670
lbl_800BD66C:
    ori r25, r25, 0x80
lbl_800BD670:
    lwz r0, 0x14c(r28)
    rlwinm. r3, r0, 0, 23, 23
    beq lbl_800BD690
    rlwinm. r3, r0, 0, 22, 22
    beq lbl_800BD690
    li r0, 0x0
    sth r0, 0x8(r26)
    b lbl_800BE4A0
lbl_800BD690:
    lwz r4, 0x1c(r28)
    cmpwi r4, 0x1b
    bne lbl_800BD6CC
    lwz r3, 0x12c(r29)
    rlwinm. r3, r3, 0, 19, 19
    beq lbl_800BD6CC
    lwz r3, 0x12c(r28)
    rlwinm. r3, r3, 0, 15, 15
    beq lbl_800BD6CC
    lwz r3, 0x138(r28)
    rlwinm. r3, r3, 0, 18, 18
    beq lbl_800BD6CC
    li r0, 0x0
    sth r0, 0x8(r26)
    b lbl_800BE4A0
lbl_800BD6CC:
    cmpwi r4, 0x1d
    bne lbl_800BD718
    lwz r3, 0x12c(r28)
    rlwinm. r3, r3, 0, 13, 13
    beq lbl_800BD718
    lwz r3, 0x128(r28)
    clrrwi. r3, r3, 31
    beq lbl_800BD718
    lwz r3, 0x138(r28)
    rlwinm. r3, r3, 0, 20, 20
    beq lbl_800BD718
    li r0, 0xe
    sth r0, 0x20(r26)
    lha r0, 0x20(r26)
    lha r3, 0x22(r26)
    slwi r0, r0, 2
    add r0, r3, r0
    stw r0, 0x8(r22)
    b lbl_800BD9E8
lbl_800BD718:
    cmpwi r4, 0x21
    bne lbl_800BD740
    lwz r4, 0x138(r28)
    rlwinm. r3, r4, 0, 29, 29
    beq lbl_800BD740
    rlwinm. r3, r4, 0, 3, 3
    beq lbl_800BD740
    li r0, 0x0
    sth r0, 0x8(r26)
    b lbl_800BE4A0
lbl_800BD740:
    lwz r3, 0x128(r29)
    rlwinm. r3, r3, 0, 16, 16
    bne lbl_800BD780
    lwz r3, 0x12c(r29)
    rlwinm. r3, r3, 0, 21, 21
    bne lbl_800BD780
    lfs f1, 0x1c4(r29)
    lfd f0, lbl_802798E0(r2)
    fcmpo cr0, f1, f0
    ble lbl_800BD774
    lwz r3, 0x138(r28)
    rlwinm. r3, r3, 0, 6, 6
    beq lbl_800BD780
lbl_800BD774:
    lwz r3, 0x138(r28)
    rlwinm. r6, r3, 0, 30, 30
    beq lbl_800BD78C
lbl_800BD780:
    li r0, 0x0
    sth r0, 0x8(r26)
    b lbl_800BE4A0
lbl_800BD78C:
    lwz r4, 0x12c(r28)
    rlwinm. r4, r4, 0, 21, 21
    beq lbl_800BD7C4
    lwz r5, 0x128(r28)
    clrrwi. r4, r5, 31
    bne lbl_800BD7C4
    rlwinm. r4, r5, 0, 12, 12
    bne lbl_800BD7C4
    lwz r4, 0x8(r1)
    cmplwi r4, 0x0
    bne lbl_800BD7C4
    li r0, 0x0
    sth r0, 0x8(r26)
    b lbl_800BE4A0
lbl_800BD7C4:
    rlwinm. r4, r0, 0, 11, 11
    beq lbl_800BD85C
    lwz r4, 0x2ac(r28)
    cmpwi r4, 0x0
    ble lbl_800BD85C
    lwz r4, 0x2b0(r28)
    cmpwi r4, 0x0
    ble lbl_800BD85C
    lwz r3, 0x34(r26)
    li r0, 0x0
    lfs f0, 0x0(r3)
    fcmpo cr0, f0, f1
    bgt lbl_800BD81C
    lfs f0, 0x4(r3)
    li r0, 0x1
    fcmpo cr0, f0, f1
    bgt lbl_800BD81C
    lfs f0, 0x8(r3)
    li r0, 0x2
    fcmpo cr0, f0, f1
    bgt lbl_800BD81C
    li r0, 0x3
lbl_800BD81C:
    sth r0, 0x22(r26)
    li r3, 0x1b
    li r0, -0x10b
    sth r3, 0x20(r26)
    lha r3, 0x20(r26)
    lha r4, 0x22(r26)
    slwi r3, r3, 2
    add r3, r4, r3
    stw r3, 0x8(r22)
    lwz r3, 0x0(r26)
    and r0, r3, r0
    stw r0, 0x0(r26)
    lwz r0, 0x0(r26)
    ori r0, r0, 0x10
    stw r0, 0x0(r26)
    b lbl_800BD9E8
lbl_800BD85C:
    rlwinm. r4, r3, 0, 17, 17
    beq lbl_800BD8F0
    lwz r4, 0x128(r28)
    clrrwi. r4, r4, 31
    beq lbl_800BD8F0
    cmplwi r6, 0x0
    bne lbl_800BD8F0
    lwz r3, 0x34(r26)
    li r0, 0x0
    lfs f0, 0x0(r3)
    fcmpo cr0, f0, f1
    bgt lbl_800BD8B0
    lfs f0, 0x4(r3)
    li r0, 0x1
    fcmpo cr0, f0, f1
    bgt lbl_800BD8B0
    lfs f0, 0x8(r3)
    li r0, 0x2
    fcmpo cr0, f0, f1
    bgt lbl_800BD8B0
    li r0, 0x3
lbl_800BD8B0:
    sth r0, 0x22(r26)
    li r3, 0x1d
    li r0, -0x10b
    sth r3, 0x20(r26)
    lha r3, 0x20(r26)
    lha r4, 0x22(r26)
    slwi r3, r3, 2
    add r3, r4, r3
    stw r3, 0x8(r22)
    lwz r3, 0x0(r26)
    and r0, r3, r0
    stw r0, 0x0(r26)
    lwz r0, 0x0(r26)
    ori r0, r0, 0x10
    stw r0, 0x0(r26)
    b lbl_800BD9E8
lbl_800BD8F0:
    lwz r4, 0x128(r28)
    clrrwi. r4, r4, 31
    bne lbl_800BD91C
    lwz r0, 0x8(r1)
    cmplwi r0, 0x0
    beq lbl_800BD910
    cmpwi r23, 0x0
    bne lbl_800BE4A0
lbl_800BD910:
    li r0, 0x0
    sth r0, 0x8(r26)
    b lbl_800BE4A0
lbl_800BD91C:
    lwz r4, 0x0(r26)
    rlwinm. r4, r4, 0, 19, 19
    beq lbl_800BD980
    lwz r4, 0x2ac(r28)
    cmpwi r4, 0x0
    bne lbl_800BD954
    lwz r4, 0x2b4(r28)
    cmpwi r4, 0x0
    blt lbl_800BD954
    rlwinm. r0, r0, 0, 10, 10
    bne lbl_800BD954
    li r0, 0x0
    sth r0, 0x8(r26)
    b lbl_800BD9A0
lbl_800BD954:
    lis r4, 0x200
    addi r0, r4, 0x4
    and. r0, r3, r0
    beq lbl_800BD9A0
    lwz r3, 0x114(r28)
    lwz r0, 0x20(r3)
    cmpwi r0, 0x130
    bne lbl_800BD9A0
    li r0, 0x0
    sth r0, 0x8(r26)
    b lbl_800BD9A0
lbl_800BD980:
    lwz r0, 0x2ac(r28)
    cmpwi r0, 0x0
    bne lbl_800BD9A0
    lwz r0, 0x2b4(r28)
    cmpwi r0, 0x0
    blt lbl_800BD9A0
    li r0, 0x0
    sth r0, 0x8(r26)
lbl_800BD9A0:
    lis r3, 0x200
    lwz r4, 0x138(r28)
    addi r0, r3, 0x4
    and r0, r4, r0
    cmplwi r0, 0x4
    bne lbl_800BE4A0
    li r0, 0x0
    sth r0, 0x8(r26)
    b lbl_800BE4A0
lbl_800BD9C4:
    lha r3, 0x1c(r26)
    lha r0, 0x1e(r26)
    cmpw r3, r0
    ble lbl_800BD9E8
    li r3, -0x1
    li r0, 0x1
    sth r3, 0x20(r26)
    sth r0, 0x8(r26)
    b lbl_800BE4A0
lbl_800BD9E8:
    lha r0, 0x20(r26)
    cmpwi r0, -0x1
    bne lbl_800BD9FC
    li r0, 0x0
    sth r0, 0x8(r26)
lbl_800BD9FC:
    lwz r0, 0x8(r1)
    cmplwi r0, 0x0
    beq lbl_800BDA50
    lha r0, 0x20(r26)
    cmpwi r0, 0x19
    bne lbl_800BDA50
    lwz r3, 0x34(r26)
    li r0, 0x0
    lfs f0, 0x0(r3)
    fcmpo cr0, f0, f31
    bgt lbl_800BDA8C
    lfs f0, 0x4(r3)
    li r0, 0x1
    fcmpo cr0, f0, f31
    bgt lbl_800BDA8C
    lfs f0, 0x8(r3)
    li r0, 0x2
    fcmpo cr0, f0, f31
    bgt lbl_800BDA8C
    li r0, 0x3
    b lbl_800BDA8C
lbl_800BDA50:
    lwz r3, 0x34(r26)
    li r0, 0x0
    lfs f0, 0x1c4(r29)
    lfs f1, 0x0(r3)
    fcmpo cr0, f1, f0
    bgt lbl_800BDA8C
    lfs f1, 0x4(r3)
    li r0, 0x1
    fcmpo cr0, f1, f0
    bgt lbl_800BDA8C
    lfs f1, 0x8(r3)
    li r0, 0x2
    fcmpo cr0, f1, f0
    bgt lbl_800BDA8C
    li r0, 0x3
lbl_800BDA8C:
    cmpwi r24, 0x0
    sth r0, 0x22(r26)
    bne lbl_800BDAC0
    lwz r0, 0x980(r29)
    mr r3, r26
    subfic r21, r0, 0x100
    bl fn_8002C7D0
    clrlwi r0, r3, 24
    mullw r0, r21, r0
    srawi r0, r0, 13
    addze r0, r0
    sth r0, 0x1c(r26)
    b lbl_800BDAC8
lbl_800BDAC0:
    li r0, 0x0
    sth r0, 0x1c(r26)
lbl_800BDAC8:
    lwz r4, 0x0(r26)
    li r3, -0x103
    li r0, 0x4
    and r3, r4, r3
    stw r3, 0x0(r26)
    sth r0, 0x8(r26)
    lwz r0, 0x138(r28)
    rlwinm. r0, r0, 0, 30, 30
    bne lbl_800BDB94
    lwz r0, 0x128(r28)
    clrrwi. r0, r0, 31
    beq lbl_800BDB94
    lwz r0, 0x12c(r29)
    rlwinm. r0, r0, 0, 21, 21
    bne lbl_800BDB94
    lwz r0, 0x2b4(r28)
    cmpwi r0, 0x0
    bgt lbl_800BDB94
    lwz r0, 0x0(r26)
    ori r3, r25, 0x82
    ori r0, r0, 0x1
    stw r0, 0x0(r26)
    lwz r0, 0x124(r29)
    clrlwi. r0, r0, 31
    beq lbl_800BDB30
    ori r3, r25, 0x80
lbl_800BDB30:
    lwz r0, 0x0(r26)
    mr r25, r3
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_800BDB94
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r27, r3, 24
    mr r3, r26
    mr r5, r29
    li r4, 0x1
    bl fn_800BE578
    cmpw r3, r27
    blt lbl_800BDB88
    lwz r3, 0x34(r26)
    lfs f1, 0x1c4(r29)
    lfs f0, 0x4(r3)
    fcmpo cr0, f1, f0
    bge lbl_800BDB94
    lwz r0, 0x0(r26)
    ori r0, r0, 0x2
    stw r0, 0x0(r26)
    b lbl_800BDB94
lbl_800BDB88:
    lwz r0, 0x0(r26)
    clrrwi r0, r0, 1
    stw r0, 0x0(r26)
lbl_800BDB94:
    lwz r0, 0x12c(r29)
    rlwinm. r0, r0, 0, 6, 6
    beq lbl_800BDBAC
    lbz r3, 0xa(r26)
    addi r0, r3, 0x1
    stb r0, 0xa(r26)
lbl_800BDBAC:
    lwz r3, 0x128(r29)
    rlwinm. r4, r3, 0, 16, 16
    beq lbl_800BDC08
    rlwinm. r0, r3, 0, 20, 20
    bne lbl_800BE26C
    rlwinm. r0, r3, 0, 14, 15
    bne lbl_800BDF90
    rlwinm. r0, r3, 0, 11, 11
    beq lbl_800BDBE8
    lwz r0, 0x128(r28)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_800BDBE8
    li r0, 0x0
    sth r0, 0x8(r26)
    b lbl_800BE4A0
lbl_800BDBE8:
    lwz r0, 0x2f4(r29)
    cmpwi r0, 0x0
    ble lbl_800BDC08
    li r3, 0x7
    li r0, 0x0
    sth r3, 0x8(r26)
    sth r0, 0x1c(r26)
    b lbl_800BE4A0
lbl_800BDC08:
    lwz r0, 0x12c(r29)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_800BDC28
    cmplwi r4, 0x0
    bne lbl_800BDC28
    li r0, 0x0
    sth r0, 0x8(r26)
    b lbl_800BE4A0
lbl_800BDC28:
    lha r3, 0x1c(r26)
    cmpwi r3, 0x0
    beq lbl_800BDC40
    subi r0, r3, 0x1
    sth r0, 0x1c(r26)
    b lbl_800BE4A0
lbl_800BDC40:
    lwz r0, 0x0(r26)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_800BDC58
    li r0, 0x0
    sth r0, 0x8(r26)
    b lbl_800BE4A0
lbl_800BDC58:
    lha r4, 0x20(r26)
    li r3, -0x10b
    lha r5, 0x22(r26)
    li r0, 0x5
    slwi r4, r4, 2
    add r4, r5, r4
    stw r4, 0x8(r22)
    lwz r4, 0x0(r26)
    and r3, r4, r3
    stw r3, 0x0(r26)
    lwz r3, 0x0(r26)
    ori r3, r3, 0x10
    stw r3, 0x0(r26)
    sth r0, 0x8(r26)
    b lbl_800BE4A0
    lwz r3, 0x14(r30)
    lwz r0, 0x118(r3)
    cmplwi r0, 0x0
    bne lbl_800BDCAC
    li r0, 0x0
    sth r0, 0x8(r26)
lbl_800BDCAC:
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    lwz r0, 0x28(r3)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_800BDD0C
    lwz r0, 0x28c(r28)
    cmpwi r0, 0x3c00
    bne lbl_800BDD0C
    lwz r0, 0x138(r28)
    li r24, 0x1
    rlwinm. r0, r0, 0, 17, 17
    bne lbl_800BDD00
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r27, r3, 24
    mr r3, r26
    mr r5, r29
    li r4, 0x2
    bl fn_800BE578
    cmpw r3, r27
    ble lbl_800BD4D4
lbl_800BDD00:
    li r0, 0x1a
    sth r0, 0x20(r26)
    b lbl_800BD9E8
lbl_800BDD0C:
    lwz r0, 0x60(r26)
    clrlwi. r0, r0, 31
    bne lbl_800BDEC4
    lwz r0, 0x128(r28)
    clrrwi. r0, r0, 31
    beq lbl_800BDEC4
    lwz r0, 0x14c(r28)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_800BDEC4
    lwz r0, 0x12c(r29)
    rlwinm. r0, r0, 0, 21, 21
    bne lbl_800BDEC4
    lwz r0, 0x12c(r28)
    rlwinm. r0, r0, 0, 21, 21
    bne lbl_800BDEC4
    lwz r0, 0x2b4(r28)
    cmpwi r0, 0x0
    bgt lbl_800BDEC4
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r30, r3, 24
    mr r3, r26
    mr r5, r29
    li r4, 0x1
    bl fn_800BE578
    cmpw r3, r30
    blt lbl_800BDEC4
    lha r0, 0x20(r26)
    cmpwi r0, 0x3
    bne lbl_800BDE6C
    lwz r0, 0x128(r29)
    rlwinm. r0, r0, 0, 3, 3
    bne lbl_800BDE6C
    lwz r3, 0x34(r26)
    lfs f1, 0x1c4(r29)
    lfs f0, 0x4(r3)
    fcmpo cr0, f1, f0
    bge lbl_800BDE6C
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r30, r3, 24
    mr r3, r26
    mr r5, r29
    li r4, 0x2
    bl fn_800BE578
    cmpw r3, r30
    blt lbl_800BDE6C
    lwz r0, 0x128(r28)
    clrrwi. r3, r0, 31
    beq lbl_800BDE00
    rlwinm. r0, r0, 0, 3, 3
    beq lbl_800BDE00
    lwz r0, 0x130(r28)
    rlwinm. r0, r0, 0, 17, 17
    bne lbl_800BDE00
    lwz r0, 0x128(r29)
    clrrwi. r0, r0, 31
    beq lbl_800BDE00
    lwz r0, 0x980(r29)
    cmpwi r0, 0xa0
    bge lbl_800BDEC4
lbl_800BDE00:
    cmplwi r3, 0x0
    beq lbl_800BDE14
    lwz r0, 0x138(r28)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_800BDEC4
lbl_800BDE14:
    lwz r0, 0x1c(r28)
    cmpwi r0, 0xe
    bne lbl_800BDE5C
    cmplwi r27, 0x0
    beq lbl_800BDE5C
    lwz r0, 0x128(r27)
    clrrwi. r0, r0, 31
    beq lbl_800BDE40
    lwz r0, 0x138(r27)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_800BDEC4
lbl_800BDE40:
    lwz r0, 0x2bc(r27)
    cmpwi r0, 0x0
    ble lbl_800BDEC4
    lwz r0, 0x0(r26)
    ori r0, r0, 0x10
    stw r0, 0x0(r26)
    b lbl_800BD584
lbl_800BDE5C:
    lwz r0, 0x0(r26)
    ori r0, r0, 0x10
    stw r0, 0x0(r26)
    b lbl_800BD584
lbl_800BDE6C:
    lwz r0, 0x87c(r28)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_800BDEC4
    lwz r0, 0x128(r29)
    rlwinm. r0, r0, 0, 3, 3
    beq lbl_800BDEC4
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r27, r3, 24
    mr r3, r26
    mr r5, r29
    li r4, 0x1
    bl fn_800BE578
    cmpw r3, r27
    bge lbl_800BDEB4
    lwz r0, 0x980(r29)
    cmpwi r0, 0xa0
    blt lbl_800BDEC4
lbl_800BDEB4:
    lwz r0, 0x0(r26)
    ori r0, r0, 0x10
    stw r0, 0x0(r26)
    b lbl_800BD584
lbl_800BDEC4:
    lwz r0, 0x12c(r29)
    rlwinm. r0, r0, 0, 6, 6
    beq lbl_800BDEDC
    lbz r3, 0xa(r26)
    addi r0, r3, 0x1
    stb r0, 0xa(r26)
lbl_800BDEDC:
    lwz r3, 0x128(r29)
    rlwinm. r4, r3, 0, 16, 16
    beq lbl_800BDF64
    rlwinm. r0, r3, 0, 14, 15
    beq lbl_800BDF0C
    lwz r0, 0x0(r26)
    rlwinm r0, r0, 0, 11, 9
    stw r0, 0x0(r26)
    lwz r0, 0x0(r26)
    ori r0, r0, 0x10
    stw r0, 0x0(r26)
    b lbl_800BDF90
lbl_800BDF0C:
    rlwinm. r0, r3, 0, 11, 11
    beq lbl_800BDF38
    lwz r0, 0x128(r28)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_800BDF38
    lwz r3, 0x0(r26)
    li r0, 0x0
    ori r3, r3, 0x10
    stw r3, 0x0(r26)
    sth r0, 0x8(r26)
    b lbl_800BE4A0
lbl_800BDF38:
    lwz r0, 0x2f4(r29)
    cmpwi r0, 0x0
    ble lbl_800BDF64
    lwz r4, 0x0(r26)
    li r3, 0x7
    li r0, 0x0
    ori r4, r4, 0x10
    stw r4, 0x0(r26)
    sth r3, 0x8(r26)
    sth r0, 0x1c(r26)
    b lbl_800BE4A0
lbl_800BDF64:
    lwz r0, 0x12c(r29)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_800BE4A0
    cmplwi r4, 0x0
    bne lbl_800BE4A0
    lwz r3, 0x0(r26)
    li r0, 0x0
    ori r3, r3, 0x10
    stw r3, 0x0(r26)
    sth r0, 0x8(r26)
    b lbl_800BE4A0
lbl_800BDF90:
    li r0, 0x0
    lis r3, 0xffe0
    stb r0, 0xa(r26)
    subi r4, r3, 0x41
    li r0, 0x6
    mr r3, r26
    lwz r5, 0x0(r26)
    and r4, r5, r4
    stw r4, 0x0(r26)
    sth r0, 0x8(r26)
    bl fn_8002C7D0
    clrlwi r0, r3, 24
    cmpwi r0, 0x20
    bge lbl_800BDFD8
    lwz r0, 0x0(r26)
    ori r0, r0, 0x4
    stw r0, 0x0(r26)
    b lbl_800BDFE4
lbl_800BDFD8:
    lwz r0, 0x0(r26)
    rlwinm r0, r0, 0, 30, 28
    stw r0, 0x0(r26)
lbl_800BDFE4:
    lwz r3, 0x128(r29)
    rlwinm. r0, r3, 0, 20, 20
    beq lbl_800BE004
    li r3, 0x8
    li r0, 0x0
    sth r3, 0x8(r26)
    sth r0, 0x1c(r26)
    b lbl_800BE4A0
lbl_800BE004:
    rlwinm. r0, r3, 0, 14, 15
    bne lbl_800BE048
    lfs f1, 0x1c4(r29)
    lfd f0, lbl_802798E0(r2)
    fcmpo cr0, f1, f0
    bge lbl_800BE03C
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r0, r3, 24
    cmpwi r0, 0xc0
    bge lbl_800BE03C
    li r0, 0x4
    sth r0, 0x20(r26)
    b lbl_800BD9E8
lbl_800BE03C:
    li r0, 0x0
    sth r0, 0x8(r26)
    b lbl_800BE4A0
lbl_800BE048:
    rlwinm. r0, r3, 0, 13, 13
    bne lbl_800BE4A0
    lwz r0, 0x2dc(r29)
    cmpwi r0, 0x0
    blt lbl_800BE4A0
    bne lbl_800BE0AC
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r0, r3, 24
    cmpwi r0, 0x20
    bge lbl_800BE07C
    li r25, 0x1
    b lbl_800BE4A0
lbl_800BE07C:
    cmpwi r0, 0x40
    bge lbl_800BE08C
    li r25, 0x2
    b lbl_800BE4A0
lbl_800BE08C:
    cmpwi r0, 0x60
    bge lbl_800BE09C
    li r25, 0x4
    b lbl_800BE4A0
lbl_800BE09C:
    cmpwi r0, 0x80
    bge lbl_800BE4A0
    li r25, 0x8
    b lbl_800BE4A0
lbl_800BE0AC:
    mr r3, r26
    bl fn_8002C7D0
    lwz r0, 0x0(r26)
    clrlwi r4, r3, 24
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_800BE0F8
    lfs f1, 0x1c4(r29)
    lfd f0, lbl_802798E0(r2)
    fcmpo cr0, f1, f0
    bge lbl_800BE0F8
    lwz r3, 0x980(r29)
    addi r3, r3, 0x80
    srwi r0, r3, 31
    add r0, r0, r3
    srawi r0, r0, 1
    cmpw r0, r4
    ble lbl_800BE4A0
    li r25, 0x20
    b lbl_800BE4A0
lbl_800BE0F8:
    lwz r3, 0x980(r29)
    addi r3, r3, 0x20
    srwi r0, r3, 31
    add r0, r0, r3
    srawi r0, r0, 1
    cmpw r0, r4
    ble lbl_800BE4A0
    clrlwi. r0, r4, 31
    beq lbl_800BE124
    li r25, 0x2
    b lbl_800BE4A0
lbl_800BE124:
    li r25, 0x8
    b lbl_800BE4A0
    lwz r0, 0x128(r28)
    clrrwi. r0, r0, 31
    beq lbl_800BE1B4
    lwz r3, 0x138(r28)
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_800BE1B4
    rlwinm. r0, r3, 0, 17, 17
    bne lbl_800BE170
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r24, r3, 24
    mr r3, r26
    mr r5, r29
    li r4, 0x2
    bl fn_800BE578
    cmpw r3, r24
    ble lbl_800BD4D4
lbl_800BE170:
    li r0, 0x1a
    li r3, -0x10b
    sth r0, 0x20(r26)
    li r0, 0x5
    lha r4, 0x20(r26)
    lha r5, 0x22(r26)
    slwi r4, r4, 2
    add r4, r5, r4
    stw r4, 0x8(r22)
    lwz r4, 0x0(r26)
    and r3, r4, r3
    stw r3, 0x0(r26)
    lwz r3, 0x0(r26)
    ori r3, r3, 0x10
    stw r3, 0x0(r26)
    sth r0, 0x8(r26)
    b lbl_800BE4A0
lbl_800BE1B4:
    lwz r0, 0x2f4(r29)
    cmpwi r0, 0x0
    beq lbl_800BE1CC
    lwz r0, 0x128(r29)
    rlwinm. r0, r0, 0, 16, 16
    bne lbl_800BE1D8
lbl_800BE1CC:
    li r0, 0x0
    sth r0, 0x8(r26)
    b lbl_800BE4A0
lbl_800BE1D8:
    lha r0, 0x1c(r26)
    cmpwi r0, 0x1
    beq lbl_800BE218
    bge lbl_800BE240
    cmpwi r0, 0x0
    bge lbl_800BE1F4
    b lbl_800BE240
lbl_800BE1F4:
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r22, r3, 24
    mr r3, r26
    mr r5, r29
    li r4, 0x40
    bl fn_800BE578
    cmpw r3, r22
    blt lbl_800BE4A0
lbl_800BE218:
    lwz r0, 0x0(r26)
    li r3, 0x88
    rlwinm. r0, r0, 0, 17, 17
    beq lbl_800BE22C
    li r3, 0x82
lbl_800BE22C:
    lwz r0, 0x0(r26)
    mr r25, r3
    xori r0, r0, 0x4000
    stw r0, 0x0(r26)
    b lbl_800BE4A0
lbl_800BE240:
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r0, r3, 24
    cmpwi r0, 0x40
    bge lbl_800BE260
    li r0, 0x1
    sth r0, 0x1c(r26)
    b lbl_800BE4A0
lbl_800BE260:
    li r0, 0x0
    sth r0, 0x1c(r26)
    b lbl_800BE4A0
lbl_800BE26C:
    li r0, 0x0
    lis r3, 0xffe0
    stb r0, 0xa(r26)
    subi r4, r3, 0x41
    li r0, 0x8
    mr r3, r26
    lwz r5, 0x0(r26)
    and r4, r5, r4
    stw r4, 0x0(r26)
    sth r0, 0x8(r26)
    bl fn_8002C7D0
    clrlwi r3, r3, 29
    addi r0, r3, 0x2
    sth r0, 0x1c(r26)
    lwz r0, 0x128(r29)
    rlwinm. r0, r0, 0, 20, 20
    bne lbl_800BE2C0
    li r0, 0x0
    sth r0, 0x8(r26)
    sth r0, 0x1c(r26)
    b lbl_800BE4A0
lbl_800BE2C0:
    lha r3, 0x1c(r26)
    cmpwi r3, 0x0
    bne lbl_800BE358
    lwz r0, 0x128(r28)
    clrrwi. r0, r0, 31
    beq lbl_800BE31C
    lwz r3, 0x138(r28)
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_800BE31C
    rlwinm. r0, r3, 0, 17, 17
    bne lbl_800BE310
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r24, r3, 24
    mr r3, r26
    mr r5, r29
    li r4, 0x2
    bl fn_800BE578
    cmpw r3, r24
    ble lbl_800BD4D4
lbl_800BE310:
    li r0, 0x1a
    sth r0, 0x20(r26)
    b lbl_800BE324
lbl_800BE31C:
    li r0, 0x0
    sth r0, 0x20(r26)
lbl_800BE324:
    lha r4, 0x20(r26)
    li r3, -0x10b
    li r0, 0x0
    slwi r4, r4, 2
    stw r4, 0x8(r22)
    lwz r4, 0x0(r26)
    and r3, r4, r3
    stw r3, 0x0(r26)
    lwz r3, 0x0(r26)
    ori r3, r3, 0x10
    stw r3, 0x0(r26)
    sth r0, 0x1c(r26)
    b lbl_800BE378
lbl_800BE358:
    subi r3, r3, 0x1
    li r0, -0x1
    sth r3, 0x1c(r26)
    sth r0, 0x20(r26)
    lha r0, 0x20(r26)
    slwi r0, r0, 2
    stw r0, 0x8(r22)
    b lbl_800BE4A0
lbl_800BE378:
    lwz r0, 0x128(r29)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_800BE4A0
    lfs f2, 0x1a0(r29)
    lfs f1, 0x1dc(r29)
    lfs f0, 0x174(r29)
    fadds f1, f2, f1
    lfs f3, 0x1e0(r29)
    fsubs f0, f2, f0
    fadds f1, f3, f1
    fabs f2, f0
    fabs f0, f1
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne lbl_800BE4A0
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r22, r3, 24
    mr r3, r26
    mr r5, r29
    li r4, 0x8
    bl fn_800BE578
    cmpw r3, r22
    blt lbl_800BE4A0
    li r0, 0x0
    ori r25, r25, 0x30
    sth r0, 0x8(r26)
    sth r0, 0x1c(r26)
    b lbl_800BE4A0
lbl_800BE3EC:
    li r0, 0x9
    sth r0, 0x8(r26)
    sth r5, 0x1c(r26)
    lwz r4, 0x128(r29)
    rlwinm. r0, r4, 0, 20, 20
    bne lbl_800BE414
    li r0, 0x0
    sth r0, 0x8(r26)
    sth r0, 0x1c(r26)
    b lbl_800BE4A0
lbl_800BE414:
    lwz r0, 0x128(r28)
    clrrwi. r0, r0, 31
    beq lbl_800BE48C
    lwz r3, 0x138(r28)
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_800BE48C
    rlwinm. r0, r3, 0, 17, 17
    bne lbl_800BE458
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r24, r3, 24
    mr r3, r26
    mr r5, r29
    li r4, 0x2
    bl fn_800BE578
    cmpw r3, r24
    ble lbl_800BD4D4
lbl_800BE458:
    li r3, 0x1a
    li r0, -0x10b
    sth r3, 0x20(r26)
    lha r3, 0x20(r26)
    slwi r3, r3, 2
    stw r3, 0x8(r22)
    lwz r3, 0x0(r26)
    and r0, r3, r0
    stw r0, 0x0(r26)
    lwz r0, 0x0(r26)
    ori r0, r0, 0x10
    stw r0, 0x0(r26)
    b lbl_800BE4A0
lbl_800BE48C:
    rlwinm. r0, r4, 0, 16, 16
    beq lbl_800BE4A0
    li r0, 0x0
    sth r0, 0x8(r26)
    sth r0, 0x1c(r26)
lbl_800BE4A0:
    lwz r0, 0x0(r26)
    rlwinm. r0, r0, 0, 24, 24
    bne lbl_800BE4B8
    lha r0, 0x1a(r26)
    cmpwi r0, 0x5a
    bgt lbl_800BE4C4
lbl_800BE4B8:
    lwz r0, 0x980(r29)
    cmpwi r0, 0xc0
    bge lbl_800BE4D0
lbl_800BE4C4:
    lwz r0, 0x0(r26)
    ori r0, r0, 0x80
    stw r0, 0x0(r26)
lbl_800BE4D0:
    lwz r0, 0x0(r26)
    clrlwi. r0, r0, 31
    beq lbl_800BE4E0
    ori r25, r25, 0x400
lbl_800BE4E0:
    lwz r3, 0x4(r26)
    clrlwi. r0, r3, 31
    beq lbl_800BE4F8
    li r0, -0x481
    and r25, r25, r0
    b lbl_800BE504
lbl_800BE4F8:
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_800BE504
    rlwinm r25, r25, 0, 25, 23
lbl_800BE504:
    stw r25, 0x14(r26)
    lha r3, 0x1a(r26)
    addi r0, r3, 0x1
    sth r0, 0x1a(r26)
lbl_800BE514:
    psq_l f31, 0x48(r1), 0, 0
    lfd f31, 0x40(r1)
    lmw r21, 0x14(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_800BE530() {
    nofralloc
    lwz r4, 0x140(r3)
    li r3, 0x0
    rlwinm. r0, r4, 0, 9, 9
    beqlr
    clrlwi. r0, r4, 31
    li r3, 0x200
    beq lbl_800BE550
    ori r3, r3, 0x1
lbl_800BE550:
    rlwinm. r0, r4, 0, 30, 30
    beq lbl_800BE55C
    ori r3, r3, 0x2
lbl_800BE55C:
    rlwinm. r0, r4, 0, 29, 29
    beq lbl_800BE568
    ori r3, r3, 0x4
lbl_800BE568:
    rlwinm. r0, r4, 0, 28, 28
    beqlr
    ori r3, r3, 0x8
    blr
}

asm void fn_800BE578() {
    nofralloc
    cmpwi r4, 0x10
    beq lbl_800BE744
    bge lbl_800BE5B4
    cmpwi r4, 0x4
    beq lbl_800BE694
    bge lbl_800BE5A8
    cmpwi r4, 0x2
    beq lbl_800BE63C
    bgelr
    cmpwi r4, 0x1
    bge lbl_800BE5E4
    blr
lbl_800BE5A8:
    cmpwi r4, 0x8
    beq lbl_800BE6EC
    blr
lbl_800BE5B4:
    cmpwi r4, 0x80
    beq lbl_800BE84C
    bge lbl_800BE5D8
    cmpwi r4, 0x40
    beq lbl_800BE7F4
    bgelr
    cmpwi r4, 0x20
    beq lbl_800BE79C
    blr
lbl_800BE5D8:
    cmpwi r4, 0x100
    beq lbl_800BE8A4
    blr
lbl_800BE5E4:
    lhz r0, 0x24(r3)
    clrlwi. r0, r0, 31
    beq lbl_800BE60C
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 18, 18
    beq lbl_800BE604
    li r3, 0xff
    blr
lbl_800BE604:
    li r3, 0x0
    blr
lbl_800BE60C:
    lis r4, lbl_802261D8@ha
    lwz r6, 0x3c(r3)
    addi r3, r4, lbl_802261D8@l
    lwz r0, 0x14(r3)
    cmpwi r0, 0x1
    bne lbl_800BE62C
    li r0, 0xf
    b lbl_800BE634
lbl_800BE62C:
    lwz r0, 0x980(r5)
    srawi r0, r0, 4
lbl_800BE634:
    lbzx r3, r6, r0
    blr
lbl_800BE63C:
    lhz r0, 0x24(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_800BE664
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 18, 18
    beq lbl_800BE65C
    li r3, 0xff
    blr
lbl_800BE65C:
    li r3, 0x0
    blr
lbl_800BE664:
    lis r4, lbl_802261D8@ha
    lwz r6, 0x40(r3)
    addi r3, r4, lbl_802261D8@l
    lwz r0, 0x14(r3)
    cmpwi r0, 0x1
    bne lbl_800BE684
    li r0, 0xf
    b lbl_800BE68C
lbl_800BE684:
    lwz r0, 0x980(r5)
    srawi r0, r0, 4
lbl_800BE68C:
    lbzx r3, r6, r0
    blr
lbl_800BE694:
    lhz r0, 0x24(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_800BE6BC
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 18, 18
    beq lbl_800BE6B4
    li r3, 0xff
    blr
lbl_800BE6B4:
    li r3, 0x0
    blr
lbl_800BE6BC:
    lis r4, lbl_802261D8@ha
    lwz r6, 0x44(r3)
    addi r3, r4, lbl_802261D8@l
    lwz r0, 0x14(r3)
    cmpwi r0, 0x1
    bne lbl_800BE6DC
    li r0, 0xf
    b lbl_800BE6E4
lbl_800BE6DC:
    lwz r0, 0x980(r5)
    srawi r0, r0, 4
lbl_800BE6E4:
    lbzx r3, r6, r0
    blr
lbl_800BE6EC:
    lhz r0, 0x24(r3)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_800BE714
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 18, 18
    beq lbl_800BE70C
    li r3, 0xff
    blr
lbl_800BE70C:
    li r3, 0x0
    blr
lbl_800BE714:
    lis r4, lbl_802261D8@ha
    lwz r6, 0x48(r3)
    addi r3, r4, lbl_802261D8@l
    lwz r0, 0x14(r3)
    cmpwi r0, 0x1
    bne lbl_800BE734
    li r0, 0xf
    b lbl_800BE73C
lbl_800BE734:
    lwz r0, 0x980(r5)
    srawi r0, r0, 4
lbl_800BE73C:
    lbzx r3, r6, r0
    blr
lbl_800BE744:
    lhz r0, 0x24(r3)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_800BE76C
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 18, 18
    beq lbl_800BE764
    li r3, 0xff
    blr
lbl_800BE764:
    li r3, 0x0
    blr
lbl_800BE76C:
    lis r4, lbl_802261D8@ha
    lwz r6, 0x4c(r3)
    addi r3, r4, lbl_802261D8@l
    lwz r0, 0x14(r3)
    cmpwi r0, 0x1
    bne lbl_800BE78C
    li r0, 0xf
    b lbl_800BE794
lbl_800BE78C:
    lwz r0, 0x980(r5)
    srawi r0, r0, 4
lbl_800BE794:
    lbzx r3, r6, r0
    blr
lbl_800BE79C:
    lhz r0, 0x24(r3)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_800BE7C4
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 18, 18
    beq lbl_800BE7BC
    li r3, 0xff
    blr
lbl_800BE7BC:
    li r3, 0x0
    blr
lbl_800BE7C4:
    lis r4, lbl_802261D8@ha
    lwz r6, 0x50(r3)
    addi r3, r4, lbl_802261D8@l
    lwz r0, 0x14(r3)
    cmpwi r0, 0x1
    bne lbl_800BE7E4
    li r0, 0xf
    b lbl_800BE7EC
lbl_800BE7E4:
    lwz r0, 0x980(r5)
    srawi r0, r0, 4
lbl_800BE7EC:
    lbzx r3, r6, r0
    blr
lbl_800BE7F4:
    lhz r0, 0x24(r3)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_800BE81C
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 18, 18
    beq lbl_800BE814
    li r3, 0xff
    blr
lbl_800BE814:
    li r3, 0x0
    blr
lbl_800BE81C:
    lis r4, lbl_802261D8@ha
    lwz r6, 0x54(r3)
    addi r3, r4, lbl_802261D8@l
    lwz r0, 0x14(r3)
    cmpwi r0, 0x1
    bne lbl_800BE83C
    li r0, 0xf
    b lbl_800BE844
lbl_800BE83C:
    lwz r0, 0x980(r5)
    srawi r0, r0, 4
lbl_800BE844:
    lbzx r3, r6, r0
    blr
lbl_800BE84C:
    lhz r0, 0x24(r3)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_800BE874
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 18, 18
    beq lbl_800BE86C
    li r3, 0xff
    blr
lbl_800BE86C:
    li r3, 0x0
    blr
lbl_800BE874:
    lis r4, lbl_802261D8@ha
    lwz r6, 0x58(r3)
    addi r3, r4, lbl_802261D8@l
    lwz r0, 0x14(r3)
    cmpwi r0, 0x1
    bne lbl_800BE894
    li r0, 0xf
    b lbl_800BE89C
lbl_800BE894:
    lwz r0, 0x980(r5)
    srawi r0, r0, 4
lbl_800BE89C:
    lbzx r3, r6, r0
    blr
lbl_800BE8A4:
    lhz r0, 0x24(r3)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_800BE8CC
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 18, 18
    beq lbl_800BE8C4
    li r3, 0xff
    blr
lbl_800BE8C4:
    li r3, 0x0
    blr
lbl_800BE8CC:
    lis r4, lbl_802261D8@ha
    lwz r6, 0x5c(r3)
    addi r3, r4, lbl_802261D8@l
    lwz r0, 0x14(r3)
    cmpwi r0, 0x1
    bne lbl_800BE8EC
    li r0, 0xf
    b lbl_800BE8F4
lbl_800BE8EC:
    lwz r0, 0x980(r5)
    srawi r0, r0, 4
lbl_800BE8F4:
    lbzx r3, r6, r0
    blr
}

asm void fn_800BE8FC() {
    nofralloc
    lis r3, lbl_8020F5A8@ha
    addi r11, r3, lbl_8020F5A8@l
    addi r0, r11, 0x1f8
    stw r0, 0x30(r4)
    addi r5, r11, 0x118
    addi r3, r11, 0x128
    addi r0, r11, 0x168
    stw r5, 0x34(r4)
    addi r10, r11, 0x178
    addi r9, r11, 0x188
    addi r8, r11, 0x198
    stw r3, 0x38(r4)
    addi r7, r11, 0x1a8
    addi r6, r11, 0x1b8
    addi r5, r11, 0x1c8
    stw r0, 0x3c(r4)
    addi r3, r11, 0x1d8
    addi r0, r11, 0x1e8
    stw r10, 0x40(r4)
    stw r9, 0x44(r4)
    stw r8, 0x48(r4)
    stw r7, 0x4c(r4)
    stw r6, 0x50(r4)
    stw r5, 0x54(r4)
    stw r3, 0x58(r4)
    stw r0, 0x5c(r4)
    blr
}

asm void fn_800BE968() {
    nofralloc
    lwz r5, 0x14(r3)
    li r3, 0x1020
    li r0, 0x0
    lwz r5, 0x38(r5)
    stw r3, 0x0(r4)
    stw r0, 0x4(r4)
    stw r0, 0x60(r4)
    sth r0, 0x8(r4)
    stb r0, 0xa(r4)
    stw r5, 0xc(r4)
    sth r0, 0x18(r4)
    sth r0, 0x1a(r4)
    sth r0, 0x1c(r4)
    sth r0, 0x1e(r4)
    sth r0, 0x20(r4)
    sth r0, 0x22(r4)
    sth r0, 0x24(r4)
    sth r0, 0x26(r4)
    sth r0, 0x28(r4)
    sth r0, 0x2a(r4)
    stw r0, 0x30(r4)
    stw r0, 0x34(r4)
    stw r0, 0x38(r4)
    stw r0, 0x3c(r4)
    stw r0, 0x40(r4)
    stw r0, 0x44(r4)
    stw r0, 0x48(r4)
    stw r0, 0x4c(r4)
    stw r0, 0x50(r4)
    stw r0, 0x54(r4)
    stw r0, 0x58(r4)
    stw r0, 0x5c(r4)
    blr
}

asm seqw* seq_opcode_group_5C(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    stw r30, 0x8(r1)
    mr r30, r4
    li r4, 0x0
    lwz r6, 0x14(r3)
    li r3, 0x0
    lwz r6, 0x38(r6)
    cmplwi r6, 0x0
    lwz r7, 0x40(r6)
    beq lbl_800BEA38
    lwz r5, 0x974(r6)
    lwz r5, 0x8(r5)
    cmplwi r5, 0x0
    beq lbl_800BEA38
    lwz r3, 0x0(r5)
lbl_800BEA38:
    cmplwi r7, 0x0
    beq lbl_800BEA54
    lwz r5, 0x974(r7)
    lwz r5, 0x8(r5)
    cmplwi r5, 0x0
    beq lbl_800BEA54
    lwz r4, 0x0(r5)
lbl_800BEA54:
    lwz r0, 0x0(r31)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0x59
    bgt lbl_800BFB94
    lis r5, jumptable_8020F848@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020F848@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    cmplwi r3, 0x0
    bne lbl_800BEA94
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BEA94:
    lwz r0, 0x128(r3)
    addi r31, r31, 0x4
    rlwinm r0, r0, 0, 16, 16
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r3, 0x0
    bne lbl_800BEAC0
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BEAC0:
    lwz r0, 0x128(r3)
    addi r31, r31, 0x4
    rlwinm r0, r0, 0, 3, 3
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r3, 0x0
    bne lbl_800BEAEC
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BEAEC:
    lwz r0, 0x128(r3)
    addi r31, r31, 0x4
    rlwinm r0, r0, 0, 20, 20
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r3, 0x0
    bne lbl_800BEB18
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BEB18:
    lwz r0, 0x128(r3)
    addi r31, r31, 0x4
    rlwinm r0, r0, 0, 20, 20
    cntlzw r0, r0
    srwi r0, r0, 5
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r3, 0x0
    bne lbl_800BEB4C
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BEB4C:
    lwz r0, 0x128(r3)
    addi r31, r31, 0x4
    clrrwi r0, r0, 31
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r3, 0x0
    bne lbl_800BEB78
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BEB78:
    lwz r0, 0x128(r3)
    li r4, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800BEB98
    lwz r0, 0x2b0(r3)
    cmpwi r0, 0x0
    beq lbl_800BEB98
    li r4, 0x1
lbl_800BEB98:
    stw r4, 0x54(r30)
    addi r31, r31, 0x4
    b lbl_800BFB94
    cmplwi r3, 0x0
    bne lbl_800BEBBC
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BEBBC:
    lwz r0, 0x128(r3)
    li r4, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800BEBE8
    lwz r0, 0x2b0(r3)
    cmpwi r0, 0x0
    bne lbl_800BEBE8
    lwz r0, 0x2ac(r3)
    cmpwi r0, 0x0
    beq lbl_800BEBE8
    li r4, 0x1
lbl_800BEBE8:
    stw r4, 0x54(r30)
    addi r31, r31, 0x4
    b lbl_800BFB94
    cmplwi r3, 0x0
    bne lbl_800BEC0C
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BEC0C:
    lwz r0, 0x128(r3)
    li r4, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800BEC2C
    lwz r0, 0x2b4(r3)
    cmpwi r0, 0x0
    ble lbl_800BEC2C
    li r4, 0x1
lbl_800BEC2C:
    stw r4, 0x54(r30)
    addi r31, r31, 0x4
    b lbl_800BFB94
    cmplwi r3, 0x0
    bne lbl_800BEC50
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BEC50:
    lwz r0, 0x24(r3)
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r3, 0x0
    bne lbl_800BEC78
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BEC78:
    lwz r0, 0x128(r3)
    li r4, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800BEC98
    lwz r0, 0x148(r3)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_800BEC98
    li r4, 0x1
lbl_800BEC98:
    stw r4, 0x54(r30)
    addi r31, r31, 0x4
    b lbl_800BFB94
    cmplwi r3, 0x0
    bne lbl_800BECBC
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BECBC:
    lwz r0, 0x128(r3)
    li r4, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800BECDC
    lwz r0, 0x148(r3)
    rlwinm. r0, r0, 0, 6, 6
    beq lbl_800BECDC
    li r4, 0x1
lbl_800BECDC:
    stw r4, 0x54(r30)
    addi r31, r31, 0x4
    b lbl_800BFB94
    cmplwi r3, 0x0
    bne lbl_800BED00
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BED00:
    lwz r0, 0x128(r3)
    addi r31, r31, 0x4
    clrlwi r0, r0, 31
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r3, 0x0
    bne lbl_800BED2C
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BED2C:
    lwz r0, 0x128(r3)
    addi r31, r31, 0x4
    rlwinm r0, r0, 0, 27, 27
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r3, 0x0
    bne lbl_800BED58
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BED58:
    lwz r0, 0x128(r3)
    addi r31, r31, 0x4
    rlwinm r0, r0, 0, 26, 26
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r3, 0x0
    bne lbl_800BED84
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BED84:
    lwz r0, 0x128(r3)
    li r4, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800BEDA0
    lwz r0, 0x2b4(r3)
    cmpwi r0, 0x0
    ble lbl_800BEDA4
lbl_800BEDA0:
    li r4, 0x1
lbl_800BEDA4:
    stw r4, 0x54(r30)
    addi r31, r31, 0x4
    b lbl_800BFB94
    cmplwi r3, 0x0
    bne lbl_800BEDC8
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BEDC8:
    li r4, 0x0
    bl fn_8003F54C
    stw r3, 0x54(r30)
    addi r31, r31, 0x4
    b lbl_800BFB94
    cmplwi r3, 0x0
    bne lbl_800BEDF4
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BEDF4:
    lwz r0, 0x128(r3)
    li r6, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800BEE3C
    lwz r0, 0x2b0(r3)
    cmpwi r0, 0x0
    ble lbl_800BEE3C
    lis r4, 0x4
    lwz r5, 0x12c(r3)
    addi r0, r4, 0x80
    and. r0, r5, r0
    bne lbl_800BEE3C
    lwz r3, 0x138(r3)
    rlwinm. r0, r3, 0, 1, 1
    beq lbl_800BEE3C
    rlwinm. r0, r3, 0, 18, 18
    beq lbl_800BEE3C
    li r6, 0x1
lbl_800BEE3C:
    stw r6, 0x54(r30)
    addi r31, r31, 0x4
    b lbl_800BFB94
    cmplwi r3, 0x0
    bne lbl_800BEE60
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BEE60:
    lwz r0, 0x128(r3)
    addi r31, r31, 0x4
    rlwinm r0, r0, 0, 14, 15
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r3, 0x0
    bne lbl_800BEE8C
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BEE8C:
    lwz r0, 0x12c(r3)
    addi r31, r31, 0x4
    rlwinm r0, r0, 0, 9, 9
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r3, 0x0
    bne lbl_800BEEB8
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BEEB8:
    lwz r0, 0x12c(r3)
    addi r31, r31, 0x4
    rlwinm r0, r0, 0, 11, 11
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r3, 0x0
    bne lbl_800BEEE4
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BEEE4:
    lwz r0, 0x12c(r3)
    addi r31, r31, 0x4
    rlwinm r0, r0, 0, 13, 13
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r3, 0x0
    bne lbl_800BEF10
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BEF10:
    lwz r0, 0x128(r3)
    li r4, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800BEF30
    lwz r0, 0x148(r3)
    rlwinm. r0, r0, 0, 17, 17
    beq lbl_800BEF30
    li r4, 0x1
lbl_800BEF30:
    stw r4, 0x54(r30)
    addi r31, r31, 0x4
    b lbl_800BFB94
    cmplwi r3, 0x0
    bne lbl_800BEF54
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BEF54:
    lwz r0, 0x12c(r3)
    addi r31, r31, 0x4
    rlwinm r0, r0, 0, 23, 23
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r3, 0x0
    bne lbl_800BEF80
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BEF80:
    lwz r0, 0x12c(r3)
    addi r31, r31, 0x4
    rlwinm r0, r0, 0, 21, 21
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r3, 0x0
    bne lbl_800BEFAC
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BEFAC:
    li r0, 0x0
    stw r0, 0x54(r30)
    lwz r0, 0x128(r3)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_800BEFF8
    lfs f2, 0x1a0(r3)
    lfs f1, 0x1dc(r3)
    lfs f0, 0x174(r6)
    fadds f1, f2, f1
    lfs f3, 0x1e0(r3)
    fsubs f0, f2, f0
    fadds f1, f3, f1
    fabs f2, f0
    fabs f0, f1
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne lbl_800BEFF8
    li r0, 0x1
    stw r0, 0x54(r30)
lbl_800BEFF8:
    addi r31, r31, 0x4
    b lbl_800BFB94
    cmplwi r3, 0x0
    bne lbl_800BF018
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF018:
    lwz r4, 0x128(r3)
    li r3, 0x0
    clrrwi. r0, r4, 31
    beq lbl_800BF034
    rlwinm. r0, r4, 0, 12, 12
    beq lbl_800BF034
    li r3, 0x1
lbl_800BF034:
    stw r3, 0x54(r30)
    addi r31, r31, 0x4
    b lbl_800BFB94
    cmplwi r3, 0x0
    bne lbl_800BF058
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF058:
    lwz r0, 0x128(r3)
    li r4, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800BF078
    lwz r0, 0x138(r3)
    clrlwi. r0, r0, 31
    beq lbl_800BF078
    li r4, 0x1
lbl_800BF078:
    stw r4, 0x54(r30)
    addi r31, r31, 0x4
    b lbl_800BFB94
    cmplwi r3, 0x0
    bne lbl_800BF09C
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF09C:
    lwz r0, 0x0(r3)
    addi r31, r31, 0x4
    rlwinm r0, r0, 0, 17, 17
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r3, 0x0
    bne lbl_800BF0C8
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF0C8:
    lwz r0, 0x12c(r3)
    addi r31, r31, 0x4
    rlwinm r0, r0, 0, 17, 17
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r3, 0x0
    bne lbl_800BF0F4
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF0F4:
    lwz r0, 0x128(r3)
    li r5, 0x0
    andis. r4, r0, 0x9000
    addis r0, r4, 0x7000
    cmplwi r0, 0x0
    bne lbl_800BF11C
    lwz r0, 0x130(r3)
    rlwinm. r0, r0, 0, 17, 17
    beq lbl_800BF11C
    li r5, 0x1
lbl_800BF11C:
    stw r5, 0x54(r30)
    addi r31, r31, 0x4
    b lbl_800BFB94
    cmplwi r3, 0x0
    bne lbl_800BF140
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF140:
    lwz r0, 0x128(r3)
    li r4, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800BF160
    lwz r0, 0x138(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_800BF160
    li r4, 0x1
lbl_800BF160:
    stw r4, 0x54(r30)
    addi r31, r31, 0x4
    b lbl_800BFB94
    cmplwi r3, 0x0
    bne lbl_800BF184
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF184:
    lwz r0, 0x14c(r3)
    addi r31, r31, 0x4
    rlwinm r0, r0, 0, 21, 21
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r4, 0x0
    bne lbl_800BF1B0
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF1B0:
    lwz r0, 0x128(r4)
    addi r31, r31, 0x4
    rlwinm r0, r0, 0, 16, 16
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r4, 0x0
    bne lbl_800BF1DC
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF1DC:
    lwz r0, 0x128(r4)
    addi r31, r31, 0x4
    rlwinm r0, r0, 0, 3, 3
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r4, 0x0
    bne lbl_800BF208
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF208:
    lwz r0, 0x128(r4)
    addi r31, r31, 0x4
    rlwinm r0, r0, 0, 20, 20
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r4, 0x0
    bne lbl_800BF234
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF234:
    lwz r0, 0x128(r4)
    addi r31, r31, 0x4
    rlwinm r0, r0, 0, 20, 20
    cntlzw r0, r0
    srwi r0, r0, 5
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r4, 0x0
    bne lbl_800BF268
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF268:
    lwz r0, 0x128(r4)
    addi r31, r31, 0x4
    clrrwi r0, r0, 31
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r4, 0x0
    bne lbl_800BF294
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF294:
    lwz r0, 0x128(r4)
    li r3, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800BF2B4
    lwz r0, 0x2b0(r4)
    cmpwi r0, 0x0
    beq lbl_800BF2B4
    li r3, 0x1
lbl_800BF2B4:
    stw r3, 0x54(r30)
    addi r31, r31, 0x4
    b lbl_800BFB94
    cmplwi r4, 0x0
    bne lbl_800BF2D8
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF2D8:
    lwz r0, 0x128(r4)
    li r3, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800BF304
    lwz r0, 0x2b0(r4)
    cmpwi r0, 0x0
    bne lbl_800BF304
    lwz r0, 0x2ac(r4)
    cmpwi r0, 0x0
    beq lbl_800BF304
    li r3, 0x1
lbl_800BF304:
    stw r3, 0x54(r30)
    addi r31, r31, 0x4
    b lbl_800BFB94
    cmplwi r4, 0x0
    bne lbl_800BF328
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF328:
    lwz r0, 0x128(r4)
    li r3, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800BF348
    lwz r0, 0x2b4(r4)
    cmpwi r0, 0x0
    ble lbl_800BF348
    li r3, 0x1
lbl_800BF348:
    stw r3, 0x54(r30)
    addi r31, r31, 0x4
    b lbl_800BFB94
    cmplwi r4, 0x0
    bne lbl_800BF36C
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF36C:
    lwz r0, 0x24(r4)
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r4, 0x0
    bne lbl_800BF394
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF394:
    lwz r0, 0x128(r4)
    li r3, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800BF3B4
    lwz r0, 0x148(r4)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_800BF3B4
    li r3, 0x1
lbl_800BF3B4:
    stw r3, 0x54(r30)
    addi r31, r31, 0x4
    b lbl_800BFB94
    cmplwi r4, 0x0
    bne lbl_800BF3D8
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF3D8:
    lwz r0, 0x128(r4)
    li r3, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800BF3F8
    lwz r0, 0x148(r4)
    rlwinm. r0, r0, 0, 6, 6
    beq lbl_800BF3F8
    li r3, 0x1
lbl_800BF3F8:
    stw r3, 0x54(r30)
    addi r31, r31, 0x4
    b lbl_800BFB94
    cmplwi r4, 0x0
    bne lbl_800BF41C
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF41C:
    lwz r0, 0x128(r4)
    addi r31, r31, 0x4
    clrlwi r0, r0, 31
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r4, 0x0
    bne lbl_800BF448
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF448:
    lwz r0, 0x128(r4)
    addi r31, r31, 0x4
    rlwinm r0, r0, 0, 27, 27
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r4, 0x0
    bne lbl_800BF474
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF474:
    lwz r0, 0x128(r4)
    addi r31, r31, 0x4
    rlwinm r0, r0, 0, 26, 26
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r4, 0x0
    bne lbl_800BF4A0
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF4A0:
    lwz r0, 0x128(r4)
    li r3, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800BF4BC
    lwz r0, 0x2b4(r4)
    cmpwi r0, 0x0
    ble lbl_800BF4C0
lbl_800BF4BC:
    li r3, 0x1
lbl_800BF4C0:
    stw r3, 0x54(r30)
    addi r31, r31, 0x4
    b lbl_800BFB94
    cmplwi r4, 0x0
    bne lbl_800BF4E4
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF4E4:
    mr r3, r4
    li r4, 0x0
    bl fn_8003F54C
    stw r3, 0x54(r30)
    addi r31, r31, 0x4
    b lbl_800BFB94
    cmplwi r4, 0x0
    bne lbl_800BF514
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF514:
    lwz r0, 0x128(r4)
    li r6, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800BF55C
    lwz r0, 0x2b0(r4)
    cmpwi r0, 0x0
    ble lbl_800BF55C
    lis r3, 0x4
    lwz r5, 0x12c(r4)
    addi r0, r3, 0x80
    and. r0, r5, r0
    bne lbl_800BF55C
    lwz r3, 0x138(r4)
    rlwinm. r0, r3, 0, 1, 1
    beq lbl_800BF55C
    rlwinm. r0, r3, 0, 18, 18
    beq lbl_800BF55C
    li r6, 0x1
lbl_800BF55C:
    stw r6, 0x54(r30)
    addi r31, r31, 0x4
    b lbl_800BFB94
    cmplwi r4, 0x0
    bne lbl_800BF580
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF580:
    lwz r0, 0x128(r4)
    addi r31, r31, 0x4
    rlwinm r0, r0, 0, 14, 15
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r4, 0x0
    bne lbl_800BF5AC
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF5AC:
    lwz r0, 0x12c(r4)
    addi r31, r31, 0x4
    rlwinm r0, r0, 0, 9, 9
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r4, 0x0
    bne lbl_800BF5D8
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF5D8:
    lwz r0, 0x12c(r4)
    addi r31, r31, 0x4
    rlwinm r0, r0, 0, 11, 11
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r4, 0x0
    bne lbl_800BF604
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF604:
    lwz r0, 0x12c(r4)
    addi r31, r31, 0x4
    rlwinm r0, r0, 0, 13, 13
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r4, 0x0
    bne lbl_800BF630
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF630:
    lwz r0, 0x128(r4)
    li r3, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800BF650
    lwz r0, 0x148(r7)
    rlwinm. r0, r0, 0, 17, 17
    beq lbl_800BF650
    li r3, 0x1
lbl_800BF650:
    stw r3, 0x54(r30)
    addi r31, r31, 0x4
    b lbl_800BFB94
    cmplwi r4, 0x0
    bne lbl_800BF674
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF674:
    lwz r0, 0x12c(r4)
    addi r31, r31, 0x4
    rlwinm r0, r0, 0, 23, 23
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r4, 0x0
    bne lbl_800BF6A0
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF6A0:
    lwz r0, 0x12c(r4)
    addi r31, r31, 0x4
    rlwinm r0, r0, 0, 21, 21
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r4, 0x0
    bne lbl_800BF6CC
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF6CC:
    li r0, 0x0
    stw r0, 0x54(r30)
    lwz r0, 0x128(r4)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_800BF718
    lfs f2, 0x1a0(r4)
    lfs f1, 0x1dc(r4)
    lfs f0, 0x174(r4)
    fadds f1, f2, f1
    lfs f3, 0x1e0(r4)
    fsubs f0, f2, f0
    fadds f1, f3, f1
    fabs f2, f0
    fabs f0, f1
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne lbl_800BF718
    li r0, 0x1
    stw r0, 0x54(r30)
lbl_800BF718:
    addi r31, r31, 0x4
    b lbl_800BFB94
    cmplwi r4, 0x0
    bne lbl_800BF738
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF738:
    lwz r4, 0x128(r4)
    li r3, 0x0
    clrrwi. r0, r4, 31
    beq lbl_800BF754
    rlwinm. r0, r4, 0, 12, 12
    beq lbl_800BF754
    li r3, 0x1
lbl_800BF754:
    stw r3, 0x54(r30)
    addi r31, r31, 0x4
    b lbl_800BFB94
    cmplwi r4, 0x0
    bne lbl_800BF778
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF778:
    lwz r0, 0x128(r4)
    li r3, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800BF798
    lwz r0, 0x138(r4)
    clrlwi. r0, r0, 31
    beq lbl_800BF798
    li r3, 0x1
lbl_800BF798:
    stw r3, 0x54(r30)
    addi r31, r31, 0x4
    b lbl_800BFB94
    cmplwi r4, 0x0
    bne lbl_800BF7BC
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF7BC:
    lwz r0, 0x0(r4)
    addi r31, r31, 0x4
    rlwinm r0, r0, 0, 17, 17
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r4, 0x0
    bne lbl_800BF7E8
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF7E8:
    lwz r0, 0x12c(r4)
    addi r31, r31, 0x4
    rlwinm r0, r0, 0, 17, 17
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r4, 0x0
    bne lbl_800BF814
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF814:
    lwz r0, 0x128(r4)
    li r5, 0x0
    andis. r3, r0, 0x9000
    addis r0, r3, 0x7000
    cmplwi r0, 0x0
    bne lbl_800BF83C
    lwz r0, 0x130(r4)
    rlwinm. r0, r0, 0, 17, 17
    beq lbl_800BF83C
    li r5, 0x1
lbl_800BF83C:
    stw r5, 0x54(r30)
    addi r31, r31, 0x4
    b lbl_800BFB94
    cmplwi r4, 0x0
    bne lbl_800BF860
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF860:
    lwz r0, 0x128(r4)
    li r3, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800BF880
    lwz r0, 0x138(r4)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_800BF880
    li r3, 0x1
lbl_800BF880:
    stw r3, 0x54(r30)
    addi r31, r31, 0x4
    b lbl_800BFB94
    cmplwi r4, 0x0
    bne lbl_800BF8A4
    li r0, 0x0
    addi r31, r31, 0x4
    stw r0, 0x54(r30)
    b lbl_800BFB94
lbl_800BF8A4:
    lwz r0, 0x14c(r4)
    addi r31, r31, 0x4
    rlwinm r0, r0, 0, 21, 21
    stw r0, 0x54(r30)
    b lbl_800BFB94
    cmplwi r3, 0x0
    addi r31, r31, 0x4
    beq lbl_800BFB94
    lwz r0, 0x128(r3)
    clrrwi. r0, r0, 31
    beq lbl_800BFB94
    lwz r0, 0x2b0(r3)
    cmpwi r0, 0x0
    bne lbl_800BF8E8
    lwz r0, 0x2ac(r3)
    cmpwi r0, 0x0
    bne lbl_800BFB94
lbl_800BF8E8:
    li r31, 0x0
    b lbl_800BFB94
    cmplwi r3, 0x0
    addi r31, r31, 0x4
    beq lbl_800BFB94
    lwz r0, 0x128(r3)
    clrrwi. r0, r0, 31
    beq lbl_800BFB94
    lwz r0, 0x2b4(r3)
    cmpwi r0, 0x0
    bgt lbl_800BFB94
    li r31, 0x0
    b lbl_800BFB94
    cmplwi r3, 0x0
    addi r31, r31, 0x4
    beq lbl_800BFB94
    lwz r0, 0x128(r3)
    clrrwi. r0, r0, 31
    beq lbl_800BFB94
    li r31, 0x0
    b lbl_800BFB94
    cmplwi r3, 0x0
    addi r31, r31, 0x4
    beq lbl_800BFB94
    lwz r0, 0x128(r3)
    clrrwi. r0, r0, 31
    beq lbl_800BFB94
    lwz r0, 0x148(r3)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_800BFB94
    li r31, 0x0
    b lbl_800BFB94
    cmplwi r3, 0x0
    addi r31, r31, 0x4
    beq lbl_800BFB94
    lwz r0, 0x128(r3)
    clrrwi. r0, r0, 31
    beq lbl_800BFB94
    lwz r0, 0x148(r3)
    rlwinm. r0, r0, 0, 17, 17
    bne lbl_800BFB94
    li r31, 0x0
    b lbl_800BFB94
    addi r31, r31, 0x4
    b lbl_800BFB94
    cmplwi r3, 0x0
    addi r31, r31, 0x4
    beq lbl_800BFB94
    lwz r0, 0x128(r3)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_800BFB94
    lwz r0, 0x12c(r3)
    rlwinm. r0, r0, 0, 23, 23
    bne lbl_800BFB94
    li r31, 0x0
    b lbl_800BFB94
    cmplwi r3, 0x0
    addi r31, r31, 0x4
    beq lbl_800BFB94
    lwz r0, 0x128(r3)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_800BFB94
    li r31, 0x0
    b lbl_800BFB94
    cmplwi r3, 0x0
    addi r31, r31, 0x4
    beq lbl_800BFB94
    lwz r0, 0x128(r3)
    clrrwi. r0, r0, 31
    bne lbl_800BFB94
    li r31, 0x0
    b lbl_800BFB94
    cmplwi r3, 0x0
    addi r31, r31, 0x4
    beq lbl_800BFB94
    lwz r0, 0x12c(r3)
    rlwinm. r0, r0, 0, 17, 17
    bne lbl_800BFB94
    li r31, 0x0
    b lbl_800BFB94
    cmplwi r4, 0x0
    addi r31, r31, 0x4
    beq lbl_800BFB94
    lwz r0, 0x128(r4)
    clrrwi. r0, r0, 31
    beq lbl_800BFB94
    lwz r0, 0x2b0(r4)
    cmpwi r0, 0x0
    bne lbl_800BFA58
    lwz r0, 0x2ac(r4)
    cmpwi r0, 0x0
    bne lbl_800BFB94
lbl_800BFA58:
    li r31, 0x0
    b lbl_800BFB94
    cmplwi r4, 0x0
    addi r31, r31, 0x4
    beq lbl_800BFB94
    lwz r0, 0x128(r4)
    clrrwi. r0, r0, 31
    beq lbl_800BFB94
    lwz r0, 0x2b4(r4)
    cmpwi r0, 0x0
    bgt lbl_800BFB94
    li r31, 0x0
    b lbl_800BFB94
    cmplwi r4, 0x0
    addi r31, r31, 0x4
    beq lbl_800BFB94
    lwz r0, 0x128(r4)
    clrrwi. r0, r0, 31
    beq lbl_800BFB94
    li r31, 0x0
    b lbl_800BFB94
    cmplwi r4, 0x0
    addi r31, r31, 0x4
    beq lbl_800BFB94
    lwz r0, 0x128(r4)
    clrrwi. r0, r0, 31
    beq lbl_800BFB94
    lwz r0, 0x148(r4)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_800BFB94
    li r31, 0x0
    b lbl_800BFB94
    cmplwi r4, 0x0
    addi r31, r31, 0x4
    beq lbl_800BFB94
    lwz r0, 0x128(r4)
    clrrwi. r0, r0, 31
    beq lbl_800BFB94
    lwz r0, 0x148(r4)
    rlwinm. r0, r0, 0, 17, 17
    bne lbl_800BFB94
    li r31, 0x0
    b lbl_800BFB94
    addi r31, r31, 0x4
    b lbl_800BFB94
    cmplwi r4, 0x0
    addi r31, r31, 0x4
    beq lbl_800BFB94
    lwz r0, 0x128(r4)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_800BFB94
    lwz r0, 0x12c(r4)
    rlwinm. r0, r0, 0, 23, 23
    bne lbl_800BFB94
    li r31, 0x0
    b lbl_800BFB94
    cmplwi r4, 0x0
    addi r31, r31, 0x4
    beq lbl_800BFB94
    lwz r0, 0x128(r4)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_800BFB94
    li r31, 0x0
    b lbl_800BFB94
    cmplwi r4, 0x0
    addi r31, r31, 0x4
    beq lbl_800BFB94
    lwz r0, 0x128(r4)
    clrrwi. r0, r0, 31
    bne lbl_800BFB94
    li r31, 0x0
    b lbl_800BFB94
    cmplwi r4, 0x0
    addi r31, r31, 0x4
    beq lbl_800BFB94
    lwz r0, 0x12c(r4)
    rlwinm. r0, r0, 0, 17, 17
    bne lbl_800BFB94
    li r31, 0x0
lbl_800BFB94:
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm seqw* seq_opcode_group_5B(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    stw r30, 0x38(r1)
    mr r30, r5
    stw r29, 0x34(r1)
    mr r29, r4
    lwz r6, 0x0(r30)
    lwz r5, 0x14(r3)
    extrwi r0, r6, 8, 8
    lwz r7, 0x18(r3)
    cmpwi r0, 0x14
    lwz r31, 0x38(r5)
    beq lbl_800BFED8
    bge lbl_800BFC30
    cmpwi r0, 0x10
    beq lbl_800BFD50
    bge lbl_800BFC20
    cmpwi r0, 0x1
    beq lbl_800BFCC4
    bge lbl_800BFC14
    cmpwi r0, 0x0
    bge lbl_800BFC6C
    b lbl_800C0268
lbl_800BFC14:
    cmpwi r0, 0x3
    bge lbl_800C0268
    b lbl_800BFD44
lbl_800BFC20:
    cmpwi r0, 0x12
    beq lbl_800BFE5C
    bge lbl_800BFE70
    b lbl_800BFDB8
lbl_800BFC30:
    cmpwi r0, 0x80
    beq lbl_800BFF90
    bge lbl_800BFC54
    cmpwi r0, 0x40
    beq lbl_800BFF88
    bge lbl_800C0268
    cmpwi r0, 0x16
    bge lbl_800C0268
    b lbl_800BFF4C
lbl_800BFC54:
    cmpwi r0, 0x83
    beq lbl_800C014C
    bge lbl_800C0268
    cmpwi r0, 0x82
    bge lbl_800C0114
    b lbl_800C0070
lbl_800BFC6C:
    lwz r3, 0x0(r7)
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_800BFCB4
    rlwinm. r0, r3, 0, 28, 28
    bne lbl_800BFC94
    ori r3, r3, 0x8
    li r0, 0x1
    stw r3, 0x0(r7)
    stw r0, 0x54(r29)
    b lbl_800BFCA4
lbl_800BFC94:
    rlwinm r3, r3, 0, 29, 27
    li r0, -0x1
    stw r3, 0x0(r7)
    stw r0, 0x54(r29)
lbl_800BFCA4:
    lwz r0, 0x0(r7)
    rlwinm r0, r0, 0, 28, 26
    stw r0, 0x0(r7)
    b lbl_800BFCBC
lbl_800BFCB4:
    li r0, 0x0
    stw r0, 0x54(r29)
lbl_800BFCBC:
    addi r30, r30, 0x4
    b lbl_800C0268
lbl_800BFCC4:
    lwz r0, 0x54(r29)
    mr r4, r30
    cmpwi r0, 0x0
    ble lbl_800BFCF4
    lwz r3, 0x4(r30)
    cmplwi r3, 0x0
    beq lbl_800BFCEC
    lwz r0, 0x5c(r5)
    add r30, r0, r3
    b lbl_800BFD34
lbl_800BFCEC:
    li r30, 0x0
    b lbl_800BFD34
lbl_800BFCF4:
    bge lbl_800BFD18
    lwz r3, 0xc(r30)
    cmplwi r3, 0x0
    beq lbl_800BFD10
    lwz r0, 0x5c(r5)
    add r30, r0, r3
    b lbl_800BFD34
lbl_800BFD10:
    li r30, 0x0
    b lbl_800BFD34
lbl_800BFD18:
    lwz r3, 0x8(r30)
    cmplwi r3, 0x0
    beq lbl_800BFD30
    lwz r0, 0x5c(r5)
    add r30, r0, r3
    b lbl_800BFD34
lbl_800BFD30:
    li r30, 0x0
lbl_800BFD34:
    cmplwi r30, 0x0
    bne lbl_800C0268
    addi r30, r4, 0x10
    b lbl_800C0268
lbl_800BFD44:
    bl fn_800BC6D8
    addi r30, r30, 0x4
    b lbl_800C0268
lbl_800BFD50:
    mr r6, r30
    addi r5, r1, 0x8
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x8(r1)
    mr r30, r3
    lfd f1, lbl_802798E8(r2)
    lfs f0, 0x0(r4)
    lfs f2, lbl_80277230(r13)
    fmul f3, f1, f0
    lfs f1, lbl_802798F0(r2)
    frsp f3, f3
    fsubs f0, f2, f3
    fcmpo cr0, f0, f1
    ble lbl_800BFD94
    li r0, 0x1
    stw r0, 0x54(r29)
    b lbl_800C0268
lbl_800BFD94:
    fsubs f0, f3, f2
    fcmpo cr0, f0, f1
    ble lbl_800BFDAC
    li r0, -0x1
    stw r0, 0x54(r29)
    b lbl_800C0268
lbl_800BFDAC:
    li r0, 0x0
    stw r0, 0x54(r29)
    b lbl_800C0268
lbl_800BFDB8:
    mr r6, r30
    addi r5, r1, 0x8
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r5, lbl_80277244(r13)
    lis r4, 0x4330
    lwz r0, lbl_80277250(r13)
    mr r30, r3
    xoris r5, r5, 0x8000
    stw r4, 0x10(r1)
    xoris r0, r0, 0x8000
    lfd f3, lbl_802798A8(r2)
    stw r5, 0x14(r1)
    lfs f4, lbl_8027989C(r2)
    lfd f0, 0x10(r1)
    stw r0, 0x1c(r1)
    fsubs f2, f0, f3
    lfs f0, lbl_80279898(r2)
    stw r4, 0x18(r1)
    lfd f1, 0x18(r1)
    fmuls f2, f4, f2
    fsubs f1, f1, f3
    fmuls f1, f4, f1
    fsubs f1, f2, f1
    fabs f1, f1
    frsp f1, f1
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_800BFE30
    lfs f0, lbl_80279894(r2)
    fsubs f1, f0, f1
lbl_800BFE30:
    lwz r3, 0x8(r1)
    lfs f0, 0x0(r3)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_800BFE50
    li r0, 0x1
    stw r0, 0x54(r29)
    b lbl_800C0268
lbl_800BFE50:
    li r0, 0x0
    stw r0, 0x54(r29)
    b lbl_800C0268
lbl_800BFE5C:
    mr r6, r30
    addi r5, r1, 0x8
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    mr r30, r3
    b lbl_800C0268
lbl_800BFE70:
    mr r6, r30
    addi r5, r1, 0x8
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x8(r1)
    mr r30, r3
    lfd f1, lbl_802798E8(r2)
    lfs f0, 0x0(r4)
    lfs f3, 0x1c4(r31)
    fmul f2, f1, f0
    lfs f1, lbl_802798F0(r2)
    frsp f2, f2
    fsubs f0, f3, f2
    fcmpo cr0, f0, f1
    ble lbl_800BFEB4
    li r0, 0x1
    stw r0, 0x54(r29)
    b lbl_800C0268
lbl_800BFEB4:
    fsubs f0, f2, f3
    fcmpo cr0, f0, f1
    ble lbl_800BFECC
    li r0, -0x1
    stw r0, 0x54(r29)
    b lbl_800C0268
lbl_800BFECC:
    li r0, 0x0
    stw r0, 0x54(r29)
    b lbl_800C0268
lbl_800BFED8:
    lwz r4, 0x974(r31)
    lis r3, 0x4330
    lwz r0, 0x27c(r31)
    clrlwi r5, r6, 16
    lwz r4, 0x4(r4)
    addi r30, r30, 0x4
    xoris r0, r0, 0x8000
    stw r3, 0x18(r1)
    lwz r4, 0x0(r4)
    stw r0, 0x14(r1)
    lwz r4, 0x260(r4)
    lfd f2, lbl_802798A8(r2)
    xoris r0, r4, 0x8000
    stw r3, 0x10(r1)
    lfs f3, lbl_802798F4(r2)
    stw r0, 0x1c(r1)
    lfd f0, 0x18(r1)
    fsubs f1, f0, f2
    lfd f0, 0x10(r1)
    fsubs f0, f0, f2
    fmuls f1, f3, f1
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r0, 0x24(r1)
    subfic r0, r0, 0x64
    subf r0, r5, r0
    stw r0, 0x54(r29)
    b lbl_800C0268
lbl_800BFF4C:
    lwz r3, 0x974(r31)
    lwz r3, 0x4(r3)
    lwz r3, 0x0(r3)
    lwz r0, 0x128(r3)
    clrrwi. r0, r0, 31
    beq lbl_800BFF74
    li r0, 0x1
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800BFF80
lbl_800BFF74:
    li r0, 0x0
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
lbl_800BFF80:
    addi r30, r30, 0x4
    b lbl_800C0268
lbl_800BFF88:
    addi r30, r30, 0x4
    b lbl_800C0268
lbl_800BFF90:
    lwz r4, lbl_8027723C(r13)
    lis r0, 0x4330
    lwz r3, lbl_80277240(r13)
    stw r0, 0x20(r1)
    subf r0, r4, r3
    lfd f2, lbl_802798A8(r2)
    xoris r0, r0, 0x8000
    lfs f3, lbl_8027989C(r2)
    stw r0, 0x24(r1)
    lfs f0, lbl_80279898(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f2, f3, f1
    fabs f1, f2
    frsp f3, f1
    fcmpo cr0, f3, f0
    cror eq, gt, eq
    bne lbl_800BFFE4
    lfs f0, lbl_80279894(r2)
    fneg f2, f2
    fsubs f3, f0, f3
lbl_800BFFE4:
    lwz r3, 0x0(r30)
    lis r0, 0x4330
    stw r0, 0x20(r1)
    clrlwi r0, r3, 16
    lfd f1, lbl_80279900(r2)
    stw r0, 0x24(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f1
    fcmpo cr0, f3, f0
    ble lbl_800C0060
    lhz r0, 0x3be(r31)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_800C003C
    lfs f0, lbl_802798B0(r2)
    fcmpo cr0, f2, f0
    bge lbl_800C0030
    li r0, 0x1
    stw r0, 0x54(r29)
    b lbl_800C0068
lbl_800C0030:
    li r0, -0x1
    stw r0, 0x54(r29)
    b lbl_800C0068
lbl_800C003C:
    lfs f0, lbl_802798B0(r2)
    fcmpo cr0, f2, f0
    bge lbl_800C0054
    li r0, -0x1
    stw r0, 0x54(r29)
    b lbl_800C0068
lbl_800C0054:
    li r0, 0x1
    stw r0, 0x54(r29)
    b lbl_800C0068
lbl_800C0060:
    li r0, 0x0
    stw r0, 0x54(r29)
lbl_800C0068:
    addi r30, r30, 0x4
    b lbl_800C0268
lbl_800C0070:
    mr r6, r30
    addi r5, r1, 0x8
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r5, lbl_8027723C(r13)
    lis r4, 0x4330
    lwz r0, lbl_80277240(r13)
    mr r30, r3
    xoris r5, r5, 0x8000
    stw r4, 0x20(r1)
    xoris r0, r0, 0x8000
    lfd f3, lbl_802798A8(r2)
    stw r5, 0x24(r1)
    lfs f4, lbl_8027989C(r2)
    lfd f0, 0x20(r1)
    stw r0, 0x1c(r1)
    fsubs f2, f0, f3
    lfs f0, lbl_80279898(r2)
    stw r4, 0x18(r1)
    lfd f1, 0x18(r1)
    fmuls f2, f4, f2
    fsubs f1, f1, f3
    fmuls f1, f4, f1
    fsubs f1, f2, f1
    fabs f1, f1
    frsp f1, f1
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_800C00E8
    lfs f0, lbl_80279894(r2)
    fsubs f1, f0, f1
lbl_800C00E8:
    lwz r3, 0x8(r1)
    lfs f0, 0x0(r3)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_800C0108
    li r0, 0x1
    stw r0, 0x54(r29)
    b lbl_800C0268
lbl_800C0108:
    li r0, 0x0
    stw r0, 0x54(r29)
    b lbl_800C0268
lbl_800C0114:
    lwz r3, 0x974(r31)
    lfs f1, 0x1c4(r31)
    lwz r3, 0x4(r3)
    lwz r3, 0x0(r3)
    lfs f0, 0x1c4(r3)
    fcmpo cr0, f1, f0
    bge lbl_800C013C
    li r0, 0x1
    stw r0, 0x54(r29)
    b lbl_800C0144
lbl_800C013C:
    li r0, 0x0
    stw r0, 0x54(r29)
lbl_800C0144:
    addi r30, r30, 0x4
    b lbl_800C0268
lbl_800C014C:
    lwz r4, lbl_8027723C(r13)
    lis r0, 0x4330
    lwz r3, lbl_80277240(r13)
    stw r0, 0x20(r1)
    subf r0, r4, r3
    lfd f2, lbl_802798A8(r2)
    xoris r0, r0, 0x8000
    lfs f3, lbl_8027989C(r2)
    stw r0, 0x24(r1)
    lfs f0, lbl_80279898(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f3, f3, f1
    fabs f1, f3
    frsp f4, f1
    fcmpo cr0, f4, f0
    cror eq, gt, eq
    bne lbl_800C019C
    lfs f0, lbl_80279894(r2)
    fsubs f4, f0, f4
lbl_800C019C:
    lfs f1, 0x1c4(r31)
    lis r0, 0x4330
    lfs f0, lbl_802798F8(r2)
    lwz r3, 0x0(r30)
    fdivs f5, f1, f0
    lwz r4, 0x4(r30)
    clrlwi r3, r3, 16
    stw r0, 0x18(r1)
    lfd f2, lbl_80279900(r2)
    stw r3, 0x1c(r1)
    lfd f0, 0x18(r1)
    stw r4, 0x14(r1)
    fsubs f1, f0, f2
    stw r0, 0x10(r1)
    lfd f0, 0x10(r1)
    fsubs f1, f1, f5
    fsubs f0, f0, f2
    fcmpo cr0, f1, f0
    bge lbl_800C01F8
    stw r4, 0x2c(r1)
    stw r0, 0x28(r1)
    lfd f0, 0x28(r1)
    fsubs f1, f0, f2
lbl_800C01F8:
    fcmpo cr0, f4, f1
    cror eq, lt, eq
    bne lbl_800C0214
    li r0, 0x0
    addi r30, r30, 0x8
    stw r0, 0x54(r29)
    b lbl_800C0268
lbl_800C0214:
    lhz r0, 0x3be(r31)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_800C0244
    lfs f0, lbl_802798B0(r2)
    fcmpo cr0, f3, f0
    bge lbl_800C0238
    li r0, 0x1
    stw r0, 0x54(r29)
    b lbl_800C0264
lbl_800C0238:
    li r0, -0x1
    stw r0, 0x54(r29)
    b lbl_800C0264
lbl_800C0244:
    lfs f0, lbl_802798B0(r2)
    fcmpo cr0, f3, f0
    bge lbl_800C025C
    li r0, -0x1
    stw r0, 0x54(r29)
    b lbl_800C0264
lbl_800C025C:
    li r0, 0x1
    stw r0, 0x54(r29)
lbl_800C0264:
    addi r30, r30, 0x8
lbl_800C0268:
    lwz r0, 0x44(r1)
    mr r3, r30
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    lwz r29, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm seqw* seq_opcode_group_26(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0xf0(r1)
    mflr r0
    stw r0, 0xf4(r1)
    stfd f31, 0xe0(r1)
    psq_st f31, 0xe8(r1), 0, 0
    stfd f30, 0xd0(r1)
    psq_st f30, 0xd8(r1), 0, 0
    stmw r17, 0x94(r1)
    mr r30, r5
    lwz r5, 0x14(r3)
    lwz r24, 0x0(r30)
    mr r28, r3
    lwz r31, 0x38(r5)
    mr r29, r4
    extrwi r0, r24, 8, 8
    lwz r26, 0x18(r3)
    lwz r6, 0x40(r31)
    cmplwi r0, 0xfa
    addi r23, r26, 0x64
    mr r27, r6
    bgt lbl_800C42AC
    lis r5, jumptable_8020FA74@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020FA74@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    lwz r0, 0x54(r29)
    mr r17, r30
    cmpwi r0, 0x0
    bne lbl_800C0324
    lwz r4, 0x4(r30)
    cmplwi r4, 0x0
    beq lbl_800C031C
    bl fn_800B0310
    mr r30, r3
    b lbl_800C0340
lbl_800C031C:
    li r30, 0x0
    b lbl_800C0340
lbl_800C0324:
    lwz r4, 0x8(r30)
    cmplwi r4, 0x0
    beq lbl_800C033C
    bl fn_800B0310
    mr r30, r3
    b lbl_800C0340
lbl_800C033C:
    li r30, 0x0
lbl_800C0340:
    cmplwi r30, 0x0
    bne lbl_800C42AC
    addi r30, r17, 0xc
    b lbl_800C42AC
    lwz r0, 0x54(r29)
    mr r17, r30
    cmpwi r0, 0x0
    ble lbl_800C0380
    lwz r4, 0x4(r30)
    cmplwi r4, 0x0
    beq lbl_800C0378
    bl fn_800B0310
    mr r30, r3
    b lbl_800C03C0
lbl_800C0378:
    li r30, 0x0
    b lbl_800C03C0
lbl_800C0380:
    bge lbl_800C03A4
    lwz r4, 0xc(r30)
    cmplwi r4, 0x0
    beq lbl_800C039C
    bl fn_800B0310
    mr r30, r3
    b lbl_800C03C0
lbl_800C039C:
    li r30, 0x0
    b lbl_800C03C0
lbl_800C03A4:
    lwz r4, 0x8(r30)
    cmplwi r4, 0x0
    beq lbl_800C03BC
    bl fn_800B0310
    mr r30, r3
    b lbl_800C03C0
lbl_800C03BC:
    li r30, 0x0
lbl_800C03C0:
    cmplwi r30, 0x0
    bne lbl_800C42AC
    addi r30, r17, 0x10
    b lbl_800C42AC
    extrwi. r25, r24, 8, 16
    li r4, 0x0
    li r5, 0x0
    addi r30, r30, 0x4
    ble lbl_800C04C4
    cmpwi r25, 0x8
    subi r6, r25, 0x8
    ble lbl_800C0494
    addi r0, r6, 0x7
    mr r3, r30
    srwi r0, r0, 3
    mtctr r0
    cmpwi r6, 0x0
    ble lbl_800C0494
lbl_800C0408:
    lwz r7, 0x0(r3)
    addi r4, r4, 0x8
    lwz r6, 0x8(r3)
    lwz r0, 0x10(r3)
    extrwi r7, r7, 8, 16
    mulli r12, r7, 0xa
    extrwi r11, r6, 8, 16
    extrwi r10, r0, 8, 16
    lwz r9, 0x18(r3)
    lwz r8, 0x20(r3)
    lwz r7, 0x28(r3)
    extrwi r9, r9, 8, 16
    lwz r6, 0x30(r3)
    lwz r0, 0x38(r3)
    extrwi r8, r8, 8, 16
    extrwi r7, r7, 8, 16
    extrwi r6, r6, 8, 16
    extrwi r0, r0, 8, 16
    add r5, r5, r12
    mulli r11, r11, 0xa
    addi r3, r3, 0x40
    mulli r10, r10, 0xa
    add r5, r5, r11
    mulli r9, r9, 0xa
    add r5, r5, r10
    mulli r8, r8, 0xa
    add r5, r5, r9
    mulli r7, r7, 0xa
    add r5, r5, r8
    mulli r6, r6, 0xa
    add r5, r5, r7
    mulli r0, r0, 0xa
    add r5, r5, r6
    add r5, r5, r0
    bdnz lbl_800C0408
lbl_800C0494:
    slwi r3, r4, 3
    subf r0, r4, r25
    add r3, r30, r3
    mtctr r0
    cmpw r4, r25
    bge lbl_800C04C4
lbl_800C04AC:
    lwz r0, 0x0(r3)
    addi r3, r3, 0x8
    extrwi r0, r0, 8, 16
    mulli r0, r0, 0xa
    add r5, r5, r0
    bdnz lbl_800C04AC
lbl_800C04C4:
    mr r3, r26
    li r4, 0x0
    bl fn_8002C794
    mr r4, r30
    li r5, 0x0
    b lbl_800C04E4
lbl_800C04DC:
    addi r4, r4, 0x8
    addi r5, r5, 0x1
lbl_800C04E4:
    lwz r0, 0x0(r4)
    extrwi r0, r0, 8, 16
    mulli r0, r0, 0xa
    subf. r3, r0, r3
    bge lbl_800C04DC
    slwi r0, r5, 3
    add r3, r30, r0
    lwz r4, 0x4(r3)
    cmplwi r4, 0x0
    beq lbl_800C051C
    mr r3, r28
    bl fn_800B0310
    mr r30, r3
    b lbl_800C42AC
lbl_800C051C:
    slwi r0, r25, 3
    add r30, r30, r0
    b lbl_800C42AC
    extrwi. r17, r24, 8, 16
    addi r30, r30, 0x4
    mr r4, r30
    li r18, 0x0
    mtctr r17
    ble lbl_800C0590
lbl_800C0540:
    lwz r0, 0x0(r4)
    lwz r3, 0x980(r31)
    extrwi r0, r0, 8, 16
    cmpw r3, r0
    bgt lbl_800C0584
    slwi r0, r18, 3
    add r3, r30, r0
    lwz r4, 0x4(r3)
    cmplwi r4, 0x0
    beq lbl_800C0578
    mr r3, r28
    bl fn_800B0310
    mr r30, r3
    b lbl_800C0590
lbl_800C0578:
    slwi r0, r17, 3
    add r30, r30, r0
    b lbl_800C0590
lbl_800C0584:
    addi r4, r4, 0x8
    addi r18, r18, 0x1
    bdnz lbl_800C0540
lbl_800C0590:
    cmpw r18, r17
    bne lbl_800C42AC
    slwi r0, r17, 3
    add r30, r30, r0
    b lbl_800C42AC
    addi r30, r30, 0x4
    extrwi r25, r24, 8, 16
    mr r17, r30
    li r19, 0x0
    li r18, 0x0
    b lbl_800C0628
lbl_800C05BC:
    lwz r0, 0x0(r17)
    clrlwi r0, r0, 24
    cmpwi r0, 0x8
    beq lbl_800C05F8
    bge lbl_800C05DC
    cmpwi r0, 0x4
    beq lbl_800C05EC
    b lbl_800C05E4
lbl_800C05DC:
    cmpwi r0, 0x10
    beq lbl_800C0604
lbl_800C05E4:
    li r3, 0x0
    b lbl_800C060C
lbl_800C05EC:
    lwz r0, 0x980(r31)
    srawi r3, r0, 6
    b lbl_800C060C
lbl_800C05F8:
    lwz r0, 0x980(r31)
    srawi r3, r0, 5
    b lbl_800C060C
lbl_800C0604:
    mr r3, r31
    bl fn_800C430C
lbl_800C060C:
    lwz r0, 0x0(r17)
    addi r17, r17, 0x8
    addi r19, r19, 0x1
    extrwi r0, r0, 8, 16
    add r0, r3, r0
    mulli r0, r0, 0xa
    add r18, r18, r0
lbl_800C0628:
    cmpw r19, r25
    blt lbl_800C05BC
    mr r3, r26
    mr r5, r18
    li r4, 0x0
    bl fn_8002C794
    mr r17, r30
    mr r19, r3
    li r18, 0x0
lbl_800C064C:
    lwz r0, 0x0(r17)
    clrlwi r0, r0, 24
    cmpwi r0, 0x8
    beq lbl_800C0688
    bge lbl_800C066C
    cmpwi r0, 0x4
    beq lbl_800C067C
    b lbl_800C0674
lbl_800C066C:
    cmpwi r0, 0x10
    beq lbl_800C0694
lbl_800C0674:
    li r3, 0x0
    b lbl_800C069C
lbl_800C067C:
    lwz r0, 0x980(r31)
    srawi r3, r0, 6
    b lbl_800C069C
lbl_800C0688:
    lwz r0, 0x980(r31)
    srawi r3, r0, 5
    b lbl_800C069C
lbl_800C0694:
    mr r3, r31
    bl fn_800C430C
lbl_800C069C:
    lwz r0, 0x0(r17)
    addi r17, r17, 0x8
    addi r18, r18, 0x1
    extrwi r0, r0, 8, 16
    add r0, r3, r0
    mulli r0, r0, 0xa
    subf. r19, r0, r19
    bge lbl_800C064C
    subi r0, r18, 0x1
    slwi r0, r0, 3
    add r3, r30, r0
    lwz r4, 0x4(r3)
    cmplwi r4, 0x0
    beq lbl_800C06E4
    mr r3, r28
    bl fn_800B0310
    mr r30, r3
    b lbl_800C42AC
lbl_800C06E4:
    slwi r0, r25, 3
    add r30, r30, r0
    b lbl_800C42AC
    lwz r0, 0x980(r31)
    extrwi r25, r24, 8, 16
    addi r30, r30, 0x4
    subfic r24, r0, 0xff
    cmpwi r24, 0x0
    bge lbl_800C070C
    li r24, 0x0
lbl_800C070C:
    cmpwi r25, 0x0
    li r4, 0x0
    li r5, 0x0
    ble lbl_800C0820
    cmpwi r25, 0x8
    subi r6, r25, 0x8
    ble lbl_800C07EC
    addi r0, r6, 0x7
    mr r3, r30
    srwi r0, r0, 3
    mtctr r0
    cmpwi r6, 0x0
    ble lbl_800C07EC
lbl_800C0740:
    lwz r6, 0x0(r3)
    addi r4, r4, 0x8
    lwz r0, 0x8(r3)
    lwz r11, 0x10(r3)
    extrwi r6, r6, 8, 16
    lwz r10, 0x18(r3)
    add r7, r24, r6
    extrwi r6, r0, 8, 16
    lwz r9, 0x20(r3)
    slwi r0, r7, 3
    extrwi r11, r11, 8, 16
    add r12, r24, r6
    lwz r8, 0x28(r3)
    add r11, r24, r11
    extrwi r10, r10, 8, 16
    add r5, r5, r0
    slwi r0, r12, 3
    lwz r7, 0x30(r3)
    extrwi r9, r9, 8, 16
    lwz r6, 0x38(r3)
    add r9, r24, r9
    extrwi r8, r8, 8, 16
    extrwi r7, r7, 8, 16
    add r7, r24, r7
    extrwi r6, r6, 8, 16
    add r10, r24, r10
    add r5, r5, r0
    slwi r11, r11, 3
    add r8, r24, r8
    slwi r0, r10, 3
    slwi r9, r9, 3
    add r5, r5, r11
    add r6, r24, r6
    add r5, r5, r0
    slwi r0, r8, 3
    add r5, r5, r9
    slwi r7, r7, 3
    add r5, r5, r0
    slwi r0, r6, 3
    add r5, r5, r7
    addi r3, r3, 0x40
    add r5, r5, r0
    bdnz lbl_800C0740
lbl_800C07EC:
    slwi r3, r4, 3
    subf r0, r4, r25
    add r3, r30, r3
    mtctr r0
    cmpw r4, r25
    bge lbl_800C0820
lbl_800C0804:
    lwz r0, 0x0(r3)
    addi r3, r3, 0x8
    extrwi r0, r0, 8, 16
    add r0, r24, r0
    slwi r0, r0, 3
    add r5, r5, r0
    bdnz lbl_800C0804
lbl_800C0820:
    mr r3, r26
    li r4, 0x0
    bl fn_8002C794
    mr r4, r30
    li r5, 0x0
lbl_800C0834:
    lwz r0, 0x0(r4)
    addi r4, r4, 0x8
    addi r5, r5, 0x1
    extrwi r0, r0, 8, 16
    add r0, r24, r0
    slwi r0, r0, 3
    subf. r3, r0, r3
    bge lbl_800C0834
    subi r0, r5, 0x1
    slwi r0, r0, 3
    add r3, r30, r0
    lwz r4, 0x4(r3)
    cmplwi r4, 0x0
    beq lbl_800C087C
    mr r3, r28
    bl fn_800B0310
    mr r30, r3
    b lbl_800C42AC
lbl_800C087C:
    slwi r0, r25, 3
    add r30, r30, r0
    b lbl_800C42AC
    lwz r0, 0x54(r29)
    cmpwi r0, 0x0
    bne lbl_800C08C4
    mr r3, r29
    addi r4, r30, 0xc
    bl fn_800B02F8
    lwz r4, 0x4(r30)
    cmplwi r4, 0x0
    beq lbl_800C08BC
    mr r3, r28
    bl fn_800B0310
    mr r30, r3
    b lbl_800C08F0
lbl_800C08BC:
    li r30, 0x0
    b lbl_800C08F0
lbl_800C08C4:
    mr r3, r29
    addi r4, r30, 0xc
    bl fn_800B02F8
    lwz r4, 0x8(r30)
    cmplwi r4, 0x0
    beq lbl_800C08EC
    mr r3, r28
    bl fn_800B0310
    mr r30, r3
    b lbl_800C08F0
lbl_800C08EC:
    li r30, 0x0
lbl_800C08F0:
    cmplwi r30, 0x0
    bne lbl_800C42AC
    mr r3, r29
    bl fn_800C42F4
    mr r30, r3
    b lbl_800C42AC
    lwz r0, 0x54(r29)
    cmpwi r0, 0x0
    ble lbl_800C0944
    mr r3, r29
    addi r4, r30, 0x10
    bl fn_800B02F8
    lwz r4, 0x4(r30)
    cmplwi r4, 0x0
    beq lbl_800C093C
    mr r3, r28
    bl fn_800B0310
    mr r30, r3
    b lbl_800C09A4
lbl_800C093C:
    li r30, 0x0
    b lbl_800C09A4
lbl_800C0944:
    bge lbl_800C0978
    mr r3, r29
    addi r4, r30, 0x10
    bl fn_800B02F8
    lwz r4, 0xc(r30)
    cmplwi r4, 0x0
    beq lbl_800C0970
    mr r3, r28
    bl fn_800B0310
    mr r30, r3
    b lbl_800C09A4
lbl_800C0970:
    li r30, 0x0
    b lbl_800C09A4
lbl_800C0978:
    mr r3, r29
    addi r4, r30, 0x10
    bl fn_800B02F8
    lwz r4, 0x8(r30)
    cmplwi r4, 0x0
    beq lbl_800C09A0
    mr r3, r28
    bl fn_800B0310
    mr r30, r3
    b lbl_800C09A4
lbl_800C09A0:
    li r30, 0x0
lbl_800C09A4:
    cmplwi r30, 0x0
    bne lbl_800C42AC
    mr r3, r29
    bl fn_800C42F4
    mr r30, r3
    b lbl_800C42AC
    extrwi. r25, r24, 8, 16
    li r4, 0x0
    li r5, 0x0
    ble lbl_800C0AAC
    cmpwi r25, 0x8
    subi r6, r25, 0x8
    ble lbl_800C0A7C
    addi r0, r6, 0x7
    mr r3, r30
    srwi r0, r0, 3
    mtctr r0
    cmpwi r6, 0x0
    ble lbl_800C0A7C
lbl_800C09F0:
    lwz r7, 0x4(r3)
    addi r4, r4, 0x8
    lwz r6, 0xc(r3)
    lwz r0, 0x14(r3)
    extrwi r7, r7, 8, 16
    mulli r12, r7, 0xa
    extrwi r11, r6, 8, 16
    extrwi r10, r0, 8, 16
    lwz r9, 0x1c(r3)
    lwz r8, 0x24(r3)
    lwz r7, 0x2c(r3)
    extrwi r9, r9, 8, 16
    lwz r6, 0x34(r3)
    lwz r0, 0x3c(r3)
    extrwi r8, r8, 8, 16
    extrwi r7, r7, 8, 16
    extrwi r6, r6, 8, 16
    extrwi r0, r0, 8, 16
    add r5, r5, r12
    mulli r11, r11, 0xa
    addi r3, r3, 0x40
    mulli r10, r10, 0xa
    add r5, r5, r11
    mulli r9, r9, 0xa
    add r5, r5, r10
    mulli r8, r8, 0xa
    add r5, r5, r9
    mulli r7, r7, 0xa
    add r5, r5, r8
    mulli r6, r6, 0xa
    add r5, r5, r7
    mulli r0, r0, 0xa
    add r5, r5, r6
    add r5, r5, r0
    bdnz lbl_800C09F0
lbl_800C0A7C:
    slwi r3, r4, 3
    subf r0, r4, r25
    add r3, r30, r3
    mtctr r0
    cmpw r4, r25
    bge lbl_800C0AAC
lbl_800C0A94:
    lwz r0, 0x4(r3)
    addi r3, r3, 0x8
    extrwi r0, r0, 8, 16
    mulli r0, r0, 0xa
    add r5, r5, r0
    bdnz lbl_800C0A94
lbl_800C0AAC:
    mr r3, r26
    li r4, 0x0
    bl fn_8002C794
    mr r4, r30
    li r17, 0x0
    b lbl_800C0ACC
lbl_800C0AC4:
    addi r4, r4, 0x8
    addi r17, r17, 0x1
lbl_800C0ACC:
    lwz r0, 0x4(r4)
    extrwi r0, r0, 8, 16
    mulli r0, r0, 0xa
    subf. r3, r0, r3
    bge lbl_800C0AC4
    slwi r0, r25, 3
    mr r3, r29
    add r4, r30, r0
    addi r4, r4, 0x4
    bl fn_800B02F8
    slwi r0, r17, 3
    add r3, r30, r0
    lwz r4, 0x8(r3)
    cmplwi r4, 0x0
    beq lbl_800C0B18
    mr r3, r28
    bl fn_800B0310
    mr r30, r3
    b lbl_800C42AC
lbl_800C0B18:
    mr r3, r29
    bl fn_800C42F4
    mr r30, r3
    b lbl_800C42AC
    rlwinm r0, r24, 27, 21, 28
    addi r30, r30, 0x4
    mr r3, r29
    extrwi r17, r24, 8, 16
    add r4, r30, r0
    bl fn_800B02F8
    mr r4, r30
    li r18, 0x0
    mtctr r17
    cmpwi r17, 0x0
    ble lbl_800C0BA8
lbl_800C0B54:
    lwz r0, 0x0(r4)
    lwz r3, 0x980(r31)
    extrwi r0, r0, 8, 16
    cmpw r3, r0
    bgt lbl_800C0B9C
    slwi r0, r18, 3
    add r3, r30, r0
    lwz r4, 0x4(r3)
    cmplwi r4, 0x0
    beq lbl_800C0B8C
    mr r3, r28
    bl fn_800B0310
    mr r30, r3
    b lbl_800C0BA8
lbl_800C0B8C:
    mr r3, r29
    bl fn_800C42F4
    mr r30, r3
    b lbl_800C0BA8
lbl_800C0B9C:
    addi r4, r4, 0x8
    addi r18, r18, 0x1
    bdnz lbl_800C0B54
lbl_800C0BA8:
    cmpw r18, r17
    bne lbl_800C42AC
    mr r3, r29
    bl fn_800C42F4
    mr r30, r3
    b lbl_800C42AC
    extrwi r25, r24, 8, 16
    mr r27, r30
    li r24, 0x0
    li r23, 0x0
    b lbl_800C0C40
lbl_800C0BD4:
    lwz r0, 0x4(r27)
    clrlwi r0, r0, 24
    cmpwi r0, 0x8
    beq lbl_800C0C10
    bge lbl_800C0BF4
    cmpwi r0, 0x4
    beq lbl_800C0C04
    b lbl_800C0BFC
lbl_800C0BF4:
    cmpwi r0, 0x10
    beq lbl_800C0C1C
lbl_800C0BFC:
    li r3, 0x0
    b lbl_800C0C24
lbl_800C0C04:
    lwz r0, 0x980(r31)
    srawi r3, r0, 6
    b lbl_800C0C24
lbl_800C0C10:
    lwz r0, 0x980(r31)
    srawi r3, r0, 5
    b lbl_800C0C24
lbl_800C0C1C:
    mr r3, r31
    bl fn_800C430C
lbl_800C0C24:
    lwz r0, 0x4(r27)
    addi r27, r27, 0x8
    addi r24, r24, 0x1
    extrwi r0, r0, 8, 16
    add r0, r3, r0
    mulli r0, r0, 0xa
    add r23, r23, r0
lbl_800C0C40:
    cmpw r24, r25
    blt lbl_800C0BD4
    mr r3, r26
    mr r5, r23
    li r4, 0x0
    bl fn_8002C794
    mr r17, r30
    mr r19, r3
    li r18, 0x0
lbl_800C0C64:
    lwz r0, 0x4(r17)
    clrlwi r0, r0, 24
    cmpwi r0, 0x8
    beq lbl_800C0CA0
    bge lbl_800C0C84
    cmpwi r0, 0x4
    beq lbl_800C0C94
    b lbl_800C0C8C
lbl_800C0C84:
    cmpwi r0, 0x10
    beq lbl_800C0CAC
lbl_800C0C8C:
    li r3, 0x0
    b lbl_800C0CB4
lbl_800C0C94:
    lwz r0, 0x980(r31)
    srawi r3, r0, 6
    b lbl_800C0CB4
lbl_800C0CA0:
    lwz r0, 0x980(r31)
    srawi r3, r0, 5
    b lbl_800C0CB4
lbl_800C0CAC:
    mr r3, r31
    bl fn_800C430C
lbl_800C0CB4:
    lwz r0, 0x4(r17)
    addi r17, r17, 0x8
    addi r18, r18, 0x1
    extrwi r0, r0, 8, 16
    add r0, r3, r0
    mulli r0, r0, 0xa
    subf. r19, r0, r19
    bge lbl_800C0C64
    slwi r0, r25, 3
    mr r3, r29
    add r4, r30, r0
    addi r4, r4, 0x4
    bl fn_800B02F8
    subi r0, r18, 0x1
    slwi r0, r0, 3
    add r3, r30, r0
    lwz r4, 0x8(r3)
    cmplwi r4, 0x0
    beq lbl_800C0D10
    mr r3, r28
    bl fn_800B0310
    mr r30, r3
    b lbl_800C42AC
lbl_800C0D10:
    mr r3, r29
    bl fn_800C42F4
    mr r30, r3
    b lbl_800C42AC
    lwz r0, 0x980(r31)
    extrwi r25, r24, 8, 16
    subfic r24, r0, 0xff
    cmpwi r24, 0x0
    bge lbl_800C0D38
    li r24, 0x0
lbl_800C0D38:
    cmpwi r25, 0x0
    li r6, 0x0
    li r5, 0x0
    ble lbl_800C0E4C
    cmpwi r25, 0x8
    subi r3, r25, 0x8
    ble lbl_800C0E18
    addi r0, r3, 0x7
    mr r4, r30
    srwi r0, r0, 3
    mtctr r0
    cmpwi r3, 0x0
    ble lbl_800C0E18
lbl_800C0D6C:
    lwz r3, 0x4(r4)
    addi r6, r6, 0x8
    lwz r0, 0xc(r4)
    lwz r12, 0x14(r4)
    extrwi r3, r3, 8, 16
    lwz r11, 0x1c(r4)
    add r3, r24, r3
    extrwi r0, r0, 8, 16
    lwz r10, 0x24(r4)
    slwi r3, r3, 3
    extrwi r12, r12, 8, 16
    add r0, r24, r0
    lwz r9, 0x2c(r4)
    extrwi r11, r11, 8, 16
    lwz r8, 0x34(r4)
    lwz r7, 0x3c(r4)
    extrwi r10, r10, 8, 16
    extrwi r9, r9, 8, 16
    extrwi r8, r8, 8, 16
    extrwi r7, r7, 8, 16
    add r12, r24, r12
    add r5, r5, r3
    slwi r0, r0, 3
    add r11, r24, r11
    slwi r3, r12, 3
    add r5, r5, r0
    add r10, r24, r10
    add r5, r5, r3
    slwi r0, r11, 3
    add r9, r24, r9
    slwi r3, r10, 3
    add r5, r5, r0
    add r8, r24, r8
    add r5, r5, r3
    slwi r0, r9, 3
    add r7, r24, r7
    slwi r3, r8, 3
    add r5, r5, r0
    addi r4, r4, 0x40
    slwi r0, r7, 3
    add r5, r5, r3
    add r5, r5, r0
    bdnz lbl_800C0D6C
lbl_800C0E18:
    slwi r3, r6, 3
    subf r0, r6, r25
    add r3, r30, r3
    mtctr r0
    cmpw r6, r25
    bge lbl_800C0E4C
lbl_800C0E30:
    lwz r0, 0x4(r3)
    addi r3, r3, 0x8
    extrwi r0, r0, 8, 16
    add r0, r24, r0
    slwi r0, r0, 3
    add r5, r5, r0
    bdnz lbl_800C0E30
lbl_800C0E4C:
    mr r3, r26
    li r4, 0x0
    bl fn_8002C794
    mr r4, r30
    li r17, 0x0
lbl_800C0E60:
    lwz r0, 0x4(r4)
    addi r4, r4, 0x8
    addi r17, r17, 0x1
    extrwi r0, r0, 8, 16
    add r0, r24, r0
    slwi r0, r0, 3
    subf. r3, r0, r3
    bge lbl_800C0E60
    slwi r0, r25, 3
    mr r3, r29
    add r4, r30, r0
    addi r4, r4, 0x4
    bl fn_800B02F8
    subi r0, r17, 0x1
    slwi r0, r0, 3
    add r3, r30, r0
    lwz r4, 0x8(r3)
    cmplwi r4, 0x0
    beq lbl_800C0EBC
    mr r3, r28
    bl fn_800B0310
    mr r30, r3
    b lbl_800C42AC
lbl_800C0EBC:
    mr r3, r29
    bl fn_800C42F4
    mr r30, r3
    b lbl_800C42AC
    lwz r3, 0x980(r31)
    extrwi r0, r24, 8, 16
    addi r30, r30, 0x4
    cmpw r3, r0
    blt lbl_800C0EF0
    li r0, 0x1
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
lbl_800C0EF0:
    li r0, 0x0
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
    clrlwi r3, r24, 24
    lwz r0, 0x4(r30)
    cmpwi r3, 0x1
    extrwi r5, r24, 8, 16
    addi r30, r30, 0x8
    beq lbl_800C0F30
    bge lbl_800C0F34
    cmpwi r3, 0x0
    bge lbl_800C0F28
    b lbl_800C0F34
lbl_800C0F28:
    mr r7, r31
    b lbl_800C0F34
lbl_800C0F30:
    mr r7, r6
lbl_800C0F34:
    cmplwi r5, 0xc
    bgt lbl_800C10F4
    lis r4, jumptable_8020FA40@ha
    slwi r3, r5, 2
    addi r4, r4, jumptable_8020FA40@l
    lwzx r3, r4, r3
    mtctr r3
    bctr
    lwz r3, 0x128(r7)
    and r3, r0, r3
    subf r0, r0, r3
    cntlzw r0, r0
    srwi r0, r0, 5
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r3, 0x130(r7)
    and r3, r0, r3
    subf r0, r0, r3
    cntlzw r0, r0
    srwi r0, r0, 5
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r3, 0x12c(r7)
    and r3, r0, r3
    subf r0, r0, r3
    cntlzw r0, r0
    srwi r0, r0, 5
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r3, 0x138(r7)
    and r3, r0, r3
    subf r0, r0, r3
    cntlzw r0, r0
    srwi r0, r0, 5
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r3, 0x140(r7)
    and r3, r0, r3
    subf r0, r0, r3
    cntlzw r0, r0
    srwi r0, r0, 5
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r3, 0x148(r7)
    and r3, r0, r3
    subf r0, r0, r3
    cntlzw r0, r0
    srwi r0, r0, 5
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r3, 0x150(r7)
    and r3, r0, r3
    subf r0, r0, r3
    cntlzw r0, r0
    srwi r0, r0, 5
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r3, 0x154(r7)
    and r3, r0, r3
    subf r0, r0, r3
    cntlzw r0, r0
    srwi r0, r0, 5
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r3, 0x87c(r7)
    and r3, r0, r3
    subf r0, r0, r3
    cntlzw r0, r0
    srwi r0, r0, 5
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r3, 0x14c(r7)
    and r3, r0, r3
    subf r0, r0, r3
    cntlzw r0, r0
    srwi r0, r0, 5
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r3, 0x13c(r7)
    and r3, r0, r3
    subf r0, r0, r3
    cntlzw r0, r0
    srwi r0, r0, 5
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r3, 0x144(r7)
    and r3, r0, r3
    subf r0, r0, r3
    cntlzw r0, r0
    srwi r0, r0, 5
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r3, 0x134(r7)
    and r3, r0, r3
    subf r0, r0, r3
    cntlzw r0, r0
    srwi r0, r0, 5
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
lbl_800C10F4:
    li r0, 0x0
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
    clrlwi r0, r24, 24
    lwz r5, 0x4(r30)
    cmpwi r0, 0x1
    lwz r8, 0x8(r30)
    extrwi r4, r24, 8, 16
    addi r30, r30, 0xc
    beq lbl_800C1138
    bge lbl_800C113C
    cmpwi r0, 0x0
    bge lbl_800C1130
    b lbl_800C113C
lbl_800C1130:
    mr r7, r31
    b lbl_800C113C
lbl_800C1138:
    mr r7, r6
lbl_800C113C:
    cmplwi r4, 0xc
    bgt lbl_800C11C4
    lis r3, jumptable_8020FA0C@ha
    slwi r0, r4, 2
    addi r3, r3, jumptable_8020FA0C@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r3, 0x128(r7)
    b lbl_800C11C8
    lwz r3, 0x130(r7)
    b lbl_800C11C8
    lwz r3, 0x12c(r7)
    b lbl_800C11C8
    lwz r3, 0x138(r7)
    b lbl_800C11C8
    lwz r3, 0x140(r7)
    b lbl_800C11C8
    lwz r3, 0x148(r7)
    b lbl_800C11C8
    lwz r3, 0x150(r7)
    b lbl_800C11C8
    lwz r3, 0x154(r7)
    b lbl_800C11C8
    lwz r3, 0x87c(r7)
    b lbl_800C11C8
    lwz r3, 0x14c(r7)
    b lbl_800C11C8
    lwz r3, 0x13c(r7)
    b lbl_800C11C8
    lwz r3, 0x144(r7)
    b lbl_800C11C8
    lwz r3, 0x134(r7)
    b lbl_800C11C8
lbl_800C11C4:
    li r3, 0x0
lbl_800C11C8:
    and r0, r5, r3
    cmplw r5, r0
    bne lbl_800C11F0
    and r0, r8, r3
    cmplw r8, r0
    beq lbl_800C11F0
    li r0, 0x1
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
lbl_800C11F0:
    li r0, 0x0
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
    clrlwi. r0, r24, 16
    beq lbl_800C122C
    lwz r0, 0x128(r6)
    cmplwi r0, 0x1
    bne lbl_800C1220
    li r0, 0x1
    stw r0, 0x54(r29)
    b lbl_800C124C
lbl_800C1220:
    li r0, 0x0
    stw r0, 0x54(r29)
    b lbl_800C124C
lbl_800C122C:
    lwz r0, 0x128(r31)
    cmplwi r0, 0x1
    bne lbl_800C1244
    li r0, 0x1
    stw r0, 0x54(r29)
    b lbl_800C124C
lbl_800C1244:
    li r0, 0x0
    stw r0, 0x54(r29)
lbl_800C124C:
    addi r30, r30, 0x4
    b lbl_800C42AC
    clrlwi r0, r24, 24
    lwz r5, 0x4(r30)
    cmpwi r0, 0x1
    extrwi r4, r24, 8, 16
    addi r30, r30, 0x8
    beq lbl_800C1290
    bge lbl_800C127C
    cmpwi r0, 0x0
    bge lbl_800C1288
    b lbl_800C129C
lbl_800C127C:
    cmpwi r0, 0x3
    bge lbl_800C129C
    b lbl_800C1298
lbl_800C1288:
    mr r7, r31
    b lbl_800C129C
lbl_800C1290:
    mr r7, r6
    b lbl_800C129C
lbl_800C1298:
    lwz r7, 0x95c(r31)
lbl_800C129C:
    cmplwi r7, 0x0
    bne lbl_800C12B4
    li r0, 0x0
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
lbl_800C12B4:
    lwz r3, 0x974(r7)
    cmplwi r3, 0x0
    bne lbl_800C12D0
    li r0, 0x0
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
lbl_800C12D0:
    lwz r3, 0x8(r3)
    cmplwi r3, 0x0
    bne lbl_800C12EC
    li r0, 0x0
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
lbl_800C12EC:
    lwz r7, 0x0(r3)
    cmplwi r7, 0x0
    bne lbl_800C1308
    li r0, 0x0
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
lbl_800C1308:
    cmplwi r4, 0xc
    bgt lbl_800C142C
    lis r3, jumptable_8020F9D8@ha
    slwi r0, r4, 2
    addi r3, r3, jumptable_8020F9D8@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r0, 0x128(r7)
    and r0, r0, r5
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x130(r7)
    and r0, r0, r5
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x12c(r7)
    and r0, r0, r5
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x138(r7)
    and r0, r0, r5
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x140(r7)
    and r0, r0, r5
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x148(r7)
    and r0, r0, r5
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x150(r7)
    and r0, r0, r5
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x154(r7)
    and r0, r0, r5
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x87c(r7)
    and r0, r0, r5
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x14c(r7)
    and r0, r0, r5
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x13c(r7)
    and r0, r0, r5
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x144(r7)
    and r0, r0, r5
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x134(r7)
    and r0, r0, r5
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
lbl_800C142C:
    li r0, 0x0
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r17, 0x1bc(r6)
    addi r3, r1, 0x40
    addi r4, r31, 0x19c
    addi r5, r6, 0x19c
    bl fn_8007A788
    addi r3, r1, 0x40
    bl fn_80042254
    subf r3, r3, r17
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    stw r0, 0x50(r1)
    lfd f1, lbl_802798A8(r2)
    stw r3, 0x54(r1)
    lfs f2, lbl_8027989C(r2)
    lfd f0, 0x50(r1)
    fsubs f0, f0, f1
    fmuls f31, f2, f0
    fmr f1, f31
    bl fn_8007A6F4
    frsp f2, f1
    lfs f0, lbl_80279898(r2)
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne lbl_800C14A8
    lfs f0, lbl_80279894(r2)
    fneg f31, f31
    fsubs f2, f0, f2
lbl_800C14A8:
    lwz r3, 0x0(r30)
    lis r0, 0x4330
    stw r0, 0x50(r1)
    clrlwi r0, r3, 16
    lfd f1, lbl_80279900(r2)
    stw r0, 0x54(r1)
    lfd f0, 0x50(r1)
    fsubs f0, f0, f1
    fcmpo cr0, f2, f0
    bge lbl_800C1524
    lhz r0, 0x3be(r31)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_800C1500
    lfs f0, lbl_802798B0(r2)
    fcmpo cr0, f31, f0
    bge lbl_800C14F4
    li r0, 0x1
    stw r0, 0x54(r29)
    b lbl_800C152C
lbl_800C14F4:
    li r0, -0x1
    stw r0, 0x54(r29)
    b lbl_800C152C
lbl_800C1500:
    lfs f0, lbl_802798B0(r2)
    fcmpo cr0, f31, f0
    bge lbl_800C1518
    li r0, -0x1
    stw r0, 0x54(r29)
    b lbl_800C152C
lbl_800C1518:
    li r0, 0x1
    stw r0, 0x54(r29)
    b lbl_800C152C
lbl_800C1524:
    li r0, 0x0
    stw r0, 0x54(r29)
lbl_800C152C:
    addi r30, r30, 0x4
    b lbl_800C42AC
    bl fn_8002B6D8
    mr r0, r3
    mr r3, r31
    mr r19, r0
    mr r4, r27
    mr r21, r19
    bl fn_80052EA4
    lwz r5, 0x0(r30)
    mr r4, r3
    li r0, 0x0
    mr r3, r28
    mr r20, r4
    stw r0, 0x54(r29)
    extrwi r17, r5, 8, 16
    mr r4, r29
    mr r18, r20
    mr r6, r30
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r0, 0x0(r3)
    cmpwi r17, 0x2
    addi r30, r3, 0x4
    srwi r26, r0, 16
    beq lbl_800C15B8
    bge lbl_800C15A4
    cmpwi r17, 0x0
    bge lbl_800C15B0
    b lbl_800C15C4
lbl_800C15A4:
    cmpwi r17, 0x4
    bge lbl_800C15C4
    b lbl_800C15C0
lbl_800C15B0:
    lfs f31, lbl_80279908(r2)
    b lbl_800C15C4
lbl_800C15B8:
    li r25, 0x64
    b lbl_800C15C4
lbl_800C15C0:
    li r25, 0x1
lbl_800C15C4:
    cmpwi r19, 0x2
    ble lbl_800C42AC
    lis r3, lbl_802261C8@ha
    li r22, 0x0
    addi r28, r3, lbl_802261C8@l
lbl_800C15D8:
    lwz r3, 0x0(r28)
    lwz r23, 0xc(r3)
    b lbl_800C17D0
lbl_800C15E4:
    lwz r24, 0x0(r23)
    lwz r3, 0x974(r31)
    lwz r0, 0x974(r24)
    cmplw r3, r0
    bne lbl_800C1604
    lwz r23, 0xc(r23)
    subi r21, r21, 0x1
    b lbl_800C17D0
lbl_800C1604:
    lwz r3, 0x0(r24)
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_800C161C
    lwz r23, 0xc(r23)
    subi r21, r21, 0x1
    b lbl_800C17D0
lbl_800C161C:
    clrlwi. r0, r3, 31
    bne lbl_800C162C
    lwz r23, 0xc(r23)
    b lbl_800C17D0
lbl_800C162C:
    rlwinm. r0, r3, 0, 7, 7
    beq lbl_800C163C
    lwz r23, 0xc(r23)
    b lbl_800C17D0
lbl_800C163C:
    cmplw r24, r31
    bne lbl_800C1650
    lwz r23, 0xc(r23)
    subi r21, r21, 0x1
    b lbl_800C17D0
lbl_800C1650:
    cmplw r24, r27
    bne lbl_800C1668
    cmplwi r26, 0x0
    bne lbl_800C1668
    lwz r23, 0xc(r23)
    b lbl_800C17D0
lbl_800C1668:
    mr r3, r31
    mr r4, r24
    bl fn_80052EA4
    cmpwi r17, 0x2
    mr r19, r3
    beq lbl_800C1700
    bge lbl_800C1694
    cmpwi r17, 0x0
    beq lbl_800C16A0
    bge lbl_800C16D0
    b lbl_800C17CC
lbl_800C1694:
    cmpwi r17, 0x4
    bge lbl_800C17CC
    b lbl_800C1768
lbl_800C16A0:
    mr r3, r31
    mr r4, r24
    li r5, 0x0
    bl fn_80041B18
    lfs f0, lbl_80279908(r2)
    fcmpu cr0, f0, f31
    beq lbl_800C16C4
    fcmpo cr0, f1, f31
    bge lbl_800C17CC
lbl_800C16C4:
    fmr f31, f1
    mr r18, r19
    b lbl_800C17CC
lbl_800C16D0:
    mr r3, r31
    mr r4, r24
    li r5, 0x0
    bl fn_80041B18
    lfs f0, lbl_80279908(r2)
    fcmpu cr0, f0, f31
    beq lbl_800C16F4
    fcmpo cr0, f1, f31
    ble lbl_800C17CC
lbl_800C16F4:
    fmr f31, f1
    mr r18, r19
    b lbl_800C17CC
lbl_800C1700:
    lwz r4, 0x260(r24)
    lis r3, 0x4330
    lwz r0, 0x27c(r24)
    xoris r4, r4, 0x8000
    stw r3, 0x50(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_802798A8(r2)
    stw r4, 0x54(r1)
    lfs f3, lbl_802798F4(r2)
    lfd f0, 0x50(r1)
    stw r0, 0x5c(r1)
    fsubs f1, f0, f2
    stw r3, 0x58(r1)
    lfd f0, 0x58(r1)
    fmuls f1, f3, f1
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x60(r1)
    lwz r0, 0x64(r1)
    subfic r0, r0, 0x64
    cmpw r0, r25
    bge lbl_800C17CC
    mr r25, r0
    mr r18, r19
    b lbl_800C17CC
lbl_800C1768:
    lwz r4, 0x260(r24)
    lis r3, 0x4330
    lwz r0, 0x27c(r24)
    xoris r4, r4, 0x8000
    stw r3, 0x60(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_802798A8(r2)
    stw r4, 0x64(r1)
    lfs f3, lbl_802798F4(r2)
    lfd f0, 0x60(r1)
    stw r0, 0x5c(r1)
    fsubs f1, f0, f2
    stw r3, 0x58(r1)
    lfd f0, 0x58(r1)
    fmuls f1, f3, f1
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x50(r1)
    lwz r0, 0x54(r1)
    subfic r0, r0, 0x64
    cmpw r0, r25
    ble lbl_800C17CC
    mr r25, r0
    mr r18, r19
lbl_800C17CC:
    lwz r23, 0xc(r23)
lbl_800C17D0:
    cmplwi r23, 0x0
    bne lbl_800C15E4
    addi r22, r22, 0x1
    addi r28, r28, 0x4
    cmpwi r22, 0x4
    blt lbl_800C15D8
    cmpw r20, r18
    beq lbl_800C42AC
    cmpwi r21, 0x0
    ble lbl_800C42AC
    li r0, 0x1
    cmpw r20, r18
    stw r0, 0x54(r29)
    bge lbl_800C1818
    lwz r3, 0x14(r1)
    subf r0, r20, r18
    sth r0, 0x0(r3)
    b lbl_800C42AC
lbl_800C1818:
    lwz r3, 0x14(r1)
    subf r0, r18, r21
    sth r0, 0x0(r3)
    b lbl_800C42AC
    clrlwi r3, r24, 16
    lis r4, 0x4330
    stw r3, 0x64(r1)
    lwz r5, 0x1bc(r31)
    stw r4, 0x60(r1)
    lfd f1, lbl_80279900(r2)
    srawi r0, r5, 31
    lfd f0, 0x60(r1)
    xor r5, r0, r5
    lfs f2, lbl_802798A0(r2)
    subf r5, r0, r5
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x58(r1)
    lwz r0, 0x5c(r1)
    cmpw r5, r0
    bgt lbl_800C18B4
    stw r3, 0x64(r1)
    lwz r3, lbl_80277244(r13)
    stw r4, 0x60(r1)
    srawi r0, r3, 31
    lfd f0, 0x60(r1)
    xor r3, r0, r3
    subf r3, r0, r3
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x58(r1)
    lwz r0, 0x5c(r1)
    cmpw r3, r0
    bgt lbl_800C18B4
    li r0, 0x1
    stw r0, 0x54(r29)
    b lbl_800C18BC
lbl_800C18B4:
    li r0, 0x0
    stw r0, 0x54(r29)
lbl_800C18BC:
    addi r30, r30, 0x4
    b lbl_800C42AC
    mr r6, r30
    addi r5, r1, 0x10
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x974(r31)
    mr r30, r3
    lwz r0, 0x8(r4)
    cmplwi r0, 0x0
    bne lbl_800C18F4
    li r0, 0x0
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
lbl_800C18F4:
    lwz r3, 0x10(r1)
    lfd f1, lbl_802798E8(r2)
    lfs f0, 0x0(r3)
    lfs f2, lbl_80277238(r13)
    fmul f3, f1, f0
    lfs f1, lbl_802798F0(r2)
    frsp f3, f3
    fsubs f0, f2, f3
    fcmpo cr0, f0, f1
    ble lbl_800C1928
    li r0, 0x1
    stw r0, 0x54(r29)
    b lbl_800C1948
lbl_800C1928:
    fsubs f0, f3, f2
    fcmpo cr0, f0, f1
    ble lbl_800C1940
    li r0, -0x1
    stw r0, 0x54(r29)
    b lbl_800C1948
lbl_800C1940:
    li r0, 0x0
    stw r0, 0x54(r29)
lbl_800C1948:
    fsubs f0, f2, f3
    stfs f0, 0x4c(r29)
    b lbl_800C42AC
    lha r0, 0x18(r26)
    lwz r4, 0x4(r30)
    cmpwi r0, 0x0
    lwz r3, 0x8(r30)
    addi r30, r30, 0xc
    bne lbl_800C1974
    addi r0, r3, 0x1
    sth r0, 0x18(r26)
lbl_800C1974:
    lwz r0, 0x86c(r31)
    cmpwi r0, 0x0
    ble lbl_800C198C
    lha r0, 0x18(r26)
    cmpwi r0, 0x0
    bne lbl_800C19C0
lbl_800C198C:
    lha r3, 0x18(r26)
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0x18(r26)
    bgt lbl_800C19AC
    li r0, 0x0
    sth r0, 0x18(r26)
    b lbl_800C42AC
lbl_800C19AC:
    lwz r0, 0x14(r26)
    li r30, 0x0
    or r0, r0, r4
    stw r0, 0x14(r26)
    b lbl_800C42AC
lbl_800C19C0:
    lwz r0, 0x14(r26)
    li r30, 0x0
    or r0, r0, r4
    stw r0, 0x14(r26)
    b lbl_800C42AC
    lha r0, 0x18(r26)
    cmpwi r0, 0x0
    bne lbl_800C19FC
    lwz r0, 0x4(r30)
    extsh r3, r0
    addi r0, r3, 0x1
    sth r0, 0x18(r26)
    lwz r0, 0x0(r26)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x0(r26)
lbl_800C19FC:
    lwz r0, 0x12c(r31)
    rlwinm. r0, r0, 0, 6, 6
    beq lbl_800C1A14
    lbz r3, 0xa(r26)
    addi r0, r3, 0x1
    stb r0, 0xa(r26)
lbl_800C1A14:
    lwz r4, 0x128(r31)
    rlwinm. r0, r4, 0, 3, 3
    beq lbl_800C1A4C
    rlwinm. r0, r4, 0, 27, 27
    lwz r3, 0x4(r30)
    lwz r4, 0x14(r26)
    srwi r0, r3, 16
    extsh r0, r0
    or r4, r4, r0
    beq lbl_800C1A40
    ori r4, r4, 0x8
lbl_800C1A40:
    stw r4, 0x14(r26)
    li r30, 0x0
    b lbl_800C42AC
lbl_800C1A4C:
    lwz r0, 0x86c(r31)
    cmpwi r0, 0x0
    ble lbl_800C1A64
    lha r0, 0x18(r26)
    cmpwi r0, 0x0
    bne lbl_800C1A94
lbl_800C1A64:
    lha r3, 0x18(r26)
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0x18(r26)
    bgt lbl_800C1A94
    lwz r3, 0x0(r26)
    li r0, 0x0
    addi r30, r30, 0x8
    rlwinm r3, r3, 0, 31, 29
    stw r3, 0x0(r26)
    sth r0, 0x18(r26)
    b lbl_800C42AC
lbl_800C1A94:
    lwz r0, 0x0(r26)
    lwz r3, 0x4(r30)
    rlwinm. r0, r0, 0, 30, 30
    lwz r24, 0x14(r26)
    srwi r3, r3, 16
    extsh r3, r3
    or r24, r24, r3
    bne lbl_800C1B3C
    lwz r0, 0x12c(r31)
    rlwinm. r0, r0, 0, 21, 21
    bne lbl_800C1B3C
    lwz r0, 0x12c(r27)
    rlwinm. r0, r0, 0, 21, 21
    bne lbl_800C1B3C
    lwz r0, 0x138(r27)
    rlwinm. r0, r0, 0, 14, 14
    bne lbl_800C1B3C
    lwz r0, 0x128(r27)
    clrrwi. r0, r0, 31
    beq lbl_800C1B3C
    lfs f1, 0x1c4(r31)
    lfd f0, lbl_802798E0(r2)
    fcmpo cr0, f1, f0
    bge lbl_800C1B3C
    lwz r3, 0x2b0(r27)
    lwz r0, 0x238(r27)
    cmpw r3, r0
    bgt lbl_800C1B3C
    cmpwi r3, 0x0
    blt lbl_800C1B3C
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r17, r3, 24
    mr r3, r26
    mr r5, r31
    li r4, 0x1
    bl fn_800BE578
    cmpw r3, r17
    ble lbl_800C1B3C
    lwz r0, 0x0(r26)
    ori r0, r0, 0x2
    stw r0, 0x0(r26)
lbl_800C1B3C:
    lwz r3, 0x0(r26)
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_800C1B88
    lwz r0, 0x2ac(r27)
    cmpwi r0, 0x0
    beq lbl_800C1B80
    lwz r3, 0x138(r27)
    li r0, -0x72
    and r24, r24, r0
    rlwinm. r0, r3, 0, 24, 24
    beq lbl_800C1B70
    rlwinm r24, r24, 0, 29, 27
    b lbl_800C1B88
lbl_800C1B70:
    rlwinm. r0, r3, 0, 25, 25
    beq lbl_800C1B88
    ori r24, r24, 0x8
    b lbl_800C1B88
lbl_800C1B80:
    rlwinm r0, r3, 0, 31, 29
    stw r0, 0x0(r26)
lbl_800C1B88:
    stw r24, 0x14(r26)
    li r30, 0x0
    b lbl_800C42AC
    lha r0, 0x18(r26)
    cmpwi r0, 0x0
    bne lbl_800C1BE8
    lwz r0, 0x980(r31)
    mr r3, r26
    subfic r17, r0, 0x100
    bl fn_8002C7D0
    clrlwi r25, r3, 24
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r0, r3, 24
    mr r3, r26
    add r25, r25, r0
    bl fn_8002C7D0
    clrlwi r0, r3, 24
    add r25, r25, r0
    mullw r0, r17, r25
    srawi r0, r0, 13
    addze r3, r0
    addi r0, r3, 0x1
    sth r0, 0x18(r26)
lbl_800C1BE8:
    lwz r0, 0x86c(r31)
    cmpwi r0, 0x0
    ble lbl_800C1C00
    lha r0, 0x18(r26)
    cmpwi r0, 0x0
    bne lbl_800C1C44
lbl_800C1C00:
    lha r3, 0x18(r26)
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0x18(r26)
    bgt lbl_800C1C24
    li r0, 0x0
    addi r30, r30, 0x8
    sth r0, 0x18(r26)
    b lbl_800C42AC
lbl_800C1C24:
    lwz r0, 0x4(r30)
    li r30, 0x0
    lwz r3, 0x14(r26)
    srwi r0, r0, 16
    extsh r0, r0
    or r0, r3, r0
    stw r0, 0x14(r26)
    b lbl_800C42AC
lbl_800C1C44:
    lwz r0, 0x4(r30)
    li r30, 0x0
    lwz r3, 0x14(r26)
    srwi r0, r0, 16
    extsh r0, r0
    or r0, r3, r0
    stw r0, 0x14(r26)
    b lbl_800C42AC
    clrlwi r0, r24, 16
    addi r30, r30, 0x4
    stw r0, 0x14(r26)
    b lbl_800C42AC
    lwz r3, 0x14(r26)
    clrlwi r0, r24, 16
    addi r30, r30, 0x4
    andc r0, r3, r0
    stw r0, 0x14(r26)
    b lbl_800C42AC
    lwz r3, 0x14(r26)
    clrlwi r0, r24, 16
    addi r30, r30, 0x4
    or r0, r3, r0
    stw r0, 0x14(r26)
    b lbl_800C42AC
    lwz r3, 0x14(r26)
    clrlwi r0, r24, 16
    addi r30, r30, 0x4
    and r0, r3, r0
    stw r0, 0x14(r26)
    b lbl_800C42AC
    lwz r0, 0x128(r31)
    rlwinm. r0, r0, 0, 16, 16
    bne lbl_800C1CE4
    lfs f1, 0x1c4(r31)
    lfd f0, lbl_802798E0(r2)
    fcmpo cr0, f1, f0
    ble lbl_800C1CEC
    lwz r0, 0x138(r6)
    rlwinm. r0, r0, 0, 6, 6
    bne lbl_800C1CEC
lbl_800C1CE4:
    addi r30, r30, 0x4
    b lbl_800C42AC
lbl_800C1CEC:
    lwz r0, 0x128(r27)
    clrrwi. r0, r0, 31
    bne lbl_800C1D00
    addi r30, r30, 0x4
    b lbl_800C42AC
lbl_800C1D00:
    lwz r0, 0x2ac(r27)
    cmpwi r0, 0x0
    bne lbl_800C1D20
    lwz r0, 0x2b4(r27)
    cmpwi r0, 0x0
    blt lbl_800C1D20
    addi r30, r30, 0x4
    b lbl_800C42AC
lbl_800C1D20:
    lwz r0, 0x12c(r31)
    li r30, 0x0
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_800C1D90
    lwz r4, 0x238(r27)
    lwz r3, 0x2b0(r27)
    slwi r0, r4, 1
    cmpw r3, r0
    bgt lbl_800C42AC
    lfd f0, lbl_80279910(r2)
    fcmpo cr0, f1, f0
    bge lbl_800C42AC
    cmpwi r3, 0x0
    bgt lbl_800C1D74
    lwz r0, 0x2b4(r27)
    cmpwi r0, 0x0
    bge lbl_800C42AC
    lwz r3, 0x2a8(r27)
    slwi r0, r4, 2
    and. r0, r3, r0
    bne lbl_800C42AC
lbl_800C1D74:
    lwz r0, 0x2bc(r27)
    cmpwi r0, 0x0
    beq lbl_800C42AC
    lwz r0, 0x14(r26)
    ori r0, r0, 0x200
    stw r0, 0x14(r26)
    b lbl_800C42AC
lbl_800C1D90:
    lwz r0, 0x238(r27)
    lwz r3, 0x2b0(r27)
    slwi r0, r0, 1
    cmpw r3, r0
    bgt lbl_800C42AC
    lwz r0, 0x2bc(r27)
    cmpwi r0, 0x0
    beq lbl_800C42AC
    li r0, 0x200
    stw r0, 0x14(r26)
    b lbl_800C42AC
    lha r0, 0x18(r26)
    cmpwi r0, 0x0
    bne lbl_800C1DD4
    clrlwi r3, r24, 16
    addi r0, r3, 0x1
    sth r0, 0x18(r26)
lbl_800C1DD4:
    lwz r0, 0x86c(r31)
    cmpwi r0, 0x0
    bgt lbl_800C1E0C
    lha r3, 0x18(r26)
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0x18(r26)
    bgt lbl_800C1E04
    li r0, 0x0
    addi r30, r30, 0x4
    sth r0, 0x18(r26)
    b lbl_800C42AC
lbl_800C1E04:
    li r30, 0x0
    b lbl_800C42AC
lbl_800C1E0C:
    li r30, 0x0
    b lbl_800C42AC
    lha r0, 0x18(r26)
    cmpwi r0, 0x0
    bne lbl_800C1E40
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r3, r3, 24
    extrwi r0, r24, 8, 16
    mullw r0, r3, r0
    srawi r3, r0, 8
    addi r0, r3, 0x1
    sth r0, 0x18(r26)
lbl_800C1E40:
    lwz r0, 0x86c(r31)
    cmpwi r0, 0x0
    bgt lbl_800C1E78
    lha r3, 0x18(r26)
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0x18(r26)
    bgt lbl_800C1E70
    li r0, 0x0
    addi r30, r30, 0x4
    sth r0, 0x18(r26)
    b lbl_800C42AC
lbl_800C1E70:
    li r30, 0x0
    b lbl_800C42AC
lbl_800C1E78:
    li r30, 0x0
    b lbl_800C42AC
    lha r0, 0x18(r26)
    cmpwi r0, 0x0
    bne lbl_800C1ED4
    lwz r0, 0x980(r31)
    mr r3, r26
    subfic r17, r0, 0x100
    bl fn_8002C7D0
    clrlwi r18, r3, 24
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r0, r3, 24
    mr r3, r26
    add r18, r18, r0
    bl fn_8002C7D0
    clrlwi r0, r3, 24
    add r18, r18, r0
    mullw r0, r17, r18
    srawi r0, r0, 13
    addze r3, r0
    addi r0, r3, 0x1
    sth r0, 0x18(r26)
lbl_800C1ED4:
    lwz r0, 0x86c(r31)
    cmpwi r0, 0x0
    bgt lbl_800C1F0C
    lha r3, 0x18(r26)
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0x18(r26)
    bgt lbl_800C1F04
    li r0, 0x0
    addi r30, r30, 0x4
    sth r0, 0x18(r26)
    b lbl_800C42AC
lbl_800C1F04:
    li r30, 0x0
    b lbl_800C42AC
lbl_800C1F0C:
    li r30, 0x0
    b lbl_800C42AC
    mr r6, r30
    addi r5, r1, 0x10
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x10(r1)
    mr r30, r3
    lwz r5, 0x128(r27)
    lfd f1, lbl_802798E8(r2)
    lfs f0, 0x0(r4)
    rlwinm. r0, r5, 0, 20, 20
    fmul f2, f1, f0
    frsp f2, f2
    beq lbl_800C42AC
    lfs f1, 0x1c8(r31)
    lfs f0, lbl_802798F0(r2)
    fneg f1, f1
    fsubs f1, f1, f2
    fcmpo cr0, f1, f0
    ble lbl_800C42AC
    lwz r0, 0x12c(r31)
    andis. r3, r0, 0x50
    subis r0, r3, 0x50
    cmplwi r0, 0x0
    bne lbl_800C1F7C
    lwz r0, 0x130(r27)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_800C42AC
lbl_800C1F7C:
    clrrwi. r0, r5, 31
    bne lbl_800C42AC
    andis. r3, r5, 0x9000
    addis r0, r3, 0x7000
    cmplwi r0, 0x0
    bne lbl_800C1FA0
    lwz r0, 0x130(r27)
    rlwinm. r0, r0, 0, 17, 17
    bne lbl_800C42AC
lbl_800C1FA0:
    li r30, 0x0
    b lbl_800C42AC
    mr r6, r30
    addi r5, r1, 0x10
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x10(r1)
    mr r30, r3
    lwz r5, 0x128(r27)
    lfd f1, lbl_802798E8(r2)
    lfs f0, 0x0(r4)
    rlwinm. r0, r5, 0, 20, 20
    fmul f2, f1, f0
    frsp f2, f2
    beq lbl_800C42AC
    lfs f1, 0x1c8(r31)
    lfs f0, lbl_802798F0(r2)
    fneg f1, f1
    fsubs f1, f1, f2
    fcmpo cr0, f1, f0
    ble lbl_800C42AC
    lwz r0, 0x12c(r31)
    andis. r3, r0, 0x50
    subis r0, r3, 0x50
    cmplwi r0, 0x0
    bne lbl_800C2010
    lwz r0, 0x130(r27)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_800C42AC
lbl_800C2010:
    clrrwi. r0, r5, 31
    bne lbl_800C42AC
    andis. r3, r5, 0x9000
    addis r0, r3, 0x7000
    cmplwi r0, 0x0
    bne lbl_800C2034
    lwz r0, 0x130(r27)
    rlwinm. r0, r0, 0, 17, 17
    bne lbl_800C42AC
lbl_800C2034:
    li r30, 0x0
    b lbl_800C42AC
    lha r0, 0x18(r26)
    cmpwi r0, 0x0
    bne lbl_800C2074
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r17, r3, 28
    mr r3, r31
    bl fn_800C430C
    mullw r3, r3, r17
    extrwi r0, r24, 8, 16
    srawi r3, r3, 4
    mullw r0, r3, r0
    srawi r0, r0, 4
    sth r0, 0x18(r26)
lbl_800C2074:
    lwz r0, 0x86c(r31)
    cmpwi r0, 0x0
    bgt lbl_800C20AC
    lha r3, 0x18(r26)
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0x18(r26)
    bgt lbl_800C20A4
    li r0, 0x0
    addi r30, r30, 0x4
    sth r0, 0x18(r26)
    b lbl_800C42AC
lbl_800C20A4:
    li r30, 0x0
    b lbl_800C42AC
lbl_800C20AC:
    li r30, 0x0
    b lbl_800C42AC
    lha r0, 0x18(r26)
    cmpwi r0, 0x0
    bne lbl_800C20F0
    mr r3, r26
    bl fn_8002C7D0
    clrlwi r17, r3, 28
    mr r3, r31
    bl fn_800C430C
    subfic r3, r3, 0x10
    extrwi r0, r24, 8, 16
    mullw r3, r3, r17
    srawi r3, r3, 4
    mullw r0, r3, r0
    srawi r0, r0, 3
    sth r0, 0x18(r26)
lbl_800C20F0:
    lwz r0, 0x86c(r31)
    cmpwi r0, 0x0
    bgt lbl_800C2128
    lha r3, 0x18(r26)
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0x18(r26)
    bgt lbl_800C2120
    li r0, 0x0
    addi r30, r30, 0x4
    sth r0, 0x18(r26)
    b lbl_800C42AC
lbl_800C2120:
    li r30, 0x0
    b lbl_800C42AC
lbl_800C2128:
    li r30, 0x0
    b lbl_800C42AC
    lha r0, 0x18(r26)
    cmpwi r0, 0x0
    bne lbl_800C216C
    lwz r3, 0x128(r6)
    rlwinm. r0, r3, 0, 3, 3
    bne lbl_800C2150
    rlwinm. r0, r3, 0, 8, 8
    beq lbl_800C216C
lbl_800C2150:
    clrrwi. r0, r3, 31
    bne lbl_800C216C
    extrwi r5, r24, 8, 16
    mr r3, r26
    li r4, 0x0
    bl fn_8002C794
    sth r3, 0x18(r26)
lbl_800C216C:
    lwz r0, 0x86c(r31)
    cmpwi r0, 0x0
    bgt lbl_800C21A4
    lha r3, 0x18(r26)
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0x18(r26)
    bgt lbl_800C219C
    li r0, 0x0
    addi r30, r30, 0x4
    sth r0, 0x18(r26)
    b lbl_800C42AC
lbl_800C219C:
    li r30, 0x0
    b lbl_800C42AC
lbl_800C21A4:
    li r30, 0x0
    b lbl_800C42AC
    lwz r0, 0x128(r31)
    addi r30, r30, 0x4
    clrrwi. r0, r0, 31
    beq lbl_800C42AC
    lwz r0, 0x2b0(r31)
    cmpwi r0, 0x0
    bne lbl_800C21D4
    lwz r0, 0x2ac(r31)
    cmpwi r0, 0x0
    bne lbl_800C42AC
lbl_800C21D4:
    li r30, 0x0
    b lbl_800C42AC
    lwz r0, 0x128(r31)
    addi r30, r30, 0x4
    clrrwi. r0, r0, 31
    beq lbl_800C42AC
    lwz r0, 0x2b4(r31)
    cmpwi r0, 0x0
    bgt lbl_800C42AC
    li r30, 0x0
    b lbl_800C42AC
    lwz r0, 0x128(r31)
    addi r30, r30, 0x4
    clrrwi. r0, r0, 31
    beq lbl_800C42AC
    li r30, 0x0
    b lbl_800C42AC
    lwz r0, 0x128(r31)
    addi r30, r30, 0x4
    clrrwi. r0, r0, 31
    beq lbl_800C42AC
    lwz r0, 0x148(r31)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_800C42AC
    li r30, 0x0
    b lbl_800C42AC
    lwz r0, 0x128(r31)
    addi r30, r30, 0x4
    clrrwi. r0, r0, 31
    beq lbl_800C42AC
    lwz r0, 0x148(r31)
    rlwinm. r0, r0, 0, 17, 17
    bne lbl_800C42AC
    li r30, 0x0
    b lbl_800C42AC
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r0, 0x128(r31)
    addi r30, r30, 0x4
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_800C42AC
    lwz r0, 0x12c(r31)
    rlwinm. r0, r0, 0, 23, 23
    bne lbl_800C42AC
    li r30, 0x0
    b lbl_800C42AC
    lwz r0, 0x128(r31)
    addi r30, r30, 0x4
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_800C42AC
    li r30, 0x0
    b lbl_800C42AC
    lwz r0, 0x128(r31)
    addi r30, r30, 0x4
    clrrwi. r0, r0, 31
    bne lbl_800C42AC
    li r30, 0x0
    b lbl_800C42AC
    lwz r0, 0x12c(r31)
    addi r30, r30, 0x4
    rlwinm. r0, r0, 0, 17, 17
    bne lbl_800C42AC
    li r30, 0x0
    b lbl_800C42AC
    lwz r0, 0x128(r6)
    addi r30, r30, 0x4
    clrrwi. r0, r0, 31
    beq lbl_800C42AC
    lwz r0, 0x2b0(r6)
    cmpwi r0, 0x0
    bne lbl_800C22FC
    lwz r0, 0x2ac(r6)
    cmpwi r0, 0x0
    bne lbl_800C42AC
lbl_800C22FC:
    li r30, 0x0
    b lbl_800C42AC
    lwz r0, 0x128(r6)
    addi r30, r30, 0x4
    clrrwi. r0, r0, 31
    beq lbl_800C42AC
    lwz r0, 0x2b4(r6)
    cmpwi r0, 0x0
    bgt lbl_800C42AC
    li r30, 0x0
    b lbl_800C42AC
    lwz r0, 0x128(r6)
    addi r30, r30, 0x4
    clrrwi. r0, r0, 31
    beq lbl_800C42AC
    li r30, 0x0
    b lbl_800C42AC
    lwz r0, 0x128(r6)
    addi r30, r30, 0x4
    clrrwi. r0, r0, 31
    beq lbl_800C42AC
    lwz r0, 0x148(r6)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_800C42AC
    li r30, 0x0
    b lbl_800C42AC
    lwz r0, 0x128(r6)
    addi r30, r30, 0x4
    clrrwi. r0, r0, 31
    beq lbl_800C42AC
    lwz r0, 0x148(r6)
    rlwinm. r0, r0, 0, 17, 17
    bne lbl_800C42AC
    li r30, 0x0
    b lbl_800C42AC
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r0, 0x128(r6)
    addi r30, r30, 0x4
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_800C42AC
    lwz r0, 0x12c(r6)
    rlwinm. r0, r0, 0, 23, 23
    bne lbl_800C42AC
    li r30, 0x0
    b lbl_800C42AC
    lwz r0, 0x128(r6)
    addi r30, r30, 0x4
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_800C42AC
    li r30, 0x0
    b lbl_800C42AC
    lwz r0, 0x128(r6)
    addi r30, r30, 0x4
    clrrwi. r0, r0, 31
    bne lbl_800C42AC
    li r30, 0x0
    b lbl_800C42AC
    lwz r0, 0x12c(r6)
    addi r30, r30, 0x4
    rlwinm. r0, r0, 0, 17, 17
    bne lbl_800C42AC
    li r30, 0x0
    b lbl_800C42AC
    lwz r0, 0x128(r31)
    addi r30, r30, 0x4
    rlwinm r0, r0, 0, 16, 16
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x128(r31)
    addi r30, r30, 0x4
    rlwinm r0, r0, 0, 3, 3
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x128(r31)
    addi r30, r30, 0x4
    rlwinm r0, r0, 0, 20, 20
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x128(r31)
    addi r30, r30, 0x4
    rlwinm r0, r0, 0, 20, 20
    cntlzw r0, r0
    srwi r0, r0, 5
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x128(r31)
    addi r30, r30, 0x4
    clrrwi r0, r0, 31
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x128(r31)
    li r3, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800C2488
    lwz r0, 0x2b0(r31)
    cmpwi r0, 0x0
    beq lbl_800C2488
    li r3, 0x1
lbl_800C2488:
    stw r3, 0x54(r29)
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r0, 0x128(r31)
    li r3, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800C24C0
    lwz r0, 0x2b0(r31)
    cmpwi r0, 0x0
    bne lbl_800C24C0
    lwz r0, 0x2ac(r31)
    cmpwi r0, 0x0
    beq lbl_800C24C0
    li r3, 0x1
lbl_800C24C0:
    stw r3, 0x54(r29)
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r0, 0x128(r31)
    li r3, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800C24EC
    lwz r0, 0x2b4(r31)
    cmpwi r0, 0x0
    ble lbl_800C24EC
    li r3, 0x1
lbl_800C24EC:
    stw r3, 0x54(r29)
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r0, 0x24(r31)
    addi r30, r30, 0x4
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x128(r31)
    li r3, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800C2528
    lwz r0, 0x148(r31)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_800C2528
    li r3, 0x1
lbl_800C2528:
    stw r3, 0x54(r29)
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r0, 0x128(r31)
    li r3, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800C2554
    lwz r0, 0x148(r31)
    rlwinm. r0, r0, 0, 6, 6
    beq lbl_800C2554
    li r3, 0x1
lbl_800C2554:
    stw r3, 0x54(r29)
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r0, 0x128(r31)
    addi r30, r30, 0x4
    clrlwi r0, r0, 31
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x128(r31)
    addi r30, r30, 0x4
    rlwinm r0, r0, 0, 27, 27
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x128(r31)
    addi r30, r30, 0x4
    rlwinm r0, r0, 0, 26, 26
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x128(r31)
    li r3, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800C25B8
    lwz r0, 0x2b4(r31)
    cmpwi r0, 0x0
    ble lbl_800C25BC
lbl_800C25B8:
    li r3, 0x1
lbl_800C25BC:
    stw r3, 0x54(r29)
    addi r30, r30, 0x4
    b lbl_800C42AC
    mr r3, r31
    li r4, 0x0
    bl fn_8003F54C
    stw r3, 0x54(r29)
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r0, 0x128(r31)
    li r5, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800C2628
    lwz r0, 0x2b0(r31)
    cmpwi r0, 0x0
    ble lbl_800C2628
    lis r3, 0x4
    lwz r4, 0x12c(r31)
    addi r0, r3, 0x80
    and. r0, r4, r0
    bne lbl_800C2628
    lwz r3, 0x138(r31)
    rlwinm. r0, r3, 0, 1, 1
    beq lbl_800C2628
    rlwinm. r0, r3, 0, 18, 18
    beq lbl_800C2628
    li r5, 0x1
lbl_800C2628:
    stw r5, 0x54(r29)
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r0, 0x128(r31)
    addi r30, r30, 0x4
    rlwinm r0, r0, 0, 14, 15
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x12c(r31)
    addi r30, r30, 0x4
    rlwinm r0, r0, 0, 9, 9
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x12c(r31)
    addi r30, r30, 0x4
    rlwinm r0, r0, 0, 11, 11
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x12c(r31)
    addi r30, r30, 0x4
    rlwinm r0, r0, 0, 13, 13
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x128(r31)
    li r3, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800C26A4
    lwz r0, 0x148(r31)
    rlwinm. r0, r0, 0, 17, 17
    beq lbl_800C26A4
    li r3, 0x1
lbl_800C26A4:
    stw r3, 0x54(r29)
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r0, 0x12c(r31)
    addi r30, r30, 0x4
    rlwinm r0, r0, 0, 23, 23
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x12c(r31)
    addi r30, r30, 0x4
    rlwinm r0, r0, 0, 21, 21
    stw r0, 0x54(r29)
    b lbl_800C42AC
    li r0, 0x0
    stw r0, 0x54(r29)
    lwz r0, 0x128(r31)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_800C272C
    lfs f1, 0x1a0(r31)
    lfs f0, 0x1dc(r31)
    lfs f2, 0x1e0(r31)
    fadds f0, f1, f0
    fadds f1, f2, f0
    bl fn_8007A6F4
    lfs f2, 0x1a0(r31)
    fmr f31, f1
    lfs f0, 0x174(r31)
    fsubs f1, f2, f0
    bl fn_8007A6F4
    fcmpo cr0, f1, f31
    cror eq, gt, eq
    bne lbl_800C272C
    li r0, 0x1
    stw r0, 0x54(r29)
lbl_800C272C:
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r4, 0x128(r31)
    li r3, 0x0
    clrrwi. r0, r4, 31
    beq lbl_800C2750
    rlwinm. r0, r4, 0, 12, 12
    beq lbl_800C2750
    li r3, 0x1
lbl_800C2750:
    stw r3, 0x54(r29)
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r0, 0x128(r31)
    li r3, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800C277C
    lwz r0, 0x138(r31)
    clrlwi. r0, r0, 31
    beq lbl_800C277C
    li r3, 0x1
lbl_800C277C:
    stw r3, 0x54(r29)
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r0, 0x0(r31)
    addi r30, r30, 0x4
    rlwinm r0, r0, 0, 17, 17
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x12c(r31)
    addi r30, r30, 0x4
    rlwinm r0, r0, 0, 17, 17
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x128(r31)
    li r4, 0x0
    andis. r3, r0, 0x9000
    addis r0, r3, 0x7000
    cmplwi r0, 0x0
    bne lbl_800C27D8
    lwz r0, 0x130(r31)
    rlwinm. r0, r0, 0, 17, 17
    beq lbl_800C27D8
    li r4, 0x1
lbl_800C27D8:
    stw r4, 0x54(r29)
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r0, 0x128(r31)
    li r3, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800C2804
    lwz r0, 0x138(r31)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_800C2804
    li r3, 0x1
lbl_800C2804:
    stw r3, 0x54(r29)
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r0, 0x14c(r31)
    addi r30, r30, 0x4
    rlwinm r0, r0, 0, 21, 21
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x128(r6)
    addi r30, r30, 0x4
    rlwinm r0, r0, 0, 16, 16
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x128(r6)
    addi r30, r30, 0x4
    rlwinm r0, r0, 0, 3, 3
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x128(r6)
    addi r30, r30, 0x4
    rlwinm r0, r0, 0, 20, 20
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x128(r6)
    addi r30, r30, 0x4
    rlwinm r0, r0, 0, 20, 20
    cntlzw r0, r0
    srwi r0, r0, 5
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x128(r6)
    addi r30, r30, 0x4
    clrrwi r0, r0, 31
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x128(r6)
    li r3, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800C28B0
    lwz r0, 0x2b0(r6)
    cmpwi r0, 0x0
    beq lbl_800C28B0
    li r3, 0x1
lbl_800C28B0:
    stw r3, 0x54(r29)
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r0, 0x128(r6)
    li r3, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800C28E8
    lwz r0, 0x2b0(r6)
    cmpwi r0, 0x0
    bne lbl_800C28E8
    lwz r0, 0x2ac(r6)
    cmpwi r0, 0x0
    beq lbl_800C28E8
    li r3, 0x1
lbl_800C28E8:
    stw r3, 0x54(r29)
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r0, 0x128(r6)
    li r3, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800C2914
    lwz r0, 0x2b4(r6)
    cmpwi r0, 0x0
    ble lbl_800C2914
    li r3, 0x1
lbl_800C2914:
    stw r3, 0x54(r29)
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r0, 0x24(r6)
    addi r30, r30, 0x4
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x128(r6)
    li r3, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800C2950
    lwz r0, 0x148(r6)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_800C2950
    li r3, 0x1
lbl_800C2950:
    stw r3, 0x54(r29)
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r0, 0x128(r6)
    li r3, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800C297C
    lwz r0, 0x148(r6)
    rlwinm. r0, r0, 0, 6, 6
    beq lbl_800C297C
    li r3, 0x1
lbl_800C297C:
    stw r3, 0x54(r29)
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r0, 0x128(r6)
    addi r30, r30, 0x4
    clrlwi r0, r0, 31
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x128(r6)
    addi r30, r30, 0x4
    rlwinm r0, r0, 0, 27, 27
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x128(r6)
    addi r30, r30, 0x4
    rlwinm r0, r0, 0, 26, 26
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x128(r6)
    li r3, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800C29E0
    lwz r0, 0x2b4(r6)
    cmpwi r0, 0x0
    ble lbl_800C29E4
lbl_800C29E0:
    li r3, 0x1
lbl_800C29E4:
    stw r3, 0x54(r29)
    addi r30, r30, 0x4
    b lbl_800C42AC
    mr r3, r6
    li r4, 0x0
    bl fn_8003F54C
    stw r3, 0x54(r29)
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r0, 0x128(r6)
    li r5, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800C2A50
    lwz r0, 0x2b0(r6)
    cmpwi r0, 0x0
    ble lbl_800C2A50
    lis r3, 0x4
    lwz r4, 0x12c(r6)
    addi r0, r3, 0x80
    and. r0, r4, r0
    bne lbl_800C2A50
    lwz r3, 0x138(r6)
    rlwinm. r0, r3, 0, 1, 1
    beq lbl_800C2A50
    rlwinm. r0, r3, 0, 18, 18
    beq lbl_800C2A50
    li r5, 0x1
lbl_800C2A50:
    stw r5, 0x54(r29)
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r0, 0x128(r6)
    addi r30, r30, 0x4
    rlwinm r0, r0, 0, 14, 15
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x12c(r6)
    addi r30, r30, 0x4
    rlwinm r0, r0, 0, 9, 9
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x12c(r6)
    addi r30, r30, 0x4
    rlwinm r0, r0, 0, 11, 11
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x12c(r6)
    addi r30, r30, 0x4
    rlwinm r0, r0, 0, 13, 13
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x128(r6)
    li r3, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800C2ACC
    lwz r0, 0x148(r6)
    rlwinm. r0, r0, 0, 17, 17
    beq lbl_800C2ACC
    li r3, 0x1
lbl_800C2ACC:
    stw r3, 0x54(r29)
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r0, 0x12c(r6)
    addi r30, r30, 0x4
    rlwinm r0, r0, 0, 23, 23
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x12c(r6)
    addi r30, r30, 0x4
    rlwinm r0, r0, 0, 21, 21
    stw r0, 0x54(r29)
    b lbl_800C42AC
    li r0, 0x0
    stw r0, 0x54(r29)
    lwz r0, 0x128(r6)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_800C2B54
    lfs f1, 0x1a0(r6)
    lfs f0, 0x1dc(r6)
    lfs f2, 0x1e0(r6)
    fadds f0, f1, f0
    fadds f1, f2, f0
    bl fn_8007A6F4
    lfs f2, 0x1a0(r27)
    fmr f31, f1
    lfs f0, 0x174(r27)
    fsubs f1, f2, f0
    bl fn_8007A6F4
    fcmpo cr0, f1, f31
    cror eq, gt, eq
    bne lbl_800C2B54
    li r0, 0x1
    stw r0, 0x54(r29)
lbl_800C2B54:
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r4, 0x128(r6)
    li r3, 0x0
    clrrwi. r0, r4, 31
    beq lbl_800C2B78
    rlwinm. r0, r4, 0, 12, 12
    beq lbl_800C2B78
    li r3, 0x1
lbl_800C2B78:
    stw r3, 0x54(r29)
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r0, 0x128(r6)
    li r3, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800C2BA4
    lwz r0, 0x138(r6)
    clrlwi. r0, r0, 31
    beq lbl_800C2BA4
    li r3, 0x1
lbl_800C2BA4:
    stw r3, 0x54(r29)
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r0, 0x0(r6)
    addi r30, r30, 0x4
    rlwinm r0, r0, 0, 17, 17
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x12c(r6)
    addi r30, r30, 0x4
    rlwinm r0, r0, 0, 17, 17
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r5, 0x128(r6)
    li r4, 0x0
    andis. r3, r5, 0x9000
    addis r0, r3, 0x7000
    cmplwi r0, 0x0
    bne lbl_800C2BFC
    lwz r0, 0x130(r6)
    rlwinm. r0, r0, 0, 17, 17
    bne lbl_800C2C1C
lbl_800C2BFC:
    lwz r0, 0x1c(r27)
    cmpwi r0, 0x1e
    bne lbl_800C2C20
    clrrwi. r0, r5, 31
    beq lbl_800C2C20
    lwz r0, 0x130(r27)
    rlwinm. r0, r0, 0, 17, 17
    beq lbl_800C2C20
lbl_800C2C1C:
    li r4, 0x1
lbl_800C2C20:
    stw r4, 0x54(r29)
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r0, 0x128(r6)
    li r3, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800C2C4C
    lwz r0, 0x138(r6)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_800C2C4C
    li r3, 0x1
lbl_800C2C4C:
    stw r3, 0x54(r29)
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r0, 0x14c(r6)
    addi r30, r30, 0x4
    rlwinm r0, r0, 0, 21, 21
    stw r0, 0x54(r29)
    b lbl_800C42AC
    mr r6, r30
    addi r5, r1, 0x10
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x10(r1)
    mr r30, r3
    lfd f1, lbl_802798E8(r2)
    lfs f0, 0x0(r4)
    lfs f2, 0x1c4(r31)
    fmul f3, f1, f0
    lfs f1, lbl_802798F0(r2)
    frsp f3, f3
    fsubs f0, f2, f3
    fcmpo cr0, f0, f1
    ble lbl_800C2CB0
    li r0, 0x1
    stw r0, 0x54(r29)
    b lbl_800C42AC
lbl_800C2CB0:
    fsubs f0, f3, f2
    fcmpo cr0, f0, f1
    ble lbl_800C2CC8
    li r0, -0x1
    stw r0, 0x54(r29)
    b lbl_800C42AC
lbl_800C2CC8:
    li r0, 0x0
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r3, 0x0(r26)
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_800C2D24
    rlwinm. r0, r3, 0, 28, 28
    bne lbl_800C2D04
    ori r0, r3, 0x8
    li r3, 0x1
    stw r0, 0x0(r26)
    li r0, 0x0
    stw r3, 0x54(r29)
    sth r0, 0x18(r26)
    b lbl_800C2D14
lbl_800C2D04:
    rlwinm r3, r3, 0, 29, 27
    li r0, -0x1
    stw r3, 0x0(r26)
    stw r0, 0x54(r29)
lbl_800C2D14:
    lwz r0, 0x0(r26)
    rlwinm r0, r0, 0, 28, 26
    stw r0, 0x0(r26)
    b lbl_800C2D2C
lbl_800C2D24:
    li r0, 0x0
    stw r0, 0x54(r29)
lbl_800C2D2C:
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r3, 0x0(r26)
    li r0, 0x0
    addi r30, r30, 0x4
    ori r3, r3, 0x10
    stw r3, 0x0(r26)
    sth r0, 0x8(r26)
    b lbl_800C42AC
    lwz r3, 0x980(r31)
    extrwi r0, r24, 8, 16
    addi r30, r30, 0x4
    subf r0, r3, r0
    stw r0, 0x54(r29)
    b lbl_800C42AC
    mr r6, r30
    addi r5, r1, 0x10
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x10(r1)
    mr r30, r3
    lfs f4, 0x1c8(r31)
    lfd f3, lbl_802798E8(r2)
    lfs f2, 0x0(r4)
    fneg f0, f4
    lfs f1, lbl_802798F0(r2)
    fmul f2, f3, f2
    frsp f2, f2
    fsubs f0, f0, f2
    fcmpo cr0, f0, f1
    ble lbl_800C2DB0
    li r0, 0x1
    stw r0, 0x54(r29)
    b lbl_800C42AC
lbl_800C2DB0:
    fadds f0, f2, f4
    fcmpo cr0, f0, f1
    ble lbl_800C2DC8
    li r0, -0x1
    stw r0, 0x54(r29)
    b lbl_800C42AC
lbl_800C2DC8:
    li r0, 0x0
    stw r0, 0x54(r29)
    b lbl_800C42AC
    mr r6, r30
    addi r5, r1, 0x10
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x10(r1)
    mr r30, r3
    lfd f1, lbl_802798E8(r2)
    mr r3, r31
    lfs f0, 0x0(r4)
    mr r4, r27
    fmul f31, f1, f0
    frsp f31, f31
    bl get_distance_between_players
    fsubs f0, f1, f31
    lfs f2, lbl_802798F0(r2)
    fcmpo cr0, f0, f2
    ble lbl_800C2E20
    li r0, 0x1
    stw r0, 0x54(r29)
    b lbl_800C42AC
lbl_800C2E20:
    fsubs f0, f31, f1
    fcmpo cr0, f0, f2
    ble lbl_800C2E38
    li r0, -0x1
    stw r0, 0x54(r29)
    b lbl_800C42AC
lbl_800C2E38:
    li r0, 0x0
    stw r0, 0x54(r29)
    b lbl_800C42AC
    clrlwi r3, r24, 16
    lis r4, 0x4330
    stw r3, 0x64(r1)
    lwz r6, 0x1bc(r31)
    stw r4, 0x60(r1)
    lfd f1, lbl_80279900(r2)
    srawi r0, r6, 31
    lfd f0, 0x60(r1)
    xor r5, r0, r6
    lfs f2, lbl_802798A0(r2)
    subf r5, r0, r5
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x58(r1)
    lwz r0, 0x5c(r1)
    cmpw r5, r0
    bge lbl_800C2E98
    li r0, -0x1
    stw r0, 0x54(r29)
    b lbl_800C2EE0
lbl_800C2E98:
    stw r3, 0x64(r1)
    srawi r0, r6, 31
    xor r3, r0, r6
    stw r4, 0x60(r1)
    subf r3, r0, r3
    lfd f0, 0x60(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x58(r1)
    lwz r0, 0x5c(r1)
    cmpw r3, r0
    ble lbl_800C2ED8
    li r0, 0x1
    stw r0, 0x54(r29)
    b lbl_800C2EE0
lbl_800C2ED8:
    li r0, 0x0
    stw r0, 0x54(r29)
lbl_800C2EE0:
    addi r30, r30, 0x4
    b lbl_800C42AC
    clrlwi r3, r24, 16
    lis r4, 0x4330
    stw r3, 0x64(r1)
    lwz r6, 0x1c0(r31)
    stw r4, 0x60(r1)
    lfd f1, lbl_80279900(r2)
    srawi r0, r6, 31
    lfd f0, 0x60(r1)
    xor r5, r0, r6
    lfs f2, lbl_802798A0(r2)
    subf r5, r0, r5
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x58(r1)
    lwz r0, 0x5c(r1)
    cmpw r5, r0
    bge lbl_800C2F3C
    li r0, -0x1
    stw r0, 0x54(r29)
    b lbl_800C2F84
lbl_800C2F3C:
    stw r3, 0x64(r1)
    srawi r0, r6, 31
    xor r3, r0, r6
    stw r4, 0x60(r1)
    subf r3, r0, r3
    lfd f0, 0x60(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x58(r1)
    lwz r0, 0x5c(r1)
    cmpw r3, r0
    ble lbl_800C2F7C
    li r0, 0x1
    stw r0, 0x54(r29)
    b lbl_800C2F84
lbl_800C2F7C:
    li r0, 0x0
    stw r0, 0x54(r29)
lbl_800C2F84:
    addi r30, r30, 0x4
    b lbl_800C42AC
    extrwi r3, r24, 8, 16
    lis r4, 0x4330
    subi r0, r3, 0x5a
    stw r4, 0x60(r1)
    xoris r0, r0, 0x8000
    clrlwi r3, r24, 24
    stw r0, 0x64(r1)
    subi r0, r3, 0x5a
    xoris r3, r0, 0x8000
    lwz r5, 0x1c0(r31)
    lfd f3, lbl_802798A8(r2)
    addi r30, r30, 0x4
    lfd f0, 0x60(r1)
    xoris r0, r5, 0x8000
    stw r3, 0x6c(r1)
    fsubs f1, f0, f3
    lfs f2, lbl_802798A0(r2)
    stw r4, 0x68(r1)
    lfd f0, 0x68(r1)
    fmuls f1, f2, f1
    stw r4, 0x50(r1)
    fsubs f0, f0, f3
    fctiwz f1, f1
    stw r0, 0x84(r1)
    fmuls f0, f2, f0
    stw r4, 0x80(r1)
    stfd f1, 0x58(r1)
    fctiwz f1, f0
    lfd f0, 0x80(r1)
    lwz r3, 0x5c(r1)
    stw r4, 0x78(r1)
    fsubs f0, f0, f3
    xoris r3, r3, 0x8000
    stfd f1, 0x70(r1)
    stw r3, 0x54(r1)
    lwz r3, 0x74(r1)
    lfd f1, 0x50(r1)
    xoris r3, r3, 0x8000
    fsubs f2, f1, f3
    stw r3, 0x7c(r1)
    lfd f1, 0x78(r1)
    fcmpo cr0, f0, f2
    fsubs f1, f1, f3
    ble lbl_800C3060
    stw r0, 0x84(r1)
    stw r4, 0x80(r1)
    lfd f0, 0x80(r1)
    fsubs f0, f0, f3
    fcmpo cr0, f0, f1
    bge lbl_800C3060
    li r0, 0x0
    stw r0, 0x54(r29)
    b lbl_800C42AC
lbl_800C3060:
    li r0, 0x1
    stw r0, 0x54(r29)
    b lbl_800C42AC
    extrwi r0, r24, 8, 16
    srwi r3, r24, 8
    cmplwi r0, 0x1
    bne lbl_800C3084
    lwz r17, 0x114(r6)
    b lbl_800C30B0
lbl_800C3084:
    clrlwi r0, r3, 24
    cmplwi r0, 0x2
    bne lbl_800C30AC
    lwz r3, 0x95c(r31)
    cmplwi r3, 0x0
    bne lbl_800C30A4
    lwz r17, 0x114(r6)
    b lbl_800C30B0
lbl_800C30A4:
    lwz r17, 0x114(r3)
    b lbl_800C30B0
lbl_800C30AC:
    lwz r17, 0x114(r31)
lbl_800C30B0:
    cmplwi r17, 0x0
    bne lbl_800C30C8
    li r0, 0x0
    addi r30, r30, 0x4
    stw r0, 0x54(r29)
    b lbl_800C42AC
lbl_800C30C8:
    lwz r3, 0x1c(r17)
    cmplwi r3, 0x0
    bne lbl_800C30E4
    li r0, 0x0
    addi r30, r30, 0x4
    stw r0, 0x54(r29)
    b lbl_800C42AC
lbl_800C30E4:
    lfs f1, 0xc(r3)
    bl fn_800B7D1C
    lfs f1, 0xc(r17)
    mr r17, r3
    bl fn_800B7D1C
    lwz r0, 0x0(r30)
    subf r3, r3, r17
    clrlwi r0, r0, 24
    cmpw r0, r3
    bgt lbl_800C3118
    li r0, 0x1
    stw r0, 0x54(r29)
    b lbl_800C3120
lbl_800C3118:
    li r0, 0x0
    stw r0, 0x54(r29)
lbl_800C3120:
    addi r30, r30, 0x4
    b lbl_800C42AC
    mr r6, r30
    addi r5, r1, 0x10
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x974(r31)
    mr r30, r3
    lwz r0, 0x8(r4)
    cmplwi r0, 0x0
    bne lbl_800C3158
    li r0, 0x0
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
lbl_800C3158:
    lwz r3, 0x10(r1)
    lfd f1, lbl_802798E8(r2)
    lfs f0, 0x0(r3)
    lfs f3, 0x97c(r31)
    fmul f0, f1, f0
    lfs f1, lbl_802798F0(r2)
    frsp f0, f0
    fsubs f2, f3, f0
    fcmpo cr0, f2, f1
    ble lbl_800C318C
    li r0, 0x1
    stw r0, 0x54(r29)
    b lbl_800C31AC
lbl_800C318C:
    fsubs f0, f0, f3
    fcmpo cr0, f0, f1
    ble lbl_800C31A4
    li r0, -0x1
    stw r0, 0x54(r29)
    b lbl_800C31AC
lbl_800C31A4:
    li r0, 0x0
    stw r0, 0x54(r29)
lbl_800C31AC:
    stfs f2, 0x4c(r29)
    b lbl_800C42AC
    clrlwi r3, r24, 16
    lis r4, 0x4330
    stw r3, 0x84(r1)
    lwz r6, lbl_80277248(r13)
    stw r4, 0x80(r1)
    lfd f1, lbl_80279900(r2)
    srawi r0, r6, 31
    lfd f0, 0x80(r1)
    xor r5, r0, r6
    lfs f2, lbl_802798A0(r2)
    subf r5, r0, r5
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x78(r1)
    lwz r0, 0x7c(r1)
    cmpw r5, r0
    bge lbl_800C3208
    li r0, -0x1
    stw r0, 0x54(r29)
    b lbl_800C3250
lbl_800C3208:
    stw r3, 0x84(r1)
    srawi r0, r6, 31
    xor r3, r0, r6
    stw r4, 0x80(r1)
    subf r3, r0, r3
    lfd f0, 0x80(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x78(r1)
    lwz r0, 0x7c(r1)
    cmpw r3, r0
    ble lbl_800C3248
    li r0, 0x1
    stw r0, 0x54(r29)
    b lbl_800C3250
lbl_800C3248:
    li r0, 0x0
    stw r0, 0x54(r29)
lbl_800C3250:
    addi r30, r30, 0x4
    b lbl_800C42AC
    mr r6, r30
    addi r5, r1, 0x10
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x974(r27)
    mr r30, r3
    lwz r0, 0x8(r4)
    cmplwi r0, 0x0
    bne lbl_800C3288
    li r0, 0x0
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
lbl_800C3288:
    lwz r3, 0x10(r1)
    lfd f1, lbl_802798E8(r2)
    lfs f0, 0x0(r3)
    lfs f2, lbl_80277234(r13)
    fmul f3, f1, f0
    lfs f1, lbl_802798F0(r2)
    frsp f3, f3
    fsubs f0, f2, f3
    fcmpo cr0, f0, f1
    ble lbl_800C32BC
    li r0, 0x1
    stw r0, 0x54(r29)
    b lbl_800C32DC
lbl_800C32BC:
    fsubs f0, f3, f2
    fcmpo cr0, f0, f1
    ble lbl_800C32D4
    li r0, -0x1
    stw r0, 0x54(r29)
    b lbl_800C32DC
lbl_800C32D4:
    li r0, 0x0
    stw r0, 0x54(r29)
lbl_800C32DC:
    fsubs f0, f2, f3
    stfs f0, 0x4c(r29)
    b lbl_800C42AC
    clrlwi r3, r24, 16
    lis r4, 0x4330
    stw r3, 0x84(r1)
    lwz r6, lbl_80277244(r13)
    stw r4, 0x80(r1)
    lfd f1, lbl_80279900(r2)
    srawi r0, r6, 31
    lfd f0, 0x80(r1)
    xor r5, r0, r6
    lfs f2, lbl_802798A0(r2)
    subf r5, r0, r5
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x78(r1)
    lwz r0, 0x7c(r1)
    cmpw r5, r0
    bge lbl_800C333C
    li r0, -0x1
    stw r0, 0x54(r29)
    b lbl_800C3384
lbl_800C333C:
    stw r3, 0x84(r1)
    srawi r0, r6, 31
    xor r3, r0, r6
    stw r4, 0x80(r1)
    subf r3, r0, r3
    lfd f0, 0x80(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x78(r1)
    lwz r0, 0x7c(r1)
    cmpw r3, r0
    ble lbl_800C337C
    li r0, 0x1
    stw r0, 0x54(r29)
    b lbl_800C3384
lbl_800C337C:
    li r0, 0x0
    stw r0, 0x54(r29)
lbl_800C3384:
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r0, lbl_80277244(r13)
    srawi r3, r0, 31
    xor r0, r3, r0
    subf r0, r3, r0
    cmpwi r0, 0x5555
    bge lbl_800C33B0
    li r0, 0x1
    stw r0, 0x54(r29)
    b lbl_800C33B8
lbl_800C33B0:
    li r0, 0x0
    stw r0, 0x54(r29)
lbl_800C33B8:
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r0, 0x40(r6)
    cmplwi r0, 0x0
    bne lbl_800C33D8
    li r0, 0x0
    stw r0, 0x54(r29)
    b lbl_800C33F4
lbl_800C33D8:
    cmplw r0, r31
    bne lbl_800C33EC
    li r0, 0x1
    stw r0, 0x54(r29)
    b lbl_800C33F4
lbl_800C33EC:
    li r0, 0x0
    stw r0, 0x54(r29)
lbl_800C33F4:
    addi r30, r30, 0x4
    b lbl_800C42AC
    lha r3, 0x164(r31)
    clrlwi r4, r24, 16
    lha r0, 0x166(r31)
    addi r30, r30, 0x4
    add r0, r3, r0
    subf r0, r4, r0
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r3, 0x28c(r31)
    lis r0, 0x4330
    stw r0, 0x80(r1)
    clrlwi r4, r24, 16
    xoris r0, r3, 0x8000
    lfd f2, lbl_802798A8(r2)
    stw r0, 0x84(r1)
    addi r30, r30, 0x4
    lfs f3, lbl_802798F4(r2)
    lfd f1, 0x80(r1)
    lfs f0, lbl_80279918(r2)
    fsubs f1, f1, f2
    fmuls f1, f3, f1
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x78(r1)
    lwz r0, 0x7c(r1)
    subf r0, r4, r0
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x128(r31)
    clrlwi r5, r24, 16
    li r4, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800C3494
    lwz r3, 0x114(r31)
    lwz r0, 0x20(r3)
    cmpw r0, r5
    bne lbl_800C3494
    li r4, 0x1
lbl_800C3494:
    stw r4, 0x54(r29)
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r0, 0x260(r31)
    cmpwi r0, -0x1
    bne lbl_800C34B4
    li r3, 0x0
    b lbl_800C3504
lbl_800C34B4:
    lis r3, 0x4330
    xoris r4, r0, 0x8000
    lwz r0, 0x27c(r31)
    stw r4, 0x84(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_802798A8(r2)
    stw r3, 0x80(r1)
    lfs f3, lbl_802798F4(r2)
    lfd f0, 0x80(r1)
    stw r0, 0x7c(r1)
    fsubs f1, f0, f2
    stw r3, 0x78(r1)
    lfd f0, 0x78(r1)
    fmuls f1, f3, f1
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x70(r1)
    lwz r0, 0x74(r1)
    subfic r3, r0, 0x64
lbl_800C3504:
    clrlwi r0, r24, 16
    addi r30, r30, 0x4
    subf r0, r0, r3
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x28c(r31)
    clrlwi r3, r24, 16
    addi r30, r30, 0x4
    subf r0, r3, r0
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r3, 0x974(r31)
    clrlwi r5, r24, 16
    lwz r3, 0x8(r3)
    cmplwi r3, 0x0
    beq lbl_800C3574
    lwz r3, 0x0(r3)
    li r4, 0x0
    lwz r0, 0x128(r3)
    clrrwi. r0, r0, 31
    beq lbl_800C356C
    lwz r3, 0x114(r3)
    lwz r0, 0x20(r3)
    cmpw r0, r5
    bne lbl_800C356C
    li r4, 0x1
lbl_800C356C:
    stw r4, 0x54(r29)
    b lbl_800C357C
lbl_800C3574:
    li r0, 0x0
    stw r0, 0x54(r29)
lbl_800C357C:
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r0, 0x260(r31)
    cmpwi r0, -0x1
    bne lbl_800C3598
    li r3, 0x0
    b lbl_800C35B8
lbl_800C3598:
    cmpwi r0, 0x0
    beq lbl_800C35AC
    lwz r3, 0x25c(r31)
    cmpwi r3, 0x0
    bne lbl_800C35B4
lbl_800C35AC:
    li r3, 0x64
    b lbl_800C35B8
lbl_800C35B4:
    subf r3, r3, r0
lbl_800C35B8:
    clrlwi r0, r24, 16
    addi r30, r30, 0x4
    subf r0, r0, r3
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lha r3, 0x164(r6)
    clrlwi r4, r24, 16
    lha r0, 0x166(r6)
    addi r30, r30, 0x4
    add r0, r3, r0
    subf r0, r4, r0
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r3, 0x28c(r6)
    lis r0, 0x4330
    stw r0, 0x80(r1)
    clrlwi r4, r24, 16
    xoris r0, r3, 0x8000
    lfd f2, lbl_802798A8(r2)
    stw r0, 0x84(r1)
    addi r30, r30, 0x4
    lfs f3, lbl_802798F4(r2)
    lfd f1, 0x80(r1)
    lfs f0, lbl_80279918(r2)
    fsubs f1, f1, f2
    fmuls f1, f3, f1
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x78(r1)
    lwz r0, 0x7c(r1)
    subf r0, r4, r0
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x128(r6)
    clrlwi r5, r24, 16
    li r4, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800C3664
    lwz r3, 0x114(r6)
    lwz r0, 0x20(r3)
    cmpw r0, r5
    bne lbl_800C3664
    li r4, 0x1
lbl_800C3664:
    stw r4, 0x54(r29)
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r0, 0x260(r6)
    cmpwi r0, -0x1
    bne lbl_800C3684
    li r3, 0x0
    b lbl_800C36D4
lbl_800C3684:
    lis r3, 0x4330
    xoris r4, r0, 0x8000
    lwz r0, 0x27c(r6)
    stw r4, 0x84(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_802798A8(r2)
    stw r3, 0x80(r1)
    lfs f3, lbl_802798F4(r2)
    lfd f0, 0x80(r1)
    stw r0, 0x7c(r1)
    fsubs f1, f0, f2
    stw r3, 0x78(r1)
    lfd f0, 0x78(r1)
    fmuls f1, f3, f1
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x70(r1)
    lwz r0, 0x74(r1)
    subfic r3, r0, 0x64
lbl_800C36D4:
    clrlwi r0, r24, 16
    addi r30, r30, 0x4
    subf r0, r0, r3
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r0, 0x28c(r6)
    clrlwi r3, r24, 16
    addi r30, r30, 0x4
    subf r0, r3, r0
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r3, 0x974(r6)
    clrlwi r5, r24, 16
    lwz r3, 0x8(r3)
    cmplwi r3, 0x0
    beq lbl_800C3744
    lwz r3, 0x0(r3)
    li r4, 0x0
    lwz r0, 0x128(r3)
    clrrwi. r0, r0, 31
    beq lbl_800C373C
    lwz r3, 0x114(r3)
    lwz r0, 0x20(r3)
    cmpw r0, r5
    bne lbl_800C373C
    li r4, 0x1
lbl_800C373C:
    stw r4, 0x54(r29)
    b lbl_800C374C
lbl_800C3744:
    li r0, 0x0
    stw r0, 0x54(r29)
lbl_800C374C:
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r6, 0x34(r31)
    cmplwi r6, 0x0
    bne lbl_800C3770
    li r0, 0x0
    addi r30, r30, 0x4
    stw r0, 0x54(r29)
    b lbl_800C42AC
lbl_800C3770:
    lwz r0, 0xc4(r6)
    cmplwi r0, 0x0
    beq lbl_800C3788
    lwz r0, 0xc0(r6)
    cmplwi r0, 0x0
    bne lbl_800C3798
lbl_800C3788:
    li r0, 0x0
    addi r30, r30, 0x4
    stw r0, 0x54(r29)
    b lbl_800C42AC
lbl_800C3798:
    lwz r4, 0xbc(r6)
    lis r5, 0x4330
    stw r5, 0x80(r1)
    clrlwi r3, r24, 16
    lwz r4, 0x28c(r4)
    li r0, 0x1
    lfd f2, lbl_802798A8(r2)
    xoris r4, r4, 0x8000
    lfs f3, lbl_802798F4(r2)
    stw r4, 0x84(r1)
    lfs f1, lbl_80279918(r2)
    lfd f0, 0x80(r1)
    fsubs f0, f0, f2
    fmuls f0, f3, f0
    fdivs f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x78(r1)
    lwz r4, 0x7c(r1)
    cmpw r4, r3
    bge lbl_800C37F4
    li r0, 0x0
    stw r0, 0x54(r29)
    b lbl_800C3898
lbl_800C37F4:
    stw r0, 0x54(r29)
    lwz r4, 0xc0(r6)
    lwz r3, 0x0(r30)
    lwz r4, 0x28c(r4)
    stw r5, 0x80(r1)
    clrlwi r3, r3, 16
    xoris r4, r4, 0x8000
    stw r4, 0x84(r1)
    lfd f0, 0x80(r1)
    fsubs f0, f0, f2
    fmuls f0, f3, f0
    fdivs f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x78(r1)
    lwz r4, 0x7c(r1)
    cmpw r4, r3
    bge lbl_800C3844
    li r0, 0x0
    stw r0, 0x54(r29)
    b lbl_800C3898
lbl_800C3844:
    stw r0, 0x54(r29)
    lwz r4, 0xc4(r6)
    lwz r3, 0x0(r30)
    lwz r4, 0x28c(r4)
    stw r5, 0x80(r1)
    clrlwi r3, r3, 16
    xoris r4, r4, 0x8000
    stw r4, 0x84(r1)
    lfd f0, 0x80(r1)
    fsubs f0, f0, f2
    fmuls f0, f3, f0
    fdivs f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x78(r1)
    lwz r4, 0x7c(r1)
    cmpw r4, r3
    bge lbl_800C3894
    li r0, 0x0
    stw r0, 0x54(r29)
    b lbl_800C3898
lbl_800C3894:
    stw r0, 0x54(r29)
lbl_800C3898:
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r0, 0x294(r6)
    clrlwi r3, r24, 16
    addi r30, r30, 0x4
    subf r0, r3, r0
    stw r0, 0x54(r29)
    b lbl_800C42AC
    bl fn_800BC8A8
    addi r30, r30, 0x4
    b lbl_800C42AC
    mr r4, r26
    bl fn_800BE8FC
    addi r30, r30, 0x4
    b lbl_800C42AC
    mr r4, r26
    bl fn_800BE968
    mr r3, r23
    bl reset_recording
    addi r30, r30, 0x4
    b lbl_800C42AC
    addi r30, r30, 0x4
    b lbl_800C42AC
    mr r6, r30
    addi r5, r1, 0x18
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    mr r30, r3
    b lbl_800C42AC
    mr r3, r23
    bl handle_playback
    lwz r0, 0x0(r30)
    clrlwi r4, r3, 16
    clrlwi. r0, r0, 24
    beq lbl_800C3954
    addis r0, r4, 0x0
    cmplwi r0, 0xffff
    beq lbl_800C3944
    lwz r3, 0x14(r26)
    li r0, 0x0
    or r3, r3, r4
    stw r3, 0x14(r26)
    stw r0, 0x54(r29)
    b lbl_800C394C
lbl_800C3944:
    li r0, 0x1
    stw r0, 0x54(r29)
lbl_800C394C:
    addi r30, r30, 0x4
    b lbl_800C42AC
lbl_800C3954:
    addis r0, r4, 0x0
    cmplwi r0, 0xffff
    beq lbl_800C3974
    lwz r0, 0x14(r26)
    li r30, 0x0
    or r0, r0, r4
    stw r0, 0x14(r26)
    b lbl_800C42AC
lbl_800C3974:
    addi r30, r30, 0x4
    b lbl_800C42AC
    addi r30, r30, 0x4
    b lbl_800C42AC
    addi r30, r30, 0x4
    b lbl_800C42AC
    extrwi r17, r24, 8, 16
    mr r6, r30
    addi r5, r1, 0x18
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    cmpwi r17, 0x2
    mr r30, r3
    bne lbl_800C39D0
    lwz r4, 0x4(r23)
    cmplwi r4, 0x0
    beq lbl_800C42AC
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    li r0, 0x0
    stw r0, 0x4(r23)
    stw r0, 0x8(r23)
    b lbl_800C42AC
lbl_800C39D0:
    lwz r4, 0x18(r1)
    mr r3, r23
    mr r6, r17
    li r5, 0x0
    lwz r4, 0x0(r4)
    bl init_recording
    b lbl_800C42AC
    clrlwi r0, r24, 24
    cmplwi r0, 0x2
    bne lbl_800C3A0C
    lis r4, 0xf000
    mr r3, r23
    subi r4, r4, 0x1
    bl logical_and_flags
    b lbl_800C3A4C
lbl_800C3A0C:
    cmplwi r0, 0x0
    beq lbl_800C3A20
    mr r3, r23
    bl finish_recording
    b lbl_800C3A4C
lbl_800C3A20:
    extrwi. r0, r24, 8, 16
    beq lbl_800C3A3C
    lhz r4, 0x3be(r6)
    mr r3, r23
    bl handle_record
    stw r3, 0x54(r29)
    b lbl_800C3A4C
lbl_800C3A3C:
    lhz r4, 0x3be(r31)
    mr r3, r23
    bl handle_record
    stw r3, 0x54(r29)
lbl_800C3A4C:
    addi r30, r30, 0x4
    b lbl_800C42AC
    clrlwi r4, r24, 24
    mr r3, r23
    bl get_recording_percent
    stw r3, 0x4c(r29)
    addi r30, r30, 0x4
    stw r3, 0x54(r29)
    b lbl_800C42AC
    mr r6, r30
    addi r5, r1, 0x18
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x18(r1)
    mr r30, r3
    lwz r3, 0x0(r4)
    clrlwi. r0, r3, 31
    beq lbl_800C3A9C
    clrrwi r3, r3, 1
    ori r3, r3, 0x2
    b lbl_800C3AAC
lbl_800C3A9C:
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_800C3AAC
    rlwinm r3, r3, 0, 31, 29
    ori r3, r3, 0x1
lbl_800C3AAC:
    stw r3, 0x4c(r29)
    stw r3, 0x54(r29)
    b lbl_800C42AC
    lwz r17, 0x44(r6)
    cmplwi r17, 0x0
    beq lbl_800C3B10
    extrwi. r0, r24, 8, 16
    beq lbl_800C3AE4
    lwz r5, 0x14(r26)
    mr r3, r31
    mr r4, r31
    bl fn_80086E8C
    stw r3, 0x14(r26)
    b lbl_800C3AF8
lbl_800C3AE4:
    lwz r5, 0x14(r17)
    mr r3, r6
    mr r4, r31
    bl fn_80086E8C
    stw r3, 0x14(r26)
lbl_800C3AF8:
    lwz r0, 0x0(r30)
    clrlwi. r0, r0, 24
    beq lbl_800C3B10
    lwz r0, 0x0(r17)
    oris r0, r0, 0x8
    stw r0, 0x0(r17)
lbl_800C3B10:
    addi r30, r30, 0x4
    b lbl_800C42AC
    clrlwi r0, r24, 24
    cmpwi r0, 0x1
    beq lbl_800C3B34
    bge lbl_800C3B4C
    cmpwi r0, 0x0
    bge lbl_800C3B40
    b lbl_800C3B4C
lbl_800C3B34:
    li r5, 0x1
    bl fn_800BC304
    b lbl_800C3B58
lbl_800C3B40:
    li r5, 0x0
    bl fn_800BC304
    b lbl_800C3B58
lbl_800C3B4C:
    mr r3, r28
    mr r4, r29
    bl fn_800BC8A8
lbl_800C3B58:
    addi r30, r30, 0x4
    b lbl_800C42AC
    lwz r0, 0x130(r31)
    rlwinm. r0, r0, 0, 15, 15
    beq lbl_800C3B78
    li r0, 0x1
    stw r0, 0x54(r29)
    b lbl_800C3B80
lbl_800C3B78:
    li r0, 0x0
    stw r0, 0x54(r29)
lbl_800C3B80:
    lha r0, 0x8(r26)
    cmpwi r0, 0x5
    bne lbl_800C3B98
    lwz r0, 0x0(r26)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_800C3CD0
lbl_800C3B98:
    lwz r4, 0x4(r30)
    mr r3, r28
    bl fn_800B0310
    b lbl_800C3CC0
lbl_800C3BA8:
    cmplwi r5, 0x9
    bgt lbl_800C3C14
    lis r4, jumptable_8020F9B0@ha
    slwi r0, r5, 2
    addi r4, r4, jumptable_8020F9B0@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    lwz r17, 0x128(r31)
    b lbl_800C3C14
    lwz r17, 0x12c(r31)
    b lbl_800C3C14
    lwz r17, 0x130(r31)
    b lbl_800C3C14
    lwz r17, 0x138(r31)
    b lbl_800C3C14
    lwz r17, 0x140(r31)
    b lbl_800C3C14
    lwz r17, 0x148(r31)
    b lbl_800C3C14
    lwz r17, 0x87c(r31)
    b lbl_800C3C14
    lwz r17, 0x134(r31)
    b lbl_800C3C14
    lwz r17, 0x13c(r31)
    b lbl_800C3C14
    lwz r17, 0x144(r31)
lbl_800C3C14:
    lwz r4, 0x4(r3)
    and r0, r4, r17
    cmplw r4, r0
    bne lbl_800C3CBC
    lwz r4, 0x34(r26)
    li r6, 0x0
    lfs f0, 0x1c4(r31)
    lfs f1, 0x0(r4)
    fcmpo cr0, f1, f0
    bgt lbl_800C3C60
    lfs f1, 0x4(r4)
    li r6, 0x1
    fcmpo cr0, f1, f0
    bgt lbl_800C3C60
    lfs f1, 0x8(r4)
    li r6, 0x2
    fcmpo cr0, f1, f0
    bgt lbl_800C3C60
    li r6, 0x3
lbl_800C3C60:
    lwz r0, 0x8(r3)
    li r5, -0x10b
    li r4, 0x5
    li r3, 0x0
    sth r0, 0x20(r26)
    li r0, 0x1
    sth r6, 0x22(r26)
    lha r6, 0x20(r26)
    lha r7, 0x22(r26)
    slwi r6, r6, 2
    add r6, r7, r6
    stw r6, 0x8(r29)
    lwz r6, 0x0(r26)
    and r5, r6, r5
    stw r5, 0x0(r26)
    lwz r5, 0x0(r26)
    oris r5, r5, 0x20
    ori r5, r5, 0x10
    stw r5, 0x0(r26)
    sth r4, 0x8(r26)
    stw r3, 0x14(r26)
    stw r0, 0x54(r29)
    b lbl_800C3CD0
lbl_800C3CBC:
    addi r3, r3, 0xc
lbl_800C3CC0:
    lwz r5, 0x0(r3)
    addis r0, r5, 0x1
    cmplwi r0, 0xffff
    bne lbl_800C3BA8
lbl_800C3CD0:
    addi r30, r30, 0x8
    b lbl_800C42AC
    mr r6, r30
    addi r5, r1, 0x10
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    mr r0, r3
    mr r3, r31
    mr r30, r0
    addi r5, r1, 0xc
    li r4, 0x0
    bl fn_8010CA24
    lfs f0, lbl_802798B0(r2)
    fcmpo cr0, f1, f0
    bge lbl_800C3D1C
    li r0, 0x0
    lfs f1, lbl_802798B4(r2)
    stw r0, 0x54(r29)
    bl fn_8010CD0C
    b lbl_800C42AC
lbl_800C3D1C:
    lwz r3, 0x10(r1)
    lfd f3, lbl_802798E8(r2)
    lfs f0, 0x0(r3)
    lfs f2, lbl_802798F0(r2)
    fmul f3, f3, f0
    frsp f3, f3
    fsubs f0, f1, f3
    fcmpo cr0, f0, f2
    ble lbl_800C3D4C
    li r0, 0x1
    stw r0, 0xc(r29)
    b lbl_800C3D6C
lbl_800C3D4C:
    fsubs f0, f3, f1
    fcmpo cr0, f0, f2
    ble lbl_800C3D64
    li r0, -0x1
    stw r0, 0xc(r29)
    b lbl_800C3D6C
lbl_800C3D64:
    li r0, 0x0
    stw r0, 0xc(r29)
lbl_800C3D6C:
    lfs f0, lbl_802798B0(r2)
    fcmpo cr0, f1, f0
    bge lbl_800C3D7C
    fneg f1, f1
lbl_800C3D7C:
    lfd f0, lbl_80279920(r2)
    li r0, 0x1
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0x10(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
    addi r30, r30, 0x4
    bl return_FLOAT_802773d4
    lfs f0, lbl_802798B4(r2)
    fcmpo cr0, f1, f0
    ble lbl_800C3DBC
    lfs f1, lbl_802798B8(r2)
    bl fn_800BBA48
    stw r3, 0x54(r29)
    b lbl_800C42AC
lbl_800C3DBC:
    li r0, 0x0
    stw r0, 0x54(r29)
    b lbl_800C42AC
    extrwi r0, r24, 8, 16
    clrlwi r3, r24, 24
    cmpwi r0, 0x1
    beq lbl_800C3DF4
    bge lbl_800C3DFC
    cmpwi r0, 0x0
    bge lbl_800C3DE8
    b lbl_800C3DFC
lbl_800C3DE8:
    lwz r0, 0x2b0(r31)
    srawi r25, r0, 8
    b lbl_800C3DFC
lbl_800C3DF4:
    lwz r0, 0x2b0(r6)
    srawi r25, r0, 8
lbl_800C3DFC:
    subf r0, r3, r25
    addi r30, r30, 0x4
    stw r0, 0x54(r29)
    b lbl_800C42AC
    extrwi r0, r24, 8, 16
    clrlwi r3, r24, 24
    cmpwi r0, 0x1
    beq lbl_800C3E3C
    bge lbl_800C3E48
    cmpwi r0, 0x0
    bge lbl_800C3E2C
    b lbl_800C3E48
lbl_800C3E2C:
    lwz r0, 0x2b0(r31)
    lwz r4, 0x128(r31)
    srawi r25, r0, 8
    b lbl_800C3E48
lbl_800C3E3C:
    lwz r0, 0x2b0(r6)
    lwz r4, 0x128(r6)
    srawi r25, r0, 8
lbl_800C3E48:
    clrrwi. r0, r4, 31
    addi r30, r30, 0x4
    beq lbl_800C42AC
    subf. r0, r3, r25
    ble lbl_800C42AC
    li r30, 0x0
    b lbl_800C42AC
    lis r5, lbl_802431D0@ha
    mr r6, r30
    addi r25, r5, lbl_802431D0@l
    addi r5, r1, 0x10
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    li r0, 0x0
    lis r4, lbl_802431D0@ha
    addi r18, r4, lbl_802431D0@l
    stw r0, 0x54(r29)
    mr r30, r3
    li r20, 0x0
    mr r19, r18
    b lbl_800C3F8C
lbl_800C3E98:
    lha r3, 0x4(r18)
    lwz r0, 0x4(r31)
    cmpw r3, r0
    beq lbl_800C3F80
    addi r3, r1, 0x34
    addi r4, r31, 0x19c
    addi r5, r19, 0x24
    bl fn_8007A788
    addi r3, r1, 0x34
    bl fn_80042254
    mr r17, r3
    addi r3, r1, 0x34
    addi r4, r31, 0x19c
    addi r5, r27, 0x19c
    bl fn_8007A788
    addi r3, r1, 0x34
    bl fn_80042254
    lis r4, 0x4330
    xoris r3, r3, 0x8000
    xoris r0, r17, 0x8000
    stw r3, 0x84(r1)
    lfd f2, lbl_802798A8(r2)
    stw r4, 0x80(r1)
    lfs f3, lbl_8027989C(r2)
    lfd f0, 0x80(r1)
    stw r0, 0x7c(r1)
    fsubs f1, f0, f2
    stw r4, 0x78(r1)
    lfd f0, 0x78(r1)
    fmuls f1, f3, f1
    fsubs f0, f0, f2
    fmuls f0, f3, f0
    fsubs f1, f1, f0
    bl fn_8007A6F4
    frsp f1, f1
    lfs f0, lbl_80279898(r2)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_800C3F3C
    lfs f0, lbl_80279894(r2)
    fsubs f1, f0, f1
lbl_800C3F3C:
    lwz r3, 0x10(r1)
    lfs f0, 0x0(r3)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_800C3F80
    mulli r4, r20, 0xc
    addi r3, r31, 0x19c
    addi r4, r4, 0x24
    add r4, r25, r4
    bl call_PSVECDistance
    lfd f0, lbl_80279920(r2)
    li r0, 0x1
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
lbl_800C3F80:
    addi r18, r18, 0x2
    addi r19, r19, 0xc
    addi r20, r20, 0x1
lbl_800C3F8C:
    lwz r0, 0x0(r25)
    cmpw r20, r0
    blt lbl_800C3E98
    b lbl_800C42AC
    extrwi r0, r24, 8, 16
    clrlwi r4, r24, 24
    cmpwi r0, 0x1
    beq lbl_800C3FC8
    bge lbl_800C3FD0
    cmpwi r0, 0x0
    bge lbl_800C3FBC
    b lbl_800C3FD0
lbl_800C3FBC:
    lwz r3, 0x974(r31)
    lwz r3, 0x8(r3)
    b lbl_800C3FD0
lbl_800C3FC8:
    lwz r3, 0x974(r6)
    lwz r3, 0x8(r3)
lbl_800C3FD0:
    cmplwi r3, 0x0
    beq lbl_800C4010
    cmpwi r0, 0x1
    beq lbl_800C3FFC
    bge lbl_800C4004
    cmpwi r0, 0x0
    bge lbl_800C3FF0
    b lbl_800C4004
lbl_800C3FF0:
    lwz r0, 0x2b0(r31)
    srawi r25, r0, 8
    b lbl_800C4004
lbl_800C3FFC:
    lwz r0, 0x2b0(r27)
    srawi r25, r0, 8
lbl_800C4004:
    subf r0, r4, r25
    stw r0, 0x54(r29)
    b lbl_800C4018
lbl_800C4010:
    li r0, 0x0
    stw r0, 0x54(r29)
lbl_800C4018:
    addi r30, r30, 0x4
    b lbl_800C42AC
    extrwi r0, r24, 8, 16
    clrlwi r4, r24, 24
    cmpwi r0, 0x1
    beq lbl_800C404C
    bge lbl_800C4054
    cmpwi r0, 0x0
    bge lbl_800C4040
    b lbl_800C4054
lbl_800C4040:
    lwz r3, 0x974(r31)
    lwz r3, 0x8(r3)
    b lbl_800C4054
lbl_800C404C:
    lwz r3, 0x974(r6)
    lwz r3, 0x8(r3)
lbl_800C4054:
    cmplwi r3, 0x0
    beq lbl_800C409C
    cmpwi r0, 0x1
    beq lbl_800C4088
    bge lbl_800C40A4
    cmpwi r0, 0x0
    bge lbl_800C4074
    b lbl_800C40A4
lbl_800C4074:
    lwz r3, 0x0(r3)
    lwz r0, 0x2b0(r3)
    lwz r7, 0x128(r3)
    srawi r25, r0, 8
    b lbl_800C40A4
lbl_800C4088:
    lwz r3, 0x0(r3)
    lwz r0, 0x2b0(r3)
    lwz r7, 0x128(r3)
    srawi r25, r0, 8
    b lbl_800C40A4
lbl_800C409C:
    li r0, 0x0
    stw r0, 0x54(r29)
lbl_800C40A4:
    clrrwi. r0, r7, 31
    addi r30, r30, 0x4
    beq lbl_800C42AC
    subf. r0, r4, r25
    ble lbl_800C42AC
    li r30, 0x0
    b lbl_800C42AC
    lfs f31, lbl_802798B0(r2)
    mr r3, r31
    addi r4, r1, 0x8
    addi r5, r1, 0x28
    fmr f30, f31
    addi r6, r1, 0x1c
    li r7, 0x3
    bl fn_8010C5EC
    mr r17, r3
    mr r3, r28
    mr r4, r29
    mr r6, r30
    addi r5, r1, 0x10
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    cmpwi r17, 0x0
    mr r30, r3
    ble lbl_800C42AC
    addi r3, r1, 0x28
    addi r4, r1, 0x1c
    lfd f4, lbl_80279920(r2)
    lfs f2, lbl_802798B0(r2)
    lfs f1, lbl_80279898(r2)
    lfs f0, lbl_80279894(r2)
    mtctr r17
    ble lbl_800C416C
lbl_800C4124:
    lfs f3, 0x0(r3)
    fmul f3, f4, f3
    frsp f3, f3
    stfs f3, 0x0(r3)
    lfs f3, 0x0(r3)
    fcmpo cr0, f31, f3
    bgt lbl_800C4148
    fcmpu cr0, f2, f31
    bne lbl_800C4150
lbl_800C4148:
    fmr f31, f3
    lfs f30, 0x0(r4)
lbl_800C4150:
    fcmpo cr0, f30, f1
    cror eq, gt, eq
    bne lbl_800C4160
    fsubs f30, f0, f30
lbl_800C4160:
    addi r3, r3, 0x4
    addi r4, r4, 0x4
    bdnz lbl_800C4124
lbl_800C416C:
    stfs f31, 0x4c(r29)
    li r0, 0x1
    stfs f30, 0x2c(r29)
    stw r0, 0x54(r29)
    b lbl_800C42AC
    lwz r5, 0x34(r31)
    cmplwi r5, 0x0
    bne lbl_800C4194
    addi r30, r30, 0x4
    b lbl_800C42AC
lbl_800C4194:
    lwz r4, 0xc4(r5)
    cmplwi r4, 0x0
    bne lbl_800C41E8
    lwz r3, 0xc0(r5)
    cmplwi r3, 0x0
    bne lbl_800C41BC
    li r0, 0x0
    addi r30, r30, 0x4
    stw r0, 0x54(r29)
    b lbl_800C42AC
lbl_800C41BC:
    lwz r0, 0x260(r3)
    cmpwi r0, 0x0
    blt lbl_800C41D8
    li r0, 0x1
    addi r30, r30, 0x4
    stw r0, 0x54(r29)
    b lbl_800C42AC
lbl_800C41D8:
    li r0, 0x0
    addi r30, r30, 0x4
    stw r0, 0x54(r29)
    b lbl_800C42AC
lbl_800C41E8:
    lwz r3, 0xc0(r5)
    lwz r0, 0x260(r3)
    cmpwi r0, 0x0
    bge lbl_800C4204
    lwz r0, 0x260(r4)
    cmpwi r0, 0x0
    blt lbl_800C429C
lbl_800C4204:
    li r0, 0x1
    stw r0, 0x54(r29)
    lwz r3, 0xc0(r5)
    lwz r4, 0x260(r3)
    cmpwi r4, 0x0
    blt lbl_800C4248
    lwz r3, 0xc4(r5)
    lwz r3, 0x260(r3)
    cmpwi r3, 0x0
    blt lbl_800C4248
    cmpw r4, r3
    bgt lbl_800C423C
    stw r0, 0x4c(r29)
    b lbl_800C42A8
lbl_800C423C:
    li r0, 0x2
    stw r0, 0x4c(r29)
    b lbl_800C42A8
lbl_800C4248:
    cmpwi r4, 0x0
    blt lbl_800C426C
    lwz r3, 0xc4(r5)
    lwz r0, 0x260(r3)
    cmpwi r0, 0x0
    bge lbl_800C426C
    li r0, 0x1
    stw r0, 0x4c(r29)
    b lbl_800C42A8
lbl_800C426C:
    cmpwi r4, 0x0
    bge lbl_800C4290
    lwz r3, 0xc4(r5)
    lwz r0, 0x260(r3)
    cmpwi r0, 0x0
    blt lbl_800C4290
    li r0, 0x2
    stw r0, 0x4c(r29)
    b lbl_800C42A8
lbl_800C4290:
    li r0, 0x0
    stw r0, 0x4c(r29)
    b lbl_800C42A8
lbl_800C429C:
    li r0, 0x0
    stw r0, 0x54(r29)
    stw r0, 0x4c(r29)
lbl_800C42A8:
    addi r30, r30, 0x4
lbl_800C42AC:
    mr r3, r30
    psq_l f31, 0xe8(r1), 0, 0
    lfd f31, 0xe0(r1)
    psq_l f30, 0xd8(r1), 0, 0
    lfd f30, 0xd0(r1)
    lmw r17, 0x94(r1)
    lwz r0, 0xf4(r1)
    mtlr r0
    addi r1, r1, 0xf0
    blr
}

asm void call_PSVECDistance() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl PSVECDistance
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800C42F4() {
    nofralloc
    lwz r4, 0x5c(r3)
    lwz r5, 0x0(r4)
    addi r0, r4, 0x4
    stw r0, 0x5c(r3)
    mr r3, r5
    blr
}

asm void fn_800C430C() {
    nofralloc
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x14(r4)
    cmpwi r0, 0x1
    bne lbl_800C4328
    li r3, 0xf
    blr
lbl_800C4328:
    lwz r0, 0x980(r3)
    srawi r3, r0, 4
    blr
}

asm void fn_800C4334() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    stw r29, 0x24(r1)
    mr r29, r3
    li r3, 0x0
    lwz r31, 0x40(r29)
    bl fn_8001D71C
    lwz r3, 0x974(r29)
    lwz r3, 0x8(r3)
    cmplwi r3, 0x0
    beq lbl_800C43E4
    lwz r30, 0x0(r3)
    addi r3, r1, 0x8
    lfs f1, 0x19c(r29)
    lfs f0, 0x19c(r30)
    fsubs f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x1a0(r29)
    lfs f0, 0x1a0(r30)
    fsubs f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0x1a4(r29)
    lfs f0, 0x1a4(r30)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    bl fn_80042254
    stw r3, lbl_80277248(r13)
    addi r4, r30, 0x19c
    lwz r0, 0x1b0(r29)
    subf r0, r0, r3
    addi r3, r29, 0x19c
    slwi r0, r0, 16
    srawi r0, r0, 16
    stw r0, lbl_80277248(r13)
    bl PSVECDistance
    stfs f1, 0x97c(r29)
    addi r3, r30, 0x19c
    lwz r4, 0x40(r29)
    addi r4, r4, 0x19c
    bl PSVECDistance
    stfs f1, lbl_80277238(r13)
lbl_800C43E4:
    lwz r3, 0x974(r31)
    lwz r3, 0x8(r3)
    cmplwi r3, 0x0
    beq lbl_800C4458
    lwz r31, 0x0(r3)
    addi r3, r1, 0x8
    lfs f1, 0x19c(r29)
    lfs f0, 0x19c(r31)
    fsubs f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x1a0(r29)
    lfs f0, 0x1a0(r31)
    fsubs f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0x1a4(r29)
    lfs f0, 0x1a4(r31)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    bl fn_80042254
    stw r3, lbl_80277244(r13)
    addi r4, r31, 0x19c
    lwz r0, 0x1b0(r29)
    subf r0, r0, r3
    addi r3, r29, 0x19c
    slwi r0, r0, 16
    srawi r0, r0, 16
    stw r0, lbl_80277244(r13)
    bl PSVECDistance
    stfs f1, lbl_80277234(r13)
lbl_800C4458:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800C4474() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    stw r29, 0x24(r1)
    mr r29, r3
    li r3, 0x0
    lwz r31, 0x40(r29)
    bl fn_8001D71C
    lwz r4, 0x974(r29)
    addi r3, r1, 0x14
    lfs f1, 0x19c(r29)
    lwz r4, 0x4(r4)
    lwz r30, 0x0(r4)
    lfs f0, 0x19c(r30)
    fsubs f0, f1, f0
    stfs f0, 0x14(r1)
    lfs f1, 0x1a0(r29)
    lfs f0, 0x1a0(r30)
    fsubs f0, f1, f0
    stfs f0, 0x18(r1)
    lfs f1, 0x1a4(r29)
    lfs f0, 0x1a4(r30)
    fsubs f0, f1, f0
    stfs f0, 0x1c(r1)
    bl fn_80042254
    stw r3, lbl_80277250(r13)
    addi r3, r1, 0x14
    lfs f1, 0x19c(r29)
    lfs f0, 0x19c(r31)
    fsubs f0, f1, f0
    stfs f0, 0x14(r1)
    lfs f1, 0x1a0(r29)
    lfs f0, 0x1a0(r31)
    fsubs f0, f1, f0
    stfs f0, 0x18(r1)
    lfs f1, 0x1a4(r29)
    lfs f0, 0x1a4(r31)
    fsubs f0, f1, f0
    stfs f0, 0x1c(r1)
    bl fn_80042254
    stw r3, lbl_8027724C(r13)
    addi r3, r1, 0x14
    lfs f1, 0x19c(r30)
    lfs f0, 0x19c(r29)
    fsubs f0, f1, f0
    stfs f0, 0x14(r1)
    lfs f1, 0x1a0(r30)
    lfs f0, 0x1a0(r29)
    fsubs f0, f1, f0
    stfs f0, 0x18(r1)
    lfs f1, 0x1a4(r30)
    lfs f0, 0x1a4(r29)
    fsubs f0, f1, f0
    stfs f0, 0x1c(r1)
    bl fn_80042254
    stw r3, lbl_80277248(r13)
    addi r3, r1, 0x14
    lfs f1, 0x19c(r30)
    lfs f0, 0x19c(r31)
    fsubs f0, f1, f0
    stfs f0, 0x14(r1)
    lfs f1, 0x1a0(r30)
    lfs f0, 0x1a0(r31)
    fsubs f0, f1, f0
    stfs f0, 0x18(r1)
    lfs f1, 0x1a4(r30)
    lfs f0, 0x1a4(r31)
    fsubs f0, f1, f0
    stfs f0, 0x1c(r1)
    bl fn_80042254
    stw r3, lbl_80277244(r13)
    addi r3, r1, 0x14
    lfs f1, 0x19c(r31)
    lfs f0, 0x19c(r30)
    fsubs f0, f1, f0
    stfs f0, 0x14(r1)
    lfs f1, 0x1a0(r31)
    lfs f0, 0x1a0(r30)
    fsubs f0, f1, f0
    stfs f0, 0x18(r1)
    lfs f1, 0x1a4(r31)
    lfs f0, 0x1a4(r30)
    fsubs f0, f1, f0
    stfs f0, 0x1c(r1)
    bl fn_80042254
    stw r3, lbl_80277240(r13)
    addi r3, r1, 0x14
    lfs f1, 0x19c(r31)
    lfs f0, 0x19c(r29)
    fsubs f0, f1, f0
    stfs f0, 0x14(r1)
    lfs f1, 0x1a0(r31)
    lfs f0, 0x1a0(r29)
    fsubs f0, f1, f0
    stfs f0, 0x18(r1)
    lfs f1, 0x1a4(r31)
    lfs f0, 0x1a4(r29)
    fsubs f0, f1, f0
    stfs f0, 0x1c(r1)
    bl fn_80042254
    stw r3, lbl_8027723C(r13)
    addi r3, r29, 0x19c
    addi r4, r30, 0x19c
    bl PSVECDistance
    stfs f1, 0x97c(r29)
    addi r3, r1, 0x14
    lfs f0, lbl_802798B0(r2)
    addi r4, r1, 0x8
    lfs f1, 0x19c(r29)
    stfs f1, 0x14(r1)
    lfs f1, 0x1a0(r29)
    stfs f1, 0x18(r1)
    lfs f1, 0x1a4(r29)
    stfs f1, 0x1c(r1)
    lfs f1, 0x19c(r30)
    stfs f1, 0x8(r1)
    lfs f1, 0x1a0(r30)
    stfs f1, 0xc(r1)
    lfs f1, 0x1a4(r30)
    stfs f1, 0x10(r1)
    stfs f0, 0x18(r1)
    stfs f0, 0xc(r1)
    bl PSVECDistance
    stfs f1, lbl_80277230(r13)
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm seqw* seq_opcode_group_44(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmpwi r0, 0x2
    beq lbl_800C4F80
    bge lbl_800C46C8
    cmpwi r0, 0x0
    beq lbl_800C46D8
    bge lbl_800C47BC
    b lbl_800C4FB0
lbl_800C46C8:
    cmpwi r0, 0x4
    beq lbl_800C4FA0
    bge lbl_800C4FB0
    b lbl_800C4F8C
lbl_800C46D8:
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r0, 0x0(r4)
    cmplwi r0, 0x8
    bgt lbl_800C4FB0
    lis r3, jumptable_8020FEA0@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020FEA0@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r4, 0x8(r1)
    li r3, 0x1
    lwz r4, 0x0(r4)
    bl stats_update_total_special_jutsu_kos
    b lbl_800C4FB0
    lwz r4, 0x8(r1)
    li r3, 0x1
    lwz r4, 0x0(r4)
    bl stats_update_longest_combo
    b lbl_800C4FB0
    li r3, 0x1
    bl stats_update_fastest_win_time
    b lbl_800C4FB0
    lwz r4, 0x8(r1)
    li r3, 0x1
    lwz r4, 0x0(r4)
    bl stats_update_total_projectiles_thrown
    b lbl_800C4FB0
    lwz r4, 0x8(r1)
    li r3, 0x1
    lwz r4, 0x0(r4)
    bl stats_update_total_num_of_throws
    b lbl_800C4FB0
    lwz r4, 0x8(r1)
    li r3, 0x1
    lwz r4, 0x0(r4)
    bl stats_update_total_throw_cancel_rate
    b lbl_800C4FB0
    lwz r4, 0x8(r1)
    li r3, 0x1
    lwz r4, 0x0(r4)
    bl stats_update_total_num_of_sidesteps
    b lbl_800C4FB0
    lwz r4, 0x8(r1)
    li r3, 0x1
    lwz r4, 0x0(r4)
    bl stats_update_total_num_of_sub_jutsu
    b lbl_800C4FB0
    lwz r3, 0x8(r1)
    lwz r3, 0x0(r3)
    bl save_update_total_matches
    b lbl_800C4FB0
lbl_800C47BC:
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    mr r31, r3
    lwz r0, 0x0(r3)
    cmplwi r0, 0xf
    bgt lbl_800C4F78
    lis r3, jumptable_8020FE60@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020FE60@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r0, 0x4(r31)
    cmpwi r0, 0x2
    beq lbl_800C483C
    bge lbl_800C4810
    cmpwi r0, 0x0
    beq lbl_800C481C
    bge lbl_800C482C
    b lbl_800C4F78
lbl_800C4810:
    cmpwi r0, 0x4
    bge lbl_800C4F78
    b lbl_800C4854
lbl_800C481C:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000B0D4
    b lbl_800C4F78
lbl_800C482C:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000B0BC
    b lbl_800C4F78
lbl_800C483C:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000B0A8
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C4F78
lbl_800C4854:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000B094
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C4F78
    lwz r0, 0x4(r31)
    cmpwi r0, 0x3
    beq lbl_800C48D4
    bge lbl_800C4894
    cmpwi r0, 0x1
    beq lbl_800C48B4
    bge lbl_800C48C4
    cmpwi r0, 0x0
    bge lbl_800C48A4
    b lbl_800C4F78
lbl_800C4894:
    cmpwi r0, 0x5
    beq lbl_800C4904
    bge lbl_800C4F78
    b lbl_800C48EC
lbl_800C48A4:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000B07C
    b lbl_800C4F78
lbl_800C48B4:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000B064
    b lbl_800C4F78
lbl_800C48C4:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000B04C
    b lbl_800C4F78
lbl_800C48D4:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000B038
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C4F78
lbl_800C48EC:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000B024
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C4F78
lbl_800C4904:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000B010
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C4F78
    lwz r0, 0x4(r31)
    cmpwi r0, 0x2
    beq lbl_800C4968
    bge lbl_800C493C
    cmpwi r0, 0x0
    beq lbl_800C4948
    bge lbl_800C4958
    b lbl_800C4F78
lbl_800C493C:
    cmpwi r0, 0x4
    bge lbl_800C4F78
    b lbl_800C4980
lbl_800C4948:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000AF00
    b lbl_800C4F78
lbl_800C4958:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000AEE8
    b lbl_800C4F78
lbl_800C4968:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000AED4
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C4F78
lbl_800C4980:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000AEC0
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C4F78
    lwz r0, 0x4(r31)
    cmpwi r0, 0x2
    beq lbl_800C49E4
    bge lbl_800C49B8
    cmpwi r0, 0x0
    beq lbl_800C49C4
    bge lbl_800C49D4
    b lbl_800C4F78
lbl_800C49B8:
    cmpwi r0, 0x4
    bge lbl_800C4F78
    b lbl_800C49FC
lbl_800C49C4:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl set_options_unlocked
    b lbl_800C4F78
lbl_800C49D4:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000AE38
    b lbl_800C4F78
lbl_800C49E4:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl get_options_unlocked
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C4F78
lbl_800C49FC:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000AE10
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C4F78
    lwz r0, 0x4(r31)
    cmpwi r0, 0x2
    beq lbl_800C4A60
    bge lbl_800C4A34
    cmpwi r0, 0x0
    beq lbl_800C4A40
    bge lbl_800C4A50
    b lbl_800C4F78
lbl_800C4A34:
    cmpwi r0, 0x4
    bge lbl_800C4F78
    b lbl_800C4A78
lbl_800C4A40:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl set_chr_unlocked_1
    b lbl_800C4F78
lbl_800C4A50:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl set_chr_unlocked_2
    b lbl_800C4F78
lbl_800C4A60:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl get_chr_unlocked_1
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C4F78
lbl_800C4A78:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl get_chr_unlocked_2
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C4F78
    lwz r0, 0x4(r31)
    cmpwi r0, 0x2
    beq lbl_800C4ADC
    bge lbl_800C4AB0
    cmpwi r0, 0x0
    beq lbl_800C4ABC
    bge lbl_800C4ACC
    b lbl_800C4F78
lbl_800C4AB0:
    cmpwi r0, 0x4
    bge lbl_800C4F78
    b lbl_800C4AF4
lbl_800C4ABC:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000ADA0
    b lbl_800C4F78
lbl_800C4ACC:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000AD88
    b lbl_800C4F78
lbl_800C4ADC:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl get_stg_unlocked
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C4F78
lbl_800C4AF4:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000AD60
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C4F78
    lwz r0, 0x4(r31)
    cmpwi r0, 0x3
    beq lbl_800C4B74
    bge lbl_800C4B34
    cmpwi r0, 0x1
    beq lbl_800C4B54
    bge lbl_800C4B64
    cmpwi r0, 0x0
    bge lbl_800C4B44
    b lbl_800C4F78
lbl_800C4B34:
    cmpwi r0, 0x5
    beq lbl_800C4BA4
    bge lbl_800C4F78
    b lbl_800C4B8C
lbl_800C4B44:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000AD48
    b lbl_800C4F78
lbl_800C4B54:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000AD30
    b lbl_800C4F78
lbl_800C4B64:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000AD18
    b lbl_800C4F78
lbl_800C4B74:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000AD04
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C4F78
lbl_800C4B8C:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000ACF0
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C4F78
lbl_800C4BA4:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000ACDC
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C4F78
    lwz r0, 0x4(r31)
    cmpwi r0, 0x2
    beq lbl_800C4C08
    bge lbl_800C4BDC
    cmpwi r0, 0x0
    beq lbl_800C4BE8
    bge lbl_800C4BF8
    b lbl_800C4F78
lbl_800C4BDC:
    cmpwi r0, 0x4
    bge lbl_800C4F78
    b lbl_800C4C20
lbl_800C4BE8:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl set_chr_file_1
    b lbl_800C4F78
lbl_800C4BF8:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl set_chr_file_2
    b lbl_800C4F78
lbl_800C4C08:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl get_chr_file_1
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C4F78
lbl_800C4C20:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl get_chr_file_2
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C4F78
    lwz r0, 0x4(r31)
    cmpwi r0, 0x2
    beq lbl_800C4C84
    bge lbl_800C4C58
    cmpwi r0, 0x0
    beq lbl_800C4C64
    bge lbl_800C4C74
    b lbl_800C4F78
lbl_800C4C58:
    cmpwi r0, 0x4
    bge lbl_800C4F78
    b lbl_800C4C9C
lbl_800C4C64:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl set_voice_samples_1
    b lbl_800C4F78
lbl_800C4C74:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl set_voice_samples_2
    b lbl_800C4F78
lbl_800C4C84:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl get_voice_samples_1
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C4F78
lbl_800C4C9C:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl get_voice_samples_2
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C4F78
    lwz r0, 0x4(r31)
    cmpwi r0, 0x2
    beq lbl_800C4D00
    bge lbl_800C4CD4
    cmpwi r0, 0x0
    beq lbl_800C4CE0
    bge lbl_800C4CF0
    b lbl_800C4F78
lbl_800C4CD4:
    cmpwi r0, 0x4
    bge lbl_800C4F78
    b lbl_800C4D18
lbl_800C4CE0:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000AC14
    b lbl_800C4F78
lbl_800C4CF0:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000ABFC
    b lbl_800C4F78
lbl_800C4D00:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000ABE8
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C4F78
lbl_800C4D18:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000ABD4
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C4F78
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    beq lbl_800C4D68
    bge lbl_800C4D4C
    cmpwi r0, 0x0
    bge lbl_800C4D58
    b lbl_800C4F78
lbl_800C4D4C:
    cmpwi r0, 0x3
    bge lbl_800C4F78
    b lbl_800C4D78
lbl_800C4D58:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000AB1C
    b lbl_800C4F78
lbl_800C4D68:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000AAE8
    b lbl_800C4F78
lbl_800C4D78:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000AAB8
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C4F78
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    beq lbl_800C4DC8
    bge lbl_800C4DAC
    cmpwi r0, 0x0
    bge lbl_800C4DB8
    b lbl_800C4F78
lbl_800C4DAC:
    cmpwi r0, 0x3
    bge lbl_800C4F78
    b lbl_800C4DD8
lbl_800C4DB8:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000AA2C
    b lbl_800C4F78
lbl_800C4DC8:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000A9F8
    b lbl_800C4F78
lbl_800C4DD8:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl mission_mode_check_data
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C4F78
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    beq lbl_800C4E28
    bge lbl_800C4E0C
    cmpwi r0, 0x0
    bge lbl_800C4E18
    b lbl_800C4F78
lbl_800C4E0C:
    cmpwi r0, 0x3
    bge lbl_800C4F78
    b lbl_800C4E38
lbl_800C4E18:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000A994
    b lbl_800C4F78
lbl_800C4E28:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000A960
    b lbl_800C4F78
lbl_800C4E38:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000A930
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C4F78
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    beq lbl_800C4E88
    bge lbl_800C4E6C
    cmpwi r0, 0x0
    bge lbl_800C4E78
    b lbl_800C4F78
lbl_800C4E6C:
    cmpwi r0, 0x3
    bge lbl_800C4F78
    b lbl_800C4E98
lbl_800C4E78:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000A8FC
    b lbl_800C4F78
lbl_800C4E88:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000A8C8
    b lbl_800C4F78
lbl_800C4E98:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000A898
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C4F78
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    beq lbl_800C4F78
    bge lbl_800C4ECC
    cmpwi r0, 0x0
    bge lbl_800C4ED8
    b lbl_800C4F78
lbl_800C4ECC:
    cmpwi r0, 0x3
    bge lbl_800C4F78
    b lbl_800C4EE8
lbl_800C4ED8:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000ABBC
    b lbl_800C4F78
lbl_800C4EE8:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000ABA8
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C4F78
    lwz r0, 0x4(r31)
    cmpwi r0, 0x2
    beq lbl_800C4F4C
    bge lbl_800C4F20
    cmpwi r0, 0x0
    beq lbl_800C4F2C
    bge lbl_800C4F3C
    b lbl_800C4F78
lbl_800C4F20:
    cmpwi r0, 0x4
    bge lbl_800C4F78
    b lbl_800C4F64
lbl_800C4F2C:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000AEA8
    b lbl_800C4F78
lbl_800C4F3C:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000AE90
    b lbl_800C4F78
lbl_800C4F4C:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000AE7C
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C4F78
lbl_800C4F64:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8000AE68
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
lbl_800C4F78:
    addi r31, r31, 0x8
    b lbl_800C4FB0
lbl_800C4F80:
    bl get_all_unlocks
    addi r31, r31, 0x4
    b lbl_800C4FB0
lbl_800C4F8C:
    bl main_menu_show_unlock
    stw r3, 0x4c(r30)
    addi r31, r31, 0x4
    stw r3, 0x54(r30)
    b lbl_800C4FB0
lbl_800C4FA0:
    bl unlock_checks
    stw r3, 0x4c(r30)
    addi r31, r31, 0x4
    stw r3, 0x54(r30)
lbl_800C4FB0:
    lwz r0, 0x24(r1)
    mr r3, r31
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm seqw* seq_opcode_group_43(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmpwi r0, 0x3
    beq lbl_800C50A0
    bge lbl_800C5014
    cmpwi r0, 0x1
    beq lbl_800C5058
    bge lbl_800C508C
    cmpwi r0, 0x0
    bge lbl_800C5024
    b lbl_800C5108
lbl_800C5014:
    cmpwi r0, 0x5
    beq lbl_800C50E0
    bge lbl_800C5108
    b lbl_800C50CC
lbl_800C5024:
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_800D1160
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C5108
lbl_800C5058:
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_800D10E8
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C5108
lbl_800C508C:
    bl fn_800D0EF4
    stw r3, 0x4c(r30)
    addi r31, r31, 0x4
    stw r3, 0x54(r30)
    b lbl_800C5108
lbl_800C50A0:
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_800D0E24
    b lbl_800C5108
lbl_800C50CC:
    bl fn_800D0E68
    stw r3, 0x4c(r30)
    addi r31, r31, 0x4
    stw r3, 0x54(r30)
    b lbl_800C5108
lbl_800C50E0:
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_800D0DC0
lbl_800C5108:
    lwz r0, 0x24(r1)
    mr r3, r31
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

#else
/* RKO (02/10/26 21:38) — T5.50: C del port de lo que alcanzan los scripts: grupo 0x26 (subopcodes 0xD3, 0xE2 y 0xE8; el
 * resto sigue en SEQ_CASE_UNIMPL), su vecina fn_800BE968 y el grupo 0x43 entero. Escrito desde el asm de G4NJDA. */
#include "game/slib.h"
#include "guest/ppcfp.h"

#define U16AT(p, o) (((gu16*)((u8*)(p) + (o)))->v)
#define U32AT(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define S32AT(p, o) (((gs32*)((u8*)(p) + (o)))->v)
#define RES(v) do { s32 v_ = (s32)(v); r->r[0x13] = v_; r->r[0x15] = v_; } while (0)

extern gf32 lbl_802798F4;   /* 100.0f */

void reset_recording(void* rec);
void init_recording(void* rec, s32 size, s32 mode, s32 alloc);   /* gfx2d2.c (T5.50) */

/* RKO (02/10/26 22:08) — T5.50: 0x800BE8FC (para 0x26/0xE1): punteros +0x30-+0x5C del bloque global g a tablas de
 * lbl_8020F5A8 (el asm no lee seq) */
extern u8 lbl_8020F5A8[];

void fn_800BE8FC(_SEQ_T* seq, u8* g) {
    u32 t = GADDR(lbl_8020F5A8);

    (void)seq;
    U32AT(g, 0x30) = t + 0x1F8;
    U32AT(g, 0x34) = t + 0x118;
    U32AT(g, 0x38) = t + 0x128;
    U32AT(g, 0x3C) = t + 0x168;
    U32AT(g, 0x40) = t + 0x178;
    U32AT(g, 0x44) = t + 0x188;
    U32AT(g, 0x48) = t + 0x198;
    U32AT(g, 0x4C) = t + 0x1A8;
    U32AT(g, 0x50) = t + 0x1B8;
    U32AT(g, 0x54) = t + 0x1C8;
    U32AT(g, 0x58) = t + 0x1D8;
    U32AT(g, 0x5C) = t + 0x1E8;
}

/* 0x800BE968: inicializa el bloque de la zona global g del script (cabecera 0x1020, personaje dueño en +0xC, resto a 0) */
void fn_800BE968(_SEQ_T* seq, u8* g) {
    u32 chr = (u32)DP(SREG_T, seq->reg)->r[0x0E];
    u32 o;

    U32AT(g, 0x0) = 0x1020;
    U32AT(g, 0x4) = 0;
    U32AT(g, 0x60) = 0;
    U16AT(g, 0x8) = 0;
    g[0xA] = 0;
    U32AT(g, 0xC) = chr;
    for (o = 0x18; o <= 0x2A; o += 2) U16AT(g, o) = 0;
    for (o = 0x30; o <= 0x5C; o += 4) U32AT(g, o) = 0;
}

/* RKO (02/10/26 21:42) — T5.50: subopcodes 0x80-0xBF del grupo 0x26 (0x800C23FC-0x800C2C6C): consultas del estado de
 * un personaje → r15, sin operandos. 0x80-0x9F miran al personaje del script y 0xA0-0xBF a su rival (chr+0x40) con la
 * misma tabla, salvo 0x98/0xB8 (alturas, con fabs) y 0x9D/0xBD (0xBD añade un caso con el estado 0x1E). */
#define F32AT(p, o) (((gf32*)((u8*)(p) + (o)))->v)

s32 fn_8003F54C(void* c);   /* el asm le pasa también 0, que no lee */
f64 fn_8007A6F4(f64 x);     /* fabs */

static s32 g26_state(u8* c, u32 q) {
    u32 f;

    switch (q) {
    case 0x00: return U32AT(c, 0x128) & 0x8000;
    case 0x01: return U32AT(c, 0x128) & 0x10000000;
    case 0x02: return U32AT(c, 0x128) & 0x800;
    case 0x03: return (U32AT(c, 0x128) & 0x800) == 0;
    case 0x04: return U32AT(c, 0x128) & 0x80000000;
    case 0x05: return (U32AT(c, 0x128) & 0x80000000) && S32AT(c, 0x2B0) != 0;
    case 0x06: return (U32AT(c, 0x128) & 0x80000000) && S32AT(c, 0x2B0) == 0 && S32AT(c, 0x2AC) != 0;
    case 0x07: return (U32AT(c, 0x128) & 0x80000000) && S32AT(c, 0x2B4) > 0;
    case 0x08: return S32AT(c, 0x24);
    case 0x09: return (U32AT(c, 0x128) & 0x80000000) && (U32AT(c, 0x148) & 0x01000000);
    case 0x0A: return (U32AT(c, 0x128) & 0x80000000) && (U32AT(c, 0x148) & 0x02000000);
    case 0x0B: return U32AT(c, 0x128) & 0x1;
    case 0x0C: return U32AT(c, 0x128) & 0x10;
    case 0x0D: return U32AT(c, 0x128) & 0x20;
    case 0x0E: return !(U32AT(c, 0x128) & 0x80000000) || S32AT(c, 0x2B4) > 0;
    case 0x0F: return fn_8003F54C(c);
    case 0x10:
        return (U32AT(c, 0x128) & 0x80000000) && S32AT(c, 0x2B0) > 0 && !(U32AT(c, 0x12C) & 0x40080) &&
               (U32AT(c, 0x138) & 0x40000000) && (U32AT(c, 0x138) & 0x2000);
    case 0x11: return U32AT(c, 0x128) & 0x30000;
    case 0x12: return U32AT(c, 0x12C) & 0x400000;
    case 0x13: return U32AT(c, 0x12C) & 0x100000;
    case 0x14: return U32AT(c, 0x12C) & 0x40000;
    case 0x15: return (U32AT(c, 0x128) & 0x80000000) && (U32AT(c, 0x148) & 0x4000);
    case 0x16: return U32AT(c, 0x12C) & 0x100;
    case 0x17: return U32AT(c, 0x12C) & 0x400;
    case 0x19: f = U32AT(c, 0x128); return (f & 0x80000000) && (f & 0x80000);
    case 0x1A: return (U32AT(c, 0x128) & 0x80000000) && (U32AT(c, 0x138) & 0x1);
    case 0x1B: return U32AT(c, 0x0) & 0x4000;
    case 0x1C: return U32AT(c, 0x12C) & 0x4000;
    case 0x1D: return (U32AT(c, 0x128) & 0x90000000) == 0x90000000 && (U32AT(c, 0x130) & 0x4000);
    case 0x1E: return (U32AT(c, 0x128) & 0x80000000) && (U32AT(c, 0x138) & 0x2);
    default:   return U32AT(c, 0x14C) & 0x400; /* 0x1F */
    }
}

/* RKO (02/10/26 21:57) — T5.50: subopcodes 0xC0-0xCD del grupo 0x26 (0x800C2C6C-0x800C338C): comparaciones del
 * personaje con un umbral → r15 = 1, -1 o 0, el bloque global (bits 0x8/0x10) y la medida de animación de 0xC9. */
extern gf64 lbl_802798E8;   /* 0.1 */
extern gf32 lbl_802798F0;   /* 0.0001f */
extern gf32 lbl_802798A0;   /* 182.04445f = 0x10000 / 360 */
extern gf32 lbl_80277234;
extern gs32 lbl_80277244;
extern gs32 lbl_80277248;

f32 get_distance_between_players(void* a, void* b);
s32 fn_800B7D1C(f32 t);

#define G26_CHR() DP(u8, DP(SREG_T, seq->reg)->r[0x0E])

/* umbral de un operando float del script: 0.1 · x (fmul en doble y frsp) */
static f32 g26_tenth(seqw* a) { return PPC_FRSP(lbl_802798E8.v * (f64)((gf32*)a)->v); }

/* 1 si a − b > 0.0001, -1 si b − a > 0.0001, 0 si no (ble salta si no es «mayor»: con un NaN, 0) */
static s32 g26_cmp_eps(f32 a, f32 b) {
    if ((f32)(a - b) > lbl_802798F0.v) return 1;
    if ((f32)(b - a) > lbl_802798F0.v) return -1;
    return 0;
}

/* -1 si |v| < (s32)(182.04445 · u), 1 si es mayor, 0 si es igual (u en grados; v en unidades de 0x10000) */
static s32 g26_cmp_abs(s32 v, u32 u) {
    u32 m = (u32)(v >> 31);
    s32 a = (s32)(((u32)v ^ m) - m);
    s32 t = PPC_FCTIWZ(PPC_FMULS(lbl_802798A0.v, (f32)u));

    if (a < t) return -1;
    return a > t ? 1 : 0;
}

/* RKO (02/10/26 22:08) — T5.50: subopcodes 0xCE-0xE7 del grupo 0x26 (0x800C338C-0x800C398C). 0xD0-0xD5 miran al
 * personaje y 0xD8-0xDD al rival con la misma tabla (g26_stat); u = (u16)op. 0xE0 (fn_800BC8A8): T5.54. */
extern gf32 lbl_80279918;   /* 15360.0f */
u32 handle_playback(void* rec);

/* porcentaje (0-100) de un valor de 0..15360 (chakra, +0x28C): (s32)(100·v / 15360) */
static s32 g26_pct(s32 v) { return PPC_FCTIWZ((f32)(PPC_FMULS(lbl_802798F4.v, (f32)v) / lbl_80279918.v)); }

/* ¿personaje en combate (bit de signo de +0x128) con la acción +0x20 de su reproductor igual a u? */
static s32 g26_action_is(u8* c, u32 u) {
    return (U32AT(c, 0x128) & 0x80000000) && S32AT(DP(u8, U32AT(c, 0x114)), 0x20) == (s32)u;
}

static s32 g26_stat(u8* c, u32 q, u32 u) {
    switch (q) {
    case 0: /* +0x164 + +0x166 (s16) − u */
        return (s32)((u32)((s16)U16AT(c, 0x164) + (s16)U16AT(c, 0x166)) - u);
    case 1: /* porcentaje de chakra − u */
        return (s32)((u32)g26_pct(S32AT(c, 0x28C)) - u);
    case 2:
        return g26_action_is(c, u);
    case 3: { /* 100 − 100·+0x260 / +0x27C (0 si +0x260 es −1) − u */
        s32 v = S32AT(c, 0x260);
        s32 x = 0;

        if (v != -1) {
            f32 n = PPC_FMULS(lbl_802798F4.v, (f32)v);
            f32 d = n / (f32)S32AT(c, 0x27C);

            x = (s32)(0x64u - (u32)PPC_FCTIWZ(d));
        }
        return (s32)((u32)x - u);
    }
    case 4: /* chakra (+0x28C) − u */
        return (s32)(U32AT(c, 0x28C) - u);
    default: { /* 5: lo mismo que 2 con el personaje de [[+0x974]+8] (0 si no hay) */
        u32 p = U32AT(DP(u8, U32AT(c, 0x974)), 0x8);

        if (p == 0) return 0;
        return g26_action_is(DP(u8, U32AT(DP(u8, p), 0x0)), u);
    }
    }
}

/* RKO (02/10/26 22:23) — T5.50: constantes de 0x26/0x27 (distancia en el eje +0x1C4) */
extern gf64 lbl_802798E0;   /* 40.0 */
extern gf64 lbl_80279910;   /* 35.0 */

/* RKO (02/10/26 22:21) — T5.50: callees de 0x26/0xE9-0xEC (grabación de entradas, gfx2d2.c; aún stubs del port) */
void logical_and_flags(void* rec, u32 mask);
s32 finish_recording(void* rec);
s32 handle_record(void* rec, u16 input);
s32 get_recording_percent(void* rec, u32 x);
u32 fn_80086E8C(void* a, void* b, u32 x);

/* RKO (02/10/26 22:17) — T5.50: subopcodes 0x40-0x49 (el personaje) y 0x50-0x59 (el rival) del grupo 0x26
 * (0x800C21AC-0x800C23FC): esperas; el hilo cede (pc 0) mientras se cumpla la condición y si no sigue (pc + 1).
 * S = bit de signo de +0x128 (en combate). */
static int g26_wait(u8* c, u32 q) {
    switch (q) {
    case 0: return (U32AT(c, 0x128) & 0x80000000) && (S32AT(c, 0x2B0) != 0 || S32AT(c, 0x2AC) == 0);
    case 1: return (U32AT(c, 0x128) & 0x80000000) && S32AT(c, 0x2B4) <= 0;
    case 2: return (U32AT(c, 0x128) & 0x80000000) != 0;
    case 3: return (U32AT(c, 0x128) & 0x80000000) && (U32AT(c, 0x148) & 0x01000000);
    case 4: return (U32AT(c, 0x128) & 0x80000000) && !(U32AT(c, 0x148) & 0x4000);
    case 6: return (U32AT(c, 0x128) & 0x800) && !(U32AT(c, 0x12C) & 0x100);
    case 7: return (U32AT(c, 0x128) & 0x8000) != 0;
    case 8: return !(U32AT(c, 0x128) & 0x80000000);
    default: return !(U32AT(c, 0x12C) & 0x4000); /* 9 */
    }
}

/* RKO (03/10/26 14:47) — T5.51: callees y datos de 0x26/0xF0-0xFA y del grupo 0x5B */
extern gf32 lbl_802798B0;   /* 0.0f */
extern gf32 lbl_802798B4;   /* -1000.0f */
extern gf32 lbl_802798B8;   /* 22.5f */
extern gf32 lbl_80279894;   /* 360.0f */
extern gf32 lbl_80279898;   /* 180.0f */
extern gf32 lbl_8027989C;   /* 0.005493164f = 360 / 0x10000 */
extern gf32 lbl_802798F8;   /* 1.5f */
extern gf64 lbl_80279920;   /* 10.0 */
extern gf32 lbl_80277230;   /* distancia al compañero en el plano XZ (fn_800C4474) */
extern gf32 lbl_80277238;   /* 0x26/0x1B */
extern gs32 lbl_8027723C;   /* ángulos de fn_800C4474 (unidades de 0x10000) */
extern gs32 lbl_80277240;
extern gs32 lbl_8027724C;
extern gs32 lbl_80277250;
extern u8 lbl_802431D0[];   /* 0xD8 B: cuenta, s16 en +4, posiciones de 12 B en +0x24 */

u32 fn_800B0310(_SEQ_T* seq, s32 off);                       /* seq10.c: script + off */
void fn_800BC304(_SEQ_T* seq, SREG_T* r, s32 k);            /* r3 sin uso */
void fn_800BC8A8(_SEQ_T* seq, SREG_T* r);                   /* 0x26/0xE0 (T5.54) */
f32 fn_8010CA24(u8* c, s32 k, void* out);                   /* como en code_8004cfac.c */
void fn_8010CD0C(f32 x);                                    /* el asm deja en r3 lo que haya; no lo lee */
f32 return_FLOAT_802773d4(void);
s32 fn_800BBA48(f32 x);
void fn_8007A788(gf32* d, gf32* a, gf32* b);                 /* vecutil.c */
s32 fn_80042254(gf32* v);                                    /* chr_phys.c */
f32 call_PSVECDistance(void* a, void* b);
s32 fn_8010C5EC(void* c, void* a, gf32* dist, gf32* ang, s32 n);
f32 PSVECDistance(const void* a, const void* b);
void* fn_8001D71C(s32 i);
s32 MATH_atan2(f32 y, f32 x);                                /* math.c (para --stub en ppcdiff) */
/* RKO (09/10/26 20:06) — T5.57: para 0x26/19 */
extern gu32 lbl_802261C8[4];                                 /* cabezas de las 4 listas de equipo (centinela → +0xC) */
extern gf32 lbl_80279908;                                    /* -1.0f */
int fn_8002B6D8(void);                                       /* chr_obj.c: personajes vivos */
s32 fn_80052EA4(void* c, u32 foe);                           /* chr_util.c: índice de foe entre los rivales activos */
f32 fn_80041B18(void* cp, void* op, s32 x);                  /* chr_phys.c */

/* RKO (03/10/26 18:56) — T5.52: 0x800BBA48 (para 0x26/0xF3), desde el asm: 1 si el ángulo d = return_FLOAT_802773d4() −
 * return_FLOAT_802773d0() (grados, plegado a [-180, 180): +360 si d < -180, −360 si d ≥ 180) está en [−lim, lim], con
 * lim = fmuls(360/0x10000, (f32)fctiwz(fmuls(0x10000/360, a))); con NaN, 0 (fcmpo + cror). */
extern gf32 lbl_80279890;   /* -180.0f */
f32 return_FLOAT_802773d0(void);

s32 fn_800BBA48(f32 a) {
    f32 b = return_FLOAT_802773d4();
    f32 d = b - return_FLOAT_802773d0();
    f32 lim;

    if (d < lbl_80279890.v) d = d + lbl_80279894.v;
    else if (d >= lbl_80279898.v) d = d - lbl_80279894.v;
    lim = PPC_FMULS(lbl_8027989C.v, (f32)PPC_FCTIWZ(PPC_FMULS(lbl_802798A0.v, a)));
    return d <= lim && d >= -lim;
}

/* RKO (03/10/26 15:33) — T5.51: pila de llamadas del script (0x26/0x08) */
void fn_800B02F8(SREG_T* r, s32 x);       /* seq10.c: apila x */

/* 0x800C42F4: desapila una palabra de la pila del hilo (ST_SP) y la devuelve */
u32 fn_800C42F4(SREG_T* r) {
    u32 sp = (u32)r->r[ST_SP];
    u32 v = SEQ_W(DP(seqw, sp));

    r->r[ST_SP] = (s32)(sp + 4);
    return v;
}

/* RKO (03/10/26 15:28) — T5.51: 0x31-0x37 */
s32 fn_8002C7D0(void* g);                 /* chr_obj.c: generador del bloque global (+0x10), 15 bits */
s32 fn_8002C794(void* g, s32 lo, s32 hi); /* chr_obj.c: valor en [lo, hi) */
extern u8 lbl_802261D8[];                 /* GameCfg (game.h) */

/* 0x800C430C: nivel de la CPU (chr+0x980 >> 4), 15 si GameCfg+0x14 es 1 */
s32 fn_800C430C(u8* c) {
    if (S32AT(lbl_802261D8, 0x14) == 1) return 0xF;
    return S32AT(c, 0x980) >> 4;
}

/* RKO (03/10/26 18:58) — T5.52: 0x800BE578 (para 0x26/0x21), desde el asm: probabilidad (0-255) de la acción k (un bit de
 * 0x1-0x100, j = su posición) para la CPU c. Si el bit k está en +0x24 (u16) del bloque global g: 0xFF con 0x2000 en g+0,
 * si no 0. Si no, el byte [g+0x3C+4j] + nivel (15 si GameCfg+0x14 es 1; si no, c+0x980 >> 4). Con otro k, la hoja
 * devuelve r3 intacto (la dirección de g). */
s32 fn_800BE578(u8* g, s32 k, u8* c) {
    s32 j, lvl;

    switch (k) {
    case 0x1: j = 0; break;
    case 0x2: j = 1; break;
    case 0x4: j = 2; break;
    case 0x8: j = 3; break;
    case 0x10: j = 4; break;
    case 0x20: j = 5; break;
    case 0x40: j = 6; break;
    case 0x80: j = 7; break;
    case 0x100: j = 8; break;
    default: return (s32)GA_RAW(g);
    }
    if (U16AT(g, 0x24) & k) return (U32AT(g, 0x0) & 0x2000) ? 0xFF : 0;
    lvl = S32AT(lbl_802261D8, 0x14) == 1 ? 0xF : S32AT(c, 0x980) >> 4;
    return *DP(u8, U32AT(g, 0x3C + 4 * j) + (u32)lvl);
}

/* RKO (03/10/26 19:09) — T5.52: 0x800BE530 y 0x800BC304 (para 0x26/0xF0), desde el asm. fn_800BE530: entradas de
 * contraataque del personaje c (con 0x400000 en +0x140: 0x200 más los bits 1-8 de +0x140). */
s32 fn_800BE530(u8* c) {
    u32 f = U32AT(c, 0x140);
    s32 v;

    if (!(f & 0x400000)) return 0;
    v = 0x200;
    if (f & 1) v |= 1;
    if (f & 2) v |= 2;
    if (f & 4) v |= 4;
    if (f & 8) v |= 8;
    return v;
}

void training_mode_logic(_SEQ_T* seq);   /* 0x800BBB28 (T5.54, más abajo): solo lee r3; el asm le pasa también r y k */
extern SlibPause lbl_80222FB0;

/* fn_800BC304: entradas de la CPU del modo entrenamiento para este frame en +0x14 del bloque global g (salvo en pausa).
 * k ≠ 0 parte de las de g+0x14. Con el personaje libre (+0x128 sin los dos bits altos): agarre del rival (0x1A00 en su
 * +0x3BE → fn_80086E8C), bloqueo/ataque según los bits de g+4 (0x40, 0x4, nivel en 0x3800) y la guardia contra el rival;
 * después training_mode_logic, los bits 0x30000000 de +0x140 según g+4 (0x10/0x20) y los ajustes 0x400/0x80 de g+4 (bits
 * 0 y 1). g+0x1A cuenta las llamadas. */
void fn_800BC304(_SEQ_T* seq, SREG_T* r, s32 k) {
    u8* chr = DP(u8, DP(SREG_T, seq->reg)->r[0x0E]);
    u8* g = DP(u8, seq->glob);
    u8* foe = DP(u8, U32AT(chr, 0x40));
    u32 in;
    u32 gw;

    (void)r;
    if (lbl_80222FB0.value != 0) return;
    in = k != 0 ? U32AT(g, 0x14) : 0;
    if (!(U32AT(chr, 0x128) & 0xC0000000)) {
        if ((U16AT(foe, 0x3BE) & 0x1A00) == 0x1A00)
            in |= fn_80086E8C(foe, chr, U32AT(DP(u8, U32AT(foe, 0x44)), 0x14)) & 3;
        if (S32AT(chr, 0x10) != 0x15 && (U32AT(chr, 0x128) & 0x8000)) {
            u32 f = U32AT(chr, 0x128);

            if (!(f & 0x08000000) && (f & 0x30000) && (U32AT(g, 0x4) & 0x40)) {
                if ((s16)U16AT(g, 0x1A) & 1) in = 0x20;
                U32AT(g, 0x4) = U32AT(g, 0x4) | 0x20000000;
                goto store;
            }
            gw = U32AT(g, 0x4);
            if ((gw & 4) && S32AT(chr, 0x2F4) > 0) {
                in = (U32AT(g, 0x0) & 0x4000) ? 0x82 : 0x88;
                U32AT(g, 0x0) = U32AT(g, 0x0) ^ 0x4000;
                U32AT(g, 0x4) = U32AT(g, 0x4) | 0x20000000;
                goto store;
            }
            if (gw & 0x3800) {
                s32 lvl = (s32)((gw >> 11) & 7);
                int ok;

                if (!(U32AT(foe, 0x128) & 0x20000000) && S32AT(chr, 0x2F8) == 0x800) {
                    g[0xB] = (u8)(g[0xB] + 1);
                    if (lvl == 5) ok = (fn_8002C7D0(g) & 0xFF) < 0x40;
                    else ok = lvl <= (s32)g[0xB];
                    if (ok) {
                        g[0xB] = 0;
                        in = (u32)fn_800BE530(chr);
                        U32AT(g, 0x4) = U32AT(g, 0x4) | 0x20000000;
                        goto store;
                    }
                }
                if (U32AT(chr, 0x128) & 0x100000) {
                    if (U32AT(chr, 0x148) & 0x10) {
                        if (!(U32AT(g, 0x4) & 0x40000000)) {
                            g[0xB] = (u8)(g[0xB] + 1);
                            U32AT(g, 0x4) = U32AT(g, 0x4) | 0x40000000;
                            if (lvl == 5) ok = (fn_8002C7D0(g) & 0xFF) < 0x80;
                            else ok = lvl <= (s32)g[0xB];
                            if (ok) {
                                g[0xB] = 0;
                                in = 0x30;
                                U32AT(g, 0x4) = U32AT(g, 0x4) | 0x20000000;
                                goto store;
                            }
                        }
                    } else if (U32AT(g, 0x4) & 0x40000000) {
                        U32AT(g, 0x4) = U32AT(g, 0x4) & ~0x40000000u;
                    }
                }
            } else if (g[0xB] != 0) {
                g[0xB] = 0;
            }
        }
        /* guardia: el rival en combate atacando (0x20000 en +0x138), con +0x2B0 ≤ 2·+0x238 y +0x2B4 ≤ 0 */
        if ((U32AT(foe, 0x128) & 0x80000000) && (U32AT(foe, 0x138) & 0x20000) &&
            S32AT(foe, 0x2B0) <= (s32)((u32)S32AT(foe, 0x238) << 1) && S32AT(foe, 0x2B4) <= 0)
            in |= (U32AT(chr, 0x124) & 1) ? 0x80 : 0x82;
    }
    training_mode_logic(seq);
    gw = U32AT(g, 0x4);
    if (gw & 0x10) {
        if (!(U32AT(chr, 0x128) & 0x8000)) {
            if (gw & 0x20) {
                if (!(U32AT(chr, 0x140) & 0x20000000)) U32AT(chr, 0x140) = U32AT(chr, 0x140) | 0x20000000;
            } else {
                if (U32AT(chr, 0x140) & 0x20000000) U32AT(chr, 0x140) = U32AT(chr, 0x140) & ~0x20000000u;
                if (!(U32AT(chr, 0x140) & 0x10000000)) U32AT(chr, 0x140) = U32AT(chr, 0x140) | 0x10000000;
            }
        } else {
            U32AT(chr, 0x140) = U32AT(chr, 0x140) & ~0x30000000u;
        }
    } else if (U32AT(chr, 0x140) & 0x30000000) {
        U32AT(chr, 0x140) = U32AT(chr, 0x140) & ~0x30000000u;
    }
    gw = U32AT(g, 0x4);
    in |= 0x400;
    if (gw & 1) in &= ~0x480u;
    else if ((gw & 2) && !(in & 0x200)) in &= ~0x80u;
store:
    U32AT(g, 0x14) = in;
    U16AT(g, 0x1A) = (u16)((s16)U16AT(g, 0x1A) + 1);
}

/* RKO (08/10/26 14:34) — T5.54: training_mode_logic (0x800BBB28), desde el asm: ayudas del modo entrenamiento (GameCfg+0x14
 * = 6 o 7) según los bits de g+4 (g = bloque global del script). Callees del port: heal_chr y fn_8003E3A8 (battle.c),
 * chakra_meter_add, fn_8010D864. */
void heal_chr(void* c, s32 k);
void fn_8003E3A8(void* c, s32 k);
void chakra_meter_add(void* c, s32 x);
s32 fn_8010D864(void* c);

/* ¿puede cargar chakra c? Sin 0x10008000 en +0x128 ni 0x2 en +0x138, sin 0x80002 en +0x130 (en equipo, solo si +0x0 no
 * tiene 0x20000000) y con fn_8010D864(c) == 0; con 0x800000 en +0x0, tampoco si su compañero ([[c+0x974]+8]+0) tiene
 * (0x2 en +0x150 y 0x8000 en +0x128), 0x2 en +0x138 o fn_8010D864. El asm llama antes a fn_8010D864 del compañero. */
static int tml_can_charge(u8* c, int team) {
    int okm = 1, ok = 1;
    u32 p;

    if (U32AT(c, 0x0) & 0x800000) {
        p = U32AT(DP(u8, U32AT(c, 0x974)), 0x8);
        if (p != 0) {
            u8* m = DP(u8, U32AT(DP(u8, p), 0x0));

            if ((U32AT(m, 0x150) & 2) && (U32AT(m, 0x128) & 0x8000)) okm = 0;
            if (U32AT(m, 0x138) & 2) okm = 0;
            if (fn_8010D864(m) != 0) okm = 0;
        }
    }
    if (U32AT(c, 0x128) & 0x10008000) ok = 0;
    if (U32AT(c, 0x138) & 2) ok = 0;
    if ((!team || !(U32AT(c, 0x0) & 0x20000000)) && (U32AT(c, 0x130) & 0x80002)) ok = 0;
    if (fn_8010D864(c) != 0) ok = 0;
    return ok && okm;
}

/* recarga de chakra de c (bit de g+4: 0x20000 el lado del personaje, 0x40000 el del rival): por debajo de 0x3C00 en
 * +0x28C pone el bit si puede cargar; lleno, lo quita. Con el bit, chakra_meter_add(c, 0x1E0), y al llenarse lo quita */
static void tml_charge(u8* g, u8* c, u32 bit, int team) {
    if (S32AT(c, 0x28C) < 0x3C00) {
        if (tml_can_charge(c, team)) U32AT(g, 0x4) = U32AT(g, 0x4) | bit;
    } else {
        U32AT(g, 0x4) = U32AT(g, 0x4) & ~bit;
    }
    if (U32AT(g, 0x4) & bit) {
        chakra_meter_add(c, 0x1E0);
        if (S32AT(c, 0x28C) >= 0x3C00) U32AT(g, 0x4) = U32AT(g, 0x4) & ~bit;
    }
}

/* los tres jugadores de un equipo (PlayerCfg en c+0x34, personajes en +0xBC/+0xC0/+0xC4) que siguen con +0x24 a 0 */
static void tml_charge_team(u8* g, u8* c, u32 bit) {
    u32 p = U32AT(c, 0x34);
    int i;

    if (p == 0) return;
    for (i = 0; i < 3; i++) {
        u32 q = U32AT(DP(u8, p), 0xBC + 4 * i);

        if (q != 0 && S32AT(DP(u8, q), 0x24) == 0) tml_charge(g, DP(u8, q), bit, 1);
    }
}

/* curación de un equipo: con 0x20000000 en +0x0, fn_8003E3A8(c, 2); si no, heal_chr(c, 2) salvo con 0x8000 en +0x128 o
 * (con 0x80000 en g+4) si any = 0 o +0x10 es 0x13 */
static void tml_heal_team(u8* g, u8* c, int any) {
    u32 p = U32AT(c, 0x34);
    int i;

    if (p == 0) return;
    for (i = 0; i < 3; i++) {
        u32 q = U32AT(DP(u8, p), 0xBC + 4 * i);
        u8* d;

        if (q == 0) continue;
        d = DP(u8, q);
        if (U32AT(d, 0x0) & 0x20000000)
            fn_8003E3A8(d, 2);
        else if (!(U32AT(d, 0x128) & 0x8000) && (!(U32AT(g, 0x4) & 0x80000) || (any && S32AT(d, 0x10) != 0x13)))
            heal_chr(d, 2);
    }
}

/* Con el personaje del script libre (sin 0x20000000 en +0x0) y fuera de pausa:
 *   g+4 & 0x8: curar al personaje y al rival (heal_chr; en equipos, los tres de cada uno); con 0x80000 en g+4, solo
 *              al personaje y si su +0x10 no es 0x13 (el rival, no);
 *   g+4 & 0x80000: +0x260 sube hasta el 60 % de +0x27C (el personaje solo con +0x10 = 0x13);
 *   g+4 & 0xC000: 0x4000 recarga 0x1E0 de chakra al rival, 0x8000 al personaje (con +0x24 a 0) y las dos, la recarga
 *              hasta lleno de los dos lados (bits 0x20000/0x40000 de g+4; en equipos, los tres jugadores). */
void training_mode_logic(_SEQ_T* seq) {
    u8* chr = DP(u8, DP(SREG_T, seq->reg)->r[0x0E]);
    u32 foe_a = U32AT(chr, 0x40);
    u32 mode = U32AT(lbl_802261D8, 0x14);
    u8* g;
    u8* foe;
    u32 w;
    s32 v;

    if (mode != 6 && mode != 7) return;
    if (U32AT(chr, 0x0) & 0x20000000) return;
    if (lbl_80222FB0.value != 0) return;
    g = DP(u8, seq->glob);
    foe = DP(u8, foe_a);
    w = U32AT(g, 0x4);
    if (w & 0x8) {
        if (!(U32AT(lbl_802261D8, 0x8) & 0x40000000)) {
            if (!(U32AT(chr, 0x128) & 0x8000) && (!(w & 0x80000) || S32AT(chr, 0x10) != 0x13)) heal_chr(chr, 2);
            if (!(U32AT(foe, 0x128) & 0x8000) && !(U32AT(g, 0x4) & 0x80000)) heal_chr(foe, 2);
        } else {
            tml_heal_team(g, chr, 1);
            tml_heal_team(g, foe, 0);
        }
    }
    if (U32AT(g, 0x4) & 0x80000) { /* (s32)(+0x27C · 60) / 100 */
        v = (s32)((u32)S32AT(chr, 0x27C) * 60u) / 100;
        if (S32AT(chr, 0x10) == 0x13 && v > S32AT(chr, 0x260)) S32AT(chr, 0x260) = v;
        v = (s32)((u32)S32AT(foe, 0x27C) * 60u) / 100;
        if (v > S32AT(foe, 0x260)) S32AT(foe, 0x260) = v;
    }
    w = U32AT(g, 0x4);
    switch (w & 0xC000) {
    case 0x4000:
        if (S32AT(foe, 0x24) == 0) chakra_meter_add(foe, 0x1E0);
        break;
    case 0x8000:
        if (S32AT(chr, 0x24) == 0) chakra_meter_add(chr, 0x1E0);
        break;
    case 0xC000:
        if (!(U32AT(lbl_802261D8, 0x8) & 0x40000000)) {
            if (S32AT(chr, 0x24) == 0) tml_charge(g, chr, 0x20000, 0);
            if (S32AT(foe, 0x24) == 0) tml_charge(g, foe, 0x40000, 0);
        } else {
            tml_charge_team(g, chr, 0x20000);
            tml_charge_team(g, foe, 0x40000);
        }
        break;
    }
}

/* RKO (08/10/26 13:41) — T5.54: 0x800C4334 (desde fn_800BC8A8 cada frame), desde el asm: con compañero del personaje c
 * ([[c+0x974]+8]+0), su ángulo (fn_80042254 de c − compañero, menos c+0x1B0, en 16 bits con signo) en lbl_80277248, la
 * distancia en c+0x97C y la del compañero al rival (+0x40) en lbl_80277238; con compañero del rival ([[rival+0x974]+8]+0),
 * su ángulo en lbl_80277244 y la distancia a c en lbl_80277234. Antes llama a fn_8001D71C(0) y no usa el resultado. */
static void g5b_diff(gf32* d, u8* a, u8* b);

void fn_800C4334(u8* c) {
    u32 foe = U32AT(c, 0x40);
    u32 p;
    u8* m;
    gf32 d[3];
    s32 a;

    fn_8001D71C(0);
    p = U32AT(DP(u8, U32AT(c, 0x974)), 0x8);
    if (p != 0) {
        m = DP(u8, U32AT(DP(u8, p), 0x0));
        g5b_diff(d, c, m);
        a = fn_80042254(d);
        lbl_80277248.v = a; /* el asm lo guarda dos veces */
        lbl_80277248.v = (s16)((u32)a - U32AT(c, 0x1B0));
        F32AT(c, 0x97C) = PSVECDistance(c + 0x19C, m + 0x19C);
        lbl_80277238.v = PSVECDistance(m + 0x19C, DP(u8, U32AT(c, 0x40)) + 0x19C);
    }
    p = U32AT(DP(u8, U32AT(DP(u8, foe), 0x974)), 0x8);
    if (p != 0) {
        m = DP(u8, U32AT(DP(u8, p), 0x0));
        g5b_diff(d, c, m);
        a = fn_80042254(d);
        lbl_80277244.v = a;
        lbl_80277244.v = (s16)((u32)a - U32AT(c, 0x1B0));
        lbl_80277234.v = PSVECDistance(c + 0x19C, m + 0x19C);
    }
}

/* RKO (08/10/26 13:41) — T5.54: la CPU del modo entrenamiento (fn_800BC8A8, abajo) */
extern gf64 lbl_802798C0;   /* 17.0 */
extern gf64 lbl_802798C8;   /* 0.5 */
extern gf64 lbl_802798D0;   /* 20.0 */
extern gf32 lbl_802798D8;   /* 30.0f */
extern u8 lbl_80222EB0[];   /* mandos del juego (0x40 B cada uno; +0x28 = pulsados en este frame) */
extern u8 lbl_8020F5C8[];   /* +0x30: 22 pares (bits de rival+0x128 que tienen que estar, bits que no) → acciones 6-27 */

/* tirada: x = byte bajo de fn_8002C7D0(g) (se llama primero) frente a p = fn_800BE578(g, k, c): -1 si p < x, 1 si p > x */
static s32 g26_roll(u8* g, s32 k, u8* c) {
    s32 x = fn_8002C7D0(g) & 0xFF;
    s32 p = fn_800BE578(g, k, c);

    return p < x ? -1 : p > x ? 1 : 0;
}

/* contra (acción 0x1A) cuando el rival bloquea: siempre con 0x4000 en su +0x138; si no, si la tirada de 2 la supera.
 * 0 = el asm pasa a la fase 2 */
static int g26_counter(u8* g, u8* foe, u8* c) { return (U32AT(foe, 0x138) & 0x4000) || g26_roll(g, 2, c) > 0; }

/* columna de la acción por distancia: la primera de los tres umbrales de [g+0x34] que sea mayor que v (si no, 3) */
static s16 g26_col(u8* g, f32 v) {
    gf32* th = DP(gf32, U32AT(g, 0x34));

    if (th[0].v > v) return 0;
    if (th[1].v > v) return 1;
    if (th[2].v > v) return 2;
    return 3;
}

/* r2 del hilo (destino de la acción): +0x22 + 4·+0x20 (s16), o solo 4·+0x20; y los bits de «acción lanzada» de g+0 */
#define G26_PC(r, g) ((r)->r[0x2] = (s16)U16AT(g, 0x22) + (s16)U16AT(g, 0x20) * 4)
#define G26_PC0(r, g) ((r)->r[0x2] = (s16)U16AT(g, 0x20) * 4)
#define G26_RUN(g) (U32AT(g, 0x0) = U32AT(g, 0x0) & ~0x10Au, U32AT(g, 0x0) = U32AT(g, 0x0) | 0x10)

/* RKO (08/10/26 13:41) — T5.54: 0x800BC8A8 (0x26/0xE0, y 0x26/0xF0 con byte bajo ≥ 2; cada frame), desde el asm de G4NJDA:
 * la CPU del modo entrenamiento. Nada en pausa o con chr+0x868; si no, training_mode_logic, y con chr+0x130 & 0x80018000
 * solo reinicia (fase 0). Si no, máquina de estados en +0x8 del bloque global g (0-9) contra el rival (foe = chr+0x40) y
 * el compañero de este (mate = [[foe+0x974]+8]+0), que elige una acción del script en +0x20 (columna por distancia en
 * +0x22; r2 = +0x22 + 4·+0x20 al lanzarla) y deja las entradas del frame en +0x14 (en `in`):
 *   0: temporizador +0x1C al azar entre los márgenes del nivel en [g+0x38] (pares u16) y su mitad en +0x1E; → 1.
 *   1: elegir según los bits de chr+0x128 y del rival: las fases 3 o 2 (por tiradas) o una acción: 0x1E, 0x1C (→ 9),
 *      0x1A (rival con 0x2 en +0x138), 0x19 (proyectil cerca: fn_8010CA24 y fn_800BBA48), 1-6, las de la tabla
 *      lbl_8020F5C8+0x30 (6-27) o ninguna (-1). Las de la tabla, 0x19 y 0x11 se descartan (acción -1, fase 1) si +0x1C
 *      pasa de su mitad (+0x1E). Tras elegir: columna, temporizador (0x100 − nivel)·azar / 0x2000 (0 con el chakra del
 *      rival lleno y el botón 0x400 del mando 0) y → 4.
 *   2: sin acción: quita el bit 0 de g+0 o vuelve a 0.  3: guardia (entrada 0x80) mientras el rival ataca; acciones
 *      0x11, 0xE, 0x1B o 0x1D, o vuelve a 0.  4: espera +0x1C frames y lanza la acción (→ 5); con chr+0x128 & 0x8000:
 *      8 (0x800), 6 (0x30000) o 7 (+0x2F4 > 0).  5: en curso hasta que acabe el hilo 2 (ST_PC de reg[2] a 0) o pase algo.
 *   6-9: entradas sueltas (direcciones 1/2/4/8, 0x20, 0x82/0x88, 0x30) según chr+0x128 (0x30000, 0x800) y +0x2F4.
 * Al final: bit 0x80 de g+0 (nivel < 0xC0, o 0x5A frames sin él), 0x400 con el bit 0 de g+0, la máscara de g+4 (bit 0
 * quita 0x480, bit 1 quita 0x80), +0x14 = in y +0x1A + 1. La rama «sin rival en combate y con bit 0x8» del asm
 * (0x800BD2D0) no se alcanza. El asm reutiliza el registro de mate como temporal de las tiradas cuando ya no lo lee. */
void fn_800BC8A8(_SEQ_T* seq, SREG_T* r) {
    u8* g = DP(u8, seq->glob);
    u8* chr = DP(u8, DP(SREG_T, seq->reg)->r[0x0E]);
    u8* foe = DP(u8, U32AT(chr, 0x40));
    u32 mate = 0, node, f, fs = 0, w, e, t, u;
    gu32 out;
    f32 d, y;
    s32 in = 0, st, x, v, k;
    s16 t16;
    int near = 0, full = 0, go, i;

#define MATE DP(u8, mate)
    out.v = 0;
    node = U32AT(foe, 0x974);
    if (node != 0) {
        node = U32AT(DP(u8, node), 0x8);
        if (node != 0) mate = U32AT(DP(u8, node), 0x0);
    }
    if (lbl_80222FB0.value != 0) return;
    if (S32AT(chr, 0x868) != 0) return;
    training_mode_logic(seq); /* el asm le pasa (seq, r, 0) */
    if (U32AT(chr, 0x130) & 0x80018000) {
        U16AT(g, 0x1A) = 0;
        U32AT(g, 0x0) = U32AT(g, 0x0) & ~0x80u;
        if (U32AT(g, 0x0) & 0x8) U32AT(g, 0x0) = U32AT(g, 0x0) | 0x10;
        U16AT(g, 0x8) = 0;
        U32AT(g, 0x14) = 0;
        return;
    }
    if (U32AT(chr, 0x14C) & 0x08000000) U16AT(g, 0x20) = 0;
    d = fn_8010CA24(chr, 0, (void*)&out); /* distancia al proyectil más cercano (out = el proyectil) */
    if (d < lbl_802798B0.v) fn_8010CD0C(lbl_802798B4.v);
    if (out.v != 0) near = fn_800BBA48(lbl_802798B8.v) != 0;
    fn_800C4334(chr);
    st = (s16)U16AT(g, 0x8);
    if ((u32)st > 9) goto done;
    switch (st) {
    case 0: { /* 0x800BCA14: nivel de la CPU (15 si GameCfg+0x14 es 1); el asm lo calcula tres veces */
        s32 lvl = S32AT(lbl_802261D8, 0x14) == 1 ? 0xF : S32AT(chr, 0x980) >> 4;
        u32 tb;
        s32 lo, hi;

        x = fn_8002C7D0(g) & 0xFF;
        tb = U32AT(g, 0x38) + ((u32)lvl << 2);
        lo = U16AT(DP(u8, tb), 0x0);
        hi = U16AT(DP(u8, tb), 0x2);
        U16AT(g, 0x1C) = (u16)(lo + x * (hi - lo + 1) / 256);
        U32AT(g, 0x60) = U32AT(g, 0x60) & ~1u;
        U16AT(g, 0x1E) = (u16)((s16)U16AT(g, 0x1C) >> 1);
        U32AT(g, 0x0) = U32AT(g, 0x0) & 0xFFDFFEFDu;
        U32AT(g, 0x0) = U32AT(g, 0x0) | 1;
        U16AT(g, 0x20) = 0xFFFF;
        U16AT(g, 0x8) = 1;
    }
    /* fallthrough */
    case 1: /* 0x800BCAF8 */
        f = U32AT(chr, 0x128);
        if (U32AT(chr, 0x14C) & 0x08000000) {
            U16AT(g, 0x20) = 0x1E;
            G26_PC(r, g);
            goto pick;
        }
        if (f & 0xC0000000) goto done;
        if (f & 0x10000000) { /* rival a tiro (+0x2B0 entre 0 y 5·+0x238): contraataque */
            if ((U32AT(foe, 0x128) & 0x80000000) && !(U32AT(foe, 0x14C) & 0x01000000) && !(U32AT(foe, 0x138) & 4) &&
                S32AT(foe, 0x2B0) <= (s32)((u32)S32AT(foe, 0x238) * 5u) && S32AT(foe, 0x2B0) >= 0 &&
                g26_roll(g, 1, chr) >= 0) {
                if (S32AT(foe, 0x1C) != 0xE || mate == 0) goto st3;
                if ((U32AT(MATE, 0x128) & 0x80000000) && !(U32AT(MATE, 0x138) & 4) &&
                    S32AT(MATE, 0x2B0) <= (s32)((u32)S32AT(MATE, 0x238) * 5u) && S32AT(MATE, 0x2B0) >= 0 &&
                    g26_roll(g, 1, chr) >= 0)
                    goto st3;
            } else if ((U32AT(foe, 0x87C) & 2) && (g26_roll(g, 1, chr) >= 0 || S32AT(chr, 0x980) >= 0xA0)) {
                goto st3;
            }
        }
        if (f & 0x8000) { /* 0x800BCC48 */
            go = 0;
            g[0xA] = 0;
            U32AT(g, 0x0) = U32AT(g, 0x0) & ~0x40u;
            if (!(U32AT(foe, 0x128) & 0x20000000) && S32AT(chr, 0x2F8) > 0)
                go = !(U32AT(g, 0x0) & 0x80) || g26_roll(g, 0x80, chr) >= 0;
            else if (S32AT(foe, 0x1C) == 0xE && mate != 0 && !(U32AT(MATE, 0x128) & 0x20000000) && S32AT(chr, 0x2F8) > 0)
                go = !(U32AT(g, 0x0) & 0x80) || g26_roll(g, 0x80, chr) >= 0;
            if ((f & 0x100000) && (U32AT(chr, 0x148) & 0x10) && g26_roll(g, 0x80, chr) >= 0) {
                in = 0x30;
                goto done;
            }
            if (go && !(U32AT(g, 0x0) & 0x8000)) { /* contador de 3 bits en g+0 (0x10000): al llegar a 7 se pone a 0 */
                U32AT(g, 0x0) = U32AT(g, 0x0) | 0x80;
                U32AT(g, 0x0) = U32AT(g, 0x0) + 0x10000;
                w = U32AT(g, 0x0);
                if ((w & 0x70000) != 0x70000) {
                    in = fn_800BE530(chr);
                    goto done;
                }
                U32AT(g, 0x0) = w & ~0x70000u;
            }
            U32AT(g, 0x0) = U32AT(g, 0x0) | 0x8000;
            if ((U32AT(foe, 0x128) & 0x80000000) && (U32AT(foe, 0x138) & 2)) {
                if (!g26_counter(g, foe, chr)) goto st2;
                U16AT(g, 0x20) = 0x1A;
            } else {
                U16AT(g, 0x20) = 0;
            }
            goto pick;
        }
        if (U32AT(g, 0x0) & 0x8000) U32AT(g, 0x0) = U32AT(g, 0x0) & ~0x8000u; /* 0x800BCE28 */
        if ((f & 0x800) && (U32AT(chr, 0x12C) & 0x40000)) {
            if ((U32AT(foe, 0x128) & 0x80000000) && !(U32AT(foe, 0x14C) & 0x01000000) && S32AT(foe, 0x2B4) <= 0 &&
                g26_roll(g, 2, chr) >= 0 && !(U32AT(foe, 0x138) & 2))
                goto st3;
            in = (U32AT(chr, 0x124) & 1) ? 0x80 : 0x82;
            if ((U32AT(foe, 0x87C) & 2) &&
                ((U32AT(foe, 0x148) & 0x02000000) || !(U32AT(foe, 0x128) & 0x80000000) || S32AT(foe, 0x2B4) <= 0))
                goto done;
            y = F32AT(chr, 0x1C8); /* comparaciones en doble (lfd) */
            if (!((f64)y < lbl_802798C0.v) || !((f64)y > lbl_802798C8.v) ||
                !((f64)F32AT(chr, 0x1C4) < lbl_802798D0.v) || g26_roll(g, 0x100, chr) < 0)
                goto done;
            U16AT(g, 0x22) = 0;
            U16AT(g, 0x20) = 0x1C;
            G26_PC(r, g);
            G26_RUN(g);
            U16AT(g, 0x8) = 9;
            U16AT(g, 0x1C) = 0;
            goto st9;
        }
        if (U32AT(chr, 0x12C) & 0x02000000) g[0xA] = (u8)(g[0xA] + 1); /* 0x800BCF80 */
        if ((U32AT(lbl_80222EB0, 0x28) & 0x400) && S32AT(foe, 0x28C) == 0x3C00) { /* chakra del rival lleno */
            full = 1;
            if (!g26_counter(g, foe, chr)) goto st2;
            U16AT(g, 0x20) = 0x1A;
            goto pick;
        }
        f = U32AT(foe, 0x128);
        if (near) {
            if (S32AT(chr, 0x980) == 0xFF || g26_roll(g, 2, chr) > 0) {
                U16AT(g, 0x20) = 0x19;
                goto pick;
            }
            if (d <= lbl_802798D8.v && S32AT(foe, 0x1C) != 0x19 && S32AT(foe, 0x1C) != 0x21) goto st2;
        }
        { /* 0x800BD068: |chr+0x1BC| (ángulo) y el temporizador */
            s32 a = S32AT(chr, 0x1BC);
            u32 m = (u32)(a >> 31);

            v = (s32)(((u32)a ^ m) - m);
        }
        if (v > 0x6000) {
            U16AT(g, 0x20) = 1;
            goto pick;
        }
        if (v > 0x2000) {
            U16AT(g, 0x20) = 2;
            goto pick;
        }
        t16 = (s16)U16AT(g, 0x1C);
        if (t16 != 0) {
            t16 = (s16)(t16 - 1);
            U16AT(g, 0x1C) = (u16)t16;
        }
        if (t16 <= 0) {
            U16AT(g, 0x20) = 3;
            goto pick;
        }
        fs = f & 0x80000000; /* 0x800BD0C8: el rival en combate */
        if (fs && (U32AT(foe, 0x138) & 2)) {
            if (!g26_counter(g, foe, chr)) goto st2;
            U16AT(g, 0x20) = 0x1A;
            goto pick;
        }
        if (fs && (f & 8)) { /* 0x800BD2D0 */
            if (S32AT(chr, 0x980) != 0xFF && g26_roll(g, 2, chr) <= 0) {
                if (!(U32AT(foe, 0x12C) & 0x40)) goto st2;
            } else if (!(U32AT(foe, 0x12C) & 0x40)) {
                U16AT(g, 0x20) = 6;
                goto pick;
            }
            goto table;
        }
        if (S32AT(foe, 0x1C) == 0xE) { /* 0x800BD1D8: lo mismo mirando también al compañero del rival */
            if (mate == 0 || !fs) goto table;
            t = U32AT(foe, 0x138);
            if ((t & 4) || S32AT(foe, 0x2BC) > 0 || !(U32AT(MATE, 0x128) & 0x80000000)) goto table;
            u = U32AT(MATE, 0x138);
            if ((u & 4) || S32AT(MATE, 0x2BC) > 0 || (t & 0x8000)) goto table;
            if (!(u & 0x02000000) && !((f64)F32AT(chr, 0x1C4) < lbl_802798E0.v)) goto table;
            goto act45;
        }
        if (fs && (U32AT(foe, 0x14C) & 0x01000000)) {
            U16AT(g, 0x20) = 4;
            goto pick;
        }
        if (!fs) goto table;
        t = U32AT(foe, 0x138);
        if ((t & 4) || (t & 0x8000)) goto table;
        if (!(t & 0x02000000) && !((f64)F32AT(chr, 0x1C4) < lbl_802798E0.v)) goto table;
    act45: /* 0x800BD140 y su copia 0x800BD244 (el bit 0x2 de rival+0x138 ya es 0 aquí) */
        if ((U32AT(foe, 0x138) & 2) || S32AT(foe, 0x2B4) > 0) {
            U16AT(g, 0x20) = 5;
            goto pick;
        }
        if (g26_roll(g, 1, chr) < 0) goto st2;
        if (g26_roll(g, 2, chr) >= 0 && (!(U32AT(foe, 0x12C) & 0x400) || (U32AT(foe, 0x128) & 0x80000))) goto st3;
        U16AT(g, 0x20) = 4;
        goto pick;
    table: /* 0x800BD38C */
        if (fs && (U32AT(foe, 0x138) & 4) && out.v != 0 && near) {
            U16AT(g, 0x20) = 0x19;
            goto timed;
        }
        if (S32AT(foe, 0x1C) == 0x11 && fs && (U32AT(foe, 0x138) & 4)) {
            U16AT(g, 0x20) = 0x19;
            goto timed;
        }
        if (S32AT(foe, 0x1C) == 0xE && mate != 0 && (U32AT(MATE, 0x128) & 0x80000000) && (U32AT(MATE, 0x138) & 4) &&
            out.v != 0 && near) {
            U16AT(g, 0x20) = 0x19;
            goto timed;
        }
        for (i = 0; i < 22; i++) {
            u32 m = U32AT(lbl_8020F5C8, 0x30 + 8 * i);

            if (m != 0 && (m & f) == m && !(f & U32AT(lbl_8020F5C8, 0x34 + 8 * i))) {
                U16AT(g, 0x20) = (u16)(6 + i);
                goto timed;
            }
        }
        U16AT(g, 0x20) = 0xFFFF;
        goto done;
    st2: /* 0x800BD4D4 */
        U16AT(g, 0x8) = 2;
    /* fallthrough */
    case 2:
        if (U32AT(foe, 0x87C) & 2) {
            if (!near) goto idle;
            U32AT(g, 0x0) = U32AT(g, 0x0) & ~1u;
            goto done;
        }
        if (near && d <= lbl_802798D8.v) {
            U32AT(g, 0x0) = U32AT(g, 0x0) & ~1u;
            goto done;
        }
        if (!(U32AT(foe, 0x128) & 0x8000) && S32AT(foe, 0x2AC) != 0) {
            U32AT(g, 0x0) = U32AT(g, 0x0) & ~1u; /* el asm mira chr+0x12C & 0x40000, con las dos ramas iguales */
            goto done;
        }
        goto idle;
    st3: /* 0x800BD584 */
        U16AT(g, 0x8) = 3;
        U32AT(g, 0x0) = U32AT(g, 0x0) & ~0x400u;
        U16AT(g, 0x1C) = 0;
    /* fallthrough */
    case 3:
        w = U32AT(chr, 0x12C);
        if (w & 0x02000000) {
            if (S32AT(chr, 0x980) == 0xFF) {
                if (!(U32AT(foe, 0x87C) & 2)) U16AT(g, 0x1C) = 0;
            } else {
                g[0xA] = (u8)(g[0xA] + 1);
                U16AT(g, 0x1C) = 0;
            }
        } else if (w & 0x40000000) {
            in |= 0x80; /* el asm mira chr+0x124 & 1, con las dos ramas iguales (también abajo) */
        } else {
            u = U32AT(foe, 0x128);
            if (((u & 0x10000000) && (u & 0x80000000) && (U32AT(foe, 0x130) & 0x4000)) ||
                ((u & 0x80000000) && (U32AT(foe, 0x130) & 0x4000) && S32AT(foe, 0x1C) == 0x1E)) {
                U16AT(g, 0x20) = 0x11;
                goto timed;
            }
            in |= 0x80;
        }
        e = U32AT(foe, 0x14C); /* 0x800BD670 */
        if ((e & 0x100) && (e & 0x200)) goto idle;
        k = S32AT(foe, 0x1C);
        if (k == 0x1B && (U32AT(chr, 0x12C) & 0x1000) && (U32AT(foe, 0x12C) & 0x10000) && (U32AT(foe, 0x138) & 0x2000))
            goto idle;
        if (k == 0x1D && (U32AT(foe, 0x12C) & 0x40000) && (U32AT(foe, 0x128) & 0x80000000) &&
            (U32AT(foe, 0x138) & 0x800)) {
            U16AT(g, 0x20) = 0xE;
            G26_PC(r, g);
            goto pick;
        }
        if (k == 0x21 && (U32AT(foe, 0x138) & 4) && (U32AT(foe, 0x138) & 0x10000000)) goto idle;
        if (U32AT(chr, 0x128) & 0x8000) goto idle;
        if (U32AT(chr, 0x12C) & 0x400) goto idle;
        y = F32AT(chr, 0x1C4);
        if ((f64)y > lbl_802798E0.v && !(U32AT(foe, 0x138) & 0x02000000)) goto idle;
        t = U32AT(foe, 0x138);
        if (t & 2) goto idle;
        if ((U32AT(foe, 0x12C) & 0x400) && !(U32AT(foe, 0x128) & 0x80000000) && !(U32AT(foe, 0x128) & 0x80000) &&
            out.v == 0)
            goto idle;
        if ((e & 0x100000) && S32AT(foe, 0x2AC) > 0 && S32AT(foe, 0x2B0) > 0) {
            U16AT(g, 0x22) = (u16)g26_col(g, y);
            U16AT(g, 0x20) = 0x1B;
            G26_PC(r, g);
            G26_RUN(g);
            goto pick;
        }
        if ((t & 0x4000) && (U32AT(foe, 0x128) & 0x80000000)) { /* el asm prueba también t & 2, ya 0 aquí */
            U16AT(g, 0x22) = (u16)g26_col(g, y);
            U16AT(g, 0x20) = 0x1D;
            G26_PC(r, g);
            G26_RUN(g);
            goto pick;
        }
        if (!(U32AT(foe, 0x128) & 0x80000000)) {
            if (out.v != 0 && near) goto done;
            goto idle;
        }
        if (U32AT(g, 0x0) & 0x1000) {
            if (S32AT(foe, 0x2AC) == 0 && S32AT(foe, 0x2B4) >= 0 && !(e & 0x200000))
                U16AT(g, 0x8) = 0;
            else if ((t & 0x02000004) && S32AT(DP(u8, U32AT(foe, 0x114)), 0x20) == 0x130)
                U16AT(g, 0x8) = 0;
        } else if (S32AT(foe, 0x2AC) == 0 && S32AT(foe, 0x2B4) >= 0) {
            U16AT(g, 0x8) = 0;
        }
        if ((U32AT(foe, 0x138) & 0x02000004) == 4) U16AT(g, 0x8) = 0;
        goto done;
    timed: /* 0x800BD9C4: con el temporizador por encima de su mitad (+0x1E), acción -1 y fase 1 */
        if ((s16)U16AT(g, 0x1C) > (s16)U16AT(g, 0x1E)) {
            U16AT(g, 0x20) = 0xFFFF;
            U16AT(g, 0x8) = 1;
            goto done;
        }
    pick: /* 0x800BD9E8: acción elegida: columna, temporizador de espera y fase 4 */
        if ((s16)U16AT(g, 0x20) == -1) U16AT(g, 0x8) = 0;
        if (out.v != 0 && (s16)U16AT(g, 0x20) == 0x19)
            U16AT(g, 0x22) = (u16)g26_col(g, d);
        else
            U16AT(g, 0x22) = (u16)g26_col(g, F32AT(chr, 0x1C4));
        if (!full) {
            s32 n = (s32)(0x100u - U32AT(chr, 0x980));

            x = fn_8002C7D0(g) & 0xFF;
            U16AT(g, 0x1C) = (u16)((s32)((u32)n * (u32)x) / 0x2000);
        } else {
            U16AT(g, 0x1C) = 0;
        }
        U32AT(g, 0x0) = U32AT(g, 0x0) & ~0x102u;
        U16AT(g, 0x8) = 4;
    /* fallthrough */
    case 4: /* 0x800BDAE0 */
        if (!(U32AT(foe, 0x138) & 2) && (U32AT(foe, 0x128) & 0x80000000) && !(U32AT(chr, 0x12C) & 0x400) &&
            S32AT(foe, 0x2B4) <= 0) {
            v = in | 0x82;
            U32AT(g, 0x0) = U32AT(g, 0x0) | 1;
            if (U32AT(chr, 0x124) & 1) v = in | 0x80;
            in = v;
            if (U32AT(g, 0x0) & 2) {
                if (g26_roll(g, 1, chr) < 0)
                    U32AT(g, 0x0) = U32AT(g, 0x0) & ~1u;
                else if (F32AT(chr, 0x1C4) < DP(gf32, U32AT(g, 0x34))[1].v)
                    U32AT(g, 0x0) = U32AT(g, 0x0) | 2; /* el bit ya está: sin efecto, como en el asm */
            }
        }
        if (U32AT(chr, 0x12C) & 0x02000000) g[0xA] = (u8)(g[0xA] + 1);
        w = U32AT(chr, 0x128);
        if (w & 0x8000) {
            if (w & 0x800) goto st8;
            if (w & 0x30000) goto st6;
            if ((w & 0x100000) && (U32AT(foe, 0x128) & 0x40000000)) goto idle;
            if (S32AT(chr, 0x2F4) > 0) {
                U16AT(g, 0x8) = 7;
                U16AT(g, 0x1C) = 0;
                goto done;
            }
        }
        if ((U32AT(chr, 0x12C) & 0x20000000) && !(w & 0x8000)) goto idle;
        t16 = (s16)U16AT(g, 0x1C);
        if (t16 != 0) {
            U16AT(g, 0x1C) = (u16)(t16 - 1);
            goto done;
        }
        if (U32AT(g, 0x0) & 0x200) goto idle;
        G26_PC(r, g);
        G26_RUN(g);
        U16AT(g, 0x8) = 5;
        goto done;
    case 5: /* 0x800BDC94: +0x118 de seq->reg = ST_PC del hilo 2 (la acción) */
        if (U32AT(DP(u8, seq->reg), 0x118) == 0) U16AT(g, 0x8) = 0;
        if ((U32AT(lbl_80222EB0, 0x28) & 0x400) && S32AT(foe, 0x28C) == 0x3C00) {
            full = 1;
            if (!g26_counter(g, foe, chr)) goto st2;
            U16AT(g, 0x20) = 0x1A;
            goto pick;
        }
        if (!(U32AT(g, 0x60) & 1) && (U32AT(foe, 0x128) & 0x80000000) && !(U32AT(foe, 0x14C) & 0x01000000) &&
            !(U32AT(chr, 0x12C) & 0x400) && !(U32AT(foe, 0x12C) & 0x400) && S32AT(foe, 0x2B4) <= 0 &&
            g26_roll(g, 1, chr) >= 0) {
            if ((s16)U16AT(g, 0x20) == 3 && !(U32AT(chr, 0x128) & 0x10000000) &&
                F32AT(chr, 0x1C4) < DP(gf32, U32AT(g, 0x34))[1].v && g26_roll(g, 2, chr) >= 0) {
                u = U32AT(foe, 0x128);
                if ((u & 0x80000000) && (u & 0x10000000) && !(U32AT(foe, 0x130) & 0x4000) &&
                    (U32AT(chr, 0x128) & 0x80000000) && S32AT(chr, 0x980) >= 0xA0)
                    goto busy;
                if ((u & 0x80000000) && (U32AT(foe, 0x138) & 4)) goto busy;
                if (S32AT(foe, 0x1C) == 0xE && mate != 0) {
                    if ((U32AT(MATE, 0x128) & 0x80000000) && (U32AT(MATE, 0x138) & 4)) goto busy;
                    if (S32AT(MATE, 0x2BC) <= 0) goto busy;
                }
                U32AT(g, 0x0) = U32AT(g, 0x0) | 0x10;
                goto st3;
            }
            if ((U32AT(foe, 0x87C) & 2) && (U32AT(chr, 0x128) & 0x10000000) &&
                (g26_roll(g, 1, chr) >= 0 || S32AT(chr, 0x980) >= 0xA0)) {
                U32AT(g, 0x0) = U32AT(g, 0x0) | 0x10;
                goto st3;
            }
        }
    busy: /* 0x800BDEC4 */
        if (U32AT(chr, 0x12C) & 0x02000000) g[0xA] = (u8)(g[0xA] + 1);
        w = U32AT(chr, 0x128);
        if (w & 0x8000) {
            if (w & 0x30000) {
                U32AT(g, 0x0) = U32AT(g, 0x0) & ~0x200000u;
                U32AT(g, 0x0) = U32AT(g, 0x0) | 0x10;
                goto st6;
            }
            if ((w & 0x100000) && (U32AT(foe, 0x128) & 0x40000000)) {
                U32AT(g, 0x0) = U32AT(g, 0x0) | 0x10;
                goto idle;
            }
            if (S32AT(chr, 0x2F4) > 0) {
                U32AT(g, 0x0) = U32AT(g, 0x0) | 0x10;
                U16AT(g, 0x8) = 7;
                U16AT(g, 0x1C) = 0;
                goto done;
            }
        }
        if ((U32AT(chr, 0x12C) & 0x20000000) && !(w & 0x8000)) {
            U32AT(g, 0x0) = U32AT(g, 0x0) | 0x10;
            goto idle;
        }
        goto done;
    st6: /* 0x800BDF90 */
        g[0xA] = 0;
        U32AT(g, 0x0) = U32AT(g, 0x0) & 0xFFDFFFBFu;
        U16AT(g, 0x8) = 6;
        if ((fn_8002C7D0(g) & 0xFF) < 0x20)
            U32AT(g, 0x0) = U32AT(g, 0x0) | 4;
        else
            U32AT(g, 0x0) = U32AT(g, 0x0) & ~4u;
    /* fallthrough */
    case 6: /* 0x800BDFE4 */
        w = U32AT(chr, 0x128);
        if (w & 0x800) {
            U16AT(g, 0x8) = 8;
            U16AT(g, 0x1C) = 0;
            goto done;
        }
        if (!(w & 0x30000)) {
            if ((f64)F32AT(chr, 0x1C4) < lbl_802798E0.v && (fn_8002C7D0(g) & 0xFF) < 0xC0) {
                U16AT(g, 0x20) = 4;
                goto pick;
            }
            goto idle;
        }
        if (w & 0x40000) goto done;
        v = S32AT(chr, 0x2DC);
        if (v < 0) goto done;
        x = fn_8002C7D0(g) & 0xFF;
        if (v == 0) { /* una dirección al azar (1/2/4/8) o nada */
            if (x < 0x20) in = 1;
            else if (x < 0x40) in = 2;
            else if (x < 0x60) in = 4;
            else if (x < 0x80) in = 8;
            goto done;
        }
        if ((U32AT(g, 0x0) & 4) && (f64)F32AT(chr, 0x1C4) < lbl_802798E0.v) {
            if ((s32)((u32)S32AT(chr, 0x980) + 0x80u) / 2 > x) in = 0x20;
            goto done;
        }
        if ((s32)((u32)S32AT(chr, 0x980) + 0x20u) / 2 > x) in = (x & 1) ? 2 : 8;
        goto done;
    case 7: /* 0x800BE12C */
        if ((U32AT(foe, 0x128) & 0x80000000) && (U32AT(foe, 0x138) & 2)) {
            if (!g26_counter(g, foe, chr)) goto st2;
            U16AT(g, 0x20) = 0x1A;
            G26_PC(r, g);
            G26_RUN(g);
            U16AT(g, 0x8) = 5;
            goto done;
        }
        if (S32AT(chr, 0x2F4) == 0 || !(U32AT(chr, 0x128) & 0x8000)) goto idle;
        t16 = (s16)U16AT(g, 0x1C);
        if (t16 != 0 && t16 != 1) {
            U16AT(g, 0x1C) = (fn_8002C7D0(g) & 0xFF) < 0x40 ? 1 : 0;
            goto done;
        }
        if (t16 == 0 && g26_roll(g, 0x40, chr) < 0) goto done;
        in = (U32AT(g, 0x0) & 0x4000) ? 0x82 : 0x88;
        U32AT(g, 0x0) = U32AT(g, 0x0) ^ 0x4000;
        goto done;
    st8: /* 0x800BE26C */
        g[0xA] = 0;
        U32AT(g, 0x0) = U32AT(g, 0x0) & 0xFFDFFFBFu;
        U16AT(g, 0x8) = 8;
        U16AT(g, 0x1C) = (u16)((fn_8002C7D0(g) & 7) + 2);
    /* fallthrough */
    case 8: /* 0x800BE2A4 */
        if (!(U32AT(chr, 0x128) & 0x800)) {
            U16AT(g, 0x8) = 0;
            U16AT(g, 0x1C) = 0;
            goto done;
        }
        t16 = (s16)U16AT(g, 0x1C);
        if (t16 != 0) {
            U16AT(g, 0x1C) = (u16)(t16 - 1);
            U16AT(g, 0x20) = 0xFFFF;
            G26_PC0(r, g);
            goto done;
        }
        if ((U32AT(foe, 0x128) & 0x80000000) && (U32AT(foe, 0x138) & 2)) {
            if (!g26_counter(g, foe, chr)) goto st2;
            U16AT(g, 0x20) = 0x1A;
        } else {
            U16AT(g, 0x20) = 0;
        }
        G26_PC0(r, g);
        G26_RUN(g);
        U16AT(g, 0x1C) = 0;
        if (!(U32AT(chr, 0x128) & 0x8000)) goto done;
        { /* ¿la altura sobre el suelo (+0x1A0 − +0x174) alcanza la del salto (+0x1E0 + +0x1A0 + +0x1DC)? (fabs en línea) */
            f32 a = F32AT(chr, 0x1A0);
            f32 h = __builtin_fabsf(a - F32AT(chr, 0x174));
            f32 top = __builtin_fabsf(F32AT(chr, 0x1E0) + (a + F32AT(chr, 0x1DC)));

            if (h >= top && g26_roll(g, 8, chr) >= 0) {
                in |= 0x30;
                U16AT(g, 0x8) = 0;
                U16AT(g, 0x1C) = 0;
            }
        }
        goto done;
    st9: /* 0x800BE3EC (+0x8 = 9 y +0x1C = 0 ya puestos) */
    case 9: /* 0x800BE3F8 */
        w = U32AT(chr, 0x128);
        if (!(w & 0x800)) {
            U16AT(g, 0x8) = 0;
            U16AT(g, 0x1C) = 0;
            goto done;
        }
        if ((U32AT(foe, 0x128) & 0x80000000) && (U32AT(foe, 0x138) & 2)) {
            if (!g26_counter(g, foe, chr)) goto st2;
            U16AT(g, 0x20) = 0x1A;
            G26_PC0(r, g);
            G26_RUN(g);
            goto done;
        }
        if (w & 0x8000) {
            U16AT(g, 0x8) = 0;
            U16AT(g, 0x1C) = 0;
        }
        goto done;
    }
idle:
    U16AT(g, 0x8) = 0;
done: /* 0x800BE4A0 */
    if ((!(U32AT(g, 0x0) & 0x80) && (s16)U16AT(g, 0x1A) > 0x5A) || S32AT(chr, 0x980) < 0xC0)
        U32AT(g, 0x0) = U32AT(g, 0x0) | 0x80;
    if (U32AT(g, 0x0) & 1) in |= 0x400;
    w = U32AT(g, 0x4);
    if (w & 1) in &= ~0x480;
    else if (w & 2) in &= ~0x80;
    U32AT(g, 0x14) = (u32)in;
    U16AT(g, 0x1A) = (u16)((s16)U16AT(g, 0x1A) + 1);
#undef MATE
}

/* cola común de 0x30-0x37: con chr+0x86C > 0 el hilo cede; si no, cuenta atrás en +0x18 del bloque global g (cede
 * mientras siga > 0; al acabar la deja a 0 y sigue en pc + 1) */
static seqw* g26_count(u8* g, u8* chr, seqw* pc) {
    s16 t;

    if (S32AT(chr, 0x86C) > 0) return NULL;
    t = (s16)(U16AT(g, 0x18) - 1);
    U16AT(g, 0x18) = (u16)t;
    if (t > 0) return NULL;
    U16AT(g, 0x18) = 0;
    return pc + 1;
}

/* RKO (03/10/26 18:48) — T5.52: saltos y llamadas al azar con pesos (0x02, 0x04, 0x05, 0x0A, 0x0C, 0x0D), desde el asm. Tras el
 * opcode, una tabla de sb pares (palabra de peso, desplazamiento). Peso de cada entrada w según el tipo:
 *   0 (0x02/0x0A): byte 1 de w · 10;
 *   1 (0x04/0x0C): (ajuste por nivel + byte 1 de w) · 10; ajuste = chr+0x980 >> 6 (byte bajo 4), >> 5 (8), fn_800C430C
 *                  (0x10) o 0;
 *   2 (0x05/0x0D): (k + byte 1 de w) · 8, con k = max(0xFF − chr+0x980, 0).
 * x = fn_8002C794(bloque global, 0, suma de pesos); se elige la primera entrada en la que x − pesos acumulados < 0 (sin
 * tope, como el asm). */
static u32 g26_weight(u8* chr, u32 w, int kind, s32 k) {
    if (kind == 0) return ((w >> 8) & 0xFF) * 10;
    if (kind == 2) return ((u32)k + ((w >> 8) & 0xFF)) << 3;
    {
        s32 a;

        switch (w & 0xFF) {
        case 0x4: a = S32AT(chr, 0x980) >> 6; break;
        case 0x8: a = S32AT(chr, 0x980) >> 5; break;
        case 0x10: a = fn_800C430C(chr); break;
        default: a = 0; break;
        }
        return ((u32)a + ((w >> 8) & 0xFF)) * 10;
    }
}

static u32 g26_pick(_SEQ_T* seq, u8* chr, seqw* b, u32 n, int kind, s32 k) {
    u32 sum = 0, i;
    s32 x;

    for (i = 0; i < n; i++) sum += g26_weight(chr, SEQ_W(b + 2 * i), kind, k);
    x = fn_8002C794(DP(void, seq->glob), 0, (s32)sum);
    for (i = 0;; i++) {
        x = (s32)((u32)x - g26_weight(chr, SEQ_W(b + 2 * i), kind, k));
        if (x < 0) return i;
    }
}

/* salto (call = 0) o llamada (call = 1: apila la dirección tras la tabla y, sin destino, desapila) a la entrada elegida */
static seqw* g26_rnd_jump(_SEQ_T* seq, SREG_T* r, seqw* pc, int kind, int call) {
    u8* chr = G26_CHR();
    u32 n = (SEQ_W(pc) >> 8) & 0xFF;
    seqw* b = pc + 1;
    s32 k = 0;
    u32 i, off;

    if (kind == 2) {
        k = (s32)(0xFFu - U32AT(chr, 0x980));
        if (k < 0) k = 0;
    }
    i = g26_pick(seq, chr, b, n, kind, k);
    if (call) fn_800B02F8(r, (s32)((u32)GADDR(b) + n * 8));
    off = SEQ_W(b + 2 * i + 1);
    if (off != 0) return DP(seqw, fn_800B0310(seq, (s32)off));
    return call ? DP(seqw, fn_800C42F4(r)) : b + 2 * n;
}

/* grupo 0x26: personaje y grabación de entradas del modo entrenamiento. Antes del salto el asm lee seq->reg → r[0x0E]
 * (el personaje) → +0x40 y seq->glob (+0x64 = la grabación); aquí cada caso lee solo lo que usa. */
seqw* seq_opcode_group_26(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    u32 op = SEQ_W(pc);
    u32 sub = (op >> 16) & 0xFF;

    if (sub >= 0x80 && sub <= 0xBF) { /* T5.50: consultas de estado */
        u8* chr = DP(u8, DP(SREG_T, seq->reg)->r[0x0E]);
        u8* c = sub < 0xA0 ? chr : DP(u8, U32AT(chr, 0x40));
        u32 q = sub & 0x1F;

        if (q == 0x18) { /* ¿la altura sobre el suelo (+0x1A0 − +0x174) alcanza la del salto (+0x1E0 + +0x1A0 + +0x1DC)? */
            r->r[0x15] = 0;
            if (U32AT(c, 0x128) & 0x8000) {
                f32 s = F32AT(c, 0x1A0) + F32AT(c, 0x1DC);
                f64 top = fn_8007A6F4((f32)(F32AT(c, 0x1E0) + s));
                f64 h = fn_8007A6F4((f32)(F32AT(c, 0x1A0) - F32AT(c, 0x174)));

                if (h >= top) r->r[0x15] = 1;
            }
        } else if (sub == 0xBD) { /* como 0x9D, o estado 0x1E con el bit de signo de +0x128 y 0x4000 en +0x130 */
            u32 f = U32AT(c, 0x128);
            s32 v = 0;

            if ((f & 0x90000000) == 0x90000000 && (U32AT(c, 0x130) & 0x4000)) v = 1;
            else if (S32AT(c, 0x1C) == 0x1E && (f & 0x80000000) && (U32AT(c, 0x130) & 0x4000)) v = 1;
            r->r[0x15] = v;
        } else {
            r->r[0x15] = g26_state(c, q);
        }
        return pc + 1;
    }
    if ((sub >= 0x40 && sub <= 0x49) || (sub >= 0x50 && sub <= 0x59)) { /* T5.50: esperas */
        u8* chr;

        if ((sub & 0xF) == 5) return pc + 1; /* 0x45/0x55: el asm no mira al personaje */
        chr = G26_CHR();
        return g26_wait(sub < 0x50 ? chr : DP(u8, U32AT(chr, 0x40)), sub & 0xF) ? NULL : pc + 1;
    }
    switch (sub) {
    case 0x10: { /* RKO (08/10/26 15:54) — T5.54: 0x800C0F00: ¿están todos los bits de pc[1] en un campo de flags? Byte bajo: 0 el
                * personaje, 1 su rival (+0x40); byte 1: campo (0x128, 0x130, 0x12C, 0x138, 0x140, 0x148, 0x150, 0x154,
                * 0x87C, 0x14C, 0x13C, 0x144, 0x134); r13 = r15 = 1/0; más de 12 → 0. Sin él, el script de la demo de
                * entrenamiento se quedaba aquí y el rival no se montaba (caída en 0x55 al mirarle la cabeza) */
        static const u16 off[13] = { 0x128, 0x130, 0x12C, 0x138, 0x140, 0x148, 0x150, 0x154, 0x87C, 0x14C, 0x13C, 0x144, 0x134 };
        u32 sel = op & 0xFF, k = (op >> 8) & 0xFF, mask = SEQ_W(pc + 1);
        u32 v = 0;

        if (k <= 12) {
            u8* chr = G26_CHR();
            u8* c;

            if (sel == 0) c = chr;
            else if (sel == 1) c = DP(u8, U32AT(chr, 0x40));
            else { /* el asm usa r7 sin iniciar */
                SEQ_CASE_UNIMPL(pc);
            }
            v = (U32AT(c, off[k]) & mask) == mask;
        }
        r->r[0x13] = v;
        r->r[0x15] = v;
        return pc + 2;
    }
    case 0x23: /* 0x800C1C64-0x800C1CBC: +0x14 del bloque global =, &~, |, & (u16)op */
    case 0x24:
    case 0x25:
    case 0x26: {
        u8* g = DP(u8, seq->glob);
        u32 u = op & 0xFFFF;

        if (sub == 0x23) U32AT(g, 0x14) = u;
        else if (sub == 0x24) U32AT(g, 0x14) = U32AT(g, 0x14) & ~u;
        else if (sub == 0x25) U32AT(g, 0x14) = U32AT(g, 0x14) | u;
        else U32AT(g, 0x14) = U32AT(g, 0x14) & u;
        pc += 1;
        break;
    }
    case 0x27: { /* 0x800C1CBC: decisión de bloqueo de la IA según la distancia (+0x1C4) y el ataque del rival; si toca
                  * esperar, el hilo cede (pc 0) y a veces pone la entrada 0x200 en +0x14 del bloque global */
        u8* chr = G26_CHR();
        u8* foe;
        f32 d;
        s32 w, n;

        if (U32AT(chr, 0x128) & 0x8000) return pc + 1;
        d = F32AT(chr, 0x1C4);
        foe = DP(u8, U32AT(chr, 0x40));
        if ((f64)d > lbl_802798E0.v && !(U32AT(foe, 0x138) & 0x02000000)) return pc + 1; /* ble: NaN sigue abajo */
        if (!(U32AT(foe, 0x128) & 0x80000000)) return pc + 1;
        if (S32AT(foe, 0x2AC) == 0 && S32AT(foe, 0x2B4) >= 0) return pc + 1;
        if (U32AT(chr, 0x12C) & 0x40000000) {
            w = S32AT(foe, 0x238);
            n = S32AT(foe, 0x2B0);
            if (n > (s32)((u32)w << 1)) return NULL;
            if (!((f64)d < lbl_80279910.v)) return NULL; /* bge: con un NaN, sale */
            if (n <= 0) {
                if (S32AT(foe, 0x2B4) >= 0) return NULL;
                if (U32AT(foe, 0x2A8) & ((u32)w << 2)) return NULL;
            }
            if (S32AT(foe, 0x2BC) == 0) return NULL;
            U32AT(DP(u8, seq->glob), 0x14) = U32AT(DP(u8, seq->glob), 0x14) | 0x200;
        } else {
            w = S32AT(foe, 0x238);
            n = S32AT(foe, 0x2B0);
            if (n > (s32)((u32)w << 1)) return NULL;
            if (S32AT(foe, 0x2BC) == 0) return NULL;
            U32AT(DP(u8, seq->glob), 0x14) = 0x200;
        }
        return NULL;
    }
    case 0x30: { /* 0x800C1DBC: cuenta atrás de (u16)op + 1 frames en +0x18 del bloque global; el hilo cede mientras
                  * chr+0x86C > 0 o la cuenta siga > 0 */
        u8* g = DP(u8, seq->glob);
        s16 t;

        if ((s16)U16AT(g, 0x18) == 0) U16AT(g, 0x18) = (u16)((op & 0xFFFF) + 1);
        if (S32AT(G26_CHR(), 0x86C) > 0) return NULL;
        t = (s16)(U16AT(g, 0x18) - 1);
        U16AT(g, 0x18) = (u16)t;
        if (t > 0) return NULL;
        U16AT(g, 0x18) = 0;
        pc += 1;
        break;
    }
    case 0xC0: { /* 0x800C2C6C: chr+0x1C4 frente a 0.1·a (el personaje se lee antes del operando, como el prólogo) */
        u8* chr = G26_CHR();
        seqw* a;
        f32 t;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        t = g26_tenth(a);
        r->r[0x15] = g26_cmp_eps(F32AT(chr, 0x1C4), t);
        break;
    }
    case 0xC1: { /* 0x800C2CD4: bloque global: si tiene 0x10, alterna 0x8 (r15 = 1 al ponerlo, -1 al quitarlo) y quita 0x10 */
        u8* g = DP(u8, seq->glob);
        u32 f = U32AT(g, 0x0);

        if (f & 0x10) {
            if (!(f & 0x8)) {
                U32AT(g, 0x0) = f | 0x8;
                r->r[0x15] = 1;
                U16AT(g, 0x18) = 0;
            } else {
                U32AT(g, 0x0) = f & ~0x8u;
                r->r[0x15] = -1;
            }
            U32AT(g, 0x0) = U32AT(g, 0x0) & ~0x10u;
        } else {
            r->r[0x15] = 0;
        }
        pc += 1;
        break;
    }
    case 0xC2: { /* 0x800C2D34: bloque global: poner 0x10 y +0x8 (u16) = 0 */
        u8* g = DP(u8, seq->glob);

        U32AT(g, 0x0) = U32AT(g, 0x0) | 0x10;
        U16AT(g, 0x8) = 0;
        pc += 1;
        break;
    }
    case 0xC3: /* 0x800C2D50: r15 = sb − chr+0x980 */
        r->r[0x15] = (s32)(((op >> 8) & 0xFF) - U32AT(G26_CHR(), 0x980));
        pc += 1;
        break;
    case 0xC4: { /* 0x800C2D68: −chr+0x1C8 frente a 0.1·a */
        u8* chr = G26_CHR();
        seqw* a;
        f32 c, t;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        c = F32AT(chr, 0x1C8);
        t = g26_tenth(a);
        r->r[0x15] = g26_cmp_eps(-c, t);
        break;
    }
    case 0xC5: { /* 0x800C2DD4: distancia entre el personaje y su rival frente a 0.1·a */
        u8* chr = G26_CHR();
        u8* foe = DP(u8, U32AT(chr, 0x40));
        seqw* a;
        f32 t;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        t = g26_tenth(a);
        r->r[0x15] = g26_cmp_eps(get_distance_between_players(chr, foe), t);
        break;
    }
    case 0xC6: /* 0x800C2E44: |chr+0x1BC| frente a (u16)op grados */
        r->r[0x15] = g26_cmp_abs(S32AT(G26_CHR(), 0x1BC), op & 0xFFFF);
        pc += 1;
        break;
    case 0xC7: /* 0x800C2EE8: |chr+0x1C0| */
        r->r[0x15] = g26_cmp_abs(S32AT(G26_CHR(), 0x1C0), op & 0xFFFF);
        pc += 1;
        break;
    case 0xC8: { /* 0x800C2F8C: r15 = 0 si chr+0x1C0 está entre (sb − 90) y (byte bajo − 90) grados; 1 si no */
        s32 lo = PPC_FCTIWZ(PPC_FMULS(lbl_802798A0.v, (f32)(s32)(((op >> 8) & 0xFF) - 0x5A)));
        s32 hi = PPC_FCTIWZ(PPC_FMULS(lbl_802798A0.v, (f32)(s32)((op & 0xFF) - 0x5A)));
        f32 v = (f32)S32AT(G26_CHR(), 0x1C0);

        pc += 1;
        r->r[0x15] = (v > (f32)lo && v < (f32)hi) ? 0 : 1;
        break;
    }
    case 0xC9: { /* 0x800C306C: r15 = 1 si (frames del reproductor +0x1C − frames del principal) ≥ byte bajo; sb elige el
                  * personaje (1 el rival, 2 el compañero +0x95C o el rival, otro el propio); 0 sin reproductor */
        u8* chr = G26_CHR();
        u32 sb = (op >> 8) & 0xFF;
        u32 m;

        if (sb == 1) m = U32AT(DP(u8, U32AT(chr, 0x40)), 0x114);
        else if (sb == 2) {
            u32 p = U32AT(chr, 0x95C);

            m = p != 0 ? U32AT(DP(u8, p), 0x114) : U32AT(DP(u8, U32AT(chr, 0x40)), 0x114);
        } else m = U32AT(chr, 0x114);
        if (m == 0 || U32AT(DP(u8, m), 0x1C) == 0) {
            pc += 1;
            r->r[0x15] = 0;
            break;
        }
        {
            s32 n1 = fn_800B7D1C(F32AT(DP(u8, U32AT(DP(u8, m), 0x1C)), 0xC));
            s32 n2 = fn_800B7D1C(F32AT(DP(u8, m), 0xC));
            s32 d = (s32)((u32)n1 - (u32)n2);

            r->r[0x15] = (s32)(SEQ_W(pc) & 0xFF) > d ? 0 : 1;
            pc += 1;
        }
        break;
    }
    case 0xCA:   /* 0x800C3128: chr+0x97C frente a 0.1·a (r13 = la diferencia); r13 = r15 = 0 si [chr+0x974]+8 es 0 */
    case 0xCC: { /* 0x800C3258: lo mismo con el rival y el global lbl_80277234 */
        u8* chr = G26_CHR();
        u8* who = sub == 0xCA ? chr : DP(u8, U32AT(chr, 0x40));
        seqw* a;
        f32 t, ref;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        if (U32AT(DP(u8, U32AT(who, 0x974)), 0x8) == 0) {
            r->r[0x13] = 0;
            r->r[0x15] = 0;
            break;
        }
        t = g26_tenth(a);
        ref = sub == 0xCA ? F32AT(chr, 0x97C) : lbl_80277234.v;
        r->r[0x15] = g26_cmp_eps(ref, t);
        ((gf32*)SEQ_REGP(r, 0x13))->v = ref - t;
        break;
    }
    case 0xCB: /* 0x800C31B4: |lbl_80277248| frente a (u16)op grados */
        r->r[0x15] = g26_cmp_abs(lbl_80277248.v, op & 0xFFFF);
        pc += 1;
        break;
    case 0xCD: /* 0x800C32E8: |lbl_80277244| */
        r->r[0x15] = g26_cmp_abs(lbl_80277244.v, op & 0xFFFF);
        pc += 1;
        break;
    case 0xCE: { /* 0x800C338C: r15 = |lbl_80277244| < 0x5555 */
        s32 v = lbl_80277244.v;
        u32 m = (u32)(v >> 31);

        r->r[0x15] = (s32)(((u32)v ^ m) - m) < 0x5555;
        pc += 1;
        break;
    }
    case 0xCF: { /* 0x800C33C0: r15 = 1 si el rival del rival es el propio personaje */
        u32 self = (u32)DP(SREG_T, seq->reg)->r[0x0E];
        u32 f = U32AT(DP(u8, U32AT(DP(u8, self), 0x40)), 0x40);

        r->r[0x15] = f != 0 && f == self;
        pc += 1;
        break;
    }
    case 0xD0: case 0xD1: case 0xD2: case 0xD3: case 0xD4: case 0xD5: /* 0x800C33FC-0x800C3584: el personaje */
    case 0xD8: case 0xD9: case 0xDA: case 0xDB: case 0xDC: case 0xDD: { /* 0x800C35CC-0x800C3754: el rival */
        u8* chr = G26_CHR();

        r->r[0x15] = g26_stat(sub < 0xD8 ? chr : DP(u8, U32AT(chr, 0x40)), sub & 0x7, op & 0xFFFF);
        pc += 1;
        break;
    }
    case 0xD6: { /* 0x800C3584: +0x260 − +0x25C (−1 → 0; 0 o +0x25C a 0 → 100) − u */
        u8* chr = G26_CHR();
        s32 v = S32AT(chr, 0x260);
        s32 x;

        if (v == -1) x = 0;
        else if (v == 0) x = 100;
        else {
            s32 w = S32AT(chr, 0x25C);

            x = w == 0 ? 100 : (s32)((u32)v - (u32)w);
        }
        pc += 1;
        r->r[0x15] = (s32)((u32)x - (op & 0xFFFF));
        break;
    }
    case 0xDE: { /* 0x800C3754: con jugadores en +0xC0 y +0xC4 de chr+0x34: 1 si los tres (+0xBC, +0xC0, +0xC4) tienen
                  * un porcentaje de chakra ≥ u (se para en el primero que no) */
        static const u16 slot[3] = {0xBC, 0xC0, 0xC4};
        u32 p = U32AT(G26_CHR(), 0x34);
        int i;

        if (p == 0 || U32AT(DP(u8, p), 0xC4) == 0 || U32AT(DP(u8, p), 0xC0) == 0) {
            pc += 1;
            r->r[0x15] = 0;
            break;
        }
        for (i = 0; i < 3; i++) {
            s32 x = g26_pct(S32AT(DP(u8, U32AT(DP(u8, p), slot[i])), 0x28C));

            if (x < (s32)(SEQ_W(pc) & 0xFFFF)) {
                r->r[0x15] = 0;
                break;
            }
            r->r[0x15] = 1;
        }
        pc += 1;
        break;
    }
    case 0xDF: /* 0x800C38A0: rival +0x294 − u */
        r->r[0x15] = (s32)(U32AT(DP(u8, U32AT(G26_CHR(), 0x40)), 0x294) - (op & 0xFFFF));
        pc += 1;
        break;
    case 0xE0: /* RKO (08/10/26 14:25) — T5.54: 0x800C38B8: la CPU del modo entrenamiento */
        fn_800BC8A8(seq, r);
        pc += 1;
        break;
    case 0xE1: /* 0x800C38C4: tabla de punteros del bloque global */
        fn_800BE8FC(seq, DP(u8, seq->glob));
        pc += 1;
        break;
    case 0xE3: /* 0x800C38EC, 0x800C397C, 0x800C3984: nada */
    case 0xE6:
    case 0xE7:
        pc += 1;
        break;
    case 0xE4: { /* 0x800C38F4: consume un operando sin usarlo */
        seqw* a;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        break;
    }
    case 0xE5: { /* 0x800C3908: reproducir la grabación; con el byte bajo, r15 = 1 al acabar (0xFFFF) y 0 si no; sin él,
                  * el hilo cede hasta que acabe. Las entradas leídas se añaden a +0x14 del bloque global */
        u32 g = seq->glob;
        u32 v = handle_playback(DP(void, g + 0x64)) & 0xFFFF;

        if (SEQ_W(pc) & 0xFF) {
            if (v != 0xFFFF) {
                U32AT(DP(u8, g), 0x14) = U32AT(DP(u8, g), 0x14) | v;
                r->r[0x15] = 0;
            } else {
                r->r[0x15] = 1;
            }
            pc += 1;
        } else if (v != 0xFFFF) {
            U32AT(DP(u8, g), 0x14) = U32AT(DP(u8, g), 0x14) | v;
            pc = NULL;
        } else {
            pc += 1;
        }
        break;
    }
    case 0xE9: { /* 0x800C39EC: grabación: byte bajo 2 = quitar el bit 0x10000000, otro ≠ 0 = terminar; 0 = grabar la
                  * entrada +0x3BE (u16) del personaje (sb = 0) o del rival → r15 */
        u32 g = seq->glob;
        u32 low = op & 0xFF;

        if (low == 2) logical_and_flags(DP(void, g + 0x64), 0xEFFFFFFF);
        else if (low != 0) finish_recording(DP(void, g + 0x64));
        else {
            u8* chr = G26_CHR();
            u8* c = ((op >> 8) & 0xFF) != 0 ? DP(u8, U32AT(chr, 0x40)) : chr;

            r->r[0x15] = handle_record(DP(void, g + 0x64), U16AT(c, 0x3BE));
        }
        pc += 1;
        break;
    }
    case 0xEA: /* 0x800C3A54: progreso de la grabación (byte bajo) → r19/r21 */
        RES(get_recording_percent(DP(void, seq->glob + 0x64), op & 0xFF));
        pc += 1;
        break;
    case 0xEB: { /* 0x800C3A70: intercambiar los bits 0x1 y 0x2 de a (solo el que esté, prioridad 0x1) → r19/r21 */
        seqw* a;
        u32 v;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        v = SEQ_W(a);
        if (v & 0x1) v = (v & ~0x1u) | 0x2;
        else if (v & 0x2) v = (v & ~0x2u) | 0x1;
        RES(v);
        break;
    }
    case 0xEC: { /* 0x800C3AB8: con [rival+0x44]: +0x14 del bloque global = fn_80086E8C(…); byte bajo: bit 0x80000 en
                  * [rival+0x44] */
        u8* chr = G26_CHR();
        u8* foe = DP(u8, U32AT(chr, 0x40));
        u32 p = U32AT(foe, 0x44);
        u8* g;

        if (p != 0) {
            g = DP(u8, seq->glob);
            if ((op >> 8) & 0xFF) U32AT(g, 0x14) = fn_80086E8C(chr, chr, U32AT(g, 0x14));
            else U32AT(g, 0x14) = fn_80086E8C(foe, chr, U32AT(DP(u8, p), 0x14));
            if (SEQ_W(pc) & 0xFF) U32AT(DP(u8, p), 0x0) = U32AT(DP(u8, p), 0x0) | 0x80000;
        }
        pc += 1;
        break;
    }
    case 0xE2: { /* 0x800C38D4: reiniciar el bloque global y la grabación */
        u32 g = seq->glob;

        fn_800BE968(seq, DP(u8, g));
        reset_recording(DP(void, g + 0x64));
        pc += 1;
        break;
    }
    case 0xE8: { /* 0x800C398C: grabación: modo sb = 2 la libera; si no, init_recording(tamaño a, 0, modo sb) */
        u32 g = seq->glob;
        s32 mode = (op >> 8) & 0xFF;
        seqw* a;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        if (mode == 2) {
            u8* rec = DP(u8, g + 0x64);
            u32 buf = U32AT(rec, 0x4);

            if (buf != 0) {
                SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, buf));
                U32AT(rec, 0x4) = 0;
                U32AT(rec, 0x8) = 0;
            }
        } else {
            init_recording(DP(void, g + 0x64), SEQ_W(a), 0, mode);
        }
        break;
    }
    /* RKO (03/10/26 18:48) — T5.52: subopcodes 0x02, 0x04, 0x05, 0x0A, 0x0C, 0x0D (saltos y llamadas al azar con pesos, ver
     * g26_rnd_jump) y 0x13, desde el asm */
    case 0x02: return g26_rnd_jump(seq, r, pc, 0, 0);   /* 0x800C03D0 */
    case 0x04: return g26_rnd_jump(seq, r, pc, 1, 0);   /* 0x800C05A4 */
    case 0x05: return g26_rnd_jump(seq, r, pc, 2, 0);   /* 0x800C06F0 */
    case 0x0A: return g26_rnd_jump(seq, r, pc, 0, 1);   /* 0x800C09BC */
    case 0x0C: return g26_rnd_jump(seq, r, pc, 1, 1);   /* 0x800C0BC0 */
    case 0x0D: return g26_rnd_jump(seq, r, pc, 2, 1);   /* 0x800C0D20 */
    case 0x13: { /* 0x800C1254: r13 = r15 = campo de flags sb (0-12, el orden de 0x11; otro = 0) & pc[1] del personaje de la
                  * pareja [[c+0x974] + 8] (0 si falta algún eslabón). c: byte bajo 0 = el personaje, 1 = el rival, 2 = +0x95C;
                  * con 3 o más el asm usa r7 sin inicializar (basura del llamante): aquí NULL (r13 = r15 = 0) */
        static const u16 fld[13] = {0x128, 0x130, 0x12C, 0x138, 0x140, 0x148, 0x150, 0x154, 0x87C, 0x14C, 0x13C, 0x144, 0x134};
        u8* chr = G26_CHR();
        u32 lo = op & 0xFF, k = (op >> 8) & 0xFF;
        u32 m = SEQ_W(pc + 1);
        u32 c = lo == 0 ? GADDR(chr) : lo == 1 ? U32AT(chr, 0x40) : lo == 2 ? U32AT(chr, 0x95C) : 0;
        u32 v = 0;

        pc += 2;
        if (c != 0) c = U32AT(DP(u8, c), 0x974);
        if (c != 0) c = U32AT(DP(u8, c), 0x8);
        if (c != 0) c = U32AT(DP(u8, c), 0x0);
        if (c != 0 && k <= 0xC) v = U32AT(DP(u8, c), fld[k]) & m;
        r->r[0x13] = (s32)v;
        r->r[0x15] = (s32)v;
        break;
    }
    case 0x21: { /* 0x800C19D4: como 0x20 con las entradas (s16)hi de pc[1] y la cuenta (s16)pc[1] + 1, más la decisión de
                  * bloqueo de la IA (bit 2 de g+0): con 0x10000000 en chr+0x128 añade las entradas (y 0x8 con 0x10) y cede
                  * sin contar; al acabar la cuenta, quita el bit 2 y sigue en pc + 2 */
        u8* chr = G26_CHR();
        u8* g = DP(u8, seq->glob);
        u32 f;
        u32 v;

        if ((s16)U16AT(g, 0x18) == 0) {
            U16AT(g, 0x18) = (u16)((s32)(s16)SEQ_W(pc + 1) + 1);
            U32AT(g, 0x0) = U32AT(g, 0x0) & ~2u;
        }
        if (U32AT(chr, 0x12C) & 0x02000000) g[0xA] = (u8)(g[0xA] + 1);
        f = U32AT(chr, 0x128);
        if (f & 0x10000000) {
            v = U32AT(g, 0x14) | (u32)(s32)(s16)(SEQ_W(pc + 1) >> 16);
            if (f & 0x10) v |= 8;
            U32AT(g, 0x14) = v;
            return NULL;
        }
        if (!(S32AT(chr, 0x86C) > 0 && (s16)U16AT(g, 0x18) != 0)) {
            s16 t = (s16)(U16AT(g, 0x18) - 1);

            U16AT(g, 0x18) = (u16)t;
            if (t <= 0) {
                U32AT(g, 0x0) = U32AT(g, 0x0) & ~2u;
                U16AT(g, 0x18) = 0;
                return pc + 2;
            }
        }
        {
            u8* foe = DP(u8, U32AT(chr, 0x40));

            v = U32AT(g, 0x14) | (u32)(s32)(s16)(SEQ_W(pc + 1) >> 16);
            /* sin decidir aún: el rival en combate, sin 0x400 en los +0x12C, sin 0x20000 en su +0x138, a menos de 40 (fcmpo
             * + bge: con NaN no), con +0x2B0 en [0, +0x238] y fn_800BE578(g, 1, chr) > rnd & 0xFF → decidir (bit 2) */
            if (!(U32AT(g, 0x0) & 2) && !(U32AT(chr, 0x12C) & 0x400) && !(U32AT(foe, 0x12C) & 0x400) &&
                !(U32AT(foe, 0x138) & 0x20000) && (U32AT(foe, 0x128) & 0x80000000) &&
                (f64)F32AT(chr, 0x1C4) < lbl_802798E0.v && S32AT(foe, 0x2B0) <= S32AT(foe, 0x238) && S32AT(foe, 0x2B0) >= 0) {
                s32 x = fn_8002C7D0(g) & 0xFF;

                if (fn_800BE578(g, 1, chr) > x) U32AT(g, 0x0) = U32AT(g, 0x0) | 2;
            }
            if (U32AT(g, 0x0) & 2) { /* decidido: con el rival atacando (+0x2AC), entradas sin 0x71 y con 0x8 según +0x138 */
                if (S32AT(foe, 0x2AC) != 0) {
                    u32 h = U32AT(foe, 0x138);

                    v &= ~0x71u;
                    if (h & 0x80) v &= ~8u;
                    else if (h & 0x40) v |= 8;
                } else {
                    U32AT(g, 0x0) = U32AT(g, 0x0) & ~2u;
                }
            }
            U32AT(g, 0x14) = v;
        }
        return NULL;
    }
    /* RKO (03/10/26 15:33) — T5.51: subopcodes 0x00, 0x01, 0x03, 0x08, 0x0E, 0x12 y 0x20 del grupo 0x26: saltos y llamadas
     * dentro del script (fn_800B0310 = script + desplazamiento; un desplazamiento 0 sigue detrás del opcode) y consultas del
     * nivel de la CPU (chr+0x980). */
    case 0x00: { /* 0x800C02F4: salto a pc[1] si r15 es 0, a pc[2] si no; si no hay destino, pc + 3 */
        u32 off = r->r[0x15] == 0 ? SEQ_W(pc + 1) : SEQ_W(pc + 2);
        u32 n = off != 0 ? fn_800B0310(seq, off) : 0;

        return n != 0 ? DP(seqw, n) : pc + 3;
    }
    case 0x01: { /* 0x800C0350: salto de tres vías por el signo de r15: pc[1] (> 0), pc[2] (0), pc[3] (< 0); si no, pc + 4 */
        s32 v = r->r[0x15];
        u32 off = v > 0 ? SEQ_W(pc + 1) : v < 0 ? SEQ_W(pc + 3) : SEQ_W(pc + 2);
        u32 n = off != 0 ? fn_800B0310(seq, off) : 0;

        return n != 0 ? DP(seqw, n) : pc + 4;
    }
    case 0x03: { /* 0x800C0528: tabla de sb pares (palabra con el nivel en el byte 1, desplazamiento) tras el opcode: salta al
                  * primero con chr+0x980 ≤ nivel (desplazamiento 0 → detrás de la tabla); sin ninguno, detrás de la tabla */
        u8* chr = G26_CHR();
        u32 n = (op >> 8) & 0xFF;
        seqw* b = pc + 1;
        u32 i;

        for (i = 0; i < n; i++) {
            if (S32AT(chr, 0x980) > (s32)((SEQ_W(b + 2 * i) >> 8) & 0xFF)) continue;
            if (SEQ_W(b + 2 * i + 1) != 0) return DP(seqw, fn_800B0310(seq, SEQ_W(b + 2 * i + 1)));
            return b + 2 * n;
        }
        return b + 2 * n;
    }
    case 0x08: { /* 0x800C0888: llamada: apila pc + 3 y salta a pc[1] (r15 = 0) o pc[2]; sin destino, desapila (vuelve) */
        u32 off;
        u32 n;

        if (r->r[0x15] == 0) {
            fn_800B02F8(r, (s32)GADDR(pc + 3));
            off = SEQ_W(pc + 1);
        } else {
            fn_800B02F8(r, (s32)GADDR(pc + 3));
            off = SEQ_W(pc + 2);
        }
        n = off != 0 ? fn_800B0310(seq, off) : 0;
        if (n == 0) n = fn_800C42F4(r);
        return DP(seqw, n);
    }
    case 0x0E: { /* 0x800C0ECC: r13 = r15 = chr+0x980 ≥ sb */
        s32 v = S32AT(G26_CHR(), 0x980) < (s32)((op >> 8) & 0xFF) ? 0 : 1;

        r->r[0x13] = v;
        r->r[0x15] = v;
        pc += 1;
        break;
    }
    case 0x12: { /* 0x800C1200: r15 = (+0x128 == 1) del personaje (u16 de op a 0) o del rival */
        u8* chr = G26_CHR();

        if (op & 0xFFFF) r->r[0x15] = U32AT(DP(u8, U32AT(chr, 0x40)), 0x128) == 1;
        else r->r[0x15] = U32AT(chr, 0x128) == 1;
        pc += 1;
        break;
    }
    case 0x20: { /* 0x800C1954: durante pc[2] + 1 frames (cuenta en +0x18 del bloque global) añade las entradas pc[1] a +0x14
                  * y el hilo cede; con chr+0x86C > 0 y la cuenta viva no la descuenta. Al acabar, pc + 3 */
        u8* chr = G26_CHR();
        u8* g = DP(u8, seq->glob);
        u32 in = SEQ_W(pc + 1);
        u32 len = SEQ_W(pc + 2);
        s16 t;

        pc += 3;
        if ((s16)U16AT(g, 0x18) == 0) U16AT(g, 0x18) = (u16)(len + 1);
        if (S32AT(chr, 0x86C) > 0 && (s16)U16AT(g, 0x18) != 0) {
            U32AT(g, 0x14) = U32AT(g, 0x14) | in;
            return NULL;
        }
        t = (s16)(U16AT(g, 0x18) - 1);
        U16AT(g, 0x18) = (u16)t;
        if (t > 0) {
            U32AT(g, 0x14) = U32AT(g, 0x14) | in;
            return NULL;
        }
        U16AT(g, 0x18) = 0;
        break;
    }
    /* RKO (03/10/26 15:41) — T5.51: subopcodes 0x0B, 0x1A y 0x1B del grupo 0x26 */
    case 0x0B: { /* 0x800C0B28: llamada con la tabla de 0x03: apila la dirección tras la tabla de sb pares y salta al primer
                  * destino con chr+0x980 ≤ nivel; con desplazamiento 0 o sin ninguno, desapila (sigue tras la tabla) */
        u8* chr = G26_CHR();
        u32 n = (op >> 8) & 0xFF;
        seqw* b = pc + 1;
        u32 i;

        fn_800B02F8(r, (s32)((u32)GADDR(b) + n * 8));
        for (i = 0; i < n; i++) {
            if (S32AT(chr, 0x980) > (s32)((SEQ_W(b + 2 * i) >> 8) & 0xFF)) continue;
            if (SEQ_W(b + 2 * i + 1) != 0) return DP(seqw, fn_800B0310(seq, SEQ_W(b + 2 * i + 1)));
            return DP(seqw, fn_800C42F4(r));
        }
        return DP(seqw, fn_800C42F4(r));
    }
    case 0x19: { /* RKO (09/10/26 20:06) — T5.57: 0x800C1534: elegir otro rival entre los activos de las 4 listas de equipo.
                  * Con más de 2 personajes (fn_8002B6D8) recorre los vivos (bit 1, sin 0x10 ni 0x01000000) que no son de
                  * su equipo (nodo +0x974) ni él mismo; el rival actual solo cuenta si la palabra tras el operando tiene
                  * la mitad alta ≠ 0. Criterio (byte 1 de op): 0 el más cercano (fn_80041B18), 1 el más lejano, 2 el de
                  * menos vida (100 − 100·+0x260/+0x27C) y 3 el de más; -1.0 = «ninguno aún». Si el elegido no es el
                  * rival actual y quedan candidatos (n menos los de su equipo, los 0x10 y él), r15 = 1 y la media
                  * palabra alta de a = cuánto avanzar en los índices de fn_80052EA4 (elegido − actual, o restantes −
                  * elegido si va detrás); si no, r15 = 0. pc tras el operando y esa palabra. */
        u8* chr = G26_CHR();
        u32 foe = U32AT(chr, 0x40);
        s32 n = fn_8002B6D8();
        s32 left = n;
        s32 me = fn_80052EA4(chr, foe);
        s32 best = me;
        s32 lim = 0; /* modos 2/3 (r25); en 0/1 el asm no lo inicia ni lo usa */
        f32 d = 0.0f; /* modos 0/1 (f31); en 2/3, ídem */
        u32 mode, any;
        seqw* a;
        s32 t;

        r->r[0x15] = 0;
        mode = (SEQ_W(pc) >> 8) & 0xFF; /* el asm relee la palabra tras las dos llamadas */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        any = SEQ_W(pc) >> 16;
        pc += 1;
        if (mode == 0 || mode == 1) d = lbl_80279908.v;
        else if (mode == 2) lim = 100;
        else if (mode == 3) lim = 1;
        if (n <= 2) break;
        for (t = 0; t < 4; t++) {
            u32 e;

            for (e = U32AT(DP(u8, lbl_802261C8[t].v), 0xC); e != 0; e = U32AT(DP(u8, e), 0xC)) {
                u32 cp = U32AT(DP(u8, e), 0x0);
                u8* c = DP(u8, cp);
                u32 f;
                s32 k;

                if (U32AT(chr, 0x974) == U32AT(c, 0x974)) { /* su equipo */
                    left--;
                    continue;
                }
                f = U32AT(c, 0x0);
                if (f & 0x10) {
                    left--;
                    continue;
                }
                if (!(f & 0x1) || (f & 0x01000000)) continue;
                if (c == chr) {
                    left--;
                    continue;
                }
                if (cp == foe && any == 0) continue;
                k = fn_80052EA4(chr, cp);
                if (mode == 0 || mode == 1) {
                    f32 x = fn_80041B18(chr, c, 0);

                    /* fcmpu con -1.0 (beq) o fcmpo + bge (modo 0) / ble (modo 1): con un NaN no cambia */
                    if (lbl_80279908.v == d || (mode == 0 ? x < d : x > d)) {
                        d = x;
                        best = k;
                    }
                } else if (mode == 2 || mode == 3) {
                    s32 v = (s32)(0x64u - (u32)PPC_FCTIWZ((f32)(PPC_FMULS(lbl_802798F4.v, (f32)S32AT(c, 0x260)) /
                                                                (f32)S32AT(c, 0x27C))));

                    if (mode == 2 ? v < lim : v > lim) {
                        lim = v;
                        best = k;
                    }
                }
            }
        }
        if (me == best || left <= 0) break;
        r->r[0x15] = 1;
        if (me < best) U16AT(a, 0x0) = (u16)(best - me);
        else U16AT(a, 0x0) = (u16)(left - best);
        break;
    }
    case 0x1A: { /* 0x800C1828: r15 = |chr+0x1BC| y |lbl_80277244| ≤ (s32)(182.04445 · (u16)op) (ángulos en 0x10000) */
        s32 t = PPC_FCTIWZ(PPC_FMULS(lbl_802798A0.v, (f32)(op & 0xFFFF)));
        s32 v = S32AT(G26_CHR(), 0x1BC);
        u32 m = (u32)(v >> 31);
        s32 ok = 0;

        if ((s32)(((u32)v ^ m) - m) <= t) {
            v = lbl_80277244.v;
            m = (u32)(v >> 31);
            ok = (s32)(((u32)v ^ m) - m) <= t;
        }
        r->r[0x15] = ok;
        pc += 1;
        break;
    }
    case 0x1B: { /* 0x800C18C4: lbl_80277238 frente a 0.1·a (r13 = la diferencia); r13 = r15 = 0 si [chr+0x974]+8 es 0 */
        u8* chr = G26_CHR();
        seqw* a;
        f32 t, ref;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        if (U32AT(DP(u8, U32AT(chr, 0x974)), 0x8) == 0) {
            r->r[0x13] = 0;
            r->r[0x15] = 0;
            break;
        }
        t = g26_tenth(a);
        ref = lbl_80277238.v;
        r->r[0x15] = g26_cmp_eps(ref, t);
        ((gf32*)SEQ_REGP(r, 0x13))->v = ref - t;
        break;
    }
    /* RKO (03/10/26 15:43) — T5.51: subopcodes 0x09 y 0x22 del grupo 0x26 */
    case 0x09: { /* 0x800C0908: llamada de tres vías: apila pc + 4 y salta a pc[1] (r15 > 0), pc[2] (0) o pc[3] (< 0); sin
                  * destino, desapila */
        s32 v = r->r[0x15];
        u32 off, n;

        fn_800B02F8(r, (s32)GADDR(pc + 4));
        off = v > 0 ? SEQ_W(pc + 1) : v < 0 ? SEQ_W(pc + 3) : SEQ_W(pc + 2);
        n = off != 0 ? fn_800B0310(seq, off) : 0;
        if (n == 0) n = fn_800C42F4(r);
        return DP(seqw, n);
    }
    case 0x22: { /* 0x800C1B94: espera aleatoria de 0x32 (1 + (0x100 − chr+0x980)·(tres rnd & 0xFF) / 8192 frames) que mientras
                  * dura añade a +0x14 del bloque global la media palabra alta de pc[1] (con signo) y cede, como 0x20; al
                  * acabar, pc + 2 */
        u8* chr = G26_CHR();
        u8* g = DP(u8, seq->glob);
        s16 t;

        if ((s16)U16AT(g, 0x18) == 0) {
            u32 k = 0x100u - U32AT(chr, 0x980);
            u32 s = (u32)fn_8002C7D0(g) & 0xFF;

            s += (u32)fn_8002C7D0(g) & 0xFF;
            s += (u32)fn_8002C7D0(g) & 0xFF;
            U16AT(g, 0x18) = (u16)((s32)(k * s) / 0x2000 + 1);
        }
        if (S32AT(chr, 0x86C) > 0 && (s16)U16AT(g, 0x18) != 0) {
            U32AT(g, 0x14) = U32AT(g, 0x14) | (u32)(s32)(s16)(SEQ_W(pc + 1) >> 16);
            return NULL;
        }
        t = (s16)(U16AT(g, 0x18) - 1);
        U16AT(g, 0x18) = (u16)t;
        if (t > 0) {
            U32AT(g, 0x14) = U32AT(g, 0x14) | (u32)(s32)(s16)(SEQ_W(pc + 1) >> 16);
            return NULL;
        }
        U16AT(g, 0x18) = 0;
        pc += 2;
        break;
    }
    /* RKO (03/10/26 15:44) — T5.51: subopcodes 0x11 y 0x18 del grupo 0x26 */
    case 0x11: { /* 0x800C1104: campo de flags sb (0-12; otro = 0) del personaje (byte bajo 0) o del rival (1): r13 = r15 = 1 si
                  * tiene todos los bits de pc[1] y no todos los de pc[2]; pc + 3. Con byte bajo ≥ 2 el asm usa r7 sin
                  * inicializar (basura del llamante): aquí NULL */
        static const u16 fld[13] = {0x128, 0x130, 0x12C, 0x138, 0x140, 0x148, 0x150, 0x154, 0x87C, 0x14C, 0x13C, 0x144, 0x134};
        u8* chr = G26_CHR();
        u32 lo = op & 0xFF, k = (op >> 8) & 0xFF;
        u32 a = SEQ_W(pc + 1), b = SEQ_W(pc + 2);
        u32 f = 0;
        s32 v;

        pc += 3;
        if (k <= 0xC) {
            u8* c = lo == 0 ? chr : lo == 1 ? DP(u8, U32AT(chr, 0x40)) : NULL;

            f = U32AT(c, fld[k]);
        }
        v = (a & f) == a && (b & f) != b;
        r->r[0x13] = v;
        r->r[0x15] = v;
        break;
    }
    case 0x18: { /* 0x800C143C: ángulo rival+0x1BC − dirección personaje→rival (grados, plegado a ±180): si es menor que
                  * (u16)op, r15 = su signo (invertido si chr+0x3BE tiene 0x100); si no, 0 */
        u8* chr = G26_CHR();
        u8* foe = DP(u8, U32AT(chr, 0x40));
        s32 h = S32AT(foe, 0x1BC);
        gf32 d[3];
        f32 s, x;

        fn_8007A788(d, (gf32*)(chr + 0x19C), (gf32*)(foe + 0x19C));
        s = PPC_FMULS(lbl_8027989C.v, (f32)(s32)((u32)h - (u32)fn_80042254(d)));
        x = PPC_FRSP(fn_8007A6F4(s));
        if (x >= lbl_80279898.v) {
            s = -s;
            x = lbl_80279894.v - x;
        }
        if (x < (f32)(SEQ_W(pc) & 0xFFFF)) { /* bge: con un NaN, 0 */
            if (U16AT(chr, 0x3BE) & 0x100) r->r[0x15] = s < lbl_802798B0.v ? 1 : -1;
            else r->r[0x15] = s < lbl_802798B0.v ? -1 : 1;
        } else {
            r->r[0x15] = 0;
        }
        pc += 1;
        break;
    }
    /* RKO (03/10/26 15:28) — T5.51: subopcodes 0x31-0x37 del grupo 0x26 (0x800C1E14-0x800C21AC): esperas con la cuenta
     * atrás de +0x18 del bloque global (g26_count), que 0x31/0x32/0x35/0x36/0x37 arrancan con un valor aleatorio
     * (fn_8002C7D0/fn_8002C794, generador de +0x10 del bloque) y 0x33/0x34 son condiciones de bloqueo sobre el rival. */
    case 0x31: { /* 0x800C1E14: 1 + (rnd & 0xFF)·sb / 256 frames */
        u8* chr = G26_CHR();
        u8* g = DP(u8, seq->glob);

        if ((s16)U16AT(g, 0x18) == 0) {
            u32 x = (u32)fn_8002C7D0(g) & 0xFF;

            U16AT(g, 0x18) = (u16)(((s32)(x * ((op >> 8) & 0xFF)) >> 8) + 1);
        }
        return g26_count(g, chr, pc);
    }
    case 0x32: { /* 0x800C1E80: 1 + (0x100 − chr+0x980)·(tres rnd & 0xFF sumados) / 8192 frames (srawi + addze) */
        u8* chr = G26_CHR();
        u8* g = DP(u8, seq->glob);

        if ((s16)U16AT(g, 0x18) == 0) {
            u32 k = 0x100u - U32AT(chr, 0x980);
            u32 s = (u32)fn_8002C7D0(g) & 0xFF;

            s += (u32)fn_8002C7D0(g) & 0xFF;
            s += (u32)fn_8002C7D0(g) & 0xFF;
            U16AT(g, 0x18) = (u16)((s32)(k * s) / 0x2000 + 1);
        }
        return g26_count(g, chr, pc);
    }
    case 0x33:   /* 0x800C1F14 */
    case 0x34: { /* 0x800C1FA8 (idéntico): el hilo cede si el rival tiene 0x800 en +0x128 sin el bit de signo, −chr+0x1C8 − 0.1·a
                  * > 0.0001 y no (chr+0x12C con 0x500000 entero y rival+0x130 con 0x4) */
        u8* chr = G26_CHR();
        u8* foe = DP(u8, U32AT(chr, 0x40));
        seqw* a;
        u32 f;
        f32 t;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        f = U32AT(foe, 0x128);
        t = g26_tenth(a);
        if (!(f & 0x800)) break;
        if (!((f32)(-F32AT(chr, 0x1C8) - t) > lbl_802798F0.v)) break; /* ble: con un NaN sigue */
        if ((U32AT(chr, 0x12C) & 0x500000) == 0x500000 && (U32AT(foe, 0x130) & 0x4)) break;
        if (f & 0x80000000) break;
        if ((f & 0x90000000) == 0x90000000 && (U32AT(foe, 0x130) & 0x4000)) break; /* inalcanzable (bit de signo) */
        pc = NULL;
        break;
    }
    case 0x35: { /* 0x800C203C: ((rnd & 0xF)·fn_800C430C(chr) >> 4)·sb >> 4 frames */
        u8* chr = G26_CHR();
        u8* g = DP(u8, seq->glob);

        if ((s16)U16AT(g, 0x18) == 0) {
            u32 k = (u32)fn_8002C7D0(g) & 0xF;
            s32 v = (s32)((u32)fn_800C430C(chr) * k) >> 4;

            U16AT(g, 0x18) = (u16)((s32)((u32)v * ((op >> 8) & 0xFF)) >> 4);
        }
        return g26_count(g, chr, pc);
    }
    case 0x36: { /* 0x800C20B4: ((rnd & 0xF)·(16 − fn_800C430C(chr)) >> 4)·sb >> 3 frames */
        u8* chr = G26_CHR();
        u8* g = DP(u8, seq->glob);

        if ((s16)U16AT(g, 0x18) == 0) {
            u32 k = (u32)fn_8002C7D0(g) & 0xF;
            s32 v = (s32)((0x10u - (u32)fn_800C430C(chr)) * k) >> 4;

            U16AT(g, 0x18) = (u16)((s32)((u32)v * ((op >> 8) & 0xFF)) >> 3);
        }
        return g26_count(g, chr, pc);
    }
    case 0x37: { /* 0x800C2130: con el rival fuera de combate y con 0x10000000 o 0x800000 en +0x128, rnd en [0, sb) frames */
        u8* chr = G26_CHR();
        u8* g = DP(u8, seq->glob);

        if ((s16)U16AT(g, 0x18) == 0) {
            u32 f = U32AT(DP(u8, U32AT(chr, 0x40)), 0x128);

            if ((f & 0x10800000) && !(f & 0x80000000)) U16AT(g, 0x18) = (u16)fn_8002C794(g, 0, (op >> 8) & 0xFF);
        }
        return g26_count(g, chr, pc);
    }
    /* RKO (03/10/26 14:47) — T5.51: subopcodes 0xF0-0xFA del grupo 0x26 (0x800C3B18-0x800C42AC), escritos desde el asm de
     * G4NJDA. sb = byte 1 del opcode, «byte bajo» = byte 0. Los registros que el asm usa sin inicializar en alguna rama
     * (r17 en 0xF1, r25/r7 en 0xF4-0xF8 con sb ≥ 2 o sin compañero) son basura del llamante: aquí 0 (T5.49). */
    case 0xF0: /* 0x800C3B18: byte bajo 0/1 → fn_800BC304(seq, r, 0/1); otro → fn_800BC8A8 (el de 0xE0) */
        if ((op & 0xFF) == 1) fn_800BC304(seq, r, 1);
        else if ((op & 0xFF) == 0) fn_800BC304(seq, r, 0);
        else fn_800BC8A8(seq, r);
        pc += 1;
        break;
    case 0xF1: { /* 0x800C3B60: r15 = bit 0x10000 de chr+0x130. Salvo en la fase 5 (+0x8 del bloque global) con 0x8 en sus
                  * flags, recorre la tabla del script en pc[1] (entradas de 12 B: campo de flags 0-9 del personaje, máscara,
                  * fila; -1 termina) y en la primera cuya máscara esté entera en el campo elige la columna (0-3) por la
                  * distancia +0x1C4 frente a los umbrales de [glob+0x34] y arranca la fase 5: r2 = fila·4 + columna, r15 = 1 */
        static const u16 fld[10] = {0x128, 0x12C, 0x130, 0x138, 0x140, 0x148, 0x87C, 0x134, 0x13C, 0x144};
        u8* chr = G26_CHR();
        u8* g = DP(u8, seq->glob);
        u32 t, m = 0; /* r17: si el primer campo es > 9 el asm usa el del llamante */

        r->r[0x15] = (U32AT(chr, 0x130) & 0x10000) ? 1 : 0;
        if ((s16)U16AT(g, 0x8) == 5 && (U32AT(g, 0x0) & 0x8)) {
            pc += 2;
            break;
        }
        for (t = fn_800B0310(seq, SEQ_W(pc + 1)); U32AT(DP(u8, t), 0x0) != 0xFFFFFFFFu; t += 0xC) {
            u8* e = DP(u8, t);
            u32 k = U32AT(e, 0x0);
            u32 msk;

            if (k <= 9) m = U32AT(chr, fld[k]);
            msk = U32AT(e, 0x4);
            if ((msk & m) == msk) {
                u8* th = DP(u8, U32AT(g, 0x34));
                f32 d = F32AT(chr, 0x1C4);
                u32 col;

                if (F32AT(th, 0x0) > d) col = 0; /* bgt: con un NaN, siguiente umbral */
                else if (F32AT(th, 0x4) > d) col = 1;
                else if (F32AT(th, 0x8) > d) col = 2;
                else col = 3;
                U16AT(g, 0x20) = (u16)U32AT(e, 0x8);
                U16AT(g, 0x22) = (u16)col;
                r->r[0x2] = (s32)(((u32)(s32)(s16)U16AT(g, 0x20) << 2) + (u32)(s32)(s16)U16AT(g, 0x22));
                U32AT(g, 0x0) = U32AT(g, 0x0) & ~0x10Au;
                U32AT(g, 0x0) = U32AT(g, 0x0) | 0x200010;
                U16AT(g, 0x8) = 5;
                U32AT(g, 0x14) = 0;
                r->r[0x15] = 1;
                break;
            }
        }
        pc += 2;
        break;
    }
    case 0xF2: { /* 0x800C3CD8: f = fn_8010CA24(chr, 0, …); si f < 0: r15 = 0 y fn_8010CD0C(-1000); si no: r3 = f frente a
                  * 0.1·a (1, -1 o 0), r4 = 10·|f| (float) y r15 = 1 */
        u8* chr = G26_CHR();
        u8 tmp[4];
        seqw* a;
        f32 f, t;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        f = fn_8010CA24(chr, 0, tmp);
        if (f < lbl_802798B0.v) { /* bge: con un NaN sigue abajo */
            r->r[0x15] = 0;
            fn_8010CD0C(lbl_802798B4.v);
            break;
        }
        t = g26_tenth(a);
        r->r[0x3] = g26_cmp_eps(f, t);
        if (f < lbl_802798B0.v) f = -f;
        ((gf32*)SEQ_REGP(r, 0x4))->v = PPC_FRSP(lbl_80279920.v * (f64)f);
        r->r[0x15] = 1;
        break;
    }
    case 0xF3: /* 0x800C3D98: r15 = fn_800BBA48(22.5) si el float de return_FLOAT_802773d4 es > -1000; si no, 0 */
        pc += 1;
        if (return_FLOAT_802773d4() > lbl_802798B4.v) r->r[0x15] = fn_800BBA48(lbl_802798B8.v);
        else r->r[0x15] = 0;
        break;
    case 0xF4: { /* 0x800C3DC8: r15 = (+0x2B0 >> 8) − byte bajo del personaje (sb 0) o del rival (sb 1) */
        u32 sb = (op >> 8) & 0xFF;
        s32 v = 0; /* r25 con sb ≥ 2 */

        if (sb == 0) v = S32AT(G26_CHR(), 0x2B0) >> 8;
        else if (sb == 1) v = S32AT(DP(u8, U32AT(G26_CHR(), 0x40)), 0x2B0) >> 8;
        pc += 1;
        r->r[0x15] = (s32)((u32)v - (op & 0xFF));
        break;
    }
    case 0xF5: { /* 0x800C3E0C: el hilo cede (pc 0) si el personaje (sb 0) o el rival (sb 1) está en combate (bit de signo de
                  * +0x128) y (+0x2B0 >> 8) > byte bajo */
        u32 sb = (op >> 8) & 0xFF;
        s32 v = 0;        /* r25 con sb ≥ 2 */
        u32 f = GADDR(r); /* r4 con sb ≥ 2: sigue siendo r (dirección de consola, bit 31 puesto) */

        if (sb == 0) {
            u8* c = G26_CHR();

            v = S32AT(c, 0x2B0) >> 8;
            f = U32AT(c, 0x128);
        } else if (sb == 1) {
            u8* c = DP(u8, U32AT(G26_CHR(), 0x40));

            v = S32AT(c, 0x2B0) >> 8;
            f = U32AT(c, 0x128);
        }
        pc += 1;
        if ((f & 0x80000000) && (s32)((u32)v - (op & 0xFF)) > 0) pc = NULL;
        break;
    }
    case 0xF6: { /* 0x800C3E64: tabla lbl_802431D0 (cuenta; s16 en +4; posiciones de 12 B en +0x24): en la primera entrada
                  * con +4 distinto de chr+0x4 cuya dirección vista desde el personaje se separe de la del rival ≤ a grados
                  * (plegado a 0-180), r13 = 10·distancia a ella (float) y r15 = 1; si no hay, r15 = 0 */
        u8* chr = G26_CHR();
        u8* foe = DP(u8, U32AT(chr, 0x40));
        u8* tb = lbl_802431D0;
        seqw* a;
        s32 i;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        r->r[0x15] = 0;
        for (i = 0; i < S32AT(tb, 0x0); i++) {
            gf32 d[3];
            s32 a1, a2;
            f32 x;

            if ((s32)(s16)U16AT(tb, 0x4 + 2 * i) == S32AT(chr, 0x4)) continue;
            fn_8007A788(d, (gf32*)(chr + 0x19C), (gf32*)(tb + 0x24 + 0xC * i));
            a1 = fn_80042254(d);
            fn_8007A788(d, (gf32*)(chr + 0x19C), (gf32*)(foe + 0x19C));
            a2 = fn_80042254(d);
            x = PPC_FRSP(fn_8007A6F4((f32)(PPC_FMULS(lbl_8027989C.v, (f32)a2) - PPC_FMULS(lbl_8027989C.v, (f32)a1))));
            if (x >= lbl_80279898.v) x = lbl_80279894.v - x;
            if (x <= ((gf32*)a)->v) {
                f32 dist = call_PSVECDistance(chr + 0x19C, tb + 0x24 + 0xC * i);

                ((gf32*)SEQ_REGP(r, 0x13))->v = PPC_FRSP(lbl_80279920.v * (f64)dist);
                r->r[0x15] = 1;
                break;
            }
        }
        break;
    }
    case 0xF7: { /* 0x800C3F9C: con compañero ([[+0x974]+8] del personaje, sb 0, o del rival, sb 1): r15 = (+0x2B0 >> 8 del
                  * personaje o del rival) − byte bajo; sin él, 0 */
        u8* chr = G26_CHR();
        u8* foe = DP(u8, U32AT(chr, 0x40));
        u32 sb = (op >> 8) & 0xFF;
        u32 p = 1; /* r3 con sb ≥ 2: seq (≠ 0) */
        s32 v = 0; /* r25 con sb ≥ 2 */

        if (sb == 0) p = U32AT(DP(u8, U32AT(chr, 0x974)), 0x8);
        else if (sb == 1) p = U32AT(DP(u8, U32AT(foe, 0x974)), 0x8);
        if (p == 0) {
            r->r[0x15] = 0;
        } else {
            if (sb == 0) v = S32AT(chr, 0x2B0) >> 8;
            else if (sb == 1) v = S32AT(foe, 0x2B0) >> 8;
            r->r[0x15] = (s32)((u32)v - (op & 0xFF));
        }
        pc += 1;
        break;
    }
    case 0xF8: { /* 0x800C4020: el hilo cede si el compañero ([[+0x974]+8]+0; sb 0 el del personaje, 1 el del rival) está
                  * en combate y su (+0x2B0 >> 8) > byte bajo; sin compañero, r15 = 0 y sigue */
        u8* chr = G26_CHR();
        u32 sb = (op >> 8) & 0xFF;
        u32 p = 1; /* r3 con sb ≥ 2: seq (≠ 0) */
        s32 v = 0; /* r25 con sb ≥ 2 o sin compañero (con 0 el hilo nunca cede, sea cual sea r7) */
        u32 f = 0; /* r7, ídem */

        if (sb == 0) p = U32AT(DP(u8, U32AT(chr, 0x974)), 0x8);
        else if (sb == 1) p = U32AT(DP(u8, U32AT(DP(u8, U32AT(chr, 0x40)), 0x974)), 0x8);
        if (p == 0) {
            r->r[0x15] = 0;
        } else if (sb <= 1) {
            u8* q = DP(u8, U32AT(DP(u8, p), 0x0));

            v = S32AT(q, 0x2B0) >> 8;
            f = U32AT(q, 0x128);
        }
        pc += 1;
        if ((f & 0x80000000) && (s32)((u32)v - (op & 0xFF)) > 0) pc = NULL;
        break;
    }
    case 0xF9: { /* 0x800C40C0: hasta 3 objetivos de fn_8010C5EC(chr, …): r13 = la menor distancia ·10 (la primera si es
                  * 0) y r11 = su ángulo, plegado a 0-180 tras cada paso; r15 = 1. Sin objetivos no escribe nada. El operando
                  * a se consume sin leerlo */
        u8* chr = G26_CHR();
        f32 best = lbl_802798B0.v, ang = best; /* f31, f30 */
        u8 t8[8];
        gf32 dd[3] = {{0}}, dn[3] = {{0}}; /* 0x1C(r1) y 0x28(r1); a 0 solo para que el port sea determinista */
        seqw* a;
        s32 n, i;

        n = fn_8010C5EC(chr, t8, dn, dd, 3);
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        if (n <= 0) break;
        /* RKO (03/10/26 16:54) — T5.51: el callee rellena solo r7 = 3 entradas de cada tabla, pero devuelve cuántos
         * proyectiles insertó en su lista ordenada (r26), que pasa de 3 con más de 3 proyectiles. Entonces el asm sigue
         * por su propia pila: dn[3..] es basura (y la escribe ·10) y dd[3..5] son dn[0..2] ya escalados. Ese resultado
         * depende de la basura de la pila; aquí se para en 3 (los 3 más cercanos, que es lo que el callee deja). */
        if (n > 3) n = 3;
        for (i = 0; i < n; i++) {
            f32 v = PPC_FRSP(lbl_80279920.v * (f64)dn[i].v);

            dn[i].v = v;
            if (best > v || lbl_802798B0.v == best) { /* bgt; fcmpu + bne */
                best = v;
                ang = dd[i].v;
            }
            if (ang >= lbl_80279898.v) ang = lbl_80279894.v - ang;
        }
        ((gf32*)SEQ_REGP(r, 0x13))->v = best;
        ((gf32*)SEQ_REGP(r, 0xB))->v = ang;
        r->r[0x15] = 1;
        break;
    }
    case 0xFA: { /* 0x800C4180: equipo (chr+0x34, nada si no hay): sin segundo compañero (+0xC4), r15 = (+0xC0 con +0x260
                  * ≥ 0). Con los dos: r15 = r13 = 0 si los dos tienen +0x260 < 0; si no, r15 = 1 y r13 = el que tenga
                  * +0x260 ≥ 0 (1 = +0xC0, 2 = +0xC4; con los dos, 2 si el de +0xC0 es mayor). El asm relee tras cada
                  * escritura en r */
        u32 p = U32AT(G26_CHR(), 0x34);
        u8* pl;
        u32 q;
        s32 a0;

        pc += 1;
        if (p == 0) break;
        pl = DP(u8, p);
        q = U32AT(pl, 0xC4);
        if (q == 0) {
            u32 c0 = U32AT(pl, 0xC0);

            if (c0 == 0) r->r[0x15] = 0;
            else r->r[0x15] = S32AT(DP(u8, c0), 0x260) >= 0 ? 1 : 0;
            break;
        }
        if (S32AT(DP(u8, U32AT(pl, 0xC0)), 0x260) < 0 && S32AT(DP(u8, q), 0x260) < 0) {
            r->r[0x15] = 0;
            r->r[0x13] = 0;
            break;
        }
        r->r[0x15] = 1;
        a0 = S32AT(DP(u8, U32AT(pl, 0xC0)), 0x260);
        if (a0 >= 0) {
            s32 a1 = S32AT(DP(u8, U32AT(pl, 0xC4)), 0x260);

            if (a1 >= 0) {
                r->r[0x13] = a0 > a1 ? 2 : 1;
                break;
            }
            if (S32AT(DP(u8, U32AT(pl, 0xC4)), 0x260) < 0) {
                r->r[0x13] = 1;
                break;
            }
        } else if (S32AT(DP(u8, U32AT(pl, 0xC4)), 0x260) >= 0) {
            r->r[0x13] = 2;
            break;
        }
        r->r[0x13] = 0;
        break;
    }
    default:
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}

/* RKO (03/10/26 14:50) — T5.51: 0x800C42D4 */
f32 call_PSVECDistance(void* a, void* b) { return PSVECDistance(a, b); }

/* RKO (03/10/26 14:50) — T5.51: 0x800C4474 (desde fn_800BC6D8 cada frame): ángulos (fn_80042254, unidades de 0x10000)
 * entre el personaje c, su rival (+0x40) y su compañero ([[+0x974]+4]+0) en lbl_8027723C-lbl_80277250, distancia al
 * compañero en c+0x97C y la misma en el plano XZ en lbl_80277230. */
static void g5b_diff(gf32* d, u8* a, u8* b) {
    d[0].v = F32AT(a, 0x19C) - F32AT(b, 0x19C);
    d[1].v = F32AT(a, 0x1A0) - F32AT(b, 0x1A0);
    d[2].v = F32AT(a, 0x1A4) - F32AT(b, 0x1A4);
}

void fn_800C4474(u8* c) {
    u8* foe = DP(u8, U32AT(c, 0x40));
    u8* p;
    gf32 d[3], e[3];

    fn_8001D71C(0);
    p = DP(u8, U32AT(DP(u8, U32AT(DP(u8, U32AT(c, 0x974)), 0x4)), 0x0));
    g5b_diff(d, c, p);
    lbl_80277250.v = fn_80042254(d);
    g5b_diff(d, c, foe);
    lbl_8027724C.v = fn_80042254(d);
    g5b_diff(d, p, c);
    lbl_80277248.v = fn_80042254(d);
    g5b_diff(d, p, foe);
    lbl_80277244.v = fn_80042254(d);
    g5b_diff(d, foe, p);
    lbl_80277240.v = fn_80042254(d);
    g5b_diff(d, foe, c);
    lbl_8027723C.v = fn_80042254(d);
    F32AT(c, 0x97C) = PSVECDistance(c + 0x19C, p + 0x19C);
    d[0].v = F32AT(c, 0x19C);
    d[1].v = F32AT(c, 0x1A0);
    d[2].v = F32AT(c, 0x1A4);
    e[0].v = F32AT(p, 0x19C);
    e[1].v = F32AT(p, 0x1A0);
    e[2].v = F32AT(p, 0x1A4);
    d[1].v = lbl_802798B0.v;
    e[1].v = lbl_802798B0.v;
    lbl_80277230.v = PSVECDistance((u8*)d, (u8*)e); /* vectores BE locales (T5.38) */
}

/* RKO (03/10/26 14:50) — T5.51: 0x800BC6D8 (0x5B/02, cada frame): fases del bloque global g del modo entrenamiento
 * (+0x8: 0 = libre, 5 = en curso). Sin personaje o con el juego en pausa, r2 = 0. Si no, refresca los ángulos
 * (fn_800C4474); con chr+0x130 & 0x80018000 solo cierra (fase 0 → reinicio, r2 = 0; fase 5 sin [seq->reg+0x238] → 0);
 * si no, la fase 0 pasa a 5 (columna +0x20 = 0 si chr+0x128 & 0x38000, si no 3; r2 = ella), y las fases 0/5 vuelven a 0
 * sin [seq->reg+0x238] o con chr+0x128 & 0x38000 (este además pone 0x10). Al final, +0x14 = 0 y +0x1A + 1. */
void fn_800BC6D8(_SEQ_T* seq, SREG_T* r) {
    u32 chr = DP(SREG_T, seq->reg)->r[0x0E];
    u8* g = DP(u8, seq->glob);
    u8* c;
    s16 s;

    if (chr == 0 || lbl_80222FB0.value != 0) {
        r->r[0x2] = 0;
        return;
    }
    c = DP(u8, chr);
    if (U32AT(c, 0x130) & 0x80018000) {
        fn_800C4474(c);
        s = (s16)U16AT(g, 0x8);
        if (s == 5) {
            if (U32AT(DP(u8, seq->reg), 0x238) == 0) U16AT(g, 0x8) = 0;
        } else if (s == 0) {
            U16AT(g, 0x1A) = 0;
            U32AT(g, 0x0) = U32AT(g, 0x0) & ~0x80u;
            U16AT(g, 0x8) = 0;
            U32AT(g, 0x14) = 0;
            r->r[0x2] = 0;
        }
        return;
    }
    fn_800C4474(c);
    s = (s16)U16AT(g, 0x8);
    if (s == 0) {
        U16AT(g, 0x8) = 5;
        U16AT(g, 0x20) = (U32AT(c, 0x128) & 0x38000) ? 0 : 3;
        U32AT(g, 0x0) = U32AT(g, 0x0) | 0x10;
        U32AT(g, 0x0) = U32AT(g, 0x0) & ~0x8u;
        U32AT(g, 0x0) = U32AT(g, 0x0) & 0xFFDFFEFDu;
        r->r[0x2] = (s16)U16AT(g, 0x20);
    }
    if (s == 0 || s == 5) {
        if (U32AT(DP(u8, seq->reg), 0x238) == 0) U16AT(g, 0x8) = 0;
        if (U32AT(c, 0x128) & 0x38000) {
            U32AT(g, 0x0) = U32AT(g, 0x0) | 0x10;
            U16AT(g, 0x8) = 0;
        }
    }
    U32AT(g, 0x14) = 0;
    U16AT(g, 0x1A) = (u16)((s16)U16AT(g, 0x1A) + 1);
}

/* RKO (10/10/26 13:26) — T5.59: ¿|c+0x1A0 − b+0x174| ≥ |c+0x1E0 + (c+0x1A0 + c+0x1DC)|? (0x5C/0x18 y 0x38): fadds/fsubs en
 * simple y fabs en línea (no fn_8007A6F4 como 0x26/0x98); fcmpo + cror eq,gt,eq: con un NaN, 0. Los NaN solo llegan a la
 * comparación, así que el orden de los operandos de las sumas (frA) no cambia el resultado. */
static s32 g5c_high(u8* c, u8* b) {
    f32 y = F32AT(c, 0x1A0);
    f32 top = F32AT(c, 0x1E0) + (f32)(y + F32AT(c, 0x1DC));
    f32 h = y - F32AT(b, 0x174);

    return __builtin_fabsf(h) >= __builtin_fabsf(top);
}

/* RKO (10/10/26 13:26) — T5.59: grupo 0x5C entero (0x800BE9EC, 0x11C4 B), escrito desde el asm de G4NJDA: las consultas
 * de estado (0x00-0x3F → r15, sin operandos) y las esperas (0x40-0x59; el hilo cede, pc 0, mientras se cumpla la
 * condición) de 0x26/0x80-0xBF y 0x26/0x40-0x59, pero sobre el compañero del personaje del script (p = [[chr+0x974]+8]+0:
 * 0x00-0x1F y 0x40-0x49) y el del rival (q = [[foe+0x974]+8]+0, foe = chr+0x40: 0x20-0x3F y 0x50-0x59). Sin compañero,
 * las consultas dan 0 y las esperas siguen (pc + 1). Mismas tablas (g26_state, g26_wait) salvo:
 *   - 0x18/0x38 (g5c_high): 0x18 resta la +0x174 del personaje, no la del compañero; 0x38, la del compañero del rival;
 *   - 0x35: bit de signo de +0x128 del compañero del rival y 0x4000 en +0x148 del **rival** (r7 en el asm);
 *   - 0x45/0x55: nada (pc + 1).
 * 0x4A-0x4F y > 0x59: el asm devuelve el mismo pc. El asm calcula p y q antes del switch (para todos los subopcodes):
 * lee chr+0x40 antes de comprobar chr y no comprueba [chr+0x974] ni [foe+0x974]; aquí igual. */
seqw* seq_opcode_group_5C(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    u8* chr = DP(u8, DP(SREG_T, seq->reg)->r[0x0E]);
    u8* foe = DP(u8, U32AT(chr, 0x40));
    u8* p = NULL;
    u8* q = NULL;
    u32 sub = (SEQ_W(pc) >> 16) & 0xFF;
    u32 n;
    u8* c;

    if (chr != NULL) {
        n = U32AT(DP(u8, U32AT(chr, 0x974)), 0x8);
        if (n != 0) p = DP(u8, U32AT(DP(u8, n), 0x0));
    }
    if (foe != NULL) {
        n = U32AT(DP(u8, U32AT(foe, 0x974)), 0x8);
        if (n != 0) q = DP(u8, U32AT(DP(u8, n), 0x0));
    }
    if (sub <= 0x3F) { /* 0x800BEA7C-0x800BF8B8: consultas */
        c = sub < 0x20 ? p : q;
        if (c == NULL) r->r[0x15] = 0;
        else if ((sub & 0x1F) == 0x18) r->r[0x15] = (U32AT(c, 0x128) & 0x8000) ? g5c_high(c, sub < 0x20 ? chr : c) : 0;
        else if (sub == 0x35) r->r[0x15] = (U32AT(c, 0x128) & 0x80000000) && (U32AT(foe, 0x148) & 0x4000);
        else r->r[0x15] = g26_state(c, sub & 0x1F);
        return pc + 1;
    }
    if ((sub >= 0x40 && sub <= 0x49) || (sub >= 0x50 && sub <= 0x59)) { /* 0x800BF8B8-0x800BFB94: esperas */
        if ((sub & 0xF) == 5) return pc + 1; /* 0x45/0x55 */
        c = sub < 0x50 ? p : q;
        if (c == NULL) return pc + 1;
        return g26_wait(c, sub & 0xF) ? NULL : pc + 1;
    }
    SEQ_CASE_UNIMPL(pc); /* 0x4A-0x4F y > 0x59: el asm devuelve el mismo pc */
}

/* RKO (03/10/26 14:50) — T5.51: |360/0x10000·a − 360/0x10000·b| en grados (fmuls/fsubs en simple) plegado a 0-180 */
static f32 g5b_ang(s32 a, s32 b) {
    f32 x = __builtin_fabsf((f32)(PPC_FMULS(lbl_8027989C.v, (f32)a) - PPC_FMULS(lbl_8027989C.v, (f32)b)));

    if (x >= lbl_80279898.v) x = lbl_80279894.v - x;
    return x;
}

/* RKO (03/10/26 14:50) — T5.51: grupo 0x5B entero (0x800BFBB0, 0x6D8 B), escrito desde el asm de G4NJDA: consultas del
 * modo entrenamiento sobre el personaje, su rival y su compañero ([[chr+0x974]+4]+0) con los ángulos y distancias que
 * deja fn_800C4474 (0x02, cada frame). Subopcodes 0x00-0x02, 0x10-0x15, 0x40 y 0x80-0x83; el resto devuelve el mismo pc. */
#define G5B_MATE(c) DP(u8, U32AT(DP(u8, U32AT(DP(u8, U32AT(c, 0x974)), 0x4)), 0x0))

seqw* seq_opcode_group_5B(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    u32 op = SEQ_W(pc);
    seqw* a;

    switch ((op >> 16) & 0xFF) {
    case 0x00: { /* 0x800BFC6C: bloque global: si tiene 0x10, alterna 0x8 (r15 = 1 al ponerlo, -1 al quitarlo) y quita 0x10 */
        u8* g = DP(u8, seq->glob);
        u32 f = U32AT(g, 0x0);

        if (f & 0x10) {
            if (!(f & 0x8)) {
                U32AT(g, 0x0) = f | 0x8;
                r->r[0x15] = 1;
            } else {
                U32AT(g, 0x0) = f & ~0x8u;
                r->r[0x15] = -1;
            }
            U32AT(g, 0x0) = U32AT(g, 0x0) & ~0x10u;
        } else {
            r->r[0x15] = 0;
        }
        pc += 1;
        break;
    }
    case 0x01: { /* 0x800BFCC4: salto de tres vías según el signo de r15: a script + pc[1] (> 0), pc[2] (0) o pc[3] (< 0);
                  * un desplazamiento 0 (o una dirección 0) sigue en pc + 4 */
        s32 v = r->r[0x15];
        u32 off = v > 0 ? SEQ_W(pc + 1) : v < 0 ? SEQ_W(pc + 3) : SEQ_W(pc + 2);
        u32 n = off != 0 ? (u32)DP(SREG_T, seq->reg)->r[SG_SEQ + 8] + off : 0;

        return n != 0 ? DP(seqw, n) : pc + 4;
    }
    case 0x02: /* 0x800BFD44 */
        fn_800BC6D8(seq, r);
        pc += 1;
        break;
    case 0x10: /* 0x800BFD50: distancia XZ al compañero (lbl_80277230) frente a 0.1·a → 1, -1 o 0 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        r->r[0x15] = g26_cmp_eps(lbl_80277230.v, g26_tenth(a));
        break;
    case 0x11: /* 0x800BFDB8: r15 = 1 si el ángulo entre (compañero → rival) y (personaje → compañero) ≥ a grados */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        r->r[0x15] = g5b_ang(lbl_80277244.v, lbl_80277250.v) >= ((gf32*)a)->v ? 1 : 0;
        break;
    case 0x12: /* 0x800BFE5C: consume un operando */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        break;
    case 0x13: { /* 0x800BFE70: chr+0x1C4 frente a 0.1·a → 1, -1 o 0 */
        u8* chr = G26_CHR();

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        r->r[0x15] = g26_cmp_eps(F32AT(chr, 0x1C4), g26_tenth(a));
        break;
    }
    case 0x14: { /* 0x800BFED8: r15 = 100 − (s32)(100·compañero+0x260 / chr+0x27C) − (u16)op */
        u8* chr = G26_CHR();
        s32 d = S32AT(chr, 0x27C);
        s32 n = S32AT(G5B_MATE(chr), 0x260);
        f32 q = (f32)(PPC_FMULS(lbl_802798F4.v, (f32)n) / (f32)d);

        pc += 1;
        r->r[0x15] = (s32)((0x64u - (u32)PPC_FCTIWZ(q)) - (op & 0xFFFF));
        break;
    }
    case 0x15: { /* 0x800BFF4C: r13 = r15 = compañero en combate (bit de signo de +0x128) */
        s32 v = (U32AT(G5B_MATE(G26_CHR()), 0x128) & 0x80000000) ? 1 : 0;

        r->r[0x13] = v;
        r->r[0x15] = v;
        pc += 1;
        break;
    }
    case 0x40: /* 0x800BFF88: nada */
        pc += 1;
        break;
    case 0x80: { /* 0x800BFF90: con el ángulo rival→compañero menos rival→personaje (plegado a ±180) mayor que (u16)op
                  * grados, r15 = su signo (invertido si chr+0x3BE tiene 0x100); si no, 0 */
        f32 s = PPC_FMULS(lbl_8027989C.v, (f32)(s32)((u32)lbl_80277240.v - (u32)lbl_8027723C.v));
        f32 x = __builtin_fabsf(s);
        u8* chr;

        if (x >= lbl_80279898.v) {
            s = -s;
            x = lbl_80279894.v - x;
        }
        if (x > (f32)(SEQ_W(pc) & 0xFFFF)) { /* ble: con un NaN, 0 */
            chr = G26_CHR();
            if (U16AT(chr, 0x3BE) & 0x100) r->r[0x15] = s < lbl_802798B0.v ? 1 : -1; /* bge: NaN → -1 */
            else r->r[0x15] = s < lbl_802798B0.v ? -1 : 1;
        } else {
            r->r[0x15] = 0;
        }
        pc += 1;
        break;
    }
    case 0x81: /* 0x800C0070: r15 = 1 si el ángulo entre (rival → personaje) y (rival → compañero) ≥ a grados */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        r->r[0x15] = g5b_ang(lbl_8027723C.v, lbl_80277240.v) >= ((gf32*)a)->v ? 1 : 0;
        break;
    case 0x82: { /* 0x800C0114: r15 = chr+0x1C4 < compañero+0x1C4 */
        u8* chr = G26_CHR();

        r->r[0x15] = F32AT(chr, 0x1C4) < F32AT(G5B_MATE(chr), 0x1C4) ? 1 : 0; /* bge: NaN → 0 */
        pc += 1;
        break;
    }
    case 0x83: { /* 0x800C014C: como 0x80 con el umbral max((u16)op − chr+0x1C4 / 1.5, (u32)pc[1]) (≤ → 0); pc + 2 */
        f32 s = PPC_FMULS(lbl_8027989C.v, (f32)(s32)((u32)lbl_80277240.v - (u32)lbl_8027723C.v));
        f32 x = __builtin_fabsf(s);
        u8* chr = G26_CHR();
        f32 dz, lim;

        if (x >= lbl_80279898.v) x = lbl_80279894.v - x;
        dz = F32AT(chr, 0x1C4) / lbl_802798F8.v;
        lim = (f32)(SEQ_W(pc) & 0xFFFF) - dz;
        if (lim < (f32)SEQ_W(pc + 1)) lim = (f32)SEQ_W(pc + 1); /* bge: con un NaN se queda */
        if (x <= lim) {
            r->r[0x15] = 0;
        } else if (U16AT(chr, 0x3BE) & 0x100) {
            r->r[0x15] = s < lbl_802798B0.v ? 1 : -1;
        } else {
            r->r[0x15] = s < lbl_802798B0.v ? -1 : 1;
        }
        pc += 2;
        break;
    }
    default: /* el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}

/* RKO (09/10/26 20:06) — T5.57: grupo 0x44 entero (0x800C4688, 0x944 B), escrito desde el asm de G4NJDA: estadísticas y
 * desbloqueos de la partida guardada (save_data.c). 0x00 suma una estadística (tabla a de 0-8, personaje *b); 0x01 marca o
 * consulta una de las 16 familias de desbloqueos (familia y acción en las dos palabras tras el operando; las consultas →
 * r19/r21); 0x02-0x04 sin operandos. Subopcodes > 4: el asm devuelve el mismo pc. Los callees sin C del port son stubs
 * enteros (ninguno devuelve float). */
void stats_update_total_special_jutsu_kos(s32 n, void* c);
void stats_update_longest_combo(s32 n, void* c);
void stats_update_fastest_win_time(s32 n);
void stats_update_total_projectiles_thrown(s32 n, void* c);
void stats_update_total_num_of_throws(s32 n, void* c);
void stats_update_total_throw_cancel_rate(s32 n, void* c);
void stats_update_total_num_of_sidesteps(s32 n, void* c);
void stats_update_total_num_of_sub_jutsu(s32 n, void* c);
void save_update_total_matches(s32 n);   /* suma n a +0x20 (tope 999999); el asm solo le pasa r3 */
void get_all_unlocks(void);
u32 main_menu_show_unlock(void);
u32 unlock_checks(void);
/* familias de 0x44/01 (save_data.c): marcar (campo |= m) y consultar (campo & m); las de 0x0A-0x0D, por número de bit
 * (marcar, quitar con andc y consultar) */
void fn_8000B0D4(u32 m);
void fn_8000B0BC(u32 m);
u32 fn_8000B0A8(u32 m);
u32 fn_8000B094(u32 m);
void fn_8000B07C(u32 m);
void fn_8000B064(u32 m);
void fn_8000B04C(u32 m);
u32 fn_8000B038(u32 m);
u32 fn_8000B024(u32 m);
u32 fn_8000B010(u32 m);
void fn_8000AF00(u32 m);
void fn_8000AEE8(u32 m);
u32 fn_8000AED4(u32 m);
u32 fn_8000AEC0(u32 m);
void set_options_unlocked(u32 m);
void fn_8000AE38(u32 m);
u32 get_options_unlocked(u32 m);
u32 fn_8000AE10(u32 m);
void set_chr_unlocked_1(u32 m);
void set_chr_unlocked_2(u32 m);
u32 get_chr_unlocked_1(u32 m);
u32 get_chr_unlocked_2(u32 m);
void fn_8000ADA0(u32 m);
void fn_8000AD88(u32 m);
u32 get_stg_unlocked(u32 m);
u32 fn_8000AD60(u32 m);
void fn_8000AD48(u32 m);
void fn_8000AD30(u32 m);
void fn_8000AD18(u32 m);
u32 fn_8000AD04(u32 m);
u32 fn_8000ACF0(u32 m);
u32 fn_8000ACDC(u32 m);
void set_chr_file_1(u32 m);
void set_chr_file_2(u32 m);
u32 get_chr_file_1(u32 m);
u32 get_chr_file_2(u32 m);
void set_voice_samples_1(u32 m);
void set_voice_samples_2(u32 m);
u32 get_voice_samples_1(u32 m);
u32 get_voice_samples_2(u32 m);
void fn_8000AC14(u32 m);
void fn_8000ABFC(u32 m);
u32 fn_8000ABE8(u32 m);
u32 fn_8000ABD4(u32 m);
void fn_8000AB1C(s32 k);
void fn_8000AAE8(s32 k);
u32 fn_8000AAB8(s32 k);
void fn_8000AA2C(s32 k);
void fn_8000A9F8(s32 k);
u32 mission_mode_check_data(s32 k);
void fn_8000A994(s32 k);
void fn_8000A960(s32 k);
u32 fn_8000A930(s32 k);
void fn_8000A8FC(s32 k);
void fn_8000A8C8(s32 k);
u32 fn_8000A898(s32 k);
void fn_8000ABBC(u32 m);
u32 fn_8000ABA8(u32 m);
void fn_8000AEA8(u32 m);
void fn_8000AE90(u32 m);
u32 fn_8000AE7C(u32 m);
u32 fn_8000AE68(u32 m);

seqw* seq_opcode_group_44(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* 0x800C46D8: estadística *a (cmplwi: > 8 nada) del personaje *b; 0x02 no lee b y 0x08 suma *b partidas */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        switch (SEQ_W(a)) {
        case 0: stats_update_total_special_jutsu_kos(1, DP(void, SEQ_W(b))); break;
        case 1: stats_update_longest_combo(1, DP(void, SEQ_W(b))); break;
        case 2: stats_update_fastest_win_time(1); break;
        case 3: stats_update_total_projectiles_thrown(1, DP(void, SEQ_W(b))); break;
        case 4: stats_update_total_num_of_throws(1, DP(void, SEQ_W(b))); break;
        case 5: stats_update_total_throw_cancel_rate(1, DP(void, SEQ_W(b))); break;
        case 6: stats_update_total_num_of_sidesteps(1, DP(void, SEQ_W(b))); break;
        case 7: stats_update_total_num_of_sub_jutsu(1, DP(void, SEQ_W(b))); break;
        case 8: save_update_total_matches((s32)SEQ_W(b)); break;
        }
        break;
    case 0x01: { /* 0x800C47BC: familia pc[0] (cmplwi: > 15 nada) y acción (s32)pc[1] tras el operando a; marcar o quitar
                  * (sin resultado) o consultar (→ r19/r21) con *a; una acción fuera de rango no hace nada. pc + 2 */
        s32 k;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        switch (SEQ_W(pc)) {
        case 0x0: /* 0x800C47F0 */
            k = (s32)SEQ_W(pc + 1);
            if (k == 0) fn_8000B0D4(SEQ_W(a));
            else if (k == 1) fn_8000B0BC(SEQ_W(a));
            else if (k == 2) RES(fn_8000B0A8(SEQ_W(a)));
            else if (k == 3) RES(fn_8000B094(SEQ_W(a)));
            break;
        case 0x1: /* 0x800C486C: 0-2 marcar, 3-5 consultar */
            k = (s32)SEQ_W(pc + 1);
            if (k == 0) fn_8000B07C(SEQ_W(a));
            else if (k == 1) fn_8000B064(SEQ_W(a));
            else if (k == 2) fn_8000B04C(SEQ_W(a));
            else if (k == 3) RES(fn_8000B038(SEQ_W(a)));
            else if (k == 4) RES(fn_8000B024(SEQ_W(a)));
            else if (k == 5) RES(fn_8000B010(SEQ_W(a)));
            break;
        case 0x2: /* 0x800C491C: +0x114/+0x118 */
            k = (s32)SEQ_W(pc + 1);
            if (k == 0) fn_8000AF00(SEQ_W(a));
            else if (k == 1) fn_8000AEE8(SEQ_W(a));
            else if (k == 2) RES(fn_8000AED4(SEQ_W(a)));
            else if (k == 3) RES(fn_8000AEC0(SEQ_W(a)));
            break;
        case 0x3: /* 0x800C4998: opciones (+0x124/+0x128) */
            k = (s32)SEQ_W(pc + 1);
            if (k == 0) set_options_unlocked(SEQ_W(a));
            else if (k == 1) fn_8000AE38(SEQ_W(a));
            else if (k == 2) RES(get_options_unlocked(SEQ_W(a)));
            else if (k == 3) RES(fn_8000AE10(SEQ_W(a)));
            break;
        case 0x4: /* 0x800C4A14: personajes (+0x12C/+0x130) */
            k = (s32)SEQ_W(pc + 1);
            if (k == 0) set_chr_unlocked_1(SEQ_W(a));
            else if (k == 1) set_chr_unlocked_2(SEQ_W(a));
            else if (k == 2) RES(get_chr_unlocked_1(SEQ_W(a)));
            else if (k == 3) RES(get_chr_unlocked_2(SEQ_W(a)));
            break;
        case 0x5: /* 0x800C4A90: escenarios (+0x134/+0x138) */
            k = (s32)SEQ_W(pc + 1);
            if (k == 0) fn_8000ADA0(SEQ_W(a));
            else if (k == 1) fn_8000AD88(SEQ_W(a));
            else if (k == 2) RES(get_stg_unlocked(SEQ_W(a)));
            else if (k == 3) RES(fn_8000AD60(SEQ_W(a)));
            break;
        case 0x6: /* 0x800C4B0C: +0x13C/+0x140/+0x144; 0-2 marcar, 3-5 consultar */
            k = (s32)SEQ_W(pc + 1);
            if (k == 0) fn_8000AD48(SEQ_W(a));
            else if (k == 1) fn_8000AD30(SEQ_W(a));
            else if (k == 2) fn_8000AD18(SEQ_W(a));
            else if (k == 3) RES(fn_8000AD04(SEQ_W(a)));
            else if (k == 4) RES(fn_8000ACF0(SEQ_W(a)));
            else if (k == 5) RES(fn_8000ACDC(SEQ_W(a)));
            break;
        case 0x7: /* 0x800C4BBC: ficheros de personaje */
            k = (s32)SEQ_W(pc + 1);
            if (k == 0) set_chr_file_1(SEQ_W(a));
            else if (k == 1) set_chr_file_2(SEQ_W(a));
            else if (k == 2) RES(get_chr_file_1(SEQ_W(a)));
            else if (k == 3) RES(get_chr_file_2(SEQ_W(a)));
            break;
        case 0x8: /* 0x800C4C38: voces */
            k = (s32)SEQ_W(pc + 1);
            if (k == 0) set_voice_samples_1(SEQ_W(a));
            else if (k == 1) set_voice_samples_2(SEQ_W(a));
            else if (k == 2) RES(get_voice_samples_1(SEQ_W(a)));
            else if (k == 3) RES(get_voice_samples_2(SEQ_W(a)));
            break;
        case 0x9: /* 0x800C4CB4 */
            k = (s32)SEQ_W(pc + 1);
            if (k == 0) fn_8000AC14(SEQ_W(a));
            else if (k == 1) fn_8000ABFC(SEQ_W(a));
            else if (k == 2) RES(fn_8000ABE8(SEQ_W(a)));
            else if (k == 3) RES(fn_8000ABD4(SEQ_W(a)));
            break;
        case 0xA: /* 0x800C4D30: bitset por número de bit (+0x40): 0 marcar, 1 quitar, 2 consultar */
            k = (s32)SEQ_W(pc + 1);
            if (k == 0) fn_8000AB1C((s32)SEQ_W(a));
            else if (k == 1) fn_8000AAE8((s32)SEQ_W(a));
            else if (k == 2) RES(fn_8000AAB8((s32)SEQ_W(a)));
            break;
        case 0xB: /* 0x800C4D90: misiones (+0x70), ídem */
            k = (s32)SEQ_W(pc + 1);
            if (k == 0) fn_8000AA2C((s32)SEQ_W(a));
            else if (k == 1) fn_8000A9F8((s32)SEQ_W(a));
            else if (k == 2) RES(mission_mode_check_data((s32)SEQ_W(a)));
            break;
        case 0xC: /* 0x800C4DF0: +0xA0, ídem */
            k = (s32)SEQ_W(pc + 1);
            if (k == 0) fn_8000A994((s32)SEQ_W(a));
            else if (k == 1) fn_8000A960((s32)SEQ_W(a));
            else if (k == 2) RES(fn_8000A930((s32)SEQ_W(a)));
            break;
        case 0xD: /* 0x800C4E50: +0xD0, ídem */
            k = (s32)SEQ_W(pc + 1);
            if (k == 0) fn_8000A8FC((s32)SEQ_W(a));
            else if (k == 1) fn_8000A8C8((s32)SEQ_W(a));
            else if (k == 2) RES(fn_8000A898((s32)SEQ_W(a)));
            break;
        case 0xE: /* 0x800C4EB0: la acción 1 no hace nada */
            k = (s32)SEQ_W(pc + 1);
            if (k == 0) fn_8000ABBC(SEQ_W(a));
            else if (k == 2) RES(fn_8000ABA8(SEQ_W(a)));
            break;
        case 0xF: /* 0x800C4F00: +0x11C/+0x120 */
            k = (s32)SEQ_W(pc + 1);
            if (k == 0) fn_8000AEA8(SEQ_W(a));
            else if (k == 1) fn_8000AE90(SEQ_W(a));
            else if (k == 2) RES(fn_8000AE7C(SEQ_W(a)));
            else if (k == 3) RES(fn_8000AE68(SEQ_W(a)));
            break;
        }
        pc += 2;
        break;
    }
    case 0x02: /* 0x800C4F80 */
        get_all_unlocks();
        pc += 1;
        break;
    case 0x03: /* 0x800C4F8C: ¿hay desbloqueo que anunciar en el menú principal? → r19/r21 */
        RES(main_menu_show_unlock());
        pc += 1;
        break;
    case 0x04: /* 0x800C4FA0: comprobación de desbloqueos → r19/r21 */
        RES(unlock_checks());
        pc += 1;
        break;
    default: /* > 4: el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}

/* grupo 0x43: 0-1 consultas (→ r19/r21), 2 y 4 sin operandos (→ r19/r21), 3 y 5 órdenes de dos operandos. Los
 * callees (0x800D0DC0-0x800D117C) son de objetos del escenario y aún no tienen TU. */
s32 fn_800D1160(void);          /* el asm le pasa (a, b), que no lee */
s32 fn_800D10E8(u32 a);         /* el asm le pasa también b, que no lee */
s32 fn_800D0EF4(void);
void fn_800D0E24(u32 a, u32 b);
s32 fn_800D0E68(void);
void fn_800D0DC0(u32 a, u32 b);

seqw* seq_opcode_group_43(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc); /* el asm lee *a y *b para pasarlos, sin uso */
        RES(fn_800D1160());
        break;
    case 1:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(fn_800D10E8(SEQ_W(a)));
        break;
    case 2:
        RES(fn_800D0EF4());
        pc += 1;
        break;
    case 3: {
        u32 vb, va;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        vb = SEQ_W(b);
        va = SEQ_W(a);
        fn_800D0E24(va, vb);
        break;
    }
    case 4:
        RES(fn_800D0E68());
        pc += 1;
        break;
    case 5: {
        u32 vb, va;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        vb = SEQ_W(b);
        va = SEQ_W(a);
        fn_800D0DC0(va, vb);
        break;
    }
    default: /* > 5: el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}
#endif
