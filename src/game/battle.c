/* RKO (27/09/26 14:46) — RKO (27/09/26 14:46) — T5.35: game/battle.c (G4NJDA): combate: daño, multiplicadores, curación, chakra, KO. SG4JDA engancha damage_multiplier+0x9C (C2) → MatchingFor(G4NJDA). En el DOL, su asm original; en el port, C. */
/* RKO (30/09/26 22:43) — T5.45: el trozo acaba ahora en 0x80040094 (antes 0x8003F8F8) e incluye fn_8003F8F8 … fn_8003FFE0 (11 funciones, InitUnused entre ellas; sin parches de SCON4 en ese tramo): llega hasta chr_file.c. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void GLIB_DPrintf();
void HSD_CObjGetInvViewingMtxPtr();
void HSD_LObjSetColor();
void HSD_LObjSetPosition();
void HSD_Rand();
void MATH_atan2();
void PSMTXMultVec();
void PSVECMag();
void TskFree();
void TskSendMsg();
void TskSetPrevMalloc();
void damage_rumble_if_not_cpu();
void fn_8001D71C();
void fn_8001E990();
void fn_80034808();
void fn_8004189C();
void fn_80041B18();
void fn_80041FC0();
void fn_8004F234();
void fn_8004F2D8();
void fn_8006AE58();
void fn_8006B114();
void fn_8006B5AC();
void fn_8006BB4C();
void fn_8006BBF0();
void fn_800D091C();
void fn_8010D864();
void fn_80113088();
void fn_801130D0();
void fn_801132AC();
void fn_8011376C();
void fn_8011B300();
void fn_8011B47C();
void fn_801D7D88();
void fn_801D7E68();
void fn_801D8520();
void fn_801D8E20();
void fn_801D8E70();
extern u8 jumptable_80208708[];
extern u8 jumptable_80208738[];
extern u8 jumptable_80208768[];
extern u8 jumptable_802087B4[];
extern u8 lbl_801FE768[];
extern u8 lbl_80222FB0[];
extern u8 lbl_802231E8[];
extern u8 lbl_802233A8[];
extern u8 lbl_8022342C[];
extern u8 lbl_802261D8[];
extern u8 lbl_80228F28[];
extern u8 lbl_8027703C[4];
extern u8 lbl_80277AC2[1];
extern const gf32 lbl_8027873C;
extern const gf32 lbl_80278760;
extern const gf32 lbl_80278764;
extern const gf64 lbl_80278768;
extern const gf32 lbl_80278770;
extern const gf32 lbl_80278784;
extern const gf32 lbl_80278788;
extern const gf32 lbl_80278798;
extern const gf32 lbl_802787A4;
extern const gf32 lbl_802787AC;
extern const gf32 lbl_802787BC;
extern const gf64 lbl_802787D8;
extern const gf64 lbl_802787E0;
extern const gf64 lbl_802787E8;
extern const gf32 lbl_802787F0;
extern const gf32 lbl_802787F4;
extern const gf32 lbl_802787F8;
extern const gf32 lbl_802787FC;
extern const gf32 lbl_80278800;
extern const gf32 lbl_80278804;
extern const gf32 lbl_80278808;
extern const gf32 lbl_8027880C;
extern const gf32 lbl_80278810;
extern const gf32 lbl_80278814;
extern const gf32 lbl_80278818;
extern const gf32 lbl_8027881C;
extern const gf32 lbl_80278820;
extern const gf32 lbl_80278824;
extern const gf32 lbl_80278828;
extern const gf32 lbl_8027882C;
extern const gf32 lbl_80278830;
extern const gf32 lbl_80278834;
extern const gf32 lbl_80278838;
extern const gf32 lbl_8027883C;
extern const gf32 lbl_80278840;
extern const gf32 lbl_80278844;
extern const gf32 lbl_80278848;
extern const gf64 lbl_80278850;
extern const gf64 lbl_80278858;
extern const gf32 lbl_80278860;
extern const gf64 lbl_80278868;
extern const gf64 lbl_80278870;
extern const gf32 lbl_80278878;
extern const gf64 lbl_80278880;
extern const gf64 lbl_80278888;
extern const gf32 lbl_80278890;
extern const gf32 lbl_80278894;
extern const gf64 lbl_80278898;
extern const gf32 lbl_802788A0;
extern const gf32 lbl_802788A4;
extern const gf32 lbl_802788A8;
extern const gf64 lbl_802788B0;
extern const gf32 lbl_802788B8;
extern const gf32 lbl_802788BC;
extern const gf64 lbl_802788C0;
void memcpy();
void set_rumble();
void show_atk_hit_gfx();
void show_chakra_point_atk_hit_gfx();
void show_character_specific_2_gfx();
void show_character_specific_gfx();
void slow_slice_hit_gfx();
void sound_queue_add();
void stats_update_longest_combo();
void stats_update_total_special_jutsu_kos();
void tsunade_confusion_logic();
void unused_8();
void damage_stuff();
void fn_8003C5F8();
void fn_8003C6B8();
void fn_8003C6E4();
void fn_8003C7DC();
void fn_8003CA2C();
void fn_8003CA74();
void fn_8003CB3C();
void fn_8003CD00();
void fn_8003CE10();
void create_hitbox();
void fn_8003D2D4();
void fn_8003D548();
void fn_8003D6CC();
void fn_8003D700();
void fn_8003D744();
void counter_hit_check();
void fn_8003DA84();
void fn_8003DC28();
void fn_8003DD34();
void fn_8003DDB0();
void fn_8003DE2C();
void calculate_air_fall_1();
void calculate_air_fall_2();
void fn_8003E10C();
void fn_8003E1B8();
void damage_multiplier();
void fn_8003E3A8();
void heal_chr();
void calculate_new_chakra();
void damage_handler();
void guard_break_check();
void guard_meter_add();
void fn_8003F1EC();
void chakra_meter_add();
void fn_8003F4D4();
void is_chakra_negative();
void fn_8003F54C();
void chr_reset_health_block_chakra();
void chr_reset_health_chakra();
void fn_8003F8F8();
void fn_8003F9BC();
void fn_8003FA7C();
void fn_8003FB70();
void fn_8003FCA8();
void fn_8003FDE8();
void fn_8003FE44();
void fn_8003FE78();
void fn_8003FF30();
void InitUnused();
void fn_8003FFE0();

asm void damage_stuff() {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    stw r0, 0x84(r1)
    stmw r14, 0x38(r1)
    mr r16, r3
    mr r17, r4
    mr r21, r5
    mr r14, r6
    mr r18, r7
    addi r20, r16, 0x164
    addi r19, r16, 0x166
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_8003A3A4
    lwz r3, 0x974(r16)
    cmplwi r3, 0x0
    beq lbl_8003A3A4
    lwz r3, 0x4(r3)
    lwz r3, 0x0(r3)
    addi r20, r3, 0x164
    addi r19, r3, 0x166
lbl_8003A3A4:
    lwz r0, 0x154(r16)
    lwz r23, 0x140(r17)
    rlwinm. r0, r0, 0, 25, 25
    lwz r0, 0x14c(r16)
    lwz r22, 0x144(r17)
    lwz r26, 0x138(r16)
    lwz r25, 0x13c(r16)
    stw r0, 0x28(r1)
    beq lbl_8003A3E8
    mr r0, r26
    rlwinm r26, r26, 0, 29, 26
    rlwinm r0, r0, 0, 29, 26
    stw r0, 0x138(r16)
    ori r26, r26, 0x20
    lwz r0, 0x138(r16)
    ori r0, r0, 0x20
    stw r0, 0x138(r16)
lbl_8003A3E8:
    mr r3, r16
    mr r4, r17
    li r5, 0x1
    bl fn_8004189C
    mr r31, r3
    mr r3, r17
    mr r4, r16
    li r5, 0x1
    bl fn_8004189C
    mr r4, r3
    mr r3, r17
    bl fn_80041FC0
    lwz r0, 0x2bc(r16)
    mr r15, r3
    lwz r3, 0x2c8(r16)
    mullw r4, r0, r21
    lwz r0, 0x29c(r16)
    srawi r4, r4, 7
    mullw r3, r3, r21
    addze r30, r4
    srawi r3, r3, 7
    addze r29, r3
    mullw r0, r0, r21
    cmpw r29, r30
    srawi r0, r0, 7
    addze r28, r0
    bne lbl_8003A458
    li r29, -0x1
lbl_8003A458:
    lwz r4, 0x8cc(r16)
    mr r3, r17
    bl fn_8003C6B8
    rlwinm. r4, r26, 0, 25, 25
    beq lbl_8003A474
    oris r23, r23, 0x1
    b lbl_8003A498
lbl_8003A474:
    rlwinm. r0, r26, 0, 23, 23
    beq lbl_8003A484
    oris r23, r23, 0x4
    b lbl_8003A498
lbl_8003A484:
    rlwinm. r0, r26, 0, 24, 24
    beq lbl_8003A494
    oris r23, r23, 0x2
    b lbl_8003A498
lbl_8003A494:
    oris r23, r23, 0x2
lbl_8003A498:
    lwz r0, 0x14c(r17)
    li r21, 0x0
    li r24, 0x0
    li r27, 0x0
    rlwinm. r0, r0, 0, 27, 27
    li r5, 0x0
    beq lbl_8003A4BC
    li r5, 0x0
    b lbl_8003A4D4
lbl_8003A4BC:
    srawi r3, r15, 31
    xor r0, r3, r15
    subf r0, r3, r0
    cmpwi r0, 0x3555
    ble lbl_8003A4D4
    li r5, 0x1
lbl_8003A4D4:
    lwz r0, 0x128(r17)
    andis. r3, r0, 0x10c0
    bne lbl_8003A4F0
    lwz r6, 0x154(r17)
    rlwinm. r6, r6, 0, 4, 4
    beq lbl_8003A4F0
    li r5, 0x1
lbl_8003A4F0:
    rlwinm. r6, r26, 0, 17, 17
    beq lbl_8003A544
    rlwinm. r6, r0, 0, 9, 9
    bne lbl_8003A544
    cmpwi r5, 0x0
    bne lbl_8003A7E0
    lwz r6, 0x12c(r17)
    clrlwi. r6, r6, 31
    beq lbl_8003A7E0
    lwz r6, 0x154(r17)
    rlwinm. r6, r6, 0, 16, 16
    bne lbl_8003A52C
    lwz r6, 0x854(r17)
    rlwinm. r6, r6, 0, 18, 18
    beq lbl_8003A7E0
lbl_8003A52C:
    lwz r6, 0x140(r17)
    rlwinm. r6, r6, 0, 30, 30
    beq lbl_8003A544
    lwz r6, 0x14c(r17)
    rlwinm. r6, r6, 0, 27, 27
    beq lbl_8003A7E0
lbl_8003A544:
    cmpwi r5, 0x0
    bne lbl_8003A570
    lwz r5, 0x12c(r17)
    clrlwi. r5, r5, 31
    beq lbl_8003A570
    lwz r5, 0x140(r17)
    rlwinm. r5, r5, 0, 30, 30
    beq lbl_8003A594
    lwz r5, 0x14c(r17)
    rlwinm. r5, r5, 0, 27, 27
    bne lbl_8003A594
lbl_8003A570:
    lwz r5, 0x12c(r17)
    andis. r5, r5, 0x4200
    or. r3, r5, r3
    beq lbl_8003A7E0
    lwz r3, 0x95c(r17)
    cmplwi r3, 0x0
    beq lbl_8003A7E0
    cmplw r16, r3
    beq lbl_8003A7E0
lbl_8003A594:
    andis. r3, r0, 0x9000
    addis r0, r3, 0x7000
    cmplwi r0, 0x0
    bne lbl_8003A5BC
    lwz r0, 0x138(r17)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_8003A5BC
    lwz r0, 0x13c(r16)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_8003A7E0
lbl_8003A5BC:
    lwz r0, 0x12c(r17)
    rlwinm. r5, r0, 0, 5, 5
    bne lbl_8003A7E0
    cmplwi r4, 0x0
    beq lbl_8003A5D8
    lis r27, 0x4200
    b lbl_8003A5F4
lbl_8003A5D8:
    rlwinm. r4, r26, 0, 24, 24
    beq lbl_8003A5E8
    lis r27, 0x4200
    b lbl_8003A5F4
lbl_8003A5E8:
    rlwinm. r4, r26, 0, 23, 23
    beq lbl_8003A5F4
    lis r27, 0x4200
lbl_8003A5F4:
    rlwinm. r15, r26, 0, 14, 14
    beq lbl_8003A600
    ori r27, r27, 0x4
lbl_8003A600:
    addis r3, r3, 0x7000
    cmplwi r3, 0x0
    beq lbl_8003A7E0
    lwz r3, 0x138(r16)
    rlwinm. r4, r3, 0, 30, 30
    beq lbl_8003A630
    lwz r4, 0x854(r17)
    rlwinm. r4, r4, 0, 18, 18
    bne lbl_8003A7E0
    lwz r4, 0x154(r17)
    rlwinm. r4, r4, 0, 16, 16
    bne lbl_8003A7E0
lbl_8003A630:
    lwz r4, 0x1c(r17)
    cmpwi r4, 0x11
    beq lbl_8003A7E0
    bge lbl_8003A64C
    cmpwi r4, 0xa
    beq lbl_8003A654
    b lbl_8003A740
lbl_8003A64C:
    cmpwi r4, 0x13
    bge lbl_8003A740
lbl_8003A654:
    cmplwi r15, 0x0
    bne lbl_8003A740
    rlwinm. r0, r0, 0, 24, 24
    bne lbl_8003A740
    cmpwi r4, 0xa
    bne lbl_8003A678
    lwz r0, 0x148(r17)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8003A7E0
lbl_8003A678:
    cmpwi r4, 0x12
    bne lbl_8003A740
    rlwinm r0, r3, 0, 26, 28
    cmpwi r0, 0x10
    beq lbl_8003A6DC
    bge lbl_8003A69C
    cmpwi r0, 0x8
    beq lbl_8003A6A8
    b lbl_8003A740
lbl_8003A69C:
    cmpwi r0, 0x20
    beq lbl_8003A710
    b lbl_8003A740
lbl_8003A6A8:
    xoris r3, r28, 0x8000
    lis r0, 0x4330
    stw r3, 0x1c(r1)
    lfd f2, lbl_80278768(r2)
    stw r0, 0x18(r1)
    lfd f0, lbl_802787D8(r2)
    lfd f1, 0x18(r1)
    fsub f1, f1, f2
    fmul f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r28, 0x24(r1)
    b lbl_8003A740
lbl_8003A6DC:
    xoris r3, r28, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278768(r2)
    stw r0, 0x20(r1)
    lfd f0, lbl_802787E0(r2)
    lfd f1, 0x20(r1)
    fsub f1, f1, f2
    fdiv f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r28, 0x1c(r1)
    b lbl_8003A740
lbl_8003A710:
    xoris r3, r28, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278768(r2)
    stw r0, 0x20(r1)
    lfd f0, lbl_802787E8(r2)
    lfd f1, 0x20(r1)
    fsub f1, f1, f2
    fdiv f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r28, 0x1c(r1)
lbl_8003A740:
    neg r0, r28
    mr r3, r16
    mulli r7, r0, 0xf
    mr r4, r17
    mr r5, r18
    mr r6, r30
    bl guard_break_check
    cmpwi r3, 0x0
    bne lbl_8003A7E0
    lis r3, 0xbe00
    cmplwi r15, 0x0
    subi r0, r3, 0x5
    and r27, r27, r0
    beq lbl_8003A79C
    andis. r0, r26, 0x421
    beq lbl_8003A79C
    li r29, 0x0
    oris r23, r23, 0x10
    cmpwi r29, 0x0
    li r30, 0x0
    bne lbl_8003A7E0
    li r29, -0x1
    b lbl_8003A7E0
lbl_8003A79C:
    rlwinm. r0, r26, 0, 3, 3
    beq lbl_8003A7C8
    srawi r0, r30, 3
    oris r23, r23, 0x10
    addze r30, r0
    srawi r0, r29, 3
    addze r29, r0
    cmpw r29, r30
    bne lbl_8003A7E0
    li r29, -0x1
    b lbl_8003A7E0
lbl_8003A7C8:
    li r29, 0x0
    oris r23, r23, 0x10
    cmpwi r29, 0x0
    li r30, 0x0
    bne lbl_8003A7E0
    li r29, -0x1
lbl_8003A7E0:
    cmplwi r27, 0x0
    bne lbl_8003BADC
    lwz r0, 0x2c0(r16)
    stw r0, 0x88c(r17)
    lwz r3, 0x1b0(r16)
    lwz r0, 0x2b8(r16)
    add r0, r3, r0
    slwi r0, r0, 16
    srawi r0, r0, 16
    stw r0, 0x890(r17)
    lwz r0, 0x888(r16)
    cmpwi r0, -0x1
    beq lbl_8003A820
    stw r0, 0x870(r16)
    lwz r0, 0x888(r16)
    stw r0, 0x870(r17)
lbl_8003A820:
    lwz r0, 0x0(r17)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_8003A880
    lwz r0, 0x12c(r17)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_8003A864
    lha r3, 0x0(r20)
    cmpwi r3, 0xff
    bge lbl_8003A84C
    addi r0, r3, 0x1
    sth r0, 0x0(r20)
lbl_8003A84C:
    lha r3, 0x0(r20)
    mr r4, r16
    lha r0, 0x0(r19)
    add r3, r3, r0
    bl stats_update_longest_combo
    b lbl_8003A880
lbl_8003A864:
    li r0, 0x1
    mr r4, r16
    sth r0, 0x0(r20)
    lha r3, 0x0(r20)
    lha r0, 0x0(r19)
    add r3, r3, r0
    bl stats_update_longest_combo
lbl_8003A880:
    lha r0, 0x0(r20)
    stw r0, 0x894(r17)
    lha r4, 0x0(r20)
    cmpwi r4, 0x1
    ble lbl_8003AD70
    lwz r0, 0x14c(r16)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_8003AAFC
    cmplwi r4, 0xb
    bgt lbl_8003AAC8
    lis r3, jumptable_80208738@ha
    slwi r0, r4, 2
    addi r3, r3, jumptable_80208738@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    xoris r3, r30, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278768(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_802787AC(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r30, 0x1c(r1)
    b lbl_8003AD54
    xoris r3, r30, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278768(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_802787F0(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r30, 0x1c(r1)
    b lbl_8003AD54
    xoris r3, r30, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278768(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_802787F4(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r30, 0x1c(r1)
    b lbl_8003AD54
    xoris r3, r30, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278768(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_802787F8(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r30, 0x1c(r1)
    b lbl_8003AD54
    xoris r3, r30, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278768(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_80278760(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r30, 0x1c(r1)
    b lbl_8003AD54
    xoris r3, r30, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278768(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_80278784(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r30, 0x1c(r1)
    b lbl_8003AD54
    xoris r3, r30, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278768(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_802787FC(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r30, 0x1c(r1)
    b lbl_8003AD54
    xoris r3, r30, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278768(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_80278800(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r30, 0x1c(r1)
    b lbl_8003AD54
    xoris r3, r30, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278768(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_80278804(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r30, 0x1c(r1)
    b lbl_8003AD54
    xoris r3, r30, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278768(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_80278800(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r30, 0x1c(r1)
    b lbl_8003AD54
lbl_8003AAC8:
    xoris r3, r30, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278768(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_80278808(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r30, 0x1c(r1)
    b lbl_8003AD54
lbl_8003AAFC:
    cmplwi r4, 0xb
    bgt lbl_8003AD24
    lis r3, jumptable_80208708@ha
    slwi r0, r4, 2
    addi r3, r3, jumptable_80208708@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    xoris r3, r30, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278768(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_8027880C(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r30, 0x1c(r1)
    b lbl_8003AD54
    xoris r3, r30, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278768(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_802787AC(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r30, 0x1c(r1)
    b lbl_8003AD54
    xoris r3, r30, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278768(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_80278810(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r30, 0x1c(r1)
    b lbl_8003AD54
    xoris r3, r30, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278768(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_802787F0(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r30, 0x1c(r1)
    b lbl_8003AD54
    xoris r3, r30, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278768(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_80278788(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r30, 0x1c(r1)
    b lbl_8003AD54
    xoris r3, r30, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278768(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_802787F4(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r30, 0x1c(r1)
    b lbl_8003AD54
    xoris r3, r30, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278768(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_80278814(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r30, 0x1c(r1)
    b lbl_8003AD54
    xoris r3, r30, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278768(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_802787F8(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r30, 0x1c(r1)
    b lbl_8003AD54
    xoris r3, r30, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278768(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_80278818(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r30, 0x1c(r1)
    b lbl_8003AD54
    xoris r3, r30, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278768(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_80278760(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r30, 0x1c(r1)
    b lbl_8003AD54
lbl_8003AD24:
    xoris r3, r30, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278768(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_80278760(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r30, 0x1c(r1)
lbl_8003AD54:
    cmpwi r30, 0x1
    bge lbl_8003AD60
    li r30, 0x1
lbl_8003AD60:
    lwz r0, 0x2cc(r16)
    add r0, r0, r30
    stw r0, 0x2cc(r16)
    b lbl_8003AD78
lbl_8003AD70:
    lwz r0, 0x2bc(r16)
    stw r0, 0x2cc(r16)
lbl_8003AD78:
    lwz r3, 0x138(r16)
    lis r27, 0x2400
    rlwinm. r0, r3, 0, 14, 14
    beq lbl_8003AE68
    rlwinm r0, r3, 0, 26, 28
    cmpwi r0, 0x10
    beq lbl_8003ADDC
    bge lbl_8003ADA4
    cmpwi r0, 0x8
    beq lbl_8003ADB0
    b lbl_8003AF4C
lbl_8003ADA4:
    cmpwi r0, 0x20
    beq lbl_8003AE38
    b lbl_8003AF4C
lbl_8003ADB0:
    lwz r0, 0x134(r16)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8003ADC8
    lwz r3, 0x858(r16)
    li r4, -0x1
    bl fn_8001E990
lbl_8003ADC8:
    lfs f1, lbl_8027881C(r2)
    lfs f0, lbl_80278820(r2)
    stfs f1, 0x1f4(r17)
    stfs f0, 0x1f8(r17)
    b lbl_8003AF4C
lbl_8003ADDC:
    lwz r0, 0x134(r16)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8003AE24
    lwz r3, 0x858(r16)
    lis r0, 0x4330
    stw r0, 0x20(r1)
    li r4, -0x1
    xoris r0, r3, 0x8000
    lfd f1, lbl_80278768(r2)
    stw r0, 0x24(r1)
    lfs f2, lbl_80278824(r2)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r3, 0x1c(r1)
    bl fn_8001E990
lbl_8003AE24:
    lfs f1, lbl_8027881C(r2)
    lfs f0, lbl_80278820(r2)
    stfs f1, 0x1f4(r17)
    stfs f0, 0x1f8(r17)
    b lbl_8003AF4C
lbl_8003AE38:
    lwz r0, 0x134(r16)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8003AE54
    lwz r0, 0x858(r16)
    li r4, -0x1
    slwi r3, r0, 1
    bl fn_8001E990
lbl_8003AE54:
    lfs f1, lbl_8027881C(r2)
    lfs f0, lbl_80278820(r2)
    stfs f1, 0x1f4(r17)
    stfs f0, 0x1f8(r17)
    b lbl_8003AF4C
lbl_8003AE68:
    rlwinm r0, r3, 0, 26, 28
    cmpwi r0, 0x10
    beq lbl_8003AEC8
    bge lbl_8003AE84
    cmpwi r0, 0x8
    beq lbl_8003AE90
    b lbl_8003AF4C
lbl_8003AE84:
    cmpwi r0, 0x20
    beq lbl_8003AF24
    b lbl_8003AF4C
lbl_8003AE90:
    lwz r0, 0x134(r16)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8003AEB4
    lwz r3, 0x858(r16)
    li r4, -0x1
    srwi r0, r3, 31
    add r0, r0, r3
    srawi r3, r0, 1
    bl fn_8001E990
lbl_8003AEB4:
    lfs f1, lbl_80278828(r2)
    lfs f0, lbl_802787BC(r2)
    stfs f1, 0x1f4(r17)
    stfs f0, 0x1f8(r17)
    b lbl_8003AF4C
lbl_8003AEC8:
    lwz r0, 0x134(r16)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8003AF10
    lwz r3, 0x858(r16)
    lis r0, 0x4330
    stw r0, 0x20(r1)
    li r4, -0x1
    xoris r0, r3, 0x8000
    lfd f2, lbl_80278768(r2)
    stw r0, 0x24(r1)
    lfs f0, lbl_80278760(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r3, 0x1c(r1)
    bl fn_8001E990
lbl_8003AF10:
    lfs f1, lbl_80278828(r2)
    lfs f0, lbl_802787BC(r2)
    stfs f1, 0x1f4(r17)
    stfs f0, 0x1f8(r17)
    b lbl_8003AF4C
lbl_8003AF24:
    lwz r0, 0x134(r16)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8003AF3C
    lwz r3, 0x858(r16)
    li r4, -0x1
    bl fn_8001E990
lbl_8003AF3C:
    lfs f1, lbl_80278828(r2)
    lfs f0, lbl_802787BC(r2)
    stfs f1, 0x1f4(r17)
    stfs f0, 0x1f8(r17)
lbl_8003AF4C:
    cmpwi r30, 0x1
    bge lbl_8003AF58
    li r30, 0x1
lbl_8003AF58:
    mr r3, r17
    mr r4, r30
    bl damage_multiplier
    mr r3, r16
    mr r4, r17
    mr r5, r30
    li r6, 0x0
    bl fn_8003D744
    cmpwi r29, -0x1
    bne lbl_8003B024
    lwz r3, 0x138(r16)
    rlwinm. r0, r3, 0, 14, 14
    beq lbl_8003AFD8
    rlwinm r0, r3, 0, 26, 28
    cmpwi r0, 0x10
    beq lbl_8003AFC0
    bge lbl_8003AFA8
    cmpwi r0, 0x8
    beq lbl_8003AFB4
    b lbl_8003B03C
lbl_8003AFA8:
    cmpwi r0, 0x20
    beq lbl_8003AFCC
    b lbl_8003B03C
lbl_8003AFB4:
    li r0, 0x13
    stw r0, 0x2e4(r17)
    b lbl_8003B03C
lbl_8003AFC0:
    li r0, 0x17
    stw r0, 0x2e4(r17)
    b lbl_8003B03C
lbl_8003AFCC:
    li r0, 0x1c
    stw r0, 0x2e4(r17)
    b lbl_8003B03C
lbl_8003AFD8:
    rlwinm r0, r3, 0, 26, 28
    cmpwi r0, 0x10
    beq lbl_8003B00C
    bge lbl_8003AFF4
    cmpwi r0, 0x8
    beq lbl_8003B000
    b lbl_8003B03C
lbl_8003AFF4:
    cmpwi r0, 0x20
    beq lbl_8003B018
    b lbl_8003B03C
lbl_8003B000:
    li r0, 0x10
    stw r0, 0x2e4(r17)
    b lbl_8003B03C
lbl_8003B00C:
    li r0, 0x13
    stw r0, 0x2e4(r17)
    b lbl_8003B03C
lbl_8003B018:
    li r0, 0x17
    stw r0, 0x2e4(r17)
    b lbl_8003B03C
lbl_8003B024:
    stw r29, 0x2e4(r17)
    lwz r0, 0x2e4(r17)
    cmpwi r0, 0x10
    bge lbl_8003B03C
    li r0, 0x10
    stw r0, 0x2e4(r17)
lbl_8003B03C:
    lwz r0, 0x138(r16)
    rlwinm r0, r0, 0, 26, 28
    cmpwi r0, 0x10
    beq lbl_8003B06C
    bge lbl_8003B05C
    cmpwi r0, 0x8
    beq lbl_8003B064
    b lbl_8003B064
lbl_8003B05C:
    cmpwi r0, 0x20
    beq lbl_8003B074
lbl_8003B064:
    ori r23, r23, 0x10
    b lbl_8003B078
lbl_8003B06C:
    ori r23, r23, 0x20
    b lbl_8003B078
lbl_8003B074:
    ori r23, r23, 0x40
lbl_8003B078:
    rlwinm. r0, r25, 0, 28, 28
    beq lbl_8003B084
    ori r22, r22, 0x8
lbl_8003B084:
    lwz r3, 0x128(r17)
    rlwinm. r4, r3, 0, 20, 20
    bne lbl_8003B0A4
    andis. r0, r3, 0x803
    beq lbl_8003B0A4
    oris r23, r23, 0x20
    ori r23, r23, 0x80
    b lbl_8003B5CC
lbl_8003B0A4:
    cmplwi r4, 0x0
    bne lbl_8003B0B8
    lwz r0, 0x12c(r17)
    rlwinm. r0, r0, 0, 13, 13
    beq lbl_8003B2A4
lbl_8003B0B8:
    rlwinm. r0, r23, 0, 11, 11
    beq lbl_8003B0E0
    rlwinm. r0, r26, 0, 5, 5
    bne lbl_8003B0D8
    rlwinm. r0, r26, 0, 15, 15
    bne lbl_8003B0D8
    rlwinm. r0, r26, 0, 10, 10
    beq lbl_8003B5CC
lbl_8003B0D8:
    ori r23, r23, 0x80
    b lbl_8003B5CC
lbl_8003B0E0:
    rlwinm. r0, r25, 0, 22, 22
    rlwinm r23, r23, 0, 12, 10
    beq lbl_8003B108
    lwz r0, 0x854(r17)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8003B5CC
    oris r23, r23, 0x8
    ori r22, r22, 0x80
    ori r23, r23, 0x80
    b lbl_8003B5CC
lbl_8003B108:
    rlwinm. r0, r26, 0, 12, 12
    beq lbl_8003B130
    rlwinm. r0, r3, 0, 24, 24
    beq lbl_8003B124
    oris r23, r23, 0x8
    ori r23, r23, 0x880
    b lbl_8003B5CC
lbl_8003B124:
    oris r23, r23, 0x8
    ori r23, r23, 0x180
    b lbl_8003B5CC
lbl_8003B130:
    rlwinm. r0, r26, 0, 5, 5
    beq lbl_8003B144
    oris r23, r23, 0x8
    ori r23, r23, 0x4080
    b lbl_8003B5CC
lbl_8003B144:
    rlwinm. r0, r26, 0, 15, 15
    beq lbl_8003B158
    oris r23, r23, 0x808
    ori r23, r23, 0x80
    b lbl_8003B5CC
lbl_8003B158:
    rlwinm. r0, r26, 0, 7, 7
    beq lbl_8003B16C
    oris r23, r23, 0x8
    ori r23, r23, 0x2080
    b lbl_8003B5CC
lbl_8003B16C:
    rlwinm. r0, r26, 0, 10, 10
    beq lbl_8003B180
    oris r23, r23, 0x8
    ori r23, r23, 0x480
    b lbl_8003B5CC
lbl_8003B180:
    rlwinm. r0, r26, 0, 11, 11
    beq lbl_8003B194
    oris r23, r23, 0x8
    ori r23, r23, 0x880
    b lbl_8003B5CC
lbl_8003B194:
    rlwinm. r0, r26, 0, 9, 9
    beq lbl_8003B1A8
    oris r23, r23, 0x8
    ori r23, r23, 0x880
    b lbl_8003B5CC
lbl_8003B1A8:
    rlwinm. r0, r25, 0, 18, 18
    beq lbl_8003B1C8
    lwz r0, 0x854(r17)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8003B5CC
    oris r23, r23, 0x8
    ori r23, r23, 0x880
    b lbl_8003B5CC
lbl_8003B1C8:
    clrlwi. r0, r25, 31
    beq lbl_8003B1EC
    lwz r0, 0x854(r17)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8003B5CC
    oris r23, r23, 0x8
    ori r22, r22, 0x1
    ori r23, r23, 0x80
    b lbl_8003B5CC
lbl_8003B1EC:
    rlwinm. r0, r25, 0, 25, 25
    beq lbl_8003B20C
    lwz r0, 0x854(r17)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8003B5CC
    oris r23, r23, 0x8
    ori r23, r23, 0x880
    b lbl_8003B5CC
lbl_8003B20C:
    rlwinm. r0, r25, 0, 30, 30
    beq lbl_8003B230
    lwz r0, 0x854(r17)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8003B5CC
    oris r23, r23, 0x8
    ori r22, r22, 0x2
    ori r23, r23, 0x80
    b lbl_8003B5CC
lbl_8003B230:
    rlwinm. r0, r25, 0, 29, 29
    beq lbl_8003B254
    lwz r0, 0x854(r17)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8003B5CC
    oris r23, r23, 0x8
    ori r22, r22, 0x4
    ori r23, r23, 0x80
    b lbl_8003B5CC
lbl_8003B254:
    rlwinm. r0, r25, 0, 23, 23
    beq lbl_8003B278
    lwz r0, 0x854(r17)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8003B5CC
    oris r23, r23, 0x8
    ori r22, r22, 0x40
    ori r23, r23, 0x80
    b lbl_8003B5CC
lbl_8003B278:
    rlwinm. r0, r25, 0, 20, 20
    beq lbl_8003B298
    lwz r0, 0x854(r17)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8003B5CC
    oris r23, r23, 0x8
    ori r23, r23, 0x880
    b lbl_8003B5CC
lbl_8003B298:
    oris r23, r23, 0x8
    ori r23, r23, 0x880
    b lbl_8003B5CC
lbl_8003B2A4:
    rlwinm. r0, r3, 0, 23, 23
    bne lbl_8003B2B4
    clrrwi. r0, r23, 31
    beq lbl_8003B3F0
lbl_8003B2B4:
    lfs f0, lbl_80278770(r2)
    rlwinm. r0, r25, 0, 22, 22
    stfs f0, 0x1dc(r17)
    stfs f0, 0x1e0(r17)
    beq lbl_8003B2D8
    oris r23, r23, 0x8
    ori r22, r22, 0x80
    ori r23, r23, 0x80
    b lbl_8003B5CC
lbl_8003B2D8:
    rlwinm. r0, r26, 0, 12, 12
    beq lbl_8003B2EC
    oris r23, r23, 0x8
    ori r23, r23, 0x180
    b lbl_8003B5CC
lbl_8003B2EC:
    rlwinm. r0, r26, 0, 5, 5
    beq lbl_8003B300
    oris r23, r23, 0x8
    ori r23, r23, 0x4080
    b lbl_8003B5CC
lbl_8003B300:
    rlwinm. r0, r26, 0, 15, 15
    beq lbl_8003B314
    oris r23, r23, 0x808
    ori r23, r23, 0x80
    b lbl_8003B5CC
lbl_8003B314:
    rlwinm. r0, r26, 0, 7, 7
    beq lbl_8003B328
    oris r23, r23, 0x8
    ori r23, r23, 0x2080
    b lbl_8003B5CC
lbl_8003B328:
    rlwinm. r0, r26, 0, 10, 10
    beq lbl_8003B33C
    oris r23, r23, 0x8
    ori r23, r23, 0x480
    b lbl_8003B5CC
lbl_8003B33C:
    rlwinm. r0, r26, 0, 11, 11
    beq lbl_8003B350
    oris r23, r23, 0x8
    ori r23, r23, 0x880
    b lbl_8003B5CC
lbl_8003B350:
    rlwinm. r0, r26, 0, 9, 9
    beq lbl_8003B364
    oris r23, r23, 0x8
    ori r23, r23, 0x880
    b lbl_8003B5CC
lbl_8003B364:
    rlwinm. r0, r25, 0, 18, 18
    beq lbl_8003B378
    oris r23, r23, 0x8
    ori r23, r23, 0x80
    b lbl_8003B5CC
lbl_8003B378:
    clrlwi. r0, r25, 31
    beq lbl_8003B38C
    oris r23, r23, 0x8
    ori r23, r23, 0x880
    b lbl_8003B5CC
lbl_8003B38C:
    rlwinm. r0, r25, 0, 25, 25
    beq lbl_8003B3A0
    oris r23, r23, 0x8
    ori r23, r23, 0x880
    b lbl_8003B5CC
lbl_8003B3A0:
    rlwinm. r0, r25, 0, 30, 30
    beq lbl_8003B3B4
    oris r23, r23, 0x8
    ori r23, r23, 0x880
    b lbl_8003B5CC
lbl_8003B3B4:
    rlwinm. r0, r25, 0, 29, 29
    beq lbl_8003B3C8
    oris r23, r23, 0x8
    ori r23, r23, 0x880
    b lbl_8003B5CC
lbl_8003B3C8:
    rlwinm. r0, r25, 0, 23, 23
    beq lbl_8003B3DC
    oris r23, r23, 0x8
    ori r23, r23, 0x880
    b lbl_8003B5CC
lbl_8003B3DC:
    rlwinm. r0, r25, 0, 20, 20
    beq lbl_8003B5CC
    oris r23, r23, 0x8
    ori r23, r23, 0x880
    b lbl_8003B5CC
lbl_8003B3F0:
    lfs f0, lbl_80278770(r2)
    rlwinm. r0, r25, 0, 22, 22
    stfs f0, 0x1dc(r17)
    stfs f0, 0x1e0(r17)
    beq lbl_8003B41C
    lwz r0, 0x854(r17)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8003B5CC
    ori r23, r23, 0x80
    ori r22, r22, 0x80
    b lbl_8003B5CC
lbl_8003B41C:
    rlwinm. r0, r26, 0, 12, 12
    beq lbl_8003B42C
    ori r23, r23, 0x180
    b lbl_8003B5CC
lbl_8003B42C:
    rlwinm. r0, r26, 0, 5, 5
    beq lbl_8003B440
    oris r23, r23, 0x8
    ori r23, r23, 0x4080
    b lbl_8003B5CC
lbl_8003B440:
    rlwinm. r0, r26, 0, 15, 15
    beq lbl_8003B454
    oris r23, r23, 0x808
    ori r23, r23, 0x80
    b lbl_8003B5CC
lbl_8003B454:
    rlwinm. r0, r26, 0, 7, 7
    beq lbl_8003B468
    oris r23, r23, 0x8
    ori r23, r23, 0x2080
    b lbl_8003B5CC
lbl_8003B468:
    rlwinm. r0, r26, 0, 10, 10
    beq lbl_8003B47C
    oris r23, r23, 0x8
    ori r23, r23, 0x480
    b lbl_8003B5CC
lbl_8003B47C:
    rlwinm. r0, r26, 0, 11, 11
    beq lbl_8003B48C
    ori r23, r23, 0x280
    b lbl_8003B5CC
lbl_8003B48C:
    rlwinm. r0, r26, 0, 8, 8
    beq lbl_8003B49C
    ori r23, r23, 0x1080
    b lbl_8003B5CC
lbl_8003B49C:
    rlwinm. r0, r26, 0, 9, 9
    beq lbl_8003B4C4
    rlwinm. r0, r23, 0, 12, 12
    beq lbl_8003B4B8
    oris r23, r23, 0x8
    ori r23, r23, 0x180
    b lbl_8003B5CC
lbl_8003B4B8:
    oris r23, r23, 0x8
    ori r23, r23, 0x880
    b lbl_8003B5CC
lbl_8003B4C4:
    rlwinm. r0, r25, 0, 18, 18
    beq lbl_8003B4D8
    ori r23, r23, 0x80
    ori r22, r22, 0x200
    b lbl_8003B5CC
lbl_8003B4D8:
    clrlwi. r0, r25, 31
    beq lbl_8003B4F8
    lwz r0, 0x854(r17)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8003B5CC
    ori r23, r23, 0x80
    ori r22, r22, 0x1
    b lbl_8003B5CC
lbl_8003B4F8:
    rlwinm. r0, r25, 0, 25, 25
    beq lbl_8003B518
    lwz r0, 0x854(r17)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8003B5CC
    ori r23, r23, 0x80
    ori r22, r22, 0x20
    b lbl_8003B5CC
lbl_8003B518:
    rlwinm. r0, r25, 0, 30, 30
    beq lbl_8003B538
    lwz r0, 0x854(r17)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8003B5CC
    ori r23, r23, 0x80
    ori r22, r22, 0x2
    b lbl_8003B5CC
lbl_8003B538:
    rlwinm. r0, r25, 0, 29, 29
    beq lbl_8003B558
    lwz r0, 0x854(r17)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8003B5CC
    ori r23, r23, 0x80
    ori r22, r22, 0x4
    b lbl_8003B5CC
lbl_8003B558:
    rlwinm. r0, r25, 0, 23, 23
    beq lbl_8003B578
    lwz r0, 0x854(r17)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8003B5CC
    ori r23, r23, 0x80
    ori r22, r22, 0x100
    b lbl_8003B5CC
lbl_8003B578:
    rlwinm. r0, r25, 0, 20, 20
    beq lbl_8003B5A4
    lwz r0, 0x854(r17)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8003B5CC
    lwz r0, 0x1c(r17)
    cmpwi r0, 0xf
    beq lbl_8003B5CC
    ori r23, r23, 0x80
    ori r22, r22, 0x100
    b lbl_8003B5CC
lbl_8003B5A4:
    rlwinm. r0, r26, 0, 19, 19
    beq lbl_8003B5CC
    lwz r0, 0x128(r17)
    rlwinm. r0, r0, 0, 14, 15
    beq lbl_8003B5CC
    lwz r0, 0x12c(r17)
    rlwinm. r0, r0, 0, 24, 24
    bne lbl_8003B5CC
    oris r23, r23, 0x20
    ori r23, r23, 0x80
lbl_8003B5CC:
    rlwinm. r0, r23, 0, 11, 11
    beq lbl_8003B5E0
    lis r3, 0xf800
    subi r0, r3, 0x6401
    and r23, r23, r0
lbl_8003B5E0:
    lwz r3, 0x138(r16)
    rlwinm. r0, r3, 0, 20, 20
    bne lbl_8003B5F8
    andi. r0, r3, 0x802
    cmplwi r0, 0x802
    bne lbl_8003B724
lbl_8003B5F8:
    li r0, -0x1
    stw r0, 0x15c(r16)
    lwz r0, 0x854(r17)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8003B720
    lwz r0, 0x148(r16)
    oris r0, r0, 0x800
    stw r0, 0x148(r16)
    lwz r0, 0x148(r17)
    oris r0, r0, 0x800
    ori r0, r0, 0x200
    stw r0, 0x148(r17)
    lwz r0, 0x130(r17)
    oris r0, r0, 0x4000
    ori r0, r0, 0x4
    stw r0, 0x130(r17)
    stw r17, 0x964(r16)
    stw r16, 0x968(r17)
    lwz r0, 0x0(r16)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_8003B678
    lwz r0, 0x150(r16)
    rlwinm. r0, r0, 0, 13, 13
    beq lbl_8003B678
    lwz r3, 0x974(r16)
    lwz r4, 0x4(r3)
    cmplwi r4, 0x0
    beq lbl_8003B678
    lwz r3, 0x0(r4)
    stw r17, 0x964(r3)
    lwz r0, 0x0(r4)
    stw r0, 0x968(r17)
lbl_8003B678:
    lwz r0, 0x0(r16)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_8003B69C
    lwz r3, 0x974(r16)
    lwz r3, 0x8(r3)
    cmplwi r3, 0x0
    beq lbl_8003B69C
    lwz r3, 0x0(r3)
    stw r17, 0x964(r3)
lbl_8003B69C:
    lwz r0, 0x14c(r16)
    rlwinm. r0, r0, 0, 13, 14
    beq lbl_8003B724
    lwz r3, 0x970(r16)
    lwz r5, 0xc(r3)
    b lbl_8003B714
lbl_8003B6B4:
    lwz r3, 0x0(r5)
    cmplw r3, r16
    beq lbl_8003B710
    lwz r4, 0x0(r3)
    rlwinm. r0, r4, 0, 7, 7
    bne lbl_8003B710
    rlwinm. r0, r4, 0, 27, 27
    bne lbl_8003B710
    lwz r0, 0x148(r3)
    oris r0, r0, 0x800
    stw r0, 0x148(r3)
    lwz r3, 0x0(r5)
    stw r17, 0x964(r3)
    lwz r3, 0x0(r5)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_8003B710
    lwz r3, 0x974(r3)
    lwz r3, 0x8(r3)
    cmplwi r3, 0x0
    beq lbl_8003B710
    lwz r3, 0x0(r3)
    stw r17, 0x964(r3)
lbl_8003B710:
    lwz r5, 0xc(r5)
lbl_8003B714:
    cmplwi r5, 0x0
    bne lbl_8003B6B4
    b lbl_8003B724
lbl_8003B720:
    ori r24, r24, 0x20
lbl_8003B724:
    lwz r0, 0x138(r16)
    andi. r0, r0, 0x802
    beq lbl_8003B734
    oris r23, r23, 0x100
lbl_8003B734:
    rlwinm. r0, r23, 0, 11, 11
    beq lbl_8003B748
    lis r3, 0xf800
    subi r0, r3, 0x6401
    and r23, r23, r0
lbl_8003B748:
    lwz r4, 0x1b0(r16)
    lis r3, 0x8
    addi r0, r3, 0x80
    add r4, r4, r31
    and r3, r0, r23
    slwi r4, r4, 16
    subis r0, r3, 0x8
    srawi r3, r4, 16
    cmplwi r0, 0x80
    stw r3, 0x1f0(r17)
    bne lbl_8003B7A4
    lwz r0, 0x2c0(r16)
    cmpwi r0, 0x0
    bne lbl_8003B78C
    li r0, 0x4000
    stw r0, 0x2c0(r16)
    b lbl_8003B7A4
lbl_8003B78C:
    lwz r3, 0x1b0(r16)
    lwz r0, 0x2b8(r16)
    add r0, r3, r0
    slwi r0, r0, 16
    srawi r0, r0, 16
    stw r0, 0x1f0(r17)
lbl_8003B7A4:
    lwz r3, 0x138(r16)
    rlwinm. r0, r3, 0, 30, 30
    bne lbl_8003B808
    rlwinm. r0, r3, 0, 18, 18
    bne lbl_8003B808
    lwz r4, 0x2bc(r16)
    lis r0, 0x4330
    stw r0, 0x20(r1)
    mr r3, r16
    mulli r0, r4, 0x3c
    lfd f1, lbl_80278768(r2)
    lfs f2, lbl_80278824(r2)
    xoris r0, r0, 0x8000
    stw r0, 0x24(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r4, 0x1c(r1)
    bl fn_8003F4D4
    lwz r0, 0x2bc(r16)
    mr r3, r16
    mulli r4, r0, 0x3
    bl guard_meter_add
lbl_8003B808:
    lwz r0, 0x14c(r16)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8003B82C
    lwz r0, 0x2bc(r16)
    mr r3, r17
    mulli r0, r0, 0xc8
    neg r4, r0
    bl fn_8003F4D4
    b lbl_8003B88C
lbl_8003B82C:
    lwz r0, 0x0(r17)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_8003B844
    lwz r0, 0x150(r17)
    rlwinm. r0, r0, 0, 30, 30
    bne lbl_8003B88C
lbl_8003B844:
    lwz r4, 0x2bc(r16)
    lis r0, 0x4330
    stw r0, 0x20(r1)
    mr r3, r17
    mulli r0, r4, 0x3c
    lfd f1, lbl_80278768(r2)
    lfs f2, lbl_802787F0(r2)
    lfs f3, lbl_80278824(r2)
    xoris r0, r0, 0x8000
    stw r0, 0x24(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fmuls f0, f3, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r4, 0x1c(r1)
    bl fn_8003F4D4
lbl_8003B88C:
    lwz r0, 0x154(r16)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_8003B8D4
    xoris r3, r30, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    mr r3, r16
    lfd f1, lbl_80278768(r2)
    stw r0, 0x20(r1)
    lfs f2, lbl_80278764(r2)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fneg f0, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r4, 0x1c(r1)
    bl damage_multiplier
lbl_8003B8D4:
    lwz r0, 0x134(r16)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8003B91C
    lwz r0, 0x888(r16)
    cmpwi r0, -0x1
    beq lbl_8003B8FC
    mr r3, r16
    mr r4, r30
    bl fn_8003D700
    b lbl_8003B91C
lbl_8003B8FC:
    lwz r3, 0x138(r16)
    rlwinm. r0, r3, 0, 14, 14
    beq lbl_8003B91C
    andis. r0, r3, 0x48
    bne lbl_8003B91C
    mr r3, r16
    mr r4, r30
    bl fn_8003D700
lbl_8003B91C:
    lwz r0, 0x130(r16)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_8003BA78
    rlwinm. r0, r23, 0, 11, 11
    beq lbl_8003B994
    lwz r5, 0x1f0(r17)
    mr r3, r17
    lwz r6, 0x2c0(r16)
    mr r4, r18
    mr r7, r30
    bl unused_8
    lfs f1, lbl_80278770(r2)
    mr r3, r16
    mr r4, r18
    li r5, 0x14
    fmr f2, f1
    bl fn_801130D0
    lwz r0, 0x14c(r16)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_8003BA78
    lwz r0, 0x1c(r16)
    cmpwi r0, 0x1d
    beq lbl_8003B97C
    b lbl_8003BA78
lbl_8003B97C:
    mr r3, r16
    mr r4, r17
    li r5, 0x6
    li r6, 0x258
    bl tsunade_confusion_logic
    b lbl_8003BA78
lbl_8003B994:
    lwz r0, 0x14c(r16)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_8003BA10
    lwz r0, 0x1c(r16)
    cmpwi r0, 0x1d
    beq lbl_8003B9E0
    bge lbl_8003B9BC
    cmpwi r0, 0xb
    beq lbl_8003B9C8
    b lbl_8003B9F8
lbl_8003B9BC:
    cmpwi r0, 0x28
    beq lbl_8003B9C8
    b lbl_8003B9F8
lbl_8003B9C8:
    mr r3, r16
    mr r4, r17
    mr r5, r18
    mr r6, r30
    bl show_chakra_point_atk_hit_gfx
    b lbl_8003BA78
lbl_8003B9E0:
    mr r3, r16
    mr r4, r17
    li r5, 0x6
    li r6, 0x258
    bl tsunade_confusion_logic
    b lbl_8003BA78
lbl_8003B9F8:
    mr r3, r16
    mr r4, r18
    mr r5, r30
    li r6, 0x1
    bl show_atk_hit_gfx
    b lbl_8003BA78
lbl_8003BA10:
    rlwinm. r0, r25, 0, 21, 21
    beq lbl_8003BA2C
    mr r3, r16
    mr r4, r18
    mr r5, r30
    bl show_character_specific_2_gfx
    b lbl_8003BA78
lbl_8003BA2C:
    rlwinm. r0, r25, 0, 19, 19
    beq lbl_8003BA48
    mr r3, r16
    mr r4, r17
    mr r5, r18
    bl show_character_specific_gfx
    b lbl_8003BA78
lbl_8003BA48:
    rlwinm. r0, r26, 0, 3, 3
    beq lbl_8003BA64
    mr r3, r16
    mr r4, r18
    mr r5, r30
    bl slow_slice_hit_gfx
    b lbl_8003BA78
lbl_8003BA64:
    mr r3, r16
    mr r4, r18
    mr r5, r30
    li r6, 0x1
    bl show_atk_hit_gfx
lbl_8003BA78:
    stw r17, 0x960(r16)
    ori r24, r24, 0x8
    lwz r0, 0x834(r16)
    stw r0, 0x830(r17)
    lwz r0, 0x14c(r16)
    clrlwi. r0, r0, 31
    beq lbl_8003BAA4
    addi r3, r17, 0x988
    addi r4, r16, 0x9a4
    li r5, 0x1c
    bl memcpy
lbl_8003BAA4:
    lwz r0, 0x14c(r16)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_8003C458
    lwz r0, 0x1c(r17)
    cmpwi r0, 0xf
    beq lbl_8003C458
    bl HSD_Rand
    rlwinm r3, r3, 1, 15, 30
    li r0, 0x12c
    srawi r3, r3, 16
    addze r3, r3
    stw r3, 0x2a0(r17)
    stw r0, 0x2a4(r17)
    b lbl_8003C458
lbl_8003BADC:
    lwz r0, 0x138(r16)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_8003BAF0
    li r0, -0x1
    stw r0, 0x15c(r16)
lbl_8003BAF0:
    li r3, 0x1
    li r0, 0x0
    sth r3, 0x0(r20)
    sth r0, 0x0(r19)
    lha r0, 0x0(r20)
    stw r0, 0x894(r17)
    lwz r0, 0x138(r16)
    rlwinm. r0, r0, 0, 3, 3
    beq lbl_8003BB60
    lwz r0, 0x1c(r17)
    cmpwi r0, 0x11
    bne lbl_8003BB40
    srawi r0, r30, 2
    addze r4, r0
    cmpwi r4, 0x1
    bge lbl_8003BB34
    li r4, 0x1
lbl_8003BB34:
    mr r3, r17
    bl damage_multiplier
    b lbl_8003BBC0
lbl_8003BB40:
    srawi r0, r30, 3
    addze r4, r0
    cmpwi r4, 0x1
    bge lbl_8003BB54
    mr r4, r3
lbl_8003BB54:
    mr r3, r17
    bl damage_multiplier
    b lbl_8003BBC0
lbl_8003BB60:
    lwz r0, 0x1c(r16)
    cmpwi r0, 0xd
    beq lbl_8003BB7C
    bge lbl_8003BB98
    cmpwi r0, 0x4
    beq lbl_8003BB7C
    b lbl_8003BB98
lbl_8003BB7C:
    srawi r0, r30, 4
    addze r4, r0
    cmpwi r4, 0x1
    bge lbl_8003BB90
    li r4, 0x1
lbl_8003BB90:
    mr r3, r17
    bl damage_multiplier
lbl_8003BB98:
    lwz r0, 0x1c(r17)
    cmpwi r0, 0x11
    bne lbl_8003BBC0
    srawi r0, r30, 3
    addze r4, r0
    cmpwi r4, 0x1
    bge lbl_8003BBB8
    li r4, 0x1
lbl_8003BBB8:
    mr r3, r17
    bl damage_multiplier
lbl_8003BBC0:
    lwz r0, 0x2c0(r16)
    stw r0, 0x88c(r17)
    lwz r3, 0x1b0(r16)
    lwz r0, 0x2b8(r16)
    add r0, r3, r0
    slwi r0, r0, 16
    srawi r0, r0, 16
    stw r0, 0x890(r17)
    lwz r0, 0x1b0(r16)
    add r0, r0, r31
    slwi r0, r0, 16
    srawi r0, r0, 16
    stw r0, 0x1f0(r17)
    lwz r0, 0x2c0(r16)
    cmpwi r0, 0x0
    bne lbl_8003BC08
    li r0, 0x4000
    stw r0, 0x2c0(r16)
lbl_8003BC08:
    rlwinm. r15, r27, 0, 29, 29
    beq lbl_8003BC78
    lwz r0, 0x138(r16)
    rlwinm r0, r0, 0, 26, 28
    cmpwi r0, 0x10
    beq lbl_8003BC50
    bge lbl_8003BC30
    cmpwi r0, 0x8
    beq lbl_8003BC3C
    b lbl_8003BCDC
lbl_8003BC30:
    cmpwi r0, 0x20
    beq lbl_8003BC64
    b lbl_8003BCDC
lbl_8003BC3C:
    lfs f1, lbl_8027881C(r2)
    lfs f0, lbl_80278820(r2)
    stfs f1, 0x1f4(r17)
    stfs f0, 0x1f8(r17)
    b lbl_8003BCDC
lbl_8003BC50:
    lfs f1, lbl_8027881C(r2)
    lfs f0, lbl_80278820(r2)
    stfs f1, 0x1f4(r17)
    stfs f0, 0x1f8(r17)
    b lbl_8003BCDC
lbl_8003BC64:
    lfs f1, lbl_8027881C(r2)
    lfs f0, lbl_80278820(r2)
    stfs f1, 0x1f4(r17)
    stfs f0, 0x1f8(r17)
    b lbl_8003BCDC
lbl_8003BC78:
    lwz r0, 0x138(r16)
    rlwinm r0, r0, 0, 26, 28
    cmpwi r0, 0x10
    beq lbl_8003BCB8
    bge lbl_8003BC98
    cmpwi r0, 0x8
    beq lbl_8003BCA4
    b lbl_8003BCDC
lbl_8003BC98:
    cmpwi r0, 0x20
    beq lbl_8003BCCC
    b lbl_8003BCDC
lbl_8003BCA4:
    lfs f1, lbl_80278828(r2)
    lfs f0, lbl_802787BC(r2)
    stfs f1, 0x1f4(r17)
    stfs f0, 0x1f8(r17)
    b lbl_8003BCDC
lbl_8003BCB8:
    lfs f1, lbl_8027882C(r2)
    lfs f0, lbl_80278830(r2)
    stfs f1, 0x1f4(r17)
    stfs f0, 0x1f8(r17)
    b lbl_8003BCDC
lbl_8003BCCC:
    lfs f1, lbl_80278834(r2)
    lfs f0, lbl_80278838(r2)
    stfs f1, 0x1f4(r17)
    stfs f0, 0x1f8(r17)
lbl_8003BCDC:
    cmplwi r15, 0x0
    beq lbl_8003BE14
    cmpwi r29, -0x1
    bne lbl_8003BDA4
    lwz r0, 0x128(r17)
    rlwinm. r0, r0, 0, 20, 20
    bne lbl_8003BD04
    lwz r0, 0x12c(r17)
    rlwinm. r0, r0, 0, 13, 13
    beq lbl_8003BD54
lbl_8003BD04:
    lwz r0, 0x138(r16)
    rlwinm r0, r0, 0, 26, 28
    cmpwi r0, 0x10
    beq lbl_8003BD3C
    bge lbl_8003BD24
    cmpwi r0, 0x8
    beq lbl_8003BD30
    b lbl_8003BDA8
lbl_8003BD24:
    cmpwi r0, 0x20
    beq lbl_8003BD48
    b lbl_8003BDA8
lbl_8003BD30:
    li r0, 0x12
    stw r0, 0x2d8(r17)
    b lbl_8003BDA8
lbl_8003BD3C:
    li r0, 0x16
    stw r0, 0x2d8(r17)
    b lbl_8003BDA8
lbl_8003BD48:
    li r0, 0x1b
    stw r0, 0x2d8(r17)
    b lbl_8003BDA8
lbl_8003BD54:
    lwz r0, 0x138(r16)
    rlwinm r0, r0, 0, 26, 28
    cmpwi r0, 0x10
    beq lbl_8003BD8C
    bge lbl_8003BD74
    cmpwi r0, 0x8
    beq lbl_8003BD80
    b lbl_8003BDA8
lbl_8003BD74:
    cmpwi r0, 0x20
    beq lbl_8003BD98
    b lbl_8003BDA8
lbl_8003BD80:
    li r0, 0x12
    stw r0, 0x2d8(r17)
    b lbl_8003BDA8
lbl_8003BD8C:
    li r0, 0x16
    stw r0, 0x2d8(r17)
    b lbl_8003BDA8
lbl_8003BD98:
    li r0, 0x1b
    stw r0, 0x2d8(r17)
    b lbl_8003BDA8
lbl_8003BDA4:
    stw r29, 0x2d8(r17)
lbl_8003BDA8:
    lwz r0, 0x134(r17)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_8003BDDC
    lwz r0, 0x138(r16)
    rlwinm. r0, r0, 0, 3, 3
    bne lbl_8003BDDC
    lwz r4, 0x2d8(r17)
    mr r3, r17
    srwi r0, r4, 31
    add r0, r0, r4
    srawi r4, r0, 1
    addi r4, r4, 0x5
    bl fn_8003D6CC
lbl_8003BDDC:
    lwz r0, 0x2d8(r17)
    cmpwi r0, 0x10
    bge lbl_8003BDF4
    li r0, 0x10
    stw r0, 0x2d8(r17)
    b lbl_8003BE04
lbl_8003BDF4:
    cmpwi r0, 0x78
    ble lbl_8003BE04
    li r0, 0x78
    stw r0, 0x2d8(r17)
lbl_8003BE04:
    lwz r3, 0x2d8(r17)
    subi r0, r3, 0x10
    stw r0, 0x2d8(r17)
    b lbl_8003BF40
lbl_8003BE14:
    cmpwi r29, -0x1
    bne lbl_8003BED4
    lwz r0, 0x128(r17)
    rlwinm. r0, r0, 0, 20, 20
    bne lbl_8003BE34
    lwz r0, 0x12c(r17)
    rlwinm. r0, r0, 0, 13, 13
    beq lbl_8003BE84
lbl_8003BE34:
    lwz r0, 0x138(r16)
    rlwinm r0, r0, 0, 26, 28
    cmpwi r0, 0x10
    beq lbl_8003BE6C
    bge lbl_8003BE54
    cmpwi r0, 0x8
    beq lbl_8003BE60
    b lbl_8003BED8
lbl_8003BE54:
    cmpwi r0, 0x20
    beq lbl_8003BE78
    b lbl_8003BED8
lbl_8003BE60:
    li r0, 0xf
    stw r0, 0x2d8(r17)
    b lbl_8003BED8
lbl_8003BE6C:
    li r0, 0x13
    stw r0, 0x2d8(r17)
    b lbl_8003BED8
lbl_8003BE78:
    li r0, 0x18
    stw r0, 0x2d8(r17)
    b lbl_8003BED8
lbl_8003BE84:
    lwz r0, 0x138(r16)
    rlwinm r0, r0, 0, 26, 28
    cmpwi r0, 0x10
    beq lbl_8003BEBC
    bge lbl_8003BEA4
    cmpwi r0, 0x8
    beq lbl_8003BEB0
    b lbl_8003BED8
lbl_8003BEA4:
    cmpwi r0, 0x20
    beq lbl_8003BEC8
    b lbl_8003BED8
lbl_8003BEB0:
    li r0, 0xf
    stw r0, 0x2d8(r17)
    b lbl_8003BED8
lbl_8003BEBC:
    li r0, 0x13
    stw r0, 0x2d8(r17)
    b lbl_8003BED8
lbl_8003BEC8:
    li r0, 0x18
    stw r0, 0x2d8(r17)
    b lbl_8003BED8
lbl_8003BED4:
    stw r29, 0x2d8(r17)
lbl_8003BED8:
    lwz r0, 0x134(r17)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_8003BF0C
    lwz r0, 0x138(r16)
    rlwinm. r0, r0, 0, 3, 3
    bne lbl_8003BF0C
    lwz r4, 0x2d8(r17)
    mr r3, r17
    srwi r0, r4, 31
    add r0, r0, r4
    srawi r4, r0, 1
    addi r4, r4, 0x5
    bl fn_8003D6CC
lbl_8003BF0C:
    lwz r0, 0x2d8(r17)
    cmpwi r0, 0x6
    bge lbl_8003BF24
    li r0, 0x6
    stw r0, 0x2d8(r17)
    b lbl_8003BF34
lbl_8003BF24:
    cmpwi r0, 0x18
    ble lbl_8003BF34
    li r0, 0x18
    stw r0, 0x2d8(r17)
lbl_8003BF34:
    lwz r3, 0x2d8(r17)
    subi r0, r3, 0x2
    stw r0, 0x2d8(r17)
lbl_8003BF40:
    lwz r3, 0x138(r16)
    rlwinm. r0, r3, 0, 30, 30
    bne lbl_8003BF8C
    rlwinm. r0, r3, 0, 18, 18
    bne lbl_8003BF8C
    lwz r0, 0x2bc(r16)
    mr r3, r16
    mulli r0, r0, 0x3c
    srawi r0, r0, 2
    addze r0, r0
    slwi r4, r0, 1
    bl fn_8003F4D4
    lwz r0, 0x2bc(r16)
    mr r3, r16
    mulli r4, r0, 0x3
    srwi r0, r4, 31
    add r0, r0, r4
    srawi r4, r0, 1
    bl guard_meter_add
lbl_8003BF8C:
    lwz r0, 0x0(r17)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_8003BFA4
    lwz r0, 0x150(r17)
    rlwinm. r0, r0, 0, 30, 30
    bne lbl_8003BFF8
lbl_8003BFA4:
    lwz r4, 0x2bc(r16)
    lis r3, 0x5555
    lis r0, 0x4330
    lfd f1, lbl_80278768(r2)
    mulli r4, r4, 0x3c
    addi r5, r3, 0x5556
    stw r0, 0x20(r1)
    mr r3, r17
    lfs f2, lbl_80278824(r2)
    mulhw r4, r5, r4
    srwi r0, r4, 31
    add r0, r4, r0
    xoris r0, r0, 0x8000
    stw r0, 0x24(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r4, 0x1c(r1)
    bl fn_8003F4D4
lbl_8003BFF8:
    lwz r3, 0x128(r17)
    clrrwi. r0, r3, 31
    bne lbl_8003C050
    rlwinm. r0, r3, 0, 20, 20
    beq lbl_8003C050
    lfs f1, lbl_8027883C(r2)
    lis r0, 0x4330
    lfs f0, lbl_80278840(r2)
    stfs f1, 0x1dc(r17)
    lfs f2, lbl_80278844(r2)
    stfs f0, 0x1e0(r17)
    lfd f1, lbl_80278768(r2)
    lwz r3, 0x858(r17)
    lfs f0, 0x1dc(r17)
    xoris r3, r3, 0x8000
    stw r0, 0x20(r1)
    fmuls f2, f2, f0
    stw r3, 0x24(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f1
    fdivs f0, f2, f0
    stfs f0, 0x1dc(r17)
lbl_8003C050:
    lwz r0, 0x138(r16)
    li r14, 0x2
    rlwinm r4, r0, 0, 26, 28
    cmpwi r4, 0x10
    beq lbl_8003C088
    bge lbl_8003C074
    cmpwi r4, 0x8
    beq lbl_8003C080
    b lbl_8003C094
lbl_8003C074:
    cmpwi r4, 0x20
    beq lbl_8003C090
    b lbl_8003C094
lbl_8003C080:
    ori r23, r23, 0x10
    b lbl_8003C094
lbl_8003C088:
    ori r23, r23, 0x20
    b lbl_8003C094
lbl_8003C090:
    ori r23, r23, 0x40
lbl_8003C094:
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8003C0A0
    ori r22, r22, 0x10
lbl_8003C0A0:
    lwz r0, 0x854(r17)
    rlwinm. r3, r0, 0, 27, 27
    beq lbl_8003C0E0
    lwz r0, 0x12c(r17)
    rlwinm. r0, r0, 0, 24, 24
    bne lbl_8003C0E0
    rlwinm. r0, r26, 0, 14, 14
    bne lbl_8003C0E0
    lwz r0, 0x128(r17)
    clrrwi. r0, r0, 31
    bne lbl_8003C0E0
    cmplwi r3, 0x0
    beq lbl_8003C30C
    lwz r0, 0x148(r17)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8003C30C
lbl_8003C0E0:
    lwz r0, 0x134(r17)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_8003C1F8
    cmplwi r15, 0x0
    beq lbl_8003C168
    cmpwi r4, 0x10
    beq lbl_8003C13C
    bge lbl_8003C10C
    cmpwi r4, 0x8
    beq lbl_8003C118
    b lbl_8003C1D8
lbl_8003C10C:
    cmpwi r4, 0x20
    beq lbl_8003C158
    b lbl_8003C1D8
lbl_8003C118:
    lis r3, 0x5555
    lwz r0, 0x858(r16)
    addi r3, r3, 0x5556
    li r4, -0x1
    mulhw r3, r3, r0
    srwi r0, r3, 31
    add r3, r3, r0
    bl fn_8001E990
    b lbl_8003C1D8
lbl_8003C13C:
    lwz r3, 0x858(r16)
    li r4, -0x1
    srwi r0, r3, 31
    add r0, r0, r3
    srawi r3, r0, 1
    bl fn_8001E990
    b lbl_8003C1D8
lbl_8003C158:
    lwz r3, 0x858(r16)
    li r4, -0x1
    bl fn_8001E990
    b lbl_8003C1D8
lbl_8003C168:
    cmpwi r4, 0x10
    beq lbl_8003C1B0
    bge lbl_8003C180
    cmpwi r4, 0x8
    beq lbl_8003C18C
    b lbl_8003C1D8
lbl_8003C180:
    cmpwi r4, 0x20
    beq lbl_8003C1CC
    b lbl_8003C1D8
lbl_8003C18C:
    lis r3, 0x5555
    lwz r0, 0x858(r16)
    addi r3, r3, 0x5556
    li r4, -0x1
    mulhw r3, r3, r0
    srwi r0, r3, 31
    add r3, r3, r0
    bl fn_8001E990
    b lbl_8003C1D8
lbl_8003C1B0:
    lwz r3, 0x858(r16)
    li r4, -0x1
    srwi r0, r3, 31
    add r0, r0, r3
    srawi r3, r0, 1
    bl fn_8001E990
    b lbl_8003C1D8
lbl_8003C1CC:
    lwz r3, 0x858(r16)
    li r4, -0x1
    bl fn_8001E990
lbl_8003C1D8:
    rlwinm. r0, r26, 0, 14, 14
    beq lbl_8003C1F8
    mulli r3, r30, 0x3
    li r4, 0x4
    srwi r0, r3, 31
    add r0, r0, r3
    srawi r3, r0, 1
    bl fn_8001E990
lbl_8003C1F8:
    lwz r0, 0x888(r16)
    cmpwi r0, -0x1
    beq lbl_8003C210
    mr r3, r16
    mr r4, r30
    bl fn_8003D700
lbl_8003C210:
    lwz r3, 0x138(r16)
    rlwinm. r0, r3, 0, 14, 14
    beq lbl_8003C230
    andis. r0, r3, 0x48
    bne lbl_8003C230
    mr r3, r16
    mr r4, r30
    bl fn_8003D700
lbl_8003C230:
    lwz r0, 0x130(r16)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_8003C30C
    lwz r0, 0x134(r17)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_8003C30C
    lwz r0, 0x854(r17)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_8003C268
    lwz r0, 0x12c(r17)
    rlwinm. r0, r0, 0, 24, 24
    bne lbl_8003C268
    rlwinm. r0, r26, 0, 14, 14
    beq lbl_8003C2C4
lbl_8003C268:
    lwz r0, 0x14c(r16)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_8003C298
    lwz r8, 0x2b8(r16)
    mr r4, r16
    lwz r9, 0x2c0(r16)
    mr r5, r17
    mr r6, r18
    mr r7, r30
    li r3, 0x0
    bl fn_8011376C
    b lbl_8003C30C
lbl_8003C298:
    rlwinm. r0, r23, 0, 12, 12
    bne lbl_8003C30C
    lwz r8, 0x2b8(r16)
    mr r4, r16
    lwz r9, 0x2c0(r16)
    mr r5, r17
    mr r6, r18
    mr r7, r30
    li r3, 0x0
    bl fn_8011376C
    b lbl_8003C30C
lbl_8003C2C4:
    lwz r8, 0x2b8(r16)
    mr r4, r16
    lwz r9, 0x2c0(r16)
    mr r5, r17
    mr r6, r18
    mr r7, r30
    li r3, 0x0
    bl fn_8011376C
    mr r3, r16
    mr r4, r17
    mr r5, r18
    mr r6, r30
    bl fn_8011B47C
    mr r3, r16
    mr r4, r17
    mr r5, r18
    mr r6, r30
    bl fn_8011B300
lbl_8003C30C:
    lwz r4, 0x128(r17)
    ori r24, r24, 0x20
    ori r21, r21, 0x20
    clrrwi. r0, r4, 31
    bne lbl_8003C370
    rlwinm. r0, r26, 0, 14, 14
    beq lbl_8003C370
    andis. r0, r26, 0x48
    beq lbl_8003C33C
    oris r23, r23, 0x8
    ori r23, r23, 0x800
    b lbl_8003C370
lbl_8003C33C:
    rlwinm. r0, r4, 0, 20, 20
    bne lbl_8003C350
    lwz r0, 0x12c(r17)
    rlwinm. r0, r0, 0, 13, 13
    beq lbl_8003C370
lbl_8003C350:
    rlwinm. r0, r26, 0, 5, 5
    beq lbl_8003C364
    oris r23, r23, 0x8
    ori r23, r23, 0x4000
    b lbl_8003C370
lbl_8003C364:
    rlwinm. r0, r26, 0, 15, 15
    beq lbl_8003C370
    oris r23, r23, 0x808
lbl_8003C370:
    rlwinm. r0, r23, 0, 11, 11
    beq lbl_8003C384
    lis r3, 0xf800
    subi r0, r3, 0x6401
    and r23, r23, r0
lbl_8003C384:
    rlwinm. r0, r4, 0, 9, 9
    beq lbl_8003C3A8
    lfs f0, lbl_80278770(r2)
    stfs f0, 0x1f4(r17)
    stfs f0, 0x1f8(r17)
    lwz r0, 0x138(r16)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8003C3A8
    stw r16, 0x954(r17)
lbl_8003C3A8:
    lwz r0, 0x128(r17)
    andis. r3, r0, 0x9000
    addis r0, r3, 0x7000
    cmplwi r0, 0x0
    bne lbl_8003C458
    lwz r0, 0x138(r17)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_8003C458
    stw r16, 0x964(r17)
    stw r17, 0x968(r16)
    lwz r0, 0x148(r16)
    oris r0, r0, 0x800
    ori r0, r0, 0x200
    stw r0, 0x148(r16)
    lwz r0, 0x148(r17)
    oris r0, r0, 0x800
    stw r0, 0x148(r17)
    lwz r0, 0x130(r16)
    oris r0, r0, 0x4000
    ori r0, r0, 0x4
    stw r0, 0x130(r16)
    lwz r0, 0x0(r16)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_8003C434
    lwz r0, 0x150(r16)
    rlwinm. r0, r0, 0, 13, 13
    beq lbl_8003C434
    lwz r3, 0x974(r16)
    lwz r4, 0x4(r3)
    cmplwi r4, 0x0
    beq lbl_8003C434
    lwz r3, 0x0(r4)
    stw r17, 0x964(r3)
    lwz r0, 0x0(r4)
    stw r0, 0x968(r17)
lbl_8003C434:
    lwz r0, 0x0(r16)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_8003C458
    lwz r3, 0x974(r16)
    lwz r3, 0x8(r3)
    cmplwi r3, 0x0
    beq lbl_8003C458
    lwz r3, 0x0(r3)
    stw r17, 0x964(r3)
lbl_8003C458:
    lwz r0, 0x14c(r16)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_8003C53C
    lfs f1, 0x19c(r16)
    addi r3, r1, 0x8
    lfs f0, 0x0(r18)
    fsubs f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x1a0(r16)
    lfs f0, 0x4(r18)
    fsubs f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0x1a4(r16)
    lfs f0, 0x8(r18)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    bl PSVECMag
    lfs f0, lbl_80278770(r2)
    fcmpu cr0, f0, f1
    beq lbl_8003C4D8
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
    b lbl_8003C51C
lbl_8003C4D8:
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
lbl_8003C51C:
    lfs f0, 0x10(r1)
    lfs f1, 0x8(r1)
    fneg f2, f0
    bl MATH_atan2
    slwi r0, r3, 16
    srawi r0, r0, 16
    stw r0, 0x1f0(r17)
    b lbl_8003C56C
lbl_8003C53C:
    srawi r3, r31, 31
    xor r0, r3, r31
    subf r0, r3, r0
    cmpwi r0, 0x4000
    ble lbl_8003C56C
    lwz r0, 0x1f0(r17)
    mulli r0, r0, -0x1
    stw r0, 0x1f0(r17)
    lwz r0, 0x1f0(r17)
    slwi r0, r0, 16
    srawi r0, r0, 16
    stw r0, 0x1f0(r17)
lbl_8003C56C:
    rlwinm. r0, r26, 0, 2, 2
    beq lbl_8003C580
    rlwinm. r0, r27, 0, 5, 5
    beq lbl_8003C580
    ori r23, r23, 0x8000
lbl_8003C580:
    stw r23, 0x140(r17)
    lis r3, lbl_802261D8@ha
    addi r4, r3, lbl_802261D8@l
    stw r22, 0x144(r17)
    mr r3, r14
    lwz r0, 0x12c(r17)
    rlwinm r0, r0, 0, 7, 4
    or r0, r0, r27
    stw r0, 0x12c(r17)
    lwz r0, 0x12c(r16)
    or r0, r0, r24
    stw r0, 0x12c(r16)
    lwz r0, 0x12c(r17)
    or r0, r0, r21
    stw r0, 0x12c(r17)
    lwz r0, 0x28(r1)
    stw r16, 0x95c(r17)
    lwz r5, 0x14c(r16)
    or r0, r5, r0
    stw r0, 0x14c(r16)
    lwz r4, 0x221c(r4)
    stw r16, 0x38(r4)
    lwz r0, 0x87c(r17)
    rlwinm r0, r0, 0, 30, 27
    stw r0, 0x87c(r17)
    lmw r14, 0x38(r1)
    lwz r0, 0x84(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void fn_8003C5F8() {
    nofralloc
    li r0, 0x4
    li r5, 0x0
    mtctr r0
lbl_8003C604:
    lwz r0, 0x8d0(r3)
    cmpw r0, r4
    bne lbl_8003C618
    li r3, 0x1
    blr
lbl_8003C618:
    lwz r0, 0x8d4(r3)
    cmpw r0, r4
    bne lbl_8003C62C
    li r3, 0x1
    blr
lbl_8003C62C:
    lwz r0, 0x8d8(r3)
    cmpw r0, r4
    bne lbl_8003C640
    li r3, 0x1
    blr
lbl_8003C640:
    lwz r0, 0x8dc(r3)
    cmpw r0, r4
    bne lbl_8003C654
    li r3, 0x1
    blr
lbl_8003C654:
    lwz r0, 0x8e0(r3)
    cmpw r0, r4
    bne lbl_8003C668
    li r3, 0x1
    blr
lbl_8003C668:
    lwz r0, 0x8e4(r3)
    cmpw r0, r4
    bne lbl_8003C67C
    li r3, 0x1
    blr
lbl_8003C67C:
    lwz r0, 0x8e8(r3)
    cmpw r0, r4
    bne lbl_8003C690
    li r3, 0x1
    blr
lbl_8003C690:
    lwz r0, 0x8ec(r3)
    cmpw r0, r4
    bne lbl_8003C6A4
    li r3, 0x1
    blr
lbl_8003C6A4:
    addi r3, r3, 0x20
    addi r5, r5, 0x7
    bdnz lbl_8003C604
    li r3, 0x0
    blr
}

asm void fn_8003C6B8() {
    nofralloc
    lwz r0, 0x950(r3)
    slwi r0, r0, 2
    add r5, r3, r0
    stw r4, 0x8d0(r5)
    lwz r4, 0x950(r3)
    addi r0, r4, 0x1
    stw r0, 0x950(r3)
    lwz r0, 0x950(r3)
    clrlwi r0, r0, 27
    stw r0, 0x950(r3)
    blr
}

asm void fn_8003C6E4() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stfd f31, 0x20(r1)
    psq_st f31, 0x28(r1), 0, 0
    stmw r26, 0x8(r1)
    lfs f31, lbl_80278770(r2)
    mr r26, r3
    mr r27, r4
    mr r28, r5
    li r30, 0x0
    li r31, 0x0
    b lbl_8003C7AC
lbl_8003C718:
    lwz r0, 0x3c(r4)
    add r29, r0, r31
    lwz r3, 0x0(r29)
    clrlwi. r0, r3, 30
    bne lbl_8003C7A4
    rlwinm. r0, r3, 0, 19, 19
    bne lbl_8003C7A4
    lfs f0, 0x2c(r29)
    fcmpo cr0, f0, f31
    blt lbl_8003C7A4
    lwz r3, 0x168(r27)
    mr r5, r29
    bl fn_8006AE58
    cmpwi r3, 0x0
    beq lbl_8003C7A4
    lfs f3, 0x30(r29)
    li r3, 0x1
    lfs f0, 0x20(r29)
    lfs f2, lbl_80278760(r2)
    fsubs f1, f0, f3
    lfs f0, lbl_8027873C(r2)
    fmadds f1, f2, f1, f3
    stfs f1, 0x0(r28)
    lfs f3, 0x34(r29)
    lfs f1, 0x24(r29)
    fsubs f1, f1, f3
    fmadds f1, f2, f1, f3
    stfs f1, 0x4(r28)
    lfs f3, 0x38(r29)
    lfs f1, 0x28(r29)
    fsubs f1, f1, f3
    fmadds f1, f2, f1, f3
    stfs f1, 0x8(r28)
    stfs f0, 0xc(r28)
    b lbl_8003C7C0
lbl_8003C7A4:
    addi r31, r31, 0x40
    addi r30, r30, 0x1
lbl_8003C7AC:
    lwz r4, 0x168(r26)
    lwz r0, 0x34(r4)
    cmpw r30, r0
    blt lbl_8003C718
    li r3, 0x0
lbl_8003C7C0:
    psq_l f31, 0x28(r1), 0, 0
    lfd f31, 0x20(r1)
    lmw r26, 0x8(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8003C7DC() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stmw r24, 0x20(r1)
    mr r26, r4
    mr r25, r3
    mr r27, r5
    li r3, 0x0
    lwz r4, 0x128(r4)
    rlwinm. r0, r4, 0, 13, 13
    bne lbl_8003C824
    rlwinm. r0, r4, 0, 14, 15
    beq lbl_8003C828
    rlwinm. r0, r4, 0, 4, 4
    bne lbl_8003C828
    lwz r0, 0x12c(r26)
    rlwinm. r0, r0, 0, 24, 24
    bne lbl_8003C828
lbl_8003C824:
    li r3, 0x1
lbl_8003C828:
    lwz r0, 0x138(r25)
    cmplwi r3, 0x0
    lfs f0, lbl_80278770(r2)
    rlwinm r0, r0, 0, 19, 19
    stfs f0, 0xc(r27)
    beq lbl_8003C850
    cmplwi r0, 0x0
    bne lbl_8003C850
    li r3, 0x0
    b lbl_8003CA18
lbl_8003C850:
    lis r4, lbl_80228F28@ha
    lis r3, lbl_8022342C@ha
    addi r4, r4, lbl_80228F28@l
    li r28, 0x0
    addi r29, r4, 0x18
    addi r31, r3, lbl_8022342C@l
    li r30, 0x0
    b lbl_8003CA04
lbl_8003C870:
    lwz r0, 0x3c(r4)
    add r24, r0, r30
    lwz r3, 0x0(r24)
    clrlwi. r0, r3, 30
    bne lbl_8003C9FC
    rlwinm. r0, r3, 0, 19, 19
    beq lbl_8003C8E8
    mr r3, r4
    mr r4, r28
    mr r7, r29
    li r5, 0x1000
    li r6, 0x0
    bl fn_8006B5AC
    cmplwi r3, 0x0
    beq lbl_8003C9FC
    li r4, 0x1
    lis r3, 0x6666
    stw r4, 0x60(r31)
    addi r3, r3, 0x6667
    lwz r0, 0x858(r25)
    mulhw r0, r3, r0
    stw r4, 0x68(r31)
    srawi r0, r0, 3
    srwi r3, r0, 31
    add. r0, r0, r3
    stw r0, 0x64(r31)
    beq lbl_8003C9FC
    li r3, 0x200
    bl TskSendMsg
    b lbl_8003C9FC
lbl_8003C8E8:
    lfs f1, 0x2c(r24)
    lfs f0, lbl_80278770(r2)
    fcmpo cr0, f1, f0
    bge lbl_8003C94C
    lis r3, 0x4
    lwz r4, 0x12c(r26)
    addi r0, r3, 0x80
    and. r0, r4, r0
    bne lbl_8003C9FC
    mr r3, r25
    mr r4, r26
    li r5, 0x1
    bl fn_80041B18
    lfs f0, 0x2c(r24)
    fneg f0, f0
    fcmpo cr0, f1, f0
    bge lbl_8003C9FC
    lfs f0, 0x19c(r26)
    li r3, 0x4
    stfs f0, 0x0(r27)
    lfs f0, 0x1a0(r26)
    stfs f0, 0x4(r27)
    lfs f0, 0x1a4(r26)
    stfs f0, 0x8(r27)
    b lbl_8003CA18
lbl_8003C94C:
    lwz r3, 0x16c(r26)
    mr r5, r24
    bl fn_8006B114
    cmpwi r3, 0x0
    beq lbl_8003C9FC
    lfs f2, 0x30(r24)
    addi r4, r1, 0x8
    lfs f0, 0x20(r24)
    lfs f1, lbl_80278760(r2)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0x0(r27)
    lfs f2, 0x34(r24)
    lfs f0, 0x24(r24)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0x4(r27)
    lfs f2, 0x38(r24)
    lfs f0, 0x28(r24)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0x8(r27)
    lwz r3, 0x16c(r26)
    bl fn_8003CA74
    lfs f3, 0x8(r1)
    li r3, 0x1
    lfs f0, 0x0(r27)
    lfs f2, lbl_80278760(r2)
    fsubs f1, f0, f3
    lfs f0, lbl_8027873C(r2)
    fmadds f1, f2, f1, f3
    stfs f1, 0x0(r27)
    lfs f3, 0xc(r1)
    lfs f1, 0x4(r27)
    fsubs f1, f1, f3
    fmadds f1, f2, f1, f3
    stfs f1, 0x4(r27)
    lfs f3, 0x10(r1)
    lfs f1, 0x8(r27)
    fsubs f1, f1, f3
    fmadds f1, f2, f1, f3
    stfs f1, 0x8(r27)
    stfs f0, 0xc(r27)
    b lbl_8003CA18
lbl_8003C9FC:
    addi r30, r30, 0x40
    addi r28, r28, 0x1
lbl_8003CA04:
    lwz r4, 0x168(r25)
    lwz r0, 0x34(r4)
    cmpw r28, r0
    blt lbl_8003C870
    li r3, 0x0
lbl_8003CA18:
    lmw r24, 0x20(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8003CA2C() {
    nofralloc
    lwz r0, 0x34(r3)
    li r4, 0x0
    lfs f1, lbl_802787A4(r2)
    mtctr r0
    cmpwi r0, 0x0
    blelr
lbl_8003CA44:
    lwz r0, 0x3c(r3)
    add r5, r0, r4
    lwz r0, 0x0(r5)
    clrlwi. r0, r0, 30
    bne lbl_8003CA68
    lfs f0, 0x1c(r5)
    fcmpo cr0, f0, f1
    ble lbl_8003CA68
    fmr f1, f0
lbl_8003CA68:
    addi r4, r4, 0x40
    bdnz lbl_8003CA44
    blr
}

asm void fn_8003CA74() {
    nofralloc
    lfs f3, lbl_80278770(r2)
    li r7, 0x0
    li r6, 0x0
    stfs f3, 0x0(r4)
    stfs f3, 0x4(r4)
    stfs f3, 0x8(r4)
    b lbl_8003CB00
lbl_8003CA90:
    lwz r0, 0x3c(r3)
    add r8, r0, r6
    lwz r0, 0x0(r8)
    clrlwi. r0, r0, 30
    bne lbl_8003CAF8
    lfs f1, 0x1c(r8)
    lfs f0, lbl_80278770(r2)
    fcmpo cr0, f1, f0
    ble lbl_8003CAF8
    lwz r5, 0x4(r8)
    lfs f0, lbl_8027873C(r2)
    lfs f2, 0x0(r4)
    lfs f1, 0xc(r5)
    fadds f3, f3, f0
    fadds f0, f2, f1
    stfs f0, 0x0(r4)
    lwz r5, 0x4(r8)
    lfs f1, 0x4(r4)
    lfs f0, 0x1c(r5)
    fadds f0, f1, f0
    stfs f0, 0x4(r4)
    lwz r5, 0x4(r8)
    lfs f1, 0x8(r4)
    lfs f0, 0x2c(r5)
    fadds f0, f1, f0
    stfs f0, 0x8(r4)
lbl_8003CAF8:
    addi r6, r6, 0x40
    addi r7, r7, 0x1
lbl_8003CB00:
    lwz r0, 0x34(r3)
    cmpw r7, r0
    blt lbl_8003CA90
    lfs f0, lbl_8027873C(r2)
    lfs f1, 0x0(r4)
    fdivs f2, f0, f3
    fmuls f0, f1, f2
    stfs f0, 0x0(r4)
    lfs f0, 0x4(r4)
    fmuls f0, f0, f2
    stfs f0, 0x4(r4)
    lfs f0, 0x8(r4)
    fmuls f0, f0, f2
    stfs f0, 0x8(r4)
    blr
}

asm void fn_8003CB3C() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stmw r25, 0x24(r1)
    mr r26, r3
    lwz r3, 0x114(r3)
    lwz r28, 0x110(r26)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8003CB6C
    lwz r27, 0x28(r3)
    b lbl_8003CB70
lbl_8003CB6C:
    lwz r27, 0x24(r3)
lbl_8003CB70:
    li r30, 0x0
    li r31, 0x0
lbl_8003CB78:
    lwz r3, 0x168(r26)
    lwz r0, 0x3c(r3)
    add r29, r0, r31
    lwz r0, 0x0(r29)
    clrlwi. r0, r0, 30
    bne lbl_8003CCDC
    lwz r3, 0x8(r29)
    lha r0, 0x0(r27)
    cmpw r3, r0
    bge lbl_8003CBB0
    slwi r3, r3, 1
    addi r0, r3, 0x2
    lhax r4, r27, r0
    b lbl_8003CBB4
lbl_8003CBB0:
    mr r4, r3
lbl_8003CBB4:
    lwz r3, 0x28(r28)
    cmplwi r3, 0x0
    bne lbl_8003CBC8
    li r25, -0x1
    b lbl_8003CBF0
lbl_8003CBC8:
    lha r3, 0x0(r3)
    extsh. r0, r3
    bgt lbl_8003CBDC
    li r25, -0x1
    b lbl_8003CBF0
lbl_8003CBDC:
    cmpw r4, r3
    blt lbl_8003CBEC
    li r25, -0x1
    b lbl_8003CBF0
lbl_8003CBEC:
    mr r25, r4
lbl_8003CBF0:
    cmpwi r25, 0x0
    blt lbl_8003CCDC
    lfs f0, 0x30(r29)
    stfs f0, 0x20(r29)
    lfs f0, 0x34(r29)
    stfs f0, 0x24(r29)
    lfs f0, 0x38(r29)
    stfs f0, 0x28(r29)
    lfs f0, 0x10(r29)
    stfs f0, 0x14(r1)
    lfs f0, 0x14(r29)
    stfs f0, 0x18(r1)
    lfs f0, 0x18(r29)
    stfs f0, 0x1c(r1)
    lwz r0, 0x0(r29)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_8003CCBC
    lwz r0, 0xc(r29)
    addi r4, r1, 0x14
    lwz r6, 0x3c(r28)
    addi r5, r1, 0x8
    mulli r3, r0, 0xb4
    addi r0, r3, 0xa8
    lwzx r3, r6, r0
    addi r3, r3, 0x44
    bl PSMTXMultVec
    mulli r3, r25, 0xb4
    addi r4, r1, 0x14
    lwz r6, 0x3c(r28)
    mr r5, r4
    addi r0, r3, 0xa8
    lwzx r3, r6, r0
    addi r3, r3, 0x44
    bl PSMTXMultVec
    lfs f2, 0x8(r1)
    lfs f0, 0x14(r1)
    lfs f1, 0x3c(r29)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0x30(r29)
    lfs f2, 0xc(r1)
    lfs f0, 0x18(r1)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0x34(r29)
    lfs f2, 0x10(r1)
    lfs f0, 0x1c(r1)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0x38(r29)
    b lbl_8003CCDC
lbl_8003CCBC:
    mulli r3, r25, 0xb4
    lwz r6, 0x3c(r28)
    addi r4, r1, 0x14
    addi r5, r29, 0x30
    addi r0, r3, 0xa8
    lwzx r3, r6, r0
    addi r3, r3, 0x44
    bl PSMTXMultVec
lbl_8003CCDC:
    addi r30, r30, 0x1
    addi r31, r31, 0x40
    cmpwi r30, 0x14
    blt lbl_8003CB78
    lmw r25, 0x24(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8003CD00() {
    nofralloc
    li r0, 0x4
    li r7, 0x0
    li r6, 0x0
    mtctr r0
lbl_8003CD10:
    lwz r5, 0x168(r3)
    lwz r0, 0x3c(r5)
    add r5, r0, r6
    lwz r0, 0x0(r5)
    clrlwi. r0, r0, 30
    bne lbl_8003CD3C
    lwz r0, 0x8(r5)
    cmpw r0, r4
    bne lbl_8003CD3C
    li r3, 0x1
    blr
lbl_8003CD3C:
    lwz r5, 0x168(r3)
    addi r6, r6, 0x40
    lwz r0, 0x3c(r5)
    add r5, r0, r6
    lwz r0, 0x0(r5)
    clrlwi. r0, r0, 30
    bne lbl_8003CD6C
    lwz r0, 0x8(r5)
    cmpw r0, r4
    bne lbl_8003CD6C
    li r3, 0x1
    blr
lbl_8003CD6C:
    lwz r5, 0x168(r3)
    addi r6, r6, 0x40
    lwz r0, 0x3c(r5)
    add r5, r0, r6
    lwz r0, 0x0(r5)
    clrlwi. r0, r0, 30
    bne lbl_8003CD9C
    lwz r0, 0x8(r5)
    cmpw r0, r4
    bne lbl_8003CD9C
    li r3, 0x1
    blr
lbl_8003CD9C:
    lwz r5, 0x168(r3)
    addi r6, r6, 0x40
    lwz r0, 0x3c(r5)
    add r5, r0, r6
    lwz r0, 0x0(r5)
    clrlwi. r0, r0, 30
    bne lbl_8003CDCC
    lwz r0, 0x8(r5)
    cmpw r0, r4
    bne lbl_8003CDCC
    li r3, 0x1
    blr
lbl_8003CDCC:
    lwz r5, 0x168(r3)
    addi r6, r6, 0x40
    lwz r0, 0x3c(r5)
    add r5, r0, r6
    lwz r0, 0x0(r5)
    clrlwi. r0, r0, 30
    bne lbl_8003CDFC
    lwz r0, 0x8(r5)
    cmpw r0, r4
    bne lbl_8003CDFC
    li r3, 0x1
    blr
lbl_8003CDFC:
    addi r6, r6, 0x40
    addi r7, r7, 0x4
    bdnz lbl_8003CD10
    li r3, 0x0
    blr
}

asm void fn_8003CE10() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stmw r26, 0x28(r1)
    mr r27, r5
    fmr f31, f1
    li r5, 0x14
    mr r28, r6
    slwi r9, r27, 1
    slwi r10, r7, 1
    li r0, -0x1
    li r8, 0x0
    mtctr r5
lbl_8003CE4C:
    lwz r5, 0x168(r3)
    lwz r5, 0x3c(r5)
    add r30, r5, r8
    lwz r5, 0x0(r30)
    clrlwi. r5, r5, 30
    beq lbl_8003D0EC
    lwz r6, 0x114(r3)
    lwz r29, 0x110(r3)
    lwz r5, 0x0(r6)
    rlwinm. r5, r5, 0, 29, 29
    beq lbl_8003CE94
    lfs f1, 0x8(r28)
    lfs f0, lbl_802787A4(r2)
    fmuls f0, f1, f0
    stfs f0, 0x8(r28)
    lwz r5, 0x114(r3)
    lwz r11, 0x28(r5)
    b lbl_8003CE98
lbl_8003CE94:
    lwz r11, 0x24(r6)
lbl_8003CE98:
    lha r6, 0x0(r11)
    cmpw r27, r6
    bge lbl_8003CEB0
    addi r5, r11, 0x2
    lhax r12, r9, r5
    b lbl_8003CEB4
lbl_8003CEB0:
    mr r12, r27
lbl_8003CEB4:
    cmpw r7, r6
    bge lbl_8003CEC8
    addi r5, r11, 0x2
    lhax r26, r10, r5
    b lbl_8003CECC
lbl_8003CEC8:
    mr r26, r7
lbl_8003CECC:
    lwz r6, 0x28(r29)
    cmplwi r6, 0x0
    bne lbl_8003CEE0
    li r31, -0x1
    b lbl_8003CF08
lbl_8003CEE0:
    lha r11, 0x0(r6)
    extsh. r5, r11
    bgt lbl_8003CEF4
    li r31, -0x1
    b lbl_8003CF08
lbl_8003CEF4:
    cmpw r12, r11
    blt lbl_8003CF04
    li r31, -0x1
    b lbl_8003CF08
lbl_8003CF04:
    mr r31, r12
lbl_8003CF08:
    cmpwi r31, 0x0
    blt lbl_8003D0EC
    cmplwi r6, 0x0
    bne lbl_8003CF20
    li r6, -0x1
    b lbl_8003CF48
lbl_8003CF20:
    lha r6, 0x0(r6)
    extsh. r5, r6
    bgt lbl_8003CF34
    li r6, -0x1
    b lbl_8003CF48
lbl_8003CF34:
    cmpw r26, r6
    blt lbl_8003CF44
    li r6, -0x1
    b lbl_8003CF48
lbl_8003CF44:
    mr r6, r26
lbl_8003CF48:
    cmpwi r6, 0x0
    blt lbl_8003D0EC
    cmpwi r4, 0x0
    beq lbl_8003CFF4
    li r0, 0x1004
    lis r3, lbl_8022342C@ha
    stw r0, 0x0(r30)
    addi r0, r3, lbl_8022342C@l
    addi r26, r30, 0x30
    li r3, 0x0
    stw r0, 0x4(r30)
    mulli r0, r31, 0xb4
    mr r5, r26
    stw r3, 0xc(r30)
    addi r4, r1, 0x18
    lfs f0, 0x0(r28)
    stfs f0, 0x10(r30)
    lfs f0, 0x4(r28)
    stfs f0, 0x14(r30)
    lfs f0, 0x8(r28)
    stfs f0, 0x18(r30)
    lfs f0, 0x0(r28)
    stfs f0, 0x18(r1)
    lfs f0, 0x4(r28)
    stfs f0, 0x1c(r1)
    lfs f0, 0x8(r28)
    stfs f0, 0x20(r1)
    lwz r3, 0x3c(r29)
    add r3, r3, r0
    lwz r3, 0xa8(r3)
    addi r3, r3, 0x44
    bl PSMTXMultVec
    lfs f0, 0x0(r26)
    mr r0, r27
    stfs f0, 0x20(r30)
    lfs f0, 0x4(r26)
    stfs f0, 0x24(r30)
    lfs f0, 0x8(r26)
    stfs f0, 0x28(r30)
    lfs f0, 0xc(r28)
    stfs f0, 0x2c(r30)
    stw r27, 0x8(r30)
    b lbl_8003D0F4
lbl_8003CFF4:
    lis r4, 0x2000
    lis r3, lbl_8022342C@ha
    addi r0, r4, 0x8
    addi r4, r1, 0x18
    stw r0, 0x0(r30)
    addi r3, r3, lbl_8022342C@l
    mulli r0, r6, 0xb4
    addi r5, r1, 0x8
    stw r3, 0x4(r30)
    stw r6, 0xc(r30)
    lfs f0, 0x0(r28)
    stfs f0, 0x10(r30)
    lfs f0, 0x4(r28)
    stfs f0, 0x14(r30)
    lfs f0, 0x8(r28)
    stfs f0, 0x18(r30)
    lfs f0, 0x0(r28)
    stfs f0, 0x18(r1)
    lfs f0, 0x4(r28)
    stfs f0, 0x1c(r1)
    lfs f0, 0x8(r28)
    stfs f0, 0x20(r1)
    lwz r3, 0x3c(r29)
    add r3, r3, r0
    lwz r3, 0xa8(r3)
    addi r3, r3, 0x44
    bl PSMTXMultVec
    mulli r0, r31, 0xb4
    lwz r3, 0x3c(r29)
    addi r4, r1, 0x18
    add r3, r3, r0
    mr r5, r4
    lwz r3, 0xa8(r3)
    addi r3, r3, 0x44
    bl PSMTXMultVec
    lfs f1, 0x8(r1)
    mr r0, r27
    lfs f0, 0x18(r1)
    fsubs f0, f0, f1
    fmadds f0, f31, f0, f1
    stfs f0, 0x30(r30)
    lfs f1, 0xc(r1)
    lfs f0, 0x1c(r1)
    fsubs f0, f0, f1
    fmadds f0, f31, f0, f1
    stfs f0, 0x34(r30)
    lfs f1, 0x10(r1)
    lfs f0, 0x20(r1)
    fsubs f0, f0, f1
    fmadds f0, f31, f0, f1
    stfs f0, 0x38(r30)
    lfs f0, 0x30(r30)
    stfs f0, 0x20(r30)
    lfs f0, 0x34(r30)
    stfs f0, 0x24(r30)
    lfs f0, 0x38(r30)
    stfs f0, 0x28(r30)
    stfs f31, 0x3c(r30)
    lfs f0, 0xc(r28)
    stfs f0, 0x2c(r30)
    stw r27, 0x8(r30)
    b lbl_8003D0F4
lbl_8003D0EC:
    addi r8, r8, 0x40
    bdnz lbl_8003CE4C
lbl_8003D0F4:
    mr r3, r0
    psq_l f31, 0x48(r1), 0, 0
    lfd f31, 0x40(r1)
    lmw r26, 0x28(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void create_hitbox() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    li r8, -0x1
    slwi r7, r5, 1
    stw r0, 0x34(r1)
    li r0, 0x14
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    mr r30, r6
    li r6, 0x0
    stw r29, 0x24(r1)
    mr r29, r5
    stw r28, 0x20(r1)
    mtctr r0
lbl_8003D14C:
    lwz r5, 0x168(r3)
    lwz r0, 0x3c(r5)
    add r31, r0, r6
    lwz r0, 0x0(r31)
    clrlwi. r0, r0, 30
    beq lbl_8003D2A8
    lwz r5, 0x114(r3)
    lwz r9, 0x110(r3)
    lwz r0, 0x0(r5)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8003D194
    lfs f1, 0x8(r30)
    lfs f0, lbl_802787A4(r2)
    fmuls f0, f1, f0
    stfs f0, 0x8(r30)
    lwz r5, 0x114(r3)
    lwz r5, 0x28(r5)
    b lbl_8003D198
lbl_8003D194:
    lwz r5, 0x24(r5)
lbl_8003D198:
    lha r0, 0x0(r5)
    cmpw r29, r0
    bge lbl_8003D1B0
    addi r0, r5, 0x2
    lhax r10, r7, r0
    b lbl_8003D1B4
lbl_8003D1B0:
    mr r10, r29
lbl_8003D1B4:
    lwz r5, 0x28(r9)
    cmplwi r5, 0x0
    bne lbl_8003D1C8
    li r5, -0x1
    b lbl_8003D1F0
lbl_8003D1C8:
    lha r5, 0x0(r5)
    extsh. r0, r5
    bgt lbl_8003D1DC
    li r5, -0x1
    b lbl_8003D1F0
lbl_8003D1DC:
    cmpw r10, r5
    blt lbl_8003D1EC
    li r5, -0x1
    b lbl_8003D1F0
lbl_8003D1EC:
    mr r5, r10
lbl_8003D1F0:
    cmpwi r5, 0x0
    blt lbl_8003D2A8
    cmpwi r4, 0x0
    beq lbl_8003D20C
    li r0, 0x1004
    stw r0, 0x0(r31)
    b lbl_8003D214
lbl_8003D20C:
    li r0, 0x8
    stw r0, 0x0(r31)
lbl_8003D214:
    lis r3, lbl_8022342C@ha
    addi r28, r31, 0x30
    addi r0, r3, lbl_8022342C@l
    li r3, 0x0
    stw r0, 0x4(r31)
    mulli r0, r5, 0xb4
    mr r5, r28
    stw r3, 0xc(r31)
    addi r4, r1, 0x8
    lfs f0, 0x0(r30)
    stfs f0, 0x10(r31)
    lfs f0, 0x4(r30)
    stfs f0, 0x14(r31)
    lfs f0, 0x8(r30)
    stfs f0, 0x18(r31)
    lfs f0, 0x0(r30)
    stfs f0, 0x8(r1)
    lfs f0, 0x4(r30)
    stfs f0, 0xc(r1)
    lfs f0, 0x8(r30)
    stfs f0, 0x10(r1)
    lwz r3, 0x3c(r9)
    add r3, r3, r0
    lwz r3, 0xa8(r3)
    addi r3, r3, 0x44
    bl PSMTXMultVec
    lfs f0, 0x0(r28)
    mr r8, r29
    stfs f0, 0x20(r31)
    lfs f0, 0x4(r28)
    stfs f0, 0x24(r31)
    lfs f0, 0x8(r28)
    stfs f0, 0x28(r31)
    lfs f0, 0xc(r30)
    stfs f0, 0x2c(r31)
    stw r29, 0x8(r31)
    b lbl_8003D2B0
lbl_8003D2A8:
    addi r6, r6, 0x40
    bdnz lbl_8003D14C
lbl_8003D2B0:
    lwz r0, 0x34(r1)
    mr r3, r8
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    lwz r28, 0x20(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8003D2D4() {
    nofralloc
    cmpwi r4, 0x1
    beq lbl_8003D3B8
    bge lbl_8003D2EC
    cmpwi r4, 0x0
    bge lbl_8003D2F8
    blr
lbl_8003D2EC:
    cmpwi r4, 0x3
    bgelr
    b lbl_8003D478
lbl_8003D2F8:
    li r0, 0x14
    slwi r7, r5, 1
    li r6, 0x0
    mtctr r0
lbl_8003D308:
    lwz r8, 0x114(r3)
    lwz r4, 0x16c(r3)
    lwz r0, 0x0(r8)
    lwz r4, 0x3c(r4)
    rlwinm. r0, r0, 0, 29, 29
    lwz r10, 0x110(r3)
    add r9, r4, r6
    beq lbl_8003D330
    lwz r4, 0x28(r8)
    b lbl_8003D334
lbl_8003D330:
    lwz r4, 0x24(r8)
lbl_8003D334:
    lha r0, 0x0(r4)
    cmpw r5, r0
    bge lbl_8003D34C
    addi r0, r4, 0x2
    lhax r8, r7, r0
    b lbl_8003D350
lbl_8003D34C:
    mr r8, r5
lbl_8003D350:
    lwz r4, 0x28(r10)
    cmplwi r4, 0x0
    bne lbl_8003D364
    li r4, -0x1
    b lbl_8003D38C
lbl_8003D364:
    lha r4, 0x0(r4)
    extsh. r0, r4
    bgt lbl_8003D378
    li r4, -0x1
    b lbl_8003D38C
lbl_8003D378:
    cmpw r8, r4
    blt lbl_8003D388
    li r4, -0x1
    b lbl_8003D38C
lbl_8003D388:
    mr r4, r8
lbl_8003D38C:
    cmpwi r4, 0x0
    blt lbl_8003D3AC
    lwz r0, 0x8(r9)
    cmpw r0, r4
    bne lbl_8003D3AC
    lwz r0, 0x0(r9)
    ori r0, r0, 0x1
    stw r0, 0x0(r9)
lbl_8003D3AC:
    addi r6, r6, 0x40
    bdnz lbl_8003D308
    blr
lbl_8003D3B8:
    li r0, 0x14
    slwi r7, r5, 1
    li r6, 0x0
    mtctr r0
lbl_8003D3C8:
    lwz r8, 0x114(r3)
    lwz r4, 0x16c(r3)
    lwz r0, 0x0(r8)
    lwz r4, 0x3c(r4)
    rlwinm. r0, r0, 0, 29, 29
    lwz r10, 0x110(r3)
    add r9, r4, r6
    beq lbl_8003D3F0
    lwz r4, 0x28(r8)
    b lbl_8003D3F4
lbl_8003D3F0:
    lwz r4, 0x24(r8)
lbl_8003D3F4:
    lha r0, 0x0(r4)
    cmpw r5, r0
    bge lbl_8003D40C
    addi r0, r4, 0x2
    lhax r8, r7, r0
    b lbl_8003D410
lbl_8003D40C:
    mr r8, r5
lbl_8003D410:
    lwz r4, 0x28(r10)
    cmplwi r4, 0x0
    bne lbl_8003D424
    li r4, -0x1
    b lbl_8003D44C
lbl_8003D424:
    lha r4, 0x0(r4)
    extsh. r0, r4
    bgt lbl_8003D438
    li r4, -0x1
    b lbl_8003D44C
lbl_8003D438:
    cmpw r8, r4
    blt lbl_8003D448
    li r4, -0x1
    b lbl_8003D44C
lbl_8003D448:
    mr r4, r8
lbl_8003D44C:
    cmpwi r4, 0x0
    blt lbl_8003D46C
    lwz r0, 0x8(r9)
    cmpw r0, r4
    bne lbl_8003D46C
    lwz r0, 0x0(r9)
    clrrwi r0, r0, 1
    stw r0, 0x0(r9)
lbl_8003D46C:
    addi r6, r6, 0x40
    bdnz lbl_8003D3C8
    blr
lbl_8003D478:
    li r7, 0x0
    li r0, 0x4
    mr r6, r7
    mtctr r0
lbl_8003D488:
    lwz r4, 0x16c(r3)
    lwz r5, 0x3c(r4)
    lwzx r4, r5, r6
    clrlwi r0, r4, 30
    cmplwi r0, 0x3
    beq lbl_8003D4A8
    clrrwi r0, r4, 1
    stwx r0, r5, r6
lbl_8003D4A8:
    lwz r4, 0x16c(r3)
    addi r6, r6, 0x40
    lwz r5, 0x3c(r4)
    lwzx r4, r5, r6
    clrlwi r0, r4, 30
    cmplwi r0, 0x3
    beq lbl_8003D4CC
    clrrwi r0, r4, 1
    stwx r0, r5, r6
lbl_8003D4CC:
    lwz r4, 0x16c(r3)
    addi r6, r6, 0x40
    lwz r5, 0x3c(r4)
    lwzx r4, r5, r6
    clrlwi r0, r4, 30
    cmplwi r0, 0x3
    beq lbl_8003D4F0
    clrrwi r0, r4, 1
    stwx r0, r5, r6
lbl_8003D4F0:
    lwz r4, 0x16c(r3)
    addi r6, r6, 0x40
    lwz r5, 0x3c(r4)
    lwzx r4, r5, r6
    clrlwi r0, r4, 30
    cmplwi r0, 0x3
    beq lbl_8003D514
    clrrwi r0, r4, 1
    stwx r0, r5, r6
lbl_8003D514:
    lwz r4, 0x16c(r3)
    addi r6, r6, 0x40
    lwz r5, 0x3c(r4)
    lwzx r4, r5, r6
    clrlwi r0, r4, 30
    cmplwi r0, 0x3
    beq lbl_8003D538
    clrrwi r0, r4, 1
    stwx r0, r5, r6
lbl_8003D538:
    addi r6, r6, 0x40
    addi r7, r7, 0x4
    bdnz lbl_8003D488
    blr
}

asm void fn_8003D548() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r0, 0x150(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8003D578
    li r3, 0x0
    b lbl_8003D6B4
lbl_8003D578:
    lwz r0, 0x150(r31)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8003D58C
    li r3, 0x0
    b lbl_8003D6B4
lbl_8003D58C:
    lwz r0, 0x868(r30)
    cmpwi r0, 0x0
    beq lbl_8003D5A0
    li r3, 0x0
    b lbl_8003D6B4
lbl_8003D5A0:
    lwz r0, 0x868(r31)
    cmpwi r0, 0x0
    beq lbl_8003D5B4
    li r3, 0x0
    b lbl_8003D6B4
lbl_8003D5B4:
    lwz r0, 0x2c8(r30)
    cmpwi r0, 0x0
    bne lbl_8003D5C8
    li r3, 0x0
    b lbl_8003D6B4
lbl_8003D5C8:
    lwz r0, 0x15c(r30)
    cmpwi r0, -0x1
    bne lbl_8003D5DC
    li r3, 0x0
    b lbl_8003D6B4
lbl_8003D5DC:
    lwz r4, 0x8cc(r30)
    mr r3, r31
    bl fn_8003C5F8
    cmpwi r3, 0x0
    beq lbl_8003D5F8
    li r3, 0x0
    b lbl_8003D6B4
lbl_8003D5F8:
    lwz r0, 0x160(r31)
    cmpwi r0, -0x1
    bne lbl_8003D60C
    li r3, 0x0
    b lbl_8003D6B4
lbl_8003D60C:
    lwz r0, 0x12c(r30)
    rlwinm. r0, r0, 0, 5, 5
    beq lbl_8003D620
    li r3, 0x0
    b lbl_8003D6B4
lbl_8003D620:
    lwz r0, 0x130(r31)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8003D634
    li r3, 0x0
    b lbl_8003D6B4
lbl_8003D634:
    lwz r0, 0x854(r31)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_8003D648
    li r3, 0x0
    b lbl_8003D6B4
lbl_8003D648:
    lwz r4, 0x138(r30)
    lwz r3, 0x128(r31)
    rlwinm. r0, r4, 0, 24, 24
    beq lbl_8003D670
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_8003D6B0
    rlwinm. r0, r3, 0, 27, 27
    bne lbl_8003D6B0
    li r3, 0x0
    b lbl_8003D6B4
lbl_8003D670:
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_8003D688
    rlwinm. r0, r3, 0, 17, 17
    beq lbl_8003D6B0
    li r3, 0x0
    b lbl_8003D6B4
lbl_8003D688:
    rlwinm. r0, r4, 0, 23, 23
    beq lbl_8003D6B0
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_8003D6A0
    li r3, 0x0
    b lbl_8003D6B4
lbl_8003D6A0:
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_8003D6B0
    li r3, 0x0
    b lbl_8003D6B4
lbl_8003D6B0:
    li r3, 0x1
lbl_8003D6B4:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8003D6CC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_8003D6F0
    mr r5, r4
    li r4, 0x0
    bl damage_rumble_if_not_cpu
lbl_8003D6F0:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8003D700() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r5, r4
    stw r0, 0x14(r1)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_8003D734
    srwi r0, r5, 31
    li r4, 0x0
    add r0, r0, r5
    srawi r5, r0, 1
    addi r5, r5, 0xa
    bl damage_rumble_if_not_cpu
lbl_8003D734:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8003D744() {
    nofralloc
    lis r7, lbl_802261D8@ha
    addi r8, r7, lbl_802261D8@l
    lwz r7, 0x221c(r8)
    lwz r7, 0x14(r7)
    cmpwi r7, 0x0
    bne lbl_8003D764
    li r3, 0x0
    blr
lbl_8003D764:
    lwz r9, 0x0(r3)
    rlwinm. r7, r9, 0, 27, 28
    bne lbl_8003D77C
    lwz r4, 0x0(r4)
    rlwinm. r4, r4, 0, 27, 28
    beq lbl_8003D784
lbl_8003D77C:
    li r3, 0x0
    blr
lbl_8003D784:
    lwz r4, 0x14(r8)
    cmpwi r4, 0x2
    beq lbl_8003D798
    cmpwi r4, 0x4
    bne lbl_8003D7B8
lbl_8003D798:
    lha r4, 0x152(r8)
    cmpwi r4, 0x2
    bne lbl_8003D7B8
    lha r4, 0x40e(r8)
    cmpwi r4, 0x2
    bne lbl_8003D7B8
    li r3, 0x0
    blr
lbl_8003D7B8:
    lwz r4, 0x138(r3)
    andi. r4, r4, 0x4800
    cmplwi r4, 0x4800
    bne lbl_8003D7D0
    li r5, 0x7d0
    b lbl_8003D81C
lbl_8003D7D0:
    cmpwi r5, 0x13
    bgt lbl_8003D7E0
    li r5, 0x64
    b lbl_8003D81C
lbl_8003D7E0:
    cmpwi r5, 0x14
    blt lbl_8003D7F8
    cmpwi r5, 0x1d
    bgt lbl_8003D7F8
    li r5, 0xc8
    b lbl_8003D81C
lbl_8003D7F8:
    cmpwi r5, 0x1e
    blt lbl_8003D810
    cmpwi r5, 0x27
    bgt lbl_8003D810
    li r5, 0x12c
    b lbl_8003D81C
lbl_8003D810:
    cmpwi r5, 0x28
    blt lbl_8003D81C
    li r5, 0x1f4
lbl_8003D81C:
    lis r4, lbl_802261D8@ha
    addi r7, r4, lbl_802261D8@l
    lwz r4, 0x8(r7)
    rlwinm. r4, r4, 0, 1, 1
    beq lbl_8003D8C4
    rlwinm. r4, r9, 0, 7, 7
    beq lbl_8003D868
    lwz r3, 0x974(r3)
    cmplwi r3, 0x0
    bne lbl_8003D84C
    li r3, 0x0
    blr
lbl_8003D84C:
    lwz r3, 0x4(r3)
    lwz r3, 0x0(r3)
    lwz r3, 0x18(r3)
    mulli r3, r3, 0x2bc
    add r3, r7, r3
    addi r3, r3, 0x14c
    b lbl_8003D878
lbl_8003D868:
    lwz r3, 0x18(r3)
    mulli r3, r3, 0x2bc
    add r3, r7, r3
    addi r3, r3, 0x14c
lbl_8003D878:
    mr r7, r3
    li r9, 0x0
    li r8, 0x0
    li r11, 0x0
    b lbl_8003D8B4
lbl_8003D88C:
    lwz r10, 0xbc(r7)
    cmplwi r10, 0x0
    beq lbl_8003D8AC
    lha r4, 0x164(r10)
    lha r3, 0x166(r10)
    lwz r0, 0x18(r10)
    add r8, r8, r4
    add r9, r9, r3
lbl_8003D8AC:
    addi r7, r7, 0x4
    addi r11, r11, 0x1
lbl_8003D8B4:
    extsh r3, r11
    cmpwi r3, 0x3
    blt lbl_8003D88C
    b lbl_8003D8F8
lbl_8003D8C4:
    rlwinm. r4, r9, 0, 7, 7
    lwz r0, 0x18(r3)
    lha r8, 0x164(r3)
    lha r9, 0x166(r3)
    beq lbl_8003D8F8
    lwz r3, 0x974(r3)
    cmplwi r3, 0x0
    beq lbl_8003D8F8
    lwz r3, 0x4(r3)
    lwz r3, 0x0(r3)
    lha r8, 0x164(r3)
    lha r9, 0x166(r3)
    lwz r0, 0x18(r3)
lbl_8003D8F8:
    mulli r0, r0, 0x2bc
    lis r3, lbl_802261D8@ha
    lis r4, 0xcccd
    addi r3, r3, lbl_802261D8@l
    add r3, r3, r0
    cmpwi r6, 0x1
    subi r0, r4, 0x3333
    lwzu r4, 0x17c(r3)
    mulhwu r0, r0, r4
    srwi r0, r0, 3
    mulli r0, r0, 0xa
    subf r4, r0, r4
    beq lbl_8003D988
    bge lbl_8003D93C
    cmpwi r6, 0x0
    bge lbl_8003D948
    b lbl_8003D9F8
lbl_8003D93C:
    cmpwi r6, 0x3
    bge lbl_8003D9F8
    b lbl_8003D9C8
lbl_8003D948:
    extsh r6, r8
    extsh r0, r9
    add r0, r6, r0
    lis r6, 0x99
    mullw r5, r5, r0
    lwz r7, 0x0(r3)
    subi r0, r6, 0x698a
    add r5, r7, r5
    stw r5, 0x0(r3)
    lwz r5, 0x0(r3)
    cmplw r5, r0
    blt lbl_8003D9F8
    addis r4, r4, 0x99
    subi r0, r4, 0x698a
    stw r0, 0x0(r3)
    b lbl_8003D9F8
lbl_8003D988:
    extsh r6, r8
    extsh r0, r9
    add r0, r6, r0
    lis r6, 0x99
    mullw r5, r5, r0
    lwz r7, 0x0(r3)
    subi r0, r6, 0x698a
    add r5, r7, r5
    stw r5, 0x0(r3)
    lwz r5, 0x0(r3)
    cmplw r5, r0
    blt lbl_8003D9F8
    addis r4, r4, 0x99
    subi r0, r4, 0x698a
    stw r0, 0x0(r3)
    b lbl_8003D9F8
lbl_8003D9C8:
    lwz r7, 0x0(r3)
    lis r6, 0x99
    subi r0, r6, 0x698a
    add r5, r5, r7
    addi r5, r5, 0x64
    stw r5, 0x0(r3)
    lwz r5, 0x0(r3)
    cmplw r5, r0
    blt lbl_8003D9F8
    addis r4, r4, 0x99
    subi r0, r4, 0x698a
    stw r0, 0x0(r3)
lbl_8003D9F8:
    li r3, 0x0
    blr
}

asm void counter_hit_check() {
    nofralloc
    lwz r0, 0x0(r3)
    addi r6, r3, 0x164
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_8003DA28
    lwz r5, 0x974(r3)
    cmplwi r5, 0x0
    beq lbl_8003DA28
    lwz r5, 0x4(r5)
    lwz r5, 0x0(r5)
    addi r6, r5, 0x164
lbl_8003DA28:
    lwz r0, 0x128(r4)
    li r5, 0x80
    clrrwi. r0, r0, 31
    bne lbl_8003DA44
    lwz r0, 0x140(r4)
    rlwinm. r0, r0, 0, 2, 3
    beq lbl_8003DA7C
lbl_8003DA44:
    lwz r0, 0x140(r4)
    oris r0, r0, 0x200
    stw r0, 0x140(r4)
    lwz r0, 0x138(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8003DA64
    li r5, 0xa0
    b lbl_8003DA7C
lbl_8003DA64:
    lha r0, 0x0(r6)
    cmpwi r0, 0x0
    bne lbl_8003DA78
    li r5, 0xa0
    b lbl_8003DA7C
lbl_8003DA78:
    li r5, 0x80
lbl_8003DA7C:
    mr r3, r5
    blr
}

asm void fn_8003DA84() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    li r5, 0x1
    stw r0, 0x34(r1)
    stmw r24, 0x10(r1)
    mr r25, r3
    mr r26, r4
    li r24, 0x0
    bl fn_8004189C
    lwz r0, 0x128(r26)
    mr r31, r3
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_8003DAC8
    lwz r0, 0x140(r26)
    li r28, 0x0
    andis. r29, r0, 0xb100
    b lbl_8003DAD4
lbl_8003DAC8:
    lwz r0, 0x140(r26)
    li r28, 0x0
    andis. r29, r0, 0xb000
lbl_8003DAD4:
    lwz r0, 0x2c0(r25)
    lwz r27, 0x1b0(r26)
    cmpwi r0, 0x0
    bne lbl_8003DAF0
    lwz r0, 0x1b0(r25)
    add r30, r0, r31
    b lbl_8003DBB4
lbl_8003DAF0:
    lwz r6, 0x1b0(r25)
    mr r3, r26
    lwz r0, 0x2b8(r25)
    mr r4, r25
    li r5, 0x1
    add r30, r6, r0
    bl fn_8004189C
    srawi r4, r3, 31
    xor r0, r4, r3
    subf r0, r4, r0
    cmpwi r0, 0x4000
    ble lbl_8003DB24
    oris r24, r24, 0x40
lbl_8003DB24:
    rlwinm. r0, r24, 0, 9, 9
    beq lbl_8003DB74
    subf r3, r30, r27
    addi r0, r3, -0x8000
    slwi r0, r0, 16
    srawi r0, r0, 16
    srawi r3, r0, 31
    xor r0, r3, r0
    subf r0, r3, r0
    cmpwi r0, 0x4000
    bge lbl_8003DBB4
    srawi r3, r31, 31
    xor r0, r3, r31
    subf r0, r3, r0
    cmpwi r0, 0x4000
    ble lbl_8003DBB4
    lwz r0, 0x1b0(r25)
    oris r29, r29, 0x80
    add r30, r0, r31
    b lbl_8003DBB4
lbl_8003DB74:
    subf r3, r30, r27
    addi r0, r3, -0x8000
    slwi r0, r0, 16
    srawi r0, r0, 16
    srawi r3, r0, 31
    xor r0, r3, r0
    subf r0, r3, r0
    cmpwi r0, 0x4000
    ble lbl_8003DBB4
    srawi r3, r31, 31
    xor r0, r3, r31
    subf r0, r3, r0
    cmpwi r0, 0x4000
    ble lbl_8003DBB4
    lwz r0, 0x1b0(r25)
    add r30, r0, r31
lbl_8003DBB4:
    subf r3, r30, r27
    ori r4, r29, 0x8
    addi r0, r3, -0x8000
    slwi r0, r0, 16
    srawi. r5, r0, 16
    bge lbl_8003DBD0
    ori r4, r29, 0x4
lbl_8003DBD0:
    srawi r3, r5, 31
    mr r29, r4
    xor r0, r3, r5
    subf r0, r3, r0
    cmpwi r0, 0x1555
    bge lbl_8003DBF0
    ori r29, r4, 0x1
    b lbl_8003DC08
lbl_8003DBF0:
    srawi r3, r5, 31
    xor r0, r3, r5
    subf r0, r3, r0
    cmpwi r0, 0x4e38
    ble lbl_8003DC08
    ori r29, r4, 0x2
lbl_8003DC08:
    stw r29, 0x140(r26)
    mr r3, r29
    stw r28, 0x144(r26)
    lmw r24, 0x10(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8003DC28() {
    nofralloc
    stwu r1, -0x20(r1)
    lis r0, 0x4330
    lfs f0, lbl_80278820(r2)
    lwz r6, 0x88c(r3)
    lwz r4, 0x894(r3)
    srawi r5, r6, 31
    lfs f1, lbl_80278770(r2)
    xor r6, r5, r6
    stfs f0, 0x1f8(r3)
    subf r6, r5, r6
    lfs f0, lbl_80278848(r2)
    clrlwi r5, r6, 16
    stfs f1, 0x1f4(r3)
    mulli r5, r5, 0x6
    lfd f4, lbl_80278850(r2)
    stw r0, 0x8(r1)
    lfd f1, lbl_80278858(r2)
    srawi r5, r5, 3
    stw r0, 0x10(r1)
    addze r6, r5
    lfs f3, lbl_80278860(r2)
    addi r6, r6, 0x2000
    subfic r4, r4, 0x41
    mullw r4, r6, r4
    stfs f0, 0x1e0(r3)
    lfd f2, lbl_80278768(r2)
    lwz r5, lbl_8027703C(r13)
    srawi r0, r4, 6
    addze r4, r0
    addi r0, r4, 0x2
    srawi r6, r0, 2
    addi r0, r6, 0x1000
    rlwinm r4, r0, 2, 16, 29
    lfsx f0, r5, r4
    rlwinm r0, r6, 2, 16, 29
    fneg f0, f0
    fmul f0, f4, f0
    frsp f0, f0
    stfs f0, 0x1dc(r3)
    lwz r4, lbl_8027703C(r13)
    lfsx f0, r4, r0
    fneg f0, f0
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x1e8(r3)
    lwz r4, 0x858(r3)
    lfs f0, 0x1dc(r3)
    addi r0, r4, 0xfa0
    xoris r0, r0, 0x8000
    fmuls f1, f3, f0
    stw r0, 0xc(r1)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    stfs f0, 0x1dc(r3)
    lwz r4, 0x858(r3)
    lfs f0, 0x1e8(r3)
    addi r0, r4, 0xfa0
    xoris r0, r0, 0x8000
    fmuls f1, f3, f0
    stw r0, 0x14(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    stfs f0, 0x1e8(r3)
    addi r1, r1, 0x20
    blr
}

asm void fn_8003DD34() {
    nofralloc
    lwz r4, 0x88c(r3)
    lfs f3, lbl_80278820(r2)
    srawi r0, r4, 31
    lfs f2, lbl_80278770(r2)
    xor r4, r0, r4
    lfs f0, lbl_80278848(r2)
    subf r4, r0, r4
    lfd f1, lbl_80278868(r2)
    clrlwi r4, r4, 16
    stw r4, 0x88c(r3)
    addi r0, r4, 0x2
    srawi r5, r0, 2
    stfs f3, 0x1f8(r3)
    addi r0, r5, 0x1000
    rlwinm r4, r0, 2, 16, 29
    stfs f2, 0x1f4(r3)
    rlwinm r0, r5, 2, 16, 29
    stfs f0, 0x1e0(r3)
    lwz r5, lbl_8027703C(r13)
    lfsx f0, r5, r4
    fneg f0, f0
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x1dc(r3)
    lwz r4, lbl_8027703C(r13)
    lfsx f0, r4, r0
    fneg f0, f0
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x1e8(r3)
    blr
}

asm void fn_8003DDB0() {
    nofralloc
    lwz r4, 0x88c(r3)
    lfs f3, lbl_80278820(r2)
    srawi r0, r4, 31
    lfs f2, lbl_80278770(r2)
    xor r4, r0, r4
    lfs f0, lbl_80278848(r2)
    subf r4, r0, r4
    lfd f1, lbl_80278868(r2)
    clrlwi r4, r4, 16
    stw r4, 0x88c(r3)
    addi r0, r4, 0x2
    srawi r5, r0, 2
    stfs f3, 0x1f8(r3)
    addi r0, r5, 0x1000
    rlwinm r4, r0, 2, 16, 29
    stfs f2, 0x1f4(r3)
    rlwinm r0, r5, 2, 16, 29
    stfs f0, 0x1e0(r3)
    lwz r5, lbl_8027703C(r13)
    lfsx f0, r5, r4
    fneg f0, f0
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x1dc(r3)
    lwz r4, lbl_8027703C(r13)
    lfsx f0, r4, r0
    fneg f0, f0
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x1e8(r3)
    blr
}

asm void fn_8003DE2C() {
    nofralloc
    lwz r5, 0x88c(r3)
    lwz r0, 0x894(r3)
    srawi r4, r5, 31
    lfs f3, lbl_80278820(r2)
    xor r5, r4, r5
    lfs f2, lbl_80278770(r2)
    subf r5, r4, r5
    lfs f0, lbl_80278848(r2)
    clrlwi r5, r5, 16
    lfd f1, lbl_80278870(r2)
    srwi r4, r5, 31
    add r4, r4, r5
    srawi r4, r4, 1
    addi r4, r4, 0x4000
    subfic r0, r0, 0x41
    mullw r0, r4, r0
    srawi r0, r0, 6
    addze r4, r0
    stw r4, 0x88c(r3)
    addi r0, r4, 0x2
    srawi r4, r0, 2
    stfs f3, 0x1f8(r3)
    addi r0, r4, 0x1000
    rlwinm r0, r0, 2, 16, 29
    stfs f2, 0x1f4(r3)
    stfs f0, 0x1e0(r3)
    lwz r4, lbl_8027703C(r13)
    lfsx f0, r4, r0
    fneg f0, f0
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x1dc(r3)
    stfs f2, 0x1e8(r3)
    blr
}

asm void calculate_air_fall_1() {
    nofralloc
    stwu r1, -0x20(r1)
    lfs f4, lbl_80278820(r2)
    lwz r5, 0x88c(r3)
    lwz r0, 0x894(r3)
    srawi r4, r5, 31
    lfs f3, lbl_80278770(r2)
    xor r5, r4, r5
    lfs f0, lbl_80278878(r2)
    subf r5, r4, r5
    lfd f2, lbl_80278880(r2)
    clrlwi r4, r5, 16
    lfd f1, lbl_80278858(r2)
    mulli r4, r4, 0x6
    srawi r4, r4, 3
    addze r4, r4
    addi r4, r4, 0x2000
    subfic r0, r0, 0x41
    mullw r0, r4, r0
    srawi r0, r0, 6
    addze r4, r0
    stw r4, 0x88c(r3)
    addi r0, r4, 0x2
    srawi r5, r0, 2
    stfs f4, 0x1f8(r3)
    addi r0, r5, 0x1000
    rlwinm r4, r0, 2, 16, 29
    stfs f3, 0x1f4(r3)
    rlwinm r0, r5, 2, 16, 29
    stfs f0, 0x1e0(r3)
    lwz r5, lbl_8027703C(r13)
    lfsx f0, r5, r4
    fneg f0, f0
    fmul f0, f2, f0
    frsp f0, f0
    stfs f0, 0x1dc(r3)
    lwz r4, lbl_8027703C(r13)
    lfsx f0, r4, r0
    fneg f0, f0
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x1e8(r3)
    lwz r0, 0x140(r3)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_8003DF74
    lfs f1, lbl_80278888(r2)
    lfs f0, 0x1dc(r3)
    fmuls f0, f1, f0
    stfs f0, 0x1dc(r3)
lbl_8003DF74:
    lwz r4, 0x858(r3)
    lis r0, 0x4330
    stw r0, 0x8(r1)
    addi r4, r4, 0xfa0
    lfs f3, lbl_80278860(r2)
    xoris r4, r4, 0x8000
    lfs f0, 0x1dc(r3)
    stw r4, 0xc(r1)
    lfd f2, lbl_80278768(r2)
    fmuls f1, f3, f0
    lfd f0, 0x8(r1)
    stw r0, 0x10(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    stfs f0, 0x1dc(r3)
    lwz r4, 0x858(r3)
    lfs f0, 0x1e8(r3)
    addi r0, r4, 0xfa0
    xoris r0, r0, 0x8000
    fmuls f1, f3, f0
    stw r0, 0x14(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    stfs f0, 0x1e8(r3)
    addi r1, r1, 0x20
    blr
}

asm void calculate_air_fall_2() {
    nofralloc
    stwu r1, -0x20(r1)
    lfs f4, lbl_80278820(r2)
    lwz r5, 0x88c(r4)
    lwz r0, 0x894(r4)
    srawi r3, r5, 31
    lfs f3, lbl_80278770(r2)
    xor r5, r3, r5
    lfs f0, lbl_80278878(r2)
    subf r5, r3, r5
    lfd f2, lbl_80278880(r2)
    clrlwi r3, r5, 16
    lfd f1, lbl_80278858(r2)
    mulli r3, r3, 0x6
    srawi r3, r3, 3
    addze r3, r3
    addi r3, r3, 0x2000
    subfic r0, r0, 0x41
    mullw r0, r3, r0
    srawi r0, r0, 6
    addze r3, r0
    stw r3, 0x88c(r4)
    addi r0, r3, 0x2
    srawi r5, r0, 2
    stfs f4, 0x1f8(r4)
    addi r0, r5, 0x1000
    rlwinm r3, r0, 2, 16, 29
    stfs f3, 0x1f4(r4)
    rlwinm r0, r5, 2, 16, 29
    stfs f0, 0x1e0(r4)
    lwz r5, lbl_8027703C(r13)
    lfsx f0, r5, r3
    fneg f0, f0
    fmul f0, f2, f0
    frsp f0, f0
    stfs f0, 0x1dc(r4)
    lwz r3, lbl_8027703C(r13)
    lfsx f0, r3, r0
    fneg f0, f0
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x1e8(r4)
    lwz r0, 0x140(r4)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_8003E0A0
    lfs f1, lbl_80278888(r2)
    lfs f0, 0x1dc(r4)
    fmuls f0, f1, f0
    stfs f0, 0x1dc(r4)
lbl_8003E0A0:
    lwz r3, 0x858(r4)
    lis r0, 0x4330
    stw r0, 0x8(r1)
    addi r3, r3, 0xfa0
    lfs f3, lbl_80278860(r2)
    xoris r3, r3, 0x8000
    lfs f0, 0x1dc(r4)
    stw r3, 0xc(r1)
    lfd f2, lbl_80278768(r2)
    fmuls f1, f3, f0
    lfd f0, 0x8(r1)
    stw r0, 0x10(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    stfs f0, 0x1dc(r4)
    lwz r3, 0x858(r4)
    lfs f0, 0x1e8(r4)
    addi r0, r3, 0xfa0
    xoris r0, r0, 0x8000
    fmuls f1, f3, f0
    stw r0, 0x14(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    stfs f0, 0x1e8(r4)
    addi r1, r1, 0x20
    blr
}

asm void fn_8003E10C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r3
    lis r3, lbl_801FE768@ha
    lwz r0, 0x278(r30)
    addi r31, r3, lbl_801FE768@l
    addi r3, r31, 0x0
    stw r0, 0x8(r1)
    lwz r4, 0x25c(r30)
    lwz r5, 0x260(r30)
    lwz r6, 0x264(r30)
    lwz r7, 0x26c(r30)
    lwz r8, 0x274(r30)
    lwz r9, 0x268(r30)
    lwz r10, 0x270(r30)
    crclr 6
    bl GLIB_DPrintf
    lwz r4, 0x27c(r30)
    addi r3, r31, 0x2c
    lwz r5, 0x280(r30)
    lwz r6, 0x284(r30)
    lwz r7, 0x288(r30)
    crclr 6
    bl GLIB_DPrintf
    lwz r4, 0x28c(r30)
    addi r3, r31, 0x44
    lwz r5, 0x290(r30)
    crclr 6
    bl GLIB_DPrintf
    lwz r4, 0x294(r30)
    addi r3, r31, 0x50
    lwz r5, 0x298(r30)
    crclr 6
    bl GLIB_DPrintf
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8003E1B8() {
    nofralloc
    stwu r1, -0x20(r1)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_8003E2A0
    lwz r0, 0x1c(r3)
    cmpwi r0, 0x22
    beq lbl_8003E224
    bge lbl_8003E260
    cmpwi r0, 0x8
    beq lbl_8003E1E4
    b lbl_8003E260
lbl_8003E1E4:
    lwz r0, 0x854(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8003E260
    xoris r4, r4, 0x8000
    lis r0, 0x4330
    stw r4, 0xc(r1)
    lfd f2, lbl_80278898(r2)
    stw r0, 0x8(r1)
    lfs f0, lbl_80278890(r2)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r4, 0x14(r1)
    b lbl_8003E260
lbl_8003E224:
    lwz r0, 0x854(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8003E260
    xoris r4, r4, 0x8000
    lis r0, 0x4330
    stw r4, 0x14(r1)
    lfd f2, lbl_80278898(r2)
    stw r0, 0x10(r1)
    lfs f0, lbl_80278894(r2)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r4, 0xc(r1)
lbl_8003E260:
    lwz r0, 0x150(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8003E2A0
    lwz r5, 0x974(r3)
    lwz r5, 0x4(r5)
    cmplwi r5, 0x0
    beq lbl_8003E2A0
    lwz r5, 0x0(r5)
    lwz r0, 0x854(r5)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_8003E2A0
    lwz r0, 0x290(r5)
    slwi r3, r4, 6
    subf r0, r3, r0
    stw r0, 0x290(r5)
    b lbl_8003E2A4
lbl_8003E2A0:
    stw r4, 0x280(r3)
lbl_8003E2A4:
    addi r1, r1, 0x20
    blr
}

asm void damage_multiplier() {
    nofralloc
    stwu r1, -0x20(r1)
    lwz r0, 0x1c(r3)
    cmpwi r0, 0x22
    beq lbl_8003E30C
    bge lbl_8003E348
    cmpwi r0, 0x8
    beq lbl_8003E2CC
    b lbl_8003E348
lbl_8003E2CC:
    lwz r0, 0x854(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8003E348
    xoris r4, r4, 0x8000
    lis r0, 0x4330
    stw r4, 0xc(r1)
    lfd f2, lbl_80278898(r2)
    stw r0, 0x8(r1)
    lfs f0, lbl_80278890(r2)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r4, 0x14(r1)
    b lbl_8003E348
lbl_8003E30C:
    lwz r0, 0x854(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8003E348
    xoris r4, r4, 0x8000
    lis r0, 0x4330
    stw r4, 0x14(r1)
    lfd f2, lbl_80278898(r2)
    stw r0, 0x10(r1)
    lfs f0, lbl_80278894(r2)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r4, 0xc(r1)
lbl_8003E348:
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_8003E394
    lwz r0, 0x150(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8003E394
    lwz r5, 0x974(r3)
    lwz r5, 0x4(r5)
    cmplwi r5, 0x0
    beq lbl_8003E394
    lwz r5, 0x0(r5)
    lwz r0, 0x854(r5)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_8003E394
    lwz r0, 0x290(r5)
    slwi r3, r4, 6
    subf r0, r3, r0
    stw r0, 0x290(r5)
    b lbl_8003E3A0
lbl_8003E394:
    lwz r0, 0x280(r3)
    add r0, r0, r4
    stw r0, 0x280(r3)
lbl_8003E3A0:
    addi r1, r1, 0x20
    blr
}

asm void fn_8003E3A8() {
    nofralloc
    lwz r5, 0x260(r3)
    cmpwi r5, 0x0
    bltlr
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 28, 28
    bnelr
    subf r0, r4, r5
    stw r0, 0x260(r3)
    lwz r0, 0x264(r3)
    subf r0, r4, r0
    stw r0, 0x264(r3)
    lwz r0, 0x260(r3)
    cmpwi r0, 0x0
    bge lbl_8003E3E8
    li r0, 0x0
    stw r0, 0x260(r3)
lbl_8003E3E8:
    lwz r0, 0x264(r3)
    cmpwi r0, 0x0
    bgelr
    li r0, 0x0
    stw r0, 0x264(r3)
    blr
}

asm void heal_chr() {
    nofralloc
    lwz r5, 0x260(r3)
    cmpwi r5, 0x0
    bltlr
    lwz r0, 0x130(r3)
    andis. r0, r0, 0x81
    bnelr
    lwz r6, 0x0(r3)
    clrlwi. r0, r6, 31
    beqlr
    rlwinm. r0, r6, 0, 28, 28
    bnelr
    subf r0, r4, r5
    stw r0, 0x260(r3)
    lwz r0, 0x264(r3)
    subf r0, r4, r0
    stw r0, 0x264(r3)
    lwz r0, 0x260(r3)
    cmpwi r0, 0x0
    bge lbl_8003E454
    li r0, 0x0
    stw r0, 0x260(r3)
lbl_8003E454:
    lwz r0, 0x264(r3)
    cmpwi r0, 0x0
    bgelr
    li r0, 0x0
    stw r0, 0x264(r3)
    blr
}

asm void calculate_new_chakra() {
    nofralloc
    lwz r0, 0x854(r3)
    rlwinm. r0, r0, 0, 28, 28
    bnelr
    lwz r5, 0x154(r3)
    rlwinm. r0, r5, 0, 29, 29
    bnelr
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_8003E55C
    lwz r0, 0x150(r3)
    rlwinm. r0, r0, 0, 22, 22
    beqlr
    lwz r4, 0x974(r3)
    lwz r6, 0x4(r4)
    cmplwi r6, 0x0
    beqlr
    lwz r4, 0x0(r6)
    lwz r0, 0x854(r4)
    rlwinm. r0, r0, 0, 28, 28
    bnelr
    lwz r4, 0x154(r4)
    rlwinm. r0, r4, 0, 29, 29
    bnelr
    clrrwi. r0, r4, 31
    beq lbl_8003E504
    lwz r0, 0x2bc(r3)
    lis r4, 0x5555
    addi r4, r4, 0x5556
    lwz r5, 0x290(r3)
    mulli r0, r0, 0x3c
    srawi r0, r0, 2
    addze r0, r0
    mulhw r4, r4, r0
    srwi r0, r4, 31
    add r0, r4, r0
    add r0, r5, r0
    stw r0, 0x290(r3)
    b lbl_8003E520
lbl_8003E504:
    lwz r0, 0x2bc(r3)
    lwz r4, 0x290(r3)
    mulli r0, r0, 0x3c
    srawi r0, r0, 2
    addze r0, r0
    add r0, r4, r0
    stw r0, 0x290(r3)
lbl_8003E520:
    lwz r0, 0x250(r3)
    cmpwi r0, 0x2d
    bnelr
    lwz r4, 0x0(r6)
    lwz r0, 0x154(r4)
    clrrwi. r0, r0, 31
    beq lbl_8003E54C
    lwz r4, 0x290(r3)
    addi r0, r4, 0xa0
    stw r0, 0x290(r3)
    blr
lbl_8003E54C:
    lwz r4, 0x290(r3)
    addi r0, r4, 0x1e0
    stw r0, 0x290(r3)
    blr
lbl_8003E55C:
    lwz r0, 0x148(r3)
    rlwinm. r0, r0, 0, 20, 20
    beqlr
    lwz r4, 0x138(r3)
    rlwinm. r0, r4, 0, 30, 30
    bnelr
    rlwinm. r0, r4, 0, 18, 18
    bnelr
    clrrwi. r0, r5, 31
    beq lbl_8003E5AC
    lwz r0, 0x2bc(r3)
    lis r4, 0x5555
    addi r4, r4, 0x5556
    mulli r0, r0, 0x3c
    srawi r0, r0, 2
    addze r0, r0
    mulhw r4, r4, r0
    srwi r0, r4, 31
    add r4, r4, r0
    b lbl_8003E5BC
lbl_8003E5AC:
    lwz r0, 0x2bc(r3)
    mulli r0, r0, 0x3c
    srawi r0, r0, 2
    addze r4, r0
lbl_8003E5BC:
    lwz r0, 0x290(r3)
    add r0, r0, r4
    stw r0, 0x290(r3)
    lwz r0, 0x250(r3)
    cmpwi r0, 0x2d
    bnelr
    lwz r0, 0x154(r3)
    li r4, 0x1e0
    clrrwi. r0, r0, 31
    beq lbl_8003E5E8
    li r4, 0xa0
lbl_8003E5E8:
    lwz r0, 0x290(r3)
    add r0, r0, r4
    stw r0, 0x290(r3)
    blr
}

asm void damage_handler() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stmw r27, 0x1c(r1)
    mr r28, r3
    li r29, 0x0
    li r3, 0x0
    bl fn_8004F234
    lwz r0, 0x260(r28)
    mr r30, r3
    cmpwi r0, 0x0
    blt lbl_8003EF98
    lwz r0, 0x130(r28)
    andis. r0, r0, 0x81
    bne lbl_8003EF98
    lwz r0, 0x28c(r28)
    cmpwi r0, -0x2
    beq lbl_8003E91C
    lwz r0, 0x154(r28)
    rlwinm. r0, r0, 0, 6, 6
    beq lbl_8003E658
    li r0, 0x0
    stw r0, 0x28c(r28)
    b lbl_8003E91C
lbl_8003E658:
    cmpwi r30, 0x0
    bne lbl_8003E88C
    lwz r3, 0x300(r28)
    cmpwi r3, 0x0
    ble lbl_8003E68C
    subi r0, r3, 0x1
    stw r0, 0x300(r28)
    lwz r0, 0x300(r28)
    cmpwi r0, 0x0
    bgt lbl_8003E68C
    lwz r0, 0x134(r28)
    rlwinm r0, r0, 0, 24, 22
    stw r0, 0x134(r28)
lbl_8003E68C:
    lwz r0, 0x28c(r28)
    cmpwi r0, 0x3c00
    bge lbl_8003E88C
    lwz r0, 0x154(r28)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_8003E77C
    lwz r0, 0x0(r28)
    li r31, 0x1
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_8003E704
    lwz r3, 0x974(r28)
    lwz r3, 0x8(r3)
    cmplwi r3, 0x0
    beq lbl_8003E704
    lwz r3, 0x0(r3)
    lwz r0, 0x150(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8003E6E4
    lwz r0, 0x128(r3)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_8003E6E4
    li r31, 0x0
lbl_8003E6E4:
    lwz r0, 0x138(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8003E6F4
    li r31, 0x0
lbl_8003E6F4:
    bl fn_8010D864
    cmpwi r3, 0x0
    beq lbl_8003E704
    li r31, 0x0
lbl_8003E704:
    lis r3, 0x1001
    lwz r4, 0x128(r28)
    addi r0, r3, -0x8000
    li r27, 0x1
    and. r0, r4, r0
    beq lbl_8003E720
    li r27, 0x0
lbl_8003E720:
    lwz r0, 0x138(r28)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8003E730
    li r27, 0x0
lbl_8003E730:
    lis r3, 0x8
    lwz r4, 0x130(r28)
    addi r0, r3, 0x2
    and. r0, r4, r0
    beq lbl_8003E748
    li r27, 0x0
lbl_8003E748:
    mr r3, r28
    bl fn_8010D864
    cmpwi r3, 0x0
    beq lbl_8003E75C
    li r27, 0x0
lbl_8003E75C:
    cmpwi r27, 0x0
    beq lbl_8003E88C
    cmpwi r31, 0x0
    beq lbl_8003E88C
    mr r3, r28
    li r4, 0x1e0
    bl chakra_meter_add
    b lbl_8003E88C
lbl_8003E77C:
    lwz r0, 0x1c(r28)
    cmpwi r0, 0x8
    beq lbl_8003E814
    bge lbl_8003E88C
    cmpwi r0, 0x4
    beq lbl_8003E798
    b lbl_8003E88C
lbl_8003E798:
    lwz r0, 0x854(r28)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8003E88C
    lis r3, 0x1001
    lwz r4, 0x128(r28)
    addi r0, r3, -0x8000
    li r31, 0x1
    and. r0, r4, r0
    beq lbl_8003E7C0
    li r31, 0x0
lbl_8003E7C0:
    lwz r0, 0x138(r28)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8003E7D0
    li r31, 0x0
lbl_8003E7D0:
    lis r3, 0x8
    lwz r4, 0x130(r28)
    addi r0, r3, 0x2
    and. r0, r4, r0
    beq lbl_8003E7E8
    li r31, 0x0
lbl_8003E7E8:
    mr r3, r28
    bl fn_8010D864
    cmpwi r3, 0x0
    beq lbl_8003E7FC
    li r31, 0x0
lbl_8003E7FC:
    cmpwi r31, 0x0
    beq lbl_8003E88C
    mr r3, r28
    li r4, 0x3c
    bl chakra_meter_add
    b lbl_8003E88C
lbl_8003E814:
    lwz r0, 0x854(r28)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8003E88C
    lis r3, 0x1001
    lwz r4, 0x128(r28)
    addi r0, r3, -0x8000
    li r31, 0x1
    and. r0, r4, r0
    beq lbl_8003E83C
    li r31, 0x0
lbl_8003E83C:
    lwz r0, 0x138(r28)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8003E84C
    li r31, 0x0
lbl_8003E84C:
    lis r3, 0x8
    lwz r4, 0x130(r28)
    addi r0, r3, 0x2
    and. r0, r4, r0
    beq lbl_8003E864
    li r31, 0x0
lbl_8003E864:
    mr r3, r28
    bl fn_8010D864
    cmpwi r3, 0x0
    beq lbl_8003E878
    li r31, 0x0
lbl_8003E878:
    cmpwi r31, 0x0
    beq lbl_8003E88C
    mr r3, r28
    li r4, 0x23
    bl chakra_meter_add
lbl_8003E88C:
    lwz r0, 0x854(r28)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_8003E8FC
    lwz r4, 0x290(r28)
    cmpwi r4, 0x0
    bge lbl_8003E8B8
    mr r3, r28
    bl fn_8003F1EC
    li r0, 0x0
    stw r0, 0x290(r28)
    b lbl_8003E8CC
lbl_8003E8B8:
    ble lbl_8003E8CC
    mr r3, r28
    bl chakra_meter_add
    li r0, 0x0
    stw r0, 0x290(r28)
lbl_8003E8CC:
    lwz r0, 0x0(r28)
    rlwinm. r0, r0, 0, 18, 18
    beq lbl_8003E91C
    lwz r3, 0x28c(r28)
    subi r0, r3, 0x2a
    stw r0, 0x28c(r28)
    lwz r0, 0x28c(r28)
    cmpwi r0, 0x0
    bge lbl_8003E91C
    li r0, 0x0
    stw r0, 0x28c(r28)
    b lbl_8003E91C
lbl_8003E8FC:
    lwz r3, 0x28c(r28)
    subi r0, r3, 0x15
    stw r0, 0x28c(r28)
    lwz r0, 0x28c(r28)
    cmpwi r0, 0x0
    bge lbl_8003E91C
    li r0, 0x0
    stw r0, 0x28c(r28)
lbl_8003E91C:
    lwz r3, 0x0(r28)
    clrlwi. r0, r3, 31
    beq lbl_8003EF8C
    rlwinm. r0, r3, 0, 28, 28
    bne lbl_8003EF8C
    lis r3, lbl_802261D8@ha
    addi r31, r3, lbl_802261D8@l
    lwz r3, 0x221c(r31)
    lwz r0, 0x8(r3)
    cmpwi r0, 0x5
    beq lbl_8003EF8C
    cmpwi r30, 0x0
    bne lbl_8003EB9C
    lwz r0, 0x1c(r28)
    cmpwi r0, 0x8
    beq lbl_8003EA20
    bge lbl_8003E978
    cmpwi r0, 0x4
    beq lbl_8003E990
    bge lbl_8003EAF8
    cmpwi r0, 0x3
    bge lbl_8003E9D8
    b lbl_8003EAF8
lbl_8003E978:
    cmpwi r0, 0x27
    beq lbl_8003EA68
    bge lbl_8003EAF8
    cmpwi r0, 0x1d
    beq lbl_8003EAA4
    b lbl_8003EAF8
lbl_8003E990:
    lwz r0, 0x854(r28)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8003EAF8
    lwz r3, 0x26c(r28)
    addi r0, r3, 0x1
    stw r0, 0x26c(r28)
    lwz r0, 0x26c(r28)
    cmpwi r0, 0x4
    blt lbl_8003EAF8
    li r0, 0x0
    stw r0, 0x26c(r28)
    lwz r3, 0x260(r28)
    lwz r0, 0x27c(r28)
    cmpw r3, r0
    bge lbl_8003EAF8
    addi r0, r3, 0x1
    stw r0, 0x260(r28)
    b lbl_8003EAF8
lbl_8003E9D8:
    lwz r0, 0x854(r28)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8003EAF8
    lwz r3, 0x26c(r28)
    addi r0, r3, 0x1
    stw r0, 0x26c(r28)
    lwz r0, 0x26c(r28)
    cmpwi r0, 0x14
    blt lbl_8003EAF8
    li r0, 0x0
    stw r0, 0x26c(r28)
    lwz r3, 0x260(r28)
    lwz r0, 0x27c(r28)
    cmpw r3, r0
    bge lbl_8003EAF8
    addi r0, r3, 0x1
    stw r0, 0x260(r28)
    b lbl_8003EAF8
lbl_8003EA20:
    lwz r0, 0x854(r28)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8003EAF8
    lwz r3, 0x26c(r28)
    addi r0, r3, 0x1
    stw r0, 0x26c(r28)
    lwz r0, 0x26c(r28)
    cmpwi r0, 0x28
    blt lbl_8003EAF8
    li r0, 0x0
    stw r0, 0x26c(r28)
    lwz r3, 0x260(r28)
    lwz r0, 0x27c(r28)
    cmpw r3, r0
    bge lbl_8003EAF8
    addi r0, r3, 0x1
    stw r0, 0x260(r28)
    b lbl_8003EAF8
lbl_8003EA68:
    lwz r3, 0x26c(r28)
    addi r0, r3, 0x1
    stw r0, 0x26c(r28)
    lwz r0, 0x26c(r28)
    cmpwi r0, 0x18
    blt lbl_8003EAF8
    li r0, 0x0
    stw r0, 0x26c(r28)
    lwz r0, 0x25c(r28)
    lwz r3, 0x260(r28)
    cmpw r0, r3
    bge lbl_8003EAF8
    subi r0, r3, 0x1
    stw r0, 0x260(r28)
    b lbl_8003EAF8
lbl_8003EAA4:
    lwz r0, 0x854(r28)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8003EAF8
    lwz r3, 0x2fc(r28)
    cmpwi r3, 0x0
    ble lbl_8003EAF8
    subi r0, r3, 0x1
    stw r0, 0x2fc(r28)
    lwz r3, 0x26c(r28)
    addi r0, r3, 0x1
    stw r0, 0x26c(r28)
    lwz r0, 0x26c(r28)
    cmpwi r0, 0x6
    blt lbl_8003EAF8
    li r0, 0x0
    stw r0, 0x26c(r28)
    lwz r3, 0x260(r28)
    cmpwi r3, 0x0
    ble lbl_8003EAF8
    subi r0, r3, 0x1
    stw r0, 0x260(r28)
lbl_8003EAF8:
    lis r3, 0x2000
    lwz r4, 0x154(r28)
    addi r0, r3, 0x2000
    and r3, r4, r0
    subis r0, r3, 0x2000
    cmplwi r0, 0x2000
    beq lbl_8003EB9C
    rlwinm. r0, r4, 0, 2, 2
    beq lbl_8003EB54
    lwz r3, 0x278(r28)
    addi r0, r3, 0x1
    stw r0, 0x278(r28)
    lwz r0, 0x278(r28)
    cmpwi r0, 0x14
    bne lbl_8003EB54
    li r0, 0x0
    stw r0, 0x278(r28)
    lwz r3, 0x260(r28)
    lwz r0, 0x27c(r28)
    cmpw r3, r0
    bge lbl_8003EB54
    addi r0, r3, 0x1
    stw r0, 0x260(r28)
lbl_8003EB54:
    lwz r0, 0x154(r28)
    rlwinm. r0, r0, 0, 18, 18
    beq lbl_8003EB9C
    lwz r3, 0x278(r28)
    addi r0, r3, 0x1
    stw r0, 0x278(r28)
    lwz r0, 0x278(r28)
    cmpwi r0, 0x14
    bne lbl_8003EB9C
    li r4, 0x0
    stw r4, 0x278(r28)
    lwz r3, 0x260(r28)
    subi r0, r3, 0x1
    stw r0, 0x260(r28)
    lwz r0, 0x260(r28)
    cmpwi r0, 0x0
    bge lbl_8003EB9C
    stw r4, 0x260(r28)
lbl_8003EB9C:
    lwz r3, 0x280(r28)
    cmpwi r3, 0x0
    bge lbl_8003EBD4
    lwz r0, 0x260(r28)
    add r0, r0, r3
    stw r0, 0x260(r28)
    lwz r0, 0x260(r28)
    cmpwi r0, 0x0
    bge lbl_8003EBC8
    li r0, 0x0
    stw r0, 0x260(r28)
lbl_8003EBC8:
    li r0, 0x0
    stw r0, 0x280(r28)
    b lbl_8003ED08
lbl_8003EBD4:
    beq lbl_8003ED08
    lwz r0, 0x154(r28)
    rlwinm. r0, r0, 0, 17, 17
    beq lbl_8003EBFC
    lwz r3, 0x221c(r31)
    lwz r0, 0x18(r3)
    cmpwi r0, 0x258
    bge lbl_8003EBFC
    li r0, 0x0
    stw r0, 0x280(r28)
lbl_8003EBFC:
    lwz r0, 0x280(r28)
    slwi r3, r0, 2
    addi r5, r3, 0x40
    cmpwi r5, 0xff
    ble lbl_8003EC14
    li r5, 0xff
lbl_8003EC14:
    lis r4, 0x6666
    mr r3, r28
    addi r0, r4, 0x6667
    li r4, 0x0
    mulhw r0, r0, r5
    srawi r0, r0, 2
    srwi r5, r0, 31
    add r5, r0, r5
    addi r5, r5, 0xa
    bl damage_rumble_if_not_cpu
    lwz r4, 0x260(r28)
    lis r3, 0x51ec
    lwz r0, 0x280(r28)
    subi r5, r3, 0x7ae1
    add r0, r4, r0
    stw r0, 0x260(r28)
    lwz r0, 0x280(r28)
    lwz r4, 0x264(r28)
    mulli r0, r0, 0x3c
    mulhw r0, r5, r0
    srawi r0, r0, 5
    srwi r3, r0, 31
    add r0, r0, r3
    add r0, r4, r0
    stw r0, 0x264(r28)
    lwz r0, 0x1c(r28)
    cmpwi r0, 0x27
    bne lbl_8003ECAC
    lwz r0, 0x280(r28)
    lwz r4, 0x25c(r28)
    mulli r0, r0, 0x46
    mulhw r0, r5, r0
    srawi r0, r0, 5
    srwi r3, r0, 31
    add r0, r0, r3
    add r0, r4, r0
    stw r0, 0x25c(r28)
    b lbl_8003ECD0
lbl_8003ECAC:
    lwz r0, 0x280(r28)
    lwz r4, 0x25c(r28)
    mulli r0, r0, 0x50
    mulhw r0, r5, r0
    srawi r0, r0, 5
    srwi r3, r0, 31
    add r0, r0, r3
    add r0, r4, r0
    stw r0, 0x25c(r28)
lbl_8003ECD0:
    lwz r0, 0x264(r28)
    lwz r3, 0x27c(r28)
    cmpw r0, r3
    ble lbl_8003ECE4
    stw r3, 0x264(r28)
lbl_8003ECE4:
    lwz r0, 0x25c(r28)
    lwz r3, 0x27c(r28)
    cmpw r0, r3
    ble lbl_8003ECF8
    stw r3, 0x25c(r28)
lbl_8003ECF8:
    lwz r3, 0x280(r28)
    li r0, 0x0
    stw r3, 0x288(r28)
    stw r0, 0x280(r28)
lbl_8003ED08:
    lwz r0, 0x124(r28)
    rlwinm. r0, r0, 0, 30, 30
    bne lbl_8003ED20
    lwz r0, 0x0(r28)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_8003ED6C
lbl_8003ED20:
    lwz r3, 0x260(r28)
    lwz r0, 0x27c(r28)
    cmpw r3, r0
    ble lbl_8003EFA0
    li r0, 0x0
    lis r3, lbl_802261D8@ha
    stw r0, 0x260(r28)
    addi r3, r3, lbl_802261D8@l
    stw r0, 0x264(r28)
    lwz r0, 0x14(r3)
    cmpwi r0, 0x6
    beq lbl_8003ED58
    cmpwi r0, 0x7
    bne lbl_8003EFA0
lbl_8003ED58:
    lwz r3, 0x221c(r31)
    lwz r0, 0x0(r3)
    oris r0, r0, 0x4000
    stw r0, 0x0(r3)
    b lbl_8003EFA0
lbl_8003ED6C:
    lwz r3, 0x260(r28)
    lwz r0, 0x27c(r28)
    cmpw r3, r0
    ble lbl_8003EFA0
    lwz r0, 0x10(r28)
    cmpwi r0, 0x0
    bne lbl_8003ED94
    lwz r3, 0x4(r28)
    li r4, 0x0
    bl set_rumble
lbl_8003ED94:
    mr r3, r28
    li r4, 0x0
    li r5, 0x78
    bl damage_rumble_if_not_cpu
    lwz r4, 0x0(r28)
    li r0, -0x1
    li r29, 0x1
    li r3, 0x0
    ori r4, r4, 0x10
    stw r4, 0x0(r28)
    stw r0, 0x260(r28)
    stw r0, 0x264(r28)
    stw r0, 0x25c(r28)
    stw r0, 0x2dc(r28)
    bl fn_8004F234
    cmpwi r3, 0x0
    beq lbl_8003EDE8
    lwz r4, 0x95c(r28)
    li r3, 0x1
    bl stats_update_total_special_jutsu_kos
    b lbl_8003EE04
lbl_8003EDE8:
    li r3, 0x0
    bl fn_8004F2D8
    cmpwi r3, 0x0
    beq lbl_8003EE04
    lwz r4, 0x95c(r28)
    li r3, 0x1
    bl stats_update_total_special_jutsu_kos
lbl_8003EE04:
    lis r3, lbl_802261D8@ha
    addi r5, r3, lbl_802261D8@l
    lwz r0, 0x8(r5)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_8003EE24
    lwz r0, 0x12c(r28)
    oris r0, r0, 0x20
    stw r0, 0x12c(r28)
lbl_8003EE24:
    lwz r0, 0x0(r28)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_8003EEA4
    lwz r0, 0x1c(r28)
    cmpwi r0, 0xe
    beq lbl_8003EE40
    b lbl_8003EEA4
lbl_8003EE40:
    lwz r3, 0x974(r28)
    lwz r6, 0x8(r3)
    cmplwi r6, 0x0
    beq lbl_8003EEA4
    lwz r4, 0x0(r6)
    lwz r0, 0x260(r4)
    cmpwi r0, -0x1
    beq lbl_8003EEA4
    lwz r3, 0x0(r4)
    li r0, -0x1
    oris r3, r3, 0x1000
    ori r3, r3, 0x10
    stw r3, 0x0(r4)
    lwz r4, 0x0(r6)
    lwz r3, 0x12c(r4)
    oris r3, r3, 0x400
    stw r3, 0x12c(r4)
    lwz r3, 0x0(r6)
    stw r0, 0x260(r3)
    lwz r3, 0x0(r6)
    stw r0, 0x25c(r3)
    lwz r3, 0x0(r6)
    stw r0, 0x2dc(r3)
    lwz r3, 0x0(r6)
    stw r0, 0x830(r3)
lbl_8003EEA4:
    lwz r0, 0x0(r28)
    clrlwi. r0, r0, 31
    beq lbl_8003EFA0
    lis r3, 0x8000
    lwz r4, 0x8(r5)
    addi r0, r3, 0xc
    and. r0, r4, r0
    beq lbl_8003EFA0
    lwz r0, 0x10(r28)
    cmpwi r0, 0x0
    beq lbl_8003EFA0
    lis r3, lbl_802261D8@ha
    addi r5, r3, lbl_802261D8@l
    lha r0, 0x152(r5)
    cmpwi r0, 0x2
    bne lbl_8003EF08
    lwz r4, 0x1b0(r5)
    lis r3, 0xf
    addi r0, r3, 0x423f
    addi r3, r4, 0x1
    cmpw r3, r0
    stw r3, 0x1b0(r5)
    ble lbl_8003EF34
    stw r0, 0x1b0(r5)
    b lbl_8003EF34
lbl_8003EF08:
    lha r0, 0x40e(r5)
    cmpwi r0, 0x2
    bne lbl_8003EF34
    lwz r4, 0x46c(r5)
    lis r3, 0xf
    addi r0, r3, 0x423f
    addi r3, r4, 0x1
    cmpw r3, r0
    stw r3, 0x46c(r5)
    ble lbl_8003EF34
    stw r0, 0x46c(r5)
lbl_8003EF34:
    lwz r0, 0x0(r28)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_8003EFA0
    lwz r0, 0x140(r28)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_8003EFA0
    lwz r0, 0x128(r28)
    rlwinm. r0, r0, 0, 11, 11
    bne lbl_8003EFA0
    li r0, 0x3
    mr r3, r28
    stw r0, 0x8(r1)
    addi r5, r1, 0x8
    li r4, 0x0
    li r6, 0x0
    lwz r0, 0x0(r28)
    clrrwi r0, r0, 1
    stw r0, 0x0(r28)
    bl fn_80034808
    mr r3, r28
    bl fn_800D091C
    b lbl_8003EFA0
lbl_8003EF8C:
    li r0, 0x0
    stw r0, 0x280(r28)
    b lbl_8003EFA0
lbl_8003EF98:
    li r0, 0x0
    stw r0, 0x280(r28)
lbl_8003EFA0:
    lwz r0, 0x25c(r28)
    lwz r3, 0x260(r28)
    cmpw r0, r3
    ble lbl_8003EFB4
    stw r3, 0x25c(r28)
lbl_8003EFB4:
    lis r3, 0x1001
    lwz r4, 0x128(r28)
    addi r0, r3, -0x8000
    and. r0, r4, r0
    bne lbl_8003EFD4
    mr r3, r28
    li r4, 0x2
    bl guard_meter_add
lbl_8003EFD4:
    mr r3, r29
    lmw r27, 0x1c(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void guard_break_check() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r26, 0x8(r1)
    mr r26, r3
    mr r27, r4
    mr r28, r5
    mr r29, r6
    li r30, 0x1
    lwz r0, 0x0(r4)
    lwz r3, 0x294(r4)
    rlwinm. r0, r0, 0, 7, 7
    add r31, r3, r7
    bne lbl_8003F0A8
    cmpwi r31, 0x0
    bgt lbl_8003F0A8
    li r3, 0xa
    li r0, 0x0
    stw r3, 0x888(r26)
    li r30, 0x0
    li r3, 0x300
    li r4, 0x252
    lwz r31, 0x298(r27)
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    stw r0, 0x28c(r27)
    stw r0, 0x290(r27)
    bl sound_queue_add
    li r3, 0x14
    li r4, 0x4
    bl fn_8001E990
    lwz r8, 0x2b8(r26)
    mr r4, r26
    lwz r9, 0x2c0(r26)
    mr r5, r27
    mr r6, r28
    mr r7, r29
    li r3, 0x0
    bl fn_8011376C
    lwz r7, 0x2b8(r26)
    mr r3, r26
    lwz r8, 0x2c0(r26)
    mr r4, r27
    mr r5, r28
    mr r6, r29
    bl fn_801132AC
lbl_8003F0A8:
    stw r31, 0x294(r27)
    mr r3, r30
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void guard_meter_add() {
    nofralloc
    lis r5, lbl_802261D8@ha
    stwu r1, -0x20(r1)
    addi r5, r5, lbl_802261D8@l
    lwz r5, 0x221c(r5)
    lwz r0, 0x14(r5)
    cmpwi r0, 0x0
    beq lbl_8003F1E4
    lwz r0, 0x0(r5)
    rlwinm. r0, r0, 0, 20, 23
    bne lbl_8003F1E4
    lha r5, 0x164(r3)
    lha r0, 0x166(r3)
    add r5, r5, r0
    cmpwi r5, 0x1
    ble lbl_8003F15C
    subi r0, r5, 0x1
    cmpwi r0, 0xa
    ble lbl_8003F110
    li r0, 0xa
lbl_8003F110:
    lis r5, 0x4330
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    xoris r0, r4, 0x8000
    lfd f4, lbl_80278898(r2)
    stw r5, 0x10(r1)
    lfs f2, lbl_802788A4(r2)
    lfd f0, 0x10(r1)
    stw r0, 0xc(r1)
    fsubs f1, f0, f4
    lfs f0, lbl_802788A0(r2)
    stw r5, 0x8(r1)
    lfd f3, 0x8(r1)
    fmadds f0, f2, f1, f0
    fsubs f1, f3, f4
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r4, 0x1c(r1)
lbl_8003F15C:
    lwz r5, 0x260(r3)
    lwz r0, 0x27c(r3)
    mulli r5, r5, 0x64
    divw r0, r5, r0
    cmpwi r0, 0x50
    ble lbl_8003F1BC
    lwz r6, 0x294(r3)
    lis r5, 0x4330
    xoris r0, r4, 0x8000
    stw r5, 0x18(r1)
    xoris r4, r6, 0x8000
    lfd f2, lbl_80278898(r2)
    stw r4, 0x1c(r1)
    lfd f0, 0x18(r1)
    stw r0, 0x14(r1)
    fsubs f1, f0, f2
    stw r5, 0x10(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f2
    fadds f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r4, 0xc(r1)
    b lbl_8003F1C4
lbl_8003F1BC:
    lwz r0, 0x294(r3)
    add r4, r0, r4
lbl_8003F1C4:
    lwz r0, 0x298(r3)
    cmpw r4, r0
    ble lbl_8003F1D4
    mr r4, r0
lbl_8003F1D4:
    cmpwi r4, 0x0
    bge lbl_8003F1E0
    li r4, 0x0
lbl_8003F1E0:
    stw r4, 0x294(r3)
lbl_8003F1E4:
    addi r1, r1, 0x20
    blr
}

asm void fn_8003F1EC() {
    nofralloc
    stwu r1, -0x20(r1)
    lwz r6, 0x28c(r3)
    cmpwi r6, 0x0
    blt lbl_8003F270
    lwz r0, 0x854(r3)
    andi. r0, r0, 0x1008
    bne lbl_8003F270
    lwz r0, 0x134(r3)
    rlwinm. r0, r0, 0, 23, 23
    bne lbl_8003F270
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 18, 18
    bne lbl_8003F270
    lis r5, 0x4330
    xoris r6, r6, 0x8000
    xoris r0, r4, 0x8000
    stw r6, 0xc(r1)
    lfd f2, lbl_80278898(r2)
    stw r5, 0x8(r1)
    lfd f0, 0x8(r1)
    stw r0, 0x14(r1)
    fsubs f1, f0, f2
    stw r5, 0x10(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f2
    fadds f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r0, 0x1c(r1)
    cmpwi r0, 0x0
    bge lbl_8003F26C
    li r0, 0x0
lbl_8003F26C:
    stw r0, 0x28c(r3)
lbl_8003F270:
    addi r1, r1, 0x20
    blr
}

asm void chakra_meter_add() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r5, lbl_802261D8@ha
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    mr r31, r3
    addi r3, r5, lbl_802261D8@l
    stw r30, 0x28(r1)
    lwz r3, 0x221c(r3)
    lwz r0, 0x14(r3)
    cmpwi r0, 0x0
    beq lbl_8003F4BC
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 20, 23
    bne lbl_8003F4BC
    lwz r3, 0x28c(r31)
    cmpwi r3, 0x0
    blt lbl_8003F4BC
    lwz r0, 0x854(r31)
    andi. r0, r0, 0x1008
    bne lbl_8003F4BC
    lwz r0, 0x134(r31)
    rlwinm. r0, r0, 0, 23, 23
    bne lbl_8003F4BC
    lwz r7, 0x154(r31)
    rlwinm. r0, r7, 0, 29, 29
    bne lbl_8003F4BC
    lwz r0, 0x0(r31)
    rlwinm. r5, r0, 0, 18, 18
    bne lbl_8003F4BC
    clrlwi. r5, r0, 31
    beq lbl_8003F428
    lha r6, 0x164(r31)
    lha r5, 0x166(r31)
    add r5, r6, r5
    cmpwi r5, 0x1
    ble lbl_8003F368
    subi r5, r5, 0x1
    cmpwi r5, 0xa
    ble lbl_8003F31C
    li r5, 0xa
lbl_8003F31C:
    lis r6, 0x4330
    xoris r5, r5, 0x8000
    stw r5, 0x14(r1)
    xoris r4, r4, 0x8000
    lfd f4, lbl_80278898(r2)
    stw r6, 0x10(r1)
    lfs f2, lbl_802788A4(r2)
    lfd f0, 0x10(r1)
    stw r4, 0xc(r1)
    fsubs f1, f0, f4
    lfs f0, lbl_802788A0(r2)
    stw r6, 0x8(r1)
    lfd f3, 0x8(r1)
    fmadds f0, f2, f1, f0
    fsubs f1, f3, f4
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r4, 0x1c(r1)
lbl_8003F368:
    clrrwi. r5, r7, 31
    beq lbl_8003F384
    lis r5, 0x5555
    addi r5, r5, 0x5556
    mulhw r5, r5, r4
    srwi r4, r5, 31
    add r4, r5, r4
lbl_8003F384:
    lwz r6, 0x260(r31)
    lwz r5, 0x27c(r31)
    mulli r6, r6, 0x64
    divw r5, r6, r5
    cmpwi r5, 0x50
    ble lbl_8003F3E4
    lis r5, 0x4330
    xoris r6, r4, 0x8000
    xoris r4, r3, 0x8000
    stw r6, 0x1c(r1)
    lfd f2, lbl_80278898(r2)
    stw r5, 0x18(r1)
    lfs f3, lbl_802788A8(r2)
    lfd f0, 0x18(r1)
    stw r4, 0x14(r1)
    fsubs f1, f0, f2
    stw r5, 0x10(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f2
    fmadds f0, f3, f1, f0
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r30, 0xc(r1)
    b lbl_8003F468
lbl_8003F3E4:
    lis r5, 0x4330
    xoris r6, r3, 0x8000
    xoris r4, r4, 0x8000
    stw r6, 0x1c(r1)
    lfd f2, lbl_80278898(r2)
    stw r5, 0x18(r1)
    lfd f0, 0x18(r1)
    stw r4, 0x14(r1)
    fsubs f1, f0, f2
    stw r5, 0x10(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f2
    fadds f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r30, 0xc(r1)
    b lbl_8003F468
lbl_8003F428:
    lis r5, 0x4330
    xoris r6, r3, 0x8000
    xoris r4, r4, 0x8000
    stw r6, 0x1c(r1)
    lfd f2, lbl_80278898(r2)
    stw r5, 0x18(r1)
    lfd f0, 0x18(r1)
    stw r4, 0x14(r1)
    fsubs f1, f0, f2
    stw r5, 0x10(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f2
    fadds f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r30, 0xc(r1)
lbl_8003F468:
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_8003F4A0
    cmpwi r3, 0x3c00
    beq lbl_8003F4A0
    cmpwi r30, 0x3c00
    blt lbl_8003F4A0
    li r3, 0x300
    li r4, 0x219
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    mr r3, r31
    bl fn_80113088
lbl_8003F4A0:
    cmpwi r30, 0x3c00
    ble lbl_8003F4AC
    li r30, 0x3c00
lbl_8003F4AC:
    cmpwi r30, 0x0
    bge lbl_8003F4B8
    li r30, 0x0
lbl_8003F4B8:
    stw r30, 0x28c(r31)
lbl_8003F4BC:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8003F4D4() {
    nofralloc
    lwz r0, 0x854(r3)
    rlwinm. r0, r0, 0, 28, 28
    bnelr
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_8003F528
    lwz r0, 0x150(r3)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_8003F528
    lwz r5, 0x974(r3)
    lwz r5, 0x4(r5)
    cmplwi r5, 0x0
    beq lbl_8003F528
    lwz r3, 0x0(r5)
    lwz r0, 0x854(r3)
    rlwinm. r0, r0, 0, 28, 28
    bnelr
    lwz r0, 0x290(r3)
    add r0, r0, r4
    stw r0, 0x290(r3)
    blr
lbl_8003F528:
    lwz r0, 0x290(r3)
    add r0, r0, r4
    stw r0, 0x290(r3)
    blr
}

asm void is_chakra_negative() {
    nofralloc
    lwz r3, 0x28c(r3)
    neg r0, r3
    andc r0, r0, r3
    srwi r3, r0, 31
    blr
}

asm void fn_8003F54C() {
    nofralloc
    lwz r5, 0x28c(r3)
    li r0, 0x1e00
    srwi r3, r0, 31
    srawi r4, r5, 31
    subfc r0, r0, r5
    adde r3, r4, r3
    blr
}

asm void chr_reset_health_block_chakra() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    li r0, 0x0
    stw r0, 0x280(r3)
    stw r0, 0x284(r3)
    stw r0, 0x288(r3)
    stw r0, 0x290(r3)
    stw r0, 0x26c(r3)
    stw r0, 0x274(r3)
    stw r0, 0x270(r3)
    stw r0, 0x278(r3)
    lwz r0, 0x298(r3)
    stw r0, 0x294(r3)
    bl chr_reset_health_chakra
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void chr_reset_health_chakra() {
    nofralloc
    lwz r8, 0x30(r3)
    cmpwi r4, 0x3
    lwz r0, 0x260(r3)
    li r7, 0x0
    stw r0, 0x268(r3)
    stw r0, 0x264(r3)
    stw r7, 0x280(r3)
    beq lbl_8003F8B8
    bgelr
    cmpwi r4, 0x0
    beq lbl_8003F5E8
    bge lbl_8003F654
    blr
lbl_8003F5E8:
    li r0, 0x1e00
    lis r4, lbl_802261D8@ha
    stw r0, 0x28c(r3)
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x14(r4)
    cmpwi r0, 0x6
    bne lbl_8003F60C
    li r0, 0x3c00
    stw r0, 0x28c(r3)
lbl_8003F60C:
    lwz r0, 0x14(r4)
    cmpwi r0, 0x7
    bne lbl_8003F620
    li r0, 0x3c00
    stw r0, 0x28c(r3)
lbl_8003F620:
    lwz r0, 0x124(r3)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_8003F634
    li r0, 0x3c00
    stw r0, 0x28c(r3)
lbl_8003F634:
    lwz r0, 0x124(r3)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_8003F654
    li r0, 0x3c00
    stw r0, 0x28c(r3)
    lwz r0, 0x154(r3)
    ori r0, r0, 0x8
    stw r0, 0x154(r3)
lbl_8003F654:
    li r0, 0x0
    lis r4, 0x51ec
    stw r0, 0x260(r3)
    subi r5, r4, 0x7ae1
    stw r0, 0x25c(r3)
    stw r0, 0x268(r3)
    stw r0, 0x264(r3)
    lwz r4, 0x27c(r3)
    mullw r4, r4, r8
    mulhw r4, r5, r4
    srawi r4, r4, 5
    srwi r5, r4, 31
    add r4, r4, r5
    stw r4, 0x27c(r3)
    lwz r4, 0x0(r3)
    rlwinm. r4, r4, 0, 7, 7
    bne lbl_8003F758
    lis r4, lbl_802261D8@ha
    addi r6, r4, lbl_802261D8@l
    lwz r4, 0x14(r6)
    subi r5, r4, 0x8
    cmplwi r5, 0x12
    bgt lbl_8003F758
    lis r4, jumptable_802087B4@ha
    slwi r5, r5, 2
    addi r4, r4, jumptable_802087B4@l
    lwzx r4, r4, r5
    mtctr r4
    bctr
    lwz r0, 0x18(r3)
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    mulli r0, r0, 0x2bc
    addi r6, r4, 0x186
    lhax r5, r6, r0
    extsh. r0, r5
    beq lbl_8003F758
    stw r5, 0x260(r3)
    li r4, 0x0
    stw r5, 0x25c(r3)
    stw r5, 0x268(r3)
    stw r5, 0x264(r3)
    lwz r0, 0x18(r3)
    mulli r0, r0, 0x2bc
    sthx r4, r6, r0
    b lbl_8003F758
    lwz r5, 0x18(r3)
    addi r6, r6, 0x18e
    lwz r4, 0x9f8(r3)
    mulli r5, r5, 0x2bc
    slwi r4, r4, 1
    add r4, r5, r4
    lhax r5, r6, r4
    extsh. r4, r5
    beq lbl_8003F758
    stw r5, 0x260(r3)
    stw r5, 0x25c(r3)
    stw r5, 0x268(r3)
    stw r5, 0x264(r3)
    lwz r5, 0x18(r3)
    lwz r4, 0x9f8(r3)
    mulli r5, r5, 0x2bc
    slwi r4, r4, 1
    add r4, r5, r4
    sthx r0, r6, r4
lbl_8003F758:
    lis r4, lbl_802261D8@ha
    addi r5, r4, lbl_802261D8@l
    lwz r4, 0x14(r5)
    subi r0, r4, 0x8
    cmplwi r0, 0x12
    bgt lbl_8003F82C
    lis r4, jumptable_80208768@ha
    slwi r0, r0, 2
    addi r4, r4, jumptable_80208768@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_8003F7D0
    lwz r0, 0x84(r5)
    cmpwi r0, 0x0
    beq lbl_8003F858
    lwz r0, 0x18(r3)
    mulli r0, r0, 0x2bc
    add r4, r5, r0
    lha r0, 0x152(r4)
    cmpwi r0, 0x2
    bne lbl_8003F858
    lwz r0, 0x9f8(r3)
    slwi r0, r0, 1
    add r4, r4, r0
    lha r0, 0x194(r4)
    stw r0, 0x28c(r3)
    b lbl_8003F858
lbl_8003F7D0:
    li r0, 0x0
    stw r0, 0x28c(r3)
    b lbl_8003F858
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_8003F820
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x84(r4)
    cmpwi r0, 0x0
    beq lbl_8003F858
    lwz r0, 0x18(r3)
    mulli r0, r0, 0x2bc
    add r4, r4, r0
    lha r0, 0x152(r4)
    cmpwi r0, 0x2
    bne lbl_8003F858
    lha r0, 0x18a(r4)
    stw r0, 0x28c(r3)
    b lbl_8003F858
lbl_8003F820:
    li r0, 0x0
    stw r0, 0x28c(r3)
    b lbl_8003F858
lbl_8003F82C:
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_8003F850
    lwz r0, 0x28c(r3)
    cmpwi r0, -0x1
    bne lbl_8003F858
    li r0, 0x0
    stw r0, 0x28c(r3)
    b lbl_8003F858
lbl_8003F850:
    li r0, 0x0
    stw r0, 0x28c(r3)
lbl_8003F858:
    lwz r0, 0x124(r3)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_8003F86C
    li r0, 0x3c00
    stw r0, 0x28c(r3)
lbl_8003F86C:
    lwz r0, 0x124(r3)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_8003F88C
    li r0, 0x3c00
    stw r0, 0x28c(r3)
    lwz r0, 0x154(r3)
    ori r0, r0, 0x8
    stw r0, 0x154(r3)
lbl_8003F88C:
    lwz r4, 0x154(r3)
    rlwinm. r0, r4, 0, 6, 6
    beq lbl_8003F8A4
    li r0, 0x0
    stw r0, 0x28c(r3)
    blr
lbl_8003F8A4:
    rlwinm. r0, r4, 0, 28, 28
    beqlr
    li r0, 0x3c00
    stw r0, 0x28c(r3)
    blr
lbl_8003F8B8:
    lwz r5, 0x27c(r3)
    lis r4, 0x51ec
    subi r6, r4, 0x7ae1
    li r0, 0x3c00
    mullw r4, r5, r8
    mulhw r4, r6, r4
    srawi r4, r4, 5
    srwi r5, r4, 31
    add r4, r4, r5
    stw r4, 0x27c(r3)
    stw r7, 0x260(r3)
    stw r7, 0x25c(r3)
    stw r7, 0x268(r3)
    stw r7, 0x264(r3)
    stw r0, 0x28c(r3)
    blr
}

asm void fn_8003F8F8() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stmw r25, 0x14(r1)
    mulli r31, r5, 0x3c
    mr r25, r3
    mr r26, r4
    add r30, r25, r31
    mr r27, r6
    mr r28, r7
    lwz r0, 0x80(r30)
    clrlwi. r0, r0, 31
    beq lbl_8003F934
    lwz r3, 0xb4(r30)
    bl fn_801D7E68
lbl_8003F934:
    cmplwi r26, 0x0
    bne lbl_8003F94C
    li r0, 0x0
    li r3, 0x0
    stw r0, 0x80(r30)
    b lbl_8003F9A8
lbl_8003F94C:
    li r3, 0x6000
    li r4, 0xa
    li r5, 0x80
    bl fn_801D7D88
    lbz r4, lbl_80277AC2(r13)
    mr r29, r3
    mr r5, r26
    bl fn_801D8E70
    lis r4, fn_8006BB4C@ha
    mr r3, r29
    addi r4, r4, fn_8006BB4C@l
    clrlwi r5, r27, 24
    li r6, 0x80
    bl fn_801D8520
    addi r30, r31, 0x80
    mr r4, r28
    add r30, r25, r30
    mr r3, r30
    bl fn_8003FE44
    add r4, r25, r31
    mr r3, r30
    stw r26, 0xb8(r4)
    stw r29, 0xb4(r4)
lbl_8003F9A8:
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8003F9BC() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r26, 0x8(r1)
    mulli r31, r5, 0x3c
    mr r26, r3
    mr r27, r4
    add r30, r26, r31
    mr r28, r6
    lwz r0, 0x80(r30)
    clrlwi. r0, r0, 31
    beq lbl_8003F9F4
    lwz r3, 0xb4(r30)
    bl fn_801D7E68
lbl_8003F9F4:
    cmplwi r27, 0x0
    bne lbl_8003FA0C
    li r0, 0x0
    li r3, 0x0
    stw r0, 0x80(r30)
    b lbl_8003FA68
lbl_8003FA0C:
    li r3, 0x6000
    li r4, 0xa
    li r5, 0x80
    bl fn_801D7D88
    lbz r4, lbl_80277AC2(r13)
    mr r29, r3
    mr r5, r27
    bl fn_801D8E70
    lis r4, fn_8006BBF0@ha
    mr r3, r29
    addi r4, r4, fn_8006BBF0@l
    li r5, 0x0
    li r6, 0x80
    bl fn_801D8520
    addi r30, r31, 0x80
    mr r4, r28
    add r30, r26, r30
    mr r3, r30
    bl fn_8003FE44
    add r4, r26, r31
    mr r3, r30
    stw r27, 0xb8(r4)
    stw r29, 0xb4(r4)
lbl_8003FA68:
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8003FA7C() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stmw r27, 0x1c(r1)
    mr r27, r3
    mr r28, r4
    li r3, 0x0
    bl fn_8001D71C
    mr r31, r27
    mr r29, r3
    li r30, 0x0
lbl_8003FAA8:
    lwz r3, 0x80(r31)
    clrlwi. r0, r3, 31
    beq lbl_8003FB4C
    rlwinm. r0, r3, 0, 25, 25
    beq lbl_8003FB2C
    cmpwi r30, 0x3
    bne lbl_8003FAD8
    li r3, 0x1000
    bl fn_801D8E20
    cmplwi r3, 0x0
    beq lbl_8003FB4C
    lwz r29, 0x28(r3)
lbl_8003FAD8:
    mr r3, r29
    bl HSD_CObjGetInvViewingMtxPtr
    lfd f1, lbl_802788B0(r2)
    addi r4, r1, 0x8
    lfs f0, 0x90(r31)
    mr r5, r4
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x8(r1)
    lfs f0, 0x94(r31)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0xc(r1)
    lfs f0, 0x98(r31)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x10(r1)
    bl PSMTXMultVec
    lwz r3, 0xb8(r31)
    addi r4, r1, 0x8
    bl HSD_LObjSetPosition
lbl_8003FB2C:
    mr r3, r27
    mr r5, r28
    addi r4, r31, 0x80
    bl fn_8003FCA8
    mr r3, r27
    mr r5, r28
    addi r4, r31, 0x80
    bl fn_8003FB70
lbl_8003FB4C:
    addi r30, r30, 0x1
    addi r31, r31, 0x3c
    cmpwi r30, 0x4
    blt lbl_8003FAA8
    lmw r27, 0x1c(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8003FB70() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    lwz r0, 0x0(r4)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_8003FB90
    li r3, 0x0
    b lbl_8003FC98
lbl_8003FB90:
    lfs f1, lbl_802788B8(r2)
    lfs f0, 0xc(r4)
    fcmpu cr0, f1, f0
    beq lbl_8003FC2C
    lfs f3, 0x28(r4)
    li r0, 0x0
    lfs f1, 0x1c(r4)
    lfs f4, 0x2c(r4)
    lfs f0, 0x20(r4)
    fsubs f2, f1, f3
    lfs f6, 0x8(r4)
    fsubs f1, f0, f4
    lfs f7, 0x30(r4)
    lfs f0, 0x24(r4)
    fmadds f5, f6, f2, f3
    lfs f3, lbl_802788BC(r2)
    fmadds f4, f6, f1, f4
    fsubs f2, f0, f7
    stfs f5, 0x10(r1)
    fmuls f1, f3, f5
    fmuls f0, f3, f4
    stfs f4, 0x14(r1)
    fmadds f4, f6, f2, f7
    fctiwz f2, f1
    stb r0, 0xf(r1)
    fctiwz f1, f0
    fmuls f0, f3, f4
    stfs f4, 0x18(r1)
    stfd f2, 0x20(r1)
    fctiwz f0, f0
    stfd f1, 0x28(r1)
    lwz r5, 0x24(r1)
    stfd f0, 0x30(r1)
    lwz r3, 0x2c(r1)
    lwz r0, 0x34(r1)
    stb r5, 0xc(r1)
    stb r3, 0xd(r1)
    stb r0, 0xe(r1)
    b lbl_8003FC80
lbl_8003FC2C:
    lfs f3, lbl_802788BC(r2)
    li r0, 0x0
    lfs f2, 0x1c(r4)
    lfs f1, 0x20(r4)
    lfs f0, 0x24(r4)
    fmuls f2, f3, f2
    fmuls f1, f3, f1
    stb r0, 0xf(r1)
    fmuls f0, f3, f0
    fctiwz f2, f2
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f2, 0x30(r1)
    stfd f1, 0x28(r1)
    lwz r5, 0x34(r1)
    stfd f0, 0x20(r1)
    lwz r3, 0x2c(r1)
    lwz r0, 0x24(r1)
    stb r5, 0xc(r1)
    stb r3, 0xd(r1)
    stb r0, 0xe(r1)
lbl_8003FC80:
    lwz r0, 0xc(r1)
    stw r0, 0x8(r1)
    lwz r3, 0x38(r4)
    addi r4, r1, 0x8
    bl HSD_LObjSetColor
    li r3, 0x0
lbl_8003FC98:
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8003FCA8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r0, 0x0(r4)
    clrlwi. r0, r0, 31
    bne lbl_8003FCC8
    li r3, 0x0
    b lbl_8003FDD8
lbl_8003FCC8:
    lfs f3, 0xc(r4)
    lfs f2, lbl_802788B8(r2)
    fcmpo cr0, f3, f2
    bge lbl_8003FD54
    lfs f0, 0x8(r4)
    fadds f0, f0, f3
    stfs f0, 0x8(r4)
    lfs f0, 0x8(r4)
    fcmpo cr0, f0, f2
    cror eq, lt, eq
    bne lbl_8003FDD4
    stfs f2, 0x8(r4)
    lwz r3, 0x0(r4)
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_8003FD14
    lfs f0, 0xc(r4)
    fneg f0, f0
    stfs f0, 0xc(r4)
    b lbl_8003FDD4
lbl_8003FD14:
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_8003FD28
    lfs f0, lbl_802788C0(r2)
    stfs f0, 0x8(r4)
    b lbl_8003FDD4
lbl_8003FD28:
    stfs f2, 0xc(r4)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x20
    stw r0, 0x0(r4)
    lwz r0, 0x0(r4)
    clrrwi r0, r0, 1
    stw r0, 0x0(r4)
    lwz r3, 0x34(r4)
    bl fn_801D7E68
    li r3, -0x1
    b lbl_8003FDD8
lbl_8003FD54:
    ble lbl_8003FDD4
    lfs f1, 0x8(r4)
    lfs f0, lbl_802788C0(r2)
    fadds f1, f1, f3
    stfs f1, 0x8(r4)
    lfs f1, 0x8(r4)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_8003FDD4
    stfs f0, 0x8(r4)
    lwz r3, 0x0(r4)
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_8003FD98
    lfs f0, 0xc(r4)
    fneg f0, f0
    stfs f0, 0xc(r4)
    b lbl_8003FDD4
lbl_8003FD98:
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_8003FDA8
    stfs f2, 0x8(r4)
    b lbl_8003FDD4
lbl_8003FDA8:
    stfs f2, 0xc(r4)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x20
    stw r0, 0x0(r4)
    lwz r0, 0x0(r4)
    clrrwi r0, r0, 1
    stw r0, 0x0(r4)
    lwz r3, 0x34(r4)
    bl fn_801D7E68
    li r3, -0x1
    b lbl_8003FDD8
lbl_8003FDD4:
    li r3, 0x1
lbl_8003FDD8:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8003FDE8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    stw r30, 0x18(r1)
    li r30, 0x0
    stw r29, 0x14(r1)
    mr r29, r4
lbl_8003FE0C:
    mr r4, r29
    addi r3, r31, 0x80
    bl fn_8003FE44
    addi r30, r30, 0x1
    addi r31, r31, 0x3c
    cmpwi r30, 0x4
    blt lbl_8003FE0C
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8003FE44() {
    nofralloc
    li r0, 0x0
    lfs f0, lbl_802788B8(r2)
    stw r0, 0x0(r3)
    sth r0, 0x4(r3)
    sth r0, 0x6(r3)
    stfs f0, 0x8(r3)
    stfs f0, 0xc(r3)
    stw r0, 0x34(r3)
    stw r0, 0x38(r3)
    stfs f0, 0x10(r3)
    stfs f0, 0x14(r3)
    stfs f0, 0x18(r3)
    blr
}

asm void fn_8003FE78() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    mr r5, r3
    stw r0, 0x14(r1)
    beq lbl_8003FEB0
    clrlwi. r0, r4, 31
    beq lbl_8003FEA8
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x0(r5)
    b lbl_8003FF20
lbl_8003FEA8:
    li r3, 0x0
    b lbl_8003FF20
lbl_8003FEB0:
    lwz r3, 0x0(r5)
    cmpwi r3, 0xf0
    beq lbl_8003FF0C
    bge lbl_8003FED8
    cmpwi r3, 0x1
    beq lbl_8003FEEC
    bge lbl_8003FF1C
    cmpwi r3, 0x0
    bge lbl_8003FEE4
    b lbl_8003FF1C
lbl_8003FED8:
    cmpwi r3, 0xf2
    bge lbl_8003FF1C
    b lbl_8003FF14
lbl_8003FEE4:
    addi r0, r3, 0x1
    stw r0, 0x0(r5)
lbl_8003FEEC:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    bne lbl_8003FF1C
    lwz r3, 0x8(r5)
    lwz r4, 0x4(r5)
    bl fn_8003FA7C
    b lbl_8003FF1C
lbl_8003FF0C:
    li r0, 0xf1
    stw r0, 0x0(r5)
lbl_8003FF14:
    mr r3, r5
    bl TskFree
lbl_8003FF1C:
    li r3, 0x0
lbl_8003FF20:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8003FF30() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, fn_8003FE78@ha
    stw r0, 0x24(r1)
    addi r0, r5, fn_8003FE78@l
    li r5, 0xc
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r4
    mr r4, r0
    stw r29, 0x14(r1)
    mr r29, r3
    li r3, 0xf
    bl TskSetPrevMalloc
    mr. r31, r3
    bne lbl_8003FF78
    li r3, 0x0
    b lbl_8003FF98
lbl_8003FF78:
    li r0, 0x0
    mr r3, r29
    stw r0, 0x0(r31)
    mr r4, r30
    stw r30, 0x4(r31)
    stw r29, 0x8(r31)
    bl fn_8003FDE8
    mr r3, r31
lbl_8003FF98:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void InitUnused() {
    nofralloc
    lis r3, lbl_802233A8@ha
    li r5, 0x1
    addi r4, r3, lbl_802233A8@l
    li r3, 0x2
    li r0, 0x0
    sth r5, 0x66(r4)
    sth r3, 0x68(r4)
    sth r0, 0x6a(r4)
    sth r0, 0x6c(r4)
    sth r3, 0x6e(r4)
    blr
}

asm void fn_8003FFE0() {
    nofralloc
    lis r7, lbl_802233A8@ha
    lis r6, lbl_802231E8@ha
    addi r12, r7, lbl_802233A8@l
    li r11, 0x0
    li r8, 0x1
    li r10, 0x64
    li r9, 0x2
    li r7, 0x80
    li r0, 0x3
    addi r6, r6, lbl_802231E8@l
    sth r4, 0x36(r12)
    sth r11, 0x3e(r12)
    sth r10, 0x46(r12)
    sth r11, 0x4e(r12)
    sth r9, 0xc(r12)
    sth r5, 0x38(r12)
    sth r11, 0x40(r12)
    sth r8, 0x48(r12)
    sth r11, 0x50(r12)
    sth r9, 0xe(r12)
    sth r11, 0x3a(r12)
    sth r11, 0x42(r12)
    sth r10, 0x4a(r12)
    sth r11, 0x52(r12)
    sth r8, 0x10(r12)
    sth r11, 0x3c(r12)
    sth r11, 0x44(r12)
    sth r10, 0x4c(r12)
    sth r11, 0x54(r12)
    sth r8, 0x12(r12)
    sth r11, 0x2c(r12)
    sth r11, 0x30(r12)
    sth r3, 0x32(r12)
    sth r7, 0x34(r12)
    sth r11, 0x56(r12)
    sth r8, 0x58(r12)
    sth r9, 0x5a(r12)
    sth r0, 0x5c(r12)
    sth r11, 0x70(r12)
    stw r4, 0x74(r12)
    stw r4, 0x78(r12)
    stw r5, 0x7c(r12)
    stw r5, 0x80(r12)
    sth r0, 0x19a(r6)
    blr
}

#else
#define CU32(c, o) (((gu32*)((u8*)(c) + (o)))->v)
#define CS32(c, o) (((gs32*)((u8*)(c) + (o)))->v)

/* recarga de chakra por frame (+0x290) según el tiempo de carga +0x2BC; acompañantes cargan con su dueño */
void calculate_new_chakra(u8* c, s32 x) {
    (void)x;
    if (CU32(c, 0x854) & 8) return;
    if (CU32(c, 0x154) & 4) return;
    if (CU32(c, 0x0) & 0x01000000) {
        u8* q;
        u8* own;

        if (!(CU32(c, 0x150) & 0x200)) return;
        q = DP(u8, CU32(DP(u8, CU32(c, 0x974)), 0x4));
        if (q == NULL) return;
        own = DP(u8, CU32(q, 0));
        if (CU32(own, 0x854) & 8) return;
        if (CU32(own, 0x154) & 4) return;
        if (CU32(own, 0x154) & 0x80000000) {
            CS32(c, 0x290) += (CS32(c, 0x2BC) * 0x3C) / 4 / 3;
        } else {
            CS32(c, 0x290) += (CS32(c, 0x2BC) * 0x3C) / 4;
        }
        if (CS32(c, 0x250) == 0x2D) {
            if (CU32(DP(u8, CU32(q, 0)), 0x154) & 0x80000000) CS32(c, 0x290) += 0xA0;
            CS32(c, 0x290) += 0x1E0;
        }
    } else if ((CU32(c, 0x148) & 0x800) && !(CU32(c, 0x138) & 2) && !(CU32(c, 0x138) & 0x2000)) {
        s32 v;

        if (CU32(c, 0x154) & 0x80000000) v = (CS32(c, 0x2BC) * 0x3C) / 4 / 3;
        else v = (CS32(c, 0x2BC) * 0x3C) / 4;
        CS32(c, 0x290) += v;
        if (CS32(c, 0x250) == 0x2D) {
            CS32(c, 0x290) += (CU32(c, 0x154) & 0x80000000) ? 0xA0 : 0x1E0;
        }
    }
}

/* RKO (30/09/26 22:53) — T5.45: luces de la escena del combate (0x8003F8F8-0x80040094). Una tabla de 4 huecos de
 * 0x3C B en base+0x80 (base = la que pasa el script, grupo 0x1A de la VM): cada hueco tiene su LObj, el GObj 0x6000 que
 * la dibuja y un fundido de color (fase +0x08 que avanza +0x0C por frame, de +0x28 a +0x1C). La tarea fn_8003FE78
 * (prioridad 0xF) los actualiza cada frame mientras el juego no está en pausa. */
#include "game/game.h"
#include "game/gobj.h"
#include "game/slib.h"
#include "game/tsk.h"
#include "guest/ppcfp.h"
#include "sysdolphin/lobj.h"

typedef struct DISC_STRUCT BtlLight {
    u32 flags;                 /* 0x00 1 = activo, 2 = ida y vuelta, 4 = bucle, 0x20 = fundido acabado,
                                *      0x40 = posición en el espacio de la cámara */
    u16 unk4;                  /* 0x04 */
    u16 unk6;                  /* 0x06 */
    f32 t;                     /* 0x08 fase del fundido (0..1) */
    f32 dt;                    /* 0x0C paso por frame (0 = color fijo +0x1C) */
    f32 pos[3];                /* 0x10 posición (·0.1 → cámara) */
    f32 col1[3];               /* 0x1C color de llegada (0..1) */
    f32 col0[3];               /* 0x28 color de salida */
    DISC_PTR(HSD_GObj) gobj;   /* 0x34 */
    DISC_PTR(HSD_LObj) lobj;   /* 0x38 */
} BtlLight;
GMEM_ASSERT_SIZE(BtlLight, 0x3C);

/* hueco i de la tabla: aritmética de 32 bits como la consola */
#define BTL_LIGHT(base, i) DP(BtlLight, GADDR(base) + (u32)(i) * 0x3Cu + 0x80u)
#define MC_S16(o) (((gs16*)((u8*)&lbl_802233A8 + (o)))->v)
#define MC_S32(o) (((gs32*)((u8*)&lbl_802233A8 + (o)))->v)

extern u8 lbl_80277AC2;          /* tipo de objeto de GObj para LObj */
extern const gf64 lbl_802788B0;  /* 0.1 */
extern const gf32 lbl_802788B8;  /* 0.0f */
extern const gf32 lbl_802788BC;  /* 255.0f */
extern const gf32 lbl_802788C0;  /* 1.0f */
void fn_801D8520(HSD_GObj* gobj, void* cb, u8 gx_link, u8 priority);
void fn_801D8E70(HSD_GObj* gobj, u8 kind, void* obj);
HSD_GObj* fn_801D8E20(u16 classifier);
void* fn_8001D71C(s32 i);
f32* HSD_CObjGetInvViewingMtxPtr(void* cobj);
void PSMTXMultVec(const f32* m, const void* src, void* dst);
void fn_8006BB4C(void* gobj, int pass);
void fn_8006BBF0(void* gobj, int pass);
void fn_8003FE44(BtlLight* s);
s32 fn_8003FB70(void* base, BtlLight* s, s32 x);
s32 fn_8003FCA8(void* base, BtlLight* s, s32 x);
void fn_8003FDE8(void* base, s32 x);

/* luz nueva en el hueco slot (si había una, se borra su GObj); lobj NULL = vaciar el hueco. Devuelve el hueco. */
void* fn_8003F8F8(void* base, void* lobj, s32 slot, s32 gx_link, s32 x) {
    BtlLight* s = BTL_LIGHT(base, slot);
    HSD_GObj* g;

    (void)x;
    if (s->flags & 1) fn_801D7E68(DP(HSD_GObj, s->gobj));
    if (lobj == NULL) {
        s->flags = 0;
        return NULL;
    }
    g = fn_801D7D88(0x6000, 0xA, 0x80);
    fn_801D8E70(g, lbl_80277AC2, lobj);
    fn_801D8520(g, GFNP(fn_8006BB4C), (u8)gx_link, 0x80);
    fn_8003FE44(s);
    s->lobj = GADDR(lobj);
    s->gobj = GADDR(g);
    return (void*)s;
}

/* lo mismo con el render fn_8006BBF0 (sin posición de cámara) en el gx_link 0 */
void* fn_8003F9BC(void* base, void* lobj, s32 slot, s32 x) {
    BtlLight* s = BTL_LIGHT(base, slot);
    HSD_GObj* g;

    (void)x;
    if (s->flags & 1) fn_801D7E68(DP(HSD_GObj, s->gobj));
    if (lobj == NULL) {
        s->flags = 0;
        return NULL;
    }
    g = fn_801D7D88(0x6000, 0xA, 0x80);
    fn_801D8E70(g, lbl_80277AC2, lobj);
    fn_801D8520(g, GFNP(fn_8006BBF0), 0, 0x80);
    fn_8003FE44(s);
    s->lobj = GADDR(lobj);
    s->gobj = GADDR(g);
    return (void*)s;
}

/* por frame: posición de las luces 0x40 (0.1 · pos por la inversa de la vista de la cámara 0; el hueco 3 usa la
 * cámara del GObj 0x1000 y se salta si no existe), fundido y color */
void fn_8003FA7C(void* base, s32 x) {
    void* cam = fn_8001D71C(0);
    s32 i;

    for (i = 0; i < 4; i++) {
        BtlLight* s = BTL_LIGHT(base, i);

        if (!(s->flags & 1)) continue;
        if (s->flags & 0x40) {
            HSD_Vec3 v;
            f32* m;

            if (i == 3) {
                HSD_GObj* g = fn_801D8E20(0x1000);

                if (g == NULL) continue;
                cam = DP(void, g->hsd_obj);
            }
            m = HSD_CObjGetInvViewingMtxPtr(cam);
            v.x = PPC_FRSP(lbl_802788B0.v * (f64)s->pos[0]);
            v.y = PPC_FRSP(lbl_802788B0.v * (f64)s->pos[1]);
            v.z = PPC_FRSP(lbl_802788B0.v * (f64)s->pos[2]);
            PSMTXMultVec(m, (void*)&v, (void*)&v);
            HSD_LObjSetPosition(DP(void, s->lobj), &v);
        }
        fn_8003FCA8(base, s, x);
        fn_8003FB70(base, s, x);
    }
}

/* color de la LObj: col0 + t·(col1 - col0) (col1 si dt == 0) en 0..255, alfa 0 */
s32 fn_8003FB70(void* base, BtlLight* s, s32 x) {
    GXColor c;
    f32 k;

    (void)base;
    (void)x;
    if (s->flags & 0x20) return 0;
    k = lbl_802788BC.v;
    if (lbl_802788B8.v != s->dt) {
        f32 t = s->t;
        f32 r = PPC_FMADDS(t, s->col1[0] - s->col0[0], s->col0[0]);
        f32 gg = PPC_FMADDS(t, s->col1[1] - s->col0[1], s->col0[1]);
        f32 b = PPC_FMADDS(t, s->col1[2] - s->col0[2], s->col0[2]);

        c.r = (u8)PPC_FCTIWZ(k * r);
        c.g = (u8)PPC_FCTIWZ(k * gg);
        c.b = (u8)PPC_FCTIWZ(k * b);
    } else {
        c.r = (u8)PPC_FCTIWZ(k * s->col1[0]);
        c.g = (u8)PPC_FCTIWZ(k * s->col1[1]);
        c.b = (u8)PPC_FCTIWZ(k * s->col1[2]);
    }
    c.a = 0;
    HSD_LObjSetColor(DP(HSD_LObj, s->lobj), &c);
    return 0;
}

/* avance del fundido: 1 = sigue, 0 = inactivo, -1 = acabado (se borra el GObj). Al llegar a 0 o a 1: ida y vuelta
 * (invierte dt), bucle (vuelve al otro extremo) o fin. */
s32 fn_8003FCA8(void* base, BtlLight* s, s32 x) {
    f32 zero = lbl_802788B8.v;
    f32 dt;

    (void)base;
    (void)x;
    if (!(s->flags & 1)) return 0;
    dt = s->dt;
    if (dt < zero) {
        s->t = s->t + dt;
        if (s->t <= zero) {
            s->t = zero;
            if (s->flags & 2) {
                s->dt = -s->dt;
            } else if (s->flags & 4) {
                s->t = lbl_802788C0.v;
            } else {
                goto done;
            }
        }
    } else if (dt > zero) {
        f32 one = lbl_802788C0.v;

        s->t = s->t + dt;
        if (s->t >= one) {
            s->t = one;
            if (s->flags & 2) {
                s->dt = -s->dt;
            } else if (s->flags & 4) {
                s->t = zero;
            } else {
                goto done;
            }
        }
    }
    return 1;
done:
    s->dt = zero;
    s->flags |= 0x20;
    s->flags &= ~1u;
    fn_801D7E68(DP(HSD_GObj, s->gobj));
    return -1;
}

void fn_8003FDE8(void* base, s32 x) {
    s32 i;

    (void)x;
    for (i = 0; i < 4; i++) fn_8003FE44(BTL_LIGHT(base, i));
}

void fn_8003FE44(BtlLight* s) {
    f32 zero = lbl_802788B8.v;

    s->flags = 0;
    s->unk4 = 0;
    s->unk6 = 0;
    s->t = zero;
    s->dt = zero;
    s->gobj = 0;
    s->lobj = 0;
    s->pos[0] = zero;
    s->pos[1] = zero;
    s->pos[2] = zero;
}

/* tarea de las luces: datos = {estado, x, base}. Mensaje con el bit 0: estado 0xF0 (acabar). Estado 0 → 1; en 0 y 1
 * actualiza las luces si no hay pausa; 0xF0 → 0xF1 y se libera; 0xF1 se libera. */
int fn_8003FE78(void* data, int msg) {
    gs32* t = (gs32*)data;
    s32 st;

    if (msg != 0) {
        if (msg & 1) {
            t[0].v = 0xF0;
            return 1;
        }
        return 0;
    }
    st = t[0].v;
    if (st == 0xF0) {
        t[0].v = 0xF1;
        TskFree(data);
    } else if (st == 0xF1) {
        TskFree(data);
    } else if (st == 0 || st == 1) {
        if (st == 0) t[0].v = st + 1;
        if (lbl_80222FB0.value == 0) fn_8003FA7C(DP(void, ((gu32*)data)[2].v), t[1].v);
    }
    return 0;
}

/* crea la tarea de las luces de la tabla base y vacía sus 4 huecos */
void* fn_8003FF30(void* base, s32 x) {
    gu32* t = (gu32*)TskSetPrevMalloc(0xF, GFNP(fn_8003FE78), 0xC);

    if (t == NULL) return NULL;
    t[0].v = 0;
    t[1].v = (u32)x;
    t[2].v = GADDR(base);
    fn_8003FDE8(base, x);
    return (void*)t;
}

void InitUnused(int x) {
    (void)x;
    MC_S16(0x66) = 1;
    MC_S16(0x68) = 2;
    MC_S16(0x6A) = 0;
    MC_S16(0x6C) = 0;
    MC_S16(0x6E) = 2;
}

/* valores por defecto de lbl_802233A8 (a, b, c: los pasa m_main) y de la partida (+0x19A = 3) */
void fn_8003FFE0(int a, int b, int c) {
    MC_S16(0x36) = (s16)b;
    MC_S16(0x3E) = 0;
    MC_S16(0x46) = 0x64;
    MC_S16(0x4E) = 0;
    MC_S16(0x0C) = 2;
    MC_S16(0x38) = (s16)c;
    MC_S16(0x40) = 0;
    MC_S16(0x48) = 1;
    MC_S16(0x50) = 0;
    MC_S16(0x0E) = 2;
    MC_S16(0x3A) = 0;
    MC_S16(0x42) = 0;
    MC_S16(0x4A) = 0x64;
    MC_S16(0x52) = 0;
    MC_S16(0x10) = 1;
    MC_S16(0x3C) = 0;
    MC_S16(0x44) = 0;
    MC_S16(0x4C) = 0x64;
    MC_S16(0x54) = 0;
    MC_S16(0x12) = 1;
    MC_S16(0x2C) = 0;
    MC_S16(0x30) = 0;
    MC_S16(0x32) = (s16)a;
    MC_S16(0x34) = 0x80;
    MC_S16(0x56) = 0;
    MC_S16(0x58) = 1;
    MC_S16(0x5A) = 2;
    MC_S16(0x5C) = 3;
    MC_S16(0x70) = 0;
    MC_S32(0x74) = b;
    MC_S32(0x78) = b;
    MC_S32(0x7C) = c;
    MC_S32(0x80) = c;
    ((gs16*)(lbl_802231E8 + 0x19A))->v = 3;
}

/* RKO (02/10/26 18:05) — T5.48: reinicio de vida/bloqueo/chakra del personaje (llamada única desde chr_init) */
#include "game/chr.h"
void chr_reset_health_chakra(ChrP* c, s32 reset);
void chr_reset_health_block_chakra(ChrP* c, s32 reset) {
    CU32(c, 0x280) = 0;
    CU32(c, 0x284) = 0;
    CU32(c, 0x288) = 0;
    CU32(c, 0x290) = 0;
    CU32(c, 0x26C) = 0;
    CU32(c, 0x274) = 0;
    CU32(c, 0x270) = 0;
    CU32(c, 0x278) = 0;
    CU32(c, 0x294) = CU32(c, 0x298);
    chr_reset_health_chakra(c, reset);
}

/* RKO (02/10/26 18:05) — T5.48: activa (a = 0) o desactiva (a = 1) el bit 0 de las 20 entradas de 0x40 B de
 * c+0x16C → +0x3C cuyo +0x8 sea el índice b traducido por la tabla s16 del modelo (c+0x114 → +0x28 con el bit 4 del
 * modelo, si no +0x24) y acotado por la cuenta s16 de c+0x110 → +0x28; a = 2 apaga el bit 0 de todas las que no
 * tengan los dos bits bajos puestos. Cada vuelta relee los punteros, como el asm; direcciones en u32. */
#define D_U32(a) (DP(gu32, (a))->v)
#define D_S16(a) (DP(gs16, (a))->v)
void fn_8003D2D4(void* c, s32 a, s32 b) {
    u32 off;
    s32 i;

    if (a == 0 || a == 1) {
        for (i = 0, off = 0; i < 0x14; i++, off += 0x40) {
            u32 m = CU32(c, 0x114);
            u32 e = D_U32(CU32(c, 0x16C) + 0x3C) + off;
            u32 lst = CU32(c, 0x110);
            u32 tbl = (D_U32(m) & 4) ? D_U32(m + 0x28) : D_U32(m + 0x24);
            s32 idx, v;
            u32 lim;

            if (b < D_S16(tbl)) idx = D_S16(tbl + 2 + ((u32)b << 1));
            else idx = b;
            lim = D_U32(lst + 0x28);
            if (lim == 0) v = -1;
            else if (D_S16(lim) <= 0) v = -1;
            else if (idx >= D_S16(lim)) v = -1;
            else v = idx;
            if (v >= 0 && (s32)D_U32(e + 0x8) == v) {
                if (a == 0) D_U32(e) |= 1;
                else D_U32(e) &= ~1u;
            }
        }
    } else if (a == 2) {
        for (i = 0, off = 0; i < 0x14; i++, off += 0x40) {
            u32 e = D_U32(CU32(c, 0x16C) + 0x3C) + off;
            u32 w = D_U32(e);

            if ((w & 3) != 3) D_U32(e) = w & ~1u;
        }
    }
}
#undef D_U32
#undef D_S16

/* RKO (02/10/26 18:25) — T5.48: reinicio de vida y chakra del personaje según el tipo de reinicio (0 = combate nuevo; 1/2 =
 * ronda; 3 = solo escalar). +0x27C se escala por la vida (+0x30) / 100. Con los modos de GameCfg.+0x14 8, 0x15,
 * 0x17, 0x18 y 0x1A (tablas de salto jumptable_802087B4 / jumptable_80208768) la vida inicial y el chakra +0x28C
 * salen de la tabla del jugador en GameCfg (0x2BC B por jugador; en 0x1A, por el índice +0x9F8); la vida de la tabla
 * se consume (se pone a 0). Al final, los bits 0x80/0x100 de +0x124 y 0x02000000/0x8 de +0x154 fuerzan el chakra.
 * Direcciones de la tabla en u32, como el asm. */
#define CH_U32(o) (((gu32*)((u8*)c + (o)))->v)
#define CH_S32(o) (((gs32*)((u8*)c + (o)))->v)
#define CFG_S32(o) (((gs32*)((u8*)&lbl_802261D8 + (o)))->v)
#define G_S16(a) (DP(gs16, (a))->v)
void chr_reset_health_chakra(ChrP* c, s32 reset) {
    s32 hp = CH_S32(0x30);
    u32 v0 = CH_U32(0x260);
    u32 cfg = GADDR(&lbl_802261D8);
    s32 v;
    u32 k;

    CH_U32(0x268) = v0;
    CH_U32(0x264) = v0;
    CH_U32(0x280) = 0;
    if (reset == 3) {
        CH_S32(0x27C) = (s32)((u32)CH_S32(0x27C) * (u32)hp) / 100;
        CH_U32(0x260) = 0;
        CH_U32(0x25C) = 0;
        CH_U32(0x268) = 0;
        CH_U32(0x264) = 0;
        CH_S32(0x28C) = 0x3C00;
        return;
    }
    if (reset > 3 || reset < 0) return;
    if (reset == 0) {
        CH_S32(0x28C) = 0x1E00;
        if (CFG_S32(0x14) == 6) CH_S32(0x28C) = 0x3C00;
        if (CFG_S32(0x14) == 7) CH_S32(0x28C) = 0x3C00;
        if (CH_U32(0x124) & 0x80) CH_S32(0x28C) = 0x3C00;
        if (CH_U32(0x124) & 0x100) {
            CH_S32(0x28C) = 0x3C00;
            CH_U32(0x154) |= 8;
        }
    }
    CH_U32(0x260) = 0;
    CH_U32(0x25C) = 0;
    CH_U32(0x268) = 0;
    CH_U32(0x264) = 0;
    CH_S32(0x27C) = (s32)((u32)CH_S32(0x27C) * (u32)hp) / 100;
    if (!(CH_U32(0x0) & 0x01000000)) {
        k = (u32)CFG_S32(0x14) - 8;
        if (k == 0 || k == 13 || k == 15 || k == 16) {
            v = G_S16(cfg + 0x186 + (u32)CH_S32(0x18) * 0x2BC);
            if (v != 0) {
                CH_S32(0x260) = v;
                CH_S32(0x25C) = v;
                CH_S32(0x268) = v;
                CH_S32(0x264) = v;
                G_S16(cfg + 0x186 + (u32)CH_S32(0x18) * 0x2BC) = 0;
            }
        } else if (k == 18) {
            v = G_S16(cfg + 0x18E + (u32)CH_S32(0x18) * 0x2BC + ((u32)CH_S32(0x9F8) << 1));
            if (v != 0) {
                CH_S32(0x260) = v;
                CH_S32(0x25C) = v;
                CH_S32(0x268) = v;
                CH_S32(0x264) = v;
                G_S16(cfg + 0x18E + (u32)CH_S32(0x18) * 0x2BC + ((u32)CH_S32(0x9F8) << 1)) = 0;
            }
        }
    }
    k = (u32)CFG_S32(0x14) - 8;
    if (k == 0 || k == 13 || k == 15 || k == 16 || k == 18) {
        if (CH_U32(0x0) & 0x01000000) {
            CH_S32(0x28C) = 0;
        } else if (CFG_S32(0x84) != 0) {
            u32 pl = cfg + (u32)CH_S32(0x18) * 0x2BC;

            if (G_S16(pl + 0x152) == 2) {
                if (k == 18) CH_S32(0x28C) = G_S16(pl + ((u32)CH_S32(0x9F8) << 1) + 0x194);
                else CH_S32(0x28C) = G_S16(pl + 0x18A);
            }
        }
    } else if (CH_U32(0x0) & 0x01000000) {
        CH_S32(0x28C) = 0;
    } else if (CH_S32(0x28C) == -1) {
        CH_S32(0x28C) = 0;
    }
    if (CH_U32(0x124) & 0x80) CH_S32(0x28C) = 0x3C00;
    if (CH_U32(0x124) & 0x100) {
        CH_S32(0x28C) = 0x3C00;
        CH_U32(0x154) |= 8;
    }
    if (CH_U32(0x154) & 0x02000000) {
        CH_S32(0x28C) = 0;
        return;
    }
    if (CH_U32(0x154) & 0x8) CH_S32(0x28C) = 0x3C00;
}
#undef CH_U32
#undef CH_S32
#undef CFG_S32
#undef G_S16

/* RKO (04/10/26 08:56) — T5.53: fn_8003C5F8, fn_8003CB3C, fn_8003D548 y damage_handler, desde el asm. Aritmética de
 * direcciones y de contadores en u32, como la consola (sin desbordes con signo de C); cada campo se relee donde el asm
 * lo relee. damage_handler tiene parches de SCON4 (inventory.csv 0x8003E808-0x8003EC7C): constantes cambiadas y dos
 * ganchos C2 de la cueva (scon4_c2_enable_poison_bleed_1 y scon4_c2_ztk_heals_red_health_1), que van en C bajo
 * SCON4() en su sitio en vez de llamar a un stub (son cortos y no llaman a nada). */
#define BD_U32(a) (DP(gu32, (a))->v)
#define BD_S32(a) (DP(gs32, (a))->v)
#define BD_S16(a) (DP(gs16, (a))->v)
#define BD_ADD(a, b) ((s32)((u32)(a) + (u32)(b)))

s32 fn_8004F234(s32 x);
s32 fn_8004F2D8(s32 x);
s32 fn_8010D864(void* c);
void chakra_meter_add(void* c, s32 x);   /* RKO (08/10/26 13:32) — T5.54: void*, como en chr_upd.c y seq12.c */
void fn_8003F1EC(void* c, s32 x);        /* (y chr_util.c, code_800180e8.c) */
void guard_meter_add(u8* c, s32 x);
void damage_rumble_if_not_cpu(u8* c, s32 a, s32 b);
void set_rumble(s32 port, s32 on);
/* RKO (10/10/26 08:16) — T5.58: prototipos de las definiciones (tools/protoxtu.py): el 2.º de
 * stats_update_total_special_jutsu_kos es el chr (save_data.c lo desreferencia) y el 4.º de fn_80034808 un puntero al
 * float (o NULL) que pasa a fn_80112F00 en r7 (code_800180e8.c) */
void stats_update_total_special_jutsu_kos(s32 n, void* chr);
void fn_80034808(u8* c, s32 a, gs32* state, void* f);
void fn_800D091C(void* c);

/* ¿está v en alguna de las 32 palabras de c+0x8D0 (4 bloques de 8, cada 0x20 B)? */
s32 fn_8003C5F8(u8* c, s32 v) {
    u32 a = GADDR(c);
    s32 k;

    for (k = 0; k < 4; k++, a += 0x20) {
        if (BD_S32(a + 0x8D0) == v) return 1;
        if (BD_S32(a + 0x8D4) == v) return 1;
        if (BD_S32(a + 0x8D8) == v) return 1;
        if (BD_S32(a + 0x8DC) == v) return 1;
        if (BD_S32(a + 0x8E0) == v) return 1;
        if (BD_S32(a + 0x8E4) == v) return 1;
        if (BD_S32(a + 0x8E8) == v) return 1;
        if (BD_S32(a + 0x8EC) == v) return 1;
    }
    return 0;
}

/* Las 20 entradas de 0x40 B de c+0x168 → +0x3C cuyos dos bits bajos de +0x0 estén a 0 y cuyo índice +0x8 (traducido
 * por la tabla s16 del modelo y acotado por la cuenta de c+0x110 → +0x28, igual que fn_8003D2D4) sea válido:
 * +0x20 = +0x30 anterior y, con el bit 0x20000000, +0x30 = mezcla (factor +0x3C) del punto +0x10 transformado por la
 * matriz del hueco +0xC y por la del hueco del índice; sin el bit, +0x30 = el punto por la del índice. */
void fn_8003CB3C(u8* c, s32 x) {
    u32 m = CU32(c, 0x110);
    u32 f = CU32(c, 0x114);
    u32 tbl = (BD_U32(f) & 4) ? BD_U32(f + 0x28) : BD_U32(f + 0x24);
    u32 off;
    s32 i;

    (void)x;
    for (i = 0, off = 0; i < 0x14; i++, off += 0x40) {
        u32 e = BD_U32(CU32(c, 0x168) + 0x3C) + off;
        s32 idx, v;
        u32 lim;
        gf32 p[3];
        gf32 q[3];

        if (BD_U32(e) & 3) continue;
        idx = BD_S32(e + 0x8);
        if (idx < BD_S16(tbl)) idx = BD_S16(tbl + ((u32)idx << 1) + 2);
        lim = BD_U32(m + 0x28);
        if (lim == 0) v = -1;
        else if (BD_S16(lim) <= 0) v = -1;
        else if (idx >= BD_S16(lim)) v = -1;
        else v = idx;
        if (v < 0) continue;
        BD_U32(e + 0x20) = BD_U32(e + 0x30);
        BD_U32(e + 0x24) = BD_U32(e + 0x34);
        BD_U32(e + 0x28) = BD_U32(e + 0x38);
        ((gu32*)p)[0].v = BD_U32(e + 0x10);
        ((gu32*)p)[1].v = BD_U32(e + 0x14);
        ((gu32*)p)[2].v = BD_U32(e + 0x18);
        if (BD_U32(e) & 0x20000000) {
            f32 t, a0;

            PSMTXMultVec(DP(f32, BD_U32(BD_U32(m + 0x3C) + (u32)BD_S32(e + 0xC) * 0xB4u + 0xA8u) + 0x44u), (void*)p, (void*)q);
            PSMTXMultVec(DP(f32, BD_U32(BD_U32(m + 0x3C) + (u32)v * 0xB4u + 0xA8u) + 0x44u), (void*)p, (void*)p);
            t = DP(gf32, e + 0x3C)->v;
            a0 = q[0].v;
            DP(gf32, e + 0x30)->v = PPC_FMADDS(t, p[0].v - a0, a0);
            a0 = q[1].v;
            DP(gf32, e + 0x34)->v = PPC_FMADDS(t, p[1].v - a0, a0);
            a0 = q[2].v;
            DP(gf32, e + 0x38)->v = PPC_FMADDS(t, p[2].v - a0, a0);
        } else {
            PSMTXMultVec(DP(f32, BD_U32(BD_U32(m + 0x3C) + (u32)v * 0xB4u + 0xA8u) + 0x44u), (void*)p, DP(void, e + 0x30));
        }
    }
}

/* ¿puede a golpear a b ahora? 0 si alguno está fuera (+0x150 bit 4), con +0x868, sin golpe activo (+0x2C8, +0x15C),
 * si b ya recibió el golpe +0x8CC de a (fn_8003C5F8), b sin +0x160, a con 0x04000000 en +0x12C, b con el bit 4 de
 * +0x130 o 0x100 de +0x854; después, según el tipo de golpe de a (+0x138: 0x80 alto, 0x40, 0x100 bajo) frente a la
 * guardia de b (+0x128). */
s32 fn_8003D548(u8* a, u8* b) {
    u32 t, g;

    if (CU32(a, 0x150) & 4) return 0;
    if (CU32(b, 0x150) & 4) return 0;
    if (CS32(a, 0x868) != 0) return 0;
    if (CS32(b, 0x868) != 0) return 0;
    if (CS32(a, 0x2C8) == 0) return 0;
    if (CS32(a, 0x15C) == -1) return 0;
    if (fn_8003C5F8(b, CS32(a, 0x8CC)) != 0) return 0;
    if (CS32(b, 0x160) == -1) return 0;
    if (CU32(a, 0x12C) & 0x04000000) return 0;
    if (CU32(b, 0x130) & 4) return 0;
    if (CU32(b, 0x854) & 0x100) return 0;
    t = CU32(a, 0x138);
    g = CU32(b, 0x128);
    if (t & 0x80) {
        if (!(g & 0x20)) return 1;
        if (g & 0x10) return 1;
        return 0;
    }
    if (t & 0x40) {
        if (!(g & 0x4000)) return 1;
        return 0;
    }
    if (t & 0x100) {
        if (g & 0x10) return 0;
        if (g & 0x20) return 0;
    }
    return 1;
}

/* ¿puede cargar chakra por su cuenta? (sin 0x10008000 en +0x128, 2 en +0x138 ni 0x80002 en +0x130, y fn_8010D864 = 0;
 * fn_8010D864 se llama siempre, como en el asm) */
static s32 dh_can_charge(u8* c) {
    s32 ok = 1;

    if (CU32(c, 0x128) & 0x10008000) ok = 0;
    if (CU32(c, 0x138) & 2) ok = 0;
    if (CU32(c, 0x130) & 0x00080002) ok = 0;
    if (fn_8010D864(c) != 0) ok = 0;
    return ok;
}

/* Por frame y personaje: carga y gasto de chakra (+0x28C, con lo acumulado en +0x290), regeneración y veneno de la
 * vida (+0x260 actual, +0x25C roja, +0x27C máxima, contadores +0x26C/+0x278), el daño pendiente +0x280 (vibración,
 * +0x264 y +0x25C), y el KO (+0x260 > +0x27C): devuelve 1 si el personaje cae en este frame. Al final recorta la vida
 * roja y recupera guardia. */
s32 damage_handler(u8* c) {
    s32 ko = 0;
    s32 sp = fn_8004F234(0);
    s32 k, r;

    if (CS32(c, 0x260) < 0 || (CU32(c, 0x130) & 0x00810000)) {
        CS32(c, 0x280) = 0;
        goto tail;
    }
    if (CS32(c, 0x28C) != -2) {
        if (CU32(c, 0x154) & 0x02000000) {
            CS32(c, 0x28C) = 0;
            goto hp;
        }
        if (sp == 0) {
            r = CS32(c, 0x300);
            if (r > 0) {
                CS32(c, 0x300) = BD_ADD(r, -1);
                if (CS32(c, 0x300) <= 0) CU32(c, 0x134) &= ~0x100u;
            }
            if (CS32(c, 0x28C) < 0x3C00) {
                if (CU32(c, 0x154) & 8) {
                    /* acompañante (0x00800000): no carga si su dueño está ocupado */
                    s32 own_ok = 1;
                    s32 ok;

                    if (CU32(c, 0x0) & 0x00800000) {
                        u8* q = DP(u8, CU32(DP(u8, CU32(c, 0x974)), 0x8));

                        if (q != NULL) {
                            u8* own = DP(u8, CU32(q, 0x0));

                            if ((CU32(own, 0x150) & 2) && (CU32(own, 0x128) & 0x8000)) own_ok = 0;
                            if (CU32(own, 0x138) & 2) own_ok = 0;
                            if (fn_8010D864(own) != 0) own_ok = 0;
                        }
                    }
                    ok = dh_can_charge(c);
                    if (ok != 0 && own_ok != 0) chakra_meter_add(c, 0x1E0);
                } else {
                    k = CS32(c, 0x1C);
                    if (k == 4) {
                        if ((CU32(c, 0x854) & 4) && dh_can_charge(c)) chakra_meter_add(c, SCON4() ? 0xF : 0x3C);
                    } else if (k == 8) {
                        if ((CU32(c, 0x854) & 2) && dh_can_charge(c)) chakra_meter_add(c, SCON4() ? 0 : 0x23);
                    }
                }
            }
        }
        if (CU32(c, 0x854) & 8) {
            CS32(c, 0x28C) = BD_ADD(CS32(c, 0x28C), -0x15);
            if (CS32(c, 0x28C) < 0) CS32(c, 0x28C) = 0;
        } else {
            r = CS32(c, 0x290);
            if (r < 0) {
                fn_8003F1EC(c, r);
                CS32(c, 0x290) = 0;
            } else if (r > 0) {
                chakra_meter_add(c, r);
                CS32(c, 0x290) = 0;
            }
            if (CU32(c, 0x0) & 0x2000) {
                CS32(c, 0x28C) = BD_ADD(CS32(c, 0x28C), SCON4() ? -0x20 : -0x2A);
                if (CS32(c, 0x28C) < 0) CS32(c, 0x28C) = 0;
            }
        }
    }
hp:
    if (!(CU32(c, 0x0) & 1) || (CU32(c, 0x0) & 8)) goto noact;
    if (CS32(DP(u8, lbl_802261D8.sceneWork), 0x8) == 5) goto noact;
    if (sp == 0) {
        /* regeneración o desgaste de la vida según el tipo de personaje +0x1C */
        k = CS32(c, 0x1C);
        if (k == 4) {
            if (CU32(c, 0x854) & 4) {
                CS32(c, 0x26C) = BD_ADD(CS32(c, 0x26C), 1);
                if (CS32(c, 0x26C) >= (SCON4() ? 2 : 4)) {
                    CS32(c, 0x26C) = 0;
                    r = CS32(c, 0x260);
                    if (r < CS32(c, 0x27C)) CS32(c, 0x260) = BD_ADD(r, 1);
                }
            }
        } else if (k == 3) {
            if (CU32(c, 0x854) & 2) {
                CS32(c, 0x26C) = BD_ADD(CS32(c, 0x26C), SCON4() ? 0 : 1);
                if (CS32(c, 0x26C) >= (SCON4() ? 0x5A : 0x14)) {
                    CS32(c, 0x26C) = 0;
                    r = CS32(c, 0x260);
                    if (r < CS32(c, 0x27C)) CS32(c, 0x260) = BD_ADD(r, 1);
                }
            }
        } else if (k == 8) {
            if (CU32(c, 0x854) & 2) {
                CS32(c, 0x26C) = BD_ADD(CS32(c, 0x26C), 1);
                if (CS32(c, 0x26C) >= (SCON4() ? 0x18 : 0x28)) {
                    CS32(c, 0x26C) = 0;
                    if (SCON4()) {
                        /* «ZTK Heals Red Health» (04): como 0x27, cura hacia la vida roja */
                        s32 red = CS32(c, 0x25C);

                        r = CS32(c, 0x260);
                        if (red < r) CS32(c, 0x260) = BD_ADD(r, -1);
                    } else {
                        r = CS32(c, 0x260);
                        if (r < CS32(c, 0x27C)) CS32(c, 0x260) = BD_ADD(r, 1);
                    }
                }
            }
        } else if (k == 0x27) {
            CS32(c, 0x26C) = BD_ADD(CS32(c, 0x26C), 1);
            if (CS32(c, 0x26C) >= 0x18) {
                s32 red;

                CS32(c, 0x26C) = 0;
                red = CS32(c, 0x25C);
                r = CS32(c, 0x260);
                if (red < r) CS32(c, 0x260) = BD_ADD(r, -1);
            }
        } else if (k == 0x1D) {
            if (CU32(c, 0x854) & 2) {
                r = CS32(c, 0x2FC);
                if (r > 0) {
                    CS32(c, 0x2FC) = BD_ADD(r, -1);
                    CS32(c, 0x26C) = BD_ADD(CS32(c, 0x26C), 1);
                    if (CS32(c, 0x26C) >= 6) {
                        CS32(c, 0x26C) = 0;
                        r = CS32(c, 0x260);
                        if (r > 0) CS32(c, 0x260) = BD_ADD(r, -1);
                    }
                }
            }
        }
        /* 0x20000000 / 0x2000 de +0x154 (no los dos): cada 20 frames, +1 o -1 a la vida */
        if ((CU32(c, 0x154) & 0x20002000) != 0x20002000) {
            if (CU32(c, 0x154) & 0x20000000) {
                CS32(c, 0x278) = BD_ADD(CS32(c, 0x278), 1);
                if (CS32(c, 0x278) == 0x14) {
                    CS32(c, 0x278) = 0;
                    r = CS32(c, 0x260);
                    if (r < CS32(c, 0x27C)) CS32(c, 0x260) = BD_ADD(r, 1);
                }
            }
            if (CU32(c, 0x154) & 0x2000) {
                CS32(c, 0x278) = BD_ADD(CS32(c, 0x278), 1);
                if (CS32(c, 0x278) == 0x14) {
                    CS32(c, 0x278) = 0;
                    CS32(c, 0x260) = BD_ADD(CS32(c, 0x260), -1);
                    if (CS32(c, 0x260) < 0) CS32(c, 0x260) = 0;
                }
            }
        }
    }
    if (SCON4()) {
        /* «Enable Poison/Bleed» (gancho C2 en damage_handler+0x5A4): con 0x40000000 en +0x148, +0x274 lleva dos
         * contadores de 16 bits (alto: cada cuánto se pierde 1 de vida, tope en el alto de +0x278; bajo: duración,
         * tope en el bajo de +0x278) */
        if (CU32(c, 0x148) & 0x40000000) {
            u32 w = CU32(c, 0x274);
            u32 hi = (w >> 16) + 1;
            u32 lo = (w & 0xFFFF) + 1;
            u32 lim;

            CU32(c, 0x274) = lo | (hi << 16);
            lim = CU32(c, 0x278);
            if ((s32)hi == (s32)(lim >> 16)) {
                CU32(c, 0x274) = lo;
                r = CS32(c, 0x260);
                if (r < CS32(c, 0x27C)) CS32(c, 0x260) = BD_ADD(r, 1);
            }
            if ((s32)(lim & 0xFFFF) == (s32)lo) {
                CU32(c, 0x274) = 0;
                CU32(c, 0x148) &= ~0x40000000u;
            }
        }
    }
    r = CS32(c, 0x280);
    if (r < 0) {
        /* curación pendiente */
        CS32(c, 0x260) = BD_ADD(CS32(c, 0x260), r);
        if (CS32(c, 0x260) < 0) CS32(c, 0x260) = 0;
        CS32(c, 0x280) = 0;
    } else if (r != 0) {
        /* daño pendiente */
        s32 rb;

        if ((CU32(c, 0x154) & 0x4000) && CS32(DP(u8, lbl_802261D8.sceneWork), 0x18) < 0x258) CS32(c, 0x280) = 0;
        rb = BD_ADD((u32)CS32(c, 0x280) << 2, 0x40);
        if (rb > 0xFF) rb = 0xFF;
        damage_rumble_if_not_cpu(c, 0, rb / 10 + 10);
        CS32(c, 0x260) = BD_ADD(CS32(c, 0x260), CS32(c, 0x280));
        r = CS32(c, 0x280);
        CS32(c, 0x264) = BD_ADD(CS32(c, 0x264), (s32)((u32)r * 0x3Cu) / 100);
        k = CS32(c, 0x1C);
        if (k == 0x27 || (SCON4() && k == 8)) {
            CS32(c, 0x25C) = BD_ADD(CS32(c, 0x25C), (s32)((u32)CS32(c, 0x280) * 0x46u) / 100);
        } else {
            CS32(c, 0x25C) = BD_ADD(CS32(c, 0x25C), (s32)((u32)CS32(c, 0x280) * 0x50u) / 100);
        }
        if (CS32(c, 0x264) > CS32(c, 0x27C)) CS32(c, 0x264) = CS32(c, 0x27C);
        if (CS32(c, 0x25C) > CS32(c, 0x27C)) CS32(c, 0x25C) = CS32(c, 0x27C);
        r = CS32(c, 0x280);
        CS32(c, 0x288) = r;
        CS32(c, 0x280) = 0;
    }
    if ((CU32(c, 0x124) & 2) || (CU32(c, 0x0) & 0x01000000)) {
        /* sin KO propio: vida a 0 y, en los modos 6/7, aviso a la escena */
        if (CS32(c, 0x260) > CS32(c, 0x27C)) {
            CS32(c, 0x260) = 0;
            CS32(c, 0x264) = 0;
            if (lbl_802261D8.battleMode == 6 || lbl_802261D8.battleMode == 7) {
                CU32(DP(u8, lbl_802261D8.sceneWork), 0x0) |= 0x40000000;
            }
        }
        goto tail;
    }
    if (CS32(c, 0x260) <= CS32(c, 0x27C)) goto tail;
    /* KO */
    if (CS32(c, 0x10) == 0) set_rumble(CS32(c, 0x4), 0);
    damage_rumble_if_not_cpu(c, 0, 0x78);
    ko = 1;
    CU32(c, 0x0) |= 0x10;
    CS32(c, 0x260) = -1;
    CS32(c, 0x264) = -1;
    CS32(c, 0x25C) = -1;
    CS32(c, 0x2DC) = -1;
    if (fn_8004F234(0) != 0) {
        stats_update_total_special_jutsu_kos(1, DP(void, CU32(c, 0x95C)));
    } else if (fn_8004F2D8(0) != 0) {
        stats_update_total_special_jutsu_kos(1, DP(void, CU32(c, 0x95C)));
    }
    if (lbl_802261D8.flags8 & 0x40000000) CU32(c, 0x12C) |= 0x00200000;
    if ((CU32(c, 0x0) & 0x00800000) && CS32(c, 0x1C) == 0xE) {
        /* acompañante 0xE: su dueño cae con él */
        u8* q = DP(u8, CU32(DP(u8, CU32(c, 0x974)), 0x8));

        if (q != NULL) {
            u8* own = DP(u8, CU32(q, 0x0));

            if (CS32(own, 0x260) != -1) {
                CU32(own, 0x0) |= 0x10000010;
                own = DP(u8, CU32(q, 0x0));
                CU32(own, 0x12C) |= 0x04000000;
                CS32(DP(u8, CU32(q, 0x0)), 0x260) = -1;
                CS32(DP(u8, CU32(q, 0x0)), 0x25C) = -1;
                CS32(DP(u8, CU32(q, 0x0)), 0x2DC) = -1;
                CS32(DP(u8, CU32(q, 0x0)), 0x830) = -1;
            }
        }
    }
    if (!(CU32(c, 0x0) & 1)) goto tail;
    if (!(lbl_802261D8.flags8 & 0x8000000C)) goto tail;
    if (CS32(c, 0x10) == 0) goto tail;
    {
        /* KO a un jugador humano: contador de la partida (tope 999999) */
        u8* cfg = (u8*)&lbl_802261D8;

        if (((gs16*)(cfg + 0x152))->v == 2) {
            r = BD_ADD(((gs32*)(cfg + 0x1B0))->v, 1);
            ((gs32*)(cfg + 0x1B0))->v = r;
            if (r > 0xF423F) ((gs32*)(cfg + 0x1B0))->v = 0xF423F;
        } else if (((gs16*)(cfg + 0x40E))->v == 2) {
            r = BD_ADD(((gs32*)(cfg + 0x46C))->v, 1);
            ((gs32*)(cfg + 0x46C))->v = r;
            if (r > 0xF423F) ((gs32*)(cfg + 0x46C))->v = 0xF423F;
        }
    }
    if (!(CU32(c, 0x0) & 0x10)) goto tail;
    if (CU32(c, 0x140) & 0x01000000) goto tail;
    if (CU32(c, 0x128) & 0x00100000) goto tail;
    {
        gs32 st;

        st.v = 3;
        CU32(c, 0x0) &= ~1u;
        fn_80034808(c, 0, &st, NULL);
        fn_800D091C(c);
    }
    goto tail;
noact:
    CS32(c, 0x280) = 0;
tail:
    if (CS32(c, 0x25C) > CS32(c, 0x260)) CS32(c, 0x25C) = CS32(c, 0x260);
    if (!(CU32(c, 0x128) & 0x10008000)) guard_meter_add(c, 2);
    return ko;
}

/* RKO (04/10/26 10:01) — T5.53: guard_meter_add, fn_8003F1EC y chakra_meter_add (callees por frame de damage_handler),
 * desde el asm. Las sumas pasan por float como en el asm: entero → float (fsubs del truco 0x43300000, que redondea a
 * simple), fadds/fmadds/fmuls en simple y fctiwz. Sin escena (+0x14 de GameCfg.sceneWork = 0) o con pausa (bits 0xF00
 * de su +0x0), no hacen nada. */
#include "guest/ppcint.h"
extern const gf32 lbl_802788A0;  /* 1.0f */
extern const gf32 lbl_802788A4;  /* 0.125f */
extern const gf32 lbl_802788A8;  /* 2.0f */
s32 sound_queue_add(s32 id, s32 snd, s32 vol, s32 delay, s32 extra);   /* sound_q.c */
void fn_80113088(void* c);

/* x · (1 + 0.125 · min(n - 1, 10)) con n = golpes del combo (+0x164 + +0x166, s16), si n > 1 */
static s32 bm_combo_scale(u8* c, s32 x) {
    s32 n = BD_ADD(((gs16*)(c + 0x164))->v, ((gs16*)(c + 0x166))->v);

    if (n > 1) {
        s32 k = BD_ADD(n, -1);

        if (k > 10) k = 10;
        x = PPC_FCTIWZ(PPC_FMULS((f32)x, PPC_FMADDS(lbl_802788A4.v, (f32)k, lbl_802788A0.v)));
    }
    return x;
}

/* guardia +0x294 += x (escalado por el combo; por float si la vida pasa del 80 %), entre 0 y el máximo +0x298 */
void guard_meter_add(u8* c, s32 x) {
    u8* sw = DP(u8, lbl_802261D8.sceneWork);

    if (CS32(sw, 0x14) == 0) return;
    if (CU32(sw, 0x0) & 0xF00) return;
    x = bm_combo_scale(c, x);
    if (PPC_DIVW((s32)((u32)CS32(c, 0x260) * 100u), CS32(c, 0x27C)) > 0x50) {
        x = PPC_FCTIWZ((f32)x + (f32)CS32(c, 0x294));
    } else {
        x = BD_ADD(CS32(c, 0x294), x);
    }
    if (x > CS32(c, 0x298)) x = CS32(c, 0x298);
    if (x < 0) x = 0;
    CS32(c, 0x294) = x;
}

/* chakra +0x28C += x (x < 0: gasto), por float y sin bajar de 0; no con chakra negativo, 0x1008 en +0x854, 0x100 en
 * +0x134 ni 0x2000 en +0x0. RKO (08/10/26 13:32) — T5.54: parámetro void*, igual que todas sus declaraciones. */
void fn_8003F1EC(void* cp, s32 x) {
    u8* c = (u8*)cp;
    s32 cur = CS32(c, 0x28C);
    s32 r;

    if (cur < 0) return;
    if (CU32(c, 0x854) & 0x1008) return;
    if (CU32(c, 0x134) & 0x100) return;
    if (CU32(c, 0x0) & 0x2000) return;
    r = PPC_FCTIWZ((f32)cur + (f32)x);
    if (r < 0) r = 0;
    CS32(c, 0x28C) = r;
}

/* chakra +0x28C += x, hasta 0x3C00. Personaje activo (bit 0): x escalado por el combo, /3 con 0x80000000 en +0x154 y
 * ×2 si la vida pasa del 80 %. Al llenarse (sin ser acompañante 0x01000000): sonido 0x219 y fn_80113088.
 * RKO (08/10/26 13:32) — T5.54: parámetro void*, igual que todas sus declaraciones. */
void chakra_meter_add(void* cp, s32 x) {
    u8* c = (u8*)cp;
    u8* sw = DP(u8, lbl_802261D8.sceneWork);
    s32 cur, nv;
    u32 f154, f0;

    if (CS32(sw, 0x14) == 0) return;
    if (CU32(sw, 0x0) & 0xF00) return;
    cur = CS32(c, 0x28C);
    if (cur < 0) return;
    if (CU32(c, 0x854) & 0x1008) return;
    if (CU32(c, 0x134) & 0x100) return;
    f154 = CU32(c, 0x154);
    if (f154 & 4) return;
    f0 = CU32(c, 0x0);
    if (f0 & 0x2000) return;
    if (f0 & 1) {
        x = bm_combo_scale(c, x);
        if (f154 & 0x80000000) x = x / 3;
        if (PPC_DIVW((s32)((u32)CS32(c, 0x260) * 100u), CS32(c, 0x27C)) > 0x50) {
            nv = PPC_FCTIWZ(PPC_FMADDS(lbl_802788A8.v, (f32)x, (f32)cur));
        } else {
            nv = PPC_FCTIWZ((f32)cur + (f32)x);
        }
    } else {
        nv = PPC_FCTIWZ((f32)cur + (f32)x);
    }
    if (!(f0 & 0x01000000) && cur != 0x3C00 && nv >= 0x3C00) {
        sound_queue_add(0x300, 0x219, 0x7F00, 0, 0);
        fn_80113088(c);
    }
    if (nv > 0x3C00) nv = 0x3C00;
    if (nv < 0) nv = 0;
    CS32(c, 0x28C) = nv;
}
#undef BD_U32
#undef BD_S32
#undef BD_S16
#undef BD_ADD

/* RKO (08/10/26 13:32) — T5.54: is_chakra_negative y fn_8003CA2C, desde el asm (las dos son hojas). */
extern const gf32 lbl_802787A4;  /* -1.0f */

/* chakra +0x28C > 0 (con signo). El nombre del mapa engaña: neg + andc + srwi 31 es el «x > 0» de MWCC
 * (0 y 0x80000000 dan 0). fn_8001AD0C no deja transformarse si devuelve 1. */
s32 is_chakra_negative(u8* c) {
    return CS32(c, 0x28C) > 0;
}

/* Máximo de +0x1C (float) en las entradas de 0x40 B del nodo de colisión (+0x34 cuenta, +0x3C tabla) cuyos dos bits
 * bajos de +0x0 estén a 0; -1.0 si no hay ninguna o la cuenta es ≤ 0. fcmpo + ble: solo sube si f > máximo (con NaN
 * no). La cuenta se lee una vez (ctr) y la tabla en cada vuelta, como el asm. */
f32 fn_8003CA2C(void* node) {
    u8* n = (u8*)node;
    s32 cnt = CS32(n, 0x34);
    f32 best = lbl_802787A4.v;
    u32 off = 0;

    if (cnt <= 0) return best;
    do {
        u8* e = DP(u8, CU32(n, 0x3C) + off);

        if (!(CU32(e, 0x0) & 3)) {
            f32 f = ((gf32*)(e + 0x1C))->v;

            if (f > best) best = f;
        }
        off += 0x40;
    } while (--cnt != 0);
    return best;
}

/* RKO (10/10/26 13:24) — T5.59: fn_8003C7DC y fn_8003CA74, desde el asm (detección de golpe del combate, llamada
 * desde fn_80039A7C para cada pareja atacante/defensor). */
extern const gf32 lbl_80278770;  /* 0.0f */
extern const gf32 lbl_80278760;  /* 0.5f */
extern const gf32 lbl_8027873C;  /* 1.0f */
f32 fn_80041B18(void* cp, void* op, s32 x);                             /* chr_phys.c */
u32 fn_8006B114(void* node, void* other, void* e);                      /* model1.c */
u32 fn_8006B5AC(void* node, s32 idx, u32 mask, u32 excl, void* out);    /* model1.c */
void fn_8003CA74(void* node, f32* out);

#define BC_U32(a) (DP(gu32, (a))->v)
#define BC_S32(a) (DP(gs32, (a))->v)
#define BC_F32(a) (DP(gf32, (a))->v)
/* fadds con el NaN de frA (Gekko); GCC puede conmutar los operandos de addss */
static inline f32 bc_fadds(f32 a, f32 b) { return isnan(a) ? a + a : a + b; }

/* RKO (10/10/26 14:36) — T5.59: fn_8003C6E4, desde el asm (choque de golpes, desde fn_80039A7C). Las cajas de golpe
 * ocupadas de a (bits 0-1 de +0x0 a 0) que no son de agarre (sin 0x1000) y con radio +0x2C no negativo (fcmpo + blt:
 * con NaN sí cuentan) se prueban contra las de b con fn_8006AE58 (model1.c; en r4 le llega el nodo de a, que no lee).
 * La primera que choca: v = punto medio de la caja (+0x30 anterior, +0x20 actual; fsubs + fmadds), v[3] = 1, devuelve
 * 1; ninguna, 0. La cuenta (+0x34 del nodo de a+0x168) se relee en cada vuelta. */
u32 fn_8006AE58(void* node, void* other, void* e);                      /* model1.c */

u32 fn_8003C6E4(void* ap, void* bp, void* vp) {
    u8* a = (u8*)ap;
    u8* b = (u8*)bp;
    gf32* V = (gf32*)vp;
    f32 zero = lbl_80278770.v;
    u32 off;
    s32 i;

    for (i = 0, off = 0;; i++, off += 0x40) {
        u32 node = CU32(a, 0x168);
        u32 e, w;

        if (i >= BC_S32(node + 0x34)) break;
        e = BC_U32(node + 0x3C) + off;
        w = BC_U32(e);
        if (w & 3) continue;
        if (w & 0x1000) continue;
        if (BC_F32(e + 0x2C) < zero) continue;
        if (fn_8006AE58(DP(void, CU32(b, 0x168)), DP(void, node), DP(void, e)) != 0) {
            f32 h = lbl_80278760.v;
            f32 p;

            p = BC_F32(e + 0x30);
            V[0].v = PPC_FMADDS(h, BC_F32(e + 0x20) - p, p);
            p = BC_F32(e + 0x34);
            V[1].v = PPC_FMADDS(h, BC_F32(e + 0x24) - p, p);
            p = BC_F32(e + 0x38);
            V[2].v = PPC_FMADDS(h, BC_F32(e + 0x28) - p, p);
            V[3].v = lbl_8027873C.v;
            return 1;
        }
    }
    return 0;
}

/* ¿Golpea el atacante a (r3) al defensor b (r4)? v (f32[4], en la pila del llamador) recibe el punto del golpe y v[3]
 * un peso. Primero, b es «intocable» si tiene el bit 0x40000 de +0x128, o alguno de 0x30000 sin 0x08000000 y sin el
 * 0x80 de +0x12C; v[3] = 0 siempre (después de leer a+0x138), y si b es intocable y a no lleva el 0x1000 de +0x138,
 * devuelve 0. Después recorre las cajas de golpe de a (entradas de 0x40 B de a+0x168 → +0x3C; +0x34 cuenta, releída
 * en cada vuelta) que estén ocupadas (bits 0-1 de +0x0 a 0):
 * - con el bit 0x1000 (caja de agarre de escenario): si fn_8006B5AC la ve chocar con la lista de nodos dinámicos
 *   (lbl_80228F28+0x18), GameState +0x60 = 1, +0x68 = 1, +0x64 = a+0x858 / 20 y, si no es 0, mensaje 0x200 a las
 *   tareas; sigue con la siguiente caja;
 * - radio +0x2C < 0 (caja de distancia; fcmpo + bge: con NaN no): si b no tiene 0x40080 en +0x12C y la distancia de
 *   fn_80041B18(a, b, 1) es menor que −radio, v = posición de b (+0x19C) y devuelve 4;
 * - si no, si fn_8006B114 da choque de la caja con el nodo de colisión de b (+0x16C), v = punto medio de la caja
 *   (+0x30 anterior, +0x20 actual), luego el punto medio con el centro de fn_8003CA74 (b+0x16C), v[3] = 1 y devuelve 1.
 * Ninguna caja: 0. A fn_8006B114 le llega en r4 el nodo de a (no lo lee). */
u32 fn_8003C7DC(void* ap, void* bp, void* vp) {
    u8* a = (u8*)ap;
    u8* b = (u8*)bp;
    gf32* V = (gf32*)vp;
    u32 f = CU32(b, 0x128);
    s32 hit = 0;
    u32 g, off;
    s32 i;

    if ((f & 0x40000) || ((f & 0x30000) && !(f & 0x08000000) && !(CU32(b, 0x12C) & 0x80))) hit = 1;
    g = CU32(a, 0x138) & 0x1000;
    V[3].v = lbl_80278770.v;
    if (hit != 0 && g == 0) return 0;
    for (i = 0, off = 0;; i++, off += 0x40) {
        u32 node = CU32(a, 0x168);
        u32 e, w;

        if (i >= BC_S32(node + 0x34)) break;
        e = BC_U32(node + 0x3C) + off;
        w = BC_U32(e);
        if (w & 3) continue;
        if (w & 0x1000) {
            s32 n;

            if (fn_8006B5AC(DP(void, node), i, 0x1000, 0, lbl_80228F28 + 0x18) == 0) continue;
            lbl_8022342C.unk60 = 1;
            n = CS32(a, 0x858);
            CS32((u8*)&lbl_8022342C, 0x68) = 1;
            n /= 20;
            CS32((u8*)&lbl_8022342C, 0x64) = n;
            if (n != 0) TskSendMsg(0x200);
            continue;
        }
        if (BC_F32(e + 0x2C) < lbl_80278770.v) {
            f32 d;

            if (CU32(b, 0x12C) & 0x40080) continue;
            d = fn_80041B18(a, b, 1);
            if (d < -BC_F32(e + 0x2C)) {
                V[0].v = ((gf32*)(b + 0x19C))->v;
                V[1].v = ((gf32*)(b + 0x1A0))->v;
                V[2].v = ((gf32*)(b + 0x1A4))->v;
                return 4;
            }
            continue;
        }
        if (fn_8006B114(DP(void, CU32(b, 0x16C)), DP(void, node), DP(void, e)) != 0) {
            f32 h = lbl_80278760.v;
            f32 p;
            gf32 c[3];

            p = BC_F32(e + 0x30);
            V[0].v = PPC_FMADDS(h, BC_F32(e + 0x20) - p, p);
            p = BC_F32(e + 0x34);
            V[1].v = PPC_FMADDS(h, BC_F32(e + 0x24) - p, p);
            p = BC_F32(e + 0x38);
            V[2].v = PPC_FMADDS(h, BC_F32(e + 0x28) - p, p);
            fn_8003CA74(DP(void, CU32(b, 0x16C)), (f32*)(void*)c);
            h = lbl_80278760.v;
            p = c[0].v;
            V[0].v = PPC_FMADDS(h, V[0].v - p, p);
            p = c[1].v;
            V[1].v = PPC_FMADDS(h, V[1].v - p, p);
            p = c[2].v;
            V[2].v = PPC_FMADDS(h, V[2].v - p, p);
            V[3].v = lbl_8027873C.v;
            return 1;
        }
    }
    return 0;
}

/* Centro de las restricciones activas del nodo (entradas de 0x40 B en +0x3C, cuenta +0x34 releída en cada vuelta):
 * media de los puntos +0xC/+0x1C/+0x2C de la matriz de cada una (+0x4) cuyo +0x1C sea > 0 (fcmpo + ble: con NaN no).
 * out (f32[3]) se pone a 0 al entrar y se acumula en memoria; al final se multiplica por 1/n (n = 0 → 1/0 = inf, como
 * en la consola). El +0x4 de la entrada se relee para cada componente. */
void fn_8003CA74(void* node, f32* out) {
    u8* n = (u8*)node;
    gf32* O = (gf32*)(void*)out;
    f32 cnt = lbl_80278770.v;
    f32 inv;
    u32 off;
    s32 i;

    O[0].v = cnt;
    O[1].v = cnt;
    O[2].v = cnt;
    for (i = 0, off = 0; i < CS32(n, 0x34); i++, off += 0x40) {
        u32 e = CU32(n, 0x3C) + off;

        if (BC_U32(e) & 3) continue;
        if (!(BC_F32(e + 0x1C) > lbl_80278770.v)) continue;
        {
            f32 x = O[0].v;
            f32 y = BC_F32(BC_U32(e + 0x4) + 0xC);

            cnt = bc_fadds(cnt, lbl_8027873C.v);
            O[0].v = bc_fadds(x, y);
        }
        O[1].v = bc_fadds(O[1].v, BC_F32(BC_U32(e + 0x4) + 0x1C));
        O[2].v = bc_fadds(O[2].v, BC_F32(BC_U32(e + 0x4) + 0x2C));
    }
    inv = lbl_8027873C.v / cnt;
    O[0].v = PPC_FMULS(O[0].v, inv);
    O[1].v = PPC_FMULS(O[1].v, inv);
    O[2].v = PPC_FMULS(O[2].v, inv);
}
#undef BC_U32
#undef BC_S32
#undef BC_F32

/* RKO (10/10/26 15:37) — T5.59 (revisión de «mixto»): counter_hit_check y fn_8003DA84, desde el asm. Con fn_8003C7DC
 * en C, fn_80039A7C (code_800376b0.c) las llama en cada golpe confirmado (antes el stub de fn_8003C7DC devolvía 0 y no
 * se llegaba): en stub dejaban el +0x140 del defensor a 0 (sin la dirección del golpe) y el multiplicador de fuerza a 0
 * (t551_pow → 0). */
s32 fn_8004189C(u8* c, u8* t, s32 x);                                   /* chr_phys.c */

/* |x| como srawi/xor/subf (0x80000000 se queda negativo) */
static s32 hit_iabs(s32 x) {
    u32 s = (u32)(x >> 31);

    return (s32)(((u32)x ^ s) - s);
}

/* multiplicador de fuerza del golpe de a sobre b (0x80 = ×1, 0xA0 = ×1,25). Contraataque si b tiene el bit 0x80000000
 * de +0x128 o alguno de 0x30000000 en +0x140 (que acaba de poner fn_8003DA84): entonces +0x140 |= 0x02000000 y 0xA0 si
 * a tiene el 2 de +0x138 o si el s16 +0x164 (de a o, con 0x01000000 en a+0x0 y compañero, del personaje de
 * +0x974 → +0x4 → +0x0) es 0. La dirección de ese s16 se calcula al entrar y solo se lee al final, como el asm. */
s32 counter_hit_check(void* ap, void* bp) {
    u8* a = (u8*)ap;
    u8* b = (u8*)bp;
    u32 src = GADDR(a) + 0x164u;

    if (CU32(a, 0x0) & 0x01000000) {
        u32 p = CU32(a, 0x974);

        if (p != 0) src = DP(gu32, DP(gu32, p + 4u)->v)->v + 0x164u;
    }
    if (!(CU32(b, 0x128) & 0x80000000u) && !(CU32(b, 0x140) & 0x30000000)) return 0x80;
    CU32(b, 0x140) |= 0x02000000;
    if (CU32(a, 0x138) & 2) return 0xA0;
    if (DP(gs16, src)->v == 0) return 0xA0;
    return 0x80;
}

/* dirección del golpe de a sobre b: ang = fn_8004189C(a, b, 1); f = b+0x140 & 0xB0000000 (0xB1000000 con 0x8000 en
 * b+0x128). Ángulo de a: a+0x1B0 + ang si a+0x2C0 es 0; si no, a+0x1B0 + a+0x2B8, y con |fn_8004189C(b, a, 1)| > 0x4000
 * (b de espaldas) pasa a a+0x1B0 + ang con 0x00800000 si |d| < 0x4000 y |ang| > 0x4000; si no, con |d| > 0x4000 y
 * |ang| > 0x4000 (d = b+0x1B0 − ángulo − 0x8000 en s16). Con el d final: 4 si d < 0 (8 si no), 1 si |d| < 0x1555 o 2 si
 * |d| > 0x4E38. b+0x140 = f, b+0x144 = 0 y devuelve f. Aritmética de ángulos en u32 como el asm. */
u32 fn_8003DA84(void* ap, void* bp) {
    u8* a = (u8*)ap;
    u8* b = (u8*)bp;
    s32 ang = fn_8004189C(a, b, 1);
    u32 f, yb, ya;
    s32 d;

    if (CU32(b, 0x128) & 0x8000) {
        f = CU32(b, 0x140) & 0xB1000000u;
    } else {
        f = CU32(b, 0x140) & 0xB0000000u;
    }
    if (CS32(a, 0x2C0) == 0) {
        yb = CU32(b, 0x1B0);
        ya = CU32(a, 0x1B0) + (u32)ang;
    } else {
        s32 back;

        yb = CU32(b, 0x1B0);
        ya = CU32(a, 0x1B0) + CU32(a, 0x2B8);
        back = hit_iabs(fn_8004189C(b, a, 1)) > 0x4000;
        d = (s32)(s16)(u16)(yb - ya - 0x8000u);
        if (back) {
            if (hit_iabs(d) < 0x4000 && hit_iabs(ang) > 0x4000) {
                f |= 0x00800000;
                ya = CU32(a, 0x1B0) + (u32)ang;
            }
        } else {
            if (hit_iabs(d) > 0x4000 && hit_iabs(ang) > 0x4000) ya = CU32(a, 0x1B0) + (u32)ang;
        }
    }
    d = (s32)(s16)(u16)(yb - ya - 0x8000u);
    f |= d < 0 ? 4 : 8;
    if (hit_iabs(d) < 0x1555) {
        f |= 1;
    } else if (hit_iabs(d) > 0x4E38) {
        f |= 2;
    }
    CU32(b, 0x140) = f;
    CU32(b, 0x144) = 0;
    return f;
}

/* RKO (09/10/26 22:19) — T5.58: create_hitbox y fn_8003CE10, desde el asm (grupo 0x21 de la VM: 0x04/0x11 y 0x13).
 * Las cajas de golpe son las 20 entradas de 0x40 B de c+0x168 → +0x3C; las que tienen alguno de los dos bits bajos de
 * +0x0 están libres (fn_8003CB3C actualiza por frame las ocupadas). El hueso del script se traduce con la tabla s16 de
 * c+0x114 → +0x24 (+0x28 con el bit 4 de espejo; la 1.ª palabra es la cuenta) y se acota con la cuenta de c+0x110 →
 * +0x28, igual que fn_8003CB3C. pos (f32[4], en la pila del llamador) = punto en el hueso y radio. */
/* +0x4 de la caja = &GameState (lbl_8022342C, declarado en game/game.h) */

#define HB_U32(a) (DP(gu32, (a))->v)
#define HB_S32(a) (DP(gs32, (a))->v)
#define HB_S16(a) (DP(gs16, (a))->v)
#define HB_F32(a) (DP(gf32, (a))->v)
/* matriz del JObj del hueco v del modelo m (huecos de 0xB4 B en m+0x3C, JObj en +0xA8, matriz en +0x44) */
#define HB_MTX(m, v) DP(f32, HB_U32(HB_U32((m) + 0x3C) + (u32)(v) * 0xB4u + 0xA8u) + 0x44u)

/* hueso b del script → hueco: si b < la cuenta de tbl (s16 en +0x0), tbl[1 + b] (s16); si no, b tal cual */
static s32 hb_bone(u32 tbl, s32 b) {
    return b < HB_S16(tbl) ? HB_S16(tbl + 2u + ((u32)b << 1)) : b;
}

/* hueco v acotado por la cuenta s16 de m+0x28: -1 si la tabla es nula, la cuenta ≤ 0 o v ≥ cuenta (con signo). El asm
 * lee la cuenta con lha; aquí se relee (sin escrituras entre medias). */
static s32 hb_clamp(u32 m, s32 v) {
    u32 lim = HB_U32(m + 0x28);

    if (lim == 0) return -1;
    if (HB_S16(lim) <= 0) return -1;
    if (v >= HB_S16(lim)) return -1;
    return v;
}

/* La primera caja libre cuyo hueso dé hueco válido: +0x0 = 0x1004 (kind ≠ 0) u 8, +0x4 = GameState, +0xC = 0,
 * +0x10 = pos (local), +0x30 = pos por la matriz del hueco, +0x20 = esa posición (la «anterior»), +0x2C = radio y
 * +0x8 = el hueso; devuelve el hueso, o -1 si no hay caja. Con espejo, cada caja libre que se mira multiplica pos[2]
 * por -1 en el buffer del llamador (el asm lo hace dentro del bucle, antes de validar el hueco). */
u32 create_hitbox(void* cp, s32 kind, s32 bone, f32* pos) {
    u8* c = (u8*)cp;
    gf32* P = (gf32*)(void*)pos;
    u32 off;
    s32 i;

    for (i = 0, off = 0; i < 0x14; i++, off += 0x40) {
        u32 e = HB_U32(CU32(c, 0x168) + 0x3C) + off;
        u32 f, m, tbl;
        s32 v;
        gf32 w[3];

        if (!(HB_U32(e) & 3)) continue;
        f = CU32(c, 0x114);
        m = CU32(c, 0x110);
        if (HB_U32(f) & 4) {
            P[2].v = PPC_FMULS(P[2].v, lbl_802787A4.v);
            tbl = HB_U32(CU32(c, 0x114) + 0x28);
        } else {
            tbl = HB_U32(f + 0x24);
        }
        v = hb_clamp(m, hb_bone(tbl, bone));
        if (v < 0) continue;
        HB_U32(e) = kind != 0 ? 0x1004 : 8;
        HB_U32(e + 0x4) = GADDR(&lbl_8022342C);
        HB_U32(e + 0xC) = 0;
        HB_F32(e + 0x10) = P[0].v;
        HB_F32(e + 0x14) = P[1].v;
        HB_F32(e + 0x18) = P[2].v;
        w[0].v = P[0].v;
        w[1].v = P[1].v;
        w[2].v = P[2].v;
        PSMTXMultVec(HB_MTX(m, v), (void*)w, DP(void, e + 0x30));
        HB_F32(e + 0x20) = HB_F32(e + 0x30);
        HB_F32(e + 0x24) = HB_F32(e + 0x34);
        HB_F32(e + 0x28) = HB_F32(e + 0x38);
        HB_F32(e + 0x2C) = P[3].v;
        HB_S32(e + 0x8) = bone;
        return (u32)bone;
    }
    return (u32)-1;
}

/* Como create_hitbox con un segundo hueso b2 (misma tabla) que también tiene que dar hueco válido. Con kind ≠ 0 es
 * create_hitbox con el primero. Con kind 0: +0x0 = 0x20000008, +0xC = el hueco de b2, q = pos por la matriz de b2,
 * p = pos por la de b, +0x30 = q + t·(p − q) (fsubs + fmadds), +0x20 = +0x30 releído y +0x3C = t. */
u32 fn_8003CE10(void* cp, s32 kind, s32 bone, f32* pos, s32 b2, f32 t) {
    u8* c = (u8*)cp;
    gf32* P = (gf32*)(void*)pos;
    u32 off;
    s32 i;

    for (i = 0, off = 0; i < 0x14; i++, off += 0x40) {
        u32 e = HB_U32(CU32(c, 0x168) + 0x3C) + off;
        u32 f, m, tbl;
        s32 v, v2;
        gf32 w[3];

        if (!(HB_U32(e) & 3)) continue;
        f = CU32(c, 0x114);
        m = CU32(c, 0x110);
        if (HB_U32(f) & 4) {
            P[2].v = PPC_FMULS(P[2].v, lbl_802787A4.v);
            tbl = HB_U32(CU32(c, 0x114) + 0x28);
        } else {
            tbl = HB_U32(f + 0x24);
        }
        v = hb_bone(tbl, bone);   /* el asm traduce los dos huesos antes de acotar ninguno */
        v2 = hb_bone(tbl, b2);
        v = hb_clamp(m, v);
        if (v < 0) continue;
        v2 = hb_clamp(m, v2);
        if (v2 < 0) continue;
        if (kind != 0) {
            HB_U32(e) = 0x1004;
            HB_U32(e + 0x4) = GADDR(&lbl_8022342C);
            HB_U32(e + 0xC) = 0;
            HB_F32(e + 0x10) = P[0].v;
            HB_F32(e + 0x14) = P[1].v;
            HB_F32(e + 0x18) = P[2].v;
            w[0].v = P[0].v;
            w[1].v = P[1].v;
            w[2].v = P[2].v;
            PSMTXMultVec(HB_MTX(m, v), (void*)w, DP(void, e + 0x30));
            HB_F32(e + 0x20) = HB_F32(e + 0x30);
            HB_F32(e + 0x24) = HB_F32(e + 0x34);
            HB_F32(e + 0x28) = HB_F32(e + 0x38);
        } else {
            gf32 q[3];
            f32 a0;

            HB_U32(e) = 0x20000008;
            HB_U32(e + 0x4) = GADDR(&lbl_8022342C);
            HB_S32(e + 0xC) = v2;
            HB_F32(e + 0x10) = P[0].v;
            HB_F32(e + 0x14) = P[1].v;
            HB_F32(e + 0x18) = P[2].v;
            w[0].v = P[0].v;
            w[1].v = P[1].v;
            w[2].v = P[2].v;
            PSMTXMultVec(HB_MTX(m, v2), (void*)w, (void*)q);
            PSMTXMultVec(HB_MTX(m, v), (void*)w, (void*)w);
            a0 = q[0].v;
            HB_F32(e + 0x30) = PPC_FMADDS(t, w[0].v - a0, a0);
            a0 = q[1].v;
            HB_F32(e + 0x34) = PPC_FMADDS(t, w[1].v - a0, a0);
            a0 = q[2].v;
            HB_F32(e + 0x38) = PPC_FMADDS(t, w[2].v - a0, a0);
            HB_F32(e + 0x20) = HB_F32(e + 0x30);
            HB_F32(e + 0x24) = HB_F32(e + 0x34);
            HB_F32(e + 0x28) = HB_F32(e + 0x38);
            HB_F32(e + 0x3C) = t;
        }
        HB_F32(e + 0x2C) = P[3].v;
        HB_S32(e + 0x8) = bone;
        return (u32)bone;
    }
    return (u32)-1;
}
#undef HB_MTX
#undef HB_U32
#undef HB_S32
#undef HB_S16
#undef HB_F32

/* RKO (10/10/26 13:50) — T5.59 (vm5c): 0x8003F54C (0x1C B; desde 0x24/0x12, 0x26/0x8F y 0x26/0xAF, 0x5C/0x0F y 0x5C/0x2F),
 * desde el asm: 1 si chr+0x28C ≥ 0x1E00 con signo (srawi + subfc/adde: un negativo da 0), si no 0. Solo lee r3; los
 * llamadores le ponen r4 = 0 (seq12.c lo declara con ese segundo argumento: protoxtu BAJA). */
s32 fn_8003F54C(void* c) {
    return ((gs32*)((u8*)c + 0x28C))->v >= 0x1E00;
}

/* RKO (10/10/26 16:19) — T5.60 (dano): callees de damage_stuff en battle.c (fn_8003C6B8, fn_8003D6CC, fn_8003D700,
 * fn_8003D744, damage_multiplier, guard_break_check y fn_8003F4D4), desde el asm. Direcciones de consola en u32 (las de
 * los personajes que se leen de su memoria se siguen con DP como en el asm, sin comprobar NULL donde el asm no lo
 * comprueba) y aritmética de contadores en u32 (sin desbordes con signo de C). */
#define DS_U32(a) (DP(gu32, (u32)(a))->v)
#define DS_S32(a) (DP(gs32, (u32)(a))->v)
#define DS_S16(a) (DP(gs16, (u32)(a))->v)
#define DS_F32(a) (DP(gf32, (u32)(a))->v)
#define DS_ADD(a, b) ((s32)((u32)(a) + (u32)(b)))

extern const gf32 lbl_80278890;  /* 1.5f (SG4JDA: 1.25f; se lee de la RAM de consola) */
extern const gf32 lbl_80278894;  /* 1.2f */
void fn_8001E990(s32 x, s32 y);                                          /* camera.c (stub) */
void fn_8011376C(s32 k, void* a, void* b, void* v, s32 d, s32 e, s32 f); /* code_8010a6ac.c (stub) */
void fn_801132AC(void* a, void* b, void* v, s32 d, s32 e, s32 f);       /* code_8010a6ac.c (stub; lee r3-r6) */

/* anota v en el anillo de 32 palabras de c+0x8D0 (índice c+0x950, que se relee tras cada escritura como el asm) */
void fn_8003C6B8(void* cp, s32 v) {
    u32 c = GADDR(cp);

    DS_S32(c + 0x8D0u + (DS_U32(c + 0x950) << 2)) = v;
    DS_U32(c + 0x950) = DS_U32(c + 0x950) + 1;
    DS_U32(c + 0x950) = DS_U32(c + 0x950) & 0x1F;
}

/* vibración del golpe (damage_rumble_if_not_cpu con 0 y n) salvo con el bit 0x10 de c+0x0 */
void fn_8003D6CC(void* cp, s32 n) {
    if (!(DS_U32(GADDR(cp)) & 0x10)) damage_rumble_if_not_cpu((u8*)cp, 0, n);
}

/* lo mismo con n / 2 + 10 */
void fn_8003D700(void* cp, s32 n) {
    if (!(DS_U32(GADDR(cp)) & 0x10)) damage_rumble_if_not_cpu((u8*)cp, 0, n / 2 + 10);
}

/* Puntos del golpe: sin escena (+0x14 de GameCfg.sceneWork = 0), con 0x18 en +0x0 de a o de b, o en los modos 2/4 con
 * los dos s16 de GameCfg+0x152/+0x40E a 2, no hace nada. Los puntos por golpe salen del daño n (0x7D0 con 0x4800 en
 * a+0x138; si no 0x64/0xC8/0x12C/0x1F4 por tramos de 0x14/0x1E/0x28). El equipo es el de a+0x18 (o el del dueño,
 * +0x974 → +0x4 → +0x0, si a es acompañante) y el multiplicador, la suma de los s16 +0x164 y +0x166 (con 0x40000000 en
 * GameCfg+0x8: los de los tres miembros de GameCfg+0x14C + equipo·0x2BC, +0xBC…+0xC4, y el equipo, el del último que
 * exista). k = 0/1: GameCfg+0x17C + equipo·0x2BC += n · (s16 suma164 + s16 suma166); k = 2: += n + 100; otro: nada. Con
 * 9 999 990 o más (sin signo) se queda en 9 999 990 + la última cifra de antes. Devuelve 0. */
s32 fn_8003D744(void* ap, void* bp, s32 n, s32 k) {
    u32 G = GADDR(&lbl_802261D8);
    u32 a = GADDR(ap);
    u32 fa = DS_U32(a);
    u32 team, p, old, d10;
    s32 s4, s6, m;

    if (DS_S32(DS_U32(G + 0x221C) + 0x14) == 0) return 0;
    if ((fa & 0x18) || (DS_U32(GADDR(bp)) & 0x18)) return 0;
    m = DS_S32(G + 0x14);
    if ((m == 2 || m == 4) && DS_S16(G + 0x152) == 2 && DS_S16(G + 0x40E) == 2) return 0;
    if ((DS_U32(a + 0x138) & 0x4800) == 0x4800) n = 0x7D0;
    else if (n <= 0x13) n = 0x64;
    else if (n >= 0x14 && n <= 0x1D) n = 0xC8;
    else if (n >= 0x1E && n <= 0x27) n = 0x12C;
    else if (n >= 0x28) n = 0x1F4;
    if (DS_U32(G + 0x8) & 0x40000000) {
        u32 t, q;
        s32 i;

        if (fa & 0x01000000) {
            u32 nd = DS_U32(a + 0x974);

            if (nd == 0) return 0;
            t = DS_U32(DS_U32(DS_U32(nd + 4u)) + 0x18);
        } else {
            t = DS_U32(a + 0x18);
        }
        q = G + t * 0x2BCu + 0x14Cu;
        /* RKO (10/10/26 16:19) — T5.60: sin ningún miembro, el asm usa como equipo el r0 que le deja el llamador (el
         * último valor que escribió damage_multiplier, en damage_stuff): en C se fija el equipo 0 */
        team = 0;
        s4 = 0;
        s6 = 0;
        for (i = 0; i < 3; i++, q += 4) {
            u32 c = DS_U32(q + 0xBC);

            if (c != 0) {
                s4 = DS_ADD(s4, DS_S16(c + 0x164));
                s6 = DS_ADD(s6, DS_S16(c + 0x166));
                team = DS_U32(c + 0x18);
            }
        }
    } else {
        team = DS_U32(a + 0x18);
        s4 = DS_S16(a + 0x164);
        s6 = DS_S16(a + 0x166);
        if (fa & 0x01000000) {
            u32 nd = DS_U32(a + 0x974);

            if (nd != 0) {
                u32 o = DS_U32(DS_U32(nd + 4u));

                s4 = DS_S16(o + 0x164);
                s6 = DS_S16(o + 0x166);
                team = DS_U32(o + 0x18);
            }
        }
    }
    p = G + team * 0x2BCu + 0x17Cu;
    old = DS_U32(p);
    d10 = old % 10u;
    if (k == 0 || k == 1) {
        DS_U32(p) = DS_U32(p) + (u32)n * (u32)((s32)(s16)s4 + (s32)(s16)s6);
        if (DS_U32(p) >= 9999990u) DS_U32(p) = d10 + 9999990u;
    } else if (k == 2) {
        DS_U32(p) = (u32)n + DS_U32(p) + 100u;
        if (DS_U32(p) >= 9999990u) DS_U32(p) = d10 + 9999990u;
    }
    return 0;
}

/* daño x a la vida de c (+0x280 += x). Personaje 8 o 0x22 con el bit 2 de +0x854: x · 1.5 (SG4JDA: 1.25) o x · 1.2
 * (fmuls en simple + fctiwz). Acompañante (0x01000000 en +0x0) con el bit 2 de +0x150 y dueño (+0x974 → +0x4 → +0x0)
 * sin el bit 8 de su +0x854: resta x · 64 del chakra del dueño (+0x290) en vez de quitar vida. */
void damage_multiplier(void* cp, s32 x) {
    u32 c = GADDR(cp);
    s32 id = DS_S32(c + 0x1C);

    if (id == 8) {
        if (DS_U32(c + 0x854) & 2) x = PPC_FCTIWZ((f32)x * lbl_80278890.v);
    } else if (id == 0x22) {
        if (DS_U32(c + 0x854) & 2) x = PPC_FCTIWZ((f32)x * lbl_80278894.v);
    }
    if (SCON4()) {
        /* «S. Kakashi Takes 1.10x Damage» (gancho C2 en damage_multiplier+0x9C, scon4_c2_s_kakashi_takes_1_10x_damage_1):
         * el r0 que mira la cueva solo vale 3 en el camino del personaje 3; constante 1.1f (lbl_8027A7A0 de SG4JDA) */
        if (id == 3 && (DS_U32(c + 0x854) & 2)) x = PPC_FCTIWZ((f32)x * 1.1f);
    }
    if ((DS_U32(c) & 0x01000000) && (DS_U32(c + 0x150) & 2)) {
        u32 nd = DS_U32(DS_U32(c + 0x974) + 4u);

        if (nd != 0) {
            u32 o = DS_U32(nd);

            if (!(DS_U32(o + 0x854) & 8)) {
                DS_U32(o + 0x290) = DS_U32(o + 0x290) - ((u32)x << 6);
                return;
            }
        }
    }
    DS_S32(c + 0x280) = DS_ADD(DS_S32(c + 0x280), x);
}

/* Guardia de b: b+0x294 += g. Si b no es acompañante y queda ≤ 0, se rompe: a+0x888 = 10, la guardia vuelve a b+0x298,
 * b+0x28C = b+0x290 = 0, sonido 0x252, temblor (0x14, 4) y los efectos fn_8011376C / fn_801132AC; devuelve 0. Si no, 1. */
s32 guard_break_check(void* ap, void* bp, void* v, s32 d, s32 g) {
    u32 a = GADDR(ap);
    u32 b = GADDR(bp);
    s32 r = 1;
    s32 val = DS_ADD(DS_S32(b + 0x294), g);

    if (!(DS_U32(b) & 0x01000000) && val <= 0) {
        DS_S32(a + 0x888) = 10;
        r = 0;
        val = DS_S32(b + 0x298);
        DS_S32(b + 0x28C) = 0;
        DS_S32(b + 0x290) = 0;
        sound_queue_add(0x300, 0x252, 0x7F00, 0, 0);
        fn_8001E990(0x14, 4);
        fn_8011376C(0, ap, bp, v, d, DS_S32(a + 0x2B8), DS_S32(a + 0x2C0));
        fn_801132AC(ap, bp, v, d, DS_S32(a + 0x2B8), DS_S32(a + 0x2C0));
    }
    DS_S32(b + 0x294) = val;
    return r;
}

/* chakra de c (+0x290 += x), salvo con el bit 8 de +0x854; acompañante con el bit 0x200 de +0x150 y dueño: al dueño
 * (y nada si el dueño tiene el bit 8) */
void fn_8003F4D4(void* cp, s32 x) {
    u32 c = GADDR(cp);

    if (DS_U32(c + 0x854) & 8) return;
    if ((DS_U32(c) & 0x01000000) && (DS_U32(c + 0x150) & 0x200)) {
        u32 nd = DS_U32(DS_U32(c + 0x974) + 4u);

        if (nd != 0) {
            u32 o = DS_U32(nd);

            if (DS_U32(o + 0x854) & 8) return;
            DS_S32(o + 0x290) = DS_ADD(DS_S32(o + 0x290), x);
            return;
        }
    }
    DS_S32(c + 0x290) = DS_ADD(DS_S32(c + 0x290), x);
}

/* RKO (10/10/26 16:19) — T5.60 (dano): damage_stuff (0x8003A350, 0x22A8 B), desde el asm. Cálculo y aplicación del
 * daño y de la reacción de cada golpe confirmado de a sobre b (fn_80039A7C, code_800376b0.c): k = multiplicador de
 * fuerza (0x80 = ×1, de counter_hit_check), hit = lo que devuelve (2 si el golpe queda guardado) y v = punto del golpe.
 * Decide primero si b guarda (blk = 0x42000000 | 4: la defensa de b, sus flags +0x128/+0x12C/+0x140/+0x14C/+0x154/
 * +0x854, el lado de fn_80041FC0 y la guardia de guard_break_check); sin guardia: escalado por combo (s16 +0x164 de a o
 * de su dueño, tablas jumptable_80208738/80208708), daño, aturdimiento (+0x2E4), flags de reacción de b (+0x140/+0x144),
 * agarres (+0x964/+0x968), chakra, puntos y efectos; con guardia: retroceso (+0x2D8), chakra y efectos de bloqueo.
 * Al final, el ángulo de b (+0x1F0) y los flags. Cada campo se relee donde el asm lo relee; los callees de otras TU que
 * siguen en stub (gráficos, cámara) solo se llaman. */
s32 fn_80041FC0(u8* c, s32 a);                                            /* chr_phys.c */
void stats_update_longest_combo(s32 n, void* c);                          /* save_data.c */
u32 HSD_Rand(void);                                                       /* baselib/random.c */
f32 PSVECMag(const void* v);                                              /* mtx.c */
s32 MATH_atan2(f32 y, f32 x);                                             /* math.c */
void* memcpy(void* dst, const void* src, GSIZE n);
void unused_8(void* b, void* v, s32 ang, s32 x, s32 d);                   /* code_80033cd0.c (blr; stub) */
void fn_801130D0(void* c, void* v, s32 n, f32 a, f32 b);                  /* code_8010a6ac.c (stub) */
void tsunade_confusion_logic(void* a, void* b, s32 n, s32 t);             /* sin TU (stub) */
void show_chakra_point_atk_hit_gfx(void* a, void* b, void* v, s32 d);     /* sin TU (stub) */
void show_atk_hit_gfx(void* a, void* v, s32 d, s32 k);                    /* code_8010a6ac.c (stub) */
void show_character_specific_2_gfx(void* a, void* v, s32 d);              /* code_8010a6ac.c (stub) */
void show_character_specific_gfx(void* a, void* b, void* v);              /* code_8010a6ac.c (stub) */
void slow_slice_hit_gfx(void* a, void* v, s32 d);                         /* code_8010a6ac.c (stub) */
void fn_8011B47C(void* a, void* b, void* v, s32 d);                       /* sin TU (stub; lee r3-r5) */
void fn_8011B300(void* a, void* b, void* v, s32 d);                       /* sin TU (stub) */
extern const gf32 lbl_80278760;  /* 0.5f */
extern const gf32 lbl_80278764;  /* 0.2f */
extern const gf32 lbl_80278770;  /* 0.0f */
extern const gf32 lbl_80278784;  /* 0.45f */
extern const gf32 lbl_80278788;  /* 0.75f */
extern const gf32 lbl_80278798;  /* 1e-5f */
extern const gf32 lbl_802787AC;  /* 0.9f */
extern const gf32 lbl_802787BC;  /* 0.8125f */
extern const gf64 lbl_802787D8;  /* 0.5 */
extern const gf64 lbl_802787E0;  /* 1.5 */
extern const gf64 lbl_802787E8;  /* 1.2 */
extern const gf32 lbl_802787F0;  /* 0.8f */
extern const gf32 lbl_802787F4;  /* 0.7f */
extern const gf32 lbl_802787F8;  /* 0.6f */
extern const gf32 lbl_802787FC;  /* 0.4f */
extern const gf32 lbl_80278800;  /* 0.3f */
extern const gf32 lbl_80278804;  /* 0.35f */
extern const gf32 lbl_80278808;  /* 0.25f */
extern const gf32 lbl_8027880C;  /* 0.95f */
extern const gf32 lbl_80278810;  /* 0.85f */
extern const gf32 lbl_80278814;  /* 0.65f */
extern const gf32 lbl_80278818;  /* 0.55f */
extern const gf32 lbl_8027881C;  /* 2.5f */
extern const gf32 lbl_80278820;  /* 0.9375f */
extern const gf32 lbl_80278824;  /* 1.5f */
extern const gf32 lbl_80278828;  /* 1.11083984375f */
extern const gf32 lbl_8027882C;  /* 1.25f */
extern const gf32 lbl_80278830;  /* 0.828125f */
extern const gf32 lbl_80278834;  /* 1.42852783203125f */
extern const gf32 lbl_80278838;  /* 0.84375f */
extern const gf32 lbl_8027883C;  /* 0.205078125f */
extern const gf32 lbl_80278840;  /* -0.068359375f */
extern const gf32 lbl_80278844;  /* 1000.0f */

/* fctiwz((f32)x · k): la conversión del asm (lfd 0x4330… + fsubs) es exacta a simple y fmuls redondea una vez */
static s32 ds_mulk(s32 x, f32 k) { return PPC_FCTIWZ((f32)x * k); }

/* las dos escrituras de agarre al dueño (+0x974 → +0x4, con 0x40000 en a+0x150) y al acompañante (+0x974 → +0x8, con
 * 0x00800000 en a+0x0) que repiten los dos bloques de agarre (0x8003B640 y 0x8003C3FC) */
static void ds_grab_team(u32 a, u32 b) {
    if ((DS_U32(a) & 0x01000000) && (DS_U32(a + 0x150) & 0x40000)) {
        u32 n4 = DS_U32(DS_U32(a + 0x974) + 4u);

        if (n4 != 0) {
            DS_U32(DS_U32(n4) + 0x964) = b;
            DS_U32(b + 0x968) = DS_U32(n4);
        }
    }
    if (DS_U32(a) & 0x00800000) {
        u32 n8 = DS_U32(DS_U32(a + 0x974) + 8u);

        if (n8 != 0) DS_U32(DS_U32(n8) + 0x964) = b;
    }
}

u32 damage_stuff(void* ap, void* bp, s32 k, u32 hit, void* vp) {
    u32 a = GADDR(ap);
    u32 b = GADDR(bp);
    u32 v = GADDR(vp);
    u32 cnt = a + 0x164u;   /* r20: s16 de combo (+0x164) */
    u32 cnt2 = a + 0x166u;  /* r19 */
    u32 f140, f144;         /* r23, r22: flags de reacción de b */
    u32 f138, f13C, s14C;   /* r26, r25 y el a+0x14C de la entrada */
    u32 blk = 0;            /* r27 */
    u32 fa = 0;             /* r24: a+0x12C |= */
    u32 fb = 0;             /* r21: b+0x12C |= */
    u32 ret = hit;          /* r14 */
    u32 r15 = 0;
    u32 b128, b12c, m128, f, w;
    s32 ang, side, dmg, stun, ch, near, id, n, x;

    if (SCON4()) {
        /* «Counter Hit Plays Sound (53) [Nick]» (gancho C2 en damage_stuff+0x28, scon4_c2_counter_hit_plays_sound_53_1):
         * con un multiplicador distinto de 0x80 (contraataque), el sonido 0x253 */
        if (k != 0x80) sound_queue_add(0x300, 0x253, 0x7F00, 0, 0);
    }
    if ((DS_U32(a) & 0x01000000) && DS_U32(a + 0x974) != 0) {
        u32 o = DS_U32(DS_U32(DS_U32(a + 0x974) + 4u));

        cnt = o + 0x164u;
        cnt2 = o + 0x166u;
    }
    w = DS_U32(a + 0x154);
    f140 = DS_U32(b + 0x140);
    f144 = DS_U32(b + 0x144);
    f138 = DS_U32(a + 0x138);
    f13C = DS_U32(a + 0x13C);
    s14C = DS_U32(a + 0x14C);
    if (w & 0x40) {
        DS_U32(a + 0x138) = f138 & ~0x18u;
        f138 = (f138 & ~0x18u) | 0x20;
        DS_U32(a + 0x138) |= 0x20;
    }
    ang = fn_8004189C((u8*)ap, (u8*)bp, 1);
    side = fn_8004189C((u8*)bp, (u8*)ap, 1);
    side = fn_80041FC0((u8*)bp, side);
    dmg = (s32)((u32)DS_S32(a + 0x2BC) * (u32)k) / 128;
    stun = (s32)((u32)DS_S32(a + 0x2C8) * (u32)k) / 128;
    ch = (s32)((u32)DS_S32(a + 0x29C) * (u32)k) / 128;
    if (stun == dmg) stun = -1;
    fn_8003C6B8(bp, DS_S32(a + 0x8CC));
    if (f138 & 0x40) f140 |= 0x10000;
    else if (f138 & 0x100) f140 |= 0x40000;
    else f140 |= 0x20000; /* con 0x80 o sin él */

    /* ¿guarda b? (0x8003A498-0x8003A7DC) */
    b128 = DS_U32(b + 0x128);
    near = 0;
    if (!(DS_U32(b + 0x14C) & 0x10) && hit_iabs(side) > 0x3555) near = 1;
    m128 = b128 & 0x10C00000;
    if (m128 == 0 && (DS_U32(b + 0x154) & 0x08000000)) near = 1;
    if ((f138 & 0x4000) && !(b128 & 0x00400000)) {
        if (near != 0) goto decide;
        if (!(DS_U32(b + 0x12C) & 1)) goto decide;
        if (!(DS_U32(b + 0x154) & 0x8000) && !(DS_U32(b + 0x854) & 0x2000)) goto decide;
        if ((DS_U32(b + 0x140) & 2) && !(DS_U32(b + 0x14C) & 0x10)) goto decide;
    }
    if (near == 0 && (DS_U32(b + 0x12C) & 1) && (!(DS_U32(b + 0x140) & 2) || (DS_U32(b + 0x14C) & 0x10))) goto guard;
    if (((DS_U32(b + 0x12C) & 0x42000000) | m128) == 0) goto decide;
    w = DS_U32(b + 0x95C);
    if (w == 0 || w == a) goto decide;
guard:
    m128 = b128 & 0x90000000;
    if (m128 == 0x90000000 && (DS_U32(b + 0x138) & 0x800) && (DS_U32(a + 0x13C) & 0x10)) goto decide;
    b12c = DS_U32(b + 0x12C);
    if (b12c & 0x04000000) goto decide;
    if (f138 & 0x40) blk = 0x42000000;
    else if (f138 & 0x80) blk = 0x42000000;
    else if (f138 & 0x100) blk = 0x42000000;
    r15 = f138 & 0x20000;
    if (r15 != 0) blk |= 4;
    if (m128 == 0x90000000) goto decide;
    f = DS_U32(a + 0x138);
    if ((f & 2) && ((DS_U32(b + 0x854) & 0x2000) || (DS_U32(b + 0x154) & 0x8000))) goto decide;
    id = DS_S32(b + 0x1C);
    if (id == 0x11) goto decide;
    if ((id == 0xA || id == 0x12) && r15 == 0 && !(b12c & 0x80)) {
        if (id == 0xA && !(DS_U32(b + 0x148) & 2)) goto decide;
        if (id == 0x12) {
            switch (f & 0x38) {
            case 0x08: ch = PPC_FCTIWZ((f64)ch * lbl_802787D8.v); break;
            case 0x10: ch = PPC_FCTIWZ((f64)ch / lbl_802787E0.v); break;
            case 0x20: ch = PPC_FCTIWZ((f64)ch / lbl_802787E8.v); break;
            }
        }
    }
    if (guard_break_check(ap, bp, vp, dmg, (s32)((0u - (u32)ch) * 15u)) != 0) goto decide;
    /* guardia rota */
    blk &= 0xBDFFFFFBu;
    if (r15 != 0 && (f138 & 0x04210000)) {
        f140 |= 0x100000;
        dmg = 0;
        stun = -1;
    } else if (f138 & 0x10000000) {
        dmg /= 8;
        f140 |= 0x100000;
        stun /= 8;
        if (stun == dmg) stun = -1;
    } else {
        f140 |= 0x100000;
        dmg = 0;
        stun = -1;
    }
decide:
    if (blk != 0) goto blocked;

    /* sin guardia (0x8003A7E8-0x8003BAD8) */
    DS_S32(b + 0x88C) = DS_S32(a + 0x2C0);
    DS_S32(b + 0x890) = (s16)(DS_U32(a + 0x1B0) + DS_U32(a + 0x2B8));
    x = DS_S32(a + 0x888);
    if (x != -1) {
        DS_S32(a + 0x870) = x;
        DS_S32(b + 0x870) = DS_S32(a + 0x888);
    }
    if (!(DS_U32(b) & 0x01000000)) {
        if (DS_U32(b + 0x12C) & 0x20000000) {
            n = DS_S16(cnt);
            if (n < 0xFF) DS_S16(cnt) = (s16)(n + 1);
        } else {
            DS_S16(cnt) = 1;
        }
        stats_update_longest_combo(DS_S16(cnt) + DS_S16(cnt2), ap);
    }
    DS_S32(b + 0x894) = DS_S16(cnt);
    n = DS_S16(cnt);
    if (n > 1) {
        f32 kf;

        if (DS_U32(a + 0x14C) & 0x20000000) {
            switch (n) { /* jumptable_80208738 */
            case 2: kf = lbl_802787AC.v; break;
            case 3: kf = lbl_802787F0.v; break;
            case 4: kf = lbl_802787F4.v; break;
            case 5: kf = lbl_802787F8.v; break;
            case 6: kf = lbl_80278760.v; break;
            case 7: kf = lbl_80278784.v; break;
            case 8: kf = lbl_802787FC.v; break;
            case 9: kf = lbl_80278800.v; break;
            case 10: kf = lbl_80278804.v; break;
            case 11: kf = lbl_80278800.v; break;
            default: kf = lbl_80278808.v; break;
            }
        } else {
            switch (n) { /* jumptable_80208708 */
            case 2: kf = lbl_8027880C.v; break;
            case 3: kf = lbl_802787AC.v; break;
            case 4: kf = lbl_80278810.v; break;
            case 5: kf = lbl_802787F0.v; break;
            case 6: kf = lbl_80278788.v; break;
            case 7: kf = lbl_802787F4.v; break;
            case 8: kf = lbl_80278814.v; break;
            case 9: kf = lbl_802787F8.v; break;
            case 10: kf = lbl_80278818.v; break;
            case 11: kf = lbl_80278760.v; break;
            default: kf = lbl_80278760.v; break;
            }
        }
        dmg = ds_mulk(dmg, kf);
        if (dmg < 1) dmg = 1;
        DS_S32(a + 0x2CC) = DS_ADD(DS_S32(a + 0x2CC), dmg);
    } else {
        DS_S32(a + 0x2CC) = DS_S32(a + 0x2BC);
    }
    blk = 0x24000000;
    f = DS_U32(a + 0x138);
    if (f & 0x20000) {
        switch (f & 0x38) {
        case 0x08:
            if (!(DS_U32(a + 0x134) & 0x20)) fn_8001E990(DS_S32(a + 0x858), -1);
            DS_F32(b + 0x1F4) = lbl_8027881C.v;
            DS_F32(b + 0x1F8) = lbl_80278820.v;
            break;
        case 0x10:
            if (!(DS_U32(a + 0x134) & 0x20)) fn_8001E990(PPC_FCTIWZ(lbl_80278824.v * (f32)DS_S32(a + 0x858)), -1);
            DS_F32(b + 0x1F4) = lbl_8027881C.v;
            DS_F32(b + 0x1F8) = lbl_80278820.v;
            break;
        case 0x20:
            if (!(DS_U32(a + 0x134) & 0x20)) fn_8001E990((s32)(DS_U32(a + 0x858) << 1), -1);
            DS_F32(b + 0x1F4) = lbl_8027881C.v;
            DS_F32(b + 0x1F8) = lbl_80278820.v;
            break;
        }
    } else {
        switch (f & 0x38) {
        case 0x08:
            if (!(DS_U32(a + 0x134) & 0x20)) fn_8001E990(DS_S32(a + 0x858) / 2, -1);
            DS_F32(b + 0x1F4) = lbl_80278828.v;
            DS_F32(b + 0x1F8) = lbl_802787BC.v;
            break;
        case 0x10:
            if (!(DS_U32(a + 0x134) & 0x20)) fn_8001E990(PPC_FCTIWZ((f32)DS_S32(a + 0x858) / lbl_80278760.v), -1);
            DS_F32(b + 0x1F4) = lbl_80278828.v;
            DS_F32(b + 0x1F8) = lbl_802787BC.v;
            break;
        case 0x20:
            if (!(DS_U32(a + 0x134) & 0x20)) fn_8001E990(DS_S32(a + 0x858), -1);
            DS_F32(b + 0x1F4) = lbl_80278828.v;
            DS_F32(b + 0x1F8) = lbl_802787BC.v;
            break;
        }
    }
    if (dmg < 1) dmg = 1;
    damage_multiplier(bp, dmg);
    fn_8003D744(ap, bp, dmg, 0);
    if (stun == -1) {
        f = DS_U32(a + 0x138);
        if (f & 0x20000) {
            switch (f & 0x38) {
            case 0x08: DS_S32(b + 0x2E4) = 0x13; break;
            case 0x10: DS_S32(b + 0x2E4) = 0x17; break;
            case 0x20: DS_S32(b + 0x2E4) = 0x1C; break;
            }
        } else {
            switch (f & 0x38) {
            case 0x08: DS_S32(b + 0x2E4) = 0x10; break;
            case 0x10: DS_S32(b + 0x2E4) = 0x13; break;
            case 0x20: DS_S32(b + 0x2E4) = 0x17; break;
            }
        }
    } else {
        DS_S32(b + 0x2E4) = stun;
        if (DS_S32(b + 0x2E4) < 0x10) DS_S32(b + 0x2E4) = 0x10;
    }
    switch (DS_U32(a + 0x138) & 0x38) {
    case 0x10: f140 |= 0x20; break;
    case 0x20: f140 |= 0x40; break;
    default: f140 |= 0x10; break;
    }
    if (f13C & 8) f144 |= 8;

    /* reacción de b (0x8003B084-0x8003B5C8) */
    w = DS_U32(b + 0x128);
    if (!(w & 0x800) && (w & 0x08030000)) {
        f140 |= 0x200080;
    } else if ((w & 0x800) || (DS_U32(b + 0x12C) & 0x40000)) {
        if (f140 & 0x100000) {
            if ((f138 & 0x04000000) || (f138 & 0x10000) || (f138 & 0x200000)) f140 |= 0x80;
        } else if (f13C & 0x200) {
            if (!(DS_U32(b + 0x854) & 0x20)) {
                f140 |= 0x80000;
                f144 |= 0x80;
                f140 |= 0x80;
            }
        } else if (f138 & 0x80000) {
            f140 |= (w & 0x80) ? 0x80880 : 0x80180;
        } else if (f138 & 0x04000000) {
            f140 |= 0x84080;
        } else if (f138 & 0x10000) {
            f140 |= 0x08080080;
        } else if (f138 & 0x01000000) {
            f140 |= 0x82080;
        } else if (f138 & 0x200000) {
            f140 |= 0x80480;
        } else if (f138 & 0x100000) {
            f140 |= 0x80880;
        } else if (f138 & 0x400000) {
            f140 |= 0x80880;
        } else if (f13C & 0x2000) {
            if (!(DS_U32(b + 0x854) & 0x20)) f140 |= 0x80880;
        } else if (f13C & 1) {
            if (!(DS_U32(b + 0x854) & 0x20)) {
                f140 |= 0x80000;
                f144 |= 1;
                f140 |= 0x80;
            }
        } else if (f13C & 0x40) {
            if (!(DS_U32(b + 0x854) & 0x20)) f140 |= 0x80880;
        } else if (f13C & 2) {
            if (!(DS_U32(b + 0x854) & 0x20)) {
                f140 |= 0x80000;
                f144 |= 2;
                f140 |= 0x80;
            }
        } else if (f13C & 4) {
            if (!(DS_U32(b + 0x854) & 0x20)) {
                f140 |= 0x80000;
                f144 |= 4;
                f140 |= 0x80;
            }
        } else if (f13C & 0x100) {
            if (!(DS_U32(b + 0x854) & 0x20)) {
                f140 |= 0x80000;
                f144 |= 0x40;
                f140 |= 0x80;
            }
        } else if (f13C & 0x800) {
            if (!(DS_U32(b + 0x854) & 0x20)) f140 |= 0x80880;
        } else {
            f140 |= 0x80880;
        }
    } else if ((w & 0x100) || (f140 & 0x80000000)) {
        DS_F32(b + 0x1DC) = lbl_80278770.v;
        DS_F32(b + 0x1E0) = lbl_80278770.v;
        if (f13C & 0x200) {
            f140 |= 0x80000;
            f144 |= 0x80;
            f140 |= 0x80;
        } else if (f138 & 0x80000) {
            f140 |= 0x80180;
        } else if (f138 & 0x04000000) {
            f140 |= 0x84080;
        } else if (f138 & 0x10000) {
            f140 |= 0x08080080;
        } else if (f138 & 0x01000000) {
            f140 |= 0x82080;
        } else if (f138 & 0x200000) {
            f140 |= 0x80480;
        } else if (f138 & 0x100000) {
            f140 |= 0x80880;
        } else if (f138 & 0x400000) {
            f140 |= 0x80880;
        } else if (f13C & 0x2000) {
            f140 |= 0x80080;
        } else if (f13C & (1 | 0x40 | 2 | 4 | 0x100 | 0x800)) {
            f140 |= 0x80880;
        }
    } else {
        DS_F32(b + 0x1DC) = lbl_80278770.v;
        DS_F32(b + 0x1E0) = lbl_80278770.v;
        if (f13C & 0x200) {
            if (!(DS_U32(b + 0x854) & 0x20)) {
                f140 |= 0x80;
                f144 |= 0x80;
            }
        } else if (f138 & 0x80000) {
            f140 |= 0x180;
        } else if (f138 & 0x04000000) {
            f140 |= 0x84080;
        } else if (f138 & 0x10000) {
            f140 |= 0x08080080;
        } else if (f138 & 0x01000000) {
            f140 |= 0x82080;
        } else if (f138 & 0x200000) {
            f140 |= 0x80480;
        } else if (f138 & 0x100000) {
            f140 |= 0x280;
        } else if (f138 & 0x800000) {
            f140 |= 0x1080;
        } else if (f138 & 0x400000) {
            f140 |= (f140 & 0x80000) ? 0x80180 : 0x80880;
        } else if (f13C & 0x2000) {
            f140 |= 0x80;
            f144 |= 0x200;
        } else if (f13C & 1) {
            if (!(DS_U32(b + 0x854) & 0x20)) {
                f140 |= 0x80;
                f144 |= 1;
            }
        } else if (f13C & 0x40) {
            if (!(DS_U32(b + 0x854) & 0x20)) {
                f140 |= 0x80;
                f144 |= 0x20;
            }
        } else if (f13C & 2) {
            if (!(DS_U32(b + 0x854) & 0x20)) {
                f140 |= 0x80;
                f144 |= 2;
            }
        } else if (f13C & 4) {
            if (!(DS_U32(b + 0x854) & 0x20)) {
                f140 |= 0x80;
                f144 |= 4;
            }
        } else if (f13C & 0x100) {
            if (!(DS_U32(b + 0x854) & 0x20)) {
                f140 |= 0x80;
                f144 |= 0x100;
            }
        } else if (f13C & 0x800) {
            if (!(DS_U32(b + 0x854) & 0x20) && DS_S32(b + 0x1C) != 0xF) {
                f140 |= 0x80;
                f144 |= 0x100;
            }
        } else if (f138 & 0x1000) {
            /* inalcanzable, también en el asm (0x8003B5AC relee b+0x128, que aquí no tiene 0x30000: con él se habría
             * ido por el primer caso, 0x200080); se deja igual */
            if ((DS_U32(b + 0x128) & 0x30000) && !(DS_U32(b + 0x12C) & 0x80)) f140 |= 0x200080;
        }
    }
    if (f140 & 0x100000) f140 &= 0xF7FF9BFFu;

    /* agarre (0x8003B5E0-0x8003B720) */
    f = DS_U32(a + 0x138);
    if ((f & 0x800) || (f & 0x802) == 0x802) {
        DS_S32(a + 0x15C) = -1;
        if (DS_U32(b + 0x854) & 0x20) {
            fa |= 0x20;
        } else {
            DS_U32(a + 0x148) |= 0x08000000;
            DS_U32(b + 0x148) |= 0x08000200;
            DS_U32(b + 0x130) |= 0x40000004;
            DS_U32(a + 0x964) = b;
            DS_U32(b + 0x968) = a;
            ds_grab_team(a, b);
            if (DS_U32(a + 0x14C) & 0x60000) {
                u32 e;

                for (e = DS_U32(DS_U32(a + 0x970) + 0xC); e != 0; e = DS_U32(e + 0xC)) {
                    u32 c = DS_U32(e);
                    u32 cf;

                    if (c == a) continue;
                    cf = DS_U32(c);
                    if ((cf & 0x01000000) || (cf & 0x10)) continue;
                    DS_U32(c + 0x148) |= 0x08000000;
                    DS_U32(DS_U32(e) + 0x964) = b;
                    c = DS_U32(e);
                    if (DS_U32(c) & 0x00800000) {
                        u32 n8 = DS_U32(DS_U32(c + 0x974) + 8u);

                        if (n8 != 0) DS_U32(DS_U32(n8) + 0x964) = b;
                    }
                }
            }
        }
    }
    if (DS_U32(a + 0x138) & 0x802) f140 |= 0x01000000;
    if (f140 & 0x100000) f140 &= 0xF7FF9BFFu;
    DS_S32(b + 0x1F0) = (s16)(DS_U32(a + 0x1B0) + (u32)ang);
    if ((f140 & 0x80080) == 0x80080) {
        if (DS_S32(a + 0x2C0) == 0) DS_S32(a + 0x2C0) = 0x4000;
        else DS_S32(b + 0x1F0) = (s16)(DS_U32(a + 0x1B0) + DS_U32(a + 0x2B8));
    }

    /* chakra y guardia (0x8003B7A4-0x8003B8D0) */
    f = DS_U32(a + 0x138);
    if (!(f & 2) && !(f & 0x2000)) {
        fn_8003F4D4(ap, PPC_FCTIWZ(lbl_80278824.v * (f32)(s32)((u32)DS_S32(a + 0x2BC) * 0x3Cu)));
        guard_meter_add((u8*)ap, (s32)((u32)DS_S32(a + 0x2BC) * 3u));
    }
    if (DS_U32(a + 0x14C) & 2) {
        fn_8003F4D4(bp, (s32)(0u - (u32)DS_S32(a + 0x2BC) * 0xC8u));
    } else if (!(DS_U32(b) & 0x01000000) || !(DS_U32(b + 0x150) & 2)) {
        f32 t = lbl_802787F0.v * (f32)(s32)((u32)DS_S32(a + 0x2BC) * 0x3Cu);

        fn_8003F4D4(bp, PPC_FCTIWZ(lbl_80278824.v * t));
    }
    if (DS_U32(a + 0x154) & 0x20) damage_multiplier(ap, PPC_FCTIWZ(-(lbl_80278764.v * (f32)dmg)));
    if (!(DS_U32(a + 0x134) & 0x20)) {
        if (DS_S32(a + 0x888) != -1) {
            fn_8003D700(ap, dmg);
        } else {
            f = DS_U32(a + 0x138);
            if ((f & 0x20000) && !(f & 0x00480000)) fn_8003D700(ap, dmg);
        }
    }

    /* efectos del golpe (0x8003B91C-0x8003BA74) */
    if (!(DS_U32(a + 0x130) & 0x40)) {
        if (f140 & 0x100000) {
            unused_8(bp, vp, DS_S32(b + 0x1F0), DS_S32(a + 0x2C0), dmg);
            fn_801130D0(ap, vp, 0x14, lbl_80278770.v, lbl_80278770.v);
            if ((DS_U32(a + 0x14C) & 0x20) && DS_S32(a + 0x1C) == 0x1D) tsunade_confusion_logic(ap, bp, 6, 0x258);
        } else if (DS_U32(a + 0x14C) & 0x20) {
            id = DS_S32(a + 0x1C);
            if (id == 0xB || id == 0x28) show_chakra_point_atk_hit_gfx(ap, bp, vp, dmg);
            else if (id == 0x1D) tsunade_confusion_logic(ap, bp, 6, 0x258);
            else show_atk_hit_gfx(ap, vp, dmg, 1);
        } else if (f13C & 0x400) {
            show_character_specific_2_gfx(ap, vp, dmg);
        } else if (f13C & 0x1000) {
            show_character_specific_gfx(ap, bp, vp);
        } else if (f138 & 0x10000000) {
            slow_slice_hit_gfx(ap, vp, dmg);
        } else {
            show_atk_hit_gfx(ap, vp, dmg, 1);
        }
    }
    DS_U32(a + 0x960) = b;
    fa |= 8;
    DS_S32(b + 0x830) = DS_S32(a + 0x834);
    if (DS_U32(a + 0x14C) & 1) memcpy(DP(void, b + 0x988u), DP(void, a + 0x9A4u), 0x1C);
    if ((DS_U32(a + 0x14C) & 0x800) && DS_S32(b + 0x1C) != 0xF) {
        u32 r = HSD_Rand();

        DS_S32(b + 0x2A0) = (s32)(((r & 0xFFFFu) << 1) >> 16);
        DS_S32(b + 0x2A4) = 0x12C;
    }
    goto tail;

blocked:
    /* golpe guardado (0x8003BADC-0x8003C454) */
    if (DS_U32(a + 0x138) & 0x800) DS_S32(a + 0x15C) = -1;
    DS_S16(cnt) = 1;
    DS_S16(cnt2) = 0;
    DS_S32(b + 0x894) = DS_S16(cnt);
    if (DS_U32(a + 0x138) & 0x10000000) {
        if (DS_S32(b + 0x1C) == 0x11) {
            x = dmg / 4;
            if (x < 1) x = 1;
        } else {
            x = dmg / 8;
            if (x < 1) x = 1;
        }
        damage_multiplier(bp, x);
    } else {
        id = DS_S32(a + 0x1C);
        if (id == 0xD || id == 4) {
            x = dmg / 16;
            if (x < 1) x = 1;
            damage_multiplier(bp, x);
        }
        if (DS_S32(b + 0x1C) == 0x11) {
            x = dmg / 8;
            if (x < 1) x = 1;
            damage_multiplier(bp, x);
        }
    }
    DS_S32(b + 0x88C) = DS_S32(a + 0x2C0);
    DS_S32(b + 0x890) = (s16)(DS_U32(a + 0x1B0) + DS_U32(a + 0x2B8));
    DS_S32(b + 0x1F0) = (s16)(DS_U32(a + 0x1B0) + (u32)ang);
    if (DS_S32(a + 0x2C0) == 0) DS_S32(a + 0x2C0) = 0x4000;
    r15 = blk & 4;
    if (r15 != 0) {
        switch (DS_U32(a + 0x138) & 0x38) {
        case 0x08:
        case 0x10:
        case 0x20:
            DS_F32(b + 0x1F4) = lbl_8027881C.v;
            DS_F32(b + 0x1F8) = lbl_80278820.v;
            break;
        }
    } else {
        switch (DS_U32(a + 0x138) & 0x38) {
        case 0x08:
            DS_F32(b + 0x1F4) = lbl_80278828.v;
            DS_F32(b + 0x1F8) = lbl_802787BC.v;
            break;
        case 0x10:
            DS_F32(b + 0x1F4) = lbl_8027882C.v;
            DS_F32(b + 0x1F8) = lbl_80278830.v;
            break;
        case 0x20:
            DS_F32(b + 0x1F4) = lbl_80278834.v;
            DS_F32(b + 0x1F8) = lbl_80278838.v;
            break;
        }
    }
    /* retroceso (+0x2D8); las dos ramas del asm según (b+0x128 & 0x800 || b+0x12C & 0x40000) escriben lo mismo */
    if (r15 != 0) {
        if (stun == -1) {
            switch (DS_U32(a + 0x138) & 0x38) {
            case 0x08: DS_S32(b + 0x2D8) = 0x12; break;
            case 0x10: DS_S32(b + 0x2D8) = 0x16; break;
            case 0x20: DS_S32(b + 0x2D8) = 0x1B; break;
            }
        } else {
            DS_S32(b + 0x2D8) = stun;
        }
        if (!(DS_U32(b + 0x134) & 0x40) && !(DS_U32(a + 0x138) & 0x10000000)) fn_8003D6CC(bp, DS_S32(b + 0x2D8) / 2 + 5);
        x = DS_S32(b + 0x2D8);
        if (x < 0x10) DS_S32(b + 0x2D8) = 0x10;
        else if (x > 0x78) DS_S32(b + 0x2D8) = 0x78;
        DS_S32(b + 0x2D8) = DS_ADD(DS_S32(b + 0x2D8), -0x10);
    } else {
        if (stun == -1) {
            switch (DS_U32(a + 0x138) & 0x38) {
            case 0x08: DS_S32(b + 0x2D8) = 0xF; break;
            case 0x10: DS_S32(b + 0x2D8) = 0x13; break;
            case 0x20: DS_S32(b + 0x2D8) = 0x18; break;
            }
        } else {
            DS_S32(b + 0x2D8) = stun;
        }
        if (!(DS_U32(b + 0x134) & 0x40) && !(DS_U32(a + 0x138) & 0x10000000)) fn_8003D6CC(bp, DS_S32(b + 0x2D8) / 2 + 5);
        x = DS_S32(b + 0x2D8);
        if (x < 6) DS_S32(b + 0x2D8) = 6;
        else if (x > 0x18) DS_S32(b + 0x2D8) = 0x18;
        DS_S32(b + 0x2D8) = DS_ADD(DS_S32(b + 0x2D8), -2);
    }
    f = DS_U32(a + 0x138);
    if (!(f & 2) && !(f & 0x2000)) {
        fn_8003F4D4(ap, (s32)((u32)((s32)((u32)DS_S32(a + 0x2BC) * 0x3Cu) / 4) << 1));
        guard_meter_add((u8*)ap, (s32)((u32)DS_S32(a + 0x2BC) * 3u) / 2);
    }
    if (!(DS_U32(b) & 0x01000000) || !(DS_U32(b + 0x150) & 2)) {
        x = (s32)((u32)DS_S32(a + 0x2BC) * 0x3Cu) / 3;
        fn_8003F4D4(bp, PPC_FCTIWZ(lbl_80278824.v * (f32)x));
    }
    w = DS_U32(b + 0x128);
    if (!(w & 0x80000000) && (w & 0x800)) {
        DS_F32(b + 0x1DC) = lbl_8027883C.v;
        DS_F32(b + 0x1E0) = lbl_80278840.v;
        DS_F32(b + 0x1DC) = (lbl_80278844.v * DS_F32(b + 0x1DC)) / (f32)DS_S32(b + 0x858);
    }
    ret = 2;
    f = DS_U32(a + 0x138);
    w = f & 0x38; /* r4 */
    switch (w) {
    case 0x08: f140 |= 0x10; break;
    case 0x10: f140 |= 0x20; break;
    case 0x20: f140 |= 0x40; break;
    }
    if (f & 2) f144 |= 0x10;
    if (!((DS_U32(b + 0x854) & 0x10) && !(DS_U32(b + 0x12C) & 0x80) && !(f138 & 0x20000) &&
          !(DS_U32(b + 0x128) & 0x80000000) && !(DS_U32(b + 0x148) & 2))) {
        if (!(DS_U32(b + 0x134) & 0x40)) {
            /* el asm repite el mismo switch según blk & 4 */
            switch (w) {
            case 0x08: fn_8001E990(DS_S32(a + 0x858) / 3, -1); break;
            case 0x10: fn_8001E990(DS_S32(a + 0x858) / 2, -1); break;
            case 0x20: fn_8001E990(DS_S32(a + 0x858), -1); break;
            }
            if (f138 & 0x20000) fn_8001E990((s32)((u32)dmg * 3u) / 2, 4);
        }
        if (DS_S32(a + 0x888) != -1) fn_8003D700(ap, dmg);
        f = DS_U32(a + 0x138);
        if ((f & 0x20000) && !(f & 0x00480000)) fn_8003D700(ap, dmg);
        if (!(DS_U32(a + 0x130) & 0x40) && !(DS_U32(b + 0x134) & 0x10)) {
            if ((DS_U32(b + 0x854) & 0x40) && !(DS_U32(b + 0x12C) & 0x80) && !(f138 & 0x20000)) {
                fn_8011376C(0, ap, bp, vp, dmg, DS_S32(a + 0x2B8), DS_S32(a + 0x2C0));
                fn_8011B47C(ap, bp, vp, dmg);
                fn_8011B300(ap, bp, vp, dmg);
            } else if (DS_U32(a + 0x14C) & 0x20) {
                fn_8011376C(0, ap, bp, vp, dmg, DS_S32(a + 0x2B8), DS_S32(a + 0x2C0));
            } else if (!(f140 & 0x80000)) {
                fn_8011376C(0, ap, bp, vp, dmg, DS_S32(a + 0x2B8), DS_S32(a + 0x2C0));
            }
        }
    }
    w = DS_U32(b + 0x128); /* r4 */
    fa |= 0x20;
    fb |= 0x20;
    if (!(w & 0x80000000) && (f138 & 0x20000)) {
        if (f138 & 0x00480000) {
            f140 |= 0x80800;
        } else if ((w & 0x800) || (DS_U32(b + 0x12C) & 0x40000)) {
            if (f138 & 0x04000000) f140 |= 0x84000;
            else if (f138 & 0x10000) f140 |= 0x08080000;
        }
    }
    if (f140 & 0x100000) f140 &= 0xF7FF9BFFu;
    if (w & 0x00400000) {
        DS_F32(b + 0x1F4) = lbl_80278770.v;
        DS_F32(b + 0x1F8) = lbl_80278770.v;
        if (DS_U32(a + 0x138) & 2) DS_U32(b + 0x954) = a;
    }
    if ((DS_U32(b + 0x128) & 0x90000000) == 0x90000000 && (DS_U32(b + 0x138) & 0x800)) {
        DS_U32(b + 0x964) = a;
        DS_U32(a + 0x968) = b;
        DS_U32(a + 0x148) |= 0x08000200;
        DS_U32(b + 0x148) |= 0x08000000;
        DS_U32(a + 0x130) |= 0x40000004;
        ds_grab_team(a, b);
    }

tail:
    /* ángulo de b (0x8003C458-0x8003C568) */
    if (DS_U32(a + 0x14C) & 0x40) {
        gf32 d[3];
        f32 m, inv;

        d[0].v = DS_F32(a + 0x19C) - DS_F32(v + 0x0);
        d[1].v = DS_F32(a + 0x1A0) - DS_F32(v + 0x4);
        d[2].v = DS_F32(a + 0x1A4) - DS_F32(v + 0x8);
        m = PSVECMag((void*)d); /* gf32[3]: lo lee en big-endian */
        if (lbl_80278770.v == m) {
            d[0].v = d[0].v + lbl_80278798.v;
            m = PSVECMag((void*)d); /* gf32[3]: lo lee en big-endian */
        }
        inv = lbl_8027873C.v / m;
        d[0].v = PPC_FMULS(d[0].v, inv);
        d[1].v = PPC_FMULS(d[1].v, inv);
        d[2].v = PPC_FMULS(d[2].v, inv);
        DS_S32(b + 0x1F0) = (s16)MATH_atan2(d[0].v, -d[2].v);
    } else if (hit_iabs(ang) > 0x4000) {
        DS_S32(b + 0x1F0) = (s32)(0u - (u32)DS_S32(b + 0x1F0));
        DS_S32(b + 0x1F0) = (s16)DS_S32(b + 0x1F0);
    }
    if ((f138 & 0x20000000) && (blk & 0x04000000)) f140 |= 0x8000;
    DS_U32(b + 0x140) = f140;
    DS_U32(b + 0x144) = f144;
    DS_U32(b + 0x12C) = (DS_U32(b + 0x12C) & ~0x06000000u) | blk;
    DS_U32(a + 0x12C) |= fa;
    DS_U32(b + 0x12C) |= fb;
    DS_U32(b + 0x95C) = a;
    DS_U32(a + 0x14C) |= s14C;
    CU32(DP(u8, lbl_802261D8.sceneWork), 0x38) = a;
    DS_U32(b + 0x87C) &= ~0xCu;
    return ret;
}
#undef DS_U32
#undef DS_S32
#undef DS_S16
#undef DS_F32
#undef DS_ADD

/* RKO (12/10/26 14:28) — T5.61: retroceso y caída del golpe (0x8003DC28-0x8003E10C), desde el asm. Las llaman
 * get_special_chr_action y fn_80019A5C (code_800180e8.c) cuando damage_stuff ya ha aplicado el daño, y esas leen lo
 * que dejan en el personaje c: +0x1DC/+0x1E8 = velocidad horizontal/vertical del retroceso, +0x1E0 = gravedad,
 * +0x1F4 = 0, +0x1F8 = rozamiento (0.9375). El ángulo de salida sale de |c+0x88C| (16 bits; 0x10000 por vuelta),
 * a veces escalado y reducido por el peso c+0x894 (· (0x41 - peso) / 64) y vuelto a guardar en +0x88C; la tabla de
 * senos lbl_8027703C (0x4000 por vuelta, coseno = +0x1000) se indexa con (ángulo + 2) >> 2. Las velocidades son
 * k · -cos / k · -sin (fmul en doble con k doble, y frsp) y, en dos de ellas, se escalan por 4800 / (c+0x858 + 4000)
 * (fmuls y fdivs en simple; el entero va a float por el truco 0x43300000, exacto en doble, y fsubs lo redondea:
 * (f32)(s32)). Las sumas y divisiones de enteros, en 32 bits como el asm (mullw, srawi + addze). */
extern gu32 lbl_8027703C;          /* tabla de senos (f32; 0x4000 por vuelta, coseno = +0x1000 entradas) */
extern const gf32 lbl_80278770;    /* 0.0f */
extern const gf32 lbl_80278820;    /* 0.9375f */
extern const gf32 lbl_80278848;    /* -0.048828125f */
extern const gf64 lbl_80278850;    /* 1.015625 */
extern const gf64 lbl_80278858;    /* 0.390625 */
extern const gf32 lbl_80278860;    /* 4800.0f */
extern const gf64 lbl_80278868;    /* 3.125 */
extern const gf64 lbl_80278870;    /* 0.625 */
extern const gf32 lbl_80278878;    /* -0.0732421875f */
extern const gf64 lbl_80278880;    /* 1.5234375 */
extern const gf32 lbl_80278888;    /* 1.2f (en symbols.txt mide 8: el float y relleno) */

#define BR_U32(c, o) (((gu32*)((u8*)(c) + (o)))->v)
#define BR_S32(c, o) (((gs32*)((u8*)(c) + (o)))->v)
#define BR_F32(c, o) (((gf32*)((u8*)(c) + (o)))->v)
/* seno y coseno del índice h ya desplazado (rlwinm 2,16,29: desplazamiento de bytes en 64 KB) */
#define BR_SIN(h) (DP(gf32, lbl_8027703C.v + (((u32)(h) << 2) & 0xFFFCu))->v)
#define BR_COS(h) (DP(gf32, lbl_8027703C.v + ((((u32)(h) + 0x1000u) << 2) & 0xFFFCu))->v)

/* |x| en 16 bits (srawi + xor + subf + clrlwi; |0x80000000| da 0x80000000 → 0) */
static u32 br_abs16(u32 x) {
    u32 s = (u32)((s32)x >> 31);

    return ((x ^ s) - s) & 0xFFFFu;
}

/* ángulo a por el peso: a · (0x41 - c+0x894) / 64 (mullw de 32 bits y división con signo hacia 0) */
static s32 br_weight(u8* c, s32 a) {
    return (s32)((u32)a * (0x41u - BR_U32(c, 0x894))) / 64;
}

/* índice de la tabla: (k + 2) >> 2 con signo (addi + srawi, sin addze) */
static s32 br_index(s32 k) {
    return (s32)((u32)k + 2u) >> 2;
}

/* v · 4800 / (c+0x858 + 4000) en +0x1DC y luego en +0x1E8 (c+0x858 se relee) */
static void br_resist(u8* c) {
    BR_F32(c, 0x1DC) = PPC_FDIVS(PPC_FMULS(lbl_80278860.v, BR_F32(c, 0x1DC)), (f32)(s32)(BR_U32(c, 0x858) + 4000u));
    BR_F32(c, 0x1E8) = PPC_FDIVS(PPC_FMULS(lbl_80278860.v, BR_F32(c, 0x1E8)), (f32)(s32)(BR_U32(c, 0x858) + 4000u));
}

/* 0x8003DC28: retroceso por el suelo. Ángulo (|+0x88C| · 6 / 8 + 0x2000) por el peso, sin guardarlo; vx = 1.015625 ·
 * -cos, vy = 0.390625 · -sin, gravedad -0.048828125 y resistencia */
void fn_8003DC28(void* cp) {
    u8* c = (u8*)cp;
    s32 a = (s32)(br_abs16(BR_U32(c, 0x88C)) * 6u) / 8 + 0x2000;
    s32 h = br_index(br_weight(c, a));

    BR_F32(c, 0x1F8) = lbl_80278820.v;
    BR_F32(c, 0x1F4) = lbl_80278770.v;
    BR_F32(c, 0x1E0) = lbl_80278848.v;
    BR_F32(c, 0x1DC) = PPC_FRSP(lbl_80278850.v * (f64)-BR_COS(h));
    BR_F32(c, 0x1E8) = PPC_FRSP(lbl_80278858.v * (f64)-BR_SIN(h));
    br_resist(c);
}

/* 0x8003DD34 y 0x8003DDB0 (el asm de las dos es idéntico): +0x88C = |+0x88C| en 16 bits, sin peso ni resistencia;
 * vx = 3.125 · -cos, vy = 3.125 · -sin, gravedad -0.048828125 */
static void br_launch(u8* c) {
    u32 v = br_abs16(BR_U32(c, 0x88C));
    s32 h;

    BR_U32(c, 0x88C) = v;
    h = br_index((s32)v);
    BR_F32(c, 0x1F8) = lbl_80278820.v;
    BR_F32(c, 0x1F4) = lbl_80278770.v;
    BR_F32(c, 0x1E0) = lbl_80278848.v;
    BR_F32(c, 0x1DC) = PPC_FRSP(lbl_80278868.v * (f64)-BR_COS(h));
    BR_F32(c, 0x1E8) = PPC_FRSP(lbl_80278868.v * (f64)-BR_SIN(h));
}

void fn_8003DD34(void* c) {
    br_launch((u8*)c);
}

void fn_8003DDB0(void* c) {
    br_launch((u8*)c);
}

/* 0x8003DE2C: +0x88C = (|+0x88C| / 2 + 0x4000) por el peso; vx = 0.625 · -cos, vy = 0, gravedad -0.048828125 */
void fn_8003DE2C(void* cp) {
    u8* c = (u8*)cp;
    s32 k = br_weight(c, (s32)br_abs16(BR_U32(c, 0x88C)) / 2 + 0x4000);
    s32 h;

    BR_S32(c, 0x88C) = k;
    h = br_index(k);
    BR_F32(c, 0x1F8) = lbl_80278820.v;
    BR_F32(c, 0x1F4) = lbl_80278770.v;
    BR_F32(c, 0x1E0) = lbl_80278848.v;
    BR_F32(c, 0x1DC) = PPC_FRSP(lbl_80278870.v * (f64)-BR_COS(h));
    BR_F32(c, 0x1E8) = lbl_80278770.v;
}

/* caída en el aire (las dos calculate_air_fall): +0x88C = (|+0x88C| · 6 / 8 + 0x2000) por el peso; vx = 1.5234375 ·
 * -cos (· 1.2 con el bit 0x100 de +0x140), vy = 0.390625 · -sin, gravedad -0.0732421875 y resistencia */
static void br_air_fall(u8* c) {
    s32 k = br_weight(c, (s32)(br_abs16(BR_U32(c, 0x88C)) * 6u) / 8 + 0x2000);
    s32 h;

    BR_S32(c, 0x88C) = k;
    h = br_index(k);
    BR_F32(c, 0x1F8) = lbl_80278820.v;
    BR_F32(c, 0x1F4) = lbl_80278770.v;
    BR_F32(c, 0x1E0) = lbl_80278878.v;
    BR_F32(c, 0x1DC) = PPC_FRSP(lbl_80278880.v * (f64)-BR_COS(h));
    BR_F32(c, 0x1E8) = PPC_FRSP(lbl_80278858.v * (f64)-BR_SIN(h));
    if (BR_U32(c, 0x140) & 0x100) BR_F32(c, 0x1DC) = PPC_FMULS(lbl_80278888.v, BR_F32(c, 0x1DC));
    br_resist(c);
}

/* 0x8003DEB4 */
void calculate_air_fall_1(void* c) {
    br_air_fall((u8*)c);
}

/* 0x8003DFE0: lo mismo con el personaje en r4 (r3 no se lee) */
void calculate_air_fall_2(void* other, void* c) {
    (void)other;
    br_air_fall((u8*)c);
}
#undef BR_U32
#undef BR_S32
#undef BR_F32
#undef BR_SIN
#undef BR_COS

/* RKO (16/10/26 18:58) — T5.68 (escenarios; bloque para empalmar en battle.c antes del #endif final): heal_chr(c, k), que alcanza
 * la pausa del entrenamiento con las opciones cambiadas (tools/pad/entreno_opciones.pad: 42 022 llamadas), desde el asm.
 * Con c+0x260 ≥ 0, sin algo de 0x810000 en c+0x130 y con el bit 1 sin el 8 en c+0x0, resta k a c+0x260 y c+0x264 (en
 * 32 bits) y deja los dos ≥ 0 (cmpwi). */
#define HC_U32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define HC_S32(p, o) (((gs32*)((u8*)(p) + (o)))->v)
void heal_chr(void* c, s32 k);

void heal_chr(void* cp, s32 k) {
    u8* c = (u8*)cp;
    s32 v = HC_S32(c, 0x260);
    u32 f;

    if (v < 0) return;
    if (HC_U32(c, 0x130) & 0x810000u) return;
    f = HC_U32(c, 0x0);
    if (!(f & 1)) return;
    if (f & 8) return;
    HC_S32(c, 0x260) = (s32)((u32)v - (u32)k);
    HC_S32(c, 0x264) = (s32)((u32)HC_S32(c, 0x264) - (u32)k);
    if (HC_S32(c, 0x260) < 0) HC_S32(c, 0x260) = 0;
    if (HC_S32(c, 0x264) < 0) HC_S32(c, 0x264) = 0;
}
#undef HC_U32
#undef HC_S32
/* RKO (21/10/26 19:23) — T5.71 s2: fn_8003E1B8(c, x), desde el asm (lo llama 0x24/0D de seq12.c, casos 0 y 1, con el
 * exceso de vida; 1 llamada como stub en chr_vs_sin_kib): destino de un valor x de vida/chakra. En un acompañante (bit
 * 0x01000000 de +0x0) de los tipos 0x22 y 8 (+0x1C) con el bit 2 de +0x854, x se escala (×1.2 y ×1.5, fmuls y fctiwz,
 * como damage_multiplier); si además tiene el bit 2 de +0x150 y dueño (+0x974 → +0x4 → +0x0) sin el bit 8 de +0x854, el
 * dueño pierde x·64 de chakra (+0x290, en u32) y no se escribe nada más; en los demás casos, x va a +0x280 de c. */
void fn_8003E1B8(void* cp, s32 x);

void fn_8003E1B8(void* cp, s32 x) {
    u8* c = cp;

    if (CU32(c, 0x0) & 0x01000000) {
        s32 t = CS32(c, 0x1C);

        if (t == 0x22) {
            if (CU32(c, 0x854) & 2) x = PPC_FCTIWZ(PPC_FMULS((f32)x, lbl_80278894.v));
        } else if (t == 8) {
            if (CU32(c, 0x854) & 2) x = PPC_FCTIWZ(PPC_FMULS((f32)x, lbl_80278890.v));
        }
        if (CU32(c, 0x150) & 2) {
            u8* q = DP(u8, CU32(DP(u8, CU32(c, 0x974)), 0x4));

            if (q != NULL) {
                u8* own = DP(u8, CU32(q, 0x0));

                if (!(CU32(own, 0x854) & 8)) {
                    CU32(own, 0x290) = CU32(own, 0x290) - ((u32)x << 6);
                    return;
                }
            }
        }
    }
    CS32(c, 0x280) = x;
}

/* RKO (29/10/26 11:08) — T5.77 (P2): C del port de fn_8003CD00, fn_8003E10C y fn_8003E3A8, desde el asm de GNT4 (SCON4 no
 * parchea 0x8003CD00-0x8003CE0C ni 0x8003E10C-0x8003E400; cmpver: iguales en las dos versiones).
 *  - fn_8003CD00(c, x) (0x21/1C de seq12.c): 1 si alguna de las 20 entradas de 0x40 B de la tabla de (c+0x168)+0x3C
 *    tiene los dos bits bajos de +0x0 a 0 y +0x8 == x; si no, 0. El asm relee c+0x168 y +0x3C en cada entrada.
 *  - fn_8003E10C(c, x): volcado de depuración de los contadores +0x25C…+0x298 del personaje (4 GLIB_DPrintf con los
 *    textos de lbl_801FE768 +0x0, +0x2C, +0x44 y +0x50); x no se lee.
 *  - fn_8003E3A8(c, k) (tml_heal_team, la curación del compañero en reserva del entrenamiento 3MC): con +0x260 ≥ 0 y
 *    sin el bit 3 de +0x0, +0x260 y +0x264 bajan k (en 32 bits, como el subf) y se quedan en 0 si pasan de largo. */
void GLIB_DPrintf(char* fmt, ...);
extern char lbl_801FE768[];           /* .data: textos del volcado de fn_8003E10C */

s32 fn_8003CD00(void* cp, s32 x) {
    u8* c = cp;
    u32 off = 0;
    s32 i;

    for (i = 0; i < 20; i++) {
        u8* e = DP(u8, CU32(DP(u8, CU32(c, 0x168)), 0x3C) + off);

        if ((CU32(e, 0x0) & 3) == 0 && CS32(e, 0x8) == x) return 1;
        off += 0x40;
    }
    return 0;
}

void fn_8003E10C(void* cp, s32 x) {
    u8* c = cp;

    (void)x;
    GLIB_DPrintf(lbl_801FE768 + 0x0, CS32(c, 0x25C), CS32(c, 0x260), CS32(c, 0x264), CS32(c, 0x26C), CS32(c, 0x274),
                 CS32(c, 0x268), CS32(c, 0x270), CS32(c, 0x278));
    GLIB_DPrintf(lbl_801FE768 + 0x2C, CS32(c, 0x27C), CS32(c, 0x280), CS32(c, 0x284), CS32(c, 0x288));
    GLIB_DPrintf(lbl_801FE768 + 0x44, CS32(c, 0x28C), CS32(c, 0x290));
    GLIB_DPrintf(lbl_801FE768 + 0x50, CS32(c, 0x294), CS32(c, 0x298));
}

void fn_8003E3A8(void* cp, s32 k) {
    u8* c = cp;
    s32 v = CS32(c, 0x260);

    if (v < 0) return;
    if (CU32(c, 0x0) & 8) return;
    CS32(c, 0x260) = (s32)((u32)v - (u32)k);
    CS32(c, 0x264) = (s32)((u32)CS32(c, 0x264) - (u32)k);
    if (CS32(c, 0x260) < 0) CS32(c, 0x260) = 0;
    if (CS32(c, 0x264) < 0) CS32(c, 0x264) = 0;
}
#endif
