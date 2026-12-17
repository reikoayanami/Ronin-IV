/* RKO (27/09/26 10:55) — T5.21: game/seq6.c = trozo de seq.c (0x800C6534-0x800C8DB0, G4NJDA): grupos de opcodes 0x50,
 * 0x4D, 0x4C, 0x4B, 0x4A, 0x49, 0x48, 0x47 y 0x46 (el último de seq.c antes de seq_main.c). En el DOL, su asm original;
 * en el port, C solo de los subopcodes que pidió la frontera (el resto avisa con SEQ_CASE_UNIMPL). C++ en el DOL
 * (nombres C en el mapa). */
#include "game/seq.h"

EXTERN_C_BEGIN
#if defined(__MWERKS__)
extern u8 jumptable_80210020[];
extern u8 jumptable_80210058[];
extern u8 jumptable_80210114[];
extern u8 jumptable_80210130[];
extern u8 jumptable_802101C8[];
extern u8 jumptable_80210214[];
extern u8 jumptable_80210234[];
extern u8 jumptable_80210268[];
extern u8 jumptable_802102F0[];
extern u8 jumptable_80210374[];
extern u8 lbl_80203404[0x20];
extern u8 lbl_80222BA8[0x18];
extern u8 lbl_802261C8[0x10];
extern u8 lbl_802261D8[0x2328];
extern s32 lbl_80277258;
extern s32 lbl_8027725C;
extern u8 lbl_80277AC1;
extern gf32 lbl_80279938;
extern gf32 lbl_8027993C;
extern gf64 lbl_80279940;
extern gf32 lbl_80279948;
extern gf32 lbl_8027994C;
extern gf32 lbl_80279950;
extern gf32 lbl_80279954;
extern gf32 lbl_80279958;
extern gf32 lbl_8027995C;
/* destinos de los `bl` del asm (declarados solo para MWCC) */
void fn_80109944();
void fn_801095B0();
void fn_80109898();
void fn_801094E0();
void fn_801095D8();
void fn_80109450();
void fn_80109434();
void fn_80109418();
void fn_80108408();
void fn_8006BE8C();
void fn_801D7D88();
void fn_801D8E70();
void fn_80064BD8();
void fn_800A0434();
void fn_800A0498();
void fn_80070D54();
void fn_80070EA0();
void fn_80070CE8();
void fn_80063F08();
void spawn_projectile();
void fn_80109370();
void fn_80109324();
void fn_80109278();
void fn_80108DAC();
void fn_80108BE0();
void fn_80108D1C();
void fn_801087BC();
void fn_80107A94();
void fn_80108660();
void fn_801085F8();
void fn_80108500();
void fn_801084EC();
void fn_801084C4();
void fn_80108C18();
void fn_80108450();
void fn_801084AC();
void fn_80108BF4();
void fn_80108444();
void fn_80108438();
void fn_8010842C();
void fn_80108414();
void fn_801085B4();
void fn_8010859C();
void fn_80108584();
void fn_80108C98();
void fn_80109104();
void fn_8010907C();
void fn_80108FF4();
void fn_80108FB0();
void fn_8010913C();
void fn_801090B4();
void fn_8010902C();
void fn_80108FE8();
void fn_80109128();
void fn_801090A0();
void fn_80109018();
void fn_80108FD4();
void fn_80109114();
void fn_8010908C();
void fn_80109004();
void fn_80108FC0();
void fn_80109300();
void fn_801092F0();
void fn_80109254();
void fn_80109148();
void fn_801090C0();
void fn_801090F8();
void fn_801090E4();
void fn_801090D0();
void fn_80109038();
void fn_80109070();
void fn_8010905C();
void fn_80109048();
void fn_80108F9C();
void fn_80108F88();
void fn_80108F74();
void fn_80108F60();
void fn_80108F4C();
void fn_80108F38();
void fn_8010884C();
void fn_80108824();
void fn_80106240();
void fn_801080FC();
void HSD_JObjSetFlagsAll();
void fn_8010D7B4();
void fn_8010D798();
void fn_8011489C();
void fn_8011486C();
void fn_8011484C();
void fn_8011482C();
void fn_801147D8();
void fn_801147C4();
void fn_801147AC();
void fn_80114794();
void play_hiki_or_hiki2_sound();
void fn_801084B8();
void fn_801067AC();
void fn_80107A04();
void call_zz_8010d708_();
void fn_80107958();
void fn_80107AA0();
void fn_801083D0();
void fn_801083B0();
void fn_80114A20();
void fn_801148FC();
void fn_801148CC();
void fn_80105FD8();
void fn_801224D8();
void fn_8011AAB8();
void fn_80105798();
void fn_80105904();
void fn_801228BC();
void fn_80128B68();
void fn_8011DEA0();
void fn_8012CEEC();
void fn_80122298();
void fn_80112EFC();
void fn_80131D18();
void fn_80099BA4();
void fn_8011CECC();
void fn_801043EC();
void fn_80103088();
void fn_801012F0();
void fn_80100180();
void fn_800FF178();
void fn_800FE1E8();
void fn_800FD1C0();
void fn_800FC160();
void fn_800FAC2C();
void psCreateGeneratorID();
void psAddGeneratorAppSRT();
void fn_80106DE4();
void fn_80106D84();
void fn_80106D68();
void fn_80106D50();
void fn_80106CD0();
void fn_80106C50();
void fn_80106AC4();
void fn_80106A14();
void fn_80106904();
void fn_801068D8();
void fn_80106A30();
void fn_801069A8();
void fn_8010687C();
void fn_80106DC4();
void HSD_Rand();
void fn_80106958();
void fn_80106944();
void fn_80106930();
void fn_80106834();
void fn_80106DA4();
void fn_80106814();
void fn_801084D8();
void fn_801067B8();
void fn_801087B0();
void fn_801087E4();
void fn_80108D6C();
void fn_80108718();
void fn_80106780();
void fn_80106758();
void fn_80106640();
void fn_801064EC();
void fn_8010646C();
void fn_801063B0();
void fn_801066BC();
void fn_80106820();
void fn_801061D4();
void fn_80042254();
void fn_800E6364();
void fn_800D41B8();
void fn_800D3CC0();
void damage_multiplier();
void fn_800E32E4();
void fn_800E3254();
void set_disable_water();
void get_disable_water();
void fn_8004F234();
void fn_8004F2D8();
asm seqw* seq_opcode_group_50(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    mr r28, r4
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0xd
    bgt lbl_800C6748
    lis r5, jumptable_80210020@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_80210020@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    addi r31, r3, 0x4
    b lbl_800C6748
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    addi r31, r3, 0x4
    b lbl_800C6748
    lis r3, lbl_80222BA8@ha
    addi r31, r31, 0x4
    addi r3, r3, lbl_80222BA8@l
    bl HeapDoNothing
    stw r3, lbl_8027725C(r13)
    b lbl_800C6748
    lis r3, lbl_80222BA8@ha
    addi r31, r31, 0x4
    addi r3, r3, lbl_80222BA8@l
    bl HeapDoNothing
    stw r3, lbl_80277258(r13)
    b lbl_800C6748
    addi r31, r31, 0x4
    b lbl_800C6748
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    mr r31, r3
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r31)
    lwz r4, 0x0(r3)
    clrlwi r3, r0, 24
    bl fn_800D41B8
    addi r31, r31, 0x4
    b lbl_800C6748
    lwz r3, 0x4(r31)
    bl fn_800D3CC0
    addi r31, r31, 0x8
    b lbl_800C6748
    lis r3, lbl_802261C8@ha
    li r28, 0x0
    addi r30, r3, lbl_802261C8@l
lbl_800C6628:
    lwz r3, 0x0(r30)
    lwz r29, 0xc(r3)
    b lbl_800C6658
lbl_800C6634:
    lwz r3, 0x0(r29)
    lwz r4, 0x0(r3)
    rlwinm. r0, r4, 0, 7, 7
    bne lbl_800C6654
    rlwinm. r0, r4, 0, 27, 27
    bne lbl_800C6654
    li r4, 0x12c
    bl damage_multiplier
lbl_800C6654:
    lwz r29, 0xc(r29)
lbl_800C6658:
    cmplwi r29, 0x0
    bne lbl_800C6634
    addi r28, r28, 0x1
    addi r30, r30, 0x4
    cmpwi r28, 0x4
    blt lbl_800C6628
    addi r31, r31, 0x4
    b lbl_800C6748
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_800E32E4
    b lbl_800C6748
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_800E3254
    b lbl_800C6748
    addi r31, r31, 0x4
    bl set_disable_water
    b lbl_800C6748
    addi r31, r31, 0x4
    bl get_disable_water
    stw r3, 0x4c(r28)
    stw r3, 0x54(r28)
    b lbl_800C6748
    addi r31, r31, 0x4
    b lbl_800C6748
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r0, 0x0(r4)
    cmplwi r0, 0x0
    beq lbl_800C6734
    lwz r3, 0x8(r1)
    lwz r3, 0x0(r3)
    bl fn_8004F234
    stw r3, 0x4c(r28)
    stw r3, 0x54(r28)
    b lbl_800C6748
lbl_800C6734:
    lwz r3, 0x8(r1)
    lwz r3, 0x0(r3)
    bl fn_8004F2D8
    stw r3, 0x4c(r28)
    stw r3, 0x54(r28)
lbl_800C6748:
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

asm seqw* seq_opcode_group_4D(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    mr r31, r5
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmpwi r0, 0x2
    beq lbl_800C6888
    bge lbl_800C67A4
    cmpwi r0, 0x0
    beq lbl_800C67B0
    bge lbl_800C6800
    b lbl_800C68E8
lbl_800C67A4:
    cmpwi r0, 0x4
    bge lbl_800C68E8
    b lbl_800C68CC
lbl_800C67B0:
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    addi r31, r3, 0x4
    lwz r0, 0x0(r3)
    lwz r3, 0x0(r4)
    mulli r0, r0, 0xb4
    lwz r4, 0xc(r1)
    lwz r3, 0x3c(r3)
    add r3, r3, r0
    lwz r3, 0xa8(r3)
    lfs f0, 0x50(r3)
    stfs f0, 0x0(r4)
    lfs f0, 0x60(r3)
    stfs f0, 0x4(r4)
    lfs f0, 0x70(r3)
    stfs f0, 0x8(r4)
    b lbl_800C68E8
lbl_800C6800:
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r0, 0x0(r3)
    lis r4, 0x4330
    lwz r5, 0x8(r1)
    addi r31, r3, 0x8
    slwi r0, r0, 4
    lwz r3, 0x4(r3)
    subfic r0, r0, 0x4000
    lwz r5, 0x0(r5)
    slwi r3, r3, 4
    stw r4, 0x20(r1)
    xoris r0, r0, 0x8000
    lfd f3, lbl_80279940(r2)
    stw r0, 0x24(r1)
    subf r0, r5, r3
    xoris r0, r0, 0x8000
    lfs f4, lbl_80279938(r2)
    lfd f0, 0x20(r1)
    stw r0, 0x2c(r1)
    fsubs f2, f0, f3
    lwz r3, 0xc(r1)
    stw r4, 0x28(r1)
    lfs f0, lbl_8027993C(r2)
    lfd f1, 0x28(r1)
    fmuls f2, f4, f2
    fsubs f1, f1, f3
    stfs f2, 0x0(r3)
    fmuls f1, f4, f1
    stfs f1, 0x4(r3)
    stfs f0, 0x8(r3)
    b lbl_800C68E8
lbl_800C6888:
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    addi r3, r1, 0x10
    lfs f0, 0x0(r4)
    stfs f0, 0x10(r1)
    lfs f0, 0x4(r4)
    stfs f0, 0x14(r1)
    lfs f0, 0x8(r4)
    stfs f0, 0x18(r1)
    bl fn_80042254
    lwz r4, 0xc(r1)
    stw r3, 0x0(r4)
    b lbl_800C68E8
lbl_800C68CC:
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_800E6364
lbl_800C68E8:
    lwz r0, 0x44(r1)
    mr r3, r31
    lwz r31, 0x3c(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm seqw* seq_opcode_group_4C(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    stfd f31, 0x60(r1)
    psq_st f31, 0x68(r1), 0, 0
    stw r31, 0x5c(r1)
    stw r30, 0x58(r1)
    stw r29, 0x54(r1)
    stw r28, 0x50(r1)
    lwz r0, 0x0(r5)
    mr r31, r5
    mr r29, r3
    mr r30, r4
    extrwi r0, r0, 8, 8
    cmplwi r0, 0x2e
    bgt lbl_800C73F8
    lis r5, jumptable_80210058@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_80210058@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r6, r31
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    lwz r5, 0x8(r1)
    mr r29, r3
    lwz r4, 0x0(r3)
    lwz r3, 0x0(r5)
    lwz r5, 0x4(r29)
    bl fn_80106DE4
    stw r3, 0x4c(r30)
    addi r31, r29, 0x8
    stw r3, 0x54(r30)
    b lbl_800C73F8
    mr r6, r31
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    mr r29, r3
    lwz r3, 0x8(r1)
    lwz r0, 0x0(r29)
    lwz r3, 0x0(r3)
    extsh r4, r0
    bl fn_80106D84
    stw r3, 0x4c(r30)
    addi r31, r29, 0x4
    stw r3, 0x54(r30)
    b lbl_800C73F8
    mr r6, r31
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    mr r29, r3
    lwz r3, 0x8(r1)
    lwz r4, 0x0(r29)
    lwz r0, 0x4(r29)
    lwz r3, 0x0(r3)
    extsh r4, r4
    extsh r5, r0
    bl fn_80106D68
    stw r3, 0x4c(r30)
    addi r31, r29, 0x8
    stw r3, 0x54(r30)
    b lbl_800C73F8
    mr r6, r31
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    lwz r4, 0x8(r1)
    mr r29, r3
    lfs f1, 0x0(r3)
    lwz r3, 0x0(r4)
    bl fn_80106D50
    stw r3, 0x4c(r30)
    addi r31, r29, 0x4
    stw r3, 0x54(r30)
    b lbl_800C73F8
    mr r6, r31
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    mr r29, r3
    lis r4, 0x4330
    lwz r3, 0x0(r3)
    lwz r0, 0x4(r29)
    xoris r3, r3, 0x8000
    lwz r5, 0x8(r1)
    xoris r0, r0, 0x8000
    stw r3, 0x24(r1)
    lfd f2, lbl_80279940(r2)
    stw r4, 0x20(r1)
    lwz r3, 0x0(r5)
    lfd f0, 0x20(r1)
    stw r0, 0x2c(r1)
    fsubs f1, f0, f2
    stw r4, 0x28(r1)
    lfd f0, 0x28(r1)
    fsubs f2, f0, f2
    bl fn_80106CD0
    stw r3, 0x4c(r30)
    addi r31, r29, 0x8
    stw r3, 0x54(r30)
    b lbl_800C73F8
    mr r6, r31
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    mr r29, r3
    lis r4, 0x4330
    lwz r3, 0x0(r3)
    lwz r0, 0x4(r29)
    xoris r3, r3, 0x8000
    lwz r5, 0x8(r1)
    xoris r0, r0, 0x8000
    stw r3, 0x2c(r1)
    lfd f2, lbl_80279940(r2)
    stw r4, 0x28(r1)
    lwz r3, 0x0(r5)
    lfd f0, 0x28(r1)
    stw r0, 0x24(r1)
    fsubs f1, f0, f2
    stw r4, 0x20(r1)
    lfd f0, 0x20(r1)
    fsubs f2, f0, f2
    bl fn_80106C50
    stw r3, 0x4c(r30)
    addi r31, r29, 0x8
    stw r3, 0x54(r30)
    b lbl_800C73F8
    mr r6, r31
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    lwz r5, 0x8(r1)
    mr r29, r3
    lwz r4, 0x0(r3)
    lwz r3, 0x0(r5)
    lwz r5, 0x4(r29)
    lwz r6, 0x8(r29)
    bl fn_80106AC4
    stw r3, 0x4c(r30)
    addi r31, r29, 0xc
    stw r3, 0x54(r30)
    b lbl_800C73F8
    mr r6, r31
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    lwz r5, 0x8(r1)
    mr r29, r3
    lwz r4, 0x0(r3)
    lwz r3, 0x0(r5)
    bl fn_80106A14
    stw r3, 0x4c(r30)
    addi r31, r29, 0x4
    stw r3, 0x54(r30)
    b lbl_800C73F8
    mr r6, r31
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    lwz r5, 0x8(r1)
    mr r29, r3
    lwz r4, 0x0(r3)
    lwz r3, 0x0(r5)
    lwz r5, 0x4(r29)
    bl fn_80106904
    stw r3, 0x4c(r30)
    addi r31, r29, 0x8
    stw r3, 0x54(r30)
    b lbl_800C73F8
    mr r6, r31
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    lwz r5, 0x8(r1)
    mr r29, r3
    lwz r4, 0x0(r3)
    lwz r3, 0x0(r5)
    lwz r5, 0x4(r29)
    bl fn_801068D8
    stw r3, 0x4c(r30)
    addi r31, r29, 0x8
    stw r3, 0x54(r30)
    b lbl_800C73F8
    mr r6, r31
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    lwz r4, 0x8(r1)
    mr r29, r3
    lfs f1, 0x0(r3)
    lwz r3, 0x0(r4)
    bl fn_80106A30
    stw r3, 0x4c(r30)
    addi r31, r29, 0x4
    stw r3, 0x54(r30)
    b lbl_800C73F8
    mr r6, r31
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    lwz r4, 0x8(r1)
    mr r29, r3
    lfs f1, 0x0(r3)
    lwz r3, 0x0(r4)
    lfs f2, 0x4(r29)
    lfs f3, 0x8(r29)
    bl fn_801069A8
    stw r3, 0x4c(r30)
    addi r31, r29, 0xc
    stw r3, 0x54(r30)
    b lbl_800C73F8
    mr r6, r31
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    lwz r5, 0x8(r1)
    mr r29, r3
    lwz r4, 0x0(r3)
    lwz r3, 0x0(r5)
    lfs f1, 0x4(r29)
    bl fn_8010687C
    stw r3, 0x4c(r30)
    addi r31, r29, 0x8
    stw r3, 0x54(r30)
    b lbl_800C73F8
    mr r6, r31
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    lwz r4, 0x14(r29)
    mr r29, r3
    lwz r3, 0x8(r1)
    lwz r5, 0x5c(r4)
    lwz r0, 0x4(r29)
    lwz r3, 0x0(r3)
    lwz r4, 0x0(r29)
    add r5, r5, r0
    bl fn_80106DC4
    stw r3, 0x4c(r30)
    addi r31, r29, 0x8
    stw r3, 0x54(r30)
    b lbl_800C73F8
    mr r6, r31
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    mr r29, r3
    lwz r0, 0x0(r3)
    cmpwi r0, 0x1
    beq lbl_800C6D28
    bge lbl_800C6CCC
    cmpwi r0, 0x0
    bge lbl_800C6CD8
    b lbl_800C6DC4
lbl_800C6CCC:
    cmpwi r0, 0x3
    bge lbl_800C6DC4
    b lbl_800C6D78
lbl_800C6CD8:
    lfs f31, 0x4(r29)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x2c(r1)
    lfs f0, 0x8(r29)
    stw r0, 0x28(r1)
    fsubs f1, f0, f31
    lfd f2, lbl_80279940(r2)
    lfd f0, 0x28(r1)
    lwz r3, 0x8(r1)
    fsubs f2, f0, f2
    lfs f0, lbl_80279948(r2)
    lwz r3, 0x0(r3)
    fmuls f1, f1, f2
    fdivs f0, f1, f0
    fadds f1, f31, f0
    bl fn_80106958
    mr r28, r3
    b lbl_800C6DC4
lbl_800C6D28:
    lfs f31, 0x4(r29)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x2c(r1)
    lfs f0, 0x8(r29)
    stw r0, 0x28(r1)
    fsubs f1, f0, f31
    lfd f2, lbl_80279940(r2)
    lfd f0, 0x28(r1)
    lwz r3, 0x8(r1)
    fsubs f2, f0, f2
    lfs f0, lbl_80279948(r2)
    lwz r3, 0x0(r3)
    fmuls f1, f1, f2
    fdivs f0, f1, f0
    fadds f1, f31, f0
    bl fn_80106944
    mr r28, r3
    b lbl_800C6DC4
lbl_800C6D78:
    lfs f31, 0x4(r29)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x2c(r1)
    lfs f0, 0x8(r29)
    stw r0, 0x28(r1)
    fsubs f1, f0, f31
    lfd f2, lbl_80279940(r2)
    lfd f0, 0x28(r1)
    lwz r3, 0x8(r1)
    fsubs f2, f0, f2
    lfs f0, lbl_80279948(r2)
    lwz r3, 0x0(r3)
    fmuls f1, f1, f2
    fdivs f0, f1, f0
    fadds f1, f31, f0
    bl fn_80106930
    mr r28, r3
lbl_800C6DC4:
    stw r28, 0x4c(r30)
    addi r31, r29, 0xc
    stw r28, 0x54(r30)
    b lbl_800C73F8
    mr r6, r31
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    mr r29, r3
    lwz r0, 0x0(r3)
    cmpwi r0, 0x1
    beq lbl_800C6E24
    bge lbl_800C6E00
    cmpwi r0, 0x0
    bge lbl_800C6E0C
    b lbl_800C6E50
lbl_800C6E00:
    cmpwi r0, 0x3
    bge lbl_800C6E50
    b lbl_800C6E3C
lbl_800C6E0C:
    lwz r3, 0x8(r1)
    lfs f1, 0x4(r29)
    lwz r3, 0x0(r3)
    bl fn_80106958
    mr r28, r3
    b lbl_800C6E50
lbl_800C6E24:
    lwz r3, 0x8(r1)
    lfs f1, 0x4(r29)
    lwz r3, 0x0(r3)
    bl fn_80106944
    mr r28, r3
    b lbl_800C6E50
lbl_800C6E3C:
    lwz r3, 0x8(r1)
    lfs f1, 0x4(r29)
    lwz r3, 0x0(r3)
    bl fn_80106930
    mr r28, r3
lbl_800C6E50:
    stw r28, 0x4c(r30)
    addi r31, r29, 0x8
    stw r28, 0x54(r30)
    b lbl_800C73F8
    mr r6, r31
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    mr r31, r3
    lwz r29, 0x8(r3)
    bl HSD_Rand
    lwz r5, 0xc(r31)
    lis r4, 0x4330
    xoris r0, r29, 0x8000
    stw r4, 0x28(r1)
    subf r5, r29, r5
    lfd f3, lbl_80279940(r2)
    mullw r3, r5, r3
    lfs f1, lbl_80279948(r2)
    stw r0, 0x24(r1)
    lwz r28, 0x0(r31)
    stw r4, 0x20(r1)
    xoris r0, r3, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x20(r1)
    lfd f2, 0x28(r1)
    fsubs f0, f0, f3
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    fadds f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x30(r1)
    lwz r29, 0x34(r1)
    bl HSD_Rand
    lwz r5, 0x4(r31)
    lis r4, 0x4330
    xoris r0, r28, 0x8000
    stw r4, 0x38(r1)
    subf r5, r28, r5
    lfd f3, lbl_80279940(r2)
    mullw r6, r5, r3
    stw r0, 0x44(r1)
    lwz r3, 0x8(r1)
    mr r5, r29
    stw r4, 0x40(r1)
    lfs f1, lbl_80279948(r2)
    xoris r0, r6, 0x8000
    lfd f0, 0x40(r1)
    stw r0, 0x3c(r1)
    fsubs f0, f0, f3
    lwz r3, 0x0(r3)
    lfd f2, 0x38(r1)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    fadds f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x48(r1)
    lwz r4, 0x4c(r1)
    bl fn_80106834
    stw r3, 0x4c(r30)
    addi r31, r31, 0x10
    stw r3, 0x54(r30)
    b lbl_800C73F8
    mr r6, r31
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    mr r29, r3
    lwz r28, 0x8(r3)
    bl HSD_Rand
    lwz r5, 0xc(r29)
    lis r4, 0x4330
    xoris r0, r28, 0x8000
    stw r4, 0x48(r1)
    subf r5, r28, r5
    lfd f3, lbl_80279940(r2)
    mullw r3, r5, r3
    lfs f1, lbl_80279948(r2)
    stw r0, 0x44(r1)
    lwz r28, 0x0(r29)
    stw r4, 0x40(r1)
    xoris r0, r3, 0x8000
    stw r0, 0x4c(r1)
    lfd f0, 0x40(r1)
    lfd f2, 0x48(r1)
    fsubs f0, f0, f3
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    fadds f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x38(r1)
    lwz r31, 0x3c(r1)
    bl HSD_Rand
    lwz r5, 0x4(r29)
    lis r4, 0x4330
    xoris r0, r28, 0x8000
    stw r4, 0x30(r1)
    subf r5, r28, r5
    lfd f3, lbl_80279940(r2)
    mullw r6, r5, r3
    stw r0, 0x2c(r1)
    lwz r3, 0x8(r1)
    mr r5, r31
    stw r4, 0x28(r1)
    lfs f1, lbl_80279948(r2)
    xoris r0, r6, 0x8000
    lfd f0, 0x28(r1)
    stw r0, 0x34(r1)
    fsubs f0, f0, f3
    lwz r3, 0x0(r3)
    lfd f2, 0x30(r1)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    fadds f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r4, 0x24(r1)
    bl fn_80106834
    stw r3, 0x4c(r30)
    addi r31, r29, 0x10
    stw r3, 0x54(r30)
    b lbl_800C73F8
    mr r6, r31
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    lwz r5, 0x8(r1)
    mr r31, r3
    lwz r4, 0x0(r3)
    lwz r3, 0x0(r5)
    lfs f1, 0x4(r31)
    bl fn_80106DA4
    stw r3, 0x4c(r30)
    addi r31, r31, 0x8
    stw r3, 0x54(r30)
    b lbl_800C73F8
    mr r6, r31
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    mr r31, r3
    lfs f31, 0x0(r3)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x4c(r1)
    lfs f0, 0x4(r31)
    stw r0, 0x48(r1)
    fsubs f1, f0, f31
    lfd f2, lbl_80279940(r2)
    lfd f0, 0x48(r1)
    lwz r3, 0x8(r1)
    fsubs f2, f0, f2
    lfs f0, lbl_80279948(r2)
    lwz r3, 0x0(r3)
    fmuls f1, f1, f2
    fdivs f0, f1, f0
    fadds f1, f31, f0
    bl fn_80106D50
    stw r3, 0x4c(r30)
    addi r31, r31, 0x8
    stw r3, 0x54(r30)
    b lbl_800C73F8
    addi r31, r31, 0x4
    bl fn_80106814
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C73F8
    lwz r3, 0x14(r29)
    lwz r0, 0x8(r31)
    lwz r4, 0x5c(r3)
    lwz r3, 0x4(r31)
    add r4, r4, r0
    bl fn_801084D8
    addi r31, r31, 0xc
    b lbl_800C73F8
    addi r31, r31, 0x4
    bl fn_801067B8
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C73F8
    lfs f31, 0x4(r31)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x4c(r1)
    lfs f0, 0x8(r31)
    stw r0, 0x48(r1)
    lfd f3, lbl_80279940(r2)
    fsubs f1, f0, f31
    lfd f2, 0x48(r1)
    lfs f0, lbl_80279948(r2)
    fsubs f2, f2, f3
    fmuls f1, f1, f2
    fdivs f0, f1, f0
    fadds f1, f31, f0
    bl fn_801087B0
    addi r31, r31, 0xc
    b lbl_800C73F8
    lwz r28, 0xc(r31)
    bl HSD_Rand
    lwz r5, 0x10(r31)
    lis r4, 0x4330
    xoris r0, r28, 0x8000
    stw r4, 0x48(r1)
    subf r5, r28, r5
    lfd f3, lbl_80279940(r2)
    mullw r3, r5, r3
    lfs f1, lbl_80279948(r2)
    stw r0, 0x44(r1)
    lwz r28, 0x4(r31)
    stw r4, 0x40(r1)
    xoris r0, r3, 0x8000
    stw r0, 0x4c(r1)
    lfd f0, 0x40(r1)
    lfd f2, 0x48(r1)
    fsubs f0, f0, f3
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    fadds f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x38(r1)
    lwz r30, 0x3c(r1)
    bl HSD_Rand
    lwz r4, 0x8(r31)
    lis r5, 0x4330
    xoris r0, r28, 0x8000
    stw r5, 0x30(r1)
    subf r4, r28, r4
    lfd f3, lbl_80279940(r2)
    mullw r3, r4, r3
    stw r0, 0x2c(r1)
    lfs f1, lbl_80279948(r2)
    mr r4, r30
    stw r5, 0x28(r1)
    lfd f0, 0x28(r1)
    xoris r0, r3, 0x8000
    fsubs f0, f0, f3
    stw r0, 0x34(r1)
    lfd f2, 0x30(r1)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    fadds f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r3, 0x24(r1)
    bl fn_801087E4
    addi r31, r31, 0x14
    b lbl_800C73F8
    lwz r28, 0xc(r31)
    bl HSD_Rand
    lwz r5, 0x10(r31)
    lis r4, 0x4330
    xoris r0, r28, 0x8000
    stw r4, 0x48(r1)
    subf r5, r28, r5
    lfd f3, lbl_80279940(r2)
    mullw r3, r5, r3
    lfs f1, lbl_80279948(r2)
    stw r0, 0x44(r1)
    lwz r28, 0x4(r31)
    stw r4, 0x40(r1)
    xoris r0, r3, 0x8000
    stw r0, 0x4c(r1)
    lfd f0, 0x40(r1)
    lfd f2, 0x48(r1)
    fsubs f0, f0, f3
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    fadds f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x38(r1)
    lwz r30, 0x3c(r1)
    bl HSD_Rand
    lwz r4, 0x8(r31)
    lis r5, 0x4330
    xoris r0, r28, 0x8000
    stw r5, 0x30(r1)
    subf r4, r28, r4
    lfd f3, lbl_80279940(r2)
    mullw r3, r4, r3
    stw r0, 0x2c(r1)
    lfs f1, lbl_80279948(r2)
    mr r4, r30
    stw r5, 0x28(r1)
    lfd f0, 0x28(r1)
    xoris r0, r3, 0x8000
    fsubs f0, f0, f3
    stw r0, 0x34(r1)
    lfd f2, 0x30(r1)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    fadds f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r3, 0x24(r1)
    bl fn_80108D6C
    addi r31, r31, 0x14
    b lbl_800C73F8
    mr r6, r31
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    lwz r4, 0x8(r1)
    mr r31, r3
    lfs f0, lbl_8027993C(r2)
    addi r5, r1, 0xc
    lfs f1, 0x0(r4)
    li r3, 0x0
    li r4, 0x0
    stfs f1, 0xc(r1)
    stfs f1, 0x10(r1)
    stfs f1, 0x14(r1)
    stfs f0, 0x18(r1)
    bl fn_80108718
    b lbl_800C73F8
    addi r31, r31, 0x4
    bl fn_80106780
    b lbl_800C73F8
    addi r31, r31, 0x4
    bl fn_80106758
    b lbl_800C73F8
    lwz r3, 0x4(r31)
    lwz r4, 0x8(r31)
    bl fn_80106640
    addi r31, r31, 0xc
    b lbl_800C73F8
    mr r6, r31
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    lwz r4, 0x8(r1)
    mr r31, r3
    lfs f1, 0x0(r4)
    bl fn_801064EC
    b lbl_800C73F8
    mr r6, r31
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    lwz r4, 0x8(r1)
    mr r31, r3
    lfs f1, 0x0(r4)
    bl fn_8010646C
    b lbl_800C73F8
    lwz r3, 0x4(r31)
    lfs f1, 0x8(r31)
    lfs f2, 0xc(r31)
    lwz r4, 0x10(r31)
    bl fn_801063B0
    addi r31, r31, 0x14
    b lbl_800C73F8
    lwz r3, 0x4(r31)
    lwz r4, 0x8(r31)
    lwz r5, 0xc(r31)
    bl fn_801066BC
    addi r31, r31, 0x10
    b lbl_800C73F8
    lwz r3, 0x4(r31)
    lwz r0, 0x8(r31)
    extsh r3, r3
    extsh r4, r0
    bl fn_80106820
    addi r31, r31, 0xc
    b lbl_800C73F8
    lwz r3, 0x4(r31)
    lwz r4, 0x8(r31)
    bl fn_801061D4
    addi r31, r31, 0xc
lbl_800C73F8:
    mr r3, r31
    psq_l f31, 0x68(r1), 0, 0
    lwz r0, 0x74(r1)
    lfd f31, 0x60(r1)
    lwz r31, 0x5c(r1)
    lwz r30, 0x58(r1)
    lwz r29, 0x54(r1)
    lwz r28, 0x50(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}

asm seqw* seq_opcode_group_4B(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    mr r31, r5
    stw r30, 0x28(r1)
    mr r30, r4
    stw r29, 0x24(r1)
    mr r29, r3
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0x12
    bgt lbl_800C7C3C
    lis r5, jumptable_802101C8@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_802101C8@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    lwz r3, 0x14(r29)
    lwz r0, 0x8(r31)
    lwz r4, 0x5c(r3)
    lwz r3, 0x4(r31)
    add r4, r4, r0
    bl fn_801083D0
    addi r31, r31, 0xc
    b lbl_800C7C3C
    lwz r3, 0x4(r31)
    bl fn_801083B0
    addi r31, r31, 0x8
    b lbl_800C7C3C
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_80114A20
    b lbl_800C7C3C
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_801148FC
    b lbl_800C7C3C
    addi r31, r31, 0x4
    bl fn_801148CC
    b lbl_800C7C3C
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    mr r31, r3
    lwz r3, 0x14(r29)
    lwz r0, 0x0(r31)
    lwz r6, 0xc(r1)
    cmplwi r0, 0x25
    lwz r5, 0x5c(r3)
    lwz r4, 0x4(r31)
    lwz r3, 0x0(r6)
    add r7, r5, r4
    bgt lbl_800C76E0
    lis r4, jumptable_80210130@ha
    slwi r0, r0, 2
    addi r4, r4, jumptable_80210130@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    li r0, 0x0
    lis r4, lbl_802261D8@ha
    stw r0, 0x4c(r30)
    addi r4, r4, lbl_802261D8@l
    stw r0, 0x54(r30)
    lwz r0, 0x34(r4)
    cmpwi r0, 0x2
    ble lbl_800C76E0
    mr r4, r7
    bl fn_80105FD8
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C76E0
    mr r4, r7
    bl fn_801224D8
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C76E0
    mr r4, r7
    bl fn_8011AAB8
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C76E0
    li r0, 0x0
    lis r4, lbl_802261D8@ha
    stw r0, 0x4c(r30)
    addi r4, r4, lbl_802261D8@l
    stw r0, 0x54(r30)
    lwz r5, 0x8(r4)
    rlwinm. r0, r5, 0, 1, 1
    bne lbl_800C76E0
    lwz r0, 0x34(r4)
    cmpwi r0, 0x2
    ble lbl_800C76E0
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_800C76E0
    lis r4, 0x8000
    addi r0, r4, 0xc
    and. r0, r5, r0
    beq lbl_800C75FC
    lwz r0, 0x10(r3)
    cmpwi r0, 0x0
    bne lbl_800C76E0
    mr r4, r7
    bl fn_80105798
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C76E0
lbl_800C75FC:
    mr r4, r7
    bl fn_80105904
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C76E0
    bl fn_801228BC
    b lbl_800C76E0
    mr r4, r7
    bl fn_80128B68
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C76E0
    lwz r0, 0x0(r7)
    cmpwi r0, 0x1
    beq lbl_800C763C
    b lbl_800C76E0
lbl_800C763C:
    bl fn_8011DEA0
    b lbl_800C76E0
    mr r4, r7
    bl fn_8012CEEC
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C76E0
    mr r4, r7
    bl fn_80122298
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C76E0
    mr r4, r7
    bl fn_80112EFC
    b lbl_800C76E0
    mr r4, r7
    bl fn_80131D18
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C76E0
    lwz r3, 0x0(r7)
    lwz r4, 0x4(r7)
    lwz r5, 0x8(r7)
    lwz r6, 0xc(r7)
    lwz r7, 0x10(r7)
    bl fn_80099BA4
    b lbl_800C76E0
    mr r4, r7
    bl fn_8011CECC
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C76E0
    mr r4, r7
    bl fn_801043EC
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C76E0
    mr r4, r7
    bl fn_80103088
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
lbl_800C76E0:
    addi r31, r31, 0x8
    b lbl_800C7C3C
    lwz r3, 0x14(r29)
    lwz r0, 0x4(r31)
    lwz r4, 0x5c(r3)
    lwz r3, 0x8(r31)
    cmplwi r0, 0x6
    add r3, r4, r3
    bgt lbl_800C7AA8
    lis r4, jumptable_80210114@ha
    slwi r0, r0, 2
    addi r4, r4, jumptable_80210114@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x38(r4)
    cmpwi r0, 0x7
    beq lbl_800C7780
    bge lbl_800C7780
    cmpwi r0, 0x5
    bge lbl_800C7760
    cmpwi r0, 0x0
    bge lbl_800C7748
    b lbl_800C7780
lbl_800C7748:
    lwz r4, 0x8(r3)
    srwi r0, r4, 31
    add r0, r0, r4
    srawi r0, r0, 1
    stw r0, 0x8(r3)
    b lbl_800C7790
lbl_800C7760:
    lis r4, 0x5555
    lwz r0, 0x8(r3)
    addi r4, r4, 0x5556
    mulhw r4, r4, r0
    srwi r0, r4, 31
    add r0, r4, r0
    stw r0, 0x8(r3)
    b lbl_800C7790
lbl_800C7780:
    lwz r0, 0x8(r3)
    srawi r0, r0, 2
    addze r0, r0
    stw r0, 0x8(r3)
lbl_800C7790:
    lwz r0, 0x8(r3)
    cmpwi r0, 0x0
    bgt lbl_800C77A4
    li r0, 0x1
    stw r0, 0x8(r3)
lbl_800C77A4:
    bl fn_801012F0
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C7AA8
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x38(r4)
    cmpwi r0, 0x7
    beq lbl_800C7818
    bge lbl_800C7818
    cmpwi r0, 0x5
    bge lbl_800C77F8
    cmpwi r0, 0x0
    bge lbl_800C77E0
    b lbl_800C7818
lbl_800C77E0:
    lwz r4, 0x8(r3)
    srwi r0, r4, 31
    add r0, r0, r4
    srawi r0, r0, 1
    stw r0, 0x8(r3)
    b lbl_800C7828
lbl_800C77F8:
    lis r4, 0x5555
    lwz r0, 0x8(r3)
    addi r4, r4, 0x5556
    mulhw r4, r4, r0
    srwi r0, r4, 31
    add r0, r4, r0
    stw r0, 0x8(r3)
    b lbl_800C7828
lbl_800C7818:
    lwz r0, 0x8(r3)
    srawi r0, r0, 2
    addze r0, r0
    stw r0, 0x8(r3)
lbl_800C7828:
    lwz r0, 0x8(r3)
    cmpwi r0, 0x0
    bgt lbl_800C783C
    li r0, 0x1
    stw r0, 0x8(r3)
lbl_800C783C:
    bl fn_80100180
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C7AA8
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x38(r4)
    cmpwi r0, 0x7
    beq lbl_800C78B0
    bge lbl_800C78B0
    cmpwi r0, 0x5
    bge lbl_800C7890
    cmpwi r0, 0x0
    bge lbl_800C7878
    b lbl_800C78B0
lbl_800C7878:
    lwz r4, 0x8(r3)
    srwi r0, r4, 31
    add r0, r0, r4
    srawi r0, r0, 1
    stw r0, 0x8(r3)
    b lbl_800C78C0
lbl_800C7890:
    lis r4, 0x5555
    lwz r0, 0x8(r3)
    addi r4, r4, 0x5556
    mulhw r4, r4, r0
    srwi r0, r4, 31
    add r0, r4, r0
    stw r0, 0x8(r3)
    b lbl_800C78C0
lbl_800C78B0:
    lwz r0, 0x8(r3)
    srawi r0, r0, 2
    addze r0, r0
    stw r0, 0x8(r3)
lbl_800C78C0:
    lwz r0, 0x8(r3)
    cmpwi r0, 0x0
    bgt lbl_800C78D4
    li r0, 0x1
    stw r0, 0x8(r3)
lbl_800C78D4:
    bl fn_800FF178
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C7AA8
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x38(r4)
    cmpwi r0, 0x7
    beq lbl_800C7948
    bge lbl_800C7948
    cmpwi r0, 0x5
    bge lbl_800C7928
    cmpwi r0, 0x0
    bge lbl_800C7910
    b lbl_800C7948
lbl_800C7910:
    lwz r4, 0x8(r3)
    srwi r0, r4, 31
    add r0, r0, r4
    srawi r0, r0, 1
    stw r0, 0x8(r3)
    b lbl_800C7958
lbl_800C7928:
    lis r4, 0x5555
    lwz r0, 0x8(r3)
    addi r4, r4, 0x5556
    mulhw r4, r4, r0
    srwi r0, r4, 31
    add r0, r4, r0
    stw r0, 0x8(r3)
    b lbl_800C7958
lbl_800C7948:
    lwz r0, 0x8(r3)
    srawi r0, r0, 2
    addze r0, r0
    stw r0, 0x8(r3)
lbl_800C7958:
    lwz r0, 0x8(r3)
    cmpwi r0, 0x0
    bgt lbl_800C796C
    li r0, 0x1
    stw r0, 0x8(r3)
lbl_800C796C:
    bl fn_800FE1E8
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C7AA8
    bl fn_800FD1C0
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C7AA8
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x38(r4)
    cmpwi r0, 0x7
    beq lbl_800C79E0
    bge lbl_800C79E0
    cmpwi r0, 0x5
    bge lbl_800C79CC
    cmpwi r0, 0x0
    bge lbl_800C79B8
    b lbl_800C79E0
lbl_800C79B8:
    lfs f1, 0xc(r3)
    lfs f0, lbl_8027994C(r2)
    fmuls f0, f1, f0
    stfs f0, 0xc(r3)
    b lbl_800C79F0
lbl_800C79CC:
    lfs f1, 0xc(r3)
    lfs f0, lbl_80279950(r2)
    fdivs f0, f1, f0
    stfs f0, 0xc(r3)
    b lbl_800C79F0
lbl_800C79E0:
    lfs f1, 0xc(r3)
    lfs f0, lbl_80279954(r2)
    fmuls f0, f1, f0
    stfs f0, 0xc(r3)
lbl_800C79F0:
    lfs f1, 0xc(r3)
    lfs f0, lbl_8027993C(r2)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_800C7A0C
    lfs f0, lbl_80279958(r2)
    stfs f0, 0xc(r3)
lbl_800C7A0C:
    bl fn_800FC160
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C7AA8
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x38(r4)
    cmpwi r0, 0x7
    beq lbl_800C7A70
    bge lbl_800C7A70
    cmpwi r0, 0x5
    bge lbl_800C7A5C
    cmpwi r0, 0x0
    bge lbl_800C7A48
    b lbl_800C7A70
lbl_800C7A48:
    lfs f1, 0xc(r3)
    lfs f0, lbl_8027994C(r2)
    fmuls f0, f1, f0
    stfs f0, 0xc(r3)
    b lbl_800C7A80
lbl_800C7A5C:
    lfs f1, 0xc(r3)
    lfs f0, lbl_80279950(r2)
    fdivs f0, f1, f0
    stfs f0, 0xc(r3)
    b lbl_800C7A80
lbl_800C7A70:
    lfs f1, 0xc(r3)
    lfs f0, lbl_80279954(r2)
    fmuls f0, f1, f0
    stfs f0, 0xc(r3)
lbl_800C7A80:
    lfs f1, 0xc(r3)
    lfs f0, lbl_8027993C(r2)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_800C7A9C
    lfs f0, lbl_80279958(r2)
    stfs f0, 0xc(r3)
lbl_800C7A9C:
    bl fn_800FAC2C
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
lbl_800C7AA8:
    addi r31, r31, 0xc
    b lbl_800C7C3C
    lwz r3, 0x4(r31)
    lwz r4, 0x8(r31)
    lwz r5, 0xc(r31)
    bl psCreateGeneratorID
    stw r3, 0x4c(r30)
    addi r31, r31, 0x10
    stw r3, 0x54(r30)
    b lbl_800C7C3C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0x8(r1)
    mr r31, r3
    lwz r4, 0xc(r1)
    lfs f0, 0x0(r5)
    lwz r3, 0x0(r4)
    stfs f0, 0x24(r3)
    lfs f0, 0x4(r5)
    stfs f0, 0x28(r3)
    lfs f0, 0x8(r5)
    stfs f0, 0x2c(r3)
    b lbl_800C7C3C
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    mr r31, r3
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r31)
    lwz r29, 0x0(r3)
    cmpwi r0, 0x1
    beq lbl_800C7B54
    bge lbl_800C7B68
    cmpwi r0, 0x0
    bge lbl_800C7B40
    b lbl_800C7B68
lbl_800C7B40:
    mr r3, r29
    li r4, 0x1
    bl psAddGeneratorAppSRT
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
lbl_800C7B54:
    mr r3, r29
    li r4, 0x0
    bl psAddGeneratorAppSRT
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
lbl_800C7B68:
    addi r31, r31, 0x4
    b lbl_800C7C3C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0x8(r1)
    mr r31, r3
    lwz r4, 0xc(r1)
    lfs f0, 0x0(r5)
    lwz r3, 0x0(r4)
    stfs f0, 0x8(r3)
    lfs f0, 0x4(r5)
    stfs f0, 0xc(r3)
    lfs f0, 0x8(r5)
    stfs f0, 0x10(r3)
    b lbl_800C7C3C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0x8(r1)
    mr r31, r3
    lwz r4, 0xc(r1)
    lfs f3, lbl_8027995C(r2)
    lfs f0, 0x0(r5)
    lfs f1, 0x4(r5)
    fmuls f2, f3, f0
    lfs f0, 0x8(r5)
    lwz r3, 0x0(r4)
    fmuls f1, f3, f1
    fmuls f0, f3, f0
    stfs f2, 0x14(r3)
    stfs f1, 0x18(r3)
    stfs f2, 0x10(r1)
    stfs f1, 0x14(r1)
    stfs f0, 0x18(r1)
    stfs f0, 0x1c(r3)
    b lbl_800C7C3C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0x8(r1)
    mr r31, r3
    lwz r4, 0xc(r1)
    lfs f0, 0x0(r5)
    lwz r3, 0x0(r4)
    stfs f0, 0x24(r3)
    lfs f0, 0x4(r5)
    stfs f0, 0x28(r3)
    lfs f0, 0x8(r5)
    stfs f0, 0x2c(r3)
lbl_800C7C3C:
    lwz r0, 0x34(r1)
    mr r3, r31
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm seqw* seq_opcode_group_4A(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmpwi r0, 0x2
    beq lbl_800C7CD4
    bge lbl_800C7C94
    cmpwi r0, 0x0
    beq lbl_800C7CA0
    bge lbl_800C7CC8
    b lbl_800C7D08
lbl_800C7C94:
    cmpwi r0, 0x4
    bge lbl_800C7D08
    b lbl_800C7CE0
lbl_800C7CA0:
    mr r6, r31
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    lwz r5, 0x8(r1)
    mr r31, r3
    lwz r4, 0x0(r3)
    lwz r3, 0x0(r5)
    bl fn_80107A04
    addi r31, r31, 0x4
    b lbl_800C7D08
lbl_800C7CC8:
    addi r31, r31, 0x4
    bl call_zz_8010d708_
    b lbl_800C7D08
lbl_800C7CD4:
    addi r31, r31, 0x4
    bl fn_80107958
    b lbl_800C7D08
lbl_800C7CE0:
    mr r6, r31
    addi r5, r1, 0x8
    bl SEQ_RegCMD1
    lwz r5, 0x8(r1)
    mr r31, r3
    lwz r4, 0x0(r3)
    lwz r3, 0x0(r5)
    lwz r5, 0x4(r31)
    bl fn_80107AA0
    addi r31, r31, 0x8
lbl_800C7D08:
    lwz r0, 0x24(r1)
    mr r3, r31
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm seqw* seq_opcode_group_49(_SEQ_T* seq, SREG_T* r, seqw* pc) {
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
    cmplwi r0, 0xc
    bgt lbl_800C80EC
    lis r5, jumptable_80210234@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_80210234@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    addi r31, r31, 0x4
    bl fn_8010884C
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C80EC
    addi r31, r31, 0x4
    bl fn_80108824
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C80EC
    lwz r3, 0x4(r31)
    bl fn_80106240
    addi r31, r31, 0x8
    b lbl_800C80EC
    lwz r3, 0x4(r31)
    lfs f1, 0x8(r31)
    lwz r4, 0xc(r31)
    bl fn_801080FC
    stw r3, 0x4c(r30)
    addi r31, r31, 0x10
    stw r3, 0x54(r30)
    b lbl_800C80EC
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    mr r30, r3
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r30)
    lwz r3, 0x0(r3)
    mulli r0, r0, 0xb4
    lwz r4, 0x4(r30)
    lwz r3, 0x3c(r3)
    add r3, r3, r0
    lwz r3, 0xa8(r3)
    bl HSD_JObjSetFlagsAll
    addi r31, r30, 0x8
    b lbl_800C80EC
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r31, r3
    lwz r4, 0x8(r1)
    lwz r5, 0x0(r5)
    lfs f0, 0x0(r4)
    li r4, 0x0
    lwz r0, 0x38(r5)
    mtctr r0
    cmpwi r0, 0x0
    ble lbl_800C80EC
lbl_800C7E30:
    lwz r3, 0x3c(r5)
    addi r0, r4, 0xb0
    lwzx r6, r3, r0
    b lbl_800C7E50
lbl_800C7E40:
    lwz r3, 0x8(r6)
    lwz r3, 0xc(r3)
    stfs f0, 0xc(r3)
    lwz r6, 0x4(r6)
lbl_800C7E50:
    cmplwi r6, 0x0
    bne lbl_800C7E40
    addi r4, r4, 0xb4
    bdnz lbl_800C7E30
    b lbl_800C80EC
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    addi r31, r3, 0x4
    lwz r0, 0x0(r3)
    lwz r4, 0x0(r4)
    mulli r3, r0, 0xb4
    lwz r5, 0x8(r1)
    lwz r0, 0x3c(r4)
    lfs f0, 0x0(r5)
    addi r3, r3, 0x4
    add r3, r0, r3
    stfs f0, 0x0(r3)
    lfs f0, 0x4(r5)
    stfs f0, 0x4(r3)
    lfs f0, 0x8(r5)
    stfs f0, 0x8(r3)
    b lbl_800C80EC
    lwz r0, 0x4(r31)
    cmpwi r0, 0x0
    bge lbl_800C7ECC
    lwz r3, 0x24(r3)
    bl fn_8010D7B4
    b lbl_800C7ED8
lbl_800C7ECC:
    lwz r4, 0x8(r31)
    mr r3, r0
    bl fn_8010D798
lbl_800C7ED8:
    addi r31, r31, 0xc
    b lbl_800C80EC
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r31, r3
    lwz r4, 0x8(r1)
    lwz r3, 0x0(r5)
    lwz r4, 0x0(r4)
    cmplwi r3, 0x0
    bne lbl_800C7F14
    li r0, 0x0
    b lbl_800C7F18
lbl_800C7F14:
    lwz r0, 0x1c(r3)
lbl_800C7F18:
    cmpwi r0, 0x17
    beq lbl_800C8058
    bge lbl_800C7F30
    cmpwi r0, 0x0
    beq lbl_800C7F3C
    b lbl_800C80EC
lbl_800C7F30:
    cmpwi r0, 0x20
    beq lbl_800C8058
    b lbl_800C80EC
lbl_800C7F3C:
    cmplwi r4, 0x7
    bgt lbl_800C80EC
    lis r3, jumptable_80210214@ha
    slwi r0, r4, 2
    addi r3, r3, jumptable_80210214@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r5, 0x5c(r30)
    lwz r4, 0x0(r31)
    lwz r3, 0x0(r5)
    lwz r5, 0x4(r5)
    bl fn_8011489C
    lwz r3, 0x5c(r30)
    addi r31, r31, 0x4
    addi r0, r3, 0x8
    stw r0, 0x5c(r30)
    b lbl_800C80EC
    lwz r3, 0x5c(r30)
    lwz r4, 0x0(r31)
    lwz r3, 0x0(r3)
    bl fn_8011486C
    stw r3, 0x4c(r30)
    addi r31, r31, 0x4
    stw r3, 0x54(r30)
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800C80EC
    lwz r5, 0x5c(r30)
    lwz r4, 0x0(r31)
    lwz r3, 0x0(r5)
    lwz r5, 0x4(r5)
    bl fn_8011484C
    lwz r3, 0x5c(r30)
    addi r31, r31, 0x4
    addi r0, r3, 0x8
    stw r0, 0x5c(r30)
    b lbl_800C80EC
    lwz r3, 0x5c(r30)
    lwz r4, 0x0(r31)
    lwz r3, 0x0(r3)
    bl fn_8011482C
    stw r3, 0x4c(r30)
    addi r31, r31, 0x4
    stw r3, 0x54(r30)
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800C80EC
    lwz r5, 0x5c(r30)
    lwz r4, 0x0(r31)
    lwz r3, 0x0(r5)
    lwz r5, 0x4(r5)
    bl fn_801147D8
    lwz r3, 0x5c(r30)
    addi r31, r31, 0x4
    addi r0, r3, 0x8
    stw r0, 0x5c(r30)
    b lbl_800C80EC
    lwz r3, 0x5c(r30)
    lwz r4, 0x0(r31)
    lwz r3, 0x0(r3)
    bl fn_801147C4
    stw r3, 0x4c(r30)
    addi r31, r31, 0x4
    stw r3, 0x54(r30)
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800C80EC
lbl_800C8058:
    cmpwi r4, 0x1
    beq lbl_800C8090
    bge lbl_800C80EC
    cmpwi r4, 0x0
    bge lbl_800C8070
    b lbl_800C80EC
lbl_800C8070:
    lwz r4, 0x5c(r30)
    lwz r3, 0x0(r4)
    lwz r4, 0x4(r4)
    bl fn_801147AC
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x8
    stw r0, 0x5c(r30)
    b lbl_800C80EC
lbl_800C8090:
    lwz r3, 0x5c(r30)
    lwz r3, 0x0(r3)
    bl fn_80114794
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800C80EC
    lwz r3, 0x4(r31)
    lwz r4, 0x8(r31)
    bl play_hiki_or_hiki2_sound
    addi r31, r31, 0xc
    b lbl_800C80EC
    addi r31, r31, 0x4
    bl fn_801084B8
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800C80EC
    addi r31, r31, 0x4
    bl fn_801067AC
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
lbl_800C80EC:
    lwz r0, 0x24(r1)
    mr r3, r31
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm seqw* seq_opcode_group_48(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    stw r30, 0x8(r1)
    mr r30, r4
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0x21
    bgt lbl_800C83E8
    lis r3, jumptable_80210268@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80210268@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r3, 0x4(r31)
    bl fn_80109104
    stw r3, 0x4c(r30)
    addi r31, r31, 0x8
    stw r3, 0x54(r30)
    b lbl_800C83E8
    lwz r3, 0x4(r31)
    bl fn_8010907C
    stw r3, 0x4c(r30)
    addi r31, r31, 0x8
    stw r3, 0x54(r30)
    b lbl_800C83E8
    lwz r3, 0x4(r31)
    bl fn_80108FF4
    stw r3, 0x4c(r30)
    addi r31, r31, 0x8
    stw r3, 0x54(r30)
    b lbl_800C83E8
    lwz r3, 0x4(r31)
    bl fn_80108FB0
    stw r3, 0x4c(r30)
    addi r31, r31, 0x8
    stw r3, 0x54(r30)
    b lbl_800C83E8
    lwz r3, 0x4(r31)
    bl fn_8010913C
    addi r31, r31, 0x8
    b lbl_800C83E8
    lwz r3, 0x4(r31)
    bl fn_801090B4
    addi r31, r31, 0x8
    b lbl_800C83E8
    lwz r3, 0x4(r31)
    bl fn_8010902C
    addi r31, r31, 0x8
    b lbl_800C83E8
    lwz r3, 0x4(r31)
    bl fn_80108FE8
    addi r31, r31, 0x8
    b lbl_800C83E8
    lwz r3, 0x4(r31)
    bl fn_80109128
    addi r31, r31, 0x8
    b lbl_800C83E8
    lwz r3, 0x4(r31)
    bl fn_801090A0
    addi r31, r31, 0x8
    b lbl_800C83E8
    lwz r3, 0x4(r31)
    bl fn_80109018
    addi r31, r31, 0x8
    b lbl_800C83E8
    lwz r3, 0x4(r31)
    bl fn_80108FD4
    addi r31, r31, 0x8
    b lbl_800C83E8
    lwz r3, 0x4(r31)
    bl fn_80109114
    addi r31, r31, 0x8
    b lbl_800C83E8
    lwz r3, 0x4(r31)
    bl fn_8010908C
    addi r31, r31, 0x8
    b lbl_800C83E8
    lwz r3, 0x4(r31)
    bl fn_80109004
    addi r31, r31, 0x8
    b lbl_800C83E8
    lwz r3, 0x4(r31)
    bl fn_80108FC0
    addi r31, r31, 0x8
    b lbl_800C83E8
    lwz r3, 0x4(r31)
    lwz r4, 0x8(r31)
    bl fn_80109300
    addi r31, r31, 0xc
    b lbl_800C83E8
    lwz r3, 0x4(r31)
    bl fn_801092F0
    stw r3, 0x4c(r30)
    addi r31, r31, 0x8
    stw r3, 0x54(r30)
    b lbl_800C83E8
    lwz r3, 0x4(r31)
    lwz r4, 0x8(r31)
    lwz r5, 0xc(r31)
    bl fn_80109254
    addi r31, r31, 0x10
    b lbl_800C83E8
    lwz r3, 0x4(r31)
    lwz r4, 0x8(r31)
    lwz r5, 0xc(r31)
    lwz r6, 0x10(r31)
    bl fn_80109148
    addi r31, r31, 0x14
    b lbl_800C83E8
    lwz r3, 0x4(r31)
    bl fn_801090C0
    stw r3, 0x4c(r30)
    addi r31, r31, 0x8
    stw r3, 0x54(r30)
    b lbl_800C83E8
    lwz r3, 0x4(r31)
    bl fn_801090F8
    addi r31, r31, 0x8
    b lbl_800C83E8
    lwz r3, 0x4(r31)
    bl fn_801090E4
    addi r31, r31, 0x8
    b lbl_800C83E8
    lwz r3, 0x4(r31)
    bl fn_801090D0
    addi r31, r31, 0x8
    b lbl_800C83E8
    lwz r3, 0x4(r31)
    bl fn_80109038
    stw r3, 0x4c(r30)
    addi r31, r31, 0x8
    stw r3, 0x54(r30)
    b lbl_800C83E8
    lwz r3, 0x4(r31)
    bl fn_80109070
    addi r31, r31, 0x8
    b lbl_800C83E8
    lwz r3, 0x4(r31)
    bl fn_8010905C
    addi r31, r31, 0x8
    b lbl_800C83E8
    lwz r3, 0x4(r31)
    bl fn_80109048
    addi r31, r31, 0x8
    b lbl_800C83E8
    lwz r3, 0x4(r31)
    bl fn_80108F9C
    stw r3, 0x4c(r30)
    addi r31, r31, 0x8
    stw r3, 0x54(r30)
    b lbl_800C83E8
    lwz r3, 0x4(r31)
    bl fn_80108F88
    stw r3, 0x4c(r30)
    addi r31, r31, 0x8
    stw r3, 0x54(r30)
    b lbl_800C83E8
    lwz r3, 0x4(r31)
    bl fn_80108F74
    stw r3, 0x4c(r30)
    addi r31, r31, 0x8
    stw r3, 0x54(r30)
    b lbl_800C83E8
    lwz r3, 0x4(r31)
    bl fn_80108F60
    stw r3, 0x4c(r30)
    addi r31, r31, 0x8
    stw r3, 0x54(r30)
    b lbl_800C83E8
    lwz r3, 0x4(r31)
    bl fn_80108F4C
    stw r3, 0x4c(r30)
    addi r31, r31, 0x8
    stw r3, 0x54(r30)
    b lbl_800C83E8
    lwz r3, 0x4(r31)
    bl fn_80108F38
    stw r3, 0x4c(r30)
    addi r31, r31, 0x8
    stw r3, 0x54(r30)
lbl_800C83E8:
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm seqw* seq_opcode_group_47(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stfd f31, 0x30(r1)
    psq_st f31, 0x38(r1), 0, 0
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    stw r29, 0x24(r1)
    lwz r0, 0x0(r5)
    mr r31, r5
    mr r29, r3
    mr r30, r4
    extrwi r0, r0, 8, 8
    cmplwi r0, 0x20
    bgt lbl_800C8880
    lis r5, jumptable_802102F0@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_802102F0@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r5, 0xc(r1)
    mr r31, r3
    lwz r4, 0x24(r29)
    lwz r3, 0x0(r5)
    lwz r5, 0x0(r31)
    lwz r6, 0x4(r31)
    lwz r7, 0x8(r31)
    lwz r8, 0xc(r31)
    lwz r9, 0x10(r31)
    bl spawn_projectile
    stw r3, 0x4c(r30)
    addi r31, r31, 0x14
    stw r3, 0x54(r30)
    b lbl_800C8880
    lwz r3, 0x4(r31)
    bl fn_80109370
    addi r31, r31, 0x8
    b lbl_800C8880
    addi r31, r31, 0x4
    bl fn_80109324
    b lbl_800C8880
    lwz r3, 0x4(r31)
    bl fn_80109278
    addi r31, r31, 0x8
    b lbl_800C8880
    lwz r3, 0x4(r31)
    lwz r4, 0x8(r31)
    lwz r5, 0xc(r31)
    bl fn_80108DAC
    addi r31, r31, 0x10
    b lbl_800C8880
    lwz r3, 0x4(r31)
    bl fn_80108BE0
    addi r31, r31, 0x8
    b lbl_800C8880
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80108D6C
    b lbl_800C8880
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_801087E4
    b lbl_800C8880
    lwz r3, 0x4(r31)
    lfs f1, 0x8(r31)
    bl fn_80108D1C
    addi r31, r31, 0xc
    b lbl_800C8880
    lwz r3, 0x4(r31)
    lfs f1, 0x8(r31)
    bl fn_801087BC
    addi r31, r31, 0xc
    b lbl_800C8880
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lfs f1, 0x0(r4)
    bl fn_801087B0
    b lbl_800C8880
    lwz r3, 0x4(r31)
    li r4, 0x40
    li r5, 0x0
    bl fn_80109254
    addi r31, r31, 0x8
    b lbl_800C8880
    lwz r3, 0x4(r31)
    addi r5, r31, 0xc
    lwz r4, 0x8(r31)
    bl fn_80108718
    addi r31, r31, 0x1c
    b lbl_800C8880
    lwz r3, 0x4(r31)
    bl fn_80107A94
    addi r31, r31, 0x8
    b lbl_800C8880
    lwz r3, 0x4(r31)
    lwz r4, 0x8(r31)
    bl fn_80108660
    addi r31, r31, 0xc
    b lbl_800C8880
    lfs f1, 0x4(r31)
    lfs f2, 0x8(r31)
    lfs f3, 0xc(r31)
    bl fn_801085F8
    addi r31, r31, 0x10
    b lbl_800C8880
    lwz r3, 0x4(r31)
    lfs f1, 0x8(r31)
    lfs f2, 0xc(r31)
    lfs f3, 0x10(r31)
    bl fn_80108500
    addi r31, r31, 0x14
    b lbl_800C8880
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r3)
    lwz r4, 0x0(r4)
    bl fn_801084EC
    addi r31, r31, 0x4
    b lbl_800C8880
    lwz r3, 0x4(r31)
    bl fn_801084C4
    stw r3, 0x4c(r30)
    addi r31, r31, 0x8
    stw r3, 0x54(r30)
    b lbl_800C8880
    lwz r3, 0x4(r31)
    lwz r4, 0x8(r31)
    bl fn_80108C18
    addi r31, r31, 0xc
    b lbl_800C8880
    lwz r3, 0x4(r31)
    lwz r4, 0x8(r31)
    lfs f1, 0xc(r31)
    lfs f2, 0x10(r31)
    lfs f3, 0x14(r31)
    lfs f4, 0x18(r31)
    lfs f5, 0x1c(r31)
    lfs f6, 0x20(r31)
    bl fn_80108450
    addi r31, r31, 0x24
    b lbl_800C8880
    lwz r3, 0x14(r29)
    lwz r0, 0x4(r31)
    lwz r3, 0x5c(r3)
    add r3, r3, r0
    bl fn_801084AC
    addi r31, r31, 0x8
    b lbl_800C8880
    li r3, 0x0
    addi r31, r31, 0x4
    bl fn_801084AC
    b lbl_800C8880
    addi r31, r31, 0x4
    bl fn_80108BF4
    b lbl_800C8880
    lwz r3, 0x4(r31)
    bl fn_80108444
    addi r31, r31, 0x8
    b lbl_800C8880
    lwz r3, 0x4(r31)
    bl fn_80108438
    addi r31, r31, 0x8
    b lbl_800C8880
    lwz r3, 0x4(r31)
    bl fn_8010842C
    addi r31, r31, 0x8
    b lbl_800C8880
    lwz r3, 0x4(r31)
    bl fn_80108414
    addi r31, r31, 0x8
    b lbl_800C8880
    addi r31, r31, 0x4
    bl HSD_Rand
    clrlwi r0, r3, 16
    lis r3, lbl_80203404@ha
    mulli r0, r0, 0xf
    li r4, -0x1
    addi r3, r3, lbl_80203404@l
    srawi r0, r0, 16
    addze r0, r0
    slwi r0, r0, 1
    lhax r3, r3, r0
    bl fn_80108660
    b lbl_800C8880
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    beq lbl_800C87B0
    bge lbl_800C8760
    cmpwi r0, 0x0
    bge lbl_800C876C
    b lbl_800C8834
lbl_800C8760:
    cmpwi r0, 0x3
    bge lbl_800C8834
    b lbl_800C87F4
lbl_800C876C:
    lfs f31, 0x8(r31)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x14(r1)
    lfs f0, 0xc(r31)
    stw r0, 0x10(r1)
    lfd f3, lbl_80279940(r2)
    fsubs f1, f0, f31
    lfd f2, 0x10(r1)
    lfs f0, lbl_80279948(r2)
    fsubs f2, f2, f3
    fmuls f1, f1, f2
    fdivs f0, f1, f0
    fadds f1, f31, f0
    bl fn_801085B4
    b lbl_800C8834
lbl_800C87B0:
    lfs f31, 0x8(r31)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x14(r1)
    lfs f0, 0xc(r31)
    stw r0, 0x10(r1)
    lfd f3, lbl_80279940(r2)
    fsubs f1, f0, f31
    lfd f2, 0x10(r1)
    lfs f0, lbl_80279948(r2)
    fsubs f2, f2, f3
    fmuls f1, f1, f2
    fdivs f0, f1, f0
    fadds f1, f31, f0
    bl fn_8010859C
    b lbl_800C8834
lbl_800C87F4:
    lfs f31, 0x8(r31)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x14(r1)
    lfs f0, 0xc(r31)
    stw r0, 0x10(r1)
    lfd f3, lbl_80279940(r2)
    fsubs f1, f0, f31
    lfd f2, 0x10(r1)
    lfs f0, lbl_80279948(r2)
    fsubs f2, f2, f3
    fmuls f1, f1, f2
    fdivs f0, f1, f0
    fadds f1, f31, f0
    bl fn_80108584
lbl_800C8834:
    addi r31, r31, 0x10
    b lbl_800C8880
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r3)
    lfs f1, 0x0(r4)
    bl fn_80108D1C
    addi r31, r31, 0x4
    b lbl_800C8880
    lwz r3, 0x4(r31)
    lfs f1, 0x8(r31)
    lfs f2, 0xc(r31)
    lfs f3, 0x10(r31)
    lfs f4, 0x14(r31)
    bl fn_80108C98
    addi r31, r31, 0x18
lbl_800C8880:
    mr r3, r31
    psq_l f31, 0x38(r1), 0, 0
    lwz r0, 0x44(r1)
    lfd f31, 0x30(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm seqw* seq_opcode_group_46(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stmw r26, 0x18(r1)
    mr r26, r5
    mr r27, r4
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0xa
    bgt lbl_800C8D98
    lis r5, jumptable_80210374@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_80210374@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    addi r26, r26, 0x4
    bl fn_80109944
    b lbl_800C8D98
    addi r26, r26, 0x4
    bl fn_801095B0
    b lbl_800C8D98
    mr r6, r26
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r5, 0xc(r1)
    mr r26, r3
    lwz r4, 0x0(r3)
    lwz r3, 0x0(r5)
    lwz r5, 0x4(r26)
    bl fn_80109898
    addi r26, r26, 0x8
    b lbl_800C8D98
    mr r6, r26
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r26, r3
    lwz r3, 0x0(r4)
    bl fn_801094E0
    b lbl_800C8D98
    mr r6, r26
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r5, 0xc(r1)
    mr r26, r3
    lwz r4, 0x0(r3)
    lwz r3, 0x0(r5)
    lwz r5, 0x4(r26)
    lwz r6, 0x8(r26)
    bl fn_801095D8
    addi r26, r26, 0xc
    b lbl_800C8D98
    mr r6, r26
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r5, 0xc(r1)
    mr r26, r3
    lwz r4, 0x0(r3)
    lwz r3, 0x0(r5)
    lwz r5, 0x4(r26)
    bl fn_80109450
    addi r26, r26, 0x8
    b lbl_800C8D98
    mr r7, r26
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0x8(r1)
    mr r26, r3
    lwz r3, 0xc(r1)
    lwz r4, 0x0(r26)
    lwz r3, 0x0(r3)
    lwz r5, 0x0(r5)
    bl fn_80109434
    addi r26, r26, 0x4
    b lbl_800C8D98
    mr r6, r26
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r5, 0xc(r1)
    mr r26, r3
    lwz r4, 0x0(r3)
    lwz r3, 0x0(r5)
    bl fn_80109418
    stw r3, 0x4c(r27)
    addi r26, r26, 0x4
    stw r3, 0x54(r27)
    b lbl_800C8D98
    mr r6, r26
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    mr r26, r3
    bl fn_80108408
    lwz r4, 0xc(r1)
    stw r3, 0x0(r4)
    stw r3, 0x4c(r27)
    stw r3, 0x54(r27)
    b lbl_800C8D98
    mr r7, r26
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    lis r5, lbl_802261D8@ha
    addi r5, r5, lbl_802261D8@l
    mr r31, r3
    lwz r4, 0x0(r4)
    li r0, 0x1
    lwz r3, 0x221c(r5)
    cmpwi r4, 0x0
    lwz r27, 0x3c(r3)
    blt lbl_800C8A70
    mr r0, r4
lbl_800C8A70:
    lis r3, lbl_802261D8@ha
    mr r26, r0
    addi r30, r3, lbl_802261D8@l
    lis r29, 0x1
lbl_800C8A80:
    lwz r3, 0xc(r1)
    mr r4, r26
    lwz r3, 0x0(r3)
    bl fn_8006BE8C
    mr. r28, r3
    beq lbl_800C8BD8
    lwz r6, 0x0(r28)
    addi r3, r29, -0x8000
    lwz r0, 0x0(r31)
    li r4, 0x1e
    li r5, 0x0
    or r0, r6, r0
    stw r0, 0x0(r28)
    lwz r6, 0x0(r28)
    lwz r0, 0x4(r31)
    andc r0, r6, r0
    stw r0, 0x0(r28)
    bl fn_801D7D88
    stw r3, 0x30(r28)
    lwz r3, 0x30(r28)
    lbz r4, lbl_80277AC1(r13)
    lwz r5, 0x34(r28)
    bl fn_801D8E70
    lwz r3, 0x30(r28)
    mr r4, r28
    bl fn_80064BD8
    lwz r0, 0x8(r31)
    cmplwi r0, 0x0
    beq lbl_800C8B0C
    lwz r0, 0x0(r28)
    oris r0, r0, 0x4
    stw r0, 0x0(r28)
    lwz r3, 0x30(r28)
    bl fn_800A0434
    b lbl_800C8B14
lbl_800C8B0C:
    lwz r3, 0x30(r28)
    bl fn_800A0498
lbl_800C8B14:
    lwz r0, 0xc(r31)
    cmplwi r0, 0x0
    beq lbl_800C8BC0
    lwz r3, 0x0(r28)
    cmplwi r27, 0x0
    li r0, 0x1
    ori r3, r3, 0x800
    stw r3, 0x0(r28)
    stw r0, 0x110(r28)
    beq lbl_800C8BB4
    lwz r0, 0x14(r30)
    cmpwi r0, 0x14
    beq lbl_800C8BB4
    cmpwi r0, 0x16
    beq lbl_800C8BB4
    lwz r3, 0x6c(r27)
    cmpwi r3, 0x0
    blt lbl_800C8B84
    li r4, 0x0
    bl fn_80070D54
    mr r0, r3
    mr r3, r28
    mr r4, r0
    li r5, 0x0
    li r6, 0x0
    bl fn_80070EA0
    lwz r0, 0x70(r27)
    stw r0, 0x11c(r28)
lbl_800C8B84:
    lwz r3, 0x74(r27)
    cmpwi r3, 0x0
    blt lbl_800C8BB4
    li r4, 0x0
    bl fn_80070D54
    mr r4, r3
    mr r3, r28
    li r5, 0x1
    li r6, 0x0
    bl fn_80070EA0
    lwz r0, 0x78(r27)
    stw r0, 0x120(r28)
lbl_800C8BB4:
    mr r3, r28
    li r4, 0x0
    bl fn_80070CE8
lbl_800C8BC0:
    lwz r3, 0x8(r1)
    lwz r0, 0x0(r3)
    cmpwi r0, 0x0
    bge lbl_800C8BD8
    addi r26, r26, 0x1
    b lbl_800C8A80
lbl_800C8BD8:
    addi r26, r31, 0x10
    b lbl_800C8D98
    mr r7, r26
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    lis r5, lbl_802261D8@ha
    addi r5, r5, lbl_802261D8@l
    mr r29, r3
    lwz r4, 0x0(r4)
    li r0, 0x1
    lwz r3, 0x221c(r5)
    cmpwi r4, 0x0
    lwz r27, 0x3c(r3)
    blt lbl_800C8C1C
    mr r0, r4
lbl_800C8C1C:
    lis r3, lbl_802261D8@ha
    mr r28, r0
    addi r30, r3, lbl_802261D8@l
    lis r31, 0x1
lbl_800C8C2C:
    lwz r3, 0xc(r1)
    mr r4, r28
    lwz r3, 0x0(r3)
    bl fn_8006BE8C
    mr. r26, r3
    beq lbl_800C8D94
    lwz r6, 0x0(r26)
    addi r3, r31, -0x8000
    lwz r0, 0x0(r29)
    li r4, 0x1e
    li r5, 0x0
    or r0, r6, r0
    stw r0, 0x0(r26)
    lwz r6, 0x0(r26)
    lwz r0, 0x4(r29)
    andc r0, r6, r0
    stw r0, 0x0(r26)
    bl fn_801D7D88
    stw r3, 0x30(r26)
    lwz r3, 0x30(r26)
    lbz r4, lbl_80277AC1(r13)
    lwz r5, 0x34(r26)
    bl fn_801D8E70
    lwz r3, 0x30(r26)
    mr r4, r26
    bl fn_80064BD8
    lwz r4, 0x8(r29)
    mr r3, r26
    lwz r5, 0xc(r29)
    bl fn_80063F08
    lwz r0, 0x10(r29)
    cmplwi r0, 0x0
    beq lbl_800C8CC8
    lwz r0, 0x0(r26)
    oris r0, r0, 0x4
    stw r0, 0x0(r26)
    lwz r3, 0x30(r26)
    bl fn_800A0434
    b lbl_800C8CD0
lbl_800C8CC8:
    lwz r3, 0x30(r26)
    bl fn_800A0498
lbl_800C8CD0:
    lwz r0, 0x14(r29)
    cmplwi r0, 0x0
    beq lbl_800C8D7C
    lwz r3, 0x0(r26)
    cmplwi r27, 0x0
    li r0, 0x1
    ori r3, r3, 0x800
    stw r3, 0x0(r26)
    stw r0, 0x110(r26)
    beq lbl_800C8D70
    lwz r0, 0x14(r30)
    cmpwi r0, 0x14
    beq lbl_800C8D70
    cmpwi r0, 0x16
    beq lbl_800C8D70
    lwz r3, 0x6c(r27)
    cmpwi r3, 0x0
    blt lbl_800C8D40
    li r4, 0x0
    bl fn_80070D54
    mr r0, r3
    mr r3, r26
    mr r4, r0
    li r5, 0x0
    li r6, 0x0
    bl fn_80070EA0
    lwz r0, 0x70(r27)
    stw r0, 0x11c(r26)
lbl_800C8D40:
    lwz r3, 0x74(r27)
    cmpwi r3, 0x0
    blt lbl_800C8D70
    li r4, 0x0
    bl fn_80070D54
    mr r4, r3
    mr r3, r26
    li r5, 0x1
    li r6, 0x0
    bl fn_80070EA0
    lwz r0, 0x78(r27)
    stw r0, 0x120(r26)
lbl_800C8D70:
    mr r3, r26
    li r4, 0x0
    bl fn_80070CE8
lbl_800C8D7C:
    lwz r3, 0x8(r1)
    lwz r0, 0x0(r3)
    cmpwi r0, 0x0
    bge lbl_800C8D94
    addi r28, r28, 0x1
    b lbl_800C8C2C
lbl_800C8D94:
    addi r26, r29, 0x18
lbl_800C8D98:
    mr r3, r26
    lmw r26, 0x18(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}
#else
/* RKO (30/09/26 15:41) — T5.44: C del port de los grupos 0x50, 0x4D, 0x4C, 0x4B, 0x4A, 0x49, 0x48 y 0x47, escrito desde
 * el asm con TODOS sus subopcodes; los que no existen (el asm devuelve el mismo pc) avisan con SEQ_CASE_UNIMPL. Las
 * funciones llamadas siguen sin portar (stubs): prototipos deducidos del asm (objetos que desreferencian → void*) */
#include "game/chr.h"
#include "guest/ppcfp.h"

#define RES(v) do { s32 v_ = (s32)(v); r->r[0x13] = v_; r->r[0x15] = v_; } while (0)
#define A SEQ_W(a)
#define B SEQ_W(b)
#define W(i) SEQ_W(pc + (i))                   /* palabra i del bytecode */
#define FW(i) (((gf32*)(pc + (i)))->v)         /* ídem, leída como float */
#define FOP(p, i) (((gf32*)(p))[i].v)          /* float i a partir de un operando (registros o memoria seguidos) */
#define U32AT(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define S32AT(p, o) (((gs32*)((u8*)(p) + (o)))->v)
#define F32AT(p, o) (((gf32*)((u8*)(p) + (o)))->v)
#define SP(i) SEQ_W(DP(seqw, r->r[ST_SP]) + (i))   /* palabra i de la pila del hilo */
/* base del script (_SEQ_T.script = r[SG_SEQ + 8] del hilo 0) + desplazamiento, en u32 como el asm */
#define SEQ6_SCRIPT(off) ((u32)DP(SREG_T, seq->reg)->r[SG_SEQ + 8] + (u32)(off))
/* hueco i (0xB4 B) del modelo m: [m + 0x3C] + i·0xB4 (JObj en +0xA8, DObj en +0xB0) */
#define SEQ6_SLOT(m, i) (U32AT(DP(u8, m), 0x3C) + (u32)(i) * 0xB4)

extern gf32 lbl_80279938; /* 2π/65536: ángulo de 16 bits → radianes */
extern gf32 lbl_8027993C; /* 0.0 */
extern gf32 lbl_80279948; /* 65536.0 */
extern gf32 lbl_8027994C; /* 0.5 */
extern gf32 lbl_80279950; /* 3.0 */
extern gf32 lbl_80279954; /* 0.25 */
extern gf32 lbl_80279958; /* 1.0 */
extern gf32 lbl_8027995C; /* π/180 */
int HSD_Rand(void);

/* float al azar entre lo y hi: lo + (hi − lo)·HSD_Rand() / 65536, en simple como el asm */
static f32 seq6_frand(f32 lo, f32 hi) {
    s32 n = HSD_Rand();

    return lo + (hi - lo) * (f32)n / lbl_80279948.v;
}

/* entero al azar entre lo y hi: fctiwz((f32)lo + (f32)((hi − lo)·HSD_Rand()) / 65536) (resta y mullw en 32 bits) */
static s32 seq6_irand(u32 lo, u32 hi) {
    u32 n = (u32)HSD_Rand();

    return PPC_FCTIWZ((f32)(s32)lo + (f32)(s32)((hi - lo) * n) / lbl_80279948.v);
}

/* grupo 0x50 (0x800C6534, jumptable_80210020): memoria libre, escenario (agua), daño a todos y rivales */
extern gu32 lbl_8027725C;      /* .sbss: memoria libre del heap del juego (0x02) */
extern gu32 lbl_80277258;      /* ídem (0x03) */
extern gu32 lbl_802261C8[4];   /* cabezas de las 4 listas de equipo */
void fn_800D41B8(u8 link, s32 x);
void fn_800D3CC0(s32 x);
void damage_multiplier(void* c, s32 x);
void fn_800E32E4(s32 a, s32 b);
void fn_800E3254(s32 a, s32 b);
void set_disable_water(void);
s32 get_disable_water(void);
s32 fn_8004F234(s32 x);
s32 fn_8004F2D8(s32 x);

seqw* seq_opcode_group_50(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* 0x800C6580: un operando sin uso y una palabra más */
        pc = SEQ_RegCMD1(seq, r, &a, pc) + 1;
        break;
    case 0x01: /* 0x800C6594: ídem */
        pc = SEQ_RegCMD1(seq, r, &a, pc) + 1;
        break;
    case 0x02: /* 0x800C65A8: guardar la memoria libre del heap del juego */
        pc += 1;
        lbl_8027725C.v = HeapDoNothing((MHeap*)lbl_80222BA8);
        break;
    case 0x03: /* 0x800C65C0: ídem en la otra variable */
        pc += 1;
        lbl_80277258.v = HeapDoNothing((MHeap*)lbl_80222BA8);
        break;
    case 0x04: /* 0x800C65D8: nada */
        pc += 1;
        break;
    case 0x05: /* 0x800C65E0: fn_800D41B8((u8)p[0], a) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_800D41B8((u8)W(0), A);
        pc += 1;
        break;
    case 0x06: /* 0x800C660C */
        fn_800D3CC0(W(1));
        pc += 2;
        break;
    case 0x07: { /* 0x800C661C: damage_multiplier(c, 300) a los de las 4 listas salvo acompañantes (0x01000000) y bit 0x10
                  * (el asm usa r28, el registro de r, como contador: r ya no se lee) */
        s32 i;

        for (i = 0; i < 4; i++) {
            ChrNode* n;

            for (n = DP(ChrNode, DP(ChrNode, lbl_802261C8[i].v)->next); n != NULL; n = DP(ChrNode, n->next)) {
                u32 f = U32AT(DP(u8, n->chr), 0);

                if (!(f & 0x01000000) && !(f & 0x10)) damage_multiplier(DP(void, n->chr), 300);
            }
        }
        pc += 1;
        break;
    }
    case 0x08: /* 0x800C6678 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_800E32E4(A, B);
        break;
    case 0x09: /* 0x800C66A4 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_800E3254(A, B);
        break;
    case 0x0A: /* 0x800C66D0: recalcular si el escenario desactiva el agua */
        pc += 1;
        set_disable_water();
        break;
    case 0x0B: /* 0x800C66DC: leerlo → r19/r21 */
        pc += 1;
        RES(get_disable_water());
        break;
    case 0x0C: /* 0x800C66F0: nada */
        pc += 1;
        break;
    case 0x0D: /* 0x800C66F8: a != 0 → fn_8004F234(b); si no, fn_8004F2D8(b) (buscan otro personaje que no sea b) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        if (A != 0) {
            RES(fn_8004F234(B));
        } else {
            RES(fn_8004F2D8(B));
        }
        break;
    default: /* > 0x0D (0x800C6748): el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}

/* grupo 0x4D (0x800C676C): vectores (traslación de un hueso, dirección de dos ángulos) y ángulo de un vector */
s32 fn_80042254(gf32* v);
void fn_800E6364(void* c);

seqw* seq_opcode_group_4D(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: { /* 0x800C67B0: a[0..2] = traslación de mundo (+0x50/+0x60/+0x70) del JObj del hueco p[0] del modelo b */
        u8* j;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        j = DP(u8, U32AT(DP(u8, SEQ6_SLOT(B, W(0))), 0xA8));
        pc += 1;
        FOP(a, 0) = F32AT(j, 0x50);
        FOP(a, 1) = F32AT(j, 0x60);
        FOP(a, 2) = F32AT(j, 0x70);
        break;
    }
    case 0x01: { /* 0x800C6800: a = (ángulo (0x4000 − p[0]·16), ángulo (p[1]·16 − b), 0) en radianes; todo se lee antes
                  * de escribir */
        f32 x, y;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        x = lbl_80279938.v * (f32)(s32)(0x4000 - (W(0) << 4));
        y = lbl_80279938.v * (f32)(s32)((W(1) << 4) - B);
        pc += 2;
        FOP(a, 0) = x;
        FOP(a, 1) = y;
        FOP(a, 2) = lbl_8027993C.v;
        break;
    }
    case 0x02: { /* 0x800C6888: a = ángulo de 16 bits del vector b (copia local) */
        gf32 v[3];

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        v[0].v = FOP(b, 0);
        v[1].v = FOP(b, 1);
        v[2].v = FOP(b, 2);
        SEQ_W(a) = (u32)fn_80042254(v);
        break;
    }
    case 0x03: /* 0x800C68CC: fn_800E6364(personaje a) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_800E6364(DP(void, A));
        break;
    default: /* > 0x03 (0x800C68E8): el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}

/* grupo 0x4C (0x800C6900, jumptable_80210058): parámetros de un proyectil a (los fn_80106xxx devuelven el objeto o 0
 * → r19/r21) y del proyectil en curso (lbl_802773B8; valores al azar con HSD_Rand) */
void* fn_80106DE4(void* p, s32 i, u32 v);
void* fn_80106D84(void* p, s16 v);
void* fn_80106D68(void* p, s16 x, s16 y);
void* fn_80106D50(void* p, f32 v);
void* fn_80106CD0(void* p, f32 x, f32 y);
void* fn_80106C50(void* p, f32 x, f32 y);
void* fn_80106AC4(void* p, s32 x, s32 y, s32 k);
void* fn_80106A14(void* p, s32 v);
void* fn_80106904(void* p, u32 set, u32 clr);
void* fn_801068D8(void* p, u32 set, u32 clr);
void* fn_80106A30(void* p, f32 v);
void* fn_801069A8(void* p, f32 x, f32 y, f32 z);
void* fn_8010687C(void* p, s32 i, f32 v);
void* fn_80106DC4(void* p, s32 i, u32 addr);
void* fn_80106958(void* p, f32 v);
void* fn_80106944(void* p, f32 v);
void* fn_80106930(void* p, f32 v);
void* fn_80106834(void* p, s32 x, s32 y);
void* fn_80106DA4(void* p, s32 i, f32 v);
u32 fn_80106814(void);
void fn_801084D8(s32 i, u32 addr);
s16 fn_801067B8(void);
void fn_801087B0(f32 v);
void fn_801087E4(s32 x, s32 y);
void fn_80108D6C(s32 x, s32 y);
void fn_80108718(s32 unused, s32 i, void* v);
void fn_80106780(void);
void fn_80106758(void);
void fn_80106640(u32 set, u32 clr);
void fn_801064EC(f32 v);
void fn_8010646C(f32 v);
void fn_801063B0(s32 a, f32 x, f32 y, s32 b);
void fn_801066BC(s32 i, s32 x, s32 y);
void fn_80106820(s16 x, s16 y);
void fn_801061D4(s32 x, s32 y);

seqw* seq_opcode_group_4C(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* 0x800C6958 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(GADDR(fn_80106DE4(DP(void, A), W(0), W(1))));
        pc += 2;
        break;
    case 0x01: /* 0x800C698C: (s16)p[0] */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(GADDR(fn_80106D84(DP(void, A), (s16)W(0))));
        pc += 1;
        break;
    case 0x02: /* 0x800C69C0: (s16)p[0], (s16)p[1] */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(GADDR(fn_80106D68(DP(void, A), (s16)W(0), (s16)W(1))));
        pc += 2;
        break;
    case 0x03: /* 0x800C69FC: p[0] float */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(GADDR(fn_80106D50(DP(void, A), FW(0))));
        pc += 1;
        break;
    case 0x04: /* 0x800C6A2C: p[0], p[1] enteros con signo → float */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(GADDR(fn_80106CD0(DP(void, A), (f32)(s32)W(0), (f32)(s32)W(1))));
        pc += 2;
        break;
    case 0x05: /* 0x800C6A90: ídem */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(GADDR(fn_80106C50(DP(void, A), (f32)(s32)W(0), (f32)(s32)W(1))));
        pc += 2;
        break;
    case 0x06: /* 0x800C6AF4 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(GADDR(fn_80106AC4(DP(void, A), W(0), W(1), W(2))));
        pc += 3;
        break;
    case 0x07: /* 0x800C6B2C */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(GADDR(fn_80106A14(DP(void, A), W(0))));
        pc += 1;
        break;
    case 0x08: /* 0x800C6B5C: flags +0x9C (|= p[0], &= ~p[1]) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(GADDR(fn_80106904(DP(void, A), W(0), W(1))));
        pc += 2;
        break;
    case 0x09: /* 0x800C6B90: flags +0x00 (ídem) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(GADDR(fn_801068D8(DP(void, A), W(0), W(1))));
        pc += 2;
        break;
    case 0x0A: /* 0x800C6BC4: p[0] float */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(GADDR(fn_80106A30(DP(void, A), FW(0))));
        pc += 1;
        break;
    case 0x0B: /* 0x800C6BF4: p[0..2] floats */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(GADDR(fn_801069A8(DP(void, A), FW(0), FW(1), FW(2))));
        pc += 3;
        break;
    case 0x0C: /* 0x800C6C2C: p[0], p[1] float */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(GADDR(fn_8010687C(DP(void, A), W(0), FW(1))));
        pc += 2;
        break;
    case 0x0D: /* 0x800C6C60: p[0], script + p[1] */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(GADDR(fn_80106DC4(DP(void, A), W(0), SEQ6_SCRIPT(W(1)))));
        pc += 2;
        break;
    case 0x0E: { /* 0x800C6CA0: ángulo p[0] (0-2) = float al azar entre p[1] y p[2]; con otro p[0] el asm deja en r19/r21
                  * el r28 del llamador (sin inicializar): en el port, 0 */
        void* res = NULL;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        switch ((s32)W(0)) {
        case 0: res = fn_80106958(DP(void, A), seq6_frand(FW(1), FW(2))); break;
        case 1: res = fn_80106944(DP(void, A), seq6_frand(FW(1), FW(2))); break;
        case 2: res = fn_80106930(DP(void, A), seq6_frand(FW(1), FW(2))); break;
        }
        RES(GADDR(res));
        pc += 3;
        break;
    }
    case 0x0F: { /* 0x800C6DD4: ídem con el valor p[1] (sin azar); mismo r28 sin inicializar */
        void* res = NULL;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        switch ((s32)W(0)) {
        case 0: res = fn_80106958(DP(void, A), FW(1)); break;
        case 1: res = fn_80106944(DP(void, A), FW(1)); break;
        case 2: res = fn_80106930(DP(void, A), FW(1)); break;
        }
        RES(GADDR(res));
        pc += 2;
        break;
    }
    case 0x11: /* 0x800C6E60: (entero al azar entre p[0] y p[1], ídem entre p[2] y p[3]); el segundo se sortea antes */
    case 0x12: { /* 0x800C6F48: el mismo código repetido en el asm (otros registros) */
        s32 x, y;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        y = seq6_irand(W(2), W(3));
        x = seq6_irand(W(0), W(1));
        RES(GADDR(fn_80106834(DP(void, A), x, y)));
        pc += 4;
        break;
    }
    case 0x13: /* 0x800C7030: p[0], p[1] float */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(GADDR(fn_80106DA4(DP(void, A), W(0), FW(1))));
        pc += 2;
        break;
    case 0x14: /* 0x800C7064: como 0x03 con un float al azar entre p[0] y p[1] */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(GADDR(fn_80106D50(DP(void, A), seq6_frand(FW(0), FW(1)))));
        pc += 2;
        break;
    case 0x1E: /* 0x800C70CC: proyectil en curso: +0x68 → r19/r21 */
        pc += 1;
        RES(fn_80106814());
        break;
    case 0x1F: /* 0x800C70E0: p[1], script + p[2] */
        fn_801084D8(W(1), SEQ6_SCRIPT(W(2)));
        pc += 3;
        break;
    case 0x20: /* 0x800C7100: (s16) +0x144 del proyectil en curso → r19/r21 */
        pc += 1;
        RES(fn_801067B8());
        break;
    case 0x21: /* 0x800C7114: float al azar entre p[1] y p[2] */
        fn_801087B0(seq6_frand(FW(1), FW(2)));
        pc += 3;
        break;
    case 0x22: { /* 0x800C715C: (entero al azar entre p[1] y p[2], ídem entre p[3] y p[4]); el segundo se sortea antes */
        s32 x, y;

        y = seq6_irand(W(3), W(4));
        x = seq6_irand(W(1), W(2));
        fn_801087E4(x, y);
        pc += 5;
        break;
    }
    case 0x23: { /* 0x800C7224: ídem con fn_80108D6C */
        s32 x, y;

        y = seq6_irand(W(3), W(4));
        x = seq6_irand(W(1), W(2));
        fn_80108D6C(x, y);
        pc += 5;
        break;
    }
    case 0x24: { /* 0x800C72EC: hueco 0 = (a, a, a, 0) (el primer argumento, r3 = 0, no se usa) */
        gf32 v[4];

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        v[0].v = FOP(a, 0);
        v[1].v = FOP(a, 0);
        v[2].v = FOP(a, 0);
        v[3].v = lbl_8027993C.v;
        fn_80108718(0, 0, (void*)v);
        break;
    }
    case 0x25: /* 0x800C732C */
        pc += 1;
        fn_80106780();
        break;
    case 0x26: /* 0x800C7338 */
        pc += 1;
        fn_80106758();
        break;
    case 0x28: /* 0x800C7344 */
        fn_80106640(W(1), W(2));
        pc += 3;
        break;
    case 0x29: /* 0x800C7358: float a */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_801064EC(FOP(a, 0));
        break;
    case 0x2A: /* 0x800C7378: float a */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_8010646C(FOP(a, 0));
        break;
    case 0x2B: /* 0x800C7398: p[1], p[2] y p[3] floats, p[4] */
        fn_801063B0(W(1), FW(2), FW(3), W(4));
        pc += 5;
        break;
    case 0x2C: /* 0x800C73B4 */
        fn_801066BC(W(1), W(2), W(3));
        pc += 4;
        break;
    case 0x2D: /* 0x800C73CC: (s16)p[1], (s16)p[2] */
        fn_80106820((s16)W(1), (s16)W(2));
        pc += 3;
        break;
    case 0x2E: /* 0x800C73E8 */
        fn_801061D4(W(1), W(2));
        pc += 3;
        break;
    default: /* 0x10, 0x15-0x1D, 0x27 y > 0x2E (0x800C73F8): el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}

/* grupo 0x4B (0x800C7424, jumptable_802101C8): efectos de personaje con parámetros en el script (los que crean un
 * objeto lo dejan en r19/r21) y generadores de partículas de HSD */
void fn_801083D0(s32 k, void* data);
void fn_801083B0(u32 flags);
void fn_80114A20(void* c);
void fn_801148FC(void* c);
void fn_801148CC(void);
void* fn_80105FD8(void* c, void* data);
void* fn_801224D8(void* c, void* data);
void* fn_8011AAB8(void* c, void* data);
void* fn_80105798(void* c, void* data);
void* fn_80105904(void* c, void* data);
void fn_801228BC(void* c);
void* fn_80128B68(void* c, void* data);
void fn_8011DEA0(void* c);
void* fn_8012CEEC(void* c, void* data);
void* fn_80122298(void* c, void* data);
void fn_80112EFC(void);
void* fn_80131D18(void* c, void* data);
void fn_80099BA4(s32 a, s32 b, s32 c, s32 d, s32 e);
void* fn_8011CECC(void* c, void* data);
void* fn_801043EC(void* c, void* data);
void* fn_80103088(void* c, void* data);
void* fn_801012F0(void* data);
void* fn_80100180(void* data);
void* fn_800FF178(void* data);
void* fn_800FE1E8(void* data);
void* fn_800FD1C0(void* data);
void* fn_800FC160(void* data);
void* fn_800FAC2C(void* data);
void* psCreateGeneratorID(s32 kind, s32 bank, s32 id);
void* psAddGeneratorAppSRT(void* gen, s32 flag);

/* 0x4B/08: el entero [d + 8] entre 2 (peso de la partida 0-4), 3 (5-6) o 4 (otro), como mínimo 1 */
static void seq6_scale_i(u32 d) {
    u8* p = DP(u8, d);

    switch (lbl_802261D8.weight) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        S32AT(p, 8) = S32AT(p, 8) / 2;
        break;
    case 5:
    case 6:
        S32AT(p, 8) = S32AT(p, 8) / 3;
        break;
    default:
        S32AT(p, 8) = S32AT(p, 8) / 4;
        break;
    }
    if (S32AT(p, 8) <= 0) S32AT(p, 8) = 1;
}

/* 0x4B/08: el float [d + 0xC] por 0.5, entre 3 o por 0.25 (mismos pesos); si queda <= 0, 1.0 */
static void seq6_scale_f(u32 d) {
    u8* p = DP(u8, d);

    switch (lbl_802261D8.weight) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        F32AT(p, 0xC) = F32AT(p, 0xC) * lbl_8027994C.v;
        break;
    case 5:
    case 6:
        F32AT(p, 0xC) = F32AT(p, 0xC) / lbl_80279950.v;
        break;
    default:
        F32AT(p, 0xC) = F32AT(p, 0xC) * lbl_80279954.v;
        break;
    }
    if (F32AT(p, 0xC) <= lbl_8027993C.v) F32AT(p, 0xC) = lbl_80279958.v;
}

seqw* seq_opcode_group_4B(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* 0x800C7470: fn_801083D0(p[1], script + p[2]) */
        fn_801083D0(W(1), DP(void, SEQ6_SCRIPT(W(2))));
        pc += 3;
        break;
    case 0x01: /* 0x800C7490 */
        fn_801083B0(W(1));
        pc += 2;
        break;
    case 0x04: /* 0x800C74A0: personaje a */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80114A20(DP(void, A));
        break;
    case 0x05: /* 0x800C74C0: personaje a */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_801148FC(DP(void, A));
        break;
    case 0x06: /* 0x800C74E0 */
        pc += 1;
        fn_801148CC();
        break;
    case 0x07: { /* 0x800C74EC: efecto p[0] (jumptable_80210130) del personaje a con los parámetros de script + p[1];
                  * efectos que no existen: nada */
        u32 c, d;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        c = A;
        d = SEQ6_SCRIPT(W(1));
        switch (W(0)) {
        case 0x05: /* 0x800C7538: solo con más de 2 personajes «con peso» */
            RES(0);
            if (lbl_802261D8.unk34 > 2) RES(GADDR(fn_80105FD8(DP(void, c), DP(void, d))));
            break;
        case 0x06: /* 0x800C756C */
            RES(GADDR(fn_801224D8(DP(void, c), DP(void, d))));
            break;
        case 0x07: /* 0x800C7580 */
            RES(GADDR(fn_8011AAB8(DP(void, c), DP(void, d))));
            break;
        case 0x08: { /* 0x800C7594: sin GameCfg.flags8 0x40000000, con más de 2 personajes «con peso» y si a no es
                      * acompañante; con flags8 & 0x8000000C, solo si c->unk10 == 0 */
            u32 f = lbl_802261D8.flags8;

            RES(0);
            if (f & 0x40000000) break;
            if (lbl_802261D8.unk34 <= 2) break;
            if (U32AT(DP(u8, c), 0) & 0x01000000) break;
            if (f & 0x8000000C) {
                if (S32AT(DP(u8, c), 0x10) != 0) break;
                RES(GADDR(fn_80105798(DP(void, c), DP(void, d))));
            } else {
                RES(GADDR(fn_80105904(DP(void, c), DP(void, d))));
            }
            break;
        }
        case 0x09: /* 0x800C7610: un argumento (el r4 del asm es la dirección de la tabla de saltos) */
            fn_801228BC(DP(void, c));
            break;
        case 0x0B: /* 0x800C7618 */
            RES(GADDR(fn_80128B68(DP(void, c), DP(void, d))));
            break;
        case 0x0C: /* 0x800C762C: solo si [script + p[1]] == 1; un argumento (ídem) */
            if (S32AT(DP(u8, d), 0) == 1) fn_8011DEA0(DP(void, c));
            break;
        case 0x0E: /* 0x800C7644 */
            RES(GADDR(fn_8012CEEC(DP(void, c), DP(void, d))));
            break;
        case 0x0F: /* 0x800C7658 */
            RES(GADDR(fn_80122298(DP(void, c), DP(void, d))));
            break;
        case 0x11: /* 0x800C766C: fn_80112EFC está vacía (el asm le pasa c y d) */
            fn_80112EFC();
            break;
        case 0x20: /* 0x800C7678 */
            RES(GADDR(fn_80131D18(DP(void, c), DP(void, d))));
            break;
        case 0x22: { /* 0x800C768C: fn_80099BA4 con las 5 palabras de script + p[1] */
            gs32* q = DP(gs32, d);

            fn_80099BA4(q[0].v, q[1].v, q[2].v, q[3].v, q[4].v);
            break;
        }
        case 0x23: /* 0x800C76A8 */
            RES(GADDR(fn_8011CECC(DP(void, c), DP(void, d))));
            break;
        case 0x24: /* 0x800C76BC */
            RES(GADDR(fn_801043EC(DP(void, c), DP(void, d))));
            break;
        case 0x25: /* 0x800C76D0 */
            RES(GADDR(fn_80103088(DP(void, c), DP(void, d))));
            break;
        }
        pc += 2;
        break;
    }
    case 0x08: { /* 0x800C76E8: efecto p[1] (0-6, jumptable_80210114) con los parámetros de script + p[2], escalados por
                  * el peso de la partida (0-3: entero +8; 5-6: float +0xC; 4: sin escalar) → r19/r21 */
        u32 d = SEQ6_SCRIPT(W(2));

        switch (W(1)) {
        case 0: /* 0x800C771C */
            seq6_scale_i(d);
            RES(GADDR(fn_801012F0(DP(void, d))));
            break;
        case 1: /* 0x800C77B4 */
            seq6_scale_i(d);
            RES(GADDR(fn_80100180(DP(void, d))));
            break;
        case 2: /* 0x800C784C */
            seq6_scale_i(d);
            RES(GADDR(fn_800FF178(DP(void, d))));
            break;
        case 3: /* 0x800C78E4 */
            seq6_scale_i(d);
            RES(GADDR(fn_800FE1E8(DP(void, d))));
            break;
        case 4: /* 0x800C797C */
            RES(GADDR(fn_800FD1C0(DP(void, d))));
            break;
        case 5: /* 0x800C798C */
            seq6_scale_f(d);
            RES(GADDR(fn_800FC160(DP(void, d))));
            break;
        case 6: /* 0x800C7A1C */
            seq6_scale_f(d);
            RES(GADDR(fn_800FAC2C(DP(void, d))));
            break;
        }
        pc += 3;
        break;
    }
    case 0x0D: /* 0x800C7AB0: generador de partículas (p[1], p[2], p[3]) → r19/r21 */
        RES(GADDR(psCreateGeneratorID(W(1), W(2), W(3))));
        pc += 4;
        break;
    case 0x0E: /* 0x800C7AD0: escala (+0x24..+0x2C) del AppSRT a = b[0..2] */
    case 0x12: { /* 0x800C7C04: el mismo código repetido en el asm */
        u8* s;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        s = DP(u8, A);
        F32AT(s, 0x24) = FOP(b, 0);
        F32AT(s, 0x28) = FOP(b, 1);
        F32AT(s, 0x2C) = FOP(b, 2);
        break;
    }
    case 0x0F: { /* 0x800C7B0C: AppSRT del generador a: p[0] = 0 → con flag 1 y luego con 0 (el caso 0 sigue en el 1);
                  * 1 → con 0; otro: nada → r19/r21 */
        u32 g;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        g = A;
        switch ((s32)W(0)) {
        case 0:
            RES(GADDR(psAddGeneratorAppSRT(DP(void, g), 1)));
            __attribute__((fallthrough));
        case 1:
            RES(GADDR(psAddGeneratorAppSRT(DP(void, g), 0)));
            break;
        }
        pc += 1;
        break;
    }
    case 0x10: { /* 0x800C7B70: traslación (+0x08..+0x10) del AppSRT a = b[0..2] */
        u8* s;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        s = DP(u8, A);
        F32AT(s, 0x08) = FOP(b, 0);
        F32AT(s, 0x0C) = FOP(b, 1);
        F32AT(s, 0x10) = FOP(b, 2);
        break;
    }
    case 0x11: { /* 0x800C7BAC: rotación (+0x14..+0x1C) del AppSRT a = b[0..2] en grados → radianes (se lee todo antes de
                  * escribir; la copia en pila del asm no se usa) */
        u8* s;
        f32 x, y, z;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        x = lbl_8027995C.v * FOP(b, 0);
        y = lbl_8027995C.v * FOP(b, 1);
        z = lbl_8027995C.v * FOP(b, 2);
        s = DP(u8, A);
        F32AT(s, 0x14) = x;
        F32AT(s, 0x18) = y;
        F32AT(s, 0x1C) = z;
        break;
    }
    default: /* 0x02, 0x03, 0x09-0x0C y > 0x12 (0x800C7C3C): el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}

/* grupo 0x4A (0x800C7C5C): proyectiles del personaje a (eft_proj.c) */
void fn_80107A04(void* c, s32 k);
void call_zz_8010d708_(void);
void fn_80107958(void);
void fn_80107AA0(void* c, s32 x, s32 y);

seqw* seq_opcode_group_4A(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* 0x800C7CA0: fn_80107A04(personaje a, p[0]) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80107A04(DP(void, A), W(0));
        pc += 1;
        break;
    case 0x01: /* 0x800C7CC8 */
        pc += 1;
        call_zz_8010d708_();
        break;
    case 0x02: /* 0x800C7CD4: fn_8010797C(5) sobre las listas de proyectiles */
        pc += 1;
        fn_80107958();
        break;
    case 0x03: /* 0x800C7CE0: fn_80107AA0(personaje a, p[0], p[1]) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80107AA0(DP(void, A), W(0), W(1));
        pc += 2;
        break;
    default: /* > 0x03 (0x800C7D08): el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}

/* grupo 0x49 (0x800C7D20, jumptable_80210234): proyectil en curso, huesos/materiales de un modelo y valores guardados
 * por personaje con los argumentos en la pila del hilo */
struct HSD_JObj;
s32 fn_8010884C(void);
s32 fn_80108824(void);
void fn_80106240(u32 x);
s32 fn_801080FC(s32 x, f32 f, s32 k);
void HSD_JObjSetFlagsAll(struct HSD_JObj* jobj, u32 flags);
void fn_8010D7B4(u32 script);
void fn_8010D798(s32 i, u32 v);
void fn_8011489C(void* c, s32 i, u32 v);
u32 fn_8011486C(void* c, s32 i);
void fn_8011484C(void* c, s32 i, u32 v);
u32 fn_8011482C(void* c, s32 i);
void fn_801147D8(u32 unused, s32 i, u32 v);
u32 fn_801147C4(u32 unused, s32 i);
void fn_801147AC(void* c, u32 v);
u32 fn_80114794(void* c);
void play_hiki_or_hiki2_sound(u32 x, s32 chr);
s16 fn_801084B8(void);
u32 fn_801067AC(void);

seqw* seq_opcode_group_49(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* 0x800C7D64 */
        pc += 1;
        RES(fn_8010884C());
        break;
    case 0x01: /* 0x800C7D78: +0x144 del proyectil en curso − 1; 1 si llega a 0 */
        pc += 1;
        RES(fn_80108824());
        break;
    case 0x02: /* 0x800C7D8C */
        fn_80106240(W(1));
        pc += 2;
        break;
    case 0x03: /* 0x800C7D9C: p[1], p[2] float, p[3] */
        RES(fn_801080FC(W(1), FW(2), W(3)));
        pc += 4;
        break;
    case 0x05: /* 0x800C7DBC: flags p[1] en toda la jerarquía del JObj del hueco p[0] del modelo a */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        HSD_JObjSetFlagsAll(DP(struct HSD_JObj, U32AT(DP(u8, SEQ6_SLOT(A, W(0))), 0xA8)), W(1));
        pc += 2;
        break;
    case 0x06: { /* 0x800C7DF8: alfa b en los materiales de todos los huecos del modelo a (DObj en +0xB0, lista por +4;
                  * DObj +8 → MObj +0xC → material +0xC) */
        u8* m;
        f32 f;
        s32 i, n;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        m = DP(u8, A);
        f = FOP(b, 0);
        n = S32AT(m, 0x38);
        for (i = 0; i < n; i++) {
            u8* d;

            for (d = DP(u8, U32AT(DP(u8, U32AT(m, 0x3C) + (u32)i * 0xB4), 0xB0)); d != NULL; d = DP(u8, U32AT(d, 4))) {
                F32AT(DP(u8, U32AT(DP(u8, U32AT(d, 8)), 0xC)), 0xC) = f;
            }
        }
        break;
    }
    case 0x07: { /* 0x800C7E64: +4..+0xC del hueco p[0] del modelo a = b[0..2] */
        u8* s;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        s = DP(u8, U32AT(DP(u8, A), 0x3C) + (W(0) * 0xB4 + 4));
        pc += 1;
        FOP(s, 0) = FOP(b, 0);
        FOP(s, 1) = FOP(b, 1);
        FOP(s, 2) = FOP(b, 2);
        break;
    }
    case 0x08: /* 0x800C7EB4: p[1] < 0 → fn_8010D7B4(_SEQ_T.script); si no, fn_8010D798(p[1], p[2]) */
        if ((s32)W(1) < 0) {
            fn_8010D7B4(seq->script);
        } else {
            fn_8010D798(W(1), W(2));
        }
        pc += 3;
        break;
    case 0x09: { /* 0x800C7EE0: valores guardados; b = operación, a = personaje (sin personaje: tipo 0). Tipo 0: b = 0/2/6
                  * escriben (pila[0], p[0], pila[1]) y desapilan 2; 1/3/7 leen (pila[0], p[0]) → r19/r21 y desapilan 1;
                  * tipos 0x17/0x20: b = 0 escribe (pila[0], pila[1]), 1 lee (pila[0]); otro tipo o b: nada */
        s32 k;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        k = A != 0 ? DP(ChrP, A)->chr : 0;
        switch (k) {
        case 0:
            switch (B) { /* jumptable_80210214 */
            case 0: /* 0x800C7F5C */
                fn_8011489C(DP(void, SP(0)), W(0), SP(1));
                pc += 1;
                r->r[ST_SP] += 8;
                break;
            case 1: /* 0x800C7F84 */
                RES(fn_8011486C(DP(void, SP(0)), W(0)));
                pc += 1;
                r->r[ST_SP] += 4;
                break;
            case 2: /* 0x800C7FB0 */
                fn_8011484C(DP(void, SP(0)), W(0), SP(1));
                pc += 1;
                r->r[ST_SP] += 8;
                break;
            case 3: /* 0x800C7FD8 */
                RES(fn_8011482C(DP(void, SP(0)), W(0)));
                pc += 1;
                r->r[ST_SP] += 4;
                break;
            case 6: /* 0x800C8004: la función no lee el personaje (pila[0]) */
                fn_801147D8(SP(0), W(0), SP(1));
                pc += 1;
                r->r[ST_SP] += 8;
                break;
            case 7: /* 0x800C802C: ídem */
                RES(fn_801147C4(SP(0), W(0)));
                pc += 1;
                r->r[ST_SP] += 4;
                break;
            }
            break;
        case 0x17:
        case 0x20: /* 0x800C8058 */
            switch ((s32)B) {
            case 0: /* 0x800C8070 */
                fn_801147AC(DP(void, SP(0)), SP(1));
                r->r[ST_SP] += 8;
                break;
            case 1: /* 0x800C8090 */
                RES(fn_80114794(DP(void, SP(0))));
                r->r[ST_SP] += 4;
                break;
            }
            break;
        }
        break;
    }
    case 0x0A: /* 0x800C80B4 */
        play_hiki_or_hiki2_sound(W(1), W(2));
        pc += 3;
        break;
    case 0x0B: /* 0x800C80C8: (s16) +0xC4 del proyectil en curso → r19/r21 */
        pc += 1;
        RES(fn_801084B8());
        break;
    case 0x0C: /* 0x800C80DC: +0xB8 del proyectil en curso → r19/r21 */
        pc += 1;
        RES(fn_801067AC());
        break;
    default: /* 0x04 y > 0x0C (0x800C80EC): el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}

/* grupo 0x48 (0x800C8108, jumptable_80210268): flags del proyectil en curso (lbl_802773B8): +0x00/+0x04/+0x08/+0x0C/
 * +0x10/+0x14 (leer con máscara → r19/r21, fijar, quitar, poner), +0x9C, las del modelo (+0xD8) y las del personaje de +0x68 */
u32 fn_80109104(u32 m);
u32 fn_8010907C(u32 m);
u32 fn_80108FF4(u32 m);
u32 fn_80108FB0(u32 m);
void fn_8010913C(u32 v);
void fn_801090B4(u32 v);
void fn_8010902C(u32 v);
void fn_80108FE8(u32 v);
void fn_80109128(u32 m);
void fn_801090A0(u32 m);
void fn_80109018(u32 m);
void fn_80108FD4(u32 m);
void fn_80109114(u32 m);
void fn_8010908C(u32 m);
void fn_80109004(u32 m);
void fn_80108FC0(u32 m);
void fn_80109300(u32 set, u32 clr);
u32 fn_801092F0(u32 m);
void fn_80109254(u32 unused, u32 set, u32 clr);
void fn_80109148(u32 unused, s32 i, u32 set, u32 clr);
u32 fn_801090C0(u32 m);
void fn_801090F8(u32 v);
void fn_801090E4(u32 m);
void fn_801090D0(u32 m);
u32 fn_80109038(u32 m);
void fn_80109070(u32 v);
void fn_8010905C(u32 m);
void fn_80109048(u32 m);
u32 fn_80108F9C(u32 m);
u32 fn_80108F88(u32 m);
u32 fn_80108F74(u32 m);
u32 fn_80108F60(u32 m);
u32 fn_80108F4C(u32 m);
u32 fn_80108F38(u32 m);

seqw* seq_opcode_group_48(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    (void)seq;
    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: RES(fn_80109104(W(1))); pc += 2; break; /* 0x800C814C: +0x00 & p[1] */
    case 0x01: RES(fn_8010907C(W(1))); pc += 2; break; /* 0x800C8164: +0x08 */
    case 0x02: RES(fn_80108FF4(W(1))); pc += 2; break; /* 0x800C817C: +0x10 */
    case 0x03: RES(fn_80108FB0(W(1))); pc += 2; break; /* 0x800C8194: +0x14 */
    case 0x04: fn_8010913C(W(1)); pc += 2; break;      /* 0x800C81AC: +0x00 = p[1] */
    case 0x05: fn_801090B4(W(1)); pc += 2; break;      /* 0x800C81BC: +0x08 = */
    case 0x06: fn_8010902C(W(1)); pc += 2; break;      /* 0x800C81CC: +0x10 = */
    case 0x07: fn_80108FE8(W(1)); pc += 2; break;      /* 0x800C81DC: +0x14 = */
    case 0x08: fn_80109128(W(1)); pc += 2; break;      /* 0x800C81EC: +0x00 &= ~p[1] */
    case 0x09: fn_801090A0(W(1)); pc += 2; break;      /* 0x800C81FC: +0x08 &= ~ */
    case 0x0A: fn_80109018(W(1)); pc += 2; break;      /* 0x800C820C: +0x10 &= ~ */
    case 0x0B: fn_80108FD4(W(1)); pc += 2; break;      /* 0x800C821C: +0x14 &= ~ */
    case 0x0C: fn_80109114(W(1)); pc += 2; break;      /* 0x800C822C: +0x00 |= p[1] */
    case 0x0D: fn_8010908C(W(1)); pc += 2; break;      /* 0x800C823C: +0x08 |= */
    case 0x0E: fn_80109004(W(1)); pc += 2; break;      /* 0x800C824C: +0x10 |= */
    case 0x0F: fn_80108FC0(W(1)); pc += 2; break;      /* 0x800C825C: +0x14 |= */
    case 0x10: fn_80109300(W(1), W(2)); pc += 3; break; /* 0x800C826C: +0x9C |= p[1], &= ~p[2] */
    case 0x11: RES(fn_801092F0(W(1))); pc += 2; break; /* 0x800C8280: +0x9C & p[1] */
    case 0x12: fn_80109254(W(1), W(2), W(3)); pc += 4; break; /* 0x800C8298: modelo |= p[2], &= ~p[3] (p[1] sin uso) */
    case 0x13: fn_80109148(W(1), W(2), W(3), W(4)); pc += 5; break; /* 0x800C82B0: ídem en el hueco p[2] (p[1] sin uso) */
    case 0x14: RES(fn_801090C0(W(1))); pc += 2; break; /* 0x800C82CC: +0x04 & p[1] */
    case 0x15: fn_801090F8(W(1)); pc += 2; break;      /* 0x800C82E4: +0x04 = */
    case 0x16: fn_801090E4(W(1)); pc += 2; break;      /* 0x800C82F4: +0x04 &= ~ */
    case 0x17: fn_801090D0(W(1)); pc += 2; break;      /* 0x800C8304: +0x04 |= */
    case 0x18: RES(fn_80109038(W(1))); pc += 2; break; /* 0x800C8314: +0x0C & p[1] */
    case 0x19: fn_80109070(W(1)); pc += 2; break;      /* 0x800C832C: +0x0C = */
    case 0x1A: fn_8010905C(W(1)); pc += 2; break;      /* 0x800C833C: +0x0C &= ~ */
    case 0x1B: fn_80109048(W(1)); pc += 2; break;      /* 0x800C834C: +0x0C |= */
    case 0x1C: RES(fn_80108F9C(W(1))); pc += 2; break; /* 0x800C835C: [+0x68] +0x138 & p[1] */
    case 0x1D: RES(fn_80108F88(W(1))); pc += 2; break; /* 0x800C8374: [+0x68] +0x13C */
    case 0x1E: RES(fn_80108F74(W(1))); pc += 2; break; /* 0x800C838C: [+0x68] +0x130 */
    case 0x1F: RES(fn_80108F60(W(1))); pc += 2; break; /* 0x800C83A4: [+0x68] +0x134 */
    case 0x20: RES(fn_80108F4C(W(1))); pc += 2; break; /* 0x800C83BC: [+0x68] +0x12C */
    case 0x21: RES(fn_80108F38(W(1))); pc += 2; break; /* 0x800C83D4: [+0x68] +0x14C */
    default: /* > 0x21 (0x800C83E8): el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}

/* grupo 0x47 (0x800C8404, jumptable_802102F0): crear proyectiles (spawn_projectile) y parámetros del proyectil en
 * curso (lbl_802773B8) */
extern gs16 lbl_80203404[16];   /* .rodata: 15 valores para 0x1D (+ un 0) */
void* spawn_projectile(void* c, void* script, s32 a, s32 b, s32 d, s32 e, s32 f);
void fn_80109370(s32 n);
void fn_80109324(void);
void fn_80109278(s32 x);
void fn_80108DAC(s32 x, s32 y, s32 k);
void fn_80108BE0(s32 v);
void fn_80108D1C(s32 i, f32 v);
void fn_801087BC(u32 unused, f32 v);
void fn_80107A94(u32 v);
void fn_80108660(s32 x, s32 y);
void fn_801085F8(f32 x, f32 y, f32 z);
void fn_80108500(s32 i, f32 x, f32 y, f32 z);
void fn_801084EC(s32 i, u32 v);
u32 fn_801084C4(s32 i);
void fn_80108C18(s32 i, s32 on);
void fn_80108450(u32 x, u32 y, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6);
void fn_801084AC(u32 addr);
void fn_80108BF4(void);
void fn_80108444(u32 v);
void fn_80108438(u32 v);
void fn_8010842C(u32 v);
void fn_80108414(u32 v);
void fn_801085B4(f32 v);
void fn_8010859C(f32 v);
void fn_80108584(f32 v);
void fn_80108C98(s32 i, f32 x, f32 y, f32 z, f32 w);

seqw* seq_opcode_group_47(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* 0x800C8458: proyectil del personaje a con _SEQ_T.script y p[0..4] → r19/r21 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(GADDR(spawn_projectile(DP(void, A), DP(void, seq->script), W(0), W(1), W(2), W(3), W(4))));
        pc += 5;
        break;
    case 0x01: /* 0x800C849C */
        fn_80109370(W(1));
        pc += 2;
        break;
    case 0x02: /* 0x800C84AC */
        pc += 1;
        fn_80109324();
        break;
    case 0x03: /* 0x800C84B8 */
        fn_80109278(W(1));
        pc += 2;
        break;
    case 0x04: /* 0x800C84C8 */
        fn_80108DAC(W(1), W(2), W(3));
        pc += 4;
        break;
    case 0x05: /* 0x800C84E0 */
        fn_80108BE0(W(1));
        pc += 2;
        break;
    case 0x06: /* 0x800C84F0 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80108D6C(A, B);
        break;
    case 0x07: /* 0x800C851C */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_801087E4(A, B);
        break;
    case 0x08: /* 0x800C8548: p[1], p[2] float */
        fn_80108D1C(W(1), FW(2));
        pc += 3;
        break;
    case 0x09: /* 0x800C855C: p[1] (sin uso en la función), p[2] float */
        fn_801087BC(W(1), FW(2));
        pc += 3;
        break;
    case 0x0A: /* 0x800C8570: float a */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_801087B0(FOP(a, 0));
        break;
    case 0x0B: /* 0x800C8590: flags del modelo |= 0x40 (p[1] sin uso) */
        fn_80109254(W(1), 0x40, 0);
        pc += 2;
        break;
    case 0x0C: /* 0x800C85A8: p[1] (sin uso), hueco p[2] = los 4 floats p[3..6] */
        fn_80108718(W(1), W(2), (void*)(pc + 3));
        pc += 7;
        break;
    case 0x0D: /* 0x800C85C0: +0xB8 = p[1] */
        fn_80107A94(W(1));
        pc += 2;
        break;
    case 0x0E: /* 0x800C85D0 */
        fn_80108660(W(1), W(2));
        pc += 3;
        break;
    case 0x10: /* 0x800C85E4: p[1..3] floats */
        fn_801085F8(FW(1), FW(2), FW(3));
        pc += 4;
        break;
    case 0x11: /* 0x800C85FC: p[1], p[2..4] floats */
        fn_80108500(W(1), FW(2), FW(3), FW(4));
        pc += 5;
        break;
    case 0x12: /* 0x800C8618: +0x180[p[0]] = a */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_801084EC(W(0), A);
        pc += 1;
        break;
    case 0x13: /* 0x800C8640: +0x180[p[1]] → r19/r21 */
        RES(fn_801084C4(W(1)));
        pc += 2;
        break;
    case 0x14: /* 0x800C8658 */
        fn_80108C18(W(1), W(2));
        pc += 3;
        break;
    case 0x15: /* 0x800C866C: p[1], p[2], p[3..8] floats */
        fn_80108450(W(1), W(2), FW(3), FW(4), FW(5), FW(6), FW(7), FW(8));
        pc += 9;
        break;
    case 0x16: /* 0x800C8698: +0xA0 = script + p[1] */
        fn_801084AC(SEQ6_SCRIPT(W(1)));
        pc += 2;
        break;
    case 0x17: /* 0x800C86B4: +0xA0 = 0 */
        pc += 1;
        fn_801084AC(0);
        break;
    case 0x18: /* 0x800C86C4 */
        pc += 1;
        fn_80108BF4();
        break;
    case 0x19: /* 0x800C86D0: +0x3C = p[1] */
        fn_80108444(W(1));
        pc += 2;
        break;
    case 0x1A: /* 0x800C86E0: +0x40 = p[1] */
        fn_80108438(W(1));
        pc += 2;
        break;
    case 0x1B: /* 0x800C86F0: +0x4C = p[1] */
        fn_8010842C(W(1));
        pc += 2;
        break;
    case 0x1C: /* 0x800C8700: +0x50 = p[1] (+0x48 y +0x54 a 0) */
        fn_80108414(W(1));
        pc += 2;
        break;
    case 0x1D: /* 0x800C8710: fn_80108660(una de las 15 entradas de lbl_80203404 al azar, -1) */
        pc += 1;
        fn_80108660(lbl_80203404[(u16)HSD_Rand() * 15 / 0x10000].v, -1);
        break;
    case 0x1E: /* 0x800C8744: ángulo p[1] (0-2; otro: nada) = float al azar entre p[2] y p[3] */
        switch ((s32)W(1)) {
        case 0: fn_801085B4(seq6_frand(FW(2), FW(3))); break;
        case 1: fn_8010859C(seq6_frand(FW(2), FW(3))); break;
        case 2: fn_80108584(seq6_frand(FW(2), FW(3))); break;
        }
        pc += 4;
        break;
    case 0x1F: /* 0x800C883C: hueco p[0], float a */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80108D1C(W(0), FOP(a, 0));
        pc += 1;
        break;
    case 0x20: /* 0x800C8864: p[1], p[2..5] floats */
        fn_80108C98(W(1), FW(2), FW(3), FW(4), FW(5));
        pc += 6;
        break;
    default: /* 0x0F y > 0x20 (0x800C8880): el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}
#undef RES
#undef A
#undef B
#undef W
#undef FW
#undef FOP
#undef U32AT
#undef S32AT
#undef F32AT
#undef SP
#undef SEQ6_SCRIPT
#undef SEQ6_SLOT

/* RKO (30/09/26 16:12) — T5.44: grupo 0x46 completo (0x00-0x0A; antes solo 0x00 y 0x01), escrito desde el asm. Las
 * fn_801094xx/8xx son tablas por índice (lbl_802435B4/E8, lbl_80243578): reciben índices, no punteros. 0x09/0x0A:
 * submodelos b del modelo a (b < 0: todos desde el 1) → flags, GObj nuevo, visible, y con p[3]/p[5] luces del
 * escenario (sceneWork+0x3C) y fn_80070CE8. */
#include "game/game.h"
#include "game/gobj.h"
#include "game/model.h"

void fn_80109944(void);
void fn_801095B0(void);
void fn_80109898(s32 i, s32 n1, s32 n2);
void fn_801094E0(s32 i);
void fn_801095D8(s32 i, s32 j, s32 k, s32 n);
void fn_80109450(s32 i, s32 j, s32 n);
void fn_80109434(s32 i, s32 j, u32 v);
u32 fn_80109418(s32 i, s32 j);
u32 fn_80108408(void);
void* fn_8006BE8C(void* model, s32 i);
HSD_GObj* fn_801D7D88(u16 classifier, u8 p_link, u8 priority);
void fn_801D8E70(HSD_GObj* gobj, u8 kind, void* obj);
void fn_80064BD8(void* model, u32 x);
void fn_800A0434(void* model);
void fn_800A0498(void* model);
void* fn_80070D54(s32 n, s32 b);
void fn_80070EA0(void* m, s32 b, s32 slot, s32 d);
void fn_80070CE8(void* m, s32 x);
s32 fn_80063F08(void* model, s32 anim, s32 x);
extern u8 lbl_80277AC1;

#define RES(v) do { s32 v_ = (s32)(v); r->r[0x13] = v_; r->r[0x15] = v_; } while (0)
#define U32AT(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define S32AT(p, o) (((gs32*)((u8*)(p) + (o)))->v)

/* 0x09/0x0A: submodelos b (b < 0: del 1 en adelante hasta NULL) del modelo a; p = operandos en línea (flags |=
 * p[0], &= ~p[1]; con anim, fn_80063F08(m, p[2], p[3])), show/lights = las dos palabras siguientes */
static void seq46_models(seqw* a, seqw* b, seqw* p, int anim) {
    u8* lw = DP(u8, U32AT(DP(u8, lbl_802261D8.sceneWork), 0x3C)); /* se lee antes del bucle */
    s32 i = (s32)SEQ_W(b) < 0 ? 1 : (s32)SEQ_W(b);

    for (;;) {
        GameModel* m = (GameModel*)fn_8006BE8C(DP(void, SEQ_W(a)), i);

        if (m == NULL) break;
        m->unk0 |= SEQ_W(p);
        m->unk0 &= ~SEQ_W(p + 1);
        m->unk30 = GADDR(fn_801D7D88(0x8000, 0x1E, 0));
        fn_801D8E70(DP(HSD_GObj, m->unk30), lbl_80277AC1, DP(void, m->jobj));
        fn_80064BD8(DP(void, m->unk30), GADDR(m));
        if (anim) {
            fn_80063F08((void*)m, SEQ_W(p + 2), SEQ_W(p + 3));
        }
        if (SEQ_W(p + (anim ? 4 : 2)) != 0) { /* show (el asm relee las palabras en cada vuelta) */
            m->unk0 |= 0x40000;
            fn_800A0434(DP(void, m->unk30));
        } else {
            fn_800A0498(DP(void, m->unk30));
        }
        if (SEQ_W(p + (anim ? 5 : 3)) != 0) { /* luces */
            m->unk0 |= 0x800;
            m->unk110 = 1;
            if (lw != NULL && lbl_802261D8.battleMode != 0x14 && lbl_802261D8.battleMode != 0x16) {
                if (S32AT(lw, 0x6C) >= 0) {
                    fn_80070EA0((void*)m, (s32)GADDR(fn_80070D54(S32AT(lw, 0x6C), 0)), 0, 0);
                    m->unk11C = S32AT(lw, 0x70);
                }
                if (S32AT(lw, 0x74) >= 0) {
                    fn_80070EA0((void*)m, (s32)GADDR(fn_80070D54(S32AT(lw, 0x74), 0)), 1, 0);
                    m->unk120 = S32AT(lw, 0x78);
                }
            }
            fn_80070CE8((void*)m, 0);
        }
        if ((s32)SEQ_W(b) >= 0) break;
        i++;
    }
}

/* grupo 0x46 (0x800C88A8; jumptable_80210374) */
seqw* seq_opcode_group_46(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00:
        pc++;
        fn_80109944();
        break;
    case 0x01:
        pc++;
        fn_801095B0();
        break;
    case 0x02: /* +0x58 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80109898(SEQ_W(a), SEQ_W(pc), SEQ_W(pc + 1));
        pc += 2;
        break;
    case 0x03: /* +0x84 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_801094E0(SEQ_W(a));
        break;
    case 0x04: /* +0xA4 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_801095D8(SEQ_W(a), SEQ_W(pc), SEQ_W(pc + 1), SEQ_W(pc + 2));
        pc += 3;
        break;
    case 0x05: /* +0xD4 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80109450(SEQ_W(a), SEQ_W(pc), SEQ_W(pc + 1));
        pc += 2;
        break;
    case 0x06: /* +0x100 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80109434(SEQ_W(a), SEQ_W(pc), SEQ_W(b));
        pc += 1;
        break;
    case 0x07: /* +0x134 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(fn_80109418(SEQ_W(a), SEQ_W(pc)));
        pc += 1;
        break;
    case 0x08: { /* +0x164: a = fn_80108408() y también a r19/r21 */
        u32 v;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        v = fn_80108408();
        SEQ_W(a) = v;
        RES(v);
        break;
    }
    case 0x09: /* +0x18C */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        seq46_models(a, b, pc, 0);
        pc += 4;
        break;
    case 0x0A: /* +0x338 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        seq46_models(a, b, pc, 1);
        pc += 6;
        break;
    default: /* > 0x0A (0x800C8D98): el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}
#undef RES
#undef U32AT
#undef S32AT
#endif
EXTERN_C_END
