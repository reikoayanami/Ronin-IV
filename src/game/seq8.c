/* RKO (27/09/26 11:30) — T5.21: game/seq8.c = trozo de seq.c (0x800AB754-0x800B02E8, G4NJDA): grupo de opcodes 0x61
 * (0x4B94 B, más de 150 subopcodes: estado del menú, celdas, partida guardada, desbloqueos…). En el DOL, su asm
 * original; en el port, C solo de los subopcodes que pidió la frontera (el resto avisa con SEQ_CASE_UNIMPL). C++ en
 * el DOL (nombre C en el mapa). */
#include "game/tcgseq.h"

EXTERN_C_BEGIN
#if defined(__MWERKS__)
extern u8 jumptable_8020E610[];
extern u8 lbl_80201DC0[0x18];
extern u8 lbl_80210C30[0x58];
extern u8 lbl_80222BA8[0x18];
extern u8 lbl_80222E70[0x40];
extern u8 lbl_80222EB0[0x100];
extern u8 lbl_802231E8[0x1C0];
extern u8 lbl_80224B58[0x1670];
extern u8 lbl_802261C8[0x10];
extern u8 lbl_802261D8[0x2328];
extern u8 lbl_80277308[0x8];
extern u8 lbl_80277310[0x8];
extern gf64 lbl_80279740;
extern gf32 lbl_80279748;
extern gf64 lbl_80279750;
/* destinos de los `bl` del asm (declarados solo para MWCC) */
void fn_800D394C();
void fn_800D3920();
void fn_800D15D0();
void fn_800D1554();
void fn_800B0310();
void fn_800D9F68();
void fn_800D9C5C();
void fn_800D58E4();
void fn_800D1568();
void seq_init_choice();
void fn_800D6830();
void fn_800D681C();
void fn_80056AC8();
void fn_80056D28();
void fn_80056540();
void fn_80056858();
void fn_800D5198();
void fn_800575A0();
void fn_80056558();
void fn_800D56C4();
void fn_800D47BC();
void fn_800D47A4();
void fn_800D4F64();
void fn_800D434C();
void fn_800CFFA4();
void fn_800CFF38();
void set_sound_mode();
void set_rumble();
void PadRumbleAdd();
void fn_8001B780();
void update_sound_mode();
void fn_800907BC();
void call_HSD_PadRumbleRemoveAll();
void get_chr_unlocked_2();
void get_chr_unlocked_1();
void get_random();
void get_stg_unlocked();
void fn_800D91F0();
void fn_800DA168();
void fn_800DA13C();
void fn_8005CEAC();
void fn_800B02F8();
void fn_800B02E8();
void fn_800D5CE4();
void fn_800D5C6C();
void fn_800D5CB0();
void fn_800D5AF0();
void fn_800D5A50();
void fn_800D5C54();
void fn_800D5C3C();
void fn_800E2354();
void fn_800E2328();
void fn_800E2304();
void fn_800E22E0();
void fn_800E21BC();
void fn_800E1FB4();
void OSGetTime();
void OSTicksToCalendarTime();
void css_unset_chrs_loaded();
void fn_8005B2BC();
void fn_800057F0();
void fn_8000ABA8();
void fn_8000ABBC();
asm seqw* seq_opcode_group_61(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x670(r1)
    mflr r0
    stw r0, 0x674(r1)
    stmw r21, 0x644(r1)
    mr r29, r3
    mr r28, r4
    mr r30, r5
    li r23, 0x0
    bl get_lpCTD
    lwz r5, 0x0(r30)
    lis r4, lbl_802261D8@ha
    mr r31, r3
    extrwi r0, r5, 8, 8
    addi r22, r4, lbl_802261D8@l
    cmplwi r0, 0xf5
    bgt lbl_800B02D0
    lis r3, jumptable_8020E610@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020E610@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    addi r30, r30, 0x4
    bl fn_800D394C
    b lbl_800B02D0
    addi r30, r30, 0x4
    bl fn_800D3920
    b lbl_800B02D0
    mr r3, r29
    mr r4, r28
    mr r6, r30
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    mr r21, r3
    lwz r3, 0x0(r3)
    bl fn_800D15D0
    stw r3, 0x4c(r28)
    addi r30, r21, 0x4
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r0, r3
    addi r3, r30, 0x8
    mr r22, r0
    bl TCGRead2
    mr r21, r3
    mr r3, r22
    bl fn_800D1554
    lwz r4, 0x0(r31)
    slwi r0, r21, 2
    addi r30, r30, 0xc
    stwx r3, r4, r0
    b lbl_800B02D0
    lwz r4, 0x4(r30)
    mr r3, r29
    bl fn_800B0310
    addi r4, r1, 0xb0
    li r5, 0x1
    bl fn_800D9F68
    addi r3, r1, 0xb0
    li r4, 0x1
    bl fn_800D9C5C
    addi r30, r30, 0x8
    b lbl_800B02D0
    lwz r4, 0x4(r30)
    mr r3, r29
    bl fn_800B0310
    mr r0, r3
    addi r3, r30, 0x8
    mr r21, r0
    bl TCGRead
    mr r0, r3
    mr r3, r21
    mr r21, r0
    addi r4, r1, 0x1c8
    mr r5, r21
    bl fn_800D9F68
    mr r4, r21
    addi r3, r1, 0x1c8
    bl fn_800D9C5C
    addi r30, r30, 0xc
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r23, r3
    lwz r3, 0x8(r31)
    mulli r0, r23, 0xf4
    add r3, r3, r0
    lwz r0, 0x4(r3)
    cmpwi r0, -0x1
    beq lbl_800AB904
    addi r3, r30, 0x8
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0xc
    bl TCGRead
    mr r21, r3
    addi r3, r30, 0x10
    bl TCGRead
    mr r0, r3
    clrlwi r3, r23, 16
    clrlwi r4, r22, 16
    clrlwi r5, r21, 16
    clrlwi r6, r0, 16
    li r7, 0x0
    bl fn_800D58E4
    stw r3, 0x4c(r28)
    b lbl_800AB90C
lbl_800AB904:
    li r0, 0x0
    stw r0, 0x4c(r28)
lbl_800AB90C:
    addi r30, r30, 0x14
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0x8
    bl TCGRead2
    mr r21, r3
    mr r3, r22
    bl fn_800D1568
    lwz r4, 0x0(r31)
    slwi r0, r21, 2
    addi r30, r30, 0xc
    stwx r3, r4, r0
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mulli r21, r3, 0xf4
    lwz r0, 0x8(r31)
    add r3, r0, r21
    lwz r0, 0x4(r3)
    cmpwi r0, -0x1
    beq lbl_800AB98C
    addi r3, r30, 0x8
    bl TCGRead
    lwz r4, 0x8(r31)
    clrlwi r0, r3, 16
    add r4, r4, r21
    lwz r3, 0x4(r4)
    clrrwi r3, r3, 16
    add r0, r3, r0
    stw r0, 0x4(r4)
lbl_800AB98C:
    addi r30, r30, 0xc
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mulli r21, r3, 0xf4
    lwz r0, 0x8(r31)
    add r3, r0, r21
    lwz r0, 0x4(r3)
    cmpwi r0, -0x1
    beq lbl_800AB9C8
    addi r3, r30, 0x8
    bl TCGRead
    lwz r0, 0x8(r31)
    add r4, r0, r21
    stw r3, 0xc(r4)
lbl_800AB9C8:
    addi r30, r30, 0xc
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0x8
    bl TCGRead
    mr r23, r3
    addi r3, r30, 0xc
    bl TCGRead
    mr r24, r3
    addi r3, r30, 0x10
    bl TCGRead
    mr r25, r3
    addi r3, r30, 0x14
    bl TCGRead
    mr r26, r3
    addi r3, r30, 0x18
    bl TCGRead
    mr r29, r3
    addi r3, r30, 0x1c
    bl TCGRead
    mr r28, r3
    addi r3, r30, 0x20
    bl TCGRead
    mr r27, r3
    addi r3, r30, 0x24
    bl TCGRead
    mr r21, r3
    addi r3, r30, 0x28
    bl TCGRead
    mulli r0, r23, 0x30
    lwz r4, lbl_80277310(r13)
    cmpwi r21, 0x0
    add r4, r4, r0
    stw r3, 0x4(r4)
    bne lbl_800ABA70
    li r3, 0x8f
    li r0, 0x0
    stw r3, 0x0(r4)
    sth r0, 0x8(r4)
    b lbl_800ABAB8
lbl_800ABA70:
    cmpwi r21, 0x1
    bne lbl_800ABA8C
    li r3, 0x88
    li r0, 0x6
    stw r3, 0x0(r4)
    sth r0, 0x8(r4)
    b lbl_800ABAB8
lbl_800ABA8C:
    cmpwi r21, 0x2
    bne lbl_800ABAA8
    li r3, 0x82
    li r0, 0x3
    stw r3, 0x0(r4)
    sth r0, 0x8(r4)
    b lbl_800ABAB8
lbl_800ABAA8:
    li r3, 0x8f
    li r0, 0x0
    stw r3, 0x0(r4)
    sth r0, 0x8(r4)
lbl_800ABAB8:
    li r0, 0x0
    lis r7, 0x4330
    sth r0, 0xa(r4)
    xoris r8, r24, 0x8000
    xoris r6, r25, 0x8000
    li r10, 0x72
    stw r27, 0xc(r4)
    mulli r3, r22, 0xf4
    li r9, 0x20
    lfd f1, lbl_80279750(r2)
    stw r24, 0x1c(r4)
    li r5, -0x1
    addi r30, r30, 0x2c
    stw r25, 0x20(r4)
    stw r26, 0x24(r4)
    stw r29, 0x28(r4)
    stw r28, 0x10(r4)
    lwz r4, 0x8(r31)
    stw r8, 0x62c(r1)
    add r4, r4, r3
    stw r10, 0x14(r4)
    lwz r4, 0x8(r31)
    stw r7, 0x628(r1)
    add r4, r4, r3
    stw r23, 0xec(r4)
    lfd f0, 0x628(r1)
    lwz r4, 0x8(r31)
    fsubs f0, f0, f1
    stw r6, 0x634(r1)
    add r4, r4, r3
    stw r9, 0x20(r4)
    lwz r4, 0x8(r31)
    stw r7, 0x630(r1)
    add r4, r4, r3
    stfs f0, 0x34(r4)
    lfd f0, 0x630(r1)
    lwz r4, 0x8(r31)
    fsubs f0, f0, f1
    add r4, r4, r3
    stfs f0, 0x38(r4)
    lwz r4, 0x8(r31)
    add r4, r4, r3
    stw r0, 0xa4(r4)
    lwz r0, 0x8(r31)
    add r3, r0, r3
    stw r5, 0xc0(r3)
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r23, r3
    addi r3, r30, 0x8
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0xc
    bl TCGRead
    mr r4, r3
    mr r3, r29
    bl fn_800B0310
    stw r3, 0x10(r1)
    mulli r5, r23, 0xf4
    addi r30, r30, 0x10
    lwz r0, 0x8(r31)
    add r3, r0, r5
    stw r22, 0x14(r3)
    lwz r0, 0x8(r31)
    lwz r4, 0x10(r1)
    add r3, r0, r5
    stw r4, 0xec(r3)
    lwz r0, 0x8(r31)
    add r3, r0, r5
    lwz r0, 0x20(r3)
    ori r0, r0, 0x20
    stw r0, 0x20(r3)
    lwz r4, 0x10(r1)
    lwz r3, 0x0(r4)
    lwz r0, 0x4(r4)
    lwz r4, 0x8(r4)
    subf r0, r3, r0
    srawi r3, r0, 31
    xor r0, r3, r0
    subf r0, r3, r0
    mullw r0, r4, r0
    stw r0, 0x4c(r28)
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    addi r30, r30, 0x8
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead2
    mr r22, r3
    addi r3, r30, 0x8
    bl TCGRead
    lis r5, lbl_80210C30@ha
    lwz r4, 0x0(r31)
    addi r5, r5, lbl_80210C30@l
    slwi r0, r22, 2
    lbzx r3, r5, r3
    addi r30, r30, 0xc
    extsb r3, r3
    stwx r3, r4, r0
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r23, r3
    addi r3, r30, 0x8
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0xc
    bl TCGRead
    mulli r7, r23, 0xf4
    lwz r0, 0x8(r31)
    li r5, 0x0
    li r4, 0x1
    add r6, r0, r7
    addi r30, r30, 0x10
    stw r22, 0x88(r6)
    lwz r0, 0x8(r31)
    add r6, r0, r7
    stw r3, 0x8c(r6)
    lwz r0, 0x8(r31)
    add r6, r0, r7
    stw r22, 0x90(r6)
    lwz r0, 0x8(r31)
    add r6, r0, r7
    stw r3, 0x94(r6)
    lwz r0, 0x8(r31)
    add r3, r0, r7
    stw r5, 0x78(r3)
    lwz r0, 0x8(r31)
    add r3, r0, r7
    stw r5, 0x7c(r3)
    lwz r0, 0x8(r31)
    add r3, r0, r7
    stw r4, 0x80(r3)
    lwz r0, 0x8(r31)
    add r3, r0, r7
    stw r4, 0x84(r3)
    lwz r0, 0x8(r31)
    add r3, r0, r7
    lwz r0, 0x20(r3)
    rlwinm r0, r0, 0, 30, 27
    stw r0, 0x20(r3)
    lwz r0, 0x8(r31)
    add r3, r0, r7
    lwz r0, 0x20(r3)
    ori r0, r0, 0xc
    stw r0, 0x20(r3)
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r23, r3
    addi r3, r30, 0x8
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0xc
    bl TCGRead
    mulli r6, r23, 0xf4
    lwz r0, 0x8(r31)
    li r5, 0x0
    addi r30, r30, 0x10
    add r4, r0, r6
    lwz r0, 0x98(r4)
    stw r0, 0x88(r4)
    lwz r0, 0x8(r31)
    add r4, r0, r6
    lwz r0, 0x98(r4)
    stw r0, 0x8c(r4)
    lwz r0, 0x8(r31)
    add r4, r0, r6
    stw r22, 0x90(r4)
    lwz r0, 0x8(r31)
    add r4, r0, r6
    stw r22, 0x94(r4)
    lwz r0, 0x8(r31)
    add r4, r0, r6
    stw r5, 0x78(r4)
    lwz r0, 0x8(r31)
    add r4, r0, r6
    stw r5, 0x7c(r4)
    lwz r0, 0x8(r31)
    add r4, r0, r6
    stw r3, 0x80(r4)
    lwz r0, 0x8(r31)
    add r4, r0, r6
    stw r3, 0x84(r4)
    lwz r0, 0x8(r31)
    add r3, r0, r6
    lwz r0, 0x20(r3)
    rlwinm r0, r0, 0, 30, 27
    stw r0, 0x20(r3)
    lwz r0, 0x8(r31)
    add r3, r0, r6
    lwz r0, 0x20(r3)
    ori r0, r0, 0x2
    stw r0, 0x20(r3)
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r23, r3
    addi r3, r30, 0x8
    bl TCGRead2
    mr r22, r3
    addi r3, r30, 0xc
    bl TCGRead2
    mulli r7, r23, 0xf4
    lwz r6, 0x8(r31)
    slwi r0, r3, 2
    lwz r5, 0x0(r31)
    slwi r4, r22, 2
    add r3, r6, r7
    lfs f0, 0x34(r3)
    addi r30, r30, 0x10
    fctiwz f0, f0
    stfd f0, 0x630(r1)
    lwz r3, 0x634(r1)
    stwx r3, r5, r4
    lwz r4, 0x8(r31)
    lwz r3, 0x0(r31)
    add r4, r4, r7
    lfs f0, 0x38(r4)
    fctiwz f0, f0
    stfd f0, 0x628(r1)
    lwz r4, 0x62c(r1)
    stwx r4, r3, r0
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0x8
    bl TCGRead
    lwz r4, 0x8(r31)
    mulli r5, r3, 0xf4
    addi r30, r30, 0xc
    addi r3, r4, 0x98
    mulli r4, r22, 0xf4
    lwzx r0, r3, r5
    stwx r0, r3, r4
    lwz r3, 0x8(r31)
    addi r3, r3, 0x9c
    lwzx r0, r3, r5
    stwx r0, r3, r4
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    bl seq_init_choice
    addi r30, r30, 0x8
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r21, r3
    addi r3, r30, 0x8
    bl TCGRead
    mr r4, r3
    mr r3, r21
    bl fn_800D6830
    addi r30, r30, 0xc
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r21, r3
    addi r3, r30, 0x8
    bl TCGRead2
    mr r22, r3
    mr r3, r21
    bl fn_800D681C
    lwz r4, 0x0(r31)
    slwi r0, r22, 2
    addi r30, r30, 0xc
    stwx r3, r4, r0
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r21, r3
    addi r3, r30, 0x8
    bl TCGRead
    mr r24, r3
    addi r3, r30, 0xc
    bl TCGRead
    mr r23, r3
    addi r3, r30, 0x10
    bl TCGRead
    mr r25, r3
    mr r3, r29
    mr r4, r21
    bl fn_800B0310
    mr r22, r3
    mr r3, r29
    mr r4, r25
    bl fn_800B0310
    slwi r0, r24, 2
    subi r4, r23, 0x1
    add r7, r22, r0
    li r6, -0x1
    subf r0, r24, r4
    stw r6, 0x0(r7)
    mtctr r0
    cmpw r24, r4
    bge lbl_800ABF94
lbl_800ABF64:
    lwz r0, 0x4(r7)
    stw r0, 0x0(r7)
    stw r6, 0x4(r7)
    lwz r0, 0x0(r7)
    cmpwi r0, 0x0
    blt lbl_800ABF8C
    slwi r5, r0, 2
    lwzx r4, r3, r5
    subi r0, r4, 0x1
    stwx r0, r3, r5
lbl_800ABF8C:
    addi r7, r7, 0x4
    bdnz lbl_800ABF64
lbl_800ABF94:
    addi r30, r30, 0x14
    b lbl_800B02D0
    mr r3, r29
    mr r4, r28
    mr r6, r30
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    mr r22, r3
    bl TCGRead
    mr r0, r3
    addi r3, r22, 0x4
    mr r21, r0
    bl TCGRead
    mr r0, r3
    addi r3, r22, 0x8
    mr r23, r0
    bl TCGRead2
    lwz r5, 0x0(r31)
    slwi r6, r3, 2
    lwz r4, 0x10(r1)
    mr r3, r23
    lwzx r0, r5, r6
    add r7, r5, r6
    mr r6, r21
    addi r5, r1, 0x24
    stb r0, 0x24(r1)
    lwz r0, 0x4(r7)
    stb r0, 0x25(r1)
    lwz r0, 0x8(r7)
    stb r0, 0x26(r1)
    lwz r0, 0xc(r7)
    stb r0, 0x27(r1)
    lwz r0, 0x10(r7)
    stb r0, 0x28(r1)
    lwz r4, 0x0(r4)
    bl fn_80056AC8
    addi r30, r22, 0xc
    b lbl_800B02D0
    mr r3, r29
    mr r4, r28
    mr r6, r30
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    mr r22, r3
    bl TCGRead
    lwz r5, 0x10(r1)
    mr r4, r3
    lwz r3, 0x0(r5)
    bl fn_80056D28
    stw r3, 0x4c(r28)
    addi r30, r22, 0x4
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    bl fn_80056540
    addi r30, r30, 0x8
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead2
    lha r0, 0x152(r22)
    cmpwi r0, 0x2
    bne lbl_800AC094
    lwz r5, 0x1b0(r22)
    b lbl_800AC098
lbl_800AC094:
    lwz r5, 0x46c(r22)
lbl_800AC098:
    lwz r4, 0x0(r31)
    slwi r0, r3, 2
    addi r30, r30, 0x8
    stwx r5, r4, r0
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead2
    lha r0, 0x152(r22)
    cmpwi r0, 0x2
    bne lbl_800AC0C4
    lwz r24, 0x1d0(r22)
lbl_800AC0C4:
    lha r0, 0x40e(r22)
    cmpwi r0, 0x2
    bne lbl_800AC0D4
    lwz r24, 0x48c(r22)
lbl_800AC0D4:
    lis r4, 0x5
    addi r0, r4, 0x7e3f
    cmpw r24, r0
    ble lbl_800AC0E8
    mr r24, r0
lbl_800AC0E8:
    lwz r4, 0x0(r31)
    slwi r0, r3, 2
    addi r30, r30, 0x8
    stwx r24, r4, r0
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead2
    lwz r0, 0x0(r30)
    clrlwi. r0, r0, 16
    bne lbl_800AC12C
    lha r0, 0x152(r22)
    cmpwi r0, 0x2
    bne lbl_800AC124
    lwz r5, 0x17c(r22)
    b lbl_800AC154
lbl_800AC124:
    lwz r5, 0x438(r22)
    b lbl_800AC154
lbl_800AC12C:
    lha r0, 0x152(r22)
    li r5, 0x0
    cmpwi r0, 0x2
    bne lbl_800AC140
    lwz r5, 0x17c(r22)
lbl_800AC140:
    lha r0, 0x40e(r22)
    cmpwi r0, 0x2
    bne lbl_800AC154
    lwz r0, 0x438(r22)
    add r5, r5, r0
lbl_800AC154:
    lwz r4, 0x0(r31)
    slwi r0, r3, 2
    addi r30, r30, 0x8
    stwx r5, r4, r0
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    addi r3, r30, 0x8
    bl TCGRead
    addi r3, r30, 0xc
    bl TCGRead2
    lha r0, 0x152(r22)
    cmpwi r0, 0x2
    bne lbl_800AC190
    lha r23, 0x156(r22)
lbl_800AC190:
    lha r0, 0x40e(r22)
    cmpwi r0, 0x2
    bne lbl_800AC1A0
    lha r23, 0x412(r22)
lbl_800AC1A0:
    lwz r4, 0x0(r31)
    slwi r0, r3, 2
    addi r30, r30, 0x10
    stwx r23, r4, r0
    b lbl_800B02D0
    mr r3, r29
    mr r4, r28
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    mr r27, r3
    bl TCGRead
    mr r0, r3
    addi r3, r27, 0x4
    mr r21, r0
    bl TCGRead
    mr r0, r3
    addi r3, r27, 0x8
    mr r23, r0
    bl TCGRead2
    mr r22, r3
    addi r3, r27, 0xc
    bl TCGRead2
    lwz r11, 0x0(r31)
    slwi r5, r22, 2
    slwi r12, r3, 2
    lwz r4, 0x10(r1)
    lwzx r0, r11, r5
    add r10, r11, r5
    add r9, r11, r12
    lwz r5, 0xc(r1)
    stb r0, 0x1c(r1)
    mr r3, r23
    mr r8, r21
    addi r6, r1, 0x1c
    lwz r0, 0x4(r10)
    addi r7, r1, 0x14
    stb r0, 0x1d(r1)
    lwz r0, 0x8(r10)
    stb r0, 0x1e(r1)
    lwz r0, 0xc(r10)
    stb r0, 0x1f(r1)
    lwz r0, 0x10(r10)
    stb r0, 0x20(r1)
    lwzx r0, r11, r12
    stb r0, 0x14(r1)
    lwz r0, 0x4(r9)
    stb r0, 0x15(r1)
    lwz r0, 0x8(r9)
    stb r0, 0x16(r1)
    lwz r0, 0xc(r9)
    stb r0, 0x17(r1)
    lwz r0, 0x10(r9)
    stb r0, 0x18(r1)
    lwz r4, 0x0(r4)
    lwz r5, 0x0(r5)
    bl fn_80056858
    addi r30, r27, 0x10
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r21, r3
    addi r3, r30, 0x8
    bl TCGRead2
    mr r22, r3
    mr r3, r21
    bl fn_800D5198
    lwz r4, 0x0(r31)
    slwi r0, r22, 2
    stwx r3, r4, r0
    lwz r3, 0x0(r31)
    lwzx r3, r3, r0
    bl fn_800575A0
    addi r30, r30, 0xc
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0x8
    bl TCGRead2
    li r23, 0x0
    slwi r21, r3, 2
lbl_800AC2EC:
    cmpwi r22, 0x3
    beq lbl_800AC344
    bge lbl_800AC304
    cmpwi r22, 0x2
    bge lbl_800AC328
    b lbl_800AC35C
lbl_800AC304:
    cmpwi r22, 0x5
    bge lbl_800AC35C
    mr r3, r23
    mr r4, r22
    bl fn_80056558
    lwz r0, 0x10(r3)
    lwz r3, 0x0(r31)
    stwx r0, r3, r21
    b lbl_800AC35C
lbl_800AC328:
    mr r3, r23
    mr r4, r22
    bl fn_80056558
    lwz r0, 0x1c(r3)
    lwz r3, 0x0(r31)
    stwx r0, r3, r21
    b lbl_800AC35C
lbl_800AC344:
    mr r3, r23
    mr r4, r22
    bl fn_80056558
    lwz r0, 0x14(r3)
    lwz r3, 0x0(r31)
    stwx r0, r3, r21
lbl_800AC35C:
    addi r23, r23, 0x1
    addi r21, r21, 0x4
    cmpwi r23, 0xa
    blt lbl_800AC2EC
    addi r30, r30, 0xc
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead2
    mr r28, r3
    addi r3, r30, 0x8
    bl TCGRead2
    mr r22, r3
    addi r3, r30, 0xc
    bl TCGRead
    mr r27, r3
    li r4, 0x7
    bl fn_800D56C4
    lis r4, 0x6666
    lis r5, 0x51ec
    addi r9, r4, 0x6667
    lis r4, 0x1062
    mulhw r0, r9, r27
    subi r5, r5, 0x7ae1
    addi r23, r4, 0x4dd3
    lwz r8, 0x0(r31)
    lis r4, 0x68dc
    slwi r7, r22, 2
    srawi r6, r0, 2
    subi r22, r4, 0x7453
    srawi r0, r0, 2
    stwx r3, r8, r7
    srwi r3, r0, 31
    srwi r8, r6, 31
    add r7, r0, r3
    lis r3, 0x14f9
    mulhw r4, r9, r7
    add r0, r6, r8
    subi r12, r3, 0x4a77
    lwz r8, 0x0(r31)
    lis r3, 0x431c
    slwi r10, r28, 2
    srawi r4, r4, 2
    subi r11, r3, 0x217d
    mulhw r3, r5, r27
    srwi r5, r4, 31
    add r6, r4, r5
    srawi r3, r3, 5
    srwi r4, r3, 31
    add r5, r3, r4
    mulhw r3, r9, r5
    srawi r4, r3, 2
    mulhw r3, r23, r27
    srwi r23, r4, 31
    add r4, r4, r23
    srawi r3, r3, 6
    srwi r23, r3, 31
    add r3, r3, r23
    mulhw r23, r9, r3
    mulli r24, r0, 0xa
    srawi r23, r23, 2
    mulhw r0, r22, r27
    srwi r22, r23, 31
    subf r24, r24, r27
    stwx r24, r8, r10
    add r22, r23, r22
    lwz r8, 0x0(r31)
    srawi r0, r0, 12
    add r23, r8, r10
    srwi r8, r0, 31
    add r0, r0, r8
    mulhw r8, r9, r0
    mulli r24, r6, 0xa
    srawi r8, r8, 2
    mulhw r6, r12, r27
    srwi r12, r8, 31
    subf r7, r24, r7
    stw r7, 0x4(r23)
    add r8, r8, r12
    lwz r7, 0x0(r31)
    mulli r23, r4, 0xa
    srawi r4, r6, 13
    add r12, r7, r10
    srwi r6, r4, 31
    add r7, r4, r6
    subf r5, r23, r5
    mulhw r4, r9, r7
    stw r5, 0x8(r12)
    lwz r5, 0x0(r31)
    add r12, r5, r10
    mulli r22, r22, 0xa
    srawi r5, r4, 2
    mulhw r4, r11, r27
    srwi r6, r5, 31
    subf r3, r22, r3
    stw r3, 0xc(r12)
    add r5, r5, r6
    lwz r6, 0x0(r31)
    srawi r3, r4, 18
    add r6, r6, r10
    mulli r8, r8, 0xa
    srwi r4, r3, 31
    add r4, r3, r4
    mulhw r3, r9, r4
    subf r0, r8, r0
    stw r0, 0x10(r6)
    lwz r0, 0x0(r31)
    mulli r6, r5, 0xa
    add r5, r0, r10
    srawi r0, r3, 2
    subf r6, r6, r7
    srwi r3, r0, 31
    stw r6, 0x14(r5)
    add r0, r0, r3
    mulli r3, r0, 0xa
    lwz r0, 0x0(r31)
    subf r4, r3, r4
    add r3, r0, r10
    stw r4, 0x18(r3)
    addi r30, r30, 0x10
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r21, r3
    addi r3, r30, 0x8
    bl TCGRead
    mr r23, r3
    addi r3, r30, 0xc
    bl TCGRead2
    mr r22, r3
    mr r3, r23
    mr r4, r21
    bl fn_80056558
    lbz r0, 0x0(r3)
    slwi r6, r22, 2
    lwz r4, 0x0(r31)
    addi r30, r30, 0x10
    extsb r0, r0
    stwx r0, r4, r6
    lbz r4, 0x1(r3)
    lwz r0, 0x0(r31)
    extsb r5, r4
    add r4, r0, r6
    stw r5, 0x4(r4)
    lbz r4, 0x2(r3)
    lwz r0, 0x0(r31)
    extsb r5, r4
    add r4, r0, r6
    stw r5, 0x8(r4)
    lbz r3, 0x3(r3)
    lwz r0, 0x0(r31)
    extsb r4, r3
    add r3, r0, r6
    stw r4, 0xc(r3)
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r21, r3
    addi r3, r30, 0x8
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0xc
    bl TCGRead2
    mr r27, r3
    mr r3, r22
    mr r4, r21
    bl fn_80056558
    lis r4, 0x8889
    lwz r9, 0x14(r3)
    subi r7, r4, 0x7777
    lis r3, 0x91a3
    mulhw r4, r7, r9
    subi r0, r3, 0x4c3b
    add r4, r4, r9
    srawi r3, r4, 5
    srwi r5, r3, 31
    add r3, r3, r5
    mulli r3, r3, 0x3c
    subf r3, r3, r9
    mulli r3, r3, 0x64
    mulhw r5, r7, r3
    add r3, r5, r3
    srawi r5, r3, 5
    srawi r3, r4, 5
    srwi r4, r3, 31
    srwi r8, r5, 31
    add r6, r3, r4
    mulhw r3, r7, r6
    add r5, r5, r8
    mulhw r0, r0, r9
    add r3, r3, r6
    srawi r3, r3, 5
    add r0, r0, r9
    srwi r4, r3, 31
    srawi r0, r0, 11
    add r4, r3, r4
    srwi r3, r0, 31
    add r3, r0, r3
    mulli r0, r4, 0x3c
    cmpwi r3, 0x63
    mr r12, r3
    subf r4, r0, r6
    ble lbl_800AC690
    li r5, 0x63
    li r12, 0x63
    li r4, 0x3b
lbl_800AC690:
    lis r3, 0x6666
    lwz r6, 0x0(r31)
    addi r0, r3, 0x6667
    li r9, 0xa
    mulhw r7, r0, r12
    slwi r3, r27, 2
    addi r30, r30, 0x10
    add r10, r6, r3
    li r6, 0xb
    srawi r8, r7, 2
    srwi r11, r8, 31
    srawi r7, r7, 2
    add r11, r8, r11
    srwi r8, r7, 31
    stw r11, 0x1c(r10)
    add r7, r7, r8
    mulli r8, r7, 0xa
    lwz r7, 0x0(r31)
    add r7, r7, r3
    subf r8, r8, r12
    stw r8, 0x18(r7)
    mulhw r7, r0, r4
    lwz r8, 0x0(r31)
    add r8, r8, r3
    stw r9, 0x14(r8)
    srawi r10, r7, 2
    srwi r11, r10, 31
    srawi r7, r7, 2
    lwz r9, 0x0(r31)
    srwi r8, r7, 31
    add r10, r10, r11
    add r9, r9, r3
    add r7, r7, r8
    mulli r8, r7, 0xa
    stw r10, 0x10(r9)
    lwz r7, 0x0(r31)
    subf r8, r8, r4
    add r4, r7, r3
    stw r8, 0xc(r4)
    mulhw r0, r0, r5
    lwz r4, 0x0(r31)
    add r4, r4, r3
    srawi r7, r0, 2
    stw r6, 0x8(r4)
    srawi r0, r0, 2
    srwi r8, r7, 31
    lwz r6, 0x0(r31)
    srwi r4, r0, 31
    add r0, r0, r4
    add r7, r7, r8
    add r4, r6, r3
    stw r7, 0x4(r4)
    mulli r0, r0, 0xa
    lwz r4, 0x0(r31)
    subf r0, r0, r5
    stwx r0, r4, r3
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r21, r3
    addi r3, r30, 0x8
    bl TCGRead2
    mr r23, r3
    addi r3, r30, 0xc
    bl TCGRead2
    mr r22, r3
    mr r3, r21
    bl fn_800D47BC
    lwz r4, 0x0(r31)
    slwi r0, r23, 2
    stwx r3, r4, r0
    mr r3, r21
    bl fn_800D47A4
    lwz r4, 0x0(r31)
    slwi r0, r22, 2
    addi r30, r30, 0x10
    stwx r3, r4, r0
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead2
    lwz r5, 0x0(r31)
    slwi r0, r3, 2
    add r4, r5, r0
    lwzx r3, r5, r0
    lwz r4, 0x4(r4)
    bl fn_800D4F64
    addi r30, r30, 0x8
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r21, r3
    addi r3, r30, 0x8
    bl TCGRead
    mr r23, r3
    addi r3, r30, 0xc
    bl TCGRead2
    mr r22, r3
    mr r3, r23
    mr r4, r21
    bl fn_80056558
    lha r4, 0x20(r3)
    slwi r0, r22, 2
    lwz r3, 0x0(r31)
    addi r30, r30, 0x10
    stwx r4, r3, r0
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r21, r3
    addi r3, r30, 0x8
    bl TCGRead
    mr r23, r3
    addi r3, r30, 0xc
    bl TCGRead2
    mr r22, r3
    mr r3, r21
    mr r4, r23
    bl fn_800D434C
    lwz r4, 0x0(r31)
    slwi r0, r22, 2
    addi r30, r30, 0x10
    stwx r3, r4, r0
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    addi r3, r30, 0x8
    bl TCGRead
    addi r3, r30, 0xc
    bl TCGRead2
    mr r23, r3
    addi r3, r30, 0x10
    bl TCGRead2
    lha r6, 0x156(r22)
    slwi r4, r23, 2
    lwz r5, 0x0(r31)
    slwi r0, r3, 2
    addi r30, r30, 0x14
    stwx r6, r5, r4
    lha r4, 0x412(r22)
    lwz r3, 0x0(r31)
    stwx r4, r3, r0
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    addi r3, r30, 0x8
    bl TCGRead
    addi r3, r30, 0xc
    bl TCGRead2
    mr r25, r3
    addi r3, r30, 0x10
    bl TCGRead2
    mr r23, r3
    addi r3, r30, 0x14
    bl TCGRead2
    lha r0, 0x152(r22)
    cmpwi r0, 0x2
    bne lbl_800AC908
    addi r24, r22, 0x14c
lbl_800AC908:
    lha r0, 0x40e(r22)
    cmpwi r0, 0x2
    bne lbl_800AC918
    addi r24, r22, 0x408
lbl_800AC918:
    lwz r7, 0x98(r24)
    slwi r5, r25, 2
    lwz r6, 0x0(r31)
    slwi r0, r3, 2
    slwi r4, r23, 2
    addi r30, r30, 0x18
    stwx r7, r6, r5
    lwz r5, 0x9c(r24)
    lwz r3, 0x0(r31)
    stwx r5, r3, r4
    lwz r4, 0xa0(r24)
    lwz r3, 0x0(r31)
    stwx r4, r3, r0
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    bl fn_800CFFA4
    addi r30, r30, 0x8
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    bl fn_800CFF38
    addi r30, r30, 0x8
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    bl set_sound_mode
    addi r30, r30, 0x8
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r21, r3
    addi r3, r30, 0x8
    bl TCGRead
    lis r4, lbl_802231E8@ha
    slwi r0, r21, 1
    addi r4, r4, lbl_802231E8@l
    add r5, r4, r0
    li r0, 0x0
    sth r0, 0x1aa(r5)
    mr r4, r3
    mr r3, r21
    bl set_rumble
    addi r30, r30, 0xc
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r21, r3
    addi r3, r30, 0x8
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0xc
    bl TCGRead
    lis r4, lbl_802231E8@ha
    mr r5, r3
    addi r4, r4, lbl_802231E8@l
    slwi r0, r21, 1
    add r4, r4, r0
    mr r3, r21
    li r0, 0x1
    sth r0, 0x1aa(r4)
    mr r4, r22
    bl PadRumbleAdd
    addi r30, r30, 0x10
    b lbl_800B02D0
    lwz r0, 0x4(r30)
    addi r3, r1, 0x8
    slwi r0, r0, 2
    add r4, r22, r0
    lwz r0, 0x2220(r4)
    stw r0, 0x8(r1)
    lwz r4, 0x8(r30)
    bl fn_8001B780
    addi r30, r30, 0xc
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r23, r3
    addi r3, r30, 0x8
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0xc
    bl TCGRead
    mulli r7, r23, 0xf4
    lwz r0, 0x8(r31)
    add r6, r0, r7
    lwz r0, 0x4(r6)
    cmpwi r0, -0x1
    beq lbl_800ACB00
    lfs f0, 0x34(r6)
    xoris r4, r22, 0x8000
    lis r0, 0x4330
    stw r4, 0x634(r1)
    lfd f1, lbl_80279750(r2)
    li r5, 0x0
    stfs f0, 0x44(r6)
    li r4, 0x8
    lwz r6, 0x8(r31)
    stw r0, 0x630(r1)
    add r6, r6, r7
    lfs f2, 0x38(r6)
    lfd f0, 0x630(r1)
    stfs f2, 0x48(r6)
    fsubs f0, f0, f1
    lwz r0, 0x8(r31)
    add r6, r0, r7
    lfs f1, 0x34(r6)
    stfs f1, 0x4c(r6)
    lwz r0, 0x8(r31)
    add r6, r0, r7
    lfs f1, 0x38(r6)
    fsubs f0, f1, f0
    stfs f0, 0x50(r6)
    lwz r0, 0x8(r31)
    add r6, r0, r7
    stw r3, 0x2c(r6)
    lwz r0, 0x8(r31)
    add r3, r0, r7
    stw r5, 0x28(r3)
    lwz r0, 0x8(r31)
    add r3, r0, r7
    stw r4, 0x1c(r3)
lbl_800ACB00:
    addi r30, r30, 0x10
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    lis r4, lbl_80224B58@ha
    addi r30, r30, 0x8
    addi r4, r4, lbl_80224B58@l
    stw r3, 0x20(r4)
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead2
    lis r5, lbl_80224B58@ha
    lwz r4, 0x0(r31)
    addi r5, r5, lbl_80224B58@l
    slwi r0, r3, 2
    lwz r3, 0x20(r5)
    addi r30, r30, 0x8
    stwx r3, r4, r0
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r24, r3
    addi r3, r30, 0x8
    bl TCGRead
    mr r23, r3
    addi r3, r30, 0xc
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0x10
    bl TCGRead
    mulli r5, r24, 0xf4
    lwz r0, 0x8(r31)
    addi r30, r30, 0x14
    add r4, r0, r5
    stw r23, 0x14(r4)
    lwz r0, 0x8(r31)
    add r4, r0, r5
    stw r22, 0xec(r4)
    lwz r0, 0x8(r31)
    add r4, r0, r5
    stw r3, 0xf0(r4)
    lwz r0, 0x8(r31)
    add r3, r0, r5
    lwz r0, 0x20(r3)
    ori r0, r0, 0x20
    stw r0, 0x20(r3)
    addi r3, r30, 0x4
    bl TCGRead2
    mr r22, r3
    bl update_sound_mode
    lwz r4, 0x0(r31)
    slwi r0, r22, 2
    addi r30, r30, 0x8
    stwx r3, r4, r0
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    bl fn_800907BC
    stw r3, 0x4c(r28)
    addi r30, r30, 0x8
    b lbl_800B02D0
    addi r30, r30, 0x4
    bl call_HSD_PadRumbleRemoveAll
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead2
    lis r4, lbl_80222EB0@ha
    li r5, 0x0
    addi r4, r4, lbl_80222EB0@l
    lwz r0, 0x38(r4)
    cmpwi r0, 0x0
    blt lbl_800ACC5C
    addi r4, r4, 0x40
    li r5, 0x1
    lwz r0, 0x38(r4)
    cmpwi r0, 0x0
    blt lbl_800ACC5C
    lwz r0, 0x78(r4)
    li r5, 0x2
    addi r4, r4, 0x40
    cmpwi r0, 0x0
    blt lbl_800ACC5C
    lwz r0, 0x78(r4)
    li r5, 0x3
    cmpwi r0, 0x0
    blt lbl_800ACC5C
    li r5, 0x4
lbl_800ACC5C:
    cmpwi r5, 0x0
    bne lbl_800ACC68
    li r5, 0x1
lbl_800ACC68:
    lwz r4, 0x0(r31)
    slwi r0, r3, 2
    addi r30, r30, 0x8
    stwx r5, r4, r0
    b lbl_800B02D0
    lis r3, lbl_802261C8@ha
    li r0, 0x2
    addi r4, r3, lbl_802261C8@l
    lwz r6, 0x221c(r22)
    li r8, 0x0
    li r9, 0x1
    li r5, 0x0
    mtctr r0
lbl_800ACC9C:
    lwz r0, 0x10(r6)
    and. r0, r0, r9
    beq lbl_800ACD18
    lwz r3, 0x0(r4)
    lwz r7, 0xc(r3)
    b lbl_800ACD10
lbl_800ACCB4:
    lwz r3, 0x0(r7)
    lwz r0, 0x4(r3)
    cmpwi r0, 0x2
    beq lbl_800ACCF4
    bge lbl_800ACCD8
    cmpwi r0, 0x0
    beq lbl_800ACCE4
    bge lbl_800ACCEC
    b lbl_800ACD04
lbl_800ACCD8:
    cmpwi r0, 0x4
    bge lbl_800ACD04
    b lbl_800ACCFC
lbl_800ACCE4:
    li r0, 0x1
    b lbl_800ACD08
lbl_800ACCEC:
    li r0, 0x2
    b lbl_800ACD08
lbl_800ACCF4:
    li r0, 0x4
    b lbl_800ACD08
lbl_800ACCFC:
    li r0, 0x8
    b lbl_800ACD08
lbl_800ACD04:
    li r0, 0x0
lbl_800ACD08:
    or r8, r8, r0
    lwz r7, 0xc(r7)
lbl_800ACD10:
    cmplwi r7, 0x0
    bne lbl_800ACCB4
lbl_800ACD18:
    lwz r0, 0x10(r6)
    slwi r9, r9, 1
    addi r4, r4, 0x4
    and. r0, r0, r9
    beq lbl_800ACD9C
    lwz r3, 0x0(r4)
    lwz r7, 0xc(r3)
    b lbl_800ACD94
lbl_800ACD38:
    lwz r3, 0x0(r7)
    lwz r0, 0x4(r3)
    cmpwi r0, 0x2
    beq lbl_800ACD78
    bge lbl_800ACD5C
    cmpwi r0, 0x0
    beq lbl_800ACD68
    bge lbl_800ACD70
    b lbl_800ACD88
lbl_800ACD5C:
    cmpwi r0, 0x4
    bge lbl_800ACD88
    b lbl_800ACD80
lbl_800ACD68:
    li r0, 0x1
    b lbl_800ACD8C
lbl_800ACD70:
    li r0, 0x2
    b lbl_800ACD8C
lbl_800ACD78:
    li r0, 0x4
    b lbl_800ACD8C
lbl_800ACD80:
    li r0, 0x8
    b lbl_800ACD8C
lbl_800ACD88:
    li r0, 0x0
lbl_800ACD8C:
    or r8, r8, r0
    lwz r7, 0xc(r7)
lbl_800ACD94:
    cmplwi r7, 0x0
    bne lbl_800ACD38
lbl_800ACD9C:
    slwi r9, r9, 1
    addi r4, r4, 0x4
    addi r5, r5, 0x1
    bdnz lbl_800ACC9C
    stw r8, 0x4c(r28)
    addi r30, r30, 0x4
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r24, r3
    addi r3, r30, 0x8
    bl TCGRead
    mr r23, r3
    addi r3, r30, 0xc
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0x10
    bl TCGRead
    cmpwi r24, 0xc
    bge lbl_800ACE60
    mulli r5, r24, 0x2bc
    lis r4, lbl_802261D8@ha
    cmpwi r23, 0x3
    addi r0, r4, lbl_802261D8@l
    add r4, r0, r5
    addi r5, r4, 0x14c
    bge lbl_800ACE60
    slwi r0, r23, 2
    cmpwi r22, 0x1c
    add r4, r5, r0
    stw r22, 0x98(r4)
    stw r3, 0xa4(r4)
    beq lbl_800ACE40
    cmpwi r22, 0x8
    beq lbl_800ACE40
    cmpwi r22, 0x10
    beq lbl_800ACE40
    cmpwi r22, 0x23
    beq lbl_800ACE40
    cmpwi r22, 0xe
    bne lbl_800ACE54
lbl_800ACE40:
    add r3, r5, r0
    lwz r0, 0xb0(r3)
    oris r0, r0, 0x80
    stw r0, 0xb0(r3)
    b lbl_800ACE60
lbl_800ACE54:
    lwz r0, 0xb0(r4)
    rlwinm r0, r0, 0, 9, 7
    stw r0, 0xb0(r4)
lbl_800ACE60:
    addi r30, r30, 0x14
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r23, r3
    addi r3, r30, 0x8
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0xc
    bl TCGRead
    cmpwi r23, 0x3
    lis r4, lbl_802261D8@ha
    addi r0, r4, lbl_802261D8@l
    bge lbl_800ACEF0
    slwi r5, r23, 2
    cmpwi r22, 0x1c
    add r4, r0, r5
    stw r22, 0xe8(r4)
    stw r3, 0xf4(r4)
    beq lbl_800ACED0
    cmpwi r22, 0x8
    beq lbl_800ACED0
    cmpwi r22, 0x10
    beq lbl_800ACED0
    cmpwi r22, 0x23
    beq lbl_800ACED0
    cmpwi r22, 0xe
    bne lbl_800ACEE4
lbl_800ACED0:
    add r3, r0, r5
    lwz r0, 0x100(r3)
    oris r0, r0, 0x80
    stw r0, 0x100(r3)
    b lbl_800ACEF0
lbl_800ACEE4:
    lwz r0, 0x100(r4)
    rlwinm r0, r0, 0, 9, 7
    stw r0, 0x100(r4)
lbl_800ACEF0:
    addi r30, r30, 0x10
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r23, r3
    addi r3, r30, 0x8
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0xc
    bl TCGRead
    li r0, 0x0
    cmpwi r23, 0xc
    stw r0, 0x54(r28)
    bge lbl_800ACF68
    mulli r5, r23, 0x2bc
    lis r4, lbl_802261D8@ha
    addi r0, r4, lbl_802261D8@l
    add r4, r0, r5
    addi r4, r4, 0x14c
    mtctr r22
    cmpwi r22, 0x0
    ble lbl_800ACF68
lbl_800ACF48:
    lwz r0, 0x98(r4)
    cmpw r0, r3
    bne lbl_800ACF60
    li r0, 0x1
    stw r0, 0x54(r28)
    b lbl_800ACF68
lbl_800ACF60:
    addi r4, r4, 0x4
    bdnz lbl_800ACF48
lbl_800ACF68:
    addi r30, r30, 0x10
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r24, r3
    addi r3, r30, 0x8
    bl TCGRead
    mr r23, r3
    addi r3, r30, 0xc
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0x10
    bl TCGRead
    li r0, 0x0
    cmpwi r24, 0xc
    stw r0, 0x54(r28)
    bge lbl_800AD054
    mulli r5, r24, 0x2bc
    lis r4, lbl_802261D8@ha
    clrlwi r6, r3, 31
    addi r0, r4, lbl_802261D8@l
    add r4, r0, r5
    subi r3, r22, 0x1
    addi r5, r4, 0x14c
    mtctr r23
    cmpwi r23, 0x0
    ble lbl_800AD054
lbl_800ACFD4:
    lwz r4, 0x98(r5)
    subi r4, r4, 0x1
    cmpw r4, r3
    beq lbl_800AD030
    cmpwi r4, 0xe
    bne lbl_800ACFF4
    cmpwi r3, 0xd
    beq lbl_800AD030
lbl_800ACFF4:
    cmpwi r4, 0xd
    bne lbl_800AD008
    subi r0, r22, 0x1
    cmpwi r0, 0xe
    beq lbl_800AD030
lbl_800AD008:
    cmpwi r4, 0x10
    bne lbl_800AD01C
    subi r0, r22, 0x1
    cmpwi r0, 0xf
    beq lbl_800AD030
lbl_800AD01C:
    cmpwi r4, 0xf
    bne lbl_800AD04C
    subi r0, r22, 0x1
    cmpwi r0, 0x10
    bne lbl_800AD04C
lbl_800AD030:
    lwz r0, 0xa4(r5)
    clrlwi r0, r0, 31
    cmpw r0, r6
    bne lbl_800AD04C
    li r0, 0x1
    stw r0, 0x54(r28)
    b lbl_800AD054
lbl_800AD04C:
    addi r5, r5, 0x4
    bdnz lbl_800ACFD4
lbl_800AD054:
    addi r30, r30, 0x14
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0x8
    bl TCGRead
    lis r4, lbl_802261D8@ha
    li r0, 0x0
    addi r4, r4, lbl_802261D8@l
    stw r0, 0x54(r28)
    mtctr r22
    cmpwi r22, 0x0
    ble lbl_800AD0AC
lbl_800AD08C:
    lwz r0, 0xe8(r4)
    cmpw r0, r3
    bne lbl_800AD0A4
    li r0, 0x1
    stw r0, 0x54(r28)
    b lbl_800AD0AC
lbl_800AD0A4:
    addi r4, r4, 0x4
    bdnz lbl_800AD08C
lbl_800AD0AC:
    addi r30, r30, 0xc
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0x8
    bl TCGRead
    lis r4, lbl_802261D8@ha
    li r0, 0x0
    addi r4, r4, lbl_802261D8@l
    stw r0, 0x54(r28)
    mtctr r22
    cmpwi r22, 0x0
    ble lbl_800AD104
lbl_800AD0E4:
    lwz r0, 0xf4(r4)
    cmpw r0, r3
    bne lbl_800AD0FC
    li r0, 0x1
    stw r0, 0x54(r28)
    b lbl_800AD104
lbl_800AD0FC:
    addi r4, r4, 0x4
    bdnz lbl_800AD0E4
lbl_800AD104:
    addi r30, r30, 0xc
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r23, r3
    addi r3, r30, 0x8
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0xc
    bl TCGRead
    cmpwi r23, 0xc
    bge lbl_800AD19C
    mulli r5, r23, 0x2bc
    lis r4, lbl_802261D8@ha
    cmpwi r22, 0x1c
    addi r0, r4, lbl_802261D8@l
    add r4, r0, r5
    addi r4, r4, 0x14c
    li r0, 0x0
    sth r22, 0xa(r4)
    sth r3, 0xc(r4)
    stw r0, 0x18(r4)
    beq lbl_800AD180
    cmpwi r22, 0x8
    beq lbl_800AD180
    cmpwi r22, 0x10
    beq lbl_800AD180
    cmpwi r22, 0x23
    beq lbl_800AD180
    cmpwi r22, 0xe
    bne lbl_800AD190
lbl_800AD180:
    lwz r0, 0x14(r4)
    oris r0, r0, 0x80
    stw r0, 0x14(r4)
    b lbl_800AD19C
lbl_800AD190:
    lwz r0, 0x14(r4)
    rlwinm r0, r0, 0, 9, 7
    stw r0, 0x14(r4)
lbl_800AD19C:
    addi r30, r30, 0x10
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0x8
    bl TCGRead
    lis r4, lbl_802261D8@ha
    cmpwi r22, 0x1c
    addi r4, r4, lbl_802261D8@l
    stw r22, 0x48(r4)
    stw r3, 0x4c(r4)
    beq lbl_800AD1F0
    cmpwi r22, 0x8
    beq lbl_800AD1F0
    cmpwi r22, 0x10
    beq lbl_800AD1F0
    cmpwi r22, 0x23
    beq lbl_800AD1F0
    cmpwi r22, 0xe
    bne lbl_800AD200
lbl_800AD1F0:
    lwz r0, 0x58(r4)
    oris r0, r0, 0x80
    stw r0, 0x58(r4)
    b lbl_800AD20C
lbl_800AD200:
    lwz r0, 0x58(r4)
    rlwinm r0, r0, 0, 9, 7
    stw r0, 0x58(r4)
lbl_800AD20C:
    addi r30, r30, 0xc
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r23, r3
    addi r3, r30, 0x8
    bl TCGRead2
    mr r22, r3
    addi r3, r30, 0xc
    bl TCGRead2
    mulli r7, r23, 0x2bc
    lis r6, lbl_802261D8@ha
    lwz r5, 0x0(r31)
    slwi r4, r22, 2
    addi r0, r6, lbl_802261D8@l
    add r6, r0, r7
    addi r6, r6, 0x14c
    slwi r0, r3, 2
    lha r3, 0xa(r6)
    addi r30, r30, 0x10
    stwx r3, r5, r4
    lha r4, 0xc(r6)
    lwz r3, 0x0(r31)
    stwx r4, r3, r0
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r24, r3
    addi r3, r30, 0x8
    bl TCGRead
    mr r23, r3
    addi r3, r30, 0xc
    bl TCGRead2
    mr r22, r3
    addi r3, r30, 0x10
    bl TCGRead2
    mulli r6, r24, 0x2bc
    lis r4, lbl_802261D8@ha
    slwi r7, r23, 2
    lwz r5, 0x0(r31)
    addi r0, r4, lbl_802261D8@l
    add r4, r0, r6
    addi r0, r4, 0x14c
    addi r30, r30, 0x14
    add r6, r0, r7
    slwi r4, r22, 2
    slwi r0, r3, 2
    lwz r3, 0x98(r6)
    stwx r3, r5, r4
    lwz r4, 0xa4(r6)
    lwz r3, 0x0(r31)
    stwx r4, r3, r0
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead2
    mr r22, r3
    addi r3, r30, 0x8
    bl TCGRead2
    lis r5, 0x7d
    lwz r4, 0x0(r31)
    subi r0, r5, 0x71
    slwi r22, r22, 2
    stwx r0, r4, r22
    mr r27, r3
    li r5, 0x3
    li r23, 0x14
    lwz r0, 0x0(r31)
    li r3, 0x4
    add r4, r0, r22
    stw r5, 0x4(r4)
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800AD344
    lwz r3, 0x0(r31)
    li r23, 0x15
    lwzx r0, r3, r22
    oris r0, r0, 0x4000
    stwx r0, r3, r22
lbl_800AD344:
    li r3, 0x8
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800AD368
    lwz r3, 0x0(r31)
    addi r23, r23, 0x1
    lwzx r0, r3, r22
    oris r0, r0, 0x8000
    stwx r0, r3, r22
lbl_800AD368:
    li r3, 0x20
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AD38C
    lwz r3, 0x0(r31)
    addi r23, r23, 0x1
    lwzx r0, r3, r22
    ori r0, r0, 0x10
    stwx r0, r3, r22
lbl_800AD38C:
    lis r3, 0x20
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AD3B0
    lwz r3, 0x0(r31)
    addi r23, r23, 0x1
    lwzx r0, r3, r22
    oris r0, r0, 0x800
    stwx r0, r3, r22
lbl_800AD3B0:
    lis r3, 0x2
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AD3D4
    lwz r3, 0x0(r31)
    addi r23, r23, 0x1
    lwzx r0, r3, r22
    oris r0, r0, 0x2
    stwx r0, r3, r22
lbl_800AD3D4:
    lis r3, 0x8000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AD3F8
    lwz r3, 0x0(r31)
    addi r23, r23, 0x1
    lwzx r0, r3, r22
    oris r0, r0, 0x2000
    stwx r0, r3, r22
lbl_800AD3F8:
    lis r3, 0x1
    addi r3, r3, -0x8000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AD420
    lwz r3, 0x0(r31)
    addi r23, r23, 0x1
    lwzx r0, r3, r22
    oris r0, r0, 0x400
    stwx r0, r3, r22
lbl_800AD420:
    li r3, 0x4
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AD444
    lwz r3, 0x0(r31)
    addi r23, r23, 0x1
    lwzx r0, r3, r22
    ori r0, r0, 0x40
    stwx r0, r3, r22
lbl_800AD444:
    li r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AD468
    lwz r3, 0x0(r31)
    addi r23, r23, 0x1
    lwzx r0, r3, r22
    ori r0, r0, 0x20
    stwx r0, r3, r22
lbl_800AD468:
    lis r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AD48C
    lwz r3, 0x0(r31)
    addi r23, r23, 0x1
    lwzx r0, r3, r22
    oris r0, r0, 0x1000
    stwx r0, r3, r22
lbl_800AD48C:
    li r3, 0x10
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800AD4B4
    lwz r0, 0x0(r31)
    addi r23, r23, 0x1
    add r3, r0, r22
    lwz r0, 0x4(r3)
    ori r0, r0, 0x4
    stw r0, 0x4(r3)
lbl_800AD4B4:
    lis r3, 0x1000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AD4D8
    lwz r3, 0x0(r31)
    addi r23, r23, 0x1
    lwzx r0, r3, r22
    oris r0, r0, 0x200
    stwx r0, r3, r22
lbl_800AD4D8:
    lis r3, 0x8
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AD4FC
    lwz r3, 0x0(r31)
    addi r23, r23, 0x1
    lwzx r0, r3, r22
    oris r0, r0, 0x1
    stwx r0, r3, r22
lbl_800AD4FC:
    lis r3, 0x2000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AD520
    lwz r3, 0x0(r31)
    addi r23, r23, 0x1
    lwzx r0, r3, r22
    oris r0, r0, 0x80
    stwx r0, r3, r22
lbl_800AD520:
    li r3, 0x80
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800AD548
    lwz r0, 0x0(r31)
    addi r23, r23, 0x1
    add r3, r0, r22
    lwz r0, 0x4(r3)
    ori r0, r0, 0x20
    stw r0, 0x4(r3)
lbl_800AD548:
    lis r3, 0x4000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AD56C
    lwz r3, 0x0(r31)
    addi r23, r23, 0x1
    lwzx r0, r3, r22
    oris r0, r0, 0x100
    stwx r0, r3, r22
lbl_800AD56C:
    li r3, 0x100
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800AD594
    lwz r0, 0x0(r31)
    addi r23, r23, 0x1
    add r3, r0, r22
    lwz r0, 0x4(r3)
    ori r0, r0, 0x40
    stw r0, 0x4(r3)
lbl_800AD594:
    li r3, 0x20
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800AD5BC
    lwz r0, 0x0(r31)
    addi r23, r23, 0x1
    add r3, r0, r22
    lwz r0, 0x4(r3)
    ori r0, r0, 0x8
    stw r0, 0x4(r3)
lbl_800AD5BC:
    li r3, 0x40
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800AD5E4
    lwz r0, 0x0(r31)
    addi r23, r23, 0x1
    add r3, r0, r22
    lwz r0, 0x4(r3)
    ori r0, r0, 0x10
    stw r0, 0x4(r3)
lbl_800AD5E4:
    lwz r3, 0x0(r31)
    slwi r0, r27, 2
    addi r30, r30, 0xc
    stwx r23, r3, r0
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead2
    mr r22, r3
    addi r3, r30, 0x8
    bl TCGRead2
    mr r28, r3
    addi r3, r30, 0xc
    bl TCGRead2
    lis r5, 0x7d
    lwz r4, 0x0(r31)
    subi r0, r5, 0x71
    slwi r22, r22, 2
    stwx r0, r4, r22
    mr r27, r3
    li r5, 0x3
    li r3, 0x4
    lwz r0, 0x0(r31)
    add r4, r0, r22
    stw r5, 0x4(r4)
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800AD660
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    oris r0, r0, 0x4000
    stwx r0, r3, r22
lbl_800AD660:
    li r3, 0x8
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800AD680
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    oris r0, r0, 0x8000
    stwx r0, r3, r22
lbl_800AD680:
    li r3, 0x20
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AD6A0
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    ori r0, r0, 0x10
    stwx r0, r3, r22
lbl_800AD6A0:
    lis r3, 0x20
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AD6C0
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    oris r0, r0, 0x800
    stwx r0, r3, r22
lbl_800AD6C0:
    lis r3, 0x2
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AD6E0
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    oris r0, r0, 0x2
    stwx r0, r3, r22
lbl_800AD6E0:
    lis r3, 0x8000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AD700
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    oris r0, r0, 0x2000
    stwx r0, r3, r22
lbl_800AD700:
    lis r3, 0x1
    addi r3, r3, -0x8000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AD724
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    oris r0, r0, 0x400
    stwx r0, r3, r22
lbl_800AD724:
    li r3, 0x4
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AD744
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    ori r0, r0, 0x40
    stwx r0, r3, r22
lbl_800AD744:
    li r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AD764
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    ori r0, r0, 0x20
    stwx r0, r3, r22
lbl_800AD764:
    lis r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AD784
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    oris r0, r0, 0x1000
    stwx r0, r3, r22
lbl_800AD784:
    li r3, 0x10
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800AD7A8
    lwz r0, 0x0(r31)
    add r3, r0, r22
    lwz r0, 0x4(r3)
    ori r0, r0, 0x4
    stw r0, 0x4(r3)
lbl_800AD7A8:
    lis r3, 0x1000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AD7C8
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    oris r0, r0, 0x200
    stwx r0, r3, r22
lbl_800AD7C8:
    lis r3, 0x8
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AD7E8
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    oris r0, r0, 0x1
    stwx r0, r3, r22
lbl_800AD7E8:
    lis r3, 0x2000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AD808
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    oris r0, r0, 0x80
    stwx r0, r3, r22
lbl_800AD808:
    li r3, 0x80
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800AD82C
    lwz r0, 0x0(r31)
    add r3, r0, r22
    lwz r0, 0x4(r3)
    ori r0, r0, 0x20
    stw r0, 0x4(r3)
lbl_800AD82C:
    lis r3, 0x4000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AD84C
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    oris r0, r0, 0x100
    stwx r0, r3, r22
lbl_800AD84C:
    li r3, 0x100
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800AD870
    lwz r0, 0x0(r31)
    add r3, r0, r22
    lwz r0, 0x4(r3)
    ori r0, r0, 0x40
    stw r0, 0x4(r3)
lbl_800AD870:
    li r3, 0x20
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800AD894
    lwz r0, 0x0(r31)
    add r3, r0, r22
    lwz r0, 0x4(r3)
    ori r0, r0, 0x8
    stw r0, 0x4(r3)
lbl_800AD894:
    li r3, 0x40
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800AD8B8
    lwz r0, 0x0(r31)
    add r3, r0, r22
    lwz r0, 0x4(r3)
    ori r0, r0, 0x10
    stw r0, 0x4(r3)
lbl_800AD8B8:
    li r0, 0xd
    li r6, 0x1
    li r4, 0x0
    li r5, 0x0
    mtctr r0
lbl_800AD8CC:
    cmpwi r4, 0x20
    bne lbl_800AD8DC
    li r6, 0x1
    addi r22, r22, 0x4
lbl_800AD8DC:
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    and. r0, r6, r0
    beq lbl_800AD8FC
    add r0, r28, r5
    addi r5, r5, 0x1
    slwi r0, r0, 2
    stwx r4, r3, r0
lbl_800AD8FC:
    addi r4, r4, 0x1
    slwi r6, r6, 1
    cmpwi r4, 0x20
    bne lbl_800AD914
    li r6, 0x1
    addi r22, r22, 0x4
lbl_800AD914:
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    and. r0, r6, r0
    beq lbl_800AD934
    add r0, r28, r5
    addi r5, r5, 0x1
    slwi r0, r0, 2
    stwx r4, r3, r0
lbl_800AD934:
    addi r4, r4, 0x1
    slwi r6, r6, 1
    cmpwi r4, 0x20
    bne lbl_800AD94C
    li r6, 0x1
    addi r22, r22, 0x4
lbl_800AD94C:
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    and. r0, r6, r0
    beq lbl_800AD96C
    add r0, r28, r5
    addi r5, r5, 0x1
    slwi r0, r0, 2
    stwx r4, r3, r0
lbl_800AD96C:
    slwi r6, r6, 1
    addi r4, r4, 0x1
    bdnz lbl_800AD8CC
    lwz r3, 0x0(r31)
    slwi r0, r27, 2
    cmpwi r5, 0x0
    li r4, 0x0
    stwx r5, r3, r0
    ble lbl_800AD9CC
    cmpwi r5, 0x8
    subi r3, r5, 0x8
    ble lbl_800AD9B8
    addi r0, r3, 0x7
    srwi r0, r0, 3
    mtctr r0
    cmpwi r3, 0x0
    ble lbl_800AD9B8
lbl_800AD9B0:
    addi r4, r4, 0x8
    bdnz lbl_800AD9B0
lbl_800AD9B8:
    subf r0, r4, r5
    mtctr r0
    cmpw r4, r5
    bge lbl_800AD9CC
lbl_800AD9C8:
    bdnz lbl_800AD9C8
lbl_800AD9CC:
    addi r30, r30, 0x10
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r24, r3
    addi r3, r30, 0x8
    bl TCGRead2
    mr r23, r3
    addi r3, r30, 0xc
    bl TCGRead2
    mr r22, r3
    bl get_random
    divw r4, r3, r24
    lwz r5, 0x0(r31)
    slwi r0, r22, 2
    addi r30, r30, 0x10
    mullw r4, r4, r24
    subf r3, r4, r3
    add r3, r23, r3
    slwi r3, r3, 2
    lwzx r3, r5, r3
    stwx r3, r5, r0
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead2
    mr r23, r3
    addi r3, r30, 0x8
    bl TCGRead2
    mr r22, r3
    addi r3, r30, 0xc
    bl TCGRead
    lis r3, lbl_802261D8@ha
    lis r4, lbl_802231E8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x14(r3)
    addi r3, r4, lbl_802231E8@l
    lwz r6, 0x158(r3)
    cmpwi r0, 0x14
    bne lbl_800ADA6C
    clrlwi r6, r6, 15
lbl_800ADA6C:
    lis r3, 0xe001
    li r0, 0x8
    subi r3, r3, 0x4cc5
    li r4, 0x0
    and r6, r6, r3
    li r5, 0x0
    mtctr r0
lbl_800ADA88:
    clrlwi. r0, r6, 31
    beq lbl_800ADAA4
    add r0, r23, r5
    lwz r3, 0x0(r31)
    slwi r0, r0, 2
    addi r5, r5, 0x1
    stwx r4, r3, r0
lbl_800ADAA4:
    srwi r6, r6, 1
    addi r4, r4, 0x1
    clrlwi. r0, r6, 31
    beq lbl_800ADAC8
    add r0, r23, r5
    lwz r3, 0x0(r31)
    slwi r0, r0, 2
    addi r5, r5, 0x1
    stwx r4, r3, r0
lbl_800ADAC8:
    srwi r6, r6, 1
    addi r4, r4, 0x1
    clrlwi. r0, r6, 31
    beq lbl_800ADAEC
    add r0, r23, r5
    lwz r3, 0x0(r31)
    slwi r0, r0, 2
    addi r5, r5, 0x1
    stwx r4, r3, r0
lbl_800ADAEC:
    srwi r6, r6, 1
    addi r4, r4, 0x1
    clrlwi. r0, r6, 31
    beq lbl_800ADB10
    add r0, r23, r5
    lwz r3, 0x0(r31)
    slwi r0, r0, 2
    addi r5, r5, 0x1
    stwx r4, r3, r0
lbl_800ADB10:
    srwi r6, r6, 1
    addi r4, r4, 0x1
    bdnz lbl_800ADA88
    lwz r3, 0x0(r31)
    slwi r0, r22, 2
    addi r30, r30, 0x10
    stwx r5, r3, r0
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0x8
    bl TCGRead
    cmpwi r22, 0xc
    bge lbl_800ADB60
    mulli r5, r22, 0x2bc
    lis r4, lbl_802261D8@ha
    addi r0, r4, lbl_802261D8@l
    add r4, r0, r5
    stw r3, 0x164(r4)
lbl_800ADB60:
    addi r30, r30, 0xc
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    lis r4, lbl_802261D8@ha
    addi r30, r30, 0x8
    addi r4, r4, lbl_802261D8@l
    stw r3, 0x5c(r4)
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead2
    mr r22, r3
    addi r3, r30, 0x8
    bl TCGRead2
    lwz r5, 0x0(r31)
    slwi r4, r3, 2
    li r0, 0x1
    addi r30, r30, 0xc
    lwzx r3, r5, r4
    slw r0, r0, r22
    or r0, r3, r0
    stwx r0, r5, r4
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead2
    mr r22, r3
    addi r3, r30, 0x8
    bl TCGRead2
    lwz r5, 0x0(r31)
    slwi r4, r3, 2
    li r0, 0x1
    addi r30, r30, 0xc
    lwzx r3, r5, r4
    slw r0, r0, r22
    andc r0, r3, r0
    stwx r0, r5, r4
    b lbl_800B02D0
    lwz r23, 0x0(r31)
    addi r3, r30, 0x4
    bl TCGRead
    mr r21, r3
    addi r3, r30, 0x8
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0xc
    bl TCGRead2
    mr r26, r3
    addi r3, r30, 0x10
    bl TCGRead2
    mr r25, r3
    addi r3, r30, 0x14
    bl TCGRead
    mr r24, r3
    addi r3, r30, 0x18
    bl TCGRead
    mr r31, r3
    mr r3, r29
    mr r4, r21
    bl fn_800B0310
    slwi r28, r26, 2
    li r0, 0x0
    stwx r0, r23, r28
    slwi r27, r25, 2
    li r4, 0x1
    stwx r0, r23, r27
    mtctr r24
    cmpwi r24, 0x0
    ble lbl_800ADCA4
lbl_800ADC70:
    lwz r0, 0x0(r3)
    slw r5, r4, r0
    clrrwi. r0, r5, 17
    beq lbl_800ADC90
    lwzx r0, r23, r27
    or r0, r0, r5
    stwx r0, r23, r27
    b lbl_800ADC9C
lbl_800ADC90:
    lwzx r0, r23, r28
    or r0, r0, r5
    stwx r0, r23, r28
lbl_800ADC9C:
    addi r3, r3, 0x4
    bdnz lbl_800ADC70
lbl_800ADCA4:
    mr r3, r29
    mr r4, r22
    bl fn_800B0310
    li r4, 0x1
    mtctr r31
    cmpwi r31, 0x0
    ble lbl_800ADCF4
lbl_800ADCC0:
    lwz r0, 0x0(r3)
    slw r5, r4, r0
    clrrwi. r0, r5, 17
    beq lbl_800ADCE0
    lwzx r0, r23, r28
    or r0, r0, r5
    stwx r0, r23, r28
    b lbl_800ADCEC
lbl_800ADCE0:
    lwzx r0, r23, r27
    or r0, r0, r5
    stwx r0, r23, r27
lbl_800ADCEC:
    addi r3, r3, 0x4
    bdnz lbl_800ADCC0
lbl_800ADCF4:
    addi r30, r30, 0x1c
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead2
    mr r22, r3
    addi r3, r30, 0x8
    bl TCGRead2
    mr r28, r3
    addi r3, r30, 0xc
    bl TCGRead2
    lis r5, 0x4aa0
    lwz r4, 0x0(r31)
    addi r0, r5, 0x2020
    slwi r22, r22, 2
    stwx r0, r4, r22
    mr r27, r3
    li r3, 0x1
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800ADD54
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    ori r0, r0, 0x40
    stwx r0, r3, r22
lbl_800ADD54:
    li r3, 0x2
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800ADD74
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    ori r0, r0, 0x80
    stwx r0, r3, r22
lbl_800ADD74:
    li r3, 0x4
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800ADD94
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    ori r0, r0, 0x100
    stwx r0, r3, r22
lbl_800ADD94:
    li r3, 0x8
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800ADDB4
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    ori r0, r0, 0x200
    stwx r0, r3, r22
lbl_800ADDB4:
    li r3, 0x10
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800ADDD4
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    ori r0, r0, 0x400
    stwx r0, r3, r22
lbl_800ADDD4:
    li r3, 0x20
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800ADDF4
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    ori r0, r0, 0x800
    stwx r0, r3, r22
lbl_800ADDF4:
    li r3, 0x40
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800ADE14
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    ori r0, r0, 0x1000
    stwx r0, r3, r22
lbl_800ADE14:
    li r3, 0x100
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800ADE34
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    ori r0, r0, 0x4000
    stwx r0, r3, r22
lbl_800ADE34:
    li r3, 0x200
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800ADE54
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    ori r0, r0, 0x8000
    stwx r0, r3, r22
lbl_800ADE54:
    li r3, 0x400
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800ADE74
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    oris r0, r0, 0x1
    stwx r0, r3, r22
lbl_800ADE74:
    li r3, 0x800
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800ADE94
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    oris r0, r0, 0x2
    stwx r0, r3, r22
lbl_800ADE94:
    li r3, 0x1000
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800ADEB4
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    oris r0, r0, 0x4
    stwx r0, r3, r22
lbl_800ADEB4:
    li r3, 0x2000
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800ADED4
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    oris r0, r0, 0x8
    stwx r0, r3, r22
lbl_800ADED4:
    li r3, 0x4000
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800ADEF4
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    oris r0, r0, 0x10
    stwx r0, r3, r22
lbl_800ADEF4:
    lis r3, 0x1
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800ADF14
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    oris r0, r0, 0x40
    stwx r0, r3, r22
lbl_800ADF14:
    lis r3, 0x2
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800ADF34
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    ori r0, r0, 0x1
    stwx r0, r3, r22
lbl_800ADF34:
    lis r3, 0x4
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800ADF54
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    ori r0, r0, 0x2
    stwx r0, r3, r22
lbl_800ADF54:
    lis r3, 0x8
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800ADF74
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    ori r0, r0, 0x4
    stwx r0, r3, r22
lbl_800ADF74:
    lis r3, 0x10
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800ADF94
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    ori r0, r0, 0x8
    stwx r0, r3, r22
lbl_800ADF94:
    lis r3, 0x20
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800ADFB4
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    ori r0, r0, 0x10
    stwx r0, r3, r22
lbl_800ADFB4:
    lis r3, 0x100
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800ADFD4
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    oris r0, r0, 0x100
    stwx r0, r3, r22
lbl_800ADFD4:
    lis r3, 0x400
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800ADFF4
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    oris r0, r0, 0x400
    stwx r0, r3, r22
lbl_800ADFF4:
    lis r3, 0x1000
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800AE014
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    oris r0, r0, 0x1000
    stwx r0, r3, r22
lbl_800AE014:
    lis r3, 0x2000
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800AE034
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    oris r0, r0, 0x2000
    stwx r0, r3, r22
lbl_800AE034:
    lwz r3, 0x0(r31)
    li r0, 0x1f
    li r4, 0x0
    li r5, 0x0
    lwzx r6, r3, r22
    mtctr r0
lbl_800AE04C:
    clrlwi. r0, r6, 31
    beq lbl_800AE068
    add r0, r28, r5
    lwz r3, 0x0(r31)
    slwi r0, r0, 2
    addi r5, r5, 0x1
    stwx r4, r3, r0
lbl_800AE068:
    srwi r6, r6, 1
    addi r4, r4, 0x1
    bdnz lbl_800AE04C
    lwz r3, 0x0(r31)
    slwi r0, r27, 2
    cmpwi r5, 0x0
    li r4, 0x0
    stwx r5, r3, r0
    ble lbl_800AE0C8
    cmpwi r5, 0x8
    subi r3, r5, 0x8
    ble lbl_800AE0B4
    addi r0, r3, 0x7
    srwi r0, r0, 3
    mtctr r0
    cmpwi r3, 0x0
    ble lbl_800AE0B4
lbl_800AE0AC:
    addi r4, r4, 0x8
    bdnz lbl_800AE0AC
lbl_800AE0B4:
    subf r0, r4, r5
    mtctr r0
    cmpw r4, r5
    bge lbl_800AE0C8
lbl_800AE0C4:
    bdnz lbl_800AE0C4
lbl_800AE0C8:
    addi r30, r30, 0x10
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r24, r3
    addi r3, r30, 0x8
    bl TCGRead2
    mr r23, r3
    addi r3, r30, 0xc
    bl TCGRead2
    mr r22, r3
    bl get_random
    divw r4, r3, r24
    lwz r5, 0x0(r31)
    slwi r0, r22, 2
    addi r30, r30, 0x10
    mullw r4, r4, r24
    subf r3, r4, r3
    add r3, r23, r3
    slwi r3, r3, 2
    lwzx r3, r5, r3
    stwx r3, r5, r0
    b lbl_800B02D0
    clrlwi r0, r5, 16
    cmpwi r0, 0x1
    beq lbl_800AE1B8
    bge lbl_800AE238
    cmpwi r0, 0x0
    bge lbl_800AE140
    b lbl_800AE238
lbl_800AE140:
    addi r3, r30, 0x4
    bl TCGRead2
    mr r23, r3
    addi r3, r30, 0x8
    bl TCGRead
    mr r21, r3
    addi r3, r30, 0xc
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0x10
    bl TCGRead
    add r5, r21, r22
    li r4, 0x0
    subf r0, r21, r5
    stw r4, 0x54(r28)
    mtctr r0
    cmpw r21, r5
    bge lbl_800AE238
lbl_800AE188:
    add r0, r23, r21
    lwz r4, 0x0(r31)
    slwi r0, r0, 2
    lwzx r0, r4, r0
    cmpw r3, r0
    bne lbl_800AE1AC
    li r0, 0x1
    stw r0, 0x54(r28)
    b lbl_800AE238
lbl_800AE1AC:
    addi r21, r21, 0x1
    bdnz lbl_800AE188
    b lbl_800AE238
lbl_800AE1B8:
    addi r3, r30, 0x4
    bl TCGRead
    mr r21, r3
    addi r3, r30, 0x8
    bl TCGRead
    mr r24, r3
    addi r3, r30, 0xc
    bl TCGRead
    mr r23, r3
    addi r3, r30, 0x10
    bl TCGRead
    mr r22, r3
    mr r3, r29
    mr r4, r21
    bl fn_800B0310
    add r6, r24, r23
    slwi r4, r24, 2
    li r5, 0x0
    subf r0, r24, r6
    stw r5, 0x54(r28)
    add r3, r3, r4
    mtctr r0
    cmpw r24, r6
    bge lbl_800AE238
lbl_800AE218:
    lwz r0, 0x0(r3)
    cmpw r22, r0
    bne lbl_800AE230
    li r0, 0x1
    stw r0, 0x54(r28)
    b lbl_800AE238
lbl_800AE230:
    addi r3, r3, 0x4
    bdnz lbl_800AE218
lbl_800AE238:
    addi r30, r30, 0x14
    b lbl_800B02D0
    lis r4, lbl_802231E8@ha
    addi r3, r30, 0x4
    addi r23, r4, lbl_802231E8@l
    bl TCGRead2
    mr r22, r3
    addi r3, r30, 0x8
    bl TCGRead2
    mr r27, r3
    addi r3, r30, 0xc
    bl TCGRead2
    lis r4, lbl_802231E8@ha
    li r0, 0x4
    addi r4, r4, lbl_802231E8@l
    li r6, 0x0
    lwz r8, 0x108(r4)
    li r7, 0x0
    mtctr r0
lbl_800AE284:
    clrlwi. r5, r8, 31
    beq lbl_800AE360
    add r0, r22, r7
    srwi r8, r8, 1
    lwz r4, 0x0(r31)
    slwi r0, r0, 2
    clrlwi. r5, r8, 31
    addi r7, r7, 0x1
    stwx r6, r4, r0
    addi r6, r6, 0x1
    beq lbl_800AE360
    add r0, r22, r7
    srwi r8, r8, 1
    lwz r4, 0x0(r31)
    slwi r0, r0, 2
    clrlwi. r5, r8, 31
    addi r7, r7, 0x1
    stwx r6, r4, r0
    addi r6, r6, 0x1
    beq lbl_800AE360
    add r0, r22, r7
    srwi r8, r8, 1
    lwz r4, 0x0(r31)
    slwi r0, r0, 2
    clrlwi. r5, r8, 31
    addi r7, r7, 0x1
    stwx r6, r4, r0
    addi r6, r6, 0x1
    beq lbl_800AE360
    add r0, r22, r7
    srwi r8, r8, 1
    lwz r4, 0x0(r31)
    slwi r0, r0, 2
    clrlwi. r5, r8, 31
    addi r7, r7, 0x1
    stwx r6, r4, r0
    addi r6, r6, 0x1
    beq lbl_800AE360
    add r0, r22, r7
    srwi r8, r8, 1
    lwz r4, 0x0(r31)
    slwi r0, r0, 2
    clrlwi. r5, r8, 31
    addi r7, r7, 0x1
    stwx r6, r4, r0
    addi r6, r6, 0x1
    beq lbl_800AE360
    add r0, r22, r7
    lwz r4, 0x0(r31)
    slwi r0, r0, 2
    srwi r8, r8, 1
    stwx r6, r4, r0
    addi r6, r6, 0x1
    addi r7, r7, 0x1
    bdnz lbl_800AE284
lbl_800AE360:
    cmpwi r3, 0x0
    bne lbl_800AE388
    cmpwi r6, 0x18
    bge lbl_800AE430
    add r0, r22, r7
    lwz r3, 0x0(r31)
    slwi r0, r0, 2
    addi r7, r7, 0x1
    stwx r6, r3, r0
    b lbl_800AE430
lbl_800AE388:
    lwz r3, 0x13c(r23)
    li r0, 0x2
    li r5, 0x18
    srwi r4, r3, 24
    mtctr r0
lbl_800AE39C:
    clrlwi. r0, r4, 31
    beq lbl_800AE3B8
    add r0, r22, r7
    lwz r3, 0x0(r31)
    slwi r0, r0, 2
    addi r7, r7, 0x1
    stwx r5, r3, r0
lbl_800AE3B8:
    srwi r4, r4, 1
    addi r5, r5, 0x1
    clrlwi. r0, r4, 31
    beq lbl_800AE3DC
    add r0, r22, r7
    lwz r3, 0x0(r31)
    slwi r0, r0, 2
    addi r7, r7, 0x1
    stwx r5, r3, r0
lbl_800AE3DC:
    srwi r4, r4, 1
    addi r5, r5, 0x1
    clrlwi. r0, r4, 31
    beq lbl_800AE400
    add r0, r22, r7
    lwz r3, 0x0(r31)
    slwi r0, r0, 2
    addi r7, r7, 0x1
    stwx r5, r3, r0
lbl_800AE400:
    srwi r4, r4, 1
    addi r5, r5, 0x1
    clrlwi. r0, r4, 31
    beq lbl_800AE424
    add r0, r22, r7
    lwz r3, 0x0(r31)
    slwi r0, r0, 2
    addi r7, r7, 0x1
    stwx r5, r3, r0
lbl_800AE424:
    srwi r4, r4, 1
    addi r5, r5, 0x1
    bdnz lbl_800AE39C
lbl_800AE430:
    lwz r3, 0x0(r31)
    slwi r0, r27, 2
    addi r30, r30, 0x10
    stwx r7, r3, r0
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead2
    mr r22, r3
    addi r3, r30, 0x8
    bl TCGRead2
    lis r5, 0xf85
    lwz r4, 0x0(r31)
    addi r0, r5, 0x7f9a
    slwi r22, r22, 2
    stwx r0, r4, r22
    slwi r23, r3, 2
    li r0, 0x3
    li r3, 0x4
    lwz r4, 0x0(r31)
    stwx r0, r4, r23
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AE49C
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    ori r0, r0, 0x4
    stwx r0, r3, r22
lbl_800AE49C:
    li r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AE4BC
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    ori r0, r0, 0x40
    stwx r0, r3, r22
lbl_800AE4BC:
    li r3, 0x20
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AE4DC
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    ori r0, r0, 0x20
    stwx r0, r3, r22
lbl_800AE4DC:
    lis r3, 0x20
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AE4FC
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    oris r0, r0, 0x20
    stwx r0, r3, r22
lbl_800AE4FC:
    lis r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AE51C
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    oris r0, r0, 0x40
    stwx r0, r3, r22
lbl_800AE51C:
    lis r3, 0x4000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AE53C
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    oris r0, r0, 0x4000
    stwx r0, r3, r22
lbl_800AE53C:
    lis r3, 0x2000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AE55C
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    oris r0, r0, 0x2000
    stwx r0, r3, r22
lbl_800AE55C:
    lis r3, 0x8
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AE57C
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    oris r0, r0, 0x8
    stwx r0, r3, r22
lbl_800AE57C:
    li r3, 0x4
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800AE59C
    lwz r3, 0x0(r31)
    lwzx r0, r3, r23
    ori r0, r0, 0x4
    stwx r0, r3, r23
lbl_800AE59C:
    li r3, 0x8
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800AE5BC
    lwz r3, 0x0(r31)
    lwzx r0, r3, r23
    ori r0, r0, 0x8
    stwx r0, r3, r23
lbl_800AE5BC:
    lis r3, 0x8000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AE5DC
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    oris r0, r0, 0x8000
    stwx r0, r3, r22
lbl_800AE5DC:
    li r3, 0x80
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800AE5FC
    lwz r3, 0x0(r31)
    lwzx r0, r3, r23
    ori r0, r0, 0x80
    stwx r0, r3, r23
lbl_800AE5FC:
    lis r3, 0x1000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AE61C
    lwz r3, 0x0(r31)
    lwzx r0, r3, r22
    oris r0, r0, 0x1000
    stwx r0, r3, r22
lbl_800AE61C:
    li r3, 0x10
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800AE63C
    lwz r3, 0x0(r31)
    lwzx r0, r3, r23
    ori r0, r0, 0x10
    stwx r0, r3, r23
lbl_800AE63C:
    li r3, 0x20
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800AE65C
    lwz r3, 0x0(r31)
    lwzx r0, r3, r23
    ori r0, r0, 0x20
    stwx r0, r3, r23
lbl_800AE65C:
    li r3, 0x40
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800AE67C
    lwz r3, 0x0(r31)
    lwzx r0, r3, r23
    ori r0, r0, 0x40
    stwx r0, r3, r23
lbl_800AE67C:
    li r3, 0x100
    bl get_chr_unlocked_2
    cmpwi r3, 0x0
    beq lbl_800AE69C
    lwz r3, 0x0(r31)
    lwzx r0, r3, r23
    ori r0, r0, 0x100
    stwx r0, r3, r23
lbl_800AE69C:
    addi r30, r30, 0xc
    b lbl_800B02D0
    bl fn_800D91F0
    addi r30, r30, 0x4
    b lbl_800B02D0
    lwz r4, 0x4(r30)
    mr r3, r29
    bl fn_800B0310
    addi r30, r30, 0x8
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mulli r4, r3, 0x30
    lis r5, lbl_80222BA8@ha
    addi r3, r5, lbl_80222BA8@l
    bl F_LoadMalloc
    stw r3, lbl_80277310(r13)
    addi r30, r30, 0x8
    b lbl_800B02D0
    lwz r4, lbl_80277310(r13)
    addi r30, r30, 0x4
    cmplwi r4, 0x0
    beq lbl_800B02D0
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free
    b lbl_800B02D0
    addi r3, r30, 0x8
    addi r30, r30, 0x4
    bl TCGRead
    addi r3, r30, 0x8
    bl TCGRead2
    addi r3, r30, 0xc
    bl TCGRead
    addi r3, r30, 0x10
    bl TCGRead
    addi r3, r30, 0x14
    bl TCGRead
    addi r3, r30, 0x18
    bl TCGRead
    addi r3, r30, 0x1c
    bl TCGRead
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    bl fn_800DA168
    addi r30, r30, 0x8
    b lbl_800B02D0
    bl fn_800DA13C
    addi r30, r30, 0x4
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r23, r3
    addi r3, r30, 0x8
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0xc
    bl TCGRead
    mulli r6, r22, 0x48
    lwz r4, lbl_80277308(r13)
    lwz r0, 0x8(r31)
    mulli r7, r23, 0xf4
    add r5, r4, r6
    add r4, r0, r7
    stw r5, 0xa0(r4)
    lwz r4, lbl_80277308(r13)
    stwx r3, r4, r6
    lwz r0, 0x0(r30)
    clrlwi r0, r0, 16
    cmpwi r0, 0x1
    beq lbl_800AE7C0
    b lbl_800AE7D8
lbl_800AE7C0:
    lwz r3, lbl_80277308(r13)
    lwz r0, 0x8(r31)
    add r3, r3, r6
    lfs f0, 0x24(r3)
    add r3, r0, r7
    stfs f0, 0x64(r3)
lbl_800AE7D8:
    addi r30, r30, 0x10
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0x8
    bl TCGRead
    mulli r0, r22, 0xf4
    lwz r3, 0x8(r31)
    add r3, r3, r0
    lwz r22, 0xa0(r3)
    lwz r21, 0xec(r3)
    lwz r3, 0x0(r22)
    rlwinm. r0, r3, 0, 15, 15
    beq lbl_800AE838
    mr r3, r21
    li r4, 0x2
    bl fn_80056558
    lwz r0, 0x1c(r3)
    stw r0, 0x14(r22)
    lha r0, 0x20(r3)
    stb r0, 0x9(r22)
    stb r21, 0x8(r22)
    b lbl_800AE8C0
lbl_800AE838:
    rlwinm. r0, r3, 0, 14, 14
    beq lbl_800AE864
    mr r3, r21
    li r4, 0x5
    bl fn_80056558
    lwz r0, 0x1c(r3)
    stw r0, 0x14(r22)
    lha r0, 0x20(r3)
    stb r0, 0x9(r22)
    stb r21, 0x8(r22)
    b lbl_800AE8C0
lbl_800AE864:
    rlwinm. r0, r3, 0, 13, 13
    beq lbl_800AE890
    mr r3, r21
    li r4, 0x4
    bl fn_80056558
    lwz r0, 0x10(r3)
    stw r0, 0x14(r22)
    lha r0, 0x20(r3)
    stb r0, 0x9(r22)
    stb r21, 0x8(r22)
    b lbl_800AE8C0
lbl_800AE890:
    rlwinm. r0, r3, 0, 12, 12
    bne lbl_800AE8C0
    rlwinm. r0, r3, 0, 11, 11
    beq lbl_800AE8C0
    mr r3, r21
    li r4, 0x3
    bl fn_80056558
    lwz r0, 0x14(r3)
    stw r0, 0x14(r22)
    lha r0, 0x20(r3)
    stb r0, 0x9(r22)
    stb r21, 0x8(r22)
lbl_800AE8C0:
    lwz r3, 0x0(r22)
    li r0, 0x0
    addi r30, r30, 0xc
    stw r3, 0x4(r22)
    stw r0, 0x0(r22)
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0x8
    bl TCGRead
    lwz r0, 0x0(r30)
    mulli r4, r22, 0xf4
    lwz r5, 0x8(r31)
    clrlwi r0, r0, 16
    add r4, r5, r4
    cmpwi r0, 0x1
    lwz r5, 0xa0(r4)
    beq lbl_800AE930
    bge lbl_800AE91C
    cmpwi r0, 0x0
    bge lbl_800AE928
    b lbl_800AE94C
lbl_800AE91C:
    cmpwi r0, 0x3
    bge lbl_800AE94C
    b lbl_800AE940
lbl_800AE928:
    stw r3, 0x0(r5)
    b lbl_800AE94C
lbl_800AE930:
    lwz r0, 0x0(r5)
    or r0, r0, r3
    stw r0, 0x0(r5)
    b lbl_800AE94C
lbl_800AE940:
    lwz r4, 0x0(r5)
    andc r0, r4, r3
    stw r0, 0x0(r5)
lbl_800AE94C:
    addi r30, r30, 0xc
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0x8
    bl TCGRead2
    mulli r5, r22, 0xf4
    lwz r6, 0x8(r31)
    slwi r0, r3, 2
    lwz r4, 0x0(r31)
    addi r30, r30, 0xc
    add r3, r6, r5
    lwz r3, 0xa0(r3)
    lfs f0, 0x24(r3)
    fctiwz f0, f0
    stfd f0, 0x630(r1)
    lwz r3, 0x634(r1)
    stwx r3, r4, r0
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead2
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x14(r4)
    cmpwi r0, 0x2
    beq lbl_800AE9C4
    lwz r0, 0x14(r22)
    cmpwi r0, 0x4
    bne lbl_800AEA10
lbl_800AE9C4:
    lwz r4, 0x0(r31)
    slwi r5, r3, 2
    li r0, 0x2
    stwx r0, r4, r5
    lhz r0, 0x14c(r22)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_800AE9F0
    lwz r4, 0x0(r31)
    lwzx r3, r4, r5
    subi r0, r3, 0x1
    stwx r0, r4, r5
lbl_800AE9F0:
    lhz r0, 0x408(r22)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_800AEA28
    lwz r4, 0x0(r31)
    lwzx r3, r4, r5
    subi r0, r3, 0x1
    stwx r0, r4, r5
    b lbl_800AEA28
lbl_800AEA10:
    lhz r3, 0x14c(r22)
    lhz r0, 0x408(r22)
    rlwinm r3, r3, 0, 26, 24
    rlwinm r0, r0, 0, 26, 24
    sth r3, 0x14c(r22)
    sth r0, 0x408(r22)
lbl_800AEA28:
    addi r30, r30, 0x8
    b lbl_800B02D0
    lwz r0, 0x34(r22)
    mr r3, r22
    li r5, 0x0
    mtctr r0
    cmpwi r0, 0x0
    ble lbl_800AEA70
lbl_800AEA48:
    lwz r4, 0x2220(r3)
    cmplwi r4, 0x0
    beq lbl_800AEA68
    lwz r0, 0x28(r4)
    cmpw r0, r5
    ble lbl_800AEA68
    mr r5, r0
    mr r21, r4
lbl_800AEA68:
    addi r3, r3, 0x4
    bdnz lbl_800AEA48
lbl_800AEA70:
    cmpwi r5, 0x0
    bne lbl_800AEA7C
    lwz r21, 0x2220(r22)
lbl_800AEA7C:
    stw r21, 0x4c(r28)
    addi r30, r30, 0x4
    b lbl_800B02D0
    addi r3, r30, 0x4
    li r22, 0x0
    bl TCGRead
    mr r26, r3
    addi r3, r30, 0x8
    bl TCGRead2
    mr r25, r3
    addi r3, r30, 0xc
    bl TCGRead2
    mr r24, r3
    addi r3, r30, 0x10
    bl TCGRead
    mr r23, r3
    addi r3, r30, 0x14
    bl TCGRead
    add r0, r24, r26
    lwz r5, 0x0(r31)
    slwi r0, r0, 2
    li r6, 0x0
    lwzx r7, r5, r0
    li r4, 0x1
    mtctr r3
    cmpwi r3, 0x0
    ble lbl_800AEB20
lbl_800AEAE8:
    cmpw r26, r6
    beq lbl_800AEB18
    addi r0, r6, 0x4
    slw r0, r4, r0
    and. r0, r23, r0
    beq lbl_800AEB18
    add r0, r24, r6
    slwi r0, r0, 2
    lwzx r0, r5, r0
    cmpw r7, r0
    bne lbl_800AEB18
    addi r22, r22, 0x1
lbl_800AEB18:
    addi r6, r6, 0x1
    bdnz lbl_800AEAE8
lbl_800AEB20:
    cmpwi r22, 0x0
    beq lbl_800AEB54
    subi r0, r3, 0x1
    cmpw r22, r0
    bne lbl_800AEB48
    slwi r3, r25, 2
    li r0, 0x1
    stwx r7, r5, r3
    stw r0, 0x54(r28)
    b lbl_800AEB5C
lbl_800AEB48:
    li r0, 0x0
    stw r0, 0x54(r28)
    b lbl_800AEB5C
lbl_800AEB54:
    li r0, 0x0
    stw r0, 0x54(r28)
lbl_800AEB5C:
    addi r30, r30, 0x18
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    rlwinm. r0, r3, 0, 23, 23
    mr r23, r3
    beq lbl_800AEB90
    lhz r0, 0x14c(r22)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_800AEB90
    addi r3, r22, 0x14c
    li r4, 0x0
    bl fn_8005CEAC
lbl_800AEB90:
    rlwinm. r0, r23, 0, 22, 22
    beq lbl_800AEBB0
    lhz r0, 0x408(r22)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_800AEBB0
    addi r3, r22, 0x408
    li r4, 0x0
    bl fn_8005CEAC
lbl_800AEBB0:
    rlwinm. r0, r23, 0, 21, 21
    beq lbl_800AEBD0
    lhz r0, 0x6c4(r22)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_800AEBD0
    addi r3, r22, 0x6c4
    li r4, 0x0
    bl fn_8005CEAC
lbl_800AEBD0:
    rlwinm. r0, r23, 0, 20, 20
    beq lbl_800AEBF0
    lhz r0, 0x980(r22)
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_800AEBF0
    addi r3, r22, 0x980
    li r4, 0x0
    bl fn_8005CEAC
lbl_800AEBF0:
    addi r30, r30, 0x8
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r27, r3
    addi r3, r30, 0x10
    bl TCGRead
    subi r23, r3, 0x1
    addi r3, r30, 0x14
    bl TCGRead
    mr r26, r3
    addi r3, r30, 0x18
    bl TCGRead
    subi r24, r3, 0x1
    addi r3, r30, 0x1c
    bl TCGRead
    mr r29, r3
    addi r3, r30, 0x8
    bl TCGRead2
    mr r25, r3
    addi r3, r30, 0xc
    bl TCGRead2
    lwz r5, 0x0(r31)
    slwi r4, r25, 2
    slwi r0, r3, 2
    rlwinm. r3, r27, 0, 27, 27
    lwzx r6, r5, r4
    lwzx r4, r5, r0
    li r5, 0x1
    subi r3, r6, 0x1
    stw r5, 0x54(r28)
    beq lbl_800AEDA0
    lwz r5, 0x14(r22)
    cmpwi r5, 0x17
    beq lbl_800AEC84
    cmpwi r5, 0x3
    bne lbl_800AEC98
lbl_800AEC84:
    cmpw r3, r23
    bne lbl_800AEC98
    li r0, 0x0
    stw r0, 0x54(r28)
    b lbl_800AEED8
lbl_800AEC98:
    cmpwi r3, 0x2
    bne lbl_800AECB4
    cmpwi r23, 0x2
    bne lbl_800AECB4
    li r0, 0x0
    stw r0, 0x54(r28)
    b lbl_800AEED8
lbl_800AECB4:
    cmpw r3, r23
    beq lbl_800AECFC
    cmpwi r3, 0xe
    bne lbl_800AECCC
    cmpwi r23, 0xd
    beq lbl_800AECFC
lbl_800AECCC:
    cmpwi r3, 0xd
    bne lbl_800AECDC
    cmpwi r23, 0xe
    beq lbl_800AECFC
lbl_800AECDC:
    cmpwi r3, 0x10
    bne lbl_800AECEC
    cmpwi r23, 0xf
    beq lbl_800AECFC
lbl_800AECEC:
    cmpwi r3, 0xf
    bne lbl_800AEDA0
    cmpwi r23, 0x10
    bne lbl_800AEDA0
lbl_800AECFC:
    cmpwi r3, 0x6
    bne lbl_800AED0C
    cmpwi r24, 0x6
    beq lbl_800AED50
lbl_800AED0C:
    cmpwi r3, 0x8
    bne lbl_800AED1C
    cmpwi r24, 0x8
    beq lbl_800AED50
lbl_800AED1C:
    cmpwi r3, 0x0
    bne lbl_800AED2C
    cmpwi r24, 0x0
    beq lbl_800AED50
lbl_800AED2C:
    cmpw r4, r26
    bne lbl_800AEDA0
    addi r5, r4, 0x1
    lwz r6, 0x0(r31)
    clrlwi r7, r5, 31
    li r5, 0x1
    stwx r7, r6, r0
    stw r5, 0x54(r28)
    b lbl_800AEDA0
lbl_800AED50:
    clrlwi r6, r4, 31
    clrlwi r5, r26, 31
    cmpw r6, r5
    bne lbl_800AEDA0
    cmpwi r4, 0x0
    beq lbl_800AED70
    cmpwi r4, 0x1
    bne lbl_800AED84
lbl_800AED70:
    addi r6, r4, 0x1
    lwz r5, 0x0(r31)
    clrlwi r6, r6, 31
    stwx r6, r5, r0
    b lbl_800AED98
lbl_800AED84:
    addi r6, r4, 0x1
    lwz r5, 0x0(r31)
    clrlwi r6, r6, 31
    addi r6, r6, 0x2
    stwx r6, r5, r0
lbl_800AED98:
    li r5, 0x1
    stw r5, 0x54(r28)
lbl_800AEDA0:
    rlwinm. r5, r27, 0, 26, 26
    beq lbl_800AEED8
    lwz r5, 0x14(r22)
    cmpwi r5, 0x17
    beq lbl_800AEDBC
    cmpwi r5, 0x3
    bne lbl_800AEDD0
lbl_800AEDBC:
    cmpw r3, r24
    bne lbl_800AEDD0
    li r0, 0x0
    stw r0, 0x54(r28)
    b lbl_800AEED8
lbl_800AEDD0:
    cmpwi r3, 0x2
    bne lbl_800AEDEC
    cmpwi r24, 0x2
    bne lbl_800AEDEC
    li r0, 0x0
    stw r0, 0x54(r28)
    b lbl_800AEED8
lbl_800AEDEC:
    cmpw r3, r24
    beq lbl_800AEE34
    cmpwi r3, 0xe
    bne lbl_800AEE04
    cmpwi r24, 0xd
    beq lbl_800AEE34
lbl_800AEE04:
    cmpwi r3, 0xd
    bne lbl_800AEE14
    cmpwi r24, 0xe
    beq lbl_800AEE34
lbl_800AEE14:
    cmpwi r3, 0x10
    bne lbl_800AEE24
    cmpwi r24, 0xf
    beq lbl_800AEE34
lbl_800AEE24:
    cmpwi r3, 0xf
    bne lbl_800AEED8
    cmpwi r24, 0x10
    bne lbl_800AEED8
lbl_800AEE34:
    cmpwi r3, 0x6
    bne lbl_800AEE44
    cmpwi r24, 0x6
    beq lbl_800AEE88
lbl_800AEE44:
    cmpwi r3, 0x8
    bne lbl_800AEE54
    cmpwi r24, 0x8
    beq lbl_800AEE88
lbl_800AEE54:
    cmpwi r3, 0x0
    bne lbl_800AEE64
    cmpwi r24, 0x0
    beq lbl_800AEE88
lbl_800AEE64:
    cmpw r4, r29
    bne lbl_800AEED8
    addi r3, r4, 0x1
    lwz r4, 0x0(r31)
    clrlwi r5, r3, 31
    li r3, 0x1
    stwx r5, r4, r0
    stw r3, 0x54(r28)
    b lbl_800AEED8
lbl_800AEE88:
    clrlwi r5, r4, 31
    clrlwi r3, r29, 31
    cmpw r5, r3
    bne lbl_800AEED8
    cmpwi r4, 0x0
    beq lbl_800AEEA8
    cmpwi r4, 0x1
    bne lbl_800AEEBC
lbl_800AEEA8:
    addi r4, r4, 0x1
    lwz r3, 0x0(r31)
    clrlwi r4, r4, 31
    stwx r4, r3, r0
    b lbl_800AEED0
lbl_800AEEBC:
    addi r4, r4, 0x1
    lwz r3, 0x0(r31)
    clrlwi r4, r4, 31
    addi r4, r4, 0x2
    stwx r4, r3, r0
lbl_800AEED0:
    li r0, 0x1
    stw r0, 0x54(r28)
lbl_800AEED8:
    addi r30, r30, 0x20
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r29, r3
    addi r3, r30, 0x10
    bl TCGRead2
    mr r24, r3
    addi r3, r30, 0x14
    bl TCGRead2
    mr r23, r3
    addi r3, r30, 0x18
    bl TCGRead2
    mr r22, r3
    addi r3, r30, 0x1c
    bl TCGRead2
    lwz r8, 0x0(r31)
    slwi r0, r3, 2
    slwi r5, r24, 2
    slwi r3, r23, 2
    slwi r4, r22, 2
    lwzx r7, r8, r5
    lwzx r6, r8, r3
    addi r3, r30, 0x20
    lwzx r5, r8, r4
    subi r7, r7, 0x1
    lwzx r4, r8, r0
    subi r6, r6, 0x1
    subi r5, r5, 0x1
    stw r7, 0x60(r1)
    subi r0, r4, 0x1
    stw r6, 0x64(r1)
    stw r5, 0x68(r1)
    stw r0, 0x6c(r1)
    bl TCGRead
    stw r3, 0x50(r1)
    addi r3, r30, 0x24
    bl TCGRead
    stw r3, 0x54(r1)
    addi r3, r30, 0x28
    bl TCGRead
    stw r3, 0x58(r1)
    addi r3, r30, 0x2c
    bl TCGRead
    stw r3, 0x5c(r1)
    addi r3, r30, 0x8
    bl TCGRead2
    mr r22, r3
    addi r3, r30, 0xc
    bl TCGRead2
    lwz r4, 0x0(r31)
    slwi r0, r22, 2
    slwi r5, r3, 2
    li r6, 0x10
    lwzx r3, r4, r0
    and. r0, r29, r6
    lwzx r9, r4, r5
    li r0, 0x0
    subi r8, r3, 0x1
    addi r4, r1, 0x60
    stw r0, 0x54(r28)
    beq lbl_800AF008
    lwz r0, 0x60(r1)
    cmpw r8, r0
    beq lbl_800AEFFC
    cmpwi r8, 0x2
    bne lbl_800AEFEC
    cmpwi r0, 0x2
    beq lbl_800AEFFC
lbl_800AEFEC:
    cmpwi r8, 0x2
    bne lbl_800AF008
    cmpwi r0, 0x2
    bne lbl_800AF008
lbl_800AEFFC:
    li r0, 0x1
    stw r0, 0x54(r28)
    b lbl_800AF0D0
lbl_800AF008:
    slwi r6, r6, 1
    and. r0, r29, r6
    beq lbl_800AF04C
    lwz r0, 0x64(r1)
    cmpw r8, r0
    beq lbl_800AF040
    cmpwi r8, 0x2
    bne lbl_800AF030
    cmpwi r0, 0x2
    beq lbl_800AF040
lbl_800AF030:
    cmpwi r8, 0x2
    bne lbl_800AF04C
    cmpwi r0, 0x2
    bne lbl_800AF04C
lbl_800AF040:
    li r0, 0x1
    stw r0, 0x54(r28)
    b lbl_800AF0D0
lbl_800AF04C:
    slwi r6, r6, 1
    and. r0, r29, r6
    beq lbl_800AF090
    lwz r0, 0x8(r4)
    cmpw r8, r0
    beq lbl_800AF084
    cmpwi r8, 0x2
    bne lbl_800AF074
    cmpwi r0, 0x2
    beq lbl_800AF084
lbl_800AF074:
    cmpwi r8, 0x2
    bne lbl_800AF090
    cmpwi r0, 0x2
    bne lbl_800AF090
lbl_800AF084:
    li r0, 0x1
    stw r0, 0x54(r28)
    b lbl_800AF0D0
lbl_800AF090:
    slwi r6, r6, 1
    and. r0, r29, r6
    beq lbl_800AF0D0
    lwz r0, 0xc(r4)
    cmpw r8, r0
    beq lbl_800AF0C8
    cmpwi r8, 0x2
    bne lbl_800AF0B8
    cmpwi r0, 0x2
    beq lbl_800AF0C8
lbl_800AF0B8:
    cmpwi r8, 0x2
    bne lbl_800AF0D0
    cmpwi r0, 0x2
    bne lbl_800AF0D0
lbl_800AF0C8:
    li r0, 0x1
    stw r0, 0x54(r28)
lbl_800AF0D0:
    lwz r0, 0x54(r28)
    cmpwi r0, 0x0
    bne lbl_800AF208
    li r0, 0x2
    addi r3, r1, 0x50
    li r7, 0x10
    li r6, 0x0
    mtctr r0
lbl_800AF0F0:
    and. r0, r29, r7
    beq lbl_800AF170
    cmpwi r8, 0xe
    bne lbl_800AF10C
    lwz r0, 0x0(r4)
    cmpwi r0, 0xd
    beq lbl_800AF148
lbl_800AF10C:
    cmpwi r8, 0xd
    bne lbl_800AF120
    lwz r0, 0x0(r4)
    cmpwi r0, 0xe
    beq lbl_800AF148
lbl_800AF120:
    cmpwi r8, 0x10
    bne lbl_800AF134
    lwz r0, 0x0(r4)
    cmpwi r0, 0xf
    beq lbl_800AF148
lbl_800AF134:
    cmpwi r8, 0xf
    bne lbl_800AF170
    lwz r0, 0x0(r4)
    cmpwi r0, 0x10
    bne lbl_800AF170
lbl_800AF148:
    lwz r0, 0x0(r3)
    cmpw r9, r0
    bne lbl_800AF170
    addi r0, r9, 0x1
    lwz r3, 0x0(r31)
    clrlwi r4, r0, 31
    li r0, 0x0
    stwx r4, r3, r5
    stw r0, 0x54(r28)
    b lbl_800AF208
lbl_800AF170:
    slwi r7, r7, 1
    and. r0, r29, r7
    beq lbl_800AF1F4
    cmpwi r8, 0xe
    bne lbl_800AF190
    lwz r0, 0x4(r4)
    cmpwi r0, 0xd
    beq lbl_800AF1CC
lbl_800AF190:
    cmpwi r8, 0xd
    bne lbl_800AF1A4
    lwz r0, 0x4(r4)
    cmpwi r0, 0xe
    beq lbl_800AF1CC
lbl_800AF1A4:
    cmpwi r8, 0x10
    bne lbl_800AF1B8
    lwz r0, 0x4(r4)
    cmpwi r0, 0xf
    beq lbl_800AF1CC
lbl_800AF1B8:
    cmpwi r8, 0xf
    bne lbl_800AF1F4
    lwz r0, 0x4(r4)
    cmpwi r0, 0x10
    bne lbl_800AF1F4
lbl_800AF1CC:
    lwz r0, 0x4(r3)
    cmpw r9, r0
    bne lbl_800AF1F4
    addi r0, r9, 0x1
    lwz r3, 0x0(r31)
    clrlwi r4, r0, 31
    li r0, 0x0
    stwx r4, r3, r5
    stw r0, 0x54(r28)
    b lbl_800AF208
lbl_800AF1F4:
    slwi r7, r7, 1
    addi r4, r4, 0x8
    addi r3, r3, 0x8
    addi r6, r6, 0x1
    bdnz lbl_800AF0F0
lbl_800AF208:
    addi r30, r30, 0x30
    b lbl_800B02D0
    lwz r0, 0x8(r22)
    lis r3, lbl_80201DC0@ha
    addi r8, r3, lbl_80201DC0@l
    rlwinm. r0, r0, 0, 1, 1
    lwz r7, 0x0(r8)
    lwz r6, 0x4(r8)
    lwz r5, 0x8(r8)
    lwz r4, 0xc(r8)
    lwz r3, 0x10(r8)
    lwz r0, 0x14(r8)
    stw r7, 0x70(r1)
    stw r6, 0x74(r1)
    stw r5, 0x78(r1)
    stw r4, 0x7c(r1)
    stw r3, 0x80(r1)
    stw r0, 0x84(r1)
    bne lbl_800AF25C
    addi r30, r30, 0x8
    b lbl_800B02D0
lbl_800AF25C:
    addi r3, r30, 0x4
    bl TCGRead
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_800AF280
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    addi r11, r4, 0x1e4
    addi r21, r4, 0x1f0
    b lbl_800AF290
lbl_800AF280:
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    addi r11, r4, 0xe8
    addi r21, r4, 0xf4
lbl_800AF290:
    rlwinm. r0, r3, 0, 22, 22
    beq lbl_800AF2AC
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    addi r12, r3, 0x4a0
    addi r22, r3, 0x4ac
    b lbl_800AF2BC
lbl_800AF2AC:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    addi r12, r3, 0xe8
    addi r22, r3, 0xf4
lbl_800AF2BC:
    li r10, 0x0
    addi r8, r1, 0x70
lbl_800AF2C4:
    li r4, 0x0
    li r0, 0x3
    mr r5, r4
    mr r6, r11
    mr r7, r12
    mtctr r0
lbl_800AF2DC:
    lwz r3, 0x0(r6)
    lwz r9, 0x0(r8)
    subi r3, r3, 0x1
    cmpw r3, r9
    bne lbl_800AF2F8
    addi r4, r4, 0x1
    b lbl_800AF308
lbl_800AF2F8:
    lwz r0, 0x4(r8)
    cmpw r3, r0
    bne lbl_800AF308
    addi r4, r4, 0x1
lbl_800AF308:
    lwz r3, 0x0(r7)
    subi r3, r3, 0x1
    cmpw r3, r9
    bne lbl_800AF320
    addi r5, r5, 0x1
    b lbl_800AF330
lbl_800AF320:
    lwz r0, 0x4(r8)
    cmpw r3, r0
    bne lbl_800AF330
    addi r5, r5, 0x1
lbl_800AF330:
    addi r6, r6, 0x4
    addi r7, r7, 0x4
    bdnz lbl_800AF2DC
    cmpwi r4, 0x1
    blt lbl_800AF34C
    cmpwi r5, 0x2
    bge lbl_800AF35C
lbl_800AF34C:
    cmpwi r4, 0x2
    blt lbl_800AF380
    cmpwi r5, 0x1
    blt lbl_800AF380
lbl_800AF35C:
    li r3, 0x0
    li r0, 0x1
    stw r3, 0x0(r21)
    stw r3, 0x4(r21)
    stw r3, 0x8(r21)
    stw r0, 0x0(r22)
    stw r0, 0x4(r22)
    stw r0, 0x8(r22)
    b lbl_800AF390
lbl_800AF380:
    addi r10, r10, 0x1
    addi r8, r8, 0x8
    cmpwi r10, 0x3
    blt lbl_800AF2C4
lbl_800AF390:
    addi r30, r30, 0x8
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead2
    mr r22, r3
    addi r3, r30, 0x8
    bl TCGRead
    lis r4, lbl_80222EB0@ha
    slwi r0, r3, 6
    addi r3, r4, lbl_80222EB0@l
    add r3, r3, r0
    lwz r0, 0x28(r3)
    andi. r0, r0, 0x1300
    beq lbl_800AF3D0
    addi r30, r30, 0xc
    b lbl_800B02D0
lbl_800AF3D0:
    lwz r4, 0x0(r31)
    slwi r5, r22, 2
    lwzx r3, r4, r5
    subi r0, r3, 0x1
    stwx r0, r4, r5
    lwz r3, 0x0(r31)
    lwzx r0, r3, r5
    cmpwi r0, 0x0
    ble lbl_800AF3FC
    li r30, 0x0
    b lbl_800B02D0
lbl_800AF3FC:
    addi r30, r30, 0xc
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead2
    mr r22, r3
    addi r3, r30, 0x8
    bl TCGRead
    lis r4, lbl_80222EB0@ha
    addi r4, r4, lbl_80222EB0@l
    lwz r0, 0x28(r4)
    and. r0, r0, r3
    bne lbl_800AF438
    lwz r0, 0x68(r4)
    and. r0, r0, r3
    beq lbl_800AF440
lbl_800AF438:
    addi r30, r30, 0xc
    b lbl_800B02D0
lbl_800AF440:
    lwz r4, 0x0(r31)
    slwi r5, r22, 2
    lwzx r3, r4, r5
    subi r0, r3, 0x1
    stwx r0, r4, r5
    lwz r3, 0x0(r31)
    lwzx r0, r3, r5
    cmpwi r0, 0x0
    ble lbl_800AF46C
    li r30, 0x0
    b lbl_800B02D0
lbl_800AF46C:
    addi r30, r30, 0xc
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0x8
    bl TCGRead
    lis r4, lbl_80222EB0@ha
    slwi r0, r22, 6
    addi r4, r4, lbl_80222EB0@l
    add r4, r4, r0
    lwz r0, 0x24(r4)
    and. r0, r3, r0
    beq lbl_800AF4B0
    li r0, 0x1
    stw r0, 0x54(r28)
    b lbl_800AF4B8
lbl_800AF4B0:
    li r0, 0x0
    stw r0, 0x54(r28)
lbl_800AF4B8:
    addi r30, r30, 0xc
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead2
    mr r22, r3
    addi r3, r30, 0x8
    bl TCGRead
    lis r4, lbl_80222EB0@ha
    addi r4, r4, lbl_80222EB0@l
    lwz r0, 0x28(r4)
    and. r0, r0, r3
    beq lbl_800AF4F0
    addi r30, r30, 0xc
    b lbl_800B02D0
lbl_800AF4F0:
    lwz r4, 0x0(r31)
    slwi r5, r22, 2
    lwzx r3, r4, r5
    subi r0, r3, 0x1
    stwx r0, r4, r5
    lwz r3, 0x0(r31)
    lwzx r0, r3, r5
    cmpwi r0, 0x0
    ble lbl_800AF51C
    li r30, 0x0
    b lbl_800B02D0
lbl_800AF51C:
    addi r30, r30, 0xc
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead2
    mr r22, r3
    addi r3, r30, 0x8
    bl TCGRead
    lis r4, lbl_80222E70@ha
    addi r4, r4, lbl_80222E70@l
    lwz r0, 0x28(r4)
    and. r0, r0, r3
    beq lbl_800AF554
    addi r30, r30, 0xc
    b lbl_800B02D0
lbl_800AF554:
    lwz r4, 0x0(r31)
    slwi r5, r22, 2
    lwzx r3, r4, r5
    subi r0, r3, 0x1
    stwx r0, r4, r5
    lwz r3, 0x0(r31)
    lwzx r0, r3, r5
    cmpwi r0, 0x0
    blt lbl_800AF580
    li r30, 0x0
    b lbl_800B02D0
lbl_800AF580:
    addi r30, r30, 0xc
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead2
    mr r22, r3
    addi r3, r30, 0x8
    bl TCGRead
    lis r4, lbl_80222EB0@ha
    addi r4, r4, lbl_80222EB0@l
    lwz r0, 0x28(r4)
    and. r0, r0, r3
    bne lbl_800AF5BC
    lwz r0, 0x68(r4)
    and. r0, r0, r3
    beq lbl_800AF5C4
lbl_800AF5BC:
    addi r30, r30, 0xc
    b lbl_800B02D0
lbl_800AF5C4:
    lwz r4, 0x0(r31)
    slwi r5, r22, 2
    lwzx r3, r4, r5
    subi r0, r3, 0x1
    stwx r0, r4, r5
    lwz r3, 0x0(r31)
    lwzx r0, r3, r5
    cmpwi r0, 0x0
    ble lbl_800AF5F0
    li r30, 0x0
    b lbl_800B02D0
lbl_800AF5F0:
    addi r30, r30, 0xc
    b lbl_800B02D0
    mr r3, r28
    addi r4, r30, 0x8
    bl fn_800B02F8
    addi r3, r30, 0x4
    bl TCGRead
    mr r4, r3
    mr r3, r29
    bl fn_800B0310
    mr r30, r3
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r23, r3
    addi r3, r30, 0x8
    bl TCGRead2
    mulli r5, r23, 0x2bc
    slwi r0, r3, 2
    lwz r4, 0x0(r31)
    addi r30, r30, 0xc
    add r3, r22, r5
    lwz r3, 0x3fc(r3)
    stwx r3, r4, r0
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r23, r3
    addi r3, r30, 0x8
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0xc
    bl TCGRead
    cmpwi r3, 0x0
    bne lbl_800AF6B0
    mulli r0, r23, 0xf4
    lwz r3, 0x8(r31)
    add r4, r3, r0
    lwz r5, 0x10(r4)
    rlwinm. r0, r5, 0, 10, 10
    bne lbl_800AF69C
    stw r22, 0x10(r4)
    b lbl_800AF6C0
lbl_800AF69C:
    oris r3, r22, 0x20
    rlwinm r0, r5, 0, 16, 10
    or r0, r3, r0
    stw r0, 0x10(r4)
    b lbl_800AF6C0
lbl_800AF6B0:
    mulli r0, r23, 0xf4
    lwz r3, 0x8(r31)
    add r3, r3, r0
    stw r22, 0x10(r3)
lbl_800AF6C0:
    addi r30, r30, 0x10
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r24, r3
    addi r3, r30, 0x8
    bl TCGRead
    mr r23, r3
    addi r3, r30, 0xc
    bl TCGRead2
    mulli r4, r24, 0x2bc
    addi r5, r4, 0x14c
    add r5, r22, r5
    lha r0, 0x6(r5)
    lwz r4, 0x94(r5)
    cmpwi r0, 0x2
    add r0, r23, r4
    bne lbl_800AF740
    cmpwi r0, 0x3
    blt lbl_800AF724
    lwz r4, 0x0(r31)
    slwi r0, r3, 2
    li r3, -0x1
    stwx r3, r4, r0
    b lbl_800AF774
lbl_800AF724:
    slwi r0, r0, 2
    lwz r4, 0x0(r31)
    add r5, r5, r0
    slwi r0, r3, 2
    lwz r3, 0x98(r5)
    stwx r3, r4, r0
    b lbl_800AF774
lbl_800AF740:
    cmpwi r0, 0x3
    blt lbl_800AF75C
    lwz r4, 0x0(r31)
    slwi r0, r3, 2
    li r3, -0x1
    stwx r3, r4, r0
    b lbl_800AF774
lbl_800AF75C:
    slwi r0, r0, 2
    lwz r4, 0x0(r31)
    add r5, r22, r0
    slwi r0, r3, 2
    lwz r3, 0xe8(r5)
    stwx r3, r4, r0
lbl_800AF774:
    addi r30, r30, 0x10
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead2
    mr r22, r3
    addi r3, r30, 0x8
    bl TCGRead
    lis r4, lbl_80222EB0@ha
    addi r4, r4, lbl_80222EB0@l
    lwz r0, 0x28(r4)
    and. r0, r0, r3
    bne lbl_800AF7C8
    lwz r0, 0x68(r4)
    and. r0, r0, r3
    bne lbl_800AF7C8
    lwz r0, 0xa8(r4)
    and. r0, r0, r3
    bne lbl_800AF7C8
    lwz r0, 0xe8(r4)
    and. r0, r0, r3
    beq lbl_800AF7D0
lbl_800AF7C8:
    addi r30, r30, 0xc
    b lbl_800B02D0
lbl_800AF7D0:
    lwz r4, 0x0(r31)
    slwi r5, r22, 2
    lwzx r3, r4, r5
    subi r0, r3, 0x1
    stwx r0, r4, r5
    lwz r3, 0x0(r31)
    lwzx r0, r3, r5
    cmpwi r0, 0x0
    ble lbl_800AF7FC
    li r30, 0x0
    b lbl_800B02D0
lbl_800AF7FC:
    addi r30, r30, 0xc
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead2
    lis r4, 0x28
    mr r23, r3
    addi r21, r4, 0x249f
    li r3, 0x4
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AF82C
    ori r21, r21, 0x40
lbl_800AF82C:
    li r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AF840
    ori r21, r21, 0x20
lbl_800AF840:
    lis r3, 0x1
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AF854
    ori r21, r21, 0x4000
lbl_800AF854:
    li r3, 0x200
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AF868
    ori r21, r21, 0x1010
lbl_800AF868:
    li r3, 0x1000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AF87C
    ori r21, r21, 0x8000
lbl_800AF87C:
    li r3, 0x2000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AF890
    ori r21, r21, 0x800
lbl_800AF890:
    lis r3, 0x8
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AF8A4
    oris r21, r21, 0x1
lbl_800AF8A4:
    lis r3, 0x20
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AF8B8
    oris r21, r21, 0x200
lbl_800AF8B8:
    lis r3, 0x200
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AF8CC
    oris r21, r21, 0x2
lbl_800AF8CC:
    lis r3, 0x400
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AF8E0
    oris r21, r21, 0x10
lbl_800AF8E0:
    lis r3, 0x800
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AF8F4
    oris r21, r21, 0x4
lbl_800AF8F4:
    li r3, 0x4000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AF908
    ori r21, r21, 0x100
lbl_800AF908:
    lis r3, 0x4
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AF91C
    ori r21, r21, 0x200
lbl_800AF91C:
    lis r3, 0x2000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AF930
    oris r21, r21, 0x40
lbl_800AF930:
    lis r3, 0x1000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AF944
    oris r21, r21, 0x100
lbl_800AF944:
    lis r3, 0x4000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AF95C
    oris r21, r21, 0x80
    ori r21, r21, 0x8
lbl_800AF95C:
    lis r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800AF970
    oris r21, r21, 0x400
lbl_800AF970:
    li r0, 0x29
    addi r3, r1, 0x120
    li r5, 0x1
    li r4, 0x0
    li r22, 0x0
    mtctr r0
lbl_800AF988:
    cmpwi r4, 0x20
    bge lbl_800AF9A4
    and. r0, r21, r5
    beq lbl_800AF9A4
    stw r4, 0x0(r3)
    addi r3, r3, 0x4
    addi r22, r22, 0x1
lbl_800AF9A4:
    slwi r5, r5, 1
    addi r4, r4, 0x1
    bdnz lbl_800AF988
    bl get_random
    divw r6, r3, r22
    addi r5, r1, 0x120
    lwz r4, 0x0(r31)
    cmpwi r22, 0x0
    slwi r0, r23, 2
    li r7, 0x0
    mullw r6, r6, r22
    subf r3, r6, r3
    slwi r3, r3, 2
    lwzx r3, r5, r3
    stwx r3, r4, r0
    ble lbl_800AFA20
    cmpwi r22, 0x8
    subi r3, r22, 0x8
    ble lbl_800AFA0C
    addi r0, r3, 0x7
    srwi r0, r0, 3
    mtctr r0
    cmpwi r3, 0x0
    ble lbl_800AFA0C
lbl_800AFA04:
    addi r7, r7, 0x8
    bdnz lbl_800AFA04
lbl_800AFA0C:
    subf r0, r7, r22
    mtctr r0
    cmpw r7, r22
    bge lbl_800AFA20
lbl_800AFA1C:
    bdnz lbl_800AFA1C
lbl_800AFA20:
    addi r30, r30, 0x8
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r28, r3
    addi r3, r30, 0x8
    bl TCGRead
    mr r4, r3
    mr r3, r29
    bl fn_800B0310
    mulli r6, r28, 0x60
    lwz r4, 0x14(r29)
    li r0, 0x0
    addi r30, r30, 0xc
    add r4, r4, r6
    stw r3, 0x58(r4)
    lwz r3, 0x14(r29)
    stwx r0, r3, r6
    lwz r4, 0x14(r29)
    lwz r3, 0x4(r4)
    srawi. r0, r3, 16
    bge lbl_800AFAB8
    cmpwi r0, -0x4
    bge lbl_800AFA84
    b lbl_800AFAB8
lbl_800AFA84:
    clrlwi r0, r3, 16
    cmpw r0, r28
    beq lbl_800B02D0
    lwz r0, 0x8(r29)
    add r3, r4, r6
    lwz r4, 0x10(r29)
    subf r0, r28, r0
    lwz r5, 0x1c(r29)
    mullw r0, r4, r0
    slwi r0, r0, 2
    add r0, r5, r0
    stw r0, 0x5c(r3)
    b lbl_800B02D0
lbl_800AFAB8:
    lwz r0, 0x8(r29)
    add r3, r4, r6
    lwz r4, 0x10(r29)
    subf r0, r28, r0
    lwz r5, 0x1c(r29)
    mullw r0, r4, r0
    slwi r0, r0, 2
    add r0, r5, r0
    stw r0, 0x5c(r3)
    lwz r3, 0x14(r29)
    lwz r0, 0x4(r3)
    clrlwi r0, r0, 16
    cmpw r0, r28
    bne lbl_800B02D0
    add r3, r3, r6
    lwz r30, 0x58(r3)
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mulli r0, r3, 0x60
    lwz r3, 0x14(r29)
    li r4, 0x0
    addi r30, r30, 0x8
    add r3, r3, r0
    stw r4, 0x58(r3)
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r21, r3
    addi r3, r30, 0x8
    bl TCGRead
    mr r23, r3
    addi r3, r30, 0xc
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0x10
    bl TCGRead
    lis r5, 0x4330
    xoris r6, r23, 0x8000
    stw r6, 0x634(r1)
    xoris r0, r3, 0x8000
    xoris r4, r22, 0x8000
    lfd f3, lbl_80279750(r2)
    stw r5, 0x630(r1)
    addi r3, r1, 0x44
    lfd f4, lbl_80279740(r2)
    lfd f0, 0x630(r1)
    stw r4, 0x62c(r1)
    fsubs f1, f0, f3
    stw r5, 0x628(r1)
    lfd f0, 0x628(r1)
    fmul f1, f4, f1
    stw r0, 0x63c(r1)
    fsubs f2, f0, f3
    stw r5, 0x638(r1)
    frsp f1, f1
    lfd f0, 0x638(r1)
    fmul f2, f4, f2
    fsubs f0, f0, f3
    frsp f2, f2
    fmul f3, f4, f0
    frsp f3, f3
    bl fn_800B02E8
    mr r3, r21
    addi r4, r1, 0x44
    bl fn_800D5CE4
    addi r30, r30, 0x14
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0x8
    bl TCGRead
    mr r23, r3
    addi r3, r30, 0xc
    bl TCGRead
    mr r24, r3
    addi r3, r30, 0x10
    bl TCGRead
    mr r21, r3
    addi r3, r30, 0x14
    bl TCGRead
    mr r7, r3
    mr r3, r22
    mr r4, r23
    mr r5, r24
    mr r6, r21
    bl fn_800D5C6C
    addi r30, r30, 0x18
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r21, r3
    addi r3, r30, 0x8
    bl TCGRead
    mr r23, r3
    addi r3, r30, 0xc
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0x10
    bl TCGRead
    lis r5, 0x4330
    xoris r6, r23, 0x8000
    stw r6, 0x63c(r1)
    xoris r0, r3, 0x8000
    xoris r4, r22, 0x8000
    lfd f3, lbl_80279750(r2)
    stw r5, 0x638(r1)
    addi r3, r1, 0x38
    lfd f4, lbl_80279740(r2)
    lfd f0, 0x638(r1)
    stw r4, 0x634(r1)
    fsubs f1, f0, f3
    stw r5, 0x630(r1)
    lfd f0, 0x630(r1)
    fmul f1, f4, f1
    stw r0, 0x62c(r1)
    fsubs f2, f0, f3
    stw r5, 0x628(r1)
    frsp f1, f1
    lfd f0, 0x628(r1)
    fmul f2, f4, f2
    fsubs f0, f0, f3
    frsp f2, f2
    fmul f3, f4, f0
    frsp f3, f3
    bl fn_800B02E8
    mr r3, r21
    addi r4, r1, 0x38
    bl fn_800D5CB0
    addi r30, r30, 0x14
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r21, r3
    addi r3, r30, 0x8
    bl TCGRead
    mr r23, r3
    addi r3, r30, 0xc
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0x10
    bl TCGRead
    lis r5, 0x4330
    xoris r6, r23, 0x8000
    stw r6, 0x63c(r1)
    xoris r0, r3, 0x8000
    xoris r4, r22, 0x8000
    lfd f3, lbl_80279750(r2)
    stw r5, 0x638(r1)
    addi r3, r1, 0x2c
    lfd f4, lbl_80279740(r2)
    lfd f0, 0x638(r1)
    stw r4, 0x634(r1)
    fsubs f1, f0, f3
    stw r5, 0x630(r1)
    lfd f0, 0x630(r1)
    fmul f1, f4, f1
    stw r0, 0x62c(r1)
    fsubs f2, f0, f3
    stw r5, 0x628(r1)
    frsp f1, f1
    lfd f0, 0x628(r1)
    fmul f2, f4, f2
    fsubs f0, f0, f3
    frsp f2, f2
    fmul f3, f4, f0
    frsp f3, f3
    bl fn_800B02E8
    mr r3, r21
    addi r4, r1, 0x2c
    bl fn_800D5AF0
    addi r30, r30, 0x14
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r21, r3
    addi r3, r30, 0x8
    bl TCGRead
    xoris r4, r3, 0x8000
    lis r0, 0x4330
    stw r0, 0x638(r1)
    mr r3, r21
    lfd f1, lbl_80279750(r2)
    stw r4, 0x63c(r1)
    lfs f2, lbl_80279748(r2)
    lfd f0, 0x638(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x630(r1)
    lwz r4, 0x634(r1)
    bl fn_800D5A50
    addi r30, r30, 0xc
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    bl fn_800D5C54
    stw r3, 0x4c(r28)
    addi r30, r30, 0x8
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    bl fn_800D5C3C
    stw r3, 0x4c(r28)
    addi r30, r30, 0x8
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    bl fn_800E2354
    addi r30, r30, 0x8
    b lbl_800B02D0
    bl fn_800E2328
    addi r30, r30, 0x4
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r21, r3
    addi r3, r30, 0x8
    bl TCGRead
    mr r23, r3
    addi r3, r30, 0xc
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0x10
    bl TCGRead
    lis r5, 0x4330
    xoris r6, r23, 0x8000
    stw r6, 0x63c(r1)
    xoris r0, r3, 0x8000
    xoris r4, r22, 0x8000
    lfd f3, lbl_80279750(r2)
    stw r5, 0x638(r1)
    mr r3, r21
    lfd f0, 0x638(r1)
    stw r4, 0x634(r1)
    fsubs f1, f0, f3
    stw r5, 0x630(r1)
    lfd f0, 0x630(r1)
    stw r0, 0x62c(r1)
    fsubs f2, f0, f3
    stw r5, 0x628(r1)
    lfd f0, 0x628(r1)
    fsubs f3, f0, f3
    bl fn_800E2304
    addi r30, r30, 0x14
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r21, r3
    addi r3, r30, 0x8
    bl TCGRead
    mr r23, r3
    addi r3, r30, 0xc
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0x10
    bl TCGRead
    lis r5, 0x4330
    xoris r6, r23, 0x8000
    stw r6, 0x63c(r1)
    xoris r0, r3, 0x8000
    xoris r4, r22, 0x8000
    lfd f3, lbl_80279750(r2)
    stw r5, 0x638(r1)
    mr r3, r21
    lfd f0, 0x638(r1)
    stw r4, 0x634(r1)
    fsubs f1, f0, f3
    stw r5, 0x630(r1)
    lfd f0, 0x630(r1)
    stw r0, 0x62c(r1)
    fsubs f2, f0, f3
    stw r5, 0x628(r1)
    lfd f0, 0x628(r1)
    fsubs f3, f0, f3
    bl fn_800E22E0
    addi r30, r30, 0x14
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    mr r22, r3
    addi r3, r30, 0x8
    bl TCGRead
    mr r23, r3
    addi r3, r30, 0xc
    bl TCGRead
    mr r24, r3
    addi r3, r30, 0x10
    bl TCGRead
    mr r21, r3
    addi r3, r30, 0x14
    bl TCGRead
    mr r7, r3
    mr r3, r22
    mr r4, r23
    mr r5, r24
    mr r6, r21
    bl fn_800E21BC
    addi r30, r30, 0x18
    b lbl_800B02D0
    addi r3, r30, 0x4
    bl TCGRead
    bl fn_800E1FB4
    addi r30, r30, 0x8
    b lbl_800B02D0
    lwz r4, 0x4(r30)
    mr r3, r29
    bl fn_800B0310
    mr r22, r3
    bl OSGetTime
    addi r5, r1, 0x88
    bl OSTicksToCalendarTime
    lwz r0, 0x9c(r1)
    addi r30, r30, 0x8
    stw r0, 0x0(r22)
    lwz r3, 0x98(r1)
    addi r0, r3, 0x1
    stw r0, 0x4(r22)
    lwz r0, 0x94(r1)
    stw r0, 0x8(r22)
    lwz r0, 0xa0(r1)
    stw r0, 0xc(r22)
    lwz r0, 0x90(r1)
    stw r0, 0x10(r22)
    lwz r0, 0x8c(r1)
    stw r0, 0x14(r22)
    lwz r0, 0x88(r1)
    stw r0, 0x18(r22)
    b lbl_800B02D0
    addi r3, r30, 0x4
    li r21, 0x0
    bl TCGRead
    addi r3, r30, 0x8
    bl TCGRead
    lis r4, lbl_802261D8@ha
    li r6, 0x0
    addi r5, r4, lbl_802261D8@l
    li r4, 0x1
    lwz r7, 0x2220(r5)
    cmplwi r7, 0x0
    beq lbl_800B0024
    lwz r0, 0x0(r7)
    and. r0, r0, r3
    beq lbl_800B0024
    slw r0, r4, r6
    mr r21, r0
lbl_800B0024:
    addi r5, r5, 0x4
    li r6, 0x1
    lwz r7, 0x2220(r5)
    cmplwi r7, 0x0
    beq lbl_800B004C
    lwz r0, 0x0(r7)
    and. r0, r0, r3
    beq lbl_800B004C
    slw r0, r4, r6
    or r21, r21, r0
lbl_800B004C:
    lwz r7, 0x2224(r5)
    li r6, 0x2
    addi r5, r5, 0x4
    cmplwi r7, 0x0
    beq lbl_800B0074
    lwz r0, 0x0(r7)
    and. r0, r0, r3
    beq lbl_800B0074
    slw r0, r4, r6
    or r21, r21, r0
lbl_800B0074:
    lwz r7, 0x2224(r5)
    li r6, 0x3
    cmplwi r7, 0x0
    beq lbl_800B0098
    lwz r0, 0x0(r7)
    and. r0, r0, r3
    beq lbl_800B0098
    slw r0, r4, r6
    or r21, r21, r0
lbl_800B0098:
    stw r21, 0x4c(r28)
    addi r30, r30, 0xc
    b lbl_800B02D0
    bl css_unset_chrs_loaded
    addi r30, r30, 0x4
    b lbl_800B02D0
    lwz r0, 0x14(r22)
    cmpwi r0, 0x17
    beq lbl_800B00D4
    cmpwi r0, 0x18
    beq lbl_800B00D4
    cmpwi r0, 0x3
    beq lbl_800B00D4
    cmpwi r0, 0x19
    bne lbl_800B00DC
lbl_800B00D4:
    li r3, 0x0
    bl fn_8005B2BC
lbl_800B00DC:
    addi r30, r30, 0x4
    b lbl_800B02D0
    bl fn_800057F0
    li r3, 0x1
    bl fn_8000ABA8
    cmpwi r3, 0x0
    bne lbl_800B0114
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x3c
    blt lbl_800B0114
    li r3, 0x1
    bl fn_8000ABBC
lbl_800B0114:
    li r3, 0x2
    bl fn_8000ABA8
    cmpwi r3, 0x0
    bne lbl_800B0140
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x5a
    blt lbl_800B0140
    li r3, 0x2
    bl fn_8000ABBC
lbl_800B0140:
    li r3, 0x4
    bl fn_8000ABA8
    cmpwi r3, 0x0
    bne lbl_800B016C
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x78
    blt lbl_800B016C
    li r3, 0x4
    bl fn_8000ABBC
lbl_800B016C:
    li r3, 0x8
    bl fn_8000ABA8
    cmpwi r3, 0x0
    bne lbl_800B0198
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x96
    blt lbl_800B0198
    li r3, 0x8
    bl fn_8000ABBC
lbl_800B0198:
    li r3, 0x10
    bl fn_8000ABA8
    cmpwi r3, 0x0
    bne lbl_800B01C4
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0xb4
    blt lbl_800B01C4
    li r3, 0x10
    bl fn_8000ABBC
lbl_800B01C4:
    li r3, 0x20
    bl fn_8000ABA8
    cmpwi r3, 0x0
    bne lbl_800B01F0
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0xd2
    blt lbl_800B01F0
    li r3, 0x20
    bl fn_8000ABBC
lbl_800B01F0:
    li r3, 0x40
    bl fn_8000ABA8
    cmpwi r3, 0x0
    bne lbl_800B021C
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0xf0
    blt lbl_800B021C
    li r3, 0x40
    bl fn_8000ABBC
lbl_800B021C:
    li r3, 0x80
    bl fn_8000ABA8
    cmpwi r3, 0x0
    bne lbl_800B0248
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x10e
    blt lbl_800B0248
    li r3, 0x80
    bl fn_8000ABBC
lbl_800B0248:
    li r3, 0x100
    bl fn_8000ABA8
    cmpwi r3, 0x0
    bne lbl_800B0274
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x12c
    blt lbl_800B0274
    li r3, 0x100
    bl fn_8000ABBC
lbl_800B0274:
    li r3, 0x200
    bl fn_8000ABA8
    cmpwi r3, 0x0
    bne lbl_800B02A0
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x14a
    blt lbl_800B02A0
    li r3, 0x200
    bl fn_8000ABBC
lbl_800B02A0:
    li r3, 0x400
    bl fn_8000ABA8
    cmpwi r3, 0x0
    bne lbl_800B02CC
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lwz r0, 0x3c(r3)
    cmplwi r0, 0x168
    blt lbl_800B02CC
    li r3, 0x400
    bl fn_8000ABBC
lbl_800B02CC:
    addi r30, r30, 0x4
lbl_800B02D0:
    mr r3, r30
    lmw r21, 0x644(r1)
    lwz r0, 0x674(r1)
    mtlr r0
    addi r1, r1, 0x670
    blr
}
#else
#include "guest/ppcfp.h" /* RKO (30/09/26 23:12) — T5.45: PPC_FCTIWZ */
#define RD(n) TCGRead((s32*)(pc + (n)))
s16 fn_800D681C(int i);
void fn_800D5C6C(s32 a, s32 b, s32 c, s32 d, s32 e);
void fn_800D5CE4(s32 i, void* vec);
void fn_800D5CB0(s32 i, void* vec);

/* i, x, y, z → vector (x, y, z) · 0.1 (fn_800B02E8 = guardar los 3 floats) y fn(i, &vector); 5 palabras */
void fn_800D5AF0(s32 i, void* v);
static seqw* vec_case(seqw* pc, void (*fn)(s32, void*)) {
    gf32 vec[3];
    s32 i = RD(1);
    s32 x = RD(2);
    s32 y = RD(3);
    s32 z = RD(4);

    vec[0].v = (f32)(0.1 * (f32)x);
    vec[1].v = (f32)(0.1 * (f32)y);
    vec[2].v = (f32)(0.1 * (f32)z);
    fn(i, (void*)vec);
    return pc + 5;
}
void fn_800D6830(int i, int v);

/* RKO (30/09/26 23:12) — T5.45: variable i y celda i en aritmética u32, como el asm (slwi/mulli + add): un índice basura da la
 * vuelta en 32 bits en vez de salir a > 4 GB en el host */
#define VAR(i) DP(gs32, cd->tex + ((u32)(i) << 2))->v
#define CELL(i) DP(TcgCell, cd->cells + (u32)(i) * 0xF4)

/* RKO (30/09/26 23:12) — T5.45: callees de 0x00-0x07 (sin C del port; firmas deducidas del asm con callgraph argregs) */
void fn_800D394C(void);                           /* no lee argumentos; nadie lee r3 */
void fn_800D3920(void);
s32 fn_800D15D0(u32 x);                           /* hoja: lee r3, devuelve r3 */
s32 fn_800D1554(s32 i);
s32 fn_800D1568(s32 i);
s32 fn_800D58E4(u16 i, u16 a, u16 b, u16 c, s32 z); /* r3-r7 (clrlwi 16 en los cuatro primeros) */

/* RKO (15/10/26 20:57) — T5.66: callees y ayudantes de los subopcodes que alcanza el mando inyectado (10, 12, 13, 52, 53,
 * 5A, 5B, 64, 67, 68, 6B, 6C, 99, F3, F4, F5), escritos desde el asm (0x800ABC50-0x800B02CC) */
#include "game/game.h"
#include "guest/ppcint.h"
u32 get_chr_unlocked_1(u32 m);              /* save_data.c: desbloqueos (campo & m) */
u32 get_chr_unlocked_2(u32 m);
u32 get_stg_unlocked(u32 m);
u32 fn_8000ABA8(u32 m);                     /* save_data.c: ¿marcado el premio m? */
void fn_8000ABBC(u32 m);                    /* save_data.c: marcar el premio m */
u32 fn_800057F0(void);                      /* save_data.c (nadie lee r3 aquí) */
void css_unset_chrs_loaded(void);           /* code_80156bfc.c (stub) */
void fn_8005B2BC(void);                     /* sin TU (stub); el asm carga r3 = 0, pero el callee no lo lee */
void fn_800B02F8(SREG_T* r, s32 x);         /* seq10.c: apila x */
u32 fn_800B0310(_SEQ_T* seq, s32 off);      /* seq10.c: script + off */
/* palabra de GameCfg (lbl_802261D8) en desplazamiento u32 (los índices del script se suman en 32 bits, como el asm) */
#define CFG32(off) DP(gs32, (u32)GADDR(&lbl_802261D8) + (u32)(off))->v
/* palabra de las variables TCG por desplazamiento en bytes (el asm suma i << 2 a cd->tex) */
#define VARO(o) DP(gu32, (u32)cd->tex + (u32)(o))->v
/* «tipos 0x1C, 8, 0x10, 0x23 y 0xE»: pone o quita 0x00800000 en la palabra de flags (52, 53, 5A, 5B) */
static int t566_kind_flag(s32 k) {
    return k == 0x1C || k == 8 || k == 0x10 || k == 0x23 || k == 0xE;
}

/* RKO (29/10/26 11:26) — T5.77 (P3): callees y ayudantes de los 34 subopcodes con uso (firmas de las definiciones del
 * port o, si siguen en stub, de callgraph argregs) */
#include "game/slib.h"
void fn_800D9F68(u32 p, u8* buf, s32 n);       /* code_800d9434.c (stub): el búfer es de la pila del llamador */
void fn_800D9C5C(u8* buf, s32 n);              /* ídem */
void seq_init_choice(int i);                   /* seq_scene.c */
void fn_80056AC8(s32 pos, void* pl, const u8* nombre, s32 tabla); /* code_8005633c.c (firmas de P1) */
s32 fn_80056D28(void* pl, s32 k);
void fn_80056540(void);
void fn_80056858(s32 pos, void* p1, void* p2, const u8* n1, const u8* n2, s32 tabla);
s32 fn_800D5198(s32 k);                        /* stg_obj.c */
void fn_800D4F64(u32 a, u32 b);
void fn_800575A0(int x);                       /* code_80057598.c */
void set_rumble(s32 pad, s32 mode);            /* pad0.c */
void PadRumbleAdd(s32 pad, s32 kind, s32 duration);
u32 fn_800907BC(u32 m);                        /* code_8008eba0.c */
u32 get_random(void);                          /* m_sys.c */
void fn_800DA168(s32 n);                       /* code_800d9434.c */
void fn_800DA13C(void);
extern gu32 lbl_80277310;                      /* .sbss: tabla de registros de 0x30 B de la entrada de nombre (0A, 82, 83) */
/* palabra de consola en una dirección u32 y media palabra con signo de GameCfg (lha) */
#define G61W(a) (DP(gu32, (u32)(a))->v)
#define CFG16S(off) DP(gs16, (u32)GADDR(&lbl_802261D8) + (u32)(off))->v

/* RKO (30/10/26 08:08) — T5.79 (P5): callees y datos de los 48 subopcodes de 0x61 sin uso en los guiones (firmas de las
 * definiciones del port) */
u8* fn_80056558(s32 i, s32 t);                 /* code_8005633c.c: registro i (0x28 B) de la tabla t de lbl_80224B58 */
s32 fn_800D56C4(s32 x, s32 n);                 /* stg_obj.c (C de T5.79, P2): cuántas cifras de x, hasta n */
s32 fn_800D47BC(s32 i);                        /* stg_obj.c */
s32 fn_800D47A4(s32 i);
s32 fn_800D434C(s32 k, s32 idx);               /* stg_obj.c: puesto de la fila */
void fn_8001B780(u8* pl);                      /* camera.c */
s16 update_sound_mode(void);                   /* code_800cf300.c */
void call_HSD_PadRumbleRemoveAll(void);        /* pad0.c */
void fn_800D91F0(void);                        /* tcg_type.c */
void fn_800E21BC(s32 k, s32 a, s32 b, s32 c, s32 n); /* code_800d9434.c */
void fn_800E1FB4(s32 i);
/* RKO (30/10/26 08:14) — T5.79 (P5): OSGetTime (port/src/os/gos.c, tiempo virtual) y OSTicksToCalendarTime (SDK; con C en
 * gos.c desde T5.80) se llaman por su dirección del DOL (la misma en las dos versiones) con GFNCALL y no por su nombre:
 * llevan un OSTime de 64 bits, que tools/ppcdiff.py no sabe sustituir (abortaría con el grupo entero). Así corren de verdad
 * en los dos lados: el asm de OSGetTime y el de OSTicksToCalendarTime frente a gos.c (RKO 04/11/26 20:38 — T5.80 (R)) */
#define G61_OSGETTIME 0x8016D060u           /* s64 OSGetTime(void) */
#define G61_OSTICKSTOCAL 0x8016D280u        /* void OSTicksToCalendarTime(s64 ticks, OSCalendarTime* td) */
extern u8 lbl_80210C30[];                      /* .data: tabla de s8 (0E) */
extern u8 lbl_80201DC0[];                      /* .rodata: tres pares de palabras (92; en el DOL, todo ceros) */
extern u8 lbl_80222E70[];                      /* mando combinado (97) */
extern u8 lbl_80222EB0[];                      /* mandos, 0x40 B por puerto (93-98, 9E) */
extern gu32 lbl_80277308;                      /* .sbss: bloque de entradas de 0x48 B de las celdas (87-8A) */
/* registro de la tabla de récords como dirección de consola (fn_80056558 no comprueba la ventana; las lecturas sí) */
#define G61REC(i, t) GA_RAW(fn_80056558((i), (t)))
/* «tipos emparejados» de 55, 90 y 91: 0xE con 0xD y 0x10 con 0xF (en los dos sentidos) */
static int g61_par(s32 a, s32 b) {
    return (a == 0xE && b == 0xD) || (a == 0xD && b == 0xE) || (a == 0x10 && b == 0xF) || (a == 0xF && b == 0x10);
}

seqw* seq_opcode_group_61(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    _TCGCELLDATA* cd = get_lpCTD();
    TcgCell* c;
    s32 i;
    s32 v;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    /* RKO (30/09/26 23:12) — T5.45: 0x00-0x03, 0x06 y 0x07 escritos desde el asm (0x800AB7AC-0x800AB944) */
    case 0x00: /* 0x800AB7AC */
        pc++;
        fn_800D394C();
        break;
    case 0x01: /* 0x800AB7B8 */
        pc++;
        fn_800D3920();
        break;
    case 0x02: { /* 0x800AB7C4: el operando se consume pero NO se usa; el argumento es la palabra en línea que le sigue;
                  * resultado solo en r19 */
        seqw* a;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        r->r[0x13] = fn_800D15D0(SEQ_W(pc));
        pc++;
        break;
    }
    case 0x03: /* 0x800AB7F0: var = fn_800D1554(i) */
    case 0x07: /* 0x800AB914: var = fn_800D1568(i) */
        i = RD(1);
        v = TCGRead2((s32*)(pc + 2));
        VAR(v) = ((SEQ_W(pc) >> 16) & 0xFF) == 0x03 ? fn_800D1554(i) : fn_800D1568(i);
        pc += 3;
        break;
    case 0x06: /* 0x800AB89C: si la celda i está en uso, r19 = fn_800D58E4(i, a, b, c, 0) (u16); si no, r19 = 0 */
        i = RD(1);
        if (CELL(i)->unk4 != -1) {
            s32 a = RD(2);
            s32 b = RD(3);
            s32 d = RD(4);

            r->r[0x13] = fn_800D58E4((u16)i, (u16)a, (u16)b, (u16)d, 0);
        } else {
            r->r[0x13] = 0;
        }
        pc += 5;
        break;
    case 0x08: /* celda i: 16 bits bajos de unk4 = valor (si la celda está en uso) */
        c = CELL(RD(1));
        if (c->unk4 != -1) {
            v = RD(2);
            c->unk4 = (c->unk4 & 0xFFFF0000) + (v & 0xFFFF);
        }
        pc += 3;
        break;
    case 0x0C: /* lee el operando y no hace nada */
        RD(1);
        pc += 2;
        break;
    case 0x15: /* estado del menú[i] = v */
        i = RD(1);
        fn_800D6830(i, RD(2));
        pc += 3;
        break;
    case 0x17: /* var = estado del menú[i] */
        i = RD(1);
        v = TCGRead2((s32*)(pc + 2));
        VAR(v) = fn_800D681C(i);
        pc += 3;
        break;
    case 0xAA: /* vector (x, y, z) · 0.1 para el objeto i */
        pc = vec_case(pc, fn_800D5CE4);
        break;
    case 0xAC:
        pc = vec_case(pc, fn_800D5CB0);
        break;
    case 0x9F: { /* T5.35: personaje al azar entre los desbloqueados → variable TCG k */
        u32 get_chr_unlocked_1(u32 m);
        u32 get_random(void);
        static const u32 test[18] = {0x4, 0x40, 0x10000, 0x200, 0x1000, 0x2000, 0x80000, 0x200000, 0x02000000,
                                     0x04000000, 0x08000000, 0x4000, 0x40000, 0x20000000, 0x10000000, 0x40000000,
                                     0x400000, 0};
        static const u32 give[18] = {0x40, 0x20, 0x4000, 0x1010, 0x8000, 0x800, 0x10000, 0x02000000, 0x20000,
                                     0x100000, 0x40000, 0x100, 0x200, 0x400000, 0x01000000, 0x800008, 0x04000000, 0};
        s32 list[0x29];
        s32 k = TCGRead2((s32*)(pc + 1));
        u32 mask = 0x28249F;
        s32 n = 0, j;

        for (j = 0; test[j] != 0; j++) {
            if (get_chr_unlocked_1(test[j]) != 0) mask |= give[j];
        }
        for (j = 0; j < 0x29; j++) {
            if (j < 0x20 && (mask & (1u << j))) list[n++] = j;
        }
        VAR(k) = list[get_random() % n];
        pc += 2;
        break;
    }
    case 0xAD: /* T5.34 */
        pc = vec_case(pc, fn_800D5AF0);
        break;
    case 0xAE: { /* T5.34: ángulo en grados → 0x10000 por vuelta */
        extern gf32 lbl_80279748;
        void fn_800D5A50(s32 i, s32 ang);
        s32 i = RD(1);

        /* RKO (30/09/26 23:12) — T5.45: fmuls + fctiwz del asm: fuera de rango satura a 0x7FFFFFFF (lo vio ppcdiff) */
        fn_800D5A50(i, PPC_FCTIWZ(lbl_80279748.v * (f32)RD(2)));
        pc += 3;
        break;
    }
    case 0xAF:
    case 0xB0: { /* resultado solo en r19 */
        /* RKO (30/09/26 23:13) — T5.45: el operando leído ES el argumento (r3 de TCGRead pasa tal cual; lo vio protocheck);
         * firmas del C del port (stg_obj.c) */
        s32 fn_800D5C54(s32 k);
        u32 fn_800D5C3C(s32 k);

        r->r[0x13] = ((SEQ_W(pc) >> 16) & 0xFF) == 0xAF ? fn_800D5C54(RD(1)) : (s32)fn_800D5C3C(RD(1));
        pc += 2;
        break;
    }
    case 0xC8: {
        void fn_800E2354(s32 i); /* RKO (30/09/26 23:13) — T5.45: ídem, recibe el operando (lee r3) */

        fn_800E2354(RD(1));
        pc += 2;
        break;
    }
    case 0xC9: {
        void fn_800E2328(void);

        fn_800E2328();
        pc += 1;
        break;
    }
    case 0xCA:
    case 0xCB: {
        void fn_800E2304(s32 i, f32 x, f32 y, f32 z);
        void fn_800E22E0(s32 i, f32 x, f32 y, f32 z);
        s32 i = RD(1);
        s32 x = RD(2);
        s32 y = RD(3);
        s32 z = RD(4);

        if (((SEQ_W(pc) >> 16) & 0xFF) == 0xCA) fn_800E2304(i, (f32)x, (f32)y, (f32)z);
        else fn_800E22E0(i, (f32)x, (f32)y, (f32)z);
        pc += 5;
        break;
    }
    case 0xAB: /* fn_800D5C6C con 5 valores */
        {
            s32 a = RD(1);
            s32 b = RD(2);
            s32 c = RD(3);
            s32 d = RD(4);
            fn_800D5C6C(a, b, c, d, RD(5));
        }
        pc += 6;
        break;
    /* RKO (15/10/26 20:57) — T5.66: subopcodes del menú, la selección y los desbloqueos (mando inyectado) */
    case 0x10: { /* 0x800ABC50: escala de la celda i: inicial = final = (x, y), frames 0/1, bits 2-3 de unk20 */
        s32 x, y;

        i = RD(1);
        x = RD(2);
        y = RD(3);
        CELL(i)->unk88 = x;
        CELL(i)->unk8C = y;
        CELL(i)->unk90 = x;
        CELL(i)->unk94 = y;
        CELL(i)->unk78 = 0;
        CELL(i)->unk7C = 0;
        CELL(i)->unk80 = 1;
        CELL(i)->unk84 = 1;
        CELL(i)->unk20 &= ~0xC;
        CELL(i)->unk20 |= 0xC;
        pc += 4;
        break;
    }
    case 0x12: { /* 0x800ABDCC: variables a, b = posición (x, y) de la celda i truncada (fctiwz) */
        s32 a, b;

        i = RD(1);
        a = TCGRead2((s32*)(pc + 2));
        b = TCGRead2((s32*)(pc + 3));
        VAR(a) = PPC_FCTIWZ(CELL(i)->x);
        VAR(b) = PPC_FCTIWZ(CELL(i)->y);
        pc += 4;
        break;
    }
    case 0x13: { /* 0x800ABE40: copia unk98/unk9C de la celda b a la celda a */
        s32 a = RD(1);
        s32 b = RD(2);

        CELL(a)->unk98 = CELL(b)->unk98;
        CELL(a)->unk9C = CELL(b)->unk9C;
        pc += 3;
        break;
    }
    case 0x52: { /* 0x800ACDB8: hueco a (< 12, con signo), entrada b (< 3) del bloque de 0x2BC B en GameCfg+0x14C */
        s32 a = RD(1);
        s32 b = RD(2);
        s32 k = RD(3);
        s32 val = RD(4);

        if (a < 0xC && b < 3) {
            u32 o = (u32)a * 0x2BC + 0x14C + ((u32)b << 2);

            CFG32(o + 0x98) = k;
            CFG32(o + 0xA4) = val;
            if (t566_kind_flag(k)) CFG32(o + 0xB0) |= 0x800000;
            else CFG32(o + 0xB0) &= ~0x800000;
        }
        pc += 5;
        break;
    }
    case 0x53: { /* 0x800ACE68: entrada a (< 3) de GameCfg+0xE8/+0xF4/+0x100 */
        s32 a = RD(1);
        s32 k = RD(2);
        s32 val = RD(3);

        if (a < 3) {
            u32 o = (u32)a << 2;

            CFG32(o + 0xE8) = k;
            CFG32(o + 0xF4) = val;
            if (t566_kind_flag(k)) CFG32(o + 0x100) |= 0x800000;
            else CFG32(o + 0x100) &= ~0x800000;
        }
        pc += 4;
        break;
    }
    case 0x5A: { /* 0x800AD10C: hueco a (< 12): s16 en +0xA/+0xC, 0 en +0x18 y el flag en +0x14 del bloque de 0x2BC B */
        s32 a = RD(1);
        s32 k = RD(2);
        s32 val = RD(3);

        if (a < 0xC) {
            u32 o = (u32)a * 0x2BC + 0x14C;

            DP(gs16, (u32)GADDR(&lbl_802261D8) + o + 0xA)->v = (s16)k;
            DP(gs16, (u32)GADDR(&lbl_802261D8) + o + 0xC)->v = (s16)val;
            CFG32(o + 0x18) = 0;
            if (t566_kind_flag(k)) CFG32(o + 0x14) |= 0x800000;
            else CFG32(o + 0x14) &= ~0x800000;
        }
        pc += 4;
        break;
    }
    case 0x5B: { /* 0x800AD1A4: GameCfg+0x48 = k, +0x4C = val y el flag en +0x58 */
        s32 k = RD(1);
        s32 val = RD(2);

        CFG32(0x48) = k;
        CFG32(0x4C) = val;
        if (t566_kind_flag(k)) CFG32(0x58) |= 0x800000;
        else CFG32(0x58) &= ~0x800000;
        pc += 3;
        break;
    }
    case 0x64: { /* 0x800AD5F8: lista de personajes elegibles (39 bits en dos palabras de variables) */
        s32 a = TCGRead2((s32*)(pc + 1));
        s32 b = TCGRead2((s32*)(pc + 2));
        s32 n2 = TCGRead2((s32*)(pc + 3));
        u32 o = (u32)a << 2;
        u32 bit;
        s32 n, k;

        VARO(o) = 0x7CFF8F;
        VARO(o + 4) = 3;
        if (get_chr_unlocked_2(0x4)) VARO(o) |= 0x40000000;
        if (get_chr_unlocked_2(0x8)) VARO(o) |= 0x80000000;
        if (get_chr_unlocked_1(0x20)) VARO(o) |= 0x10;
        if (get_chr_unlocked_1(0x200000)) VARO(o) |= 0x08000000;
        if (get_chr_unlocked_1(0x20000)) VARO(o) |= 0x20000;
        if (get_chr_unlocked_1(0x80000000)) VARO(o) |= 0x20000000;
        if (get_chr_unlocked_1(0x8000)) VARO(o) |= 0x04000000;
        if (get_chr_unlocked_1(0x4)) VARO(o) |= 0x40;
        if (get_chr_unlocked_1(0x40)) VARO(o) |= 0x20;
        if (get_chr_unlocked_1(0x400000)) VARO(o) |= 0x10000000;
        if (get_chr_unlocked_2(0x10)) VARO(o + 4) |= 0x4;
        if (get_chr_unlocked_1(0x10000000)) VARO(o) |= 0x02000000;
        if (get_chr_unlocked_1(0x80000)) VARO(o) |= 0x10000;
        if (get_chr_unlocked_1(0x20000000)) VARO(o) |= 0x800000;
        if (get_chr_unlocked_2(0x80)) VARO(o + 4) |= 0x20;
        if (get_chr_unlocked_1(0x40000000)) VARO(o) |= 0x01000000;
        if (get_chr_unlocked_2(0x100)) VARO(o + 4) |= 0x40;
        if (get_chr_unlocked_2(0x20)) VARO(o + 4) |= 0x8;
        if (get_chr_unlocked_2(0x40)) VARO(o + 4) |= 0x10;
        /* bits 0-38: el asm relee la palabra en cada bit (una variable de la lista puede pisarla) */
        bit = 1;
        n = 0;
        for (k = 0; k < 39; k++) {
            if (k == 32) {
                bit = 1;
                o += 4;
            }
            if (VARO(o) & bit) {
                VAR((u32)b + (u32)n) = k;
                n++;
            }
            bit <<= 1;
        }
        VAR(n2) = n;
        /* (el asm acaba con un bucle vacío de n vueltas: resto de depuración, sin efecto) */
        pc += 4;
        break;
    }
    case 0x67: { /* 0x800ADB30: hueco a (< 12): +0x164 del bloque de 0x2BC B de GameCfg */
        s32 a = RD(1);

        v = RD(2);
        if (a < 0xC) CFG32((u32)a * 0x2BC + 0x164) = v;
        pc += 3;
        break;
    }
    case 0x68: /* 0x800ADB68: GameCfg+0x5C */
        CFG32(0x5C) = RD(1);
        pc += 2;
        break;
    case 0x6B: { /* 0x800ADBF4: dos listas del script (desplazamientos a, b; n y m palabras) → máscaras en las variables
                  * vi/vj: 1 << palabra va a vj si toca los bits 17-31 (clrrwi 17) y a vi si no (al revés en la segunda lista) */
        u32 tex = (u32)cd->tex;     /* el asm la lee una vez, antes de los operandos */
        s32 a = RD(1);
        s32 b = RD(2);
        s32 vi = TCGRead2((s32*)(pc + 3));
        s32 vj = TCGRead2((s32*)(pc + 4));
        s32 n = RD(5);
        s32 m = RD(6);
        u32 oi = (u32)vi << 2;
        u32 oj = (u32)vj << 2;
        u32 p = fn_800B0310(seq, a);
        s32 k;

        DP(gu32, tex + oi)->v = 0;
        DP(gu32, tex + oj)->v = 0;
        for (k = 0; k < n; k++) {
            u32 bit = PPC_SLW(1, DP(gu32, p)->v);

            if (bit & 0xFFFE0000) DP(gu32, tex + oj)->v |= bit;
            else DP(gu32, tex + oi)->v |= bit;
            p += 4;
        }
        p = fn_800B0310(seq, b);
        for (k = 0; k < m; k++) {
            u32 bit = PPC_SLW(1, DP(gu32, p)->v);

            if (bit & 0xFFFE0000) DP(gu32, tex + oi)->v |= bit;
            else DP(gu32, tex + oj)->v |= bit;
            p += 4;
        }
        pc += 7;
        break;
    }
    case 0x6C: { /* 0x800ADCFC: lista de escenarios elegibles (31 bits; el asm lee la palabra una sola vez) */
        s32 a = TCGRead2((s32*)(pc + 1));
        s32 b = TCGRead2((s32*)(pc + 2));
        s32 n2 = TCGRead2((s32*)(pc + 3));
        u32 o = (u32)a << 2;
        u32 w;
        s32 n, k;

        VARO(o) = 0x4AA02020;
        if (get_stg_unlocked(0x1)) VARO(o) |= 0x40;
        if (get_stg_unlocked(0x2)) VARO(o) |= 0x80;
        if (get_stg_unlocked(0x4)) VARO(o) |= 0x100;
        if (get_stg_unlocked(0x8)) VARO(o) |= 0x200;
        if (get_stg_unlocked(0x10)) VARO(o) |= 0x400;
        if (get_stg_unlocked(0x20)) VARO(o) |= 0x800;
        if (get_stg_unlocked(0x40)) VARO(o) |= 0x1000;
        if (get_stg_unlocked(0x100)) VARO(o) |= 0x4000;
        if (get_stg_unlocked(0x200)) VARO(o) |= 0x8000;
        if (get_stg_unlocked(0x400)) VARO(o) |= 0x10000;
        if (get_stg_unlocked(0x800)) VARO(o) |= 0x20000;
        if (get_stg_unlocked(0x1000)) VARO(o) |= 0x40000;
        if (get_stg_unlocked(0x2000)) VARO(o) |= 0x80000;
        if (get_stg_unlocked(0x4000)) VARO(o) |= 0x100000;
        if (get_stg_unlocked(0x10000)) VARO(o) |= 0x400000;
        if (get_stg_unlocked(0x20000)) VARO(o) |= 0x1;
        if (get_stg_unlocked(0x40000)) VARO(o) |= 0x2;
        if (get_stg_unlocked(0x80000)) VARO(o) |= 0x4;
        if (get_stg_unlocked(0x100000)) VARO(o) |= 0x8;
        if (get_stg_unlocked(0x200000)) VARO(o) |= 0x10;
        if (get_stg_unlocked(0x1000000)) VARO(o) |= 0x1000000;
        if (get_stg_unlocked(0x4000000)) VARO(o) |= 0x4000000;
        if (get_stg_unlocked(0x10000000)) VARO(o) |= 0x10000000;
        if (get_stg_unlocked(0x20000000)) VARO(o) |= 0x20000000;
        w = VARO(o);
        n = 0;
        for (k = 0; k < 31; k++) {
            if (w & 1) {
                VAR((u32)b + (u32)n) = k;
                n++;
            }
            w >>= 1;
        }
        VAR(n2) = n;
        /* (bucle vacío final del asm: sin efecto) */
        pc += 4;
        break;
    }
    /* RKO (16/10/26 15:42) — T5.67: 0x8C (0x800AE99C), lo pide el VS COM con mando al volver al menú tras el combate: en los
     * modos 2 y 4, var[w1] = 2 menos una por cada una de las dos primeras fichas (GameCfg+0x14C y +0x408, +0x2BC) sin el
     * flag 0x40; en los demás, les quita ese flag */
    case 0x8C: {
        s32 i = TCGRead2((s32*)(pc + 1));

        if (CFG32(0x14) == 2 || CFG32(0x14) == 4) {
            VAR(i) = 2;
            if (!(DP(gu16, (u32)GADDR(&lbl_802261D8) + 0x14Cu)->v & 0x40)) VAR(i) = VAR(i) - 1;
            if (!(DP(gu16, (u32)GADDR(&lbl_802261D8) + 0x408u)->v & 0x40)) VAR(i) = VAR(i) - 1;
        } else {
            u16 a = DP(gu16, (u32)GADDR(&lbl_802261D8) + 0x14Cu)->v;
            u16 b = DP(gu16, (u32)GADDR(&lbl_802261D8) + 0x408u)->v;

            DP(gu16, (u32)GADDR(&lbl_802261D8) + 0x14Cu)->v = a & ~0x40;
            DP(gu16, (u32)GADDR(&lbl_802261D8) + 0x408u)->v = b & ~0x40;
        }
        pc += 2;
        break;
    }
    /* RKO (16/10/26 15:34) — T5.67: 0x8D (0x800AEA30), lo pide el VS COM con mando al empezar el combate: r19 = el personaje
     * de los GameCfg+0x34 primeros huecos (GameCfg.chr, +0x2220) con más +0x28 (solo si pasa de 0; en un empate se queda
     * el primero); si ninguno pasa de 0, el del hueco 0 */
    case 0x8D: {
        s32 n = CFG32(0x34);
        s32 best = 0;
        u32 c = 0;
        u32 k;

        if (n > 0) {
            for (k = 0; k < (u32)n; k++) {
                u32 p = (u32)CFG32(0x2220 + k * 4);

                if (p != 0 && DP(gs32, p + 0x28u)->v > best) {
                    best = DP(gs32, p + 0x28u)->v;
                    c = p;
                }
            }
        }
        if (best == 0) c = (u32)CFG32(0x2220);
        r->r[0x13] = (s32)c;
        pc += 1;
        break;
    }
    case 0x99: /* 0x800AF5F8: llamada: apila pc + 2 y salta a script + desplazamiento */
        fn_800B02F8(r, (s32)((u32)GADDR(pc) + 8));
        pc = DP(seqw, fn_800B0310(seq, RD(1)));
        break;
    case 0xF3: /* 0x800B00A4 */
        css_unset_chrs_loaded();
        pc += 1;
        break;
    case 0xF4: /* 0x800B00B0: en los modos de combate 0x17, 0x18, 3 y 0x19, fn_8005B2BC */
        v = CFG32(0x14);
        if (v == 0x17 || v == 0x18 || v == 3 || v == 0x19) fn_8005B2BC();
        pc += 1;
        break;
    case 0xF5: { /* 0x800B00E4: premios 1 << k (k = 0-10) por tiempo de juego (partida +0x3C ≥ 60 + 30·k, sin signo) */
        u32 m;
        s32 k;

        fn_800057F0();
        for (k = 0; k < 11; k++) {
            m = 1u << k;
            if (fn_8000ABA8(m) == 0 && ((gu32*)(lbl_802231E8 + 0x3C))->v >= (u32)(60 + 30 * k)) fn_8000ABBC(m);
        }
        pc += 1;
        break;
    }
    /* RKO (21/10/26 19:06) — T5.71 s2: 0x34 (0x800AC978), lo pide la partida real alineada (61340000 7FFFFF8A): modo de
     * sonido = el operando (set_sound_mode, code_800cf300.c: 0 mono, 1 estéreo, otro nada); sigue en pc + 2.
     * RKO (21/10/26 19:45) — T5.71 s2: con 0x34 en C, la misma partida pide en seguida 0x32 (0x800AC950, 61320000
     * 7FFFFFB5) y 0x33 (0x800AC964), sus vecinos del menú de sonido: el operando va a fn_800CFFA4 / fn_800CFF38
     * (code_800cf300.c, volúmenes); los dos siguen en pc + 2 */
    case 0x32:
    case 0x33:
    case 0x34: {
        void set_sound_mode(s32 mode);
        void fn_800CFFA4(s32 vol);
        void fn_800CFF38(s32 vol);
        u32 sub = (SEQ_W(pc) >> 16) & 0xFF;

        v = RD(1);
        if (sub == 0x32) fn_800CFFA4(v);
        else if (sub == 0x33) fn_800CFF38(v);
        else set_sound_mode(v);
        pc += 2;
        break;
    }
    /* RKO (21/10/26 22:29) — T5.72 (grandes): 0x4E (0x800ACC00), lo pide el modo 20 de SCON4 (submenú de １人から４人,
     * derecha 2: menú 2,11; tools/pad/sg4_modo20.pad): var[w1] = cuántos mandos seguidos desde el 1 tienen el +0x38 (s32)
     * de su bloque de lbl_80222EB0 (0x40 B por puerto) ≥ 0, y 1 si ni el primero (el asm pone 1 con 0); TCGRead2 antes de
     * mirar los mandos y cd->tex después; sigue en pc + 2 */
    case 0x4E: {
        extern u8 lbl_80222EB0[];
        s32 k = TCGRead2((s32*)(pc + 1));
        s32 n;

        for (n = 0; n < 4; n++) {
            if (DP(gs32, GADDR(lbl_80222EB0) + (u32)n * 0x40u + 0x38u)->v < 0) break;
        }
        if (n == 0) n = 1;
        VAR(k) = n;
        pc += 2;
        break;
    }
    /* RKO (21/10/26 22:52) — T5.72 (grandes): 0x8F (0x800AEB64), lo pide el mismo modo 20 de SCON4 en cuanto eligen los
     * cuatro mandos (sg4_modo20.pad): por cada bit 0x100 << k (k = 0-3) del operando, si la ficha k de GameCfg (+0x14C +
     * 0x2BC·k; lhz) no tiene el 0x40, fn_8005CEAC, que está vacía (el asm le pasa la ficha y 0, que no lee: chr_tbl.c la
     * declara sin argumentos); sigue en pc + 2 */
    case 0x8F: {
        void fn_8005CEAC(void);
        u32 f = (u32)RD(1);
        u32 j;

        for (j = 0; j < 4; j++) {
            if ((f & (0x100u << j)) && !(DP(gu16, (u32)GADDR(&lbl_802261D8) + 0x14Cu + j * 0x2BCu)->v & 0x40)) fn_8005CEAC();
        }
        pc += 2;
        break;
    }
    /* RKO (21/10/26 22:58) — T5.72 (grandes): 0xF0 (0x800AFFE0), lo pide el combate del modo 20 de SCON4 (sg4_modo20.pad,
     * escena 6): r19 = máscara de los huecos k = 0-3 de GameCfg.chr (+0x2220) con personaje cuyo +0x0 tiene algún bit del
     * segundo operando (el primero se lee y no se usa); sigue en pc + 3 */
    case 0xF0: {
        u32 m, bits = 0, j;

        RD(1);
        m = (u32)RD(2);
        for (j = 0; j < 4; j++) {
            u32 p = (u32)CFG32(0x2220 + j * 4);

            if (p != 0 && (DP(gu32, p)->v & m)) bits |= 1u << j;
        }
        r->r[0x13] = (s32)bits;
        pc += 3;
        break;
    }
    /* RKO (21/10/26 23:04) — T5.72 (grandes): 0x50 (0x800ACC7C), lo pide el combate de cuatro del modo 20 de SCON4
     * (sg4_modo20.pad): r19 = OR de 1 << +0x4 (con +0x4 en 0-3; otro valor no suma) de los objetos de cada lista k (k =
     * 0-3) de lbl_802261C8 (desde el +0xC de la cabeza, siguiente en +0xC, objeto en +0x0) que tenga el bit 1 << k del
     * +0x10 de GameCfg+0x221C (el puntero se lee una vez y su +0x10 en cada lista); sin operandos: sigue en pc + 1 */
    case 0x50: {
        extern u8 lbl_802261C8[];
        u32 pp = (u32)CFG32(0x221C), bits = 0, j;

        for (j = 0; j < 4; j++) {
            u32 e;

            if (!(DP(gu32, pp + 0x10u)->v & (1u << j))) continue;
            for (e = DP(gu32, DP(gu32, GADDR(lbl_802261C8) + j * 4u)->v + 0xCu)->v; e != 0; e = DP(gu32, e + 0xCu)->v) {
                s32 w = DP(gs32, DP(gu32, e)->v + 0x4u)->v;

                if (w >= 0 && w <= 3) bits |= 1u << w;
            }
        }
        r->r[0x13] = (s32)bits;
        pc += 1;
        break;
    }
    /* RKO (22/10/26 11:00) — T5.73 (modo20): 0x18 (0x800ABEF4), lo pide la selección que sigue a la 1.ª ronda del modo 20 de
     * SCON4 en el port real (sg4_modo20.pad, hacia el frame 16 220): quita la entrada k de la lista de palabras del script
     * en a (lista[k] = -1 y, si k < n - 1 con signo, corre las n - 1 - k siguientes una posición: lista[i] = lista[i + 1],
     * lista[i + 1] = -1) y resta 1 al contador (tabla del script en b) de cada una que quede ≥ 0. Operandos a, k, n, b con
     * TCGRead, en ese orden; las direcciones y la cuenta en 32 bits, como el asm (slwi/add, mtctr + bdnz); sigue en pc + 5 */
    case 0x18: {
        s32 a = RD(1);
        s32 k = RD(2);
        s32 n = RD(3);
        s32 b = RD(4);
        u32 l = fn_800B0310(seq, a);
        u32 t = fn_800B0310(seq, b);
        u32 e = l + ((u32)k << 2);
        u32 cnt = (u32)(n - 1) - (u32)k;

        DP(gs32, e)->v = -1;
        if (k < n - 1) {
            do {
                s32 x;

                DP(gs32, e)->v = DP(gs32, e + 4u)->v;
                DP(gs32, e + 4u)->v = -1;
                x = DP(gs32, e)->v;
                if (x >= 0) DP(gu32, t + ((u32)x << 2))->v -= 1u;
                e += 4u;
            } while (--cnt != 0);
        }
        pc += 5;
        break;
    }
    /* RKO (29/10/26 11:26) — T5.77 (P3): los 34 subopcodes de 0x61 que aparecen en algún .seq (seq_scan.py), escritos
     * desde el asm. Primero los que congelaban el port en los modos: 3C (振動 en las opciones), 63 (entrar en ランキング),
     * 3D, 2C, 4C, 49, 48 (opciones, ranking, tarjeta) y 0A 1E 1F 20 21 24 26 30 82 83 (サバイバル y ネームエントリー);
     * después 04 0B 14 22 23 25 2F 5C 5D 69 6D 6E 70 85 86 A0 A1. «Jugador k humano» = la palabra s16 de +6 de su bloque
     * de 0x2BC B en GameCfg+0x14C vale 2 (GameCfg+0x152 el 0, +0x40E el 1). */
    case 0x04: { /* 0x800AB828: script + palabra en línea → fn_800D9F68(…, búfer, 1) y fn_800D9C5C(búfer, 1); el búfer es
                  * de la pila del asm (r1+0xB0, hasta 0x628: 0x578 B) */
        u8 buf[0x578];

        fn_800D9F68(fn_800B0310(seq, (s32)SEQ_W(pc + 1)), buf, 1);
        fn_800D9C5C(buf, 1);
        pc += 2;
        break;
    }
    case 0x0A: { /* 0x800AB9D0: registro b (0x30 B) de la tabla de lbl_80277310 y celda a de entrada de texto (tipo 0x72):
                  * modo m = 0/1/2 (otro = 0) → (+0, +8) = (0x8F, 0), (0x88, 6), (0x82, 3); posición (x, y) */
        s32 a = RD(1), b = RD(2), x = RD(3), y = RD(4), e = RD(5), f = RD(6), g = RD(7), h = RD(8), m = RD(9);
        u32 rec = lbl_80277310.v + (u32)b * 0x30;

        G61W(rec + 0x4) = (u32)RD(10);
        if (m == 0) {
            G61W(rec) = 0x8F;
            DP(gu16, rec + 0x8)->v = 0;
        } else if (m == 1) {
            G61W(rec) = 0x88;
            DP(gu16, rec + 0x8)->v = 6;
        } else if (m == 2) {
            G61W(rec) = 0x82;
            DP(gu16, rec + 0x8)->v = 3;
        } else {
            G61W(rec) = 0x8F;
            DP(gu16, rec + 0x8)->v = 0;
        }
        DP(gu16, rec + 0xA)->v = 0;
        G61W(rec + 0xC) = (u32)h;
        G61W(rec + 0x1C) = (u32)x;
        G61W(rec + 0x20) = (u32)y;
        G61W(rec + 0x24) = (u32)e;
        G61W(rec + 0x28) = (u32)f;
        G61W(rec + 0x10) = (u32)g;
        CELL(a)->unk14 = 0x72;
        CELL(a)->unkEC = b;
        CELL(a)->unk20 = 0x20;
        CELL(a)->x = (f32)x;
        CELL(a)->y = (f32)y;
        CELL(a)->unkA4 = 0;
        CELL(a)->unkC0 = -1;
        pc += 11;
        break;
    }
    case 0x0B: { /* 0x800ABB74: celda i: tipo t, +0xEC = script + palabra, bit 0x20 de unk20; r19 = p[2] · |p[1] − p[0]| */
        s32 t;
        u32 p, d, s;

        i = RD(1);
        t = RD(2);
        p = fn_800B0310(seq, RD(3));
        CELL(i)->unk14 = t;
        CELL(i)->unkEC = (s32)p;
        CELL(i)->unk20 |= 0x20;
        d = G61W(p + 4) - G61W(p);
        s = (u32)((s32)d >> 31);
        r->r[0x13] = (s32)(G61W(p + 8) * ((d ^ s) - s));
        pc += 4;
        break;
    }
    case 0x14: /* 0x800ABE84 */
        seq_init_choice(RD(1));
        pc += 2;
        break;
    case 0x1E: { /* 0x800ABF9C: fn_80056AC8(y, a, 5 bytes de las variables k…k+4, x); x, y y k detrás del operando */
        seqw* a;
        seqw* q;
        u8 b5[5];
        s32 x, y, k;

        q = SEQ_RegCMD1(seq, r, &a, pc);
        x = TCGRead((s32*)q);
        y = TCGRead((s32*)(q + 1));
        k = TCGRead2((s32*)(q + 2));
        b5[0] = (u8)VAR(k);
        b5[1] = (u8)VAR(k + 1);
        b5[2] = (u8)VAR(k + 2);
        b5[3] = (u8)VAR(k + 3);
        b5[4] = (u8)VAR(k + 4);
        fn_80056AC8(y, DP(void, SEQ_W(a)), b5, x);
        pc = q + 3;
        break;
    }
    case 0x1F: { /* 0x800AC02C: r19 = fn_80056D28(a, x) */
        seqw* a;
        seqw* q;

        q = SEQ_RegCMD1(seq, r, &a, pc);
        v = TCGRead((s32*)q);
        r->r[0x13] = fn_80056D28(DP(void, SEQ_W(a)), v);
        pc = q + 1;
        break;
    }
    case 0x20: /* 0x800AC064: el asm pasa el operando, que fn_80056540 no lee */
        RD(1);
        fn_80056540();
        pc += 2;
        break;
    case 0x21: /* 0x800AC078: var k = +0x64 del bloque del jugador 0 si es humano; si no, el del 1 */
        v = TCGRead2((s32*)(pc + 1));
        VAR(v) = CFG16S(0x152) == 2 ? CFG32(0x1B0) : CFG32(0x46C);
        pc += 2;
        break;
    case 0x22: { /* 0x800AC0AC: var k = +0x84 del humano (el 1 manda), como mucho 0x57E3F. Sin humano, el asm usa el r24 que
                  * deja el llamador (registro no volátil sin iniciar en este camino): el port toma 0, que es lo que ve el
                  * arnés de ppcdiff (no volátiles a cero) */
        s32 t = 0;

        v = TCGRead2((s32*)(pc + 1));
        if (CFG16S(0x152) == 2) t = CFG32(0x1D0);
        if (CFG16S(0x40E) == 2) t = CFG32(0x48C);
        if (t > 0x57E3F) t = 0x57E3F;
        VAR(v) = t;
        pc += 2;
        break;
    }
    case 0x23: { /* 0x800AC0FC: var k = +0x30 del humano (16 bits bajos del opcode = 0: el del 0 si lo es, si no el del 1;
                  * ≠ 0: la suma de los humanos) */
        s32 t;

        v = TCGRead2((s32*)(pc + 1));
        if ((SEQ_W(pc) & 0xFFFF) == 0) {
            t = CFG16S(0x152) == 2 ? CFG32(0x17C) : CFG32(0x438);
        } else {
            t = 0;
            if (CFG16S(0x152) == 2) t = CFG32(0x17C);
            if (CFG16S(0x40E) == 2) t = (s32)((u32)t + (u32)CFG32(0x438));
        }
        VAR(v) = t;
        pc += 2;
        break;
    }
    case 0x24: { /* 0x800AC168: var k = s16 de +0xA del humano (el 1 manda; ninguno: 0); los dos primeros operandos se leen
                  * y no se usan */
        s32 t = 0;

        RD(1);
        RD(2);
        v = TCGRead2((s32*)(pc + 3));
        if (CFG16S(0x152) == 2) t = CFG16S(0x156);
        if (CFG16S(0x40E) == 2) t = CFG16S(0x412);
        VAR(v) = t;
        pc += 4;
        break;
    }
    case 0x25: { /* 0x800AC1B4: fn_80056858(y, a, b, 5 bytes de las variables k1…, 5 de k2…, x) */
        seqw* a;
        seqw* b;
        seqw* q;
        u8 b1[5];
        u8 b2[5];
        s32 x, y, k1, k2;

        q = SEQ_RegCMD2(seq, r, &a, &b, pc);
        x = TCGRead((s32*)q);
        y = TCGRead((s32*)(q + 1));
        k1 = TCGRead2((s32*)(q + 2));
        k2 = TCGRead2((s32*)(q + 3));
        b1[0] = (u8)VAR(k1);
        b1[1] = (u8)VAR(k1 + 1);
        b1[2] = (u8)VAR(k1 + 2);
        b1[3] = (u8)VAR(k1 + 3);
        b1[4] = (u8)VAR(k1 + 4);
        b2[0] = (u8)VAR(k2);
        b2[1] = (u8)VAR(k2 + 1);
        b2[2] = (u8)VAR(k2 + 2);
        b2[3] = (u8)VAR(k2 + 3);
        b2[4] = (u8)VAR(k2 + 4);
        fn_80056858(y, DP(void, SEQ_W(a)), DP(void, SEQ_W(b)), b1, b2, x);
        pc = q + 4;
        break;
    }
    case 0x26: { /* 0x800AC290: var k = fn_800D5198(x) y fn_800575A0(var k), releída */
        s32 x = RD(1);

        v = TCGRead2((s32*)(pc + 2));
        VAR(v) = fn_800D5198(x);
        fn_800575A0(VAR(v));
        pc += 3;
        break;
    }
    case 0x2C: /* 0x800AC7C8: fn_800D4F64(var k, var k + 1) */
        v = TCGRead2((s32*)(pc + 1));
        fn_800D4F64((u32)VAR(v), (u32)VAR(v + 1));
        pc += 2;
        break;
    case 0x2F: { /* 0x800AC87C: var a, var b = s16 de +0xA de los jugadores 0 y 1 (los dos primeros operandos no se usan) */
        s32 b;

        RD(1);
        RD(2);
        v = TCGRead2((s32*)(pc + 3));
        b = TCGRead2((s32*)(pc + 4));
        VAR(v) = CFG16S(0x156);
        VAR(b) = CFG16S(0x412);
        pc += 5;
        break;
    }
    case 0x30: { /* 0x800AC8C8: var a, b, c = +0x98, +0x9C, +0xA0 del bloque del humano (el 1 manda). Sin humano, el asm
                  * lee a partir del r24 del llamador (sin iniciar en este camino): el port toma 0, como el arnés de
                  * ppcdiff, y DP aborta como fallaría la lectura */
        s32 b, c2;
        u32 base = 0;

        RD(1);
        RD(2);
        v = TCGRead2((s32*)(pc + 3));
        b = TCGRead2((s32*)(pc + 4));
        c2 = TCGRead2((s32*)(pc + 5));
        if (CFG16S(0x152) == 2) base = GADDR(&lbl_802261D8) + 0x14C;
        if (CFG16S(0x40E) == 2) base = GADDR(&lbl_802261D8) + 0x408;
        VAR(v) = (s32)G61W(base + 0x98);
        VAR(b) = (s32)G61W(base + 0x9C);
        VAR(c2) = (s32)G61W(base + 0xA0);
        pc += 6;
        break;
    }
    case 0x3C: { /* 0x800AC98C: vibración del mando i: marca (u16) de la partida a 0 y set_rumble(i, modo) */
        s32 m;

        i = RD(1);
        m = RD(2);
        DP(gu16, GADDR(lbl_802231E8) + ((u32)i << 1) + 0x1AA)->v = 0;
        set_rumble(i, m);
        pc += 3;
        break;
    }
    case 0x3D: { /* 0x800AC9CC: marca a 1 y PadRumbleAdd(i, tipo, duración) */
        s32 k, d;

        i = RD(1);
        k = RD(2);
        d = RD(3);
        DP(gu16, GADDR(lbl_802231E8) + ((u32)i << 1) + 0x1AA)->v = 1;
        PadRumbleAdd(i, k, d);
        pc += 4;
        break;
    }
    case 0x48: /* 0x800ACB08: +0x20 de los datos guardados = x */
        DP(gs32, GADDR(lbl_80224B58) + 0x20)->v = RD(1);
        pc += 2;
        break;
    case 0x49: /* 0x800ACB24: var k = +0x20 de los datos guardados */
        v = TCGRead2((s32*)(pc + 1));
        VAR(v) = DP(gs32, GADDR(lbl_80224B58) + 0x20)->v;
        pc += 2;
        break;
    case 0x4C: /* 0x800ACBDC: r19 = fn_800907BC(x) */
        r->r[0x13] = (s32)fn_800907BC((u32)RD(1));
        pc += 2;
        break;
    case 0x5C: { /* 0x800AD214: var a, b = s16 de +0xA y +0xC del bloque del jugador j */
        s32 j = RD(1);
        s32 b;
        u32 p;

        v = TCGRead2((s32*)(pc + 2));
        b = TCGRead2((s32*)(pc + 3));
        p = GADDR(&lbl_802261D8) + (u32)j * 0x2BC + 0x14C;
        VAR(v) = DP(gs16, p + 0xA)->v;
        VAR(b) = DP(gs16, p + 0xC)->v;
        pc += 4;
        break;
    }
    case 0x5D: { /* 0x800AD270: var a, b = palabras +0x98 + 4n y +0xA4 + 4n del bloque del jugador j */
        s32 j = RD(1);
        s32 n = RD(2);
        s32 b;
        u32 p;

        v = TCGRead2((s32*)(pc + 3));
        b = TCGRead2((s32*)(pc + 4));
        p = GADDR(&lbl_802261D8) + (u32)j * 0x2BC + 0x14C + ((u32)n << 2);
        VAR(v) = (s32)G61W(p + 0x98);
        VAR(b) = (s32)G61W(p + 0xA4);
        pc += 5;
        break;
    }
    case 0x63: { /* 0x800AD2E0: máscaras de personajes elegibles (var a y a + 1) según los desbloqueos, y var b = cuántos */
        static const u32 g61_63[18][4] = { /* {desbloqueo (1 = get_chr_unlocked_1, 2 = _2), máscara, var (0 = a, 1 = a + 1), bit} */
            {2, 0x8, 0, 0x80000000}, {1, 0x20, 0, 0x10}, {1, 0x200000, 0, 0x08000000}, {1, 0x20000, 0, 0x00020000},
            {1, 0x80000000, 0, 0x20000000}, {1, 0x8000, 0, 0x04000000}, {1, 0x4, 0, 0x40}, {1, 0x40, 0, 0x20},
            {1, 0x400000, 0, 0x10000000}, {2, 0x10, 1, 0x4}, {1, 0x10000000, 0, 0x02000000}, {1, 0x80000, 0, 0x00010000},
            {1, 0x20000000, 0, 0x00800000}, {2, 0x80, 1, 0x20}, {1, 0x40000000, 0, 0x01000000}, {2, 0x100, 1, 0x40},
            {2, 0x20, 1, 0x8}, {2, 0x40, 1, 0x10},
        };
        s32 b;
        s32 n = 0x14;
        u32 j;

        v = TCGRead2((s32*)(pc + 1));
        b = TCGRead2((s32*)(pc + 2));
        VAR(v) = 0x7CFF8F;
        VAR(v + 1) = 3;
        if (get_chr_unlocked_2(0x4) != 0) { /* el primero pone la cuenta a 0x15 (no suma) */
            n = 0x15;
            VAR(v) |= 0x40000000;
        }
        for (j = 0; j < 18; j++) {
            u32 m = g61_63[j][0] == 1 ? get_chr_unlocked_1(g61_63[j][1]) : get_chr_unlocked_2(g61_63[j][1]);

            if (m != 0) {
                n++;
                VAR(v + (s32)g61_63[j][2]) |= (s32)g61_63[j][3];
            }
        }
        VAR(b) = n;
        pc += 3;
        break;
    }
    case 0x69: { /* 0x800ADB84: var k |= 1 << s (slw: 6 bits) */
        s32 s = TCGRead2((s32*)(pc + 1));

        v = TCGRead2((s32*)(pc + 2));
        VAR(v) |= (s32)PPC_SLW(1, (u32)s);
        pc += 3;
        break;
    }
    case 0x6D: { /* 0x800AE0D0: var k = var (base + get_random() % n) (divw con la semántica de Gekko) */
        s32 n = RD(1);
        s32 base = TCGRead2((s32*)(pc + 2));
        s32 rnd;

        v = TCGRead2((s32*)(pc + 3));
        rnd = (s32)get_random();
        VAR(v) = VAR(base + PPC_MODW(rnd, n));
        pc += 4;
        break;
    }
    case 0x6E: { /* 0x800AE124: buscar x entre n palabras desde la s: 16 bits bajos del opcode = 0, en las variables desde k
                  * (k + s…); = 1, en el script desde la palabra o; r21 = 1 si está y 0 si no (≥ 2: nada). Cuenta y
                  * comparación como el asm (mtctr n, cmpw s, s + n con signo); sigue en pc + 5 */
        switch (SEQ_W(pc) & 0xFFFF) {
        case 0: {
            s32 k = TCGRead2((s32*)(pc + 1));
            s32 s = RD(2);
            s32 n = RD(3);
            s32 x = RD(4);
            s32 e = (s32)((u32)s + (u32)n);
            u32 cnt = (u32)e - (u32)s;

            r->r[0x15] = 0;
            if (s < e) {
                do {
                    if (x == VAR(k + s)) {
                        r->r[0x15] = 1;
                        break;
                    }
                    s++;
                } while (--cnt != 0);
            }
            break;
        }
        case 1: {
            s32 o = RD(1);
            s32 s = RD(2);
            s32 n = RD(3);
            s32 x = RD(4);
            u32 p = fn_800B0310(seq, o);
            s32 e = (s32)((u32)s + (u32)n);
            u32 cnt = (u32)e - (u32)s;

            r->r[0x15] = 0;
            p += (u32)s << 2;
            if (s < e) {
                do {
                    if (x == (s32)G61W(p)) {
                        r->r[0x15] = 1;
                        break;
                    }
                    p += 4;
                } while (--cnt != 0);
            }
            break;
        }
        }
        pc += 5;
        break;
    }
    case 0x70: { /* 0x800AE444: máscaras de personajes del reproductor de sonido (var a y b) según los desbloqueos */
        static const u32 g61_70[17][3] = { /* {desbloqueo (1 o 2), máscara, var (0 = a, 1 = b) y bit} */
            {1, 0x4, 0x4}, {1, 0x40, 0x40}, {1, 0x20, 0x20}, {1, 0x200000, 0x200000}, {1, 0x400000, 0x400000},
            {1, 0x40000000, 0x40000000}, {1, 0x20000000, 0x20000000}, {1, 0x80000, 0x80000}, {2, 0x4, 0x4},
            {2, 0x8, 0x8}, {1, 0x80000000, 0x80000000}, {2, 0x80, 0x80}, {1, 0x10000000, 0x10000000}, {2, 0x10, 0x10},
            {2, 0x20, 0x20}, {2, 0x40, 0x40}, {2, 0x100, 0x100},
        };
        s32 b;
        u32 j;

        v = TCGRead2((s32*)(pc + 1));
        b = TCGRead2((s32*)(pc + 2));
        VAR(v) = 0x0F857F9A;
        VAR(b) = 3;
        for (j = 0; j < 17; j++) {
            if (g61_70[j][0] == 1) {
                if (get_chr_unlocked_1(g61_70[j][1]) != 0) VAR(v) |= (s32)g61_70[j][2];
            } else {
                if (get_chr_unlocked_2(g61_70[j][1]) != 0) VAR(b) |= (s32)g61_70[j][2];
            }
        }
        pc += 3;
        break;
    }
    case 0x82: /* 0x800AE6C4: tabla de lbl_80277310 = n registros de 0x30 B (sin liberar la anterior) */
        lbl_80277310.v = GADDR(F_LoadMalloc(lbl_80222BA8, (u32)RD(1) * 0x30));
        pc += 2;
        break;
    case 0x83: /* 0x800AE6E8: libera la tabla (sin poner el puntero a NULL) */
        pc += 1;
        if (lbl_80277310.v != 0) SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, lbl_80277310.v));
        break;
    case 0x85: /* 0x800AE748 */
        fn_800DA168(RD(1));
        pc += 2;
        break;
    case 0x86: /* 0x800AE75C */
        fn_800DA13C();
        pc += 1;
        break;
    case 0xA0: { /* 0x800AFA28: arrancar el hilo t en script + o (como 01/02-03 de SEQ_CmdSEQ2): pc, espera a 0 y pila al
                  * principio, salvo si lo que corre es su rutina o un manejador (16 bits altos de SG_TID en -4…-1); si
                  * corre el propio hilo t, sigue en el pc nuevo */
        s32 t = RD(1);
        u32 p = fn_800B0310(seq, RD(2));
        u32 R = (u32)seq->reg + (u32)t * 0x60;
        u32 tid, sp;
        s32 h;

        pc += 3;
        G61W(R + 0x58) = p;
        G61W(R) = 0;
        tid = G61W((u32)seq->reg + 0x4);
        h = (s32)tid >> 16;
        sp = ((u32)seq->nthreads - (u32)t) * (u32)seq->nstack * 4 + (u32)seq->stack;
        if (h < 0 && h >= -4) {
            if ((s32)(tid & 0xFFFF) != t) G61W(R + 0x5C) = sp;
        } else {
            G61W(R + 0x5C) = sp;
            if ((s32)(G61W((u32)seq->reg + 0x4) & 0xFFFF) == t) pc = DP(seqw, G61W((u32)seq->reg + (u32)t * 0x60 + 0x58));
        }
        break;
    }
    case 0xA1: /* 0x800AFAFC: parar el hilo t (pc = 0) */
        G61W((u32)seq->reg + (u32)RD(1) * 0x60 + 0x58) = 0;
        pc += 2;
        break;
    /* RKO (30/10/26 08:08) — T5.79 (P5): los 48 subopcodes con destino propio en jumptable_8020E610 que ningún .seq de las dos
     * ISO usa (tools/seq_scan.py: 0 palabras), escritos desde el asm (0x800AB854-0x800AFFDC; cmpver: igual en SG4JDA). Solo
     * los ve ppcdiff: ningún escenario llega a ellos. Comparaciones con signo (cmpw/cmpwi) e índices en u32, como el asm. */
    case 0x05: { /* 0x800AB854: como 04, con n registros (operando) en vez de 1; el búfer es de la pila del asm (r1+0x1C8, hasta
                  * 0x640: 0x478 B; fn_800D9F68 copia como mucho 10, pero fn_800D9C5C recorre n: con n > 10, la consola lee
                  * el marco del llamador y el port, la pila del host) */
        u8 buf[0x478];
        u32 p = fn_800B0310(seq, (s32)SEQ_W(pc + 1));
        s32 n = RD(2);

        fn_800D9F68(p, buf, n);
        fn_800D9C5C(buf, n);
        pc += 3;
        break;
    }
    case 0x09: /* 0x800AB994: celda i en uso → unkC = x */
        i = RD(1);
        if (CELL(i)->unk4 != -1) {
            v = RD(2);
            CELL(i)->unkC = v;
        }
        pc += 3;
        break;
    case 0x0E: { /* 0x800ABC18: var k = s8 de la tabla lbl_80210C30 en x (lbzx + extsb; el índice no se limita) */
        s32 k = TCGRead2((s32*)(pc + 1));
        s32 x = RD(2);

        VAR(k) = (s8)*DP(u8, GADDR(lbl_80210C30) + (u32)x);
        pc += 3;
        break;
    }
    case 0x11: { /* 0x800ABD0C: escala de la celda i: inicial x = y = unk98, final (a, a), frames 0 → b, bit 1 de unk20 (como 10,
                  * que pone los bits 2-3) */
        s32 a, b;

        i = RD(1);
        a = RD(2);
        b = RD(3);
        CELL(i)->unk88 = CELL(i)->unk98;
        CELL(i)->unk8C = CELL(i)->unk98;
        CELL(i)->unk90 = a;
        CELL(i)->unk94 = a;
        CELL(i)->unk78 = 0;
        CELL(i)->unk7C = 0;
        CELL(i)->unk80 = b;
        CELL(i)->unk84 = b;
        CELL(i)->unk20 &= ~0xC;
        CELL(i)->unk20 |= 0x2;
        pc += 4;
        break;
    }
    case 0x27: { /* 0x800AC2D0: var k…k+9 = un campo de los registros 0-9 de la tabla t de récords (t 2: +0x1C, 3: +0x14, 4:
                  * +0x10; otra t: nada, pero el asm da las 10 vueltas) */
        s32 t = RD(1);
        u32 o = (u32)TCGRead2((s32*)(pc + 2)) << 2;
        s32 j;

        for (j = 0; j < 10; j++, o += 4) {
            u32 w;

            if (t == 2) w = DP(gu32, G61REC(j, t) + 0x1Cu)->v;
            else if (t == 3) w = DP(gu32, G61REC(j, t) + 0x14u)->v;
            else if (t == 4) w = DP(gu32, G61REC(j, t) + 0x10u)->v;
            else continue;
            VARO(o) = w;
        }
        pc += 3;
        break;
    }
    case 0x28: { /* 0x800AC374: var b = fn_800D56C4(x, 7) (cuántas cifras) y var a…a+6 = las cifras decimales de x, de las
                  * unidades a los millones (división con signo de C: los mulhw del asm) */
        static const s32 p10[7] = {1, 10, 100, 1000, 10000, 100000, 1000000};
        s32 a = TCGRead2((s32*)(pc + 1));
        s32 b = TCGRead2((s32*)(pc + 2));
        s32 x = RD(3);
        s32 d;

        v = fn_800D56C4(x, 7);
        VAR(b) = v;
        for (d = 0; d < 7; d++) VAR((u32)a + (u32)d) = x / p10[d] % 10;
        pc += 4;
        break;
    }
    case 0x29: { /* 0x800AC53C: var k…k+3 = los 4 primeros bytes (s8) del registro i de la tabla t (el nombre) */
        s32 t = RD(1);
        s32 j = RD(2);
        s32 k = TCGRead2((s32*)(pc + 3));
        u32 q = G61REC(j, t);
        u32 n;

        for (n = 0; n < 4; n++) VAR((u32)k + n) = (s8)*DP(u8, q + n);
        pc += 4;
        break;
    }
    case 0x2A: { /* 0x800AC5C4: el tiempo (frames, +0x14) del registro i de la tabla t en cifras, desde var k: centésimas (2),
                  * 11, segundos (2), 10, minutos (2), de las unidades a las decenas; más de 99 minutos: 99'59"99 */
        s32 t = RD(1);
        s32 j = RD(2);
        s32 k = TCGRead2((s32*)(pc + 3));
        s32 T = DP(gs32, G61REC(j, t) + 0x14u)->v;
        s32 cs = T % 60 * 100 / 60;
        s32 sc = T / 60 % 60;
        s32 mn = T / 3600;
        u32 o = (u32)k << 2;

        if (mn > 99) {
            cs = 99;
            mn = 99;
            sc = 59;
        }
        VARO(o + 0x1C) = mn / 10;
        VARO(o + 0x18) = mn % 10;
        VARO(o + 0x14) = 10;
        VARO(o + 0x10) = sc / 10;
        VARO(o + 0xC) = sc % 10;
        VARO(o + 0x8) = 11;
        VARO(o + 0x4) = cs / 10;
        VARO(o) = cs % 10;
        pc += 4;
        break;
    }
    case 0x2B: { /* 0x800AC774: var a = fn_800D47BC(x) y var b = fn_800D47A4(x) */
        s32 x = RD(1);
        s32 a = TCGRead2((s32*)(pc + 2));
        s32 b = TCGRead2((s32*)(pc + 3));

        v = fn_800D47BC(x);
        VAR(a) = v;
        v = fn_800D47A4(x);
        VAR(b) = v;
        pc += 4;
        break;
    }
    case 0x2D: { /* 0x800AC7F0: var k = s16 +0x20 del registro i de la tabla t (el personaje) */
        s32 t = RD(1);
        s32 j = RD(2);
        s32 k = TCGRead2((s32*)(pc + 3));

        v = DP(gs16, G61REC(j, t) + 0x20u)->v;
        VAR(k) = v;
        pc += 4;
        break;
    }
    case 0x2E: { /* 0x800AC838: var k = fn_800D434C(a, b) (puesto) */
        s32 a = RD(1);
        s32 b = RD(2);
        s32 k = TCGRead2((s32*)(pc + 3));

        v = fn_800D434C(a, b);
        VAR(k) = v;
        pc += 4;
        break;
    }
    case 0x46: { /* 0x800ACA1C: fn_8001B780 con la DIRECCIÓN de una local que guarda GameCfg.chr[w] (w = palabra en línea; el asm
                  * pasa r1+8 y en r4 la palabra siguiente, que el callee no lee). El callee la toma por una ficha de jugador y lee
                  * +0x1C, +0xA y +0x98… de la pila del asm: restos sin iniciar. El port pasa un marco a cero del mismo tamaño
                  * (r1+8…r1+0x670): con +0x1C = 0, fn_8001B780 vuelve sin hacer nada. Ningún guion lo usa */
        gu32 loc[0x668 / 4];
        u32 j;

        for (j = 0; j < 0x668 / 4; j++) loc[j].v = 0;
        loc[0].v = (u32)CFG32(0x2220 + (SEQ_W(pc + 1) << 2));
        fn_8001B780((u8*)(void*)loc);
        pc += 3;
        break;
    }
    case 0x47: { /* 0x800ACA44: celda i en uso: movimiento 8 de unk1C en n frames desde (x, y) hasta (x, y − d) (d con signo:
                  * xoris + 0x4330000080000000) */
        s32 d, n;

        i = RD(1);
        d = RD(2);
        n = RD(3);
        if (CELL(i)->unk4 != -1) {
            f32 fd = (f32)d;

            CELL(i)->unk44 = CELL(i)->x;
            CELL(i)->unk48 = CELL(i)->y;
            CELL(i)->unk4C = CELL(i)->x;
            CELL(i)->unk50 = PPC_FSUBS(CELL(i)->y, fd);
            CELL(i)->unk2C = n;
            CELL(i)->unk28 = 0;
            CELL(i)->unk1C = 8;
        }
        pc += 4;
        break;
    }
    case 0x4A: { /* 0x800ACB4C: celda i de tipo especial t (unk14), unkEC = e, unkF0 = f y bit 0x20 de unk20. El asm no sale
                  * del caso: sigue con el código de 4B sobre la palabra siguiente (pc + 5) */
        s32 t, e, f;

        i = RD(1);
        t = RD(2);
        e = RD(3);
        f = RD(4);
        pc += 5;
        CELL(i)->unk14 = t;
        CELL(i)->unkEC = e;
        CELL(i)->unkF0 = f;
        CELL(i)->unk20 |= 0x20;
    }
        /* fallthrough */
    case 0x4B: /* 0x800ACBB8: var k = update_sound_mode() (k en i) */
        i = TCGRead2((s32*)(pc + 1));
        v = update_sound_mode();
        VAR(i) = v;
        pc += 2;
        break;
    case 0x4D: /* 0x800ACBF4 */
        pc += 1;
        call_HSD_PadRumbleRemoveAll();
        break;
    case 0x54: { /* 0x800ACEF8: r21 = 1 si alguna de las n palabras +0x98… del bloque del jugador a (< 12) vale x; si no, 0 */
        s32 a = RD(1);
        s32 n = RD(2);
        s32 x = RD(3);

        r->r[0x15] = 0;
        if (a < 0xC && n > 0) {
            u32 p = GADDR(&lbl_802261D8) + (u32)a * 0x2BC + 0x14C;
            u32 cnt = (u32)n;

            do {
                if (DP(gs32, p + 0x98)->v == x) {
                    r->r[0x15] = 1;
                    break;
                }
                p += 4;
            } while (--cnt != 0);
        }
        pc += 4;
        break;
    }
    case 0x55: { /* 0x800ACF70: como 54 con el tipo b (palabra +0x98 − 1 igual a b − 1 o emparejada, g61_par) y el bit 0 de su
                  * +0xA4 igual al de f */
        s32 a = RD(1);
        s32 n = RD(2);
        s32 b = RD(3);
        s32 f = RD(4);

        r->r[0x15] = 0;
        if (a < 0xC && n > 0) {
            u32 p = GADDR(&lbl_802261D8) + (u32)a * 0x2BC + 0x14C;
            s32 bm = (s32)((u32)b - 1u);
            u32 cnt = (u32)n;

            do {
                s32 w = (s32)(DP(gu32, p + 0x98)->v - 1u);

                if ((w == bm || g61_par(w, bm)) && (DP(gu32, p + 0xA4)->v & 1) == ((u32)f & 1)) {
                    r->r[0x15] = 1;
                    break;
                }
                p += 4;
            } while (--cnt != 0);
        }
        pc += 5;
        break;
    }
    case 0x56: /* 0x800AD05C: r21 = 1 si alguna de las n palabras desde GameCfg+0xE8 vale x */
    case 0x57: { /* 0x800AD0B4: ídem desde GameCfg+0xF4 */
        u32 p = GADDR(&lbl_802261D8) + (((SEQ_W(pc) >> 16) & 0xFF) == 0x56 ? 0xE8u : 0xF4u);
        s32 n = RD(1);
        s32 x = RD(2);

        r->r[0x15] = 0;
        if (n > 0) {
            u32 cnt = (u32)n;

            do {
                if (DP(gs32, p)->v == x) {
                    r->r[0x15] = 1;
                    break;
                }
                p += 4;
            } while (--cnt != 0);
        }
        pc += 3;
        break;
    }
    case 0x65: { /* 0x800AD9D4: var k = var (b + get_random() % n) (divw con la semántica de Gekko; cd->tex leído una vez) */
        s32 n = RD(1);
        s32 b = TCGRead2((s32*)(pc + 2));
        s32 k = TCGRead2((s32*)(pc + 3));
        s32 rnd = (s32)get_random();
        u32 tex = (u32)cd->tex;

        DP(gs32, tex + ((u32)k << 2))->v = DP(gs32, tex + (((u32)b + (u32)PPC_MODW(rnd, n)) << 2))->v;
        pc += 4;
        break;
    }
    case 0x66: { /* 0x800ADA28: var a… = los números de los bits puestos de la palabra +0x158 de la partida (máscara 0xE000B33B;
                  * en el modo 0x14, solo los 17 bits bajos) y var b = cuántos; el tercer operando se lee y no se usa */
        s32 a = TCGRead2((s32*)(pc + 1));
        s32 b = TCGRead2((s32*)(pc + 2));
        u32 m;
        s32 n = 0, k;

        RD(3);
        m = DP(gu32, GADDR(lbl_802231E8) + 0x158)->v;
        if (CFG32(0x14) == 0x14) m &= 0x1FFFF;
        m &= 0xE000B33B;
        for (k = 0; k < 32; k++) {
            if (m & 1) {
                VAR((u32)a + (u32)n) = k;
                n++;
            }
            m >>= 1;
        }
        VAR(b) = n;
        pc += 4;
        break;
    }
    case 0x6A: { /* 0x800ADBBC: var k &= ~(1 << s) (slw: 6 bits; cd->tex leído una vez) */
        s32 s = TCGRead2((s32*)(pc + 1));
        u32 tex, o;

        o = (u32)TCGRead2((s32*)(pc + 2)) << 2;
        tex = (u32)cd->tex;
        DP(gu32, tex + o)->v &= ~PPC_SLW(1, (u32)s);
        pc += 3;
        break;
    }
    case 0x6F: { /* 0x800AE240: var a… = 0, 1, 2… mientras los bits de la palabra +0x108 de la partida estén puestos desde el 0
                  * (24 como mucho); después, con el tercer operando = 0, uno más (el primer bit a 0) si van menos de 24, y si
                  * no, 24 + el número de cada bit puesto de los 8 altos de +0x13C; var b = cuántos */
        s32 a = TCGRead2((s32*)(pc + 1));
        s32 b = TCGRead2((s32*)(pc + 2));
        s32 f = TCGRead2((s32*)(pc + 3));
        u32 w = DP(gu32, GADDR(lbl_802231E8) + 0x108)->v;
        s32 k = 0, n = 0;

        while (k < 24 && (w & 1)) {
            VAR((u32)a + (u32)n) = k;
            n++;
            k++;
            w >>= 1;
        }
        if (f == 0) {
            if (k < 24) {
                VAR((u32)a + (u32)n) = k;
                n++;
            }
        } else {
            u32 h = DP(gu32, GADDR(lbl_802231E8) + 0x13C)->v >> 24;
            s32 j;

            for (j = 24; j < 32; j++) {
                if (h & 1) {
                    VAR((u32)a + (u32)n) = j;
                    n++;
                }
                h >>= 1;
            }
        }
        VAR(b) = n;
        pc += 4;
        break;
    }
    case 0x80: /* 0x800AE6A4 */
        fn_800D91F0();
        pc += 1;
        break;
    case 0x81: /* 0x800AE6B0: fn_800B0310 con la palabra en línea; el resultado no se usa */
        fn_800B0310(seq, (s32)SEQ_W(pc + 1));
        pc += 2;
        break;
    case 0x84: /* 0x800AE708: lee 7 operandos (de pc + 2 a pc + 8; el de pc + 3 con TCGRead2) que no usa y sigue en pc + 1 */
        RD(2);
        TCGRead2((s32*)(pc + 3));
        RD(4);
        RD(5);
        RD(6);
        RD(7);
        RD(8);
        pc += 1;
        break;
    case 0x87: { /* 0x800AE768: celda i ← entrada j (0x48 B) del bloque de lbl_80277308: unkA0 = su dirección y +0 de la entrada
                  * = x; con los 16 bits bajos del opcode = 1 (releído), unk64 de la celda = el float +0x24 de la entrada */
        s32 j, x;
        u32 o;

        i = RD(1);
        j = RD(2);
        x = RD(3);
        o = (u32)j * 0x48;
        CELL(i)->unkA0 = (s32)(lbl_80277308.v + o);
        G61W(lbl_80277308.v + o) = (u32)x;
        if ((SEQ_W(pc) & 0xFFFF) == 1) CELL(i)->unk64 = DP(gf32, lbl_80277308.v + o + 0x24)->v;
        pc += 4;
        break;
    }
    case 0x88: { /* 0x800AE7E0: la entrada de la celda i (unkA0) toma su registro de récords (fila unkEC) según los bits de su
                  * +0: 0x10000 tabla 2 (+0x1C), 0x20000 tabla 5 (+0x1C), 0x40000 tabla 4 (+0x10), 0x80000 nada, 0x100000
                  * tabla 3 (+0x14): +0x14 = ese valor, +9 = byte bajo del s16 +0x20, +8 = la fila; después +4 = +0 y +0 = 0.
                  * El segundo operando se lee y no se usa */
        u32 p, w;
        s32 e, t = 0, off = 0;

        i = RD(1);
        RD(2);
        p = (u32)CELL(i)->unkA0;
        e = CELL(i)->unkEC;
        w = G61W(p);
        if (w & 0x10000) {
            t = 2;
            off = 0x1C;
        } else if (w & 0x20000) {
            t = 5;
            off = 0x1C;
        } else if (w & 0x40000) {
            t = 4;
            off = 0x10;
        } else if (!(w & 0x80000) && (w & 0x100000)) {
            t = 3;
            off = 0x14;
        }
        if (t != 0) {
            u32 q = G61REC(e, t);

            G61W(p + 0x14) = G61W(q + (u32)off);
            *DP(u8, p + 9) = (u8)DP(gs16, q + 0x20)->v;
            *DP(u8, p + 8) = (u8)e;
        }
        G61W(p + 4) = G61W(p);
        G61W(p) = 0;
        pc += 3;
        break;
    }
    case 0x89: { /* 0x800AE8D8: palabra +0 de la entrada de la celda i (unkA0) según los 16 bits bajos del opcode (releído): 0 = x,
                  * 1 |= x, 2 &= ~x; otro, nada */
        u32 x, p;

        i = RD(1);
        x = (u32)RD(2);
        p = (u32)CELL(i)->unkA0;
        switch (SEQ_W(pc) & 0xFFFF) {
        case 0:
            G61W(p) = x;
            break;
        case 1:
            G61W(p) |= x;
            break;
        case 2:
            G61W(p) &= ~x;
            break;
        }
        pc += 3;
        break;
    }
    case 0x8A: { /* 0x800AE954: var k = fctiwz del float +0x24 de la entrada de la celda i (unkA0) */
        s32 k;

        i = RD(1);
        k = TCGRead2((s32*)(pc + 2));
        v = PPC_FCTIWZ(DP(gf32, (u32)CELL(i)->unkA0 + 0x24)->v);
        VAR(k) = v;
        pc += 3;
        break;
    }
    case 0x8E: { /* 0x800AEA88: x = var (c + a); cuenta las j < n (j ≠ a y con el bit 1 << (j + 4) de m) con var (c + j) = x:
                  * si son n − 1 (y no 0), var b = x y r21 = 1; si no, r21 = 0 (cd->tex leído una vez) */
        s32 a = RD(1);
        s32 b = TCGRead2((s32*)(pc + 2));
        s32 c0 = TCGRead2((s32*)(pc + 3));
        u32 m = (u32)RD(4);
        s32 n = RD(5);
        u32 tex = (u32)cd->tex;
        s32 x = DP(gs32, tex + (((u32)c0 + (u32)a) << 2))->v;
        s32 cnt = 0, j;

        for (j = 0; j < n; j++) {
            if (a != j && (m & PPC_SLW(1, (u32)j + 4)) && x == DP(gs32, tex + (((u32)c0 + (u32)j) << 2))->v) cnt++;
        }
        if (cnt != 0 && cnt == (s32)((u32)n - 1u)) {
            DP(gs32, tex + ((u32)b << 2))->v = x;
            r->r[0x15] = 1;
        } else {
            r->r[0x15] = 0;
        }
        pc += 6;
        break;
    }
    case 0x90: { /* 0x800AEBF8: c0 = var ka − 1 y v = var kb (leídas una vez). Dos pasadas, con el bit 0x10 de f contra (c1 =
                  * op4 − 1, x1 = op5) y con el 0x20 contra (c2 = op6 − 1, x2 = op7): en los modos 0x17 y 3 con c0 = c, o con
                  * c0 = c = 2, r21 = 0 y fin; con c0 = c (o emparejados, g61_par): si c0 y c2 (las dos pasadas miran c2) son
                  * 6/6, 8/8 o 0/0 y el bit 0 de v es el de x, var kb = (v + 1) & 1 (+ 2 si v no es 0 ni 1); si no, con v = x,
                  * var kb = (v + 1) & 1; en los dos casos r21 = 1. r21 empieza en 1 */
        s32 f = RD(1);
        s32 c1 = (s32)((u32)RD(4) - 1u);
        s32 x1 = RD(5);
        s32 c2 = (s32)((u32)RD(6) - 1u);
        s32 x2 = RD(7);
        s32 ka = TCGRead2((s32*)(pc + 2));
        s32 kb = TCGRead2((s32*)(pc + 3));
        u32 tex = (u32)cd->tex;
        s32 c0 = (s32)(DP(gu32, tex + ((u32)ka << 2))->v - 1u);
        s32 vb = DP(gs32, tex + ((u32)kb << 2))->v;
        s32 ps;

        r->r[0x15] = 1;
        for (ps = 0; ps < 2; ps++) {
            s32 cc = ps == 0 ? c1 : c2;
            s32 x = ps == 0 ? x1 : x2;
            s32 md;

            if (!(f & (ps == 0 ? 0x10 : 0x20))) continue;
            md = CFG32(0x14);
            if (((md == 0x17 || md == 3) && c0 == cc) || (c0 == 2 && cc == 2)) {
                r->r[0x15] = 0;
                break;
            }
            if (c0 != cc && !g61_par(c0, cc)) continue;
            if ((c0 == 6 && c2 == 6) || (c0 == 8 && c2 == 8) || (c0 == 0 && c2 == 0)) {
                if (((u32)vb & 1) == ((u32)x & 1)) {
                    VAR(kb) = (vb == 0 || vb == 1) ? (s32)(((u32)vb + 1u) & 1) : (s32)(((u32)vb + 1u) & 1) + 2;
                    r->r[0x15] = 1;
                }
            } else if (vb == x) {
                VAR(kb) = (s32)(((u32)vb + 1u) & 1);
                r->r[0x15] = 1;
            }
        }
        pc += 8;
        break;
    }
    case 0x91: { /* 0x800AEEE0: c0 = var ka − 1 y v = var kb; c[j] = var (op4…op7) − 1, x[j] = op8…op11 (j = 0-3), cada uno con
                  * el bit 0x10 << j de f. r21 = 1 si algún c[j] con su bit vale c0; si ninguno, el primer c[j] emparejado con
                  * c0 (g61_par) cuyo x[j] = v deja var kb = (v + 1) & 1 (r21 = 0) */
        s32 f = RD(1);
        s32 kc[4];
        s32 cv[4], x[4];
        s32 ka, kb, c0, vb, j;
        u32 tex;

        kc[0] = TCGRead2((s32*)(pc + 4));
        kc[1] = TCGRead2((s32*)(pc + 5));
        kc[2] = TCGRead2((s32*)(pc + 6));
        kc[3] = TCGRead2((s32*)(pc + 7));
        tex = (u32)cd->tex;
        for (j = 0; j < 4; j++) cv[j] = (s32)(DP(gu32, tex + ((u32)kc[j] << 2))->v - 1u);
        for (j = 0; j < 4; j++) x[j] = RD(8 + j);
        ka = TCGRead2((s32*)(pc + 2));
        kb = TCGRead2((s32*)(pc + 3));
        tex = (u32)cd->tex;
        c0 = (s32)(DP(gu32, tex + ((u32)ka << 2))->v - 1u);
        vb = DP(gs32, tex + ((u32)kb << 2))->v;
        r->r[0x15] = 0;
        for (j = 0; j < 4; j++) {
            if ((f & (0x10 << j)) && c0 == cv[j]) {
                r->r[0x15] = 1;
                break;
            }
        }
        if (r->r[0x15] == 0) {
            for (j = 0; j < 4; j++) {
                if ((f & (0x10 << j)) && g61_par(c0, cv[j]) && vb == x[j]) {
                    VAR(kb) = (s32)(((u32)vb + 1u) & 1);
                    r->r[0x15] = 0;
                    break;
                }
            }
        }
        pc += 12;
        break;
    }
    case 0x92: { /* 0x800AF210: con el bit 0x40000000 de GameCfg+0x8, los tres primeros tipos (−1) de los
                  * equipos A (GameCfg+0x1E4 con el bit 0x100 del operando, si no +0xE8) y B (+0x4A0 con 0x200, si no +0xE8)
                  * frente a los tres pares de lbl_80201DC0: si uno coincide con ≥ 1 de A y ≥ 2 de B (o ≥ 2 y ≥ 1), las tres
                  * palabras de detrás de A (+0xC) = 0 y las de B = 1, y se acaba. Sin el bit, pc + 2 sin leer el operando */
        u32 t[6];
        u32 A, B, C, D;
        s32 f, k, j;

        for (k = 0; k < 6; k++) t[k] = DP(gu32, GADDR(lbl_80201DC0) + (u32)k * 4)->v;
        if (CFG32(0x8) & 0x40000000) {
            f = RD(1);
            if (f & 0x100) {
                A = GADDR(&lbl_802261D8) + 0x1E4;
                B = GADDR(&lbl_802261D8) + 0x1F0;
            } else {
                A = GADDR(&lbl_802261D8) + 0xE8;
                B = GADDR(&lbl_802261D8) + 0xF4;
            }
            if (f & 0x200) {
                C = GADDR(&lbl_802261D8) + 0x4A0;
                D = GADDR(&lbl_802261D8) + 0x4AC;
            } else {
                C = GADDR(&lbl_802261D8) + 0xE8;
                D = GADDR(&lbl_802261D8) + 0xF4;
            }
            for (k = 0; k < 3; k++) {
                s32 n1 = 0, n2 = 0;

                for (j = 0; j < 3; j++) {
                    s32 a = (s32)(DP(gu32, A + (u32)j * 4)->v - 1u);
                    s32 b = (s32)(DP(gu32, C + (u32)j * 4)->v - 1u);

                    if (a == (s32)t[2 * k] || a == (s32)t[2 * k + 1]) n1++;
                    if (b == (s32)t[2 * k] || b == (s32)t[2 * k + 1]) n2++;
                }
                if ((n1 >= 1 && n2 >= 2) || (n1 >= 2 && n2 >= 1)) {
                    G61W(B) = 0;
                    G61W(B + 4) = 0;
                    G61W(B + 8) = 0;
                    G61W(D) = 1;
                    G61W(D + 4) = 1;
                    G61W(D + 8) = 1;
                    break;
                }
            }
        }
        pc += 2;
        break;
    }
    case 0x93: /* 0x800AF398: espera: si el mando p (bloque de 0x40 B de lbl_80222EB0) no tiene en +0x28 ningún bit de 0x1300,
                * var k − 1 y, mientras quede > 0, cede (NULL); si los tiene, o al llegar a 0, sigue en pc + 3 */
    case 0x94: /* 0x800AF404: ídem si los mandos 0 y 1 (+0x28 y +0x68) no tienen ningún bit de m */
    case 0x96: /* 0x800AF4C0: ídem si el mando 0 (+0x28) no tiene ningún bit de m */
    case 0x97: /* 0x800AF524: ídem con el mando combinado (lbl_80222E70+0x28) y cediendo mientras quede ≥ 0 */
    case 0x98: /* 0x800AF588: igual que 94 */
    case 0x9E: { /* 0x800AF77C: ídem si los cuatro mandos (+0x28, +0x68, +0xA8, +0xE8) no tienen ningún bit de m */
        u32 sub = (SEQ_W(pc) >> 16) & 0xFF;
        u32 pads = GADDR(lbl_80222EB0);
        s32 k = TCGRead2((s32*)(pc + 1));
        u32 m = (u32)RD(2);
        s32 pulsado;

        if (sub == 0x93) {
            pulsado = (DP(gu32, pads + (m << 6) + 0x28)->v & 0x1300) != 0;
        } else if (sub == 0x96) {
            pulsado = (DP(gu32, pads + 0x28)->v & m) != 0;
        } else if (sub == 0x97) {
            pulsado = (DP(gu32, GADDR(lbl_80222E70) + 0x28)->v & m) != 0;
        } else if (sub == 0x9E) {
            pulsado = (DP(gu32, pads + 0x28)->v & m) || (DP(gu32, pads + 0x68)->v & m) || (DP(gu32, pads + 0xA8)->v & m) ||
                      (DP(gu32, pads + 0xE8)->v & m);
        } else {
            pulsado = (DP(gu32, pads + 0x28)->v & m) || (DP(gu32, pads + 0x68)->v & m);
        }
        if (!pulsado) {
            u32 tex = (u32)cd->tex;

            DP(gu32, tex + ((u32)k << 2))->v -= 1u;
            v = VAR(k);
            if (sub == 0x97 ? v >= 0 : v > 0) {
                pc = NULL;
                break;
            }
        }
        pc += 3;
        break;
    }
    case 0x95: { /* 0x800AF474: r21 = 1 si el +0x24 del mando p (bloque de 0x40 B de lbl_80222EB0) tiene algún bit de m */
        s32 p = RD(1);
        u32 m = (u32)RD(2);

        r->r[0x15] = (DP(gu32, GADDR(lbl_80222EB0) + ((u32)p << 6) + 0x24)->v & m) ? 1 : 0;
        pc += 3;
        break;
    }
    case 0x9A: { /* 0x800AF620: var k = palabra +0x3FC del bloque de 0x2BC B del jugador j (GameCfg + j·0x2BC) */
        s32 j = RD(1);
        s32 k = TCGRead2((s32*)(pc + 2));

        VAR(k) = CFG32((u32)j * 0x2BC + 0x3FC);
        pc += 3;
        break;
    }
    case 0x9B: { /* 0x800AF654: unk10 de la celda i = x; con f = 0 y el bit 0x200000 de unk10 puesto, lo conserva junto con los
                  * demás bits salvo 0x1F0000 (unk10 = x | 0x200000 | unk10 & 0xFFE0FFFF) */
        s32 x, f;

        i = RD(1);
        x = RD(2);
        f = RD(3);
        if (f == 0) {
            u32 w = (u32)CELL(i)->unk10;

            if (!(w & 0x200000)) CELL(i)->unk10 = x;
            else CELL(i)->unk10 = (s32)(((u32)x | 0x200000) | (w & 0xFFE0FFFF));
        } else {
            CELL(i)->unk10 = x;
        }
        pc += 4;
        break;
    }
    case 0x9C: { /* 0x800AF6C8: var k = palabra n = d + (+0x94) del bloque del jugador j: si es humano (s16 +6 = 2), +0x98 + 4n
                  * del bloque, y si no, GameCfg+0xE8 + 4n; con n ≥ 3 (con signo), −1 */
        s32 j = RD(1);
        s32 d = RD(2);
        s32 k = TCGRead2((s32*)(pc + 3));
        u32 blk = GADDR(&lbl_802261D8) + (u32)j * 0x2BC + 0x14C;
        s32 h = DP(gs16, blk + 6)->v;
        s32 n = (s32)((u32)d + DP(gu32, blk + 0x94)->v);

        if (n >= 3) v = -1;
        else if (h == 2) v = DP(gs32, blk + ((u32)n << 2) + 0x98)->v;
        else v = CFG32(((u32)n << 2) + 0xE8);
        VAR(k) = v;
        pc += 4;
        break;
    }
    case 0xCC: { /* 0x800AFF14: fn_800E21BC(k, a, b, c, n) (reparte n entradas de lbl_80277308 en una elipse) */
        s32 k = RD(1);
        s32 a = RD(2);
        s32 b = RD(3);
        s32 c3 = RD(4);

        fn_800E21BC(k, a, b, c3, RD(5));
        pc += 6;
        break;
    }
    case 0xCD: /* 0x800AFF6C: fn_800E1FB4(i) (matriz de la entrada i de lbl_80277318) */
        fn_800E1FB4(RD(1));
        pc += 2;
        break;
    case 0xCE: { /* 0x800AFF80: fecha y hora (OSTicksToCalendarTime de OSGetTime) en 7 palabras del script desde la palabra en
                  * línea: año, mes (1-12), día, día de la semana, hora, minuto, segundo. El OSCalendarTime va en la pila del asm
                  * (r1+0x88). RKO (04/11/26 20:38) — T5.80 (R): OSTicksToCalendarTime ya tiene C (port/src/os/gos.c): la fecha virtual
                  * 01/01/2000 00:00:00 más el tiempo de juego. Las dos por GFNCALL (ver G61_OSGETTIME) */
        gs32 ct[10]; /* sec, min, hour, mday, mon, year, wday, yday, msec, usec */
        u32 p = fn_800B0310(seq, (s32)SEQ_W(pc + 1));
        s64 t;
        s32 j;

        for (j = 0; j < 10; j++) ct[j].v = 0;
        t = GFNCALL(s64 (*)(void), G61_OSGETTIME)();
        GFNCALL(void (*)(s64, void*), G61_OSTICKSTOCAL)(t, (void*)ct);
        G61W(p) = (u32)ct[5].v;
        G61W(p + 4) = (u32)ct[4].v + 1u;
        G61W(p + 8) = (u32)ct[3].v;
        G61W(p + 0xC) = (u32)ct[6].v;
        G61W(p + 0x10) = (u32)ct[2].v;
        G61W(p + 0x14) = (u32)ct[1].v;
        G61W(p + 0x18) = (u32)ct[0].v;
        pc += 2;
        break;
    }
    default:
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}
#endif
EXTERN_C_END
