/* RKO (08/10/26 13:50) — T5.54: game/code_80015200.c (0x80015200-0x80016B4C, G4NJDA; trozo sin nombre en el hueco entre tsk.c y chr_act.c, sin parches de SCON4; decomp propio desde el asm de GNT4): pantalla de depuración y sonidos de personaje (SomethingDisplay, debug_mode_print, sound_effect_randomize, sound_chr_hit_noise y vecinas, 12 funciones). En el DOL, su asm original; en el port, C de lo que se alcanza. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void GLIB_DPrintf();
void HSD_Rand();
void PSMTXIdentity();
extern u8 jumptable_80207030[];
extern u8 jumptable_80207064[];
extern u8 jumptable_80207090[];
extern u8 jumptable_802070BC[];
extern u8 jumptable_802070E8[];
extern u8 jumptable_80207114[];
extern u8 jumptable_80207140[];
extern u8 jumptable_8020716C[];
extern u8 lbl_801FDE38[];
extern u8 lbl_801FE174[];
extern u8 lbl_801FE1A4[];
extern u8 lbl_801FE25C[];
extern u8 lbl_80206330[];
extern u8 lbl_80222EB0[];
extern u8 lbl_80222FB0[];
extern u8 lbl_802231A8[];
extern u8 lbl_802233A8[];
extern u8 lbl_8022342C[];
extern u8 lbl_802240A8[];
extern const u8 lbl_802781A8[2];
extern const u8 lbl_802781B0[2];
extern const gf32 lbl_802783E0;
extern const gf32 lbl_802783E4;
extern const gf32 lbl_802783E8;
extern const u8 lbl_802783EC[5];
extern const u8 lbl_802783F4[2];
extern const u8 lbl_802783F8[2];
extern const u8 lbl_802783FC[2];
extern const gf32 lbl_80278400;
extern const gf32 lbl_80278404;
extern const gf32 lbl_80278408;
extern const gf32 lbl_8027840C;
extern const gf32 lbl_80278410;
extern const gf32 lbl_80278414;
extern const gf32 lbl_80278418;
extern const gf32 lbl_8027841C;
extern const gf32 lbl_80278420;
extern const u8 lbl_80278424[5];
extern const gf32 lbl_8027842C;
extern const u8 lbl_80278430[5];
extern const gf32 lbl_80278438;
extern const gf32 lbl_8027843C;
extern const u8 lbl_80278440[2];
extern const u8 lbl_80278444[3];
extern const gf32 lbl_80278448;
extern const u8 lbl_8027844C[3];
extern const u8 lbl_80278450[3];
extern const gf32 lbl_80278454;
extern const u8 lbl_80278458[3];
extern const gf32 lbl_8027845C;
extern const u8 lbl_80278460[3];
extern const gf32 lbl_80278464;
extern const u8 lbl_80278468[3];
extern const u8 lbl_8027846C[3];
extern const u8 lbl_80278470[3];
extern const u8 lbl_80278474[3];
extern const u8 lbl_80278478[3];
void memset();
void unused_1();
void unused_2();
void unused_3();
void unused_4();
void unused_5();
void unused_6();
void SomethingDisplay();
void debug_mode_print();
void debug_print_flags();
void debug_print_values_1();
void debug_print_values_2();
void debug_print_values_3();
void sound_effect_randomize();
void sound_id_land();
void sound_id_run();
void sound_id_walk();
void sound_chr_hit_noise();
void unused_switch();

asm void SomethingDisplay() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    li r4, 0x0
    stw r0, 0x14(r1)
    addi r3, r3, lbl_8022342C@l
    li r5, 0xc78
    bl memset
    lis r3, lbl_802231A8@ha
    li r4, 0x0
    addi r3, r3, lbl_802231A8@l
    li r5, 0x40
    bl memset
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    bl PSMTXIdentity
    lis r4, lbl_8022342C@ha
    lis r3, lbl_802231A8@ha
    addi r5, r4, lbl_8022342C@l
    li r6, 0x0
    li r4, 0x4
    li r0, 0x1
    stwu r4, lbl_802231A8@l(r3)
    stw r6, 0xc60(r5)
    stw r6, 0xc64(r5)
    stw r6, 0xc68(r5)
    stw r6, 0xc6c(r5)
    stw r6, 0xc70(r5)
    stw r6, 0xc74(r5)
    stw r0, 0x4(r3)
    stw r6, 0x8(r3)
    stw r6, 0x34(r3)
    stw r6, 0x38(r3)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void debug_mode_print() {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    lis r4, lbl_801FDE38@ha
    stw r0, 0x74(r1)
    stmw r17, 0x34(r1)
    mr r26, r3
    addi r24, r4, lbl_801FDE38@l
    lwz r0, 0x110(r3)
    lis r3, lbl_802240A8@ha
    lwz r18, 0x4(r26)
    addi r27, r3, lbl_802240A8@l
    cmplwi r0, 0x0
    beq lbl_80015BAC
    lwz r3, 0x114(r26)
    cmplwi r3, 0x0
    beq lbl_80015BAC
    lwz r0, 0x1c(r3)
    cmplwi r0, 0x0
    beq lbl_80015BAC
    lis r3, lbl_80222FB0@ha
    lha r6, lbl_80222FB0@l(r3)
    extsh. r0, r6
    beq lbl_80015320
    lis r3, lbl_80222EB0@ha
    slwi r0, r18, 6
    addi r3, r3, lbl_80222EB0@l
    add r3, r3, r0
    lwz r0, 0x28(r3)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_80015320
    slwi r5, r18, 1
    addi r4, r27, 0xa98
    lhax r3, r4, r5
    addi r0, r3, 0x1
    sthx r0, r4, r5
lbl_80015320:
    extsh. r0, r6
    bne lbl_80015340
    addi r3, r27, 0xa50
    slwi r0, r18, 2
    add r4, r3, r0
    lha r3, 0x2(r4)
    addi r0, r3, 0x1
    sth r0, 0x2(r4)
lbl_80015340:
    slwi r31, r18, 1
    addi r30, r27, 0xa80
    lhax r6, r30, r31
    extsh. r0, r6
    blt lbl_800155E8
    lwz r3, 0x2b4(r26)
    cmpwi r3, -0x1
    bne lbl_80015378
    lwz r0, 0x2b0(r26)
    cmpwi r0, 0x0
    bne lbl_80015380
    lwz r0, 0x2ac(r26)
    cmpwi r0, 0x0
    bne lbl_80015380
lbl_80015378:
    cmpwi r3, 0x0
    bne lbl_800155E8
lbl_80015380:
    extsh. r0, r6
    bne lbl_800153A0
    slwi r0, r18, 2
    addi r3, r27, 0xa50
    li r4, 0x0
    li r5, 0x0
    sthx r4, r3, r0
    b lbl_800153C0
lbl_800153A0:
    slwi r3, r18, 2
    addi r4, r27, 0xa50
    lhax r5, r4, r3
    cmpwi r5, 0xa
    bge lbl_800153C0
    addi r0, r5, 0x1
    sthx r0, r4, r3
    extsh r5, r0
lbl_800153C0:
    lwz r0, 0x2b0(r26)
    mulli r4, r18, 0x84
    addi r8, r27, 0x420
    srawi r0, r0, 8
    mulli r3, r5, 0xc
    cmpwi r6, 0x2
    addze r9, r0
    add r6, r8, r4
    add r7, r4, r3
    extsh r0, r9
    sthx r9, r8, r7
    add r6, r6, r3
    lwz r7, 0x2ac(r26)
    srawi r7, r7, 8
    addze r7, r7
    subf r7, r0, r7
    sth r7, 0x2(r6)
    extsh r8, r7
    bne lbl_800154F4
    lwz r7, 0x114(r26)
    lfs f1, lbl_802783E4(r2)
    lwz r6, 0x1c(r7)
    lfs f0, lbl_802783E8(r2)
    lfs f2, 0xc(r6)
    fmuls f1, f1, f2
    fcmpo cr0, f1, f0
    ble lbl_80015444
    lfs f0, lbl_802783E0(r2)
    fadds f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r6, 0xc(r1)
    b lbl_80015458
lbl_80015444:
    lfs f0, lbl_802783E0(r2)
    fsubs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r6, 0x14(r1)
lbl_80015458:
    subic. r6, r6, 0x1
    bge lbl_80015464
    li r6, 0x0
lbl_80015464:
    lfs f2, lbl_802783E4(r2)
    lfs f1, 0xc(r7)
    lfs f0, lbl_802783E8(r2)
    fmuls f1, f2, f1
    fcmpo cr0, f1, f0
    ble lbl_80015494
    lfs f0, lbl_802783E0(r2)
    fadds f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r7, 0x1c(r1)
    b lbl_800154A8
lbl_80015494:
    lfs f0, lbl_802783E0(r2)
    fsubs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r7, 0x24(r1)
lbl_800154A8:
    subic. r7, r7, 0x1
    bge lbl_800154B4
    li r7, 0x0
lbl_800154B4:
    subf r7, r7, r6
    addi r6, r27, 0x420
    subf r7, r0, r7
    add r6, r6, r4
    subf r7, r8, r7
    add r9, r6, r3
    sth r7, 0x4(r9)
    sth r7, 0x8(r9)
    lha r7, 0x4(r9)
    lha r6, -0x8(r9)
    add r7, r7, r8
    add r0, r0, r7
    subf r0, r0, r6
    sth r0, -0x8(r9)
    sth r0, -0x4(r9)
    b lbl_80015594
lbl_800154F4:
    lwz r6, 0x114(r26)
    lfs f2, lbl_802783E4(r2)
    lwz r6, 0x1c(r6)
    lfs f0, lbl_802783E8(r2)
    lfs f1, 0xc(r6)
    fmuls f1, f2, f1
    fcmpo cr0, f1, f0
    ble lbl_8001552C
    lfs f0, lbl_802783E0(r2)
    fadds f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r6, 0x24(r1)
    b lbl_80015540
lbl_8001552C:
    lfs f0, lbl_802783E0(r2)
    fsubs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r6, 0x1c(r1)
lbl_80015540:
    subic. r7, r6, 0x1
    bge lbl_8001554C
    li r7, 0x0
lbl_8001554C:
    addi r6, r27, 0x420
    subf r7, r0, r7
    add r0, r6, r4
    cmpwi r5, 0x0
    subf r6, r8, r7
    add r8, r0, r3
    sth r6, 0x4(r8)
    sth r6, 0x8(r8)
    beq lbl_80015594
    addi r6, r27, 0xa50
    slwi r0, r18, 2
    add r6, r6, r0
    lha r7, -0xc(r8)
    lha r0, 0x2(r6)
    lha r6, -0xa(r8)
    subf r0, r7, r0
    subf r0, r6, r0
    sth r0, -0x4(r8)
lbl_80015594:
    addi r6, r27, 0xa50
    slwi r0, r18, 2
    add r6, r6, r0
    slwi r7, r5, 2
    li r0, 0x0
    addi r5, r27, 0x210
    sth r0, 0x2(r6)
    addi r0, r27, 0x420
    add r0, r0, r4
    add r6, r0, r3
    lwz r4, 0x2bc(r26)
    mulli r8, r18, 0x2c
    addi r3, r27, 0x0
    sth r4, 0xa(r6)
    lwz r0, 0x2c8(r26)
    add r4, r8, r7
    sth r0, 0x6(r6)
    lwz r0, 0x138(r26)
    stwx r0, r5, r4
    lwz r0, 0x13c(r26)
    stwx r0, r3, r4
lbl_800155E8:
    addi r3, r24, 0x24c
    crclr 6
    bl GLIB_DPrintf
    mulli r3, r18, 0x84
    addi r23, r27, 0x420
    addi r0, r27, 0x210
    addi r21, r27, 0x0
    mulli r4, r18, 0x2c
    addi r20, r27, 0xa98
    add r23, r23, r3
    slwi r25, r18, 2
    add r22, r0, r4
    addi r19, r27, 0xa50
    add r21, r21, r4
    li r27, 0x0
    li r17, 0x0
    li r28, 0x0
    li r29, 0x0
    b lbl_80015B34
lbl_80015634:
    lhax r0, r20, r31
    clrlwi. r0, r0, 31
    bne lbl_80015694
    lha r18, 0x6(r23)
    lha r17, 0xa(r23)
    cmpw r18, r17
    bne lbl_80015670
    lha r4, 0x0(r23)
    mr r7, r18
    lha r5, 0x2(r23)
    addi r3, r24, 0x26c
    lha r6, 0x4(r23)
    crclr 6
    bl GLIB_DPrintf
    b lbl_800158AC
lbl_80015670:
    lha r4, 0x0(r23)
    mr r7, r17
    lha r5, 0x2(r23)
    mr r8, r18
    lha r6, 0x4(r23)
    addi r3, r24, 0x290
    crclr 6
    bl GLIB_DPrintf
    b lbl_800158AC
lbl_80015694:
    lha r4, 0x0(r23)
    addi r3, r24, 0x2b4
    lha r5, 0x2(r23)
    lha r6, 0x8(r23)
    crclr 6
    bl GLIB_DPrintf
    cmpwi r29, 0x0
    beq lbl_80015798
    lha r3, -0xa(r23)
    lha r0, -0x4(r23)
    lha r4, 0x0(r23)
    add r0, r3, r0
    add r3, r0, r4
    subi r0, r3, 0x1
    cmpw r0, r17
    bge lbl_80015798
    lha r4, 0x6(r23)
    addi r28, r28, 0x1
    extsh. r0, r4
    beq lbl_8001575C
    cmpwi r28, 0x9
    li r0, 0x9
    bge lbl_800156F4
    mr r0, r28
lbl_800156F4:
    subfic r0, r0, 0xa
    lis r3, 0x6666
    mullw r0, r4, r0
    addi r3, r3, 0x6667
    mulhw r0, r3, r0
    srawi r0, r0, 2
    srwi r3, r0, 31
    add. r18, r0, r3
    bne lbl_8001571C
    li r18, 0x1
lbl_8001571C:
    cmpwi r28, 0x9
    lha r4, 0xa(r23)
    li r0, 0x9
    bge lbl_80015730
    mr r0, r28
lbl_80015730:
    subfic r0, r0, 0xa
    lis r3, 0x6666
    mullw r0, r4, r0
    addi r3, r3, 0x6667
    mulhw r0, r3, r0
    srawi r0, r0, 2
    srwi r3, r0, 31
    add. r17, r0, r3
    bne lbl_80015764
    li r17, 0x1
    b lbl_80015764
lbl_8001575C:
    li r17, 0x0
    li r18, 0x0
lbl_80015764:
    cmpw r18, r17
    bne lbl_80015780
    mr r4, r18
    addi r3, r24, 0x2cc
    crclr 6
    bl GLIB_DPrintf
    b lbl_800158AC
lbl_80015780:
    mr r4, r17
    mr r5, r18
    addi r3, r24, 0x2d8
    crclr 6
    bl GLIB_DPrintf
    b lbl_800158AC
lbl_80015798:
    cmpwi r29, 0x0
    beq lbl_80015870
    lha r0, -0xa(r23)
    cmpwi r0, 0x1
    ble lbl_80015870
    lha r3, -0x4(r23)
    lha r0, 0x0(r23)
    add r0, r3, r0
    cmpw r0, r17
    bge lbl_80015870
    addi r28, r28, 0x1
    lha r4, 0x6(r23)
    cmpwi r28, 0x9
    li r0, 0x9
    bge lbl_800157D8
    mr r0, r28
lbl_800157D8:
    subfic r0, r0, 0xa
    lis r3, 0x6666
    mullw r0, r4, r0
    addi r3, r3, 0x6667
    mulhw r0, r3, r0
    srawi r0, r0, 2
    srwi r3, r0, 31
    add. r18, r0, r3
    bne lbl_80015800
    li r18, 0x1
lbl_80015800:
    cmpwi r28, 0x9
    lha r4, 0xa(r23)
    li r0, 0x9
    bge lbl_80015814
    mr r0, r28
lbl_80015814:
    subfic r0, r0, 0xa
    lis r3, 0x6666
    mullw r0, r4, r0
    addi r3, r3, 0x6667
    mulhw r0, r3, r0
    srawi r0, r0, 2
    srwi r3, r0, 31
    add. r17, r0, r3
    bne lbl_8001583C
    li r17, 0x1
lbl_8001583C:
    cmpw r18, r17
    bne lbl_80015858
    mr r4, r18
    addi r3, r24, 0x2e8
    crclr 6
    bl GLIB_DPrintf
    b lbl_800158AC
lbl_80015858:
    mr r4, r17
    mr r5, r18
    addi r3, r24, 0x2f4
    crclr 6
    bl GLIB_DPrintf
    b lbl_800158AC
lbl_80015870:
    lha r18, 0x6(r23)
    li r28, 0x0
    lha r17, 0xa(r23)
    cmpw r18, r17
    bne lbl_80015898
    mr r4, r18
    addi r3, r24, 0x304
    crclr 6
    bl GLIB_DPrintf
    b lbl_800158AC
lbl_80015898:
    mr r4, r17
    mr r5, r18
    addi r3, r24, 0x310
    crclr 6
    bl GLIB_DPrintf
lbl_800158AC:
    lha r4, 0x6(r23)
    add r27, r27, r17
    srwi r3, r4, 31
    slwi r0, r4, 2
    add r3, r3, r4
    srawi r3, r3, 1
    addi r4, r3, 0x5
    srawi r0, r0, 2
    cmpwi r4, 0x6
    addze r3, r0
    addi r5, r3, 0x9
    bge lbl_800158E0
    li r4, 0x6
lbl_800158E0:
    cmpwi r4, 0x18
    ble lbl_800158EC
    li r4, 0x18
lbl_800158EC:
    cmpwi r5, 0x10
    bge lbl_800158F8
    li r5, 0x10
lbl_800158F8:
    cmpwi r5, 0x78
    ble lbl_80015904
    li r5, 0x78
lbl_80015904:
    addi r3, r24, 0x320
    crclr 6
    bl GLIB_DPrintf
    lhax r0, r20, r31
    clrlwi. r0, r0, 31
    bne lbl_80015920
    lha r18, 0x6(r23)
lbl_80015920:
    slwi r0, r18, 7
    srawi r0, r0, 7
    addze r3, r0
    addi r4, r3, 0x6
    cmpwi r4, 0x10
    bge lbl_8001593C
    li r4, 0x10
lbl_8001593C:
    mr r17, r4
    la r3, lbl_802783EC(r2)
    crclr 6
    bl GLIB_DPrintf
    mulli r0, r18, 0x99
    srawi r0, r0, 7
    addze r3, r0
    addi r4, r3, 0x6
    cmpwi r4, 0x10
    bge lbl_80015968
    li r4, 0x10
lbl_80015968:
    la r3, lbl_802783EC(r2)
    crclr 6
    bl GLIB_DPrintf
    la r3, lbl_802783F4(r2)
    crclr 6
    bl GLIB_DPrintf
    lwz r18, 0x0(r22)
    rlwinm. r0, r18, 0, 25, 25
    beq lbl_80015998
    la r3, lbl_802781A8(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_80015998:
    rlwinm. r0, r18, 0, 24, 24
    beq lbl_800159AC
    la r3, lbl_802781B0(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_800159AC:
    rlwinm. r0, r18, 0, 23, 23
    beq lbl_800159C0
    la r3, lbl_802783F8(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_800159C0:
    rlwinm. r0, r18, 0, 14, 14
    beq lbl_800159D4
    la r3, lbl_802783FC(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_800159D4:
    rlwinm. r0, r18, 0, 12, 12
    beq lbl_800159E8
    la r3, lbl_80278400(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_800159E8:
    rlwinm. r0, r18, 0, 11, 11
    beq lbl_800159FC
    la r3, lbl_80278404(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_800159FC:
    rlwinm. r0, r18, 0, 10, 10
    beq lbl_80015A10
    la r3, lbl_80278408(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_80015A10:
    rlwinm. r0, r18, 0, 9, 9
    beq lbl_80015A24
    la r3, lbl_8027840C(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_80015A24:
    rlwinm. r0, r18, 0, 8, 8
    beq lbl_80015A38
    la r3, lbl_80278410(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_80015A38:
    rlwinm. r0, r18, 0, 7, 7
    beq lbl_80015A4C
    la r3, lbl_80278414(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_80015A4C:
    rlwinm. r0, r18, 0, 5, 5
    beq lbl_80015A60
    la r3, lbl_80278418(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_80015A60:
    clrrwi. r0, r18, 31
    beq lbl_80015A74
    la r3, lbl_8027841C(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_80015A74:
    lwz r18, 0x0(r21)
    clrlwi. r0, r18, 31
    beq lbl_80015A8C
    la r3, lbl_80278420(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_80015A8C:
    rlwinm. r0, r18, 0, 25, 25
    beq lbl_80015AA0
    la r3, lbl_80278424(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_80015AA0:
    rlwinm. r0, r18, 0, 30, 30
    beq lbl_80015AB4
    la r3, lbl_8027842C(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_80015AB4:
    rlwinm. r0, r18, 0, 29, 29
    beq lbl_80015AC8
    la r3, lbl_80278430(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_80015AC8:
    rlwinm. r0, r18, 0, 23, 23
    beq lbl_80015ADC
    la r3, lbl_80278418(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_80015ADC:
    rlwinm. r0, r18, 0, 22, 22
    beq lbl_80015AF0
    la r3, lbl_8027842C(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_80015AF0:
    rlwinm. r0, r18, 0, 20, 20
    beq lbl_80015B04
    la r3, lbl_80278438(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_80015B04:
    rlwinm. r0, r18, 0, 18, 18
    beq lbl_80015B18
    la r3, lbl_8027843C(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_80015B18:
    la r3, lbl_80278440(r2)
    crclr 6
    bl GLIB_DPrintf
    addi r23, r23, 0xc
    addi r22, r22, 0x4
    addi r21, r21, 0x4
    addi r29, r29, 0x1
lbl_80015B34:
    lhax r0, r19, r25
    cmpw r29, r0
    ble lbl_80015634
    mr r4, r27
    addi r3, r24, 0x32c
    crclr 6
    bl GLIB_DPrintf
    lwz r0, 0x128(r26)
    clrrwi. r0, r0, 31
    bne lbl_80015B68
    li r0, 0x0
    sthx r0, r30, r31
    b lbl_80015BAC
lbl_80015B68:
    lwz r0, 0x2b0(r26)
    cmpwi r0, 0x0
    bne lbl_80015BA4
    lwz r0, 0x2ac(r26)
    cmpwi r0, 0x0
    bne lbl_80015BA4
    lwz r0, 0x2b4(r26)
    cmpwi r0, -0x1
    bne lbl_80015B98
    li r0, 0x2
    sthx r0, r30, r31
    b lbl_80015BAC
lbl_80015B98:
    li r0, 0x1
    sthx r0, r30, r31
    b lbl_80015BAC
lbl_80015BA4:
    li r0, -0x1
    sthx r0, r30, r31
lbl_80015BAC:
    lmw r17, 0x34(r1)
    lwz r0, 0x74(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}

asm void debug_print_flags() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmplwi r4, 0xc
    lis r5, lbl_80206330@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    addi r31, r5, lbl_80206330@l
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r3
    bgt lbl_80016044
    lis r3, jumptable_80207030@ha
    slwi r0, r4, 2
    addi r3, r3, jumptable_80207030@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    la r3, lbl_80278444(r2)
    crclr 6
    bl GLIB_DPrintf
    lwz r30, 0x128(r29)
    addi r31, r31, 0x0
    li r29, 0x0
lbl_80015C1C:
    clrlwi. r0, r30, 31
    beq lbl_80015C34
    lwz r4, 0x0(r31)
    la r3, lbl_80278448(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_80015C34:
    addi r29, r29, 0x1
    srwi r30, r30, 1
    cmpwi r29, 0x20
    addi r31, r31, 0x4
    blt lbl_80015C1C
    la r3, lbl_80278440(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_80016044
    la r3, lbl_8027844C(r2)
    crclr 6
    bl GLIB_DPrintf
    lwz r30, 0x12c(r29)
    addi r31, r31, 0x100
    li r29, 0x0
lbl_80015C70:
    clrlwi. r0, r30, 31
    beq lbl_80015C88
    lwz r4, 0x0(r31)
    la r3, lbl_80278448(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_80015C88:
    addi r29, r29, 0x1
    srwi r30, r30, 1
    cmpwi r29, 0x20
    addi r31, r31, 0x4
    blt lbl_80015C70
    la r3, lbl_80278440(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_80016044
    la r3, lbl_80278450(r2)
    crclr 6
    bl GLIB_DPrintf
    lwz r30, 0x130(r29)
    addi r31, r31, 0x200
    li r29, 0x0
lbl_80015CC4:
    clrlwi. r0, r30, 31
    beq lbl_80015CDC
    lwz r4, 0x0(r31)
    la r3, lbl_80278448(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_80015CDC:
    addi r29, r29, 0x1
    srwi r30, r30, 1
    cmpwi r29, 0x20
    addi r31, r31, 0x4
    blt lbl_80015CC4
    la r3, lbl_80278440(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_80016044
    la r3, lbl_80278454(r2)
    crclr 6
    bl GLIB_DPrintf
    lwz r30, 0x134(r29)
    addi r31, r31, 0x300
    li r29, 0x0
lbl_80015D18:
    clrlwi. r0, r30, 31
    beq lbl_80015D30
    lwz r4, 0x0(r31)
    la r3, lbl_80278448(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_80015D30:
    addi r29, r29, 0x1
    srwi r30, r30, 1
    cmpwi r29, 0x20
    addi r31, r31, 0x4
    blt lbl_80015D18
    la r3, lbl_80278440(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_80016044
    la r3, lbl_80278458(r2)
    crclr 6
    bl GLIB_DPrintf
    lwz r30, 0x138(r29)
    addi r31, r31, 0x400
    li r29, 0x0
lbl_80015D6C:
    clrlwi. r0, r30, 31
    beq lbl_80015D84
    lwz r4, 0x0(r31)
    la r3, lbl_80278448(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_80015D84:
    addi r29, r29, 0x1
    srwi r30, r30, 1
    cmpwi r29, 0x20
    addi r31, r31, 0x4
    blt lbl_80015D6C
    la r3, lbl_80278440(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_80016044
    la r3, lbl_8027845C(r2)
    crclr 6
    bl GLIB_DPrintf
    lwz r30, 0x13c(r29)
    addi r31, r31, 0x500
    li r29, 0x0
lbl_80015DC0:
    clrlwi. r0, r30, 31
    beq lbl_80015DD8
    lwz r4, 0x0(r31)
    la r3, lbl_80278448(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_80015DD8:
    addi r29, r29, 0x1
    srwi r30, r30, 1
    cmpwi r29, 0x20
    addi r31, r31, 0x4
    blt lbl_80015DC0
    la r3, lbl_80278440(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_80016044
    la r3, lbl_80278460(r2)
    crclr 6
    bl GLIB_DPrintf
    lwz r30, 0x140(r29)
    addi r31, r31, 0x600
    li r29, 0x0
lbl_80015E14:
    clrlwi. r0, r30, 31
    beq lbl_80015E2C
    lwz r4, 0x0(r31)
    la r3, lbl_80278448(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_80015E2C:
    addi r29, r29, 0x1
    srwi r30, r30, 1
    cmpwi r29, 0x20
    addi r31, r31, 0x4
    blt lbl_80015E14
    la r3, lbl_80278440(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_80016044
    la r3, lbl_80278464(r2)
    crclr 6
    bl GLIB_DPrintf
    lwz r30, 0x144(r29)
    addi r31, r31, 0x700
    li r29, 0x0
lbl_80015E68:
    clrlwi. r0, r30, 31
    beq lbl_80015E80
    lwz r4, 0x0(r31)
    la r3, lbl_80278448(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_80015E80:
    addi r29, r29, 0x1
    srwi r30, r30, 1
    cmpwi r29, 0x20
    addi r31, r31, 0x4
    blt lbl_80015E68
    la r3, lbl_80278440(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_80016044
    la r3, lbl_80278468(r2)
    crclr 6
    bl GLIB_DPrintf
    lwz r30, 0x148(r29)
    addi r31, r31, 0x800
    li r29, 0x0
lbl_80015EBC:
    clrlwi. r0, r30, 31
    beq lbl_80015ED4
    lwz r4, 0x0(r31)
    la r3, lbl_80278448(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_80015ED4:
    addi r29, r29, 0x1
    srwi r30, r30, 1
    cmpwi r29, 0x20
    addi r31, r31, 0x4
    blt lbl_80015EBC
    la r3, lbl_80278440(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_80016044
    la r3, lbl_8027846C(r2)
    crclr 6
    bl GLIB_DPrintf
    lwz r30, 0x87c(r29)
    addi r31, r31, 0x900
    li r29, 0x0
lbl_80015F10:
    clrlwi. r0, r30, 31
    beq lbl_80015F28
    lwz r4, 0x0(r31)
    la r3, lbl_80278448(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_80015F28:
    addi r29, r29, 0x1
    srwi r30, r30, 1
    cmpwi r29, 0x20
    addi r31, r31, 0x4
    blt lbl_80015F10
    la r3, lbl_80278440(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_80016044
    la r3, lbl_80278470(r2)
    crclr 6
    bl GLIB_DPrintf
    lwz r30, 0x14c(r29)
    addi r31, r31, 0xa00
    li r29, 0x0
lbl_80015F64:
    clrlwi. r0, r30, 31
    beq lbl_80015F7C
    lwz r4, 0x0(r31)
    la r3, lbl_80278448(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_80015F7C:
    addi r29, r29, 0x1
    srwi r30, r30, 1
    cmpwi r29, 0x20
    addi r31, r31, 0x4
    blt lbl_80015F64
    la r3, lbl_80278440(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_80016044
    la r3, lbl_80278474(r2)
    crclr 6
    bl GLIB_DPrintf
    lwz r30, 0x150(r29)
    addi r31, r31, 0xb00
    li r29, 0x0
lbl_80015FB8:
    clrlwi. r0, r30, 31
    beq lbl_80015FD0
    lwz r4, 0x0(r31)
    la r3, lbl_80278448(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_80015FD0:
    addi r29, r29, 0x1
    srwi r30, r30, 1
    cmpwi r29, 0x20
    addi r31, r31, 0x4
    blt lbl_80015FB8
    la r3, lbl_80278440(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_80016044
    la r3, lbl_80278478(r2)
    crclr 6
    bl GLIB_DPrintf
    lwz r30, 0x124(r29)
    addi r31, r31, 0xc00
    li r29, 0x0
lbl_8001600C:
    clrlwi. r0, r30, 31
    beq lbl_80016024
    lwz r4, 0x0(r31)
    la r3, lbl_80278448(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_80016024:
    addi r29, r29, 0x1
    srwi r30, r30, 1
    cmpwi r29, 0x20
    addi r31, r31, 0x4
    blt lbl_8001600C
    la r3, lbl_80278440(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_80016044:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void debug_print_values_1() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    lis r3, lbl_801FE174@ha
    lwz r4, 0x2d8(r31)
    addi r3, r3, lbl_801FE174@l
    lwz r5, 0x2dc(r31)
    lwz r6, 0x2e4(r31)
    lwz r7, 0x2e8(r31)
    lwz r8, 0x2ec(r31)
    crclr 6
    bl GLIB_DPrintf
    lwz r0, 0x258(r31)
    lis r3, lbl_801FE1A4@ha
    addi r3, r3, lbl_801FE1A4@l
    stw r0, 0x8(r1)
    lwz r4, 0x2f0(r31)
    lwz r5, 0x2f4(r31)
    lwz r6, 0x2a4(r31)
    lwz r7, 0x2f8(r31)
    lwz r8, 0x2fc(r31)
    lwz r9, 0x300(r31)
    lwz r10, 0x304(r31)
    crclr 6
    bl GLIB_DPrintf
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void debug_print_values_2() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    lis r3, lbl_801FDE38@ha
    addi r31, r3, lbl_801FDE38@l
    lwz r4, 0x250(r30)
    lwz r5, 0x254(r30)
    addi r3, r31, 0x3ac
    lwz r6, 0x15c(r30)
    crclr 6
    bl GLIB_DPrintf
    lwz r4, 0x2a8(r30)
    addi r3, r31, 0x3c4
    lwz r5, 0x2ac(r30)
    lwz r6, 0x2b0(r30)
    lwz r7, 0x2b4(r30)
    crclr 6
    bl GLIB_DPrintf
    lwz r4, 0x2b8(r30)
    addi r3, r31, 0x3e8
    lwz r5, 0x2bc(r30)
    lwz r6, 0x2c0(r30)
    lwz r7, 0x2c8(r30)
    lwz r8, 0x29c(r30)
    crclr 6
    bl GLIB_DPrintf
    lwz r4, 0x2d0(r30)
    addi r3, r31, 0x414
    lwz r5, 0x2d4(r30)
    crclr 6
    bl GLIB_DPrintf
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void debug_print_values_3() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r8, r3
    lis r3, lbl_801FE25C@ha
    stw r0, 0x14(r1)
    addi r3, r3, lbl_801FE25C@l
    lwz r4, 0x238(r8)
    lwz r5, 0x23c(r8)
    lwz r6, 0x240(r8)
    lwz r7, 0x244(r8)
    lwz r8, 0x24c(r8)
    crclr 6
    bl GLIB_DPrintf
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void sound_effect_randomize() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r0, 0x1c(r3)
    cmpwi r0, 0xf
    bne lbl_800161EC
    li r3, -0x1
    b lbl_800166B4
lbl_800161EC:
    cmpwi r5, 0x1
    bne lbl_800163E4
    cmpwi r4, 0xb5a
    beq lbl_80016278
    bge lbl_8001623C
    cmpwi r4, 0xb1d
    beq lbl_800163DC
    bge lbl_80016230
    cmpwi r4, 0xb04
    beq lbl_800163C4
    bge lbl_80016224
    cmpwi r4, 0xb03
    bge lbl_800163B8
    b lbl_800166B0
lbl_80016224:
    cmpwi r4, 0xb06
    bge lbl_800166B0
    b lbl_800163D0
lbl_80016230:
    cmpwi r4, 0xb1f
    beq lbl_80016378
    b lbl_800166B0
lbl_8001623C:
    cmpwi r4, 0xb5f
    beq lbl_8001632C
    bge lbl_80016260
    cmpwi r4, 0xb5d
    beq lbl_800162E4
    bge lbl_80016308
    cmpwi r4, 0xb5c
    bge lbl_800162C0
    b lbl_8001629C
lbl_80016260:
    cmpwi r4, 0xb62
    beq lbl_80016388
    bge lbl_800166B0
    cmpwi r4, 0xb61
    bge lbl_80016380
    b lbl_80016350
lbl_80016278:
    bl HSD_Rand
    lwz r4, 0x48(r31)
    srwi r5, r3, 31
    clrlwi r0, r3, 31
    xor r3, r0, r5
    lwz r0, 0x0(r4)
    subf r3, r5, r3
    add r4, r0, r3
    b lbl_800166B0
lbl_8001629C:
    bl HSD_Rand
    lwz r4, 0x48(r31)
    srwi r5, r3, 31
    clrlwi r0, r3, 31
    xor r3, r0, r5
    lwz r0, 0x4(r4)
    subf r3, r5, r3
    add r4, r0, r3
    b lbl_800166B0
lbl_800162C0:
    bl HSD_Rand
    lwz r4, 0x48(r31)
    srwi r5, r3, 31
    clrlwi r0, r3, 31
    xor r3, r0, r5
    lwz r0, 0x8(r4)
    subf r3, r5, r3
    add r4, r0, r3
    b lbl_800166B0
lbl_800162E4:
    bl HSD_Rand
    lwz r4, 0x48(r31)
    srwi r5, r3, 31
    clrlwi r0, r3, 31
    xor r3, r0, r5
    lwz r0, 0xc(r4)
    subf r3, r5, r3
    add r4, r0, r3
    b lbl_800166B0
lbl_80016308:
    bl HSD_Rand
    lwz r4, 0x48(r31)
    srwi r5, r3, 31
    clrlwi r0, r3, 31
    xor r3, r0, r5
    lwz r0, 0x10(r4)
    subf r3, r5, r3
    add r4, r0, r3
    b lbl_800166B0
lbl_8001632C:
    bl HSD_Rand
    lwz r4, 0x48(r31)
    srwi r5, r3, 31
    clrlwi r0, r3, 31
    xor r3, r0, r5
    lwz r0, 0x14(r4)
    subf r3, r5, r3
    add r4, r0, r3
    b lbl_800166B0
lbl_80016350:
    bl HSD_Rand
    lis r4, 0x5555
    addi r0, r4, 0x5556
    mulhw r4, r0, r3
    srwi r0, r4, 31
    add r0, r4, r0
    mulli r0, r0, 0x3
    subf r3, r0, r3
    addi r4, r3, 0xb00
    b lbl_800166B0
lbl_80016378:
    li r4, 0xb1f
    b lbl_800166B0
lbl_80016380:
    li r4, 0xb1f
    b lbl_800166B0
lbl_80016388:
    bl HSD_Rand
    lis r5, 0x5555
    lwz r4, 0x48(r31)
    addi r0, r5, 0x5556
    mulhw r5, r0, r3
    lwz r0, 0x18(r4)
    srwi r4, r5, 31
    add r4, r5, r4
    mulli r4, r4, 0x3
    subf r3, r4, r3
    add r4, r0, r3
    b lbl_800166B0
lbl_800163B8:
    lwz r3, 0x48(r31)
    lwz r4, 0x18(r3)
    b lbl_800166B0
lbl_800163C4:
    lwz r3, 0x48(r31)
    lwz r4, 0x1c(r3)
    b lbl_800166B0
lbl_800163D0:
    lwz r3, 0x48(r31)
    lwz r4, 0x20(r3)
    b lbl_800166B0
lbl_800163DC:
    li r4, 0xb1d
    b lbl_800166B0
lbl_800163E4:
    cmpwi r4, 0xb5a
    beq lbl_80016468
    bge lbl_8001642C
    cmpwi r4, 0xb1d
    beq lbl_8001668C
    bge lbl_80016420
    cmpwi r4, 0xb04
    beq lbl_80016674
    bge lbl_80016414
    cmpwi r4, 0xb03
    bge lbl_80016668
    b lbl_800166B0
lbl_80016414:
    cmpwi r4, 0xb06
    bge lbl_800166B0
    b lbl_80016680
lbl_80016420:
    cmpwi r4, 0xb1f
    beq lbl_80016610
    b lbl_800166B0
lbl_8001642C:
    cmpwi r4, 0xb5f
    beq lbl_800165A8
    bge lbl_80016450
    cmpwi r4, 0xb5d
    beq lbl_80016528
    bge lbl_80016568
    cmpwi r4, 0xb5c
    bge lbl_800164E8
    b lbl_800164A8
lbl_80016450:
    cmpwi r4, 0xb62
    beq lbl_80016638
    bge lbl_800166B0
    cmpwi r4, 0xb61
    bge lbl_80016610
    b lbl_800165E8
lbl_80016468:
    bl HSD_Rand
    lis r4, 0x5555
    addi r0, r4, 0x5556
    mulhw r4, r0, r3
    srwi r0, r4, 31
    add r0, r4, r0
    mulli r0, r0, 0x3
    subf r4, r0, r3
    cmpwi r4, 0x2
    bge lbl_800164A0
    lwz r3, 0x48(r31)
    lwz r0, 0x0(r3)
    add r4, r0, r4
    b lbl_800166B0
lbl_800164A0:
    li r4, -0x1
    b lbl_800166B0
lbl_800164A8:
    bl HSD_Rand
    lis r4, 0x5555
    addi r0, r4, 0x5556
    mulhw r4, r0, r3
    srwi r0, r4, 31
    add r0, r4, r0
    mulli r0, r0, 0x3
    subf r4, r0, r3
    cmpwi r4, 0x2
    bge lbl_800164E0
    lwz r3, 0x48(r31)
    lwz r0, 0x4(r3)
    add r4, r0, r4
    b lbl_800166B0
lbl_800164E0:
    li r4, -0x1
    b lbl_800166B0
lbl_800164E8:
    bl HSD_Rand
    lis r4, 0x5555
    addi r0, r4, 0x5556
    mulhw r4, r0, r3
    srwi r0, r4, 31
    add r0, r4, r0
    mulli r0, r0, 0x3
    subf r4, r0, r3
    cmpwi r4, 0x2
    bge lbl_80016520
    lwz r3, 0x48(r31)
    lwz r0, 0x8(r3)
    add r4, r0, r4
    b lbl_800166B0
lbl_80016520:
    li r4, -0x1
    b lbl_800166B0
lbl_80016528:
    bl HSD_Rand
    lis r4, 0x5555
    addi r0, r4, 0x5556
    mulhw r4, r0, r3
    srwi r0, r4, 31
    add r0, r4, r0
    mulli r0, r0, 0x3
    subf r4, r0, r3
    cmpwi r4, 0x2
    bge lbl_80016560
    lwz r3, 0x48(r31)
    lwz r0, 0xc(r3)
    add r4, r0, r4
    b lbl_800166B0
lbl_80016560:
    li r4, -0x1
    b lbl_800166B0
lbl_80016568:
    bl HSD_Rand
    lis r4, 0x5555
    addi r0, r4, 0x5556
    mulhw r4, r0, r3
    srwi r0, r4, 31
    add r0, r4, r0
    mulli r0, r0, 0x3
    subf r4, r0, r3
    cmpwi r4, 0x2
    bge lbl_800165A0
    lwz r3, 0x48(r31)
    lwz r0, 0x10(r3)
    add r4, r0, r4
    b lbl_800166B0
lbl_800165A0:
    li r4, -0x1
    b lbl_800166B0
lbl_800165A8:
    bl HSD_Rand
    lis r4, 0x5555
    addi r0, r4, 0x5556
    mulhw r4, r0, r3
    srwi r0, r4, 31
    add r0, r4, r0
    mulli r0, r0, 0x3
    subf r4, r0, r3
    cmpwi r4, 0x2
    bge lbl_800165E0
    lwz r3, 0x48(r31)
    lwz r0, 0x14(r3)
    add r4, r0, r4
    b lbl_800166B0
lbl_800165E0:
    li r4, -0x1
    b lbl_800166B0
lbl_800165E8:
    bl HSD_Rand
    lis r4, 0x5555
    addi r0, r4, 0x5556
    mulhw r4, r0, r3
    srwi r0, r4, 31
    add r0, r4, r0
    mulli r0, r0, 0x3
    subf r3, r0, r3
    addi r4, r3, 0xb00
    b lbl_800166B0
lbl_80016610:
    bl HSD_Rand
    srwi r4, r3, 31
    clrlwi r0, r3, 31
    xor r0, r0, r4
    subf. r0, r4, r0
    bne lbl_80016630
    li r4, 0xb1f
    b lbl_800166B0
lbl_80016630:
    li r4, -0x1
    b lbl_800166B0
lbl_80016638:
    bl HSD_Rand
    lis r5, 0x5555
    lwz r4, 0x48(r31)
    addi r0, r5, 0x5556
    mulhw r5, r0, r3
    lwz r0, 0x18(r4)
    srwi r4, r5, 31
    add r4, r5, r4
    mulli r4, r4, 0x3
    subf r3, r4, r3
    add r4, r0, r3
    b lbl_800166B0
lbl_80016668:
    lwz r3, 0x48(r31)
    lwz r4, 0x18(r3)
    b lbl_800166B0
lbl_80016674:
    lwz r3, 0x48(r31)
    lwz r4, 0x1c(r3)
    b lbl_800166B0
lbl_80016680:
    lwz r3, 0x48(r31)
    lwz r4, 0x20(r3)
    b lbl_800166B0
lbl_8001668C:
    bl HSD_Rand
    srwi r4, r3, 31
    clrlwi r0, r3, 31
    xor r0, r0, r4
    subf. r0, r4, r0
    bne lbl_800166AC
    li r4, 0xb1d
    b lbl_800166B0
lbl_800166AC:
    li r4, -0x1
lbl_800166B0:
    mr r3, r4
lbl_800166B4:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void sound_id_land() {
    nofralloc
    li r3, 0x218
    blr
}

asm void sound_id_run() {
    nofralloc
    li r3, 0x215
    blr
}

asm void sound_id_walk() {
    nofralloc
    li r3, 0x214
    blr
}

asm void sound_chr_hit_noise() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r0, 0x1c(r3)
    cmpwi r0, 0xf
    beq lbl_80016870
    cmpwi r5, 0x0
    beq lbl_80016740
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 17, 17
    beq lbl_80016720
    lwz r3, 0x48(r31)
    lwz r0, 0x28(r3)
    b lbl_80016728
lbl_80016720:
    lwz r3, 0x48(r31)
    lwz r0, 0x24(r3)
lbl_80016728:
    cmpwi r0, 0x0
    blt lbl_80016870
    stw r0, 0x828(r31)
    li r0, 0x100
    stw r0, 0x82c(r31)
    b lbl_80016870
lbl_80016740:
    rlwinm. r0, r4, 0, 5, 5
    beq lbl_80016870
    lwz r3, 0x260(r31)
    lwz r0, 0x27c(r31)
    cmpw r3, r0
    bgt lbl_80016870
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_80016768
    b lbl_80016870
lbl_80016768:
    lwz r4, 0x840(r31)
    li r3, -0x1
    addis r0, r4, 0x1
    cmplwi r0, 0xffff
    beq lbl_800167F8
    lwz r0, 0x828(r31)
    cmpwi r0, 0xb07
    blt lbl_80016790
    cmpwi r0, 0xb0c
    ble lbl_800167F8
lbl_80016790:
    lwz r0, 0x140(r31)
    rlwinm r0, r0, 0, 25, 27
    cmpwi r0, 0x20
    beq lbl_800167D0
    bge lbl_800167B0
    cmpwi r0, 0x10
    beq lbl_800167BC
    b lbl_8001685C
lbl_800167B0:
    cmpwi r0, 0x40
    beq lbl_800167E4
    b lbl_8001685C
lbl_800167BC:
    mr r3, r31
    li r4, 0xb5d
    li r5, 0x1
    bl sound_effect_randomize
    b lbl_8001685C
lbl_800167D0:
    mr r3, r31
    li r4, 0xb5e
    li r5, 0x1
    bl sound_effect_randomize
    b lbl_8001685C
lbl_800167E4:
    mr r3, r31
    li r4, 0xb5f
    li r5, 0x1
    bl sound_effect_randomize
    b lbl_8001685C
lbl_800167F8:
    lwz r0, 0x140(r31)
    rlwinm r0, r0, 0, 25, 27
    cmpwi r0, 0x20
    beq lbl_80016838
    bge lbl_80016818
    cmpwi r0, 0x10
    beq lbl_80016824
    b lbl_8001685C
lbl_80016818:
    cmpwi r0, 0x40
    beq lbl_8001684C
    b lbl_8001685C
lbl_80016824:
    mr r3, r31
    li r4, 0xb5d
    li r5, 0x0
    bl sound_effect_randomize
    b lbl_8001685C
lbl_80016838:
    mr r3, r31
    li r4, 0xb5e
    li r5, 0x0
    bl sound_effect_randomize
    b lbl_8001685C
lbl_8001684C:
    mr r3, r31
    li r4, 0xb5f
    li r5, 0x0
    bl sound_effect_randomize
lbl_8001685C:
    cmpwi r3, -0x1
    beq lbl_80016870
    stw r3, 0x828(r31)
    li r0, 0x100
    stw r0, 0x82c(r31)
lbl_80016870:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void unused_switch() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r6, lbl_802233A8@ha
    mr r8, r5
    stw r0, 0x14(r1)
    addi r6, r6, lbl_802233A8@l
    lwz r0, 0x4(r6)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_80016B3C
    lwz r5, 0x81c(r3)
    cmpwi r5, 0x0
    bge lbl_800168C8
    lwz r5, 0x2b0(r3)
    lwz r0, 0x238(r3)
    divw r5, r5, r0
    subi r5, r5, 0x4
    b lbl_800168D4
lbl_800168C8:
    lwz r0, 0x238(r3)
    slwi r5, r5, 8
    divw r5, r5, r0
lbl_800168D4:
    lwz r6, 0x820(r3)
    cmpwi r6, 0x0
    bge lbl_800168F0
    lwz r6, 0x2ac(r3)
    lwz r0, 0x238(r3)
    divw r6, r6, r0
    b lbl_800168FC
lbl_800168F0:
    lwz r0, 0x238(r3)
    slwi r6, r6, 8
    divw r6, r6, r0
lbl_800168FC:
    lwz r7, 0x824(r3)
    cmpwi r7, 0x0
    bge lbl_80016910
    li r7, 0x4
    b lbl_8001691C
lbl_80016910:
    lwz r0, 0x238(r3)
    slwi r7, r7, 8
    divw r7, r7, r0
lbl_8001691C:
    lwz r9, 0x818(r3)
    addi r0, r9, 0x1
    cmplwi r0, 0x8
    bgt lbl_80016B3C
    lis r9, jumptable_8020716C@ha
    slwi r0, r0, 2
    addi r9, r9, jumptable_8020716C@l
    lwzx r0, r9, r0
    mtctr r0
    bctr
    b lbl_80016B3C
    subi r0, r4, 0xa
    cmplwi r0, 0xa
    bgt lbl_80016B3C
    lis r4, jumptable_80207140@ha
    slwi r0, r0, 2
    addi r4, r4, jumptable_80207140@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    li r4, 0xa
    bl unused_6
    b lbl_80016B3C
    li r4, 0xe
    bl unused_6
    b lbl_80016B3C
    li r4, 0x11
    bl unused_6
    b lbl_80016B3C
    li r4, 0x14
    bl unused_6
    b lbl_80016B3C
    subi r0, r4, 0xa
    cmplwi r0, 0xa
    bgt lbl_80016B3C
    lis r4, jumptable_80207114@ha
    slwi r0, r0, 2
    addi r4, r4, jumptable_80207114@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    li r4, 0xa
    bl unused_5
    b lbl_80016B3C
    li r4, 0xe
    bl unused_5
    b lbl_80016B3C
    li r4, 0x2d
    bl unused_5
    b lbl_80016B3C
    li r4, 0x33
    bl unused_5
    b lbl_80016B3C
    subi r0, r4, 0xa
    cmplwi r0, 0xa
    bgt lbl_80016B3C
    lis r4, jumptable_802070E8@ha
    slwi r0, r0, 2
    addi r4, r4, jumptable_802070E8@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    li r4, 0xa
    bl unused_4
    b lbl_80016B3C
    li r4, 0xe
    bl unused_4
    b lbl_80016B3C
    li r4, 0x2d
    bl unused_4
    b lbl_80016B3C
    li r4, 0x33
    bl unused_4
    b lbl_80016B3C
    subi r0, r4, 0xa
    cmplwi r0, 0xa
    bgt lbl_80016B3C
    lis r4, jumptable_802070BC@ha
    slwi r0, r0, 2
    addi r4, r4, jumptable_802070BC@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    li r4, 0xa
    bl unused_3
    b lbl_80016B3C
    li r4, 0xe
    bl unused_3
    b lbl_80016B3C
    li r4, 0x2d
    bl unused_3
    b lbl_80016B3C
    li r4, 0x33
    bl unused_3
    b lbl_80016B3C
    subi r0, r4, 0xa
    cmplwi r0, 0xa
    bgt lbl_80016B3C
    lis r4, jumptable_80207090@ha
    slwi r0, r0, 2
    addi r4, r4, jumptable_80207090@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    li r4, 0xa
    bl unused_1
    b lbl_80016B3C
    li r4, 0xe
    bl unused_1
    b lbl_80016B3C
    li r4, 0x2d
    bl unused_1
    b lbl_80016B3C
    li r4, 0x33
    bl unused_1
    b lbl_80016B3C
    subi r0, r4, 0xa
    cmplwi r0, 0xa
    bgt lbl_80016B3C
    lis r4, jumptable_80207064@ha
    slwi r0, r0, 2
    addi r4, r4, jumptable_80207064@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    li r4, 0xa
    bl unused_2
    b lbl_80016B3C
    li r4, 0xe
    bl unused_2
    b lbl_80016B3C
    li r4, 0x2d
    bl unused_2
    b lbl_80016B3C
    li r4, 0x33
    bl unused_2
lbl_80016B3C:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* RKO (09/10/26 18:40) — T5.56: C del port de code_80015200.c, escrito desde el asm de GNT4: sound_effect_randomize y
 * sound_chr_hit_noise, por ahora (el resto de la TU sigue en stub). El port no tiene sonido: lo que cuenta es el estado
 * que dejan en el personaje (+0x828 sonido pendiente, +0x82C su volumen) y el orden de las llamadas a HSD_Rand. */
#define CU32(c, o) (((gu32*)((u8*)(c) + (o)))->v)
#define CS32(c, o) (((gs32*)((u8*)(c) + (o)))->v)
/* tabla de sonidos del personaje (c+0x48): ids base de golpes (+0x0…+0x14), +0x18…+0x20 sueltos, +0x24/+0x28 daño */
#define SNDT(c, o) CS32(DP(u8, CU32(c, 0x48)), o)

int HSD_Rand(void);
s32 sound_effect_randomize(u8* c, s32 id, s32 mode);
void sound_chr_hit_noise(void* cp, u32 f12c, s32 dmg);

/* RKO (09/10/26 18:40) — T5.56: sonido id del personaje c (con +0x1C == 0xF, ninguno: -1). Los ids 0xB5A-0xB5F se
 * cambian por la entrada (id - 0xB5A) de su tabla más una variante: con mode 1, HSD_Rand() % 2; si no, % 3 y la
 * tercera es «ninguno» (-1). 0xB60 da 0xB00-0xB02, 0xB62 la entrada +0x18 + % 3 y 0xB03-0xB05 las entradas
 * +0x18-+0x20 tal cual. 0xB1D y 0xB1F (0xB61 suena como 0xB1F) con mode 1 se dan siempre y si no, la mitad de las
 * veces. Cualquier otro id se devuelve sin cambiar. % es el resto con signo (mulhw / srwi+xor), como el de C; la
 * tabla se lee después de HSD_Rand. */
s32 sound_effect_randomize(u8* c, s32 id, s32 mode) {
    s32 r;

    if (CS32(c, 0x1C) == 0xF) return -1;
    if (mode == 1) {
        switch (id) {
        case 0xB5A: case 0xB5B: case 0xB5C: case 0xB5D: case 0xB5E: case 0xB5F:
            r = HSD_Rand();
            return SNDT(c, (u32)(id - 0xB5A) * 4) + r % 2;
        case 0xB60:
            return HSD_Rand() % 3 + 0xB00;
        case 0xB61: case 0xB1F:
            return 0xB1F;
        case 0xB62:
            r = HSD_Rand();
            return SNDT(c, 0x18) + r % 3;
        case 0xB1D:
            return 0xB1D;
        case 0xB03: case 0xB04: case 0xB05:
            return SNDT(c, 0x18 + (u32)(id - 0xB03) * 4);
        default:
            return id;
        }
    }
    switch (id) {
    case 0xB5A: case 0xB5B: case 0xB5C: case 0xB5D: case 0xB5E: case 0xB5F:
        r = HSD_Rand() % 3;
        return r < 2 ? SNDT(c, (u32)(id - 0xB5A) * 4) + r : -1;
    case 0xB60:
        return HSD_Rand() % 3 + 0xB00;
    case 0xB61: case 0xB1F:
        return HSD_Rand() % 2 == 0 ? 0xB1F : -1;
    case 0xB62:
        r = HSD_Rand();
        return SNDT(c, 0x18) + r % 3;
    case 0xB1D:
        return HSD_Rand() % 2 == 0 ? 0xB1D : -1;
    case 0xB03: case 0xB04: case 0xB05:
        return SNDT(c, 0x18 + (u32)(id - 0xB03) * 4);
    default:
        return id;
    }
}

/* RKO (09/10/26 18:40) — T5.56: sonido de golpe recibido (lo llama chr_upd.c con +0x12C leído al entrar y el daño).
 * Con daño, el de la tabla +0x28 (con el bit 0x4000 de +0x0) o +0x24, si es >= 0. Si no, solo con el bit 0x04000000
 * de f12c, +0x260 <= +0x27C (con signo) y sin el bit 0x10 de +0x0: según la fuerza (+0x140 & 0x70: 0x10, 0x20 o 0x40)
 * pide 0xB5D/0xB5E/0xB5F a sound_effect_randomize, con mode 0 si +0x840 es -1 o el sonido pendiente (+0x828) está
 * en 0xB07-0xB0C y 1 si no. Un sonido distinto de -1 queda pendiente en +0x828 con +0x82C = 0x100. Con +0x1C == 0xF,
 * nada. El asm deja basura en r3 (no tiene retorno; su llamador no lo lee). */
void sound_chr_hit_noise(void* cp, u32 f12c, s32 dmg) {
    u8* c = (u8*)cp;
    s32 id, mode;

    if (CS32(c, 0x1C) == 0xF) return;
    if (dmg != 0) {
        id = (CU32(c, 0x0) & 0x4000) ? SNDT(c, 0x28) : SNDT(c, 0x24);
        if (id >= 0) {
            CS32(c, 0x828) = id;
            CS32(c, 0x82C) = 0x100;
        }
        return;
    }
    if (!(f12c & 0x04000000)) return;
    if (CS32(c, 0x260) > CS32(c, 0x27C)) return;
    if (CU32(c, 0x0) & 0x10) return;
    mode = 1;
    if (CS32(c, 0x840) == -1 || (CS32(c, 0x828) >= 0xB07 && CS32(c, 0x828) <= 0xB0C)) mode = 0;
    id = -1;
    switch (CU32(c, 0x140) & 0x70) {
    case 0x10:
        id = sound_effect_randomize(c, 0xB5D, mode);
        break;
    case 0x20:
        id = sound_effect_randomize(c, 0xB5E, mode);
        break;
    case 0x40:
        id = sound_effect_randomize(c, 0xB5F, mode);
        break;
    }
    if (id != -1) {
        CS32(c, 0x828) = id;
        CS32(c, 0x82C) = 0x100;
    }
}

/* RKO (09/10/26 22:28) — T5.58: sound_id_land/run/walk y unused_switch, desde el asm. */
#include "guest/ppcint.h"

/* ids de sonido de los pasos (grupo 0x24 de la VM): hojas que no leen el personaje que les pasa el asm */
s32 sound_id_land(void) {
    return 0x218;
}

s32 sound_id_run(void) {
    return 0x215;
}

s32 sound_id_walk(void) {
    return 0x214;
}

/* unused_1-6 son blr en el DOL (code_80033cd0.c): se les pasa lo mismo que el asm aunque no lo lean */
void unused_1(void* c, s32 id, s32 t0, s32 t1, s32 t2, u32 w);
void unused_2(void* c, s32 id, s32 t0, s32 t1, s32 t2, u32 w);
void unused_3(void* c, s32 id, s32 t0, s32 t1, s32 t2, u32 w);
void unused_4(void* c, s32 id, s32 t0, s32 t1, s32 t2, u32 w);
void unused_5(void* c, s32 id, s32 t0, s32 t1, s32 t2, u32 w);
void unused_6(void* c, s32 id, s32 t0, s32 t1, s32 t2, u32 w);
extern u8 lbl_802233A8[];           /* MenuCursor: +0x4 flags de depuración */

/* hueso h (10, 14, 17, 20) → id de la pantalla de depuración; con alt (unused_6) 17 y 20 dan 0x11 y 0x14 en vez de
 * 0x2D y 0x33. Otro hueso: -1 (no se llama). */
static s32 dbg_hit_id(u32 h, int alt) {
    switch (h) {
    case 10: return 0xA;
    case 14: return 0xE;
    case 17: return alt ? 0x11 : 0x2D;
    case 20: return alt ? 0x14 : 0x33;
    }
    return -1;
}

/* Depuración de las cajas de golpe (lo llama el grupo 0x21 tras create_hitbox con el hueso que devuelve y la palabra w
 * del script). Solo con el bit 8 de MenuCursor+0x4. Tiempos en frames de la acción (/ +0x238; divw de Gekko): t0 =
 * +0x81C·0x100 o, si es negativo, +0x2B0 − 4; t1 = +0x820·0x100 o +0x2AC; t2 = +0x824·0x100 o 4. Según el modo
 * +0x818 (-1 y 0: nada; 1 → unused_3, 2-3 → unused_5, 4 → unused_4, 5 → unused_2, 6 → unused_6, 7 → unused_1) y el
 * hueso. El asm hace las divisiones antes de mirar el modo. */
void unused_switch(void* cp, u32 hitbox, u32 w) {
    u8* c = (u8*)cp;
    s32 t0, t1, t2, id;

    if (!(CU32(lbl_802233A8, 0x4) & 8)) return;
    if (CS32(c, 0x81C) < 0) t0 = PPC_DIVW(CS32(c, 0x2B0), CS32(c, 0x238)) - 4;
    else t0 = PPC_DIVW((s32)((u32)CS32(c, 0x81C) << 8), CS32(c, 0x238));
    if (CS32(c, 0x820) < 0) t1 = PPC_DIVW(CS32(c, 0x2AC), CS32(c, 0x238));
    else t1 = PPC_DIVW((s32)((u32)CS32(c, 0x820) << 8), CS32(c, 0x238));
    if (CS32(c, 0x824) < 0) t2 = 4;
    else t2 = PPC_DIVW((s32)((u32)CS32(c, 0x824) << 8), CS32(c, 0x238));
    switch (CS32(c, 0x818)) {
    case 1:
        if ((id = dbg_hit_id(hitbox, 0)) >= 0) unused_3(c, id, t0, t1, t2, w);
        break;
    case 2:
    case 3:
        if ((id = dbg_hit_id(hitbox, 0)) >= 0) unused_5(c, id, t0, t1, t2, w);
        break;
    case 4:
        if ((id = dbg_hit_id(hitbox, 0)) >= 0) unused_4(c, id, t0, t1, t2, w);
        break;
    case 5:
        if ((id = dbg_hit_id(hitbox, 0)) >= 0) unused_2(c, id, t0, t1, t2, w);
        break;
    case 6:
        if ((id = dbg_hit_id(hitbox, 1)) >= 0) unused_6(c, id, t0, t1, t2, w);
        break;
    case 7:
        if ((id = dbg_hit_id(hitbox, 0)) >= 0) unused_1(c, id, t0, t1, t2, w);
        break;
    }
}

/* RKO (09/10/26 22:38) — T5.58: SomethingDisplay, desde el asm (main, una vez al arrancar). Pone a 0 GameState
 * (lbl_8022342C, 0xC78 B) y lbl_802231A8 (0x40 B), la matriz de GameState+0x0 a la identidad, +0xC60-+0xC74 a 0 y en
 * lbl_802231A8 +0x0 = 4, +0x4 = 1 y +0x8/+0x34/+0x38 = 0. */
#include <string.h>

void PSMTXIdentity(f32* m);
extern u8 lbl_8022342C[];           /* GameState */
extern u8 lbl_802231A8[];

void SomethingDisplay(void) {
    s32 o;

    memset(lbl_8022342C, 0, 0xC78);
    memset(lbl_802231A8, 0, 0x40);
    PSMTXIdentity((f32*)(void*)lbl_8022342C);
    CS32(lbl_802231A8, 0x0) = 4;
    for (o = 0xC60; o <= 0xC74; o += 4) CS32(lbl_8022342C, o) = 0;
    CS32(lbl_802231A8, 0x4) = 1;
    CS32(lbl_802231A8, 0x8) = 0;
    CS32(lbl_802231A8, 0x34) = 0;
    CS32(lbl_802231A8, 0x38) = 0;
}

/* RKO (04/11/26 18:38) — T5.80 (P3): la pantalla de depuración del personaje (debug_print_group de chr_util.c: modos 7, 8, 9, 14 y 16 del
 * cursor de depuración de MenuCursor), desde el asm: debug_mode_print, debug_print_flags y debug_print_values_1/2/3. Solo texto
 * (GLIB_DPrintf, code_8000e000.c) y, en debug_mode_print, el historial de la tabla de frames en lbl_802240A8. Iguales en
 * G4NJDA y SG4JDA salvo el dato lbl_802783E0 (0.5 / 1.0), que se lee de la RAM de consola. */
#include "guest/ppcfp.h"

int GLIB_DPrintf(const char* fmt, ...);
extern char lbl_801FDE38[];         /* .rodata: textos de debug_mode_print y debug_print_values_2 */
extern char lbl_801FE174[];         /* "GURD%03x DOWN%03x DMG%03x UKEMI%03x CAN%03x\n" */
extern char lbl_801FE1A4[];         /* "GET%03x LEV%03x CONFU%03x THROW%03x ETC%03x %03x %03x ACT%03x\n" */
extern char lbl_801FE25C[];         /* "RATE%03x NO%03x (O%03x,N%03x,T%03x)\n" */
extern u8 lbl_80206330[];           /* .data: 13 tablas de 32 nombres (char*) de los bits de los flags del personaje */
extern u8 lbl_80222EB0[];           /* mandos, 0x40 B por puerto */
extern u8 lbl_80222FB0[];           /* SlibPause */
extern u8 lbl_802240A8[];           /* .bss (0xAB0 B): historial de la tabla de frames de la depuración */
extern const gf32 lbl_802783E0;     /* 0.5 (G4NJDA) / 1.0 (SG4JDA): redondeo de los frames */
extern const gf32 lbl_802783E4;     /* 60.0 */
extern const gf32 lbl_802783E8;     /* 0.0 */
extern const char lbl_802781A8[], lbl_802781B0[], lbl_802783EC[], lbl_802783F4[], lbl_802783F8[], lbl_802783FC[];
extern const char lbl_80278400[], lbl_80278404[], lbl_80278408[], lbl_8027840C[], lbl_80278410[], lbl_80278414[];
extern const char lbl_80278418[], lbl_8027841C[], lbl_80278420[], lbl_80278424[], lbl_8027842C[], lbl_80278430[];
extern const char lbl_80278438[], lbl_8027843C[], lbl_80278440[], lbl_80278444[], lbl_80278448[], lbl_8027844C[];
extern const char lbl_80278450[], lbl_80278454[], lbl_80278458[], lbl_8027845C[], lbl_80278460[], lbl_80278464[];
extern const char lbl_80278468[], lbl_8027846C[], lbl_80278470[], lbl_80278474[], lbl_80278478[];
void debug_mode_print(void* cp, s32 x);
void debug_print_flags(void* cp, s32 k);
void debug_print_values_1(void* cp, s32 x);
void debug_print_values_2(void* cp, s32 x);
void debug_print_values_3(void* cp, s32 x);

/* historial de lbl_802240A8 (direcciones de consola en u32, como los mulli/slwi del asm con un puerto cualquiera):
 *   +0x000 + p·0x2C + n·4  flags 2 (c+0x13C) de la entrada n;  +0x210 + p·0x2C + n·4  flags 1 (c+0x138);
 *   +0x420 + p·0x84 + n·12 entrada n (6 s16: arranque, activos, recuperación, daño, recuperación bis, protección);
 *   +0xA50 + p·4 (s16) última entrada y +2 (s16) frames de la acción en curso; +0xA80 + p·2 (s16) estado; +0xA98 + p·2 (s16)
 *   contador de pausa (el bit 0 cambia la vista). */
#define DMA(o)   (GADDR(lbl_802240A8) + (u32)(o))
#define DM16(a)  (DP(gs16, (a))->v)
#define DM32(a)  (DP(gu32, (a))->v)

/* frames de un tiempo en segundos: 60·v redondeado (±lbl_802783E0 y fctiwz; fcmpo + ble: con NaN, la resta), menos 1, al
 * menos 0 (subic.: con INT_MIN da la vuelta, como el asm) */
static s32 dm_frames(f32 v) {
    f32 f = PPC_FMULS(lbl_802783E4.v, v);
    s32 r = f > lbl_802783E8.v ? PPC_FCTIWZ(PPC_FADDS(lbl_802783E0.v, f)) : PPC_FCTIWZ(PPC_FSUBS(f, lbl_802783E0.v));

    r = (s32)((u32)r - 1u);
    return r < 0 ? 0 : r;
}

/* v·(10 − min(k, 9)) / 10 con el resto con signo (mulhw 0x66666667); 0 → 1 */
static s32 dm_scale(s32 v, s32 k) {
    s32 r = v * (10 - (k >= 9 ? 9 : k)) / 10;

    return r != 0 ? r : 1;
}

/* Tabla de frames de la depuración del personaje c (puerto p = c+0x4), con modelo (c+0x110), objeto de movimiento (c+0x114)
 * y su +0x1C. Cuenta frames de pausa (SlibPause con el bit 0x800 del mando, +0xA98) o de acción (+0xA50+2). Con el estado
 * +0xA80 ≥ 0 y la acción en marcha (+0x2B4 = 0, o −1 con +0x2B0/+0x2AC), guarda una entrada nueva (estado 0: la 0; si no, la
 * siguiente hasta 10): arranque y activos de +0x2B0/+0x2AC (/256, con signo), recuperación con los tiempos del movimiento
 * (dm_frames; el estado 2 también corrige la entrada anterior), +0x2C8, +0x2BC y los flags +0x138/+0x13C. Después escribe la
 * tabla (cabecera, una línea por entrada con sus flags, el total) y fija el estado según +0x128, +0x2B0, +0x2AC y +0x2B4. */
void debug_mode_print(void* cp, s32 x) {
    u8* c = (u8*)cp;
    s32 p = CS32(c, 0x4);
    s16 pause;
    s32 st, n, i, k, prv, cur, tot;
    u32 row, e;

    (void)x;
    if (CU32(c, 0x110) == 0 || CU32(c, 0x114) == 0 || CU32(DP(u8, CU32(c, 0x114)), 0x1C) == 0) return;
    pause = ((gs16*)lbl_80222FB0)->v;
    if (pause != 0 && (DM32(GADDR(lbl_80222EB0) + (u32)p * 0x40u + 0x28u) & 0x800)) DM16(DMA(0xA98 + (u32)p * 2u))++;
    if (pause == 0) DM16(DMA(0xA50 + (u32)p * 4u + 2u))++;
    st = DM16(DMA(0xA80 + (u32)p * 2u));
    if (st >= 0 && ((CS32(c, 0x2B4) == -1 && (CS32(c, 0x2B0) != 0 || CS32(c, 0x2AC) != 0)) || CS32(c, 0x2B4) == 0)) {
        s32 a, b, y;

        if (st == 0) {
            DM16(DMA(0xA50 + (u32)p * 4u)) = 0;
            n = 0;
        } else {
            n = DM16(DMA(0xA50 + (u32)p * 4u));
            if (n < 10) {
                DM16(DMA(0xA50 + (u32)p * 4u)) = (s16)(n + 1);
                n = (s16)(n + 1);
            }
        }
        row = DMA(0x420 + (u32)p * 0x84u);
        e = row + (u32)n * 12u;
        DM16(e) = (s16)(CS32(c, 0x2B0) / 256);
        a = DM16(e);
        DM16(e + 2) = (s16)(CS32(c, 0x2AC) / 256 - a);
        b = DM16(e + 2);
        if (st == 2) {
            u8* mo = DP(u8, CU32(c, 0x114));
            s32 r1 = dm_frames(((gf32*)(DP(u8, CU32(mo, 0x1C)) + 0xC))->v);
            s32 r2 = dm_frames(((gf32*)(mo + 0xC))->v);

            y = r1 - r2 - a - b;
            DM16(e + 4) = (s16)y;
            DM16(e + 8) = (s16)y;
            y = DM16(e - 8) - (a + (DM16(e + 4) + b));   /* el asm relee e+4 tras escribirlo */
            DM16(e - 8) = (s16)y;
            DM16(e - 4) = (s16)y;
        } else {
            y = dm_frames(((gf32*)(DP(u8, CU32(DP(u8, CU32(c, 0x114)), 0x1C)) + 0xC))->v) - a - b;
            DM16(e + 4) = (s16)y;
            DM16(e + 8) = (s16)y;
            if (n != 0) DM16(e - 4) = (s16)(DM16(DMA(0xA50 + (u32)p * 4u + 2u)) - DM16(e - 12) - DM16(e - 10));
        }
        DM16(DMA(0xA50 + (u32)p * 4u + 2u)) = 0;
        DM16(e + 0xA) = (s16)CS32(c, 0x2BC);
        DM16(e + 6) = (s16)CS32(c, 0x2C8);
        DM32(DMA(0x210 + (u32)p * 0x2Cu + (u32)n * 4u)) = CU32(c, 0x138);
        DM32(DMA(0x000 + (u32)p * 0x2Cu + (u32)n * 4u)) = CU32(c, 0x13C);
    }
    GLIB_DPrintf(lbl_801FDE38 + 0x24C);
    e = DMA(0x420 + (u32)p * 0x84u);
    tot = 0;
    prv = 0;   /* r17: el valor de la entrada anterior (al final de cada vuelta, max(r18 + 6, 16)) */
    cur = 0;   /* r18 */
    k = 0;     /* r28: entradas seguidas que encajan con la anterior */
    for (i = 0; i <= DM16(DMA(0xA50 + (u32)p * 4u)); i++, e += 12) {
        u32 f;
        s32 v, w;

        if (!(DM16(DMA(0xA98 + (u32)p * 2u)) & 1)) {
            cur = DM16(e + 6);
            prv = DM16(e + 0xA);
            if (cur == prv) GLIB_DPrintf(lbl_801FDE38 + 0x26C, DM16(e), DM16(e + 2), DM16(e + 4), cur);
            else GLIB_DPrintf(lbl_801FDE38 + 0x290, DM16(e), DM16(e + 2), DM16(e + 4), prv, cur);
        } else {
            GLIB_DPrintf(lbl_801FDE38 + 0x2B4, DM16(e), DM16(e + 2), DM16(e + 8));
            if (i != 0 && DM16(e - 10) + DM16(e - 4) + DM16(e) - 1 < prv) {
                k++;
                if (DM16(e + 6) != 0) {
                    cur = dm_scale(DM16(e + 6), k);
                    prv = dm_scale(DM16(e + 0xA), k);
                } else {
                    prv = 0;
                    cur = 0;
                }
                if (cur == prv) GLIB_DPrintf(lbl_801FDE38 + 0x2CC, cur);
                else GLIB_DPrintf(lbl_801FDE38 + 0x2D8, prv, cur);
            } else if (i != 0 && DM16(e - 10) > 1 && DM16(e - 4) + DM16(e) < prv) {
                k++;
                cur = dm_scale(DM16(e + 6), k);
                prv = dm_scale(DM16(e + 0xA), k);
                if (cur == prv) GLIB_DPrintf(lbl_801FDE38 + 0x2E8, cur);
                else GLIB_DPrintf(lbl_801FDE38 + 0x2F4, prv, cur);
            } else {
                cur = DM16(e + 6);
                k = 0;
                prv = DM16(e + 0xA);
                if (cur == prv) GLIB_DPrintf(lbl_801FDE38 + 0x304, cur);
                else GLIB_DPrintf(lbl_801FDE38 + 0x310, prv, cur);
            }
        }
        tot += prv;
        v = DM16(e + 6) / 2 + 5;
        w = DM16(e + 6) + 9;
        if (v < 6) v = 6;
        if (v > 0x18) v = 0x18;
        if (w < 0x10) w = 0x10;
        if (w > 0x78) w = 0x78;
        GLIB_DPrintf(lbl_801FDE38 + 0x320, v, w);
        if (!(DM16(DMA(0xA98 + (u32)p * 2u)) & 1)) cur = DM16(e + 6);
        v = (s32)((u32)cur << 7) / 128 + 6;
        if (v < 0x10) v = 0x10;
        prv = v;
        GLIB_DPrintf(lbl_802783EC, v);
        v = cur * 0x99 / 128 + 6;
        if (v < 0x10) v = 0x10;
        GLIB_DPrintf(lbl_802783EC, v);
        GLIB_DPrintf(lbl_802783F4);
        f = DM32(DMA(0x210 + (u32)p * 0x2Cu + (u32)i * 4u));
        if (f & 0x40) GLIB_DPrintf(lbl_802781A8);
        if (f & 0x80) GLIB_DPrintf(lbl_802781B0);
        if (f & 0x100) GLIB_DPrintf(lbl_802783F8);
        if (f & 0x20000) GLIB_DPrintf(lbl_802783FC);
        if (f & 0x80000) GLIB_DPrintf(lbl_80278400);
        if (f & 0x100000) GLIB_DPrintf(lbl_80278404);
        if (f & 0x200000) GLIB_DPrintf(lbl_80278408);
        if (f & 0x400000) GLIB_DPrintf(lbl_8027840C);
        if (f & 0x800000) GLIB_DPrintf(lbl_80278410);
        if (f & 0x1000000) GLIB_DPrintf(lbl_80278414);
        if (f & 0x4000000) GLIB_DPrintf(lbl_80278418);
        if (f & 0x80000000) GLIB_DPrintf(lbl_8027841C);
        f = DM32(DMA(0x000 + (u32)p * 0x2Cu + (u32)i * 4u));
        if (f & 0x1) GLIB_DPrintf(lbl_80278420);
        if (f & 0x40) GLIB_DPrintf(lbl_80278424);
        if (f & 0x2) GLIB_DPrintf(lbl_8027842C);
        if (f & 0x4) GLIB_DPrintf(lbl_80278430);
        if (f & 0x100) GLIB_DPrintf(lbl_80278418);
        if (f & 0x200) GLIB_DPrintf(lbl_8027842C);
        if (f & 0x800) GLIB_DPrintf(lbl_80278438);
        if (f & 0x2000) GLIB_DPrintf(lbl_8027843C);
        GLIB_DPrintf(lbl_80278440);
    }
    GLIB_DPrintf(lbl_801FDE38 + 0x32C, tot);
    if (!(CU32(c, 0x128) & 0x80000000)) DM16(DMA(0xA80 + (u32)p * 2u)) = 0;
    else if (CS32(c, 0x2B0) == 0 && CS32(c, 0x2AC) == 0) DM16(DMA(0xA80 + (u32)p * 2u)) = CS32(c, 0x2B4) == -1 ? 2 : 1;
    else DM16(DMA(0xA80 + (u32)p * 2u)) = -1;
}

/* Flags k (0-12) del personaje: el título y, por cada bit puesto de su palabra (leída una vez), « nombre» de su tabla
 * (lbl_80206330 + k·0x100 + bit·4, un char* de consola); "\n" al final. k > 12 (sin signo): nada. */
void debug_print_flags(void* cp, s32 k) {
    static const u16 off[13] = {0x128, 0x12C, 0x130, 0x134, 0x138, 0x13C, 0x140, 0x144, 0x148, 0x87C, 0x14C, 0x150, 0x124};
    const char* tit[13] = {lbl_80278444, lbl_8027844C, lbl_80278450, lbl_80278454, lbl_80278458, lbl_8027845C, lbl_80278460,
                           lbl_80278464, lbl_80278468, lbl_8027846C, lbl_80278470, lbl_80278474, lbl_80278478};
    u8* c = (u8*)cp;
    u32 f, t;
    s32 i;

    if ((u32)k > 12) return;
    GLIB_DPrintf(tit[k]);
    f = CU32(c, off[k]);
    t = GADDR(lbl_80206330) + (u32)k * 0x100u;
    for (i = 0; i < 0x20; i++, f >>= 1, t += 4) {
        if (f & 1) GLIB_DPrintf(lbl_80278448, DP(char, DM32(t)));
    }
    GLIB_DPrintf(lbl_80278440);
}

/* contadores de la defensa, el derribo, el daño, la caída y la cancelación; y los del agarre, el nivel, el mareo y la acción */
void debug_print_values_1(void* cp, s32 x) {
    u8* c = (u8*)cp;

    (void)x;
    GLIB_DPrintf(lbl_801FE174, CU32(c, 0x2D8), CU32(c, 0x2DC), CU32(c, 0x2E4), CU32(c, 0x2E8), CU32(c, 0x2EC));
    GLIB_DPrintf(lbl_801FE1A4, CU32(c, 0x2F0), CU32(c, 0x2F4), CU32(c, 0x2A4), CU32(c, 0x2F8), CU32(c, 0x2FC), CU32(c, 0x300),
                 CU32(c, 0x304), CU32(c, 0x258));
}

/* el ataque en curso: caja, tiempos, dirección, fuerza, ángulo, daño, defensa y retroceso */
void debug_print_values_2(void* cp, s32 x) {
    u8* c = (u8*)cp;

    (void)x;
    GLIB_DPrintf(lbl_801FDE38 + 0x3AC, CU32(c, 0x250), CU32(c, 0x254), CU32(c, 0x15C));
    GLIB_DPrintf(lbl_801FDE38 + 0x3C4, CU32(c, 0x2A8), CU32(c, 0x2AC), CU32(c, 0x2B0), CU32(c, 0x2B4));
    GLIB_DPrintf(lbl_801FDE38 + 0x3E8, CU32(c, 0x2B8), CU32(c, 0x2BC), CU32(c, 0x2C0), CU32(c, 0x2C8), CU32(c, 0x29C));
    GLIB_DPrintf(lbl_801FDE38 + 0x414, CU32(c, 0x2D0), CU32(c, 0x2D4));
}

/* la velocidad de la animación y los números de acción (+0x238-+0x24C) */
void debug_print_values_3(void* cp, s32 x) {
    u8* c = (u8*)cp;

    (void)x;
    GLIB_DPrintf(lbl_801FE25C, CU32(c, 0x238), CU32(c, 0x23C), CU32(c, 0x240), CU32(c, 0x244), CU32(c, 0x24C));
}
#endif
