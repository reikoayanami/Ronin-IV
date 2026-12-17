/* RKO (01/10/26 07:58) — T5.46: game/code_8005d4c8.c (0x8005D4C8-0x80062050, G4NJDA; trozo sin nombre entre chr_tbl.c y stage.c): proyectiles (update_projectile, apply_projectile_flags), fn_8005FE04, set_active_throws y vecinas (36 funciones). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void GLIB_DPrintf();
void HSD_JObjClearFlagsAll();
void HSD_JObjSetFlagsAll();
void HSD_JObjSetupMatrixSub();
void MATH_atan2();
void MATH_vec_zx_atan2();
void PSMTXConcat();
void PSMTXMultVec();
void PSVECDistance();
void PSVECMag();
void __assert();
void damage_multiplier();
void fn_8001D540();
void fn_8001D6E8();
void fn_8001D71C();
void fn_8001E990();
void fn_8002A0F4();
void fn_8002B664();
void fn_8003C5F8();
void fn_8003C6B8();
void fn_8003CA74();
void fn_8003D744();
void fn_8003F4D4();
void fn_80042254();
void fn_8004F234();
void fn_80062050();
void fn_80062090();
void fn_800620C8();
void fn_80062E50();
void fn_80063E0C();
void fn_80067098();
void fn_8006AE58();
void fn_8006B114();
void fn_8006B40C();
void fn_8006B4C4();
void fn_80102A28();
void fn_8010C4E8();
void fn_8011376C();
void fn_80113F68();
void fn_8011B094();
void fn_8011B47C();
void fn_80129424();
extern u8 jumptable_8020A1E8[];
extern u8 jumptable_8020A218[];
extern u8 lbl_80201350[];
extern u8 lbl_8020136C[];
extern u8 lbl_80201384[];
extern u8 lbl_80222FB0[];
extern u8 lbl_802231E8[];
extern u8 lbl_8022342C[];
extern u8 lbl_802261C8[];
extern u8 lbl_802261D8[];
extern u8 lbl_80228F28[];
extern u8 lbl_8027703C[4];
extern u8 lbl_802770A0[4];
extern u8 lbl_802770A4[4];
extern u8 lbl_802770A8[4];
extern u8 lbl_802770AC[4];
extern const gf32 lbl_80278D70;
extern const gf32 lbl_80278D74;
extern const gf32 lbl_80278D78;
extern const gf32 lbl_80278D7C;
extern const gf32 lbl_80278D80;
extern const gf32 lbl_80278D84;
extern const gf32 lbl_80278D88;
extern const gf32 lbl_80278D8C;
extern const gf32 lbl_80278D90;
extern const gf32 lbl_80278D94;
extern const gf32 lbl_80278D98;
extern const gf32 lbl_80278D9C;
extern const gf32 lbl_80278DA0;
extern const gf32 lbl_80278DA4;
extern const gf32 lbl_80278DA8;
extern const gf32 lbl_80278DAC;
extern const gf32 lbl_80278DB0;
extern const gf32 lbl_80278DB4;
extern const gf32 lbl_80278DB8;
extern const gf32 lbl_80278DBC;
extern const gf32 lbl_80278DC0;
extern const gf32 lbl_80278DC4;
extern const gf64 lbl_80278DC8;
extern const gf32 lbl_80278DD0;
extern const gf32 lbl_80278DD4;
extern const gf32 lbl_80278DD8;
extern const gf32 lbl_80278DDC;
extern const gf32 lbl_80278DE0;
extern const gf32 lbl_80278DE4;
extern const gf32 lbl_80278DE8;
extern const gf32 lbl_80278DEC;
extern const gf32 lbl_80278DF0;
extern const gf32 lbl_80278DF4;
extern const gf32 lbl_80278DF8;
extern const gf64 lbl_80278E00;
extern const gf64 lbl_80278E08;
extern const gf32 lbl_80278E10;
extern const gf32 lbl_80278E14;
extern const gf32 lbl_80278E18;
extern const gf32 lbl_80278E1C;
extern const gf64 lbl_80278E20;
extern const gf32 lbl_80278E28;
extern const gf32 lbl_80278E2C;
extern const gf64 lbl_80278E30;
extern const u8 lbl_80278E38[7];
extern const u8 lbl_80278E40[5];
extern const gf32 lbl_80278E48;
extern const gf32 lbl_80278E4C;
extern const gf32 lbl_80278E50;
extern const gf32 lbl_80278E54;
extern const gf32 lbl_80278E58;
extern const gf32 lbl_80278E5C;
extern const gf32 lbl_80278E60;
extern const gf64 lbl_80278E68;
extern const gf32 lbl_80278E70;
extern const gf32 lbl_80278E74;
void memcpy();
void sound_queue_add();
void stats_update_longest_combo();
void unused_8();
void fn_8005D4C8();
void update_projectile();
void apply_projectile_flags();
void fn_8005F1E0();
void fn_8005F73C();
void fn_8005F888();
void fn_8005F910();
void fn_8005FAEC();
void fn_8005FB70();
void fn_8005FD4C();
void fn_8005FD8C();
void fn_8005FDC8();
void fn_8005FE04();
void set_active_throws();
void fn_80060A80();
void fn_80060AA0();
void fn_80060ABC();
void fn_80060AF4();
void fn_80060B8C();
void fn_80060D04();
void fn_80060DA8();
void fn_80060DAC();
void fn_80060DB0();
void fn_8006111C();
void fn_800611B4();
void fn_800612AC();
void fn_80061510();
void fn_80061764();
void fn_80061870();
void fn_8006196C();
void fn_80061970();
void fn_800619CC();
void fn_80061A10();
void fn_80061E08();
void fn_80061E14();
void fn_80061FF4();

asm void fn_8005D4C8() {
    nofralloc
    lwz r0, 0x28(r3)
    cmpwi r0, 0x0
    bne lbl_8005D4DC
    li r3, 0x0
    blr
lbl_8005D4DC:
    lwz r0, 0x28(r4)
    cmpwi r0, 0x0
    bne lbl_8005D4F0
    li r3, 0x0
    blr
lbl_8005D4F0:
    lwz r0, 0x18(r3)
    cmpwi r0, -0x1
    bne lbl_8005D504
    li r3, 0x0
    blr
lbl_8005D504:
    lwz r4, 0x18(r4)
    subfic r3, r4, -0x1
    addi r0, r4, 0x1
    or r0, r3, r0
    srwi r3, r0, 31
    blr
}

asm void update_projectile() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stmw r22, 0x18(r1)
    mr r24, r3
    lis r3, lbl_802261C8@ha
    mr r25, r4
    addi r31, r3, lbl_802261C8@l
    li r27, 0x0
    lwz r26, 0x6c(r24)
lbl_8005D544:
    cmpw r27, r25
    beq lbl_8005D6D4
    lwz r3, 0x0(r31)
    lwz r28, 0xc(r3)
    b lbl_8005D6CC
lbl_8005D558:
    lwz r0, 0x10(r24)
    lwz r29, 0x0(r28)
    rlwinm. r0, r0, 0, 16, 16
    bne lbl_8005D68C
    lwz r0, 0x128(r29)
    lwz r23, 0x140(r29)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_8005D584
    lwz r0, 0x12c(r29)
    ori r0, r0, 0x2002
    stw r0, 0x12c(r29)
lbl_8005D584:
    mr r3, r24
    mr r4, r29
    bl fn_8005F910
    mr r22, r3
    addis r0, r22, 0x1
    cmplwi r0, 0xffff
    bne lbl_8005D5B4
    mr r3, r24
    addi r4, r1, 0x8
    bl fn_8005F73C
    li r22, 0x0
    b lbl_8005D5F8
lbl_8005D5B4:
    cmplwi r22, 0x1
    bne lbl_8005D5F8
    mr r3, r24
    mr r4, r29
    addi r5, r1, 0x8
    bl fn_8005F1E0
    mr. r22, r3
    beq lbl_8005D5F8
    mr r3, r24
    mr r4, r29
    bl fn_8005FB70
    stw r3, 0x140(r29)
    mr r3, r24
    mr r4, r29
    bl fn_8005FAEC
    stw r29, 0x68(r24)
    mr r30, r3
lbl_8005D5F8:
    cmplwi r22, 0x0
    beq lbl_8005D638
    mr r3, r24
    mr r4, r29
    mr r5, r30
    mr r6, r22
    mr r8, r23
    addi r7, r1, 0x8
    bl apply_projectile_flags
    lwz r0, 0x9c(r26)
    rlwinm. r0, r0, 0, 11, 11
    beq lbl_8005D638
    lwz r3, 0x10(r24)
    li r0, -0x161
    and r0, r3, r0
    stw r0, 0x10(r24)
lbl_8005D638:
    lis r3, 0x5
    lwz r4, 0x128(r29)
    addi r0, r3, -0x8000
    and. r0, r4, r0
    bne lbl_8005D660
    lwz r3, 0x12c(r29)
    rlwinm. r0, r3, 0, 5, 5
    bne lbl_8005D660
    rlwinm r0, r3, 0, 3, 1
    stw r0, 0x12c(r29)
lbl_8005D660:
    lwz r0, 0x128(r29)
    rlwinm. r0, r0, 0, 3, 3
    bne lbl_8005D6C8
    lwz r4, 0x12c(r29)
    rlwinm. r0, r4, 0, 6, 6
    bne lbl_8005D6C8
    lis r3, 0xc000
    subi r0, r3, 0x2001
    and r0, r4, r0
    stw r0, 0x12c(r29)
    b lbl_8005D6C8
lbl_8005D68C:
    mr r3, r24
    mr r4, r29
    bl fn_8005F888
    cmplwi r3, 0x1
    bne lbl_8005D6C8
    mr r3, r24
    mr r4, r29
    addi r5, r1, 0x8
    bl fn_8005F1E0
    cmplwi r3, 0x0
    beq lbl_8005D6C8
    stw r29, 0x64(r24)
    lwz r0, 0x10(r24)
    ori r0, r0, 0x1
    stw r0, 0x10(r24)
lbl_8005D6C8:
    lwz r28, 0xc(r28)
lbl_8005D6CC:
    cmplwi r28, 0x0
    bne lbl_8005D558
lbl_8005D6D4:
    addi r27, r27, 0x1
    addi r31, r31, 0x4
    cmpwi r27, 0x4
    blt lbl_8005D544
    lmw r22, 0x18(r1)
    li r3, 0x1
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void apply_projectile_flags() {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    stmw r16, 0x30(r1)
    mr r17, r3
    mr r18, r4
    mr r19, r6
    mr r20, r7
    lwz r23, 0x60(r3)
    lwz r16, 0x6c(r3)
    lwz r0, 0x0(r23)
    addi r22, r23, 0x164
    addi r21, r23, 0x166
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_8005D754
    lwz r3, 0x974(r23)
    cmplwi r3, 0x0
    beq lbl_8005D754
    lwz r3, 0x4(r3)
    lwz r3, 0x0(r3)
    addi r22, r3, 0x164
    addi r21, r3, 0x166
lbl_8005D754:
    lwz r0, 0x154(r23)
    lwz r26, 0x140(r18)
    rlwinm. r0, r0, 0, 25, 25
    lwz r25, 0x144(r18)
    lwz r28, 0x0(r17)
    lwz r27, 0x4(r17)
    beq lbl_8005D790
    mr r0, r28
    rlwinm r28, r28, 0, 29, 26
    rlwinm r0, r0, 0, 29, 26
    stw r0, 0x0(r17)
    ori r28, r28, 0x20
    lwz r0, 0x0(r17)
    ori r0, r0, 0x20
    stw r0, 0x0(r17)
lbl_8005D790:
    lwz r3, 0x20(r17)
    lwz r0, 0x28(r17)
    mullw r3, r3, r5
    srawi r3, r3, 7
    mullw r0, r0, r5
    addze r31, r3
    srawi r0, r0, 7
    addze r30, r0
    cmpw r30, r31
    bne lbl_8005D7BC
    li r30, -0x1
lbl_8005D7BC:
    lwz r4, 0x2c(r17)
    mr r3, r18
    bl fn_8003C6B8
    rlwinm. r3, r28, 0, 25, 25
    beq lbl_8005D7D8
    oris r26, r26, 0x1
    b lbl_8005D7FC
lbl_8005D7D8:
    rlwinm. r0, r28, 0, 23, 23
    beq lbl_8005D7E8
    oris r26, r26, 0x4
    b lbl_8005D7FC
lbl_8005D7E8:
    rlwinm. r0, r28, 0, 24, 24
    beq lbl_8005D7F8
    oris r26, r26, 0x2
    b lbl_8005D7FC
lbl_8005D7F8:
    oris r26, r26, 0x2
lbl_8005D7FC:
    lwz r6, 0x128(r18)
    li r24, 0x0
    li r29, 0x0
    li r4, 0x0
    andis. r0, r6, 0x10c0
    bne lbl_8005D824
    lwz r5, 0x154(r18)
    rlwinm. r5, r5, 0, 4, 4
    beq lbl_8005D824
    li r4, 0x1
lbl_8005D824:
    rlwinm. r5, r28, 0, 17, 17
    beq lbl_8005D878
    rlwinm. r5, r6, 0, 9, 9
    bne lbl_8005D878
    cmpwi r4, 0x0
    bne lbl_8005D8F8
    lwz r5, 0x12c(r18)
    clrlwi. r5, r5, 31
    beq lbl_8005D8F8
    lwz r5, 0x154(r18)
    rlwinm. r5, r5, 0, 16, 16
    bne lbl_8005D860
    lwz r5, 0x854(r18)
    rlwinm. r5, r5, 0, 18, 18
    beq lbl_8005D8F8
lbl_8005D860:
    lwz r5, 0x140(r18)
    rlwinm. r5, r5, 0, 30, 30
    beq lbl_8005D878
    lwz r5, 0x14c(r18)
    rlwinm. r5, r5, 0, 27, 27
    beq lbl_8005D8F8
lbl_8005D878:
    cmpwi r4, 0x0
    bne lbl_8005D8A4
    lwz r4, 0x87c(r18)
    rlwinm. r4, r4, 0, 27, 27
    beq lbl_8005D8A4
    lwz r4, 0x140(r18)
    rlwinm. r4, r4, 0, 30, 30
    beq lbl_8005D8B4
    lwz r4, 0x14c(r18)
    rlwinm. r4, r4, 0, 27, 27
    bne lbl_8005D8B4
lbl_8005D8A4:
    lwz r4, 0x12c(r18)
    andis. r4, r4, 0x4200
    or. r0, r4, r0
    beq lbl_8005D8F8
lbl_8005D8B4:
    lwz r0, 0x12c(r18)
    rlwinm. r0, r0, 0, 5, 5
    bne lbl_8005D8F8
    cmplwi r3, 0x0
    beq lbl_8005D8D0
    lis r29, 0x4200
    b lbl_8005D8EC
lbl_8005D8D0:
    rlwinm. r0, r28, 0, 24, 24
    beq lbl_8005D8E0
    lis r29, 0x4200
    b lbl_8005D8EC
lbl_8005D8E0:
    rlwinm. r0, r28, 0, 23, 23
    beq lbl_8005D8EC
    lis r29, 0x4200
lbl_8005D8EC:
    rlwinm. r0, r28, 0, 14, 14
    beq lbl_8005D8F8
    ori r29, r29, 0x4
lbl_8005D8F8:
    cmplwi r29, 0x0
    beq lbl_8005D90C
    lwz r0, 0x130(r18)
    rlwinm. r0, r0, 0, 17, 17
    beq lbl_8005E948
lbl_8005D90C:
    lwz r3, 0xf4(r16)
    lwz r0, 0x24(r17)
    add r0, r3, r0
    stw r0, 0x88c(r18)
    lwz r3, 0x1c(r17)
    lwz r0, 0x30(r17)
    subf r0, r3, r0
    slwi r0, r0, 16
    srawi r0, r0, 16
    stw r0, 0x890(r18)
    lwz r0, 0x0(r18)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_8005D994
    lwz r0, 0x12c(r18)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_8005D978
    lha r3, 0x0(r22)
    cmpwi r3, 0xff
    bge lbl_8005D960
    addi r0, r3, 0x1
    sth r0, 0x0(r22)
lbl_8005D960:
    lha r3, 0x0(r22)
    mr r4, r23
    lha r0, 0x0(r21)
    add r3, r3, r0
    bl stats_update_longest_combo
    b lbl_8005D994
lbl_8005D978:
    li r0, 0x1
    mr r4, r23
    sth r0, 0x0(r22)
    lha r3, 0x0(r22)
    lha r0, 0x0(r21)
    add r3, r3, r0
    bl stats_update_longest_combo
lbl_8005D994:
    lha r0, 0x0(r22)
    stw r0, 0x894(r18)
    lha r4, 0x0(r22)
    cmpwi r4, 0x1
    ble lbl_8005DE84
    lwz r0, 0x14c(r23)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_8005DC10
    cmplwi r4, 0xb
    bgt lbl_8005DBDC
    lis r3, jumptable_8020A218@ha
    slwi r0, r4, 2
    addi r3, r3, jumptable_8020A218@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    xoris r3, r31, 0x8000
    lis r0, 0x4330
    stw r3, 0x1c(r1)
    lfd f2, lbl_80278E00(r2)
    stw r0, 0x18(r1)
    lfs f0, lbl_80278D78(r2)
    lfd f1, 0x18(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r31, 0x24(r1)
    b lbl_8005DE68
    xoris r3, r31, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278E00(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_80278D7C(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r31, 0x1c(r1)
    b lbl_8005DE68
    xoris r3, r31, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278E00(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_80278D80(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r31, 0x1c(r1)
    b lbl_8005DE68
    xoris r3, r31, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278E00(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_80278D84(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r31, 0x1c(r1)
    b lbl_8005DE68
    xoris r3, r31, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278E00(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_80278D88(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r31, 0x1c(r1)
    b lbl_8005DE68
    xoris r3, r31, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278E00(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_80278D8C(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r31, 0x1c(r1)
    b lbl_8005DE68
    xoris r3, r31, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278E00(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_80278D90(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r31, 0x1c(r1)
    b lbl_8005DE68
    xoris r3, r31, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278E00(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_80278D94(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r31, 0x1c(r1)
    b lbl_8005DE68
    xoris r3, r31, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278E00(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_80278D98(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r31, 0x1c(r1)
    b lbl_8005DE68
    xoris r3, r31, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278E00(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_80278D94(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r31, 0x1c(r1)
    b lbl_8005DE68
lbl_8005DBDC:
    xoris r3, r31, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278E00(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_80278D9C(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r31, 0x1c(r1)
    b lbl_8005DE68
lbl_8005DC10:
    cmplwi r4, 0xb
    bgt lbl_8005DE38
    lis r3, jumptable_8020A1E8@ha
    slwi r0, r4, 2
    addi r3, r3, jumptable_8020A1E8@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    xoris r3, r31, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278E00(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_80278DA0(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r31, 0x1c(r1)
    b lbl_8005DE68
    xoris r3, r31, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278E00(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_80278D78(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r31, 0x1c(r1)
    b lbl_8005DE68
    xoris r3, r31, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278E00(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_80278DA4(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r31, 0x1c(r1)
    b lbl_8005DE68
    xoris r3, r31, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278E00(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_80278D7C(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r31, 0x1c(r1)
    b lbl_8005DE68
    xoris r3, r31, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278E00(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_80278DA8(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r31, 0x1c(r1)
    b lbl_8005DE68
    xoris r3, r31, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278E00(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_80278D80(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r31, 0x1c(r1)
    b lbl_8005DE68
    xoris r3, r31, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278E00(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_80278DAC(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r31, 0x1c(r1)
    b lbl_8005DE68
    xoris r3, r31, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278E00(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_80278D84(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r31, 0x1c(r1)
    b lbl_8005DE68
    xoris r3, r31, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278E00(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_80278DB0(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r31, 0x1c(r1)
    b lbl_8005DE68
    xoris r3, r31, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278E00(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_80278D88(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r31, 0x1c(r1)
    b lbl_8005DE68
lbl_8005DE38:
    xoris r3, r31, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_80278E00(r2)
    stw r0, 0x20(r1)
    lfs f0, lbl_80278D88(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r31, 0x1c(r1)
lbl_8005DE68:
    cmpwi r31, 0x1
    bge lbl_8005DE74
    li r31, 0x1
lbl_8005DE74:
    lwz r0, 0x2cc(r23)
    add r0, r0, r31
    stw r0, 0x2cc(r23)
    b lbl_8005DE8C
lbl_8005DE84:
    lwz r0, 0x2bc(r23)
    stw r0, 0x2cc(r23)
lbl_8005DE8C:
    lwz r3, 0x0(r17)
    lis r29, 0x2400
    rlwinm. r0, r3, 0, 14, 14
    beq lbl_8005DF58
    rlwinm r0, r3, 0, 26, 28
    cmpwi r0, 0x10
    beq lbl_8005DEE4
    bge lbl_8005DEB8
    cmpwi r0, 0x8
    beq lbl_8005DEC4
    b lbl_8005E018
lbl_8005DEB8:
    cmpwi r0, 0x20
    beq lbl_8005DF34
    b lbl_8005E018
lbl_8005DEC4:
    lwz r3, 0x858(r23)
    li r4, -0x1
    bl fn_8001E990
    lfs f1, lbl_80278DB4(r2)
    lfs f0, lbl_80278DB8(r2)
    stfs f1, 0x1f4(r18)
    stfs f0, 0x1f8(r18)
    b lbl_8005E018
lbl_8005DEE4:
    lwz r3, 0x858(r23)
    lis r0, 0x4330
    stw r0, 0x20(r1)
    li r4, -0x1
    xoris r0, r3, 0x8000
    lfd f1, lbl_80278E00(r2)
    stw r0, 0x24(r1)
    lfs f2, lbl_80278DBC(r2)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r3, 0x1c(r1)
    bl fn_8001E990
    lfs f1, lbl_80278DB4(r2)
    lfs f0, lbl_80278DB8(r2)
    stfs f1, 0x1f4(r18)
    stfs f0, 0x1f8(r18)
    b lbl_8005E018
lbl_8005DF34:
    lwz r0, 0x858(r23)
    li r4, -0x1
    slwi r3, r0, 1
    bl fn_8001E990
    lfs f1, lbl_80278DB4(r2)
    lfs f0, lbl_80278DB8(r2)
    stfs f1, 0x1f4(r18)
    stfs f0, 0x1f8(r18)
    b lbl_8005E018
lbl_8005DF58:
    rlwinm r0, r3, 0, 26, 28
    cmpwi r0, 0x10
    beq lbl_8005DFAC
    bge lbl_8005DF74
    cmpwi r0, 0x8
    beq lbl_8005DF80
    b lbl_8005E018
lbl_8005DF74:
    cmpwi r0, 0x20
    beq lbl_8005DFFC
    b lbl_8005E018
lbl_8005DF80:
    lwz r3, 0x858(r23)
    li r4, -0x1
    srwi r0, r3, 31
    add r0, r0, r3
    srawi r3, r0, 1
    bl fn_8001E990
    lfs f1, lbl_80278DC0(r2)
    lfs f0, lbl_80278DC4(r2)
    stfs f1, 0x1f4(r18)
    stfs f0, 0x1f8(r18)
    b lbl_8005E018
lbl_8005DFAC:
    lwz r3, 0x858(r23)
    lis r0, 0x4330
    stw r0, 0x20(r1)
    li r4, -0x1
    xoris r0, r3, 0x8000
    lfd f2, lbl_80278E00(r2)
    stw r0, 0x24(r1)
    lfs f0, lbl_80278D88(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r3, 0x1c(r1)
    bl fn_8001E990
    lfs f1, lbl_80278DC0(r2)
    lfs f0, lbl_80278DC4(r2)
    stfs f1, 0x1f4(r18)
    stfs f0, 0x1f8(r18)
    b lbl_8005E018
lbl_8005DFFC:
    lwz r3, 0x858(r23)
    li r4, -0x1
    bl fn_8001E990
    lfs f1, lbl_80278DC0(r2)
    lfs f0, lbl_80278DC4(r2)
    stfs f1, 0x1f4(r18)
    stfs f0, 0x1f8(r18)
lbl_8005E018:
    cmpwi r31, 0x1
    bge lbl_8005E024
    li r31, 0x1
lbl_8005E024:
    mr r3, r18
    mr r4, r31
    bl damage_multiplier
    mr r3, r23
    mr r4, r18
    mr r5, r31
    li r6, 0x0
    bl fn_8003D744
    cmpwi r30, -0x1
    bne lbl_8005E0F0
    lwz r3, 0x0(r17)
    rlwinm. r0, r3, 0, 14, 14
    beq lbl_8005E0A4
    rlwinm r0, r3, 0, 26, 28
    cmpwi r0, 0x10
    beq lbl_8005E08C
    bge lbl_8005E074
    cmpwi r0, 0x8
    beq lbl_8005E080
    b lbl_8005E108
lbl_8005E074:
    cmpwi r0, 0x20
    beq lbl_8005E098
    b lbl_8005E108
lbl_8005E080:
    li r0, 0x13
    stw r0, 0x2e4(r18)
    b lbl_8005E108
lbl_8005E08C:
    li r0, 0x17
    stw r0, 0x2e4(r18)
    b lbl_8005E108
lbl_8005E098:
    li r0, 0x1c
    stw r0, 0x2e4(r18)
    b lbl_8005E108
lbl_8005E0A4:
    rlwinm r0, r3, 0, 26, 28
    cmpwi r0, 0x10
    beq lbl_8005E0D8
    bge lbl_8005E0C0
    cmpwi r0, 0x8
    beq lbl_8005E0CC
    b lbl_8005E108
lbl_8005E0C0:
    cmpwi r0, 0x20
    beq lbl_8005E0E4
    b lbl_8005E108
lbl_8005E0CC:
    li r0, 0x10
    stw r0, 0x2e4(r18)
    b lbl_8005E108
lbl_8005E0D8:
    li r0, 0x13
    stw r0, 0x2e4(r18)
    b lbl_8005E108
lbl_8005E0E4:
    li r0, 0x17
    stw r0, 0x2e4(r18)
    b lbl_8005E108
lbl_8005E0F0:
    stw r30, 0x2e4(r18)
    lwz r0, 0x2e4(r18)
    cmpwi r0, 0x10
    bge lbl_8005E108
    li r0, 0x10
    stw r0, 0x2e4(r18)
lbl_8005E108:
    lwz r0, 0x0(r17)
    rlwinm r0, r0, 0, 26, 28
    cmpwi r0, 0x10
    beq lbl_8005E138
    bge lbl_8005E128
    cmpwi r0, 0x8
    beq lbl_8005E130
    b lbl_8005E130
lbl_8005E128:
    cmpwi r0, 0x20
    beq lbl_8005E140
lbl_8005E130:
    ori r26, r26, 0x10
    b lbl_8005E144
lbl_8005E138:
    ori r26, r26, 0x20
    b lbl_8005E144
lbl_8005E140:
    ori r26, r26, 0x40
lbl_8005E144:
    lwz r3, 0x128(r18)
    oris r26, r26, 0x400
    rlwinm. r4, r3, 0, 20, 20
    bne lbl_8005E168
    andis. r0, r3, 0x803
    beq lbl_8005E168
    oris r26, r26, 0x20
    ori r26, r26, 0x80
    b lbl_8005E668
lbl_8005E168:
    cmplwi r4, 0x0
    bne lbl_8005E17C
    lwz r0, 0x12c(r18)
    rlwinm. r0, r0, 0, 13, 13
    beq lbl_8005E340
lbl_8005E17C:
    rlwinm. r0, r27, 0, 22, 22
    rlwinm r26, r26, 0, 12, 10
    beq lbl_8005E1A4
    lwz r0, 0x854(r18)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8005E668
    oris r26, r26, 0x8
    ori r25, r25, 0x80
    ori r26, r26, 0x80
    b lbl_8005E668
lbl_8005E1A4:
    rlwinm. r0, r28, 0, 12, 12
    beq lbl_8005E1CC
    rlwinm. r0, r3, 0, 24, 24
    beq lbl_8005E1C0
    oris r26, r26, 0x8
    ori r26, r26, 0x880
    b lbl_8005E668
lbl_8005E1C0:
    oris r26, r26, 0x8
    ori r26, r26, 0x180
    b lbl_8005E668
lbl_8005E1CC:
    rlwinm. r0, r28, 0, 5, 5
    beq lbl_8005E1E0
    oris r26, r26, 0x8
    ori r26, r26, 0x4080
    b lbl_8005E668
lbl_8005E1E0:
    rlwinm. r0, r28, 0, 15, 15
    beq lbl_8005E1F4
    oris r26, r26, 0x808
    ori r26, r26, 0x80
    b lbl_8005E668
lbl_8005E1F4:
    rlwinm. r0, r28, 0, 7, 7
    beq lbl_8005E208
    oris r26, r26, 0x8
    ori r26, r26, 0x2080
    b lbl_8005E668
lbl_8005E208:
    rlwinm. r0, r28, 0, 10, 10
    beq lbl_8005E21C
    oris r26, r26, 0x8
    ori r26, r26, 0x480
    b lbl_8005E668
lbl_8005E21C:
    rlwinm. r0, r28, 0, 11, 11
    beq lbl_8005E230
    oris r26, r26, 0x8
    ori r26, r26, 0x880
    b lbl_8005E668
lbl_8005E230:
    rlwinm. r0, r28, 0, 9, 9
    beq lbl_8005E244
    oris r26, r26, 0x8
    ori r26, r26, 0x880
    b lbl_8005E668
lbl_8005E244:
    rlwinm. r0, r27, 0, 18, 18
    beq lbl_8005E264
    lwz r0, 0x854(r18)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8005E668
    oris r26, r26, 0x8
    ori r26, r26, 0x880
    b lbl_8005E668
lbl_8005E264:
    clrlwi. r0, r27, 31
    beq lbl_8005E288
    lwz r0, 0x854(r18)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8005E668
    oris r26, r26, 0x8
    ori r25, r25, 0x1
    ori r26, r26, 0x80
    b lbl_8005E668
lbl_8005E288:
    rlwinm. r0, r27, 0, 25, 25
    beq lbl_8005E2A8
    lwz r0, 0x854(r18)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8005E668
    oris r26, r26, 0x8
    ori r26, r26, 0x880
    b lbl_8005E668
lbl_8005E2A8:
    rlwinm. r0, r27, 0, 30, 30
    beq lbl_8005E2CC
    lwz r0, 0x854(r18)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8005E668
    oris r26, r26, 0x8
    ori r25, r25, 0x2
    ori r26, r26, 0x80
    b lbl_8005E668
lbl_8005E2CC:
    rlwinm. r0, r27, 0, 29, 29
    beq lbl_8005E2F0
    lwz r0, 0x854(r18)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8005E668
    oris r26, r26, 0x8
    ori r25, r25, 0x4
    ori r26, r26, 0x80
    b lbl_8005E668
lbl_8005E2F0:
    rlwinm. r0, r27, 0, 23, 23
    beq lbl_8005E314
    lwz r0, 0x854(r18)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8005E668
    oris r26, r26, 0x8
    ori r25, r25, 0x40
    ori r26, r26, 0x80
    b lbl_8005E668
lbl_8005E314:
    rlwinm. r0, r27, 0, 20, 20
    beq lbl_8005E334
    lwz r0, 0x854(r18)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8005E668
    oris r26, r26, 0x8
    ori r26, r26, 0x880
    b lbl_8005E668
lbl_8005E334:
    oris r26, r26, 0x8
    ori r26, r26, 0x880
    b lbl_8005E668
lbl_8005E340:
    rlwinm. r0, r3, 0, 23, 23
    bne lbl_8005E350
    clrrwi. r0, r26, 31
    beq lbl_8005E488
lbl_8005E350:
    lfs f0, lbl_80278D70(r2)
    rlwinm. r0, r27, 0, 22, 22
    stfs f0, 0x1dc(r18)
    stfs f0, 0x1e0(r18)
    beq lbl_8005E370
    oris r26, r26, 0x8
    ori r26, r26, 0x80
    b lbl_8005E668
lbl_8005E370:
    rlwinm. r0, r28, 0, 12, 12
    beq lbl_8005E384
    oris r26, r26, 0x8
    ori r26, r26, 0x180
    b lbl_8005E668
lbl_8005E384:
    rlwinm. r0, r28, 0, 5, 5
    beq lbl_8005E398
    oris r26, r26, 0x8
    ori r26, r26, 0x4080
    b lbl_8005E668
lbl_8005E398:
    rlwinm. r0, r28, 0, 15, 15
    beq lbl_8005E3AC
    oris r26, r26, 0x808
    ori r26, r26, 0x80
    b lbl_8005E668
lbl_8005E3AC:
    rlwinm. r0, r28, 0, 7, 7
    beq lbl_8005E3C0
    oris r26, r26, 0x8
    ori r26, r26, 0x2080
    b lbl_8005E668
lbl_8005E3C0:
    rlwinm. r0, r28, 0, 10, 10
    beq lbl_8005E3D4
    oris r26, r26, 0x8
    ori r26, r26, 0x480
    b lbl_8005E668
lbl_8005E3D4:
    rlwinm. r0, r28, 0, 11, 11
    beq lbl_8005E3E8
    oris r26, r26, 0x8
    ori r26, r26, 0x880
    b lbl_8005E668
lbl_8005E3E8:
    rlwinm. r0, r28, 0, 9, 9
    beq lbl_8005E3FC
    oris r26, r26, 0x8
    ori r26, r26, 0x880
    b lbl_8005E668
lbl_8005E3FC:
    rlwinm. r0, r27, 0, 18, 18
    beq lbl_8005E410
    oris r26, r26, 0x8
    ori r26, r26, 0x80
    b lbl_8005E668
lbl_8005E410:
    clrlwi. r0, r27, 31
    beq lbl_8005E424
    oris r26, r26, 0x8
    ori r26, r26, 0x880
    b lbl_8005E668
lbl_8005E424:
    rlwinm. r0, r27, 0, 25, 25
    beq lbl_8005E438
    oris r26, r26, 0x8
    ori r26, r26, 0x880
    b lbl_8005E668
lbl_8005E438:
    rlwinm. r0, r27, 0, 30, 30
    beq lbl_8005E44C
    oris r26, r26, 0x8
    ori r26, r26, 0x880
    b lbl_8005E668
lbl_8005E44C:
    rlwinm. r0, r27, 0, 29, 29
    beq lbl_8005E460
    oris r26, r26, 0x8
    ori r26, r26, 0x880
    b lbl_8005E668
lbl_8005E460:
    rlwinm. r0, r27, 0, 23, 23
    beq lbl_8005E474
    oris r26, r26, 0x8
    ori r26, r26, 0x880
    b lbl_8005E668
lbl_8005E474:
    rlwinm. r0, r27, 0, 20, 20
    beq lbl_8005E668
    oris r26, r26, 0x8
    ori r26, r26, 0x880
    b lbl_8005E668
lbl_8005E488:
    lfs f0, lbl_80278D70(r2)
    rlwinm. r0, r27, 0, 22, 22
    stfs f0, 0x1dc(r18)
    stfs f0, 0x1e0(r18)
    beq lbl_8005E4B4
    lwz r0, 0x854(r18)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8005E668
    ori r26, r26, 0x80
    ori r25, r25, 0x80
    b lbl_8005E668
lbl_8005E4B4:
    rlwinm. r0, r28, 0, 12, 12
    beq lbl_8005E4C4
    ori r26, r26, 0x180
    b lbl_8005E668
lbl_8005E4C4:
    rlwinm. r0, r28, 0, 5, 5
    beq lbl_8005E4D8
    oris r26, r26, 0x8
    ori r26, r26, 0x4080
    b lbl_8005E668
lbl_8005E4D8:
    rlwinm. r0, r28, 0, 15, 15
    beq lbl_8005E4EC
    oris r26, r26, 0x808
    ori r26, r26, 0x80
    b lbl_8005E668
lbl_8005E4EC:
    rlwinm. r0, r28, 0, 7, 7
    beq lbl_8005E500
    oris r26, r26, 0x8
    ori r26, r26, 0x2080
    b lbl_8005E668
lbl_8005E500:
    rlwinm. r0, r28, 0, 10, 10
    beq lbl_8005E514
    oris r26, r26, 0x8
    ori r26, r26, 0x480
    b lbl_8005E668
lbl_8005E514:
    rlwinm. r0, r28, 0, 11, 11
    beq lbl_8005E524
    ori r26, r26, 0x280
    b lbl_8005E668
lbl_8005E524:
    rlwinm. r0, r28, 0, 8, 8
    beq lbl_8005E534
    ori r26, r26, 0x1080
    b lbl_8005E668
lbl_8005E534:
    rlwinm. r0, r28, 0, 9, 9
    beq lbl_8005E55C
    rlwinm. r0, r26, 0, 12, 12
    beq lbl_8005E550
    oris r26, r26, 0x8
    ori r26, r26, 0x180
    b lbl_8005E668
lbl_8005E550:
    oris r26, r26, 0x8
    ori r26, r26, 0x880
    b lbl_8005E668
lbl_8005E55C:
    rlwinm. r0, r27, 0, 18, 18
    beq lbl_8005E574
    oris r26, r26, 0x8
    ori r25, r25, 0x200
    ori r26, r26, 0x80
    b lbl_8005E668
lbl_8005E574:
    clrlwi. r0, r27, 31
    beq lbl_8005E594
    lwz r0, 0x854(r18)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8005E668
    ori r26, r26, 0x80
    ori r25, r25, 0x1
    b lbl_8005E668
lbl_8005E594:
    rlwinm. r0, r27, 0, 25, 25
    beq lbl_8005E5B4
    lwz r0, 0x854(r18)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8005E668
    ori r26, r26, 0x80
    ori r25, r25, 0x20
    b lbl_8005E668
lbl_8005E5B4:
    rlwinm. r0, r27, 0, 30, 30
    beq lbl_8005E5D4
    lwz r0, 0x854(r18)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8005E668
    ori r26, r26, 0x80
    ori r25, r25, 0x2
    b lbl_8005E668
lbl_8005E5D4:
    rlwinm. r0, r27, 0, 29, 29
    beq lbl_8005E5F4
    lwz r0, 0x854(r18)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8005E668
    ori r26, r26, 0x80
    ori r25, r25, 0x4
    b lbl_8005E668
lbl_8005E5F4:
    rlwinm. r0, r27, 0, 23, 23
    beq lbl_8005E614
    lwz r0, 0x854(r18)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8005E668
    ori r26, r26, 0x80
    ori r25, r25, 0x40
    b lbl_8005E668
lbl_8005E614:
    rlwinm. r0, r27, 0, 20, 20
    beq lbl_8005E640
    lwz r0, 0x854(r18)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8005E668
    lwz r0, 0x1c(r18)
    cmpwi r0, 0xf
    beq lbl_8005E668
    ori r26, r26, 0x80
    ori r25, r25, 0x100
    b lbl_8005E668
lbl_8005E640:
    rlwinm. r0, r28, 0, 19, 19
    beq lbl_8005E668
    lwz r0, 0x128(r18)
    rlwinm. r0, r0, 0, 14, 15
    beq lbl_8005E668
    lwz r0, 0x12c(r18)
    rlwinm. r0, r0, 0, 24, 24
    bne lbl_8005E668
    oris r26, r26, 0x20
    ori r26, r26, 0x80
lbl_8005E668:
    lwz r3, 0x0(r17)
    rlwinm. r4, r3, 0, 20, 20
    bne lbl_8005E67C
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_8005E680
lbl_8005E67C:
    oris r26, r26, 0x100
lbl_8005E680:
    cmplwi r4, 0x0
    bne lbl_8005E694
    andi. r0, r3, 0x802
    cmplwi r0, 0x802
    bne lbl_8005E6C0
lbl_8005E694:
    li r0, -0x1
    stw r0, 0x18(r17)
    lwz r0, 0x148(r18)
    oris r0, r0, 0x800
    stw r0, 0x148(r18)
    lwz r0, 0x130(r18)
    oris r0, r0, 0x4000
    ori r0, r0, 0x4
    stw r0, 0x130(r18)
    stw r18, 0x964(r23)
    stw r23, 0x968(r18)
lbl_8005E6C0:
    rlwinm. r0, r26, 0, 11, 11
    beq lbl_8005E6D4
    lis r3, 0xf800
    subi r0, r3, 0x6481
    and r26, r26, r0
lbl_8005E6D4:
    lis r3, 0x8
    lwz r5, 0x30(r17)
    lwz r4, 0x34(r17)
    addi r0, r3, 0x80
    and r3, r0, r26
    add r0, r5, r4
    slwi r4, r0, 16
    subis r0, r3, 0x8
    srawi r3, r4, 16
    cmplwi r0, 0x80
    stw r3, 0x1f0(r18)
    bne lbl_8005E738
    lwz r3, 0xf4(r16)
    lwz r0, 0x24(r17)
    add. r0, r3, r0
    bne lbl_8005E720
    li r0, 0x4000
    stw r0, 0x24(r17)
    b lbl_8005E738
lbl_8005E720:
    lwz r3, 0x1c(r17)
    lwz r0, 0x30(r17)
    subf r0, r3, r0
    slwi r0, r0, 16
    srawi r0, r0, 16
    stw r0, 0x1f0(r18)
lbl_8005E738:
    lwz r3, 0x0(r17)
    rlwinm. r0, r3, 0, 30, 30
    bne lbl_8005E78C
    rlwinm. r0, r3, 0, 18, 18
    bne lbl_8005E78C
    lwz r4, 0x20(r17)
    lis r0, 0x4330
    stw r0, 0x20(r1)
    mr r3, r23
    mulli r0, r4, 0x3c
    lfd f1, lbl_80278E00(r2)
    lfs f2, lbl_80278DBC(r2)
    xoris r0, r0, 0x8000
    stw r0, 0x24(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r4, 0x1c(r1)
    bl fn_8003F4D4
lbl_8005E78C:
    lwz r0, 0x14(r17)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8005E7B0
    lwz r0, 0x20(r17)
    mr r3, r18
    mulli r0, r0, 0x32
    neg r4, r0
    bl fn_8003F4D4
    b lbl_8005E810
lbl_8005E7B0:
    lwz r0, 0x0(r18)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_8005E7C8
    lwz r0, 0x150(r18)
    rlwinm. r0, r0, 0, 30, 30
    bne lbl_8005E810
lbl_8005E7C8:
    lwz r4, 0x20(r17)
    lis r0, 0x4330
    stw r0, 0x20(r1)
    mr r3, r18
    mulli r0, r4, 0x3c
    lfd f1, lbl_80278E00(r2)
    lfs f2, lbl_80278D7C(r2)
    lfs f3, lbl_80278DBC(r2)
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
lbl_8005E810:
    lwz r0, 0x154(r23)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_8005E858
    xoris r3, r31, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    mr r3, r23
    lfd f1, lbl_80278E00(r2)
    stw r0, 0x20(r1)
    lfd f2, lbl_80278DC8(r2)
    lfd f0, 0x20(r1)
    fsub f0, f0, f1
    fmul f0, f2, f0
    fneg f0, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r4, 0x1c(r1)
    bl damage_multiplier
lbl_8005E858:
    lwz r0, 0x130(r23)
    li r19, 0x3
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_8005E914
    rlwinm. r0, r26, 0, 11, 11
    beq lbl_8005E88C
    lwz r5, 0x1f0(r18)
    mr r3, r18
    lwz r6, 0x24(r17)
    mr r4, r20
    mr r7, r31
    bl unused_8
    b lbl_8005E914
lbl_8005E88C:
    lwz r0, 0x14(r17)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8005E914
    mr r3, r17
    mr r4, r20
    mr r5, r31
    bl fn_80113F68
    lwz r3, 0x10(r17)
    rlwinm. r0, r3, 0, 7, 7
    beq lbl_8005E8D0
    lfs f1, lbl_80278DD0(r2)
    mr r3, r23
    mr r4, r18
    mr r5, r20
    li r6, 0xa
    bl fn_80102A28
    b lbl_8005E914
lbl_8005E8D0:
    rlwinm. r0, r3, 0, 5, 5
    beq lbl_8005E8F4
    lfs f1, lbl_80278DD4(r2)
    mr r3, r23
    mr r4, r18
    mr r5, r20
    li r6, 0xc
    bl fn_80102A28
    b lbl_8005E914
lbl_8005E8F4:
    rlwinm. r0, r3, 0, 15, 15
    beq lbl_8005E914
    lwz r6, 0x1c(r17)
    mr r3, r23
    lwz r7, 0x24(r17)
    mr r4, r18
    mr r5, r20
    bl fn_80129424
lbl_8005E914:
    lwz r0, 0x87c(r18)
    ori r16, r24, 0x1
    li r21, 0x1
    ori r0, r0, 0x4
    stw r0, 0x87c(r18)
    lwz r0, 0x14(r17)
    clrlwi. r0, r0, 31
    beq lbl_8005F084
    addi r3, r18, 0x988
    addi r4, r17, 0x3c
    li r5, 0x1c
    bl memcpy
    b lbl_8005F084
lbl_8005E948:
    li r3, 0x1
    li r0, 0x0
    sth r3, 0x0(r22)
    sth r0, 0x0(r21)
    lha r0, 0x0(r22)
    stw r0, 0x894(r18)
    lwz r0, 0x10(r17)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_8005E978
    lwz r0, 0x14(r17)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_8005E994
lbl_8005E978:
    srawi r0, r31, 3
    addze r4, r0
    cmpwi r4, 0x1
    bge lbl_8005E98C
    li r4, 0x1
lbl_8005E98C:
    mr r3, r18
    bl damage_multiplier
lbl_8005E994:
    lwz r3, 0xf4(r16)
    lwz r0, 0x24(r17)
    add r0, r3, r0
    stw r0, 0x88c(r18)
    lwz r3, 0x1c(r17)
    lwz r0, 0x30(r17)
    subf r0, r3, r0
    slwi r0, r0, 16
    srawi r0, r0, 16
    stw r0, 0x890(r18)
    lwz r3, 0x30(r17)
    lwz r0, 0x34(r17)
    add r0, r3, r0
    slwi r0, r0, 16
    srawi r0, r0, 16
    stw r0, 0x1f0(r18)
    lwz r3, 0xf4(r16)
    lwz r0, 0x24(r17)
    add. r0, r3, r0
    bne lbl_8005E9EC
    li r0, 0x4000
    stw r0, 0x24(r17)
lbl_8005E9EC:
    rlwinm. r21, r29, 0, 29, 29
    beq lbl_8005EA5C
    lwz r0, 0x0(r17)
    rlwinm r0, r0, 0, 26, 28
    cmpwi r0, 0x10
    beq lbl_8005EA34
    bge lbl_8005EA14
    cmpwi r0, 0x8
    beq lbl_8005EA20
    b lbl_8005EAC0
lbl_8005EA14:
    cmpwi r0, 0x20
    beq lbl_8005EA48
    b lbl_8005EAC0
lbl_8005EA20:
    lfs f1, lbl_80278DB4(r2)
    lfs f0, lbl_80278DB8(r2)
    stfs f1, 0x1f4(r18)
    stfs f0, 0x1f8(r18)
    b lbl_8005EAC0
lbl_8005EA34:
    lfs f1, lbl_80278DB4(r2)
    lfs f0, lbl_80278DB8(r2)
    stfs f1, 0x1f4(r18)
    stfs f0, 0x1f8(r18)
    b lbl_8005EAC0
lbl_8005EA48:
    lfs f1, lbl_80278DB4(r2)
    lfs f0, lbl_80278DB8(r2)
    stfs f1, 0x1f4(r18)
    stfs f0, 0x1f8(r18)
    b lbl_8005EAC0
lbl_8005EA5C:
    lwz r0, 0x0(r17)
    rlwinm r0, r0, 0, 26, 28
    cmpwi r0, 0x10
    beq lbl_8005EA9C
    bge lbl_8005EA7C
    cmpwi r0, 0x8
    beq lbl_8005EA88
    b lbl_8005EAC0
lbl_8005EA7C:
    cmpwi r0, 0x20
    beq lbl_8005EAB0
    b lbl_8005EAC0
lbl_8005EA88:
    lfs f1, lbl_80278DC0(r2)
    lfs f0, lbl_80278DC4(r2)
    stfs f1, 0x1f4(r18)
    stfs f0, 0x1f8(r18)
    b lbl_8005EAC0
lbl_8005EA9C:
    lfs f1, lbl_80278DD8(r2)
    lfs f0, lbl_80278DDC(r2)
    stfs f1, 0x1f4(r18)
    stfs f0, 0x1f8(r18)
    b lbl_8005EAC0
lbl_8005EAB0:
    lfs f1, lbl_80278DE0(r2)
    lfs f0, lbl_80278DE4(r2)
    stfs f1, 0x1f4(r18)
    stfs f0, 0x1f8(r18)
lbl_8005EAC0:
    lwz r0, 0x134(r18)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_8005EAEC
    rlwinm. r0, r28, 0, 14, 14
    beq lbl_8005EAEC
    mulli r3, r31, 0x3
    li r4, 0x4
    srwi r0, r3, 31
    add r0, r0, r3
    srawi r3, r0, 1
    bl fn_8001E990
lbl_8005EAEC:
    cmplwi r21, 0x0
    beq lbl_8005EBF0
    cmpwi r30, -0x1
    bne lbl_8005EBB4
    lwz r0, 0x128(r18)
    rlwinm. r0, r0, 0, 20, 20
    bne lbl_8005EB14
    lwz r0, 0x12c(r18)
    rlwinm. r0, r0, 0, 13, 13
    beq lbl_8005EB64
lbl_8005EB14:
    lwz r0, 0x0(r17)
    rlwinm r0, r0, 0, 26, 28
    cmpwi r0, 0x10
    beq lbl_8005EB4C
    bge lbl_8005EB34
    cmpwi r0, 0x8
    beq lbl_8005EB40
    b lbl_8005EBB8
lbl_8005EB34:
    cmpwi r0, 0x20
    beq lbl_8005EB58
    b lbl_8005EBB8
lbl_8005EB40:
    li r0, 0x9
    stw r0, 0x2d8(r18)
    b lbl_8005EBB8
lbl_8005EB4C:
    li r0, 0xb
    stw r0, 0x2d8(r18)
    b lbl_8005EBB8
lbl_8005EB58:
    li r0, 0xd
    stw r0, 0x2d8(r18)
    b lbl_8005EBB8
lbl_8005EB64:
    lwz r0, 0x0(r17)
    rlwinm r0, r0, 0, 26, 28
    cmpwi r0, 0x10
    beq lbl_8005EB9C
    bge lbl_8005EB84
    cmpwi r0, 0x8
    beq lbl_8005EB90
    b lbl_8005EBB8
lbl_8005EB84:
    cmpwi r0, 0x20
    beq lbl_8005EBA8
    b lbl_8005EBB8
lbl_8005EB90:
    li r0, 0x12
    stw r0, 0x2d8(r18)
    b lbl_8005EBB8
lbl_8005EB9C:
    li r0, 0x16
    stw r0, 0x2d8(r18)
    b lbl_8005EBB8
lbl_8005EBA8:
    li r0, 0x1b
    stw r0, 0x2d8(r18)
    b lbl_8005EBB8
lbl_8005EBB4:
    stw r30, 0x2d8(r18)
lbl_8005EBB8:
    lwz r0, 0x2d8(r18)
    cmpwi r0, 0x10
    bge lbl_8005EBD0
    li r0, 0x10
    stw r0, 0x2d8(r18)
    b lbl_8005EBE0
lbl_8005EBD0:
    cmpwi r0, 0x78
    ble lbl_8005EBE0
    li r0, 0x78
    stw r0, 0x2d8(r18)
lbl_8005EBE0:
    lwz r3, 0x2d8(r18)
    subi r0, r3, 0x10
    stw r0, 0x2d8(r18)
    b lbl_8005ECE8
lbl_8005EBF0:
    cmpwi r30, -0x1
    bne lbl_8005ECB0
    lwz r0, 0x128(r18)
    rlwinm. r0, r0, 0, 20, 20
    bne lbl_8005EC10
    lwz r0, 0x12c(r18)
    rlwinm. r0, r0, 0, 13, 13
    beq lbl_8005EC60
lbl_8005EC10:
    lwz r0, 0x0(r17)
    rlwinm r0, r0, 0, 26, 28
    cmpwi r0, 0x10
    beq lbl_8005EC48
    bge lbl_8005EC30
    cmpwi r0, 0x8
    beq lbl_8005EC3C
    b lbl_8005ECB4
lbl_8005EC30:
    cmpwi r0, 0x20
    beq lbl_8005EC54
    b lbl_8005ECB4
lbl_8005EC3C:
    li r0, 0xf
    stw r0, 0x2d8(r18)
    b lbl_8005ECB4
lbl_8005EC48:
    li r0, 0x13
    stw r0, 0x2d8(r18)
    b lbl_8005ECB4
lbl_8005EC54:
    li r0, 0x18
    stw r0, 0x2d8(r18)
    b lbl_8005ECB4
lbl_8005EC60:
    lwz r0, 0x0(r17)
    rlwinm r0, r0, 0, 26, 28
    cmpwi r0, 0x10
    beq lbl_8005EC98
    bge lbl_8005EC80
    cmpwi r0, 0x8
    beq lbl_8005EC8C
    b lbl_8005ECB4
lbl_8005EC80:
    cmpwi r0, 0x20
    beq lbl_8005ECA4
    b lbl_8005ECB4
lbl_8005EC8C:
    li r0, 0xf
    stw r0, 0x2d8(r18)
    b lbl_8005ECB4
lbl_8005EC98:
    li r0, 0x13
    stw r0, 0x2d8(r18)
    b lbl_8005ECB4
lbl_8005ECA4:
    li r0, 0x18
    stw r0, 0x2d8(r18)
    b lbl_8005ECB4
lbl_8005ECB0:
    stw r30, 0x2d8(r18)
lbl_8005ECB4:
    lwz r0, 0x2d8(r18)
    cmpwi r0, 0x6
    bge lbl_8005ECCC
    li r0, 0x6
    stw r0, 0x2d8(r18)
    b lbl_8005ECDC
lbl_8005ECCC:
    cmpwi r0, 0x18
    ble lbl_8005ECDC
    li r0, 0x18
    stw r0, 0x2d8(r18)
lbl_8005ECDC:
    lwz r3, 0x2d8(r18)
    subi r0, r3, 0x2
    stw r0, 0x2d8(r18)
lbl_8005ECE8:
    lwz r3, 0x0(r17)
    rlwinm. r0, r3, 0, 30, 30
    bne lbl_8005ED18
    rlwinm. r0, r3, 0, 18, 18
    bne lbl_8005ED18
    lwz r0, 0x20(r17)
    mr r3, r23
    mulli r0, r0, 0x3c
    srawi r0, r0, 2
    addze r0, r0
    slwi r4, r0, 1
    bl fn_8003F4D4
lbl_8005ED18:
    lwz r0, 0x0(r18)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_8005ED30
    lwz r0, 0x150(r18)
    rlwinm. r0, r0, 0, 30, 30
    bne lbl_8005ED84
lbl_8005ED30:
    lwz r4, 0x20(r17)
    lis r3, 0x5555
    lis r0, 0x4330
    lfd f1, lbl_80278E00(r2)
    mulli r4, r4, 0x3c
    addi r5, r3, 0x5556
    stw r0, 0x20(r1)
    mr r3, r18
    lfs f2, lbl_80278DBC(r2)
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
lbl_8005ED84:
    lwz r3, 0x128(r18)
    clrrwi. r0, r3, 31
    bne lbl_8005EDDC
    rlwinm. r0, r3, 0, 20, 20
    beq lbl_8005EDDC
    lfs f1, lbl_80278DE8(r2)
    lis r0, 0x4330
    lfs f0, lbl_80278DEC(r2)
    stfs f1, 0x1dc(r18)
    lfs f2, lbl_80278DF0(r2)
    stfs f0, 0x1e0(r18)
    lfd f1, lbl_80278E00(r2)
    lwz r3, 0x858(r18)
    lfs f0, 0x1dc(r18)
    xoris r3, r3, 0x8000
    stw r0, 0x20(r1)
    fmuls f2, f2, f0
    stw r3, 0x24(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f1
    fdivs f0, f2, f0
    stfs f0, 0x1dc(r18)
lbl_8005EDDC:
    lwz r3, 0x0(r17)
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_8005EDEC
    ori r25, r25, 0x10
lbl_8005EDEC:
    lwz r0, 0x134(r18)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_8005EEEC
    cmplwi r21, 0x0
    beq lbl_8005EE78
    rlwinm r0, r3, 0, 26, 28
    cmpwi r0, 0x10
    beq lbl_8005EE4C
    bge lbl_8005EE1C
    cmpwi r0, 0x8
    beq lbl_8005EE28
    b lbl_8005EEEC
lbl_8005EE1C:
    cmpwi r0, 0x20
    beq lbl_8005EE68
    b lbl_8005EEEC
lbl_8005EE28:
    lis r3, 0x5555
    lwz r0, 0x858(r23)
    addi r3, r3, 0x5556
    li r4, -0x1
    mulhw r3, r3, r0
    srwi r0, r3, 31
    add r3, r3, r0
    bl fn_8001E990
    b lbl_8005EEEC
lbl_8005EE4C:
    lwz r3, 0x858(r23)
    li r4, -0x1
    srwi r0, r3, 31
    add r0, r0, r3
    srawi r3, r0, 1
    bl fn_8001E990
    b lbl_8005EEEC
lbl_8005EE68:
    lwz r3, 0x858(r23)
    li r4, -0x1
    bl fn_8001E990
    b lbl_8005EEEC
lbl_8005EE78:
    rlwinm r0, r3, 0, 26, 28
    cmpwi r0, 0x10
    beq lbl_8005EEC4
    bge lbl_8005EE94
    cmpwi r0, 0x8
    beq lbl_8005EEA0
    b lbl_8005EEEC
lbl_8005EE94:
    cmpwi r0, 0x20
    beq lbl_8005EEE0
    b lbl_8005EEEC
lbl_8005EEA0:
    lis r3, 0x5555
    lwz r0, 0x858(r23)
    addi r3, r3, 0x5556
    li r4, -0x1
    mulhw r3, r3, r0
    srwi r0, r3, 31
    add r3, r3, r0
    bl fn_8001E990
    b lbl_8005EEEC
lbl_8005EEC4:
    lwz r3, 0x858(r23)
    li r4, -0x1
    srwi r0, r3, 31
    add r0, r0, r3
    srawi r3, r0, 1
    bl fn_8001E990
    b lbl_8005EEEC
lbl_8005EEE0:
    lwz r3, 0x858(r23)
    li r4, -0x1
    bl fn_8001E990
lbl_8005EEEC:
    lwz r0, 0x130(r23)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_8005EFD0
    lwz r0, 0x134(r18)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_8005EFD0
    lwz r0, 0x854(r18)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_8005EF24
    lwz r0, 0x12c(r18)
    rlwinm. r0, r0, 0, 24, 24
    bne lbl_8005EF24
    rlwinm. r0, r28, 0, 14, 14
    beq lbl_8005EFA4
lbl_8005EF24:
    lwz r0, 0x14(r17)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8005EFD0
    rlwinm. r0, r26, 0, 12, 12
    bne lbl_8005EFD0
    lwz r3, 0x10(r17)
    rlwinm. r0, r3, 0, 7, 7
    beq lbl_8005EF60
    lfs f1, lbl_80278DF4(r2)
    mr r3, r23
    mr r4, r18
    mr r5, r20
    li r6, 0x2
    bl fn_80102A28
    b lbl_8005EF80
lbl_8005EF60:
    rlwinm. r0, r3, 0, 5, 5
    beq lbl_8005EF80
    lfs f1, lbl_80278DD0(r2)
    mr r3, r23
    mr r4, r18
    mr r5, r20
    li r6, 0x4
    bl fn_80102A28
lbl_8005EF80:
    lwz r8, 0xf0(r16)
    mr r4, r23
    lwz r9, 0xf4(r16)
    mr r5, r18
    mr r6, r20
    mr r7, r31
    li r3, 0x1
    bl fn_8011376C
    b lbl_8005EFD0
lbl_8005EFA4:
    mr r3, r23
    mr r4, r18
    mr r5, r20
    mr r6, r31
    bl fn_8011B47C
    mr r3, r17
    mr r4, r23
    mr r5, r18
    mr r6, r20
    mr r7, r31
    bl fn_8011B094
lbl_8005EFD0:
    lwz r0, 0x10(r17)
    ori r16, r24, 0x2
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_8005EFF0
    lwz r0, 0x14(r17)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8005EFF0
    ori r16, r16, 0x200
lbl_8005EFF0:
    lwz r0, 0x87c(r18)
    ori r24, r24, 0x20
    li r21, 0x2
    ori r0, r0, 0x8
    stw r0, 0x87c(r18)
    lwz r4, 0x128(r18)
    clrrwi. r0, r4, 31
    bne lbl_8005F05C
    rlwinm. r0, r28, 0, 14, 14
    beq lbl_8005F05C
    andis. r0, r28, 0x48
    beq lbl_8005F02C
    oris r26, r26, 0x8
    ori r26, r26, 0x800
    b lbl_8005F05C
lbl_8005F02C:
    rlwinm. r0, r4, 0, 20, 20
    bne lbl_8005F040
    lwz r0, 0x12c(r18)
    rlwinm. r0, r0, 0, 13, 13
    beq lbl_8005F05C
lbl_8005F040:
    rlwinm. r0, r28, 0, 5, 5
    beq lbl_8005F050
    oris r26, r26, 0x8
    ori r26, r26, 0x4000
lbl_8005F050:
    rlwinm. r0, r28, 0, 15, 15
    beq lbl_8005F05C
    oris r26, r26, 0x808
lbl_8005F05C:
    rlwinm. r0, r26, 0, 11, 11
    beq lbl_8005F070
    lis r3, 0xf800
    subi r0, r3, 0x6481
    and r26, r26, r0
lbl_8005F070:
    rlwinm. r0, r4, 0, 9, 9
    beq lbl_8005F084
    rlwinm. r0, r28, 0, 30, 30
    beq lbl_8005F084
    stw r23, 0x954(r18)
lbl_8005F084:
    lwz r0, 0x14(r17)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_8005F164
    lfs f1, 0x19c(r23)
    addi r3, r1, 0x8
    lfs f0, 0x0(r20)
    fsubs f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x1a0(r23)
    lfs f0, 0x4(r20)
    fsubs f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0x1a4(r23)
    lfs f0, 0x8(r20)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    bl PSVECMag
    lfs f0, lbl_80278D70(r2)
    fcmpu cr0, f0, f1
    beq lbl_8005F104
    lfs f0, lbl_80278D74(r2)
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
    b lbl_8005F148
lbl_8005F104:
    lfs f1, 0x8(r1)
    addi r3, r1, 0x8
    lfs f0, lbl_80278DF8(r2)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    bl PSVECMag
    lfs f0, lbl_80278D74(r2)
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
lbl_8005F148:
    lfs f0, 0x10(r1)
    lfs f1, 0x8(r1)
    fneg f2, f0
    bl MATH_atan2
    slwi r0, r3, 16
    srawi r0, r0, 16
    stw r0, 0x1f0(r18)
lbl_8005F164:
    rlwinm. r0, r28, 0, 2, 2
    beq lbl_8005F178
    rlwinm. r0, r29, 0, 5, 5
    beq lbl_8005F178
    ori r26, r26, 0x8000
lbl_8005F178:
    stw r26, 0x140(r18)
    lis r3, lbl_802261D8@ha
    addi r4, r3, lbl_802261D8@l
    mr r3, r19
    stw r25, 0x144(r18)
    lwz r0, 0x12c(r18)
    rlwinm r0, r0, 0, 7, 4
    or r0, r0, r29
    stw r0, 0x12c(r18)
    lwz r0, 0x10(r17)
    or r0, r0, r16
    stw r0, 0x10(r17)
    lwz r0, 0x12c(r18)
    or r0, r0, r24
    stw r0, 0x12c(r18)
    lwz r0, 0x87c(r23)
    or r0, r0, r21
    stw r0, 0x87c(r23)
    stw r23, 0x95c(r18)
    lwz r4, 0x221c(r4)
    stw r23, 0x38(r4)
    lmw r16, 0x30(r1)
    lwz r0, 0x74(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}

asm void fn_8005F1E0() {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    stw r0, 0x84(r1)
    stmw r21, 0x54(r1)
    mr r21, r3
    mr r22, r4
    mr r23, r5
    li r31, 0x0
    lwz r3, 0x128(r4)
    lwz r24, 0x6c(r21)
    rlwinm. r0, r3, 0, 13, 13
    bne lbl_8005F22C
    rlwinm. r0, r3, 0, 14, 15
    beq lbl_8005F230
    rlwinm. r0, r3, 0, 4, 4
    bne lbl_8005F230
    lwz r0, 0x12c(r22)
    rlwinm. r0, r0, 0, 24, 24
    bne lbl_8005F230
lbl_8005F22C:
    li r31, 0x1
lbl_8005F230:
    lwz r0, 0x0(r21)
    lis r3, lbl_80228F28@ha
    lfs f0, lbl_80278D70(r2)
    addi r3, r3, lbl_80228F28@l
    rlwinm r27, r0, 0, 19, 19
    li r28, 0x0
    stfs f0, 0xc(r23)
    addi r29, r3, 0x18
    li r30, 0x0
    b lbl_8005F714
lbl_8005F258:
    lwz r0, 0x3c(r3)
    add r26, r0, r30
    lwz r0, 0x0(r26)
    clrlwi. r0, r0, 30
    bne lbl_8005F70C
    cmpwi r28, 0x1
    beq lbl_8005F31C
    cmpwi r28, 0x0
    beq lbl_8005F31C
    lwz r0, 0x10(r21)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_8005F2C4
    mr r4, r28
    mr r7, r29
    li r5, 0x1000
    li r6, 0x0
    bl fn_8006B4C4
    cmpwi r3, 0x0
    beq lbl_8005F2C4
    lwz r0, 0x10(r21)
    ori r0, r0, 0x80
    stw r0, 0x10(r21)
    lwz r0, 0x10(r21)
    rlwinm. r0, r0, 0, 16, 16
    bne lbl_8005F2C4
    li r3, 0x0
    b lbl_8005F728
lbl_8005F2C4:
    lwz r0, 0x10(r21)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_8005F31C
    lwz r0, 0x0(r26)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_8005F31C
    lwz r3, 0x58(r21)
    mr r4, r28
    mr r7, r29
    li r5, 0x2
    li r6, 0x0
    bl fn_8006B4C4
    cmpwi r3, 0x0
    beq lbl_8005F31C
    lwz r0, 0x10(r21)
    ori r0, r0, 0x8
    stw r0, 0x10(r21)
    lwz r0, 0x10(r21)
    rlwinm. r0, r0, 0, 16, 16
    bne lbl_8005F31C
    li r3, 0x0
    b lbl_8005F728
lbl_8005F31C:
    lwz r0, 0x10(r21)
    extrwi. r25, r0, 1, 26
    beq lbl_8005F440
    rlwinm. r0, r0, 0, 16, 16
    bne lbl_8005F440
    lwz r3, 0x128(r22)
    andis. r0, r3, 0x10c0
    beq lbl_8005F3B4
    lwz r0, 0x14c(r22)
    rlwinm. r0, r0, 0, 28, 29
    beq lbl_8005F3B4
    lwz r3, 0x16c(r22)
    mr r5, r26
    lwz r4, 0x58(r21)
    bl fn_8006AE58
    cmpwi r3, 0x0
    beq lbl_8005F440
    lwz r0, 0x14c(r22)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_8005F37C
    lwz r0, 0x10(r21)
    ori r0, r0, 0x4000
    stw r0, 0x10(r21)
    b lbl_8005F388
lbl_8005F37C:
    lwz r0, 0x10(r21)
    ori r0, r0, 0x200
    stw r0, 0x10(r21)
lbl_8005F388:
    lwz r0, 0x10(r21)
    li r3, 0x0
    ori r0, r0, 0x1000
    stw r0, 0x10(r21)
    lwz r0, 0x12c(r22)
    ori r0, r0, 0x20
    stw r0, 0x12c(r22)
    lwz r0, 0x87c(r22)
    ori r0, r0, 0x2
    stw r0, 0x87c(r22)
    b lbl_8005F728
lbl_8005F3B4:
    clrrwi. r0, r3, 31
    beq lbl_8005F440
    lwz r0, 0x138(r22)
    rlwinm. r0, r0, 0, 3, 3
    bne lbl_8005F3D4
    lwz r0, 0x14c(r22)
    rlwinm. r0, r0, 0, 28, 29
    beq lbl_8005F440
lbl_8005F3D4:
    lwz r0, 0x15c(r22)
    cmpwi r0, -0x1
    beq lbl_8005F440
    lwz r0, 0x2bc(r22)
    cmpwi r0, 0x0
    beq lbl_8005F440
    lwz r3, 0x168(r22)
    mr r5, r26
    lwz r4, 0x58(r21)
    bl fn_8006AE58
    cmpwi r3, 0x0
    beq lbl_8005F440
    lwz r0, 0x14c(r22)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_8005F420
    lwz r0, 0x10(r21)
    ori r0, r0, 0x4000
    stw r0, 0x10(r21)
    b lbl_8005F42C
lbl_8005F420:
    lwz r0, 0x10(r21)
    ori r0, r0, 0x200
    stw r0, 0x10(r21)
lbl_8005F42C:
    lwz r0, 0x10(r21)
    li r3, 0x0
    ori r0, r0, 0x1000
    stw r0, 0x10(r21)
    b lbl_8005F728
lbl_8005F440:
    cmpwi r28, 0x1
    beq lbl_8005F70C
    cmplwi r31, 0x0
    beq lbl_8005F458
    cmplwi r27, 0x0
    beq lbl_8005F70C
lbl_8005F458:
    cmpwi r25, 0x0
    beq lbl_8005F70C
    lwz r0, 0x9c(r24)
    rlwinm. r0, r0, 0, 14, 14
    beq lbl_8005F628
    lis r3, 0x4
    lwz r4, 0x12c(r22)
    addi r0, r3, 0x80
    and. r0, r4, r0
    bne lbl_8005F70C
    lwz r0, 0x0(r26)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_8005F4E0
    lwz r3, 0x4(r26)
    addi r4, r26, 0x20
    addi r5, r1, 0x8
    bl PSMTXMultVec
    lfs f4, 0x30(r26)
    lfs f0, 0x2c(r1)
    lfs f3, lbl_80278D88(r2)
    fsubs f2, f0, f4
    lfs f1, 0x30(r1)
    lfs f0, 0x34(r1)
    fmadds f2, f3, f2, f4
    stfs f2, 0x8(r1)
    lfs f2, 0x34(r26)
    fsubs f1, f1, f2
    fmadds f1, f3, f1, f2
    stfs f1, 0xc(r1)
    lfs f1, 0x38(r26)
    fsubs f0, f0, f1
    fmadds f0, f3, f0, f1
    stfs f0, 0x10(r1)
    b lbl_8005F4F0
lbl_8005F4E0:
    lwz r3, 0x4(r26)
    addi r4, r26, 0x20
    addi r5, r1, 0x8
    bl PSMTXMultVec
lbl_8005F4F0:
    lwz r4, 0x110(r22)
    li r3, 0x0
    lfs f6, lbl_80278D88(r2)
    lwz r6, 0x3c(r4)
    lwz r5, 0xeb8(r6)
    lwz r4, 0xa8(r6)
    lfs f12, 0x50(r5)
    lfs f9, 0x50(r4)
    lfs f11, 0x60(r5)
    lfs f8, 0x60(r4)
    fsubs f0, f12, f9
    lfs f10, 0x70(r5)
    lfs f7, 0x70(r4)
    fsubs f1, f11, f8
    fmadds f2, f6, f0, f9
    stfs f9, 0x14(r1)
    fsubs f0, f10, f7
    fmadds f1, f6, f1, f8
    stfs f8, 0x18(r1)
    fmadds f0, f6, f0, f7
    stfs f2, 0x38(r1)
    stfs f1, 0x3c(r1)
    stfs f0, 0x40(r1)
    lwz r4, 0xc9c(r6)
    stfs f7, 0x1c(r1)
    lfs f5, 0x50(r4)
    lfs f4, 0x60(r4)
    lfs f3, 0x70(r4)
    fsubs f2, f5, f9
    fsubs f1, f4, f8
    stfs f12, 0x20(r1)
    fsubs f0, f3, f7
    fmadds f2, f6, f2, f9
    stfs f11, 0x24(r1)
    fmadds f1, f6, f1, f8
    fmadds f0, f6, f0, f7
    stfs f10, 0x28(r1)
    stfs f5, 0x20(r1)
    stfs f4, 0x24(r1)
    stfs f3, 0x28(r1)
    stfs f9, 0x14(r1)
    stfs f8, 0x18(r1)
    stfs f7, 0x1c(r1)
    stfs f2, 0x2c(r1)
    stfs f1, 0x30(r1)
    stfs f0, 0x34(r1)
    bl fn_80062090
    stfs f1, 0x30(r1)
    addi r3, r1, 0x38
    addi r4, r1, 0x8
    stfs f1, 0x3c(r1)
    stfs f1, 0xc(r1)
    bl PSVECDistance
    lfs f0, 0x2c(r26)
    fcmpo cr0, f1, f0
    bge lbl_8005F5F0
    lfs f0, 0x38(r1)
    li r3, 0x4
    stfs f0, 0x0(r23)
    lfs f0, 0x3c(r1)
    stfs f0, 0x4(r23)
    lfs f0, 0x40(r1)
    stfs f0, 0x8(r23)
    b lbl_8005F728
lbl_8005F5F0:
    addi r3, r1, 0x2c
    addi r4, r1, 0x8
    bl PSVECDistance
    lfs f0, 0x2c(r26)
    fcmpo cr0, f1, f0
    bge lbl_8005F70C
    lfs f0, 0x2c(r1)
    li r3, 0x4
    stfs f0, 0x0(r23)
    lfs f0, 0x30(r1)
    stfs f0, 0x4(r23)
    lfs f0, 0x34(r1)
    stfs f0, 0x8(r23)
    b lbl_8005F728
lbl_8005F628:
    lwz r3, 0x16c(r22)
    mr r5, r26
    lwz r4, 0x58(r21)
    bl fn_8006B114
    cmpwi r3, 0x0
    beq lbl_8005F70C
    lwz r0, 0x0(r26)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_8005F6A0
    lwz r3, 0x4(r26)
    addi r4, r26, 0x20
    addi r5, r1, 0x2c
    bl PSMTXMultVec
    lfs f4, 0x30(r26)
    lfs f0, 0x2c(r1)
    lfs f3, lbl_80278D88(r2)
    fsubs f2, f0, f4
    lfs f1, 0x30(r1)
    lfs f0, 0x34(r1)
    fmadds f2, f3, f2, f4
    stfs f2, 0x2c(r1)
    lfs f2, 0x34(r26)
    fsubs f1, f1, f2
    fmadds f1, f3, f1, f2
    stfs f1, 0x30(r1)
    lfs f1, 0x38(r26)
    fsubs f0, f0, f1
    fmadds f0, f3, f0, f1
    stfs f0, 0x34(r1)
    b lbl_8005F6B0
lbl_8005F6A0:
    lwz r3, 0x4(r26)
    addi r4, r26, 0x20
    addi r5, r1, 0x2c
    bl PSMTXMultVec
lbl_8005F6B0:
    lwz r3, 0x16c(r22)
    addi r4, r1, 0x38
    bl fn_8003CA74
    lfs f3, 0x38(r1)
    li r3, 0x1
    lfs f0, 0x2c(r1)
    lfs f2, lbl_80278D88(r2)
    fsubs f1, f0, f3
    lfs f0, lbl_80278D74(r2)
    fmadds f1, f2, f1, f3
    stfs f1, 0x0(r23)
    lfs f3, 0x3c(r1)
    lfs f1, 0x30(r1)
    fsubs f1, f1, f3
    fmadds f1, f2, f1, f3
    stfs f1, 0x4(r23)
    lfs f3, 0x40(r1)
    lfs f1, 0x34(r1)
    fsubs f1, f1, f3
    fmadds f1, f2, f1, f3
    stfs f1, 0x8(r23)
    stfs f0, 0xc(r23)
    b lbl_8005F728
lbl_8005F70C:
    addi r30, r30, 0x40
    addi r28, r28, 0x1
lbl_8005F714:
    lwz r3, 0x58(r21)
    lwz r0, 0x34(r3)
    cmpw r28, r0
    blt lbl_8005F258
    li r3, 0x0
lbl_8005F728:
    lmw r21, 0x54(r1)
    lwz r0, 0x84(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void fn_8005F73C() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r5, lbl_80228F28@ha
    stw r0, 0x34(r1)
    stmw r26, 0x18(r1)
    mr r26, r3
    addi r3, r5, lbl_80228F28@l
    mr r27, r4
    addi r30, r3, 0x18
    li r29, 0x1
    li r31, 0x40
    b lbl_8005F860
lbl_8005F76C:
    cmpwi r29, 0x1
    beq lbl_8005F858
    cmpwi r29, 0x0
    beq lbl_8005F858
    lwz r0, 0x3c(r3)
    add r28, r0, r31
    lwz r0, 0x0(r28)
    clrlwi. r0, r0, 30
    bne lbl_8005F858
    lwz r0, 0x10(r26)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_8005F7D8
    mr r4, r29
    mr r7, r30
    li r5, 0x1000
    li r6, 0x0
    bl fn_8006B4C4
    cmpwi r3, 0x0
    beq lbl_8005F7D8
    lwz r0, 0x10(r26)
    ori r0, r0, 0x80
    stw r0, 0x10(r26)
    lwz r0, 0x10(r26)
    rlwinm. r0, r0, 0, 16, 16
    bne lbl_8005F7D8
    li r3, 0x0
    b lbl_8005F874
lbl_8005F7D8:
    lwz r0, 0x10(r26)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_8005F858
    lwz r0, 0x0(r28)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_8005F858
    lwz r3, 0x58(r26)
    mr r4, r29
    mr r7, r30
    li r5, 0x2
    li r6, 0x0
    bl fn_8006B4C4
    cmpwi r3, 0x0
    beq lbl_8005F858
    lfs f0, 0x10(r28)
    mr r5, r27
    addi r4, r1, 0x8
    stfs f0, 0x8(r1)
    lfs f0, 0x14(r28)
    stfs f0, 0xc(r1)
    lfs f0, 0x18(r28)
    stfs f0, 0x10(r1)
    lwz r3, 0x4(r28)
    bl PSMTXMultVec
    lwz r0, 0x10(r26)
    ori r0, r0, 0x8
    stw r0, 0x10(r26)
    lwz r0, 0x10(r26)
    rlwinm. r0, r0, 0, 16, 16
    bne lbl_8005F858
    li r3, 0x0
    b lbl_8005F874
lbl_8005F858:
    addi r31, r31, 0x40
    addi r29, r29, 0x1
lbl_8005F860:
    lwz r3, 0x58(r26)
    lwz r0, 0x34(r3)
    cmpw r29, r0
    blt lbl_8005F76C
    li r3, 0x0
lbl_8005F874:
    lmw r26, 0x18(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8005F888() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r5, r4
    stw r0, 0x14(r1)
    lwz r4, 0x60(r3)
    lwz r0, 0x150(r4)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8005F8B0
    li r3, 0x0
    b lbl_8005F900
lbl_8005F8B0:
    lwz r0, 0x150(r5)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8005F8C4
    li r3, 0x0
    b lbl_8005F900
lbl_8005F8C4:
    lwz r0, 0x868(r5)
    cmpwi r0, 0x0
    beq lbl_8005F8D8
    li r3, 0x0
    b lbl_8005F900
lbl_8005F8D8:
    lwz r0, 0x18(r3)
    cmpwi r0, -0x1
    bne lbl_8005F8EC
    li r3, 0x0
    b lbl_8005F900
lbl_8005F8EC:
    lwz r4, 0x2c(r3)
    mr r3, r5
    bl fn_8003C5F8
    cntlzw r0, r3
    srwi r3, r0, 5
lbl_8005F900:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8005F910() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r3, 0x60(r3)
    lwz r0, 0x150(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8005F944
    li r3, 0x0
    b lbl_8005FAD4
lbl_8005F944:
    lwz r0, 0x868(r3)
    cmpwi r0, 0x0
    beq lbl_8005F958
    li r3, 0x0
    b lbl_8005FAD4
lbl_8005F958:
    lwz r0, 0x28(r30)
    cmpwi r0, 0x0
    bne lbl_8005F96C
    li r3, 0x0
    b lbl_8005FAD4
lbl_8005F96C:
    lwz r0, 0x18(r30)
    cmpwi r0, -0x1
    bne lbl_8005F980
    li r3, 0x0
    b lbl_8005FAD4
lbl_8005F980:
    lwz r4, 0x2c(r30)
    mr r3, r31
    bl fn_8003C5F8
    cmpwi r3, 0x0
    beq lbl_8005F99C
    li r3, -0x1
    b lbl_8005FAD4
lbl_8005F99C:
    lwz r0, 0x868(r31)
    cmpwi r0, 0x0
    beq lbl_8005F9B0
    li r3, -0x1
    b lbl_8005FAD4
lbl_8005F9B0:
    lwz r0, 0x150(r31)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8005F9C4
    li r3, -0x1
    b lbl_8005FAD4
lbl_8005F9C4:
    lwz r0, 0x160(r31)
    cmpwi r0, -0x1
    bne lbl_8005F9D8
    li r3, -0x1
    b lbl_8005FAD4
lbl_8005F9D8:
    lwz r0, 0x7fc(r31)
    rlwinm. r0, r0, 0, 16, 16
    bne lbl_8005F9F4
    lwz r3, 0x60(r30)
    lwz r0, 0x7fc(r3)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_8005F9FC
lbl_8005F9F4:
    li r3, -0x1
    b lbl_8005FAD4
lbl_8005F9FC:
    li r3, -0x1
    li r4, 0x6
    li r5, 0x8
    bl fn_8002A0F4
    cmpwi r3, 0x0
    beq lbl_8005FA1C
    li r3, -0x1
    b lbl_8005FAD4
lbl_8005FA1C:
    lwz r0, 0x130(r31)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8005FA30
    li r3, -0x1
    b lbl_8005FAD4
lbl_8005FA30:
    lwz r0, 0x854(r31)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_8005FA44
    li r3, -0x1
    b lbl_8005FAD4
lbl_8005FA44:
    lwz r3, 0x60(r30)
    lwz r0, 0x148(r3)
    rlwinm. r0, r0, 0, 16, 16
    bne lbl_8005FA60
    lwz r0, 0x148(r31)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_8005FA68
lbl_8005FA60:
    li r3, -0x1
    b lbl_8005FAD4
lbl_8005FA68:
    lwz r4, 0x0(r30)
    lwz r3, 0x128(r31)
    rlwinm. r0, r4, 0, 24, 24
    beq lbl_8005FA90
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_8005FAD0
    rlwinm. r0, r3, 0, 27, 27
    bne lbl_8005FAD0
    li r3, -0x1
    b lbl_8005FAD4
lbl_8005FA90:
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_8005FAA8
    rlwinm. r0, r3, 0, 17, 17
    beq lbl_8005FAD0
    li r3, -0x1
    b lbl_8005FAD4
lbl_8005FAA8:
    rlwinm. r0, r4, 0, 23, 23
    beq lbl_8005FAD0
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_8005FAC0
    li r3, -0x1
    b lbl_8005FAD4
lbl_8005FAC0:
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_8005FAD0
    li r3, -0x1
    b lbl_8005FAD4
lbl_8005FAD0:
    li r3, 0x1
lbl_8005FAD4:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8005FAEC() {
    nofralloc
    lwz r5, 0x60(r3)
    lwz r0, 0x0(r5)
    addi r6, r5, 0x164
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_8005FB18
    lwz r3, 0x974(r5)
    cmplwi r3, 0x0
    beq lbl_8005FB18
    lwz r3, 0x4(r3)
    lwz r3, 0x0(r3)
    addi r6, r3, 0x164
lbl_8005FB18:
    lwz r0, 0x128(r4)
    li r3, 0x80
    clrrwi. r0, r0, 31
    bne lbl_8005FB34
    lwz r0, 0x140(r4)
    rlwinm. r0, r0, 0, 2, 3
    beqlr
lbl_8005FB34:
    lwz r0, 0x140(r4)
    oris r0, r0, 0x200
    stw r0, 0x140(r4)
    lwz r0, 0x138(r5)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8005FB54
    li r3, 0xa0
    blr
lbl_8005FB54:
    lha r0, 0x0(r6)
    cmpwi r0, 0x0
    bne lbl_8005FB68
    li r3, 0xa0
    blr
lbl_8005FB68:
    li r3, 0x80
    blr
}

asm void fn_8005FB70() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    stw r29, 0x24(r1)
    stw r28, 0x20(r1)
    mr r28, r4
    lwz r0, 0x128(r28)
    lwz r4, 0x6c(r3)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_8005FBB0
    lwz r0, 0x140(r28)
    li r30, 0x0
    andis. r31, r0, 0xb100
    b lbl_8005FBBC
lbl_8005FBB0:
    lwz r0, 0x140(r28)
    li r30, 0x0
    andis. r31, r0, 0xb000
lbl_8005FBBC:
    lwz r0, 0x9c(r4)
    lwz r29, 0x1b0(r28)
    rlwinm. r0, r0, 0, 13, 13
    beq lbl_8005FC0C
    lfs f1, 0x100(r4)
    addi r3, r1, 0x8
    lfs f0, 0x19c(r28)
    fsubs f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x104(r4)
    lfs f0, 0x1a0(r28)
    fsubs f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0x108(r4)
    lfs f0, 0x1a4(r28)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    bl fn_80042254
    mr r6, r3
    b lbl_8005FCCC
lbl_8005FC0C:
    lwz r4, 0xf4(r4)
    lwz r0, 0x24(r3)
    add. r0, r4, r0
    bne lbl_8005FC2C
    lwz r4, 0x30(r3)
    lwz r0, 0x34(r3)
    add r6, r4, r0
    b lbl_8005FCCC
lbl_8005FC2C:
    lwz r0, 0x12c(r28)
    lwz r5, 0x30(r3)
    lwz r4, 0x1c(r3)
    rlwinm. r0, r0, 0, 9, 9
    add r6, r5, r4
    beq lbl_8005FC8C
    subf r4, r6, r29
    addi r0, r4, -0x8000
    slwi r0, r0, 16
    srawi r0, r0, 16
    srawi r4, r0, 31
    xor r0, r4, r0
    subf r0, r4, r0
    cmpwi r0, 0x4000
    bge lbl_8005FCCC
    lwz r4, 0x34(r3)
    srawi r3, r4, 31
    xor r0, r3, r4
    subf r0, r3, r0
    cmpwi r0, 0x4000
    ble lbl_8005FCCC
    add r6, r5, r4
    oris r31, r31, 0x80
    b lbl_8005FCCC
lbl_8005FC8C:
    subf r4, r6, r29
    addi r0, r4, -0x8000
    slwi r0, r0, 16
    srawi r0, r0, 16
    srawi r4, r0, 31
    xor r0, r4, r0
    subf r0, r4, r0
    cmpwi r0, 0x4000
    ble lbl_8005FCCC
    lwz r4, 0x34(r3)
    srawi r3, r4, 31
    xor r0, r3, r4
    subf r0, r3, r0
    cmpwi r0, 0x4000
    ble lbl_8005FCCC
    add r6, r5, r4
lbl_8005FCCC:
    subf r3, r6, r29
    ori r4, r31, 0x8
    addi r0, r3, -0x8000
    slwi r0, r0, 16
    srawi. r5, r0, 16
    bge lbl_8005FCE8
    ori r4, r31, 0x4
lbl_8005FCE8:
    srawi r3, r5, 31
    mr r31, r4
    xor r0, r3, r5
    subf r0, r3, r0
    cmpwi r0, 0x1555
    bge lbl_8005FD08
    ori r31, r4, 0x1
    b lbl_8005FD20
lbl_8005FD08:
    srawi r3, r5, 31
    xor r0, r3, r5
    subf r0, r3, r0
    cmpwi r0, 0x4e38
    ble lbl_8005FD20
    ori r31, r4, 0x2
lbl_8005FD20:
    stw r31, 0x140(r28)
    mr r3, r31
    stw r30, 0x144(r28)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    lwz r28, 0x20(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8005FD4C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r7, r3
    lis r3, lbl_80201350@ha
    stw r0, 0x14(r1)
    addi r3, r3, lbl_80201350@l
    lwz r4, 0x7fc(r7)
    lha r5, 0x800(r7)
    lha r6, 0x802(r7)
    lwz r7, 0x2f8(r7)
    crclr 6
    bl GLIB_DPrintf
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8005FD8C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r6, r3
    lis r3, lbl_8020136C@ha
    stw r0, 0x14(r1)
    addi r3, r3, lbl_8020136C@l
    lwz r4, 0x80c(r6)
    lha r5, 0x810(r6)
    lha r6, 0x812(r6)
    crclr 6
    bl GLIB_DPrintf
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8005FDC8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r6, r3
    lis r3, lbl_80201384@ha
    stw r0, 0x14(r1)
    addi r3, r3, lbl_80201384@l
    lwz r4, 0x550(r6)
    lha r5, 0x554(r6)
    lha r6, 0x556(r6)
    crclr 6
    bl GLIB_DPrintf
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8005FE04() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stmw r22, 0x18(r1)
    mr r22, r3
    addi r23, r22, 0x3cc
    lwz r0, 0x128(r3)
    lwz r24, 0x54c(r3)
    clrrwi. r0, r0, 30
    bne lbl_8005FE38
    lwz r0, 0x130(r22)
    rlwinm r0, r0, 0, 22, 20
    stw r0, 0x130(r22)
lbl_8005FE38:
    lwz r0, 0x7fc(r22)
    rlwinm. r0, r0, 0, 16, 16
    bne lbl_80060A64
    lwz r0, 0x148(r22)
    rlwinm. r0, r0, 0, 8, 9
    bne lbl_80060A64
    cmplwi r24, 0x0
    beq lbl_80060A64
    lwz r0, 0x40(r22)
    cmplwi r0, 0x0
    beq lbl_80060A64
    lwz r0, 0x128(r22)
    rlwinm. r0, r0, 0, 16, 16
    bne lbl_80060A64
    lis r6, lbl_8022342C@ha
    lis r5, lbl_802261C8@ha
    lis r4, lbl_802261D8@ha
    lis r3, lbl_802231E8@ha
    addi r28, r6, lbl_8022342C@l
    addi r29, r5, lbl_802261C8@l
    addi r30, r4, lbl_802261D8@l
    addi r31, r3, lbl_802231E8@l
    li r26, 0x0
lbl_8005FE94:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    beq lbl_80060A64
    rlwinm. r0, r0, 0, 11, 11
    beq lbl_8005FEB4
    lwz r0, 0xc64(r28)
    cmpwi r0, 0x0
    beq lbl_80060A50
lbl_8005FEB4:
    lha r3, 0x0(r23)
    subic. r0, r3, 0x1
    bge lbl_8005FEC4
    li r0, 0x0
lbl_8005FEC4:
    mulli r0, r0, 0xa
    lwz r5, 0x10(r24)
    lwz r4, 0x38(r22)
    add. r5, r5, r0
    beq lbl_8005FEE8
    lwz r4, 0x1c(r4)
    lwz r0, 0x5c(r4)
    add r27, r0, r5
    b lbl_8005FEEC
lbl_8005FEE8:
    li r27, 0x0
lbl_8005FEEC:
    lha r0, 0x4(r27)
    cmpwi r0, 0x65
    beq lbl_80060434
    bge lbl_8005FF5C
    cmpwi r0, 0x6
    beq lbl_80060390
    bge lbl_8005FF34
    cmpwi r0, 0x2
    beq lbl_80060370
    bge lbl_8005FF24
    cmpwi r0, 0x0
    beq lbl_8005FFB8
    bge lbl_80060368
    b lbl_80060910
lbl_8005FF24:
    cmpwi r0, 0x4
    beq lbl_80060380
    bge lbl_80060388
    b lbl_80060378
lbl_8005FF34:
    cmpwi r0, 0xa
    beq lbl_800603F4
    bge lbl_8005FF50
    cmpwi r0, 0x8
    beq lbl_800603C0
    bge lbl_800603D8
    b lbl_800603A8
lbl_8005FF50:
    cmpwi r0, 0x64
    bge lbl_800603FC
    b lbl_80060910
lbl_8005FF5C:
    cmpwi r0, 0x6c
    beq lbl_800606EC
    bge lbl_8005FF90
    cmpwi r0, 0x69
    beq lbl_800604EC
    bge lbl_8005FF84
    cmpwi r0, 0x67
    beq lbl_80060494
    bge lbl_800604BC
    b lbl_8006045C
lbl_8005FF84:
    cmpwi r0, 0x6b
    bge lbl_80060678
    b lbl_800605B0
lbl_8005FF90:
    cmpwi r0, 0x70
    beq lbl_80060870
    bge lbl_8005FFAC
    cmpwi r0, 0x6e
    beq lbl_800607B4
    bge lbl_80060828
    b lbl_80060718
lbl_8005FFAC:
    cmpwi r0, 0x72
    bge lbl_80060910
    b lbl_800608D8
lbl_8005FFB8:
    li r0, 0x0
    sth r0, 0x0(r23)
    lwz r0, 0x0(r24)
    rlwinm. r0, r0, 0, 12, 12
    beq lbl_8005FFD8
    lwz r0, 0x154(r22)
    rlwinm. r0, r0, 0, 9, 9
    bne lbl_80060A50
lbl_8005FFD8:
    lwz r0, 0x550(r22)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_8005FFEC
    mr r3, r22
    bl fn_80060ABC
lbl_8005FFEC:
    lwz r0, 0x0(r24)
    rlwinm. r3, r0, 0, 24, 24
    beq lbl_80060094
    lwz r3, 0x154(r22)
    rlwinm. r3, r3, 0, 8, 8
    bne lbl_80060A50
    rlwinm r3, r0, 0, 18, 19
    cmplwi r3, 0x3000
    beq lbl_80060040
    rlwinm. r3, r0, 0, 19, 19
    beq lbl_80060028
    lwz r3, 0x40(r22)
    lwz r3, 0x12c(r3)
    rlwinm. r3, r3, 0, 9, 9
    bne lbl_80060A50
lbl_80060028:
    rlwinm. r3, r0, 0, 18, 18
    beq lbl_80060040
    lwz r3, 0x40(r22)
    lwz r3, 0x12c(r3)
    rlwinm. r3, r3, 0, 9, 9
    beq lbl_80060A50
lbl_80060040:
    lwz r3, 0x128(r22)
    rlwinm. r3, r3, 0, 20, 20
    bne lbl_80060A50
    lwz r3, 0x7fc(r22)
    rlwinm. r3, r3, 0, 16, 16
    bne lbl_80060A50
    lha r3, 0x808(r22)
    cmpw r3, r26
    bge lbl_80060A50
    stw r0, 0x7fc(r22)
    lfd f1, lbl_80278E08(r2)
    lha r0, 0x4(r24)
    sth r0, 0x800(r22)
    lha r0, 0x6(r24)
    sth r0, 0x802(r22)
    lfs f0, 0xc(r24)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x804(r22)
    sth r26, 0x808(r22)
    b lbl_80060A50
lbl_80060094:
    rlwinm. r3, r0, 0, 23, 23
    beq lbl_800600FC
    lwz r3, 0x154(r22)
    rlwinm. r3, r3, 0, 8, 8
    bne lbl_80060A50
    lwz r3, 0x128(r22)
    rlwinm. r3, r3, 0, 20, 20
    beq lbl_80060A50
    lwz r3, 0x7fc(r22)
    rlwinm. r3, r3, 0, 16, 16
    bne lbl_80060A50
    lha r3, 0x808(r22)
    cmpw r3, r26
    bge lbl_80060A50
    stw r0, 0x7fc(r22)
    lfd f1, lbl_80278E08(r2)
    lha r0, 0x4(r24)
    sth r0, 0x800(r22)
    lha r0, 0x6(r24)
    sth r0, 0x802(r22)
    lfs f0, 0xc(r24)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x804(r22)
    sth r26, 0x808(r22)
    b lbl_80060A50
lbl_800600FC:
    rlwinm. r3, r0, 0, 15, 15
    beq lbl_80060304
    lwz r3, 0x154(r22)
    rlwinm. r3, r3, 0, 5, 5
    beq lbl_80060130
    rlwinm. r3, r0, 0, 14, 14
    beq lbl_80060124
    lhz r3, 0x3be(r22)
    rlwinm r3, r3, 0, 29, 29
    b lbl_80060138
lbl_80060124:
    lwz r3, 0x128(r22)
    rlwinm r3, r3, 0, 19, 19
    b lbl_80060138
lbl_80060130:
    lwz r3, 0x128(r22)
    rlwinm r3, r3, 0, 19, 19
lbl_80060138:
    cmpwi r3, 0x0
    beq lbl_80060A50
    lwz r4, 0x128(r22)
    rlwinm. r3, r4, 0, 27, 27
    bne lbl_80060A50
    rlwinm. r3, r0, 0, 14, 14
    beq lbl_800601DC
    andi. r3, r4, 0x2800
    bne lbl_80060A50
    lha r4, 0x810(r22)
    lha r3, 0x4(r24)
    cmpw r4, r3
    bge lbl_80060A50
    stw r0, 0x80c(r22)
    lfd f1, lbl_80278E08(r2)
    lha r0, 0x4(r24)
    sth r0, 0x810(r22)
    lha r0, 0x6(r24)
    sth r0, 0x812(r22)
    lfs f0, 0xc(r24)
    fneg f0, f0
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x814(r22)
    lwz r3, 0x124(r22)
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_800601B8
    lfs f1, 0x814(r22)
    lfs f0, lbl_80278E10(r2)
    fmuls f0, f1, f0
    stfs f0, 0x814(r22)
    b lbl_80060A50
lbl_800601B8:
    rlwinm. r0, r3, 0, 25, 25
    beq lbl_80060A50
    lfs f2, lbl_80278E14(r2)
    lfs f1, 0x814(r22)
    lfs f0, lbl_80278E18(r2)
    fmuls f1, f2, f1
    fmuls f0, f1, f0
    stfs f0, 0x814(r22)
    b lbl_80060A50
lbl_800601DC:
    rlwinm. r3, r0, 0, 13, 13
    beq lbl_8006027C
    rlwinm. r3, r4, 0, 18, 18
    beq lbl_80060A50
    lis r3, 0x8000
    addi r3, r3, 0x10
    and. r3, r4, r3
    bne lbl_80060A50
    lha r4, 0x810(r22)
    lha r3, 0x4(r24)
    cmpw r4, r3
    bge lbl_80060A50
    stw r0, 0x80c(r22)
    lfd f1, lbl_80278E08(r2)
    lha r0, 0x4(r24)
    sth r0, 0x810(r22)
    lha r0, 0x6(r24)
    sth r0, 0x812(r22)
    lfs f0, 0xc(r24)
    fneg f0, f0
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x814(r22)
    lwz r3, 0x124(r22)
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_80060258
    lfs f1, 0x814(r22)
    lfs f0, lbl_80278E10(r2)
    fmuls f0, f1, f0
    stfs f0, 0x814(r22)
    b lbl_80060A50
lbl_80060258:
    rlwinm. r0, r3, 0, 25, 25
    beq lbl_80060A50
    lfs f2, lbl_80278E14(r2)
    lfs f1, 0x814(r22)
    lfs f0, lbl_80278E18(r2)
    fmuls f1, f2, f1
    fmuls f0, f1, f0
    stfs f0, 0x814(r22)
    b lbl_80060A50
lbl_8006027C:
    rlwinm. r3, r4, 0, 20, 20
    beq lbl_80060A50
    lha r4, 0x810(r22)
    lha r3, 0x4(r24)
    cmpw r4, r3
    bge lbl_80060A50
    stw r0, 0x80c(r22)
    lfd f1, lbl_80278E08(r2)
    lha r0, 0x4(r24)
    sth r0, 0x810(r22)
    lha r0, 0x6(r24)
    sth r0, 0x812(r22)
    lfs f0, 0xc(r24)
    fneg f0, f0
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x814(r22)
    lwz r3, 0x124(r22)
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_800602E0
    lfs f1, 0x814(r22)
    lfs f0, lbl_80278E10(r2)
    fmuls f0, f1, f0
    stfs f0, 0x814(r22)
    b lbl_80060A50
lbl_800602E0:
    rlwinm. r0, r3, 0, 25, 25
    beq lbl_80060A50
    lfs f2, lbl_80278E14(r2)
    lfs f1, 0x814(r22)
    lfs f0, lbl_80278E18(r2)
    fmuls f1, f2, f1
    fmuls f0, f1, f0
    stfs f0, 0x814(r22)
    b lbl_80060A50
lbl_80060304:
    rlwinm. r3, r0, 0, 8, 8
    beq lbl_8006032C
    stw r0, 0x550(r22)
    li r0, 0x0
    mr r3, r22
    lha r4, 0x4(r24)
    sth r4, 0x554(r22)
    sth r0, 0x556(r22)
    bl fn_80060AA0
    b lbl_80060A50
lbl_8006032C:
    lha r4, 0x554(r22)
    lha r3, 0x4(r24)
    cmpw r4, r3
    blt lbl_80060348
    lwz r3, 0x550(r22)
    cmplw r3, r0
    beq lbl_80060A50
lbl_80060348:
    stw r0, 0x550(r22)
    mr r3, r22
    lha r0, 0x4(r24)
    sth r0, 0x554(r22)
    lha r0, 0x6(r24)
    sth r0, 0x556(r22)
    bl fn_80060AA0
    b lbl_80060A50
lbl_80060368:
    lhz r25, 0x3be(r22)
    b lbl_80060910
lbl_80060370:
    lhz r25, 0x3c0(r22)
    b lbl_80060910
lbl_80060378:
    lhz r25, 0x3c6(r22)
    b lbl_80060910
lbl_80060380:
    lhz r25, 0x3ca(r22)
    b lbl_80060910
lbl_80060388:
    lhz r25, 0x3c8(r22)
    b lbl_80060910
lbl_80060390:
    lhz r0, 0x3c0(r22)
    lhz r4, 0x3be(r22)
    andi. r0, r0, 0x2270
    rlwimi r0, r4, 0, 28, 31
    clrlwi r25, r0, 16
    b lbl_80060910
lbl_800603A8:
    lhz r0, 0x3c0(r22)
    lhz r4, 0x3be(r22)
    andi. r0, r0, 0x2270
    rlwimi r0, r4, 0, 28, 31
    clrlwi r25, r0, 16
    b lbl_80060A00
lbl_800603C0:
    lhz r0, 0x3c6(r22)
    lhz r4, 0x3be(r22)
    andi. r0, r0, 0x2270
    rlwimi r0, r4, 0, 28, 31
    clrlwi r25, r0, 16
    b lbl_80060910
lbl_800603D8:
    lhz r4, 0x3be(r22)
    lhz r0, 0x3c0(r22)
    andi. r4, r4, 0x4f
    andi. r0, r0, 0x230
    or r0, r4, r0
    clrlwi r25, r0, 16
    b lbl_80060910
lbl_800603F4:
    lhz r25, 0x3c4(r22)
    b lbl_80060910
lbl_800603FC:
    lwz r3, 0x28c(r22)
    lha r0, 0x2(r27)
    cmpw r3, r0
    bge lbl_80060418
    lwz r0, 0x854(r22)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_80060428
lbl_80060418:
    lha r3, 0x0(r23)
    addi r0, r3, 0x1
    sth r0, 0x0(r23)
    b lbl_8005FEB4
lbl_80060428:
    li r0, 0x0
    sth r0, 0x0(r23)
    b lbl_80060A50
lbl_80060434:
    lwz r0, 0x854(r22)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_80060450
    lha r3, 0x0(r23)
    addi r0, r3, 0x1
    sth r0, 0x0(r23)
    b lbl_8005FEB4
lbl_80060450:
    li r0, 0x0
    sth r0, 0x0(r23)
    b lbl_80060A50
lbl_8006045C:
    lwz r3, 0x28c(r22)
    lha r0, 0x2(r27)
    cmpw r3, r0
    blt lbl_80060488
    lwz r0, 0x854(r22)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_80060488
    lha r3, 0x0(r23)
    addi r0, r3, 0x1
    sth r0, 0x0(r23)
    b lbl_8005FEB4
lbl_80060488:
    li r0, 0x0
    sth r0, 0x0(r23)
    b lbl_80060A50
lbl_80060494:
    lwz r0, 0x854(r22)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_800604B0
    lha r3, 0x0(r23)
    addi r0, r3, 0x1
    sth r0, 0x0(r23)
    b lbl_8005FEB4
lbl_800604B0:
    li r0, 0x0
    sth r0, 0x0(r23)
    b lbl_80060A50
lbl_800604BC:
    lwz r3, 0x970(r22)
    bl fn_8002B664
    lha r0, 0x2(r27)
    cmpw r3, r0
    blt lbl_800604E0
    lha r3, 0x0(r23)
    addi r0, r3, 0x1
    sth r0, 0x0(r23)
    b lbl_8005FEB4
lbl_800604E0:
    li r0, 0x0
    sth r0, 0x0(r23)
    b lbl_80060A50
lbl_800604EC:
    lis r3, lbl_802261C8@ha
    lwz r0, lbl_802261C8@l(r3)
    cmplwi r0, 0x0
    beq lbl_80060520
    lwz r0, 0x4(r29)
    cmplwi r0, 0x0
    beq lbl_80060520
    lwz r0, 0x8(r29)
    cmplwi r0, 0x0
    beq lbl_80060520
    lwz r0, 0xc(r29)
    cmplwi r0, 0x0
    bne lbl_8006052C
lbl_80060520:
    li r0, 0x0
    sth r0, 0x0(r23)
    b lbl_80060A50
lbl_8006052C:
    lwz r3, 0x970(r22)
    li r6, 0x0
    lwz r4, 0xc(r3)
    b lbl_80060580
lbl_8006053C:
    lwz r5, 0x0(r4)
    lwz r3, 0x0(r5)
    rlwinm. r0, r3, 0, 27, 27
    bne lbl_8006057C
    rlwinm. r0, r3, 0, 7, 7
    beq lbl_8006055C
    lwz r4, 0xc(r4)
    b lbl_80060580
lbl_8006055C:
    lwz r3, 0x28c(r5)
    lha r0, 0x2(r27)
    cmpw r3, r0
    bge lbl_80060578
    lwz r0, 0x854(r5)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_8006057C
lbl_80060578:
    addi r6, r6, 0x1
lbl_8006057C:
    lwz r4, 0xc(r4)
lbl_80060580:
    cmplwi r4, 0x0
    bne lbl_8006053C
    lha r0, 0x0(r27)
    cmpw r6, r0
    blt lbl_800605A4
    lha r3, 0x0(r23)
    addi r0, r3, 0x1
    sth r0, 0x0(r23)
    b lbl_8005FEB4
lbl_800605A4:
    li r0, 0x0
    sth r0, 0x0(r23)
    b lbl_80060A50
lbl_800605B0:
    lha r0, 0x2(r27)
    cmpwi r0, 0x2
    beq lbl_800605CC
    bge lbl_8006066C
    cmpwi r0, 0x1
    bge lbl_80060624
    b lbl_8006066C
lbl_800605CC:
    lwz r0, 0x14(r30)
    cmpwi r0, 0xc
    beq lbl_800605EC
    cmpwi r0, 0xd
    beq lbl_800605EC
    lwz r0, 0x8(r30)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_80060618
lbl_800605EC:
    lwz r0, 0x0(r22)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_80060618
    lwz r3, 0x34(r22)
    lwz r0, 0x94(r3)
    cmpwi r0, 0x2
    bge lbl_80060618
    lha r3, 0x0(r23)
    addi r0, r3, 0x1
    sth r0, 0x0(r23)
    b lbl_8005FEB4
lbl_80060618:
    li r0, 0x0
    sth r0, 0x0(r23)
    b lbl_80060A50
lbl_80060624:
    lwz r0, 0x14(r30)
    cmpwi r0, 0xc
    beq lbl_80060644
    cmpwi r0, 0xd
    beq lbl_80060644
    lwz r0, 0x8(r30)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_80060660
lbl_80060644:
    lwz r0, 0x9e4(r22)
    cmpwi r0, 0x0
    ble lbl_80060660
    lha r3, 0x0(r23)
    addi r0, r3, 0x1
    sth r0, 0x0(r23)
    b lbl_8005FEB4
lbl_80060660:
    li r0, 0x0
    sth r0, 0x0(r23)
    b lbl_80060A50
lbl_8006066C:
    li r0, 0x0
    sth r0, 0x0(r23)
    b lbl_80060A50
lbl_80060678:
    lha r0, 0x0(r27)
    cmpwi r0, 0x1
    beq lbl_800606A0
    bge lbl_800606AC
    cmpwi r0, 0x0
    bge lbl_80060694
    b lbl_800606AC
lbl_80060694:
    lwz r0, 0x854(r22)
    rlwinm r4, r0, 0, 30, 30
    b lbl_800606B8
lbl_800606A0:
    lwz r0, 0x854(r22)
    rlwinm r4, r0, 0, 29, 29
    b lbl_800606B8
lbl_800606AC:
    li r0, 0x0
    sth r0, 0x0(r23)
    b lbl_80060A50
lbl_800606B8:
    neg r3, r4
    lha r0, 0x2(r27)
    andc r3, r3, r4
    srwi r3, r3, 31
    cmpw r3, r0
    bne lbl_800606E0
    lha r3, 0x0(r23)
    addi r0, r3, 0x1
    sth r0, 0x0(r23)
    b lbl_8005FEB4
lbl_800606E0:
    li r0, 0x0
    sth r0, 0x0(r23)
    b lbl_80060A50
lbl_800606EC:
    li r3, 0x0
    bl fn_8004F234
    cmpwi r3, 0x0
    beq lbl_80060708
    li r0, 0x0
    sth r0, 0x0(r23)
    b lbl_80060A50
lbl_80060708:
    lha r3, 0x0(r23)
    addi r0, r3, 0x1
    sth r0, 0x0(r23)
    b lbl_8005FEB4
lbl_80060718:
    lwz r5, 0x27c(r22)
    lis r3, 0x51ec
    lha r4, 0x2(r27)
    subi r6, r3, 0x7ae1
    lha r0, 0x0(r27)
    mullw r3, r5, r4
    cmpwi r0, 0x1
    mulhw r3, r6, r3
    srawi r3, r3, 5
    srwi r4, r3, 31
    add r3, r3, r4
    beq lbl_80060780
    bge lbl_800607A8
    cmpwi r0, 0x0
    bge lbl_80060758
    b lbl_800607A8
lbl_80060758:
    lwz r0, 0x260(r22)
    cmpw r0, r3
    blt lbl_80060774
    lha r3, 0x0(r23)
    addi r0, r3, 0x1
    sth r0, 0x0(r23)
    b lbl_8005FEB4
lbl_80060774:
    li r0, 0x0
    sth r0, 0x0(r23)
    b lbl_80060A50
lbl_80060780:
    lwz r0, 0x260(r22)
    cmpw r0, r3
    bge lbl_8006079C
    lha r3, 0x0(r23)
    addi r0, r3, 0x1
    sth r0, 0x0(r23)
    b lbl_8005FEB4
lbl_8006079C:
    li r0, 0x0
    sth r0, 0x0(r23)
    b lbl_80060A50
lbl_800607A8:
    li r0, 0x0
    sth r0, 0x0(r23)
    b lbl_80060A50
lbl_800607B4:
    lha r0, 0x0(r27)
    cmpwi r0, 0x1
    beq lbl_800607DC
    bge lbl_800607E8
    cmpwi r0, 0x0
    bge lbl_800607D0
    b lbl_800607E8
lbl_800607D0:
    lwz r0, 0x0(r22)
    rlwinm r4, r0, 0, 8, 8
    b lbl_800607F4
lbl_800607DC:
    lwz r0, 0x0(r22)
    rlwinm r4, r0, 0, 7, 7
    b lbl_800607F4
lbl_800607E8:
    li r0, 0x0
    sth r0, 0x0(r23)
    b lbl_80060A50
lbl_800607F4:
    neg r3, r4
    lha r0, 0x2(r27)
    andc r3, r3, r4
    srwi r3, r3, 31
    cmpw r3, r0
    bne lbl_8006081C
    lha r3, 0x0(r23)
    addi r0, r3, 0x1
    sth r0, 0x0(r23)
    b lbl_8005FEB4
lbl_8006081C:
    li r0, 0x0
    sth r0, 0x0(r23)
    b lbl_80060A50
lbl_80060828:
    lha r5, 0x0(r27)
    mr r3, r22
    addi r6, r1, 0x8
    li r4, 0x1
    bl fn_8010C4E8
    neg r4, r3
    lha r0, 0x2(r27)
    andc r3, r4, r3
    srwi r3, r3, 31
    cmpw r3, r0
    bne lbl_80060864
    lha r3, 0x0(r23)
    addi r0, r3, 0x1
    sth r0, 0x0(r23)
    b lbl_8005FEB4
lbl_80060864:
    li r0, 0x0
    sth r0, 0x0(r23)
    b lbl_80060A50
lbl_80060870:
    lwz r0, 0x14(r30)
    cmpwi r0, 0x12
    bne lbl_800608C8
    lha r3, 0x0(r27)
    extsh. r0, r3
    blt lbl_80060894
    lwz r0, 0x84(r30)
    cmpw r0, r3
    bne lbl_800608B8
lbl_80060894:
    lha r3, 0x2(r27)
    extsh. r0, r3
    blt lbl_800608AC
    lha r0, 0x6(r31)
    cmpw r0, r3
    bne lbl_800608B8
lbl_800608AC:
    li r0, 0x0
    sth r0, 0x0(r23)
    b lbl_80060A50
lbl_800608B8:
    lha r3, 0x0(r23)
    addi r0, r3, 0x1
    sth r0, 0x0(r23)
    b lbl_8005FEB4
lbl_800608C8:
    lha r3, 0x0(r23)
    addi r0, r3, 0x1
    sth r0, 0x0(r23)
    b lbl_8005FEB4
lbl_800608D8:
    lha r0, 0x0(r27)
    cmpwi r0, 0x0
    beq lbl_800608E8
    b lbl_80060904
lbl_800608E8:
    lwz r0, 0x128(r22)
    clrrwi. r0, r0, 31
    beq lbl_80060904
    lha r3, 0x0(r23)
    addi r0, r3, 0x1
    sth r0, 0x0(r23)
    b lbl_8005FEB4
lbl_80060904:
    li r0, 0x0
    sth r0, 0x0(r23)
    b lbl_80060A50
lbl_80060910:
    lwz r4, 0x154(r22)
    rlwinm. r0, r4, 0, 11, 11
    beq lbl_80060924
    rlwinm r0, r25, 0, 28, 26
    clrlwi r25, r0, 16
lbl_80060924:
    rlwinm. r0, r4, 0, 10, 10
    beq lbl_80060934
    rlwinm r0, r25, 0, 27, 25
    clrlwi r25, r0, 16
lbl_80060934:
    lwz r0, 0x0(r22)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_80060954
    lwz r0, 0x150(r22)
    rlwinm. r0, r0, 0, 18, 18
    beq lbl_80060954
    rlwinm r0, r25, 0, 28, 25
    clrlwi r25, r0, 16
lbl_80060954:
    lhz r5, 0x8(r27)
    rlwinm. r0, r5, 0, 18, 18
    beq lbl_80060968
    andi. r0, r25, 0x227f
    clrlwi r25, r0, 16
lbl_80060968:
    lhz r0, 0x6(r27)
    clrlwi r4, r25, 16
    and r0, r4, r0
    cmpw r5, r0
    bne lbl_80060A00
    extsh. r0, r3
    bne lbl_800609A0
    lha r3, 0x0(r23)
    li r0, 0x0
    addi r3, r3, 0x1
    sth r3, 0x0(r23)
    sth r0, 0x6(r23)
    sth r0, 0x4(r23)
    sth r0, 0x2(r23)
lbl_800609A0:
    lha r3, 0x2(r23)
    addi r0, r3, 0x1
    sth r0, 0x2(r23)
    lha r3, 0x2(r23)
    lha r0, 0x0(r27)
    cmpw r3, r0
    blt lbl_800609D8
    lha r3, 0x0(r23)
    li r0, 0x0
    addi r3, r3, 0x1
    sth r3, 0x0(r23)
    sth r0, 0x2(r23)
    sth r0, 0x4(r23)
    b lbl_8005FEB4
lbl_800609D8:
    lha r3, 0x6(r23)
    addi r0, r3, 0x1
    sth r0, 0x6(r23)
    lha r3, 0x6(r23)
    lha r0, 0x8(r24)
    cmpw r3, r0
    blt lbl_80060A50
    li r0, 0x0
    sth r0, 0x0(r23)
    b lbl_80060A50
lbl_80060A00:
    extsh. r0, r3
    beq lbl_80060A50
    lha r3, 0x4(r23)
    addi r0, r3, 0x1
    sth r0, 0x4(r23)
    lha r3, 0x4(r23)
    lha r0, 0x2(r27)
    cmpw r3, r0
    blt lbl_80060A2C
    li r0, 0x0
    sth r0, 0x0(r23)
lbl_80060A2C:
    lha r3, 0x6(r23)
    addi r0, r3, 0x1
    sth r0, 0x6(r23)
    lha r3, 0x6(r23)
    lha r0, 0x8(r24)
    cmpw r3, r0
    blt lbl_80060A50
    li r0, 0x0
    sth r0, 0x0(r23)
lbl_80060A50:
    addi r26, r26, 0x1
    addi r24, r24, 0x14
    cmpwi r26, 0x30
    addi r23, r23, 0x8
    blt lbl_8005FE94
lbl_80060A64:
    lmw r22, 0x18(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void set_active_throws() {
    nofralloc
    stw r4, 0x54c(r3)
    blr
}

asm void fn_80060A80() {
    nofralloc
    li r4, 0x0
    li r0, -0x1
    stw r4, 0x80c(r3)
    lfs f0, lbl_80278E1C(r2)
    sth r0, 0x810(r3)
    sth r4, 0x812(r3)
    stfs f0, 0x814(r3)
    blr
}

asm void fn_80060AA0() {
    nofralloc
    li r4, 0x0
    li r0, -0x1
    stw r4, 0x7fc(r3)
    sth r0, 0x800(r3)
    sth r4, 0x802(r3)
    sth r0, 0x808(r3)
    blr
}

asm void fn_80060ABC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r4, r3
    stw r0, 0x14(r1)
    li r0, 0x0
    stw r0, 0x550(r3)
    addi r3, r4, 0x3cc
    sth r0, 0x554(r4)
    sth r0, 0x556(r4)
    bl fn_80060AF4
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80060AF4() {
    nofralloc
    li r0, 0x6
    mtctr r0
lbl_80060AFC:
    li r0, 0x0
    sth r0, 0x0(r3)
    sth r0, 0x2(r3)
    sth r0, 0x4(r3)
    sth r0, 0x6(r3)
    sth r0, 0x8(r3)
    sth r0, 0xa(r3)
    sth r0, 0xc(r3)
    sth r0, 0xe(r3)
    sth r0, 0x10(r3)
    sth r0, 0x12(r3)
    sth r0, 0x14(r3)
    sth r0, 0x16(r3)
    sth r0, 0x18(r3)
    sth r0, 0x1a(r3)
    sth r0, 0x1c(r3)
    sth r0, 0x1e(r3)
    sth r0, 0x20(r3)
    sth r0, 0x22(r3)
    sth r0, 0x24(r3)
    sth r0, 0x26(r3)
    sth r0, 0x28(r3)
    sth r0, 0x2a(r3)
    sth r0, 0x2c(r3)
    sth r0, 0x2e(r3)
    sth r0, 0x30(r3)
    sth r0, 0x32(r3)
    sth r0, 0x34(r3)
    sth r0, 0x36(r3)
    sth r0, 0x38(r3)
    sth r0, 0x3a(r3)
    sth r0, 0x3c(r3)
    sth r0, 0x3e(r3)
    addi r3, r3, 0x40
    bdnz lbl_80060AFC
    blr
}

asm void fn_80060B8C() {
    nofralloc
    stwu r1, -0x30(r1)
    lwz r0, 0x4(r3)
    cmpwi r0, 0x13
    beq lbl_80060BA0
    b lbl_80060CFC
lbl_80060BA0:
    cmpwi r4, 0x1
    beq lbl_80060C1C
    bge lbl_80060CFC
    cmpwi r4, 0x0
    bge lbl_80060BB8
    b lbl_80060CFC
lbl_80060BB8:
    li r0, 0x0
    stw r0, lbl_802770A0(r13)
    lwz r5, 0x10(r3)
    cmplwi r5, 0x0
    beq lbl_80060BEC
    lwz r4, 0x3c(r5)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x0(r4)
    lwz r4, 0x3c(r5)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x20
    stw r0, 0x0(r4)
lbl_80060BEC:
    lwz r4, 0x20(r3)
    cmplwi r4, 0x0
    beq lbl_80060CFC
    lwz r3, 0x3c(r4)
    lwz r0, 0x0(r3)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x0(r3)
    lwz r3, 0x3c(r4)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x20
    stw r0, 0x0(r3)
    b lbl_80060CFC
lbl_80060C1C:
    lwz r4, lbl_802770A0(r13)
    addi r4, r4, 0x1
    cmpwi r4, 0x168
    stw r4, lbl_802770A0(r13)
    blt lbl_80060C38
    subi r0, r4, 0x168
    stw r0, lbl_802770A0(r13)
lbl_80060C38:
    lwz r4, lbl_802770A0(r13)
    lis r0, 0x4330
    lfs f0, lbl_80278E2C(r2)
    xoris r4, r4, 0x8000
    lwz r6, 0x10(r3)
    stw r4, 0x1c(r1)
    lfd f2, lbl_80278E30(r2)
    cmplwi r6, 0x0
    stw r0, 0x18(r1)
    lfs f3, lbl_80278E28(r2)
    lfd f1, 0x18(r1)
    lwz r5, lbl_8027703C(r13)
    fsubs f1, f1, f2
    lfd f2, lbl_80278E20(r2)
    stfs f0, 0x8(r1)
    fmuls f1, f3, f1
    stfs f0, 0x10(r1)
    fctiwz f1, f1
    stfd f1, 0x20(r1)
    lwz r4, 0x24(r1)
    addi r0, r4, 0x2
    rlwinm r0, r0, 0, 16, 29
    lfsx f1, r5, r0
    fmsub f1, f2, f1, f2
    frsp f1, f1
    stfs f1, 0xc(r1)
    beq lbl_80060CC4
    lwz r4, 0x3c(r6)
    stfs f0, 0x80(r4)
    stfs f1, 0x90(r4)
    stfs f0, 0xa0(r4)
    lwz r4, 0x3c(r6)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x40
    stw r0, 0x0(r4)
lbl_80060CC4:
    lwz r4, 0x20(r3)
    cmplwi r4, 0x0
    beq lbl_80060CFC
    lwz r3, 0x3c(r4)
    lfs f0, 0x8(r1)
    lfs f1, 0xc(r1)
    stfs f0, 0x80(r3)
    lfs f0, 0x10(r1)
    stfs f1, 0x90(r3)
    stfs f0, 0xa0(r3)
    lwz r3, 0x3c(r4)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x40
    stw r0, 0x0(r3)
lbl_80060CFC:
    addi r1, r1, 0x30
    blr
}

asm void fn_80060D04() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    li r31, 0x0
    stw r30, 0x18(r1)
    li r30, 0x0
    stw r29, 0x14(r1)
    mr r29, r4
    stw r28, 0x10(r1)
    mr r28, r3
    b lbl_80060D4C
lbl_80060D34:
    lwz r0, 0x3c(r28)
    mr r4, r29
    add r3, r0, r31
    bl fn_80060DAC
    addi r31, r31, 0x10
    addi r30, r30, 0x1
lbl_80060D4C:
    lwz r0, 0x38(r28)
    cmpw r30, r0
    blt lbl_80060D34
    li r30, 0x0
    mr r31, r30
    b lbl_80060D7C
lbl_80060D64:
    lwz r0, 0x44(r28)
    mr r4, r29
    add r3, r0, r31
    bl fn_80060DA8
    addi r31, r31, 0x34
    addi r30, r30, 0x1
lbl_80060D7C:
    lwz r0, 0x40(r28)
    cmpw r30, r0
    blt lbl_80060D64
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80060DA8() {
    nofralloc
    blr
}

asm void fn_80060DAC() {
    nofralloc
    blr
}

asm void fn_80060DB0() {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    stmw r24, 0x50(r1)
    mulli r31, r5, 0xb4
    mr r25, r3
    mr r26, r4
    mr r27, r6
    mr r28, r7
    li r30, 0x0
    li r29, 0x0
    lwz r0, 0x3c(r3)
    add r3, r0, r31
    lwz r24, 0xa8(r3)
    cmplwi r24, 0x0
    beq lbl_80060E30
    bne lbl_80060E04
    la r3, lbl_80278E38(r2)
    li r4, 0x25d
    la r5, lbl_80278E40(r2)
    bl __assert
lbl_80060E04:
    lwz r4, 0x14(r24)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_80060E20
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_80060E20
    li r3, 0x1
lbl_80060E20:
    cmpwi r3, 0x0
    beq lbl_80060E30
    mr r3, r24
    bl HSD_JObjSetupMatrixSub
lbl_80060E30:
    lwz r0, 0x3c(r25)
    addi r5, r1, 0x20
    lwz r6, lbl_802770A8(r13)
    add r3, r0, r31
    lwz r4, 0xa8(r3)
    addi r3, r6, 0x54
    addi r4, r4, 0x44
    bl PSMTXConcat
    lfs f1, 0x4c(r1)
    lfs f0, lbl_80278E2C(r2)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_80060E68
    li r30, 0x1
lbl_80060E68:
    cmpwi r30, 0x0
    bne lbl_80061040
    rlwinm. r0, r28, 0, 27, 27
    beq lbl_80060FB8
    lwz r0, 0x3c(r25)
    lfs f0, lbl_80278E2C(r2)
    add r3, r0, r31
    lwz r3, 0xa8(r3)
    lfs f1, 0x50(r3)
    stfs f1, 0x14(r1)
    fcmpu cr0, f0, f1
    lfs f2, 0x60(r3)
    stfs f2, 0x18(r1)
    lfs f1, 0x70(r3)
    stfs f1, 0x1c(r1)
    bne lbl_80060EC0
    fcmpu cr0, f0, f2
    bne lbl_80060EC0
    fcmpu cr0, f0, f1
    bne lbl_80060EC0
    li r3, 0x0
    b lbl_80061108
lbl_80060EC0:
    li r3, 0x0
    bl fn_80062050
    lfs f1, 0xc(r3)
    li r3, 0x0
    lfs f0, lbl_80278E2C(r2)
    stfs f1, 0x8(r1)
    stfs f0, 0xc(r1)
    bl fn_80062050
    lfs f5, 0x2c(r3)
    addi r3, r1, 0x14
    lfs f0, 0x1c(r1)
    lfs f4, 0x14(r1)
    lfs f3, 0x8(r1)
    fsubs f0, f0, f5
    lfs f2, 0x18(r1)
    lfs f1, 0xc(r1)
    fsubs f3, f4, f3
    stfs f5, 0x10(r1)
    fsubs f1, f2, f1
    stfs f3, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl PSVECMag
    lfs f0, lbl_80278E2C(r2)
    fcmpu cr0, f0, f1
    beq lbl_80060F58
    lfs f0, lbl_80278E48(r2)
    lfs f2, 0x14(r1)
    fdivs f3, f0, f1
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    b lbl_80060F9C
lbl_80060F58:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_80278E4C(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_80278E48(r2)
    lfs f2, 0x14(r1)
    fdivs f3, f0, f1
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
lbl_80060F9C:
    addi r3, r1, 0x14
    bl MATH_vec_zx_atan2
    neg r3, r3
    addi r0, r3, 0x4000
    slwi r0, r0, 16
    srawi r3, r0, 16
    b lbl_80060FF4
lbl_80060FB8:
    lwz r0, 0x3c(r25)
    addi r3, r1, 0x14
    add r4, r0, r31
    lwz r4, 0xa8(r4)
    lfs f0, 0x4c(r4)
    stfs f0, 0x14(r1)
    lfs f0, 0x5c(r4)
    stfs f0, 0x18(r1)
    lfs f0, 0x6c(r4)
    stfs f0, 0x1c(r1)
    bl MATH_vec_zx_atan2
    neg r3, r3
    subi r0, r3, 0x4000
    slwi r0, r0, 16
    srawi r3, r0, 16
lbl_80060FF4:
    lwz r0, lbl_802770AC(r13)
    subf r0, r0, r3
    slwi r0, r0, 16
    srawi r3, r0, 16
    srawi r0, r3, 31
    xor r3, r0, r3
    subf r3, r0, r3
    cmpw r3, r27
    bge lbl_8006101C
    li r29, 0x1
lbl_8006101C:
    clrlwi. r0, r28, 31
    bne lbl_80061040
    lfs f1, lbl_802770A4(r13)
    lfs f0, lbl_80278E50(r2)
    lfs f2, 0x4c(r1)
    fsubs f0, f1, f0
    fcmpo cr0, f2, f0
    bge lbl_80061040
    li r29, 0x0
lbl_80061040:
    cmpwi r30, 0x0
    bne lbl_80061050
    cmpwi r29, 0x0
    beq lbl_800610AC
lbl_80061050:
    lwz r0, 0x3c(r26)
    li r4, 0x10
    add r3, r0, r31
    lwz r3, 0xa8(r3)
    bl HSD_JObjSetFlagsAll
    lwz r0, 0x3c(r25)
    li r4, 0x10
    add r3, r0, r31
    lwz r3, 0xa8(r3)
    bl HSD_JObjClearFlagsAll
    clrlwi. r0, r28, 31
    bne lbl_80061090
    lwz r3, 0x3c(r25)
    lwzx r0, r3, r31
    oris r0, r0, 0x1
    stwx r0, r3, r31
lbl_80061090:
    lwz r3, 0x3c(r25)
    lwz r0, 0x3c(r26)
    lfs f1, lbl_80278E54(r2)
    add r3, r3, r31
    add r4, r0, r31
    bl fn_8006111C
    b lbl_80061104
lbl_800610AC:
    lwz r0, 0x3c(r25)
    li r4, 0x10
    add r3, r0, r31
    lwz r3, 0xa8(r3)
    bl HSD_JObjSetFlagsAll
    lwz r0, 0x3c(r26)
    li r4, 0x10
    add r3, r0, r31
    lwz r3, 0xa8(r3)
    bl HSD_JObjClearFlagsAll
    clrlwi. r0, r28, 31
    bne lbl_800610EC
    lwz r3, 0x3c(r25)
    lwzx r0, r3, r31
    oris r0, r0, 0x2
    stwx r0, r3, r31
lbl_800610EC:
    lwz r3, 0x3c(r25)
    lwz r0, 0x3c(r26)
    lfs f1, lbl_80278E58(r2)
    add r3, r3, r31
    add r4, r0, r31
    bl fn_8006111C
lbl_80061104:
    mr r3, r29
lbl_80061108:
    lmw r24, 0x50(r1)
    lwz r0, 0x74(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}

asm void fn_8006111C() {
    nofralloc
    lwz r3, 0xb0(r3)
    cmplwi r3, 0x0
    beqlr
    beq lbl_80061134
    lwz r5, 0x8(r3)
    b lbl_80061138
lbl_80061134:
    li r5, 0x0
lbl_80061138:
    lwz r3, 0xb0(r4)
    cmplwi r3, 0x0
    beq lbl_8006114C
    lwz r3, 0x8(r3)
    b lbl_80061150
lbl_8006114C:
    li r3, 0x0
lbl_80061150:
    cmplwi r5, 0x0
    beqlr
    lwz r4, 0xc(r5)
    lwz r3, 0xc(r3)
    cmplwi r4, 0x0
    beqlr
    lfs f2, 0xc(r4)
    lfs f0, lbl_80278E48(r2)
    fadds f2, f2, f1
    stfs f2, 0xc(r4)
    lfs f2, 0xc(r3)
    fadds f1, f2, f1
    stfs f1, 0xc(r3)
    lfs f1, 0xc(r4)
    fcmpo cr0, f1, f0
    ble lbl_8006119C
    stfs f0, 0xc(r4)
    stfs f0, 0xc(r3)
    blr
lbl_8006119C:
    lfs f0, lbl_80278E5C(r2)
    fcmpo cr0, f1, f0
    bgelr
    stfs f0, 0xc(r4)
    stfs f0, 0xc(r3)
    blr
}

asm void fn_800611B4() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r26, 0x8(r1)
    mulli r31, r4, 0xb4
    mr r28, r3
    mr r26, r5
    mr r29, r6
    li r30, 0x0
    lwz r0, 0x3c(r3)
    add r3, r0, r31
    lwz r27, 0xa8(r3)
    cmplwi r27, 0x0
    beq lbl_8006122C
    bne lbl_80061200
    la r3, lbl_80278E38(r2)
    li r4, 0x25d
    la r5, lbl_80278E40(r2)
    bl __assert
lbl_80061200:
    lwz r4, 0x14(r27)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_8006121C
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_8006121C
    li r3, 0x1
lbl_8006121C:
    cmpwi r3, 0x0
    beq lbl_8006122C
    mr r3, r27
    bl HSD_JObjSetupMatrixSub
lbl_8006122C:
    addi r0, r26, 0x4000
    lwz r3, lbl_802770AC(r13)
    slwi r0, r0, 16
    srawi r0, r0, 16
    subf r0, r3, r0
    slwi r0, r0, 16
    srawi r3, r0, 16
    srawi r0, r3, 31
    xor r3, r0, r3
    subf r3, r0, r3
    cmpw r3, r29
    bge lbl_80061260
    li r30, 0x1
lbl_80061260:
    cmpwi r30, 0x0
    beq lbl_80061280
    lwz r0, 0x3c(r28)
    li r4, 0x10
    add r3, r0, r31
    lwz r3, 0xa8(r3)
    bl HSD_JObjSetFlagsAll
    b lbl_80061294
lbl_80061280:
    lwz r0, 0x3c(r28)
    li r4, 0x10
    add r3, r0, r31
    lwz r3, 0xa8(r3)
    bl HSD_JObjClearFlagsAll
lbl_80061294:
    mr r3, r30
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800612AC() {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    stmw r27, 0x5c(r1)
    mulli r31, r4, 0xb4
    mr r28, r3
    mr r29, r5
    li r30, 0x0
    lwz r0, 0x3c(r3)
    add r3, r0, r31
    lwz r27, 0xa8(r3)
    cmplwi r27, 0x0
    beq lbl_80061320
    bne lbl_800612F4
    la r3, lbl_80278E38(r2)
    li r4, 0x25d
    la r5, lbl_80278E40(r2)
    bl __assert
lbl_800612F4:
    lwz r4, 0x14(r27)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_80061310
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_80061310
    li r3, 0x1
lbl_80061310:
    cmpwi r3, 0x0
    beq lbl_80061320
    mr r3, r27
    bl HSD_JObjSetupMatrixSub
lbl_80061320:
    lwz r0, 0x3c(r28)
    addi r5, r1, 0x20
    lwz r6, lbl_802770A8(r13)
    add r3, r0, r31
    lwz r4, 0xa8(r3)
    addi r3, r6, 0x54
    addi r4, r4, 0x44
    bl PSMTXConcat
    lfs f1, 0x4c(r1)
    lfs f0, lbl_80278E2C(r2)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_80061358
    li r30, 0x1
lbl_80061358:
    cmpwi r30, 0x0
    bne lbl_800614C4
    lwz r0, 0x3c(r28)
    lfs f0, lbl_80278E2C(r2)
    add r3, r0, r31
    lwz r3, 0xa8(r3)
    lfs f1, 0x50(r3)
    stfs f1, 0x14(r1)
    fcmpu cr0, f0, f1
    lfs f2, 0x60(r3)
    stfs f2, 0x18(r1)
    lfs f1, 0x70(r3)
    stfs f1, 0x1c(r1)
    bne lbl_800613A8
    fcmpu cr0, f0, f2
    bne lbl_800613A8
    fcmpu cr0, f0, f1
    bne lbl_800613A8
    mr r3, r30
    b lbl_800614FC
lbl_800613A8:
    li r3, 0x0
    bl fn_80062050
    lfs f1, 0xc(r3)
    li r3, 0x0
    lfs f0, lbl_80278E2C(r2)
    stfs f1, 0x8(r1)
    stfs f0, 0xc(r1)
    bl fn_80062050
    lfs f5, 0x2c(r3)
    addi r3, r1, 0x14
    lfs f0, 0x1c(r1)
    lfs f4, 0x14(r1)
    lfs f3, 0x8(r1)
    fsubs f0, f0, f5
    lfs f2, 0x18(r1)
    lfs f1, 0xc(r1)
    fsubs f3, f4, f3
    stfs f5, 0x10(r1)
    fsubs f1, f2, f1
    stfs f3, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl PSVECMag
    lfs f0, lbl_80278E2C(r2)
    fcmpu cr0, f0, f1
    beq lbl_80061440
    lfs f0, lbl_80278E48(r2)
    lfs f2, 0x14(r1)
    fdivs f3, f0, f1
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    b lbl_80061484
lbl_80061440:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_80278E4C(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_80278E48(r2)
    lfs f2, 0x14(r1)
    fdivs f3, f0, f1
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
lbl_80061484:
    addi r3, r1, 0x14
    bl MATH_vec_zx_atan2
    neg r3, r3
    lwz r0, lbl_802770AC(r13)
    addi r3, r3, 0x4000
    slwi r3, r3, 16
    srawi r3, r3, 16
    subf r0, r0, r3
    slwi r0, r0, 16
    srawi r3, r0, 16
    srawi r0, r3, 31
    xor r3, r0, r3
    subf r3, r0, r3
    cmpw r3, r29
    bge lbl_800614C4
    li r30, 0x1
lbl_800614C4:
    cmpwi r30, 0x0
    beq lbl_800614E4
    lwz r0, 0x3c(r28)
    li r4, 0x10
    add r3, r0, r31
    lwz r3, 0xa8(r3)
    bl HSD_JObjSetFlagsAll
    b lbl_800614F8
lbl_800614E4:
    lwz r0, 0x3c(r28)
    li r4, 0x10
    add r3, r0, r31
    lwz r3, 0xa8(r3)
    bl HSD_JObjClearFlagsAll
lbl_800614F8:
    mr r3, r30
lbl_800614FC:
    lmw r27, 0x5c(r1)
    lwz r0, 0x74(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}

asm void fn_80061510() {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    stmw r27, 0x5c(r1)
    mulli r27, r4, 0xb4
    mr r29, r3
    mr r30, r5
    li r31, 0x0
    lwz r0, 0x3c(r3)
    add r3, r0, r27
    lwz r28, 0xa8(r3)
    cmplwi r28, 0x0
    beq lbl_80061584
    bne lbl_80061558
    la r3, lbl_80278E38(r2)
    li r4, 0x25d
    la r5, lbl_80278E40(r2)
    bl __assert
lbl_80061558:
    lwz r4, 0x14(r28)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_80061574
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_80061574
    li r3, 0x1
lbl_80061574:
    cmpwi r3, 0x0
    beq lbl_80061584
    mr r3, r28
    bl HSD_JObjSetupMatrixSub
lbl_80061584:
    lwz r0, 0x3c(r29)
    addi r5, r1, 0x20
    lwz r6, lbl_802770A8(r13)
    add r3, r0, r27
    lwz r4, 0xa8(r3)
    addi r3, r6, 0x54
    addi r4, r4, 0x44
    bl PSMTXConcat
    lfs f1, 0x4c(r1)
    lfs f0, lbl_80278E2C(r2)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_800615BC
    li r31, 0x1
lbl_800615BC:
    cmpwi r31, 0x0
    bne lbl_80061728
    lwz r0, 0x3c(r29)
    lfs f0, lbl_80278E2C(r2)
    add r3, r0, r27
    lwz r3, 0xa8(r3)
    lfs f1, 0x50(r3)
    stfs f1, 0x14(r1)
    fcmpu cr0, f0, f1
    lfs f2, 0x60(r3)
    stfs f2, 0x18(r1)
    lfs f1, 0x70(r3)
    stfs f1, 0x1c(r1)
    bne lbl_8006160C
    fcmpu cr0, f0, f2
    bne lbl_8006160C
    fcmpu cr0, f0, f1
    bne lbl_8006160C
    mr r3, r31
    b lbl_80061750
lbl_8006160C:
    li r3, 0x0
    bl fn_80062050
    lfs f1, 0xc(r3)
    li r3, 0x0
    lfs f0, lbl_80278E2C(r2)
    stfs f1, 0x8(r1)
    stfs f0, 0xc(r1)
    bl fn_80062050
    lfs f5, 0x2c(r3)
    addi r3, r1, 0x14
    lfs f0, 0x1c(r1)
    lfs f4, 0x14(r1)
    lfs f3, 0x8(r1)
    fsubs f0, f0, f5
    lfs f2, 0x18(r1)
    lfs f1, 0xc(r1)
    fsubs f3, f4, f3
    stfs f5, 0x10(r1)
    fsubs f1, f2, f1
    stfs f3, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl PSVECMag
    lfs f0, lbl_80278E2C(r2)
    fcmpu cr0, f0, f1
    beq lbl_800616A4
    lfs f0, lbl_80278E48(r2)
    lfs f2, 0x14(r1)
    fdivs f3, f0, f1
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    b lbl_800616E8
lbl_800616A4:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_80278E4C(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_80278E48(r2)
    lfs f2, 0x14(r1)
    fdivs f3, f0, f1
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
lbl_800616E8:
    addi r3, r1, 0x14
    bl MATH_vec_zx_atan2
    neg r3, r3
    lwz r0, lbl_802770AC(r13)
    addi r3, r3, 0x4000
    slwi r3, r3, 16
    srawi r3, r3, 16
    subf r0, r0, r3
    slwi r0, r0, 16
    srawi r3, r0, 16
    srawi r0, r3, 31
    xor r3, r0, r3
    subf r3, r0, r3
    cmpw r3, r30
    bge lbl_80061728
    li r31, 0x1
lbl_80061728:
    cmpwi r31, 0x0
    beq lbl_80061740
    lwz r0, 0x0(r29)
    ori r0, r0, 0x2
    stw r0, 0x0(r29)
    b lbl_8006174C
lbl_80061740:
    lwz r0, 0x0(r29)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x0(r29)
lbl_8006174C:
    mr r3, r31
lbl_80061750:
    lmw r27, 0x5c(r1)
    lwz r0, 0x74(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}

asm void fn_80061764() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stw r31, 0x4c(r1)
    stw r30, 0x48(r1)
    mulli r30, r4, 0xb4
    stw r29, 0x44(r1)
    li r29, 0x0
    stw r28, 0x40(r1)
    mr r28, r3
    lwz r0, 0x3c(r3)
    add r3, r0, r30
    lwz r31, 0xa8(r3)
    cmplwi r31, 0x0
    beq lbl_800617E0
    bne lbl_800617B4
    la r3, lbl_80278E38(r2)
    li r4, 0x25d
    la r5, lbl_80278E40(r2)
    bl __assert
lbl_800617B4:
    lwz r4, 0x14(r31)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_800617D0
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_800617D0
    li r3, 0x1
lbl_800617D0:
    cmpwi r3, 0x0
    beq lbl_800617E0
    mr r3, r31
    bl HSD_JObjSetupMatrixSub
lbl_800617E0:
    lwz r0, 0x3c(r28)
    addi r5, r1, 0x8
    lwz r6, lbl_802770A8(r13)
    add r3, r0, r30
    lwz r4, 0xa8(r3)
    addi r3, r6, 0x54
    addi r4, r4, 0x44
    bl PSMTXConcat
    lfs f1, 0x34(r1)
    lfs f0, lbl_80278E2C(r2)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_80061818
    li r29, 0x1
lbl_80061818:
    cmpwi r29, 0x0
    beq lbl_80061838
    lwz r0, 0x3c(r28)
    li r4, 0x10
    add r3, r0, r30
    lwz r3, 0xa8(r3)
    bl HSD_JObjSetFlagsAll
    b lbl_8006184C
lbl_80061838:
    lwz r0, 0x3c(r28)
    li r4, 0x10
    add r3, r0, r30
    lwz r3, 0xa8(r3)
    bl HSD_JObjClearFlagsAll
lbl_8006184C:
    lwz r0, 0x54(r1)
    mr r3, r29
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    lwz r29, 0x44(r1)
    lwz r28, 0x40(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_80061870() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stw r31, 0x4c(r1)
    li r31, 0x0
    stw r30, 0x48(r1)
    mr r30, r3
    stw r29, 0x44(r1)
    stw r28, 0x40(r1)
    mulli r28, r4, 0xb4
    lwz r0, 0x3c(r3)
    add r3, r0, r28
    lwz r29, 0xa8(r3)
    cmplwi r29, 0x0
    beq lbl_800618EC
    bne lbl_800618C0
    la r3, lbl_80278E38(r2)
    li r4, 0x25d
    la r5, lbl_80278E40(r2)
    bl __assert
lbl_800618C0:
    lwz r4, 0x14(r29)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_800618DC
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_800618DC
    li r3, 0x1
lbl_800618DC:
    cmpwi r3, 0x0
    beq lbl_800618EC
    mr r3, r29
    bl HSD_JObjSetupMatrixSub
lbl_800618EC:
    lwz r0, 0x3c(r30)
    addi r5, r1, 0x8
    lwz r6, lbl_802770A8(r13)
    add r3, r0, r28
    lwz r4, 0xa8(r3)
    addi r3, r6, 0x54
    addi r4, r4, 0x44
    bl PSMTXConcat
    lfs f1, 0x34(r1)
    lfs f0, lbl_80278E2C(r2)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_80061924
    li r31, 0x1
lbl_80061924:
    cmpwi r31, 0x0
    beq lbl_8006193C
    lwz r0, 0x0(r30)
    ori r0, r0, 0x2
    stw r0, 0x0(r30)
    b lbl_80061948
lbl_8006193C:
    lwz r0, 0x0(r30)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x0(r30)
lbl_80061948:
    lwz r0, 0x54(r1)
    mr r3, r31
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    lwz r29, 0x44(r1)
    lwz r28, 0x40(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_8006196C() {
    nofralloc
    blr
}

asm void fn_80061970() {
    nofralloc
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x221c(r3)
    cmplwi r3, 0x0
    bne lbl_8006198C
    li r3, 0x0
    blr
lbl_8006198C:
    lwz r3, 0x3c(r3)
    cmplwi r3, 0x0
    bne lbl_800619A0
    li r3, 0x0
    blr
lbl_800619A0:
    lwz r3, 0x0(r3)
    rlwinm. r0, r3, 0, 26, 26
    bne lbl_800619B4
    li r3, 0x0
    blr
lbl_800619B4:
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_800619C4
    extrwi r3, r3, 1, 14
    blr
lbl_800619C4:
    li r3, 0x1
    blr
}

asm void fn_800619CC() {
    nofralloc
    lwz r6, 0x0(r3)
    rlwinm. r0, r6, 0, 26, 26
    bnelr
    lwz r5, 0x5c(r3)
    cmpwi r5, 0x7d0
    bgelr
    rlwinm. r0, r6, 0, 18, 18
    bne lbl_800619F4
    add r0, r5, r4
    stw r0, 0x5c(r3)
lbl_800619F4:
    lwz r0, 0x5c(r3)
    cmpwi r0, 0x7d0
    bltlr
    lwz r0, 0x0(r3)
    ori r0, r0, 0x20
    stw r0, 0x0(r3)
    blr
}

asm void fn_80061A10() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stmw r25, 0x34(r1)
    mr r28, r3
    mr r29, r4
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 17, 17
    bne lbl_80061DF4
    lwz r3, 0x10(r28)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_80061A58
    addi r4, r1, 0xc
    addi r5, r1, 0x8
    bl fn_80063E0C
    lfs f0, 0xc(r1)
    stfs f0, 0xac(r28)
lbl_80061A58:
    li r3, 0x0
    bl fn_8001D71C
    stw r3, lbl_802770A8(r13)
    li r3, 0x0
    bl fn_8001D6E8
    lis r4, lbl_80222FB0@ha
    stw r3, lbl_802770AC(r13)
    lha r0, lbl_80222FB0@l(r4)
    cmpwi r0, 0x0
    bne lbl_80061B58
    lwz r3, 0x58(r28)
    cmpwi r3, 0x0
    bne lbl_80061B50
    lwz r0, 0x54(r28)
    li r4, 0x0
    li r3, 0x0
    stw r0, 0x58(r28)
    b lbl_80061B40
lbl_80061AA0:
    lwz r0, 0x44(r28)
    add r5, r0, r3
    lwz r0, 0x0(r5)
    clrlwi. r0, r0, 31
    beq lbl_80061B38
    lfs f0, 0x24(r5)
    lfs f2, lbl_80278E60(r2)
    lfd f1, lbl_80278E68(r2)
    fmuls f0, f0, f2
    stfs f0, 0x24(r5)
    lfs f0, 0x28(r5)
    fmuls f0, f0, f2
    stfs f0, 0x28(r5)
    lfs f0, 0x2c(r5)
    fmuls f0, f0, f2
    stfs f0, 0x2c(r5)
    lfs f0, 0x24(r5)
    fabs f0, f0
    frsp f0, f0
    fcmpo cr0, f0, f1
    bge lbl_80061B38
    lfs f0, 0x28(r5)
    fabs f0, f0
    frsp f0, f0
    fcmpo cr0, f0, f1
    bge lbl_80061B38
    lfs f0, 0x2c(r5)
    fabs f0, f0
    frsp f0, f0
    fcmpo cr0, f0, f1
    bge lbl_80061B38
    lwz r0, 0x0(r5)
    lfs f0, lbl_80278E2C(r2)
    clrrwi r0, r0, 1
    stw r0, 0x0(r5)
    stfs f0, 0x24(r5)
    stfs f0, 0x28(r5)
    stfs f0, 0x2c(r5)
lbl_80061B38:
    addi r3, r3, 0x34
    addi r4, r4, 0x1
lbl_80061B40:
    lwz r0, 0x40(r28)
    cmpw r4, r0
    blt lbl_80061AA0
    b lbl_80061B58
lbl_80061B50:
    subi r0, r3, 0x1
    stw r0, 0x58(r28)
lbl_80061B58:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x221c(r3)
    cmplwi r3, 0x0
    bne lbl_80061B74
    lfs f1, lbl_80278E48(r2)
    b lbl_80061B80
lbl_80061B74:
    lwz r3, 0x40(r3)
    mr r4, r29
    bl fn_8001D540
lbl_80061B80:
    li r29, 0x0
    lis r3, lbl_80222FB0@ha
    stfs f1, lbl_802770A4(r13)
    mr r31, r29
    mr r30, r29
    addi r27, r3, lbl_80222FB0@l
    b lbl_80061C20
lbl_80061B9C:
    lwz r4, 0x4c(r28)
    mr r3, r28
    lwz r5, 0x44(r28)
    li r6, 0x0
    lwz r0, 0x3c(r4)
    add r26, r5, r31
    add r25, r0, r30
    lwz r0, 0x0(r25)
    mr r4, r26
    mr r5, r25
    clrrwi r0, r0, 1
    stw r0, 0x0(r25)
    bl fn_800620C8
    lha r0, 0x0(r27)
    cmpwi r0, 0x0
    bne lbl_80061C14
    lha r0, 0xa(r26)
    cmpwi r0, 0x0
    bge lbl_80061C14
    lha r3, 0x20(r26)
    cmpwi r3, 0x0
    ble lbl_80061BFC
    subi r0, r3, 0x1
    sth r0, 0x20(r26)
lbl_80061BFC:
    lha r0, 0x20(r26)
    cmpwi r0, 0x0
    bne lbl_80061C14
    lwz r0, 0x0(r25)
    ori r0, r0, 0x1
    stw r0, 0x0(r25)
lbl_80061C14:
    addi r31, r31, 0x34
    addi r30, r30, 0x40
    addi r29, r29, 0x1
lbl_80061C20:
    lwz r0, 0x40(r28)
    cmpw r29, r0
    blt lbl_80061B9C
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    bne lbl_80061DCC
    lwz r0, 0x0(r28)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_80061DCC
    lwz r0, 0x5c(r28)
    cmpwi r0, 0x7d0
    blt lbl_80061DCC
    lis r3, lbl_802261D8@ha
    li r29, 0x0
    addi r3, r3, lbl_802261D8@l
    li r30, 0x0
    lwz r6, 0x2220(r3)
    lwz r7, 0x2224(r3)
    cmplwi r6, 0x0
    beq lbl_80061DF4
    cmplwi r7, 0x0
    beq lbl_80061DF4
    lwz r4, 0x128(r6)
    andis. r0, r4, 0x4010
    bne lbl_80061CA8
    lwz r3, 0x12c(r6)
    rlwinm. r0, r3, 0, 3, 3
    bne lbl_80061CA4
    rlwinm. r0, r3, 0, 24, 24
    bne lbl_80061CA4
    rlwinm. r0, r4, 0, 16, 16
    beq lbl_80061CA8
lbl_80061CA4:
    li r29, 0x1
lbl_80061CA8:
    lwz r4, 0x128(r7)
    andis. r0, r4, 0x4010
    bne lbl_80061CD4
    lwz r3, 0x12c(r7)
    rlwinm. r0, r3, 0, 3, 3
    bne lbl_80061CD0
    rlwinm. r0, r3, 0, 24, 24
    bne lbl_80061CD0
    rlwinm. r0, r4, 0, 16, 16
    beq lbl_80061CD4
lbl_80061CD0:
    li r30, 0x1
lbl_80061CD4:
    lwz r0, 0x130(r6)
    andis. r0, r0, 0x81
    beq lbl_80061CE4
    li r29, 0x0
lbl_80061CE4:
    lwz r0, 0x130(r7)
    andis. r0, r0, 0x81
    beq lbl_80061CF4
    li r30, 0x0
lbl_80061CF4:
    lwz r0, 0x12c(r6)
    rlwinm. r0, r0, 0, 12, 12
    beq lbl_80061D04
    li r29, 0x0
lbl_80061D04:
    lwz r0, 0x12c(r7)
    rlwinm. r0, r0, 0, 12, 12
    beq lbl_80061D14
    li r30, 0x0
lbl_80061D14:
    lfs f2, 0x19c(r7)
    mr r3, r28
    lfs f0, 0x19c(r6)
    addi r5, r1, 0x10
    lfs f1, lbl_80278E5C(r2)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0x10(r1)
    lfs f2, 0x1a0(r7)
    lfs f0, 0x1a0(r6)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0x14(r1)
    lfs f2, 0x1a4(r7)
    lfs f0, 0x1a4(r6)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0x18(r1)
    lwz r4, 0x14(r28)
    bl fn_80062E50
    cmpwi r29, 0x0
    beq lbl_80061DCC
    cmpwi r30, 0x0
    beq lbl_80061DCC
    lwz r0, 0x0(r28)
    li r3, 0x300
    li r4, 0x306
    li r5, 0x7f00
    ori r0, r0, 0x10
    li r6, 0x0
    stw r0, 0x0(r28)
    li r7, 0x0
    lwz r0, 0x0(r28)
    oris r0, r0, 0x6
    stw r0, 0x0(r28)
    lwz r8, 0x48(r28)
    lwz r8, 0x3c(r8)
    lwz r0, 0x140(r8)
    clrrwi r0, r0, 1
    stw r0, 0x140(r8)
    lwz r8, 0x48(r28)
    lwz r8, 0x3c(r8)
    lwz r0, 0x0(r8)
    ori r0, r0, 0x1
    stw r0, 0x0(r8)
    bl sound_queue_add
lbl_80061DCC:
    lfs f2, 0xa8(r28)
    addi r3, r1, 0x1c
    lfs f1, 0x88(r28)
    addi r4, r28, 0x68
    lfs f0, lbl_80278E70(r2)
    li r5, 0x0
    stfs f1, 0x1c(r1)
    stfs f0, 0x20(r1)
    stfs f2, 0x24(r1)
    bl fn_80061E14
lbl_80061DF4:
    lmw r25, 0x34(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_80061E08() {
    nofralloc
    lwz r0, 0x4c(r3)
    cmplwi r0, 0x0
    blr
}

asm void fn_80061E14() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    lis r6, lbl_802261D8@ha
    stw r0, 0x64(r1)
    stmw r27, 0x4c(r1)
    mr r27, r3
    addi r3, r6, lbl_802261D8@l
    mr r30, r4
    mr r28, r5
    li r31, 0x0
    lwz r3, 0x221c(r3)
    cmplwi r3, 0x0
    bne lbl_80061E50
    li r3, 0x0
    b lbl_80061FE0
lbl_80061E50:
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x0
    bne lbl_80061E64
    li r3, 0x0
    b lbl_80061FE0
lbl_80061E64:
    lis r3, lbl_8022342C@ha
    li r4, 0x8
    addi r0, r3, lbl_8022342C@l
    lis r3, lbl_80228F28@ha
    stw r4, 0x8(r1)
    addi r3, r3, lbl_80228F28@l
    addi r29, r3, 0x18
    lfs f2, lbl_80278E74(r2)
    stw r0, 0xc(r1)
    mr r6, r29
    lfs f1, lbl_80278E70(r2)
    addi r3, r1, 0x8
    stw r0, 0x14(r1)
    li r4, 0x2
    lfs f0, lbl_80278E2C(r2)
    li r5, 0x0
    lfs f5, 0x0(r27)
    stfs f5, 0x28(r1)
    lfs f4, 0x4(r27)
    stfs f4, 0x2c(r1)
    lfs f3, 0x8(r27)
    stfs f4, 0x3c(r1)
    stfs f3, 0x30(r1)
    stfs f5, 0x38(r1)
    stfs f3, 0x40(r1)
    stfs f2, 0x2c(r1)
    stfs f1, 0x3c(r1)
    stfs f0, 0x34(r1)
    stfs f0, 0x44(r1)
    stfs f0, 0x0(r30)
    bl fn_8006B40C
    cmplwi r3, 0x0
    beq lbl_80061F20
    lfs f1, lbl_80278E70(r2)
    mr r3, r27
    mr r4, r29
    bl fn_80067098
    lfs f0, lbl_80278E2C(r2)
    fcmpo cr0, f1, f0
    ble lbl_80061F70
    lis r3, lbl_8022342C@ha
    li r31, 0x0
    addi r3, r3, lbl_8022342C@l
    lwz r3, 0x864(r3)
    lfs f0, 0x14(r3)
    stfs f0, 0x0(r30)
    b lbl_80061F70
lbl_80061F20:
    mr r6, r29
    addi r3, r1, 0x8
    li r4, 0x4
    li r5, 0x0
    bl fn_8006B40C
    cmplwi r3, 0x0
    beq lbl_80061F70
    lfs f1, 0x4(r27)
    mr r3, r27
    mr r4, r29
    bl fn_80067098
    lfs f0, lbl_80278E2C(r2)
    fcmpo cr0, f1, f0
    ble lbl_80061F70
    lis r3, lbl_8022342C@ha
    li r31, 0x1
    addi r3, r3, lbl_8022342C@l
    lwz r3, 0x864(r3)
    lfs f0, 0x14(r3)
    stfs f0, 0x0(r30)
lbl_80061F70:
    cmpwi r28, 0x0
    beq lbl_80061FDC
    lis r4, lbl_80228F28@ha
    lis r3, 0xc001
    addi r4, r4, lbl_80228F28@l
    lfs f1, lbl_80278E2C(r2)
    lwz r5, 0x24(r4)
    subi r3, r3, 0x1000
    b lbl_80061FD4
lbl_80061F94:
    lwz r0, 0x34(r5)
    lwz r6, 0x3c(r5)
    mtctr r0
    cmpwi r0, 0x0
    ble lbl_80061FD0
lbl_80061FA8:
    lwz r4, 0x0(r6)
    clrlwi. r0, r4, 30
    bne lbl_80061FC8
    lfs f0, 0x1c(r6)
    fcmpu cr0, f1, f0
    beq lbl_80061FC8
    and r0, r4, r3
    or r31, r31, r0
lbl_80061FC8:
    addi r6, r6, 0x40
    bdnz lbl_80061FA8
lbl_80061FD0:
    lwz r5, 0xc(r5)
lbl_80061FD4:
    cmplwi r5, 0x0
    bne lbl_80061F94
lbl_80061FDC:
    mr r3, r31
lbl_80061FE0:
    lmw r27, 0x4c(r1)
    lwz r0, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_80061FF4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, lbl_802261D8@ha
    stw r0, 0x14(r1)
    addi r5, r5, lbl_802261D8@l
    lwz r5, 0x221c(r5)
    cmplwi r5, 0x0
    beq lbl_80062040
    lwz r5, 0x3c(r5)
    cmplwi r5, 0x0
    beq lbl_80062040
    mulli r0, r4, 0xb4
    lwz r4, 0x3c(r3)
    addi r3, r5, 0x7c
    li r5, 0x30
    add r4, r4, r0
    lwz r4, 0xa8(r4)
    addi r4, r4, 0x44
    bl memcpy
lbl_80062040:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* RKO (01/10/26 08:33) — T5.46: C del port de fn_8005FE04 y sus vecinas pequeñas (set_active_throws … fn_80060AF4).
 * c es el chr_p (ChrP, 0xA08 B): campos con desplazamientos crudos (CU32…), como chr_util.c. */
#include "game/chr.h"
#include "guest/ppcfp.h"

#define CU32(c, o) (((gu32*)((u8*)(c) + (o)))->v)
#define CS32(c, o) (((gs32*)((u8*)(c) + (o)))->v)
#define CU16(c, o) (((gu16*)((u8*)(c) + (o)))->v)
#define CS16(c, o) (((gs16*)((u8*)(c) + (o)))->v)
#define CF32(c, o) (((gf32*)((u8*)(c) + (o)))->v)

extern gu32 lbl_802261C8[4];          /* cabezas de las 4 listas de equipo */
extern const gf64 lbl_80278E08;
extern const gf32 lbl_80278E10;
extern const gf32 lbl_80278E14;
extern const gf32 lbl_80278E18;
extern const gf32 lbl_80278E1C;
int fn_8002B664(ChrNode* head);
s32 fn_8004F234(s32 x);
s32 fn_8010C4E8(void* c, s32 a, s32 b, gs32* out);
void fn_80060ABC(void* c);
void fn_80060AA0(void* c);
void fn_80060AF4(void* p);

/* registro de una cadena de lanzamiento (c + 0x3CC, 48 de 8 B) */
typedef struct DISC_STRUCT ChrThrowRec {
    s16 pos;   /* 0x0 paso en curso + 1 (0 = esperando el primero) */
    s16 cnt;   /* 0x2 frames con el paso cumplido */
    s16 miss;  /* 0x4 frames fallados */
    s16 timer; /* 0x6 frames desde que empezó */
} ChrThrowRec;
GMEM_ASSERT_SIZE(ChrThrowRec, 0x8);

/* lanzamiento activo (tabla de +0x54C, 0x14 B; flags 0 = fin) */
typedef struct DISC_STRUCT ChrThrow {
    u32 flags; /* 0x00 */
    s16 a;     /* 0x04 prioridad / valor */
    s16 b;     /* 0x06 */
    s16 time;  /* 0x08 frames máximos de la cadena */
    u8 padA[2];
    f32 f;     /* 0x0C */
    u32 off;   /* 0x10 cadena en el script del personaje */
} ChrThrow;
GMEM_ASSERT_SIZE(ChrThrow, 0x14);

/* paso de una cadena de lanzamiento (10 B en el script) */
typedef struct DISC_STRUCT ThrowStep {
    s16 a;     /* 0x0 frames necesarios / parámetro */
    s16 b;     /* 0x2 fallos tolerados / parámetro */
    s16 op;    /* 0x4 0 fin; 1-10 entradas (como fn_8002BACC); 0x64-0x71 condiciones */
    u16 mask;  /* 0x6 */
    u16 val;   /* 0x8 */
} ThrowStep;
GMEM_ASSERT_SIZE(ThrowStep, 0xA);

/* RKO (01/10/26 08:33) — T5.46: guarda el lanzamiento elegido (+0x7FC…+0x808) si tiene más prioridad (i < +0x808) */
static void throw_take(u8* cb, const ChrThrow* e, u32 f, s32 i) {
    CU32(cb, 0x7FC) = f;
    CS16(cb, 0x800) = e->a;
    CS16(cb, 0x802) = e->b;
    CF32(cb, 0x804) = PPC_FRSP(lbl_80278E08.v * (f64)e->f);
    CS16(cb, 0x808) = (s16)i;
}

/* RKO (01/10/26 08:33) — T5.46: lanzamiento de agarre (+0x80C…+0x814), con el factor de +0x124 */
static void throw_grab(u8* cb, const ChrThrow* e, u32 f) {
    u32 u124;

    CU32(cb, 0x80C) = f;
    CS16(cb, 0x810) = e->a;
    CS16(cb, 0x812) = e->b;
    CF32(cb, 0x814) = PPC_FRSP(lbl_80278E08.v * -(f64)e->f);
    u124 = CU32(cb, 0x124);
    if (u124 & 0x20) {
        CF32(cb, 0x814) = PPC_FMULS(CF32(cb, 0x814), lbl_80278E10.v);
    } else if (u124 & 0x40) {
        CF32(cb, 0x814) = PPC_FMULS(PPC_FMULS(lbl_80278E14.v, CF32(cb, 0x814)), lbl_80278E18.v);
    }
}

/* ¿modo de combate por equipos/historia (0xC/0xD o el flag 0x40000000 de GameCfg.flags8)? */
#define TEAM_MODE() \
    (lbl_802261D8.battleMode == 0xC || lbl_802261D8.battleMode == 0xD || (lbl_802261D8.flags8 & 0x40000000))

/* RKO (01/10/26 08:33) — T5.46: cadenas de lanzamientos/agarres del personaje (tabla de +0x54C, hasta 48). Cada cadena
 * es una lista de pasos de 10 B en su script; su registro (+0x3CC) avanza un paso cuando se cumple (entradas durante
 * a frames con b fallos tolerados, o una condición 0x64-0x71). Al llegar al paso 0 (fin) dispara el lanzamiento según
 * sus flags: 0x80/0x100 lanzamiento normal (+0x7FC), 0x10000 agarre (+0x80C), si no, estado de +0x550. «continue» pasa a
 * la cadena siguiente; «goto parse» vuelve a mirar la misma con el paso nuevo. */
void fn_8005FE04(void* cp, s32 x) {
    u8* cb = (u8*)cp;
    ChrThrowRec* rec = (ChrThrowRec*)(cb + 0x3CC);
    u32 ea = CU32(cb, 0x54C);
    u16 btn = 0; /* r25: en el asm, sin inicializar (arrastra el valor del paso anterior) */
    s32 i;

    (void)x;
    if (!(CU32(cb, 0x128) & 0xC0000000)) CU32(cb, 0x130) &= ~0x400u;
    if (CU32(cb, 0x7FC) & 0x8000) return;
    if (CU32(cb, 0x148) & 0x00C00000) return;
    if (ea == 0) return;
    if (CU32(cb, 0x40) == 0) return;
    if (CU32(cb, 0x128) & 0x8000) return;

    for (i = 0; i < 0x30; i++, ea += 0x14, rec++) {
        ChrThrow* e = DP(ChrThrow, ea);
        ThrowStep* st;
        s32 pos, k;
        u32 so, fl;
        u16 v;

        if (e->flags == 0) return;
        if ((e->flags & 0x100000) && ((gs32*)((u8*)&lbl_8022342C + 0xC64))->v == 0) continue;
    parse:
        pos = rec->pos;
        k = pos - 1 >= 0 ? pos - 1 : 0;
        so = e->off + (u32)k * 10u;
        st = so == 0 ? NULL : DP(ThrowStep, DP(gu32, DP(gu32, CU32(cb, 0x38) + 0x1C)->v + 0x5C)->v + so);
        switch (st->op) {
        case 0: {
            u32 f;

            rec->pos = 0;
            if ((e->flags & 0x80000) && (CU32(cb, 0x154) & 0x400000)) continue;
            if (CU32(cb, 0x550) & 0x00800000) fn_80060ABC(cb);
            f = e->flags;
            if (f & 0x80) {
                if (CU32(cb, 0x154) & 0x00800000) continue;
                if ((f & 0x3000) != 0x3000) {
                    if ((f & 0x1000) && (DP(gu32, CU32(cb, 0x40) + 0x12C)->v & 0x400000)) continue;
                    if ((f & 0x2000) && !(DP(gu32, CU32(cb, 0x40) + 0x12C)->v & 0x400000)) continue;
                }
                if (CU32(cb, 0x128) & 0x800) continue;
                if (CU32(cb, 0x7FC) & 0x8000) continue;
                if (CS16(cb, 0x808) >= i) continue;
                throw_take(cb, e, f, i);
                continue;
            }
            if (f & 0x100) {
                if (CU32(cb, 0x154) & 0x00800000) continue;
                if (!(CU32(cb, 0x128) & 0x800)) continue;
                if (CU32(cb, 0x7FC) & 0x8000) continue;
                if (CS16(cb, 0x808) >= i) continue;
                throw_take(cb, e, f, i);
                continue;
            }
            if (f & 0x10000) {
                u32 t, f128;

                if ((CU32(cb, 0x154) & 0x04000000) && (f & 0x20000)) t = CU16(cb, 0x3BE) & 4;
                else t = CU32(cb, 0x128) & 0x1000;
                if (t == 0) continue;
                f128 = CU32(cb, 0x128);
                if (f128 & 0x10) continue;
                if (f & 0x20000) {
                    if (f128 & 0x2800) continue;
                } else if (f & 0x40000) {
                    if (!(f128 & 0x2000)) continue;
                    if (f128 & 0x80000010) continue;
                } else if (!(f128 & 0x800)) {
                    continue;
                }
                if (CS16(cb, 0x810) >= e->a) continue;
                throw_grab(cb, e, f);
                continue;
            }
            if (f & 0x800000) {
                CU32(cb, 0x550) = f;
                CS16(cb, 0x554) = e->a;
                CS16(cb, 0x556) = 0;
                fn_80060AA0(cb);
                continue;
            }
            if (CS16(cb, 0x554) < e->a || CU32(cb, 0x550) != f) {
                CU32(cb, 0x550) = f;
                CS16(cb, 0x554) = e->a;
                CS16(cb, 0x556) = e->b;
                fn_80060AA0(cb);
            }
            continue;
        }
        case 1:
            btn = CU16(cb, 0x3BE);
            goto input;
        case 2:
            btn = CU16(cb, 0x3C0);
            goto input;
        case 3:
            btn = CU16(cb, 0x3C6);
            goto input;
        case 4:
            btn = CU16(cb, 0x3CA);
            goto input;
        case 5:
            btn = CU16(cb, 0x3C8);
            goto input;
        case 6:
            btn = (u16)((CU16(cb, 0x3C0) & 0x2270) | (CU16(cb, 0x3BE) & 0xF));
            goto input;
        case 7: /* como 6, pero el asm lo da siempre por fallado */
            btn = (u16)((CU16(cb, 0x3C0) & 0x2270) | (CU16(cb, 0x3BE) & 0xF));
            goto miss;
        case 8:
            btn = (u16)((CU16(cb, 0x3C6) & 0x2270) | (CU16(cb, 0x3BE) & 0xF));
            goto input;
        case 9:
            btn = (u16)((CU16(cb, 0x3BE) & 0x4F) | (CU16(cb, 0x3C0) & 0x230));
            goto input;
        case 10:
            btn = CU16(cb, 0x3C4);
            goto input;
        case 0x64: /* vida >= b (o flag 8 de +0x854) */
            if (CS32(cb, 0x28C) >= st->b || (CU32(cb, 0x854) & 8)) goto step;
            goto fail;
        case 0x65:
            if (CU32(cb, 0x854) & 8) goto step;
            goto fail;
        case 0x66: /* vida < b, sin el flag 8 */
            if (CS32(cb, 0x28C) < st->b || (CU32(cb, 0x854) & 8)) goto fail;
            goto step;
        case 0x67:
            if (!(CU32(cb, 0x854) & 4)) goto step;
            goto fail;
        case 0x68: /* compañeros vivos >= b */
            if (fn_8002B664(DP(ChrNode, CU32(cb, 0x970))) >= st->b) goto step;
            goto fail;
        case 0x69: { /* personajes del equipo (sin «fuera» 0x10 ni acompañantes) con vida >= b: al menos a */
            u32 nd;
            s32 n = 0;

            if (lbl_802261C8[0].v == 0 || lbl_802261C8[1].v == 0 || lbl_802261C8[2].v == 0 || lbl_802261C8[3].v == 0) {
                goto fail;
            }
            for (nd = DP(ChrNode, CU32(cb, 0x970))->next; nd != 0; nd = DP(ChrNode, nd)->next) {
                u8* ch = DP(u8, DP(ChrNode, nd)->chr);
                u32 f0 = CU32(ch, 0x0);

                if (f0 & 0x10) continue;
                if (f0 & 0x01000000) continue;
                if (CS32(ch, 0x28C) >= st->b || (CU32(ch, 0x854) & 8)) n++;
            }
            if (n >= st->a) goto step;
            goto fail;
        }
        case 0x6A:
            switch (st->b) {
            case 2:
                if (TEAM_MODE() && !(CU32(cb, 0x0) & 0x01000000) && DP(gs32, CU32(cb, 0x34) + 0x94)->v < 2) goto step;
                goto fail;
            case 1:
                if (TEAM_MODE() && CS32(cb, 0x9E4) > 0) goto step;
                goto fail;
            default:
                goto fail;
            }
        case 0x6B: {
            u32 t;

            switch (st->a) {
            case 0: t = CU32(cb, 0x854) & 2; break;
            case 1: t = CU32(cb, 0x854) & 4; break;
            default: goto fail;
            }
            if (((s32)t > 0) == st->b) goto step;
            goto fail;
        }
        case 0x6C:
            if (fn_8004F234(0) != 0) goto fail;
            goto step;
        case 0x6D: { /* % de la vida máxima (+0x27C) frente a la vida (+0x260) */
            s32 t = (s32)((u32)CS32(cb, 0x27C) * (u32)(s32)st->b) / 100;

            switch (st->a) {
            case 0:
                if (CS32(cb, 0x260) >= t) goto step;
                goto fail;
            case 1:
                if (CS32(cb, 0x260) < t) goto step;
                goto fail;
            default:
                goto fail;
            }
        }
        case 0x6E: {
            u32 t;

            switch (st->a) {
            case 0: t = CU32(cb, 0x0) & 0x00800000; break;
            case 1: t = CU32(cb, 0x0) & 0x01000000; break;
            default: goto fail;
            }
            if (((s32)t > 0) == st->b) goto step;
            goto fail;
        }
        case 0x6F: {
            gs32 tmp;
            s32 r = fn_8010C4E8(cb, 1, st->a, &tmp);

            if ((r > 0) == st->b) goto step;
            goto fail;
        }
        case 0x70: /* modo 0x12: escenario a / variante b */
            if (lbl_802261D8.battleMode != 0x12) goto step;
            if (st->a >= 0 && ((gs32*)((u8*)&lbl_802261D8 + 0x84))->v != st->a) goto step;
            if (st->b >= 0 && ((gs16*)(lbl_802231E8 + 6))->v != st->b) goto step;
            goto fail;
        case 0x71:
            if (st->a == 0 && (CU32(cb, 0x128) & 0x80000000)) goto step;
            goto fail;
        default:
            goto input;
        }
    step:
        rec->pos++;
        goto parse;
    fail:
        rec->pos = 0;
        continue;
    input:
        fl = CU32(cb, 0x154);
        if (fl & 0x100000) btn &= (u16)~0x10;
        if (fl & 0x200000) btn &= (u16)~0x20;
        if ((CU32(cb, 0x0) & 0x01000000) && (CU32(cb, 0x150) & 0x2000)) btn &= (u16)~0x30;
        v = st->val;
        if (v & 0x2000) btn &= 0x227F;
        if (v != (btn & st->mask)) goto miss;
        if (pos == 0) {
            rec->pos++;
            rec->timer = 0;
            rec->miss = 0;
            rec->cnt = 0;
        }
        rec->cnt++;
        if (rec->cnt >= st->a) {
            rec->pos++;
            rec->cnt = 0;
            rec->miss = 0;
            goto parse;
        }
        rec->timer++;
        if (rec->timer >= e->time) rec->pos = 0;
        continue;
    miss:
        if (pos == 0) continue;
        rec->miss++;
        if (rec->miss >= st->b) rec->pos = 0;
        rec->timer++;
        if (rec->timer >= e->time) rec->pos = 0;
    }
}

/* RKO (01/10/26 08:33) — T5.46: tabla de lanzamientos activos (0 = ninguna) */
void set_active_throws(ChrP* c, int x) {
    CU32(c, 0x54C) = (u32)x;
}

/* RKO (01/10/26 08:33) — T5.46: anula el agarre elegido (+0x80C…+0x814) */
void fn_80060A80(void* c) {
    CU32(c, 0x80C) = 0;
    CS16(c, 0x810) = -1;
    CS16(c, 0x812) = 0;
    CF32(c, 0x814) = lbl_80278E1C.v;
}

/* RKO (01/10/26 08:33) — T5.46: anula el lanzamiento elegido (+0x7FC…+0x808) */
void fn_80060AA0(void* c) {
    CU32(c, 0x7FC) = 0;
    CS16(c, 0x800) = -1;
    CS16(c, 0x802) = 0;
    CS16(c, 0x808) = -1;
}

/* RKO (01/10/26 08:33) — T5.46: anula el estado de +0x550 y vacía los 48 registros de cadena */
void fn_80060ABC(void* c) {
    CU32(c, 0x550) = 0;
    CS16(c, 0x554) = 0;
    CS16(c, 0x556) = 0;
    fn_80060AF4((u8*)c + 0x3CC);
}

/* RKO (01/10/26 08:33) — T5.46: 0x180 B a cero (48 registros de 8 B) */
void fn_80060AF4(void* p) {
    s32 i;

    for (i = 0; i < 0xC0; i++) ((gu16*)p)[i].v = 0;
}

/* RKO (09/10/26 20:04) — T5.57: C del port de fn_80060B8C (0x12/12), desde el asm. Solo con objetos de tipo 0x13
 * (s+0x4); los dos hijos s+0x10 y s+0x20 (puede faltar cualquiera) llevan en +0x3C un objeto con flags en +0x0.
 * x = 0: fase lbl_802770A0 = 0 y a cada uno flags &= ~2 y luego |= 0x20 (cada paso relee +0x3C). x = 1: fase + 1
 * (vuelta a 0 en 360) y vaivén vertical (0, 0.75·sen(fase) − 0.75, 0) en +0x80/+0x90/+0xA0, con flags |= 0x40.
 * El seno sale de la tabla con el índice (fctiwz(fase·65536/360) + 2) >> 2 y el fmsub en doble + frsp. Otro x: nada.
 * La fase avanza en u32 (addi de 32 bits) y compara con signo (cmpwi). */
extern gs32 lbl_802770A0;            /* fase del vaivén (grados) */
extern GPTR(f32) lbl_8027703C;       /* tabla de senos (0x4000 por vuelta) */
extern const gf64 lbl_80278E20;      /* 0.75 (doble) */
extern const gf32 lbl_80278E28;      /* 65536/360 */
extern const gf32 lbl_80278E2C;      /* 0.0 */
void fn_80060B8C(void* s, s32 x);

#define MOV13_O(o) DP(gu32, DP(gu32, (o) + 0x3Cu)->v)   /* flags del objeto de +0x3C (relee +0x3C, como el asm) */

void fn_80060B8C(void* s, s32 x) {
    u32 o;

    if (CS32(s, 0x4) != 0x13) return;
    switch (x) {
    case 0:
        lbl_802770A0.v = 0;
        if ((o = CU32(s, 0x10)) != 0) {
            MOV13_O(o)->v &= ~2u;
            MOV13_O(o)->v |= 0x20;
        }
        if ((o = CU32(s, 0x20)) != 0) {
            MOV13_O(o)->v &= ~2u;
            MOV13_O(o)->v |= 0x20;
        }
        break;
    case 1: {
        s32 ph = (s32)((u32)lbl_802770A0.v + 1u);
        f32 z = lbl_80278E2C.v, y;
        u32 k;

        lbl_802770A0.v = ph;
        if (ph >= 0x168) lbl_802770A0.v = (s32)((u32)ph - 0x168u);
        k = (u32)PPC_FCTIWZ(lbl_80278E28.v * (f32)lbl_802770A0.v);
        y = PPC_FRSP(PPC_FMSUB(lbl_80278E20.v, ((gf32*)GVP(f32, lbl_8027703C))[((k + 2u) & 0xFFFCu) >> 2].v,
                               lbl_80278E20.v));
        if ((o = CU32(s, 0x10)) != 0) {
            u32 p = DP(gu32, o + 0x3Cu)->v;

            DP(gf32, p + 0x80u)->v = z;
            DP(gf32, p + 0x90u)->v = y;
            DP(gf32, p + 0xA0u)->v = z;
            MOV13_O(o)->v |= 0x40;
        }
        if ((o = CU32(s, 0x20)) != 0) {
            u32 p = DP(gu32, o + 0x3Cu)->v;

            DP(gf32, p + 0x80u)->v = z;
            DP(gf32, p + 0x90u)->v = y;
            DP(gf32, p + 0xA0u)->v = z;
            MOV13_O(o)->v |= 0x40;
        }
        break;
    }
    default:
        break;
    }
}
#undef MOV13_O

/* RKO (02/10/26 21:44) — T5.50: fn_800611B4, visibilidad de una articulación del modelo según el ángulo de la cámara.
 * Con el JObj del hueco slot (modelo+0x3C, huecos de 0xB4 B, JObj en +0xA8) pone al día su matriz (HSD_JObjSetupMatrix
 * en línea: sin USER_DEF_MTX 0x00800000 y con MTX_DIRTY 0x40). Después, d = (s16)((s16)(a + 0x4000) - cámara): si
 * |d| < lim (con signo), JObj oculto (bit 0x10 en todo el árbol) y devuelve 1; si no, lo muestra y devuelve 0. El JObj
 * se vuelve a leer del hueco antes de cambiar los flags (como el asm); direcciones en u32 (mulli/add de 32 bits). */
extern gs32 lbl_802770AC;           /* ángulo de la cámara 0 (fn_8001D6E8(0), lo guarda fn_80061A10) */
void HSD_JObjSetupMatrixSub(void* jobj);
void HSD_JObjSetFlagsAll(void* jobj, u32 flags);
void HSD_JObjClearFlagsAll(void* jobj, u32 flags);
s32 fn_800611B4(void* m, s32 slot, s32 a, s32 lim);

s32 fn_800611B4(void* m, s32 slot, s32 a, s32 lim) {
    u32 off = (u32)slot * 0xB4 + 0xA8;
    u32 j = DP(gu32, CU32(m, 0x3C) + off)->v;
    s32 d, hide = 0;

    if (j != 0) {
        u32 f = CU32(DP(u8, j), 0x14);

        if (!(f & 0x00800000) && (f & 0x40)) HSD_JObjSetupMatrixSub(DP(void, j));
    }
    d = (s16)((u32)(s16)((u32)a + 0x4000) - (u32)lbl_802770AC.v);
    if ((d < 0 ? -d : d) < lim) hide = 1;
    if (hide)
        HSD_JObjSetFlagsAll(DP(void, DP(gu32, CU32(m, 0x3C) + off)->v), 0x10);
    else
        HSD_JObjClearFlagsAll(DP(void, DP(gu32, CU32(m, 0x3C) + off)->v), 0x10);
    return hide;
}

/* RKO (04/10/26 09:13) — T5.53: fn_80061E14, sondeo vertical en (v.x, v.z) contra el escenario (lista de modelos
 * lbl_80228F28+0x18). Monta en su pila la consulta de fn_8006B40C (+0x0 = 8, +0x4/+0xC = &lbl_8022342C, segmento de
 * (x, -1000, z) a (x, 1000, z)) y pone *out = 0. Con el tipo 2, si fn_80067098(v, lista, 1000) > 0 (fcmpo + ble: con NaN
 * no), r = 0 y *out = el float +0x14 del objeto de lbl_8022342C+0x864; si no hubo tipo 2, lo mismo con el tipo 4 y la
 * altura v.y, y r = 1. Con x != 0 añade (OR) los bits 0xC000F000 de las entradas de 0x40 B con tipo (bits 0-1) 0 y
 * +0x1C != 0.0 (fcmpu: NaN cuenta) de la lista lbl_80228F28+0x24 (nodo: +0x34 cuenta, +0x3C tabla, +0xC siguiente).
 * Devuelve r. Los huecos +0x8 y +0x10…+0x1C de la consulta el asm los deja sin escribir: aquí, 0. */
s32 fn_8006B40C(void* q, s32 type, s32 x, void* list);   /* model1.c */
f32 fn_80067098(void* v, void* list, f32 y);            /* model1.c: devuelve float */
extern const gf32 lbl_80278E2C;   /* 0.0 */
extern const gf32 lbl_80278E70;   /* 1000.0 */
extern const gf32 lbl_80278E74;   /* -1000.0 */
s32 fn_80061E14(void* vp, void* outp, s32 x);

s32 fn_80061E14(void* vp, void* outp, s32 x) {
    gf32* v = (gf32*)vp;
    gf32* out = (gf32*)outp;
    u8* list = lbl_80228F28 + 0x18;
    u32 gs = GADDR(&lbl_8022342C);
    u32 r = 0;
    gu32 q[16];   /* sp+0x08: consulta de fn_8006B40C */
    f32 vx, vz;

    if (lbl_802261D8.sceneWork == 0) return 0;
    if (CU32(DP(u8, lbl_802261D8.sceneWork), 0x3C) == 0) return 0;
    vx = v[0].v;
    vz = v[2].v;
    q[0].v = 8;
    q[1].v = gs;
    q[2].v = 0;
    q[3].v = gs;
    q[4].v = 0;
    q[5].v = 0;
    q[6].v = 0;
    q[7].v = 0;
    ((gf32*)&q[8])->v = vx;
    ((gf32*)&q[9])->v = lbl_80278E74.v;
    ((gf32*)&q[10])->v = vz;
    ((gf32*)&q[11])->v = lbl_80278E2C.v;
    ((gf32*)&q[12])->v = vx;
    ((gf32*)&q[13])->v = lbl_80278E70.v;
    ((gf32*)&q[14])->v = vz;
    ((gf32*)&q[15])->v = lbl_80278E2C.v;
    out->v = lbl_80278E2C.v;
    if (fn_8006B40C((void*)q, 2, 0, list) != 0) {
        f32 f = fn_80067098(vp, list, lbl_80278E70.v);

        if (f > lbl_80278E2C.v) {
            r = 0;
            out->v = CF32(DP(u8, CU32((u8*)&lbl_8022342C, 0x864)), 0x14);
        }
    } else if (fn_8006B40C((void*)q, 4, 0, list) != 0) {
        f32 f = fn_80067098(vp, list, v[1].v);

        if (f > lbl_80278E2C.v) {
            r = 1;
            out->v = CF32(DP(u8, CU32((u8*)&lbl_8022342C, 0x864)), 0x14);
        }
    }
    if (x != 0) {
        u32 n;

        for (n = CU32(lbl_80228F28, 0x24); n != 0; n = CU32(DP(u8, n), 0xC)) {
            u8* p = DP(u8, n);
            s32 cnt = CS32(p, 0x34);
            u32 t = CU32(p, 0x3C);
            s32 k;

            for (k = 0; k < cnt; k++, t += 0x40) {
                u32 w = CU32(DP(u8, t), 0x0);

                if ((w & 3) != 0) continue;
                if (lbl_80278E2C.v == CF32(DP(u8, t), 0x1C)) continue;
                r |= w & 0xC000F000u;
            }
        }
    }
    return (s32)r;
}

/* RKO (04/10/26 09:13) — T5.53: fn_80061A10, paso por frame del escenario s (lo llama seq12.c desde la VM). Sin el
 * flag 0x4000 de s+0x0:
 * - Con el bit 0x40 del modelo s+0x10, s+0xAC = inicio del rango de animación (fn_80063E0C).
 * - Guarda el CObj y el ángulo de la cámara 0 (lbl_802770A8, lbl_802770AC).
 * - Sin pausa (lbl_80222FB0): si s+0x58 == 0, la recarga con s+0x54 y amortigua (×-0.8) las velocidades +0x24…+0x2C
 *   de las entradas activas (bit 1) de s+0x44 (s+0x40 de 0x34 B); si las tres quedan por debajo de 0.01 en valor
 *   absoluto (fcmpo + bge: con NaN no), la apaga y las pone a 0. Si no, s+0x58 - 1.
 * - lbl_802770A4 = profundidad de la cámara de la escena (fn_8001D540 de sceneWork+0x40) o 1.0 sin escena.
 * - Para cada entrada: quita el bit 1 de su par en la tabla de 0x40 B de (s+0x4C)+0x3C, fn_800620C8 y, sin pausa,
 *   con +0xA < 0 cuenta atrás +0x20 (s16) y al llegar a 0 vuelve a poner el bit.
 * - Sin pausa, sin el flag 0x10 y con s+0x5C >= 2000: con los dos primeros personajes (GameCfg.chr[0]/[1]; si falta
 *   alguno termina sin más) mira si cada uno «empuja» (sin 0x40100000 en +0x128, y 0x10000000 o 0x80 en +0x12C o
 *   0x8000 en +0x128; anulado por 0x00810000 en +0x130 o 0x00080000 en +0x12C), llama a fn_80062E50 con su punto medio
 *   y, si los dos empujan, pone los flags 0x10 y 0x00060000, quita el bit 1 de +0x140 y pone el 1 de +0x0 del objeto
 *   (s+0x48)+0x3C (releído) y suena 0x306.
 * - Al final, fn_80061E14((s+0x88, 1000, s+0xA8), s+0x68, 0).
 * fn_8001D540 devuelve float: tiene C desde T5.53 (camera.c). fn_800620C8 y fn_80062E50 siguen en stub. */
void* fn_8001D71C(s32 i);                   /* camera.c */
s32 fn_8001D6E8(s32 i);                     /* camera.c */
f32 fn_8001D540(void* cam);                 /* camera.c */
s32 fn_80063E0C(void* m, gf32* start, gf32* end);   /* scene_draw.c */
void fn_800620C8(void* s, void* a, void* b);        /* code_800620c8.c (lee r3-r5; el asm pasa además r6 = 0) */
void fn_80062E50(void* s, u32 x, void* v);          /* code_800620c8.c */
/* RKO (10/10/26 08:16) — T5.58: el 5.º de sound_queue_add es un s32 (sound_q.c lo guarda en SoundQ.extra): las
 * direcciones van con GADDR y NULL como 0 (tools/protoxtu.py) */
void sound_queue_add(s32 kind, s32 id, s32 vol, s32 x, s32 extra);
extern gu32 lbl_802770A8;           /* CObj de la cámara 0 */
extern gf32 lbl_802770A4;           /* profundidad de la cámara de la escena */
extern gs16 lbl_80222FB0;           /* pausa del juego */
extern const gf32 lbl_80278E60;     /* -0.8 */
extern const gf64 lbl_80278E68;     /* 0.01 (doble) */
extern const gf32 lbl_80278E48;     /* 1.0 */
extern const gf32 lbl_80278E5C;     /* 0.5 */
void fn_80061A10(void* sp, s32 b);

/* personaje que «empuja» el escenario (ver fn_80061A10) */
static s32 stage_push(u8* c) {
    u32 f128 = CU32(c, 0x128);
    u32 f12c;

    if (f128 & 0x40100000u) return 0;
    f12c = CU32(c, 0x12C);
    if ((f12c & 0x10000000u) || (f12c & 0x80) || (f128 & 0x8000)) return 1;
    return 0;
}

void fn_80061A10(void* sp, s32 b) {
    u8* s = sp;
    s32 i;
    u32 o34, o40;

    (void)b;   /* el asm lo pasa en r4 a fn_8001D540, que no lo lee */
    if (CU32(s, 0x0) & 0x4000) return;
    {
        u8* m = DP(u8, CU32(s, 0x10));

        if (CU32(m, 0x0) & 0x40) {
            gf32 st, en;   /* sp+0x0C / sp+0x08 */

            fn_80063E0C(m, &st, &en);
            CF32(s, 0xAC) = st.v;
        }
    }
    lbl_802770A8.v = GADDR(fn_8001D71C(0));
    lbl_802770AC.v = fn_8001D6E8(0);
    if (lbl_80222FB0.v == 0) {
        s32 w = CS32(s, 0x58);

        if (w == 0) {
            CS32(s, 0x58) = CS32(s, 0x54);
            for (i = 0, o34 = 0; i < CS32(s, 0x40); i++, o34 += 0x34) {
                u8* e = DP(u8, CU32(s, 0x44) + o34);
                f32 k;
                f64 lim;

                if (!(CU32(e, 0x0) & 1)) continue;
                k = lbl_80278E60.v;
                lim = lbl_80278E68.v;
                CF32(e, 0x24) = CF32(e, 0x24) * k;
                CF32(e, 0x28) = CF32(e, 0x28) * k;
                CF32(e, 0x2C) = CF32(e, 0x2C) * k;
                if (!((f64)PPC_FRSP(fabs((f64)CF32(e, 0x24))) < lim)) continue;
                if (!((f64)PPC_FRSP(fabs((f64)CF32(e, 0x28))) < lim)) continue;
                if (!((f64)PPC_FRSP(fabs((f64)CF32(e, 0x2C))) < lim)) continue;
                CU32(e, 0x0) &= ~1u;
                CF32(e, 0x24) = lbl_80278E2C.v;
                CF32(e, 0x28) = lbl_80278E2C.v;
                CF32(e, 0x2C) = lbl_80278E2C.v;
            }
        } else {
            CS32(s, 0x58) = w - 1;
        }
    }
    {
        f32 z;

        if (lbl_802261D8.sceneWork == 0) {
            z = lbl_80278E48.v;
        } else {
            z = fn_8001D540(DP(void, CU32(DP(u8, lbl_802261D8.sceneWork), 0x40)));
        }
        lbl_802770A4.v = z;
    }
    for (i = 0, o34 = 0, o40 = 0; i < CS32(s, 0x40); i++, o34 += 0x34, o40 += 0x40) {
        u32 tab = CU32(DP(u8, CU32(s, 0x4C)), 0x3C);
        u8* a = DP(u8, CU32(s, 0x44) + o34);
        u8* e = DP(u8, tab + o40);

        CU32(e, 0x0) = CU32(e, 0x0) & ~1u;
        fn_800620C8(s, a, e);
        if (lbl_80222FB0.v != 0) continue;
        if (CS16(a, 0xA) >= 0) continue;
        if (CS16(a, 0x20) > 0) CS16(a, 0x20) = (s16)(CS16(a, 0x20) - 1);
        if (CS16(a, 0x20) == 0) CU32(e, 0x0) |= 1;
    }
    if (lbl_80222FB0.v == 0 && !(CU32(s, 0x0) & 0x10) && CS32(s, 0x5C) >= 0x7D0) {
        u32 a0 = lbl_802261D8.chr[0];
        u32 a1 = lbl_802261D8.chr[1];
        u8* c0;
        u8* c1;
        s32 h0, h1;
        gf32 mid[3];   /* sp+0x10 */
        f32 hf = lbl_80278E5C.v;

        if (a0 == 0 || a1 == 0) return;
        c0 = DP(u8, a0);
        c1 = DP(u8, a1);
        h0 = stage_push(c0);
        h1 = stage_push(c1);
        if (CU32(c0, 0x130) & 0x00810000u) h0 = 0;
        if (CU32(c1, 0x130) & 0x00810000u) h1 = 0;
        if (CU32(c0, 0x12C) & 0x00080000u) h0 = 0;
        if (CU32(c1, 0x12C) & 0x00080000u) h1 = 0;
        mid[0].v = PPC_FMADDS(hf, CF32(c0, 0x19C) - CF32(c1, 0x19C), CF32(c1, 0x19C));
        mid[1].v = PPC_FMADDS(hf, CF32(c0, 0x1A0) - CF32(c1, 0x1A0), CF32(c1, 0x1A0));
        mid[2].v = PPC_FMADDS(hf, CF32(c0, 0x1A4) - CF32(c1, 0x1A4), CF32(c1, 0x1A4));
        fn_80062E50(s, CU32(s, 0x14), (void*)mid);
        if (h0 != 0 && h1 != 0) {
            u8* p;

            CU32(s, 0x0) |= 0x10;
            CU32(s, 0x0) |= 0x00060000u;
            p = DP(u8, CU32(DP(u8, CU32(s, 0x48)), 0x3C));
            CU32(p, 0x140) &= ~1u;
            p = DP(u8, CU32(DP(u8, CU32(s, 0x48)), 0x3C));
            CU32(p, 0x0) |= 1;
            sound_queue_add(0x300, 0x306, 0x7F00, 0, 0);
        }
    }
    {
        gf32 v[3];   /* sp+0x1C */

        v[0].v = CF32(s, 0x88);
        v[1].v = lbl_80278E70.v;
        v[2].v = CF32(s, 0xA8);
        fn_80061E14((void*)v, s + 0x68, 0);
    }
}

/* RKO (08/10/26 13:33) — T5.54: fn_80061970, desde el asm (hoja; el llamador pasa r3 = 0, que no lee). Mira el
 * escenario activo (GameCfg.sceneWork, su +0x3C): sin escena o sin escenario, o sin el bit 0x20 de su +0x0, 0; con el
 * 0x10 (lo pone fn_80061A10 junto con 0x00060000 cuando los dos personajes empujan), el bit 0x20000; si no, 1. */
s32 fn_80061970(void) {
    u8* w = DP(u8, lbl_802261D8.sceneWork);
    u8* st;
    u32 f;

    if (w == NULL) return 0;
    st = DP(u8, CU32(w, 0x3C));
    if (st == NULL) return 0;
    f = CU32(st, 0x0);
    if (!(f & 0x20)) return 0;
    if (f & 0x10) return (s32)((f >> 17) & 1);
    return 1;
}

/* RKO (09/10/26 18:12) — T5.56: fn_8006111C, fundido de los huecos a (de m) y b (de m2) de fn_80060DB0. El +0xB0 de
 * cada hueco es su DObj; el material de su MObj (DObj+0x8 → +0xC) lleva el alfa en +0xC. Suma d a los dos alfas y los
 * recorta juntos a [0,5, 1] según el de a (fcmpo + ble/bge: con NaN no recorta). Sin DObj en a termina antes de leer
 * b; sin MObj o sin material en a no hace nada. El alfa de a se vuelve a leer después de escribir el de b (pueden
 * ser el mismo material).
 * RKO (09/10/26 19:28) — T5.56, revisión: de b solo se comprueba el DObj (sin él, MObj = NULL); ni su MObj ni su
 * material: con MObj NULL el asm lee 0xC de NULL (lwz r3, 0xc(r3) en 0x8006115C) y con material NULL lee y
 * escribe su alfa en 0xC de NULL. En la consola los dos son una excepción DSI: el juego no llega con esos datos. */
extern const gf32 lbl_80278E4C;     /* 0.00001 */
extern const gf32 lbl_80278E50;     /* 10.0 */
extern const gf32 lbl_80278E54;     /* -0.05 */
extern const gf32 lbl_80278E58;     /* 0.05 */
void fn_8006111C(void* a, void* b, f32 d);

void fn_8006111C(void* a, void* b, f32 d) {
    u32 da = CU32(a, 0xB0), db, ma, mb, qa, qb;
    u8* pa;
    u8* pb;
    f32 one, f;

    if (da == 0) return;            /* beqlr antes de mirar b */
    ma = CU32(DP(u8, da), 0x8);
    db = CU32(b, 0xB0);
    mb = db != 0 ? CU32(DP(u8, db), 0x8) : 0;
    if (ma == 0) return;
    qa = CU32(DP(u8, ma), 0xC);
    qb = CU32(DP(u8, mb), 0xC);
    if (qa == 0) return;
    pa = DP(u8, qa);
    pb = DP(u8, qb);
    one = lbl_80278E48.v;
    CF32(pa, 0xC) = CF32(pa, 0xC) + d;
    CF32(pb, 0xC) = CF32(pb, 0xC) + d;
    f = CF32(pa, 0xC);
    if (f > one) {
        CF32(pa, 0xC) = one;
        CF32(pb, 0xC) = one;
        return;
    }
    if (f < lbl_80278E5C.v) {
        CF32(pa, 0xC) = lbl_80278E5C.v;
        CF32(pb, 0xC) = lbl_80278E5C.v;
    }
}

/* RKO (09/10/26 18:12) — T5.56: fn_80060DB0, qué modelo enseña la pieza actual slot del escenario (lo llama
 * fn_800620C8): m (escenario +0x18/+0x20) o m2 (+0x1C); huecos de 0xB4 B en modelo+0x3C, JObj en +0xA8, y el bit 0x10
 * de los JObj es JOBJ_HIDDEN. Pone al día la matriz del JObj de m (HSD_JObjSetupMatrix en línea) y la pasa a vista con
 * el CObj de la cámara 0 (lbl_802770A8+0x54). Con z de vista >= 0 (detrás de la cámara; fcmpo + cror: con NaN no) se
 * queda m. Si no, el ángulo de la pieza:
 * - con el bit 0x10 de flags, el de su posición de mundo (+0x50/+0x60/+0x70) menos el centro del escenario
 *   (fn_80062050: x de +0xC, y 0, z de +0x2C), normalizada (con norma 0, x + 1e-5 y otra vez), y 0x4000 - atan; en el
 *   origen exacto termina sin tocar nada;
 * - sin él, el de su eje (+0x4C/+0x5C/+0x6C), y -atan - 0x4000.
 * Se queda m si |(s16)(ángulo - cámara)| < mask (con signo), salvo sin el bit 1 de flags y con z < profundidad de la
 * escena (lbl_802770A4) - 10 (fcmpo + bge: con NaN no). Se muestra un modelo (sin 0x10 en todo su árbol) y se oculta
 * el otro; sin el bit 1, el hueco de m marca 0x10000 (se queda m) o 0x20000 (m2), y fn_8006111C funde los alfas
 * (-0,05 o +0,05). El asm deja en r3 el resultado del ángulo (0 si es por z), pero su único llamador no lo lee.
 * Direcciones en u32 (mulli/add de 32 bits, como fn_800611B4); el JObj se vuelve a leer del hueco en cada uso. */
void PSMTXConcat(const f32* a, const f32* b, f32* ab);
f32 PSVECMag(const void* v);
s32 MATH_vec_zx_atan2(void* v);     /* math.c */
void* fn_80062050(void);            /* stage.c: matriz de mundo del escenario */
#define SLOTJ_U32(m, off) (DP(gu32, CU32(m, 0x3C) + (off) + 0xA8)->v)
void fn_80060DB0(void* m, void* m2, s32 slot, s32 mask, u32 flags);

void fn_80060DB0(void* m, void* m2, s32 slot, s32 mask, u32 flags) {
    u32 off = (u32)slot * 0xB4;
    u32 j = SLOTJ_U32(m, off);
    gf32 mtx[12];                   /* sp+0x20: el JObj en vista */
    gf32 v[3];                      /* sp+0x14 */
    s32 behind = 0, sel = 0;
    s32 a, d;

    if (j != 0) {
        u32 f = CU32(DP(u8, j), 0x14);

        if (!(f & 0x00800000) && (f & 0x40)) HSD_JObjSetupMatrixSub(DP(void, j));
    }
    PSMTXConcat((const f32*)(void*)(DP(u8, lbl_802770A8.v) + 0x54),
                (const f32*)(void*)(DP(u8, SLOTJ_U32(m, off)) + 0x44), (f32*)(void*)mtx);
    if (mtx[11].v >= lbl_80278E2C.v) behind = 1;
    if (!behind) {
        if (flags & 0x10) {
            u8* jj = DP(u8, SLOTJ_U32(m, off));
            f32 cx, cz, mag, k;

            v[0].v = CF32(jj, 0x50);
            v[1].v = CF32(jj, 0x60);
            v[2].v = CF32(jj, 0x70);
            if (lbl_80278E2C.v == v[0].v && lbl_80278E2C.v == v[1].v && lbl_80278E2C.v == v[2].v) return;
            cx = CF32(fn_80062050(), 0xC);
            cz = CF32(fn_80062050(), 0x2C);
            v[0].v = v[0].v - cx;
            v[1].v = v[1].v - lbl_80278E2C.v;
            v[2].v = v[2].v - cz;
            mag = PSVECMag((const void*)v);
            if (lbl_80278E2C.v == mag) {
                v[0].v = v[0].v + lbl_80278E4C.v;
                mag = PSVECMag((const void*)v);
            }
            k = lbl_80278E48.v / mag;
            v[0].v = v[0].v * k;
            v[1].v = v[1].v * k;
            v[2].v = v[2].v * k;
            a = (s16)((u32)0x4000 - (u32)MATH_vec_zx_atan2((void*)v));
        } else {
            u8* jj = DP(u8, SLOTJ_U32(m, off));

            v[0].v = CF32(jj, 0x4C);
            v[1].v = CF32(jj, 0x5C);
            v[2].v = CF32(jj, 0x6C);
            a = (s16)((u32)0 - (u32)MATH_vec_zx_atan2((void*)v) - 0x4000u);
        }
        d = (s16)((u32)a - (u32)lbl_802770AC.v);
        if ((d < 0 ? -d : d) < mask) sel = 1;
        if (!(flags & 1) && mtx[11].v < lbl_802770A4.v - lbl_80278E50.v) sel = 0;
    }
    if (behind || sel) {
        HSD_JObjSetFlagsAll(DP(void, SLOTJ_U32(m2, off)), 0x10);
        HSD_JObjClearFlagsAll(DP(void, SLOTJ_U32(m, off)), 0x10);
        if (!(flags & 1)) DP(gu32, CU32(m, 0x3C) + off)->v |= 0x10000;
        fn_8006111C(DP(void, CU32(m, 0x3C) + off), DP(void, CU32(m2, 0x3C) + off), lbl_80278E54.v);
    } else {
        HSD_JObjSetFlagsAll(DP(void, SLOTJ_U32(m, off)), 0x10);
        HSD_JObjClearFlagsAll(DP(void, SLOTJ_U32(m2, off)), 0x10);
        if (!(flags & 1)) DP(gu32, CU32(m, 0x3C) + off)->v |= 0x20000;
        fn_8006111C(DP(void, CU32(m, 0x3C) + off), DP(void, CU32(m2, 0x3C) + off), lbl_80278E58.v);
    }
}
#undef SLOTJ_U32

/* RKO (10/10/26 16:15) — T5.60: ¿pueden chocar a y b? (objetos de golpe de proyectil): los dos con +0x28 distinto de 0
 * y con +0x18 distinto de -1 (el de b sale de ~x | (x + 1) >> 31), desde el asm. */
s32 fn_8005D4C8(void* a, void* b) {
    if (CS32(a, 0x28) == 0) return 0;
    if (CS32(b, 0x28) == 0) return 0;
    if (CS32(a, 0x18) == -1) return 0;
    return CS32(b, 0x18) != -1;
}

/* RKO (10/10/26 16:28) — T5.60: golpes de los objetos de golpe de proyectil (o) contra los personajes (c, ChrP):
 * update_projectile (paso por frame, update_projectiles de code_8010a6ac.c) y sus ayudantes, desde el asm. o: +0x0
 * flags del golpe (0x80/0x40/0x100: qué guardias atraviesa; 0x1000), +0x10 flags de estado (0x8000 = ya no golpea a
 * personajes, solo marca; 0x20 golpea a personajes; 0x100/0x40 choca con el escenario; resultados 0x80, 0x8, 0x200,
 * 0x4000, 0x1000, 0x1), +0x18/+0x28 (-1/0 = sin golpe), +0x2C id del golpe (fn_8003C5F8), +0x1C/+0x24/+0x30/+0x34
 * ángulos, +0x58 modelo de cajas (+0x34 nº, +0x3C tabla de 0x40 B: +0 flags, +4 matriz, +0x10/+0x20 centros, +0x2C
 * radio, +0x30 centro anterior), +0x60 dueño (ChrP), +0x64/+0x68 último personaje tocado, +0x6C proyectil (+0x9C
 * flags, +0xF4, +0x100 posición). Listas de personajes: lbl_802261C8[equipo] → +0xC primer nodo (+0 ChrP, +0xC
 * siguiente). Los +0x6C/+0x58 se leen crudos y se desreferencian donde el asm lo hace. */
extern const gf32 lbl_80278D70;     /* 0.0 */
extern const gf32 lbl_80278D74;     /* 1.0 */
extern const gf32 lbl_80278D88;     /* 0.5 */
s32 fn_8006B4C4(void* m, s32 i, u32 mask, u32 z, void* list);   /* model1.c (bloque de T5.60 en build/t560/mixto/model1/) */
u32 fn_8006AE58(void* node, void* other, void* e);              /* model1.c, sin C del port (no lee r4) */
u32 fn_8006B114(void* node, void* other, void* e);              /* model1.c (no lee r4) */
s32 fn_8003C5F8(u8* c, s32 v);                                  /* battle.c */
void fn_8003CA74(void* node, f32* out);                         /* battle.c: centro de las restricciones activas */
s32 fn_8002A0F4(s32 team, s32 a, u32 mask);                     /* camera.c */
f32 fn_80062090(void);                                          /* stage.c: altura del suelo */
s32 fn_80042254(gf32* v);                                       /* chr_phys.c: ángulo de v */
void PSMTXMultVec(const f32* m, const void* src, void* dst);
f32 PSVECDistance(const void* va, const void* vb);
s32 fn_8005F910(void* obj, void* cp);
s32 fn_8005F73C(void* obj, void* outp);
s32 fn_8005F1E0(void* obj, void* cp, void* outp);
u32 fn_8005FB70(void* obj, void* cp);
s32 fn_8005FAEC(void* obj, void* cp);
s32 fn_8005F888(void* obj, void* cp);
s32 apply_projectile_flags(void* obj, void* cp, s32 kind, s32 hit, void* v);

/* |x| como srawi + xor + subf (sin UB con INT_MIN) */
static s32 pj_abs(s32 x) {
    u32 s = (u32)(x >> 31);

    return (s32)(((u32)x ^ s) - s);
}

/* (s16)(a - b - 0x8000): slwi 16 + srawi 16 */
static s32 pj_d16(s32 a, s32 b) { return (s16)(u16)((u32)a - (u32)b - 0x8000u); }

/* ¿puede o golpear a c? 0 = no (dueño o c sin golpes, o sin golpe), 1 = sí, -1 = c es inmune (ya golpeado por este id,
 * agarrado, en guardia que lo para…). El dueño se vuelve a leer en cada uso, como el asm. */
s32 fn_8005F910(void* obj, void* cp) {
    u8* o = (u8*)obj;
    u8* c = (u8*)cp;
    u8* w = DP(u8, CU32(o, 0x60));
    u32 f, g;

    if (CU32(w, 0x150) & 4) return 0;
    if (CS32(w, 0x868) != 0) return 0;
    if (CS32(o, 0x28) == 0) return 0;
    if (CS32(o, 0x18) == -1) return 0;
    if (fn_8003C5F8(c, CS32(o, 0x2C)) != 0) return -1;
    if (CS32(c, 0x868) != 0) return -1;
    if (CU32(c, 0x150) & 4) return -1;
    if (CS32(c, 0x160) == -1) return -1;
    if (CU32(c, 0x7FC) & 0x8000) return -1;
    if (CU32(DP(u8, CU32(o, 0x60)), 0x7FC) & 0x8000) return -1;
    if (fn_8002A0F4(-1, 6, 8) != 0) return -1;
    if (CU32(c, 0x130) & 4) return -1;
    if (CU32(c, 0x854) & 0x100) return -1;
    if (CU32(DP(u8, CU32(o, 0x60)), 0x148) & 0x8000) return -1;
    if (CU32(c, 0x148) & 0x8000) return -1;
    f = CU32(o, 0x0);
    g = CU32(c, 0x128);
    if (f & 0x80) {
        if (!(g & 0x20)) return 1;
        if (g & 0x10) return 1;
        return -1;
    }
    if (f & 0x40) {
        if (!(g & 0x4000)) return 1;
        return -1;
    }
    if (!(f & 0x100)) return 1;
    if (g & 0x10) return -1;
    if (g & 0x20) return -1;
    return 1;
}

/* o inmune a c: solo prueba las cajas (desde la 2) contra el escenario (fn_8006B4C4 con la lista lbl_80228F28+0x18):
 * 0x100 → flag 0x80; 0x40 y caja con 0x1000 → flag 0x8 y out = matriz de la caja · su +0x10. Sin 0x8000 en +0x10 para
 * en el primer choque. Devuelve siempre 0 (las comprobaciones de las cajas 0 y 1 del asm se saltan). */
s32 fn_8005F73C(void* obj, void* outp) {
    u8* o = (u8*)obj;
    u8* list = lbl_80228F28 + 0x18;
    u32 off = 0x40;
    s32 i;

    for (i = 1; i < CS32(DP(u8, CU32(o, 0x58)), 0x34); i++, off += 0x40) {
        u8* m = DP(u8, CU32(o, 0x58));
        u8* e;

        if (i == 1 || i == 0) continue;
        e = DP(u8, CU32(m, 0x3C) + off);
        if (CU32(e, 0x0) & 3) continue;
        if (CU32(o, 0x10) & 0x100) {
            if (fn_8006B4C4(m, i, 0x1000, 0, list) != 0) {
                CU32(o, 0x10) |= 0x80;
                if (!(CU32(o, 0x10) & 0x8000)) return 0;
            }
        }
        if ((CU32(o, 0x10) & 0x40) && (CU32(e, 0x0) & 0x1000)) {
            if (fn_8006B4C4(DP(void, CU32(o, 0x58)), i, 2, 0, list) != 0) {
                gf32 v[3];   /* sp+0x8: copia de +0x10 (lfs/stfs) */

                v[0].v = CF32(e, 0x10);
                v[1].v = CF32(e, 0x14);
                v[2].v = CF32(e, 0x18);
                PSMTXMultVec(DP(f32, CU32(e, 0x4)), (void*)v, outp);
                CU32(o, 0x10) |= 8;
                if (!(CU32(o, 0x10) & 0x8000)) return 0;
            }
        }
    }
    return 0;
}

/* o contra c, caja a caja: escenario (como fn_8005F73C, desde la caja 2), guardias de c (fn_8006AE58 con su nodo
 * +0x16C, o +0x168 si está en el aire con +0x15C/+0x2BC; flags 0x4000 o 0x200 y 0x1000, y devuelve 0) y el golpe:
 * - proyectil con 0x20000 en +0x9C: distancia del centro de la caja a los puntos medios cadera-hueco 20 y cadera-hueco 17
 *   de c (a la altura del suelo, fn_80062090) < radio → out = ese punto y 4;
 * - si no, fn_8006B114 con el nodo +0x16C → out = punto medio entre la caja y fn_8003CA74, out[3] = 1.0 y 1.
 * out[3] = 0.0 al entrar. Sin golpe, 0. Bug del original: con 0x20000 y la caja con 0x8 (centro interpolado), el
 * resultado de PSMTXMultVec en sp+0x8 se descarta y se interpola con sp+0x2C, el otro punto de la caja (puede venir
 * de una vuelta anterior o ser basura de la pila); aquí sp+0x2C empieza a 0. */
s32 fn_8005F1E0(void* obj, void* cp, void* outp) {
    u8* o = (u8*)obj;
    u8* c = (u8*)cp;
    gf32* out = (gf32*)outp;
    u8* list = lbl_80228F28 + 0x18;
    u32 pr = CU32(o, 0x6C);
    u32 f = CU32(c, 0x128);
    s32 guard = 0;
    u32 nb;
    gf32 a[3];          /* sp+0x8 */
    gf32 b[3];          /* sp+0x2C (ver arriba) */
    gf32 q[3];          /* sp+0x38 */
    u32 off = 0;
    s32 i;

    if ((f & 0x40000) || ((f & 0x30000) && !(f & 0x8000000) && !(CU32(c, 0x12C) & 0x80))) guard = 1;
    nb = CU32(o, 0x0) & 0x1000;
    out[3].v = lbl_80278D70.v;
    b[0].v = 0.0f;
    b[1].v = 0.0f;
    b[2].v = 0.0f;
    for (i = 0; i < CS32(DP(u8, CU32(o, 0x58)), 0x34); i++, off += 0x40) {
        u8* m = DP(u8, CU32(o, 0x58));
        u8* e = DP(u8, CU32(m, 0x3C) + off);
        u32 of;
        s32 hit;

        if (CU32(e, 0x0) & 3) continue;
        if (i != 1 && i != 0) {
            if (CU32(o, 0x10) & 0x100) {
                if (fn_8006B4C4(m, i, 0x1000, 0, list) != 0) {
                    CU32(o, 0x10) |= 0x80;
                    if (!(CU32(o, 0x10) & 0x8000)) return 0;
                }
            }
            if ((CU32(o, 0x10) & 0x40) && (CU32(e, 0x0) & 0x1000)) {
                if (fn_8006B4C4(DP(void, CU32(o, 0x58)), i, 2, 0, list) != 0) {
                    CU32(o, 0x10) |= 8;
                    if (!(CU32(o, 0x10) & 0x8000)) return 0;
                }
            }
        }
        of = CU32(o, 0x10);
        hit = (of >> 5) & 1;
        if (hit && !(of & 0x8000)) {
            u32 g = CU32(c, 0x128);

            if ((g & 0x10C00000) && (CU32(c, 0x14C) & 0xC)) {
                if (fn_8006AE58(DP(void, CU32(c, 0x16C)), DP(void, CU32(o, 0x58)), e) != 0) {
                    if (CU32(c, 0x14C) & 8)
                        CU32(o, 0x10) |= 0x4000;
                    else
                        CU32(o, 0x10) |= 0x200;
                    CU32(o, 0x10) |= 0x1000;
                    CU32(c, 0x12C) |= 0x20;
                    CU32(c, 0x87C) |= 2;
                    return 0;
                }
            } else if (g & 0x80000000) {
                if (((CU32(c, 0x138) & 0x10000000) || (CU32(c, 0x14C) & 0xC)) && CS32(c, 0x15C) != -1 &&
                    CS32(c, 0x2BC) != 0) {
                    if (fn_8006AE58(DP(void, CU32(c, 0x168)), DP(void, CU32(o, 0x58)), e) != 0) {
                        if (CU32(c, 0x14C) & 8)
                            CU32(o, 0x10) |= 0x4000;
                        else
                            CU32(o, 0x10) |= 0x200;
                        CU32(o, 0x10) |= 0x1000;
                        return 0;
                    }
                }
            }
        }
        if (i == 1) continue;
        if (guard != 0 && nb == 0) continue;
        if (hit == 0) continue;
        if (CU32(DP(u8, pr), 0x9C) & 0x20000) {
            u8* s;
            u8* j0;
            u8* j17;
            u8* j20;
            f32 h, y;

            if (CU32(c, 0x12C) & 0x40080) continue;
            PSMTXMultVec(DP(f32, CU32(e, 0x4)), e + 0x20, (void*)a);
            if (CU32(e, 0x0) & 8) {
                h = lbl_80278D88.v;
                a[0].v = PPC_FMADDS(h, b[0].v - CF32(e, 0x30), CF32(e, 0x30));
                a[1].v = PPC_FMADDS(h, b[1].v - CF32(e, 0x34), CF32(e, 0x34));
                a[2].v = PPC_FMADDS(h, b[2].v - CF32(e, 0x38), CF32(e, 0x38));
            }
            s = DP(u8, CU32(DP(u8, CU32(c, 0x110)), 0x3C));
            j20 = DP(u8, CU32(s, 0xEB8));
            j0 = DP(u8, CU32(s, 0xA8));
            h = lbl_80278D88.v;
            q[0].v = PPC_FMADDS(h, CF32(j20, 0x50) - CF32(j0, 0x50), CF32(j0, 0x50));
            q[1].v = PPC_FMADDS(h, CF32(j20, 0x60) - CF32(j0, 0x60), CF32(j0, 0x60));
            q[2].v = PPC_FMADDS(h, CF32(j20, 0x70) - CF32(j0, 0x70), CF32(j0, 0x70));
            j17 = DP(u8, CU32(s, 0xC9C));
            b[0].v = PPC_FMADDS(h, CF32(j17, 0x50) - CF32(j0, 0x50), CF32(j0, 0x50));
            b[1].v = PPC_FMADDS(h, CF32(j17, 0x60) - CF32(j0, 0x60), CF32(j0, 0x60));
            b[2].v = PPC_FMADDS(h, CF32(j17, 0x70) - CF32(j0, 0x70), CF32(j0, 0x70));
            y = fn_80062090();
            b[1].v = y;
            q[1].v = y;
            a[1].v = y;
            if (PSVECDistance((void*)q, (void*)a) < CF32(e, 0x2C)) {
                out[0].v = q[0].v;
                out[1].v = q[1].v;
                out[2].v = q[2].v;
                return 4;
            }
            if (PSVECDistance((void*)b, (void*)a) < CF32(e, 0x2C)) {
                out[0].v = b[0].v;
                out[1].v = b[1].v;
                out[2].v = b[2].v;
                return 4;
            }
        } else {
            f32 h;

            if (fn_8006B114(DP(void, CU32(c, 0x16C)), DP(void, CU32(o, 0x58)), e) == 0) continue;
            PSMTXMultVec(DP(f32, CU32(e, 0x4)), e + 0x20, (void*)b);
            if (CU32(e, 0x0) & 8) {
                h = lbl_80278D88.v;
                b[0].v = PPC_FMADDS(h, b[0].v - CF32(e, 0x30), CF32(e, 0x30));
                b[1].v = PPC_FMADDS(h, b[1].v - CF32(e, 0x34), CF32(e, 0x34));
                b[2].v = PPC_FMADDS(h, b[2].v - CF32(e, 0x38), CF32(e, 0x38));
            }
            fn_8003CA74(DP(void, CU32(c, 0x16C)), (f32*)(void*)q);
            h = lbl_80278D88.v;
            out[0].v = PPC_FMADDS(h, b[0].v - q[0].v, q[0].v);
            out[1].v = PPC_FMADDS(h, b[1].v - q[1].v, q[1].v);
            out[2].v = PPC_FMADDS(h, b[2].v - q[2].v, q[2].v);
            out[3].v = lbl_80278D74.v;
            return 1;
        }
    }
    return 0;
}

/* dirección del golpe respecto a c (c+0x140, que también devuelve; c+0x144 = 0): conserva los bits 0xB0000000 de
 * +0x140 (0xB1000000 con 0x8000 en +0x128); ángulo de referencia: con 0x40000 en el +0x9C del proyectil, el de su
 * posición menos la de c (fn_80042254); si no, o+0x30 + o+0x34 con proyectil+0xF4 + o+0x24 = 0, o+0x30 + o+0x1C, que
 * pasa a o+0x30 + o+0x34 si |o+0x34| > 0x4000 y c mira hacia el golpe (|d| < 0x4000 con 0x400000 en +0x12C, que añade
 * 0x800000; |d| > 0x4000 sin él). Con d = (s16)(c+0x1B0 - ref - 0x8000): 4 (d < 0) u 8, y 1 (|d| < 0x1555) o
 * 2 (|d| > 0x4E38). */
u32 fn_8005FB70(void* obj, void* cp) {
    u8* o = (u8*)obj;
    u8* c = (u8*)cp;
    u8* p = DP(u8, CU32(o, 0x6C));
    u32 r;
    s32 ang, ref, d;

    if (CU32(c, 0x128) & 0x8000)
        r = CU32(c, 0x140) & 0xB1000000;
    else
        r = CU32(c, 0x140) & 0xB0000000;
    if (CU32(p, 0x9C) & 0x40000) {
        gf32 v[3];   /* sp+0x8 */

        ang = CS32(c, 0x1B0);
        v[0].v = CF32(p, 0x100) - CF32(c, 0x19C);
        v[1].v = CF32(p, 0x104) - CF32(c, 0x1A0);
        v[2].v = CF32(p, 0x108) - CF32(c, 0x1A4);
        ref = fn_80042254(v);
    } else {
        ang = CS32(c, 0x1B0);
        if (CU32(p, 0xF4) + CU32(o, 0x24) == 0) {
            ref = (s32)(CU32(o, 0x30) + CU32(o, 0x34));
        } else {
            u32 b30 = CU32(o, 0x30);

            ref = (s32)(b30 + CU32(o, 0x1C));
            if (CU32(c, 0x12C) & 0x400000) {
                if (pj_abs(pj_d16(ang, ref)) < 0x4000 && pj_abs(CS32(o, 0x34)) > 0x4000) {
                    ref = (s32)(b30 + CU32(o, 0x34));
                    r |= 0x800000;
                }
            } else {
                if (pj_abs(pj_d16(ang, ref)) > 0x4000 && pj_abs(CS32(o, 0x34)) > 0x4000) ref = (s32)(b30 + CU32(o, 0x34));
            }
        }
    }
    d = pj_d16(ang, ref);
    r = d < 0 ? r | 4 : r | 8;
    if (pj_abs(d) < 0x1555)
        r |= 1;
    else if (pj_abs(d) > 0x4E38)
        r |= 2;
    CU32(c, 0x140) = r;
    CU32(c, 0x144) = 0;
    return r;
}

/* tipo de golpe: 0x80 normal; con c en el aire (0x80000000 en +0x128) o golpeado de lado (0x30000000 en +0x140), marca
 * 0x2000000 en +0x140 y da 0xA0 si el dueño tiene 2 en +0x138 o su +0x164 (s16; el de su compañero con 0x1000000 y
 * nodo) es 0 */
s32 fn_8005FAEC(void* obj, void* cp) {
    u8* c = (u8*)cp;
    u8* w = DP(u8, CU32(obj, 0x60));
    u32 h = GADDR(w) + 0x164;

    if ((CU32(w, 0x0) & 0x1000000) && CU32(w, 0x974) != 0)
        h = CU32(DP(u8, CU32(DP(u8, CU32(w, 0x974)), 0x4)), 0x0) + 0x164;
    if (!(CU32(c, 0x128) & 0x80000000) && !(CU32(c, 0x140) & 0x30000000)) return 0x80;
    CU32(c, 0x140) |= 0x2000000;
    if (CU32(w, 0x138) & 2) return 0xA0;
    if (DP(gs16, h)->v == 0) return 0xA0;
    return 0x80;
}

/* con 0x8000 en o+0x10 (ya no golpea): ¿puede tocar a c? (dueño y c sin 4 en +0x150, c sin +0x868, o+0x18 != -1 y c
 * sin el id o+0x2C) */
s32 fn_8005F888(void* obj, void* cp) {
    u8* o = (u8*)obj;
    u8* c = (u8*)cp;

    if (CU32(DP(u8, CU32(o, 0x60)), 0x150) & 4) return 0;
    if (CU32(c, 0x150) & 4) return 0;
    if (CS32(c, 0x868) != 0) return 0;
    if (CS32(o, 0x18) == -1) return 0;
    return fn_8003C5F8(c, CS32(o, 0x2C)) == 0;
}

/* o contra los personajes de los equipos distintos de i. Sin 0x8000 en o+0x10: c+0x12C |= 0x2002 con 0x800000 en
 * +0x128; fn_8005F910 → -1: solo el escenario (fn_8005F73C); 1: fn_8005F1E0 y, con golpe, dirección (fn_8005FB70 a
 * c+0x140), tipo (fn_8005FAEC) y o+0x68 = c; con golpe, apply_projectile_flags y, con 0x100000 en el +0x9C del
 * proyectil, o+0x10 &= ~0x160. Después limpia bits de c+0x12C (0x20000000 sin 0x48000 en +0x128 ni 0x4000000 en
 * +0x12C; 0x40002000 sin 0x10000000 ni 0x2000000). Con 0x8000: si fn_8005F888 y fn_8005F1E0, o+0x64 = c y o+0x10 |= 1.
 * El asm devuelve 1 (nadie lo lee) y pasa a apply_projectile_flags el +0x140 previo de c en r8, que no lee; el tipo
 * (r30) no se inicializa hasta el primer golpe (aquí 0, y solo se usa tras darle valor). */
void update_projectile(void* obj, s32 i) {
    u8* o = (u8*)obj;
    u32 pr = CU32(o, 0x6C);
    gf32 v[4];   /* sp+0x8 */
    s32 kind = 0;
    s32 t;

    for (t = 0; t < 4; t++) {
        u32 n;

        if (t == i) continue;
        for (n = CU32(DP(u8, lbl_802261C8[t].v), 0xC); n != 0; n = CU32(DP(u8, n), 0xC)) {
            u8* c = DP(u8, CU32(DP(u8, n), 0x0));
            s32 r;

            if (!(CU32(o, 0x10) & 0x8000)) {
                if (CU32(c, 0x128) & 0x800000) CU32(c, 0x12C) |= 0x2002;
                r = fn_8005F910(o, c);
                if (r == -1) {
                    fn_8005F73C(o, (void*)v);
                    r = 0;
                } else if ((u32)r == 1) {
                    r = fn_8005F1E0(o, c, (void*)v);
                    if (r != 0) {
                        CU32(c, 0x140) = fn_8005FB70(o, c);
                        kind = fn_8005FAEC(o, c);
                        CU32(o, 0x68) = GADDR(c);
                    }
                }
                if (r != 0) {
                    apply_projectile_flags(o, c, kind, r, (void*)v);
                    if (CU32(DP(u8, pr), 0x9C) & 0x100000) CU32(o, 0x10) &= ~0x160u;
                }
                if (!(CU32(c, 0x128) & 0x48000) && !(CU32(c, 0x12C) & 0x4000000)) CU32(c, 0x12C) &= ~0x20000000u;
                if (!(CU32(c, 0x128) & 0x10000000) && !(CU32(c, 0x12C) & 0x2000000)) CU32(c, 0x12C) &= 0xBFFFDFFFu;
            } else if ((u32)fn_8005F888(o, c) == 1) {
                if (fn_8005F1E0(o, c, (void*)v) != 0) {
                    CU32(o, 0x64) = GADDR(c);
                    CU32(o, 0x10) |= 1;
                }
            }
        }
    }
}

/* RKO (10/10/26 17:00) — T5.60: apply_projectile_flags (0x8005D6FC, 0x1AE4 B) desde el asm: aplica a c el golpe de
 * proyectil que update_projectile acaba de confirmar (o = objeto de golpe, dueño W = o+0x60, proyectil P = o+0x6C;
 * kind 0x80/0xA0 de fn_8005FAEC, hit = lo que devolvió fn_8005F1E0, v = punto del golpe). Gemelo de damage_stuff
 * (battle.c) para proyectiles. Daño = o+0x20·kind/128 y aturdimiento = o+0x28·kind/128 (-1 si coinciden: tabla por
 * fuerza). Primero decide si c guarda (blk = 0x42000000, | 4 con 0x20000 en o+0x0) según sus flags +0x128/+0x12C/
 * +0x140/+0x14C/+0x154/+0x854/+0x87C y los de o (0x40/0x80/0x100/0x4000), salvo con 0x4000 en +0x130:
 * - sin guardia: combo (s16 +0x164/+0x166 de W o de su compañero, escalado por las tablas jumptable_8020A218 /
 *   jumptable_8020A1E8 a partir de 2 golpes), daño (damage_multiplier, fn_8003D744), aturdimiento (+0x2E4), flags de
 *   reacción de c (+0x140/+0x144 según o+0x0/o+0x4), agarre (+0x964/+0x968), chakra (fn_8003F4D4), efectos y +0x988;
 * - con guardia: combo a 1, daño/8 (salvo 0x400 en o+0x10 y 4 en o+0x14), retroceso (+0x2D8), chakra y efectos.
 * Al final, el ángulo de c (+0x1F0) hacia W con 0x40 en o+0x14, los flags de c, o y W, c+0x95C = W y la escena
 * (+0x38 de lbl_802261D8.sceneWork) = W. Devuelve 3 o, con guardia, hit (r19). Las tablas de valores por fuerza
 * (o+0x0 & 0x38 = 8, 0x10, 0x20) van como en el asm; los int → float (xoris + 0x4330…) son (f32)(s32). */
extern const gf32 lbl_80278D78, lbl_80278D7C, lbl_80278D80, lbl_80278D84, lbl_80278D8C, lbl_80278D90, lbl_80278D94;
extern const gf32 lbl_80278D98, lbl_80278D9C, lbl_80278DA0, lbl_80278DA4, lbl_80278DA8, lbl_80278DAC, lbl_80278DB0;
extern const gf32 lbl_80278DB4;     /* 2.5 */
extern const gf32 lbl_80278DB8;     /* 0.9375 */
extern const gf32 lbl_80278DBC;     /* 1.5 */
extern const gf32 lbl_80278DC0;     /* 1.1108 */
extern const gf32 lbl_80278DC4;     /* 0.8125 */
extern const gf64 lbl_80278DC8;     /* 0.2 (doble) */
extern const gf32 lbl_80278DD0;     /* 6.0 */
extern const gf32 lbl_80278DD4;     /* 8.0 */
extern const gf32 lbl_80278DD8;     /* 1.25 */
extern const gf32 lbl_80278DDC;     /* 0.828125 */
extern const gf32 lbl_80278DE0;     /* 1.4285 */
extern const gf32 lbl_80278DE4;     /* 0.84375 */
extern const gf32 lbl_80278DE8;     /* 0.205078 */
extern const gf32 lbl_80278DEC;     /* -0.068359 */
extern const gf32 lbl_80278DF0;     /* 1000.0 */
extern const gf32 lbl_80278DF4;     /* 3.0 */
extern const gf32 lbl_80278DF8;     /* 1e-5 */
void fn_8003C6B8(void* cp, s32 v);                                        /* battle.c */
s32 fn_8003D744(void* ap, void* bp, s32 n, s32 k);                        /* battle.c */
void damage_multiplier(void* cp, s32 x);                                  /* battle.c */
void fn_8003F4D4(void* cp, s32 x);                                        /* battle.c */
void fn_8001E990(s32 x, s32 y);                                           /* camera.c (stub) */
void stats_update_longest_combo(s32 n, void* c);                          /* save_data.c */
void unused_8(void* b, void* v, s32 ang, s32 x, s32 d);                   /* code_80033cd0.c (blr) */
void fn_80113F68(void* o, void* v, s32 d);                                /* code_8010a6ac.c (T5.60) */
void fn_80102A28(void* c, u32 x, void* v, s32 n, f32 f);                  /* code_800f7a88.c (stub) */
void fn_80129424(void* a, void* b, void* v, s32 x, s32 y);                /* sin TU (stub; lee r3-r7) */
void fn_8011B47C(void* a, void* b, void* v, s32 d);                       /* sin TU (stub; lee r3-r5) */
void fn_8011B094(void* o, void* a, void* b, void* v, s32 d);              /* sin TU (stub; lee r3-r7) */
void fn_8011376C(s32 k, void* a, void* b, void* v, s32 d, s32 e, s32 f);  /* code_8010a6ac.c (T5.60) */
s32 MATH_atan2(f32 y, f32 x);                                             /* math.c */
void* memcpy(void* dst, const void* src, GSIZE n);

#define AP_S16(a) (DP(gs16, (a))->v)

/* fadds de Gekko con dos NaN: el de frA (a) */
static inline f32 apf_fadds(f32 a, f32 b) { return isnan(a) ? a + a : a + b; }

/* factor de combo por número de golpes k (≥ 2): jumptable_8020A218 con 0x20000000 en W+0x14C, jumptable_8020A1E8 si no */
static f32 apf_combo(u32 f14c, s32 k) {
    if (f14c & 0x20000000) {
        switch (k) {
        case 2: return lbl_80278D78.v;
        case 3: return lbl_80278D7C.v;
        case 4: return lbl_80278D80.v;
        case 5: return lbl_80278D84.v;
        case 6: return lbl_80278D88.v;
        case 7: return lbl_80278D8C.v;
        case 8: return lbl_80278D90.v;
        case 9: return lbl_80278D94.v;
        case 10: return lbl_80278D98.v;
        case 11: return lbl_80278D94.v;
        default: return lbl_80278D9C.v;
        }
    }
    switch (k) {
    case 2: return lbl_80278DA0.v;
    case 3: return lbl_80278D78.v;
    case 4: return lbl_80278DA4.v;
    case 5: return lbl_80278D7C.v;
    case 6: return lbl_80278DA8.v;
    case 7: return lbl_80278D80.v;
    case 8: return lbl_80278DAC.v;
    case 9: return lbl_80278D84.v;
    case 10: return lbl_80278DB0.v;
    case 11: return lbl_80278D88.v;
    default: return lbl_80278D88.v;
    }
}

static void apf_1f4(u8* c, const gf32* a, const gf32* b) {
    CF32(c, 0x1F4) = a->v;
    CF32(c, 0x1F8) = b->v;
}

s32 apply_projectile_flags(void* obj, void* cp, s32 kind, s32 hit, void* vp) {
    u8* o = (u8*)obj;
    u8* c = (u8*)cp;
    u8* W = DP(u8, CU32(o, 0x60));
    u32 pr = CU32(o, 0x6C);                         /* r16 */
    u32 cw = GADDR(W) + 0x164, cw2 = GADDR(W) + 0x166; /* r22, r21 */
    u32 f140, f144, f0, f4;                         /* r26, r25, r28, r27 */
    u32 blk = 0, setc = 0, seto, setw, m40, g, r0;  /* r29, r24, r16, r21 */
    s32 dmg, stun, ret = hit;                       /* r31, r30, r19 */
    int air = 0;

    if ((CU32(W, 0x0) & 0x1000000) && CU32(W, 0x974) != 0) {
        u32 x = CU32(DP(u8, CU32(DP(u8, CU32(W, 0x974)), 0x4)), 0x0);

        cw = x + 0x164;
        cw2 = x + 0x166;
    }
    {
        u32 w154 = CU32(W, 0x154);

        f140 = CU32(c, 0x140);
        f144 = CU32(c, 0x144);
        f0 = CU32(o, 0x0);
        f4 = CU32(o, 0x4);
        if (w154 & 0x40) {
            CU32(o, 0x0) = f0 & ~0x18u;
            f0 = (f0 & ~0x18u) | 0x20;
            CU32(o, 0x0) |= 0x20;
        }
    }
    dmg = (s32)((u32)CS32(o, 0x20) * (u32)kind) / 128;
    stun = (s32)((u32)CS32(o, 0x28) * (u32)kind) / 128;
    if (stun == dmg) stun = -1;
    fn_8003C6B8(c, CS32(o, 0x2C));
    m40 = f0 & 0x40;
    if (m40)
        f140 |= 0x10000;
    else if (f0 & 0x100)
        f140 |= 0x40000;
    else
        f140 |= 0x20000;

    /* ¿guarda c? */
    g = CU32(c, 0x128);
    r0 = g & 0x10C00000;
    if (r0 == 0 && (CU32(c, 0x154) & 0x8000000)) air = 1;
    if ((f0 & 0x4000) && !(g & 0x400000)) {
        if (air) goto decided;
        if (!(CU32(c, 0x12C) & 1)) goto decided;
        if (!(CU32(c, 0x154) & 0x8000) && !(CU32(c, 0x854) & 0x2000)) goto decided;
        if ((CU32(c, 0x140) & 2) && !(CU32(c, 0x14C) & 0x10)) goto decided;
    }
    if (!air && (CU32(c, 0x87C) & 0x10)) {
        if (!(CU32(c, 0x140) & 2) || (CU32(c, 0x14C) & 0x10)) goto guard_kind;
    }
    if (((CU32(c, 0x12C) & 0x42000000) | r0) == 0) goto decided;
guard_kind:
    if (CU32(c, 0x12C) & 0x4000000) goto decided;
    if (m40 || (f0 & 0x80) || (f0 & 0x100)) blk = 0x42000000;
    if (f0 & 0x20000) blk |= 4;
decided:
    if (blk != 0 && !(CU32(c, 0x130) & 0x4000)) goto guard;

    /* golpe sin guardia (lbl_8005D90C) */
    CU32(c, 0x88C) = CU32(DP(u8, pr), 0xF4) + CU32(o, 0x24);
    CS32(c, 0x890) = (s16)(u16)(CU32(o, 0x30) - CU32(o, 0x1C));
    if (!(CU32(c, 0x0) & 0x1000000)) {
        if (CU32(c, 0x12C) & 0x20000000) {
            if (AP_S16(cw) < 0xFF) AP_S16(cw) = (s16)(AP_S16(cw) + 1);
        } else {
            AP_S16(cw) = 1;
        }
        stats_update_longest_combo(AP_S16(cw) + AP_S16(cw2), W);
    }
    CS32(c, 0x894) = AP_S16(cw);
    if (AP_S16(cw) > 1) {
        dmg = PPC_FCTIWZ(PPC_FMULS((f32)dmg, apf_combo(CU32(W, 0x14C), AP_S16(cw))));
        if (dmg < 1) dmg = 1;
        CU32(W, 0x2CC) = CU32(W, 0x2CC) + (u32)dmg;
    } else {
        CU32(W, 0x2CC) = CU32(W, 0x2BC);
    }
    blk = 0x24000000;
    {
        u32 x = CU32(o, 0x0), t = x & 0x38;

        if (x & 0x20000) {
            if (t == 8) {
                fn_8001E990(CS32(W, 0x858), -1);
                apf_1f4(c, &lbl_80278DB4, &lbl_80278DB8);
            } else if (t == 0x10) {
                fn_8001E990(PPC_FCTIWZ(PPC_FMULS(lbl_80278DBC.v, (f32)CS32(W, 0x858))), -1);
                apf_1f4(c, &lbl_80278DB4, &lbl_80278DB8);
            } else if (t == 0x20) {
                fn_8001E990((s32)(CU32(W, 0x858) << 1), -1);
                apf_1f4(c, &lbl_80278DB4, &lbl_80278DB8);
            }
        } else {
            if (t == 8) {
                fn_8001E990(CS32(W, 0x858) / 2, -1);
                apf_1f4(c, &lbl_80278DC0, &lbl_80278DC4);
            } else if (t == 0x10) {
                fn_8001E990(PPC_FCTIWZ((f32)CS32(W, 0x858) / lbl_80278D88.v), -1);
                apf_1f4(c, &lbl_80278DC0, &lbl_80278DC4);
            } else if (t == 0x20) {
                fn_8001E990(CS32(W, 0x858), -1);
                apf_1f4(c, &lbl_80278DC0, &lbl_80278DC4);
            }
        }
    }
    if (dmg < 1) dmg = 1;
    damage_multiplier(c, dmg);
    fn_8003D744(W, c, dmg, 0);
    if (stun == -1) {
        u32 x = CU32(o, 0x0), t = x & 0x38;

        if (x & 0x20000) {
            if (t == 8)
                CS32(c, 0x2E4) = 0x13;
            else if (t == 0x10)
                CS32(c, 0x2E4) = 0x17;
            else if (t == 0x20)
                CS32(c, 0x2E4) = 0x1C;
        } else {
            if (t == 8)
                CS32(c, 0x2E4) = 0x10;
            else if (t == 0x10)
                CS32(c, 0x2E4) = 0x13;
            else if (t == 0x20)
                CS32(c, 0x2E4) = 0x17;
        }
    } else {
        CS32(c, 0x2E4) = stun;
        if (CS32(c, 0x2E4) < 0x10) CS32(c, 0x2E4) = 0x10;
    }
    {
        u32 t = CU32(o, 0x0) & 0x38;

        if (t == 0x10)
            f140 |= 0x20;
        else if (t == 0x20)
            f140 |= 0x40;
        else
            f140 |= 0x10;
    }

    /* reacción de c (lbl_8005E144) */
    {
        u32 h = CU32(c, 0x128);
        u32 h800 = h & 0x800;

        f140 |= 0x4000000;
#define NO854() (!(CU32(c, 0x854) & 0x20))
        if (!h800 && (h & 0x08030000)) {
            f140 |= 0x200080;
        } else if (h800 || (CU32(c, 0x12C) & 0x40000)) {
            f140 &= ~0x100000u;
            if (f4 & 0x200) {
                if (NO854()) {
                    f140 |= 0x80000;
                    f144 |= 0x80;
                    f140 |= 0x80;
                }
            } else if (f0 & 0x80000) {
                f140 |= (h & 0x80) ? 0x80880 : 0x80180;
            } else if (f0 & 0x4000000) {
                f140 |= 0x84080;
            } else if (f0 & 0x10000) {
                f140 |= 0x08080080;
            } else if (f0 & 0x1000000) {
                f140 |= 0x82080;
            } else if (f0 & 0x200000) {
                f140 |= 0x80480;
            } else if (f0 & 0x100000) {
                f140 |= 0x80880;
            } else if (f0 & 0x400000) {
                f140 |= 0x80880;
            } else if (f4 & 0x2000) {
                if (NO854()) f140 |= 0x80880;
            } else if (f4 & 1) {
                if (NO854()) {
                    f140 |= 0x80000;
                    f144 |= 1;
                    f140 |= 0x80;
                }
            } else if (f4 & 0x40) {
                if (NO854()) f140 |= 0x80880;
            } else if (f4 & 2) {
                if (NO854()) {
                    f140 |= 0x80000;
                    f144 |= 2;
                    f140 |= 0x80;
                }
            } else if (f4 & 4) {
                if (NO854()) {
                    f140 |= 0x80000;
                    f144 |= 4;
                    f140 |= 0x80;
                }
            } else if (f4 & 0x100) {
                if (NO854()) {
                    f140 |= 0x80000;
                    f144 |= 0x40;
                    f140 |= 0x80;
                }
            } else if (f4 & 0x800) {
                if (NO854()) f140 |= 0x80880;
            } else {
                f140 |= 0x80880;
            }
        } else if ((h & 0x100) || (f140 & 0x80000000)) {
            CF32(c, 0x1DC) = lbl_80278D70.v;
            CF32(c, 0x1E0) = lbl_80278D70.v;
            if (f4 & 0x200)
                f140 |= 0x80080;
            else if (f0 & 0x80000)
                f140 |= 0x80180;
            else if (f0 & 0x4000000)
                f140 |= 0x84080;
            else if (f0 & 0x10000)
                f140 |= 0x08080080;
            else if (f0 & 0x1000000)
                f140 |= 0x82080;
            else if (f0 & 0x200000)
                f140 |= 0x80480;
            else if (f0 & 0x100000)
                f140 |= 0x80880;
            else if (f0 & 0x400000)
                f140 |= 0x80880;
            else if (f4 & 0x2000)
                f140 |= 0x80080;
            else if (f4 & (1 | 0x40 | 2 | 4 | 0x100 | 0x800))
                f140 |= 0x80880;
        } else {
            CF32(c, 0x1DC) = lbl_80278D70.v;
            CF32(c, 0x1E0) = lbl_80278D70.v;
            if (f4 & 0x200) {
                if (NO854()) {
                    f140 |= 0x80;
                    f144 |= 0x80;
                }
            } else if (f0 & 0x80000) {
                f140 |= 0x180;
            } else if (f0 & 0x4000000) {
                f140 |= 0x84080;
            } else if (f0 & 0x10000) {
                f140 |= 0x08080080;
            } else if (f0 & 0x1000000) {
                f140 |= 0x82080;
            } else if (f0 & 0x200000) {
                f140 |= 0x80480;
            } else if (f0 & 0x100000) {
                f140 |= 0x280;
            } else if (f0 & 0x800000) {
                f140 |= 0x1080;
            } else if (f0 & 0x400000) {
                f140 |= (f140 & 0x80000) ? 0x80180 : 0x80880;
            } else if (f4 & 0x2000) {
                f140 |= 0x80000;
                f144 |= 0x200;
                f140 |= 0x80;
            } else if (f4 & 1) {
                if (NO854()) {
                    f140 |= 0x80;
                    f144 |= 1;
                }
            } else if (f4 & 0x40) {
                if (NO854()) {
                    f140 |= 0x80;
                    f144 |= 0x20;
                }
            } else if (f4 & 2) {
                if (NO854()) {
                    f140 |= 0x80;
                    f144 |= 2;
                }
            } else if (f4 & 4) {
                if (NO854()) {
                    f140 |= 0x80;
                    f144 |= 4;
                }
            } else if (f4 & 0x100) {
                if (NO854()) {
                    f140 |= 0x80;
                    f144 |= 0x40;
                }
            } else if (f4 & 0x800) {
                if (NO854() && CS32(c, 0x1C) != 0xF) {
                    f140 |= 0x80;
                    f144 |= 0x100;
                }
            } else if ((f0 & 0x1000) && (CU32(c, 0x128) & 0x30000) && !(CU32(c, 0x12C) & 0x80)) {
                f140 |= 0x200080;
            }
        }
#undef NO854
    }
    {
        u32 x = CU32(o, 0x0);
        u32 x800 = x & 0x800;

        if (x800 || (x & 2)) f140 |= 0x1000000;
        if (x800 || (x & 0x802) == 0x802) {
            CS32(o, 0x18) = -1;
            CU32(c, 0x148) |= 0x08000000;
            CU32(c, 0x130) |= 0x40000004;
            CU32(W, 0x964) = GADDR(c);
            CU32(c, 0x968) = GADDR(W);
        }
    }
    if (f140 & 0x100000) f140 &= 0xF7FF9B7Fu;
    {
        u32 both = f140 & 0x80080;

        CS32(c, 0x1F0) = (s16)(u16)(CU32(o, 0x30) + CU32(o, 0x34));
        if (both == 0x80080) {
            if (CU32(DP(u8, pr), 0xF4) + CU32(o, 0x24) == 0)
                CS32(o, 0x24) = 0x4000;
            else
                CS32(c, 0x1F0) = (s16)(u16)(CU32(o, 0x30) - CU32(o, 0x1C));
        }
    }
    {
        u32 x = CU32(o, 0x0);

        if (!(x & 2) && !(x & 0x2000))
            fn_8003F4D4(W, PPC_FCTIWZ(PPC_FMULS(lbl_80278DBC.v, (f32)(s32)(CU32(o, 0x20) * 0x3Cu))));
    }
    if (CU32(o, 0x14) & 2) {
        fn_8003F4D4(c, (s32)(0u - CU32(o, 0x20) * 0x32u));
    } else if (!(CU32(c, 0x0) & 0x1000000) || !(CU32(c, 0x150) & 2)) {
        fn_8003F4D4(c, PPC_FCTIWZ(PPC_FMULS(lbl_80278DBC.v,
                                            PPC_FMULS(lbl_80278D7C.v, (f32)(s32)(CU32(o, 0x20) * 0x3Cu)))));
    }
    if (CU32(W, 0x154) & 0x20) damage_multiplier(W, PPC_FCTIWZ(-(lbl_80278DC8.v * (f64)dmg)));
    ret = 3;
    if (!(CU32(W, 0x130) & 0x40)) {
        if (f140 & 0x100000) {
            unused_8(c, vp, CS32(c, 0x1F0), CS32(o, 0x24), dmg);
        } else if (!(CU32(o, 0x14) & 0x20)) {
            u32 x;

            fn_80113F68(o, vp, dmg);
            x = CU32(o, 0x10);
            if (x & 0x1000000)
                fn_80102A28(W, GADDR(c), vp, 0xA, lbl_80278DD0.v);
            else if (x & 0x4000000)
                fn_80102A28(W, GADDR(c), vp, 0xC, lbl_80278DD4.v);
            else if (x & 0x10000)
                fn_80129424(W, c, vp, CS32(o, 0x1C), CS32(o, 0x24));
        }
    }
    CU32(c, 0x87C) |= 4;
    seto = setc | 1;
    setw = 1;
    if (CU32(o, 0x14) & 1) memcpy(c + 0x988, o + 0x3C, 0x1C);
    goto tail;

guard: {
    /* golpe guardado (lbl_8005E948) */
    u32 gb;

    AP_S16(cw) = 1;
    AP_S16(cw2) = 0;
    CS32(c, 0x894) = AP_S16(cw);
    if (!(CU32(o, 0x10) & 0x400) || !(CU32(o, 0x14) & 4)) {
        s32 d8 = dmg / 8;

        if (d8 < 1) d8 = 1;
        damage_multiplier(c, d8);
    }
    CU32(c, 0x88C) = CU32(DP(u8, pr), 0xF4) + CU32(o, 0x24);
    CS32(c, 0x890) = (s16)(u16)(CU32(o, 0x30) - CU32(o, 0x1C));
    CS32(c, 0x1F0) = (s16)(u16)(CU32(o, 0x30) + CU32(o, 0x34));
    if (CU32(DP(u8, pr), 0xF4) + CU32(o, 0x24) == 0) CS32(o, 0x24) = 0x4000;
    gb = blk & 4;
    {
        u32 t = CU32(o, 0x0) & 0x38;

        if (gb) {
            if (t == 8 || t == 0x10 || t == 0x20) apf_1f4(c, &lbl_80278DB4, &lbl_80278DB8);
        } else if (t == 8) {
            apf_1f4(c, &lbl_80278DC0, &lbl_80278DC4);
        } else if (t == 0x10) {
            apf_1f4(c, &lbl_80278DD8, &lbl_80278DDC);
        } else if (t == 0x20) {
            apf_1f4(c, &lbl_80278DE0, &lbl_80278DE4);
        }
    }
    if (!(CU32(c, 0x134) & 0x40) && (f0 & 0x20000)) fn_8001E990((s32)((u32)dmg * 3u) / 2, 4);
    if (gb) {
        if (stun == -1) {
            u32 t = CU32(o, 0x0) & 0x38;

            if ((CU32(c, 0x128) & 0x800) || (CU32(c, 0x12C) & 0x40000)) {
                if (t == 8)
                    CS32(c, 0x2D8) = 9;
                else if (t == 0x10)
                    CS32(c, 0x2D8) = 0xB;
                else if (t == 0x20)
                    CS32(c, 0x2D8) = 0xD;
            } else {
                if (t == 8)
                    CS32(c, 0x2D8) = 0x12;
                else if (t == 0x10)
                    CS32(c, 0x2D8) = 0x16;
                else if (t == 0x20)
                    CS32(c, 0x2D8) = 0x1B;
            }
        } else {
            CS32(c, 0x2D8) = stun;
        }
        if (CS32(c, 0x2D8) < 0x10)
            CS32(c, 0x2D8) = 0x10;
        else if (CS32(c, 0x2D8) > 0x78)
            CS32(c, 0x2D8) = 0x78;
        CU32(c, 0x2D8) = CU32(c, 0x2D8) - 0x10;
    } else {
        if (stun == -1) {
            u32 t = CU32(o, 0x0) & 0x38;   /* el asm mira +0x128/+0x12C, pero las dos ramas ponen lo mismo */

            if (t == 8)
                CS32(c, 0x2D8) = 0xF;
            else if (t == 0x10)
                CS32(c, 0x2D8) = 0x13;
            else if (t == 0x20)
                CS32(c, 0x2D8) = 0x18;
        } else {
            CS32(c, 0x2D8) = stun;
        }
        if (CS32(c, 0x2D8) < 6)
            CS32(c, 0x2D8) = 6;
        else if (CS32(c, 0x2D8) > 0x18)
            CS32(c, 0x2D8) = 0x18;
        CU32(c, 0x2D8) = CU32(c, 0x2D8) - 2;
    }
    {
        u32 x = CU32(o, 0x0);

        if (!(x & 2) && !(x & 0x2000))
            fn_8003F4D4(W, (s32)((u32)((s32)(CU32(o, 0x20) * 0x3Cu) / 4) << 1));
    }
    if (!(CU32(c, 0x0) & 0x1000000) || !(CU32(c, 0x150) & 2)) {
        s32 q = (s32)(CU32(o, 0x20) * 0x3Cu) / 3;

        fn_8003F4D4(c, PPC_FCTIWZ(PPC_FMULS(lbl_80278DBC.v, (f32)q)));
    }
    {
        u32 h = CU32(c, 0x128);

        if (!(h & 0x80000000) && (h & 0x800)) {
            CF32(c, 0x1DC) = lbl_80278DE8.v;
            CF32(c, 0x1E0) = lbl_80278DEC.v;
            CF32(c, 0x1DC) = PPC_FMULS(lbl_80278DF0.v, CF32(c, 0x1DC)) / (f32)CS32(c, 0x858);
        }
    }
    {
        u32 x = CU32(o, 0x0);

        if (x & 2) f144 |= 0x10;
        if (!(CU32(c, 0x134) & 0x40)) {
            u32 t = x & 0x38;   /* las dos ramas del asm (con y sin gb) son iguales */

            if (t == 8)
                fn_8001E990(CS32(W, 0x858) / 3, -1);
            else if (t == 0x10)
                fn_8001E990(CS32(W, 0x858) / 2, -1);
            else if (t == 0x20)
                fn_8001E990(CS32(W, 0x858), -1);
        }
    }
    if (!(CU32(W, 0x130) & 0x40) && !(CU32(c, 0x134) & 0x10)) {
        if ((CU32(c, 0x854) & 0x40) && !(CU32(c, 0x12C) & 0x80) && !(f0 & 0x20000)) {
            fn_8011B47C(W, c, vp, dmg);
            fn_8011B094(o, W, c, vp, dmg);
        } else if (!(CU32(o, 0x14) & 0x20) && !(f140 & 0x80000)) {
            u32 x = CU32(o, 0x10);

            if (x & 0x1000000)
                fn_80102A28(W, GADDR(c), vp, 2, lbl_80278DF4.v);
            else if (x & 0x4000000)
                fn_80102A28(W, GADDR(c), vp, 4, lbl_80278DD0.v);
            fn_8011376C(1, W, c, vp, dmg, CS32(DP(u8, pr), 0xF0), CS32(DP(u8, pr), 0xF4));
        }
    }
    seto = setc | 2;
    if ((CU32(o, 0x10) & 0x400) && (CU32(o, 0x14) & 4)) seto |= 0x200;
    CU32(c, 0x87C) |= 8;
    setc |= 0x20;
    setw = 2;
    {
        u32 h = CU32(c, 0x128);

        if (!(h & 0x80000000) && (f0 & 0x20000)) {
            if (f0 & 0x480000) {
                f140 |= 0x80800;
            } else if ((h & 0x800) || (CU32(c, 0x12C) & 0x40000)) {
                if (f0 & 0x4000000) f140 |= 0x84000;
                if (f0 & 0x10000) f140 |= 0x08080000;
            }
        }
        if (f140 & 0x100000) f140 &= 0xF7FF9B7Fu;
        if ((h & 0x400000) && (f0 & 2)) CU32(c, 0x954) = GADDR(W);
    }
}
tail:
    if (CU32(o, 0x14) & 0x40) {
        gf32* v = (gf32*)vp;
        gf32 d[3];   /* sp+0x8 */
        f32 m, k;

        d[0].v = CF32(W, 0x19C) - v[0].v;
        d[1].v = CF32(W, 0x1A0) - v[1].v;
        d[2].v = CF32(W, 0x1A4) - v[2].v;
        m = PSVECMag((void*)d);
        if (lbl_80278D70.v == m) {   /* fcmpu + beq: NaN no */
            d[0].v = apf_fadds(d[0].v, lbl_80278DF8.v);
            m = PSVECMag((void*)d);
        }
        k = lbl_80278D74.v / m;
        d[0].v = PPC_FMULS(d[0].v, k);
        d[1].v = PPC_FMULS(d[1].v, k);
        d[2].v = PPC_FMULS(d[2].v, k);
        CS32(c, 0x1F0) = (s16)(u16)MATH_atan2(d[0].v, -d[2].v);
    }
    if ((f0 & 0x20000000) && (blk & 0x04000000)) f140 |= 0x8000;
    CU32(c, 0x140) = f140;
    CU32(c, 0x144) = f144;
    CU32(c, 0x12C) = (CU32(c, 0x12C) & ~0x06000000u) | blk;
    CU32(o, 0x10) |= seto;
    CU32(c, 0x12C) |= setc;
    CU32(W, 0x87C) |= setw;
    CU32(c, 0x95C) = GADDR(W);
    CU32(DP(u8, lbl_802261D8.sceneWork), 0x38) = GADDR(W);
    return ret;
}
#undef AP_S16
/* RKO (30/10/26 08:02) — T5.79 (P3): las que quedaban sin C del port en este trozo, desde el asm: los volcados de depuración de los
 * lanzamientos (fn_8005FD4C/FD8C/FDC8, llamados desde chr_util.c) y los manejadores del grupo 0x23 que ningún guion
 * alcanza (fn_80060D04 y sus dos vacías, fn_800612AC, fn_80061510, fn_80061764, fn_80061870, fn_8006196C, fn_800619CC,
 * fn_80061E08, fn_80061FF4). Modelos: m+0x3C huecos de 0xB4 B con el JObj en +0xA8; direcciones en u32 (mulli/add de 32
 * bits, como fn_800611B4) y el JObj se vuelve a leer del hueco en cada uso, como el asm. */
extern u8 lbl_80201350[];   /* "%08x %d %d %d…" de los lanzamientos (+0x7FC) */
extern u8 lbl_8020136C[];   /* … de los agarres (+0x80C) */
extern u8 lbl_80201384[];   /* … del estado de +0x550 */
int GLIB_DPrintf(const char* fmt, ...);   /* code_8000e000.c */
void HSD_JObjSetFlagsAll(void* jobj, u32 flags);
void HSD_JObjClearFlagsAll(void* jobj, u32 flags);
void fn_8005FD4C(void* c, s32 x);
void fn_8005FD8C(void* c, s32 x);
void fn_8005FDC8(void* c, s32 x);
void fn_80060D04(void* s, s32 b);
void fn_80060DA8(void* e, s32 b);
void fn_80060DAC(void* e, s32 b);
s32 fn_800612AC(void* m, s32 slot, s32 x);
s32 fn_80061510(void* m, s32 slot, s32 x);
s32 fn_80061764(void* m, s32 slot);
s32 fn_80061870(void* m, s32 slot);
void fn_8006196C(void);
void fn_800619CC(void* s, s32 n);
void fn_80061E08(void* s, s32 b, s32 c);
void fn_80061FF4(void* m, s32 slot);

/* volcados de depuración (el x que pasa chr_util.c no se lee) */
void fn_8005FD4C(void* c, s32 x) {
    (void)x;
    GLIB_DPrintf((const char*)lbl_80201350, CU32(c, 0x7FC), (s32)CS16(c, 0x800), (s32)CS16(c, 0x802), CU32(c, 0x2F8));
}

void fn_8005FD8C(void* c, s32 x) {
    (void)x;
    GLIB_DPrintf((const char*)lbl_8020136C, CU32(c, 0x80C), (s32)CS16(c, 0x810), (s32)CS16(c, 0x812));
}

void fn_8005FDC8(void* c, s32 x) {
    (void)x;
    GLIB_DPrintf((const char*)lbl_80201384, CU32(c, 0x550), (s32)CS16(c, 0x554), (s32)CS16(c, 0x556));
}

/* vacías en el DOL (blr): las llama fn_80060D04 con (entrada, b) */
void fn_80060DA8(void* e, s32 b) {
    (void)e;
    (void)b;
}

void fn_80060DAC(void* e, s32 b) {
    (void)e;
    (void)b;
}

/* 0x23/03: recorre las dos tablas del escenario s (+0x38 nº y +0x3C tabla de 0x10 B; +0x40 nº y +0x44 tabla de 0x34 B)
 * llamando a las vacías de arriba; la cuenta y la tabla se releen en cada vuelta (como el asm). Las entradas solo se
 * pasan (nadie las lee): GP_RAW. */
void fn_80060D04(void* s, s32 b) {
    u32 off = 0;
    s32 i;

    for (i = 0; i < CS32(s, 0x38); i++, off += 0x10) fn_80060DAC(GP_RAW(void, CU32(s, 0x3C) + off), b);
    off = 0;
    for (i = 0; i < CS32(s, 0x40); i++, off += 0x34) fn_80060DA8(GP_RAW(void, CU32(s, 0x44) + off), b);
}

#define P3_SLOTJ(m, off) (DP(gu32, CU32(m, 0x3C) + (off) + 0xA8)->v)

/* HSD_JObjSetupMatrix en línea (sin USER_DEF_MTX 0x00800000 y con MTX_DIRTY 0x40) y la matriz del JObj del hueco en la
 * vista de la cámara 0 (lbl_802770A8+0x54) → mtx; devuelve 1 si su z de vista es >= 0 (detrás de la cámara; fcmpo +
 * cror: con NaN no). El __assert de «jobj» del asm queda detrás del NULL: inalcanzable. */
static s32 p3_slot_behind(void* m, u32 off, gf32* mtx) {
    u32 j = P3_SLOTJ(m, off);

    if (j != 0) {
        u32 f = CU32(DP(u8, j), 0x14);

        if (!(f & 0x00800000) && (f & 0x40)) HSD_JObjSetupMatrixSub(DP(void, j));
    }
    PSMTXConcat((const f32*)(void*)(DP(u8, lbl_802770A8.v) + 0x54), (const f32*)(void*)(DP(u8, P3_SLOTJ(m, off)) + 0x44),
                (f32*)(void*)mtx);
    return mtx[11].v >= lbl_80278E2C.v;
}

/* común de fn_800612AC y fn_80061510: 1 si el JObj del hueco está detrás de la cámara o si el ángulo de su posición de
 * mundo (+0x50/+0x60/+0x70) respecto al centro del escenario (fn_80062050: x de +0xC, y 0, z de +0x2C), normalizada
 * (norma 0: x + 1e-5 y otra vez), da |(s16)((s16)(0x4000 - atan) - cámara)| < lim (con signo); 0 si no; -1 si la
 * posición es el origen exacto (fcmpu: con NaN no lo es), y entonces el llamador sale con 0 sin tocar nada. */
static s32 p3_slot_facing(void* m, u32 off, s32 lim) {
    gf32 mtx[12];   /* sp+0x20 */
    gf32 v[3];      /* sp+0x14 */
    u8* jj;
    f32 cx, cz, mag, k;
    s32 a, d;

    if (p3_slot_behind(m, off, mtx)) return 1;
    jj = DP(u8, P3_SLOTJ(m, off));
    v[0].v = CF32(jj, 0x50);
    v[1].v = CF32(jj, 0x60);
    v[2].v = CF32(jj, 0x70);
    if (lbl_80278E2C.v == v[0].v && lbl_80278E2C.v == v[1].v && lbl_80278E2C.v == v[2].v) return -1;
    cx = CF32(fn_80062050(), 0xC);
    cz = CF32(fn_80062050(), 0x2C);
    v[0].v = PPC_FSUBS(v[0].v, cx);
    v[1].v = PPC_FSUBS(v[1].v, lbl_80278E2C.v);
    v[2].v = PPC_FSUBS(v[2].v, cz);
    mag = PSVECMag((const void*)v);
    if (lbl_80278E2C.v == mag) {
        v[0].v = PPC_FADDS(v[0].v, lbl_80278E4C.v);
        mag = PSVECMag((const void*)v);
    }
    k = PPC_FDIVS(lbl_80278E48.v, mag);
    v[0].v = PPC_FMULS(v[0].v, k);
    v[1].v = PPC_FMULS(v[1].v, k);
    v[2].v = PPC_FMULS(v[2].v, k);
    a = (s16)((u32)0x4000 - (u32)MATH_vec_zx_atan2((void*)v));
    d = (s16)((u32)a - (u32)lbl_802770AC.v);
    return pj_abs(d) < lim;
}

/* 0x23/0C: oculta el JObj del hueco (bit 0x10 en todo su árbol) si mira hacia la cámara (p3_slot_facing) y lo muestra si
 * no; devuelve ese 1/0 (0 sin tocar nada con el JObj en el origen) */
s32 fn_800612AC(void* m, s32 slot, s32 x) {
    u32 off = (u32)slot * 0xB4;
    s32 r = p3_slot_facing(m, off, x);

    if (r < 0) return 0;
    if (r)
        HSD_JObjSetFlagsAll(DP(void, P3_SLOTJ(m, off)), 0x10);
    else
        HSD_JObjClearFlagsAll(DP(void, P3_SLOTJ(m, off)), 0x10);
    return r;
}

/* 0x23/0B: lo mismo, pero marca el resultado en el bit 2 de los flags del modelo (+0x0) */
s32 fn_80061510(void* m, s32 slot, s32 x) {
    s32 r = p3_slot_facing(m, (u32)slot * 0xB4, x);

    if (r < 0) return 0;
    if (r)
        CU32(m, 0x0) |= 2;
    else
        CU32(m, 0x0) &= ~2u;
    return r;
}

/* 0x23/0A: solo la prueba de z: oculta el JObj del hueco si está detrás de la cámara (y lo muestra si no) */
s32 fn_80061764(void* m, s32 slot) {
    u32 off = (u32)slot * 0xB4;
    gf32 mtx[12];   /* sp+0x8 */
    s32 r = p3_slot_behind(m, off, mtx);

    if (r)
        HSD_JObjSetFlagsAll(DP(void, P3_SLOTJ(m, off)), 0x10);
    else
        HSD_JObjClearFlagsAll(DP(void, P3_SLOTJ(m, off)), 0x10);
    return r;
}

/* 0x23/09: la prueba de z en el bit 2 de los flags del modelo */
s32 fn_80061870(void* m, s32 slot) {
    gf32 mtx[12];   /* sp+0x8 */
    s32 r = p3_slot_behind(m, (u32)slot * 0xB4, mtx);

    if (r)
        CU32(m, 0x0) |= 2;
    else
        CU32(m, 0x0) &= ~2u;
    return r;
}

/* 0x23/04: vacía en el DOL (blr) */
void fn_8006196C(void) {}

/* 0x23/08: +0x5C += n (sin el bit 0x2000 de +0x0) mientras sea < 2000 y no tenga el bit 0x20; al llegar a 2000, bit 0x20 */
void fn_800619CC(void* s, s32 n) {
    u32 f = CU32(s, 0x0);
    s32 v;

    if (f & 0x20) return;
    v = CS32(s, 0x5C);
    if (v >= 2000) return;
    if (!(f & 0x2000)) CS32(s, 0x5C) = (s32)((u32)v + (u32)n);
    if (CS32(s, 0x5C) < 2000) return;
    CU32(s, 0x0) |= 0x20;
}

/* 0x23/05: en el DOL solo lee +0x4C y lo compara con 0 sin usarlo (un if vacío): nada que hacer */
void fn_80061E08(void* s, s32 b, s32 c) {
    (void)s;
    (void)b;
    (void)c;
}

/* 0x23/10: copia la matriz del JObj del hueco (+0x44, 0x30 B) a la del escenario (sceneWork+0x3C → +0x7C), si existen */
void fn_80061FF4(void* m, s32 slot) {
    u32 sw = lbl_802261D8.sceneWork;
    u32 o;

    if (sw == 0) return;
    o = CU32(DP(u8, sw), 0x3C);
    if (o == 0) return;
    memcpy(DP(u8, o) + 0x7C, DP(u8, P3_SLOTJ(m, (u32)slot * 0xB4)) + 0x44, 0x30);
}
#undef P3_SLOTJ
#endif
