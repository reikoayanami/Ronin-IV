/* RKO (27/09/26 12:05) — T5.21: game/seq9.c = trozo de seq.c (0x800BA19C-0x800BBA48, G4NJDA): grupos de opcodes 0x20,
 * 0x1F, 0x1E y 0x1D. En el DOL, su asm original; en el port, C de los grupos que pidió la frontera (0x1D entero:
 * escenario/personajes del menú, fn_8002Cxxx-fn_8003409C). C++ en el DOL (nombres C en el mapa). */
#include "game/seq.h"

EXTERN_C_BEGIN
#if defined(__MWERKS__)
extern u8 jumptable_8020F3DC[];
extern u8 jumptable_8020F4E8[];
extern u8 jumptable_8020F518[];
extern u8 jumptable_8020F544[];
extern u8 lbl_802261C8[0x10];
extern u8 lbl_802261D8[0x2328];
extern gf64 lbl_802797A8;
extern gf32 lbl_802797B0;
extern gf32 lbl_802797B4;
extern gf64 lbl_80279838;
extern gf32 lbl_80279884;
extern gf64 lbl_80279888;
/* destinos de los `bl` del asm (declarados solo para MWCC) */
void fn_8003409C();
void fn_8002C930();
void fn_8002E638();
void fn_8002E614();
void fn_8002D648();
void fn_8002E2E8();
void fn_8002E530();
void fn_8002E528();
void fn_8002D460();
void fn_8002D458();
void fn_8002DA08();
void fn_8002D6C4();
void fn_8004E9F0();
void fn_8004D2E8();
void fn_8005CEAC();
void fn_8004DB7C();
void fn_8004DE14();
void fn_8004D13C();
void fn_8004CFFC();
void fn_8004D098();
void fn_800376B0();
void fn_8003741C();
void fn_80034CAC();
void fn_80035964();
void fn_800360EC();
void fn_80035A44();
void fn_8003779C();
void fn_800349D8();
void fn_80037414();
void fn_800359BC();
void fn_800348E0();
void fn_800E2FAC();
void chr_init();
void fn_80055388();
void chr_update();
void chr_update_2();
void fn_80054E84();
void fn_80054AE4();
void fn_80054AE0();
void fn_80053AC8();
void debug_print_group();
void fn_80053484();
void fn_80053260();
void set_foe_chr_p();
void game_display_touch_update();
void damage_rumble_if_not_cpu();
void fn_8005312C();
void fn_800530E0();
void fn_80053070();
void fn_80051D94();
void fn_8005086C();
void fn_8005058C();
void fn_8005079C();
void fn_800504C4();
void fn_8004F2D8();
void fn_8004F71C();
void fn_8004F6EC();
void fn_800517CC();
void fn_8002B6D8();
void fn_80052CF4();
void fn_800503EC();
void fn_80050314();
void fn_8004FCDC();
void fn_8004FB10();
void fn_8004F7E0();
void fn_8004F64C();
void fn_8009FD8C();
void fn_8004F550();
void fn_8004F570();
void fn_8010C4E8();
void fn_800500D4();
void fn_8004FD24();
void fn_8004FEFC();
void damage_multiplier();
void fn_800E33D8();
void fn_8004F0D0();
void fn_8005114C();
void fn_80050B64();
void fn_80050AE0();
void fn_800502D8();
void fn_800502AC();
void fn_8009FC68();
asm seqw* seq_opcode_group_20(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stw r31, 0x4c(r1)
    mr r31, r4
    stw r30, 0x48(r1)
    mr r30, r5
    stw r29, 0x44(r1)
    mr r29, r3
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0x42
    bgt lbl_800BB318
    lis r5, jumptable_8020F3DC@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020F3DC@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r4, 0x14(r1)
    mr r30, r3
    lwz r5, 0x18(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl chr_init
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r4, 0x14(r1)
    mr r30, r3
    lwz r5, 0x18(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80055388
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r4, 0x14(r1)
    mr r30, r3
    lwz r5, 0x18(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl chr_update
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r4, 0x14(r1)
    mr r30, r3
    lwz r5, 0x18(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl chr_update_2
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r4, 0x14(r1)
    mr r30, r3
    lwz r5, 0x18(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80054E84
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r4, 0x14(r1)
    mr r30, r3
    lwz r5, 0x18(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80054AE4
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r4, 0x14(r1)
    mr r30, r3
    lwz r5, 0x18(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80054AE0
    b lbl_800BB318
    mr r6, r30
    addi r5, r1, 0x18
    bl SEQ_RegCMD1
    lwz r4, 0x18(r1)
    mr r30, r3
    lwz r3, 0x0(r4)
    bl fn_80053AC8
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r4, 0x14(r1)
    mr r30, r3
    lwz r5, 0x18(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl debug_print_group
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r4, 0x14(r1)
    mr r30, r3
    lwz r5, 0x18(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80053484
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r4, 0x14(r1)
    mr r30, r3
    lwz r5, 0x18(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80053260
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r4, 0x14(r1)
    mr r30, r3
    lwz r5, 0x18(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl set_foe_chr_p
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r4, 0x14(r1)
    mr r30, r3
    lwz r5, 0x18(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl game_display_touch_update
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    mr r30, r3
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    mr r30, r3
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r4, 0x14(r1)
    addi r30, r3, 0x4
    lwz r6, 0x14(r29)
    lwz r5, 0x18(r1)
    lwz r0, 0x0(r4)
    lwz r6, 0x5c(r6)
    lwz r4, 0x0(r3)
    slwi r0, r0, 2
    lwz r3, 0x0(r5)
    add r4, r6, r4
    add r3, r3, r0
    stw r4, 0x8b8(r3)
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r5, 0x14(r1)
    mr r30, r3
    lwz r4, 0x18(r1)
    lwz r0, 0x0(r5)
    lwz r3, 0x0(r4)
    slwi r0, r0, 8
    stw r0, 0x8c8(r3)
    b lbl_800BB318
    mr r6, r30
    addi r5, r1, 0x18
    bl SEQ_RegCMD1
    lwz r4, 0x18(r1)
    mr r30, r3
    lwz r5, 0x0(r4)
    lwz r0, 0x150(r5)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_800BA4F8
    li r30, 0x0
    b lbl_800BB318
lbl_800BA4F8:
    lwz r0, 0x868(r5)
    cmpwi r0, 0x0
    beq lbl_800BA50C
    li r30, 0x0
    b lbl_800BB318
lbl_800BA50C:
    lwz r0, 0x86c(r5)
    cmpwi r0, 0x0
    bgt lbl_800BA540
    lwz r4, 0x8c8(r5)
    srawi r0, r4, 8
    addze. r0, r0
    ble lbl_800BB318
    lwz r3, 0x14(r29)
    li r30, 0x0
    lwz r0, 0x2c(r3)
    subf r0, r0, r4
    stw r0, 0x8c8(r5)
    b lbl_800BB318
lbl_800BA540:
    li r30, 0x0
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r4, 0x14(r1)
    mr r30, r3
    lwz r6, 0x18(r1)
    lwz r5, 0x0(r4)
    li r4, 0x0
    lwz r3, 0x0(r6)
    bl damage_rumble_if_not_cpu
    b lbl_800BB318
    mr r6, r30
    addi r5, r1, 0x18
    bl SEQ_RegCMD1
    lwz r4, 0x18(r1)
    mr r0, r3
    lis r5, lbl_802261C8@ha
    lwz r3, lbl_802261C8@l(r5)
    mr r30, r0
    lwz r4, 0x0(r4)
    bl fn_8005312C
    lwz r4, 0x18(r1)
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0x4(r3)
    lwz r4, 0x0(r4)
    bl fn_8005312C
    lwz r4, 0x18(r1)
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0x8(r3)
    lwz r4, 0x0(r4)
    bl fn_8005312C
    lwz r4, 0x18(r1)
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0xc(r3)
    lwz r4, 0x0(r4)
    bl fn_8005312C
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r4, 0x18(r1)
    mr r0, r3
    lwz r5, 0x14(r1)
    lis r6, lbl_802261C8@ha
    lwz r3, lbl_802261C8@l(r6)
    mr r30, r0
    lwz r4, 0x0(r4)
    lwz r5, 0x0(r5)
    bl fn_800530E0
    lwz r4, 0x18(r1)
    lis r3, lbl_802261C8@ha
    lwz r5, 0x14(r1)
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0x4(r3)
    lwz r4, 0x0(r4)
    lwz r5, 0x0(r5)
    bl fn_800530E0
    lwz r4, 0x18(r1)
    lis r3, lbl_802261C8@ha
    lwz r5, 0x14(r1)
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0x8(r3)
    lwz r4, 0x0(r4)
    lwz r5, 0x0(r5)
    bl fn_800530E0
    lwz r4, 0x18(r1)
    lis r3, lbl_802261C8@ha
    lwz r5, 0x14(r1)
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0xc(r3)
    lwz r4, 0x0(r4)
    lwz r5, 0x0(r5)
    bl fn_800530E0
    b lbl_800BB318
    mr r6, r30
    addi r5, r1, 0x18
    bl SEQ_RegCMD1
    lwz r4, 0x18(r1)
    mr r30, r3
    lwz r3, 0x0(r4)
    lwz r3, 0x974(r3)
    lwz r3, 0x4(r3)
    cmplwi r3, 0x0
    bne lbl_800BA6BC
    li r0, 0x0
    stw r0, 0x4c(r31)
    stw r0, 0x54(r31)
    b lbl_800BB318
lbl_800BA6BC:
    lwz r0, 0x0(r3)
    stw r0, 0x4c(r31)
    stw r0, 0x54(r31)
    b lbl_800BB318
    mr r6, r30
    addi r5, r1, 0x18
    bl SEQ_RegCMD1
    lwz r4, 0x18(r1)
    mr r30, r3
    lwz r3, 0x0(r4)
    lwz r3, 0x974(r3)
    lwz r3, 0x8(r3)
    cmplwi r3, 0x0
    bne lbl_800BA704
    li r0, 0x0
    stw r0, 0x4c(r31)
    stw r0, 0x54(r31)
    b lbl_800BB318
lbl_800BA704:
    lwz r0, 0x0(r3)
    stw r0, 0x4c(r31)
    stw r0, 0x54(r31)
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r5, 0x14(r1)
    mr r30, r3
    lwz r4, 0x18(r1)
    lwz r0, 0x0(r5)
    lwz r3, 0x0(r4)
    stw r0, 0x988(r3)
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r5, 0x14(r1)
    mr r30, r3
    lwz r4, 0x18(r1)
    lwz r0, 0x0(r5)
    lwz r3, 0x0(r4)
    stw r0, 0x98c(r3)
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r5, 0x14(r1)
    mr r30, r3
    lwz r4, 0x18(r1)
    lwz r0, 0x0(r5)
    lwz r3, 0x0(r4)
    stw r0, 0x998(r3)
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r5, 0x18(r1)
    li r4, 0x0
    mr r30, r3
    lwz r5, 0x0(r5)
    stw r4, 0x994(r5)
    lwz r3, 0x14(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x99c(r5)
    stw r4, 0x9a0(r5)
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r5, 0x14(r1)
    mr r30, r3
    lwz r4, 0x18(r1)
    lwz r0, 0x0(r5)
    lwz r3, 0x0(r4)
    stw r0, 0x9a4(r3)
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r5, 0x14(r1)
    mr r30, r3
    lwz r4, 0x18(r1)
    lwz r0, 0x0(r5)
    lwz r3, 0x0(r4)
    stw r0, 0x9a8(r3)
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r5, 0x14(r1)
    mr r30, r3
    lwz r4, 0x18(r1)
    lwz r0, 0x0(r5)
    lwz r3, 0x0(r4)
    stw r0, 0x9b4(r3)
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r5, 0x18(r1)
    li r4, 0x0
    mr r30, r3
    lwz r5, 0x0(r5)
    stw r4, 0x9b0(r5)
    lwz r3, 0x14(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x9b8(r5)
    stw r4, 0x9bc(r5)
    b lbl_800BB318
    mr r6, r30
    addi r5, r1, 0x18
    bl SEQ_RegCMD1
    lwz r4, 0x18(r1)
    mr r30, r3
    lwz r3, 0x0(r4)
    bl fn_80053070
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r4, 0x14(r1)
    mr r30, r3
    lwz r5, 0x18(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80051D94
    b lbl_800BB318
    bl fn_8005086C
    stw r3, 0x4c(r31)
    addi r30, r30, 0x4
    stw r3, 0x54(r31)
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r4, 0x18(r1)
    mr r30, r3
    lwz r0, 0x0(r4)
    cmpwi r0, 0x3
    beq lbl_800BA97C
    bge lbl_800BA934
    cmpwi r0, 0x1
    beq lbl_800BA954
    bge lbl_800BA964
    cmpwi r0, 0x0
    bge lbl_800BA944
    b lbl_800BB318
lbl_800BA934:
    cmpwi r0, 0x5
    beq lbl_800BA9AC
    bge lbl_800BB318
    b lbl_800BA994
lbl_800BA944:
    bl fn_8005058C
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    b lbl_800BB318
lbl_800BA954:
    bl fn_8005079C
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    b lbl_800BB318
lbl_800BA964:
    lwz r3, 0x14(r1)
    lwz r3, 0x0(r3)
    bl fn_800504C4
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    b lbl_800BB318
lbl_800BA97C:
    lwz r3, 0x14(r1)
    lwz r3, 0x0(r3)
    bl fn_8004F2D8
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    b lbl_800BB318
lbl_800BA994:
    lwz r3, 0x14(r1)
    lwz r3, 0x0(r3)
    bl fn_8004F71C
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    b lbl_800BB318
lbl_800BA9AC:
    lwz r3, 0x14(r1)
    lwz r3, 0x0(r3)
    bl fn_8004F6EC
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    b lbl_800BB318
    mr r6, r30
    addi r5, r1, 0x18
    bl SEQ_RegCMD1
    lwz r5, 0x18(r1)
    mr r30, r3
    li r4, 0x0
    lwz r3, 0x0(r5)
    bl fn_800517CC
    b lbl_800BB318
    bl fn_8002B6D8
    stw r3, 0x4c(r31)
    addi r30, r30, 0x4
    stw r3, 0x54(r31)
    b lbl_800BB318
    bl fn_80052CF4
    stw r3, 0x4c(r31)
    addi r30, r30, 0x4
    stw r3, 0x54(r31)
    b lbl_800BB318
    bl fn_800503EC
    addi r30, r30, 0x4
    b lbl_800BB318
    mr r6, r30
    addi r5, r1, 0x18
    bl SEQ_RegCMD1
    lwz r5, 0x18(r1)
    mr r30, r3
    li r4, 0x0
    lwz r3, 0x0(r5)
    bl fn_80050314
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r5, 0x18(r1)
    mr r30, r3
    lwz r4, 0x14(r1)
    lwz r6, 0x0(r5)
    lwz r3, 0x0(r4)
    lwz r0, 0x868(r6)
    cmpwi r0, 0x1
    beq lbl_800BAA7C
    lwz r0, 0x86c(r6)
    cmpwi r0, 0x0
    ble lbl_800BAA84
lbl_800BAA7C:
    li r30, 0x0
    b lbl_800BB318
lbl_800BAA84:
    lwz r0, 0x148(r6)
    cmpwi r3, 0x1
    ori r0, r0, 0x8
    stw r0, 0x148(r6)
    lwz r7, 0x954(r6)
    beq lbl_800BAB7C
    bge lbl_800BB318
    cmpwi r3, 0x0
    bge lbl_800BAAAC
    b lbl_800BB318
lbl_800BAAAC:
    lis r3, lbl_802261C8@ha
    li r0, 0x1
    addi r4, r3, lbl_802261C8@l
    lwz r3, 0x0(r4)
    lwz r5, 0xc(r3)
    b lbl_800BAAE0
lbl_800BAAC4:
    lwz r3, 0x0(r5)
    cmplw r3, r6
    beq lbl_800BAADC
    cmplw r3, r7
    beq lbl_800BAADC
    stw r0, 0x868(r3)
lbl_800BAADC:
    lwz r5, 0xc(r5)
lbl_800BAAE0:
    cmplwi r5, 0x0
    bne lbl_800BAAC4
    lwzu r3, 0x4(r4)
    lwz r5, 0xc(r3)
    b lbl_800BAB10
lbl_800BAAF4:
    lwz r3, 0x0(r5)
    cmplw r3, r6
    beq lbl_800BAB0C
    cmplw r3, r7
    beq lbl_800BAB0C
    stw r0, 0x868(r3)
lbl_800BAB0C:
    lwz r5, 0xc(r5)
lbl_800BAB10:
    cmplwi r5, 0x0
    bne lbl_800BAAF4
    lwzu r3, 0x4(r4)
    lwz r5, 0xc(r3)
    b lbl_800BAB40
lbl_800BAB24:
    lwz r3, 0x0(r5)
    cmplw r3, r6
    beq lbl_800BAB3C
    cmplw r3, r7
    beq lbl_800BAB3C
    stw r0, 0x868(r3)
lbl_800BAB3C:
    lwz r5, 0xc(r5)
lbl_800BAB40:
    cmplwi r5, 0x0
    bne lbl_800BAB24
    lwz r3, 0x4(r4)
    lwz r5, 0xc(r3)
    b lbl_800BAB70
lbl_800BAB54:
    lwz r3, 0x0(r5)
    cmplw r3, r6
    beq lbl_800BAB6C
    cmplw r3, r7
    beq lbl_800BAB6C
    stw r0, 0x868(r3)
lbl_800BAB6C:
    lwz r5, 0xc(r5)
lbl_800BAB70:
    cmplwi r5, 0x0
    bne lbl_800BAB54
    b lbl_800BB318
lbl_800BAB7C:
    lis r4, lbl_802261C8@ha
    lwz r3, 0x970(r6)
    lwzu r5, lbl_802261C8@l(r4)
    li r0, 0x1
    cmplw r3, r5
    beq lbl_800BABB8
    lwz r5, 0xc(r5)
    b lbl_800BABB0
lbl_800BAB9C:
    lwz r3, 0x0(r5)
    cmplw r3, r7
    beq lbl_800BABAC
    stw r0, 0x868(r3)
lbl_800BABAC:
    lwz r5, 0xc(r5)
lbl_800BABB0:
    cmplwi r5, 0x0
    bne lbl_800BAB9C
lbl_800BABB8:
    lwz r3, 0x970(r6)
    lwzu r5, 0x4(r4)
    cmplw r3, r5
    beq lbl_800BABEC
    lwz r5, 0xc(r5)
    b lbl_800BABE4
lbl_800BABD0:
    lwz r3, 0x0(r5)
    cmplw r3, r7
    beq lbl_800BABE0
    stw r0, 0x868(r3)
lbl_800BABE0:
    lwz r5, 0xc(r5)
lbl_800BABE4:
    cmplwi r5, 0x0
    bne lbl_800BABD0
lbl_800BABEC:
    lwz r3, 0x970(r6)
    lwzu r5, 0x4(r4)
    cmplw r3, r5
    beq lbl_800BAC20
    lwz r5, 0xc(r5)
    b lbl_800BAC18
lbl_800BAC04:
    lwz r3, 0x0(r5)
    cmplw r3, r7
    beq lbl_800BAC14
    stw r0, 0x868(r3)
lbl_800BAC14:
    lwz r5, 0xc(r5)
lbl_800BAC18:
    cmplwi r5, 0x0
    bne lbl_800BAC04
lbl_800BAC20:
    lwz r3, 0x970(r6)
    lwz r5, 0x4(r4)
    cmplw r3, r5
    beq lbl_800BB318
    lwz r5, 0xc(r5)
    b lbl_800BAC4C
lbl_800BAC38:
    lwz r3, 0x0(r5)
    cmplw r3, r7
    beq lbl_800BAC48
    stw r0, 0x868(r3)
lbl_800BAC48:
    lwz r5, 0xc(r5)
lbl_800BAC4C:
    cmplwi r5, 0x0
    bne lbl_800BAC38
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r5, 0x18(r1)
    mr r30, r3
    lwz r4, 0x14(r1)
    lwz r3, 0x0(r5)
    bl fn_8004FCDC
    b lbl_800BB318
    mr r6, r30
    addi r5, r1, 0x18
    bl SEQ_RegCMD1
    lwz r4, 0x18(r1)
    mr r30, r3
    lwz r3, 0x0(r4)
    bl fn_8004FB10
    b lbl_800BB318
    mr r6, r30
    addi r5, r1, 0x18
    bl SEQ_RegCMD1
    lwz r4, 0x18(r1)
    mr r30, r3
    lwz r3, 0x0(r4)
    bl fn_8004F7E0
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r4, 0x14(r1)
    mr r30, r3
    lwz r5, 0x18(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_8004F64C
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r5, 0x14(r1)
    mr r30, r3
    lwz r4, 0x18(r1)
    lwz r0, 0x0(r5)
    lwz r3, 0x0(r4)
    addi r4, r1, 0x8
    stw r0, 0x984(r3)
    lwz r0, 0x984(r3)
    stw r0, 0x8(r1)
    lwz r3, 0x110(r3)
    bl fn_8009FD8C
    b lbl_800BB318
    mr r6, r30
    addi r5, r1, 0x18
    bl SEQ_RegCMD1
    lwz r4, 0x18(r1)
    mr r30, r3
    lwz r3, 0x0(r4)
    bl fn_8004F550
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    b lbl_800BB318
    mr r6, r30
    addi r5, r1, 0x18
    bl SEQ_RegCMD1
    lwz r4, 0x18(r1)
    mr r30, r3
    lwz r3, 0x0(r4)
    bl fn_8004F570
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    b lbl_800BB318
    addi r30, r30, 0x4
    b lbl_800BB318
    mr r6, r30
    addi r5, r1, 0x18
    bl SEQ_RegCMD1
    mr r29, r3
    lwz r3, 0x18(r1)
    lwz r4, 0x0(r29)
    addi r6, r1, 0x10
    lwz r3, 0x0(r3)
    srwi r0, r4, 16
    extsh r5, r4
    extsh r4, r0
    bl fn_8010C4E8
    stw r3, 0x4c(r31)
    addi r30, r29, 0x4
    stw r3, 0x54(r31)
    b lbl_800BB318
    mr r6, r30
    addi r5, r1, 0x18
    bl SEQ_RegCMD1
    mr r29, r3
    lwz r3, 0x0(r3)
    srwi r0, r3, 16
    extsh r4, r3
    extsh r0, r0
    cmpwi r0, 0x1
    beq lbl_800BAE28
    bge lbl_800BAE04
    cmpwi r0, 0x0
    bge lbl_800BAE10
    b lbl_800BAE54
lbl_800BAE04:
    cmpwi r0, 0x3
    bge lbl_800BAE54
    b lbl_800BAE40
lbl_800BAE10:
    lwz r3, 0x18(r1)
    lwz r3, 0x0(r3)
    bl fn_800500D4
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    b lbl_800BAE54
lbl_800BAE28:
    lwz r3, 0x18(r1)
    lwz r3, 0x0(r3)
    bl fn_8004FD24
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    b lbl_800BAE54
lbl_800BAE40:
    lwz r3, 0x18(r1)
    lwz r3, 0x0(r3)
    bl fn_8004FEFC
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
lbl_800BAE54:
    addi r30, r29, 0x4
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r4, 0x14(r1)
    mr r30, r3
    lwz r5, 0x18(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    neg r4, r0
    bl damage_multiplier
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lis r4, lbl_802261D8@ha
    mr r30, r3
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x14(r4)
    cmpwi r0, 0x12
    bne lbl_800BB318
    lwz r4, 0x18(r1)
    li r5, 0x1
    lwz r3, 0x14(r1)
    lwz r6, 0x0(r4)
    lwz r4, 0x0(r3)
    lwz r3, 0x4(r6)
    bl fn_800E33D8
    b lbl_800BB318
    mr r6, r30
    addi r5, r1, 0x18
    bl SEQ_RegCMD1
    mr r29, r3
    lis r0, 0x4330
    lwz r3, 0x0(r3)
    lwz r4, 0x18(r1)
    srwi r3, r3, 16
    stw r0, 0x20(r1)
    extsh r0, r3
    lfd f2, lbl_80279838(r2)
    xoris r0, r0, 0x8000
    lfs f0, lbl_802797B4(r2)
    stw r0, 0x24(r1)
    lfs f3, lbl_802797B0(r2)
    lfd f1, 0x20(r1)
    lfd f4, lbl_802797A8(r2)
    fsubs f1, f1, f2
    lwz r3, 0x0(r4)
    fmuls f0, f1, f0
    fmuls f0, f3, f0
    fmul f1, f4, f0
    frsp f1, f1
    bl fn_8004F0D0
    stw r3, 0x4c(r31)
    addi r30, r29, 0x4
    stw r3, 0x54(r31)
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r4, 0x14(r1)
    mr r30, r3
    lwz r5, 0x18(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_8005114C
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r4, 0x14(r1)
    mr r30, r3
    lwz r5, 0x18(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80050B64
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    mr r29, r3
    lwz r3, 0x18(r1)
    lwz r4, 0x0(r29)
    lwz r6, 0x14(r1)
    srwi r0, r4, 16
    lwz r3, 0x0(r3)
    extsh r5, r4
    lwz r6, 0x0(r6)
    extsh r4, r0
    bl fn_80050AE0
    stw r3, 0x4c(r31)
    addi r30, r29, 0x4
    stw r3, 0x54(r31)
    b lbl_800BB318
    mr r6, r30
    addi r5, r1, 0x18
    bl SEQ_RegCMD1
    lwz r6, 0x18(r1)
    mr r29, r3
    lwz r4, 0x0(r3)
    li r5, 0x0
    lwz r3, 0x0(r6)
    bl fn_800502D8
    addi r30, r29, 0x4
    b lbl_800BB318
    mr r6, r30
    addi r5, r1, 0x18
    bl SEQ_RegCMD1
    lwz r4, 0x18(r1)
    mr r29, r3
    lwz r3, 0x0(r4)
    bl fn_800502AC
    lwz r0, 0x0(r29)
    cmpw r3, r0
    bne lbl_800BB054
    li r0, 0x0
    stw r0, 0x54(r31)
    b lbl_800BB05C
lbl_800BB054:
    li r0, 0x1
    stw r0, 0x54(r31)
lbl_800BB05C:
    addi r30, r29, 0x4
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r5, 0x14(r1)
    mr r30, r3
    lwz r4, 0x18(r1)
    lwz r0, 0x0(r5)
    lwz r3, 0x0(r4)
    stw r0, 0x9c0(r3)
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r5, 0x14(r1)
    mr r30, r3
    lwz r4, 0x18(r1)
    lwz r0, 0x0(r5)
    lwz r3, 0x0(r4)
    stw r0, 0x9c4(r3)
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r5, 0x14(r1)
    mr r30, r3
    lwz r4, 0x18(r1)
    lwz r0, 0x0(r5)
    lwz r3, 0x0(r4)
    stw r0, 0x9d0(r3)
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r5, 0x18(r1)
    li r4, 0x0
    mr r30, r3
    lwz r5, 0x0(r5)
    stw r4, 0x9cc(r5)
    lwz r3, 0x14(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x9d4(r5)
    stw r4, 0x9d8(r5)
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r4, 0x18(r1)
    mr r30, r3
    lwz r5, 0x14(r1)
    lwz r3, 0x0(r4)
    lwz r0, 0x0(r5)
    lwz r3, 0x110(r3)
    stw r0, 0xc(r1)
    lwz r3, 0x124(r3)
    cmplwi r3, 0x0
    beq lbl_800BB318
    lbz r4, 0xf(r1)
    lis r0, 0x4330
    stw r0, 0x20(r1)
    lfd f2, lbl_80279888(r2)
    stw r4, 0x24(r1)
    lfs f0, lbl_80279884(r2)
    lfd f1, 0x20(r1)
    lbz r4, 0xc(r1)
    fsubs f1, f1, f2
    lbz r5, 0xd(r1)
    lbz r6, 0xe(r1)
    fdivs f1, f1, f0
    bl fn_8009FC68
    b lbl_800BB318
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x14
    bl SEQ_RegCMD2
    lwz r4, 0x18(r1)
    mr r30, r3
    lwz r31, 0x0(r4)
    lwz r0, 0x18(r31)
    cmpwi r0, 0x0
    beq lbl_800BB1D4
    lwz r5, 0x14(r1)
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    mr r4, r31
    lwz r3, 0x0(r3)
    lwz r5, 0x0(r5)
    bl fn_800530E0
lbl_800BB1D4:
    lwz r0, 0x18(r31)
    cmpwi r0, 0x1
    beq lbl_800BB1FC
    lwz r5, 0x14(r1)
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    mr r4, r31
    lwz r3, 0x4(r3)
    lwz r5, 0x0(r5)
    bl fn_800530E0
lbl_800BB1FC:
    lwz r0, 0x18(r31)
    cmpwi r0, 0x2
    beq lbl_800BB224
    lwz r5, 0x14(r1)
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    mr r4, r31
    lwz r3, 0x8(r3)
    lwz r5, 0x0(r5)
    bl fn_800530E0
lbl_800BB224:
    lwz r0, 0x18(r31)
    cmpwi r0, 0x3
    beq lbl_800BB318
    lwz r5, 0x14(r1)
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    mr r4, r31
    lwz r3, 0xc(r3)
    lwz r5, 0x0(r5)
    bl fn_800530E0
    b lbl_800BB318
    mr r6, r30
    addi r5, r1, 0x18
    bl SEQ_RegCMD1
    lwz r4, 0x18(r1)
    lwz r5, 0x0(r3)
    lwz r8, 0x0(r4)
    srwi r0, r5, 16
    extsh r5, r5
    lwz r6, 0x28c(r8)
    extsh r4, r0
    lwz r9, 0x95c(r8)
    cmpwi r6, 0x0
    beq lbl_800BB314
    neg r7, r4
    cmpw r6, r7
    bge lbl_800BB29C
    neg r0, r6
    stw r0, 0x290(r8)
    b lbl_800BB2A8
lbl_800BB29C:
    lwz r0, 0x290(r8)
    add r0, r0, r4
    stw r0, 0x290(r8)
lbl_800BB2A8:
    cmplwi r9, 0x0
    beq lbl_800BB314
    lis r4, 0x4330
    xoris r0, r5, 0x8000
    stw r0, 0x2c(r1)
    xoris r5, r7, 0x8000
    lwz r0, 0x290(r9)
    stw r4, 0x28(r1)
    lfd f3, lbl_80279838(r2)
    xoris r0, r0, 0x8000
    lfd f1, 0x28(r1)
    lfs f0, lbl_802797B0(r2)
    fsubs f1, f1, f3
    stw r5, 0x24(r1)
    stw r4, 0x20(r1)
    fdivs f1, f1, f0
    lfd f2, 0x20(r1)
    stw r0, 0x34(r1)
    stw r4, 0x30(r1)
    lfd f0, 0x30(r1)
    fsubs f2, f2, f3
    fsubs f0, f0, f3
    fmadds f0, f2, f1, f0
    fctiwz f0, f0
    stfd f0, 0x38(r1)
    lwz r0, 0x3c(r1)
    stw r0, 0x290(r9)
lbl_800BB314:
    addi r30, r3, 0x4
lbl_800BB318:
    lwz r0, 0x54(r1)
    mr r3, r30
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    lwz r29, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm seqw* seq_opcode_group_1F(_SEQ_T* seq, SREG_T* r, seqw* pc) {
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
    cmplwi r0, 0xb
    bgt lbl_800BB5DC
    lis r5, jumptable_8020F4E8@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020F4E8@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_800376B0
    b lbl_800BB5DC
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_8003741C
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800BB5DC
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80034CAC
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800BB5DC
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80035964
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800BB5DC
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_800360EC
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800BB5DC
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80035A44
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800BB5DC
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_8003779C
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800BB5DC
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_800349D8
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    lwz r0, 0x54(r30)
    cmpwi r0, 0x0
    beq lbl_800BB5DC
    li r31, 0x0
    b lbl_800BB5DC
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80037414
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800BB5DC
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_800359BC
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800BB5DC
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_800348E0
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800BB5DC
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_800E2FAC
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
lbl_800BB5DC:
    lwz r0, 0x24(r1)
    mr r3, r31
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm seqw* seq_opcode_group_1E(_SEQ_T* seq, SREG_T* r, seqw* pc) {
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
    cmplwi r0, 0xa
    bgt lbl_800BB784
    lis r5, jumptable_8020F518@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020F518@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r6, 0xc(r1)
    li r5, 0x0
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r6)
    bl fn_8004E9F0
    b lbl_800BB784
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_8004D2E8
    b lbl_800BB784
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_8005CEAC
    b lbl_800BB784
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_8004DB7C
    b lbl_800BB784
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_8004DE14
    b lbl_800BB784
    bl fn_8004D13C
    addi r31, r31, 0x4
    b lbl_800BB784
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_8004CFFC
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800BB784
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_8004D098
lbl_800BB784:
    lwz r0, 0x24(r1)
    mr r3, r31
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm seqw* seq_opcode_group_1D(_SEQ_T* seq, SREG_T* r, seqw* pc) {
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
    cmplwi r0, 0x17
    bgt lbl_800BBA2C
    lis r5, jumptable_8020F544@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020F544@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_8003409C
    b lbl_800BBA2C
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_8002C930
    b lbl_800BBA2C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r0, 0x0(r4)
    cmpwi r0, 0x0
    bne lbl_800BB860
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8002E638
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800BBA2C
lbl_800BB860:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_8002E614
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800BBA2C
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_8002D648
    b lbl_800BBA2C
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_8002E2E8
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800BBA2C
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_8002E530
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800BBA2C
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_8002E528
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800BBA2C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_8002D460
    b lbl_800BBA2C
    addi r31, r31, 0x4
    bl fn_8002D458
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800BBA2C
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_8002DA08
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800BBA2C
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_8002D6C4
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800BBA2C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    li r0, 0x0
    mr r31, r3
    stw r0, 0x4c(r30)
    stw r0, 0x54(r30)
    b lbl_800BBA2C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    li r0, 0x0
    mr r31, r3
    stw r0, 0x4c(r30)
    stw r0, 0x54(r30)
    b lbl_800BBA2C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    li r0, 0x0
    mr r31, r3
    stw r0, 0x4c(r30)
    stw r0, 0x54(r30)
    b lbl_800BBA2C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    li r0, 0x0
    mr r31, r3
    stw r0, 0x4c(r30)
    stw r0, 0x54(r30)
lbl_800BBA2C:
    lwz r0, 0x24(r1)
    mr r3, r31
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
#else
void fn_8003409C(s32 a);
void fn_8002C930(s32 a);
/* RKO (10/10/26 08:16) — T5.58: fn_8002E638 y fn_8002E614 devuelven el ChrP* (chr_obj2.c): al registro de la VM va su
 * dirección de consola con GADDR, no el puntero truncado (tools/protoxtu.py) */
void* fn_8002E638(s32 a);
void* fn_8002E614(s32 a);
void fn_8002D648(s32 a);
s32 fn_8002E2E8(s32 a);
s32 fn_8002E530(s32 a);
s32 fn_8002E528(s32 a);
void fn_8002D460(s32 a, s32 b);
s32 fn_8002D458(void);
s32 fn_8002DA08(s32 a);
s32 fn_8002D6C4(s32 a);
s32 fn_80053070(s32 a);

/* RKO (02/10/26 17:53) — T5.48: grupo 0x20 ENTERO (0x800BA19C, tabla jumptable_8020F3DC, subopcodes 0x00-0x42; 0x0D y
 * > 0x42 no existen: el asm devuelve el mismo pc), escrito desde el asm. Órdenes de personaje: llamadas a funciones de
 * personaje/equipo (las de code_8004cfac.c, con la firma de su C del port, que se escribe en paralelo en T5.48; el resto
 * sin portar: stubs, prototipos deducidos con argregs, objetos que desreferencian → void*) y
 * escrituras directas en campos del ChrP (0x868-0x9D8) y de las listas de equipo (lbl_802261C8[4]). Los casos de
 * T5.29-T5.35 se conservan tal cual. Direcciones de consola: aritmética u32 como el asm (CW). */
#include "game/chr.h"
#include "guest/ppcfp.h"

#define RES(v) do { s32 v_ = (s32)(v); r->r[0x13] = v_; r->r[0x15] = v_; } while (0)
#define A SEQ_W(a)
#define B SEQ_W(b)
/* palabra de consola en la dirección c + o (c: dirección de consola; suma en u32 como el asm) */
#define CW(c, o) (DP(gu32, (u32)(c) + (u32)(o))->v)

extern gu32 lbl_802261C8[4]; /* cabezas (centinelas ChrNode) de las 4 listas de equipo */
extern gf64 lbl_802797A8;    /* 0.1 */
extern gf32 lbl_802797B0;    /* 100.0 */
extern gf32 lbl_802797B4;    /* 1/256 */
extern gf32 lbl_80279884;    /* 255.0 */
void* fn_80053484(s32 a, s32 b);               /* chr_util.c: personaje b (desde 1) o NULL */
void chr_update(void* c);                      /* el asm pasa también b, que no lee */
void fn_80054AE0(void);                        /* solo blr (el asm le pasa a y b) */
s32 fn_80053260(void* c, s32 x);
void set_foe_chr_p(void* c, void* foe);
void game_display_touch_update(void* c);       /* el asm pasa también b, que no lee */
void damage_rumble_if_not_cpu(u8* c, s32 a, s32 b);
void fn_8005312C(void* head, s32 v);           /* +0x868 = v en los vivos (bit 0) de una lista */
void fn_800530E0(void* head, void* c, s32 v);  /* +0x870 = v en los de una lista salvo c y algunos */
void fn_80051D94(u8* c, s32 x);
s32 fn_8005086C(void);
s32 fn_8005058C(void);
s32 fn_8005079C(void);
s32 fn_800504C4(s32 x);
s32 fn_8004F2D8(s32 x);
u8* fn_8004F71C(u8* c);
u8* fn_8004F6EC(u8* c);
void fn_800517CC(u8* c);                       /* el asm pasa también r4 = 0, que no lee */
int fn_8002B6D8(void);
s32 fn_80052CF4(void);
void fn_800503EC(void);
void fn_80050314(u8* c);                       /* el asm pasa también r4 = 0, que no lee */
void fn_8004FCDC(u8* c, void* out);            /* escribe 3 floats en out (el operando b, por dirección) */
void fn_8004FB10(u8* c);
s32 fn_8004F7E0(u8* c);
void fn_8004F64C(u8* a, u8* b);
void fn_8009FD8C(void* model, void* v);        /* code_8009a044.c: v = color RGBA (4 bytes) */
u8* fn_8004F550(u8* c);                        /* code_8004cfac.c: ChrNode.prevPartner->chr o NULL */
u8* fn_8004F570(u8* c);                        /* ídem con nextPartner (+0x8) */
s32 fn_8010C4E8(void* c, s32 a, s32 b, gs32* out);
s32 fn_800500D4(u8* c, s32 k);
s32 fn_8004FD24(u8* c, s32 k);
s32 fn_8004FEFC(u8* c, s32 k);
void damage_multiplier(void* c, s32 x);
void fn_800E33D8(s32 i, s32 j, s32 v);         /* tabla lbl_802432A8[i][j] += v */
s32 fn_8004F0D0(u8* c, f32 r);
s32 fn_8005114C(u8* c, u32 mode);
s32 fn_80050B64(u8* c, u32 mode);
s32 fn_80050AE0(u8* c, s32 k, s32 x, s32 y);
void fn_800502D8(u8* c, s32 x);                /* el asm pasa también r5 = 0, que no lee */
s32 fn_800502AC(u8* c);
s32 fn_8009FC68(void* m, u8 r, u8 g, u8 b, f32 k);

/* grupo 0x20: órdenes de personaje (chr_init, modelo, animación, equipos, rivales…; 67 subopcodes) */
seqw* seq_opcode_group_20(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;
    seqw* p;
    s32 v;
    s32 i;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: { /* T5.29: reiniciar el personaje a */
        void chr_init(void* c, s32 reset);

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        chr_init(DP(void, SEQ_W(a)), SEQ_W(b));
        break;
    }
    case 0x01: { /* T5.30: actualización por frame del personaje a (fn_80055388) */
        void fn_80055388(void* c, s32 x);

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80055388(DP(void, SEQ_W(a)), SEQ_W(b));
        break;
    }
    case 0x02: /* 0x800BA240: chr_update(a) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        chr_update(DP(void, A));
        break;
    case 0x03: { /* T5.30: chr_update_2(a, b) */
        void chr_update_2(void* c, s32 x);

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        chr_update_2(DP(void, SEQ_W(a)), SEQ_W(b));
        break;
    }
    case 0x04: { /* T5.30: fn_80054E84(a, b) */
        void fn_80054E84(void* c, s32 x);

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80054E84(DP(void, SEQ_W(a)), SEQ_W(b));
        break;
    }
    case 0x05: { /* T5.30: fn_80054AE4(a, b) */
        void fn_80054AE4(void* c, s32 x);

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80054AE4(DP(void, SEQ_W(a)), SEQ_W(b));
        break;
    }
    case 0x06: /* 0x800BA2F0: fn_80054AE0 está vacía */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80054AE0();
        break;
    case 0x07: { /* T5.35: fn_80053AC8(personaje a) */
        void fn_80053AC8(void* c);

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80053AC8(DP(void, SEQ_W(a)));
        break;
    }
    case 0x08: { /* T5.30: debug_print_group(a, b) */
        void debug_print_group(void* c, s32 x);

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        debug_print_group(DP(void, SEQ_W(a)), SEQ_W(b));
        break;
    }
    case 0x09: /* 0x800BA368: personaje b del equipo de a → r19/r21 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(GADDR(fn_80053484((s32)A, (s32)B)));
        break;
    case 0x0A: /* 0x800BA39C */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(fn_80053260(DP(void, A), (s32)B));
        break;
    case 0x0B: /* 0x800BA3D0: rival de a = b */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        set_foe_chr_p(DP(void, A), DP(void, B));
        break;
    case 0x0C: /* 0x800BA3FC */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        game_display_touch_update(DP(void, A));
        break;
    case 0x0E: /* 0x800BA428: dos operandos sin uso */
    case 0x0F: /* 0x800BA440: ídem */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        break;
    case 0x10: /* 0x800BA458: a->+0x8B8[b] = base del script (_SEQ_T.script = r[0x17] del hilo 0) + palabra en línea */
        p = SEQ_RegCMD2(seq, r, &a, &b, pc);
        pc = p + 1;
        CW(A + (B << 2), 0x8B8) = (u32)DP(SREG_T, seq->reg)->r[SG_SEQ + 8] + SEQ_W(p);
        break;
    case 0x11: /* 0x800BA49C: a->+0x8C8 = b en 24.8 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        CW(A, 0x8C8) = B << 8;
        break;
    case 0x12: { /* 0x800BA4CC: esperar (el hilo cede) mientras a tenga el bit 4 de +0x150, +0x868 != 0, +0x86C > 0 o le
                  * quede tiempo en +0x8C8 (24.8: se le resta SG_SPEED) */
        u32 c;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        c = A;
        if (CW(c, 0x150) & 4) {
            pc = NULL;
        } else if (CW(c, 0x868) != 0) {
            pc = NULL;
        } else if ((s32)CW(c, 0x86C) > 0) {
            pc = NULL;
        } else {
            v = (s32)CW(c, 0x8C8);
            if (v / 256 > 0) { /* srawi + addze: división con signo que trunca */
                pc = NULL;
                CW(c, 0x8C8) = (u32)v - (u32)DP(SREG_T, seq->reg)->r[SG_SPEED];
            }
        }
        break;
    }
    case 0x13: /* 0x800BA548 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        damage_rumble_if_not_cpu(DP(u8, A), 0, (s32)B);
        break;
    case 0x14: /* 0x800BA578: fn_8005312C(lista i, a) en las 4 listas (a se relee en cada llamada) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        for (i = 0; i < 4; i++) {
            fn_8005312C(DP(void, lbl_802261C8[i].v), (s32)A);
        }
        break;
    case 0x15: /* 0x800BA5EC: fn_800530E0(lista i, a, b) en las 4 listas */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        for (i = 0; i < 4; i++) {
            fn_800530E0(DP(void, lbl_802261C8[i].v), DP(void, A), (s32)B);
        }
        break;
    case 0x16: { /* 0x800BA684: personaje del nodo anterior (+0x4) del nodo de a (+0x974), o 0 (fn_8004F550 en línea) */
        u32 n;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        n = CW(CW(A, 0x974), 0x4);
        RES(n == 0 ? 0 : CW(n, 0x0));
        break;
    }
    case 0x17: { /* 0x800BA6CC: ídem con el siguiente (+0x8; fn_8004F570 en línea) */
        u32 n;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        n = CW(CW(A, 0x974), 0x8);
        RES(n == 0 ? 0 : CW(n, 0x0));
        break;
    }
    case 0x18: /* 0x800BA714 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        CW(A, 0x988) = B;
        break;
    case 0x19: /* 0x800BA740 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        CW(A, 0x98C) = B;
        break;
    case 0x1A: /* 0x800BA76C */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        CW(A, 0x998) = B;
        break;
    case 0x1B: { /* 0x800BA798: +0x994 = 0, +0x99C = b, +0x9A0 = 0 (b se lee tras la primera escritura) */
        u32 c;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        c = A;
        CW(c, 0x994) = 0;
        CW(c, 0x99C) = B;
        CW(c, 0x9A0) = 0;
        break;
    }
    case 0x1C: /* 0x800BA7D0 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        CW(A, 0x9A4) = B;
        break;
    case 0x1D: /* 0x800BA7FC */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        CW(A, 0x9A8) = B;
        break;
    case 0x1E: /* 0x800BA828 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        CW(A, 0x9B4) = B;
        break;
    case 0x1F: { /* 0x800BA854: +0x9B0 = 0, +0x9B8 = b, +0x9BC = 0 */
        u32 c;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        c = A;
        CW(c, 0x9B0) = 0;
        CW(c, 0x9B8) = B;
        CW(c, 0x9BC) = 0;
        break;
    }
    case 0x20:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        v = fn_80053070(SEQ_W(a));
        r->r[0x13] = v;
        r->r[0x15] = v;
        break;
    case 0x21: /* 0x800BA8B4 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80051D94(DP(u8, A), (s32)B);
        break;
    case 0x22: /* 0x800BA8E0: sin operandos */
        RES(fn_8005086C());
        pc += 1;
        break;
    case 0x23: /* 0x800BA8F4: búsqueda de personaje según a (0-5; b solo en 2-5); otro valor: nada */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        switch ((s32)A) {
        case 0: RES(fn_8005058C()); break;
        case 1: RES(fn_8005079C()); break;
        case 2: RES(fn_800504C4((s32)B)); break;
        case 3: RES(fn_8004F2D8((s32)B)); break;
        case 4: RES(GADDR(fn_8004F71C(DP(u8, B)))); break;
        case 5: RES(GADDR(fn_8004F6EC(DP(u8, B)))); break;
        }
        break;
    case 0x24: /* 0x800BA9C4 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_800517CC(DP(u8, A));
        break;
    case 0x25: /* 0x800BA9E8: sin operandos */
        RES(fn_8002B6D8());
        pc += 1;
        break;
    case 0x26: /* 0x800BA9FC: sin operandos */
        RES(fn_80052CF4());
        pc += 1;
        break;
    case 0x27: /* 0x800BAA10: sin operandos ni resultado */
        fn_800503EC();
        pc += 1;
        break;
    case 0x28: /* 0x800BAA1C */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80050314(DP(u8, A));
        break;
    case 0x29: { /* 0x800BAA40: si a no está bloqueado (+0x868 != 1 y +0x86C <= 0; si no, el hilo cede), marca +0x148 |= 8
                  * y pone +0x868 = 1 a los personajes de las listas: b = 0 → todos salvo a y su pareja (+0x954);
                  * b = 1 → los de las otras listas (+0x970 = la suya) salvo la pareja; otro b: nada */
        u32 c, partner, head, n, ch;
        s32 mode;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        c = A;
        mode = (s32)B;
        if (CW(c, 0x868) == 1 || (s32)CW(c, 0x86C) > 0) {
            pc = NULL;
            break;
        }
        CW(c, 0x148) |= 8;
        partner = CW(c, 0x954);
        if (mode == 1) {
            for (i = 0; i < 4; i++) {
                head = lbl_802261C8[i].v;
                if (CW(c, 0x970) == head) continue;
                for (n = CW(head, 0xC); n != 0; n = CW(n, 0xC)) {
                    ch = CW(n, 0x0);
                    if (ch != partner) CW(ch, 0x868) = 1;
                }
            }
        } else if (mode == 0) {
            for (i = 0; i < 4; i++) {
                for (n = CW(lbl_802261C8[i].v, 0xC); n != 0; n = CW(n, 0xC)) {
                    ch = CW(n, 0x0);
                    if (ch != c && ch != partner) CW(ch, 0x868) = 1;
                }
            }
        }
        break;
    }
    case 0x2A: /* 0x800BAC58: fn_8004FCDC escribe 3 floats en el operando b (se le pasa su dirección) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_8004FCDC(DP(u8, A), (void*)b);
        break;
    case 0x2B: /* 0x800BAC80 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_8004FB10(DP(u8, A));
        break;
    case 0x2C: /* 0x800BACA0 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(fn_8004F7E0(DP(u8, A)));
        break;
    case 0x2D: /* 0x800BACC8 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_8004F64C(DP(u8, A), DP(u8, B));
        break;
    case 0x2E: { /* 0x800BACF4: a->+0x984 = b (color RGBA) y se aplica al modelo (+0x110) con fn_8009FD8C */
        u32 c;
        gu32 col;   /* sp+0x08: la palabra releída de +0x984, en big-endian */

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        c = A;
        CW(c, 0x984) = B;
        col.v = CW(c, 0x984);
        fn_8009FD8C(DP(void, CW(c, 0x110)), (void*)&col);
        break;
    }
    case 0x2F: /* 0x800BAD34: personaje del nodo anterior de a → r19/r21 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(GADDR(fn_8004F550(DP(u8, A))));
        break;
    case 0x30: /* 0x800BAD5C: ídem con el siguiente */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(GADDR(fn_8004F570(DP(u8, A))));
        break;
    case 0x31: /* 0x800BAD84: nada */
        pc += 1;
        break;
    case 0x32: { /* 0x800BAD8C: fn_8010C4E8(a, s16 alto, s16 bajo de la palabra en línea, &tmp) → r19/r21 */
        gs32 out;   /* sp+0x10: lo escribe el callee; no se lee */
        u32 w;

        p = SEQ_RegCMD1(seq, r, &a, pc);
        w = SEQ_W(p);
        RES(fn_8010C4E8(DP(void, A), (s16)(w >> 16), (s16)w, &out));
        pc = p + 1;
        break;
    }
    case 0x33: { /* 0x800BADCC: según el s16 alto de la palabra en línea (0-2), fn(a, s16 bajo) → r19/r21 */
        u32 w;
        s32 lo;

        p = SEQ_RegCMD1(seq, r, &a, pc);
        w = SEQ_W(p);
        lo = (s16)w;
        switch ((s16)(w >> 16)) {
        case 0: RES(fn_800500D4(DP(u8, A), lo)); break;
        case 1: RES(fn_8004FD24(DP(u8, A), lo)); break;
        case 2: RES(fn_8004FEFC(DP(u8, A), lo)); break;
        }
        pc = p + 1;
        break;
    }
    case 0x34: /* 0x800BAE5C: damage_multiplier(a, -b) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        damage_multiplier(DP(void, A), (s32)(0u - B));
        break;
    case 0x35: /* 0x800BAE8C: solo en el modo de combate 0x12: fn_800E33D8(a->+0x4, b, 1) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        if (lbl_802261D8.battleMode == 0x12) {
            fn_800E33D8((s32)CW(A, 0x4), (s32)B, 1);
        }
        break;
    case 0x36: { /* 0x800BAED4: fn_8004F0D0(a, (f32)(0.1 · (100 · (s16 alto / 256)))) → r19/r21 */
        f32 k;

        p = SEQ_RegCMD1(seq, r, &a, pc);
        k = (f32)(s16)(SEQ_W(p) >> 16);           /* fsubs del doble mágico: exacto */
        k = PPC_FMULS(k, lbl_802797B4.v);
        k = PPC_FMULS(lbl_802797B0.v, k);
        k = PPC_FRSP(lbl_802797A8.v * (f64)k);    /* fmul en doble + frsp */
        RES(fn_8004F0D0(DP(u8, A), k));
        pc = p + 1;
        break;
    }
    case 0x37: /* 0x800BAF44 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(fn_8005114C(DP(u8, A), B));
        break;
    case 0x38: /* 0x800BAF78 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(fn_80050B64(DP(u8, A), B));
        break;
    case 0x39: { /* 0x800BAFAC: fn_80050AE0(a, s16 alto, s16 bajo, b) → r19/r21 */
        u32 w;

        p = SEQ_RegCMD2(seq, r, &a, &b, pc);
        w = SEQ_W(p);
        RES(fn_80050AE0(DP(u8, A), (s16)(w >> 16), (s16)w, (s32)B));
        pc = p + 1;
        break;
    }
    case 0x3A: /* 0x800BAFF4: fn_800502D8(a, palabra en línea) */
        p = SEQ_RegCMD1(seq, r, &a, pc);
        fn_800502D8(DP(u8, A), (s32)SEQ_W(p));
        pc = p + 1;
        break;
    case 0x3B: /* 0x800BB020: r21 = (fn_800502AC(a) != palabra en línea) (solo r21) */
        p = SEQ_RegCMD1(seq, r, &a, pc);
        v = fn_800502AC(DP(u8, A));
        r->r[0x15] = (v == (s32)SEQ_W(p)) ? 0 : 1;
        pc = p + 1;
        break;
    case 0x3C: /* 0x800BB064 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        CW(A, 0x9C0) = B;
        break;
    case 0x3D: /* 0x800BB090 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        CW(A, 0x9C4) = B;
        break;
    case 0x3E: /* 0x800BB0BC */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        CW(A, 0x9D0) = B;
        break;
    case 0x3F: { /* 0x800BB0E8: +0x9CC = 0, +0x9D4 = b, +0x9D8 = 0 */
        u32 c;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        c = A;
        CW(c, 0x9CC) = 0;
        CW(c, 0x9D4) = B;
        CW(c, 0x9D8) = 0;
        break;
    }
    case 0x40: { /* 0x800BB120: color b (RGBA) al gemelo (+0x124) del modelo (+0x110) de a, con k = A / 255 */
        u32 c, col, m2;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        c = A;
        col = B;
        m2 = CW(CW(c, 0x110), 0x124);
        if (m2 != 0) {
            f32 k = (f32)(u8)col / lbl_80279884.v;  /* fsubs del doble mágico sin signo (exacto) y fdivs */

            fn_8009FC68(DP(void, m2), (u8)(col >> 24), (u8)(col >> 16), (u8)(col >> 8), k);
        }
        break;
    }
    case 0x41: { /* 0x800BB190: fn_800530E0(lista i, a, b) en las listas que no son la de a (+0x18, releído) */
        u32 c;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        c = A;
        for (i = 0; i < 4; i++) {
            if ((s32)CW(c, 0x18) != i) {
                fn_800530E0(DP(void, lbl_802261C8[i].v), DP(void, c), (s32)B);
            }
        }
        break;
    }
    case 0x42: { /* 0x800BB250: con hi/lo = s16 alto/bajo de la palabra en línea: si a->+0x28C != 0, a->+0x290 = -(+0x28C)
                  * si +0x28C < -hi, o += hi; y si hay pareja (+0x95C), su +0x290 = fctiwz((-hi)·(lo/100) + su +0x290) */
        u32 w, c, o;
        s32 hi, lo, nh;

        p = SEQ_RegCMD1(seq, r, &a, pc);
        w = SEQ_W(p);
        c = A;
        hi = (s16)(w >> 16);
        lo = (s16)w;
        v = (s32)CW(c, 0x28C);
        o = CW(c, 0x95C);
        if (v != 0) {
            nh = -hi;
            if (v < nh) {
                CW(c, 0x290) = 0u - (u32)v;
            } else {
                CW(c, 0x290) = CW(c, 0x290) + (u32)hi;
            }
            if (o != 0) {
                f32 k = (f32)lo / lbl_802797B0.v;   /* fsubs (exacto) y fdivs */

                CW(o, 0x290) = (u32)PPC_FCTIWZ(PPC_FMADDS((f32)nh, k, (f32)(s32)CW(o, 0x290)));
            }
        }
        pc = p + 1;
        break;
    }
    default: /* 0x0D y > 0x42 (0x800BB318): el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}

/* grupo 0x1D */
seqw* seq_opcode_group_1D(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_8003409C(A);
        break;
    case 0x01:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_8002C930(A);
        break;
    case 0x02:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        if (B == 0) {
            RES(GADDR(fn_8002E638(A)));
        } else {
            RES(GADDR(fn_8002E614(A)));
        }
        break;
    case 0x03:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_8002D648(A);
        break;
    case 0x04:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(fn_8002E2E8(A));
        break;
    case 0x05:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(fn_8002E530(A));
        break;
    case 0x06:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(fn_8002E528(A));
        break;
    case 0x07:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_8002D460(A, B);
        break;
    case 0x08:
        pc++;
        RES(fn_8002D458());
        break;
    case 0x09:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(fn_8002DA08(A));
        break;
    case 0x0A:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(fn_8002D6C4(A));
        break;
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17: /* sin efecto: resultado 0 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(0);
        break;
    }
    return pc;
}
/* RKO (30/09/26 15:24) — T5.44: grupos 0x1F (0x800BB338, tabla jumptable_8020F4E8) y 0x1E (0x800BB5F8, jumptable_8020F518),
 * escritos desde el asm: despachan a funciones de personaje/partida (sin portar) con los valores de uno o dos operandos */
s32 fn_800376B0(u32 a, u32 b);
s32 fn_8003741C(u32 a, u32 b);
s32 fn_80034CAC(u32 a, u32 b);
s32 fn_80035964(u32 a, u32 b);
s32 fn_800360EC(u32 a, u32 b);
s32 fn_80035A44(u32 a, u32 b);
s32 fn_8003779C(u32 a, u32 b);
s32 fn_800349D8(u32 a, u32 b);
s32 fn_80037414(u32 a, u32 b);
s32 fn_800359BC(u32 a, u32 b);
s32 fn_800348E0(u32 a);
s32 fn_800E2FAC(u32 a);
void fn_8004E9F0(u32 a, u32 b, s32 c);
void fn_8004D2E8(u32 a, u32 b);
void fn_8005CEAC(void);
void fn_8004DB7C(u32 a, u32 b);
void fn_8004DE14(u32 a, u32 b);
void fn_8004D13C(void);
s32 fn_8004CFFC(u32 a, u32 b);
void fn_8004D098(u32 a, u32 b);

seqw* seq_opcode_group_1F(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* 0x800BB37C: sin resultado */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_800376B0(A, B);
        break;
    case 0x01: pc = SEQ_RegCMD2(seq, r, &a, &b, pc); RES(fn_8003741C(A, B)); break; /* 0x800BB3A8 */
    case 0x02: pc = SEQ_RegCMD2(seq, r, &a, &b, pc); RES(fn_80034CAC(A, B)); break; /* 0x800BB3DC */
    case 0x03: pc = SEQ_RegCMD2(seq, r, &a, &b, pc); RES(fn_80035964(A, B)); break; /* 0x800BB410 */
    case 0x04: pc = SEQ_RegCMD2(seq, r, &a, &b, pc); RES(fn_800360EC(A, B)); break; /* 0x800BB444 */
    case 0x05: pc = SEQ_RegCMD2(seq, r, &a, &b, pc); RES(fn_80035A44(A, B)); break; /* 0x800BB478 */
    case 0x06: pc = SEQ_RegCMD2(seq, r, &a, &b, pc); RES(fn_8003779C(A, B)); break; /* 0x800BB4AC */
    case 0x07: /* 0x800BB4E0: si el resultado no es 0, el hilo cede (devuelve NULL) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(fn_800349D8(A, B));
        if (r->r[0x15] != 0) pc = NULL;
        break;
    case 0x08: pc = SEQ_RegCMD2(seq, r, &a, &b, pc); RES(fn_80037414(A, B)); break; /* 0x800BB524 */
    case 0x09: pc = SEQ_RegCMD2(seq, r, &a, &b, pc); RES(fn_800359BC(A, B)); break; /* 0x800BB558 */
    case 0x0A: pc = SEQ_RegCMD1(seq, r, &a, pc); RES(fn_800348E0(A)); break;       /* 0x800BB58C */
    case 0x0B: /* 0x800BB5B4: dos operandos, solo se usa el primero */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(fn_800E2FAC(A));
        break;
    default: /* 0x800BB5DC: el asm devuelve el mismo pc (la consola repetiría el opcode) */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}

seqw* seq_opcode_group_1E(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: pc = SEQ_RegCMD2(seq, r, &a, &b, pc); fn_8004E9F0(A, B, 0); break; /* 0x800BB63C */
    case 0x01: pc = SEQ_RegCMD2(seq, r, &a, &b, pc); fn_8004D2E8(A, B); break;    /* 0x800BB66C */
    case 0x02: /* 0x800BB698: fn_8005CEAC está vacía (el asm le pasa a y b, que no lee) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_8005CEAC();
        break;
    case 0x03: pc = SEQ_RegCMD2(seq, r, &a, &b, pc); fn_8004DB7C(A, B); break;    /* 0x800BB6C4 */
    case 0x04: pc = SEQ_RegCMD2(seq, r, &a, &b, pc); fn_8004DE14(A, B); break;    /* 0x800BB6F0 */
    case 0x05: fn_8004D13C(); pc += 1; break;                                     /* 0x800BB71C */
    case 0x06: pc = SEQ_RegCMD2(seq, r, &a, &b, pc); RES(fn_8004CFFC(A, B)); break; /* 0x800BB728 */
    case 0x07: pc = SEQ_RegCMD2(seq, r, &a, &b, pc); fn_8004D098(A, B); break;    /* 0x800BB75C */
    default: /* 0x08-0x0A y > 0x0A (0x800BB784): el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}
#endif
EXTERN_C_END
