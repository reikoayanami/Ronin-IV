/* RKO (03/10/26 21:07) — T5.52: game/code_800e657c.c (0x800E657C-0x800F484C, G4NJDA; trozo sin nombre en el hueco entre eft_fam.c y eft_scmd.c, sin parches de SCON4; decomp propio desde el asm de GNT4): sistema de efectos del juego (inicialización del sistema de partículas fn_800E69B4, su tarea y su dibujo, y vecinas; 81 funciones). En el DOL, su asm original; en el port, C de lo que se alcanza. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi();
void EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi();
void HSD_JObjSetDPtclCallback();
void HSD_JObjSetFlagsAll();
void HSD_JObjSetPtclTargetCallback();
void HSD_JObjSetSPtclCallback();
void HSD_JObjSetupMatrixSub();
void HSD_MObjSetFlags();
void HSD_Rand();
void MATH_atan2();
void PSMTXConcat();
void PSMTXCopy();
void PSMTXIdentity();
void PSMTXMultVec();
void PSMTXMultVecSR();
void PSMTXRotTrig();
void PSMTXTrans();
void PSMTXTranspose();
void PSVECMag();
void TskFree();
void TskSendMsgTOT();
void TskSetPrevMalloc();
void __assert();
void dJointSetCharacterNoMotionDirection();
void file_sprintf_concat();
void fn_8001D6E8();
void fn_8001D71C();
void fn_80021C8C();
void fn_800421C4();
void fn_80042254();
void fn_8004F234();
void fn_8004F460();
void fn_8004F550();
void fn_8004F570();
void fn_80062090();
void fn_80063EE4();
void fn_800651D8();
void fn_800655C4();
void fn_8006593C();
void fn_80065CA4();
void fn_8006EA3C();
void fn_800710B0();
void fn_8007112C();
void fn_800711BC();
void fn_800722F0();
void fn_80072388();
void fn_80076664();
void fn_800766F4();
void fn_80076B90();
void fn_8007A638();
void fn_8007A67C();
void fn_8007A6B0();
void fn_8007A788();
void fn_8007A7BC();
void fn_8007A7F4();
void fn_8007A81C();
void fn_800A0198();
void fn_800A02A8();
void fn_800B7D80();
void fn_800E42F0();
void fn_800E5510();
void fn_800E61D4();
void fn_8010F6D8();
void fn_8010F870();
void fn_8010F8B8();
void fn_8010FB5C();
void fn_8010FDEC();
void fn_80110214();
void fn_80110274();
void fn_801102D4();
void fn_801147C4();
void fn_801147D8();
void fn_801147EC();
void fn_8011480C();
void fn_8011482C();
void fn_8011484C();
void fn_8011486C();
void fn_8011489C();
void fn_80114AE4();
void fn_80114B0C();
void fn_8011B624();
void fn_80147E00();
void fn_80149B60();
void fn_8014AAB0();
void fn_8014C994();
void fn_8014E818();
void fn_8014FCA0();
void fn_80150DEC();
void fn_80151A70();
void fn_8015376C();
void fn_80154B18();
void fn_80156BFC();
void fn_80160740();
void fn_80164BB4();
void fn_801D7D88();
void fn_801D7E68();
void fn_801D8520();
void get_disable_water();
void handle_mot_flags();
extern u8 jumptable_80212C8C[];
extern u8 jumptable_80212D10[];
extern u8 jumptable_80212D30[];
extern u8 jumptable_80212D50[];
extern u8 jumptable_80212D88[];
extern u8 jumptable_80212E40[];
extern u8 jumptable_80212E70[];
extern u8 jumptable_80212EDC[];
extern u8 jumptable_80212F90[];
extern u8 lbl_802029B0[];
extern u8 lbl_80203460[];
extern u8 lbl_802034E0[];
extern u8 lbl_802124F8[];
extern u8 lbl_802125F4[];
extern u8 lbl_80212868[];
extern u8 lbl_80222FB0[];
extern u8 lbl_802233A8[];
extern u8 lbl_8022342C[];
extern u8 lbl_802261D8[];
extern u8 lbl_8024AD70[];
extern u8 lbl_8027703C[4];
extern u8 lbl_80277078[8];
extern u8 lbl_80277380[4];
extern u8 lbl_80277390[4];
extern u8 lbl_80277394[4];
extern u8 lbl_80277398[8];
extern u8 lbl_802773C0[8];
extern u8 lbl_802773E8[4];
extern u8 lbl_80277830[4];
extern const gf64 lbl_8027A020;
extern const gf64 lbl_8027A028;
extern const gf32 lbl_8027A030;
extern const gf32 lbl_8027A034;
extern const gf64 lbl_8027A038;
extern const gf32 lbl_8027A040;
extern const gf32 lbl_8027A044;
extern const gf32 lbl_8027A048;
extern const gf32 lbl_8027A04C;
extern const gf32 lbl_8027A050;
extern const gf64 lbl_8027A058;
extern const gf64 lbl_8027A060;
extern const gf32 lbl_8027A068;
extern const gf32 lbl_8027A06C;
extern const gf64 lbl_8027A070;
extern const u8 lbl_8027A078[7];
extern const u8 lbl_8027A080[5];
extern const gf32 lbl_8027A088;
extern const gf64 lbl_8027A090;
extern const gf64 lbl_8027A098;
extern const gf32 lbl_8027A0A0;
extern const gf32 lbl_8027A0A4;
void memcpy();
void memset();
void movement_calculate();
void movement_set_chr();
void play_hiki_or_hiki2_sound();
void psAddGeneratorAppSRT();
void psClearPointJObj();
void psCreateGeneratorID();
void psCreateGeneratorIDJObjD();
void psCreateGeneratorIDJObjS();
void psDispParticles();
void psExecGenerator();
void psGenerateParticleID();
void psInitAppSRT();
void psInitGenerator();
void psInitParticle();
void psInterpretParticles();
void psKillAllGenerator();
void psKillAllParticle();
void psKillFamily();
void psKillGenerator();
void psKillParticle();
void psRemoveAppSRT();
void psRemoveGenerator();
void psRemoveParticle();
void psRestartFamily();
void psSetPointJObj();
void psSetPointJObjNodup();
void sound_queue_add();
void fn_800E657C();
void fn_800E6678();
void fn_800E66AC();
void fn_800E6794();
void fn_800E686C();
void fn_800E68E4();
void fn_800E6934();
void fn_800E69B4();
void fn_800E6A94();
void fn_800E6B08();
void fn_800E6CC8();
void fn_800E6EAC();
void fn_800E7030();
void fn_800E7170();
void fn_800E72EC();
void fn_800E7408();
void fn_800E7600();
void fn_800E7FD4();
void fn_800E806C();
void fn_800E81C8();
void fn_800E8374();
void fn_800E83B8();
void fn_800E844C();
void fn_800E84A0();
void fn_800E8540();
void fn_800E85E8();
void fn_800E8698();
void fn_800E87B4();
void fn_800E8808();
void fn_800E891C();
void fn_800E8C04();
void return_0_1();
void return_0_2();
void return_0_3();
void return_0_4();
void return_0_5();
void return_0_6();
void return_0_7();
void return_0_8();
void return_0_9();
void fn_800E8D54();
void fn_800E8E20();
void fn_800E8EDC();
void fn_800E8F5C();
void fn_800E9018();
void fn_800E90CC();
void fn_800E9178();
void fn_800E9224();
void fn_800E92C8();
void fn_800E9368();
void fn_800E93A4();
void fn_800E94DC();
void fn_800E9518();
void fn_800E9594();
void fn_800EA538();
void return_param_3();
void fn_800EC63C();
void fn_800EC934();
void fn_800EEBC0();
void fn_800EEBEC();
void fn_800EEC08();
void fn_800EEC18();
void fn_800EEC2C();
void fn_800EEC5C();
void fn_800EEC98();
void fn_800EED0C();
void fn_800EED30();
void fn_800EED54();
void fn_800EF210();
void call_PSMTXConcat();
void fn_800F3294();
void fn_800F32D4();
void fn_800F3310();
void call_PSMTXTranspose();
void fn_800F3364();
void fn_800F33C0();
void fn_800F33EC();
void fn_800F3410();
void call_PSMTXCopy();
void call_PSMTXIdentity();
void fn_800F3480();

asm void fn_800E657C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r3
    lwz r0, lbl_80277830(r13)
    cmplwi r0, 0x0
    beq lbl_800E665C
    mr r31, r0
    li r30, 0x0
lbl_800E65AC:
    lbz r0, 0x19(r31)
    cmplwi r0, 0x1
    bne lbl_800E65C8
    lhz r3, 0x1c(r31)
    li r4, 0x1
    bl psRestartFamily
    addi r30, r30, 0x1
lbl_800E65C8:
    lwz r31, 0x0(r31)
    cmplwi r31, 0x0
    bne lbl_800E65AC
    lwz r0, lbl_802773C0(r13)
    cmpwi r30, 0x0
    ori r4, r0, 0x2
    stw r4, lbl_802773C0(r13)
    beq lbl_800E665C
    cmpwi r29, 0x1
    beq lbl_800E6638
    bge lbl_800E665C
    cmpwi r29, 0x0
    bge lbl_800E6600
    b lbl_800E665C
lbl_800E6600:
    li r3, 0x0
    bl fn_8004F234
    cmpwi r3, 0x0
    bne lbl_800E6620
    li r3, 0x0
    bl fn_8004F460
    cmpwi r3, 0x0
    beq lbl_800E665C
lbl_800E6620:
    li r3, 0x1
    bl fn_800E61D4
    lwz r0, lbl_802773C0(r13)
    rlwinm r0, r0, 0, 31, 29
    stw r0, lbl_802773C0(r13)
    b lbl_800E665C
lbl_800E6638:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x221c(r3)
    lwz r3, 0x3c(r3)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_800E665C
    rlwinm r0, r4, 0, 31, 29
    stw r0, lbl_802773C0(r13)
lbl_800E665C:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800E6678() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r0, lbl_80277390(r13)
    cmpwi r0, 0x0
    beq lbl_800E669C
    bl TskFree
    li r0, 0x0
    stw r0, lbl_80277390(r13)
lbl_800E669C:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E66AC() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_8024AD70@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    addi r31, r3, lbl_8024AD70@l
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    li r29, 0x0
    stw r28, 0x10(r1)
    li r28, 0x0
lbl_800E66D8:
    lwz r3, 0x0(r31)
    b lbl_800E6710
lbl_800E66E0:
    lbz r4, 0x8(r3)
    lwz r30, 0x0(r3)
    cmplwi r4, 0x0
    beq lbl_800E6708
    subi r0, r4, 0x1
    clrlwi r0, r0, 24
    cmplwi r0, 0x1
    ble lbl_800E6708
    cmplwi r4, 0x4
    blt lbl_800E670C
lbl_800E6708:
    bl psKillParticle
lbl_800E670C:
    mr r3, r30
lbl_800E6710:
    cmplwi r3, 0x0
    bne lbl_800E66E0
    addi r29, r29, 0x1
    addi r31, r31, 0x4
    cmpwi r29, 0x10
    blt lbl_800E66D8
    lwz r3, lbl_80277830(r13)
    b lbl_800E676C
lbl_800E6730:
    lbz r4, 0x18(r3)
    lwz r30, 0x0(r3)
    cmplwi r4, 0x0
    beq lbl_800E6758
    subi r0, r4, 0x1
    clrlwi r0, r0, 24
    cmplwi r0, 0x1
    ble lbl_800E6758
    cmplwi r4, 0x4
    blt lbl_800E6768
lbl_800E6758:
    cmpwi r28, 0x0
    bne lbl_800E6764
    bl psKillGenerator
lbl_800E6764:
    li r28, 0x0
lbl_800E6768:
    mr r3, r30
lbl_800E676C:
    cmplwi r3, 0x0
    bne lbl_800E6730
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800E6794() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    beq lbl_800E67F0
    clrlwi. r0, r4, 31
    beq lbl_800E67C0
    li r0, 0xf0
    stw r0, 0x4(r3)
    li r3, 0x1
    b lbl_800E685C
lbl_800E67C0:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_800E67E8
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x58(r3)
    cmpwi r0, 0x3e9
    bne lbl_800E67E8
    bl fn_800E66AC
    li r3, 0x1
    b lbl_800E685C
lbl_800E67E8:
    li r3, 0x0
    b lbl_800E685C
lbl_800E67F0:
    lwz r0, 0x4(r3)
    cmpwi r0, 0x1
    beq lbl_800E6828
    bge lbl_800E680C
    cmpwi r0, 0x0
    bge lbl_800E6820
    b lbl_800E6858
lbl_800E680C:
    cmpwi r0, 0xf2
    bge lbl_800E6858
    cmpwi r0, 0xf0
    bge lbl_800E6854
    b lbl_800E6858
lbl_800E6820:
    li r0, 0x1
    stw r0, 0x4(r3)
lbl_800E6828:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    beq lbl_800E6840
    li r3, 0x0
    b lbl_800E685C
lbl_800E6840:
    li r3, 0x0
    bl psInterpretParticles
    li r3, 0x0
    bl psExecGenerator
    b lbl_800E6858
lbl_800E6854:
    bl fn_800E6678
lbl_800E6858:
    li r3, 0x0
lbl_800E685C:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E686C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, lbl_8024AD70@ha
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r27, r3
    addi r31, r5, lbl_8024AD70@l
    mr r28, r4
    li r29, 0x0
lbl_800E6890:
    lwz r3, 0x0(r31)
    b lbl_800E68B8
lbl_800E6898:
    lbz r0, 0x8(r3)
    lwz r30, 0x0(r3)
    cmplw r0, r27
    blt lbl_800E68B4
    cmplw r0, r28
    bgt lbl_800E68B4
    bl psKillParticle
lbl_800E68B4:
    mr r3, r30
lbl_800E68B8:
    cmplwi r3, 0x0
    bne lbl_800E6898
    addi r29, r29, 0x1
    addi r31, r31, 0x4
    cmpwi r29, 0x10
    blt lbl_800E6890
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800E68E4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r3, lbl_80277394(r13)
    cmplwi r3, 0x0
    beq lbl_800E6908
    bl fn_801D7E68
    li r0, 0x0
    stw r0, lbl_80277394(r13)
lbl_800E6908:
    lwz r3, lbl_80277398(r13)
    bl fn_800E6678
    bl psKillAllParticle
    bl psKillAllGenerator
    bl psRemoveParticle
    bl psRemoveGenerator
    bl psRemoveAppSRT
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E6934() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x1
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    bl fn_800E657C
    lwz r0, lbl_80277390(r13)
    cmpwi r0, 0x0
    beq lbl_800E69A0
    cmplwi r31, 0x2
    bne lbl_800E6974
    lwz r3, lbl_802773C0(r13)
    li r4, 0x2
    bl psDispParticles
    b lbl_800E69A0
lbl_800E6974:
    cmplwi r31, 0x1
    bne lbl_800E698C
    lwz r3, lbl_802773C0(r13)
    li r4, 0x1
    bl psDispParticles
    b lbl_800E69A0
lbl_800E698C:
    cmplwi r31, 0x0
    bne lbl_800E69A0
    lwz r3, lbl_802773C0(r13)
    li r4, 0x0
    bl psDispParticles
lbl_800E69A0:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E69B4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    li r0, 0x1
    stw r31, 0xc(r1)
    mr r31, r5
    stw r30, 0x8(r1)
    mr r30, r4
    stw r0, lbl_80277390(r13)
    bl psInitParticle
    mr r3, r30
    bl psInitGenerator
    mr r3, r31
    li r4, 0x74
    bl psInitAppSRT
    lis r3, psCreateGeneratorIDJObjS@ha
    addi r3, r3, psCreateGeneratorIDJObjS@l
    bl HSD_JObjSetSPtclCallback
    lis r3, psCreateGeneratorIDJObjD@ha
    addi r3, r3, psCreateGeneratorIDJObjD@l
    bl HSD_JObjSetDPtclCallback
    lis r3, psSetPointJObjNodup@ha
    addi r3, r3, psSetPointJObjNodup@l
    bl HSD_JObjSetPtclTargetCallback
    lis r3, 0x1
    li r4, 0x1e
    addi r3, r3, -0x8000
    li r5, 0x80
    bl fn_801D7D88
    lis r4, fn_800E6934@ha
    stw r3, lbl_80277394(r13)
    addi r4, r4, fn_800E6934@l
    li r5, 0x19
    li r6, 0x80
    bl fn_801D8520
    lis r4, fn_800E6794@ha
    li r3, 0x12
    addi r4, r4, fn_800E6794@l
    li r5, 0x14
    bl TskSetPrevMalloc
    stw r3, lbl_80277398(r13)
    li r4, 0x0
    li r5, 0x14
    bl memset
    lwz r3, lbl_80277398(r13)
    li r4, 0x1
    li r0, 0x0
    stw r4, 0x0(r3)
    lwz r3, lbl_80277398(r13)
    stw r0, 0x4(r3)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E6A94() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8022342C@ha
    mr r7, r3
    stw r0, 0x14(r1)
    addi r3, r4, lbl_8022342C@l
    li r5, 0x0
    li r6, -0x1
    stw r7, 0x860(r3)
    lwz r3, 0x114(r7)
    lwz r4, 0x110(r7)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    cmplwi r3, 0x0
    addi r6, r4, lbl_8022342C@l
    stw r3, 0x864(r6)
    beq lbl_800E6AF8
    li r3, 0x0
    li r0, 0x1e
    stw r3, 0x54(r6)
    li r3, 0x10
    li r4, 0x800
    li r5, 0x1
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
lbl_800E6AF8:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E6B08() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stmw r26, 0x18(r1)
    mr r27, r4
    mr r30, r7
    mr r26, r3
    mr r28, r5
    mr r29, r6
    lwz r4, 0x0(r7)
    bl fn_80160740
    mr. r31, r3
    bne lbl_800E6B44
    li r3, 0x0
    b lbl_800E6CB4
lbl_800E6B44:
    lwz r0, 0x4(r30)
    lfd f1, lbl_8027A020(r2)
    stw r0, 0x38(r31)
    lwz r0, 0x8(r30)
    stw r0, 0x3c(r31)
    lwz r0, 0xc(r30)
    stw r0, 0x40(r31)
    lwz r0, 0x10(r30)
    stw r0, 0x14(r31)
    lwz r0, 0x14(r30)
    stw r0, 0x18(r31)
    lfs f0, 0x18(r30)
    stfs f0, 0x64(r31)
    lfs f0, 0x1c(r30)
    stfs f0, 0x68(r31)
    lfs f0, 0x20(r30)
    stfs f0, 0x6c(r31)
    lfs f0, 0x24(r30)
    stfs f0, 0x70(r31)
    lfs f0, 0x28(r30)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x74(r31)
    lwz r0, 0x38(r30)
    cmpwi r0, 0x0
    ble lbl_800E6BF8
    lfs f0, 0x2c(r30)
    lis r0, 0x4330
    stw r0, 0x8(r1)
    fmul f0, f1, f0
    lfd f1, lbl_8027A028(r2)
    frsp f0, f0
    stfs f0, 0x78(r31)
    lwz r3, 0x38(r30)
    lwz r0, 0x3c(r30)
    lfs f2, 0x74(r31)
    add r0, r3, r0
    lfs f0, 0x78(r31)
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    fsubs f2, f2, f0
    lfd f0, 0x8(r1)
    fsubs f0, f0, f1
    fdivs f0, f2, f0
    stfs f0, 0x78(r31)
lbl_800E6BF8:
    lwz r0, 0x30(r30)
    cmplwi r27, 0x0
    sth r0, 0x44(r31)
    lwz r0, 0x34(r30)
    stw r0, 0x54(r31)
    lwz r0, 0x38(r30)
    sth r0, 0x4c(r31)
    lwz r0, 0x3c(r30)
    stw r0, 0x58(r31)
    lwz r0, 0x40(r30)
    stw r0, 0x7c(r31)
    lwz r0, 0x44(r30)
    stw r0, 0x50(r31)
    beq lbl_800E6CB0
    lwz r3, 0x114(r26)
    mr r4, r27
    mr r5, r28
    li r6, -0x1
    bl fn_80114B0C
    stw r3, 0x1c(r31)
    lwz r0, 0x1c(r31)
    cmplwi r0, 0x0
    bne lbl_800E6C64
    mr r3, r27
    mr r4, r28
    bl fn_80114AE4
    stw r3, 0x1c(r31)
lbl_800E6C64:
    lfd f3, lbl_8027A020(r2)
    lfs f0, 0x0(r29)
    lfs f1, 0x4(r29)
    fmul f0, f3, f0
    lfs f2, 0x8(r29)
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x20(r31)
    stfs f1, 0x24(r31)
    stfs f2, 0x28(r31)
    lwz r3, 0x1c(r31)
    cmplwi r3, 0x0
    beq lbl_800E6CB0
    addi r4, r31, 0x20
    addi r5, r31, 0x2c
    bl PSMTXMultVec
lbl_800E6CB0:
    mr r3, r31
lbl_800E6CB4:
    lmw r26, 0x18(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800E6CC8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r26, 0x8(r1)
    mr r27, r4
    mr r30, r7
    mr r26, r3
    mr r28, r5
    mr r29, r6
    lwz r4, 0x0(r7)
    bl fn_8015376C
    mr. r31, r3
    bne lbl_800E6D04
    li r3, 0x0
    b lbl_800E6E98
lbl_800E6D04:
    lwz r0, 0x4(r30)
    stw r0, 0x1278(r31)
    lwz r0, 0x8(r30)
    stw r0, 0x127c(r31)
    lwz r3, 0xc(r30)
    lwz r0, 0x10(r30)
    mullw r0, r3, r0
    cmpwi r0, 0x80
    bgt lbl_800E6D30
    stw r0, 0x24(r31)
    b lbl_800E6D38
lbl_800E6D30:
    li r0, 0x80
    stw r0, 0x24(r31)
lbl_800E6D38:
    lis r3, lbl_802029B0@ha
    li r4, 0x0
    addi r3, r3, lbl_802029B0@l
    bl fn_800710B0
    stw r3, 0x18(r31)
    cmplwi r27, 0x0
    lfd f1, lbl_8027A020(r2)
    lwz r0, 0x14(r30)
    stw r0, 0x1c(r31)
    lwz r0, 0x18(r30)
    stw r0, 0x20(r31)
    stw r27, 0x14(r31)
    lwz r0, 0x10(r30)
    stw r0, 0x28(r31)
    lfs f0, 0x1c(r30)
    stfs f0, 0x12b8(r31)
    lfs f0, 0x20(r30)
    stfs f0, 0x12bc(r31)
    lfs f0, 0x24(r30)
    stfs f0, 0x12a0(r31)
    lfs f0, 0x28(r30)
    stfs f0, 0x12a4(r31)
    lfs f0, 0x2c(r30)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x12a8(r31)
    lfs f0, 0x30(r30)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x12ac(r31)
    lfs f0, 0x34(r30)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x12b0(r31)
    lfs f0, 0x38(r30)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x12b4(r31)
    lwz r0, 0x3c(r30)
    sth r0, 0x1284(r31)
    lwz r0, 0x40(r30)
    stw r0, 0x1294(r31)
    lwz r0, 0x44(r30)
    sth r0, 0x128c(r31)
    lwz r0, 0x48(r30)
    stw r0, 0x1298(r31)
    lwz r0, 0x4c(r30)
    stw r0, 0x12c0(r31)
    lwz r0, 0x50(r30)
    stw r0, 0x1290(r31)
    beq lbl_800E6E94
    lwz r3, 0x114(r26)
    mr r4, r27
    mr r5, r28
    li r6, -0x1
    bl fn_80114B0C
    stw r3, 0x2c(r31)
    lwz r0, 0x2c(r31)
    cmplwi r0, 0x0
    bne lbl_800E6E38
    mr r3, r27
    mr r4, r28
    bl fn_80114AE4
    stw r3, 0x2c(r31)
lbl_800E6E38:
    lfd f3, lbl_8027A020(r2)
    addi r4, r31, 0x1260
    lfs f0, 0x0(r29)
    addi r5, r31, 0x48
    lfs f1, 0x4(r29)
    fmul f0, f3, f0
    lfs f2, 0x8(r29)
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x1260(r31)
    stfs f1, 0x1264(r31)
    stfs f2, 0x1268(r31)
    lwz r3, 0x2c(r31)
    bl PSMTXMultVec
    lfs f0, 0x48(r31)
    stfs f0, 0xc48(r31)
    lfs f0, 0x4c(r31)
    stfs f0, 0xc4c(r31)
    lfs f0, 0x50(r31)
    stfs f0, 0xc50(r31)
lbl_800E6E94:
    mr r3, r31
lbl_800E6E98:
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800E6EAC() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stfd f31, 0x20(r1)
    psq_st f31, 0x28(r1), 0, 0
    stmw r26, 0x8(r1)
    mr r26, r5
    mr r29, r4
    lwz r4, 0x4(r5)
    mr r28, r3
    lwz r5, 0x8(r5)
    addi r30, r26, 0x30
    lwz r6, 0xc(r26)
    bl fn_80150DEC
    mr. r31, r3
    beq lbl_800E7010
    lwz r0, 0x0(r26)
    lis r3, lbl_802029B0@ha
    lwz r5, 0x0(r31)
    addi r3, r3, lbl_802029B0@l
    ori r0, r0, 0x1000
    li r4, 0x0
    or r0, r5, r0
    stw r0, 0x0(r31)
    bl fn_800710B0
    stw r3, 0x18(r31)
    lfd f31, lbl_8027A020(r2)
    lwz r0, 0x10(r26)
    stw r0, 0x1c(r31)
    lwz r0, 0x14(r26)
    stw r0, 0x20(r31)
    lwz r0, 0x18(r26)
    sth r0, 0x3c(r31)
    lwz r0, 0x1c(r26)
    sth r0, 0x3e(r31)
    lwz r0, 0x20(r26)
    stw r0, 0x44(r31)
    lfs f0, 0x24(r26)
    fmul f0, f31, f0
    frsp f0, f0
    stfs f0, 0x4c(r31)
    lfs f0, 0x28(r26)
    fmul f0, f31, f0
    frsp f0, f0
    stfs f0, 0x50(r31)
    lfs f0, 0x2c(r26)
    fmul f0, f31, f0
    frsp f0, f0
    stfs f0, 0x54(r31)
    lwz r26, 0x14(r31)
    b lbl_800E7004
lbl_800E6F78:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 14, 14
    beq lbl_800E6F98
    lwz r4, 0x0(r30)
    mr r3, r29
    bl fn_80114AE4
    stw r3, 0x38(r27)
    b lbl_800E6FCC
lbl_800E6F98:
    lwz r3, 0x114(r28)
    mr r4, r29
    lwz r5, 0x0(r30)
    li r6, -0x1
    bl fn_80114B0C
    stw r3, 0x38(r27)
    lwz r0, 0x38(r27)
    cmplwi r0, 0x0
    bne lbl_800E6FCC
    lwz r4, 0x0(r30)
    mr r3, r29
    bl fn_80114AE4
    stw r3, 0x38(r27)
lbl_800E6FCC:
    lfs f0, 0x4(r30)
    fmul f0, f31, f0
    frsp f0, f0
    stfs f0, 0x10(r27)
    lfs f0, 0x8(r30)
    fmul f0, f31, f0
    frsp f0, f0
    stfs f0, 0x14(r27)
    lfs f0, 0xc(r30)
    addi r30, r30, 0x10
    fmul f0, f31, f0
    frsp f0, f0
    stfs f0, 0x18(r27)
    lwz r26, 0x8(r26)
lbl_800E7004:
    lwz r27, 0x0(r26)
    cmplwi r27, 0x1
    bne lbl_800E6F78
lbl_800E7010:
    mr r3, r31
    psq_l f31, 0x28(r1), 0, 0
    lfd f31, 0x20(r1)
    lmw r26, 0x8(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800E7030() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stmw r26, 0x28(r1)
    mr r28, r5
    mr r27, r4
    mr r29, r6
    mr r26, r3
    addi r30, r28, 0x20
    lwz r4, 0x4(r5)
    lwz r5, 0x8(r5)
    lwz r6, 0xc(r28)
    bl fn_80154B18
    mr. r31, r3
    beq lbl_800E7158
    lwz r4, 0x14(r31)
    lfd f3, lbl_8027A020(r2)
    b lbl_800E70C0
lbl_800E7078:
    lfs f0, 0x0(r30)
    lfs f1, 0x4(r30)
    fmul f0, f3, f0
    lfs f2, 0x8(r30)
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x10(r3)
    stfs f1, 0x14(r3)
    stfs f2, 0x18(r3)
    lfs f0, 0xc(r30)
    addi r30, r30, 0x10
    fmul f0, f3, f0
    frsp f0, f0
    stfs f0, 0x54(r3)
    lwz r4, 0x8(r4)
lbl_800E70C0:
    lwz r3, 0x0(r4)
    cmplwi r3, 0x1
    bne lbl_800E7078
    lwz r0, 0x0(r28)
    addi r3, r1, 0x8
    lwz r5, 0x0(r31)
    li r4, 0x1
    ori r0, r0, 0x1000
    li r6, 0xa
    or r0, r5, r0
    li r7, 0x0
    stw r0, 0x0(r31)
    li r8, 0x0
    lwz r5, 0x1c(r26)
    bl file_sprintf_concat
    addi r3, r1, 0x8
    li r4, 0x0
    bl fn_800710B0
    stw r3, 0x18(r31)
    mr r4, r27
    mr r5, r29
    li r6, -0x1
    lwz r3, 0x114(r26)
    bl fn_80114B0C
    stw r3, 0x2c(r31)
    lwz r0, 0x2c(r31)
    cmplwi r0, 0x0
    bne lbl_800E7140
    mr r3, r27
    mr r4, r29
    bl fn_80114AE4
    stw r3, 0x2c(r31)
lbl_800E7140:
    lwz r0, 0x10(r28)
    sth r0, 0x36(r31)
    lwz r0, 0x14(r28)
    sth r0, 0x38(r31)
    lwz r0, 0x18(r28)
    stw r0, 0x44(r31)
lbl_800E7158:
    mr r3, r31
    lmw r26, 0x28(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_800E7170() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stfd f31, 0x20(r1)
    psq_st f31, 0x28(r1), 0, 0
    stmw r26, 0x8(r1)
    lwz r0, 0x0(r5)
    mr r30, r5
    mr r28, r3
    mr r29, r4
    rlwinm. r0, r0, 0, 12, 12
    mr r31, r6
    beq lbl_800E71E8
    lwz r4, 0x4(r28)
    lis r3, lbl_8022342C@ha
    addi r6, r3, lbl_8022342C@l
    li r3, 0x10
    addi r0, r4, 0x3e8
    li r4, 0x800
    stw r0, 0x54(r6)
    li r5, 0x1
    lwz r0, 0x24(r30)
    stw r0, 0x58(r6)
    lwz r0, 0x1c(r30)
    stw r0, 0x60(r6)
    bl TskSendMsgTOT
    cmpwi r3, 0x0
    beq lbl_800E71E8
    li r3, 0x0
    b lbl_800E72D0
lbl_800E71E8:
    lwz r4, 0x0(r30)
    mr r3, r28
    lwz r5, 0x4(r30)
    lwz r6, 0x8(r30)
    lwz r7, 0xc(r30)
    bl fn_8014E818
    mr. r27, r3
    beq lbl_800E72CC
    lis r3, lbl_802029B0@ha
    li r4, 0x0
    addi r3, r3, lbl_802029B0@l
    bl fn_800710B0
    stw r3, 0x18(r27)
    li r3, 0x2
    li r0, 0x0
    lfd f31, lbl_8027A020(r2)
    stw r3, 0x1c(r27)
    stw r0, 0x20(r27)
    lwz r0, 0x10(r30)
    sth r0, 0x3e(r27)
    lfs f0, 0x14(r30)
    stfs f0, 0x54(r27)
    lwz r0, 0x18(r30)
    sth r0, 0x40(r27)
    lwz r0, 0x1c(r30)
    sth r0, 0x42(r27)
    lwz r0, 0x20(r30)
    stw r0, 0x48(r27)
    lwz r0, 0x24(r30)
    stw r0, 0x44(r27)
    lwz r26, 0x14(r27)
    b lbl_800E72C0
lbl_800E7268:
    lwz r3, 0x114(r28)
    mr r4, r29
    lwz r5, 0x0(r31)
    li r6, -0x1
    bl fn_80114B0C
    stw r3, 0x334(r30)
    lfs f0, 0x4(r31)
    lfs f1, 0x8(r31)
    fmul f0, f31, f0
    lfs f2, 0xc(r31)
    fmul f1, f31, f1
    fmul f2, f31, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x10(r30)
    stfs f1, 0x14(r30)
    stfs f2, 0x18(r30)
    lwz r0, 0x10(r31)
    addi r31, r31, 0x14
    stw r0, 0x338(r30)
    lwz r26, 0x8(r26)
lbl_800E72C0:
    lwz r30, 0x0(r26)
    cmplwi r30, 0x1
    bne lbl_800E7268
lbl_800E72CC:
    mr r3, r27
lbl_800E72D0:
    psq_l f31, 0x28(r1), 0, 0
    lfd f31, 0x20(r1)
    lmw r26, 0x8(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800E72EC() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r26, 0x8(r1)
    mr r28, r6
    mr r27, r4
    mr r31, r5
    mr r26, r3
    mr r29, r9
    mr r4, r7
    lwz r6, 0x0(r5)
    mr r5, r8
    bl fn_80147E00
    mr. r30, r3
    beq lbl_800E73F0
    lwz r3, 0x114(r26)
    mr r4, r27
    mr r5, r28
    li r6, -0x1
    bl fn_80114B0C
    stw r3, 0x38(r30)
    lwz r0, 0x38(r30)
    cmplwi r0, 0x0
    bne lbl_800E735C
    mr r3, r27
    mr r4, r28
    bl fn_80114AE4
    stw r3, 0x38(r30)
lbl_800E735C:
    lfs f0, 0x0(r29)
    stfs f0, 0x2c(r30)
    lfs f0, 0x4(r29)
    stfs f0, 0x30(r30)
    lfs f0, 0x8(r29)
    stfs f0, 0x34(r30)
    lwz r3, 0x4(r30)
    lwz r0, 0x0(r31)
    or r0, r3, r0
    stw r0, 0x4(r30)
    lwz r0, 0x4(r31)
    stw r0, 0x4c(r30)
    lwz r0, 0x8(r31)
    stw r0, 0x50(r30)
    lwz r0, 0xc(r31)
    stw r0, 0x68(r30)
    lwz r0, 0x10(r31)
    stw r0, 0x6c(r30)
    lwz r0, 0x14(r31)
    stw r0, 0x70(r30)
    lwz r0, 0x70(r30)
    cmpwi r0, 0x0
    beq lbl_800E73C4
    lwz r0, 0x4(r30)
    ori r0, r0, 0x2000
    stw r0, 0x4(r30)
lbl_800E73C4:
    lfd f1, lbl_8027A020(r2)
    lfs f0, 0x18(r31)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x74(r30)
    lfs f0, 0x1c(r31)
    stfs f0, 0x78(r30)
    lwz r0, 0x20(r31)
    stw r0, 0x80(r30)
    lwz r0, 0x24(r31)
    stw r0, 0x84(r30)
lbl_800E73F0:
    mr r3, r30
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800E7408() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stfd f31, 0x30(r1)
    psq_st f31, 0x38(r1), 0, 0
    stmw r24, 0x10(r1)
    lis r5, lbl_802233A8@ha
    mr r24, r3
    addi r3, r5, lbl_802233A8@l
    mr r25, r4
    lwz r0, 0x4(r3)
    mr r26, r6
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_800E7448
    li r3, 0x0
    b lbl_800E75E4
lbl_800E7448:
    lwz r0, 0x0(r26)
    rlwinm. r0, r0, 0, 9, 9
    beq lbl_800E7498
    cmplwi r7, 0x0
    beq lbl_800E747C
    lwz r4, 0x14(r7)
    lwz r3, 0x38(r26)
    lwz r4, 0x5c(r4)
    lwz r0, 0x3c(r26)
    add r3, r4, r3
    mr r28, r3
    add r27, r4, r0
    b lbl_800E74B8
lbl_800E747C:
    lwz r3, 0x38(r26)
    lwz r0, 0x3c(r26)
    add r28, r26, r3
    add r27, r26, r0
    addi r27, r27, 0x3c
    addi r28, r28, 0x38
    b lbl_800E74B8
lbl_800E7498:
    lwz r0, 0x4(r26)
    lis r4, lbl_802124F8@ha
    lis r3, lbl_802125F4@ha
    slwi r5, r0, 2
    addi r4, r4, lbl_802124F8@l
    addi r0, r3, lbl_802125F4@l
    lwzx r28, r4, r5
    mr r27, r0
lbl_800E74B8:
    lis r4, lbl_8022342C@ha
    lis r3, lbl_802029B0@ha
    lfd f31, lbl_8027A020(r2)
    addi r30, r4, lbl_8022342C@l
    addi r31, r3, lbl_802029B0@l
lbl_800E74CC:
    lwz r7, 0x0(r28)
    mr r3, r24
    lwz r8, 0x10(r26)
    mr r4, r25
    lwz r9, 0x14(r26)
    mr r5, r28
    lwz r10, 0x0(r26)
    mr r6, r27
    bl fn_8014C994
    mr. r29, r3
    beq lbl_800E75E0
    mr r3, r31
    li r4, 0x0
    bl fn_800710B0
    stw r3, 0x28(r29)
    lwz r0, 0x8(r26)
    stw r0, 0x2c(r29)
    lwz r0, 0xc(r26)
    stw r0, 0x30(r29)
    lfs f0, 0x18(r26)
    fmul f0, f31, f0
    frsp f0, f0
    stfs f0, 0x6c(r29)
    lfs f0, 0x1c(r26)
    fmul f0, f31, f0
    frsp f0, f0
    stfs f0, 0x70(r29)
    lfs f0, 0x20(r26)
    fmul f0, f31, f0
    frsp f0, f0
    stfs f0, 0x74(r29)
    lfs f0, 0x24(r26)
    fmul f0, f31, f0
    frsp f0, f0
    stfs f0, 0x78(r29)
    lfs f0, 0x28(r26)
    stfs f0, 0x7c(r29)
    lwz r0, 0x0(r26)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_800E7580
    lwz r0, 0x10(r29)
    oris r0, r0, 0x21
    ori r0, r0, 0x1000
    stw r0, 0x10(r29)
    b lbl_800E7590
lbl_800E7580:
    lwz r0, 0x10(r29)
    oris r0, r0, 0x1
    ori r0, r0, 0x1000
    stw r0, 0x10(r29)
lbl_800E7590:
    lwz r0, 0x2c(r26)
    cmplwi r28, 0x0
    sth r0, 0x8c(r29)
    lwz r0, 0x30(r26)
    stw r0, 0x90(r29)
    lwz r0, 0x34(r26)
    stw r0, 0x94(r29)
    stw r29, 0x860(r30)
    addi r30, r30, 0x4
    beq lbl_800E75E0
    addi r28, r28, 0x4
    b lbl_800E75C4
lbl_800E75C0:
    addi r28, r28, 0x4
lbl_800E75C4:
    lwz r0, 0x0(r28)
    cmpwi r0, 0x0
    bge lbl_800E75C0
    cmpwi r0, -0x2
    ble lbl_800E75E0
    addi r28, r28, 0x4
    b lbl_800E74CC
lbl_800E75E0:
    mr r3, r29
lbl_800E75E4:
    psq_l f31, 0x38(r1), 0, 0
    lfd f31, 0x30(r1)
    lmw r24, 0x10(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_800E7600() {
    nofralloc
    stwu r1, -0xd0(r1)
    mflr r0
    stw r0, 0xd4(r1)
    stfd f31, 0xc0(r1)
    psq_st f31, 0xc8(r1), 0, 0
    stfd f30, 0xb0(r1)
    psq_st f30, 0xb8(r1), 0, 0
    stfd f29, 0xa0(r1)
    psq_st f29, 0xa8(r1), 0, 0
    stfd f28, 0x90(r1)
    psq_st f28, 0x98(r1), 0, 0
    stfd f27, 0x80(r1)
    psq_st f27, 0x88(r1), 0, 0
    stfd f26, 0x70(r1)
    psq_st f26, 0x78(r1), 0, 0
    stmw r20, 0x40(r1)
    mr. r20, r4
    mr r28, r3
    mr r29, r6
    mr r30, r7
    bne lbl_800E7658
    lwz r20, 0x110(r28)
lbl_800E7658:
    cmpwi r5, 0x2
    beq lbl_800E7A64
    bge lbl_800E7674
    cmpwi r5, 0x0
    beq lbl_800E7684
    bge lbl_800E783C
    b lbl_800E7F8C
lbl_800E7674:
    cmpwi r5, 0x4
    beq lbl_800E7DA8
    bge lbl_800E7F8C
    b lbl_800E7C6C
lbl_800E7684:
    lwz r4, 0x0(r30)
    mr r3, r28
    bl fn_80149B60
    mr. r31, r3
    beq lbl_800E7F8C
    lwz r3, 0x114(r28)
    mr r4, r20
    lwz r5, 0x0(r29)
    li r6, -0x1
    bl fn_80114B0C
    stw r3, 0x7c(r31)
    lwz r0, 0x7c(r31)
    cmplwi r0, 0x0
    bne lbl_800E76CC
    lwz r4, 0x0(r29)
    mr r3, r20
    bl fn_80114AE4
    stw r3, 0x7c(r31)
lbl_800E76CC:
    lwz r3, 0x114(r28)
    mr r4, r20
    lwz r5, 0x4(r29)
    li r6, -0x1
    bl fn_80114B0C
    stw r3, 0x80(r31)
    lwz r0, 0x80(r31)
    cmplwi r0, 0x0
    bne lbl_800E7700
    lwz r4, 0x4(r29)
    mr r3, r20
    bl fn_80114AE4
    stw r3, 0x80(r31)
lbl_800E7700:
    lwz r3, 0x114(r28)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_800E772C
    lis r3, 0x1
    lwz r4, 0xc(r29)
    addi r0, r3, -0x8000
    subf r0, r4, r0
    slwi r0, r0, 1
    add r5, r4, r0
    b lbl_800E7730
lbl_800E772C:
    lwz r5, 0xc(r29)
lbl_800E7730:
    lwz r4, 0x8(r29)
    addi r3, r31, 0x1c
    addi r5, r5, 0x4000
    addi r0, r4, -0x8000
    neg r4, r0
    bl fn_80110214
    lwz r0, 0x0(r30)
    lis r3, lbl_802029B0@ha
    addi r3, r3, lbl_802029B0@l
    li r4, 0x0
    ori r0, r0, 0x1000
    stw r0, 0x40(r31)
    bl fn_800710B0
    stw r3, 0x48(r31)
    lfs f2, lbl_8027A030(r2)
    lwz r0, 0xc(r30)
    lfd f1, lbl_8027A020(r2)
    stw r0, 0x4c(r31)
    lwz r0, 0x10(r30)
    stw r0, 0x50(r31)
    lfs f0, 0x4(r30)
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r0, 0x1c(r1)
    stw r0, 0x84(r31)
    lfs f0, 0x8(r30)
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r0, 0x24(r1)
    stw r0, 0x88(r31)
    lfs f0, 0x3c(r30)
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x28(r1)
    lwz r0, 0x2c(r1)
    stw r0, 0x8c(r31)
    lwz r0, 0x44(r30)
    sth r0, 0x5a(r31)
    lwz r0, 0x14(r30)
    sth r0, 0x5c(r31)
    lwz r0, 0x18(r30)
    sth r0, 0x62(r31)
    lwz r0, 0x1c(r30)
    sth r0, 0x64(r31)
    lwz r0, 0x20(r30)
    sth r0, 0x60(r31)
    lwz r0, 0x2c(r30)
    sth r0, 0x5e(r31)
    lfs f0, 0x38(r30)
    stfs f0, 0x90(r31)
    lwz r0, 0x24(r30)
    sth r0, 0x68(r31)
    lwz r0, 0x28(r30)
    stw r0, 0x6c(r31)
    lfs f0, 0x40(r30)
    stfs f0, 0x78(r31)
    lfs f0, 0x30(r30)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x70(r31)
    lfs f0, 0x34(r30)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x74(r31)
    b lbl_800E7F8C
lbl_800E783C:
    lwz r21, 0x4(r29)
    lis r0, 0x1
    lis r4, 0x2
    lis r3, lbl_802029B0@ha
    divw r23, r0, r21
    lfd f27, lbl_8027A028(r2)
    lfs f31, lbl_8027A034(r2)
    addi r26, r4, -0x8000
    lfd f30, lbl_8027A020(r2)
    addi r25, r3, lbl_802029B0@l
    lfs f29, lbl_8027A038(r2)
    li r22, 0x0
    lfs f28, lbl_8027A030(r2)
    li r24, 0x0
    lis r27, 0x4330
    b lbl_800E7A58
lbl_800E787C:
    lwz r4, 0x0(r30)
    mr r3, r28
    bl fn_80149B60
    mr. r31, r3
    beq lbl_800E7F8C
    lwz r3, 0x114(r28)
    mr r4, r20
    lwz r5, 0x0(r29)
    li r6, -0x1
    bl fn_80114B0C
    stw r3, 0x7c(r31)
    lwz r3, 0x7c(r31)
    lfs f26, 0xc(r29)
    lfs f2, 0xc(r3)
    lfs f1, 0x1c(r3)
    lfs f0, 0x2c(r3)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lfs f0, 0x10(r29)
    stw r0, 0x2c(r1)
    addi r0, r24, 0x2
    srawi r5, r0, 2
    fsubs f4, f0, f26
    stw r27, 0x28(r1)
    addi r0, r5, 0x1000
    rlwinm r3, r0, 2, 16, 29
    lwz r4, lbl_8027703C(r13)
    lfd f0, 0x28(r1)
    rlwinm r0, r5, 2, 16, 29
    lfsx f3, r4, r3
    fsubs f5, f0, f27
    lfs f2, 0x8(r1)
    lfsx f1, r4, r0
    addi r3, r31, 0x34
    lfs f0, 0x10(r1)
    subf r5, r24, r26
    fmuls f4, f4, f5
    stfs f29, 0xc(r1)
    fdivs f4, f4, f31
    fadds f4, f26, f4
    fmul f4, f30, f4
    fmadd f2, f4, f3, f2
    fmadd f0, f4, f1, f0
    frsp f2, f2
    frsp f1, f0
    stfs f2, 0x28(r31)
    stfs f29, 0x2c(r31)
    stfs f1, 0x30(r31)
    lfs f0, 0x8(r29)
    stfs f2, 0x8(r1)
    fmuls f0, f28, f0
    stfs f1, 0x10(r1)
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r4, 0x24(r1)
    bl fn_80110274
    lwz r0, 0x0(r30)
    mr r3, r25
    li r4, 0x0
    oris r0, r0, 0x18
    ori r0, r0, 0x1000
    stw r0, 0x40(r31)
    bl fn_800710B0
    stw r3, 0x48(r31)
    add r24, r24, r23
    addi r22, r22, 0x1
    lwz r0, 0xc(r30)
    stw r0, 0x4c(r31)
    lwz r0, 0x10(r30)
    stw r0, 0x50(r31)
    lfs f0, 0x4(r30)
    fmuls f0, f28, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r0, 0x1c(r1)
    stw r0, 0x84(r31)
    lfs f0, 0x8(r30)
    fmuls f0, f28, f0
    fctiwz f0, f0
    stfd f0, 0x30(r1)
    lwz r0, 0x34(r1)
    stw r0, 0x88(r31)
    lfs f0, 0x3c(r30)
    fmuls f0, f28, f0
    fctiwz f0, f0
    stfd f0, 0x38(r1)
    lwz r0, 0x3c(r1)
    stw r0, 0x8c(r31)
    lwz r0, 0x44(r30)
    sth r0, 0x5a(r31)
    lwz r0, 0x14(r30)
    sth r0, 0x5c(r31)
    lwz r0, 0x18(r30)
    sth r0, 0x62(r31)
    lwz r0, 0x1c(r30)
    sth r0, 0x64(r31)
    lwz r0, 0x20(r30)
    sth r0, 0x60(r31)
    lwz r0, 0x2c(r30)
    sth r0, 0x5e(r31)
    lfs f0, 0x38(r30)
    stfs f0, 0x90(r31)
    lwz r0, 0x24(r30)
    sth r0, 0x68(r31)
    lwz r0, 0x28(r30)
    stw r0, 0x6c(r31)
    lfs f0, 0x40(r30)
    stfs f0, 0x78(r31)
    lfs f0, 0x30(r30)
    fmul f0, f30, f0
    frsp f0, f0
    stfs f0, 0x70(r31)
    lfs f0, 0x34(r30)
    fmul f0, f30, f0
    frsp f0, f0
    stfs f0, 0x74(r31)
lbl_800E7A58:
    cmpw r22, r21
    blt lbl_800E787C
    b lbl_800E7F8C
lbl_800E7A64:
    lwz r22, 0xc(r29)
    lis r0, 0x1
    li r21, 0x0
    lis r4, 0x2
    divw r23, r0, r22
    lis r3, lbl_802029B0@ha
    lfd f28, lbl_8027A028(r2)
    mr r24, r21
    lfs f29, lbl_8027A034(r2)
    addi r26, r4, -0x8000
    lfd f30, lbl_8027A020(r2)
    addi r27, r3, lbl_802029B0@l
    lfs f31, lbl_8027A030(r2)
    lis r25, 0x4330
    b lbl_800E7C60
lbl_800E7AA0:
    lwz r4, 0x0(r30)
    mr r3, r28
    bl fn_80149B60
    mr. r31, r3
    beq lbl_800E7F8C
    lfs f2, 0x0(r29)
    lfs f1, 0x4(r29)
    lfs f0, 0x8(r29)
    stfs f2, 0x8(r1)
    lfs f26, 0x14(r29)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lfs f0, 0x18(r29)
    stw r0, 0x3c(r1)
    addi r0, r24, 0x2
    srawi r5, r0, 2
    fsubs f0, f0, f26
    stw r25, 0x38(r1)
    addi r0, r5, 0x1000
    rlwinm r3, r0, 2, 16, 29
    lwz r4, lbl_8027703C(r13)
    lfd f1, 0x38(r1)
    rlwinm r0, r5, 2, 16, 29
    lfsx f4, r4, r3
    fsubs f5, f1, f28
    lfs f3, 0x8(r1)
    lfsx f2, r4, r0
    addi r3, r31, 0x34
    lfs f1, 0x10(r1)
    subf r5, r24, r26
    fmuls f5, f0, f5
    lfs f0, 0xc(r1)
    fdivs f5, f5, f29
    fadds f5, f26, f5
    fmul f5, f30, f5
    fmadd f3, f5, f4, f3
    fmadd f1, f5, f2, f1
    frsp f2, f3
    frsp f1, f1
    stfs f2, 0x28(r31)
    stfs f0, 0x2c(r31)
    stfs f1, 0x30(r31)
    lfs f0, 0x10(r29)
    stfs f2, 0x8(r1)
    fmuls f0, f31, f0
    stfs f1, 0x10(r1)
    fctiwz f0, f0
    stfd f0, 0x30(r1)
    lwz r4, 0x34(r1)
    bl fn_80110274
    lwz r0, 0x0(r30)
    mr r3, r27
    li r4, 0x0
    oris r0, r0, 0x18
    ori r0, r0, 0x1000
    stw r0, 0x40(r31)
    bl fn_800710B0
    stw r3, 0x48(r31)
    add r24, r24, r23
    addi r21, r21, 0x1
    lwz r0, 0xc(r30)
    stw r0, 0x4c(r31)
    lwz r0, 0x10(r30)
    stw r0, 0x50(r31)
    lfs f0, 0x4(r30)
    fmuls f0, f31, f0
    fctiwz f0, f0
    stfd f0, 0x28(r1)
    lwz r0, 0x2c(r1)
    stw r0, 0x84(r31)
    lfs f0, 0x8(r30)
    fmuls f0, f31, f0
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r0, 0x24(r1)
    stw r0, 0x88(r31)
    lfs f0, 0x3c(r30)
    fmuls f0, f31, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r0, 0x1c(r1)
    stw r0, 0x8c(r31)
    lwz r0, 0x44(r30)
    sth r0, 0x5a(r31)
    lwz r0, 0x14(r30)
    sth r0, 0x5c(r31)
    lwz r0, 0x18(r30)
    sth r0, 0x62(r31)
    lwz r0, 0x1c(r30)
    sth r0, 0x64(r31)
    lwz r0, 0x20(r30)
    sth r0, 0x60(r31)
    lwz r0, 0x2c(r30)
    sth r0, 0x5e(r31)
    lfs f0, 0x38(r30)
    stfs f0, 0x90(r31)
    lwz r0, 0x24(r30)
    sth r0, 0x68(r31)
    lwz r0, 0x28(r30)
    stw r0, 0x6c(r31)
    lfs f0, 0x40(r30)
    stfs f0, 0x78(r31)
    lfs f0, 0x30(r30)
    fmul f0, f30, f0
    frsp f0, f0
    stfs f0, 0x70(r31)
    lfs f0, 0x34(r30)
    fmul f0, f30, f0
    frsp f0, f0
    stfs f0, 0x74(r31)
lbl_800E7C60:
    cmpw r21, r22
    blt lbl_800E7AA0
    b lbl_800E7F8C
lbl_800E7C6C:
    lwz r4, 0x0(r30)
    mr r3, r28
    bl fn_80149B60
    mr. r31, r3
    beq lbl_800E7F8C
    lfs f0, 0x0(r29)
    lis r3, lbl_802029B0@ha
    addi r3, r3, lbl_802029B0@l
    li r4, 0x0
    stfs f0, 0x28(r31)
    lfs f0, 0x4(r29)
    stfs f0, 0x2c(r31)
    lfs f0, 0x8(r29)
    stfs f0, 0x30(r31)
    lfs f0, 0xc(r29)
    stfs f0, 0x34(r31)
    lfs f0, 0x10(r29)
    stfs f0, 0x38(r31)
    lfs f0, 0x14(r29)
    stfs f0, 0x3c(r31)
    lwz r0, 0x0(r30)
    oris r0, r0, 0x18
    ori r0, r0, 0x1000
    stw r0, 0x40(r31)
    bl fn_800710B0
    stw r3, 0x48(r31)
    lfs f2, lbl_8027A030(r2)
    lwz r0, 0xc(r30)
    lfd f1, lbl_8027A020(r2)
    stw r0, 0x4c(r31)
    lwz r0, 0x10(r30)
    stw r0, 0x50(r31)
    lfs f0, 0x4(r30)
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x38(r1)
    lwz r0, 0x3c(r1)
    stw r0, 0x84(r31)
    lfs f0, 0x8(r30)
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x30(r1)
    lwz r0, 0x34(r1)
    stw r0, 0x88(r31)
    lfs f0, 0x3c(r30)
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x28(r1)
    lwz r0, 0x2c(r1)
    stw r0, 0x8c(r31)
    lwz r0, 0x44(r30)
    sth r0, 0x5a(r31)
    lwz r0, 0x14(r30)
    sth r0, 0x5c(r31)
    lwz r0, 0x18(r30)
    sth r0, 0x62(r31)
    lwz r0, 0x1c(r30)
    sth r0, 0x64(r31)
    lwz r0, 0x20(r30)
    sth r0, 0x60(r31)
    lwz r0, 0x2c(r30)
    sth r0, 0x5e(r31)
    lfs f0, 0x38(r30)
    stfs f0, 0x90(r31)
    lwz r0, 0x24(r30)
    sth r0, 0x68(r31)
    lwz r0, 0x28(r30)
    stw r0, 0x6c(r31)
    lfs f0, 0x40(r30)
    stfs f0, 0x78(r31)
    lfs f0, 0x30(r30)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x70(r31)
    lfs f0, 0x34(r30)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x74(r31)
    b lbl_800E7F8C
lbl_800E7DA8:
    lwz r4, 0x0(r30)
    mr r3, r28
    bl fn_80149B60
    mr. r31, r3
    beq lbl_800E7F8C
    lwz r3, 0x114(r28)
    mr r4, r20
    lwz r5, 0x0(r29)
    li r6, -0x1
    bl fn_80114B0C
    stw r3, 0x7c(r31)
    lwz r0, 0x7c(r31)
    cmplwi r0, 0x0
    bne lbl_800E7DF0
    lwz r4, 0x0(r29)
    mr r3, r20
    bl fn_80114AE4
    stw r3, 0x7c(r31)
lbl_800E7DF0:
    lwz r3, 0x114(r28)
    mr r4, r20
    lwz r5, 0x10(r29)
    li r6, -0x1
    bl fn_80114B0C
    stw r3, 0x80(r31)
    lwz r0, 0x80(r31)
    cmplwi r0, 0x0
    bne lbl_800E7E24
    lwz r4, 0x10(r29)
    mr r3, r20
    bl fn_80114AE4
    stw r3, 0x80(r31)
lbl_800E7E24:
    lwz r3, 0x114(r28)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_800E7E50
    lis r3, 0x1
    lwz r4, 0x18(r29)
    addi r0, r3, -0x8000
    subf r0, r4, r0
    slwi r0, r0, 1
    add r5, r4, r0
    b lbl_800E7E54
lbl_800E7E50:
    lwz r5, 0x18(r29)
lbl_800E7E54:
    lwz r4, 0x14(r29)
    addi r3, r31, 0x1c
    addi r5, r5, 0x4000
    addi r0, r4, -0x8000
    neg r4, r0
    bl fn_80110214
    lwz r0, 0x0(r30)
    lis r3, lbl_802029B0@ha
    addi r3, r3, lbl_802029B0@l
    li r4, 0x0
    ori r0, r0, 0x1000
    stw r0, 0x40(r31)
    bl fn_800710B0
    stw r3, 0x48(r31)
    lfs f1, lbl_8027A030(r2)
    lwz r0, 0xc(r30)
    lfd f3, lbl_8027A020(r2)
    stw r0, 0x4c(r31)
    lwz r0, 0x10(r30)
    stw r0, 0x50(r31)
    lfs f0, 0x4(r30)
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x38(r1)
    lwz r0, 0x3c(r1)
    stw r0, 0x84(r31)
    lfs f0, 0x8(r30)
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x30(r1)
    lwz r0, 0x34(r1)
    stw r0, 0x88(r31)
    lfs f0, 0x3c(r30)
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x28(r1)
    lwz r0, 0x2c(r1)
    stw r0, 0x8c(r31)
    lwz r0, 0x44(r30)
    sth r0, 0x5a(r31)
    lwz r0, 0x14(r30)
    sth r0, 0x5c(r31)
    lwz r0, 0x18(r30)
    sth r0, 0x62(r31)
    lwz r0, 0x1c(r30)
    sth r0, 0x64(r31)
    lwz r0, 0x20(r30)
    sth r0, 0x60(r31)
    lwz r0, 0x2c(r30)
    sth r0, 0x5e(r31)
    lfs f0, 0x38(r30)
    stfs f0, 0x90(r31)
    lwz r0, 0x24(r30)
    sth r0, 0x68(r31)
    lwz r0, 0x28(r30)
    stw r0, 0x6c(r31)
    lfs f0, 0x40(r30)
    stfs f0, 0x78(r31)
    lfs f0, 0x30(r30)
    fmul f0, f3, f0
    frsp f0, f0
    stfs f0, 0x70(r31)
    lfs f0, 0x34(r30)
    fmul f0, f3, f0
    frsp f0, f0
    stfs f0, 0x74(r31)
    lfs f0, 0x4(r29)
    lfs f1, 0x8(r29)
    fmul f0, f3, f0
    lfs f2, 0xc(r29)
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x10(r31)
    stfs f1, 0x14(r31)
    stfs f2, 0x18(r31)
lbl_800E7F8C:
    mr r3, r31
    psq_l f31, 0xc8(r1), 0, 0
    lfd f31, 0xc0(r1)
    psq_l f30, 0xb8(r1), 0, 0
    lfd f30, 0xb0(r1)
    psq_l f29, 0xa8(r1), 0, 0
    lfd f29, 0xa0(r1)
    psq_l f28, 0x98(r1), 0, 0
    lfd f28, 0x90(r1)
    psq_l f27, 0x88(r1), 0, 0
    lfd f27, 0x80(r1)
    psq_l f26, 0x78(r1), 0, 0
    lfd f26, 0x70(r1)
    lmw r20, 0x40(r1)
    lwz r0, 0xd4(r1)
    mtlr r0
    addi r1, r1, 0xd0
    blr
}

asm void fn_800E7FD4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r6, r4
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    mr r5, r3
    lwz r3, 0x0(r31)
    lwz r4, 0x8(r31)
    lwz r7, 0x4(r31)
    bl fn_8014AAB0
    cmplwi r3, 0x0
    beq lbl_800E8058
    lfs f0, 0xc(r31)
    stfs f0, 0x28(r3)
    lfs f0, 0x10(r31)
    stfs f0, 0x2c(r3)
    lwz r0, 0x14(r31)
    stw r0, 0x30(r3)
    lwz r0, 0x18(r31)
    stw r0, 0x34(r3)
    lwz r0, 0x1c(r31)
    stw r0, 0x38(r3)
    lwz r0, 0x20(r31)
    stw r0, 0x3c(r3)
    lwz r0, 0x24(r31)
    sth r0, 0x40(r3)
    lwz r0, 0x28(r31)
    sth r0, 0x42(r3)
    lfs f0, 0x2c(r31)
    stfs f0, 0x50(r3)
    lfs f0, 0x30(r31)
    stfs f0, 0x4c(r3)
lbl_800E8058:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E806C() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    lfd f3, lbl_8027A020(r2)
    stw r0, 0x44(r1)
    stmw r27, 0x2c(r1)
    mr r28, r4
    mr r29, r5
    mr r27, r3
    mr r30, r6
    addi r4, r1, 0x18
    addi r5, r1, 0x8
    lfs f0, 0x1c(r3)
    lfs f2, 0x18(r3)
    fmul f4, f3, f0
    lfs f1, 0x14(r3)
    lfs f0, 0x10(r3)
    fmul f2, f3, f2
    fmul f1, f3, f1
    fmul f0, f3, f0
    frsp f4, f4
    frsp f2, f2
    frsp f1, f1
    frsp f0, f0
    stfs f4, 0x24(r1)
    stfs f1, 0x1c(r1)
    stfs f0, 0x18(r1)
    stfs f2, 0x20(r1)
    lfs f0, 0x2c(r3)
    lfs f2, 0x28(r3)
    fmul f4, f3, f0
    lfs f1, 0x24(r3)
    lfs f0, 0x20(r3)
    fmul f2, f3, f2
    fmul f1, f3, f1
    fmul f0, f3, f0
    frsp f4, f4
    frsp f2, f2
    frsp f1, f1
    frsp f0, f0
    stfs f4, 0x14(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x8(r1)
    stfs f2, 0x10(r1)
    lwz r3, 0x0(r3)
    bl fn_8014FCA0
    mr. r31, r3
    beq lbl_800E81B0
    mr r4, r30
    mr r5, r29
    addi r3, r31, 0x50
    bl fn_8010FB5C
    lfs f0, 0x0(r28)
    stfs f0, 0x5c(r31)
    lfs f0, 0x4(r28)
    stfs f0, 0x6c(r31)
    lfs f0, 0x8(r28)
    stfs f0, 0x7c(r31)
    lfs f0, 0x30(r27)
    stfs f0, 0x34(r31)
    lfs f0, 0x34(r27)
    stfs f0, 0x38(r31)
    lfs f0, 0x38(r27)
    stfs f0, 0x3c(r31)
    lfs f0, 0x3c(r27)
    stfs f0, 0x40(r31)
    lfs f0, 0x40(r27)
    stfs f0, 0x44(r31)
    lfs f0, 0x44(r27)
    stfs f0, 0x48(r31)
    lfs f0, 0x48(r27)
    stfs f0, 0x4c(r31)
    lwz r0, 0x8(r27)
    stw r0, 0x94(r31)
    lfs f0, 0xc(r27)
    stfs f0, 0x98(r31)
    lwz r0, 0x4(r27)
    stw r0, 0x10(r31)
    lwz r0, 0x4c(r27)
    stw r0, 0x9c(r31)
    lwz r0, 0x50(r27)
    stw r0, 0xa0(r31)
lbl_800E81B0:
    mr r3, r31
    lmw r27, 0x2c(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_800E81C8() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    lfd f3, lbl_8027A020(r2)
    stw r0, 0x54(r1)
    stmw r26, 0x38(r1)
    mr r27, r4
    mr r28, r5
    mr r26, r3
    mr r29, r6
    mr r30, r7
    addi r4, r1, 0x28
    lfs f0, 0x1c(r5)
    lfs f2, 0x18(r5)
    fmul f4, f3, f0
    lfs f1, 0x14(r5)
    lfs f0, 0x10(r5)
    addi r5, r1, 0x18
    fmul f2, f3, f2
    fmul f1, f3, f1
    fmul f0, f3, f0
    frsp f4, f4
    frsp f2, f2
    frsp f1, f1
    frsp f0, f0
    stfs f4, 0x34(r1)
    stfs f1, 0x2c(r1)
    stfs f0, 0x28(r1)
    stfs f2, 0x30(r1)
    lfs f0, 0x2c(r28)
    lfs f2, 0x28(r28)
    fmul f4, f3, f0
    lfs f1, 0x24(r28)
    lfs f0, 0x20(r28)
    fmul f2, f3, f2
    fmul f1, f3, f1
    fmul f0, f3, f0
    frsp f4, f4
    frsp f2, f2
    frsp f1, f1
    frsp f0, f0
    stfs f4, 0x24(r1)
    stfs f1, 0x1c(r1)
    stfs f0, 0x18(r1)
    stfs f2, 0x20(r1)
    lwz r3, 0x0(r28)
    bl fn_8014FCA0
    mr. r31, r3
    beq lbl_800E835C
    lwz r3, 0x114(r26)
    mr r4, r27
    mr r5, r30
    li r6, -0x1
    bl fn_80114B0C
    stw r3, 0x80(r31)
    lwz r0, 0x80(r31)
    cmplwi r0, 0x0
    bne lbl_800E82BC
    mr r3, r27
    mr r4, r30
    bl fn_80114AE4
    stw r3, 0x80(r31)
lbl_800E82BC:
    lfs f0, 0x0(r29)
    addi r4, r31, 0x84
    addi r5, r1, 0x8
    stfs f0, 0x84(r31)
    lfs f0, 0x4(r29)
    stfs f0, 0x88(r31)
    lfs f0, 0x8(r29)
    stfs f0, 0x8c(r31)
    lwz r3, 0x80(r31)
    bl PSMTXMultVec
    lfs f0, 0x8(r1)
    stfs f0, 0x5c(r31)
    lfs f0, 0xc(r1)
    stfs f0, 0x6c(r31)
    lfs f0, 0x10(r1)
    stfs f0, 0x7c(r31)
    lfs f0, 0x30(r28)
    stfs f0, 0x34(r31)
    lfs f0, 0x34(r28)
    stfs f0, 0x38(r31)
    lfs f0, 0x38(r28)
    stfs f0, 0x3c(r31)
    lfs f0, 0x3c(r28)
    stfs f0, 0x40(r31)
    lfs f0, 0x40(r28)
    stfs f0, 0x44(r31)
    lfs f0, 0x44(r28)
    stfs f0, 0x48(r31)
    lfs f0, 0x48(r28)
    stfs f0, 0x4c(r31)
    lwz r0, 0x8(r28)
    stw r0, 0x94(r31)
    lfs f0, 0xc(r28)
    stfs f0, 0x98(r31)
    lwz r0, 0x4(r28)
    stw r0, 0x10(r31)
    lwz r0, 0x4c(r28)
    stw r0, 0x9c(r31)
    lwz r0, 0x50(r28)
    stw r0, 0xa0(r31)
lbl_800E835C:
    mr r3, r31
    lmw r26, 0x38(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_800E8374() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r7
    lwz r5, 0x14(r3)
    mr r3, r4
    lwz r0, 0x0(r7)
    lwz r4, 0x5c(r5)
    add r4, r4, r0
    bl fn_80151A70
    lwz r0, 0x14(r1)
    addi r3, r31, 0x4
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E83B8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    mr r6, r5
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r7
    lwz r3, 0x14(r3)
    lwz r0, 0x0(r7)
    lwz r7, 0x5c(r3)
    mr r3, r4
    lwz r5, 0x4(r31)
    mr r4, r6
    addi r6, r31, 0x8
    add r7, r7, r0
    bl fn_800E6CC8
    cmplwi r3, 0x0
    beq lbl_800E8434
    lfs f1, lbl_8027A030(r2)
    lis r0, 0x4330
    lfs f0, 0x14(r31)
    stw r0, 0x10(r1)
    fmuls f0, f1, f0
    lfd f1, lbl_8027A028(r2)
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f1
    stfs f0, 0x1280(r3)
lbl_800E8434:
    lwz r0, 0x24(r1)
    addi r3, r31, 0x18
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800E844C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r6, r5
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r7
    lwz r3, 0x14(r3)
    lwz r0, 0x0(r7)
    lwz r7, 0x5c(r3)
    mr r3, r4
    lwz r5, 0x4(r31)
    mr r4, r6
    addi r6, r31, 0x8
    add r7, r7, r0
    bl fn_800E6B08
    lwz r0, 0x14(r1)
    addi r3, r31, 0x14
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E84A0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r6, 0x1
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r7
    lwz r3, 0x14(r3)
    lwz r0, 0x0(r7)
    lwz r3, 0x5c(r3)
    add r0, r3, r0
    beq lbl_800E84F4
    bge lbl_800E8528
    cmpwi r6, 0x0
    bge lbl_800E84DC
    b lbl_800E8528
lbl_800E84DC:
    mr r3, r4
    mr r4, r5
    mr r5, r0
    bl fn_800E6EAC
    addi r31, r31, 0x4
    b lbl_800E8528
lbl_800E84F4:
    mr r3, r4
    mr r4, r5
    mr r5, r0
    bl fn_800E6EAC
    cmplwi r3, 0x0
    beq lbl_800E8524
    lwz r0, 0x4(r31)
    sth r0, 0x3c(r3)
    lwz r0, 0x8(r31)
    sth r0, 0x3e(r3)
    lwz r0, 0xc(r31)
    stw r0, 0x44(r3)
lbl_800E8524:
    addi r31, r31, 0x10
lbl_800E8528:
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E8540() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r6, 0x1
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r7
    lwz r3, 0x14(r3)
    lwz r0, 0x0(r7)
    lwz r3, 0x5c(r3)
    add r0, r3, r0
    beq lbl_800E8598
    bge lbl_800E85D0
    cmpwi r6, 0x0
    bge lbl_800E857C
    b lbl_800E85D0
lbl_800E857C:
    lwz r6, 0x4(r31)
    mr r3, r4
    mr r4, r5
    mr r5, r0
    bl fn_800E7030
    addi r31, r31, 0x8
    b lbl_800E85D0
lbl_800E8598:
    lwz r6, 0x4(r31)
    mr r3, r4
    mr r4, r5
    mr r5, r0
    bl fn_800E7030
    cmplwi r3, 0x0
    beq lbl_800E85CC
    lwz r0, 0x8(r31)
    sth r0, 0x36(r3)
    lwz r0, 0xc(r31)
    sth r0, 0x38(r3)
    lwz r0, 0x10(r31)
    stw r0, 0x44(r3)
lbl_800E85CC:
    addi r31, r31, 0x14
lbl_800E85D0:
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E85E8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r6, 0x1
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r7
    beq lbl_800E863C
    bge lbl_800E8680
    cmpwi r6, 0x0
    bge lbl_800E8614
    b lbl_800E8680
lbl_800E8614:
    lwz r6, 0x14(r3)
    mr r3, r4
    mr r4, r5
    lwz r0, 0x0(r31)
    lwz r5, 0x5c(r6)
    add r5, r5, r0
    addi r6, r5, 0x28
    bl fn_800E7170
    addi r31, r31, 0x4
    b lbl_800E8680
lbl_800E863C:
    lwz r6, 0x14(r3)
    mr r3, r4
    mr r4, r5
    lwz r0, 0x0(r31)
    lwz r5, 0x5c(r6)
    add r5, r5, r0
    addi r6, r5, 0x28
    bl fn_800E7170
    cmplwi r3, 0x0
    beq lbl_800E867C
    lwz r0, 0x4(r31)
    sth r0, 0x40(r3)
    lwz r0, 0x8(r31)
    sth r0, 0x42(r3)
    lwz r0, 0xc(r31)
    stw r0, 0x48(r3)
lbl_800E867C:
    addi r31, r31, 0x10
lbl_800E8680:
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E8698() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r7
    stw r30, 0x18(r1)
    mr r30, r6
    cmpwi r30, 0x1
    beq lbl_800E86E0
    bge lbl_800E86F0
    cmpwi r30, 0x0
    bge lbl_800E86CC
    b lbl_800E86F0
lbl_800E86CC:
    lwz r3, 0x14(r3)
    lwz r0, 0x18(r31)
    lwz r3, 0x5c(r3)
    add r0, r3, r0
    b lbl_800E86F0
lbl_800E86E0:
    lwz r3, 0x14(r3)
    lwz r0, 0x18(r31)
    lwz r3, 0x5c(r3)
    add r0, r3, r0
lbl_800E86F0:
    lfd f3, lbl_8027A020(r2)
    mr r3, r4
    lfs f2, 0xc(r31)
    mr r4, r5
    lfs f1, 0x8(r31)
    mr r5, r0
    lfs f0, 0x4(r31)
    fmul f2, f3, f2
    addi r9, r1, 0x8
    fmul f1, f3, f1
    fmul f0, f3, f0
    frsp f2, f2
    frsp f1, f1
    frsp f0, f0
    stfs f2, 0x10(r1)
    stfs f0, 0x8(r1)
    stfs f1, 0xc(r1)
    lwz r6, 0x0(r31)
    lwz r7, 0x10(r31)
    lwz r8, 0x14(r31)
    bl fn_800E72EC
    cmplwi r3, 0x0
    beq lbl_800E8774
    cmpwi r30, 0x1
    beq lbl_800E875C
    bge lbl_800E8774
    b lbl_800E8774
lbl_800E875C:
    lwz r0, 0x1c(r31)
    stw r0, 0x68(r3)
    lwz r0, 0x20(r31)
    stw r0, 0x6c(r3)
    lwz r0, 0x24(r31)
    stw r0, 0x80(r3)
lbl_800E8774:
    cmpwi r30, 0x1
    beq lbl_800E8794
    bge lbl_800E8798
    cmpwi r30, 0x0
    bge lbl_800E878C
    b lbl_800E8798
lbl_800E878C:
    addi r31, r31, 0x1c
    b lbl_800E8798
lbl_800E8794:
    addi r31, r31, 0x28
lbl_800E8798:
    lwz r0, 0x24(r1)
    mr r3, r31
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800E87B4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r9, r3
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r7
    lwz r3, 0x14(r3)
    lwz r0, 0x0(r7)
    mr r7, r9
    lwz r8, 0x5c(r3)
    mr r3, r4
    mr r4, r5
    mr r5, r6
    add r6, r8, r0
    bl fn_800E7408
    lwz r0, 0x14(r1)
    addi r3, r31, 0x4
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E8808() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r6, 0x2
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r7
    stw r30, 0x8(r1)
    beq lbl_800E88F8
    bge lbl_800E883C
    cmpwi r6, 0x0
    beq lbl_800E884C
    bge lbl_800E8878
    b lbl_800E88F8
lbl_800E883C:
    cmpwi r6, 0x4
    beq lbl_800E88D0
    bge lbl_800E88F8
    b lbl_800E88A4
lbl_800E884C:
    lwz r7, 0x14(r3)
    mr r3, r4
    lwz r0, 0x10(r31)
    mr r4, r5
    lwz r7, 0x5c(r7)
    mr r5, r6
    mr r6, r31
    li r30, 0x5
    add r7, r7, r0
    bl fn_800E7600
    b lbl_800E88F8
lbl_800E8878:
    lwz r7, 0x14(r3)
    mr r3, r4
    lwz r0, 0x14(r31)
    mr r4, r5
    lwz r7, 0x5c(r7)
    mr r5, r6
    mr r6, r31
    li r30, 0x6
    add r7, r7, r0
    bl fn_800E7600
    b lbl_800E88F8
lbl_800E88A4:
    lwz r7, 0x14(r3)
    mr r3, r4
    lwz r0, 0x18(r31)
    mr r4, r5
    lwz r7, 0x5c(r7)
    mr r5, r6
    mr r6, r31
    li r30, 0x7
    add r7, r7, r0
    bl fn_800E7600
    b lbl_800E88F8
lbl_800E88D0:
    lwz r7, 0x14(r3)
    mr r3, r4
    lwz r0, 0x1c(r31)
    mr r4, r5
    lwz r7, 0x5c(r7)
    mr r5, r6
    mr r6, r31
    li r30, 0x8
    add r7, r7, r0
    bl fn_800E7600
lbl_800E88F8:
    slwi r0, r30, 2
    add r31, r31, r0
    mr r3, r31
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E891C() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stfd f31, 0x30(r1)
    psq_st f31, 0x38(r1), 0, 0
    stmw r24, 0x10(r1)
    mr r24, r3
    mr r29, r7
    lwz r3, 0x14(r3)
    mr r26, r4
    mr r27, r5
    lwz r0, 0x0(r7)
    lwz r5, 0x5c(r3)
    mr r28, r6
    mr r3, r26
    mr r4, r27
    add r30, r5, r0
    mr r5, r30
    bl fn_800E7FD4
    mr. r31, r3
    beq lbl_800E8BAC
    lwz r0, 0x34(r30)
    cmplwi r0, 0x0
    beq lbl_800E89A4
    lwz r0, 0x0(r31)
    oris r0, r0, 0x2
    stw r0, 0x0(r31)
    lwz r4, 0x14(r24)
    lwz r3, 0x34(r30)
    lwz r4, 0x5c(r4)
    lwz r0, 0x0(r3)
    add r0, r4, r0
    stw r0, 0x54(r31)
    b lbl_800E89B8
lbl_800E89A4:
    lwz r3, 0x0(r31)
    li r0, 0x0
    rlwinm r3, r3, 0, 15, 13
    stw r3, 0x0(r31)
    stw r0, 0x54(r31)
lbl_800E89B8:
    cmpwi r28, 0x1
    beq lbl_800E8A68
    bge lbl_800E89D0
    cmpwi r28, 0x0
    bge lbl_800E89DC
    b lbl_800E8BAC
lbl_800E89D0:
    cmpwi r28, 0x3
    bge lbl_800E8BAC
    b lbl_800E8B24
lbl_800E89DC:
    lwz r25, 0x14(r31)
    addi r24, r30, 0x38
    lfd f31, lbl_8027A020(r2)
    b lbl_800E8A58
lbl_800E89EC:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 12, 13
    beq lbl_800E8A04
    lwz r0, 0x0(r24)
    stw r0, 0x14(r30)
    b lbl_800E8A38
lbl_800E8A04:
    lwz r3, 0x114(r26)
    mr r4, r27
    lwz r5, 0x0(r24)
    li r6, -0x1
    bl fn_80114B0C
    stw r3, 0x18(r30)
    lwz r0, 0x18(r30)
    cmplwi r0, 0x0
    bne lbl_800E8A38
    lwz r4, 0x0(r24)
    mr r3, r27
    bl fn_80114AE4
    stw r3, 0x18(r30)
lbl_800E8A38:
    lwz r0, 0x4(r24)
    stw r0, 0x10(r30)
    lfs f0, 0x8(r24)
    addi r24, r24, 0xc
    fmul f0, f31, f0
    frsp f0, f0
    stfs f0, 0x1c(r30)
    lwz r25, 0x8(r25)
lbl_800E8A58:
    lwz r30, 0x0(r25)
    cmplwi r30, 0x1
    bne lbl_800E89EC
    b lbl_800E8BAC
lbl_800E8A68:
    lwz r25, 0x14(r31)
    addi r24, r30, 0x38
    lfd f31, lbl_8027A020(r2)
    b lbl_800E8B14
lbl_800E8A78:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 12, 13
    beq lbl_800E8A90
    lwz r0, 0x0(r24)
    stw r0, 0x14(r30)
    b lbl_800E8AC4
lbl_800E8A90:
    lwz r3, 0x114(r26)
    mr r4, r27
    lwz r5, 0x0(r24)
    li r6, -0x1
    bl fn_80114B0C
    stw r3, 0x18(r30)
    lwz r0, 0x18(r30)
    cmplwi r0, 0x0
    bne lbl_800E8AC4
    lwz r4, 0x0(r24)
    mr r3, r27
    bl fn_80114AE4
    stw r3, 0x18(r30)
lbl_800E8AC4:
    lfs f0, 0x4(r24)
    lfs f1, 0x8(r24)
    fmul f0, f31, f0
    lfs f2, 0xc(r24)
    fmul f1, f31, f1
    fmul f2, f31, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x20(r30)
    stfs f1, 0x24(r30)
    stfs f2, 0x28(r30)
    lwz r0, 0x10(r24)
    stw r0, 0x10(r30)
    lfs f0, 0x14(r24)
    addi r24, r24, 0x18
    fmul f0, f31, f0
    frsp f0, f0
    stfs f0, 0x1c(r30)
    lwz r25, 0x8(r25)
lbl_800E8B14:
    lwz r30, 0x0(r25)
    cmplwi r30, 0x1
    bne lbl_800E8A78
    b lbl_800E8BAC
lbl_800E8B24:
    lwz r0, 0x0(r31)
    addi r24, r30, 0x38
    lfd f31, lbl_8027A020(r2)
    oris r0, r0, 0x20
    stw r0, 0x0(r31)
    lwz r25, 0x14(r31)
    b lbl_800E8BA0
lbl_800E8B40:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 12, 13
    beq lbl_800E8B58
    lwz r0, 0x0(r24)
    stw r0, 0x14(r30)
    b lbl_800E8B70
lbl_800E8B58:
    lwz r3, 0x114(r26)
    mr r4, r27
    lwz r5, 0x0(r24)
    li r6, -0x1
    bl fn_80114B0C
    stw r3, 0x18(r30)
lbl_800E8B70:
    lwz r0, 0x4(r24)
    stw r0, 0x10(r30)
    lfs f0, 0x8(r24)
    fmul f0, f31, f0
    frsp f0, f0
    stfs f0, 0x2c(r30)
    lfs f0, 0xc(r24)
    addi r24, r24, 0x10
    fmul f0, f31, f0
    frsp f0, f0
    stfs f0, 0x30(r30)
    lwz r25, 0x8(r25)
lbl_800E8BA0:
    lwz r30, 0x0(r25)
    cmplwi r30, 0x1
    bne lbl_800E8B40
lbl_800E8BAC:
    cmpwi r28, 0x1
    beq lbl_800E8BD8
    bge lbl_800E8BC4
    cmpwi r28, 0x0
    bge lbl_800E8BD0
    b lbl_800E8BE4
lbl_800E8BC4:
    cmpwi r28, 0x3
    bge lbl_800E8BE4
    b lbl_800E8BE0
lbl_800E8BD0:
    addi r29, r29, 0x4
    b lbl_800E8BE4
lbl_800E8BD8:
    addi r29, r29, 0x4
    b lbl_800E8BE4
lbl_800E8BE0:
    addi r29, r29, 0x4
lbl_800E8BE4:
    mr r3, r29
    psq_l f31, 0x38(r1), 0, 0
    lfd f31, 0x30(r1)
    lmw r24, 0x10(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_800E8C04() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    mr r0, r4
    stw r31, 0x1c(r1)
    mr r31, r7
    stw r30, 0x18(r1)
    mr r30, r6
    cmpwi r30, 0x1
    beq lbl_800E8C74
    bge lbl_800E8CCC
    cmpwi r30, 0x0
    bge lbl_800E8C3C
    b lbl_800E8CCC
lbl_800E8C3C:
    lwz r6, 0x14(r3)
    mr r3, r0
    mr r4, r5
    lwz r0, 0x4(r31)
    lwz r5, 0x5c(r6)
    addi r6, r1, 0x8
    lfs f0, lbl_8027A038(r2)
    add r5, r5, r0
    stfs f0, 0x8(r1)
    stfs f0, 0xc(r1)
    stfs f0, 0x10(r1)
    lwz r7, 0x0(r31)
    bl fn_800E81C8
    b lbl_800E8CCC
lbl_800E8C74:
    lfd f3, lbl_8027A020(r2)
    mr r4, r5
    lfs f2, 0xc(r31)
    addi r6, r1, 0x8
    lfs f1, 0x8(r31)
    lfs f0, 0x4(r31)
    fmul f2, f3, f2
    lwz r5, 0x14(r3)
    mr r3, r0
    fmul f1, f3, f1
    lwz r0, 0x10(r31)
    lwz r5, 0x5c(r5)
    fmul f0, f3, f0
    add r5, r5, r0
    frsp f2, f2
    frsp f1, f1
    frsp f0, f0
    stfs f2, 0x10(r1)
    stfs f0, 0x8(r1)
    stfs f1, 0xc(r1)
    lwz r7, 0x0(r31)
    bl fn_800E81C8
lbl_800E8CCC:
    cmpwi r30, 0x1
    beq lbl_800E8CEC
    bge lbl_800E8CF0
    cmpwi r30, 0x0
    bge lbl_800E8CE4
    b lbl_800E8CF0
lbl_800E8CE4:
    addi r31, r31, 0x8
    b lbl_800E8CF0
lbl_800E8CEC:
    addi r31, r31, 0x14
lbl_800E8CF0:
    lwz r0, 0x24(r1)
    mr r3, r31
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void return_0_1() {
    nofralloc
    li r3, 0x0
    blr
}

asm void return_0_2() {
    nofralloc
    li r3, 0x0
    blr
}

asm void return_0_3() {
    nofralloc
    li r3, 0x0
    blr
}

asm void return_0_4() {
    nofralloc
    li r3, 0x0
    blr
}

asm void return_0_5() {
    nofralloc
    li r3, 0x0
    blr
}

asm void return_0_6() {
    nofralloc
    li r3, 0x0
    blr
}

asm void return_0_7() {
    nofralloc
    li r3, 0x0
    blr
}

asm void return_0_8() {
    nofralloc
    li r3, 0x0
    blr
}

asm void return_0_9() {
    nofralloc
    li r3, 0x0
    blr
}

asm void fn_800E8D54() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    lfd f3, lbl_8027A020(r2)
    stw r0, 0x14(r1)
    addi r3, r3, lbl_8022342C@l
    li r6, -0x1
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r5, 0x0(r5)
    stw r5, 0x60(r3)
    lwz r0, 0x10(r31)
    stw r0, 0x64(r3)
    lwz r0, 0x14(r31)
    stw r0, 0x68(r3)
    lfs f0, 0x18(r31)
    stfs f0, 0x460(r3)
    lfs f0, 0x1c(r31)
    stfs f0, 0x464(r3)
    lwz r0, 0x110(r4)
    stw r0, 0x868(r3)
    lfs f2, 0xc(r31)
    lfs f1, 0x8(r31)
    lfs f0, 0x4(r31)
    fmul f2, f3, f2
    fmul f1, f3, f1
    fmul f0, f3, f0
    frsp f2, f2
    frsp f1, f1
    frsp f0, f0
    stfs f2, 0xae8(r3)
    stfs f0, 0xae0(r3)
    stfs f1, 0xae4(r3)
    lwz r3, 0x114(r4)
    mr r4, r0
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    cmplwi r3, 0x0
    addi r4, r4, lbl_8022342C@l
    stw r3, 0x864(r4)
    beq lbl_800E8E08
    li r3, 0x10
    li r4, 0x800
    li r5, 0x1
    bl TskSendMsgTOT
lbl_800E8E08:
    lwz r0, 0x14(r1)
    addi r3, r31, 0x20
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E8E20() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    lfd f3, lbl_8027A020(r2)
    stw r0, 0x14(r1)
    addi r3, r3, lbl_8022342C@l
    li r6, -0x1
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r5, 0x0(r5)
    stw r5, 0x60(r3)
    lwz r0, 0x10(r31)
    stw r0, 0x64(r3)
    lfs f0, 0x14(r31)
    stfs f0, 0x460(r3)
    lwz r0, 0x110(r4)
    stw r0, 0x868(r3)
    lfs f2, 0xc(r31)
    lfs f1, 0x8(r31)
    lfs f0, 0x4(r31)
    fmul f2, f3, f2
    fmul f1, f3, f1
    fmul f0, f3, f0
    frsp f2, f2
    frsp f1, f1
    frsp f0, f0
    stfs f2, 0xae8(r3)
    stfs f0, 0xae0(r3)
    stfs f1, 0xae4(r3)
    lwz r3, 0x114(r4)
    mr r4, r0
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    cmplwi r3, 0x0
    addi r4, r4, lbl_8022342C@l
    stw r3, 0x864(r4)
    beq lbl_800E8EC4
    li r3, 0x10
    li r4, 0x800
    li r5, 0x1
    bl TskSendMsgTOT
lbl_800E8EC4:
    lwz r0, 0x14(r1)
    addi r3, r31, 0x18
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E8EDC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    beq lbl_800E8F10
    lwz r3, 0x110(r4)
    lwz r4, 0x0(r31)
    bl fn_80114AE4
    lis r4, lbl_8022342C@ha
    addi r4, r4, lbl_8022342C@l
    stw r3, 0x864(r4)
lbl_800E8F10:
    lis r3, lbl_8022342C@ha
    lwz r0, 0x0(r31)
    addi r4, r3, lbl_8022342C@l
    stw r0, 0x60(r4)
    lwz r0, 0x864(r4)
    lwz r3, 0x4(r31)
    cmplwi r0, 0x0
    stw r3, 0x64(r4)
    beq lbl_800E8F44
    li r3, 0x10
    li r4, 0x800
    li r5, 0x1
    bl TskSendMsgTOT
lbl_800E8F44:
    lwz r0, 0x14(r1)
    addi r3, r31, 0x8
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E8F5C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    beq lbl_800E8F9C
    lwz r3, 0x114(r4)
    li r6, -0x1
    lwz r4, 0x110(r4)
    lwz r5, 0x0(r31)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    addi r4, r4, lbl_8022342C@l
    stw r3, 0x864(r4)
    b lbl_800E8FB4
lbl_800E8F9C:
    lwz r3, 0x110(r4)
    lwz r4, 0x0(r31)
    bl fn_80114AE4
    lis r4, lbl_8022342C@ha
    addi r4, r4, lbl_8022342C@l
    stw r3, 0x864(r4)
lbl_800E8FB4:
    lis r3, lbl_8022342C@ha
    lwz r0, 0x0(r31)
    addi r4, r3, lbl_8022342C@l
    stw r0, 0x60(r4)
    lwz r0, 0x864(r4)
    lwz r3, 0x4(r31)
    cmplwi r0, 0x0
    stw r3, 0x64(r4)
    lwz r0, 0x8(r31)
    stw r0, 0x68(r4)
    lfs f0, 0xc(r31)
    stfs f0, 0x460(r4)
    lfs f0, 0x10(r31)
    stfs f0, 0x464(r4)
    beq lbl_800E9000
    li r3, 0x10
    li r4, 0x800
    li r5, 0x1
    bl TskSendMsgTOT
lbl_800E9000:
    lwz r0, 0x14(r1)
    addi r3, r31, 0x14
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E9018() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    lfd f3, lbl_8027A020(r2)
    stw r0, 0x14(r1)
    addi r3, r3, lbl_8022342C@l
    li r6, -0x1
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r5, 0x0(r5)
    stw r5, 0x60(r3)
    lwz r0, 0x10(r31)
    stw r0, 0x64(r3)
    lwz r0, 0x110(r4)
    stw r0, 0x868(r3)
    lfs f2, 0xc(r31)
    lfs f1, 0x8(r31)
    lfs f0, 0x4(r31)
    fmul f2, f3, f2
    fmul f1, f3, f1
    fmul f0, f3, f0
    frsp f2, f2
    frsp f1, f1
    frsp f0, f0
    stfs f2, 0xae8(r3)
    stfs f0, 0xae0(r3)
    stfs f1, 0xae4(r3)
    lwz r3, 0x114(r4)
    mr r4, r0
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    cmplwi r3, 0x0
    addi r4, r4, lbl_8022342C@l
    stw r3, 0x864(r4)
    beq lbl_800E90B4
    li r3, 0x10
    li r4, 0x800
    li r5, 0x1
    bl TskSendMsgTOT
lbl_800E90B4:
    lwz r0, 0x14(r1)
    addi r3, r31, 0x14
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E90CC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    lfd f3, lbl_8027A020(r2)
    stw r0, 0x14(r1)
    addi r3, r3, lbl_8022342C@l
    li r6, -0x1
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r5, 0x0(r5)
    stw r5, 0x60(r3)
    lwz r0, 0x110(r4)
    stw r0, 0x868(r3)
    lfs f2, 0xc(r31)
    lfs f1, 0x8(r31)
    lfs f0, 0x4(r31)
    fmul f2, f3, f2
    fmul f1, f3, f1
    fmul f0, f3, f0
    frsp f2, f2
    frsp f1, f1
    frsp f0, f0
    stfs f2, 0xae8(r3)
    stfs f0, 0xae0(r3)
    stfs f1, 0xae4(r3)
    lwz r3, 0x114(r4)
    mr r4, r0
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    cmplwi r3, 0x0
    addi r4, r4, lbl_8022342C@l
    stw r3, 0x864(r4)
    beq lbl_800E9160
    li r3, 0x10
    li r4, 0x800
    li r5, 0x1
    bl TskSendMsgTOT
lbl_800E9160:
    lwz r0, 0x14(r1)
    addi r3, r31, 0x10
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E9178() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    beq lbl_800E91B8
    lwz r3, 0x114(r4)
    li r6, -0x1
    lwz r4, 0x110(r4)
    lwz r5, 0x0(r31)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    addi r4, r4, lbl_8022342C@l
    stw r3, 0x864(r4)
    b lbl_800E91D0
lbl_800E91B8:
    lwz r3, 0x110(r4)
    lwz r4, 0x0(r31)
    bl fn_80114AE4
    lis r4, lbl_8022342C@ha
    addi r4, r4, lbl_8022342C@l
    stw r3, 0x864(r4)
lbl_800E91D0:
    lis r3, lbl_8022342C@ha
    lwz r0, 0x0(r31)
    addi r4, r3, lbl_8022342C@l
    stw r0, 0x60(r4)
    lwz r0, 0x864(r4)
    lwz r3, 0x4(r31)
    cmplwi r0, 0x0
    stw r3, 0x64(r4)
    lfs f0, 0x8(r31)
    stfs f0, 0x460(r4)
    beq lbl_800E920C
    li r3, 0x10
    li r4, 0x800
    li r5, 0x1
    bl TskSendMsgTOT
lbl_800E920C:
    lwz r0, 0x14(r1)
    addi r3, r31, 0xc
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E9224() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    beq lbl_800E9264
    lwz r3, 0x114(r4)
    li r6, -0x1
    lwz r4, 0x110(r4)
    lwz r5, 0x0(r31)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    addi r4, r4, lbl_8022342C@l
    stw r3, 0x864(r4)
    b lbl_800E927C
lbl_800E9264:
    lwz r3, 0x110(r4)
    lwz r4, 0x0(r31)
    bl fn_80114AE4
    lis r4, lbl_8022342C@ha
    addi r4, r4, lbl_8022342C@l
    stw r3, 0x864(r4)
lbl_800E927C:
    lis r3, lbl_8022342C@ha
    lwz r0, 0x0(r31)
    addi r4, r3, lbl_8022342C@l
    stw r0, 0x60(r4)
    lwz r0, 0x864(r4)
    lwz r3, 0x4(r31)
    cmplwi r0, 0x0
    stw r3, 0x64(r4)
    beq lbl_800E92B0
    li r3, 0x10
    li r4, 0x800
    li r5, 0x1
    bl TskSendMsgTOT
lbl_800E92B0:
    lwz r0, 0x14(r1)
    addi r3, r31, 0x8
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E92C8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    addi r3, r3, lbl_8022342C@l
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r5, 0x0(r5)
    stw r5, 0x60(r3)
    beq lbl_800E9314
    lwz r3, 0x114(r4)
    li r6, -0x1
    lwz r4, 0x110(r4)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    addi r4, r4, lbl_8022342C@l
    stw r3, 0x864(r4)
    b lbl_800E932C
lbl_800E9314:
    lwz r3, 0x110(r4)
    mr r4, r5
    bl fn_80114AE4
    lis r4, lbl_8022342C@ha
    addi r4, r4, lbl_8022342C@l
    stw r3, 0x864(r4)
lbl_800E932C:
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x864(r3)
    cmplwi r0, 0x0
    beq lbl_800E9350
    li r3, 0x10
    li r4, 0x800
    li r5, 0x1
    bl TskSendMsgTOT
lbl_800E9350:
    lwz r0, 0x14(r1)
    addi r3, r31, 0x4
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E9368() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x10
    li r4, 0x800
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    li r5, 0x1
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E93A4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_802233A8@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    stw r30, 0x8(r1)
    lwz r6, 0x14(r3)
    addi r3, r4, lbl_802233A8@l
    lwz r0, 0x4(r3)
    lwz r4, 0x5c(r6)
    lwz r3, 0x0(r5)
    rlwinm. r0, r0, 0, 28, 28
    add r30, r4, r3
    bne lbl_800E93E8
    addi r3, r31, 0x10
    b lbl_800E94C4
lbl_800E93E8:
    mr r3, r30
    li r4, 0x0
    bl fn_800710B0
lbl_800E93F4:
    lwz r4, 0x0(r30)
    clrrwi. r0, r4, 24
    beq lbl_800E9420
    rlwinm. r0, r4, 0, 8, 15
    beq lbl_800E9420
    rlwinm. r0, r4, 0, 16, 23
    beq lbl_800E9420
    clrlwi. r0, r4, 24
    beq lbl_800E9420
    addi r30, r30, 0x4
    b lbl_800E93F4
lbl_800E9420:
    lwz r4, 0x4(r30)
    lwz r5, 0x8(r30)
    bl fn_800E5510
    cmplwi r3, 0x0
    beq lbl_800E94C0
    lfs f0, 0x4(r31)
    addi r5, r30, 0x10
    mr r6, r5
    mr r7, r30
    stfs f0, 0x24(r3)
    lfs f0, 0x8(r31)
    stfs f0, 0x28(r3)
    lfs f0, 0xc(r31)
    stfs f0, 0x2c(r3)
    lfs f0, 0xc(r30)
    stfs f0, 0x3c(r3)
    lwz r9, 0x10(r3)
    b lbl_800E94B4
lbl_800E9468:
    lha r0, 0x0(r5)
    sth r0, 0x30(r8)
    lwz r0, 0x20(r3)
    slwi r0, r0, 1
    lhax r0, r5, r0
    addi r5, r5, 0x2
    sth r0, 0x32(r8)
    lwz r0, 0x20(r3)
    slwi r0, r0, 2
    lfsx f0, r6, r0
    addi r6, r6, 0x4
    stfs f0, 0x34(r8)
    lwz r0, 0x20(r3)
    slwi r4, r0, 3
    addi r0, r4, 0x10
    lwzx r0, r7, r0
    addi r7, r7, 0x4
    stw r0, 0x38(r8)
    lwz r9, 0x8(r9)
lbl_800E94B4:
    lwz r8, 0x0(r9)
    cmplwi r8, 0x1
    bne lbl_800E9468
lbl_800E94C0:
    addi r3, r31, 0x10
lbl_800E94C4:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E94DC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x10
    li r4, 0x800
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    li r5, 0x1
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E9518() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r6, 0x0
    stw r0, 0x14(r1)
    bne lbl_800E9540
    lis r6, lbl_8022342C@ha
    li r0, 0x0
    addi r6, r6, lbl_8022342C@l
    stw r0, 0x54(r6)
    b lbl_800E9554
lbl_800E9540:
    lwz r9, 0x14(r6)
    lis r6, lbl_8022342C@ha
    addi r6, r6, lbl_8022342C@l
    addi r0, r9, 0x1
    stw r0, 0x54(r6)
lbl_800E9554:
    lis r6, lbl_80212868@ha
    slwi r0, r5, 2
    addi r5, r6, lbl_80212868@l
    lis r9, lbl_8022342C@ha
    lwzx r12, r5, r0
    addi r6, r9, lbl_8022342C@l
    stw r4, 0x58(r6)
    mr r5, r8
    mr r4, r7
    stw r7, 0x860(r6)
    mtctr r12
    bctrl
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E9594() {
    nofralloc
    stwu r1, -0x120(r1)
    mflr r0
    stw r0, 0x124(r1)
    stw r31, 0x11c(r1)
    mr r31, r4
    stw r30, 0x118(r1)
    mr r30, r5
    stw r29, 0x114(r1)
    mr r29, r3
    stw r28, 0x110(r1)
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0x20
    bgt lbl_800EA514
    lis r3, jumptable_80212C8C@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80212C8C@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x18
    addi r5, r1, 0x14
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r0, r3
    mr r3, r31
    mr r30, r0
    addi r4, r1, 0x10
    mr r5, r30
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r5, 0x14(r1)
    lis r0, 0x4330
    lwz r4, 0x10(r1)
    mr r30, r3
    lwz r5, 0x0(r5)
    li r6, 0x0
    lwz r3, 0x0(r4)
    subi r5, r5, 0x1
    lwz r4, 0x18(r1)
    xoris r7, r5, 0x8000
    stw r0, 0xd0(r1)
    xoris r5, r3, 0x8000
    lwz r4, 0x0(r4)
    stw r7, 0xd4(r1)
    li r3, 0x0
    lfd f3, lbl_8027A058(r2)
    slwi r4, r4, 2
    lfd f0, 0xd0(r1)
    add r4, r29, r4
    stw r5, 0xdc(r1)
    fsubs f2, f0, f3
    lwz r5, 0x34(r4)
    stw r0, 0xd8(r1)
    lwz r4, 0x0(r5)
    lfd f0, 0xd8(r1)
    ori r4, r4, 0x1
    lfd f1, lbl_8027A060(r2)
    fsubs f0, f0, f3
    stw r4, 0x0(r5)
    fdivs f2, f2, f0
    b lbl_800E97B0
lbl_800E968C:
    slwi r4, r5, 2
    addi r7, r3, 0xb0
    addi r4, r4, 0x34
    lwzx r4, r29, r4
    lwz r5, 0x8(r4)
    lwz r4, 0x4(r4)
    lwz r8, 0x3c(r5)
    lwz r5, 0x3c(r4)
    lwzx r4, r8, r7
    lwzx r5, r5, r7
    b lbl_800E97A0
lbl_800E96B8:
    lwz r8, 0x8(r4)
    lwz r7, 0x8(r5)
    lwz r8, 0xc(r8)
    stw r0, 0xd8(r1)
    lbz r8, 0x4(r8)
    lwz r7, 0xc(r7)
    stw r8, 0xdc(r1)
    lfd f0, 0xd8(r1)
    stw r0, 0xe0(r1)
    fsubs f0, f0, f1
    stw r0, 0xf0(r1)
    fmuls f0, f2, f0
    stw r0, 0x100(r1)
    fctiwz f0, f0
    stfd f0, 0xd0(r1)
    lwz r8, 0xd4(r1)
    stb r8, 0x4(r7)
    lwz r8, 0x8(r4)
    lwz r7, 0x8(r5)
    lwz r8, 0xc(r8)
    lwz r7, 0xc(r7)
    lbz r8, 0x5(r8)
    stw r8, 0xe4(r1)
    lfd f0, 0xe0(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0xe8(r1)
    lwz r8, 0xec(r1)
    stb r8, 0x5(r7)
    lwz r8, 0x8(r4)
    lwz r7, 0x8(r5)
    lwz r8, 0xc(r8)
    lwz r7, 0xc(r7)
    lbz r8, 0x6(r8)
    stw r8, 0xf4(r1)
    lfd f0, 0xf0(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0xf8(r1)
    lwz r8, 0xfc(r1)
    stb r8, 0x6(r7)
    lwz r8, 0x8(r4)
    lwz r7, 0x8(r5)
    lwz r8, 0xc(r8)
    lwz r7, 0xc(r7)
    lbz r8, 0x7(r8)
    stw r8, 0x104(r1)
    lfd f0, 0x100(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x108(r1)
    lwz r8, 0x10c(r1)
    stb r8, 0x7(r7)
    lwz r4, 0x4(r4)
    lwz r5, 0x4(r5)
lbl_800E97A0:
    cmplwi r4, 0x0
    bne lbl_800E96B8
    addi r3, r3, 0xb4
    addi r6, r6, 0x1
lbl_800E97B0:
    lwz r4, 0x18(r1)
    lwz r5, 0x0(r4)
    slwi r4, r5, 2
    addi r4, r4, 0x34
    lwzx r4, r29, r4
    lwz r4, 0x8(r4)
    lwz r4, 0x38(r4)
    cmpw r6, r4
    blt lbl_800E968C
    b lbl_800EA514
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x18
    addi r5, r1, 0x14
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x10
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r5, 0x14(r1)
    lis r7, 0x4330
    lwz r4, 0x10(r1)
    mr r30, r3
    lwz r5, 0x0(r5)
    lwz r0, 0x0(r4)
    li r4, 0x0
    subi r3, r5, 0x1
    stw r7, 0x108(r1)
    xoris r3, r3, 0x8000
    xoris r6, r0, 0x8000
    stw r3, 0x10c(r1)
    li r3, 0x0
    lwz r5, 0x18(r1)
    lfd f2, lbl_8027A058(r2)
    lfd f0, 0x108(r1)
    stw r6, 0x104(r1)
    fsubs f1, f0, f2
    lwz r0, 0x0(r5)
    stw r7, 0x100(r1)
    slwi r0, r0, 2
    lfd f0, 0x100(r1)
    add r5, r29, r0
    lwz r5, 0x34(r5)
    fsubs f0, f0, f2
    lwz r0, 0x0(r5)
    fdivs f1, f1, f0
    ori r0, r0, 0x1
    stw r0, 0x0(r5)
    b lbl_800E98D4
lbl_800E9874:
    slwi r5, r6, 2
    addi r0, r3, 0xb0
    addi r5, r5, 0x34
    lwzx r5, r29, r5
    lwz r6, 0x8(r5)
    lwz r5, 0x4(r5)
    lwz r6, 0x3c(r6)
    lwz r5, 0x3c(r5)
    lwzx r7, r6, r0
    lwzx r8, r5, r0
    b lbl_800E98C4
lbl_800E98A0:
    lwz r6, 0x8(r7)
    lwz r5, 0x8(r8)
    lwz r6, 0xc(r6)
    lwz r5, 0xc(r5)
    lfs f0, 0xc(r6)
    fmuls f0, f1, f0
    stfs f0, 0xc(r5)
    lwz r7, 0x4(r7)
    lwz r8, 0x4(r8)
lbl_800E98C4:
    cmplwi r7, 0x0
    bne lbl_800E98A0
    addi r3, r3, 0xb4
    addi r4, r4, 0x1
lbl_800E98D4:
    lwz r5, 0x18(r1)
    lwz r6, 0x0(r5)
    slwi r5, r6, 2
    addi r0, r5, 0x34
    lwzx r5, r29, r0
    lwz r5, 0x8(r5)
    lwz r0, 0x38(r5)
    cmpw r4, r0
    blt lbl_800E9874
    b lbl_800EA514
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x18
    addi r5, r1, 0x14
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x10
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0xc
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x14(r1)
    mr r30, r3
    lwz r5, 0x10(r1)
    lwz r6, 0x0(r4)
    lwz r4, 0xc(r1)
    lwz r3, 0x114(r6)
    lwz r5, 0x0(r5)
    lwz r0, 0x0(r3)
    lwz r4, 0x0(r4)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_800E9970
    lwz r3, 0x1b0(r6)
    slwi r0, r5, 4
    add r0, r3, r0
    neg r0, r0
    b lbl_800E997C
lbl_800E9970:
    lwz r3, 0x1b0(r6)
    slwi r0, r5, 4
    subf r0, r3, r0
lbl_800E997C:
    slwi r4, r4, 4
    lis r3, 0x4330
    subi r4, r4, 0x4000
    xoris r0, r0, 0x8000
    xoris r4, r4, 0x8000
    lfs f0, lbl_8027A044(r2)
    stw r4, 0x10c(r1)
    lfd f3, lbl_8027A058(r2)
    stw r3, 0x108(r1)
    lfs f4, lbl_8027A040(r2)
    lfd f1, 0x108(r1)
    stw r0, 0x104(r1)
    fsubs f1, f1, f3
    lwz r4, 0x18(r1)
    stw r3, 0x100(r1)
    fmuls f2, f4, f1
    lfd f1, 0x100(r1)
    stfs f0, 0xcc(r1)
    fsubs f1, f1, f3
    stfs f2, 0x0(r4)
    fmuls f1, f4, f1
    stfs f2, 0xc4(r1)
    stfs f1, 0x4(r4)
    stfs f1, 0xc8(r1)
    stfs f0, 0x8(r4)
    b lbl_800EA514
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x18
    addi r5, r1, 0x14
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x10
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0xc
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x10(r1)
    mr r30, r3
    lwz r5, 0xc(r1)
    lfs f1, lbl_8027A048(r2)
    lfs f0, 0x0(r4)
    lwz r3, 0x14(r1)
    fmuls f0, f1, f0
    lfs f5, 0x8(r5)
    lfs f9, 0x0(r3)
    lfs f1, 0x4(r3)
    fctiwz f0, f0
    lfs f6, 0x4(r5)
    lfs f7, 0x0(r5)
    lfs f8, 0x8(r3)
    fadds f2, f1, f6
    stfd f0, 0x108(r1)
    lwz r5, lbl_8027703C(r13)
    lwz r3, 0x10c(r1)
    stfs f1, 0xbc(r1)
    addi r0, r3, 0x2
    lwz r3, 0x18(r1)
    srawi r4, r0, 2
    stfs f9, 0xb8(r1)
    rlwinm r0, r4, 2, 16, 29
    lfsx f0, r5, r0
    addi r0, r4, 0x1000
    rlwinm r0, r0, 2, 16, 29
    stfs f8, 0xc0(r1)
    fmuls f3, f5, f0
    lfsx f4, r5, r0
    fneg f1, f0
    stfs f7, 0xac(r1)
    fmuls f0, f5, f4
    fmadds f3, f7, f4, f3
    stfs f6, 0xb0(r1)
    fmadds f0, f7, f1, f0
    fadds f1, f9, f3
    stfs f5, 0xb4(r1)
    fadds f0, f8, f0
    stfs f2, 0xbc(r1)
    stfs f1, 0x0(r3)
    stfs f2, 0x4(r3)
    stfs f1, 0xb8(r1)
    stfs f0, 0xc0(r1)
    stfs f0, 0x8(r3)
    b lbl_800EA514
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x18
    addi r5, r1, 0x14
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x10
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0xc
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x8
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x14(r1)
    mr r30, r3
    lwz r7, 0xc(r1)
    li r6, -0x1
    lwz r31, 0x0(r4)
    lwz r4, 0x8(r1)
    lwz r5, 0x10(r1)
    lwz r3, 0x114(r31)
    lwz r28, 0x0(r4)
    lwz r29, 0x0(r7)
    lwz r4, 0x3c(r3)
    lwz r5, 0x0(r5)
    bl fn_80114B0C
    lfs f2, 0xc(r3)
    mr r5, r29
    lfs f1, 0x1c(r3)
    li r6, -0x1
    lfs f0, 0x2c(r3)
    lwz r3, 0x114(r31)
    stfs f2, 0x94(r1)
    lwz r4, 0x3c(r3)
    stfs f1, 0x98(r1)
    stfs f0, 0x9c(r1)
    bl fn_80114B0C
    lfs f5, 0xc(r3)
    lfs f4, 0x1c(r3)
    lfs f3, 0x2c(r3)
    lfs f2, 0x94(r1)
    lfs f1, 0x98(r1)
    lfs f0, 0x9c(r1)
    fsubs f2, f2, f5
    fsubs f1, f1, f4
    stfs f5, 0x88(r1)
    fsubs f0, f0, f3
    stfs f2, 0xa0(r1)
    stfs f1, 0xa4(r1)
    stfs f0, 0xa8(r1)
    lwz r3, 0x114(r31)
    stfs f4, 0x8c(r1)
    lwz r0, 0x0(r3)
    stfs f3, 0x90(r1)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_800E9BD4
    addi r3, r1, 0xa0
    bl fn_80042254
    neg r0, r3
    subf r0, r28, r0
    b lbl_800E9BE0
lbl_800E9BD4:
    addi r3, r1, 0xa0
    bl fn_80042254
    subf r0, r3, r28
lbl_800E9BE0:
    xoris r3, r0, 0x8000
    lis r0, 0x4330
    stw r3, 0x10c(r1)
    lfd f1, lbl_8027A058(r2)
    stw r0, 0x108(r1)
    lfs f2, lbl_8027A040(r2)
    lfd f0, 0x108(r1)
    lwz r3, 0x18(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    stfs f0, 0x0(r3)
    b lbl_800EA514
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x18
    addi r5, r1, 0x14
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x10
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0xc
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x8
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x14(r1)
    mr r30, r3
    lwz r7, 0xc(r1)
    li r6, -0x1
    lwz r28, 0x0(r4)
    lwz r4, 0x8(r1)
    lwz r5, 0x10(r1)
    lwz r3, 0x114(r28)
    lwz r31, 0x0(r4)
    lwz r29, 0x0(r7)
    lwz r4, 0x3c(r3)
    lwz r5, 0x0(r5)
    bl fn_80114B0C
    lfs f2, 0xc(r3)
    mr r5, r29
    lfs f1, 0x1c(r3)
    li r6, -0x1
    lfs f0, 0x2c(r3)
    lwz r3, 0x114(r28)
    stfs f2, 0x70(r1)
    lwz r4, 0x3c(r3)
    stfs f1, 0x74(r1)
    stfs f0, 0x78(r1)
    bl fn_80114B0C
    lfs f5, 0xc(r3)
    lfs f4, 0x1c(r3)
    lfs f3, 0x2c(r3)
    addi r3, r1, 0x7c
    lfs f2, 0x70(r1)
    lfs f1, 0x74(r1)
    lfs f0, 0x78(r1)
    fsubs f2, f2, f5
    fsubs f1, f1, f4
    stfs f5, 0x64(r1)
    fsubs f0, f0, f3
    stfs f4, 0x68(r1)
    stfs f3, 0x6c(r1)
    stfs f2, 0x7c(r1)
    stfs f1, 0x80(r1)
    stfs f0, 0x84(r1)
    bl fn_800421C4
    add r3, r3, r31
    lis r0, 0x4330
    subi r3, r3, 0x4000
    stw r0, 0x108(r1)
    xoris r0, r3, 0x8000
    lfd f2, lbl_8027A058(r2)
    stw r0, 0x10c(r1)
    lfs f0, lbl_8027A040(r2)
    lfd f1, 0x108(r1)
    lwz r3, 0x18(r1)
    fsubs f1, f1, f2
    fmuls f0, f0, f1
    stfs f0, 0x0(r3)
    b lbl_800EA514
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x18
    addi r5, r1, 0x14
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x14(r1)
    mr r30, r3
    lwz r5, 0x18(r1)
    lwz r0, 0x0(r4)
    lwz r4, 0x0(r5)
    lwz r5, lbl_80277830(r13)
    clrlwi r6, r0, 16
    b lbl_800E9D7C
lbl_800E9D64:
    lhz r3, 0x1c(r5)
    lhz r0, 0x1c(r4)
    cmplw r3, r0
    bne lbl_800E9D78
    sth r6, 0x14(r5)
lbl_800E9D78:
    lwz r5, 0x0(r5)
lbl_800E9D7C:
    cmplwi r5, 0x0
    bne lbl_800E9D64
    b lbl_800EA514
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x18
    addi r5, r1, 0x14
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x14(r1)
    mr r30, r3
    lfs f0, lbl_8027A04C(r2)
    lfs f5, 0x0(r4)
    lfs f4, 0x4(r4)
    fmuls f2, f0, f5
    lfs f3, 0x8(r4)
    lwz r3, 0x18(r1)
    fmuls f1, f0, f4
    stfs f5, 0x58(r1)
    fmuls f0, f0, f3
    stfs f2, 0x0(r3)
    stfs f4, 0x5c(r1)
    stfs f3, 0x60(r1)
    stfs f1, 0x4(r3)
    stfs f2, 0x58(r1)
    stfs f1, 0x5c(r1)
    stfs f0, 0x60(r1)
    stfs f0, 0x8(r3)
    b lbl_800EA514
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x18
    addi r5, r1, 0x14
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x14(r1)
    mr r30, r3
    lfs f1, lbl_8027A04C(r2)
    lfs f0, 0x0(r4)
    lwz r3, 0x18(r1)
    fmuls f0, f1, f0
    stfs f0, 0x0(r3)
    b lbl_800EA514
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x18
    addi r5, r1, 0x14
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x14(r1)
    lis r0, 0x4330
    stw r0, 0x108(r1)
    mr r30, r3
    lwz r0, 0x0(r4)
    lfd f1, lbl_8027A058(r2)
    xoris r0, r0, 0x8000
    lfs f2, lbl_8027A050(r2)
    stw r0, 0x10c(r1)
    lwz r3, 0x18(r1)
    lfd f0, 0x108(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    stfs f0, 0x0(r3)
    b lbl_800EA514
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x18
    addi r5, r1, 0x14
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x10
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0xc
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r5, 0x14(r1)
    mr r30, r3
    lwz r4, 0x10(r1)
    lfs f2, lbl_8027A048(r2)
    lfs f1, 0x0(r5)
    lfs f0, 0x0(r4)
    fmuls f1, f2, f1
    lwz r3, 0xc(r1)
    fmuls f0, f2, f0
    lwz r7, lbl_8027703C(r13)
    lfs f4, 0x0(r3)
    fctiwz f1, f1
    fctiwz f0, f0
    lwz r6, 0x18(r1)
    stfd f1, 0x108(r1)
    stfd f0, 0x100(r1)
    lwz r4, 0x10c(r1)
    lwz r3, 0x104(r1)
    addi r0, r4, 0x2
    srawi r5, r0, 2
    addi r0, r3, 0x2
    srawi r4, r0, 2
    addi r0, r5, 0x1000
    rlwinm r5, r5, 2, 16, 29
    addi r3, r4, 0x1000
    lfsx f2, r7, r5
    rlwinm r3, r3, 2, 16, 29
    rlwinm r4, r4, 2, 16, 29
    lfsx f1, r7, r3
    rlwinm r0, r0, 2, 16, 29
    lfsx f0, r7, r0
    fmuls f2, f4, f2
    lfsx f3, r7, r4
    fneg f1, f1
    fmuls f0, f4, f0
    fmuls f2, f2, f3
    fmuls f1, f4, f1
    fmuls f0, f0, f3
    stfs f2, 0x0(r6)
    stfs f1, 0x4(r6)
    stfs f2, 0x4c(r1)
    stfs f1, 0x50(r1)
    stfs f0, 0x54(r1)
    stfs f0, 0x8(r6)
    b lbl_800EA514
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x18
    addi r5, r1, 0x14
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x10
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0xc
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x14(r1)
    mr r30, r3
    lwz r5, 0x10(r1)
    lwz r3, 0x0(r4)
    lwz r6, 0xc(r1)
    lwz r4, 0x3c(r3)
    lwz r5, 0x0(r5)
    lwz r6, 0x0(r6)
    bl fn_80114B0C
    lwz r4, 0x18(r1)
    stw r3, 0x0(r4)
    b lbl_800EA514
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x18
    addi r5, r1, 0x14
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x14(r1)
    mr r30, r3
    lwz r5, 0x18(r1)
    lwz r3, 0x0(r4)
    lfs f0, 0x0(r3)
    stfs f0, 0x0(r5)
    lfs f0, 0x4(r3)
    stfs f0, 0x4(r5)
    lfs f0, 0x8(r3)
    stfs f0, 0x8(r5)
    b lbl_800EA514
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x18
    addi r5, r1, 0x14
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r5, 0x14(r1)
    mr r30, r3
    lwz r4, 0x18(r1)
    lwz r3, 0x0(r5)
    lwz r0, 0x0(r3)
    stw r0, 0x0(r4)
    b lbl_800EA514
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x18
    addi r5, r1, 0x14
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x10
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0xc
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x8
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x10(r1)
    mr r30, r3
    lwz r5, 0x14(r1)
    lwz r6, 0x0(r4)
    lwz r4, 0x8(r1)
    lwz r3, 0x114(r6)
    lfs f5, 0x0(r5)
    lwz r0, 0x0(r3)
    lfs f4, 0x4(r5)
    lfs f3, 0x8(r5)
    rlwinm. r0, r0, 0, 29, 29
    lwz r3, 0xc(r1)
    lfs f2, 0x0(r4)
    lfs f1, 0x4(r4)
    lfs f0, 0x8(r4)
    stfs f5, 0x40(r1)
    lwz r3, 0x0(r3)
    stfs f4, 0x44(r1)
    stfs f3, 0x48(r1)
    stfs f2, 0x34(r1)
    stfs f1, 0x38(r1)
    stfs f0, 0x3c(r1)
    beq lbl_800EA0DC
    lwz r0, 0x1b0(r6)
    add r0, r0, r3
    neg r3, r0
    b lbl_800EA0E4
lbl_800EA0DC:
    lwz r0, 0x1b0(r6)
    subf r3, r0, r3
lbl_800EA0E4:
    addi r0, r3, 0x2
    lwz r4, lbl_8027703C(r13)
    srawi r3, r0, 2
    lfs f2, 0x3c(r1)
    rlwinm r0, r3, 2, 16, 29
    lfs f7, 0x34(r1)
    lfsx f0, r4, r0
    addi r0, r3, 0x1000
    rlwinm r0, r0, 2, 16, 29
    lfs f6, 0x40(r1)
    fmuls f4, f2, f0
    lfsx f5, r4, r0
    fneg f1, f0
    lfs f3, 0x44(r1)
    fmuls f0, f2, f5
    lfs f2, 0x38(r1)
    fmadds f4, f7, f5, f4
    lwz r3, 0x18(r1)
    fadds f3, f3, f2
    lfs f2, 0x48(r1)
    fmadds f0, f7, f1, f0
    fadds f1, f6, f4
    stfs f3, 0x44(r1)
    fadds f0, f2, f0
    stfs f1, 0x0(r3)
    stfs f3, 0x4(r3)
    stfs f1, 0x40(r1)
    stfs f0, 0x48(r1)
    stfs f0, 0x8(r3)
    b lbl_800EA514
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x18
    addi r5, r1, 0x14
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x10
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0xc
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x8
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x10(r1)
    mr r30, r3
    lwz r5, 0x8(r1)
    lfs f0, 0x0(r4)
    lfs f2, lbl_8027A048(r2)
    lwz r3, 0xc(r1)
    fmuls f1, f2, f0
    lwz r4, 0x14(r1)
    lfs f0, 0x0(r3)
    lfs f5, 0x8(r5)
    fctiwz f1, f1
    lfs f7, 0x0(r5)
    fmuls f0, f2, f0
    lfs f6, 0x4(r5)
    lfs f10, 0x0(r4)
    stfd f1, 0x108(r1)
    fctiwz f0, f0
    lfs f9, 0x4(r4)
    lwz r3, 0x10c(r1)
    lfs f8, 0x8(r4)
    stfd f0, 0x100(r1)
    addi r0, r3, 0x2
    srawi r3, r0, 2
    lwz r5, lbl_8027703C(r13)
    rlwinm r0, r3, 2, 16, 29
    lwz r4, 0x104(r1)
    lfsx f1, r5, r0
    addi r3, r3, 0x1000
    addi r0, r4, 0x2
    lwz r4, 0x18(r1)
    rlwinm r3, r3, 2, 16, 29
    fmuls f0, f5, f1
    lfsx f4, r5, r3
    srawi r3, r0, 2
    addi r0, r3, 0x1000
    fneg f1, f1
    fmadds f3, f7, f4, f0
    rlwinm r0, r0, 2, 16, 29
    fmuls f0, f5, f4
    lfsx f2, r5, r0
    fadds f3, f10, f3
    stfs f10, 0x28(r1)
    fmadds f0, f7, f1, f0
    fneg f2, f2
    stfs f9, 0x2c(r1)
    stfs f3, 0x0(r4)
    fadds f0, f8, f0
    fmadds f1, f6, f2, f9
    stfs f8, 0x30(r1)
    stfs f1, 0x4(r4)
    stfs f7, 0x1c(r1)
    stfs f6, 0x20(r1)
    stfs f5, 0x24(r1)
    stfs f3, 0x28(r1)
    stfs f1, 0x2c(r1)
    stfs f0, 0x30(r1)
    stfs f0, 0x8(r4)
    b lbl_800EA514
    lwz r4, 0x4(r30)
    li r3, 0x300
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    addi r30, r30, 0x8
    b lbl_800EA514
    addi r30, r30, 0x4
    bl get_disable_water
    stw r3, 0x6c(r31)
    stw r3, 0x68(r31)
    b lbl_800EA514
    lwz r3, lbl_802773E8(r13)
    lwz r0, 0x4(r30)
    or r3, r3, r0
    stw r3, lbl_802773E8(r13)
    lwz r0, 0x8(r30)
    addi r30, r30, 0xc
    andc r0, r3, r0
    stw r0, lbl_802773E8(r13)
    b lbl_800EA514
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x18
    addi r5, r1, 0x14
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x10
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0xc
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r6, 0x18(r1)
    lis r5, lbl_80203460@ha
    addi r5, r5, lbl_80203460@l
    mr r30, r3
    lwz r0, 0x0(r6)
    lwz r4, 0x14(r1)
    slwi r31, r0, 4
    lfsx f1, r5, r31
    add r3, r5, r31
    lfs f0, 0x4(r3)
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x108(r1)
    stfd f0, 0x100(r1)
    lwz r0, 0x10c(r1)
    lwz r29, 0x104(r1)
    stw r0, 0x0(r4)
    bl HSD_Rand
    lis r4, lbl_80203460@ha
    clrlwi r5, r3, 16
    addi r0, r4, lbl_80203460@l
    lwz r3, 0x10(r1)
    add r4, r0, r31
    lfs f0, 0x8(r4)
    fctiwz f0, f0
    stfd f0, 0xf8(r1)
    lwz r0, 0xfc(r1)
    subf r0, r29, r0
    mullw r0, r0, r5
    srawi r0, r0, 16
    addze r0, r0
    add r0, r29, r0
    stw r0, 0x0(r3)
    bl HSD_Rand
    rlwinm r0, r3, 1, 15, 30
    srawi r0, r0, 16
    addze. r0, r0
    bne lbl_800EA3BC
    lwz r3, 0x10(r1)
    lwz r0, 0x0(r3)
    neg r5, r0
    b lbl_800EA3C4
lbl_800EA3BC:
    lwz r3, 0x10(r1)
    lwz r5, 0x0(r3)
lbl_800EA3C4:
    lwz r4, 0x10(r1)
    lis r3, lbl_80203460@ha
    addi r0, r3, lbl_80203460@l
    stw r5, 0x0(r4)
    add r3, r0, r31
    lfs f0, 0xc(r3)
    lwz r3, 0xc(r1)
    stfs f0, 0x0(r3)
    b lbl_800EA514
    mr r3, r31
    mr r6, r30
    addi r4, r1, 0x18
    addi r5, r1, 0x14
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x10
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0xc
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r6, 0x18(r1)
    lis r5, lbl_802034E0@ha
    addi r5, r5, lbl_802034E0@l
    mr r30, r3
    lwz r0, 0x0(r6)
    lwz r4, 0x14(r1)
    slwi r31, r0, 4
    lfsx f1, r5, r31
    add r3, r5, r31
    lfs f0, 0x4(r3)
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x108(r1)
    stfd f0, 0x100(r1)
    lwz r0, 0x10c(r1)
    lwz r29, 0x104(r1)
    stw r0, 0x0(r4)
    bl HSD_Rand
    lis r4, lbl_802034E0@ha
    clrlwi r5, r3, 16
    addi r0, r4, lbl_802034E0@l
    lwz r3, 0x10(r1)
    add r4, r0, r31
    lfs f0, 0x8(r4)
    fctiwz f0, f0
    stfd f0, 0xf8(r1)
    lwz r0, 0xfc(r1)
    subf r0, r29, r0
    mullw r0, r0, r5
    srawi r0, r0, 16
    addze r0, r0
    add r0, r29, r0
    stw r0, 0x0(r3)
    bl HSD_Rand
    rlwinm r0, r3, 1, 15, 30
    srawi r0, r0, 16
    addze. r0, r0
    bne lbl_800EA4C4
    lwz r3, 0x10(r1)
    lwz r0, 0x0(r3)
    neg r5, r0
    b lbl_800EA4CC
lbl_800EA4C4:
    lwz r3, 0x10(r1)
    lwz r5, 0x0(r3)
lbl_800EA4CC:
    lwz r4, 0x10(r1)
    lis r3, lbl_802034E0@ha
    addi r0, r3, lbl_802034E0@l
    stw r5, 0x0(r4)
    add r3, r0, r31
    lfs f0, 0xc(r3)
    lwz r3, 0xc(r1)
    stfs f0, 0x0(r3)
    b lbl_800EA514
    mr r3, r31
    addi r4, r1, 0x18
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x18(r1)
    mr r30, r3
    lwz r3, 0x0(r4)
    bl fn_800E42F0
    stw r3, 0x6c(r31)
    stw r3, 0x68(r31)
lbl_800EA514:
    lwz r0, 0x124(r1)
    mr r3, r30
    lwz r31, 0x11c(r1)
    lwz r30, 0x118(r1)
    lwz r29, 0x114(r1)
    lwz r28, 0x110(r1)
    mtlr r0
    addi r1, r1, 0x120
    blr
}

asm void fn_800EA538() {
    nofralloc
    stwu r1, -0x190(r1)
    mflr r0
    stw r0, 0x194(r1)
    stfd f31, 0x180(r1)
    psq_st f31, 0x188(r1), 0, 0
    stfd f30, 0x170(r1)
    psq_st f30, 0x178(r1), 0, 0
    stfd f29, 0x160(r1)
    psq_st f29, 0x168(r1), 0, 0
    stmw r25, 0x144(r1)
    lwz r27, 0x0(r5)
    mr r26, r5
    mr r25, r3
    mr r31, r4
    extrwi r0, r27, 8, 8
    cmplwi r0, 0x2d
    bgt lbl_800EC604
    lis r3, jumptable_80212D88@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80212D88@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    mr r3, r31
    mr r6, r26
    addi r4, r1, 0x50
    addi r5, r1, 0x4c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r0, r3
    li r3, 0x0
    mr r26, r0
    bl fn_8001D71C
    lwz r4, 0x4c(r1)
    lwz r0, 0x0(r4)
    cmpwi r0, 0x1
    beq lbl_800EA5F8
    bge lbl_800EA5D8
    cmpwi r0, 0x0
    bge lbl_800EA5E4
    b lbl_800EC604
lbl_800EA5D8:
    cmpwi r0, 0x3
    bge lbl_800EC604
    b lbl_800EA60C
lbl_800EA5E4:
    lwz r4, 0x50(r1)
    addi r3, r3, 0x54
    lwz r4, 0x0(r4)
    bl PSMTXCopy
    b lbl_800EC604
lbl_800EA5F8:
    lwz r4, 0x50(r1)
    addi r3, r3, 0x54
    lwz r4, 0x0(r4)
    bl PSMTXTranspose
    b lbl_800EC604
lbl_800EA60C:
    lwz r4, 0x50(r1)
    addi r0, r3, 0x54
    stw r0, 0x0(r4)
    b lbl_800EC604
    mr r3, r31
    mr r6, r26
    addi r4, r1, 0x50
    addi r5, r1, 0x4c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r0, r3
    li r3, 0x0
    mr r26, r0
    bl fn_8001D71C
    lwz r4, 0x4c(r1)
    lwz r0, 0x0(r4)
    cmpwi r0, 0x1
    beq lbl_800EA690
    bge lbl_800EA660
    cmpwi r0, 0x0
    bge lbl_800EA66C
    b lbl_800EC604
lbl_800EA660:
    cmpwi r0, 0x3
    bge lbl_800EC604
    b lbl_800EA6B4
lbl_800EA66C:
    lwz r3, 0x24(r3)
    lwz r4, 0x50(r1)
    lfs f0, 0xc(r3)
    stfs f0, 0x0(r4)
    lfs f0, 0x10(r3)
    stfs f0, 0x4(r4)
    lfs f0, 0x14(r3)
    stfs f0, 0x8(r4)
    b lbl_800EC604
lbl_800EA690:
    lwz r3, 0x28(r3)
    lwz r4, 0x50(r1)
    lfs f0, 0xc(r3)
    stfs f0, 0x0(r4)
    lfs f0, 0x10(r3)
    stfs f0, 0x4(r4)
    lfs f0, 0x14(r3)
    stfs f0, 0x8(r4)
    b lbl_800EC604
lbl_800EA6B4:
    lwz r5, 0x28(r3)
    lwz r4, 0x24(r3)
    addi r3, r1, 0xb4
    lfs f0, 0xc(r5)
    lfs f1, 0xc(r4)
    lwz r25, 0x50(r1)
    fsubs f0, f1, f0
    stfs f0, 0xb4(r1)
    lfs f1, 0x10(r4)
    lfs f0, 0x10(r5)
    fsubs f0, f1, f0
    stfs f0, 0xb8(r1)
    lfs f1, 0x14(r4)
    lfs f0, 0x14(r5)
    fsubs f0, f1, f0
    stfs f0, 0xbc(r1)
    bl PSVECMag
    lfs f0, lbl_8027A044(r2)
    fcmpu cr0, f0, f1
    beq lbl_800EA734
    lfs f2, lbl_8027A068(r2)
    lfs f0, 0xb4(r1)
    fdivs f1, f2, f1
    fmuls f0, f0, f1
    stfs f0, 0x0(r25)
    lfs f0, 0xb8(r1)
    fmuls f0, f0, f1
    stfs f0, 0x4(r25)
    lfs f0, 0xbc(r1)
    fmuls f0, f0, f1
    stfs f0, 0x8(r25)
    b lbl_800EC604
lbl_800EA734:
    lfs f1, 0xb4(r1)
    addi r3, r1, 0xb4
    lfs f0, lbl_8027A06C(r2)
    fadds f0, f1, f0
    stfs f0, 0xb4(r1)
    bl PSVECMag
    lfs f2, lbl_8027A068(r2)
    lfs f0, 0xb4(r1)
    fdivs f1, f2, f1
    fmuls f0, f0, f1
    stfs f0, 0x0(r25)
    lfs f0, 0xb8(r1)
    fmuls f0, f0, f1
    stfs f0, 0x4(r25)
    lfs f0, 0xbc(r1)
    fmuls f0, f0, f1
    stfs f0, 0x8(r25)
    b lbl_800EC604
    mr r3, r31
    mr r6, r26
    addi r4, r1, 0x50
    addi r5, r1, 0x4c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r0, 0x0(r3)
    addi r26, r3, 0x4
    cmplwi r0, 0xd
    bgt lbl_800EC604
    lis r3, jumptable_80212D50@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80212D50@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r0, 0x0(r26)
    lwz r3, 0x50(r1)
    lwz r4, 0x4c(r1)
    add r5, r26, r0
    lwz r3, 0x0(r3)
    addi r6, r5, 0x28
    lwz r4, 0x0(r4)
    bl fn_800E7170
    stw r3, 0x6c(r31)
    addi r26, r26, 0x4
    b lbl_800EC604
    mr r3, r31
    mr r5, r26
    addi r4, r1, 0x48
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r25, r3
    lwz r3, 0x50(r1)
    lwz r4, 0x4c(r1)
    lwz r5, 0x48(r1)
    lwz r0, 0x0(r25)
    lwz r3, 0x0(r3)
    lwz r4, 0x0(r4)
    add r6, r25, r0
    lwz r5, 0x0(r5)
    bl fn_80156BFC
    stw r3, 0x6c(r31)
    addi r26, r25, 0x4
    b lbl_800EC604
    mr r3, r31
    mr r5, r26
    addi r4, r1, 0x44
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r25, r3
    lwz r4, 0x50(r1)
    lwz r0, 0x0(r3)
    addi r3, r1, 0xc0
    lwz r26, 0x0(r4)
    li r5, 0x5c
    add r4, r25, r0
    bl memcpy
    lwz r0, 0xc0(r1)
    mr r3, r26
    addi r6, r1, 0xc0
    li r4, 0x0
    oris r0, r0, 0x40
    li r5, 0x0
    stw r0, 0xc0(r1)
    bl fn_80156BFC
    cmplwi r3, 0x0
    beq lbl_800EA898
    lwz r4, 0x4c(r1)
    lwz r0, 0x0(r4)
    stw r0, 0x1c(r3)
    lwz r4, 0x44(r1)
    lwz r0, 0x0(r4)
    stw r0, 0x20(r3)
lbl_800EA898:
    stw r3, 0x6c(r31)
    addi r26, r25, 0x4
    b lbl_800EC604
    mr r3, r31
    mr r5, r26
    addi r4, r1, 0x40
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x50(r1)
    mr r26, r3
    lwz r4, 0x0(r4)
    cmplwi r4, 0x0
    beq lbl_800EC604
    lwz r3, 0x4c(r1)
    lfd f1, lbl_8027A070(r2)
    lfs f0, 0x0(r3)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x34c(r4)
    lwz r3, 0x40(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x350(r4)
    b lbl_800EC604
    lwz r0, 0x4(r26)
    lwz r4, 0x50(r1)
    add r3, r26, r0
    lwz r5, 0x4c(r1)
    lwz r6, 0x0(r26)
    addi r3, r3, 0x4
    bl fn_800E806C
    addi r26, r26, 0x8
    b lbl_800EC604
    mr r3, r31
    mr r5, r26
    addi r4, r1, 0x3c
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lfs f0, lbl_8027A044(r2)
    mr r26, r3
    lwz r0, 0x4(r3)
    addi r4, r1, 0xa8
    lwz r6, 0x3c(r1)
    addi r5, r1, 0x9c
    stfs f0, 0xa8(r1)
    add r3, r26, r0
    addi r3, r3, 0x4
    stfs f0, 0xac(r1)
    stfs f0, 0xb0(r1)
    lfs f0, 0x0(r6)
    stfs f0, 0x9c(r1)
    lfs f0, 0x4(r6)
    stfs f0, 0xa0(r1)
    lfs f0, 0x8(r6)
    stfs f0, 0xa4(r1)
    lwz r6, 0x0(r26)
    bl fn_800E806C
    mr. r25, r3
    beq lbl_800EA9C8
    lwz r3, 0x50(r1)
    addi r4, r25, 0x84
    addi r5, r1, 0xa8
    lwz r0, 0x0(r3)
    stw r0, 0x80(r25)
    lwz r3, 0x4c(r1)
    lfs f0, 0x0(r3)
    stfs f0, 0x84(r25)
    lfs f0, 0x4(r3)
    stfs f0, 0x88(r25)
    lfs f0, 0x8(r3)
    stfs f0, 0x8c(r25)
    lwz r3, 0x80(r25)
    bl PSMTXMultVec
    lfs f0, 0xa8(r1)
    stfs f0, 0x5c(r25)
    lfs f0, 0xac(r1)
    stfs f0, 0x6c(r25)
    lfs f0, 0xb0(r1)
    stfs f0, 0x7c(r25)
lbl_800EA9C8:
    addi r26, r26, 0x8
    b lbl_800EC604
    lwz r3, 0x50(r1)
    li r5, 0x0
    lwz r4, 0x4c(r1)
    li r7, 0x0
    lwz r0, 0x0(r26)
    lwz r3, 0x0(r3)
    lwz r4, 0x0(r4)
    add r6, r26, r0
    bl fn_800E7408
    stw r3, 0x6c(r31)
    addi r26, r26, 0x4
    stw r3, 0x68(r31)
    b lbl_800EC604
    lfd f3, lbl_8027A070(r2)
    addi r9, r1, 0x90
    lfs f2, 0xc(r26)
    lfs f1, 0x8(r26)
    lfs f0, 0x4(r26)
    fmul f2, f3, f2
    lwz r3, 0x50(r1)
    fmul f1, f3, f1
    lwz r4, 0x4c(r1)
    lwz r0, 0x18(r26)
    fmul f0, f3, f0
    lwz r3, 0x0(r3)
    add r5, r26, r0
    frsp f2, f2
    lwz r4, 0x0(r4)
    frsp f1, f1
    frsp f0, f0
    addi r5, r5, 0x18
    stfs f2, 0x98(r1)
    stfs f0, 0x90(r1)
    stfs f1, 0x94(r1)
    lwz r6, 0x0(r26)
    lwz r7, 0x10(r26)
    lwz r8, 0x14(r26)
    bl fn_800E72EC
    stw r3, 0x6c(r31)
    addi r26, r26, 0x1c
    stw r3, 0x68(r31)
    b lbl_800EC604
    lwz r3, 0x50(r1)
    addi r6, r26, 0x4
    lwz r4, 0x4c(r1)
    lwz r0, 0x10(r26)
    lwz r3, 0x0(r3)
    add r7, r26, r0
    lwz r4, 0x0(r4)
    lwz r5, 0x0(r26)
    addi r7, r7, 0x10
    bl fn_800E6B08
    stw r3, 0x6c(r31)
    addi r26, r26, 0x14
    stw r3, 0x68(r31)
    b lbl_800EC604
    lfs f0, lbl_8027A044(r2)
    li r4, 0x0
    lwz r3, 0x50(r1)
    li r5, 0x0
    lwz r0, 0x0(r26)
    li r6, 0x0
    lwz r3, 0x0(r3)
    stfs f0, 0x84(r1)
    add r7, r26, r0
    stfs f0, 0x88(r1)
    stfs f0, 0x8c(r1)
    bl fn_800E6B08
    cmplwi r3, 0x0
    beq lbl_800EAB04
    lwz r4, 0x4c(r1)
    lfs f0, 0x0(r4)
    stfs f0, 0x2c(r3)
    lfs f0, 0x4(r4)
    stfs f0, 0x30(r3)
    lfs f0, 0x8(r4)
    stfs f0, 0x34(r3)
lbl_800EAB04:
    stw r3, 0x6c(r31)
    addi r26, r26, 0x4
    stw r3, 0x68(r31)
    b lbl_800EC604
    lfd f3, lbl_8027A070(r2)
    addi r6, r1, 0x78
    lfs f2, 0xc(r26)
    lfs f1, 0x8(r26)
    lfs f0, 0x4(r26)
    fmul f2, f3, f2
    lwz r3, 0x50(r1)
    fmul f1, f3, f1
    lwz r4, 0x4c(r1)
    lwz r3, 0x0(r3)
    fmul f0, f3, f0
    lwz r4, 0x0(r4)
    frsp f2, f2
    frsp f1, f1
    frsp f0, f0
    stfs f2, 0x80(r1)
    stfs f0, 0x78(r1)
    stfs f1, 0x7c(r1)
    lwz r0, 0x14(r26)
    lwz r5, 0x0(r26)
    add r7, r26, r0
    addi r7, r7, 0x14
    bl fn_800E6CC8
    cmplwi r3, 0x0
    beq lbl_800EABB0
    lfs f1, lbl_8027A048(r2)
    lis r0, 0x4330
    lfs f0, 0x10(r26)
    stw r0, 0x128(r1)
    fmuls f0, f1, f0
    lfd f1, lbl_8027A058(r2)
    fctiwz f0, f0
    stfd f0, 0x120(r1)
    lwz r0, 0x124(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x12c(r1)
    lfd f0, 0x128(r1)
    fsubs f0, f0, f1
    stfs f0, 0x1280(r3)
lbl_800EABB0:
    stw r3, 0x6c(r31)
    addi r26, r26, 0x18
    stw r3, 0x68(r31)
    b lbl_800EC604
    lwz r6, 0x50(r1)
    mr r3, r31
    mr r5, r26
    addi r4, r1, 0x38
    lwz r27, 0x0(r6)
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r0, r3
    mr r3, r31
    mr r26, r0
    addi r4, r1, 0x34
    mr r5, r26
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x30
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lfs f0, lbl_8027A044(r2)
    mr r25, r3
    mr r3, r27
    addi r6, r1, 0x6c
    stfs f0, 0x6c(r1)
    li r4, 0x0
    li r5, 0x0
    stfs f0, 0x70(r1)
    stfs f0, 0x74(r1)
    lwz r0, 0x0(r25)
    add r7, r25, r0
    bl fn_800E6CC8
    cmplwi r3, 0x0
    beq lbl_800EACFC
    lwz r4, 0x30(r1)
    lis r0, 0x4330
    lfs f1, lbl_8027A048(r2)
    lfs f0, 0x0(r4)
    stw r0, 0x120(r1)
    fmuls f0, f1, f0
    lfd f1, lbl_8027A058(r2)
    fctiwz f0, f0
    stfd f0, 0x128(r1)
    lwz r0, 0x12c(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x124(r1)
    lfd f0, 0x120(r1)
    fsubs f0, f0, f1
    stfs f0, 0x1280(r3)
    lwz r0, 0x4(r3)
    oris r0, r0, 0x20
    stw r0, 0x4(r3)
    lwz r4, 0x4c(r1)
    lfs f0, 0x0(r4)
    stfs f0, 0x48(r3)
    lfs f0, 0x4(r4)
    stfs f0, 0x4c(r3)
    lfs f0, 0x8(r4)
    stfs f0, 0x50(r3)
    lfs f0, 0x48(r3)
    stfs f0, 0xc48(r3)
    lfs f0, 0x4c(r3)
    stfs f0, 0xc4c(r3)
    lfs f0, 0x50(r3)
    stfs f0, 0xc50(r3)
    lfs f0, 0x48(r3)
    stfs f0, 0x30(r3)
    lfs f0, 0x4c(r3)
    stfs f0, 0x34(r3)
    lfs f0, 0x50(r3)
    stfs f0, 0x38(r3)
    lwz r4, 0x34(r1)
    lwz r5, 0x38(r1)
    lfs f1, 0x0(r4)
    lfs f0, 0x0(r5)
    fmuls f0, f0, f1
    stfs f0, 0x3c(r3)
    lfs f0, 0x4(r5)
    fmuls f0, f0, f1
    stfs f0, 0x40(r3)
    lfs f0, 0x8(r5)
    fmuls f0, f0, f1
    stfs f0, 0x44(r3)
lbl_800EACFC:
    stw r3, 0x6c(r31)
    addi r26, r25, 0x4
    stw r3, 0x68(r31)
    b lbl_800EC604
    mr r3, r31
    mr r6, r26
    addi r4, r1, 0x50
    addi r5, r1, 0x4c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r25, r3
    lwz r3, 0x50(r1)
    lwz r4, 0x4c(r1)
    lwz r0, 0x0(r25)
    lwz r3, 0x0(r3)
    lwz r4, 0x0(r4)
    add r5, r25, r0
    bl fn_800E6EAC
    stw r3, 0x6c(r31)
    addi r26, r25, 0x4
    stw r3, 0x68(r31)
    b lbl_800EC604
    lwz r3, 0x50(r1)
    lwz r0, 0x0(r26)
    lwz r3, 0x0(r3)
    add r4, r26, r0
    bl fn_80164BB4
    stw r3, 0x6c(r31)
    addi r26, r26, 0x4
    b lbl_800EC604
    mr r3, r31
    mr r6, r26
    addi r4, r1, 0x50
    addi r5, r1, 0x4c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x50(r1)
    lwz r5, 0x0(r4)
    cmplwi r5, 0x0
    beq lbl_800EAF20
    lwz r0, 0x0(r3)
    cmpwi r0, 0x6
    beq lbl_800EAE88
    bge lbl_800EADD0
    cmpwi r0, 0x2
    beq lbl_800EAE28
    bge lbl_800EADC0
    cmpwi r0, 0x0
    beq lbl_800EADF8
    bge lbl_800EAE10
    b lbl_800EAF20
lbl_800EADC0:
    cmpwi r0, 0x4
    beq lbl_800EAE58
    bge lbl_800EAE70
    b lbl_800EAE40
lbl_800EADD0:
    cmpwi r0, 0xa
    beq lbl_800EAEE8
    bge lbl_800EADEC
    cmpwi r0, 0x8
    beq lbl_800EAEB8
    bge lbl_800EAED0
    b lbl_800EAEA0
lbl_800EADEC:
    cmpwi r0, 0x32
    beq lbl_800EAF00
    b lbl_800EAF20
lbl_800EADF8:
    cmplwi r5, 0x0
    beq lbl_800EAF20
    lwz r0, 0x0(r5)
    ori r0, r0, 0x2000
    stw r0, 0x0(r5)
    b lbl_800EAF20
lbl_800EAE10:
    cmplwi r5, 0x0
    beq lbl_800EAF20
    lwz r0, 0x0(r5)
    ori r0, r0, 0x2000
    stw r0, 0x0(r5)
    b lbl_800EAF20
lbl_800EAE28:
    cmplwi r5, 0x0
    beq lbl_800EAF20
    lwz r0, 0x0(r5)
    ori r0, r0, 0x2000
    stw r0, 0x0(r5)
    b lbl_800EAF20
lbl_800EAE40:
    cmplwi r5, 0x0
    beq lbl_800EAF20
    lwz r0, 0x10(r5)
    ori r0, r0, 0x2000
    stw r0, 0x10(r5)
    b lbl_800EAF20
lbl_800EAE58:
    cmplwi r5, 0x0
    beq lbl_800EAF20
    lwz r0, 0x4(r5)
    ori r0, r0, 0x2000
    stw r0, 0x4(r5)
    b lbl_800EAF20
lbl_800EAE70:
    cmplwi r5, 0x0
    beq lbl_800EAF20
    lwz r0, 0x4(r5)
    ori r0, r0, 0x2000
    stw r0, 0x4(r5)
    b lbl_800EAF20
lbl_800EAE88:
    cmplwi r5, 0x0
    beq lbl_800EAF20
    lwz r0, 0x4(r5)
    ori r0, r0, 0x2000
    stw r0, 0x4(r5)
    b lbl_800EAF20
lbl_800EAEA0:
    cmplwi r5, 0x0
    beq lbl_800EAF20
    lwz r0, 0x0(r5)
    ori r0, r0, 0x2000
    stw r0, 0x0(r5)
    b lbl_800EAF20
lbl_800EAEB8:
    cmplwi r5, 0x0
    beq lbl_800EAF20
    lwz r0, 0x0(r5)
    ori r0, r0, 0x4000
    stw r0, 0x0(r5)
    b lbl_800EAF20
lbl_800EAED0:
    cmplwi r5, 0x0
    beq lbl_800EAF20
    lwz r0, 0x4(r5)
    ori r0, r0, 0x4000
    stw r0, 0x4(r5)
    b lbl_800EAF20
lbl_800EAEE8:
    cmplwi r5, 0x0
    beq lbl_800EAF20
    lwz r0, 0x4(r5)
    ori r0, r0, 0x4000
    stw r0, 0x4(r5)
    b lbl_800EAF20
lbl_800EAF00:
    cmplwi r5, 0x0
    beq lbl_800EAF20
    li r0, 0x1
    li r4, 0xf
    stw r0, 0x8(r5)
    li r0, 0x0
    stw r4, 0x6c(r5)
    stw r0, 0x80(r5)
lbl_800EAF20:
    addi r26, r3, 0x4
    b lbl_800EC604
    mr r3, r31
    mr r6, r26
    addi r4, r1, 0x50
    addi r5, r1, 0x4c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r26, r3
    lwz r4, 0x4c(r1)
    lwz r0, 0x4(r26)
    lwz r3, 0x50(r1)
    lwz r28, 0x0(r4)
    add r27, r26, r0
    addi r27, r27, 0x4
    lwz r3, 0x0(r3)
    mr r4, r28
    mr r5, r27
    bl fn_800E7FD4
    lwz r0, 0x34(r27)
    mr r30, r3
    cmplwi r0, 0x0
    beq lbl_800EAF94
    lwz r0, 0x0(r30)
    oris r0, r0, 0x2
    stw r0, 0x0(r30)
    lwz r0, 0x34(r27)
    add r0, r26, r0
    stw r0, 0x54(r30)
    b lbl_800EAFA8
lbl_800EAF94:
    lwz r3, 0x0(r30)
    li r0, 0x0
    rlwinm r3, r3, 0, 15, 13
    stw r3, 0x0(r30)
    stw r0, 0x54(r30)
lbl_800EAFA8:
    lwz r0, 0x0(r26)
    cmpwi r0, 0x2
    beq lbl_800EB0D8
    bge lbl_800EAFC8
    cmpwi r0, 0x0
    beq lbl_800EAFD8
    bge lbl_800EB040
    b lbl_800EB2C4
lbl_800EAFC8:
    cmpwi r0, 0x4
    beq lbl_800EB1E4
    bge lbl_800EB2C4
    b lbl_800EB15C
lbl_800EAFD8:
    lwz r6, 0x14(r30)
    addi r7, r27, 0x38
    lfd f1, lbl_8027A070(r2)
    b lbl_800EB02C
lbl_800EAFE8:
    lwz r0, 0x0(r7)
    stw r0, 0x14(r5)
    lwz r0, 0x14(r5)
    lwz r4, 0x3c(r28)
    mulli r3, r0, 0xb4
    addi r0, r3, 0xa8
    lwzx r3, r4, r0
    addi r0, r3, 0x44
    stw r0, 0x18(r5)
    lwz r0, 0x4(r7)
    stw r0, 0x10(r5)
    lfs f0, 0x8(r7)
    addi r7, r7, 0xc
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x1c(r5)
    lwz r6, 0x8(r6)
lbl_800EB02C:
    lwz r5, 0x0(r6)
    cmplwi r5, 0x1
    bne lbl_800EAFE8
    li r29, 0x2
    b lbl_800EB2C4
lbl_800EB040:
    lwz r6, 0x14(r30)
    addi r7, r27, 0x38
    lfd f1, lbl_8027A070(r2)
    b lbl_800EB0C4
lbl_800EB050:
    lwz r0, 0x0(r7)
    stw r0, 0x14(r5)
    lwz r0, 0x14(r5)
    lwz r4, 0x3c(r28)
    mulli r3, r0, 0xb4
    addi r0, r3, 0xa8
    lwzx r3, r4, r0
    addi r0, r3, 0x44
    stw r0, 0x18(r5)
    lfs f0, 0x4(r7)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x20(r5)
    lfs f0, 0x8(r7)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x24(r5)
    lfs f0, 0xc(r7)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x28(r5)
    lwz r0, 0x10(r7)
    stw r0, 0x10(r5)
    lfs f0, 0x14(r7)
    addi r7, r7, 0x18
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x1c(r5)
    lwz r6, 0x8(r6)
lbl_800EB0C4:
    lwz r5, 0x0(r6)
    cmplwi r5, 0x1
    bne lbl_800EB050
    li r29, 0x2
    b lbl_800EB2C4
lbl_800EB0D8:
    lwz r0, 0x0(r30)
    addi r7, r27, 0x38
    lfd f1, lbl_8027A070(r2)
    oris r0, r0, 0x20
    stw r0, 0x0(r30)
    lwz r6, 0x14(r30)
    b lbl_800EB148
lbl_800EB0F4:
    lwz r0, 0x0(r7)
    stw r0, 0x14(r5)
    lwz r0, 0x14(r5)
    lwz r4, 0x3c(r28)
    mulli r3, r0, 0xb4
    addi r0, r3, 0xa8
    lwzx r3, r4, r0
    addi r0, r3, 0x44
    stw r0, 0x18(r5)
    lwz r0, 0x4(r7)
    stw r0, 0x10(r5)
    lfs f0, 0x8(r7)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x2c(r5)
    lfs f0, 0xc(r7)
    addi r7, r7, 0x10
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x30(r5)
    lwz r6, 0x8(r6)
lbl_800EB148:
    lwz r5, 0x0(r6)
    cmplwi r5, 0x1
    bne lbl_800EB0F4
    li r29, 0x2
    b lbl_800EB2C4
lbl_800EB15C:
    mr r3, r31
    addi r25, r27, 0x38
    addi r4, r1, 0x2c
    addi r5, r26, 0x8
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lis r4, lbl_8022342C@ha
    lwz r7, 0x14(r30)
    mr r26, r3
    lfd f1, lbl_8027A070(r2)
    addi r3, r4, lbl_8022342C@l
    li r4, 0x0
    b lbl_800EB1D0
lbl_800EB18C:
    stw r4, 0x14(r5)
    stw r3, 0x18(r5)
    lwz r0, 0x4(r25)
    stw r0, 0x10(r5)
    lfs f0, 0x8(r25)
    addi r25, r25, 0xc
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x1c(r5)
    lwz r6, 0x2c(r1)
    lfs f0, 0x0(r6)
    stfs f0, 0x20(r5)
    lfs f0, 0x4(r6)
    stfs f0, 0x24(r5)
    lfs f0, 0x8(r6)
    stfs f0, 0x28(r5)
    lwz r7, 0x8(r7)
lbl_800EB1D0:
    lwz r5, 0x0(r7)
    cmplwi r5, 0x1
    bne lbl_800EB18C
    li r29, 0x0
    b lbl_800EB2C4
lbl_800EB1E4:
    mr r3, r31
    addi r25, r27, 0x38
    addi r4, r1, 0x2c
    addi r5, r26, 0x8
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r6, 0x14(r30)
    mr r26, r3
    lfd f1, lbl_8027A070(r2)
    b lbl_800EB24C
lbl_800EB208:
    lwz r0, 0x0(r25)
    stw r0, 0x14(r5)
    lwz r0, 0x14(r5)
    lwz r4, 0x3c(r28)
    mulli r3, r0, 0xb4
    addi r0, r3, 0xa8
    lwzx r3, r4, r0
    addi r0, r3, 0x44
    stw r0, 0x18(r5)
    lwz r0, 0x4(r25)
    stw r0, 0x10(r5)
    lfs f0, 0x8(r25)
    addi r25, r25, 0xc
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x1c(r5)
    lwz r6, 0x8(r6)
lbl_800EB24C:
    lwz r5, 0x0(r6)
    cmplwi r5, 0x1
    bne lbl_800EB208
    lbz r4, 0x33(r30)
    lis r0, 0x4330
    lwz r3, 0x2c(r1)
    li r29, 0x0
    stw r4, 0x12c(r1)
    lfd f2, lbl_8027A060(r2)
    stw r0, 0x128(r1)
    lfs f0, 0x0(r3)
    lfd f1, 0x128(r1)
    stw r0, 0x130(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x120(r1)
    lwz r0, 0x124(r1)
    stb r0, 0x33(r30)
    lbz r0, 0x37(r30)
    lwz r3, 0x2c(r1)
    stw r0, 0x134(r1)
    lfs f0, 0x0(r3)
    lfd f1, 0x130(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x138(r1)
    lwz r0, 0x13c(r1)
    stb r0, 0x37(r30)
lbl_800EB2C4:
    stw r30, 0x6c(r31)
    slwi r0, r29, 2
    add r26, r26, r0
    stw r30, 0x68(r31)
    b lbl_800EC604
    mr r3, r31
    addi r4, r1, 0x50
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x50(r1)
    mr r26, r3
    lwz r3, 0x0(r4)
    bl fn_801D7E68
    b lbl_800EC604
    mr r3, r31
    mr r6, r26
    addi r4, r1, 0x50
    addi r5, r1, 0x4c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x28
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r25, r3
    lis r6, 0x4330
    lwz r4, 0x0(r3)
    lwz r3, 0x4(r3)
    lwz r0, 0x8(r25)
    xoris r5, r4, 0x8000
    xoris r4, r3, 0x8000
    stw r5, 0x13c(r1)
    xoris r3, r0, 0x8000
    lwz r5, 0x4c(r1)
    stw r6, 0x138(r1)
    lfd f2, lbl_8027A058(r2)
    lfd f0, 0x138(r1)
    stw r4, 0x134(r1)
    fsubs f1, f0, f2
    lfd f3, lbl_8027A070(r2)
    stw r6, 0x130(r1)
    lwz r4, 0x0(r5)
    lfd f0, 0x130(r1)
    fmul f31, f3, f1
    lwz r5, 0x28(r1)
    fsubs f0, f0, f2
    lwz r0, 0x1b0(r4)
    stw r3, 0x12c(r1)
    frsp f31, f31
    stw r6, 0x128(r1)
    fmul f30, f3, f0
    lwz r3, 0x114(r4)
    neg r26, r0
    lfd f0, 0x128(r1)
    lwz r4, 0x110(r4)
    fsubs f0, f0, f2
    frsp f30, f30
    lwz r5, 0x0(r5)
    fmul f29, f3, f0
    frsp f29, f29
    bl fn_8010F870
    addi r0, r26, 0x2
    lfs f6, 0xc(r3)
    srawi r4, r0, 2
    lwz r5, lbl_8027703C(r13)
    rlwinm r0, r4, 2, 16, 29
    lfs f5, 0x1c(r3)
    lfsx f0, r5, r0
    addi r0, r4, 0x1000
    lfs f4, 0x2c(r3)
    rlwinm r0, r0, 2, 16, 29
    fmuls f2, f29, f0
    lfsx f3, r5, r0
    fneg f1, f0
    lwz r3, 0x50(r1)
    fmuls f0, f29, f3
    stfs f6, 0x60(r1)
    fmadds f2, f31, f3, f2
    stfs f5, 0x64(r1)
    fmadds f0, f31, f1, f0
    addi r26, r25, 0xc
    fadds f1, f5, f30
    stfs f4, 0x68(r1)
    fadds f2, f6, f2
    fadds f0, f4, f0
    stfs f1, 0x64(r1)
    stfs f2, 0x0(r3)
    stfs f1, 0x4(r3)
    stfs f2, 0x60(r1)
    stfs f0, 0x68(r1)
    stfs f0, 0x8(r3)
    b lbl_800EC604
    mr r3, r31
    mr r6, r26
    addi r4, r1, 0x50
    addi r5, r1, 0x4c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x24
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r0, 0x0(r3)
    lwz r4, 0x4c(r1)
    cmplwi r0, 0x7
    lwz r5, 0x0(r4)
    bgt lbl_800EB6D8
    lis r4, jumptable_80212D30@ha
    slwi r0, r0, 2
    addi r4, r4, jumptable_80212D30@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    lwz r4, 0x24(r1)
    lis r0, 0x4330
    lwz r5, 0x1b0(r5)
    lwz r4, 0x0(r4)
    stw r0, 0x138(r1)
    subf r0, r5, r4
    lfd f1, lbl_8027A058(r2)
    xoris r0, r0, 0x8000
    lfs f2, lbl_8027A050(r2)
    stw r0, 0x13c(r1)
    lwz r4, 0x50(r1)
    lfd f0, 0x138(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    stfs f0, 0x0(r4)
    b lbl_800EB6D8
    lwz r4, 0x114(r5)
    lfs f2, lbl_8027A050(r2)
    lwz r0, 0x0(r4)
    lwz r5, 0x1b0(r5)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_800EB4E4
    lwz r4, 0x24(r1)
    lwz r0, 0x0(r4)
    neg r0, r0
    b lbl_800EB4EC
lbl_800EB4E4:
    lwz r4, 0x24(r1)
    lwz r0, 0x0(r4)
lbl_800EB4EC:
    subf r4, r5, r0
    lis r0, 0x4330
    xoris r4, r4, 0x8000
    stw r0, 0x138(r1)
    lfd f1, lbl_8027A058(r2)
    stw r4, 0x13c(r1)
    lwz r4, 0x50(r1)
    lfd f0, 0x138(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    stfs f0, 0x0(r4)
    b lbl_800EB6D8
    lwz r4, 0x24(r1)
    lis r0, 0x4330
    lwz r5, 0x1b0(r5)
    lwz r4, 0x0(r4)
    stw r0, 0x138(r1)
    subf r0, r5, r4
    lfd f1, lbl_8027A058(r2)
    xoris r0, r0, 0x8000
    lfs f2, lbl_8027A040(r2)
    stw r0, 0x13c(r1)
    lwz r4, 0x50(r1)
    lfd f0, 0x138(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    stfs f0, 0x0(r4)
    b lbl_800EB6D8
    lwz r4, 0x114(r5)
    lfs f2, lbl_8027A040(r2)
    lwz r0, 0x0(r4)
    lwz r5, 0x1b0(r5)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_800EB584
    lwz r4, 0x24(r1)
    lwz r0, 0x0(r4)
    neg r0, r0
    b lbl_800EB58C
lbl_800EB584:
    lwz r4, 0x24(r1)
    lwz r0, 0x0(r4)
lbl_800EB58C:
    subf r4, r5, r0
    lis r0, 0x4330
    xoris r4, r4, 0x8000
    stw r0, 0x138(r1)
    lfd f1, lbl_8027A058(r2)
    stw r4, 0x13c(r1)
    lwz r4, 0x50(r1)
    lfd f0, 0x138(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    stfs f0, 0x0(r4)
    b lbl_800EB6D8
    lwz r4, 0x24(r1)
    lis r0, 0x4330
    stw r0, 0x138(r1)
    lwz r0, 0x0(r4)
    lfd f1, lbl_8027A058(r2)
    xoris r0, r0, 0x8000
    lfs f2, lbl_8027A050(r2)
    stw r0, 0x13c(r1)
    lwz r4, 0x50(r1)
    lfd f0, 0x138(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    stfs f0, 0x0(r4)
    b lbl_800EB6D8
    lwz r4, 0x114(r5)
    lfs f2, lbl_8027A050(r2)
    lwz r0, 0x0(r4)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_800EB618
    lwz r4, 0x24(r1)
    lwz r0, 0x0(r4)
    neg r0, r0
    b lbl_800EB620
lbl_800EB618:
    lwz r4, 0x24(r1)
    lwz r0, 0x0(r4)
lbl_800EB620:
    xoris r4, r0, 0x8000
    lis r0, 0x4330
    stw r4, 0x13c(r1)
    lfd f1, lbl_8027A058(r2)
    stw r0, 0x138(r1)
    lwz r4, 0x50(r1)
    lfd f0, 0x138(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    stfs f0, 0x0(r4)
    b lbl_800EB6D8
    lwz r4, 0x24(r1)
    lis r0, 0x4330
    stw r0, 0x138(r1)
    lwz r0, 0x0(r4)
    lfd f1, lbl_8027A058(r2)
    xoris r0, r0, 0x8000
    lfs f2, lbl_8027A040(r2)
    stw r0, 0x13c(r1)
    lwz r4, 0x50(r1)
    lfd f0, 0x138(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    stfs f0, 0x0(r4)
    b lbl_800EB6D8
    lwz r4, 0x114(r5)
    lfs f2, lbl_8027A040(r2)
    lwz r0, 0x0(r4)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_800EB6A8
    lwz r4, 0x24(r1)
    lwz r0, 0x0(r4)
    neg r0, r0
    b lbl_800EB6B0
lbl_800EB6A8:
    lwz r4, 0x24(r1)
    lwz r0, 0x0(r4)
lbl_800EB6B0:
    xoris r4, r0, 0x8000
    lis r0, 0x4330
    stw r4, 0x13c(r1)
    lfd f1, lbl_8027A058(r2)
    stw r0, 0x138(r1)
    lwz r4, 0x50(r1)
    lfd f0, 0x138(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    stfs f0, 0x0(r4)
lbl_800EB6D8:
    addi r26, r3, 0x4
    b lbl_800EC604
    mr r3, r31
    mr r6, r26
    addi r4, r1, 0x50
    addi r5, r1, 0x4c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x20
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r5, 0x4c(r1)
    lwz r4, 0x20(r1)
    lwz r0, 0x0(r3)
    lwz r5, 0x0(r5)
    lwz r4, 0x0(r4)
    cmpwi r0, 0x1
    add r4, r5, r4
    beq lbl_800EB764
    bge lbl_800EB790
    cmpwi r0, 0x0
    bge lbl_800EB734
    b lbl_800EB790
lbl_800EB734:
    xoris r4, r4, 0x8000
    lis r0, 0x4330
    stw r4, 0x13c(r1)
    lfd f1, lbl_8027A058(r2)
    stw r0, 0x138(r1)
    lfs f2, lbl_8027A040(r2)
    lfd f0, 0x138(r1)
    lwz r4, 0x50(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    stfs f0, 0x0(r4)
    b lbl_800EB790
lbl_800EB764:
    xoris r4, r4, 0x8000
    lis r0, 0x4330
    stw r4, 0x13c(r1)
    lfd f1, lbl_8027A058(r2)
    stw r0, 0x138(r1)
    lfs f2, lbl_8027A050(r2)
    lfd f0, 0x138(r1)
    lwz r4, 0x50(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    stfs f0, 0x0(r4)
lbl_800EB790:
    addi r26, r3, 0x4
    b lbl_800EC604
    mr r3, r31
    mr r6, r26
    addi r4, r1, 0x50
    addi r5, r1, 0x4c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r5, 0x50(r1)
    mr r26, r3
    lwz r4, 0x4c(r1)
    lwz r5, 0x0(r5)
    lwz r3, 0x0(r4)
    lwz r0, 0x0(r5)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_800EB7D4
    lwz r4, 0x28(r5)
    b lbl_800EB7D8
lbl_800EB7D4:
    lwz r4, 0x24(r5)
lbl_800EB7D8:
    lha r0, 0x0(r4)
    cmpw r3, r0
    bge lbl_800EB7F4
    slwi r0, r3, 1
    add r3, r4, r0
    lha r4, 0x2(r3)
    b lbl_800EB7F8
lbl_800EB7F4:
    mr r4, r3
lbl_800EB7F8:
    lwz r3, 0x3c(r5)
    lwz r3, 0x28(r3)
    cmplwi r3, 0x0
    bne lbl_800EB810
    li r0, -0x1
    b lbl_800EB838
lbl_800EB810:
    lha r3, 0x0(r3)
    extsh. r0, r3
    bgt lbl_800EB824
    li r0, -0x1
    b lbl_800EB838
lbl_800EB824:
    cmpw r4, r3
    blt lbl_800EB834
    li r0, -0x1
    b lbl_800EB838
lbl_800EB834:
    mr r0, r4
lbl_800EB838:
    cmpwi r0, 0x0
    blt lbl_800EB858
    mulli r0, r0, 0xb4
    lwz r3, 0x8(r5)
    add r0, r3, r0
    stw r0, 0x6c(r31)
    stw r0, 0x68(r31)
    b lbl_800EC604
lbl_800EB858:
    li r0, 0x0
    stw r0, 0x6c(r31)
    stw r0, 0x68(r31)
    b lbl_800EC604
    mr r3, r31
    mr r6, r26
    addi r4, r1, 0x50
    addi r5, r1, 0x4c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x1c
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x4c(r1)
    mr r26, r3
    lwz r5, 0x1c(r1)
    lwz r3, 0x0(r4)
    lwz r5, 0x0(r5)
    lwz r3, 0x114(r3)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_800EB8B8
    lwz r4, 0x28(r3)
    b lbl_800EB8BC
lbl_800EB8B8:
    lwz r4, 0x24(r3)
lbl_800EB8BC:
    lha r0, 0x0(r4)
    cmpw r5, r0
    bge lbl_800EB8E0
    slwi r0, r5, 1
    lwz r3, 0x50(r1)
    add r4, r4, r0
    lha r0, 0x2(r4)
    stw r0, 0x0(r3)
    b lbl_800EC604
lbl_800EB8E0:
    lwz r3, 0x50(r1)
    stw r5, 0x0(r3)
    b lbl_800EC604
    mr r3, r31
    mr r6, r26
    addi r4, r1, 0x50
    addi r5, r1, 0x4c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r5, 0x50(r1)
    mr r26, r3
    lwz r4, 0x4c(r1)
    lwz r3, 0x0(r5)
    lwz r4, 0x0(r4)
    cmplwi r3, 0x0
    bne lbl_800EB924
    li r0, 0x0
    b lbl_800EB928
lbl_800EB924:
    lwz r0, 0x1c(r3)
lbl_800EB928:
    cmpwi r0, 0x12
    beq lbl_800EBB44
    bge lbl_800EC604
    cmpwi r0, 0x0
    beq lbl_800EB940
    b lbl_800EC604
lbl_800EB940:
    cmplwi r4, 0x7
    bgt lbl_800EC604
    lis r3, jumptable_80212D10@ha
    slwi r0, r4, 2
    addi r3, r3, jumptable_80212D10@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    mr r3, r31
    mr r5, r26
    addi r4, r1, 0x18
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x14
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r5, 0x14(r1)
    mr r25, r3
    lwz r3, 0x18(r1)
    lwz r4, 0x0(r25)
    lwz r3, 0x0(r3)
    lwz r5, 0x0(r5)
    bl fn_8011489C
    addi r26, r25, 0x4
    b lbl_800EC604
    mr r3, r31
    mr r5, r26
    addi r4, r1, 0x18
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r5, 0x18(r1)
    mr r25, r3
    lwz r4, 0x0(r3)
    lwz r3, 0x0(r5)
    bl fn_8011486C
    stw r3, 0x6c(r31)
    addi r26, r25, 0x4
    stw r3, 0x6c(r31)
    stw r3, 0x68(r31)
    b lbl_800EC604
    mr r3, r31
    mr r5, r26
    addi r4, r1, 0x18
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x14
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r5, 0x14(r1)
    mr r25, r3
    lwz r3, 0x18(r1)
    lwz r4, 0x0(r25)
    lwz r3, 0x0(r3)
    lwz r5, 0x0(r5)
    bl fn_8011484C
    addi r26, r25, 0x4
    b lbl_800EC604
    mr r3, r31
    mr r5, r26
    addi r4, r1, 0x18
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r5, 0x18(r1)
    mr r25, r3
    lwz r4, 0x0(r3)
    lwz r3, 0x0(r5)
    bl fn_8011482C
    stw r3, 0x6c(r31)
    addi r26, r25, 0x4
    stw r3, 0x68(r31)
    b lbl_800EC604
    mr r3, r31
    mr r5, r26
    addi r4, r1, 0x18
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x14
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r5, 0x14(r1)
    mr r25, r3
    lwz r3, 0x18(r1)
    lwz r4, 0x0(r25)
    lwz r3, 0x0(r3)
    lwz r5, 0x0(r5)
    bl fn_8011480C
    addi r26, r25, 0x4
    b lbl_800EC604
    mr r3, r31
    mr r5, r26
    addi r4, r1, 0x18
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r5, 0x18(r1)
    mr r25, r3
    lwz r4, 0x0(r3)
    lwz r3, 0x0(r5)
    bl fn_801147EC
    stw r3, 0x6c(r31)
    addi r26, r25, 0x4
    stw r3, 0x68(r31)
    b lbl_800EC604
    mr r3, r31
    mr r5, r26
    addi r4, r1, 0x18
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x14
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r5, 0x14(r1)
    mr r25, r3
    lwz r3, 0x18(r1)
    lwz r4, 0x0(r25)
    lwz r3, 0x0(r3)
    lwz r5, 0x0(r5)
    bl fn_801147D8
    addi r26, r25, 0x4
    b lbl_800EC604
    mr r3, r31
    mr r5, r26
    addi r4, r1, 0x18
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r5, 0x18(r1)
    mr r25, r3
    lwz r4, 0x0(r3)
    lwz r3, 0x0(r5)
    bl fn_801147C4
    stw r3, 0x6c(r31)
    addi r26, r25, 0x4
    stw r3, 0x68(r31)
    b lbl_800EC604
lbl_800EBB44:
    cmpwi r4, 0x0
    beq lbl_800EBB50
    b lbl_800EC604
lbl_800EBB50:
    lwz r4, 0x4(r26)
    bl fn_8011B624
    addi r26, r26, 0x4
    b lbl_800EC604
    mr r3, r31
    addi r4, r1, 0x50
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r0, r3
    li r3, 0x0
    mr r26, r0
    bl fn_80062090
    lwz r3, 0x50(r1)
    stfs f1, 0x0(r3)
    b lbl_800EC604
    lwz r0, 0x4(r26)
    addi r26, r26, 0x8
    slwi r0, r0, 2
    add r3, r25, r0
    lwz r3, 0x34(r3)
    lwz r0, 0x4(r3)
    stw r0, 0x6c(r31)
    stw r0, 0x68(r31)
    b lbl_800EC604
    mr r3, r31
    addi r4, r1, 0x50
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x50(r1)
    lwz r4, 0x0(r4)
    cmpwi r4, 0x0
    bge lbl_800EBBD4
    lwz r5, 0x54(r25)
    li r4, 0x0
    b lbl_800EBBD8
lbl_800EBBD4:
    addi r5, r4, 0x1
lbl_800EBBD8:
    cmpw r4, r5
    slwi r0, r4, 2
    add r7, r25, r0
    subf r4, r4, r5
    bge lbl_800EBCDC
    srwi. r0, r4, 2
    mtctr r0
    beq lbl_800EBCA8
lbl_800EBBF8:
    lwz r6, 0x34(r7)
    lwz r0, 0x0(r3)
    lwz r5, 0x0(r6)
    or r0, r5, r0
    stw r0, 0x0(r6)
    lwz r6, 0x34(r7)
    lwz r0, 0x4(r3)
    lwz r5, 0x0(r6)
    andc r0, r5, r0
    stw r0, 0x0(r6)
    lwz r6, 0x38(r7)
    lwz r0, 0x0(r3)
    lwz r5, 0x0(r6)
    or r0, r5, r0
    stw r0, 0x0(r6)
    lwz r6, 0x38(r7)
    lwz r0, 0x4(r3)
    lwz r5, 0x0(r6)
    andc r0, r5, r0
    stw r0, 0x0(r6)
    lwz r6, 0x3c(r7)
    lwz r0, 0x0(r3)
    lwz r5, 0x0(r6)
    or r0, r5, r0
    stw r0, 0x0(r6)
    lwz r6, 0x3c(r7)
    lwz r0, 0x4(r3)
    lwz r5, 0x0(r6)
    andc r0, r5, r0
    stw r0, 0x0(r6)
    lwz r6, 0x40(r7)
    lwz r0, 0x0(r3)
    lwz r5, 0x0(r6)
    or r0, r5, r0
    stw r0, 0x0(r6)
    lwz r6, 0x40(r7)
    addi r7, r7, 0x10
    lwz r0, 0x4(r3)
    lwz r5, 0x0(r6)
    andc r0, r5, r0
    stw r0, 0x0(r6)
    bdnz lbl_800EBBF8
    andi. r4, r4, 0x3
    beq lbl_800EBCDC
lbl_800EBCA8:
    mtctr r4
lbl_800EBCAC:
    lwz r6, 0x34(r7)
    lwz r0, 0x0(r3)
    lwz r5, 0x0(r6)
    or r0, r5, r0
    stw r0, 0x0(r6)
    lwz r6, 0x34(r7)
    addi r7, r7, 0x4
    lwz r0, 0x4(r3)
    lwz r5, 0x0(r6)
    andc r0, r5, r0
    stw r0, 0x0(r6)
    bdnz lbl_800EBCAC
lbl_800EBCDC:
    addi r26, r3, 0x8
    b lbl_800EC604
    mr r3, r31
    addi r4, r1, 0x50
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x50(r1)
    mr r26, r3
    lfs f29, 0x0(r3)
    lwz r27, 0x0(r4)
    lwz r29, 0x4(r3)
    cmpwi r27, 0x0
    bge lbl_800EBD18
    lwz r28, 0x54(r25)
    li r27, 0x0
    b lbl_800EBD1C
lbl_800EBD18:
    addi r28, r27, 0x1
lbl_800EBD1C:
    slwi r0, r27, 2
    add r25, r25, r0
    b lbl_800EBD68
lbl_800EBD28:
    lwz r3, 0x34(r25)
    fmr f1, f29
    lwz r3, 0x4(r3)
    lwz r4, 0x3c(r3)
    addi r4, r4, 0x21c
    bl fn_800A02A8
    cmpwi r29, 0x0
    beq lbl_800EBD60
    lwz r3, 0x34(r25)
    fmr f1, f29
    lwz r3, 0x4(r3)
    lwz r4, 0x3c(r3)
    addi r4, r4, 0x168
    bl fn_800A0198
lbl_800EBD60:
    addi r25, r25, 0x4
    addi r27, r27, 0x1
lbl_800EBD68:
    cmpw r27, r28
    blt lbl_800EBD28
    addi r26, r26, 0x8
    b lbl_800EC604
    mr r3, r31
    addi r4, r1, 0x50
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x50(r1)
    mr r26, r3
    lwz r3, 0x0(r4)
    bl handle_mot_flags
    b lbl_800EC604
    mr r3, r31
    mr r6, r26
    addi r4, r1, 0x50
    addi r5, r1, 0x4c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x4c(r1)
    mr r25, r3
    lwz r3, 0x50(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r3)
    lfs f1, 0x0(r25)
    bl fn_8006EA3C
    stw r3, 0x6c(r31)
    addi r26, r25, 0x4
    stw r3, 0x68(r31)
    b lbl_800EC604
    mr r3, r31
    addi r4, r1, 0x50
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x50(r1)
    mr r26, r3
    lwz r3, 0x0(r4)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 30, 30
    bne lbl_800EC604
    li r26, 0x0
    b lbl_800EC604
    lwz r0, 0x0(r25)
    addi r26, r26, 0x4
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_800EBE4C
    lwz r3, 0x8(r25)
    cmplwi r3, 0x0
    beq lbl_800EBE4C
    lwz r0, 0x0(r3)
    clrlwi. r0, r0, 31
    beq lbl_800EBE3C
    lwz r0, 0x978(r3)
    stw r0, 0x6c(r31)
    stw r0, 0x68(r31)
    b lbl_800EC604
lbl_800EBE3C:
    li r0, 0x0
    stw r0, 0x6c(r31)
    stw r0, 0x68(r31)
    b lbl_800EC604
lbl_800EBE4C:
    li r0, 0x0
    stw r0, 0x6c(r31)
    stw r0, 0x68(r31)
    b lbl_800EC604
    mr r3, r31
    mr r6, r26
    addi r4, r1, 0x50
    addi r5, r1, 0x4c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r5, 0x50(r1)
    mr r26, r3
    lwz r4, 0x4c(r1)
    lwz r0, 0x0(r5)
    slwi r0, r0, 2
    add r3, r25, r0
    lwz r3, 0x34(r3)
    lwz r3, 0x4(r3)
    bl fn_800655C4
    b lbl_800EC604
    mr r3, r31
    mr r6, r26
    addi r4, r1, 0x50
    addi r5, r1, 0x4c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r5, 0x50(r1)
    mr r26, r3
    lwz r4, 0x4c(r1)
    lwz r0, 0x0(r5)
    lwz r4, 0x0(r4)
    slwi r0, r0, 2
    add r3, r25, r0
    lwz r3, 0x34(r3)
    lwz r3, 0x4(r3)
    bl fn_8006593C
    b lbl_800EC604
    mr r3, r31
    mr r6, r26
    addi r4, r1, 0x50
    addi r5, r1, 0x4c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r5, 0x50(r1)
    mr r30, r3
    lwz r4, 0x4c(r1)
    li r3, 0x0
    lwz r26, 0x0(r5)
    lwz r29, 0x0(r30)
    lwz r27, 0x0(r4)
    lwz r28, 0x4(r30)
    bl fn_8001D6E8
    slwi r0, r26, 2
    mr r26, r3
    add r31, r25, r0
    lwz r3, 0x34(r31)
    mulli r0, r29, 0xb4
    lwz r3, 0x4(r3)
    lwz r3, 0x3c(r3)
    add r3, r3, r0
    lwz r25, 0xa8(r3)
    cmplwi r25, 0x0
    beq lbl_800EBF7C
    bne lbl_800EBF50
    la r3, lbl_8027A078(r2)
    li r4, 0x25d
    la r5, lbl_8027A080(r2)
    bl __assert
lbl_800EBF50:
    lwz r4, 0x14(r25)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_800EBF6C
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_800EBF6C
    li r3, 0x1
lbl_800EBF6C:
    cmpwi r3, 0x0
    beq lbl_800EBF7C
    mr r3, r25
    bl HSD_JObjSetupMatrixSub
lbl_800EBF7C:
    addi r0, r27, 0x4000
    slwi r0, r0, 16
    srawi r0, r0, 16
    subf r0, r26, r0
    slwi r0, r0, 16
    srawi r3, r0, 16
    srawi r0, r3, 31
    xor r3, r0, r3
    subf r3, r0, r3
    cmpw r3, r28
    bge lbl_800EBFBC
    lwz r3, 0x34(r31)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x4
    stw r0, 0x0(r3)
    b lbl_800EBFCC
lbl_800EBFBC:
    lwz r3, 0x34(r31)
    lwz r0, 0x0(r3)
    rlwinm r0, r0, 0, 30, 28
    stw r0, 0x0(r3)
lbl_800EBFCC:
    addi r26, r30, 0x8
    b lbl_800EC604
    mr r3, r31
    mr r6, r26
    addi r4, r1, 0x50
    addi r5, r1, 0x4c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x10
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0xc
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r31
    addi r4, r1, 0x8
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x10(r1)
    mr r26, r3
    lwz r3, 0x0(r4)
    cmplwi r3, 0x0
    beq lbl_800EC058
    lwz r4, 0x4c(r1)
    lwz r5, 0xc(r1)
    lwz r6, 0x8(r1)
    lwz r3, 0x114(r3)
    lwz r4, 0x0(r4)
    lwz r5, 0x0(r5)
    lwz r6, 0x0(r6)
    bl fn_80114B0C
    lwz r4, 0x50(r1)
    stw r3, 0x0(r4)
    b lbl_800EC604
lbl_800EC058:
    lwz r3, 0x8(r25)
    lwz r4, 0x4c(r1)
    lwz r5, 0xc(r1)
    lwz r6, 0x8(r1)
    lwz r3, 0x114(r3)
    lwz r4, 0x0(r4)
    lwz r5, 0x0(r5)
    lwz r6, 0x0(r6)
    bl fn_80114B0C
    lwz r4, 0x50(r1)
    stw r3, 0x0(r4)
    b lbl_800EC604
    mr r3, r31
    mr r6, r26
    addi r4, r1, 0x50
    addi r5, r1, 0x4c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r30, r3
    lwz r3, 0x50(r1)
    lwz r0, 0x0(r30)
    lwz r3, 0x0(r3)
    cmplwi r0, 0x0
    bne lbl_800EC0E8
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_800EC0D4
    lwz r0, 0x80(r3)
    oris r0, r0, 0x400
    ori r0, r0, 0x544
    stwu r0, 0x80(r3)
    b lbl_800EC118
lbl_800EC0D4:
    lwz r0, 0x40(r3)
    oris r0, r0, 0x200
    ori r0, r0, 0x140
    stwu r0, 0x40(r3)
    b lbl_800EC118
lbl_800EC0E8:
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_800EC108
    lwz r0, 0x40(r3)
    oris r0, r0, 0x200
    ori r0, r0, 0x140
    stwu r0, 0x40(r3)
    b lbl_800EC118
lbl_800EC108:
    lwz r0, 0x80(r3)
    oris r0, r0, 0x400
    ori r0, r0, 0x544
    stwu r0, 0x80(r3)
lbl_800EC118:
    lwz r4, 0x4c(r1)
    lfs f1, lbl_8027A044(r2)
    lwz r4, 0x0(r4)
    bl fn_8006EA3C
    stw r3, 0x6c(r31)
    addi r26, r30, 0x4
    stw r3, 0x68(r31)
    b lbl_800EC604
    mr r3, r31
    mr r6, r26
    addi r4, r1, 0x50
    addi r5, r1, 0x4c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x50(r1)
    mr r26, r3
    lwz r5, 0x4c(r1)
    lwz r3, 0x0(r4)
    lwz r4, lbl_8027703C(r13)
    lwz r0, 0x1b0(r3)
    lfs f0, 0x8(r5)
    neg r3, r0
    lfs f3, 0x0(r5)
    addi r0, r3, 0x2
    srawi r3, r0, 2
    rlwinm r0, r3, 2, 16, 29
    lfsx f1, r4, r0
    addi r0, r3, 0x1000
    rlwinm r0, r0, 2, 16, 29
    fmuls f2, f0, f1
    lfsx f4, r4, r0
    fneg f1, f1
    fmuls f0, f0, f4
    fmadds f2, f3, f4, f2
    fmadds f0, f3, f1, f0
    stfs f2, 0x0(r5)
    stfs f0, 0x8(r5)
    b lbl_800EC604
    mr r3, r31
    addi r4, r1, 0x50
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lis r4, lbl_802261D8@ha
    mr r26, r3
    addi r3, r4, lbl_802261D8@l
    lwz r27, 0x50(r1)
    lwz r4, 0x221c(r3)
    addi r3, r1, 0x54
    lwz r4, 0x40(r4)
    lfs f1, 0xe4(r4)
    lfs f0, 0xf0(r4)
    fsubs f0, f1, f0
    stfs f0, 0x54(r1)
    lfs f1, 0xe8(r4)
    lfs f0, 0xf4(r4)
    fsubs f0, f1, f0
    stfs f0, 0x58(r1)
    lfs f1, 0xec(r4)
    lfs f0, 0xf8(r4)
    fsubs f0, f1, f0
    stfs f0, 0x5c(r1)
    bl fn_80042254
    mr r25, r3
    addi r3, r1, 0x54
    bl fn_800421C4
    lwz r0, 0x0(r26)
    cmpwi r0, 0x0
    beq lbl_800EC224
    b lbl_800EC278
lbl_800EC224:
    neg r0, r3
    lis r3, 0x1
    lis r4, 0x4330
    lfd f2, lbl_8027A058(r2)
    xoris r5, r0, 0x8000
    addi r0, r3, -0x8000
    subf r0, r25, r0
    stw r5, 0x13c(r1)
    xoris r0, r0, 0x8000
    lfs f3, lbl_8027A040(r2)
    stw r4, 0x138(r1)
    lfd f0, 0x138(r1)
    stw r0, 0x134(r1)
    fsubs f1, f0, f2
    stw r4, 0x130(r1)
    lfd f0, 0x130(r1)
    fmuls f1, f3, f1
    fsubs f0, f0, f2
    stfs f1, 0x0(r27)
    fmuls f0, f3, f0
    stfs f0, 0x4(r27)
lbl_800EC278:
    addi r26, r26, 0x4
    b lbl_800EC604
    mr r3, r31
    addi r4, r1, 0x50
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x50(r1)
    mr r26, r3
    lwz r3, 0x0(r4)
    bl psKillGenerator
    b lbl_800EC604
    mr r3, r31
    mr r6, r26
    addi r4, r1, 0x50
    addi r5, r1, 0x4c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    addi r26, r3, 0x4
    b lbl_800EC604
    lwz r3, 0x4(r26)
    lwz r4, 0x8(r26)
    bl play_hiki_or_hiki2_sound
    addi r26, r26, 0xc
    b lbl_800EC604
    mr r3, r31
    addi r4, r1, 0x50
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x50(r1)
    mr r26, r3
    lwz r3, 0x0(r4)
    bl fn_80072388
    b lbl_800EC604
    mr r3, r31
    addi r4, r1, 0x50
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x50(r1)
    mr r26, r3
    lwz r3, 0x0(r4)
    bl fn_800722F0
    b lbl_800EC604
    mr r3, r31
    addi r4, r1, 0x50
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r25, r3
    lwz r3, 0x50(r1)
    lwz r0, 0x4(r25)
    li r6, 0x1
    lwz r3, 0x0(r3)
    add r4, r25, r0
    lwz r5, 0x0(r25)
    addi r4, r4, 0x4
    bl fn_800766F4
    addi r26, r25, 0x8
    b lbl_800EC604
    mr r3, r31
    addi r4, r1, 0x50
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x50(r1)
    mr r26, r3
    lwz r3, 0x0(r4)
    bl fn_800711BC
    b lbl_800EC604
    mr r3, r31
    addi r4, r1, 0x50
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x50(r1)
    mr r26, r3
    lwz r3, 0x0(r4)
    cmplwi r3, 0x0
    beq lbl_800EC604
    bl fn_80076664
    b lbl_800EC604
    mr r3, r31
    addi r4, r1, 0x50
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r0, 0x0(r3)
    addi r26, r3, 0x4
    lwz r4, 0x50(r1)
    srwi r0, r0, 16
    lwz r5, 0x0(r4)
    extsh r0, r0
    mulli r4, r0, 0xa4
    lwz r5, 0x104(r5)
    lwzx r0, r5, r4
    ori r0, r0, 0x40
    stwx r0, r5, r4
    lwz r4, 0x0(r3)
    srwi r0, r4, 16
    extsh r0, r0
    mulli r0, r0, 0xa4
    add r3, r5, r0
    sth r4, 0x5a(r3)
    b lbl_800EC604
    mr r3, r31
    addi r4, r1, 0x50
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r0, 0x0(r3)
    addi r26, r3, 0x4
    lwz r4, 0x50(r1)
    srwi r0, r0, 16
    lwz r5, 0x0(r4)
    extsh r0, r0
    mulli r4, r0, 0xa4
    lwz r5, 0x104(r5)
    lwzx r0, r5, r4
    ori r0, r0, 0x10
    stwx r0, r5, r4
    lwz r4, 0x0(r3)
    srwi r0, r4, 16
    extsh r0, r0
    mulli r0, r0, 0xa4
    add r3, r5, r0
    sth r4, 0x60(r3)
    b lbl_800EC604
    mr r3, r31
    addi r4, r1, 0x50
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x50(r1)
    mr r26, r3
    lwz r3, 0x0(r4)
    bl fn_8007112C
    b lbl_800EC604
    mr r3, r31
    addi r4, r1, 0x50
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r25, r3
    lwz r3, 0x50(r1)
    lwz r0, 0x4(r25)
    extrwi r6, r27, 8, 16
    lwz r3, 0x0(r3)
    add r5, r25, r0
    lwz r4, 0x0(r25)
    addi r5, r5, 0x4
    bl fn_80076B90
    addi r26, r25, 0x8
    b lbl_800EC604
    mr r3, r31
    addi r4, r1, 0x50
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x0(r3)
    li r5, 0x0
    lwz r6, 0x50(r1)
    extrwi r0, r27, 8, 16
    srwi r4, r4, 16
    addi r26, r3, 0xc
    extsh r4, r4
    lwz r6, 0x0(r6)
    mulli r7, r4, 0xa4
    lwz r6, 0x104(r6)
    add r4, r6, r7
    sth r5, 0x5a(r4)
    sth r0, 0x5c(r4)
    lwz r0, 0x0(r3)
    sth r0, 0x5e(r4)
    lwz r0, 0x4(r3)
    srwi r0, r0, 16
    sth r0, 0x60(r4)
    lwz r0, 0x4(r3)
    sth r0, 0x62(r4)
    lfs f0, 0x8(r3)
    stfs f0, 0x70(r4)
    lwzx r0, r6, r7
    ori r0, r0, 0x400
    stwx r0, r6, r7
    b lbl_800EC604
    mr r3, r31
    addi r4, r1, 0x50
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x50(r1)
    mr r26, r3
    lwz r3, 0x0(r4)
    bl fn_8004F570
    stw r3, 0x6c(r31)
    stw r3, 0x68(r31)
    b lbl_800EC604
    mr r3, r31
    addi r4, r1, 0x50
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x50(r1)
    mr r26, r3
    lwz r3, 0x0(r4)
    bl fn_8004F550
    stw r3, 0x6c(r31)
    stw r3, 0x68(r31)
    b lbl_800EC604
    mr r3, r31
    mr r6, r26
    addi r4, r1, 0x50
    addi r5, r1, 0x4c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x50(r1)
    mr r26, r3
    lwz r4, 0x0(r4)
    cmplwi r4, 0x0
    beq lbl_800EC604
    lwz r3, 0x4c(r1)
    lfs f0, 0x0(r3)
    stfs f0, 0x12a0(r4)
    b lbl_800EC604
    mr r3, r31
    mr r6, r26
    addi r4, r1, 0x50
    addi r5, r1, 0x4c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x50(r1)
    mr r26, r3
    lwz r4, 0x0(r4)
    cmplwi r4, 0x0
    beq lbl_800EC604
    lwz r3, 0x4c(r1)
    lis r0, 0x4330
    lfs f1, lbl_8027A048(r2)
    lfs f0, 0x0(r3)
    stw r0, 0x130(r1)
    fmuls f0, f1, f0
    lfd f1, lbl_8027A058(r2)
    fctiwz f0, f0
    stfd f0, 0x138(r1)
    lwz r0, 0x13c(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x134(r1)
    lfd f0, 0x130(r1)
    fsubs f0, f0, f1
    stfs f0, 0x1280(r4)
    b lbl_800EC604
    lwz r0, lbl_80277078(r13)
    addi r26, r26, 0x4
    stw r0, 0x6c(r31)
    stw r0, 0x68(r31)
lbl_800EC604:
    mr r3, r26
    psq_l f31, 0x188(r1), 0, 0
    lfd f31, 0x180(r1)
    psq_l f30, 0x178(r1), 0, 0
    lfd f30, 0x170(r1)
    psq_l f29, 0x168(r1), 0, 0
    lfd f29, 0x160(r1)
    lmw r25, 0x144(r1)
    lwz r0, 0x194(r1)
    mtlr r0
    addi r1, r1, 0x190
    blr
}

asm void return_param_3() {
    nofralloc
    mr r3, r5
    blr
}

asm void fn_800EC63C() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    mr r31, r5
    stw r30, 0x28(r1)
    mr r30, r4
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0xb
    bgt lbl_800EC918
    lis r3, jumptable_80212E40@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80212E40@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x1c
    addi r5, r1, 0x18
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r0, r3
    mr r3, r30
    mr r31, r0
    addi r4, r1, 0x14
    mr r5, r31
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x18(r1)
    mr r31, r3
    lwz r6, 0x1c(r1)
    lwz r5, 0x14(r1)
    lwz r3, 0x0(r6)
    lwz r4, 0x0(r4)
    lwz r5, 0x0(r5)
    bl psCreateGeneratorID
    stw r3, 0x6c(r30)
    stw r3, 0x68(r30)
    b lbl_800EC918
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x1c
    addi r5, r1, 0x18
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r30
    addi r4, r1, 0x10
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r30
    addi r4, r1, 0xc
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r31, r3
    lwz r0, 0x0(r3)
    cmplwi r0, 0x0
    bne lbl_800EC74C
    lwz r3, 0x1c(r1)
    lwz r4, 0x18(r1)
    lwz r5, 0x10(r1)
    lwz r6, 0xc(r1)
    lwz r3, 0x0(r3)
    lwz r4, 0x0(r4)
    lwz r5, 0x0(r5)
    lwz r6, 0x0(r6)
    bl psCreateGeneratorIDJObjD
    stw r3, 0x6c(r30)
    stw r3, 0x68(r30)
    b lbl_800EC778
lbl_800EC74C:
    lwz r3, 0x1c(r1)
    lwz r4, 0x18(r1)
    lwz r5, 0x10(r1)
    lwz r6, 0xc(r1)
    lwz r3, 0x0(r3)
    lwz r4, 0x0(r4)
    lwz r5, 0x0(r5)
    lwz r6, 0x0(r6)
    bl psCreateGeneratorIDJObjS
    stw r3, 0x6c(r30)
    stw r3, 0x68(r30)
lbl_800EC778:
    addi r31, r31, 0x4
    b lbl_800EC918
    mr r3, r30
    addi r4, r1, 0x1c
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r31, r3
    lwz r3, 0x1c(r1)
    lwz r0, 0x0(r31)
    lwz r3, 0x0(r3)
    clrlwi r4, r0, 24
    bl psAddGeneratorAppSRT
    stw r3, 0x6c(r30)
    addi r31, r31, 0x4
    stw r3, 0x68(r30)
    b lbl_800EC918
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x1c
    addi r5, r1, 0x18
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x1c(r1)
    li r0, 0xe1
    mr r31, r3
    lwz r4, 0x0(r4)
    lwz r4, 0x20(r4)
    stb r0, 0x0(r4)
    lwz r3, 0x18(r1)
    lwz r0, 0x0(r3)
    stb r0, 0x1(r4)
    b lbl_800EC918
    mr r3, r30
    addi r4, r1, 0x1c
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x1c(r1)
    li r0, 0xe1
    mr r31, r3
    lwz r4, 0x0(r4)
    lwz r5, 0x20(r4)
    stb r0, 0x0(r5)
    lwz r3, 0x20(r4)
    lbz r3, 0x1(r3)
    subi r0, r3, 0x20
    stb r0, 0x1(r5)
    b lbl_800EC918
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x1c
    addi r5, r1, 0x18
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x1c(r1)
    mr r31, r3
    lwz r5, 0x18(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl psSetPointJObj
    b lbl_800EC918
    bl psClearPointJObj
    addi r31, r31, 0x4
    b lbl_800EC918
    lwz r3, 0x4(r31)
    lwz r4, 0x8(r31)
    bl fn_800E686C
    addi r31, r31, 0xc
    b lbl_800EC918
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x1c
    addi r5, r1, 0x18
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r30
    addi r4, r1, 0x8
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x18(r1)
    mr r31, r3
    lwz r6, 0x1c(r1)
    lwz r5, 0x8(r1)
    lwz r3, 0x0(r6)
    lwz r4, 0x0(r4)
    lwz r5, 0x0(r5)
    bl psGenerateParticleID
    stw r3, 0x6c(r30)
    stw r3, 0x68(r30)
    b lbl_800EC918
    mr r3, r30
    addi r4, r1, 0x1c
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x1c(r1)
    mr r31, r3
    lwz r4, 0x0(r4)
    lhz r3, 0x1c(r4)
    lbz r4, 0x19(r4)
    bl psKillFamily
    b lbl_800EC918
    mr r3, r30
    addi r4, r1, 0x1c
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x1c(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    cmplwi r3, 0x0
    beq lbl_800EC918
    li r0, 0x1
    sth r0, 0x14(r3)
lbl_800EC918:
    lwz r0, 0x34(r1)
    mr r3, r31
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800EC934() {
    nofralloc
    stwu r1, -0x230(r1)
    mflr r0
    stw r0, 0x234(r1)
    stfd f31, 0x220(r1)
    psq_st f31, 0x228(r1), 0, 0
    stfd f30, 0x210(r1)
    psq_st f30, 0x218(r1), 0, 0
    stfd f29, 0x200(r1)
    psq_st f29, 0x208(r1), 0, 0
    stfd f28, 0x1f0(r1)
    psq_st f28, 0x1f8(r1), 0, 0
    stfd f27, 0x1e0(r1)
    psq_st f27, 0x1e8(r1), 0, 0
    stfd f26, 0x1d0(r1)
    psq_st f26, 0x1d8(r1), 0, 0
    stfd f25, 0x1c0(r1)
    psq_st f25, 0x1c8(r1), 0, 0
    stmw r14, 0x178(r1)
    lwz r0, 0x0(r5)
    mr r19, r5
    mr r31, r3
    mr r30, r4
    extrwi r16, r0, 8, 8
    cmplwi r16, 0x1a
    bgt lbl_800EEB70
    lis r3, jumptable_80212E70@ha
    slwi r0, r16, 2
    addi r3, r3, jumptable_80212E70@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    mr r3, r30
    mr r6, r19
    addi r4, r1, 0x80
    addi r5, r1, 0x7c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x7c(r1)
    mr r14, r3
    lwz r3, lbl_80277380(r13)
    lwz r15, 0x0(r4)
    bl fn_800EED30
    mr. r16, r3
    bne lbl_800EC9E8
    addi r3, r14, 0x8
    b lbl_800EEB74
lbl_800EC9E8:
    lwz r3, lbl_80277380(r13)
    bl fn_800EED30
    mr. r17, r3
    bne lbl_800ECA00
    addi r3, r14, 0x8
    b lbl_800EEB74
lbl_800ECA00:
    mr r3, r16
    addi r4, r16, 0x4
    addi r5, r31, 0x58
    bl fn_800EED0C
    mr r3, r17
    addi r4, r17, 0x4
    addi r5, r31, 0x58
    bl fn_800EED0C
    li r3, 0x1
    lis r0, 0x4330
    sth r3, 0x0(r16)
    li r5, 0x2
    addi r4, r15, 0x4
    addi r3, r15, 0xc
    sth r5, 0x0(r17)
    addi r19, r14, 0x8
    lfd f1, lbl_8027A058(r2)
    lwz r5, 0x80(r1)
    stw r0, 0x158(r1)
    lwz r0, 0x0(r5)
    stw r0, 0x18(r16)
    lwz r5, 0x80(r1)
    lwz r0, 0x0(r5)
    stw r0, 0x18(r17)
    stw r4, 0x14(r16)
    stw r3, 0x14(r17)
    lwz r4, 0x4(r15)
    lwz r3, 0x0(r14)
    lwz r0, 0x18(r16)
    subf r3, r4, r3
    divw r0, r3, r0
    stw r0, 0x10(r16)
    lwz r0, 0x18(r17)
    lfs f2, 0x4(r14)
    xoris r0, r0, 0x8000
    lfs f0, 0xc(r15)
    stw r0, 0x15c(r1)
    fsubs f2, f2, f0
    lfd f0, 0x158(r1)
    fsubs f0, f0, f1
    fdivs f0, f2, f0
    stfs f0, 0x10(r17)
    b lbl_800EEB70
    mr r3, r30
    mr r6, r19
    addi r4, r1, 0x80
    addi r5, r1, 0x7c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x7c(r1)
    mr r15, r3
    lwz r22, 0x0(r3)
    lwz r21, 0x0(r4)
    cmpwi r21, 0x0
    bge lbl_800ECAE4
    lwz r23, 0x54(r31)
    li r21, 0x0
    b lbl_800ECAE8
lbl_800ECAE4:
    addi r23, r21, 0x1
lbl_800ECAE8:
    lwz r0, 0x4(r15)
    cmpwi r0, 0x0
    blt lbl_800ECC20
    slwi r0, r21, 2
    add r17, r31, r0
    b lbl_800ECC14
lbl_800ECB00:
    lwz r3, 0x34(r17)
    cmpwi r22, 0x0
    lwz r0, 0x0(r3)
    ori r0, r0, 0x1
    stw r0, 0x0(r3)
    bge lbl_800ECB2C
    lwz r3, 0x34(r17)
    li r18, 0x0
    lwz r3, 0x8(r3)
    lwz r19, 0x38(r3)
    b lbl_800ECB34
lbl_800ECB2C:
    addi r19, r22, 0x1
    mr r18, r22
lbl_800ECB34:
    mulli r16, r18, 0xb4
    b lbl_800ECC04
lbl_800ECB3C:
    lwz r3, 0x34(r17)
    addi r0, r16, 0xb0
    lwz r4, 0x4(r15)
    li r5, 0x0
    lwz r3, 0x4(r3)
    lwz r3, 0x3c(r3)
    lwzx r20, r3, r0
    b lbl_800ECB64
lbl_800ECB5C:
    lwz r20, 0x4(r20)
    addi r5, r5, 0x1
lbl_800ECB64:
    cmplw r5, r4
    bge lbl_800ECB74
    cmplwi r20, 0x0
    bne lbl_800ECB5C
lbl_800ECB74:
    cmplwi r20, 0x0
    beq lbl_800ECBFC
    lwz r3, lbl_80277380(r13)
    bl fn_800EED30
    mr. r14, r3
    bne lbl_800ECB94
    addi r3, r15, 0xc
    b lbl_800EEB74
lbl_800ECB94:
    addi r4, r14, 0x4
    addi r5, r31, 0x58
    bl fn_800EED0C
    li r3, 0x2
    lis r0, 0x4330
    sth r3, 0x0(r14)
    lfd f1, lbl_8027A058(r2)
    lwz r3, 0x80(r1)
    stw r0, 0x158(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x18(r14)
    lwz r3, 0x8(r20)
    lwz r3, 0xc(r3)
    addi r0, r3, 0xc
    stw r0, 0x14(r14)
    lwz r0, 0x18(r14)
    lwz r3, 0x14(r14)
    xoris r0, r0, 0x8000
    lfs f3, 0x8(r15)
    stw r0, 0x15c(r1)
    lfs f2, 0x0(r3)
    lfd f0, 0x158(r1)
    fsubs f2, f3, f2
    fsubs f0, f0, f1
    fdivs f0, f2, f0
    stfs f0, 0x10(r14)
lbl_800ECBFC:
    addi r16, r16, 0xb4
    addi r18, r18, 0x1
lbl_800ECC04:
    cmpw r18, r19
    blt lbl_800ECB3C
    addi r17, r17, 0x4
    addi r21, r21, 0x1
lbl_800ECC14:
    cmpw r21, r23
    blt lbl_800ECB00
    b lbl_800ECD2C
lbl_800ECC20:
    slwi r0, r21, 2
    lfd f26, lbl_8027A058(r2)
    add r17, r31, r0
    lis r24, 0x4330
    b lbl_800ECD24
lbl_800ECC34:
    lwz r3, 0x34(r17)
    cmpwi r22, 0x0
    lwz r0, 0x0(r3)
    ori r0, r0, 0x1
    stw r0, 0x0(r3)
    bge lbl_800ECC60
    lwz r3, 0x34(r17)
    li r19, 0x0
    lwz r3, 0x8(r3)
    lwz r18, 0x38(r3)
    b lbl_800ECC68
lbl_800ECC60:
    addi r18, r22, 0x1
    mr r19, r22
lbl_800ECC68:
    mulli r16, r19, 0xb4
    b lbl_800ECD14
lbl_800ECC70:
    lwz r3, 0x34(r17)
    addi r0, r16, 0xb0
    lwz r3, 0x4(r3)
    lwz r3, 0x3c(r3)
    lwzx r20, r3, r0
    b lbl_800ECD04
lbl_800ECC88:
    lwz r3, lbl_80277380(r13)
    bl fn_800EED30
    mr. r14, r3
    bne lbl_800ECCA0
    addi r3, r15, 0xc
    b lbl_800EEB74
lbl_800ECCA0:
    addi r4, r14, 0x4
    addi r5, r31, 0x58
    bl fn_800EED0C
    li r0, 0x2
    stw r24, 0x158(r1)
    sth r0, 0x0(r14)
    lwz r3, 0x80(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x18(r14)
    lwz r3, 0x8(r20)
    lwz r3, 0xc(r3)
    addi r0, r3, 0xc
    stw r0, 0x14(r14)
    lwz r0, 0x18(r14)
    lwz r3, 0x14(r14)
    xoris r0, r0, 0x8000
    lfs f2, 0x8(r15)
    stw r0, 0x15c(r1)
    lfs f1, 0x0(r3)
    lfd f0, 0x158(r1)
    fsubs f1, f2, f1
    fsubs f0, f0, f26
    fdivs f0, f1, f0
    stfs f0, 0x10(r14)
    lwz r20, 0x4(r20)
lbl_800ECD04:
    cmplwi r20, 0x0
    bne lbl_800ECC88
    addi r16, r16, 0xb4
    addi r19, r19, 0x1
lbl_800ECD14:
    cmpw r19, r18
    blt lbl_800ECC70
    addi r17, r17, 0x4
    addi r21, r21, 0x1
lbl_800ECD24:
    cmpw r21, r23
    blt lbl_800ECC34
lbl_800ECD2C:
    stw r14, 0x6c(r30)
    addi r19, r15, 0xc
    b lbl_800EEB70
    mr r3, r30
    mr r6, r19
    addi r4, r1, 0x80
    addi r5, r1, 0x7c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x7c(r1)
    mr r15, r3
    lwz r22, 0x0(r3)
    lwz r21, 0x0(r4)
    cmpwi r21, 0x0
    bge lbl_800ECD70
    lwz r23, 0x54(r31)
    li r21, 0x0
    b lbl_800ECD74
lbl_800ECD70:
    addi r23, r21, 0x1
lbl_800ECD74:
    lwz r0, 0x4(r15)
    cmpwi r0, 0x0
    blt lbl_800ECEC8
    slwi r0, r21, 2
    add r17, r31, r0
    b lbl_800ECEBC
lbl_800ECD8C:
    lwz r3, 0x34(r17)
    cmpwi r22, 0x0
    lwz r0, 0x0(r3)
    ori r0, r0, 0x1
    stw r0, 0x0(r3)
    bge lbl_800ECDB8
    lwz r3, 0x34(r17)
    li r18, 0x0
    lwz r3, 0x8(r3)
    lwz r19, 0x38(r3)
    b lbl_800ECDC0
lbl_800ECDB8:
    addi r19, r22, 0x1
    mr r18, r22
lbl_800ECDC0:
    mulli r16, r18, 0xb4
    b lbl_800ECEAC
lbl_800ECDC8:
    lwz r3, 0x34(r17)
    addi r0, r16, 0xb0
    lwz r4, 0x4(r15)
    li r5, 0x0
    lwz r3, 0x4(r3)
    lwz r3, 0x3c(r3)
    lwzx r20, r3, r0
    b lbl_800ECDF0
lbl_800ECDE8:
    lwz r20, 0x4(r20)
    addi r5, r5, 0x1
lbl_800ECDF0:
    cmplw r5, r4
    bge lbl_800ECE00
    cmplwi r20, 0x0
    bne lbl_800ECDE8
lbl_800ECE00:
    cmplwi r20, 0x0
    beq lbl_800ECEA4
    lwz r3, lbl_80277380(r13)
    bl fn_800EED30
    mr. r14, r3
    bne lbl_800ECE20
    addi r3, r15, 0xc
    b lbl_800EEB74
lbl_800ECE20:
    addi r4, r14, 0x4
    addi r5, r31, 0x58
    bl fn_800EED0C
    li r0, 0x6
    addi r3, r14, 0x10
    sth r0, 0x0(r14)
    lwz r4, 0x80(r1)
    lwz r0, 0x0(r4)
    stw r0, 0x34(r14)
    lwz r4, 0x8(r20)
    lwz r4, 0xc(r4)
    addi r0, r4, 0x4
    stw r0, 0x30(r14)
    lwz r4, 0x30(r14)
    bl fn_800EEC98
    addi r3, r1, 0x114
    addi r4, r15, 0x8
    bl fn_800EEC98
    addi r3, r1, 0x114
    addi r5, r14, 0x10
    mr r4, r3
    bl fn_8007A638
    lwz r4, 0x34(r14)
    lis r0, 0x4330
    stw r0, 0x158(r1)
    addi r3, r14, 0x20
    xoris r0, r4, 0x8000
    lfd f1, lbl_8027A058(r2)
    stw r0, 0x15c(r1)
    addi r4, r1, 0x114
    lfd f0, 0x158(r1)
    fsubs f1, f0, f1
    bl fn_800EEC5C
lbl_800ECEA4:
    addi r16, r16, 0xb4
    addi r18, r18, 0x1
lbl_800ECEAC:
    cmpw r18, r19
    blt lbl_800ECDC8
    addi r17, r17, 0x4
    addi r21, r21, 0x1
lbl_800ECEBC:
    cmpw r21, r23
    blt lbl_800ECD8C
    b lbl_800ECFF0
lbl_800ECEC8:
    slwi r0, r21, 2
    lfd f26, lbl_8027A058(r2)
    add r17, r31, r0
    lis r24, 0x4330
    b lbl_800ECFE8
lbl_800ECEDC:
    lwz r3, 0x34(r17)
    cmpwi r22, 0x0
    lwz r0, 0x0(r3)
    ori r0, r0, 0x1
    stw r0, 0x0(r3)
    bge lbl_800ECF08
    lwz r3, 0x34(r17)
    li r19, 0x0
    lwz r3, 0x8(r3)
    lwz r18, 0x38(r3)
    b lbl_800ECF10
lbl_800ECF08:
    addi r18, r22, 0x1
    mr r19, r22
lbl_800ECF10:
    mulli r16, r19, 0xb4
    b lbl_800ECFD8
lbl_800ECF18:
    lwz r3, 0x34(r17)
    addi r0, r16, 0xb0
    lwz r3, 0x4(r3)
    lwz r3, 0x3c(r3)
    lwzx r20, r3, r0
    b lbl_800ECFC8
lbl_800ECF30:
    lwz r3, lbl_80277380(r13)
    bl fn_800EED30
    mr. r14, r3
    bne lbl_800ECF48
    addi r3, r15, 0xc
    b lbl_800EEB74
lbl_800ECF48:
    addi r4, r14, 0x4
    addi r5, r31, 0x58
    bl fn_800EED0C
    li r0, 0x6
    addi r3, r14, 0x10
    sth r0, 0x0(r14)
    lwz r4, 0x80(r1)
    lwz r0, 0x0(r4)
    stw r0, 0x34(r14)
    lwz r4, 0x8(r20)
    lwz r4, 0xc(r4)
    addi r0, r4, 0x4
    stw r0, 0x30(r14)
    lwz r4, 0x30(r14)
    bl fn_800EEC98
    addi r3, r1, 0x114
    addi r4, r15, 0x8
    bl fn_800EEC98
    addi r3, r1, 0x114
    addi r5, r14, 0x10
    mr r4, r3
    bl fn_8007A638
    lwz r0, 0x34(r14)
    addi r3, r14, 0x20
    stw r24, 0x158(r1)
    addi r4, r1, 0x114
    xoris r0, r0, 0x8000
    stw r0, 0x15c(r1)
    lfd f0, 0x158(r1)
    fsubs f1, f0, f26
    bl fn_800EEC5C
    lwz r20, 0x4(r20)
lbl_800ECFC8:
    cmplwi r20, 0x0
    bne lbl_800ECF30
    addi r16, r16, 0xb4
    addi r19, r19, 0x1
lbl_800ECFD8:
    cmpw r19, r18
    blt lbl_800ECF18
    addi r17, r17, 0x4
    addi r21, r21, 0x1
lbl_800ECFE8:
    cmpw r21, r23
    blt lbl_800ECEDC
lbl_800ECFF0:
    stw r14, 0x6c(r30)
    addi r19, r15, 0xc
    b lbl_800EEB70
    mr r3, r30
    mr r6, r19
    addi r4, r1, 0x80
    addi r5, r1, 0x7c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x7c(r1)
    mr r14, r3
    lwz r17, 0x0(r4)
    cmpwi r17, 0x0
    bge lbl_800ED030
    lwz r18, 0x54(r31)
    li r17, 0x0
    b lbl_800ED034
lbl_800ED030:
    addi r18, r17, 0x1
lbl_800ED034:
    slwi r0, r17, 2
    lfd f26, lbl_8027A058(r2)
    add r15, r31, r0
    lis r19, 0x4330
    b lbl_800ED108
lbl_800ED048:
    lwz r3, lbl_80277380(r13)
    bl fn_800EED30
    mr. r20, r3
    bne lbl_800ED060
    addi r3, r14, 0x10
    b lbl_800EEB74
lbl_800ED060:
    addi r4, r20, 0x4
    addi r5, r31, 0x58
    bl fn_800EED0C
    li r0, 0x0
    cmplwi r16, 0x3
    sth r0, 0x0(r20)
    lwz r3, 0x80(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x20(r20)
    bne lbl_800ED0AC
    lwz r3, 0x34(r15)
    lwz r0, 0x0(r14)
    lwz r4, 0x4(r3)
    mulli r3, r0, 0xb4
    lwz r4, 0x3c(r4)
    addi r0, r3, 0x4
    add r0, r4, r0
    stw r0, 0x1c(r20)
    b lbl_800ED0CC
lbl_800ED0AC:
    lwz r3, 0x34(r15)
    lwz r0, 0x0(r14)
    lwz r4, 0x4(r3)
    mulli r3, r0, 0xb4
    lwz r4, 0x3c(r4)
    addi r0, r3, 0x14
    add r0, r4, r0
    stw r0, 0x1c(r20)
lbl_800ED0CC:
    lwz r5, 0x1c(r20)
    addi r3, r1, 0x108
    addi r4, r14, 0x4
    bl fn_8007A788
    lwz r0, 0x20(r20)
    addi r3, r20, 0x10
    stw r19, 0x158(r1)
    addi r4, r1, 0x108
    xoris r0, r0, 0x8000
    stw r0, 0x15c(r1)
    lfd f0, 0x158(r1)
    fsubs f1, f0, f26
    bl fn_800EEC2C
    addi r15, r15, 0x4
    addi r17, r17, 0x1
lbl_800ED108:
    cmpw r17, r18
    blt lbl_800ED048
    stw r20, 0x6c(r30)
    addi r19, r14, 0x10
    b lbl_800EEB70
    mr r3, r30
    mr r6, r19
    addi r4, r1, 0x80
    addi r5, r1, 0x7c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x7c(r1)
    mr r19, r3
    mr r3, r30
    lwz r15, 0x0(r4)
    mr r5, r19
    addi r4, r1, 0x78
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    cmpwi r15, 0x0
    mr r19, r3
    bge lbl_800ED164
    lwz r17, 0x54(r31)
    li r15, 0x0
    b lbl_800ED168
lbl_800ED164:
    addi r17, r15, 0x1
lbl_800ED168:
    slwi r0, r15, 2
    lfd f26, lbl_8027A058(r2)
    add r14, r31, r0
    lis r20, 0x4330
    b lbl_800ED23C
lbl_800ED17C:
    lwz r3, lbl_80277380(r13)
    bl fn_800EED30
    mr. r18, r3
    bne lbl_800ED194
    mr r3, r19
    b lbl_800EEB74
lbl_800ED194:
    addi r4, r18, 0x4
    addi r5, r31, 0x58
    bl fn_800EED0C
    li r0, 0x0
    cmplwi r16, 0x5
    sth r0, 0x0(r18)
    lwz r3, 0x80(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x20(r18)
    bne lbl_800ED1E0
    lwz r3, 0x34(r14)
    lwz r0, 0x0(r19)
    lwz r4, 0x4(r3)
    mulli r3, r0, 0xb4
    lwz r4, 0x3c(r4)
    addi r0, r3, 0x4
    add r0, r4, r0
    stw r0, 0x1c(r18)
    b lbl_800ED200
lbl_800ED1E0:
    lwz r3, 0x34(r14)
    lwz r0, 0x0(r19)
    lwz r4, 0x4(r3)
    mulli r3, r0, 0xb4
    lwz r4, 0x3c(r4)
    addi r0, r3, 0x14
    add r0, r4, r0
    stw r0, 0x1c(r18)
lbl_800ED200:
    lwz r4, 0x78(r1)
    addi r3, r1, 0xfc
    lwz r5, 0x1c(r18)
    bl fn_8007A788
    lwz r0, 0x20(r18)
    addi r3, r18, 0x10
    stw r20, 0x158(r1)
    addi r4, r1, 0xfc
    xoris r0, r0, 0x8000
    stw r0, 0x15c(r1)
    lfd f0, 0x158(r1)
    fsubs f1, f0, f26
    bl fn_800EEC2C
    addi r14, r14, 0x4
    addi r15, r15, 0x1
lbl_800ED23C:
    cmpw r15, r17
    blt lbl_800ED17C
    stw r18, 0x6c(r30)
    addi r19, r19, 0x4
    b lbl_800EEB70
    mr r3, r30
    mr r6, r19
    addi r4, r1, 0x80
    addi r5, r1, 0x7c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x7c(r1)
    mr r26, r3
    lwz r0, 0x0(r3)
    lwz r29, 0x0(r4)
    lwz r3, 0x4(r3)
    srwi r17, r0, 16
    cmpwi r29, 0x0
    clrlwi r16, r0, 16
    bge lbl_800ED294
    lwz r14, 0x54(r31)
    li r29, 0x0
    b lbl_800ED298
lbl_800ED294:
    addi r14, r29, 0x1
lbl_800ED298:
    clrlwi r0, r3, 29
    cmpwi r0, 0x7
    bne lbl_800ED400
    addi r3, r1, 0xf0
    addi r4, r26, 0x8
    bl fn_80021C8C
    addi r3, r1, 0xf0
    lfs f1, 0x14(r26)
    mr r4, r3
    bl fn_8007A7F4
    mulli r18, r17, 0xb4
    slwi r0, r29, 2
    rlwinm r17, r16, 0, 25, 25
    add r15, r31, r0
    rlwinm r19, r16, 0, 24, 24
    rlwinm r16, r16, 0, 23, 23
    b lbl_800ED3F0
lbl_800ED2DC:
    lwz r3, lbl_80277380(r13)
    bl fn_800EED30
    mr. r20, r3
    bne lbl_800ED2F4
    addi r3, r26, 0x18
    b lbl_800EEB74
lbl_800ED2F4:
    cmpwi r17, 0x0
    beq lbl_800ED314
    lwz r3, 0x34(r15)
    addi r28, r18, 0x4
    lwz r3, 0x4(r3)
    lwz r0, 0x3c(r3)
    add r28, r0, r28
    b lbl_800ED350
lbl_800ED314:
    cmpwi r19, 0x0
    beq lbl_800ED334
    lwz r3, 0x34(r15)
    addi r28, r18, 0x14
    lwz r3, 0x4(r3)
    lwz r0, 0x3c(r3)
    add r28, r0, r28
    b lbl_800ED350
lbl_800ED334:
    cmpwi r16, 0x0
    beq lbl_800ED350
    lwz r3, 0x34(r15)
    addi r28, r18, 0x34
    lwz r3, 0x4(r3)
    lwz r0, 0x3c(r3)
    add r28, r0, r28
lbl_800ED350:
    mr r3, r20
    addi r4, r20, 0x4
    addi r5, r31, 0x58
    bl fn_800EED0C
    li r0, 0x5
    cmpwi r16, 0x0
    sth r0, 0x0(r20)
    lwz r3, 0x80(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x2c(r20)
    stw r28, 0x28(r20)
    beq lbl_800ED3D0
    lfs f1, lbl_8027A04C(r2)
    lfs f0, 0x8(r26)
    fmuls f0, f1, f0
    stfs f0, 0x10(r20)
    lfs f0, 0xc(r26)
    fmuls f0, f1, f0
    stfs f0, 0x14(r20)
    lfs f0, 0x10(r26)
    fmuls f0, f1, f0
    stfs f0, 0x18(r20)
    lfs f0, 0xf0(r1)
    fmuls f0, f1, f0
    stfs f0, 0x1c(r20)
    lfs f0, 0xf4(r1)
    fmuls f0, f1, f0
    stfs f0, 0x20(r20)
    lfs f0, 0xf8(r1)
    fmuls f0, f1, f0
    stfs f0, 0x24(r20)
    b lbl_800ED3E8
lbl_800ED3D0:
    addi r3, r20, 0x10
    addi r4, r26, 0x8
    bl dJointSetCharacterNoMotionDirection
    addi r3, r20, 0x1c
    addi r4, r1, 0xf0
    bl dJointSetCharacterNoMotionDirection
lbl_800ED3E8:
    addi r15, r15, 0x4
    addi r29, r29, 0x1
lbl_800ED3F0:
    cmpw r29, r14
    blt lbl_800ED2DC
    stw r20, 0x6c(r30)
    b lbl_800ED578
lbl_800ED400:
    mulli r18, r17, 0xb4
    slwi r0, r29, 2
    clrlwi r22, r3, 31
    add r23, r31, r0
    rlwinm r21, r3, 0, 30, 30
    rlwinm r20, r3, 0, 29, 29
    rlwinm r19, r16, 0, 25, 25
    rlwinm r17, r16, 0, 24, 24
    rlwinm r16, r16, 0, 23, 23
    b lbl_800ED56C
lbl_800ED428:
    addi r24, r26, 0x8
    li r27, 0x0
    li r25, 0x0
lbl_800ED434:
    cmpwi r27, 0x1
    beq lbl_800ED464
    bge lbl_800ED44C
    cmpwi r27, 0x0
    bge lbl_800ED458
    b lbl_800ED478
lbl_800ED44C:
    cmpwi r27, 0x3
    bge lbl_800ED478
    b lbl_800ED470
lbl_800ED458:
    cmpwi r22, 0x0
    beq lbl_800ED550
    b lbl_800ED478
lbl_800ED464:
    cmpwi r21, 0x0
    beq lbl_800ED550
    b lbl_800ED478
lbl_800ED470:
    cmpwi r20, 0x0
    beq lbl_800ED550
lbl_800ED478:
    lwz r3, lbl_80277380(r13)
    bl fn_800EED30
    mr. r15, r3
    bne lbl_800ED490
    addi r3, r26, 0x18
    b lbl_800EEB74
lbl_800ED490:
    cmpwi r19, 0x0
    beq lbl_800ED4B0
    lwz r3, 0x34(r23)
    addi r28, r18, 0x4
    lwz r3, 0x4(r3)
    lwz r0, 0x3c(r3)
    add r28, r0, r28
    b lbl_800ED4EC
lbl_800ED4B0:
    cmpwi r17, 0x0
    beq lbl_800ED4D0
    lwz r3, 0x34(r23)
    addi r28, r18, 0x14
    lwz r3, 0x4(r3)
    lwz r0, 0x3c(r3)
    add r28, r0, r28
    b lbl_800ED4EC
lbl_800ED4D0:
    cmpwi r16, 0x0
    beq lbl_800ED4EC
    lwz r3, 0x34(r23)
    addi r28, r18, 0x34
    lwz r3, 0x4(r3)
    lwz r0, 0x3c(r3)
    add r28, r0, r28
lbl_800ED4EC:
    mr r3, r15
    addi r4, r15, 0x4
    addi r5, r31, 0x58
    bl fn_800EED0C
    li r0, 0x4
    cmpwi r16, 0x0
    sth r0, 0x0(r15)
    add r0, r28, r25
    lwz r3, 0x80(r1)
    lwz r3, 0x0(r3)
    stw r3, 0x1c(r15)
    stw r0, 0x18(r15)
    beq lbl_800ED540
    lfs f1, lbl_8027A04C(r2)
    lfs f0, 0x0(r24)
    fmuls f0, f1, f0
    stfs f0, 0x10(r15)
    lfs f0, 0x14(r26)
    fmuls f0, f1, f0
    stfs f0, 0x14(r15)
    b lbl_800ED550
lbl_800ED540:
    lfs f0, 0x0(r24)
    stfs f0, 0x10(r15)
    lfs f0, 0x14(r26)
    stfs f0, 0x14(r15)
lbl_800ED550:
    addi r27, r27, 0x1
    addi r24, r24, 0x4
    cmpwi r27, 0x2
    addi r25, r25, 0x4
    ble lbl_800ED434
    addi r23, r23, 0x4
    addi r29, r29, 0x1
lbl_800ED56C:
    cmpw r29, r14
    blt lbl_800ED428
    stw r15, 0x6c(r30)
lbl_800ED578:
    addi r19, r26, 0x18
    b lbl_800EEB70
    mr r3, r30
    mr r6, r19
    addi r4, r1, 0x80
    addi r5, r1, 0x7c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x7c(r1)
    mr r5, r3
    mr r3, r30
    lwz r15, 0x0(r4)
    addi r4, r1, 0x74
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r30
    addi r4, r1, 0x70
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r0, 0x0(r3)
    cmpwi r15, 0x0
    lwz r4, 0x4(r3)
    addi r19, r3, 0x8
    srwi r20, r0, 16
    clrlwi r16, r0, 16
    bge lbl_800ED5E4
    lwz r29, 0x54(r31)
    li r15, 0x0
    b lbl_800ED5E8
lbl_800ED5E4:
    addi r29, r15, 0x1
lbl_800ED5E8:
    clrlwi r0, r4, 29
    cmpwi r0, 0x7
    bne lbl_800ED758
    lwz r4, 0x74(r1)
    addi r3, r1, 0xe4
    bl fn_80021C8C
    lwz r5, 0x70(r1)
    addi r3, r1, 0xe4
    mr r4, r3
    lfs f1, 0x0(r5)
    bl fn_8007A7F4
    mulli r21, r20, 0xb4
    slwi r0, r15, 2
    rlwinm r20, r16, 0, 25, 25
    add r18, r31, r0
    rlwinm r22, r16, 0, 24, 24
    rlwinm r16, r16, 0, 23, 23
    b lbl_800ED748
lbl_800ED630:
    lwz r3, lbl_80277380(r13)
    bl fn_800EED30
    mr. r14, r3
    bne lbl_800ED648
    mr r3, r19
    b lbl_800EEB74
lbl_800ED648:
    cmpwi r20, 0x0
    beq lbl_800ED668
    lwz r3, 0x34(r18)
    addi r17, r21, 0x4
    lwz r3, 0x4(r3)
    lwz r0, 0x3c(r3)
    add r17, r0, r17
    b lbl_800ED6A4
lbl_800ED668:
    cmpwi r22, 0x0
    beq lbl_800ED688
    lwz r3, 0x34(r18)
    addi r17, r21, 0x14
    lwz r3, 0x4(r3)
    lwz r0, 0x3c(r3)
    add r17, r0, r17
    b lbl_800ED6A4
lbl_800ED688:
    cmpwi r16, 0x0
    beq lbl_800ED6A4
    lwz r3, 0x34(r18)
    addi r17, r21, 0x34
    lwz r3, 0x4(r3)
    lwz r0, 0x3c(r3)
    add r17, r0, r17
lbl_800ED6A4:
    mr r3, r14
    addi r4, r14, 0x4
    addi r5, r31, 0x58
    bl fn_800EED0C
    li r0, 0x5
    cmpwi r16, 0x0
    sth r0, 0x0(r14)
    lwz r3, 0x80(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x2c(r14)
    stw r17, 0x28(r14)
    beq lbl_800ED728
    lwz r3, 0x74(r1)
    lfs f1, lbl_8027A04C(r2)
    lfs f0, 0x0(r3)
    fmuls f0, f1, f0
    stfs f0, 0x10(r14)
    lfs f0, 0x4(r3)
    fmuls f0, f1, f0
    stfs f0, 0x14(r14)
    lfs f0, 0x8(r3)
    fmuls f0, f1, f0
    stfs f0, 0x18(r14)
    lfs f0, 0xe4(r1)
    fmuls f0, f1, f0
    stfs f0, 0x1c(r14)
    lfs f0, 0xe8(r1)
    fmuls f0, f1, f0
    stfs f0, 0x20(r14)
    lfs f0, 0xec(r1)
    fmuls f0, f1, f0
    stfs f0, 0x24(r14)
    b lbl_800ED740
lbl_800ED728:
    lwz r4, 0x74(r1)
    addi r3, r14, 0x10
    bl dJointSetCharacterNoMotionDirection
    addi r3, r14, 0x1c
    addi r4, r1, 0xe4
    bl dJointSetCharacterNoMotionDirection
lbl_800ED740:
    addi r18, r18, 0x4
    addi r15, r15, 0x1
lbl_800ED748:
    cmpw r15, r29
    blt lbl_800ED630
    stw r14, 0x6c(r30)
    b lbl_800EEB70
lbl_800ED758:
    mulli r25, r20, 0xb4
    slwi r0, r15, 2
    clrlwi r21, r4, 31
    add r20, r31, r0
    rlwinm r22, r4, 0, 30, 30
    rlwinm r23, r4, 0, 29, 29
    rlwinm r24, r16, 0, 25, 25
    rlwinm r26, r16, 0, 24, 24
    rlwinm r27, r16, 0, 23, 23
    b lbl_800ED8CC
lbl_800ED780:
    li r28, 0x0
    li r16, 0x0
lbl_800ED788:
    cmpwi r28, 0x1
    beq lbl_800ED7B8
    bge lbl_800ED7A0
    cmpwi r28, 0x0
    bge lbl_800ED7AC
    b lbl_800ED7CC
lbl_800ED7A0:
    cmpwi r28, 0x3
    bge lbl_800ED7CC
    b lbl_800ED7C4
lbl_800ED7AC:
    cmpwi r21, 0x0
    beq lbl_800ED8B4
    b lbl_800ED7CC
lbl_800ED7B8:
    cmpwi r22, 0x0
    beq lbl_800ED8B4
    b lbl_800ED7CC
lbl_800ED7C4:
    cmpwi r23, 0x0
    beq lbl_800ED8B4
lbl_800ED7CC:
    lwz r3, lbl_80277380(r13)
    bl fn_800EED30
    mr. r18, r3
    bne lbl_800ED7E4
    mr r3, r19
    b lbl_800EEB74
lbl_800ED7E4:
    cmpwi r24, 0x0
    beq lbl_800ED804
    lwz r3, 0x34(r20)
    addi r17, r25, 0x4
    lwz r3, 0x4(r3)
    lwz r0, 0x3c(r3)
    add r17, r0, r17
    b lbl_800ED840
lbl_800ED804:
    cmpwi r26, 0x0
    beq lbl_800ED824
    lwz r3, 0x34(r20)
    addi r17, r25, 0x14
    lwz r3, 0x4(r3)
    lwz r0, 0x3c(r3)
    add r17, r0, r17
    b lbl_800ED840
lbl_800ED824:
    cmpwi r27, 0x0
    beq lbl_800ED840
    lwz r3, 0x34(r20)
    addi r17, r25, 0x34
    lwz r3, 0x4(r3)
    lwz r0, 0x3c(r3)
    add r17, r0, r17
lbl_800ED840:
    mr r3, r18
    addi r4, r18, 0x4
    addi r5, r31, 0x58
    bl fn_800EED0C
    li r0, 0x4
    cmpwi r27, 0x0
    sth r0, 0x0(r18)
    add r0, r17, r16
    lwz r3, 0x80(r1)
    lwz r3, 0x0(r3)
    stw r3, 0x1c(r18)
    stw r0, 0x18(r18)
    beq lbl_800ED89C
    lwz r3, 0x74(r1)
    lfs f1, lbl_8027A04C(r2)
    lfsx f0, r3, r16
    fmuls f0, f1, f0
    stfs f0, 0x10(r18)
    lwz r3, 0x70(r1)
    lfs f0, 0x0(r3)
    fmuls f0, f1, f0
    stfs f0, 0x14(r18)
    b lbl_800ED8B4
lbl_800ED89C:
    lwz r3, 0x74(r1)
    lfsx f0, r3, r16
    stfs f0, 0x10(r18)
    lwz r3, 0x70(r1)
    lfs f0, 0x0(r3)
    stfs f0, 0x14(r18)
lbl_800ED8B4:
    addi r28, r28, 0x1
    addi r16, r16, 0x4
    cmpwi r28, 0x2
    ble lbl_800ED788
    addi r20, r20, 0x4
    addi r15, r15, 0x1
lbl_800ED8CC:
    cmpw r15, r29
    blt lbl_800ED780
    stw r18, 0x6c(r30)
    b lbl_800EEB70
    mr r3, r30
    mr r6, r19
    addi r4, r1, 0x80
    addi r5, r1, 0x7c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r0, r3
    lwz r3, lbl_80277380(r13)
    mr r19, r0
    bl fn_800EED30
    mr. r14, r3
    bne lbl_800ED910
    mr r3, r19
    b lbl_800EEB74
lbl_800ED910:
    addi r4, r14, 0x4
    addi r5, r31, 0x58
    bl fn_800EED0C
    li r3, 0x1
    lis r0, 0x4330
    sth r3, 0x0(r14)
    lfd f1, lbl_8027A058(r2)
    lwz r3, 0x80(r1)
    stw r0, 0x158(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x18(r14)
    lwz r0, 0x7c(r1)
    stw r0, 0x14(r14)
    lwz r0, 0x18(r14)
    lwz r3, 0x7c(r1)
    xoris r0, r0, 0x8000
    lfsu f3, 0x4(r19)
    stw r0, 0x15c(r1)
    lfs f2, 0x0(r3)
    lfd f0, 0x158(r1)
    fsubs f2, f3, f2
    fsubs f0, f0, f1
    fdivs f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x160(r1)
    lwz r0, 0x164(r1)
    stw r0, 0x10(r14)
    stw r14, 0x6c(r30)
    b lbl_800EEB70
    mr r3, r30
    mr r6, r19
    addi r4, r1, 0x80
    addi r5, r1, 0x7c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r0, r3
    lwz r3, lbl_80277380(r13)
    mr r19, r0
    bl fn_800EED30
    mr. r14, r3
    bne lbl_800ED9B8
    mr r3, r19
    b lbl_800EEB74
lbl_800ED9B8:
    addi r4, r14, 0x4
    addi r5, r31, 0x58
    bl fn_800EED0C
    li r3, 0x2
    lis r0, 0x4330
    sth r3, 0x0(r14)
    lfd f1, lbl_8027A058(r2)
    lwz r3, 0x80(r1)
    stw r0, 0x160(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x18(r14)
    lwz r0, 0x7c(r1)
    stw r0, 0x14(r14)
    lwz r0, 0x18(r14)
    lwz r3, 0x7c(r1)
    xoris r0, r0, 0x8000
    lfs f3, 0x0(r19)
    stw r0, 0x164(r1)
    addi r19, r19, 0x4
    lfs f2, 0x0(r3)
    lfd f0, 0x160(r1)
    fsubs f2, f3, f2
    fsubs f0, f0, f1
    fdivs f0, f2, f0
    stfs f0, 0x10(r14)
    stw r14, 0x6c(r30)
    b lbl_800EEB70
    mr r3, r30
    mr r6, r19
    addi r4, r1, 0x80
    addi r5, r1, 0x7c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r15, r3
    lwz r3, lbl_80277380(r13)
    bl fn_800EED30
    mr. r14, r3
    bne lbl_800EDA54
    addi r3, r15, 0x8
    b lbl_800EEB74
lbl_800EDA54:
    addi r4, r14, 0x4
    addi r5, r31, 0x58
    bl fn_800EED0C
    li r0, 0x3
    addi r19, r15, 0x8
    sth r0, 0x0(r14)
    lwz r3, 0x80(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x1c(r14)
    lwz r0, 0x7c(r1)
    stw r0, 0x18(r14)
    lwz r0, 0x0(r15)
    stw r0, 0x10(r14)
    lwz r0, 0x4(r15)
    stw r0, 0x14(r14)
    stw r14, 0x6c(r30)
    b lbl_800EEB70
    mr r3, r30
    mr r6, r19
    addi r4, r1, 0x80
    addi r5, r1, 0x7c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r15, r3
    lwz r3, lbl_80277380(r13)
    bl fn_800EED30
    mr. r14, r3
    bne lbl_800EDAC8
    addi r3, r15, 0x8
    b lbl_800EEB74
lbl_800EDAC8:
    addi r4, r14, 0x4
    addi r5, r31, 0x58
    bl fn_800EED0C
    li r0, 0x4
    addi r19, r15, 0x8
    sth r0, 0x0(r14)
    lwz r3, 0x80(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x1c(r14)
    lwz r0, 0x7c(r1)
    stw r0, 0x18(r14)
    lfs f0, 0x0(r15)
    stfs f0, 0x10(r14)
    lfs f0, 0x4(r15)
    stfs f0, 0x14(r14)
    stw r14, 0x6c(r30)
    b lbl_800EEB70
    mr r3, r30
    mr r6, r19
    addi r4, r1, 0x80
    addi r5, r1, 0x7c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x7c(r1)
    mr r15, r3
    lwz r19, 0x0(r4)
    cmpwi r19, 0x0
    bge lbl_800EDB40
    lwz r20, 0x54(r31)
    li r19, 0x0
    b lbl_800EDB44
lbl_800EDB40:
    addi r20, r19, 0x1
lbl_800EDB44:
    lwz r3, 0x0(r15)
    slwi r0, r19, 2
    lfd f26, lbl_8027A058(r2)
    add r17, r31, r0
    srwi r0, r3, 16
    clrlwi r14, r3, 16
    mulli r18, r0, 0xb4
    lis r22, 0x4330
    b lbl_800EDC44
lbl_800EDB68:
    lwz r3, 0x34(r17)
    li r4, 0x0
    lwz r3, 0x4(r3)
    lwz r3, 0x3c(r3)
    addi r0, r3, 0xb0
    lwzx r3, r18, r0
    b lbl_800EDB8C
lbl_800EDB84:
    lwz r3, 0x4(r3)
    addi r4, r4, 0x1
lbl_800EDB8C:
    cmpw r4, r14
    bge lbl_800EDB9C
    cmplwi r3, 0x0
    bne lbl_800EDB84
lbl_800EDB9C:
    cmplwi r3, 0x0
    bne lbl_800EDBAC
    li r0, 0x0
    stw r0, 0x1(r0)
lbl_800EDBAC:
    lwz r4, 0x8(r3)
    lwz r3, lbl_80277380(r13)
    lwz r4, 0x8(r4)
    lwz r23, 0x64(r4)
    bl fn_800EED30
    mr. r21, r3
    bne lbl_800EDBD0
    addi r3, r15, 0x8
    b lbl_800EEB74
lbl_800EDBD0:
    addi r4, r21, 0x4
    addi r5, r31, 0x58
    bl fn_800EED0C
    li r0, 0x2
    cmplwi r16, 0xd
    sth r0, 0x0(r21)
    lwz r3, 0x80(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x18(r21)
    bne lbl_800EDC04
    addi r0, r23, 0x4
    stw r0, 0x14(r21)
    b lbl_800EDC0C
lbl_800EDC04:
    addi r0, r23, 0x10
    stw r0, 0x14(r21)
lbl_800EDC0C:
    lwz r0, 0x18(r21)
    addi r17, r17, 0x4
    lwz r3, 0x14(r21)
    addi r19, r19, 0x1
    xoris r0, r0, 0x8000
    stw r22, 0x160(r1)
    lfs f2, 0x4(r15)
    stw r0, 0x164(r1)
    lfs f1, 0x0(r3)
    lfd f0, 0x160(r1)
    fsubs f1, f2, f1
    fsubs f0, f0, f26
    fdivs f0, f1, f0
    stfs f0, 0x10(r21)
lbl_800EDC44:
    cmpw r19, r20
    blt lbl_800EDB68
    stw r21, 0x6c(r30)
    addi r19, r15, 0x8
    b lbl_800EEB70
    mr r3, r30
    addi r4, r1, 0x80
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r5, 0x60(r31)
    mr r19, r3
    lwz r4, 0x80(r1)
    b lbl_800EDC9C
lbl_800EDC74:
    lwz r0, 0x0(r4)
    cmpw r14, r0
    bne lbl_800EDC98
    addi r3, r14, 0x4
    bl fn_800EEC18
    lwz r3, lbl_80277380(r13)
    mr r4, r14
    bl fn_800EEC08
    b lbl_800EEB70
lbl_800EDC98:
    lwz r5, 0x8(r5)
lbl_800EDC9C:
    lwz r14, 0x0(r5)
    cmplwi r14, 0x1
    bne lbl_800EDC74
    b lbl_800EEB70
    lwz r15, 0x60(r31)
    b lbl_800EDCCC
lbl_800EDCB4:
    addi r3, r14, 0x4
    bl fn_800EEC18
    lwz r3, lbl_80277380(r13)
    mr r4, r14
    bl fn_800EEC08
    lwz r15, 0x8(r15)
lbl_800EDCCC:
    lwz r14, 0x0(r15)
    cmplwi r14, 0x1
    bne lbl_800EDCB4
    addi r19, r19, 0x4
    b lbl_800EEB70
    mr r3, r30
    mr r6, r19
    addi r4, r1, 0x80
    addi r5, r1, 0x7c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x7c(r1)
    mr r5, r3
    lwz r15, 0x0(r3)
    mr r3, r30
    lwz r18, 0x0(r4)
    addi r4, r1, 0x6c
    addi r5, r5, 0x4
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r30
    addi r4, r1, 0x68
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r30
    addi r4, r1, 0x64
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r30
    addi r4, r1, 0x60
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r5, 0x68(r1)
    cmpwi r18, 0x0
    lwz r4, 0x64(r1)
    mr r19, r3
    lfs f2, lbl_8027A048(r2)
    lfs f1, 0x0(r5)
    lfs f0, 0x0(r4)
    fmuls f1, f2, f1
    fmuls f0, f2, f0
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x160(r1)
    stfd f0, 0x158(r1)
    lwz r21, 0x164(r1)
    lwz r4, 0x15c(r1)
    bge lbl_800EDD90
    lwz r20, 0x54(r31)
    li r18, 0x0
    b lbl_800EDD94
lbl_800EDD90:
    addi r20, r18, 0x1
lbl_800EDD94:
    mulli r3, r15, 0xb4
    slwi r0, r18, 2
    subf r17, r21, r4
    add r16, r31, r0
    addi r15, r3, 0x74
    b lbl_800EDEE8
lbl_800EDDAC:
    lwz r3, lbl_80277380(r13)
    bl fn_800EED30
    mr. r14, r3
    bne lbl_800EDDC4
    mr r3, r19
    b lbl_800EEB74
lbl_800EDDC4:
    addi r4, r14, 0x4
    addi r5, r31, 0x58
    bl fn_800EED0C
    li r0, 0x7
    addi r3, r14, 0x10
    sth r0, 0x0(r14)
    lwz r4, 0x80(r1)
    lwz r0, 0x0(r4)
    stw r0, 0x30(r14)
    lwz r4, 0x34(r16)
    lwz r4, 0x4(r4)
    lwz r0, 0x3c(r4)
    add r0, r0, r15
    stw r0, 0x2c(r14)
    lwz r4, 0x6c(r1)
    bl dJointSetCharacterNoMotionDirection
    lwz r4, 0x2c(r14)
    addi r3, r1, 0xd8
    bl fn_800EEBEC
    addi r3, r1, 0xcc
    addi r4, r14, 0x10
    addi r5, r1, 0xd8
    bl fn_8007A788
    addi r3, r1, 0xcc
    bl PSVECMag
    stfs f1, 0x1c(r14)
    lfs f1, 0xcc(r1)
    lfs f2, 0xd4(r1)
    bl MATH_atan2
    stw r3, 0x20(r14)
    bl HSD_Rand
    clrlwi r0, r3, 16
    cmpwi r21, 0x0
    mullw r0, r17, r0
    srawi r0, r0, 16
    addze r0, r0
    add r0, r21, r0
    stw r0, 0x24(r14)
    bne lbl_800EDE84
    lwz r3, 0x60(r1)
    lfs f1, lbl_8027A048(r2)
    lfs f0, 0x0(r3)
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x160(r1)
    lwz r0, 0x164(r1)
    stw r0, 0x28(r14)
    b lbl_800EDEE0
lbl_800EDE84:
    lwz r4, 0x24(r14)
    lis r3, 0x4330
    xoris r0, r21, 0x8000
    lwz r5, 0x60(r1)
    xoris r4, r4, 0x8000
    stw r3, 0x160(r1)
    lfd f2, lbl_8027A058(r2)
    stw r4, 0x164(r1)
    lfs f3, 0x0(r5)
    lfd f0, 0x160(r1)
    stw r0, 0x15c(r1)
    fsubs f1, f0, f2
    lfs f4, lbl_8027A048(r2)
    stw r3, 0x158(r1)
    lfd f0, 0x158(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    fmuls f0, f3, f0
    fmuls f0, f4, f0
    fctiwz f0, f0
    stfd f0, 0x168(r1)
    lwz r0, 0x16c(r1)
    stw r0, 0x28(r14)
lbl_800EDEE0:
    addi r16, r16, 0x4
    addi r18, r18, 0x1
lbl_800EDEE8:
    cmpw r18, r20
    blt lbl_800EDDAC
    stw r14, 0x6c(r30)
    b lbl_800EEB70
    mr r3, r30
    mr r6, r19
    addi r4, r1, 0x80
    addi r5, r1, 0x7c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    lwz r4, 0x7c(r1)
    lwz r0, 0x0(r3)
    mr r3, r30
    lwz r14, 0x0(r4)
    addi r4, r1, 0x5c
    lwz r16, 0x4(r5)
    srwi r18, r0, 16
    clrlwi r26, r0, 16
    addi r5, r5, 0x8
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r30
    addi r4, r1, 0x58
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r30
    addi r4, r1, 0x54
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    cmpwi r14, 0x0
    mr r19, r3
    bge lbl_800EDF70
    lwz r28, 0x54(r31)
    li r14, 0x0
    b lbl_800EDF74
lbl_800EDF70:
    addi r28, r14, 0x1
lbl_800EDF74:
    mulli r24, r18, 0xb4
    slwi r0, r14, 2
    clrlwi r20, r16, 31
    add r18, r31, r0
    rlwinm r21, r16, 0, 30, 30
    rlwinm r22, r16, 0, 29, 29
    rlwinm r23, r26, 0, 25, 25
    rlwinm r25, r26, 0, 24, 24
    rlwinm r26, r26, 0, 23, 23
    b lbl_800EE148
lbl_800EDF9C:
    li r27, 0x0
    li r16, 0x0
lbl_800EDFA4:
    cmpwi r27, 0x1
    beq lbl_800EDFD4
    bge lbl_800EDFBC
    cmpwi r27, 0x0
    bge lbl_800EDFC8
    b lbl_800EDFE8
lbl_800EDFBC:
    cmpwi r27, 0x3
    bge lbl_800EDFE8
    b lbl_800EDFE0
lbl_800EDFC8:
    cmpwi r20, 0x0
    beq lbl_800EE130
    b lbl_800EDFE8
lbl_800EDFD4:
    cmpwi r21, 0x0
    beq lbl_800EE130
    b lbl_800EDFE8
lbl_800EDFE0:
    cmpwi r22, 0x0
    beq lbl_800EE130
lbl_800EDFE8:
    lwz r3, lbl_80277380(r13)
    bl fn_800EED30
    mr. r17, r3
    bne lbl_800EE000
    mr r3, r19
    b lbl_800EEB74
lbl_800EE000:
    cmpwi r23, 0x0
    beq lbl_800EE020
    lwz r3, 0x34(r18)
    addi r15, r24, 0x4
    lwz r3, 0x4(r3)
    lwz r0, 0x3c(r3)
    add r15, r0, r15
    b lbl_800EE05C
lbl_800EE020:
    cmpwi r25, 0x0
    beq lbl_800EE040
    lwz r3, 0x34(r18)
    addi r15, r24, 0x14
    lwz r3, 0x4(r3)
    lwz r0, 0x3c(r3)
    add r15, r0, r15
    b lbl_800EE05C
lbl_800EE040:
    cmpwi r26, 0x0
    beq lbl_800EE05C
    lwz r3, 0x34(r18)
    addi r15, r24, 0x34
    lwz r3, 0x4(r3)
    lwz r0, 0x3c(r3)
    add r15, r0, r15
lbl_800EE05C:
    mr r3, r17
    addi r4, r17, 0x4
    addi r5, r31, 0x58
    bl fn_800EED0C
    li r3, 0x4
    add r0, r15, r16
    sth r3, 0x0(r17)
    lwz r3, 0x80(r1)
    lwz r3, 0x0(r3)
    stw r3, 0x1c(r17)
    stw r0, 0x18(r17)
    lwz r3, 0x5c(r1)
    lfs f26, 0x0(r3)
    bl HSD_Rand
    xoris r4, r3, 0x8000
    lis r0, 0x4330
    lwz r3, 0x58(r1)
    stw r4, 0x16c(r1)
    lfs f0, 0x0(r3)
    stw r0, 0x168(r1)
    lfd f3, lbl_8027A058(r2)
    fsubs f2, f0, f26
    lfd f0, 0x168(r1)
    lfs f1, lbl_8027A088(r2)
    fsubs f3, f0, f3
    lfs f0, lbl_8027A044(r2)
    fmuls f2, f2, f3
    fdivs f1, f2, f1
    fadds f1, f26, f1
    stfs f1, 0x10(r17)
    lwz r3, 0x5c(r1)
    lfs f1, 0x0(r3)
    fcmpu cr0, f0, f1
    bne lbl_800EE0F4
    lwz r3, 0x54(r1)
    lfs f0, 0x0(r3)
    stfs f0, 0x14(r17)
    b lbl_800EE10C
lbl_800EE0F4:
    lfs f0, 0x10(r17)
    lwz r3, 0x54(r1)
    fdivs f0, f0, f1
    lfs f1, 0x0(r3)
    fmuls f0, f1, f0
    stfs f0, 0x14(r17)
lbl_800EE10C:
    cmpwi r26, 0x0
    beq lbl_800EE130
    lfs f1, lbl_8027A04C(r2)
    lfs f0, 0x10(r17)
    fmuls f0, f1, f0
    stfs f0, 0x10(r17)
    lfs f0, 0x14(r17)
    fmuls f0, f1, f0
    stfs f0, 0x14(r17)
lbl_800EE130:
    addi r27, r27, 0x1
    addi r16, r16, 0x4
    cmpwi r27, 0x2
    ble lbl_800EDFA4
    addi r18, r18, 0x4
    addi r14, r14, 0x1
lbl_800EE148:
    cmpw r14, r28
    blt lbl_800EDF9C
    stw r17, 0x6c(r30)
    b lbl_800EEB70
    mr r3, r30
    mr r6, r19
    addi r4, r1, 0x80
    addi r5, r1, 0x7c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x7c(r1)
    mr r5, r3
    lwz r14, 0x0(r3)
    mr r3, r30
    lwz r17, 0x0(r4)
    addi r4, r1, 0x50
    addi r5, r5, 0x4
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r30
    addi r4, r1, 0x4c
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r30
    addi r4, r1, 0x48
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    cmpwi r17, 0x0
    mr r15, r3
    bge lbl_800EE1C4
    lwz r18, 0x54(r31)
    li r17, 0x0
    b lbl_800EE1C8
lbl_800EE1C4:
    addi r18, r17, 0x1
lbl_800EE1C8:
    mulli r3, r14, 0xb4
    slwi r0, r17, 2
    lfd f30, lbl_8027A058(r2)
    lis r19, 0x4330
    lfs f29, lbl_8027A088(r2)
    add r16, r31, r0
    lfs f26, lbl_8027A044(r2)
    addi r14, r3, 0x74
    b lbl_800EE338
lbl_800EE1EC:
    lwz r3, lbl_80277380(r13)
    bl fn_800EED30
    mr. r20, r3
    bne lbl_800EE204
    addi r3, r15, 0x10
    b lbl_800EEB74
lbl_800EE204:
    addi r4, r20, 0x4
    addi r5, r31, 0x58
    bl fn_800EED0C
    li r0, 0x8
    sth r0, 0x0(r20)
    lwz r3, 0x80(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x2c(r20)
    lwz r3, 0x34(r16)
    lwz r3, 0x4(r3)
    lwz r0, 0x3c(r3)
    add r0, r0, r14
    stw r0, 0x28(r20)
    lfs f27, 0x0(r15)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lfs f0, 0x4(r15)
    stw r0, 0x16c(r1)
    fsubs f0, f0, f27
    lfs f28, 0x8(r15)
    stw r19, 0x168(r1)
    lfd f1, 0x168(r1)
    fsubs f1, f1, f30
    fmuls f0, f0, f1
    fdivs f0, f0, f29
    fadds f25, f27, f0
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lfs f0, 0xc(r15)
    stw r0, 0x164(r1)
    fmr f1, f25
    fsubs f0, f0, f28
    addi r3, r1, 0xc0
    stw r19, 0x160(r1)
    lfd f2, 0x160(r1)
    fsubs f2, f2, f30
    fmuls f0, f0, f2
    fdivs f0, f0, f29
    fadds f2, f28, f0
    bl fn_801102D4
    lwz r3, 0x50(r1)
    lfs f27, 0x0(r3)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lwz r4, 0x4c(r1)
    stw r0, 0x15c(r1)
    addi r3, r20, 0x10
    lfs f0, 0x0(r4)
    addi r4, r1, 0xc0
    stw r19, 0x158(r1)
    fsubs f0, f0, f27
    lfd f1, 0x158(r1)
    fsubs f1, f1, f30
    fmuls f0, f0, f1
    fdivs f0, f0, f29
    fadds f25, f27, f0
    fmr f1, f25
    bl fn_8007A7F4
    lwz r3, 0x50(r1)
    lfs f0, 0x0(r3)
    fcmpu cr0, f26, f0
    bne lbl_800EE314
    lwz r5, 0x48(r1)
    addi r3, r20, 0x1c
    addi r4, r1, 0xc0
    lfs f1, 0x0(r5)
    bl fn_8007A7F4
    b lbl_800EE330
lbl_800EE314:
    fdivs f0, f25, f0
    lwz r5, 0x48(r1)
    addi r3, r20, 0x1c
    addi r4, r1, 0xc0
    lfs f1, 0x0(r5)
    fmuls f1, f1, f0
    bl fn_8007A7F4
lbl_800EE330:
    addi r16, r16, 0x4
    addi r17, r17, 0x1
lbl_800EE338:
    cmpw r17, r18
    blt lbl_800EE1EC
    stw r20, 0x6c(r30)
    addi r19, r15, 0x10
    b lbl_800EEB70
    mr r3, r30
    mr r6, r19
    addi r4, r1, 0x80
    addi r5, r1, 0x7c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x7c(r1)
    mr r5, r3
    lwz r14, 0x0(r3)
    mr r3, r30
    lwz r15, 0x0(r4)
    addi r4, r1, 0x44
    addi r5, r5, 0x4
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r30
    addi r4, r1, 0x40
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r30
    addi r4, r1, 0x3c
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r30
    addi r4, r1, 0x38
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x38(r1)
    mr r19, r3
    addi r3, r1, 0xb4
    bl fn_80021C8C
    cmpwi r15, 0x0
    bge lbl_800EE3D4
    lwz r16, 0x54(r31)
    li r15, 0x0
    b lbl_800EE3D8
lbl_800EE3D4:
    addi r16, r15, 0x1
lbl_800EE3D8:
    mulli r3, r14, 0xb4
    slwi r0, r15, 2
    lfd f28, lbl_8027A058(r2)
    lis r18, 0x4330
    lfs f27, lbl_8027A088(r2)
    add r14, r31, r0
    lfs f26, lbl_8027A044(r2)
    addi r20, r3, 0x74
    b lbl_800EE4DC
lbl_800EE3FC:
    lwz r3, lbl_80277380(r13)
    bl fn_800EED30
    mr. r17, r3
    bne lbl_800EE414
    mr r3, r19
    b lbl_800EEB74
lbl_800EE414:
    addi r4, r17, 0x4
    addi r5, r31, 0x58
    bl fn_800EED0C
    li r0, 0x8
    sth r0, 0x0(r17)
    lwz r3, 0x80(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x2c(r17)
    lwz r3, 0x34(r14)
    lwz r3, 0x4(r3)
    lwz r0, 0x3c(r3)
    add r0, r0, r20
    stw r0, 0x28(r17)
    lwz r3, 0x44(r1)
    lfs f29, 0x0(r3)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lwz r4, 0x40(r1)
    stw r0, 0x16c(r1)
    addi r3, r17, 0x10
    lfs f0, 0x0(r4)
    addi r4, r1, 0xb4
    stw r18, 0x168(r1)
    fsubs f0, f0, f29
    lfd f1, 0x168(r1)
    fsubs f1, f1, f28
    fmuls f0, f0, f1
    fdivs f0, f0, f27
    fadds f25, f29, f0
    fmr f1, f25
    bl fn_8007A7F4
    lwz r3, 0x44(r1)
    lfs f0, 0x0(r3)
    fcmpu cr0, f26, f0
    bne lbl_800EE4B8
    lwz r5, 0x3c(r1)
    addi r3, r17, 0x1c
    addi r4, r1, 0xb4
    lfs f1, 0x0(r5)
    bl fn_8007A7F4
    b lbl_800EE4D4
lbl_800EE4B8:
    fdivs f0, f25, f0
    lwz r5, 0x3c(r1)
    addi r3, r17, 0x1c
    addi r4, r1, 0xb4
    lfs f1, 0x0(r5)
    fmuls f1, f1, f0
    bl fn_8007A7F4
lbl_800EE4D4:
    addi r14, r14, 0x4
    addi r15, r15, 0x1
lbl_800EE4DC:
    cmpw r15, r16
    blt lbl_800EE3FC
    stw r17, 0x6c(r30)
    b lbl_800EEB70
    mr r3, r30
    mr r6, r19
    addi r4, r1, 0x80
    addi r5, r1, 0x7c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x7c(r1)
    mr r5, r3
    lwz r14, 0x0(r3)
    mr r3, r30
    lwz r17, 0x0(r4)
    addi r4, r1, 0x34
    addi r5, r5, 0x4
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r30
    addi r4, r1, 0x30
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r30
    addi r4, r1, 0x2c
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r30
    addi r4, r1, 0x28
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x28(r1)
    mr r15, r3
    addi r3, r1, 0x124
    bl fn_8010FDEC
    cmpwi r17, 0x0
    bge lbl_800EE574
    lwz r18, 0x54(r31)
    li r17, 0x0
    b lbl_800EE578
lbl_800EE574:
    addi r18, r17, 0x1
lbl_800EE578:
    mulli r3, r14, 0xb4
    slwi r0, r17, 2
    lfd f29, lbl_8027A058(r2)
    lis r19, 0x4330
    lfd f30, lbl_8027A090(r2)
    add r16, r31, r0
    lfd f31, lbl_8027A098(r2)
    addi r14, r3, 0x74
    lfs f27, lbl_8027A088(r2)
    lfs f28, lbl_8027A044(r2)
    b lbl_800EE6F4
lbl_800EE5A4:
    lwz r3, lbl_80277380(r13)
    bl fn_800EED30
    mr. r20, r3
    bne lbl_800EE5BC
    addi r3, r15, 0x8
    b lbl_800EEB74
lbl_800EE5BC:
    addi r4, r20, 0x4
    addi r5, r31, 0x58
    bl fn_800EED0C
    li r0, 0x8
    sth r0, 0x0(r20)
    lwz r3, 0x80(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x2c(r20)
    lwz r3, 0x34(r16)
    lwz r3, 0x4(r3)
    lwz r0, 0x3c(r3)
    add r0, r0, r14
    stw r0, 0x28(r20)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r19, 0x168(r1)
    lfs f25, 0x0(r15)
    stw r0, 0x16c(r1)
    lfd f0, 0x168(r1)
    fsub f0, f0, f29
    fmul f0, f30, f0
    fdiv f0, f0, f31
    frsp f26, f0
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lfs f0, 0x4(r15)
    stw r0, 0x164(r1)
    fmr f2, f26
    fsubs f0, f0, f25
    addi r3, r1, 0xa8
    stw r19, 0x160(r1)
    lfd f1, 0x160(r1)
    fsubs f1, f1, f29
    fmuls f0, f0, f1
    fdivs f0, f0, f27
    fadds f1, f25, f0
    bl fn_801102D4
    addi r4, r1, 0xa8
    addi r3, r1, 0x124
    mr r5, r4
    bl PSMTXMultVecSR
    lwz r3, 0x34(r1)
    lfs f25, 0x0(r3)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lwz r4, 0x30(r1)
    stw r0, 0x15c(r1)
    addi r3, r20, 0x10
    lfs f0, 0x0(r4)
    addi r4, r1, 0xa8
    stw r19, 0x158(r1)
    fsubs f0, f0, f25
    lfd f1, 0x158(r1)
    fsubs f1, f1, f29
    fmuls f0, f0, f1
    fdivs f0, f0, f27
    fadds f25, f25, f0
    fmr f1, f25
    bl fn_8007A7F4
    lwz r3, 0x34(r1)
    lfs f0, 0x0(r3)
    fcmpu cr0, f28, f0
    bne lbl_800EE6D0
    lwz r5, 0x2c(r1)
    addi r3, r20, 0x1c
    addi r4, r1, 0xa8
    lfs f1, 0x0(r5)
    bl fn_8007A7F4
    b lbl_800EE6EC
lbl_800EE6D0:
    fdivs f0, f25, f0
    lwz r5, 0x2c(r1)
    addi r3, r20, 0x1c
    addi r4, r1, 0xa8
    lfs f1, 0x0(r5)
    fmuls f1, f1, f0
    bl fn_8007A7F4
lbl_800EE6EC:
    addi r16, r16, 0x4
    addi r17, r17, 0x1
lbl_800EE6F4:
    cmpw r17, r18
    blt lbl_800EE5A4
    stw r20, 0x6c(r30)
    addi r19, r15, 0x8
    b lbl_800EEB70
    mr r3, r30
    mr r6, r19
    addi r4, r1, 0x80
    addi r5, r1, 0x7c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x7c(r1)
    mr r5, r3
    lwz r16, 0x0(r3)
    mr r3, r30
    lwz r14, 0x0(r4)
    addi r4, r1, 0x24
    addi r5, r5, 0x4
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r30
    addi r4, r1, 0x20
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r30
    addi r4, r1, 0x1c
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r30
    addi r4, r1, 0x18
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r30
    addi r4, r1, 0x14
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r30
    addi r4, r1, 0x10
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x18(r1)
    mr r18, r3
    addi r3, r1, 0x9c
    bl fn_80021C8C
    cmpwi r14, 0x0
    bge lbl_800EE7B0
    lwz r21, 0x54(r31)
    li r14, 0x0
    b lbl_800EE7B4
lbl_800EE7B0:
    addi r21, r14, 0x1
lbl_800EE7B4:
    mulli r3, r16, 0xb4
    slwi r0, r14, 2
    lfd f31, lbl_8027A058(r2)
    addi r20, r18, 0x8
    lfs f30, lbl_8027A088(r2)
    add r19, r31, r0
    lfs f29, lbl_8027A044(r2)
    addi r17, r3, 0x74
    lis r16, 0x4330
    b lbl_800EE908
lbl_800EE7DC:
    lwz r3, lbl_80277380(r13)
    bl fn_800EED30
    mr. r15, r3
    bne lbl_800EE7F4
    addi r3, r18, 0xc
    b lbl_800EEB74
lbl_800EE7F4:
    addi r4, r15, 0x4
    addi r5, r31, 0x58
    bl fn_800EED0C
    li r0, 0x9
    sth r0, 0x0(r15)
    lwz r3, 0x80(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x44(r15)
    lwz r3, 0x34(r19)
    lwz r3, 0x4(r3)
    lwz r0, 0x3c(r3)
    add r0, r0, r17
    stw r0, 0x40(r15)
    lwz r3, 0x24(r1)
    lfs f25, 0x0(r3)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lwz r4, 0x20(r1)
    stw r0, 0x16c(r1)
    addi r3, r15, 0x28
    lfs f0, 0x0(r4)
    addi r4, r1, 0x9c
    stw r16, 0x168(r1)
    fsubs f0, f0, f25
    lfd f1, 0x168(r1)
    fsubs f1, f1, f31
    fmuls f0, f0, f1
    fdivs f0, f0, f30
    fadds f25, f25, f0
    fmr f1, f25
    bl fn_8007A7F4
    lwz r3, 0x24(r1)
    lfs f0, 0x0(r3)
    fcmpu cr0, f29, f0
    bne lbl_800EE898
    lwz r5, 0x1c(r1)
    addi r3, r15, 0x34
    addi r4, r1, 0x9c
    lfs f1, 0x0(r5)
    bl fn_8007A7F4
    b lbl_800EE8B4
lbl_800EE898:
    fdivs f0, f25, f0
    lwz r5, 0x1c(r1)
    addi r3, r15, 0x34
    addi r4, r1, 0x9c
    lfs f1, 0x0(r5)
    fmuls f1, f1, f0
    bl fn_8007A7F4
lbl_800EE8B4:
    stw r30, 0x10(r15)
    lwz r3, 0x14(r1)
    lfs f0, 0x0(r3)
    stfs f0, 0x18(r15)
    lwz r3, 0x10(r1)
    lfs f0, 0x0(r3)
    stfs f0, 0x1c(r15)
    lfs f0, 0x0(r18)
    stfs f0, 0x20(r15)
    lfs f0, 0x4(r18)
    stfs f0, 0x24(r15)
    lwz r0, 0x8(r18)
    cmplwi r0, 0x0
    beq lbl_800EE8F8
    add r0, r20, r0
    stw r0, 0x14(r15)
    b lbl_800EE900
lbl_800EE8F8:
    li r0, 0x0
    stw r0, 0x14(r15)
lbl_800EE900:
    addi r19, r19, 0x4
    addi r14, r14, 0x1
lbl_800EE908:
    cmpw r14, r21
    blt lbl_800EE7DC
    stw r15, 0x6c(r30)
    addi r19, r18, 0xc
    b lbl_800EEB70
    mr r3, r30
    mr r6, r19
    addi r4, r1, 0x80
    addi r5, r1, 0x7c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x7c(r1)
    mr r5, r3
    mr r3, r30
    lwz r15, 0x0(r4)
    addi r4, r1, 0xc
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
    mr r3, r30
    addi r4, r1, 0x8
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    cmpwi r15, 0x0
    mr r19, r3
    bge lbl_800EE970
    lwz r17, 0x54(r31)
    li r15, 0x0
    b lbl_800EE974
lbl_800EE970:
    addi r17, r15, 0x1
lbl_800EE974:
    slwi r0, r15, 2
    lfd f29, lbl_8027A058(r2)
    add r14, r31, r0
    lis r20, 0x4330
    b lbl_800EEAC0
lbl_800EE988:
    lwz r3, lbl_80277380(r13)
    bl fn_800EED30
    mr. r18, r3
    bne lbl_800EE9A0
    mr r3, r19
    b lbl_800EEB74
lbl_800EE9A0:
    addi r4, r18, 0x4
    addi r5, r31, 0x58
    bl fn_800EED0C
    li r0, 0x0
    cmpwi r16, 0x18
    sth r0, 0x0(r18)
    lwz r3, 0x80(r1)
    lwz r0, 0x0(r3)
    stw r0, 0x20(r18)
    beq lbl_800EEA1C
    bge lbl_800EE9D8
    cmpwi r16, 0x17
    bge lbl_800EE9E4
    b lbl_800EEA94
lbl_800EE9D8:
    cmpwi r16, 0x1a
    bge lbl_800EEA94
    b lbl_800EEA54
lbl_800EE9E4:
    lwz r4, 0xc(r1)
    addi r3, r1, 0x90
    lwz r5, 0x34(r14)
    lwz r0, 0x0(r4)
    lwz r5, 0x4(r5)
    mulli r4, r0, 0xb4
    lwz r5, 0x3c(r5)
    addi r0, r4, 0x4
    add r0, r5, r0
    stw r0, 0x1c(r18)
    lwz r4, 0x8(r1)
    lwz r5, 0x1c(r18)
    bl fn_8007A788
    b lbl_800EEA94
lbl_800EEA1C:
    lwz r4, 0xc(r1)
    addi r3, r1, 0x90
    lwz r5, 0x34(r14)
    lwz r0, 0x0(r4)
    lwz r5, 0x4(r5)
    mulli r4, r0, 0xb4
    lwz r5, 0x3c(r5)
    addi r0, r4, 0x14
    add r0, r5, r0
    stw r0, 0x1c(r18)
    lwz r4, 0x8(r1)
    lwz r5, 0x1c(r18)
    bl fn_8007A788
    b lbl_800EEA94
lbl_800EEA54:
    lwz r4, 0xc(r1)
    addi r3, r1, 0x90
    lwz r5, 0x34(r14)
    lwz r0, 0x0(r4)
    lwz r5, 0x4(r5)
    mulli r4, r0, 0xb4
    lwz r5, 0x3c(r5)
    addi r0, r4, 0x34
    add r0, r5, r0
    stw r0, 0x1c(r18)
    lwz r4, 0x8(r1)
    bl fn_800EEBC0
    addi r3, r1, 0x90
    lwz r5, 0x1c(r18)
    mr r4, r3
    bl fn_8007A788
lbl_800EEA94:
    lwz r0, 0x20(r18)
    addi r3, r18, 0x10
    stw r20, 0x168(r1)
    addi r4, r1, 0x90
    xoris r0, r0, 0x8000
    stw r0, 0x16c(r1)
    lfd f0, 0x168(r1)
    fsubs f1, f0, f29
    bl fn_800EEC2C
    addi r14, r14, 0x4
    addi r15, r15, 0x1
lbl_800EEAC0:
    cmpw r15, r17
    blt lbl_800EE988
    stw r18, 0x6c(r30)
    b lbl_800EEB70
    mr r3, r30
    mr r6, r19
    addi r4, r1, 0x80
    addi r5, r1, 0x7c
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r0, r3
    lwz r3, lbl_80277380(r13)
    mr r19, r0
    bl fn_800EED30
    mr. r14, r3
    bne lbl_800EEB04
    addi r3, r19, 0xc
    b lbl_800EEB74
lbl_800EEB04:
    addi r4, r14, 0x4
    addi r5, r31, 0x58
    bl fn_800EED0C
    li r0, 0x0
    mr r4, r19
    sth r0, 0x0(r14)
    addi r3, r1, 0x84
    lwz r5, 0x80(r1)
    lwz r0, 0x0(r5)
    stw r0, 0x20(r14)
    lwz r0, 0x7c(r1)
    stw r0, 0x1c(r14)
    lwz r5, 0x1c(r14)
    bl fn_8007A788
    lwz r4, 0x20(r14)
    lis r0, 0x4330
    stw r0, 0x168(r1)
    addi r3, r14, 0x10
    xoris r0, r4, 0x8000
    lfd f1, lbl_8027A058(r2)
    stw r0, 0x16c(r1)
    addi r4, r1, 0x84
    lfd f0, 0x168(r1)
    fsubs f1, f0, f1
    bl fn_800EEC2C
    stw r14, 0x6c(r30)
    addi r19, r19, 0xc
lbl_800EEB70:
    mr r3, r19
lbl_800EEB74:
    psq_l f31, 0x228(r1), 0, 0
    lfd f31, 0x220(r1)
    psq_l f30, 0x218(r1), 0, 0
    lfd f30, 0x210(r1)
    psq_l f29, 0x208(r1), 0, 0
    lfd f29, 0x200(r1)
    psq_l f28, 0x1f8(r1), 0, 0
    lfd f28, 0x1f0(r1)
    psq_l f27, 0x1e8(r1), 0, 0
    lfd f27, 0x1e0(r1)
    psq_l f26, 0x1d8(r1), 0, 0
    lfd f26, 0x1d0(r1)
    psq_l f25, 0x1c8(r1), 0, 0
    lfd f25, 0x1c0(r1)
    lmw r14, 0x178(r1)
    lwz r0, 0x234(r1)
    mtlr r0
    addi r1, r1, 0x230
    blr
}

asm void fn_800EEBC0() {
    nofralloc
    lfs f1, lbl_8027A04C(r2)
    lfs f0, 0x0(r4)
    fmuls f0, f1, f0
    stfs f0, 0x0(r3)
    lfs f0, 0x4(r4)
    fmuls f0, f1, f0
    stfs f0, 0x4(r3)
    lfs f0, 0x8(r4)
    fmuls f0, f1, f0
    stfs f0, 0x8(r3)
    blr
}

asm void fn_800EEBEC() {
    nofralloc
    lfs f0, 0xc(r4)
    stfs f0, 0x0(r3)
    lfs f0, 0x1c(r4)
    stfs f0, 0x4(r3)
    lfs f0, 0x2c(r4)
    stfs f0, 0x8(r3)
    blr
}

asm void fn_800EEC08() {
    nofralloc
    lwz r0, 0x0(r3)
    stwu r0, -0x4(r4)
    stw r4, 0x0(r3)
    blr
}

asm void fn_800EEC18() {
    nofralloc
    lwz r4, 0x4(r3)
    lwz r3, 0x8(r3)
    stw r3, 0x8(r4)
    stw r4, 0x4(r3)
    blr
}

asm void fn_800EEC2C() {
    nofralloc
    lfs f2, lbl_8027A068(r2)
    lfs f0, 0x0(r4)
    fdivs f1, f2, f1
    fmuls f0, f0, f1
    stfs f0, 0x0(r3)
    lfs f0, 0x4(r4)
    fmuls f0, f0, f1
    stfs f0, 0x4(r3)
    lfs f0, 0x8(r4)
    fmuls f0, f0, f1
    stfs f0, 0x8(r3)
    blr
}

asm void fn_800EEC5C() {
    nofralloc
    lfs f2, lbl_8027A068(r2)
    lfs f0, 0x0(r4)
    fdivs f1, f2, f1
    fmuls f0, f0, f1
    stfs f0, 0x0(r3)
    lfs f0, 0x4(r4)
    fmuls f0, f0, f1
    stfs f0, 0x4(r3)
    lfs f0, 0x8(r4)
    fmuls f0, f0, f1
    stfs f0, 0x8(r3)
    lfs f0, 0xc(r4)
    fmuls f0, f0, f1
    stfs f0, 0xc(r3)
    blr
}

asm void fn_800EEC98() {
    nofralloc
    stwu r1, -0x30(r1)
    lis r5, 0x4330
    lfd f1, lbl_8027A060(r2)
    lbz r0, 0x0(r4)
    stw r5, 0x8(r1)
    stw r0, 0xc(r1)
    lfd f0, 0x8(r1)
    stw r5, 0x10(r1)
    fsubs f0, f0, f1
    stw r5, 0x18(r1)
    stfs f0, 0x0(r3)
    lbz r0, 0x1(r4)
    stw r5, 0x20(r1)
    stw r0, 0x14(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f1
    stfs f0, 0x4(r3)
    lbz r0, 0x2(r4)
    stw r0, 0x1c(r1)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f1
    stfs f0, 0x8(r3)
    lbz r0, 0x3(r4)
    stw r0, 0x24(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f1
    stfs f0, 0xc(r3)
    addi r1, r1, 0x30
    blr
}

asm void fn_800EED0C() {
    nofralloc
    lwz r6, 0x8(r5)
    stw r4, 0x4(r6)
    stw r3, 0x0(r4)
    mr r3, r4
    stw r5, 0x4(r4)
    lwz r0, 0x8(r5)
    stw r0, 0x8(r4)
    stw r4, 0x8(r5)
    blr
}

asm void fn_800EED30() {
    nofralloc
    lwz r4, 0x0(r3)
    cmplwi r4, 0x0
    bne lbl_800EED44
    li r3, 0x0
    blr
lbl_800EED44:
    lwz r0, 0x0(r4)
    stw r0, 0x0(r3)
    addi r3, r4, 0x4
    blr
}

asm void fn_800EED54() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    mr r30, r3
    stw r29, 0x24(r1)
    stw r28, 0x20(r1)
    mr r28, r4
    lwz r0, 0x0(r5)
    extrwi r31, r0, 8, 8
    cmpwi r31, 0x4
    beq lbl_800EF0E4
    bge lbl_800EEDA0
    cmpwi r31, 0x3
    bge lbl_800EEF04
    cmpwi r31, 0x0
    bge lbl_800EEDAC
    b lbl_800EF1EC
lbl_800EEDA0:
    cmpwi r31, 0x6
    bge lbl_800EF1EC
    b lbl_800EF168
lbl_800EEDAC:
    mr r3, r28
    mr r6, r5
    addi r4, r1, 0x10
    addi r5, r1, 0xc
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r5, r3
    mr r3, r28
    lwz r29, 0x0(r4)
    addi r4, r1, 0x8
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    cmpwi r29, 0x0
    mr r5, r3
    bge lbl_800EEDF0
    lwz r4, 0x54(r30)
    li r29, 0x0
    b lbl_800EEDF4
lbl_800EEDF0:
    addi r4, r29, 0x1
lbl_800EEDF4:
    slwi r3, r29, 2
    subf r0, r29, r4
    add r3, r30, r3
    mtctr r0
    cmpw r29, r4
    bge lbl_800EF1EC
lbl_800EEE0C:
    cmplwi r31, 0x0
    bne lbl_800EEE54
    lwz r4, 0xc(r1)
    lwz r6, 0x34(r3)
    lwz r0, 0x0(r4)
    lwz r6, 0x4(r6)
    mulli r4, r0, 0xb4
    lwz r7, 0x8(r1)
    lwz r0, 0x3c(r6)
    lfs f0, 0x0(r7)
    addi r4, r4, 0x4
    add r4, r0, r4
    stfs f0, 0x0(r4)
    lfs f0, 0x4(r7)
    stfs f0, 0x4(r4)
    lfs f0, 0x8(r7)
    stfs f0, 0x8(r4)
    b lbl_800EEEF8
lbl_800EEE54:
    cmplwi r31, 0x1
    bne lbl_800EEE9C
    lwz r4, 0xc(r1)
    lwz r6, 0x34(r3)
    lwz r0, 0x0(r4)
    lwz r6, 0x4(r6)
    mulli r4, r0, 0xb4
    lwz r7, 0x8(r1)
    lwz r0, 0x3c(r6)
    lfs f0, 0x0(r7)
    addi r4, r4, 0x14
    add r4, r0, r4
    stfs f0, 0x0(r4)
    lfs f0, 0x4(r7)
    stfs f0, 0x4(r4)
    lfs f0, 0x8(r7)
    stfs f0, 0x8(r4)
    b lbl_800EEEF8
lbl_800EEE9C:
    cmplwi r31, 0x2
    bne lbl_800EEEF8
    lwz r4, 0xc(r1)
    lwz r7, 0x34(r3)
    lwz r0, 0x0(r4)
    lwz r4, 0x8(r1)
    mulli r6, r0, 0xb4
    lwz r7, 0x4(r7)
    lfs f1, lbl_8027A04C(r2)
    lfs f0, 0x0(r4)
    lwz r0, 0x3c(r7)
    addi r6, r6, 0x34
    fmuls f0, f1, f0
    add r6, r0, r6
    stfs f0, 0x0(r6)
    lwz r4, 0x8(r1)
    lfs f0, 0x4(r4)
    fmuls f0, f1, f0
    stfs f0, 0x4(r6)
    lwz r4, 0x8(r1)
    lfs f0, 0x8(r4)
    fmuls f0, f1, f0
    stfs f0, 0x8(r6)
lbl_800EEEF8:
    addi r3, r3, 0x4
    bdnz lbl_800EEE0C
    b lbl_800EF1EC
lbl_800EEF04:
    mr r3, r28
    mr r6, r5
    addi r4, r1, 0x10
    addi r5, r1, 0xc
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    lwz r9, 0x0(r4)
    cmpwi r9, 0x0
    bge lbl_800EEF34
    lwz r10, 0x54(r30)
    li r9, 0x0
    b lbl_800EEF38
lbl_800EEF34:
    addi r10, r9, 0x1
lbl_800EEF38:
    slwi r0, r9, 2
    add r8, r30, r0
    b lbl_800EF0D4
lbl_800EEF44:
    lwz r4, 0xc(r1)
    lwz r4, 0x0(r4)
    cmpwi r4, 0x0
    bge lbl_800EEF68
    lwz r4, 0x34(r8)
    li r0, 0x0
    lwz r4, 0x8(r4)
    lwz r5, 0x38(r4)
    b lbl_800EEF70
lbl_800EEF68:
    addi r5, r4, 0x1
    mr r0, r4
lbl_800EEF70:
    cmpw r0, r5
    subf r4, r0, r5
    mulli r7, r0, 0xb4
    bge lbl_800EF0CC
    srwi. r0, r4, 2
    mtctr r0
    beq lbl_800EF088
lbl_800EEF8C:
    lwz r5, 0x34(r8)
    lwz r0, 0x0(r3)
    lwz r5, 0x4(r5)
    lwz r6, 0x3c(r5)
    lwzx r5, r6, r7
    or r0, r5, r0
    stwx r0, r6, r7
    lwz r5, 0x34(r8)
    lwz r0, 0x4(r3)
    lwz r5, 0x4(r5)
    lwz r6, 0x3c(r5)
    lwzx r5, r6, r7
    andc r0, r5, r0
    stwx r0, r6, r7
    addi r7, r7, 0xb4
    lwz r5, 0x34(r8)
    lwz r0, 0x0(r3)
    lwz r5, 0x4(r5)
    lwz r6, 0x3c(r5)
    lwzx r5, r6, r7
    or r0, r5, r0
    stwx r0, r6, r7
    lwz r5, 0x34(r8)
    lwz r0, 0x4(r3)
    lwz r5, 0x4(r5)
    lwz r6, 0x3c(r5)
    lwzx r5, r6, r7
    andc r0, r5, r0
    stwx r0, r6, r7
    addi r7, r7, 0xb4
    lwz r5, 0x34(r8)
    lwz r0, 0x0(r3)
    lwz r5, 0x4(r5)
    lwz r6, 0x3c(r5)
    lwzx r5, r6, r7
    or r0, r5, r0
    stwx r0, r6, r7
    lwz r5, 0x34(r8)
    lwz r0, 0x4(r3)
    lwz r5, 0x4(r5)
    lwz r6, 0x3c(r5)
    lwzx r5, r6, r7
    andc r0, r5, r0
    stwx r0, r6, r7
    addi r7, r7, 0xb4
    lwz r5, 0x34(r8)
    lwz r0, 0x0(r3)
    lwz r5, 0x4(r5)
    lwz r6, 0x3c(r5)
    lwzx r5, r6, r7
    or r0, r5, r0
    stwx r0, r6, r7
    lwz r5, 0x34(r8)
    lwz r0, 0x4(r3)
    lwz r5, 0x4(r5)
    lwz r6, 0x3c(r5)
    lwzx r5, r6, r7
    andc r0, r5, r0
    stwx r0, r6, r7
    addi r7, r7, 0xb4
    bdnz lbl_800EEF8C
    andi. r4, r4, 0x3
    beq lbl_800EF0CC
lbl_800EF088:
    mtctr r4
lbl_800EF08C:
    lwz r5, 0x34(r8)
    lwz r0, 0x0(r3)
    lwz r5, 0x4(r5)
    lwz r6, 0x3c(r5)
    lwzx r5, r6, r7
    or r0, r5, r0
    stwx r0, r6, r7
    lwz r5, 0x34(r8)
    lwz r0, 0x4(r3)
    lwz r5, 0x4(r5)
    lwz r6, 0x3c(r5)
    lwzx r5, r6, r7
    andc r0, r5, r0
    stwx r0, r6, r7
    addi r7, r7, 0xb4
    bdnz lbl_800EF08C
lbl_800EF0CC:
    addi r8, r8, 0x4
    addi r9, r9, 0x1
lbl_800EF0D4:
    cmpw r9, r10
    blt lbl_800EEF44
    addi r5, r3, 0x8
    b lbl_800EF1EC
lbl_800EF0E4:
    mr r3, r28
    mr r6, r5
    addi r4, r1, 0x10
    addi r5, r1, 0xc
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r31, r3
    lwz r29, 0x0(r4)
    cmpwi r29, 0x0
    bge lbl_800EF118
    lwz r28, 0x54(r30)
    li r29, 0x0
    b lbl_800EF11C
lbl_800EF118:
    addi r28, r29, 0x1
lbl_800EF11C:
    slwi r0, r29, 2
    add r30, r30, r0
    b lbl_800EF158
lbl_800EF128:
    lwz r3, 0x34(r30)
    lwz r0, 0x0(r31)
    lwz r5, 0x4(r3)
    mulli r3, r0, 0xb4
    lwz r4, 0x4(r31)
    lwz r0, 0x3c(r5)
    lwz r5, 0xc(r1)
    addi r3, r3, 0x74
    add r3, r0, r3
    bl fn_8010FB5C
    addi r30, r30, 0x4
    addi r29, r29, 0x1
lbl_800EF158:
    cmpw r29, r28
    blt lbl_800EF128
    addi r5, r31, 0x8
    b lbl_800EF1EC
lbl_800EF168:
    mr r3, r28
    mr r6, r5
    addi r4, r1, 0x10
    addi r5, r1, 0xc
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r31, r3
    lwz r28, 0x0(r4)
    cmpwi r28, 0x0
    bge lbl_800EF19C
    lwz r29, 0x54(r30)
    li r28, 0x0
    b lbl_800EF1A0
lbl_800EF19C:
    addi r29, r28, 0x1
lbl_800EF1A0:
    slwi r0, r28, 2
    add r30, r30, r0
    b lbl_800EF1E0
lbl_800EF1AC:
    lwz r3, 0x34(r30)
    lwz r0, 0x0(r31)
    lwz r5, 0x4(r3)
    mulli r3, r0, 0xb4
    lwz r4, 0x4(r31)
    lwz r0, 0x3c(r5)
    lwz r5, 0x8(r31)
    addi r3, r3, 0x74
    lwz r6, 0xc(r1)
    add r3, r0, r3
    bl fn_8010F8B8
    addi r30, r30, 0x4
    addi r28, r28, 0x1
lbl_800EF1E0:
    cmpw r28, r29
    blt lbl_800EF1AC
    addi r5, r31, 0xc
lbl_800EF1EC:
    lwz r0, 0x34(r1)
    mr r3, r5
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    lwz r28, 0x20(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800EF210() {
    nofralloc
    stwu r1, -0x170(r1)
    mflr r0
    stw r0, 0x174(r1)
    stfd f31, 0x160(r1)
    psq_st f31, 0x168(r1), 0, 0
    stfd f30, 0x150(r1)
    psq_st f30, 0x158(r1), 0, 0
    stfd f29, 0x140(r1)
    psq_st f29, 0x148(r1), 0, 0
    stfd f28, 0x130(r1)
    psq_st f28, 0x138(r1), 0, 0
    stfd f27, 0x120(r1)
    psq_st f27, 0x128(r1), 0, 0
    stmw r20, 0xf0(r1)
    lwz r0, 0x0(r5)
    mr r31, r3
    mr r20, r4
    extrwi r30, r0, 8, 8
    cmplwi r30, 0x2c
    bgt lbl_800F3220
    lis r3, jumptable_80212EDC@ha
    slwi r0, r30, 2
    addi r3, r3, jumptable_80212EDC@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    mr r3, r20
    addi r4, r1, 0x10
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x10(r1)
    lwz r9, 0x0(r4)
    cmpwi r9, 0x0
    bge lbl_800EF2A0
    lwz r10, 0x54(r31)
    li r9, 0x0
    b lbl_800EF2A4
lbl_800EF2A0:
    addi r10, r9, 0x1
lbl_800EF2A4:
    slwi r0, r9, 2
    add r8, r31, r0
    b lbl_800EF43C
lbl_800EF2B0:
    lwz r4, 0x0(r3)
    cmpwi r4, 0x0
    bge lbl_800EF2D0
    lwz r4, 0x34(r8)
    li r0, 0x0
    lwz r4, 0x8(r4)
    lwz r5, 0x38(r4)
    b lbl_800EF2D8
lbl_800EF2D0:
    addi r5, r4, 0x1
    mr r0, r4
lbl_800EF2D8:
    cmpw r0, r5
    subf r4, r0, r5
    mulli r7, r0, 0xb4
    bge lbl_800EF434
    srwi. r0, r4, 2
    mtctr r0
    beq lbl_800EF3F0
lbl_800EF2F4:
    lwz r5, 0x34(r8)
    lwz r0, 0x4(r3)
    lwz r5, 0x4(r5)
    lwz r6, 0x3c(r5)
    lwzx r5, r6, r7
    or r0, r5, r0
    stwx r0, r6, r7
    lwz r5, 0x34(r8)
    lwz r0, 0x8(r3)
    lwz r5, 0x4(r5)
    lwz r6, 0x3c(r5)
    lwzx r5, r6, r7
    andc r0, r5, r0
    stwx r0, r6, r7
    addi r7, r7, 0xb4
    lwz r5, 0x34(r8)
    lwz r0, 0x4(r3)
    lwz r5, 0x4(r5)
    lwz r6, 0x3c(r5)
    lwzx r5, r6, r7
    or r0, r5, r0
    stwx r0, r6, r7
    lwz r5, 0x34(r8)
    lwz r0, 0x8(r3)
    lwz r5, 0x4(r5)
    lwz r6, 0x3c(r5)
    lwzx r5, r6, r7
    andc r0, r5, r0
    stwx r0, r6, r7
    addi r7, r7, 0xb4
    lwz r5, 0x34(r8)
    lwz r0, 0x4(r3)
    lwz r5, 0x4(r5)
    lwz r6, 0x3c(r5)
    lwzx r5, r6, r7
    or r0, r5, r0
    stwx r0, r6, r7
    lwz r5, 0x34(r8)
    lwz r0, 0x8(r3)
    lwz r5, 0x4(r5)
    lwz r6, 0x3c(r5)
    lwzx r5, r6, r7
    andc r0, r5, r0
    stwx r0, r6, r7
    addi r7, r7, 0xb4
    lwz r5, 0x34(r8)
    lwz r0, 0x4(r3)
    lwz r5, 0x4(r5)
    lwz r6, 0x3c(r5)
    lwzx r5, r6, r7
    or r0, r5, r0
    stwx r0, r6, r7
    lwz r5, 0x34(r8)
    lwz r0, 0x8(r3)
    lwz r5, 0x4(r5)
    lwz r6, 0x3c(r5)
    lwzx r5, r6, r7
    andc r0, r5, r0
    stwx r0, r6, r7
    addi r7, r7, 0xb4
    bdnz lbl_800EF2F4
    andi. r4, r4, 0x3
    beq lbl_800EF434
lbl_800EF3F0:
    mtctr r4
lbl_800EF3F4:
    lwz r5, 0x34(r8)
    lwz r0, 0x4(r3)
    lwz r5, 0x4(r5)
    lwz r6, 0x3c(r5)
    lwzx r5, r6, r7
    or r0, r5, r0
    stwx r0, r6, r7
    lwz r5, 0x34(r8)
    lwz r0, 0x8(r3)
    lwz r5, 0x4(r5)
    lwz r6, 0x3c(r5)
    lwzx r5, r6, r7
    andc r0, r5, r0
    stwx r0, r6, r7
    addi r7, r7, 0xb4
    bdnz lbl_800EF3F4
lbl_800EF434:
    addi r8, r8, 0x4
    addi r9, r9, 0x1
lbl_800EF43C:
    cmpw r9, r10
    blt lbl_800EF2B0
    addi r5, r3, 0xc
    b lbl_800F3220
    mr r3, r20
    addi r4, r1, 0x10
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x10(r1)
    mr r21, r3
    lwz r23, 0x0(r4)
    cmpwi r23, 0x0
    bge lbl_800EF478
    lwz r24, 0x54(r31)
    li r23, 0x0
    b lbl_800EF47C
lbl_800EF478:
    addi r24, r23, 0x1
lbl_800EF47C:
    slwi r0, r23, 2
    add r22, r31, r0
    b lbl_800EF4B0
lbl_800EF488:
    lwz r3, 0x34(r22)
    lwz r0, 0x0(r21)
    lwz r4, 0x4(r3)
    mulli r3, r0, 0xb4
    lwz r0, 0x3c(r4)
    addi r3, r3, 0x74
    add r3, r0, r3
    bl call_PSMTXIdentity
    addi r22, r22, 0x4
    addi r23, r23, 0x1
lbl_800EF4B0:
    cmpw r23, r24
    blt lbl_800EF488
    addi r5, r21, 0x4
    b lbl_800F3220
    mr r3, r20
    mr r6, r5
    addi r4, r1, 0x10
    addi r5, r1, 0xc
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r21, r3
    lwz r23, 0x0(r4)
    cmpwi r23, 0x0
    bge lbl_800EF4F4
    lwz r24, 0x54(r31)
    li r23, 0x0
    b lbl_800EF4F8
lbl_800EF4F4:
    addi r24, r23, 0x1
lbl_800EF4F8:
    slwi r0, r23, 2
    add r22, r31, r0
    b lbl_800EF534
lbl_800EF504:
    lwz r3, 0x34(r22)
    lwz r0, 0x0(r21)
    lwz r4, 0x4(r3)
    mulli r5, r0, 0xb4
    lwz r3, 0xc(r1)
    lwz r0, 0x3c(r4)
    lwz r4, 0x0(r3)
    addi r3, r5, 0x74
    add r3, r0, r3
    bl call_PSMTXCopy
    addi r22, r22, 0x4
    addi r23, r23, 0x1
lbl_800EF534:
    cmpw r23, r24
    blt lbl_800EF504
    addi r5, r21, 0x4
    b lbl_800F3220
    mr r3, r20
    mr r6, r5
    addi r4, r1, 0x10
    addi r5, r1, 0xc
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r29, r3
    lwz r26, 0x0(r4)
    cmpwi r26, 0x0
    bge lbl_800EF578
    lwz r27, 0x54(r31)
    li r26, 0x0
    b lbl_800EF57C
lbl_800EF578:
    addi r27, r26, 0x1
lbl_800EF57C:
    slwi r0, r26, 2
    add r30, r31, r0
    b lbl_800EF61C
lbl_800EF588:
    lwz r5, 0x8(r29)
    cmpwi r5, 0x0
    bge lbl_800EF5E8
    lwz r6, 0xc(r1)
    addi r0, r5, 0x1
    neg r4, r0
    addi r3, r1, 0x2c
    lwz r5, 0x0(r6)
    bl fn_800F3410
    addi r3, r1, 0x2c
    lfs f1, lbl_8027A0A0(r2)
    mr r4, r3
    bl fn_8007A7F4
    lwz r3, 0x34(r30)
    addi r5, r1, 0x2c
    lwz r0, 0x0(r29)
    lwz r6, 0x4(r3)
    mulli r3, r0, 0xb4
    lwz r4, 0x4(r29)
    lwz r0, 0x3c(r6)
    addi r3, r3, 0x74
    add r3, r0, r3
    bl fn_800F33EC
    b lbl_800EF614
lbl_800EF5E8:
    lwz r3, 0x34(r30)
    lwz r0, 0x0(r29)
    lwz r4, 0x4(r3)
    mulli r3, r0, 0xb4
    lwz r6, 0xc(r1)
    lwz r0, 0x3c(r4)
    lwz r4, 0x4(r29)
    addi r3, r3, 0x74
    lwz r6, 0x0(r6)
    add r3, r0, r3
    bl fn_800F33C0
lbl_800EF614:
    addi r30, r30, 0x4
    addi r26, r26, 0x1
lbl_800EF61C:
    cmpw r26, r27
    blt lbl_800EF588
    addi r5, r29, 0xc
    b lbl_800F3220
    mr r3, r20
    mr r6, r5
    addi r4, r1, 0x10
    addi r5, r1, 0xc
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r21, r3
    lwz r23, 0x0(r4)
    cmpwi r23, 0x0
    bge lbl_800EF660
    lwz r24, 0x54(r31)
    li r23, 0x0
    b lbl_800EF664
lbl_800EF660:
    addi r24, r23, 0x1
lbl_800EF664:
    slwi r0, r23, 2
    add r22, r31, r0
    b lbl_800EF6A0
lbl_800EF670:
    lwz r3, 0x34(r22)
    lwz r0, 0x0(r21)
    lwz r5, 0x4(r3)
    mulli r3, r0, 0xb4
    lwz r4, 0x4(r21)
    lwz r0, 0x3c(r5)
    lwz r5, 0xc(r1)
    addi r3, r3, 0x74
    add r3, r0, r3
    bl fn_800F33EC
    addi r22, r22, 0x4
    addi r23, r23, 0x1
lbl_800EF6A0:
    cmpw r23, r24
    blt lbl_800EF670
    addi r5, r21, 0x8
    b lbl_800F3220
    mr r3, r20
    mr r6, r5
    addi r4, r1, 0x10
    addi r5, r1, 0xc
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r21, r3
    lwz r23, 0x0(r4)
    cmpwi r23, 0x0
    bge lbl_800EF6E4
    lwz r24, 0x54(r31)
    li r23, 0x0
    b lbl_800EF6E8
lbl_800EF6E4:
    addi r24, r23, 0x1
lbl_800EF6E8:
    slwi r0, r23, 2
    add r22, r31, r0
    b lbl_800EF720
lbl_800EF6F4:
    lwz r3, 0x34(r22)
    lwz r0, 0x0(r21)
    lwz r5, 0x4(r3)
    mulli r3, r0, 0xb4
    lwz r4, 0xc(r1)
    lwz r0, 0x3c(r5)
    addi r3, r3, 0x74
    add r3, r0, r3
    bl fn_8010FDEC
    addi r22, r22, 0x4
    addi r23, r23, 0x1
lbl_800EF720:
    cmpw r23, r24
    blt lbl_800EF6F4
    addi r5, r21, 0x4
    b lbl_800F3220
    mr r3, r20
    addi r4, r1, 0x10
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x10(r1)
    mr r29, r3
    lwz r26, 0x0(r4)
    cmpwi r26, 0x0
    bge lbl_800EF75C
    lwz r27, 0x54(r31)
    li r26, 0x0
    b lbl_800EF760
lbl_800EF75C:
    addi r27, r26, 0x1
lbl_800EF760:
    cmplwi r30, 0x6
    bne lbl_800EF7AC
    slwi r0, r26, 2
    add r21, r31, r0
    b lbl_800EF7A0
lbl_800EF774:
    lwz r3, 0x34(r21)
    addi r4, r29, 0x4
    lwz r0, 0x0(r29)
    lwz r5, 0x4(r3)
    mulli r3, r0, 0xb4
    lwz r0, 0x3c(r5)
    addi r3, r3, 0x4
    add r3, r0, r3
    bl fn_8007A7BC
    addi r21, r21, 0x4
    addi r26, r26, 0x1
lbl_800EF7A0:
    cmpw r26, r27
    blt lbl_800EF774
    b lbl_800EF970
lbl_800EF7AC:
    cmplwi r30, 0x7
    bne lbl_800EF7F8
    slwi r0, r26, 2
    add r21, r31, r0
    b lbl_800EF7EC
lbl_800EF7C0:
    lwz r3, 0x34(r21)
    addi r4, r29, 0x4
    lwz r0, 0x0(r29)
    lwz r5, 0x4(r3)
    mulli r3, r0, 0xb4
    lwz r0, 0x3c(r5)
    addi r3, r3, 0x14
    add r3, r0, r3
    bl fn_8007A7BC
    addi r21, r21, 0x4
    addi r26, r26, 0x1
lbl_800EF7EC:
    cmpw r26, r27
    blt lbl_800EF7C0
    b lbl_800EF970
lbl_800EF7F8:
    cmplwi r30, 0x8
    bne lbl_800EF844
    slwi r0, r26, 2
    add r21, r31, r0
    b lbl_800EF838
lbl_800EF80C:
    lwz r3, 0x34(r21)
    addi r4, r29, 0x4
    lwz r0, 0x0(r29)
    lwz r5, 0x4(r3)
    mulli r3, r0, 0xb4
    lwz r0, 0x3c(r5)
    addi r3, r3, 0x24
    add r3, r0, r3
    bl fn_8007A7BC
    addi r21, r21, 0x4
    addi r26, r26, 0x1
lbl_800EF838:
    cmpw r26, r27
    blt lbl_800EF80C
    b lbl_800EF970
lbl_800EF844:
    cmplwi r30, 0x9
    bne lbl_800EF970
    cmpw r26, r27
    slwi r0, r26, 2
    lfs f1, lbl_8027A04C(r2)
    add r6, r31, r0
    subf r3, r26, r27
    bge lbl_800EF970
    srwi. r0, r3, 1
    mtctr r0
    beq lbl_800EF918
lbl_800EF870:
    lwz r4, 0x34(r6)
    lwz r0, 0x0(r29)
    lwz r5, 0x4(r4)
    mulli r4, r0, 0xb4
    lfs f0, 0x4(r29)
    lwz r0, 0x3c(r5)
    fmuls f0, f1, f0
    addi r4, r4, 0x34
    add r4, r0, r4
    stfs f0, 0x0(r4)
    lfs f0, 0x8(r29)
    fmuls f0, f1, f0
    stfs f0, 0x4(r4)
    lfs f0, 0xc(r29)
    fmuls f0, f1, f0
    stfs f0, 0x8(r4)
    lfs f0, 0x10(r29)
    fmuls f0, f1, f0
    stfs f0, 0xc(r4)
    lwz r4, 0x38(r6)
    addi r6, r6, 0x8
    lfs f0, 0x4(r29)
    lwz r0, 0x0(r29)
    lwz r5, 0x4(r4)
    fmuls f0, f1, f0
    mulli r4, r0, 0xb4
    lwz r0, 0x3c(r5)
    addi r4, r4, 0x34
    add r4, r0, r4
    stfs f0, 0x0(r4)
    lfs f0, 0x8(r29)
    fmuls f0, f1, f0
    stfs f0, 0x4(r4)
    lfs f0, 0xc(r29)
    fmuls f0, f1, f0
    stfs f0, 0x8(r4)
    lfs f0, 0x10(r29)
    fmuls f0, f1, f0
    stfs f0, 0xc(r4)
    bdnz lbl_800EF870
    andi. r3, r3, 0x1
    beq lbl_800EF970
lbl_800EF918:
    mtctr r3
lbl_800EF91C:
    lwz r4, 0x34(r6)
    addi r6, r6, 0x4
    lwz r0, 0x0(r29)
    lwz r5, 0x4(r4)
    mulli r4, r0, 0xb4
    lfs f0, 0x4(r29)
    lwz r0, 0x3c(r5)
    fmuls f0, f1, f0
    addi r4, r4, 0x34
    add r4, r0, r4
    stfs f0, 0x0(r4)
    lfs f0, 0x8(r29)
    fmuls f0, f1, f0
    stfs f0, 0x4(r4)
    lfs f0, 0xc(r29)
    fmuls f0, f1, f0
    stfs f0, 0x8(r4)
    lfs f0, 0x10(r29)
    fmuls f0, f1, f0
    stfs f0, 0xc(r4)
    bdnz lbl_800EF91C
lbl_800EF970:
    addi r5, r29, 0x14
    b lbl_800F3220
    mr r3, r20
    mr r6, r5
    addi r4, r1, 0x10
    addi r5, r1, 0xc
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r29, r3
    lwz r26, 0x0(r4)
    cmpwi r26, 0x0
    bge lbl_800EF9AC
    lwz r27, 0x54(r31)
    li r26, 0x0
    b lbl_800EF9B0
lbl_800EF9AC:
    addi r27, r26, 0x1
lbl_800EF9B0:
    slwi r0, r26, 2
    add r31, r31, r0
    b lbl_800EFAA4
lbl_800EF9BC:
    cmplwi r30, 0xa
    bne lbl_800EF9EC
    lwz r3, 0x34(r31)
    lwz r0, 0x0(r29)
    lwz r5, 0x4(r3)
    mulli r3, r0, 0xb4
    lwz r4, 0xc(r1)
    lwz r0, 0x3c(r5)
    addi r3, r3, 0x4
    add r3, r0, r3
    bl dJointSetCharacterNoMotionDirection
    b lbl_800EFA9C
lbl_800EF9EC:
    cmplwi r30, 0xb
    bne lbl_800EFA1C
    lwz r3, 0x34(r31)
    lwz r0, 0x0(r29)
    lwz r5, 0x4(r3)
    mulli r3, r0, 0xb4
    lwz r4, 0xc(r1)
    lwz r0, 0x3c(r5)
    addi r3, r3, 0x14
    add r3, r0, r3
    bl dJointSetCharacterNoMotionDirection
    b lbl_800EFA9C
lbl_800EFA1C:
    cmplwi r30, 0xc
    bne lbl_800EFA4C
    lwz r3, 0x34(r31)
    lwz r0, 0x0(r29)
    lwz r5, 0x4(r3)
    mulli r3, r0, 0xb4
    lwz r4, 0xc(r1)
    lwz r0, 0x3c(r5)
    addi r3, r3, 0x24
    add r3, r0, r3
    bl dJointSetCharacterNoMotionDirection
    b lbl_800EFA9C
lbl_800EFA4C:
    cmplwi r30, 0xd
    bne lbl_800EFA9C
    lwz r4, 0x34(r31)
    lwz r0, 0x0(r29)
    lwz r5, 0xc(r1)
    mulli r3, r0, 0xb4
    lwz r4, 0x4(r4)
    lfs f1, lbl_8027A04C(r2)
    lfs f0, 0x0(r5)
    lwz r0, 0x3c(r4)
    addi r3, r3, 0x34
    fmuls f0, f1, f0
    add r3, r0, r3
    stfs f0, 0x0(r3)
    lfs f0, 0x4(r5)
    fmuls f0, f1, f0
    stfs f0, 0x4(r3)
    lfs f0, 0x8(r5)
    fmuls f0, f1, f0
    stfs f0, 0x8(r3)
lbl_800EFA9C:
    addi r31, r31, 0x4
    addi r26, r26, 0x1
lbl_800EFAA4:
    cmpw r26, r27
    blt lbl_800EF9BC
    addi r5, r29, 0x4
    b lbl_800F3220
    mr r3, r20
    addi r4, r1, 0x10
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x10(r1)
    mr r29, r3
    lwz r26, 0x0(r4)
    cmpwi r26, 0x0
    bge lbl_800EFAE0
    lwz r27, 0x54(r31)
    li r26, 0x0
    b lbl_800EFAE4
lbl_800EFAE0:
    addi r27, r26, 0x1
lbl_800EFAE4:
    slwi r0, r26, 2
    add r31, r31, r0
    b lbl_800EFBFC
lbl_800EFAF0:
    cmplwi r30, 0xe
    bne lbl_800EFB24
    lwz r3, 0x34(r31)
    addi r5, r29, 0x4
    lwz r0, 0x0(r29)
    lwz r4, 0x4(r3)
    mulli r3, r0, 0xb4
    lwz r0, 0x3c(r4)
    addi r3, r3, 0x4
    add r3, r0, r3
    mr r4, r3
    bl fn_8007A6B0
    b lbl_800EFBF4
lbl_800EFB24:
    cmplwi r30, 0xf
    bne lbl_800EFB58
    lwz r3, 0x34(r31)
    addi r5, r29, 0x4
    lwz r0, 0x0(r29)
    lwz r4, 0x4(r3)
    mulli r3, r0, 0xb4
    lwz r0, 0x3c(r4)
    addi r3, r3, 0x14
    add r3, r0, r3
    mr r4, r3
    bl fn_8007A6B0
    b lbl_800EFBF4
lbl_800EFB58:
    cmplwi r30, 0x10
    bne lbl_800EFB8C
    lwz r3, 0x34(r31)
    addi r5, r29, 0x4
    lwz r0, 0x0(r29)
    lwz r4, 0x4(r3)
    mulli r3, r0, 0xb4
    lwz r0, 0x3c(r4)
    addi r3, r3, 0x24
    add r3, r0, r3
    mr r4, r3
    bl fn_8007A6B0
    b lbl_800EFBF4
lbl_800EFB8C:
    cmplwi r30, 0x11
    bne lbl_800EFBF4
    lwz r3, 0x34(r31)
    lwz r0, 0x0(r29)
    lwz r4, 0x4(r3)
    mulli r3, r0, 0xb4
    lfs f2, lbl_8027A04C(r2)
    lwz r0, 0x3c(r4)
    lfs f1, 0x4(r29)
    addi r3, r3, 0x34
    add r3, r0, r3
    lfs f0, 0x0(r3)
    fmadds f0, f2, f1, f0
    stfs f0, 0x0(r3)
    lfs f1, 0x8(r29)
    lfs f0, 0x4(r3)
    fmadds f0, f2, f1, f0
    stfs f0, 0x4(r3)
    lfs f1, 0xc(r29)
    lfs f0, 0x8(r3)
    fmadds f0, f2, f1, f0
    stfs f0, 0x8(r3)
    lfs f1, 0x10(r29)
    lfs f0, 0xc(r3)
    fmadds f0, f2, f1, f0
    stfs f0, 0xc(r3)
lbl_800EFBF4:
    addi r31, r31, 0x4
    addi r26, r26, 0x1
lbl_800EFBFC:
    cmpw r26, r27
    blt lbl_800EFAF0
    addi r5, r29, 0x14
    b lbl_800F3220
    mr r3, r20
    mr r6, r5
    addi r4, r1, 0x10
    addi r5, r1, 0xc
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r29, r3
    lwz r26, 0x0(r4)
    cmpwi r26, 0x0
    bge lbl_800EFC40
    lwz r27, 0x54(r31)
    li r26, 0x0
    b lbl_800EFC44
lbl_800EFC40:
    addi r27, r26, 0x1
lbl_800EFC44:
    slwi r0, r26, 2
    add r31, r31, r0
    b lbl_800EFD50
lbl_800EFC50:
    cmplwi r30, 0x12
    bne lbl_800EFC84
    lwz r3, 0x34(r31)
    lwz r0, 0x0(r29)
    lwz r4, 0x4(r3)
    mulli r3, r0, 0xb4
    lwz r5, 0xc(r1)
    lwz r0, 0x3c(r4)
    addi r3, r3, 0x4
    add r3, r0, r3
    mr r4, r3
    bl fn_8007A81C
    b lbl_800EFD48
lbl_800EFC84:
    cmplwi r30, 0x13
    bne lbl_800EFCB8
    lwz r3, 0x34(r31)
    lwz r0, 0x0(r29)
    lwz r4, 0x4(r3)
    mulli r3, r0, 0xb4
    lwz r5, 0xc(r1)
    lwz r0, 0x3c(r4)
    addi r3, r3, 0x14
    add r3, r0, r3
    mr r4, r3
    bl fn_8007A81C
    b lbl_800EFD48
lbl_800EFCB8:
    cmplwi r30, 0x14
    bne lbl_800EFCEC
    lwz r3, 0x34(r31)
    lwz r0, 0x0(r29)
    lwz r4, 0x4(r3)
    mulli r3, r0, 0xb4
    lwz r5, 0xc(r1)
    lwz r0, 0x3c(r4)
    addi r3, r3, 0x24
    add r3, r0, r3
    mr r4, r3
    bl fn_8007A81C
    b lbl_800EFD48
lbl_800EFCEC:
    cmplwi r30, 0x15
    bne lbl_800EFD48
    lwz r3, 0x34(r31)
    lwz r0, 0x0(r29)
    lwz r4, 0x4(r3)
    mulli r3, r0, 0xb4
    lwz r5, 0xc(r1)
    lwz r0, 0x3c(r4)
    lfs f2, lbl_8027A04C(r2)
    addi r3, r3, 0x34
    lfs f1, 0x0(r5)
    add r3, r0, r3
    lfs f0, 0x0(r3)
    fmadds f0, f2, f1, f0
    stfs f0, 0x0(r3)
    lfs f1, 0x4(r5)
    lfs f0, 0x4(r3)
    fmadds f0, f2, f1, f0
    stfs f0, 0x4(r3)
    lfs f1, 0x8(r5)
    lfs f0, 0x8(r3)
    fmadds f0, f2, f1, f0
    stfs f0, 0x8(r3)
lbl_800EFD48:
    addi r31, r31, 0x4
    addi r26, r26, 0x1
lbl_800EFD50:
    cmpw r26, r27
    blt lbl_800EFC50
    addi r5, r29, 0x4
    b lbl_800F3220
    mr r3, r20
    mr r6, r5
    addi r4, r1, 0x10
    addi r5, r1, 0xc
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r29, r3
    lwz r26, 0x0(r4)
    cmpwi r26, 0x0
    bge lbl_800EFD94
    lwz r27, 0x54(r31)
    li r26, 0x0
    b lbl_800EFD98
lbl_800EFD94:
    addi r27, r26, 0x1
lbl_800EFD98:
    slwi r0, r26, 2
    add r31, r31, r0
    b lbl_800EFE18
lbl_800EFDA4:
    cmplwi r30, 0x16
    bne lbl_800EFDDC
    lwz r3, 0x34(r31)
    lwz r0, 0x0(r29)
    lwz r5, 0x4(r3)
    mulli r4, r0, 0xb4
    lwz r3, 0xc(r1)
    lwz r0, 0x3c(r5)
    lfs f1, 0x0(r3)
    addi r3, r4, 0x4
    add r3, r0, r3
    mr r4, r3
    bl fn_8007A67C
    b lbl_800EFE10
lbl_800EFDDC:
    cmplwi r30, 0x17
    bne lbl_800EFE10
    lwz r3, 0x34(r31)
    lwz r0, 0x0(r29)
    lwz r5, 0x4(r3)
    mulli r4, r0, 0xb4
    lwz r3, 0xc(r1)
    lwz r0, 0x3c(r5)
    lfs f1, 0x0(r3)
    addi r3, r4, 0x14
    add r3, r0, r3
    mr r4, r3
    bl fn_8007A67C
lbl_800EFE10:
    addi r31, r31, 0x4
    addi r26, r26, 0x1
lbl_800EFE18:
    cmpw r26, r27
    blt lbl_800EFDA4
    addi r5, r29, 0x4
    b lbl_800F3220
    mr r3, r20
    addi r4, r1, 0x10
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x10(r1)
    mr r29, r3
    lwz r26, 0x0(r4)
    cmpwi r26, 0x0
    bge lbl_800EFE54
    lwz r27, 0x54(r31)
    li r26, 0x0
    b lbl_800EFE58
lbl_800EFE54:
    addi r27, r26, 0x1
lbl_800EFE58:
    cmplwi r30, 0x18
    lfs f28, 0x4(r29)
    lfs f1, 0x8(r29)
    bne lbl_800EFF54
    fsubs f29, f1, f28
    slwi r0, r26, 2
    lfd f31, lbl_8027A058(r2)
    add r22, r31, r0
    lfs f30, lbl_8027A088(r2)
    lis r21, 0x4330
    b lbl_800EFF48
lbl_800EFE84:
    lwz r3, 0x34(r22)
    lwz r0, 0x0(r29)
    lwz r4, 0x4(r3)
    mulli r3, r0, 0xb4
    lwz r0, 0x3c(r4)
    addi r23, r3, 0x4
    add r23, r0, r23
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r21, 0xc8(r1)
    stw r0, 0xcc(r1)
    lfd f0, 0xc8(r1)
    fsubs f0, f0, f31
    fmuls f0, f29, f0
    fdivs f0, f0, f30
    fadds f0, f28, f0
    stfs f0, 0x0(r23)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r21, 0xd0(r1)
    stw r0, 0xd4(r1)
    lfd f0, 0xd0(r1)
    fsubs f0, f0, f31
    fmuls f0, f29, f0
    fdivs f0, f0, f30
    fadds f0, f28, f0
    stfs f0, 0x4(r23)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r21, 0xd8(r1)
    stw r0, 0xdc(r1)
    lfd f0, 0xd8(r1)
    fsubs f0, f0, f31
    fmuls f0, f29, f0
    fdivs f0, f0, f30
    fadds f0, f28, f0
    stfs f0, 0x8(r23)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r21, 0xe0(r1)
    addi r22, r22, 0x4
    addi r26, r26, 0x1
    stw r0, 0xe4(r1)
    lfd f0, 0xe0(r1)
    fsubs f0, f0, f31
    fmuls f0, f29, f0
    fdivs f0, f0, f30
    fadds f0, f28, f0
    stfs f0, 0xc(r23)
lbl_800EFF48:
    cmpw r26, r27
    blt lbl_800EFE84
    b lbl_800F0238
lbl_800EFF54:
    cmplwi r30, 0x19
    bne lbl_800F0048
    fsubs f29, f1, f28
    slwi r0, r26, 2
    lfd f31, lbl_8027A058(r2)
    add r22, r31, r0
    lfs f30, lbl_8027A088(r2)
    lis r21, 0x4330
    b lbl_800F003C
lbl_800EFF78:
    lwz r3, 0x34(r22)
    lwz r0, 0x0(r29)
    lwz r4, 0x4(r3)
    mulli r3, r0, 0xb4
    lwz r0, 0x3c(r4)
    addi r23, r3, 0x14
    add r23, r0, r23
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r21, 0xe0(r1)
    stw r0, 0xe4(r1)
    lfd f0, 0xe0(r1)
    fsubs f0, f0, f31
    fmuls f0, f29, f0
    fdivs f0, f0, f30
    fadds f0, f28, f0
    stfs f0, 0x0(r23)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r21, 0xd8(r1)
    stw r0, 0xdc(r1)
    lfd f0, 0xd8(r1)
    fsubs f0, f0, f31
    fmuls f0, f29, f0
    fdivs f0, f0, f30
    fadds f0, f28, f0
    stfs f0, 0x4(r23)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r21, 0xd0(r1)
    stw r0, 0xd4(r1)
    lfd f0, 0xd0(r1)
    fsubs f0, f0, f31
    fmuls f0, f29, f0
    fdivs f0, f0, f30
    fadds f0, f28, f0
    stfs f0, 0x8(r23)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r21, 0xc8(r1)
    addi r22, r22, 0x4
    addi r26, r26, 0x1
    stw r0, 0xcc(r1)
    lfd f0, 0xc8(r1)
    fsubs f0, f0, f31
    fmuls f0, f29, f0
    fdivs f0, f0, f30
    fadds f0, f28, f0
    stfs f0, 0xc(r23)
lbl_800F003C:
    cmpw r26, r27
    blt lbl_800EFF78
    b lbl_800F0238
lbl_800F0048:
    cmplwi r30, 0x1a
    bne lbl_800F013C
    fsubs f29, f1, f28
    slwi r0, r26, 2
    lfd f31, lbl_8027A058(r2)
    add r22, r31, r0
    lfs f30, lbl_8027A088(r2)
    lis r21, 0x4330
    b lbl_800F0130
lbl_800F006C:
    lwz r3, 0x34(r22)
    lwz r0, 0x0(r29)
    lwz r4, 0x4(r3)
    mulli r3, r0, 0xb4
    lwz r0, 0x3c(r4)
    addi r23, r3, 0x24
    add r23, r0, r23
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r21, 0xe0(r1)
    stw r0, 0xe4(r1)
    lfd f0, 0xe0(r1)
    fsubs f0, f0, f31
    fmuls f0, f29, f0
    fdivs f0, f0, f30
    fadds f0, f28, f0
    stfs f0, 0x0(r23)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r21, 0xd8(r1)
    stw r0, 0xdc(r1)
    lfd f0, 0xd8(r1)
    fsubs f0, f0, f31
    fmuls f0, f29, f0
    fdivs f0, f0, f30
    fadds f0, f28, f0
    stfs f0, 0x4(r23)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r21, 0xd0(r1)
    stw r0, 0xd4(r1)
    lfd f0, 0xd0(r1)
    fsubs f0, f0, f31
    fmuls f0, f29, f0
    fdivs f0, f0, f30
    fadds f0, f28, f0
    stfs f0, 0x8(r23)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r21, 0xc8(r1)
    addi r22, r22, 0x4
    addi r26, r26, 0x1
    stw r0, 0xcc(r1)
    lfd f0, 0xc8(r1)
    fsubs f0, f0, f31
    fmuls f0, f29, f0
    fdivs f0, f0, f30
    fadds f0, f28, f0
    stfs f0, 0xc(r23)
lbl_800F0130:
    cmpw r26, r27
    blt lbl_800F006C
    b lbl_800F0238
lbl_800F013C:
    cmplwi r30, 0x1b
    bne lbl_800F0238
    lfs f0, lbl_8027A04C(r2)
    slwi r0, r26, 2
    lfd f30, lbl_8027A058(r2)
    add r22, r31, r0
    fmuls f28, f0, f28
    lfs f31, lbl_8027A088(r2)
    fmuls f0, f0, f1
    lis r21, 0x4330
    fsubs f29, f0, f28
    b lbl_800F0230
lbl_800F016C:
    lwz r3, 0x34(r22)
    lwz r0, 0x0(r29)
    lwz r4, 0x4(r3)
    mulli r3, r0, 0xb4
    lwz r0, 0x3c(r4)
    addi r23, r3, 0x34
    add r23, r0, r23
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r21, 0xe0(r1)
    stw r0, 0xe4(r1)
    lfd f0, 0xe0(r1)
    fsubs f0, f0, f30
    fmuls f0, f29, f0
    fdivs f0, f0, f31
    fadds f0, f28, f0
    stfs f0, 0x0(r23)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r21, 0xd8(r1)
    stw r0, 0xdc(r1)
    lfd f0, 0xd8(r1)
    fsubs f0, f0, f30
    fmuls f0, f29, f0
    fdivs f0, f0, f31
    fadds f0, f28, f0
    stfs f0, 0x4(r23)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r21, 0xd0(r1)
    stw r0, 0xd4(r1)
    lfd f0, 0xd0(r1)
    fsubs f0, f0, f30
    fmuls f0, f29, f0
    fdivs f0, f0, f31
    fadds f0, f28, f0
    stfs f0, 0x8(r23)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r21, 0xc8(r1)
    addi r22, r22, 0x4
    addi r26, r26, 0x1
    stw r0, 0xcc(r1)
    lfd f0, 0xc8(r1)
    fsubs f0, f0, f30
    fmuls f0, f29, f0
    fdivs f0, f0, f31
    fadds f0, f28, f0
    stfs f0, 0xc(r23)
lbl_800F0230:
    cmpw r26, r27
    blt lbl_800F016C
lbl_800F0238:
    addi r5, r29, 0xc
    b lbl_800F3220
    mr r3, r20
    addi r4, r1, 0x10
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x10(r1)
    mr r22, r3
    lwz r24, 0x0(r4)
    cmpwi r24, 0x0
    bge lbl_800F026C
    lwz r25, 0x54(r31)
    li r24, 0x0
    b lbl_800F0270
lbl_800F026C:
    addi r25, r24, 0x1
lbl_800F0270:
    slwi r0, r24, 2
    lfs f30, lbl_8027A04C(r2)
    lfd f29, lbl_8027A058(r2)
    add r23, r31, r0
    lfs f28, lbl_8027A088(r2)
    lis r21, 0x4330
    b lbl_800F02E4
lbl_800F028C:
    lfs f0, 0x4(r22)
    fmuls f27, f30, f0
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lwz r4, 0x34(r23)
    stw r0, 0xe4(r1)
    addi r23, r23, 0x4
    lfs f0, 0x8(r22)
    addi r24, r24, 0x1
    stw r21, 0xe0(r1)
    lwz r0, 0x0(r22)
    fmsubs f0, f30, f0, f27
    lfd f1, 0xe0(r1)
    mulli r3, r0, 0xb4
    lwz r4, 0x4(r4)
    fsubs f1, f1, f29
    lwz r4, 0x3c(r4)
    addi r0, r3, 0x3c
    fmuls f0, f0, f1
    fdivs f0, f0, f28
    fadds f0, f27, f0
    stfsx f0, r4, r0
lbl_800F02E4:
    cmpw r24, r25
    blt lbl_800F028C
    addi r5, r22, 0xc
    b lbl_800F3220
    mr r3, r20
    addi r4, r1, 0x10
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x10(r1)
    lwz r5, 0x0(r3)
    lwz r4, 0x0(r4)
    cmpwi r4, 0x0
    bge lbl_800F0320
    lwz r0, 0x54(r31)
    li r4, 0x0
    b lbl_800F0324
lbl_800F0320:
    addi r0, r4, 0x1
lbl_800F0324:
    lwz r6, 0x4(r3)
    cmpwi r6, 0x0
    blt lbl_800F040C
    slwi r6, r4, 2
    add r10, r31, r6
    b lbl_800F0400
lbl_800F033C:
    cmpwi r5, 0x0
    bge lbl_800F0358
    lwz r6, 0x34(r10)
    li r11, 0x0
    lwz r6, 0x8(r6)
    lwz r7, 0x38(r6)
    b lbl_800F0360
lbl_800F0358:
    addi r7, r5, 0x1
    mr r11, r5
lbl_800F0360:
    subf r6, r11, r7
    mulli r9, r11, 0xb4
    mtctr r6
    cmpw r11, r7
    bge lbl_800F03F8
lbl_800F0374:
    lwz r7, 0x34(r10)
    addi r6, r9, 0xb0
    lwz r8, 0x4(r3)
    li r12, 0x0
    lwz r7, 0x4(r7)
    lwz r7, 0x3c(r7)
    lwzx r21, r7, r6
    b lbl_800F039C
lbl_800F0394:
    lwz r21, 0x4(r21)
    addi r12, r12, 0x1
lbl_800F039C:
    cmplw r12, r8
    bge lbl_800F03AC
    cmplwi r21, 0x0
    bne lbl_800F0394
lbl_800F03AC:
    cmplwi r21, 0x0
    bne lbl_800F03BC
    li r6, 0x0
    stw r6, 0x1(r0)
lbl_800F03BC:
    lwz r7, 0x14(r21)
    addi r9, r9, 0xb4
    lwz r6, 0x8(r3)
    addi r11, r11, 0x1
    or r6, r7, r6
    stw r6, 0x14(r21)
    lwz r6, 0xc(r3)
    lwz r7, 0x14(r21)
    andc r6, r7, r6
    stw r6, 0x14(r21)
    lwz r7, 0x14(r21)
    lwz r6, 0x10(r3)
    xor r6, r7, r6
    stw r6, 0x14(r21)
    bdnz lbl_800F0374
lbl_800F03F8:
    addi r10, r10, 0x4
    addi r4, r4, 0x1
lbl_800F0400:
    cmpw r4, r0
    blt lbl_800F033C
    b lbl_800F04C0
lbl_800F040C:
    slwi r6, r4, 2
    add r9, r31, r6
    b lbl_800F04B8
lbl_800F0418:
    cmpwi r5, 0x0
    bge lbl_800F0434
    lwz r6, 0x34(r9)
    li r10, 0x0
    lwz r6, 0x8(r6)
    lwz r7, 0x38(r6)
    b lbl_800F043C
lbl_800F0434:
    addi r7, r5, 0x1
    mr r10, r5
lbl_800F043C:
    subf r6, r10, r7
    mulli r8, r10, 0xb4
    mtctr r6
    cmpw r10, r7
    bge lbl_800F04B0
lbl_800F0450:
    lwz r7, 0x34(r9)
    addi r6, r8, 0xb0
    lwz r7, 0x4(r7)
    lwz r7, 0x3c(r7)
    lwzx r11, r7, r6
    b lbl_800F049C
lbl_800F0468:
    lwz r7, 0x14(r11)
    lwz r6, 0x8(r3)
    or r6, r7, r6
    stw r6, 0x14(r11)
    lwz r6, 0xc(r3)
    lwz r7, 0x14(r11)
    andc r6, r7, r6
    stw r6, 0x14(r11)
    lwz r7, 0x14(r11)
    lwz r6, 0x10(r3)
    xor r6, r7, r6
    stw r6, 0x14(r11)
    lwz r11, 0x4(r11)
lbl_800F049C:
    cmplwi r11, 0x0
    bne lbl_800F0468
    addi r8, r8, 0xb4
    addi r10, r10, 0x1
    bdnz lbl_800F0450
lbl_800F04B0:
    addi r9, r9, 0x4
    addi r4, r4, 0x1
lbl_800F04B8:
    cmpw r4, r0
    blt lbl_800F0418
lbl_800F04C0:
    addi r5, r3, 0x14
    b lbl_800F3220
    mr r3, r20
    addi r4, r1, 0x10
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x10(r1)
    mr r29, r3
    lwz r26, 0x0(r4)
    cmpwi r26, 0x0
    bge lbl_800F04F4
    lwz r27, 0x54(r31)
    li r26, 0x0
    b lbl_800F04F8
lbl_800F04F4:
    addi r27, r26, 0x1
lbl_800F04F8:
    lwz r0, 0x8(r29)
    cmplwi r0, 0x0
    bne lbl_800F0558
    slwi r0, r26, 2
    add r21, r31, r0
    b lbl_800F054C
lbl_800F0510:
    lwz r3, 0x8(r31)
    lwz r4, 0x4(r29)
    lwz r3, 0x110(r3)
    bl fn_800B7D80
    lwz r5, 0x34(r21)
    mr r4, r3
    lwz r0, 0x0(r29)
    lwz r5, 0x4(r5)
    mulli r3, r0, 0xb4
    lwz r0, 0x3c(r5)
    addi r3, r3, 0x74
    add r3, r0, r3
    bl call_PSMTXCopy
    addi r21, r21, 0x4
    addi r26, r26, 0x1
lbl_800F054C:
    cmpw r26, r27
    blt lbl_800F0510
    b lbl_800F05B8
lbl_800F0558:
    lwz r3, 0x8(r31)
    lwz r4, 0x4(r29)
    lwz r3, 0x110(r3)
    bl fn_800B7D80
    mr r4, r3
    addi r3, r1, 0x20
    bl fn_800EEBEC
    slwi r0, r26, 2
    add r21, r31, r0
    b lbl_800F05B0
lbl_800F0580:
    lwz r3, 0x34(r21)
    addi r5, r1, 0x20
    lwz r0, 0x0(r29)
    lwz r4, 0x4(r3)
    mulli r3, r0, 0xb4
    lwz r0, 0x3c(r4)
    addi r3, r3, 0x74
    add r3, r0, r3
    mr r4, r3
    bl fn_800F3364
    addi r21, r21, 0x4
    addi r26, r26, 0x1
lbl_800F05B0:
    cmpw r26, r27
    blt lbl_800F0580
lbl_800F05B8:
    addi r5, r29, 0xc
    b lbl_800F3220
    mr r3, r20
    addi r4, r1, 0x10
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x10(r1)
    lwz r4, 0x0(r4)
    cmpwi r4, 0x0
    bge lbl_800F05E8
    lwz r5, 0x54(r31)
    li r4, 0x0
    b lbl_800F05EC
lbl_800F05E8:
    addi r5, r4, 0x1
lbl_800F05EC:
    cmpw r4, r5
    slwi r0, r4, 2
    add r8, r31, r0
    subf r4, r4, r5
    bge lbl_800F06DC
    srwi. r0, r4, 2
    mtctr r0
    beq lbl_800F06AC
lbl_800F060C:
    lwz r6, 0x34(r8)
    lwz r0, 0x0(r3)
    lwz r7, 0x8(r31)
    mulli r5, r0, 0xb4
    lwz r6, 0x4(r6)
    lfs f0, 0x174(r7)
    lwz r6, 0x3c(r6)
    addi r0, r5, 0x90
    stfsx f0, r6, r0
    lwz r6, 0x38(r8)
    lwz r0, 0x0(r3)
    lwz r7, 0x8(r31)
    mulli r5, r0, 0xb4
    lwz r6, 0x4(r6)
    lfs f0, 0x174(r7)
    lwz r6, 0x3c(r6)
    addi r0, r5, 0x90
    stfsx f0, r6, r0
    lwz r6, 0x3c(r8)
    lwz r0, 0x0(r3)
    lwz r7, 0x8(r31)
    mulli r5, r0, 0xb4
    lwz r6, 0x4(r6)
    lfs f0, 0x174(r7)
    lwz r6, 0x3c(r6)
    addi r0, r5, 0x90
    stfsx f0, r6, r0
    lwz r6, 0x40(r8)
    addi r8, r8, 0x10
    lwz r0, 0x0(r3)
    lwz r7, 0x8(r31)
    mulli r5, r0, 0xb4
    lwz r6, 0x4(r6)
    lfs f0, 0x174(r7)
    lwz r6, 0x3c(r6)
    addi r0, r5, 0x90
    stfsx f0, r6, r0
    bdnz lbl_800F060C
    andi. r4, r4, 0x3
    beq lbl_800F06DC
lbl_800F06AC:
    mtctr r4
lbl_800F06B0:
    lwz r6, 0x34(r8)
    addi r8, r8, 0x4
    lwz r0, 0x0(r3)
    lwz r7, 0x8(r31)
    mulli r5, r0, 0xb4
    lwz r6, 0x4(r6)
    lfs f0, 0x174(r7)
    lwz r6, 0x3c(r6)
    addi r0, r5, 0x90
    stfsx f0, r6, r0
    bdnz lbl_800F06B0
lbl_800F06DC:
    addi r5, r3, 0x4
    b lbl_800F3220
    mr r3, r20
    addi r4, r1, 0x10
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r29, r3
    li r3, 0x0
    bl fn_8001D71C
    lwz r4, 0x10(r1)
    mr r5, r3
    lwz r26, 0x0(r4)
    cmpwi r26, 0x0
    bge lbl_800F071C
    lwz r27, 0x54(r31)
    li r26, 0x0
    b lbl_800F0720
lbl_800F071C:
    addi r27, r26, 0x1
lbl_800F0720:
    addi r3, r1, 0x98
    addi r4, r5, 0x54
    bl call_PSMTXTranspose
    slwi r0, r26, 2
    add r30, r31, r0
    b lbl_800F07B8
lbl_800F0738:
    lwz r3, 0x34(r30)
    addi r5, r1, 0x98
    lwz r0, 0x0(r29)
    li r4, 0x0
    lwz r6, 0x4(r3)
    mulli r3, r0, 0xb4
    lwz r0, 0x3c(r6)
    addi r3, r3, 0x74
    add r3, r0, r3
    bl fn_800F3310
    lwz r3, 0x34(r30)
    addi r5, r1, 0x98
    lwz r0, 0x0(r29)
    li r4, 0x1
    lwz r6, 0x4(r3)
    mulli r3, r0, 0xb4
    lwz r0, 0x3c(r6)
    addi r3, r3, 0x74
    add r3, r0, r3
    bl fn_800F3310
    lwz r3, 0x34(r30)
    addi r5, r1, 0x98
    lwz r0, 0x0(r29)
    li r4, 0x2
    lwz r6, 0x4(r3)
    mulli r3, r0, 0xb4
    lwz r0, 0x3c(r6)
    addi r3, r3, 0x74
    add r3, r0, r3
    bl fn_800F3310
    addi r30, r30, 0x4
    addi r26, r26, 0x1
lbl_800F07B8:
    cmpw r26, r27
    blt lbl_800F0738
    addi r5, r29, 0x4
    b lbl_800F3220
    mr r3, r20
    mr r6, r5
    addi r4, r1, 0x10
    addi r5, r1, 0xc
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    lwz r6, 0x4(r3)
    lwz r4, 0x0(r4)
    cmpwi r4, 0x0
    bge lbl_800F07FC
    lwz r0, 0x54(r31)
    li r4, 0x0
    b lbl_800F0800
lbl_800F07FC:
    addi r0, r4, 0x1
lbl_800F0800:
    srawi r5, r6, 16
    clrlwi r5, r5, 16
    cmpwi r5, 0x80
    beq lbl_800F0B1C
    bge lbl_800F0820
    cmpwi r5, 0x40
    beq lbl_800F082C
    b lbl_800F1140
lbl_800F0820:
    cmpwi r5, 0x100
    beq lbl_800F0E0C
    b lbl_800F1140
lbl_800F082C:
    clrlwi. r5, r6, 31
    clrlwi r9, r6, 16
    beq lbl_800F0928
    cmpw r4, r0
    slwi r5, r4, 2
    add r10, r31, r5
    subf r6, r4, r0
    bge lbl_800F0928
    srwi. r5, r6, 2
    mtctr r5
    beq lbl_800F08F8
lbl_800F0858:
    lwz r7, 0x34(r10)
    lwz r5, 0x0(r3)
    lwz r8, 0xc(r1)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    lfs f0, 0x0(r8)
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x4
    stfsx f0, r7, r5
    lwz r7, 0x38(r10)
    lwz r5, 0x0(r3)
    lwz r8, 0xc(r1)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    lfs f0, 0x0(r8)
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x4
    stfsx f0, r7, r5
    lwz r7, 0x3c(r10)
    lwz r5, 0x0(r3)
    lwz r8, 0xc(r1)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    lfs f0, 0x0(r8)
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x4
    stfsx f0, r7, r5
    lwz r7, 0x40(r10)
    addi r10, r10, 0x10
    lwz r5, 0x0(r3)
    lwz r8, 0xc(r1)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    lfs f0, 0x0(r8)
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x4
    stfsx f0, r7, r5
    bdnz lbl_800F0858
    andi. r6, r6, 0x3
    beq lbl_800F0928
lbl_800F08F8:
    mtctr r6
lbl_800F08FC:
    lwz r7, 0x34(r10)
    addi r10, r10, 0x4
    lwz r5, 0x0(r3)
    lwz r8, 0xc(r1)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    lfs f0, 0x0(r8)
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x4
    stfsx f0, r7, r5
    bdnz lbl_800F08FC
lbl_800F0928:
    rlwinm. r5, r9, 0, 30, 30
    beq lbl_800F0A20
    cmpw r4, r0
    slwi r5, r4, 2
    add r10, r31, r5
    subf r6, r4, r0
    bge lbl_800F0A20
    srwi. r5, r6, 2
    mtctr r5
    beq lbl_800F09F0
lbl_800F0950:
    lwz r7, 0x34(r10)
    lwz r5, 0x0(r3)
    lwz r8, 0xc(r1)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    lfs f0, 0x0(r8)
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x8
    stfsx f0, r7, r5
    lwz r7, 0x38(r10)
    lwz r5, 0x0(r3)
    lwz r8, 0xc(r1)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    lfs f0, 0x0(r8)
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x8
    stfsx f0, r7, r5
    lwz r7, 0x3c(r10)
    lwz r5, 0x0(r3)
    lwz r8, 0xc(r1)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    lfs f0, 0x0(r8)
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x8
    stfsx f0, r7, r5
    lwz r7, 0x40(r10)
    addi r10, r10, 0x10
    lwz r5, 0x0(r3)
    lwz r8, 0xc(r1)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    lfs f0, 0x0(r8)
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x8
    stfsx f0, r7, r5
    bdnz lbl_800F0950
    andi. r6, r6, 0x3
    beq lbl_800F0A20
lbl_800F09F0:
    mtctr r6
lbl_800F09F4:
    lwz r7, 0x34(r10)
    addi r10, r10, 0x4
    lwz r5, 0x0(r3)
    lwz r8, 0xc(r1)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    lfs f0, 0x0(r8)
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x8
    stfsx f0, r7, r5
    bdnz lbl_800F09F4
lbl_800F0A20:
    rlwinm. r5, r9, 0, 29, 29
    beq lbl_800F1140
    cmpw r4, r0
    slwi r5, r4, 2
    add r8, r31, r5
    subf r4, r4, r0
    bge lbl_800F1140
    srwi. r0, r4, 2
    mtctr r0
    beq lbl_800F0AE8
lbl_800F0A48:
    lwz r6, 0x34(r8)
    lwz r0, 0x0(r3)
    lwz r7, 0xc(r1)
    mulli r5, r0, 0xb4
    lwz r6, 0x4(r6)
    lfs f0, 0x0(r7)
    lwz r6, 0x3c(r6)
    addi r0, r5, 0xc
    stfsx f0, r6, r0
    lwz r6, 0x38(r8)
    lwz r0, 0x0(r3)
    lwz r7, 0xc(r1)
    mulli r5, r0, 0xb4
    lwz r6, 0x4(r6)
    lfs f0, 0x0(r7)
    lwz r6, 0x3c(r6)
    addi r0, r5, 0xc
    stfsx f0, r6, r0
    lwz r6, 0x3c(r8)
    lwz r0, 0x0(r3)
    lwz r7, 0xc(r1)
    mulli r5, r0, 0xb4
    lwz r6, 0x4(r6)
    lfs f0, 0x0(r7)
    lwz r6, 0x3c(r6)
    addi r0, r5, 0xc
    stfsx f0, r6, r0
    lwz r6, 0x40(r8)
    addi r8, r8, 0x10
    lwz r0, 0x0(r3)
    lwz r7, 0xc(r1)
    mulli r5, r0, 0xb4
    lwz r6, 0x4(r6)
    lfs f0, 0x0(r7)
    lwz r6, 0x3c(r6)
    addi r0, r5, 0xc
    stfsx f0, r6, r0
    bdnz lbl_800F0A48
    andi. r4, r4, 0x3
    beq lbl_800F1140
lbl_800F0AE8:
    mtctr r4
lbl_800F0AEC:
    lwz r6, 0x34(r8)
    addi r8, r8, 0x4
    lwz r0, 0x0(r3)
    lwz r7, 0xc(r1)
    mulli r5, r0, 0xb4
    lwz r6, 0x4(r6)
    lfs f0, 0x0(r7)
    lwz r6, 0x3c(r6)
    addi r0, r5, 0xc
    stfsx f0, r6, r0
    bdnz lbl_800F0AEC
    b lbl_800F1140
lbl_800F0B1C:
    clrlwi. r5, r6, 31
    clrlwi r9, r6, 16
    beq lbl_800F0C18
    cmpw r4, r0
    slwi r5, r4, 2
    add r10, r31, r5
    subf r6, r4, r0
    bge lbl_800F0C18
    srwi. r5, r6, 2
    mtctr r5
    beq lbl_800F0BE8
lbl_800F0B48:
    lwz r7, 0x34(r10)
    lwz r5, 0x0(r3)
    lwz r8, 0xc(r1)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    lfs f0, 0x0(r8)
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x14
    stfsx f0, r7, r5
    lwz r7, 0x38(r10)
    lwz r5, 0x0(r3)
    lwz r8, 0xc(r1)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    lfs f0, 0x0(r8)
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x14
    stfsx f0, r7, r5
    lwz r7, 0x3c(r10)
    lwz r5, 0x0(r3)
    lwz r8, 0xc(r1)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    lfs f0, 0x0(r8)
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x14
    stfsx f0, r7, r5
    lwz r7, 0x40(r10)
    addi r10, r10, 0x10
    lwz r5, 0x0(r3)
    lwz r8, 0xc(r1)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    lfs f0, 0x0(r8)
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x14
    stfsx f0, r7, r5
    bdnz lbl_800F0B48
    andi. r6, r6, 0x3
    beq lbl_800F0C18
lbl_800F0BE8:
    mtctr r6
lbl_800F0BEC:
    lwz r7, 0x34(r10)
    addi r10, r10, 0x4
    lwz r5, 0x0(r3)
    lwz r8, 0xc(r1)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    lfs f0, 0x0(r8)
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x14
    stfsx f0, r7, r5
    bdnz lbl_800F0BEC
lbl_800F0C18:
    rlwinm. r5, r9, 0, 30, 30
    beq lbl_800F0D10
    cmpw r4, r0
    slwi r5, r4, 2
    add r10, r31, r5
    subf r6, r4, r0
    bge lbl_800F0D10
    srwi. r5, r6, 2
    mtctr r5
    beq lbl_800F0CE0
lbl_800F0C40:
    lwz r7, 0x34(r10)
    lwz r5, 0x0(r3)
    lwz r8, 0xc(r1)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    lfs f0, 0x0(r8)
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x18
    stfsx f0, r7, r5
    lwz r7, 0x38(r10)
    lwz r5, 0x0(r3)
    lwz r8, 0xc(r1)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    lfs f0, 0x0(r8)
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x18
    stfsx f0, r7, r5
    lwz r7, 0x3c(r10)
    lwz r5, 0x0(r3)
    lwz r8, 0xc(r1)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    lfs f0, 0x0(r8)
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x18
    stfsx f0, r7, r5
    lwz r7, 0x40(r10)
    addi r10, r10, 0x10
    lwz r5, 0x0(r3)
    lwz r8, 0xc(r1)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    lfs f0, 0x0(r8)
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x18
    stfsx f0, r7, r5
    bdnz lbl_800F0C40
    andi. r6, r6, 0x3
    beq lbl_800F0D10
lbl_800F0CE0:
    mtctr r6
lbl_800F0CE4:
    lwz r7, 0x34(r10)
    addi r10, r10, 0x4
    lwz r5, 0x0(r3)
    lwz r8, 0xc(r1)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    lfs f0, 0x0(r8)
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x18
    stfsx f0, r7, r5
    bdnz lbl_800F0CE4
lbl_800F0D10:
    rlwinm. r5, r9, 0, 29, 29
    beq lbl_800F1140
    cmpw r4, r0
    slwi r5, r4, 2
    add r8, r31, r5
    subf r4, r4, r0
    bge lbl_800F1140
    srwi. r0, r4, 2
    mtctr r0
    beq lbl_800F0DD8
lbl_800F0D38:
    lwz r6, 0x34(r8)
    lwz r0, 0x0(r3)
    lwz r7, 0xc(r1)
    mulli r5, r0, 0xb4
    lwz r6, 0x4(r6)
    lfs f0, 0x0(r7)
    lwz r6, 0x3c(r6)
    addi r0, r5, 0x1c
    stfsx f0, r6, r0
    lwz r6, 0x38(r8)
    lwz r0, 0x0(r3)
    lwz r7, 0xc(r1)
    mulli r5, r0, 0xb4
    lwz r6, 0x4(r6)
    lfs f0, 0x0(r7)
    lwz r6, 0x3c(r6)
    addi r0, r5, 0x1c
    stfsx f0, r6, r0
    lwz r6, 0x3c(r8)
    lwz r0, 0x0(r3)
    lwz r7, 0xc(r1)
    mulli r5, r0, 0xb4
    lwz r6, 0x4(r6)
    lfs f0, 0x0(r7)
    lwz r6, 0x3c(r6)
    addi r0, r5, 0x1c
    stfsx f0, r6, r0
    lwz r6, 0x40(r8)
    addi r8, r8, 0x10
    lwz r0, 0x0(r3)
    lwz r7, 0xc(r1)
    mulli r5, r0, 0xb4
    lwz r6, 0x4(r6)
    lfs f0, 0x0(r7)
    lwz r6, 0x3c(r6)
    addi r0, r5, 0x1c
    stfsx f0, r6, r0
    bdnz lbl_800F0D38
    andi. r4, r4, 0x3
    beq lbl_800F1140
lbl_800F0DD8:
    mtctr r4
lbl_800F0DDC:
    lwz r6, 0x34(r8)
    addi r8, r8, 0x4
    lwz r0, 0x0(r3)
    lwz r7, 0xc(r1)
    mulli r5, r0, 0xb4
    lwz r6, 0x4(r6)
    lfs f0, 0x0(r7)
    lwz r6, 0x3c(r6)
    addi r0, r5, 0x1c
    stfsx f0, r6, r0
    bdnz lbl_800F0DDC
    b lbl_800F1140
lbl_800F0E0C:
    clrlwi. r5, r6, 31
    clrlwi r9, r6, 16
    beq lbl_800F0F20
    cmpw r4, r0
    slwi r5, r4, 2
    lfs f1, lbl_8027A04C(r2)
    add r10, r31, r5
    subf r6, r4, r0
    bge lbl_800F0F20
    srwi. r5, r6, 2
    mtctr r5
    beq lbl_800F0EEC
lbl_800F0E3C:
    lwz r8, 0xc(r1)
    lwz r7, 0x34(r10)
    lwz r5, 0x0(r3)
    lfs f0, 0x0(r8)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    fmuls f0, f1, f0
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x34
    stfsx f0, r7, r5
    lwz r8, 0xc(r1)
    lwz r7, 0x38(r10)
    lwz r5, 0x0(r3)
    lfs f0, 0x0(r8)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    fmuls f0, f1, f0
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x34
    stfsx f0, r7, r5
    lwz r8, 0xc(r1)
    lwz r7, 0x3c(r10)
    lwz r5, 0x0(r3)
    lfs f0, 0x0(r8)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    fmuls f0, f1, f0
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x34
    stfsx f0, r7, r5
    lwz r7, 0x40(r10)
    addi r10, r10, 0x10
    lwz r8, 0xc(r1)
    lwz r5, 0x0(r3)
    lfs f0, 0x0(r8)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    fmuls f0, f1, f0
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x34
    stfsx f0, r7, r5
    bdnz lbl_800F0E3C
    andi. r6, r6, 0x3
    beq lbl_800F0F20
lbl_800F0EEC:
    mtctr r6
lbl_800F0EF0:
    lwz r8, 0xc(r1)
    lwz r7, 0x34(r10)
    addi r10, r10, 0x4
    lwz r5, 0x0(r3)
    lfs f0, 0x0(r8)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    fmuls f0, f1, f0
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x34
    stfsx f0, r7, r5
    bdnz lbl_800F0EF0
lbl_800F0F20:
    rlwinm. r5, r9, 0, 30, 30
    beq lbl_800F1030
    cmpw r4, r0
    slwi r5, r4, 2
    lfs f1, lbl_8027A04C(r2)
    add r10, r31, r5
    subf r6, r4, r0
    bge lbl_800F1030
    srwi. r5, r6, 2
    mtctr r5
    beq lbl_800F0FFC
lbl_800F0F4C:
    lwz r8, 0xc(r1)
    lwz r7, 0x34(r10)
    lwz r5, 0x0(r3)
    lfs f0, 0x0(r8)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    fmuls f0, f1, f0
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x38
    stfsx f0, r7, r5
    lwz r8, 0xc(r1)
    lwz r7, 0x38(r10)
    lwz r5, 0x0(r3)
    lfs f0, 0x0(r8)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    fmuls f0, f1, f0
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x38
    stfsx f0, r7, r5
    lwz r8, 0xc(r1)
    lwz r7, 0x3c(r10)
    lwz r5, 0x0(r3)
    lfs f0, 0x0(r8)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    fmuls f0, f1, f0
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x38
    stfsx f0, r7, r5
    lwz r7, 0x40(r10)
    addi r10, r10, 0x10
    lwz r8, 0xc(r1)
    lwz r5, 0x0(r3)
    lfs f0, 0x0(r8)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    fmuls f0, f1, f0
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x38
    stfsx f0, r7, r5
    bdnz lbl_800F0F4C
    andi. r6, r6, 0x3
    beq lbl_800F1030
lbl_800F0FFC:
    mtctr r6
lbl_800F1000:
    lwz r8, 0xc(r1)
    lwz r7, 0x34(r10)
    addi r10, r10, 0x4
    lwz r5, 0x0(r3)
    lfs f0, 0x0(r8)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    fmuls f0, f1, f0
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x38
    stfsx f0, r7, r5
    bdnz lbl_800F1000
lbl_800F1030:
    rlwinm. r5, r9, 0, 29, 29
    beq lbl_800F1140
    cmpw r4, r0
    slwi r5, r4, 2
    lfs f1, lbl_8027A04C(r2)
    add r7, r31, r5
    subf r4, r4, r0
    bge lbl_800F1140
    srwi. r0, r4, 2
    mtctr r0
    beq lbl_800F110C
lbl_800F105C:
    lwz r5, 0xc(r1)
    lwz r6, 0x34(r7)
    lfs f0, 0x0(r5)
    lwz r0, 0x0(r3)
    lwz r6, 0x4(r6)
    fmuls f0, f1, f0
    mulli r5, r0, 0xb4
    lwz r6, 0x3c(r6)
    addi r0, r5, 0x3c
    stfsx f0, r6, r0
    lwz r5, 0xc(r1)
    lwz r6, 0x38(r7)
    lfs f0, 0x0(r5)
    lwz r0, 0x0(r3)
    lwz r6, 0x4(r6)
    fmuls f0, f1, f0
    mulli r5, r0, 0xb4
    lwz r6, 0x3c(r6)
    addi r0, r5, 0x3c
    stfsx f0, r6, r0
    lwz r5, 0xc(r1)
    lwz r6, 0x3c(r7)
    lfs f0, 0x0(r5)
    lwz r0, 0x0(r3)
    lwz r6, 0x4(r6)
    fmuls f0, f1, f0
    mulli r5, r0, 0xb4
    lwz r6, 0x3c(r6)
    addi r0, r5, 0x3c
    stfsx f0, r6, r0
    lwz r6, 0x40(r7)
    addi r7, r7, 0x10
    lwz r5, 0xc(r1)
    lwz r6, 0x4(r6)
    lfs f0, 0x0(r5)
    lwz r0, 0x0(r3)
    fmuls f0, f1, f0
    lwz r6, 0x3c(r6)
    mulli r5, r0, 0xb4
    addi r0, r5, 0x3c
    stfsx f0, r6, r0
    bdnz lbl_800F105C
    andi. r4, r4, 0x3
    beq lbl_800F1140
lbl_800F110C:
    mtctr r4
lbl_800F1110:
    lwz r5, 0xc(r1)
    lwz r6, 0x34(r7)
    addi r7, r7, 0x4
    lfs f0, 0x0(r5)
    lwz r0, 0x0(r3)
    lwz r6, 0x4(r6)
    fmuls f0, f1, f0
    mulli r5, r0, 0xb4
    lwz r6, 0x3c(r6)
    addi r0, r5, 0x3c
    stfsx f0, r6, r0
    bdnz lbl_800F1110
lbl_800F1140:
    addi r5, r3, 0x8
    b lbl_800F3220
    mr r3, r20
    mr r6, r5
    addi r4, r1, 0x10
    addi r5, r1, 0xc
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    lwz r6, 0x4(r3)
    lwz r4, 0x0(r4)
    cmpwi r4, 0x0
    bge lbl_800F117C
    lwz r0, 0x54(r31)
    li r4, 0x0
    b lbl_800F1180
lbl_800F117C:
    addi r0, r4, 0x1
lbl_800F1180:
    cmplwi r30, 0x22
    bne lbl_800F1190
    lfs f0, lbl_8027A068(r2)
    b lbl_800F1194
lbl_800F1190:
    lfs f0, lbl_8027A0A0(r2)
lbl_800F1194:
    srawi r5, r6, 16
    clrlwi r5, r5, 16
    cmpwi r5, 0x80
    beq lbl_800F1528
    bge lbl_800F11B4
    cmpwi r5, 0x40
    beq lbl_800F11C0
    b lbl_800F1C3C
lbl_800F11B4:
    cmpwi r5, 0x100
    beq lbl_800F1890
    b lbl_800F1C3C
lbl_800F11C0:
    clrlwi. r5, r6, 31
    clrlwi r9, r6, 16
    beq lbl_800F12E4
    cmpw r4, r0
    slwi r5, r4, 2
    add r10, r31, r5
    subf r6, r4, r0
    bge lbl_800F12E4
    srwi. r5, r6, 2
    mtctr r5
    beq lbl_800F12AC
lbl_800F11EC:
    lwz r7, 0x34(r10)
    lwz r5, 0x0(r3)
    lwz r7, 0x4(r7)
    mulli r5, r5, 0xb4
    lwz r8, 0xc(r1)
    lwz r7, 0x3c(r7)
    lfs f2, 0x0(r8)
    addi r5, r5, 0x4
    lfsx f1, r7, r5
    fmadds f1, f2, f0, f1
    stfsx f1, r7, r5
    lwz r7, 0x38(r10)
    lwz r5, 0x0(r3)
    lwz r7, 0x4(r7)
    mulli r5, r5, 0xb4
    lwz r8, 0xc(r1)
    lwz r7, 0x3c(r7)
    lfs f2, 0x0(r8)
    addi r5, r5, 0x4
    lfsx f1, r7, r5
    fmadds f1, f2, f0, f1
    stfsx f1, r7, r5
    lwz r7, 0x3c(r10)
    lwz r5, 0x0(r3)
    lwz r7, 0x4(r7)
    mulli r5, r5, 0xb4
    lwz r8, 0xc(r1)
    lwz r7, 0x3c(r7)
    lfs f2, 0x0(r8)
    addi r5, r5, 0x4
    lfsx f1, r7, r5
    fmadds f1, f2, f0, f1
    stfsx f1, r7, r5
    lwz r7, 0x40(r10)
    addi r10, r10, 0x10
    lwz r5, 0x0(r3)
    lwz r7, 0x4(r7)
    mulli r5, r5, 0xb4
    lwz r8, 0xc(r1)
    lwz r7, 0x3c(r7)
    lfs f2, 0x0(r8)
    addi r5, r5, 0x4
    lfsx f1, r7, r5
    fmadds f1, f2, f0, f1
    stfsx f1, r7, r5
    bdnz lbl_800F11EC
    andi. r6, r6, 0x3
    beq lbl_800F12E4
lbl_800F12AC:
    mtctr r6
lbl_800F12B0:
    lwz r7, 0x34(r10)
    addi r10, r10, 0x4
    lwz r5, 0x0(r3)
    lwz r7, 0x4(r7)
    mulli r5, r5, 0xb4
    lwz r8, 0xc(r1)
    lwz r7, 0x3c(r7)
    lfs f2, 0x0(r8)
    addi r5, r5, 0x4
    lfsx f1, r7, r5
    fmadds f1, f2, f0, f1
    stfsx f1, r7, r5
    bdnz lbl_800F12B0
lbl_800F12E4:
    rlwinm. r5, r9, 0, 30, 30
    beq lbl_800F1404
    cmpw r4, r0
    slwi r5, r4, 2
    add r10, r31, r5
    subf r6, r4, r0
    bge lbl_800F1404
    srwi. r5, r6, 2
    mtctr r5
    beq lbl_800F13CC
lbl_800F130C:
    lwz r7, 0x34(r10)
    lwz r5, 0x0(r3)
    lwz r7, 0x4(r7)
    mulli r5, r5, 0xb4
    lwz r8, 0xc(r1)
    lwz r7, 0x3c(r7)
    lfs f2, 0x0(r8)
    addi r5, r5, 0x8
    lfsx f1, r7, r5
    fmadds f1, f2, f0, f1
    stfsx f1, r7, r5
    lwz r7, 0x38(r10)
    lwz r5, 0x0(r3)
    lwz r7, 0x4(r7)
    mulli r5, r5, 0xb4
    lwz r8, 0xc(r1)
    lwz r7, 0x3c(r7)
    lfs f2, 0x0(r8)
    addi r5, r5, 0x8
    lfsx f1, r7, r5
    fmadds f1, f2, f0, f1
    stfsx f1, r7, r5
    lwz r7, 0x3c(r10)
    lwz r5, 0x0(r3)
    lwz r7, 0x4(r7)
    mulli r5, r5, 0xb4
    lwz r8, 0xc(r1)
    lwz r7, 0x3c(r7)
    lfs f2, 0x0(r8)
    addi r5, r5, 0x8
    lfsx f1, r7, r5
    fmadds f1, f2, f0, f1
    stfsx f1, r7, r5
    lwz r7, 0x40(r10)
    addi r10, r10, 0x10
    lwz r5, 0x0(r3)
    lwz r7, 0x4(r7)
    mulli r5, r5, 0xb4
    lwz r8, 0xc(r1)
    lwz r7, 0x3c(r7)
    lfs f2, 0x0(r8)
    addi r5, r5, 0x8
    lfsx f1, r7, r5
    fmadds f1, f2, f0, f1
    stfsx f1, r7, r5
    bdnz lbl_800F130C
    andi. r6, r6, 0x3
    beq lbl_800F1404
lbl_800F13CC:
    mtctr r6
lbl_800F13D0:
    lwz r7, 0x34(r10)
    addi r10, r10, 0x4
    lwz r5, 0x0(r3)
    lwz r7, 0x4(r7)
    mulli r5, r5, 0xb4
    lwz r8, 0xc(r1)
    lwz r7, 0x3c(r7)
    lfs f2, 0x0(r8)
    addi r5, r5, 0x8
    lfsx f1, r7, r5
    fmadds f1, f2, f0, f1
    stfsx f1, r7, r5
    bdnz lbl_800F13D0
lbl_800F1404:
    rlwinm. r5, r9, 0, 29, 29
    beq lbl_800F1C3C
    cmpw r4, r0
    slwi r5, r4, 2
    add r8, r31, r5
    subf r4, r4, r0
    bge lbl_800F1C3C
    srwi. r0, r4, 2
    mtctr r0
    beq lbl_800F14EC
lbl_800F142C:
    lwz r5, 0x34(r8)
    lwz r0, 0x0(r3)
    lwz r6, 0x4(r5)
    mulli r5, r0, 0xb4
    lwz r7, 0xc(r1)
    lwz r6, 0x3c(r6)
    lfs f2, 0x0(r7)
    addi r0, r5, 0xc
    lfsx f1, r6, r0
    fmadds f1, f2, f0, f1
    stfsx f1, r6, r0
    lwz r5, 0x38(r8)
    lwz r0, 0x0(r3)
    lwz r6, 0x4(r5)
    mulli r5, r0, 0xb4
    lwz r7, 0xc(r1)
    lwz r6, 0x3c(r6)
    lfs f2, 0x0(r7)
    addi r0, r5, 0xc
    lfsx f1, r6, r0
    fmadds f1, f2, f0, f1
    stfsx f1, r6, r0
    lwz r5, 0x3c(r8)
    lwz r0, 0x0(r3)
    lwz r6, 0x4(r5)
    mulli r5, r0, 0xb4
    lwz r7, 0xc(r1)
    lwz r6, 0x3c(r6)
    lfs f2, 0x0(r7)
    addi r0, r5, 0xc
    lfsx f1, r6, r0
    fmadds f1, f2, f0, f1
    stfsx f1, r6, r0
    lwz r5, 0x40(r8)
    addi r8, r8, 0x10
    lwz r7, 0xc(r1)
    lwz r6, 0x4(r5)
    lwz r0, 0x0(r3)
    lwz r6, 0x3c(r6)
    mulli r5, r0, 0xb4
    lfs f2, 0x0(r7)
    addi r0, r5, 0xc
    lfsx f1, r6, r0
    fmadds f1, f2, f0, f1
    stfsx f1, r6, r0
    bdnz lbl_800F142C
    andi. r4, r4, 0x3
    beq lbl_800F1C3C
lbl_800F14EC:
    mtctr r4
lbl_800F14F0:
    lwz r5, 0x34(r8)
    addi r8, r8, 0x4
    lwz r0, 0x0(r3)
    lwz r6, 0x4(r5)
    mulli r5, r0, 0xb4
    lwz r7, 0xc(r1)
    lwz r6, 0x3c(r6)
    lfs f2, 0x0(r7)
    addi r0, r5, 0xc
    lfsx f1, r6, r0
    fmadds f1, f2, f0, f1
    stfsx f1, r6, r0
    bdnz lbl_800F14F0
    b lbl_800F1C3C
lbl_800F1528:
    clrlwi. r5, r6, 31
    clrlwi r9, r6, 16
    beq lbl_800F164C
    cmpw r4, r0
    slwi r5, r4, 2
    add r10, r31, r5
    subf r6, r4, r0
    bge lbl_800F164C
    srwi. r5, r6, 2
    mtctr r5
    beq lbl_800F1614
lbl_800F1554:
    lwz r7, 0x34(r10)
    lwz r5, 0x0(r3)
    lwz r7, 0x4(r7)
    mulli r5, r5, 0xb4
    lwz r8, 0xc(r1)
    lwz r7, 0x3c(r7)
    lfs f2, 0x0(r8)
    addi r5, r5, 0x14
    lfsx f1, r7, r5
    fmadds f1, f2, f0, f1
    stfsx f1, r7, r5
    lwz r7, 0x38(r10)
    lwz r5, 0x0(r3)
    lwz r7, 0x4(r7)
    mulli r5, r5, 0xb4
    lwz r8, 0xc(r1)
    lwz r7, 0x3c(r7)
    lfs f2, 0x0(r8)
    addi r5, r5, 0x14
    lfsx f1, r7, r5
    fmadds f1, f2, f0, f1
    stfsx f1, r7, r5
    lwz r7, 0x3c(r10)
    lwz r5, 0x0(r3)
    lwz r7, 0x4(r7)
    mulli r5, r5, 0xb4
    lwz r8, 0xc(r1)
    lwz r7, 0x3c(r7)
    lfs f2, 0x0(r8)
    addi r5, r5, 0x14
    lfsx f1, r7, r5
    fmadds f1, f2, f0, f1
    stfsx f1, r7, r5
    lwz r7, 0x40(r10)
    addi r10, r10, 0x10
    lwz r5, 0x0(r3)
    lwz r7, 0x4(r7)
    mulli r5, r5, 0xb4
    lwz r8, 0xc(r1)
    lwz r7, 0x3c(r7)
    lfs f2, 0x0(r8)
    addi r5, r5, 0x14
    lfsx f1, r7, r5
    fmadds f1, f2, f0, f1
    stfsx f1, r7, r5
    bdnz lbl_800F1554
    andi. r6, r6, 0x3
    beq lbl_800F164C
lbl_800F1614:
    mtctr r6
lbl_800F1618:
    lwz r7, 0x34(r10)
    addi r10, r10, 0x4
    lwz r5, 0x0(r3)
    lwz r7, 0x4(r7)
    mulli r5, r5, 0xb4
    lwz r8, 0xc(r1)
    lwz r7, 0x3c(r7)
    lfs f2, 0x0(r8)
    addi r5, r5, 0x14
    lfsx f1, r7, r5
    fmadds f1, f2, f0, f1
    stfsx f1, r7, r5
    bdnz lbl_800F1618
lbl_800F164C:
    rlwinm. r5, r9, 0, 30, 30
    beq lbl_800F176C
    cmpw r4, r0
    slwi r5, r4, 2
    add r10, r31, r5
    subf r6, r4, r0
    bge lbl_800F176C
    srwi. r5, r6, 2
    mtctr r5
    beq lbl_800F1734
lbl_800F1674:
    lwz r7, 0x34(r10)
    lwz r5, 0x0(r3)
    lwz r7, 0x4(r7)
    mulli r5, r5, 0xb4
    lwz r8, 0xc(r1)
    lwz r7, 0x3c(r7)
    lfs f2, 0x0(r8)
    addi r5, r5, 0x18
    lfsx f1, r7, r5
    fmadds f1, f2, f0, f1
    stfsx f1, r7, r5
    lwz r7, 0x38(r10)
    lwz r5, 0x0(r3)
    lwz r7, 0x4(r7)
    mulli r5, r5, 0xb4
    lwz r8, 0xc(r1)
    lwz r7, 0x3c(r7)
    lfs f2, 0x0(r8)
    addi r5, r5, 0x18
    lfsx f1, r7, r5
    fmadds f1, f2, f0, f1
    stfsx f1, r7, r5
    lwz r7, 0x3c(r10)
    lwz r5, 0x0(r3)
    lwz r7, 0x4(r7)
    mulli r5, r5, 0xb4
    lwz r8, 0xc(r1)
    lwz r7, 0x3c(r7)
    lfs f2, 0x0(r8)
    addi r5, r5, 0x18
    lfsx f1, r7, r5
    fmadds f1, f2, f0, f1
    stfsx f1, r7, r5
    lwz r7, 0x40(r10)
    addi r10, r10, 0x10
    lwz r5, 0x0(r3)
    lwz r7, 0x4(r7)
    mulli r5, r5, 0xb4
    lwz r8, 0xc(r1)
    lwz r7, 0x3c(r7)
    lfs f2, 0x0(r8)
    addi r5, r5, 0x18
    lfsx f1, r7, r5
    fmadds f1, f2, f0, f1
    stfsx f1, r7, r5
    bdnz lbl_800F1674
    andi. r6, r6, 0x3
    beq lbl_800F176C
lbl_800F1734:
    mtctr r6
lbl_800F1738:
    lwz r7, 0x34(r10)
    addi r10, r10, 0x4
    lwz r5, 0x0(r3)
    lwz r7, 0x4(r7)
    mulli r5, r5, 0xb4
    lwz r8, 0xc(r1)
    lwz r7, 0x3c(r7)
    lfs f2, 0x0(r8)
    addi r5, r5, 0x18
    lfsx f1, r7, r5
    fmadds f1, f2, f0, f1
    stfsx f1, r7, r5
    bdnz lbl_800F1738
lbl_800F176C:
    rlwinm. r5, r9, 0, 29, 29
    beq lbl_800F1C3C
    cmpw r4, r0
    slwi r5, r4, 2
    add r8, r31, r5
    subf r4, r4, r0
    bge lbl_800F1C3C
    srwi. r0, r4, 2
    mtctr r0
    beq lbl_800F1854
lbl_800F1794:
    lwz r5, 0x34(r8)
    lwz r0, 0x0(r3)
    lwz r6, 0x4(r5)
    mulli r5, r0, 0xb4
    lwz r7, 0xc(r1)
    lwz r6, 0x3c(r6)
    lfs f2, 0x0(r7)
    addi r0, r5, 0x1c
    lfsx f1, r6, r0
    fmadds f1, f2, f0, f1
    stfsx f1, r6, r0
    lwz r5, 0x38(r8)
    lwz r0, 0x0(r3)
    lwz r6, 0x4(r5)
    mulli r5, r0, 0xb4
    lwz r7, 0xc(r1)
    lwz r6, 0x3c(r6)
    lfs f2, 0x0(r7)
    addi r0, r5, 0x1c
    lfsx f1, r6, r0
    fmadds f1, f2, f0, f1
    stfsx f1, r6, r0
    lwz r5, 0x3c(r8)
    lwz r0, 0x0(r3)
    lwz r6, 0x4(r5)
    mulli r5, r0, 0xb4
    lwz r7, 0xc(r1)
    lwz r6, 0x3c(r6)
    lfs f2, 0x0(r7)
    addi r0, r5, 0x1c
    lfsx f1, r6, r0
    fmadds f1, f2, f0, f1
    stfsx f1, r6, r0
    lwz r5, 0x40(r8)
    addi r8, r8, 0x10
    lwz r7, 0xc(r1)
    lwz r6, 0x4(r5)
    lwz r0, 0x0(r3)
    lwz r6, 0x3c(r6)
    mulli r5, r0, 0xb4
    lfs f2, 0x0(r7)
    addi r0, r5, 0x1c
    lfsx f1, r6, r0
    fmadds f1, f2, f0, f1
    stfsx f1, r6, r0
    bdnz lbl_800F1794
    andi. r4, r4, 0x3
    beq lbl_800F1C3C
lbl_800F1854:
    mtctr r4
lbl_800F1858:
    lwz r5, 0x34(r8)
    addi r8, r8, 0x4
    lwz r0, 0x0(r3)
    lwz r6, 0x4(r5)
    mulli r5, r0, 0xb4
    lwz r7, 0xc(r1)
    lwz r6, 0x3c(r6)
    lfs f2, 0x0(r7)
    addi r0, r5, 0x1c
    lfsx f1, r6, r0
    fmadds f1, f2, f0, f1
    stfsx f1, r6, r0
    bdnz lbl_800F1858
    b lbl_800F1C3C
lbl_800F1890:
    clrlwi. r5, r6, 31
    clrlwi r9, r6, 16
    beq lbl_800F19CC
    cmpw r4, r0
    slwi r5, r4, 2
    lfs f3, lbl_8027A04C(r2)
    add r10, r31, r5
    subf r6, r4, r0
    bge lbl_800F19CC
    srwi. r5, r6, 2
    mtctr r5
    beq lbl_800F1990
lbl_800F18C0:
    lwz r7, 0x34(r10)
    lwz r5, 0x0(r3)
    lwz r8, 0xc(r1)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    lfs f1, 0x0(r8)
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x34
    fmuls f2, f1, f0
    lfsx f1, r7, r5
    fmadds f1, f3, f2, f1
    stfsx f1, r7, r5
    lwz r7, 0x38(r10)
    lwz r5, 0x0(r3)
    lwz r8, 0xc(r1)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    lfs f1, 0x0(r8)
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x34
    fmuls f2, f1, f0
    lfsx f1, r7, r5
    fmadds f1, f3, f2, f1
    stfsx f1, r7, r5
    lwz r7, 0x3c(r10)
    lwz r5, 0x0(r3)
    lwz r8, 0xc(r1)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    lfs f1, 0x0(r8)
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x34
    fmuls f2, f1, f0
    lfsx f1, r7, r5
    fmadds f1, f3, f2, f1
    stfsx f1, r7, r5
    lwz r7, 0x40(r10)
    addi r10, r10, 0x10
    lwz r5, 0x0(r3)
    lwz r8, 0xc(r1)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    lfs f1, 0x0(r8)
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x34
    fmuls f2, f1, f0
    lfsx f1, r7, r5
    fmadds f1, f3, f2, f1
    stfsx f1, r7, r5
    bdnz lbl_800F18C0
    andi. r6, r6, 0x3
    beq lbl_800F19CC
lbl_800F1990:
    mtctr r6
lbl_800F1994:
    lwz r7, 0x34(r10)
    addi r10, r10, 0x4
    lwz r5, 0x0(r3)
    lwz r8, 0xc(r1)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    lfs f1, 0x0(r8)
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x34
    fmuls f2, f1, f0
    lfsx f1, r7, r5
    fmadds f1, f3, f2, f1
    stfsx f1, r7, r5
    bdnz lbl_800F1994
lbl_800F19CC:
    rlwinm. r5, r9, 0, 30, 30
    beq lbl_800F1B04
    cmpw r4, r0
    slwi r5, r4, 2
    lfs f3, lbl_8027A04C(r2)
    add r10, r31, r5
    subf r6, r4, r0
    bge lbl_800F1B04
    srwi. r5, r6, 2
    mtctr r5
    beq lbl_800F1AC8
lbl_800F19F8:
    lwz r7, 0x34(r10)
    lwz r5, 0x0(r3)
    lwz r8, 0xc(r1)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    lfs f1, 0x0(r8)
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x38
    fmuls f2, f1, f0
    lfsx f1, r7, r5
    fmadds f1, f3, f2, f1
    stfsx f1, r7, r5
    lwz r7, 0x38(r10)
    lwz r5, 0x0(r3)
    lwz r8, 0xc(r1)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    lfs f1, 0x0(r8)
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x38
    fmuls f2, f1, f0
    lfsx f1, r7, r5
    fmadds f1, f3, f2, f1
    stfsx f1, r7, r5
    lwz r7, 0x3c(r10)
    lwz r5, 0x0(r3)
    lwz r8, 0xc(r1)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    lfs f1, 0x0(r8)
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x38
    fmuls f2, f1, f0
    lfsx f1, r7, r5
    fmadds f1, f3, f2, f1
    stfsx f1, r7, r5
    lwz r7, 0x40(r10)
    addi r10, r10, 0x10
    lwz r5, 0x0(r3)
    lwz r8, 0xc(r1)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    lfs f1, 0x0(r8)
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x38
    fmuls f2, f1, f0
    lfsx f1, r7, r5
    fmadds f1, f3, f2, f1
    stfsx f1, r7, r5
    bdnz lbl_800F19F8
    andi. r6, r6, 0x3
    beq lbl_800F1B04
lbl_800F1AC8:
    mtctr r6
lbl_800F1ACC:
    lwz r7, 0x34(r10)
    addi r10, r10, 0x4
    lwz r5, 0x0(r3)
    lwz r8, 0xc(r1)
    mulli r5, r5, 0xb4
    lwz r7, 0x4(r7)
    lfs f1, 0x0(r8)
    lwz r7, 0x3c(r7)
    addi r5, r5, 0x38
    fmuls f2, f1, f0
    lfsx f1, r7, r5
    fmadds f1, f3, f2, f1
    stfsx f1, r7, r5
    bdnz lbl_800F1ACC
lbl_800F1B04:
    rlwinm. r5, r9, 0, 29, 29
    beq lbl_800F1C3C
    cmpw r4, r0
    slwi r5, r4, 2
    lfs f3, lbl_8027A04C(r2)
    add r8, r31, r5
    subf r4, r4, r0
    bge lbl_800F1C3C
    srwi. r0, r4, 2
    mtctr r0
    beq lbl_800F1C00
lbl_800F1B30:
    lwz r6, 0x34(r8)
    lwz r0, 0x0(r3)
    lwz r7, 0xc(r1)
    mulli r5, r0, 0xb4
    lwz r6, 0x4(r6)
    lfs f1, 0x0(r7)
    lwz r6, 0x3c(r6)
    addi r0, r5, 0x3c
    fmuls f2, f1, f0
    lfsx f1, r6, r0
    fmadds f1, f3, f2, f1
    stfsx f1, r6, r0
    lwz r6, 0x38(r8)
    lwz r0, 0x0(r3)
    lwz r7, 0xc(r1)
    mulli r5, r0, 0xb4
    lwz r6, 0x4(r6)
    lfs f1, 0x0(r7)
    lwz r6, 0x3c(r6)
    addi r0, r5, 0x3c
    fmuls f2, f1, f0
    lfsx f1, r6, r0
    fmadds f1, f3, f2, f1
    stfsx f1, r6, r0
    lwz r6, 0x3c(r8)
    lwz r0, 0x0(r3)
    lwz r7, 0xc(r1)
    mulli r5, r0, 0xb4
    lwz r6, 0x4(r6)
    lfs f1, 0x0(r7)
    lwz r6, 0x3c(r6)
    addi r0, r5, 0x3c
    fmuls f2, f1, f0
    lfsx f1, r6, r0
    fmadds f1, f3, f2, f1
    stfsx f1, r6, r0
    lwz r6, 0x40(r8)
    addi r8, r8, 0x10
    lwz r0, 0x0(r3)
    lwz r7, 0xc(r1)
    mulli r5, r0, 0xb4
    lwz r6, 0x4(r6)
    lfs f1, 0x0(r7)
    lwz r6, 0x3c(r6)
    addi r0, r5, 0x3c
    fmuls f2, f1, f0
    lfsx f1, r6, r0
    fmadds f1, f3, f2, f1
    stfsx f1, r6, r0
    bdnz lbl_800F1B30
    andi. r4, r4, 0x3
    beq lbl_800F1C3C
lbl_800F1C00:
    mtctr r4
lbl_800F1C04:
    lwz r6, 0x34(r8)
    addi r8, r8, 0x4
    lwz r0, 0x0(r3)
    lwz r7, 0xc(r1)
    mulli r5, r0, 0xb4
    lwz r6, 0x4(r6)
    lfs f1, 0x0(r7)
    lwz r6, 0x3c(r6)
    addi r0, r5, 0x3c
    fmuls f2, f1, f0
    lfsx f1, r6, r0
    fmadds f1, f3, f2, f1
    stfsx f1, r6, r0
    bdnz lbl_800F1C04
lbl_800F1C3C:
    addi r5, r3, 0x8
    b lbl_800F3220
    mr r3, r20
    mr r6, r5
    addi r4, r1, 0x10
    addi r5, r1, 0xc
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r30, r3
    lfs f28, 0x8(r3)
    lwz r26, 0x0(r4)
    lfs f29, 0xc(r3)
    cmpwi r26, 0x0
    lwz r3, 0x4(r3)
    bge lbl_800F1C84
    lwz r27, 0x54(r31)
    li r26, 0x0
    b lbl_800F1C88
lbl_800F1C84:
    addi r27, r26, 0x1
lbl_800F1C88:
    srawi r0, r3, 16
    clrlwi r0, r0, 16
    cmpwi r0, 0x80
    beq lbl_800F1E24
    bge lbl_800F1CA8
    cmpwi r0, 0x40
    beq lbl_800F1CB4
    b lbl_800F210C
lbl_800F1CA8:
    cmpwi r0, 0x100
    beq lbl_800F1F94
    b lbl_800F210C
lbl_800F1CB4:
    clrlwi. r0, r3, 31
    clrlwi r29, r3, 16
    beq lbl_800F1D30
    fsubs f27, f29, f28
    slwi r0, r26, 2
    lfd f31, lbl_8027A058(r2)
    mr r23, r26
    lfs f30, lbl_8027A088(r2)
    add r22, r31, r0
    lis r21, 0x4330
    b lbl_800F1D28
lbl_800F1CE0:
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lwz r4, 0x34(r22)
    stw r0, 0xe4(r1)
    addi r22, r22, 0x4
    lwz r0, 0x0(r30)
    addi r23, r23, 0x1
    stw r21, 0xe0(r1)
    mulli r3, r0, 0xb4
    lwz r4, 0x4(r4)
    lfd f0, 0xe0(r1)
    lwz r4, 0x3c(r4)
    fsubs f0, f0, f31
    addi r0, r3, 0x4
    fmuls f0, f27, f0
    fdivs f0, f0, f30
    fadds f0, f28, f0
    stfsx f0, r4, r0
lbl_800F1D28:
    cmpw r23, r27
    blt lbl_800F1CE0
lbl_800F1D30:
    rlwinm. r0, r29, 0, 30, 30
    beq lbl_800F1DA8
    fsubs f27, f29, f28
    slwi r0, r26, 2
    lfd f31, lbl_8027A058(r2)
    mr r23, r26
    lfs f30, lbl_8027A088(r2)
    add r22, r31, r0
    lis r21, 0x4330
    b lbl_800F1DA0
lbl_800F1D58:
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lwz r4, 0x34(r22)
    stw r0, 0xe4(r1)
    addi r22, r22, 0x4
    lwz r0, 0x0(r30)
    addi r23, r23, 0x1
    stw r21, 0xe0(r1)
    mulli r3, r0, 0xb4
    lwz r4, 0x4(r4)
    lfd f0, 0xe0(r1)
    lwz r4, 0x3c(r4)
    fsubs f0, f0, f31
    addi r0, r3, 0x8
    fmuls f0, f27, f0
    fdivs f0, f0, f30
    fadds f0, f28, f0
    stfsx f0, r4, r0
lbl_800F1DA0:
    cmpw r23, r27
    blt lbl_800F1D58
lbl_800F1DA8:
    rlwinm. r0, r29, 0, 29, 29
    beq lbl_800F210C
    fsubs f27, f29, f28
    slwi r0, r26, 2
    lfd f30, lbl_8027A058(r2)
    mr r23, r26
    lfs f29, lbl_8027A088(r2)
    add r22, r31, r0
    lis r21, 0x4330
    b lbl_800F1E18
lbl_800F1DD0:
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lwz r4, 0x34(r22)
    stw r0, 0xe4(r1)
    addi r22, r22, 0x4
    lwz r0, 0x0(r30)
    addi r23, r23, 0x1
    stw r21, 0xe0(r1)
    mulli r3, r0, 0xb4
    lwz r4, 0x4(r4)
    lfd f0, 0xe0(r1)
    lwz r4, 0x3c(r4)
    fsubs f0, f0, f30
    addi r0, r3, 0xc
    fmuls f0, f27, f0
    fdivs f0, f0, f29
    fadds f0, f28, f0
    stfsx f0, r4, r0
lbl_800F1E18:
    cmpw r23, r27
    blt lbl_800F1DD0
    b lbl_800F210C
lbl_800F1E24:
    clrlwi. r0, r3, 31
    clrlwi r29, r3, 16
    beq lbl_800F1EA0
    fsubs f27, f29, f28
    slwi r0, r26, 2
    lfd f31, lbl_8027A058(r2)
    mr r23, r26
    lfs f30, lbl_8027A088(r2)
    add r22, r31, r0
    lis r21, 0x4330
    b lbl_800F1E98
lbl_800F1E50:
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lwz r4, 0x34(r22)
    stw r0, 0xe4(r1)
    addi r22, r22, 0x4
    lwz r0, 0x0(r30)
    addi r23, r23, 0x1
    stw r21, 0xe0(r1)
    mulli r3, r0, 0xb4
    lwz r4, 0x4(r4)
    lfd f0, 0xe0(r1)
    lwz r4, 0x3c(r4)
    fsubs f0, f0, f31
    addi r0, r3, 0x14
    fmuls f0, f27, f0
    fdivs f0, f0, f30
    fadds f0, f28, f0
    stfsx f0, r4, r0
lbl_800F1E98:
    cmpw r23, r27
    blt lbl_800F1E50
lbl_800F1EA0:
    rlwinm. r0, r29, 0, 30, 30
    beq lbl_800F1F18
    fsubs f27, f29, f28
    slwi r0, r26, 2
    lfd f31, lbl_8027A058(r2)
    mr r23, r26
    lfs f30, lbl_8027A088(r2)
    add r22, r31, r0
    lis r21, 0x4330
    b lbl_800F1F10
lbl_800F1EC8:
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lwz r4, 0x34(r22)
    stw r0, 0xe4(r1)
    addi r22, r22, 0x4
    lwz r0, 0x0(r30)
    addi r23, r23, 0x1
    stw r21, 0xe0(r1)
    mulli r3, r0, 0xb4
    lwz r4, 0x4(r4)
    lfd f0, 0xe0(r1)
    lwz r4, 0x3c(r4)
    fsubs f0, f0, f31
    addi r0, r3, 0x18
    fmuls f0, f27, f0
    fdivs f0, f0, f30
    fadds f0, f28, f0
    stfsx f0, r4, r0
lbl_800F1F10:
    cmpw r23, r27
    blt lbl_800F1EC8
lbl_800F1F18:
    rlwinm. r0, r29, 0, 29, 29
    beq lbl_800F210C
    fsubs f27, f29, f28
    slwi r0, r26, 2
    lfd f30, lbl_8027A058(r2)
    mr r23, r26
    lfs f29, lbl_8027A088(r2)
    add r22, r31, r0
    lis r21, 0x4330
    b lbl_800F1F88
lbl_800F1F40:
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lwz r4, 0x34(r22)
    stw r0, 0xe4(r1)
    addi r22, r22, 0x4
    lwz r0, 0x0(r30)
    addi r23, r23, 0x1
    stw r21, 0xe0(r1)
    mulli r3, r0, 0xb4
    lwz r4, 0x4(r4)
    lfd f0, 0xe0(r1)
    lwz r4, 0x3c(r4)
    fsubs f0, f0, f30
    addi r0, r3, 0x1c
    fmuls f0, f27, f0
    fdivs f0, f0, f29
    fadds f0, f28, f0
    stfsx f0, r4, r0
lbl_800F1F88:
    cmpw r23, r27
    blt lbl_800F1F40
    b lbl_800F210C
lbl_800F1F94:
    lfs f0, lbl_8027A04C(r2)
    clrlwi. r0, r3, 31
    clrlwi r29, r3, 16
    fmuls f28, f0, f28
    fmuls f31, f0, f29
    beq lbl_800F201C
    fsubs f27, f31, f28
    slwi r0, r26, 2
    lfd f30, lbl_8027A058(r2)
    mr r23, r26
    lfs f29, lbl_8027A088(r2)
    add r22, r31, r0
    lis r21, 0x4330
    b lbl_800F2014
lbl_800F1FCC:
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lwz r4, 0x34(r22)
    stw r0, 0xe4(r1)
    addi r22, r22, 0x4
    lwz r0, 0x0(r30)
    addi r23, r23, 0x1
    stw r21, 0xe0(r1)
    mulli r3, r0, 0xb4
    lwz r4, 0x4(r4)
    lfd f0, 0xe0(r1)
    lwz r4, 0x3c(r4)
    fsubs f0, f0, f30
    addi r0, r3, 0x34
    fmuls f0, f27, f0
    fdivs f0, f0, f29
    fadds f0, f28, f0
    stfsx f0, r4, r0
lbl_800F2014:
    cmpw r23, r27
    blt lbl_800F1FCC
lbl_800F201C:
    rlwinm. r0, r29, 0, 30, 30
    beq lbl_800F2094
    fsubs f27, f31, f28
    slwi r0, r26, 2
    lfd f30, lbl_8027A058(r2)
    mr r23, r26
    lfs f29, lbl_8027A088(r2)
    add r22, r31, r0
    lis r21, 0x4330
    b lbl_800F208C
lbl_800F2044:
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lwz r4, 0x34(r22)
    stw r0, 0xe4(r1)
    addi r22, r22, 0x4
    lwz r0, 0x0(r30)
    addi r23, r23, 0x1
    stw r21, 0xe0(r1)
    mulli r3, r0, 0xb4
    lwz r4, 0x4(r4)
    lfd f0, 0xe0(r1)
    lwz r4, 0x3c(r4)
    fsubs f0, f0, f30
    addi r0, r3, 0x38
    fmuls f0, f27, f0
    fdivs f0, f0, f29
    fadds f0, f28, f0
    stfsx f0, r4, r0
lbl_800F208C:
    cmpw r23, r27
    blt lbl_800F2044
lbl_800F2094:
    rlwinm. r0, r29, 0, 29, 29
    beq lbl_800F210C
    fsubs f27, f31, f28
    slwi r0, r26, 2
    lfd f30, lbl_8027A058(r2)
    mr r23, r26
    lfs f29, lbl_8027A088(r2)
    add r22, r31, r0
    lis r21, 0x4330
    b lbl_800F2104
lbl_800F20BC:
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lwz r4, 0x34(r22)
    stw r0, 0xe4(r1)
    addi r22, r22, 0x4
    lwz r0, 0x0(r30)
    addi r23, r23, 0x1
    stw r21, 0xe0(r1)
    mulli r3, r0, 0xb4
    lwz r4, 0x4(r4)
    lfd f0, 0xe0(r1)
    lwz r4, 0x3c(r4)
    fsubs f0, f0, f30
    addi r0, r3, 0x3c
    fmuls f0, f27, f0
    fdivs f0, f0, f29
    fadds f0, f28, f0
    stfsx f0, r4, r0
lbl_800F2104:
    cmpw r23, r27
    blt lbl_800F20BC
lbl_800F210C:
    addi r5, r30, 0x10
    b lbl_800F3220
    mr r3, r20
    mr r6, r5
    addi r4, r1, 0x10
    addi r5, r1, 0xc
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r21, r3
    lwz r23, 0x0(r4)
    cmpwi r23, 0x0
    bge lbl_800F2148
    lwz r24, 0x54(r31)
    li r23, 0x0
    b lbl_800F214C
lbl_800F2148:
    addi r24, r23, 0x1
lbl_800F214C:
    slwi r0, r23, 2
    add r22, r31, r0
    b lbl_800F2188
lbl_800F2158:
    lwz r3, 0x34(r22)
    lwz r0, 0x0(r21)
    lwz r5, 0x4(r3)
    mulli r3, r0, 0xb4
    lwz r4, 0x4(r21)
    lwz r0, 0x3c(r5)
    lwz r5, 0xc(r1)
    addi r3, r3, 0x74
    add r3, r0, r3
    bl fn_800F32D4
    addi r22, r22, 0x4
    addi r23, r23, 0x1
lbl_800F2188:
    cmpw r23, r24
    blt lbl_800F2158
    addi r5, r21, 0x8
    b lbl_800F3220
    mr r3, r20
    mr r6, r5
    addi r4, r1, 0x10
    addi r5, r1, 0xc
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r20
    addi r4, r1, 0x8
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r6, 0xc(r1)
    mr r5, r3
    lwz r4, 0x8(r1)
    lwz r3, 0x0(r6)
    lwz r0, 0x0(r4)
    slwi r4, r3, 2
    lwz r3, 0x10(r1)
    add r4, r31, r4
    lwz r4, 0x34(r4)
    mulli r0, r0, 0xb4
    lwz r4, 0x4(r4)
    lwz r4, 0x3c(r4)
    add r4, r4, r0
    lwz r0, 0xa8(r4)
    stw r0, 0x0(r3)
    b lbl_800F3220
    mr r3, r20
    addi r4, r1, 0x10
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r29, r3
    li r3, 0x0
    bl fn_8001D71C
    lwz r4, 0x10(r1)
    mr r5, r3
    lwz r21, 0x0(r29)
    lwz r26, 0x0(r4)
    cmpwi r26, 0x0
    bge lbl_800F2238
    lwz r27, 0x54(r31)
    li r26, 0x0
    b lbl_800F223C
lbl_800F2238:
    addi r27, r26, 0x1
lbl_800F223C:
    addi r3, r1, 0x68
    addi r4, r5, 0x54
    bl call_PSMTXTranspose
    lwz r0, 0x4(r29)
    cmpwi r0, 0x1
    beq lbl_800F2300
    bge lbl_800F2264
    cmpwi r0, 0x0
    bge lbl_800F2270
    b lbl_800F241C
lbl_800F2264:
    cmpwi r0, 0x3
    bge lbl_800F241C
    b lbl_800F2390
lbl_800F2270:
    mulli r22, r21, 0xb4
    slwi r0, r26, 2
    add r21, r31, r0
    b lbl_800F22F4
lbl_800F2280:
    lwz r5, 0x34(r21)
    addi r3, r22, 0x74
    addi r6, r1, 0x68
    li r4, 0x1
    lwz r7, 0x4(r5)
    li r5, 0x0
    lwz r0, 0x3c(r7)
    add r3, r0, r3
    bl fn_800F33C0
    lwz r5, 0x34(r21)
    addi r3, r22, 0x74
    addi r6, r1, 0x68
    li r4, 0x2
    lwz r7, 0x4(r5)
    li r5, 0x1
    lwz r0, 0x3c(r7)
    add r3, r0, r3
    bl fn_800F33C0
    lwz r5, 0x34(r21)
    addi r3, r22, 0x74
    addi r6, r1, 0x68
    li r4, 0x0
    lwz r7, 0x4(r5)
    li r5, 0x2
    lwz r0, 0x3c(r7)
    add r3, r0, r3
    bl fn_800F33C0
    addi r21, r21, 0x4
    addi r26, r26, 0x1
lbl_800F22F4:
    cmpw r26, r27
    blt lbl_800F2280
    b lbl_800F241C
lbl_800F2300:
    mulli r22, r21, 0xb4
    slwi r0, r26, 2
    add r21, r31, r0
    b lbl_800F2384
lbl_800F2310:
    lwz r5, 0x34(r21)
    addi r3, r22, 0x74
    addi r6, r1, 0x68
    li r4, 0x2
    lwz r7, 0x4(r5)
    li r5, 0x0
    lwz r0, 0x3c(r7)
    add r3, r0, r3
    bl fn_800F33C0
    lwz r5, 0x34(r21)
    addi r3, r22, 0x74
    addi r6, r1, 0x68
    li r4, 0x0
    lwz r7, 0x4(r5)
    li r5, 0x1
    lwz r0, 0x3c(r7)
    add r3, r0, r3
    bl fn_800F33C0
    lwz r5, 0x34(r21)
    addi r3, r22, 0x74
    addi r6, r1, 0x68
    li r4, 0x1
    lwz r7, 0x4(r5)
    li r5, 0x2
    lwz r0, 0x3c(r7)
    add r3, r0, r3
    bl fn_800F33C0
    addi r21, r21, 0x4
    addi r26, r26, 0x1
lbl_800F2384:
    cmpw r26, r27
    blt lbl_800F2310
    b lbl_800F241C
lbl_800F2390:
    mulli r22, r21, 0xb4
    slwi r0, r26, 2
    add r21, r31, r0
    b lbl_800F2414
lbl_800F23A0:
    lwz r5, 0x34(r21)
    addi r3, r22, 0x74
    addi r6, r1, 0x68
    li r4, 0x0
    lwz r7, 0x4(r5)
    li r5, 0x0
    lwz r0, 0x3c(r7)
    add r3, r0, r3
    bl fn_800F33C0
    lwz r5, 0x34(r21)
    addi r3, r22, 0x74
    addi r6, r1, 0x68
    li r4, 0x1
    lwz r7, 0x4(r5)
    li r5, 0x1
    lwz r0, 0x3c(r7)
    add r3, r0, r3
    bl fn_800F33C0
    lwz r5, 0x34(r21)
    addi r3, r22, 0x74
    addi r6, r1, 0x68
    li r4, 0x2
    lwz r7, 0x4(r5)
    li r5, 0x2
    lwz r0, 0x3c(r7)
    add r3, r0, r3
    bl fn_800F33C0
    addi r21, r21, 0x4
    addi r26, r26, 0x1
lbl_800F2414:
    cmpw r26, r27
    blt lbl_800F23A0
lbl_800F241C:
    addi r5, r29, 0x8
    b lbl_800F3220
    mr r3, r20
    mr r6, r5
    addi r4, r1, 0x10
    addi r5, r1, 0xc
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r21, r3
    lwz r0, 0x4(r3)
    lwz r26, 0x0(r4)
    srwi r3, r0, 16
    clrlwi r0, r0, 16
    cmpwi r26, 0x0
    mr r22, r3
    mr r23, r0
    bge lbl_800F246C
    lwz r25, 0x54(r31)
    li r26, 0x0
    b lbl_800F2470
lbl_800F246C:
    addi r25, r26, 0x1
lbl_800F2470:
    lwz r4, 0x8(r31)
    lwz r5, 0xc(r1)
    lwz r3, 0x114(r4)
    lwz r4, 0x110(r4)
    lwz r5, 0x0(r5)
    bl fn_8010F870
    slwi r0, r26, 2
    mr r24, r22
    mr r27, r3
    add r22, r31, r0
    b lbl_800F24D0
lbl_800F249C:
    lwz r3, 0x34(r22)
    mr r4, r24
    lwz r0, 0x0(r21)
    mr r5, r23
    lwz r7, 0x4(r3)
    mr r6, r27
    mulli r3, r0, 0xb4
    lwz r0, 0x3c(r7)
    addi r3, r3, 0x74
    add r3, r0, r3
    bl fn_800F33C0
    addi r22, r22, 0x4
    addi r26, r26, 0x1
lbl_800F24D0:
    cmpw r26, r25
    blt lbl_800F249C
    addi r5, r21, 0x8
    b lbl_800F3220
    mr r3, r20
    mr r6, r5
    addi r4, r1, 0x10
    addi r5, r1, 0xc
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0xc(r1)
    addi r5, r3, 0x4
    lwz r0, 0x0(r3)
    lwz r6, 0x0(r4)
    mulli r4, r0, 0xb4
    lwz r3, 0x10(r1)
    slwi r0, r6, 2
    add r6, r31, r0
    lwz r6, 0x34(r6)
    addi r0, r4, 0x74
    lwz r4, 0x4(r6)
    lwz r4, 0x3c(r4)
    add r0, r4, r0
    stw r0, 0x0(r3)
    b lbl_800F3220
    mr r3, r20
    mr r6, r5
    addi r4, r1, 0x10
    addi r5, r1, 0xc
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r30, r3
    lwz r3, 0x10(r1)
    lfs f4, lbl_8027A048(r2)
    lfs f0, 0xc(r30)
    lfs f2, 0x10(r30)
    lfs f1, 0x14(r30)
    fmuls f3, f4, f0
    lfs f0, 0x18(r30)
    fmuls f2, f4, f2
    fmuls f1, f4, f1
    lwz r25, 0x0(r3)
    fmuls f0, f4, f0
    fctiwz f3, f3
    cmpwi r25, 0x0
    fctiwz f2, f2
    fctiwz f1, f1
    lwz r0, 0x0(r30)
    fctiwz f0, f0
    stfd f3, 0xe0(r1)
    lwz r21, 0xc(r1)
    stfd f2, 0xd8(r1)
    lwz r23, 0xe4(r1)
    stfd f1, 0xd0(r1)
    lwz r3, 0xdc(r1)
    stfd f0, 0xc8(r1)
    lwz r22, 0xd4(r1)
    lwz r4, 0xcc(r1)
    bge lbl_800F25C0
    lwz r24, 0x54(r31)
    li r25, 0x0
    b lbl_800F25C4
lbl_800F25C0:
    addi r24, r25, 0x1
lbl_800F25C4:
    mulli r26, r0, 0xb4
    slwi r0, r25, 2
    lfd f29, lbl_8027A058(r2)
    subf r28, r23, r3
    lfs f28, lbl_8027A088(r2)
    add r31, r31, r0
    subf r27, r22, r4
    lis r29, 0x4330
    b lbl_800F26BC
lbl_800F25E8:
    lfs f27, 0x4(r30)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lfs f0, 0x8(r30)
    stw r0, 0xe4(r1)
    fsubs f0, f0, f27
    stw r29, 0xe0(r1)
    lfd f1, 0xe0(r1)
    fsubs f1, f1, f29
    fmuls f0, f0, f1
    fdivs f0, f0, f28
    fadds f27, f27, f0
    bl HSD_Rand
    clrlwi r0, r3, 16
    mullw r0, r28, r0
    srawi r0, r0, 16
    addze r0, r0
    add r20, r23, r0
    bl HSD_Rand
    clrlwi r0, r3, 16
    mr r4, r20
    mullw r0, r27, r0
    addi r3, r1, 0x14
    srawi r0, r0, 16
    addze r0, r0
    add r5, r22, r0
    bl fn_80110274
    lwz r3, 0x34(r31)
    addi r25, r25, 0x1
    lfs f1, 0x14(r1)
    lfs f0, 0x0(r21)
    lwz r3, 0x4(r3)
    fmadds f0, f1, f27, f0
    lwz r3, 0x3c(r3)
    addi r0, r3, 0x80
    stfsx f0, r26, r0
    lwz r3, 0x34(r31)
    lfs f1, 0x18(r1)
    lfs f0, 0x4(r21)
    lwz r3, 0x4(r3)
    fmadds f0, f1, f27, f0
    lwz r3, 0x3c(r3)
    addi r0, r3, 0x90
    stfsx f0, r26, r0
    lwz r3, 0x34(r31)
    addi r31, r31, 0x4
    lfs f1, 0x1c(r1)
    lfs f0, 0x8(r21)
    lwz r3, 0x4(r3)
    fmadds f0, f1, f27, f0
    lwz r3, 0x3c(r3)
    addi r0, r3, 0xa0
    stfsx f0, r26, r0
lbl_800F26BC:
    cmpw r25, r24
    blt lbl_800F25E8
    addi r5, r30, 0x1c
    b lbl_800F3220
    mr r3, r20
    mr r6, r5
    addi r4, r1, 0x10
    addi r5, r1, 0xc
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r29, r3
    lwz r0, 0x4(r3)
    lwz r21, 0x0(r4)
    srwi r3, r0, 16
    clrlwi r30, r0, 16
    cmpwi r21, 0x0
    bge lbl_800F270C
    lwz r22, 0x54(r31)
    li r21, 0x0
    b lbl_800F2710
lbl_800F270C:
    addi r22, r21, 0x1
lbl_800F2710:
    lwz r0, 0x0(r29)
    cmpwi r0, 0x1
    beq lbl_800F27FC
    bge lbl_800F28E4
    cmpwi r0, 0x0
    bge lbl_800F272C
    b lbl_800F28E4
lbl_800F272C:
    mulli r24, r3, 0xb4
    slwi r0, r21, 2
    add r23, r31, r0
    b lbl_800F27F0
lbl_800F273C:
    lwz r4, 0x34(r23)
    cmpwi r30, 0x1
    addi r3, r24, 0x74
    lwz r4, 0x4(r4)
    lwz r0, 0x3c(r4)
    add r3, r0, r3
    beq lbl_800F279C
    bge lbl_800F2768
    cmpwi r30, 0x0
    bge lbl_800F2774
    b lbl_800F27E8
lbl_800F2768:
    cmpwi r30, 0x3
    bge lbl_800F27E8
    b lbl_800F27C4
lbl_800F2774:
    lwz r5, 0xc(r1)
    li r4, 0x58
    lfs f1, lbl_8027A048(r2)
    lfs f0, 0x0(r5)
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0xe0(r1)
    lwz r5, 0xe4(r1)
    bl fn_800F3294
    b lbl_800F27E8
lbl_800F279C:
    lwz r5, 0xc(r1)
    li r4, 0x59
    lfs f1, lbl_8027A048(r2)
    lfs f0, 0x0(r5)
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0xe0(r1)
    lwz r5, 0xe4(r1)
    bl fn_800F3294
    b lbl_800F27E8
lbl_800F27C4:
    lwz r5, 0xc(r1)
    li r4, 0x5a
    lfs f1, lbl_8027A048(r2)
    lfs f0, 0x0(r5)
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0xe0(r1)
    lwz r5, 0xe4(r1)
    bl fn_800F3294
lbl_800F27E8:
    addi r23, r23, 0x4
    addi r21, r21, 0x1
lbl_800F27F0:
    cmpw r21, r22
    blt lbl_800F273C
    b lbl_800F28E4
lbl_800F27FC:
    mulli r24, r3, 0xb4
    slwi r0, r21, 2
    add r23, r31, r0
    b lbl_800F28DC
lbl_800F280C:
    lwz r3, 0x34(r23)
    cmpwi r30, 0x1
    addi r25, r24, 0x74
    lwz r3, 0x4(r3)
    lwz r0, 0x3c(r3)
    add r25, r0, r25
    beq lbl_800F2870
    bge lbl_800F2838
    cmpwi r30, 0x0
    bge lbl_800F2844
    b lbl_800F28C4
lbl_800F2838:
    cmpwi r30, 0x3
    bge lbl_800F28C4
    b lbl_800F289C
lbl_800F2844:
    lwz r5, 0xc(r1)
    addi r3, r1, 0x38
    lfs f1, lbl_8027A048(r2)
    li r4, 0x58
    lfs f0, 0x0(r5)
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0xe0(r1)
    lwz r5, 0xe4(r1)
    bl fn_800F3294
    b lbl_800F28C4
lbl_800F2870:
    lwz r5, 0xc(r1)
    addi r3, r1, 0x38
    lfs f1, lbl_8027A048(r2)
    li r4, 0x59
    lfs f0, 0x0(r5)
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0xe0(r1)
    lwz r5, 0xe4(r1)
    bl fn_800F3294
    b lbl_800F28C4
lbl_800F289C:
    lwz r5, 0xc(r1)
    addi r3, r1, 0x38
    lfs f1, lbl_8027A048(r2)
    li r4, 0x5a
    lfs f0, 0x0(r5)
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0xe0(r1)
    lwz r5, 0xe4(r1)
    bl fn_800F3294
lbl_800F28C4:
    mr r3, r25
    mr r4, r25
    addi r5, r1, 0x38
    bl call_PSMTXConcat
    addi r23, r23, 0x4
    addi r21, r21, 0x1
lbl_800F28DC:
    cmpw r21, r22
    blt lbl_800F280C
lbl_800F28E4:
    addi r5, r29, 0x8
    b lbl_800F3220
    mr r3, r20
    mr r6, r5
    addi r4, r1, 0x10
    addi r5, r1, 0xc
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    lwz r6, 0x4(r3)
    lwz r4, 0x0(r4)
    cmpwi r4, 0x0
    bge lbl_800F2920
    lwz r0, 0x54(r31)
    li r4, 0x0
    b lbl_800F2924
lbl_800F2920:
    addi r0, r4, 0x1
lbl_800F2924:
    srawi r5, r6, 16
    clrlwi r5, r5, 16
    cmpwi r5, 0x80
    beq lbl_800F2C28
    bge lbl_800F2944
    cmpwi r5, 0x40
    beq lbl_800F2950
    b lbl_800F321C
lbl_800F2944:
    cmpwi r5, 0x100
    beq lbl_800F2F00
    b lbl_800F321C
lbl_800F2950:
    clrlwi. r5, r6, 31
    clrlwi r9, r6, 16
    beq lbl_800F2A44
    cmpw r4, r0
    slwi r5, r4, 2
    addi r10, r5, 0x34
    subf r6, r4, r0
    bge lbl_800F2A44
    srwi. r5, r6, 2
    mtctr r5
    beq lbl_800F2A18
lbl_800F297C:
    lwzx r7, r31, r10
    lwz r5, 0x0(r3)
    lwz r8, 0x4(r7)
    mulli r7, r5, 0xb4
    lwz r5, 0xc(r1)
    lwz r8, 0x3c(r8)
    addi r7, r7, 0x4
    lfsx f0, r8, r7
    stfs f0, 0x0(r5)
    lwzx r7, r31, r10
    lwz r5, 0x0(r3)
    lwz r8, 0x4(r7)
    mulli r7, r5, 0xb4
    lwz r5, 0xc(r1)
    lwz r8, 0x3c(r8)
    addi r7, r7, 0x4
    lfsx f0, r8, r7
    stfs f0, 0x0(r5)
    lwzx r7, r31, r10
    lwz r5, 0x0(r3)
    lwz r8, 0x4(r7)
    mulli r7, r5, 0xb4
    lwz r5, 0xc(r1)
    lwz r8, 0x3c(r8)
    addi r7, r7, 0x4
    lfsx f0, r8, r7
    stfs f0, 0x0(r5)
    lwzx r7, r31, r10
    lwz r5, 0x0(r3)
    lwz r8, 0x4(r7)
    mulli r7, r5, 0xb4
    lwz r5, 0xc(r1)
    lwz r8, 0x3c(r8)
    addi r7, r7, 0x4
    lfsx f0, r8, r7
    stfs f0, 0x0(r5)
    bdnz lbl_800F297C
    andi. r6, r6, 0x3
    beq lbl_800F2A44
lbl_800F2A18:
    mtctr r6
lbl_800F2A1C:
    lwzx r7, r31, r10
    lwz r5, 0x0(r3)
    lwz r8, 0x4(r7)
    mulli r7, r5, 0xb4
    lwz r5, 0xc(r1)
    lwz r8, 0x3c(r8)
    addi r7, r7, 0x4
    lfsx f0, r8, r7
    stfs f0, 0x0(r5)
    bdnz lbl_800F2A1C
lbl_800F2A44:
    rlwinm. r5, r9, 0, 30, 30
    beq lbl_800F2B34
    cmpw r4, r0
    slwi r5, r4, 2
    addi r10, r5, 0x34
    subf r6, r4, r0
    bge lbl_800F2B34
    srwi. r5, r6, 2
    mtctr r5
    beq lbl_800F2B08
lbl_800F2A6C:
    lwzx r7, r31, r10
    lwz r5, 0x0(r3)
    lwz r8, 0x4(r7)
    mulli r7, r5, 0xb4
    lwz r5, 0xc(r1)
    lwz r8, 0x3c(r8)
    addi r7, r7, 0x8
    lfsx f0, r8, r7
    stfs f0, 0x0(r5)
    lwzx r7, r31, r10
    lwz r5, 0x0(r3)
    lwz r8, 0x4(r7)
    mulli r7, r5, 0xb4
    lwz r5, 0xc(r1)
    lwz r8, 0x3c(r8)
    addi r7, r7, 0x8
    lfsx f0, r8, r7
    stfs f0, 0x0(r5)
    lwzx r7, r31, r10
    lwz r5, 0x0(r3)
    lwz r8, 0x4(r7)
    mulli r7, r5, 0xb4
    lwz r5, 0xc(r1)
    lwz r8, 0x3c(r8)
    addi r7, r7, 0x8
    lfsx f0, r8, r7
    stfs f0, 0x0(r5)
    lwzx r7, r31, r10
    lwz r5, 0x0(r3)
    lwz r8, 0x4(r7)
    mulli r7, r5, 0xb4
    lwz r5, 0xc(r1)
    lwz r8, 0x3c(r8)
    addi r7, r7, 0x8
    lfsx f0, r8, r7
    stfs f0, 0x0(r5)
    bdnz lbl_800F2A6C
    andi. r6, r6, 0x3
    beq lbl_800F2B34
lbl_800F2B08:
    mtctr r6
lbl_800F2B0C:
    lwzx r7, r31, r10
    lwz r5, 0x0(r3)
    lwz r8, 0x4(r7)
    mulli r7, r5, 0xb4
    lwz r5, 0xc(r1)
    lwz r8, 0x3c(r8)
    addi r7, r7, 0x8
    lfsx f0, r8, r7
    stfs f0, 0x0(r5)
    bdnz lbl_800F2B0C
lbl_800F2B34:
    rlwinm. r5, r9, 0, 29, 29
    beq lbl_800F321C
    cmpw r4, r0
    slwi r5, r4, 2
    addi r8, r5, 0x34
    subf r4, r4, r0
    bge lbl_800F321C
    srwi. r0, r4, 2
    mtctr r0
    beq lbl_800F2BF8
lbl_800F2B5C:
    lwzx r5, r31, r8
    lwz r0, 0x0(r3)
    lwz r7, 0x4(r5)
    mulli r6, r0, 0xb4
    lwz r5, 0xc(r1)
    lwz r7, 0x3c(r7)
    addi r0, r6, 0xc
    lfsx f0, r7, r0
    stfs f0, 0x0(r5)
    lwzx r5, r31, r8
    lwz r0, 0x0(r3)
    lwz r7, 0x4(r5)
    mulli r6, r0, 0xb4
    lwz r5, 0xc(r1)
    lwz r7, 0x3c(r7)
    addi r0, r6, 0xc
    lfsx f0, r7, r0
    stfs f0, 0x0(r5)
    lwzx r5, r31, r8
    lwz r0, 0x0(r3)
    lwz r7, 0x4(r5)
    mulli r6, r0, 0xb4
    lwz r5, 0xc(r1)
    lwz r7, 0x3c(r7)
    addi r0, r6, 0xc
    lfsx f0, r7, r0
    stfs f0, 0x0(r5)
    lwzx r5, r31, r8
    lwz r0, 0x0(r3)
    lwz r7, 0x4(r5)
    mulli r6, r0, 0xb4
    lwz r5, 0xc(r1)
    lwz r7, 0x3c(r7)
    addi r0, r6, 0xc
    lfsx f0, r7, r0
    stfs f0, 0x0(r5)
    bdnz lbl_800F2B5C
    andi. r4, r4, 0x3
    beq lbl_800F321C
lbl_800F2BF8:
    mtctr r4
lbl_800F2BFC:
    lwzx r5, r31, r8
    lwz r0, 0x0(r3)
    lwz r7, 0x4(r5)
    mulli r6, r0, 0xb4
    lwz r5, 0xc(r1)
    lwz r7, 0x3c(r7)
    addi r0, r6, 0xc
    lfsx f0, r7, r0
    stfs f0, 0x0(r5)
    bdnz lbl_800F2BFC
    b lbl_800F321C
lbl_800F2C28:
    clrlwi. r5, r6, 31
    clrlwi r9, r6, 16
    beq lbl_800F2D1C
    cmpw r4, r0
    slwi r5, r4, 2
    addi r10, r5, 0x34
    subf r6, r4, r0
    bge lbl_800F2D1C
    srwi. r5, r6, 2
    mtctr r5
    beq lbl_800F2CF0
lbl_800F2C54:
    lwzx r7, r31, r10
    lwz r5, 0x0(r3)
    lwz r8, 0x4(r7)
    mulli r7, r5, 0xb4
    lwz r5, 0xc(r1)
    lwz r8, 0x3c(r8)
    addi r7, r7, 0x14
    lfsx f0, r8, r7
    stfs f0, 0x0(r5)
    lwzx r7, r31, r10
    lwz r5, 0x0(r3)
    lwz r8, 0x4(r7)
    mulli r7, r5, 0xb4
    lwz r5, 0xc(r1)
    lwz r8, 0x3c(r8)
    addi r7, r7, 0x14
    lfsx f0, r8, r7
    stfs f0, 0x0(r5)
    lwzx r7, r31, r10
    lwz r5, 0x0(r3)
    lwz r8, 0x4(r7)
    mulli r7, r5, 0xb4
    lwz r5, 0xc(r1)
    lwz r8, 0x3c(r8)
    addi r7, r7, 0x14
    lfsx f0, r8, r7
    stfs f0, 0x0(r5)
    lwzx r7, r31, r10
    lwz r5, 0x0(r3)
    lwz r8, 0x4(r7)
    mulli r7, r5, 0xb4
    lwz r5, 0xc(r1)
    lwz r8, 0x3c(r8)
    addi r7, r7, 0x14
    lfsx f0, r8, r7
    stfs f0, 0x0(r5)
    bdnz lbl_800F2C54
    andi. r6, r6, 0x3
    beq lbl_800F2D1C
lbl_800F2CF0:
    mtctr r6
lbl_800F2CF4:
    lwzx r7, r31, r10
    lwz r5, 0x0(r3)
    lwz r8, 0x4(r7)
    mulli r7, r5, 0xb4
    lwz r5, 0xc(r1)
    lwz r8, 0x3c(r8)
    addi r7, r7, 0x14
    lfsx f0, r8, r7
    stfs f0, 0x0(r5)
    bdnz lbl_800F2CF4
lbl_800F2D1C:
    rlwinm. r5, r9, 0, 30, 30
    beq lbl_800F2E0C
    cmpw r4, r0
    slwi r5, r4, 2
    addi r10, r5, 0x34
    subf r6, r4, r0
    bge lbl_800F2E0C
    srwi. r5, r6, 2
    mtctr r5
    beq lbl_800F2DE0
lbl_800F2D44:
    lwzx r7, r31, r10
    lwz r5, 0x0(r3)
    lwz r8, 0x4(r7)
    mulli r7, r5, 0xb4
    lwz r5, 0xc(r1)
    lwz r8, 0x3c(r8)
    addi r7, r7, 0x18
    lfsx f0, r8, r7
    stfs f0, 0x0(r5)
    lwzx r7, r31, r10
    lwz r5, 0x0(r3)
    lwz r8, 0x4(r7)
    mulli r7, r5, 0xb4
    lwz r5, 0xc(r1)
    lwz r8, 0x3c(r8)
    addi r7, r7, 0x18
    lfsx f0, r8, r7
    stfs f0, 0x0(r5)
    lwzx r7, r31, r10
    lwz r5, 0x0(r3)
    lwz r8, 0x4(r7)
    mulli r7, r5, 0xb4
    lwz r5, 0xc(r1)
    lwz r8, 0x3c(r8)
    addi r7, r7, 0x18
    lfsx f0, r8, r7
    stfs f0, 0x0(r5)
    lwzx r7, r31, r10
    lwz r5, 0x0(r3)
    lwz r8, 0x4(r7)
    mulli r7, r5, 0xb4
    lwz r5, 0xc(r1)
    lwz r8, 0x3c(r8)
    addi r7, r7, 0x18
    lfsx f0, r8, r7
    stfs f0, 0x0(r5)
    bdnz lbl_800F2D44
    andi. r6, r6, 0x3
    beq lbl_800F2E0C
lbl_800F2DE0:
    mtctr r6
lbl_800F2DE4:
    lwzx r7, r31, r10
    lwz r5, 0x0(r3)
    lwz r8, 0x4(r7)
    mulli r7, r5, 0xb4
    lwz r5, 0xc(r1)
    lwz r8, 0x3c(r8)
    addi r7, r7, 0x18
    lfsx f0, r8, r7
    stfs f0, 0x0(r5)
    bdnz lbl_800F2DE4
lbl_800F2E0C:
    rlwinm. r5, r9, 0, 29, 29
    beq lbl_800F321C
    cmpw r4, r0
    slwi r5, r4, 2
    addi r8, r5, 0x34
    subf r4, r4, r0
    bge lbl_800F321C
    srwi. r0, r4, 2
    mtctr r0
    beq lbl_800F2ED0
lbl_800F2E34:
    lwzx r5, r31, r8
    lwz r0, 0x0(r3)
    lwz r7, 0x4(r5)
    mulli r6, r0, 0xb4
    lwz r5, 0xc(r1)
    lwz r7, 0x3c(r7)
    addi r0, r6, 0x1c
    lfsx f0, r7, r0
    stfs f0, 0x0(r5)
    lwzx r5, r31, r8
    lwz r0, 0x0(r3)
    lwz r7, 0x4(r5)
    mulli r6, r0, 0xb4
    lwz r5, 0xc(r1)
    lwz r7, 0x3c(r7)
    addi r0, r6, 0x1c
    lfsx f0, r7, r0
    stfs f0, 0x0(r5)
    lwzx r5, r31, r8
    lwz r0, 0x0(r3)
    lwz r7, 0x4(r5)
    mulli r6, r0, 0xb4
    lwz r5, 0xc(r1)
    lwz r7, 0x3c(r7)
    addi r0, r6, 0x1c
    lfsx f0, r7, r0
    stfs f0, 0x0(r5)
    lwzx r5, r31, r8
    lwz r0, 0x0(r3)
    lwz r7, 0x4(r5)
    mulli r6, r0, 0xb4
    lwz r5, 0xc(r1)
    lwz r7, 0x3c(r7)
    addi r0, r6, 0x1c
    lfsx f0, r7, r0
    stfs f0, 0x0(r5)
    bdnz lbl_800F2E34
    andi. r4, r4, 0x3
    beq lbl_800F321C
lbl_800F2ED0:
    mtctr r4
lbl_800F2ED4:
    lwzx r5, r31, r8
    lwz r0, 0x0(r3)
    lwz r7, 0x4(r5)
    mulli r6, r0, 0xb4
    lwz r5, 0xc(r1)
    lwz r7, 0x3c(r7)
    addi r0, r6, 0x1c
    lfsx f0, r7, r0
    stfs f0, 0x0(r5)
    bdnz lbl_800F2ED4
    b lbl_800F321C
lbl_800F2F00:
    clrlwi. r5, r6, 31
    clrlwi r9, r6, 16
    beq lbl_800F300C
    cmpw r4, r0
    slwi r5, r4, 2
    lfs f1, lbl_8027A0A4(r2)
    addi r10, r5, 0x34
    subf r6, r4, r0
    bge lbl_800F300C
    srwi. r5, r6, 2
    mtctr r5
    beq lbl_800F2FDC
lbl_800F2F30:
    lwzx r7, r31, r10
    lwz r5, 0x0(r3)
    lwz r8, 0x4(r7)
    mulli r7, r5, 0xb4
    lwz r5, 0xc(r1)
    lwz r8, 0x3c(r8)
    addi r7, r7, 0x34
    lfsx f0, r8, r7
    fmuls f0, f1, f0
    stfs f0, 0x0(r5)
    lwzx r7, r31, r10
    lwz r5, 0x0(r3)
    lwz r8, 0x4(r7)
    mulli r7, r5, 0xb4
    lwz r5, 0xc(r1)
    lwz r8, 0x3c(r8)
    addi r7, r7, 0x34
    lfsx f0, r8, r7
    fmuls f0, f1, f0
    stfs f0, 0x0(r5)
    lwzx r7, r31, r10
    lwz r5, 0x0(r3)
    lwz r8, 0x4(r7)
    mulli r7, r5, 0xb4
    lwz r5, 0xc(r1)
    lwz r8, 0x3c(r8)
    addi r7, r7, 0x34
    lfsx f0, r8, r7
    fmuls f0, f1, f0
    stfs f0, 0x0(r5)
    lwzx r7, r31, r10
    lwz r5, 0x0(r3)
    lwz r8, 0x4(r7)
    mulli r7, r5, 0xb4
    lwz r5, 0xc(r1)
    lwz r8, 0x3c(r8)
    addi r7, r7, 0x34
    lfsx f0, r8, r7
    fmuls f0, f1, f0
    stfs f0, 0x0(r5)
    bdnz lbl_800F2F30
    andi. r6, r6, 0x3
    beq lbl_800F300C
lbl_800F2FDC:
    mtctr r6
lbl_800F2FE0:
    lwzx r7, r31, r10
    lwz r5, 0x0(r3)
    lwz r8, 0x4(r7)
    mulli r7, r5, 0xb4
    lwz r5, 0xc(r1)
    lwz r8, 0x3c(r8)
    addi r7, r7, 0x34
    lfsx f0, r8, r7
    fmuls f0, f1, f0
    stfs f0, 0x0(r5)
    bdnz lbl_800F2FE0
lbl_800F300C:
    rlwinm. r5, r9, 0, 30, 30
    beq lbl_800F3114
    cmpw r4, r0
    slwi r5, r4, 2
    lfs f1, lbl_8027A0A4(r2)
    addi r10, r5, 0x34
    subf r6, r4, r0
    bge lbl_800F3114
    srwi. r5, r6, 2
    mtctr r5
    beq lbl_800F30E4
lbl_800F3038:
    lwzx r7, r31, r10
    lwz r5, 0x0(r3)
    lwz r8, 0x4(r7)
    mulli r7, r5, 0xb4
    lwz r5, 0xc(r1)
    lwz r8, 0x3c(r8)
    addi r7, r7, 0x38
    lfsx f0, r8, r7
    fmuls f0, f1, f0
    stfs f0, 0x0(r5)
    lwzx r7, r31, r10
    lwz r5, 0x0(r3)
    lwz r8, 0x4(r7)
    mulli r7, r5, 0xb4
    lwz r5, 0xc(r1)
    lwz r8, 0x3c(r8)
    addi r7, r7, 0x38
    lfsx f0, r8, r7
    fmuls f0, f1, f0
    stfs f0, 0x0(r5)
    lwzx r7, r31, r10
    lwz r5, 0x0(r3)
    lwz r8, 0x4(r7)
    mulli r7, r5, 0xb4
    lwz r5, 0xc(r1)
    lwz r8, 0x3c(r8)
    addi r7, r7, 0x38
    lfsx f0, r8, r7
    fmuls f0, f1, f0
    stfs f0, 0x0(r5)
    lwzx r7, r31, r10
    lwz r5, 0x0(r3)
    lwz r8, 0x4(r7)
    mulli r7, r5, 0xb4
    lwz r5, 0xc(r1)
    lwz r8, 0x3c(r8)
    addi r7, r7, 0x38
    lfsx f0, r8, r7
    fmuls f0, f1, f0
    stfs f0, 0x0(r5)
    bdnz lbl_800F3038
    andi. r6, r6, 0x3
    beq lbl_800F3114
lbl_800F30E4:
    mtctr r6
lbl_800F30E8:
    lwzx r7, r31, r10
    lwz r5, 0x0(r3)
    lwz r8, 0x4(r7)
    mulli r7, r5, 0xb4
    lwz r5, 0xc(r1)
    lwz r8, 0x3c(r8)
    addi r7, r7, 0x38
    lfsx f0, r8, r7
    fmuls f0, f1, f0
    stfs f0, 0x0(r5)
    bdnz lbl_800F30E8
lbl_800F3114:
    rlwinm. r5, r9, 0, 29, 29
    beq lbl_800F321C
    cmpw r4, r0
    slwi r5, r4, 2
    lfs f1, lbl_8027A0A4(r2)
    addi r8, r5, 0x34
    subf r4, r4, r0
    bge lbl_800F321C
    srwi. r0, r4, 2
    mtctr r0
    beq lbl_800F31EC
lbl_800F3140:
    lwzx r5, r31, r8
    lwz r0, 0x0(r3)
    lwz r7, 0x4(r5)
    mulli r6, r0, 0xb4
    lwz r5, 0xc(r1)
    lwz r7, 0x3c(r7)
    addi r0, r6, 0x3c
    lfsx f0, r7, r0
    fmuls f0, f1, f0
    stfs f0, 0x0(r5)
    lwzx r5, r31, r8
    lwz r0, 0x0(r3)
    lwz r7, 0x4(r5)
    mulli r6, r0, 0xb4
    lwz r5, 0xc(r1)
    lwz r7, 0x3c(r7)
    addi r0, r6, 0x3c
    lfsx f0, r7, r0
    fmuls f0, f1, f0
    stfs f0, 0x0(r5)
    lwzx r5, r31, r8
    lwz r0, 0x0(r3)
    lwz r7, 0x4(r5)
    mulli r6, r0, 0xb4
    lwz r5, 0xc(r1)
    lwz r7, 0x3c(r7)
    addi r0, r6, 0x3c
    lfsx f0, r7, r0
    fmuls f0, f1, f0
    stfs f0, 0x0(r5)
    lwzx r5, r31, r8
    lwz r0, 0x0(r3)
    lwz r7, 0x4(r5)
    mulli r6, r0, 0xb4
    lwz r5, 0xc(r1)
    lwz r7, 0x3c(r7)
    addi r0, r6, 0x3c
    lfsx f0, r7, r0
    fmuls f0, f1, f0
    stfs f0, 0x0(r5)
    bdnz lbl_800F3140
    andi. r4, r4, 0x3
    beq lbl_800F321C
lbl_800F31EC:
    mtctr r4
lbl_800F31F0:
    lwzx r5, r31, r8
    lwz r0, 0x0(r3)
    lwz r7, 0x4(r5)
    mulli r6, r0, 0xb4
    lwz r5, 0xc(r1)
    lwz r7, 0x3c(r7)
    addi r0, r6, 0x3c
    lfsx f0, r7, r0
    fmuls f0, f1, f0
    stfs f0, 0x0(r5)
    bdnz lbl_800F31F0
lbl_800F321C:
    addi r5, r3, 0x10
lbl_800F3220:
    mr r3, r5
    psq_l f31, 0x168(r1), 0, 0
    lfd f31, 0x160(r1)
    psq_l f30, 0x158(r1), 0, 0
    lfd f30, 0x150(r1)
    psq_l f29, 0x148(r1), 0, 0
    lfd f29, 0x140(r1)
    psq_l f28, 0x138(r1), 0, 0
    lfd f28, 0x130(r1)
    psq_l f27, 0x128(r1), 0, 0
    lfd f27, 0x120(r1)
    lmw r20, 0xf0(r1)
    lwz r0, 0x174(r1)
    mtlr r0
    addi r1, r1, 0x170
    blr
}

asm void call_PSMTXConcat() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r6, r3
    mr r3, r4
    stw r0, 0x14(r1)
    mr r0, r5
    mr r5, r6
    mr r4, r0
    bl PSMTXConcat
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800F3294() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    addi r0, r5, 0x2
    srawi r5, r0, 2
    addi r0, r5, 0x1000
    lwz r6, lbl_8027703C(r13)
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800F32D4() {
    nofralloc
    slwi r0, r4, 2
    lfs f0, 0x0(r5)
    lfsx f1, r3, r0
    add r4, r3, r0
    fadds f0, f1, f0
    stfsx f0, r3, r0
    lfs f1, 0x10(r4)
    lfs f0, 0x4(r5)
    fadds f0, f1, f0
    stfs f0, 0x10(r4)
    lfs f1, 0x20(r4)
    lfs f0, 0x8(r5)
    fadds f0, f1, f0
    stfs f0, 0x20(r4)
    blr
}

asm void fn_800F3310() {
    nofralloc
    slwi r0, r4, 2
    lfsx f0, r5, r0
    add r5, r5, r0
    add r4, r3, r0
    stfsx f0, r3, r0
    lfs f0, 0x10(r5)
    stfs f0, 0x10(r4)
    lfs f0, 0x20(r5)
    stfs f0, 0x20(r4)
    blr
}

asm void call_PSMTXTranspose() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    mr r0, r3
    mr r3, r4
    mr r4, r0
    bl PSMTXTranspose
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800F3364() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    stw r30, 0x8(r1)
    mr r30, r3
    cmplw r30, r4
    beq lbl_800F3394
    mr r3, r4
    mr r4, r30
    bl PSMTXCopy
lbl_800F3394:
    lfs f1, 0x0(r31)
    mr r3, r30
    lfs f2, 0x4(r31)
    lfs f3, 0x8(r31)
    bl PSMTXTrans
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800F33C0() {
    nofralloc
    slwi r0, r5, 2
    slwi r7, r4, 2
    lfsx f0, r6, r0
    add r5, r6, r0
    add r4, r3, r7
    stfsx f0, r3, r7
    lfs f0, 0x10(r5)
    stfs f0, 0x10(r4)
    lfs f0, 0x20(r5)
    stfs f0, 0x20(r4)
    blr
}

asm void fn_800F33EC() {
    nofralloc
    lfs f0, 0x0(r5)
    slwi r0, r4, 2
    add r4, r3, r0
    stfsx f0, r3, r0
    lfs f0, 0x4(r5)
    stfs f0, 0x10(r4)
    lfs f0, 0x8(r5)
    stfs f0, 0x20(r4)
    blr
}

asm void fn_800F3410() {
    nofralloc
    slwi r0, r4, 2
    lfsx f0, r5, r0
    add r4, r5, r0
    stfs f0, 0x0(r3)
    lfs f0, 0x10(r4)
    stfs f0, 0x4(r3)
    lfs f0, 0x20(r4)
    stfs f0, 0x8(r3)
    blr
}

asm void call_PSMTXCopy() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    mr r0, r3
    mr r3, r4
    mr r4, r0
    bl PSMTXCopy
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void call_PSMTXIdentity() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl PSMTXIdentity
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800F3480() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stfd f31, 0x50(r1)
    psq_st f31, 0x58(r1), 0, 0
    stmw r25, 0x34(r1)
    lwz r0, 0x0(r5)
    mr r26, r5
    mr r31, r3
    mr r25, r4
    extrwi r0, r0, 8, 8
    cmplwi r0, 0x17
    bgt lbl_800F482C
    lis r3, jumptable_80212F90@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80212F90@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    mr r3, r25
    addi r4, r1, 0x1c
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x1c(r1)
    lwz r4, 0x0(r4)
    cmpwi r4, 0x0
    bge lbl_800F34F4
    lwz r5, 0x54(r31)
    li r4, 0x0
    b lbl_800F34F8
lbl_800F34F4:
    addi r5, r4, 0x1
lbl_800F34F8:
    cmpw r4, r5
    slwi r0, r4, 2
    add r7, r31, r0
    subf r4, r4, r5
    bge lbl_800F3624
    srwi. r0, r4, 2
    mtctr r0
    beq lbl_800F35E8
lbl_800F3518:
    lwz r5, 0x34(r7)
    lwz r0, 0x0(r3)
    lwz r6, 0x4(r5)
    lwz r5, 0x0(r6)
    or r0, r5, r0
    stw r0, 0x0(r6)
    lwz r5, 0x34(r7)
    lwz r0, 0x4(r3)
    lwz r6, 0x4(r5)
    lwz r5, 0x0(r6)
    andc r0, r5, r0
    stw r0, 0x0(r6)
    lwz r5, 0x38(r7)
    lwz r0, 0x0(r3)
    lwz r6, 0x4(r5)
    lwz r5, 0x0(r6)
    or r0, r5, r0
    stw r0, 0x0(r6)
    lwz r5, 0x38(r7)
    lwz r0, 0x4(r3)
    lwz r6, 0x4(r5)
    lwz r5, 0x0(r6)
    andc r0, r5, r0
    stw r0, 0x0(r6)
    lwz r5, 0x3c(r7)
    lwz r0, 0x0(r3)
    lwz r6, 0x4(r5)
    lwz r5, 0x0(r6)
    or r0, r5, r0
    stw r0, 0x0(r6)
    lwz r5, 0x3c(r7)
    lwz r0, 0x4(r3)
    lwz r6, 0x4(r5)
    lwz r5, 0x0(r6)
    andc r0, r5, r0
    stw r0, 0x0(r6)
    lwz r5, 0x40(r7)
    lwz r0, 0x0(r3)
    lwz r6, 0x4(r5)
    lwz r5, 0x0(r6)
    or r0, r5, r0
    stw r0, 0x0(r6)
    lwz r5, 0x40(r7)
    addi r7, r7, 0x10
    lwz r0, 0x4(r3)
    lwz r6, 0x4(r5)
    lwz r5, 0x0(r6)
    andc r0, r5, r0
    stw r0, 0x0(r6)
    bdnz lbl_800F3518
    andi. r4, r4, 0x3
    beq lbl_800F3624
lbl_800F35E8:
    mtctr r4
lbl_800F35EC:
    lwz r5, 0x34(r7)
    lwz r0, 0x0(r3)
    lwz r6, 0x4(r5)
    lwz r5, 0x0(r6)
    or r0, r5, r0
    stw r0, 0x0(r6)
    lwz r5, 0x34(r7)
    addi r7, r7, 0x4
    lwz r0, 0x4(r3)
    lwz r6, 0x4(r5)
    lwz r5, 0x0(r6)
    andc r0, r5, r0
    stw r0, 0x0(r6)
    bdnz lbl_800F35EC
lbl_800F3624:
    addi r26, r3, 0x8
    b lbl_800F482C
    mr r3, r25
    addi r4, r1, 0x1c
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x1c(r1)
    mr r25, r3
    lwz r27, 0x0(r4)
    cmpwi r27, 0x0
    bge lbl_800F3658
    lwz r28, 0x54(r31)
    li r27, 0x0
    b lbl_800F365C
lbl_800F3658:
    addi r28, r27, 0x1
lbl_800F365C:
    lwz r0, 0x0(r25)
    cmpwi r0, 0x1
    beq lbl_800F36B0
    bge lbl_800F3678
    cmpwi r0, 0x0
    bge lbl_800F3684
    b lbl_800F3708
lbl_800F3678:
    cmpwi r0, 0x3
    bge lbl_800F3708
    b lbl_800F36E0
lbl_800F3684:
    slwi r0, r27, 2
    add r26, r31, r0
    b lbl_800F36A4
lbl_800F3690:
    lwz r3, 0x34(r26)
    lwz r3, 0x4(r3)
    bl fn_80065CA4
    addi r26, r26, 0x4
    addi r27, r27, 0x1
lbl_800F36A4:
    cmpw r27, r28
    blt lbl_800F3690
    b lbl_800F3708
lbl_800F36B0:
    slwi r0, r27, 2
    add r26, r31, r0
    b lbl_800F36D4
lbl_800F36BC:
    lwz r3, 0x34(r26)
    li r4, 0x0
    lwz r3, 0x4(r3)
    bl movement_calculate
    addi r26, r26, 0x4
    addi r27, r27, 0x1
lbl_800F36D4:
    cmpw r27, r28
    blt lbl_800F36BC
    b lbl_800F3708
lbl_800F36E0:
    slwi r0, r27, 2
    add r26, r31, r0
    b lbl_800F3700
lbl_800F36EC:
    lwz r3, 0x34(r26)
    lwz r3, 0x4(r3)
    bl fn_800651D8
    addi r26, r26, 0x4
    addi r27, r27, 0x1
lbl_800F3700:
    cmpw r27, r28
    blt lbl_800F36EC
lbl_800F3708:
    addi r26, r25, 0x4
    b lbl_800F482C
    mr r3, r25
    addi r4, r1, 0x1c
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x1c(r1)
    mr r26, r3
    lwz r28, 0x0(r4)
    cmpwi r28, 0x0
    bge lbl_800F373C
    lwz r29, 0x54(r31)
    li r28, 0x0
    b lbl_800F3740
lbl_800F373C:
    addi r29, r28, 0x1
lbl_800F3740:
    slwi r0, r28, 2
    lfd f31, lbl_8027A060(r2)
    add r27, r31, r0
    lis r25, 0x4330
    b lbl_800F377C
lbl_800F3754:
    lwz r0, 0x0(r26)
    lwz r3, 0x34(r27)
    stw r0, 0x24(r1)
    lwz r3, 0x4(r3)
    stw r25, 0x20(r1)
    lfd f0, 0x20(r1)
    fsubs f1, f0, f31
    bl fn_80063EE4
    addi r27, r27, 0x4
    addi r28, r28, 0x1
lbl_800F377C:
    cmpw r28, r29
    blt lbl_800F3754
    addi r26, r26, 0x4
    b lbl_800F482C
    mr r3, r25
    addi r4, r1, 0x1c
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r6, 0x0(r3)
    lwz r4, 0x1c(r1)
    cmpwi r6, 0x0
    lwz r7, 0x4(r3)
    lwz r5, 0x0(r4)
    bge lbl_800F37BC
    lwz r0, 0x54(r31)
    li r6, 0x0
    b lbl_800F37C0
lbl_800F37BC:
    addi r0, r6, 0x1
lbl_800F37C0:
    lwz r4, 0x8(r3)
    cmpwi r4, 0x0
    blt lbl_800F38B4
    slwi r4, r6, 2
    add r4, r31, r4
    b lbl_800F38A8
lbl_800F37D8:
    cmpwi r7, 0x0
    bge lbl_800F37F4
    lwz r9, 0x34(r4)
    li r8, 0x0
    lwz r9, 0x8(r9)
    lwz r10, 0x38(r9)
    b lbl_800F37FC
lbl_800F37F4:
    addi r10, r7, 0x1
    mr r8, r7
lbl_800F37FC:
    subf r9, r8, r10
    mulli r12, r8, 0xb4
    mtctr r9
    cmpw r8, r10
    bge lbl_800F38A0
lbl_800F3810:
    lwz r10, 0x34(r4)
    addi r9, r12, 0xb0
    lwz r11, 0x8(r3)
    li r25, 0x0
    lwz r10, 0x4(r10)
    lwz r10, 0x3c(r10)
    lwzx r26, r10, r9
    b lbl_800F3838
lbl_800F3830:
    lwz r26, 0x4(r26)
    addi r25, r25, 0x1
lbl_800F3838:
    cmplw r25, r11
    bge lbl_800F3848
    cmplwi r26, 0x0
    bne lbl_800F3830
lbl_800F3848:
    cmplwi r26, 0x0
    beq lbl_800F3894
    lwz r9, 0x94(r5)
    lwz r10, 0x8(r26)
    slwi r9, r9, 2
    addi r10, r10, 0xc
    addi r9, r9, 0x14
    stwx r10, r5, r9
    lwz r10, 0x8(r26)
    lwz r9, 0x94(r5)
    lwz r10, 0xc(r10)
    slwi r9, r9, 2
    addi r9, r9, 0x54
    stwx r10, r5, r9
    lwz r9, 0x8(r26)
    stw r5, 0xc(r9)
    lwz r9, 0x94(r5)
    addi r9, r9, 0x1
    stw r9, 0x94(r5)
lbl_800F3894:
    addi r12, r12, 0xb4
    addi r8, r8, 0x1
    bdnz lbl_800F3810
lbl_800F38A0:
    addi r4, r4, 0x4
    addi r6, r6, 0x1
lbl_800F38A8:
    cmpw r6, r0
    blt lbl_800F37D8
    b lbl_800F3940
lbl_800F38B4:
    slwi r4, r6, 2
    add r10, r31, r4
    b lbl_800F3938
lbl_800F38C0:
    cmpwi r7, 0x0
    bge lbl_800F38DC
    lwz r4, 0x34(r10)
    li r11, 0x0
    lwz r4, 0x8(r4)
    lwz r8, 0x38(r4)
    b lbl_800F38E4
lbl_800F38DC:
    addi r8, r7, 0x1
    mr r11, r7
lbl_800F38E4:
    subf r4, r11, r8
    mulli r9, r11, 0xb4
    mtctr r4
    cmpw r11, r8
    bge lbl_800F3930
lbl_800F38F8:
    lwz r8, 0x34(r10)
    addi r4, r9, 0xb0
    lwz r8, 0x4(r8)
    lwz r8, 0x3c(r8)
    lwzx r8, r8, r4
    b lbl_800F391C
lbl_800F3910:
    lwz r4, 0x8(r8)
    stw r5, 0xc(r4)
    lwz r8, 0x4(r8)
lbl_800F391C:
    cmplwi r8, 0x0
    bne lbl_800F3910
    addi r9, r9, 0xb4
    addi r11, r11, 0x1
    bdnz lbl_800F38F8
lbl_800F3930:
    addi r10, r10, 0x4
    addi r6, r6, 0x1
lbl_800F3938:
    cmpw r6, r0
    blt lbl_800F38C0
lbl_800F3940:
    addi r26, r3, 0xc
    b lbl_800F482C
    mr r3, r25
    addi r4, r1, 0x1c
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x1c(r1)
    lwz r5, 0x0(r3)
    lwz r4, 0x0(r4)
    lwz r7, 0x8(r3)
    cmpwi r4, 0x0
    bge lbl_800F3978
    lwz r0, 0x54(r31)
    li r4, 0x0
    b lbl_800F397C
lbl_800F3978:
    addi r0, r4, 0x1
lbl_800F397C:
    lwz r6, 0x4(r3)
    cmpwi r6, 0x0
    blt lbl_800F3A74
    slwi r6, r4, 2
    clrlwi r11, r7, 31
    add r10, r31, r6
    rlwinm r12, r7, 0, 30, 30
    b lbl_800F3A68
lbl_800F399C:
    lwz r7, 0x34(r10)
    cmpwi r5, 0x0
    lwz r6, 0x0(r7)
    ori r6, r6, 0x1
    stw r6, 0x0(r7)
    bge lbl_800F39C8
    lwz r6, 0x34(r10)
    li r25, 0x0
    lwz r6, 0x8(r6)
    lwz r7, 0x38(r6)
    b lbl_800F39D0
lbl_800F39C8:
    addi r7, r5, 0x1
    mr r25, r5
lbl_800F39D0:
    subf r6, r25, r7
    mulli r9, r25, 0xb4
    mtctr r6
    cmpw r25, r7
    bge lbl_800F3A60
lbl_800F39E4:
    lwz r7, 0x34(r10)
    addi r6, r9, 0xb0
    lwz r8, 0x4(r3)
    li r26, 0x0
    lwz r7, 0x4(r7)
    lwz r7, 0x3c(r7)
    lwzx r27, r7, r6
    b lbl_800F3A0C
lbl_800F3A04:
    lwz r27, 0x4(r27)
    addi r26, r26, 0x1
lbl_800F3A0C:
    cmplw r26, r8
    bge lbl_800F3A1C
    cmplwi r27, 0x0
    bne lbl_800F3A04
lbl_800F3A1C:
    cmplwi r27, 0x0
    beq lbl_800F3A54
    cmplwi r11, 0x0
    beq lbl_800F3A3C
    lwz r7, 0x8(r27)
    lwz r6, 0xc(r3)
    lwz r7, 0xc(r7)
    stw r6, 0x4(r7)
lbl_800F3A3C:
    cmplwi r12, 0x0
    beq lbl_800F3A54
    lwz r6, 0x8(r27)
    lfs f0, 0x10(r3)
    lwz r6, 0xc(r6)
    stfs f0, 0xc(r6)
lbl_800F3A54:
    addi r9, r9, 0xb4
    addi r25, r25, 0x1
    bdnz lbl_800F39E4
lbl_800F3A60:
    addi r10, r10, 0x4
    addi r4, r4, 0x1
lbl_800F3A68:
    cmpw r4, r0
    blt lbl_800F399C
    b lbl_800F3B40
lbl_800F3A74:
    slwi r6, r4, 2
    clrlwi r10, r7, 31
    add r9, r31, r6
    rlwinm r11, r7, 0, 30, 30
    b lbl_800F3B38
lbl_800F3A88:
    lwz r7, 0x34(r9)
    cmpwi r5, 0x0
    lwz r6, 0x0(r7)
    ori r6, r6, 0x1
    stw r6, 0x0(r7)
    bge lbl_800F3AB4
    lwz r6, 0x34(r9)
    li r12, 0x0
    lwz r6, 0x8(r6)
    lwz r7, 0x38(r6)
    b lbl_800F3ABC
lbl_800F3AB4:
    addi r7, r5, 0x1
    mr r12, r5
lbl_800F3ABC:
    subf r6, r12, r7
    mulli r8, r12, 0xb4
    mtctr r6
    cmpw r12, r7
    bge lbl_800F3B30
lbl_800F3AD0:
    lwz r7, 0x34(r9)
    addi r6, r8, 0xb0
    lwz r7, 0x4(r7)
    lwz r7, 0x3c(r7)
    lwzx r25, r7, r6
    b lbl_800F3B1C
lbl_800F3AE8:
    cmplwi r10, 0x0
    beq lbl_800F3B00
    lwz r7, 0x8(r25)
    lwz r6, 0xc(r3)
    lwz r7, 0xc(r7)
    stw r6, 0x4(r7)
lbl_800F3B00:
    cmplwi r11, 0x0
    beq lbl_800F3B18
    lwz r6, 0x8(r25)
    lfs f0, 0x10(r3)
    lwz r6, 0xc(r6)
    stfs f0, 0xc(r6)
lbl_800F3B18:
    lwz r25, 0x4(r25)
lbl_800F3B1C:
    cmplwi r25, 0x0
    bne lbl_800F3AE8
    addi r8, r8, 0xb4
    addi r12, r12, 0x1
    bdnz lbl_800F3AD0
lbl_800F3B30:
    addi r9, r9, 0x4
    addi r4, r4, 0x1
lbl_800F3B38:
    cmpw r4, r0
    blt lbl_800F3A88
lbl_800F3B40:
    addi r26, r3, 0x14
    b lbl_800F482C
    mr r3, r25
    addi r4, r1, 0x1c
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x1c(r1)
    mr r25, r3
    lwz r27, 0x0(r4)
    cmpwi r27, 0x0
    bge lbl_800F3B74
    lwz r28, 0x54(r31)
    li r27, 0x0
    b lbl_800F3B78
lbl_800F3B74:
    addi r28, r27, 0x1
lbl_800F3B78:
    slwi r0, r27, 2
    add r26, r31, r0
    b lbl_800F3B98
lbl_800F3B84:
    lwz r3, 0x34(r26)
    lwz r3, 0x4(r3)
    bl fn_8010F6D8
    addi r26, r26, 0x4
    addi r27, r27, 0x1
lbl_800F3B98:
    cmpw r27, r28
    blt lbl_800F3B84
    addi r26, r25, 0x4
    b lbl_800F482C
    mr r3, r25
    mr r6, r26
    addi r4, r1, 0x1c
    addi r5, r1, 0x18
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r5, 0x1c(r1)
    mr r26, r3
    lwz r4, 0x18(r1)
    lwz r3, 0x0(r5)
    bl fn_800655C4
    b lbl_800F482C
    mr r3, r25
    mr r6, r26
    addi r4, r1, 0x1c
    addi r5, r1, 0x18
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r5, 0x1c(r1)
    mr r26, r3
    lwz r4, 0x18(r1)
    lwz r3, 0x0(r5)
    bl movement_set_chr
    b lbl_800F482C
    mr r3, r25
    addi r4, r1, 0x1c
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r25, r3
    lwz r0, 0x0(r3)
    cmpwi r0, 0x1
    beq lbl_800F3C48
    bge lbl_800F3C2C
    cmpwi r0, 0x0
    bge lbl_800F3C38
    b lbl_800F3C68
lbl_800F3C2C:
    cmpwi r0, 0x3
    bge lbl_800F3C68
    b lbl_800F3C5C
lbl_800F3C38:
    lwz r3, 0x1c(r1)
    lwz r3, 0x0(r3)
    bl fn_80065CA4
    b lbl_800F3C68
lbl_800F3C48:
    lwz r3, 0x1c(r1)
    li r4, 0x0
    lwz r3, 0x0(r3)
    bl movement_calculate
    b lbl_800F3C68
lbl_800F3C5C:
    lwz r3, 0x1c(r1)
    lwz r3, 0x0(r3)
    bl fn_800651D8
lbl_800F3C68:
    addi r26, r25, 0x4
    b lbl_800F482C
    mr r3, r25
    mr r6, r26
    addi r4, r1, 0x1c
    addi r5, r1, 0x18
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x18(r1)
    addi r26, r3, 0x4
    lwz r0, 0x0(r3)
    lwz r4, 0x0(r4)
    mulli r0, r0, 0xb4
    lwz r3, 0x1c(r1)
    lwz r4, 0x3c(r4)
    add r4, r4, r0
    lwz r4, 0xa8(r4)
    addi r0, r4, 0x44
    stw r0, 0x0(r3)
    b lbl_800F482C
    mr r3, r25
    mr r6, r26
    addi r4, r1, 0x1c
    addi r5, r1, 0x18
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r0, r3
    mr r3, r25
    mr r26, r0
    addi r4, r1, 0x14
    mr r5, r26
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x14(r1)
    mr r25, r3
    lwz r3, 0x0(r4)
    cmplwi r3, 0x0
    beq lbl_800F3D14
    lwz r4, 0x18(r1)
    lwz r3, 0x114(r3)
    lwz r4, 0x0(r4)
    lwz r5, 0x0(r25)
    bl fn_8010F870
    lwz r4, 0x1c(r1)
    stw r3, 0x0(r4)
    b lbl_800F3D34
lbl_800F3D14:
    lwz r3, 0x8(r31)
    lwz r4, 0x18(r1)
    lwz r3, 0x114(r3)
    lwz r4, 0x0(r4)
    lwz r5, 0x0(r25)
    bl fn_8010F870
    lwz r4, 0x1c(r1)
    stw r3, 0x0(r4)
lbl_800F3D34:
    addi r26, r25, 0x4
    b lbl_800F482C
    mr r3, r25
    mr r6, r26
    addi r4, r1, 0x1c
    addi r5, r1, 0x18
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r25
    addi r4, r1, 0x10
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x18(r1)
    mr r26, r3
    lwz r4, 0x0(r4)
    cmplwi r4, 0x0
    beq lbl_800F3D94
    lwz r5, 0x10(r1)
    lwz r3, 0x114(r4)
    lwz r4, 0x110(r4)
    lwz r5, 0x0(r5)
    bl fn_8010F870
    lwz r4, 0x1c(r1)
    stw r3, 0x0(r4)
    b lbl_800F482C
lbl_800F3D94:
    lwz r4, 0x8(r31)
    lwz r5, 0x10(r1)
    lwz r3, 0x114(r4)
    lwz r4, 0x110(r4)
    lwz r5, 0x0(r5)
    bl fn_8010F870
    lwz r4, 0x1c(r1)
    stw r3, 0x0(r4)
    b lbl_800F482C
    mr r3, r25
    mr r6, r26
    addi r4, r1, 0x1c
    addi r5, r1, 0x18
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    mr r5, r3
    mr r3, r25
    addi r4, r1, 0xc
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x18(r1)
    mr r26, r3
    lwz r0, 0x0(r4)
    cmplwi r0, 0x0
    beq lbl_800F3DF8
    mr r5, r0
    b lbl_800F3DFC
lbl_800F3DF8:
    lwz r5, 0x8(r31)
lbl_800F3DFC:
    lwz r4, 0x114(r5)
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r4)
    lwz r7, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_800F3E1C
    lwz r6, 0x28(r4)
    b lbl_800F3E20
lbl_800F3E1C:
    lwz r6, 0x24(r4)
lbl_800F3E20:
    lha r0, 0x0(r6)
    lwz r3, 0x110(r5)
    cmpw r7, r0
    lwz r4, 0x3c(r3)
    bge lbl_800F3E44
    slwi r0, r7, 1
    add r3, r6, r0
    lha r0, 0x2(r3)
    b lbl_800F3E48
lbl_800F3E44:
    mr r0, r7
lbl_800F3E48:
    mulli r0, r0, 0xb4
    lwz r3, 0x1c(r1)
    add r4, r4, r0
    lwz r0, 0xa8(r4)
    stw r0, 0x0(r3)
    b lbl_800F482C
    mr r3, r25
    addi r4, r1, 0x1c
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x1c(r1)
    lwz r8, 0x0(r4)
    cmpwi r8, 0x0
    bge lbl_800F3E88
    lwz r9, 0x54(r31)
    li r8, 0x0
    b lbl_800F3E8C
lbl_800F3E88:
    addi r9, r8, 0x1
lbl_800F3E8C:
    lwz r5, 0x0(r3)
    slwi r4, r8, 2
    subf r0, r8, r9
    srwi r6, r5, 16
    clrlwi r5, r5, 16
    add r7, r31, r4
    mulli r6, r6, 0xb4
    mtctr r0
    cmpw r8, r9
    bge lbl_800F3F4C
lbl_800F3EB4:
    lwz r4, 0x34(r7)
    li r8, 0x0
    lwz r4, 0x4(r4)
    lwz r4, 0x3c(r4)
    addi r0, r4, 0xb0
    lwzx r4, r6, r0
    b lbl_800F3ED8
lbl_800F3ED0:
    lwz r4, 0x4(r4)
    addi r8, r8, 0x1
lbl_800F3ED8:
    cmpw r8, r5
    bge lbl_800F3EE8
    cmplwi r4, 0x0
    bne lbl_800F3ED0
lbl_800F3EE8:
    cmplwi r4, 0x0
    bne lbl_800F3EF8
    li r0, 0x0
    stw r0, 0x1(r0)
lbl_800F3EF8:
    lwz r4, 0x8(r4)
    addi r7, r7, 0x4
    lwz r0, 0x4(r3)
    lwz r4, 0x8(r4)
    lwz r8, 0x64(r4)
    lwz r4, 0x0(r8)
    or r0, r4, r0
    stw r0, 0x0(r8)
    lwz r0, 0x8(r3)
    lwz r4, 0x0(r8)
    andc r0, r4, r0
    stw r0, 0x0(r8)
    lfs f0, 0xc(r3)
    stfs f0, 0x4(r8)
    lfs f0, 0x10(r3)
    stfs f0, 0x8(r8)
    lfs f0, 0x14(r3)
    stfs f0, 0xc(r8)
    lfs f0, 0x18(r3)
    stfs f0, 0x10(r8)
    bdnz lbl_800F3EB4
lbl_800F3F4C:
    addi r26, r3, 0x1c
    b lbl_800F482C
    mr r3, r25
    addi r4, r1, 0x1c
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r30, r3
    lwz r3, 0x1c(r1)
    lwz r28, 0x8(r30)
    addi r5, r30, 0xc
    lwz r27, 0x0(r3)
    clrlwi. r29, r28, 31
    lwz r26, 0x0(r30)
    beq lbl_800F3F90
    mr r3, r25
    addi r4, r1, 0x18
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
lbl_800F3F90:
    rlwinm. r28, r28, 0, 30, 30
    beq lbl_800F3FA8
    mr r3, r25
    addi r4, r1, 0x8
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    mr r5, r3
lbl_800F3FA8:
    cmpwi r27, 0x0
    bge lbl_800F3FBC
    lwz r0, 0x54(r31)
    li r27, 0x0
    b lbl_800F3FC0
lbl_800F3FBC:
    addi r0, r27, 0x1
lbl_800F3FC0:
    lwz r3, 0x4(r30)
    cmpwi r3, 0x0
    blt lbl_800F40B8
    slwi r3, r27, 2
    add r3, r31, r3
    b lbl_800F40AC
lbl_800F3FD8:
    lwz r6, 0x34(r3)
    cmpwi r26, 0x0
    lwz r4, 0x0(r6)
    ori r4, r4, 0x1
    stw r4, 0x0(r6)
    bge lbl_800F4004
    lwz r4, 0x34(r3)
    li r9, 0x0
    lwz r4, 0x8(r4)
    lwz r6, 0x38(r4)
    b lbl_800F400C
lbl_800F4004:
    addi r6, r26, 0x1
    mr r9, r26
lbl_800F400C:
    subf r4, r9, r6
    mulli r8, r9, 0xb4
    mtctr r4
    cmpw r9, r6
    bge lbl_800F40A4
lbl_800F4020:
    lwz r6, 0x34(r3)
    addi r4, r8, 0xb0
    lwz r7, 0x4(r30)
    li r10, 0x0
    lwz r6, 0x4(r6)
    lwz r6, 0x3c(r6)
    lwzx r11, r6, r4
    b lbl_800F4048
lbl_800F4040:
    lwz r11, 0x4(r11)
    addi r10, r10, 0x1
lbl_800F4048:
    cmplw r10, r7
    bge lbl_800F4058
    cmplwi r11, 0x0
    bne lbl_800F4040
lbl_800F4058:
    cmplwi r11, 0x0
    beq lbl_800F4098
    cmplwi r29, 0x0
    beq lbl_800F407C
    lwz r4, 0x18(r1)
    lwz r6, 0x8(r11)
    lwz r4, 0x0(r4)
    lwz r6, 0xc(r6)
    stw r4, 0x4(r6)
lbl_800F407C:
    cmplwi r28, 0x0
    beq lbl_800F4098
    lwz r6, 0x8(r1)
    lwz r4, 0x8(r11)
    lfs f0, 0x0(r6)
    lwz r4, 0xc(r4)
    stfs f0, 0xc(r4)
lbl_800F4098:
    addi r8, r8, 0xb4
    addi r9, r9, 0x1
    bdnz lbl_800F4020
lbl_800F40A4:
    addi r3, r3, 0x4
    addi r27, r27, 0x1
lbl_800F40AC:
    cmpw r27, r0
    blt lbl_800F3FD8
    b lbl_800F4184
lbl_800F40B8:
    slwi r3, r27, 2
    add r7, r31, r3
    b lbl_800F417C
lbl_800F40C4:
    lwz r4, 0x34(r7)
    cmpwi r26, 0x0
    lwz r3, 0x0(r4)
    ori r3, r3, 0x1
    stw r3, 0x0(r4)
    bge lbl_800F40F0
    lwz r3, 0x34(r7)
    li r8, 0x0
    lwz r3, 0x8(r3)
    lwz r4, 0x38(r3)
    b lbl_800F40F8
lbl_800F40F0:
    addi r4, r26, 0x1
    mr r8, r26
lbl_800F40F8:
    subf r3, r8, r4
    mulli r6, r8, 0xb4
    mtctr r3
    cmpw r8, r4
    bge lbl_800F4174
lbl_800F410C:
    lwz r4, 0x34(r7)
    addi r3, r6, 0xb0
    lwz r4, 0x4(r4)
    lwz r4, 0x3c(r4)
    lwzx r9, r4, r3
    b lbl_800F4160
lbl_800F4124:
    cmplwi r29, 0x0
    beq lbl_800F4140
    lwz r3, 0x18(r1)
    lwz r4, 0x8(r9)
    lwz r3, 0x0(r3)
    lwz r4, 0xc(r4)
    stw r3, 0x4(r4)
lbl_800F4140:
    cmplwi r28, 0x0
    beq lbl_800F415C
    lwz r4, 0x8(r1)
    lwz r3, 0x8(r9)
    lfs f0, 0x0(r4)
    lwz r3, 0xc(r3)
    stfs f0, 0xc(r3)
lbl_800F415C:
    lwz r9, 0x4(r9)
lbl_800F4160:
    cmplwi r9, 0x0
    bne lbl_800F4124
    addi r6, r6, 0xb4
    addi r8, r8, 0x1
    bdnz lbl_800F410C
lbl_800F4174:
    addi r7, r7, 0x4
    addi r27, r27, 0x1
lbl_800F417C:
    cmpw r27, r0
    blt lbl_800F40C4
lbl_800F4184:
    mr r26, r5
    b lbl_800F482C
    mr r3, r25
    addi r4, r1, 0x1c
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x1c(r1)
    lwz r4, 0x0(r4)
    cmpwi r4, 0x0
    bge lbl_800F41B4
    lwz r6, 0x54(r31)
    li r4, 0x0
    b lbl_800F41B8
lbl_800F41B4:
    addi r6, r4, 0x1
lbl_800F41B8:
    lwz r7, 0x0(r3)
    srwi r0, r7, 16
    srwi r5, r7, 24
    extsb. r9, r0
    extsb r0, r5
    mr r5, r0
    extrwi r0, r7, 8, 16
    blt lbl_800F4298
    slwi r7, r4, 2
    add r11, r31, r7
    b lbl_800F428C
lbl_800F41E4:
    lwz r8, 0x34(r11)
    cmpwi r5, 0x0
    lwz r7, 0x0(r8)
    ori r7, r7, 0x2
    stw r7, 0x0(r8)
    bge lbl_800F4210
    lwz r7, 0x34(r11)
    li r25, 0x0
    lwz r7, 0x8(r7)
    lwz r8, 0x38(r7)
    b lbl_800F4218
lbl_800F4210:
    addi r8, r5, 0x1
    mr r25, r5
lbl_800F4218:
    subf r7, r25, r8
    mulli r10, r25, 0xb4
    mtctr r7
    cmpw r25, r8
    bge lbl_800F4284
lbl_800F422C:
    lwz r8, 0x34(r11)
    addi r7, r10, 0xb0
    li r12, 0x0
    lwz r8, 0x4(r8)
    lwz r8, 0x3c(r8)
    lwzx r7, r8, r7
    b lbl_800F4250
lbl_800F4248:
    lwz r7, 0x4(r7)
    addi r12, r12, 0x1
lbl_800F4250:
    cmpw r12, r9
    bge lbl_800F4260
    cmplwi r7, 0x0
    bne lbl_800F4248
lbl_800F4260:
    cmplwi r7, 0x0
    beq lbl_800F4278
    lwz r7, 0x8(r7)
    lwz r8, 0x0(r3)
    lwz r7, 0x10(r7)
    stbx r8, r7, r0
lbl_800F4278:
    addi r10, r10, 0xb4
    addi r25, r25, 0x1
    bdnz lbl_800F422C
lbl_800F4284:
    addi r11, r11, 0x4
    addi r4, r4, 0x1
lbl_800F428C:
    cmpw r4, r6
    blt lbl_800F41E4
    b lbl_800F4344
lbl_800F4298:
    slwi r7, r4, 2
    add r10, r31, r7
    b lbl_800F433C
lbl_800F42A4:
    lwz r8, 0x34(r10)
    cmpwi r5, 0x0
    lwz r7, 0x0(r8)
    ori r7, r7, 0x2
    stw r7, 0x0(r8)
    bge lbl_800F42D0
    lwz r7, 0x34(r10)
    li r11, 0x0
    lwz r7, 0x8(r7)
    lwz r8, 0x38(r7)
    b lbl_800F42D8
lbl_800F42D0:
    addi r8, r5, 0x1
    mr r11, r5
lbl_800F42D8:
    subf r7, r11, r8
    mulli r9, r11, 0xb4
    mtctr r7
    cmpw r11, r8
    bge lbl_800F4334
lbl_800F42EC:
    lwz r8, 0x34(r10)
    addi r7, r9, 0xb0
    lwz r8, 0x4(r8)
    lwz r8, 0x3c(r8)
    lwzx r12, r8, r7
    b lbl_800F4320
lbl_800F4304:
    cmplwi r12, 0x0
    beq lbl_800F431C
    lwz r7, 0x8(r12)
    lwz r8, 0x0(r3)
    lwz r7, 0x10(r7)
    stbx r8, r7, r0
lbl_800F431C:
    lwz r12, 0x4(r12)
lbl_800F4320:
    cmplwi r12, 0x0
    bne lbl_800F4304
    addi r9, r9, 0xb4
    addi r11, r11, 0x1
    bdnz lbl_800F42EC
lbl_800F4334:
    addi r10, r10, 0x4
    addi r4, r4, 0x1
lbl_800F433C:
    cmpw r4, r6
    blt lbl_800F42A4
lbl_800F4344:
    addi r26, r3, 0x4
    b lbl_800F482C
    mr r3, r25
    mr r6, r26
    addi r4, r1, 0x1c
    addi r5, r1, 0x18
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x1c(r1)
    lwz r9, 0x0(r4)
    cmpwi r9, 0x0
    bge lbl_800F437C
    lwz r10, 0x54(r31)
    li r9, 0x0
    b lbl_800F4380
lbl_800F437C:
    addi r10, r9, 0x1
lbl_800F4380:
    lwz r6, 0x0(r3)
    slwi r4, r9, 2
    subf r0, r9, r10
    srwi r5, r6, 16
    clrlwi r6, r6, 16
    add r7, r31, r4
    mulli r8, r5, 0xb4
    mtctr r0
    cmpw r9, r10
    bge lbl_800F4408
lbl_800F43A8:
    lwz r4, 0x34(r7)
    li r5, 0x0
    lwz r4, 0x4(r4)
    lwz r4, 0x3c(r4)
    addi r0, r4, 0xb0
    lwzx r4, r8, r0
    b lbl_800F43CC
lbl_800F43C4:
    lwz r4, 0x4(r4)
    addi r5, r5, 0x1
lbl_800F43CC:
    cmpw r5, r6
    bge lbl_800F43DC
    cmplwi r4, 0x0
    bne lbl_800F43C4
lbl_800F43DC:
    cmplwi r4, 0x0
    bne lbl_800F43EC
    li r0, 0x0
    stw r0, 0x1(r0)
lbl_800F43EC:
    lwz r5, 0x18(r1)
    addi r7, r7, 0x4
    lwz r4, 0x8(r4)
    lfs f0, 0x0(r5)
    lwz r4, 0x14(r4)
    stfs f0, 0x10(r4)
    bdnz lbl_800F43A8
lbl_800F4408:
    addi r26, r3, 0x4
    b lbl_800F482C
    mr r3, r25
    mr r6, r26
    addi r4, r1, 0x1c
    addi r5, r1, 0x18
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r4, 0x1c(r1)
    lwz r9, 0x0(r4)
    cmpwi r9, 0x0
    bge lbl_800F4440
    lwz r10, 0x54(r31)
    li r9, 0x0
    b lbl_800F4444
lbl_800F4440:
    addi r10, r9, 0x1
lbl_800F4444:
    lwz r6, 0x0(r3)
    slwi r4, r9, 2
    subf r0, r9, r10
    srwi r5, r6, 16
    clrlwi r6, r6, 16
    add r7, r31, r4
    mulli r8, r5, 0xb4
    mtctr r0
    cmpw r9, r10
    bge lbl_800F44D0
lbl_800F446C:
    lwz r4, 0x34(r7)
    li r5, 0x0
    lwz r4, 0x4(r4)
    lwz r4, 0x3c(r4)
    addi r0, r4, 0xb0
    lwzx r4, r8, r0
    b lbl_800F4490
lbl_800F4488:
    lwz r4, 0x4(r4)
    addi r5, r5, 0x1
lbl_800F4490:
    cmpw r5, r6
    bge lbl_800F44A0
    cmplwi r4, 0x0
    bne lbl_800F4488
lbl_800F44A0:
    cmplwi r4, 0x0
    bne lbl_800F44B0
    li r0, 0x0
    stw r0, 0x1(r0)
lbl_800F44B0:
    lwz r4, 0x8(r4)
    addi r7, r7, 0x4
    lwz r5, 0x18(r1)
    lwz r4, 0x8(r4)
    lfs f0, 0x0(r5)
    lwz r4, 0x64(r4)
    stfs f0, 0x10(r4)
    bdnz lbl_800F446C
lbl_800F44D0:
    addi r26, r3, 0x4
    b lbl_800F482C
    mr r3, r25
    addi r4, r1, 0x1c
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x1c(r1)
    lwz r6, 0x0(r3)
    lwz r7, 0x0(r4)
    cmpwi r7, 0x0
    bge lbl_800F4504
    lwz r8, 0x54(r31)
    li r7, 0x0
    b lbl_800F4508
lbl_800F4504:
    addi r8, r7, 0x1
lbl_800F4508:
    slwi r4, r7, 2
    subf r0, r7, r8
    add r5, r31, r4
    mulli r6, r6, 0xb4
    mtctr r0
    cmpw r7, r8
    bge lbl_800F455C
lbl_800F4524:
    lwz r4, 0x34(r5)
    lwz r4, 0x4(r4)
    lwz r4, 0x3c(r4)
    addi r0, r4, 0xa8
    lwzx r4, r6, r0
    cmplwi r4, 0x0
    beq lbl_800F4554
    lwz r4, 0x7c(r4)
    cmplwi r4, 0x0
    beq lbl_800F4554
    lfs f0, 0x4(r3)
    stfs f0, 0x10(r4)
lbl_800F4554:
    addi r5, r5, 0x4
    bdnz lbl_800F4524
lbl_800F455C:
    addi r26, r3, 0x8
    b lbl_800F482C
    mr r3, r25
    addi r4, r1, 0x1c
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x1c(r1)
    lwz r4, 0x0(r4)
    cmpwi r4, 0x0
    bge lbl_800F458C
    lwz r5, 0x54(r31)
    li r4, 0x0
    b lbl_800F4590
lbl_800F458C:
    addi r5, r4, 0x1
lbl_800F4590:
    cmpw r4, r5
    slwi r0, r4, 2
    add r7, r31, r0
    subf r4, r4, r5
    bge lbl_800F46BC
    srwi. r0, r4, 2
    mtctr r0
    beq lbl_800F4680
lbl_800F45B0:
    lwz r5, 0x34(r7)
    lwz r0, 0x0(r3)
    lwz r6, 0x4(r5)
    lwz r5, 0x4(r6)
    or r0, r5, r0
    stw r0, 0x4(r6)
    lwz r5, 0x34(r7)
    lwz r0, 0x4(r3)
    lwz r6, 0x4(r5)
    lwz r5, 0x4(r6)
    andc r0, r5, r0
    stw r0, 0x4(r6)
    lwz r5, 0x38(r7)
    lwz r0, 0x0(r3)
    lwz r6, 0x4(r5)
    lwz r5, 0x4(r6)
    or r0, r5, r0
    stw r0, 0x4(r6)
    lwz r5, 0x38(r7)
    lwz r0, 0x4(r3)
    lwz r6, 0x4(r5)
    lwz r5, 0x4(r6)
    andc r0, r5, r0
    stw r0, 0x4(r6)
    lwz r5, 0x3c(r7)
    lwz r0, 0x0(r3)
    lwz r6, 0x4(r5)
    lwz r5, 0x4(r6)
    or r0, r5, r0
    stw r0, 0x4(r6)
    lwz r5, 0x3c(r7)
    lwz r0, 0x4(r3)
    lwz r6, 0x4(r5)
    lwz r5, 0x4(r6)
    andc r0, r5, r0
    stw r0, 0x4(r6)
    lwz r5, 0x40(r7)
    lwz r0, 0x0(r3)
    lwz r6, 0x4(r5)
    lwz r5, 0x4(r6)
    or r0, r5, r0
    stw r0, 0x4(r6)
    lwz r5, 0x40(r7)
    addi r7, r7, 0x10
    lwz r0, 0x4(r3)
    lwz r6, 0x4(r5)
    lwz r5, 0x4(r6)
    andc r0, r5, r0
    stw r0, 0x4(r6)
    bdnz lbl_800F45B0
    andi. r4, r4, 0x3
    beq lbl_800F46BC
lbl_800F4680:
    mtctr r4
lbl_800F4684:
    lwz r5, 0x34(r7)
    lwz r0, 0x0(r3)
    lwz r6, 0x4(r5)
    lwz r5, 0x4(r6)
    or r0, r5, r0
    stw r0, 0x4(r6)
    lwz r5, 0x34(r7)
    addi r7, r7, 0x4
    lwz r0, 0x4(r3)
    lwz r6, 0x4(r5)
    lwz r5, 0x4(r6)
    andc r0, r5, r0
    stw r0, 0x4(r6)
    bdnz lbl_800F4684
lbl_800F46BC:
    addi r26, r3, 0x8
    b lbl_800F482C
    mr r3, r25
    mr r6, r26
    addi r4, r1, 0x1c
    addi r5, r1, 0x18
    bl EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
    lwz r5, 0x18(r1)
    mr r26, r3
    lwz r4, 0x1c(r1)
    lwz r0, 0x0(r5)
    slwi r0, r0, 2
    add r3, r31, r0
    lwz r3, 0x34(r3)
    lwz r0, 0x4(r3)
    stw r0, 0x0(r4)
    b lbl_800F482C
    mr r3, r25
    addi r4, r1, 0x1c
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x1c(r1)
    mr r25, r3
    lwz r0, 0x0(r3)
    lwz r29, 0x0(r4)
    lwz r3, 0x4(r3)
    cmpwi r29, 0x0
    bge lbl_800F4734
    lwz r30, 0x54(r31)
    li r29, 0x0
    b lbl_800F4738
lbl_800F4734:
    addi r30, r29, 0x1
lbl_800F4738:
    mulli r27, r0, 0xb4
    slwi r0, r29, 2
    mr r28, r3
    add r26, r31, r0
    b lbl_800F4778
lbl_800F474C:
    lwz r3, 0x34(r26)
    lwz r3, 0x4(r3)
    lwz r3, 0x3c(r3)
    addi r0, r3, 0xa8
    lwzx r3, r27, r0
    cmplwi r3, 0x0
    beq lbl_800F4770
    mr r4, r28
    bl HSD_JObjSetFlagsAll
lbl_800F4770:
    addi r26, r26, 0x4
    addi r29, r29, 0x1
lbl_800F4778:
    cmpw r29, r30
    blt lbl_800F474C
    addi r26, r25, 0x8
    b lbl_800F482C
    mr r3, r25
    addi r4, r1, 0x1c
    bl EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
    lwz r4, 0x1c(r1)
    mr r25, r3
    lwz r0, 0x0(r3)
    lwz r29, 0x0(r4)
    lwz r3, 0x4(r3)
    cmpwi r29, 0x0
    bge lbl_800F47BC
    lwz r30, 0x54(r31)
    li r29, 0x0
    b lbl_800F47C0
lbl_800F47BC:
    addi r30, r29, 0x1
lbl_800F47C0:
    mulli r28, r0, 0xb4
    slwi r0, r29, 2
    mr r26, r3
    add r27, r31, r0
    b lbl_800F4820
lbl_800F47D4:
    lwz r3, 0x34(r27)
    lwz r3, 0x4(r3)
    lwz r3, 0x3c(r3)
    addi r0, r3, 0xb0
    lwzx r31, r28, r0
    b lbl_800F4810
lbl_800F47EC:
    cmplwi r31, 0x0
    beq lbl_800F480C
    beq lbl_800F4800
    lwz r3, 0x8(r31)
    b lbl_800F4804
lbl_800F4800:
    li r3, 0x0
lbl_800F4804:
    mr r4, r26
    bl HSD_MObjSetFlags
lbl_800F480C:
    lwz r31, 0x4(r31)
lbl_800F4810:
    cmplwi r31, 0x0
    bne lbl_800F47EC
    addi r27, r27, 0x4
    addi r29, r29, 0x1
lbl_800F4820:
    cmpw r29, r30
    blt lbl_800F47D4
    addi r26, r25, 0x8
lbl_800F482C:
    mr r3, r26
    psq_l f31, 0x58(r1), 0, 0
    lfd f31, 0x50(r1)
    lmw r25, 0x34(r1)
    lwz r0, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

#else
/* RKO (03/10/26 21:08) — T5.52: C del port del arranque del sistema de partículas del juego, desde el asm. Como stub,
 * fn_800E69B4 no inicializaba nada: las listas libres de partículas, generadores y AppSRT quedaban vacías,
 * psAddGeneratorAppSRT (0x4B/0F de la VM) devolvía 0 y el script de combate acababa en un return sin pila. */
#include <string.h>
#include "guest/gmem.h"

struct HSD_GObj;
extern gu32 lbl_80277390;   /* sistema de partículas activo */
extern gu32 lbl_80277394;   /* GObj de dibujo de las partículas */
extern gu32 lbl_80277398;   /* tarea de partículas (0x14 B: +0 activa, +4 estado) */
extern gu32 lbl_802773C0;   /* máscara de personajes cuyas familias se dibujan */
extern gs16 lbl_80222FB0;   /* pausa del juego (SlibPause, +0) */
extern u8 lbl_8022342C[];   /* GameState: +0x58 escena */
void psInitParticle(s32 nfree);
void psInitGenerator(s32 num);
s32 psInitAppSRT(s32 num, u32 size);
void psInterpretParticles(u32 mask);
void psExecGenerator(u32 mask);
void psDispParticles(u32 mask, s32 pass);
void HSD_JObjSetSPtclCallback(void* cb);
void HSD_JObjSetDPtclCallback(void* cb);
void HSD_JObjSetPtclTargetCallback(void* cb);
void* psCreateGeneratorIDJObjS(s32 link, s32 bank, s32 id, void* jobj); /* T5.61: con prototipo (lo llama 0x0E/01) */
void* psCreateGeneratorIDJObjD(s32 link, s32 bank, s32 id, void* jobj);
void psSetPointJObjNodup();
struct HSD_GObj* fn_801D7D88(u16 classifier, u8 p_link, u8 priority);
void fn_801D8520(struct HSD_GObj* gobj, void* cb, u8 gx_link, u8 priority);
void* TskSetPrevMalloc(int prio, void* fn, u32 size);
void TskFree(void* data);
void fn_800E657C(s32 x);
void fn_800E66AC(void);

/* RKO (04/10/26 08:57) — T5.53: fn_800E657C y fn_800E66AC, desde el asm. Familias de partículas (lbl_80277830: +0x0
 * siguiente, +0x18 tipo, +0x19 enlace, +0x1C u16 id) y listas de partículas por familia (lbl_8024AD70[16]: +0x0
 * siguiente, +0x8 tipo). */
#define E_U32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
extern gu32 lbl_80277830;   /* lista de familias */
extern gu32 lbl_8024AD70[16];
extern u8 lbl_802261D8[];   /* GameCfg: +0x221C sceneWork */
void psRestartFamily(s32 id, s32 link);
void psKillParticle(void* p);
void psKillGenerator(void* g);
s32 fn_8004F234(s32 x);
s32 fn_8004F460(s32 x);
void fn_800E61D4(s32 family);

/* reiniciar las familias del enlace 1 (las de la escena) y marcar el bit 1 de la máscara de dibujo. Si había alguna:
 * con x = 0, si fn_8004F234(0) o fn_8004F460(0), fn_800E61D4(1) y se quita el bit (releyendo la máscara); con x = 1,
 * se quita si la palabra +0x0 de sceneWork->+0x3C tiene el bit 8 (con el valor ya escrito, sin releer, como el asm);
 * otros x, nada. Cada frame desde el dibujo de partículas (fn_800E6934, x = 1). */
void fn_800E657C(s32 x) {
    u8* f;
    s32 n = 0;
    u32 m;

    if (lbl_80277830.v == 0) return;
    for (f = DP(u8, lbl_80277830.v); f != NULL; f = DP(u8, E_U32(f, 0x0))) {
        if (f[0x19] == 1) {
            psRestartFamily(((gu16*)(f + 0x1C))->v, 1);
            n++;
        }
    }
    m = lbl_802773C0.v | 2;
    lbl_802773C0.v = m;
    if (n == 0) return;
    if (x == 1) {
        u8* sw = DP(u8, E_U32(lbl_802261D8, 0x221C));

        if (E_U32(DP(u8, E_U32(sw, 0x3C)), 0x0) & 8) lbl_802773C0.v = m & ~2u;
    } else if (x == 0) {
        if (fn_8004F234(0) != 0 || fn_8004F460(0) != 0) {
            fn_800E61D4(1);
            lbl_802773C0.v &= ~2u;
        }
    }
}

/* matar todas las partículas de las 16 listas y todas las familias salvo las de tipo 3 (se lee el siguiente antes de
 * matar). El asm guarda en r28 un 0 fijo que condiciona psKillGenerator: siempre se llama. */
void fn_800E66AC(void) {
    s32 i;
    u8 *p, *nx;

    for (i = 0; i < 0x10; i++) {
        for (p = DP(u8, lbl_8024AD70[i].v); p != NULL; p = nx) {
            u8 k = p[0x8];

            nx = DP(u8, E_U32(p, 0x0));
            if (k == 0 || (u8)(k - 1) <= 1 || k >= 4) psKillParticle(p);
        }
    }
    for (p = DP(u8, lbl_80277830.v); p != NULL; p = nx) {
        u8 k = p[0x18];

        nx = DP(u8, E_U32(p, 0x0));
        if (k == 0 || (u8)(k - 1) <= 1 || k >= 4) psKillGenerator(p);
    }
}

/* dibujo de las partículas (callback de GX del GObj, gx_link 0x19): pasadas 0-2 de psDispParticles */
void fn_800E6934(struct HSD_GObj* gobj, u32 pass) {
    (void)gobj;
    fn_800E657C(1);
    if (lbl_80277390.v == 0) return;
    if (pass == 2) {
        psDispParticles(lbl_802773C0.v, 2);
    } else if (pass == 1) {
        psDispParticles(lbl_802773C0.v, 1);
    } else if (pass == 0) {
        psDispParticles(lbl_802773C0.v, 0);
    }
}

/* fin de la tarea: la libera si el sistema estaba activo */
void fn_800E6678(void* t) {
    if (lbl_80277390.v != 0) {
        TskFree(t);
        lbl_80277390.v = 0;
    }
}

/* tarea de partículas (prioridad 0x12). Mensaje 1: pasar a fin (0xF0) → 1; 0x800 con la escena 0x3E9: fn_800E66AC → 1;
 * otros: 0. Sin mensaje: estado 0 → 1; en 1, si el juego no está en pausa, intérprete y generadores de todas las
 * listas; 0xF0-0xF1: fn_800E6678 (liberarla). */
int fn_800E6794(void* data, int msg) {
    u8* t = (u8*)data;
    s32 st;

    if ((u32)msg != 0) {
        if (msg & 1) {
            ((gu32*)(t + 4))->v = 0xF0;
            return 1;
        }
        if ((msg & 0x800) && ((gs32*)(lbl_8022342C + 0x58))->v == 0x3E9) {
            fn_800E66AC();
            return 1;
        }
        return 0;
    }
    st = ((gs32*)(t + 4))->v;
    if (st == 0) {
        ((gu32*)(t + 4))->v = 1;
        st = 1;
    }
    if (st == 1) {
        if (lbl_80222FB0.v != 0) return 0;
        psInterpretParticles(0);
        psExecGenerator(0);
    } else if (st >= 0xF0 && st < 0xF2) {
        fn_800E6678(t);
    }
    return 0;
}

/* RKO (08/10/26 13:41) — T5.54: fn_800E68E4, desde el asm: cierre del sistema de partículas al acabar la escena. Destruye el
 * GObj de dibujo (si lo hay; se borra la global), libera la tarea (fn_800E6678 solo lo hace si el sistema estaba activo) y
 * mata/libera partículas, generadores y AppSRT. Como stub, el GObj de dibujo quedaba vivo de una escena a otra. */
void fn_801D7E68(struct HSD_GObj* gobj);
void psKillAllParticle(void);
void psKillAllGenerator(void);
void psRemoveParticle(void);
void psRemoveGenerator(void);
void psRemoveAppSRT(void);

void fn_800E68E4(void) {
    if (lbl_80277394.v != 0) {
        fn_801D7E68(DP(struct HSD_GObj, lbl_80277394.v));
        lbl_80277394.v = 0;
    }
    fn_800E6678(DP(void, lbl_80277398.v));
    psKillAllParticle();
    psKillAllGenerator();
    psRemoveParticle();
    psRemoveGenerator();
    psRemoveAppSRT();
}

/* arranque del sistema de partículas (lo llama la inicialización de la escena de combate con 0x384, 0x5A, 0x3C) */
void fn_800E69B4(s32 nparticle, s32 ngen, s32 nappsrt) {
    struct HSD_GObj* g;
    u8* t;

    lbl_80277390.v = 1;
    psInitParticle(nparticle);
    psInitGenerator(ngen);
    psInitAppSRT(nappsrt, 0x74);
    HSD_JObjSetSPtclCallback(GFNP(psCreateGeneratorIDJObjS));
    HSD_JObjSetDPtclCallback(GFNP(psCreateGeneratorIDJObjD));
    HSD_JObjSetPtclTargetCallback(GFNP(psSetPointJObjNodup));
    g = fn_801D7D88(0x8000, 0x1E, 0x80);
    lbl_80277394.v = GADDR(g);
    fn_801D8520(g, GFNP(fn_800E6934), 0x19, 0x80);
    t = (u8*)TskSetPrevMalloc(0x12, GFNP(fn_800E6794), 0x14);
    lbl_80277398.v = GADDR(t);
    memset(t, 0, 0x14);
    ((gu32*)DP(u8, lbl_80277398.v))[0].v = 1;
    ((gu32*)DP(u8, lbl_80277398.v))[1].v = 0;
}

/* RKO (09/10/26 20:12) — T5.57: fn_800E7170 y fn_800E85E8, desde el asm. fn_800E85E8 es el manejador 6 de lbl_80212BB0
 * (0x2A/01 de la VM, despachado desde seq12.c con los valores crudos de a y b y el subopcode bajo x); crea un efecto de
 * personaje con fn_800E7170 a partir de un descriptor del script. Como stub devolvía NULL y el hilo repetía el 0x2A/01
 * en cada pasada (8064 llamadas en la ejecución larga de T5.56). */
#include "guest/ppcfp.h"

struct _SEQ_T;
extern const gf64 lbl_8027A020;   /* 0.1 (doble): escala de las posiciones de la tabla */
extern char lbl_802029B0[];       /* "chr/cmn/1001" */
int TskSendMsgTOT(int prio, int msg, int cnt);
void* fn_800710B0(char* path, u32 flags);
void* fn_80114B0C(void* ap, void* mp, s32 i, s32 alt);
void* fn_8014E818(void* chr, u32 flags, s32 n, u32 v, u32 sh);
void* fn_800E7170(void* chr, void* mdl, void* desc, void* tbl);
unsigned int* fn_800E85E8(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc);
unsigned int* fn_800E9018(struct _SEQ_T* seq, void* b, unsigned int* pc);

/* efecto del personaje chr (modelo mdl) según el descriptor d del script (+0x0 flags, +0x4/+0x8/+0xC para fn_8014E818,
 * +0x10 u16, +0x14 float, +0x18/+0x1C u16, +0x20/+0x24 palabras) y la tabla t (0x14 B por nodo: hueco, x, y, z,
 * palabra). Con el bit 0x80000 de los flags es un evento de escena: GameState +0x54 = +0x4 de chr + 0x3E8, +0x58 = d+0x24,
 * +0x60 = d+0x1C y mensaje 0x800 a las tareas de prioridad 0x10, una vez; si alguna lo atiende (≠ 0), NULL. Si no (o si
 * nadie lo atendió), fn_8014E818 crea el efecto o (NULL → NULL): +0x18 = fichero chr/cmn/1001, +0x1C = 2, +0x20 = 0,
 * +0x3E/+0x40/+0x42 (u16), +0x54 (float, como bits), +0x48 y +0x44 desde d, y a cada nodo de su lista (centinela en
 * +0xC: el primero en +0x14; nodo +0x0 dato, 1 = fin; +0x8 siguiente) le pone en +0x334 la matriz del hueco
 * (fn_80114B0C con el +0x114 de chr, sin alternativa; se guarda en crudo, puede ser 0x44), en +0x10/+0x14/+0x18 la
 * posición por 0.1 (fmul doble + frsp) y en +0x338 la quinta palabra. */
void* fn_800E7170(void* chr, void* mdl, void* desc, void* tbl) {
    u8* d = (u8*)desc;
    u32 t = GADDR(tbl), n, e;
    u8* o;
    f32 x, y, z;

    if (E_U32(d, 0x0) & 0x80000) {
        E_U32(lbl_8022342C, 0x54) = E_U32(chr, 0x4) + 0x3E8;
        E_U32(lbl_8022342C, 0x58) = E_U32(d, 0x24);
        E_U32(lbl_8022342C, 0x60) = E_U32(d, 0x1C);
        if (TskSendMsgTOT(0x10, 0x800, 1) != 0) return NULL;
    }
    o = DP(u8, GADDR(fn_8014E818(chr, E_U32(d, 0x0), (s32)E_U32(d, 0x4), E_U32(d, 0x8), E_U32(d, 0xC))));
    if (o == NULL) return NULL;
    E_U32(o, 0x18) = GADDR(fn_800710B0(lbl_802029B0, 0));
    E_U32(o, 0x1C) = 2;
    E_U32(o, 0x20) = 0;
    ((gu16*)(o + 0x3E))->v = (u16)E_U32(d, 0x10);
    E_U32(o, 0x54) = E_U32(d, 0x14);
    ((gu16*)(o + 0x40))->v = (u16)E_U32(d, 0x18);
    ((gu16*)(o + 0x42))->v = (u16)E_U32(d, 0x1C);
    E_U32(o, 0x48) = E_U32(d, 0x20);
    E_U32(o, 0x44) = E_U32(d, 0x24);
    for (n = E_U32(o, 0x14); (e = E_U32(DP(u8, n), 0x0)) != 1; n = E_U32(DP(u8, n), 0x8)) {
        u8* p = DP(u8, e);

        E_U32(p, 0x334) = GA_RAW(fn_80114B0C(DP(void, E_U32(chr, 0x114)), mdl, (s32)E_U32(DP(u8, t), 0x0), -1));
        x = ((gf32*)DP(u8, t + 0x4))->v;
        y = ((gf32*)DP(u8, t + 0x8))->v;
        z = ((gf32*)DP(u8, t + 0xC))->v;
        ((gf32*)(p + 0x10))->v = PPC_FRSP(lbl_8027A020.v * (f64)x);
        ((gf32*)(p + 0x14))->v = PPC_FRSP(lbl_8027A020.v * (f64)y);
        ((gf32*)(p + 0x18))->v = PPC_FRSP(lbl_8027A020.v * (f64)z);
        E_U32(p, 0x338) = E_U32(DP(u8, t), 0x10);
        t += 0x14;
    }
    return o;
}

/* manejador 6 de lbl_80212BB0: descriptor en la base del script (+0x5C del registro del hilo 0, como fn_800E93A4) +
 * pc[0] y su tabla 0x28 B después. x = 0: fn_800E7170 y sigue en pc + 1; x = 1: además, si da efecto, +0x40/+0x42 (u16)
 * y +0x48 = pc[1..3], y sigue en pc + 4; otro x (comparación con signo): nada y sigue en pc. */
unsigned int* fn_800E85E8(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc) {
    u32 s;
    u8* o;

    if ((s32)x == 1) {
        s = E_U32(DP(u8, E_U32(seq, 0x14)), 0x5C) + ((gu32*)pc)[0].v;
        o = DP(u8, GADDR(fn_800E7170(DP(void, a), DP(void, b), DP(void, s), DP(void, s + 0x28))));
        if (o != NULL) {
            ((gu16*)(o + 0x40))->v = (u16)((gu32*)pc)[1].v;
            ((gu16*)(o + 0x42))->v = (u16)((gu32*)pc)[2].v;
            E_U32(o, 0x48) = ((gu32*)pc)[3].v;
        }
        pc += 4;
    } else if ((s32)x == 0) {
        s = E_U32(DP(u8, E_U32(seq, 0x14)), 0x5C) + ((gu32*)pc)[0].v;
        fn_800E7170(DP(void, a), DP(void, b), DP(void, s), DP(void, s + 0x28));
        pc += 1;
    }
    return pc;
}

/* RKO (09/10/26 20:27) — T5.57: fn_800E9018, desde el asm: manejador 0xCD de lbl_80212868 (evento de escena del 0x2A/00,
 * despachado por fn_800E9518 con (seq, b, pc); alcanzado en la ejecución larga de T5.56, 27 veces como stub). Evento de
 * cámara sobre el personaje b (sin comprobar NULL, como el asm): GameState +0x60 = pc[0] (hueco), +0x64 = pc[4],
 * +0x868 = modelo de b (+0x110), +0xAE0/+0xAE4/+0xAE8 = pc[1..3] por 0.1 (fmul doble + frsp; se escribe primero z) y
 * +0x864 = matriz del hueco pc[0] (fn_80114B0C con el +0x114 de b, sin alternativa; en crudo). Si la matriz no es 0,
 * mensaje 0x800 a las tareas de prioridad 0x10, una vez. Sigue en pc + 5. */
unsigned int* fn_800E9018(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 i = ((gu32*)pc)[0].v, m, j;
    f32 x, y, z;

    (void)seq;
    E_U32(lbl_8022342C, 0x60) = i;
    E_U32(lbl_8022342C, 0x64) = ((gu32*)pc)[4].v;
    m = E_U32(b, 0x110);
    E_U32(lbl_8022342C, 0x868) = m;
    z = ((gf32*)pc)[3].v;
    y = ((gf32*)pc)[2].v;
    x = ((gf32*)pc)[1].v;
    ((gf32*)(lbl_8022342C + 0xAE8))->v = PPC_FRSP(lbl_8027A020.v * (f64)z);
    ((gf32*)(lbl_8022342C + 0xAE0))->v = PPC_FRSP(lbl_8027A020.v * (f64)x);
    ((gf32*)(lbl_8022342C + 0xAE4))->v = PPC_FRSP(lbl_8027A020.v * (f64)y);
    j = GA_RAW(fn_80114B0C(DP(void, E_U32(b, 0x114)), DP(void, m), (s32)i, -1));
    E_U32(lbl_8022342C, 0x864) = j;
    if (j != 0) TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 5;
}

/* RKO (10/10/26 07:21) — T5.58: fn_800E90CC, desde el asm: manejador 0xCC de lbl_80212868 (evento de escena del 0x2A/00).
 * Pasó de 56 a 317 llamadas como stub en la ejecución larga en cuanto fn_80115BF0/fn_80115CD8 dejaron de repetir el
 * 0x2A/00 (como stub devolvía NULL y el hilo repetía el evento). Es fn_800E9018 sin el +0x64: GameState +0x60 = pc[0]
 * (hueco), +0x868 = modelo de b (+0x110; b sin comprobar NULL, como el asm), +0xAE0/+0xAE4/+0xAE8 = pc[1..3] por 0.1
 * (fmul doble + frsp; se escribe primero z) y +0x864 = matriz del hueco pc[0] (fn_80114B0C con el +0x114 de b, sin
 * alternativa; en crudo). Si la matriz no es 0, mensaje 0x800 a las tareas de prioridad 0x10, una vez. Sigue en pc + 4. */
unsigned int* fn_800E90CC(struct _SEQ_T* seq, void* b, unsigned int* pc);

unsigned int* fn_800E90CC(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 i = ((gu32*)pc)[0].v, m, j;
    f32 x, y, z;

    (void)seq;
    E_U32(lbl_8022342C, 0x60) = i;
    m = E_U32(b, 0x110);
    E_U32(lbl_8022342C, 0x868) = m;
    z = ((gf32*)pc)[3].v;
    y = ((gf32*)pc)[2].v;
    x = ((gf32*)pc)[1].v;
    ((gf32*)(lbl_8022342C + 0xAE8))->v = PPC_FRSP(lbl_8027A020.v * (f64)z);
    ((gf32*)(lbl_8022342C + 0xAE0))->v = PPC_FRSP(lbl_8027A020.v * (f64)x);
    ((gf32*)(lbl_8022342C + 0xAE4))->v = PPC_FRSP(lbl_8027A020.v * (f64)y);
    j = GA_RAW(fn_80114B0C(DP(void, E_U32(b, 0x114)), DP(void, m), (s32)i, -1));
    E_U32(lbl_8022342C, 0x864) = j;
    if (j != 0) TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 4;
}

/* RKO (10/10/26 07:24) — T5.58: el resto de los manejadores 0xC8-0xD1 de lbl_80212868 que viven en esta TU (fn_800E8D54,
 * fn_800E8E20, fn_800E8EDC, fn_800E8F5C, fn_800E9178, fn_800E9224, fn_800E92C8 y fn_800E9368), desde el asm. Al portar
 * fn_800E90CC apareció fn_800E8EDC con 1313 llamadas como stub (devolvía NULL y el hilo repetía el 0x2A/00); los demás son
 * de la misma familia y van juntos. Todos escriben en GameState (lbl_8022342C): +0x60 hueco, +0x64/+0x68 parámetros,
 * +0x460/+0x464 floats copiados como palabras, +0x864 matriz del hueco (en crudo) y +0x868 modelo; con matriz ≠ 0 mandan
 * el mensaje 0x800 a las tareas de prioridad 0x10, una vez, y devuelven el pc siguiente. Ninguno toca +0x58. */
void* fn_80114AE4(void* mp, s32 i);
unsigned int* fn_800E8D54(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_800E8E20(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_800E8EDC(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_800E8F5C(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_800E9178(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_800E9224(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_800E92C8(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_800E9368(struct _SEQ_T* seq, void* b, unsigned int* pc);

/* +0x864 = matriz del hueco i del personaje b: con b, fn_80114B0C con su +0x114 y su modelo (+0x110), sin alternativa;
 * sin b, fn_80114AE4 con el +0x110 de la dirección 0 (el asm lee [0 + 0x110] y cae; en el port también, por DP) */
static void scene_ev_slot(void* b, u32 i) {
    if (b != NULL) {
        E_U32(lbl_8022342C, 0x864) = GA_RAW(fn_80114B0C(DP(void, E_U32(b, 0x114)), DP(void, E_U32(b, 0x110)), (s32)i, -1));
    } else {
        E_U32(lbl_8022342C, 0x864) = GA_RAW(fn_80114AE4(DP(void, ((gu32*)DP(u8, GADDR(b) + 0x110))->v), (s32)i));
    }
}

/* manejador 0xD1: como fn_800E9018 con +0x64/+0x68 = pc[4..5] y +0x460/+0x464 = pc[6..7]; sigue en pc + 8 */
unsigned int* fn_800E8D54(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 i = ((gu32*)pc)[0].v, m, j;
    f32 x, y, z;

    (void)seq;
    E_U32(lbl_8022342C, 0x60) = i;
    E_U32(lbl_8022342C, 0x64) = ((gu32*)pc)[4].v;
    E_U32(lbl_8022342C, 0x68) = ((gu32*)pc)[5].v;
    E_U32(lbl_8022342C, 0x460) = ((gu32*)pc)[6].v;
    E_U32(lbl_8022342C, 0x464) = ((gu32*)pc)[7].v;
    m = E_U32(b, 0x110);
    E_U32(lbl_8022342C, 0x868) = m;
    z = ((gf32*)pc)[3].v;
    y = ((gf32*)pc)[2].v;
    x = ((gf32*)pc)[1].v;
    ((gf32*)(lbl_8022342C + 0xAE8))->v = PPC_FRSP(lbl_8027A020.v * (f64)z);
    ((gf32*)(lbl_8022342C + 0xAE0))->v = PPC_FRSP(lbl_8027A020.v * (f64)x);
    ((gf32*)(lbl_8022342C + 0xAE4))->v = PPC_FRSP(lbl_8027A020.v * (f64)y);
    j = GA_RAW(fn_80114B0C(DP(void, E_U32(b, 0x114)), DP(void, m), (s32)i, -1));
    E_U32(lbl_8022342C, 0x864) = j;
    if (j != 0) TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 8;
}

/* manejador 0xD0: como fn_800E9018 con +0x460 = pc[5]; sigue en pc + 6 */
unsigned int* fn_800E8E20(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 i = ((gu32*)pc)[0].v, m, j;
    f32 x, y, z;

    (void)seq;
    E_U32(lbl_8022342C, 0x60) = i;
    E_U32(lbl_8022342C, 0x64) = ((gu32*)pc)[4].v;
    E_U32(lbl_8022342C, 0x460) = ((gu32*)pc)[5].v;
    m = E_U32(b, 0x110);
    E_U32(lbl_8022342C, 0x868) = m;
    z = ((gf32*)pc)[3].v;
    y = ((gf32*)pc)[2].v;
    x = ((gf32*)pc)[1].v;
    ((gf32*)(lbl_8022342C + 0xAE8))->v = PPC_FRSP(lbl_8027A020.v * (f64)z);
    ((gf32*)(lbl_8022342C + 0xAE0))->v = PPC_FRSP(lbl_8027A020.v * (f64)x);
    ((gf32*)(lbl_8022342C + 0xAE4))->v = PPC_FRSP(lbl_8027A020.v * (f64)y);
    j = GA_RAW(fn_80114B0C(DP(void, E_U32(b, 0x114)), DP(void, m), (s32)i, -1));
    E_U32(lbl_8022342C, 0x864) = j;
    if (j != 0) TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 6;
}

/* manejador 0xCF: con b, +0x864 = matriz del modelo de b (fn_80114AE4 con su +0x110) en el hueco pc[0]; sin b, +0x864 se
 * queda como estaba. +0x60 = pc[0], +0x64 = pc[1] y, si +0x864 (leído tras +0x60) no es 0, el mensaje; sigue en pc + 2 */
unsigned int* fn_800E8EDC(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 j;

    (void)seq;
    if (b != NULL) E_U32(lbl_8022342C, 0x864) = GA_RAW(fn_80114AE4(DP(void, E_U32(b, 0x110)), (s32)((gu32*)pc)[0].v));
    E_U32(lbl_8022342C, 0x60) = ((gu32*)pc)[0].v;
    j = E_U32(lbl_8022342C, 0x864);
    E_U32(lbl_8022342C, 0x64) = ((gu32*)pc)[1].v;
    if (j != 0) TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 2;
}

/* manejador 0xCE: +0x864 (scene_ev_slot con pc[0]), +0x60 = pc[0], +0x64/+0x68 = pc[1..2], +0x460/+0x464 = pc[3..4] y,
 * si +0x864 (leído tras +0x60) no es 0, el mensaje; sigue en pc + 5 */
unsigned int* fn_800E8F5C(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 j;

    (void)seq;
    scene_ev_slot(b, ((gu32*)pc)[0].v);
    E_U32(lbl_8022342C, 0x60) = ((gu32*)pc)[0].v;
    j = E_U32(lbl_8022342C, 0x864);
    E_U32(lbl_8022342C, 0x64) = ((gu32*)pc)[1].v;
    E_U32(lbl_8022342C, 0x68) = ((gu32*)pc)[2].v;
    E_U32(lbl_8022342C, 0x460) = ((gu32*)pc)[3].v;
    E_U32(lbl_8022342C, 0x464) = ((gu32*)pc)[4].v;
    if (j != 0) TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 5;
}

/* manejador 0xCB: como fn_800E8F5C con +0x64 = pc[1] y +0x460 = pc[2]; sigue en pc + 3 */
unsigned int* fn_800E9178(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 j;

    (void)seq;
    scene_ev_slot(b, ((gu32*)pc)[0].v);
    E_U32(lbl_8022342C, 0x60) = ((gu32*)pc)[0].v;
    j = E_U32(lbl_8022342C, 0x864);
    E_U32(lbl_8022342C, 0x64) = ((gu32*)pc)[1].v;
    E_U32(lbl_8022342C, 0x460) = ((gu32*)pc)[2].v;
    if (j != 0) TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 3;
}

/* manejador 0xCA: como fn_800E8F5C con +0x64 = pc[1]; sigue en pc + 2 */
unsigned int* fn_800E9224(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 j;

    (void)seq;
    scene_ev_slot(b, ((gu32*)pc)[0].v);
    E_U32(lbl_8022342C, 0x60) = ((gu32*)pc)[0].v;
    j = E_U32(lbl_8022342C, 0x864);
    E_U32(lbl_8022342C, 0x64) = ((gu32*)pc)[1].v;
    if (j != 0) TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 2;
}

/* manejador 0xC9: +0x60 = pc[0] (antes de la matriz), +0x864 (scene_ev_slot con ese valor, sin releer pc[0]) y, si
 * +0x864 releído no es 0, el mensaje; sigue en pc + 1 */
unsigned int* fn_800E92C8(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 i = ((gu32*)pc)[0].v;

    (void)seq;
    E_U32(lbl_8022342C, 0x60) = i;
    scene_ev_slot(b, i);
    if (E_U32(lbl_8022342C, 0x864) != 0) TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 1;
}

/* manejador 0xC8: solo el mensaje 0x800 a las tareas de prioridad 0x10, una vez; sigue en el mismo pc */
unsigned int* fn_800E9368(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    (void)b;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc;
}

/* RKO (08/10/26 13:41) — T5.54: fn_800E9518, desde el asm: evento de escena del grupo 0x2A/00 de la VM. Guarda en
 * GameState +0x54 el +0x14 de a más uno (0 sin a), +0x58 el id y +0x860 b, y salta al manejador idx de lbl_80212868
 * con (seq, b, pc), que devuelve el pc. El índice se escala en 32 bits como el slwi del asm. */
struct _SEQ_T;
typedef unsigned int* (*SceneEvFn)(struct _SEQ_T* seq, void* b, unsigned int* pc);
extern gu32 lbl_80212868[0xD2];   /* manejadores de los eventos de escena */
int TskSendMsgTOT(int prio, int msg, int cnt);

/* RKO (08/10/26 18:54) — T5.55: fn_800E93A4, desde el asm: manejador 0xC de lbl_80212868 (0x2A/00 de un script que
 * lanza el hilo principal al montar el combate, en la rama de get_disable_water() ≠ 0). Como stub devolvía NULL: el
 * hilo repetía el 0x2A/00 en cada pasada y fn_800E9518 volvía a poner a 0 GameState +0x54 (vía libre a la carga de los
 * personajes) y +0x58 (su cerrojo) justo después de que el primer personaje cogiera el cerrojo. El hilo principal veía
 * +0x58 = 0, daba la carga por terminada y el hilo de ojos del hueco 0 miraba a un rival aún sin modelo (0x55/03, caída
 * de T5.54). Siempre sigue en pc + 4 palabras (pc[0] = desplazamiento de un nombre en el script, pc[1..3] = posición).
 * Con el bit 3 de lbl_802233A8 +0x4: carga el fichero de ese nombre (fn_800710B0(nombre, 0)); tras la palabra del NUL
 * vienen dos palabras para fn_800E5510 y un float; si fn_800E5510 da objeto, +0x24..+0x2C = pc[1..3], +0x3C = ese
 * float, y a cada nodo de su lista +0x10 (+0x0 dato, 1 = fin; +0x8 siguiente) le copia las tablas que siguen (u16 en
 * +0x10 y en +0x10 + n·2, float en +0x10 + n·4 y palabra en +0x10 + n·8, cada una avanzando por nodo, con n = +0x20 del
 * objeto, releído cada vez como el asm). Los lfs/stfs sin aritmética se copian como bits; las direcciones, en 32
 * bits. */
extern u8 lbl_802233A8[];
void* fn_800710B0(char* path, u32 flags);
void* fn_800E5510(void* file, u32 a, u32 b);

unsigned int* fn_800E93A4(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 s, w, v, n, h, fl, wd;
    u8* o;
    u8* nd;
    void* f;

    (void)b;
    /* reg[0] +0x5C = base del script; el asm lo lee antes de mirar el bit */
    s = E_U32(DP(u8, E_U32(seq, 0x14)), 0x5C) + ((gu32*)pc)[0].v;
    if (!(E_U32(lbl_802233A8, 0x4) & 8)) return pc + 4;
    f = fn_800710B0(DP(char, s), 0);
    for (;;) { /* palabra con un byte NUL (fin del nombre) */
        w = E_U32(DP(u8, s), 0x0);
        if (!(w & 0xFF000000) || !(w & 0x00FF0000) || !(w & 0x0000FF00) || !(w & 0x000000FF)) break;
        s += 4;
    }
    o = DP(u8, GADDR(fn_800E5510(f, E_U32(DP(u8, s), 0x4), E_U32(DP(u8, s), 0x8))));
    if (o == NULL) return pc + 4;
    E_U32(o, 0x24) = ((gu32*)pc)[1].v;
    E_U32(o, 0x28) = ((gu32*)pc)[2].v;
    E_U32(o, 0x2C) = ((gu32*)pc)[3].v;
    E_U32(o, 0x3C) = E_U32(DP(u8, s), 0xC);
    h = fl = s + 0x10;
    wd = s;
    for (w = E_U32(o, 0x10); (v = E_U32(DP(u8, w), 0x0)) != 1; w = E_U32(DP(u8, w), 0x8)) {
        nd = DP(u8, v);
        ((gu16*)(nd + 0x30))->v = ((gu16*)DP(u8, h))->v;
        n = E_U32(o, 0x20);
        ((gu16*)(nd + 0x32))->v = ((gu16*)DP(u8, h + (n << 1)))->v;
        h += 2;
        n = E_U32(o, 0x20);
        E_U32(nd, 0x34) = E_U32(DP(u8, fl + (n << 2)), 0x0);
        fl += 4;
        n = E_U32(o, 0x20);
        E_U32(nd, 0x38) = E_U32(DP(u8, wd + (n << 3) + 0x10), 0x0);
        wd += 4;
    }
    return pc + 4;
}

/* manejador 0 de lbl_80212868: mensaje 0x800 (fin de escena) a las tareas de prioridad 0x10, una vez; sigue en pc */
unsigned int* fn_800E94DC(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    (void)b;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc;
}

unsigned int* fn_800E9518(struct _SEQ_T* seq, u32 id, u32 idx, void* a, void* b, unsigned int* pc) {
    u32 fn;

    if (a == NULL) {
        ((gu32*)(lbl_8022342C + 0x54))->v = 0;
    } else {
        ((gu32*)(lbl_8022342C + 0x54))->v = ((gu32*)((u8*)a + 0x14))->v + 1;
    }
    fn = DP(gu32, GADDR(lbl_80212868) + (idx << 2))->v;
    ((gu32*)(lbl_8022342C + 0x58))->v = id;
    ((gu32*)(lbl_8022342C + 0x860))->v = GADDR(b);
    return GFNCALL(SceneEvFn, fn)(seq, b, pc);
}

/* RKO (09/10/26 22:10) — T5.58: fn_800E7030 y fn_800E8540, desde el asm. fn_800E8540 es el manejador 7 de lbl_80212BB0
 * (0x2A/01 de la VM, como fn_800E85E8) y crea un efecto de personaje con fn_800E7030, cuyo creador es fn_80154B18 (hueco
 * tras code_8014cb78.c; RKO (14/10/26 20:31) — T5.64: ya con C en code_8014fdf0.c, con su tarea y su liberador). Como
 * stub devolvía NULL y el hilo repetía el
 * 0x2A/01 en cada pasada (3801 llamadas en la ejecución larga de T5.57). */
void* fn_80154B18(void* chr, u32 a, u32 b, u32 c);
void* fn_80114AE4(void* mp, s32 i);
void file_sprintf_concat(char* dst, u32 kind, int idx, int a, int b, char* ext);
void* fn_800E7030(void* chr, void* mdl, void* desc, s32 i);
unsigned int* fn_800E8540(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc);

/* efecto del personaje chr (modelo mdl) en el hueco i según el descriptor d del script (+0x0 flags, +0x4/+0x8/+0xC para
 * fn_80154B18, +0x10/+0x14 u16, +0x18 palabra y desde +0x20 una entrada de 0x10 B por nodo: x, y, z, w). fn_80154B18 crea
 * el efecto o (NULL → NULL); a cada nodo de su lista (el primero en +0x14; nodo +0x0 dato, 1 = fin; +0x8 siguiente) le
 * pone en +0x10/+0x14/+0x18 la posición y en +0x54 la w, por 0.1 (fmul doble + frsp; w se lee tras guardar la posición,
 * como el asm). Después: +0x0 |= d+0x0 | 0x1000, +0x18 = fichero de file_sprintf_concat(1, +0x1C de chr, 0xA), +0x2C =
 * matriz del hueco (fn_80114B0C con el +0x114 de chr, sin alternativa) o, si da 0, la del modelo (fn_80114AE4), las dos
 * en crudo, y +0x36/+0x38 (u16) y +0x44 desde d. */
void* fn_800E7030(void* chr, void* mdl, void* desc, s32 i) {
    u8* d = (u8*)desc;
    u32 t = GADDR(desc) + 0x20, n, e;
    u8* o;
    char buf[0x20];

    o = DP(u8, GADDR(fn_80154B18(chr, E_U32(d, 0x4), E_U32(d, 0x8), E_U32(d, 0xC))));
    if (o == NULL) return NULL;
    for (n = E_U32(o, 0x14); (e = E_U32(DP(u8, n), 0x0)) != 1; n = E_U32(DP(u8, n), 0x8)) {
        u8* p = DP(u8, e);
        f32 x = ((gf32*)DP(u8, t))->v;
        f32 y = ((gf32*)DP(u8, t + 0x4))->v;
        f32 z = ((gf32*)DP(u8, t + 0x8))->v;

        ((gf32*)(p + 0x10))->v = PPC_FRSP(lbl_8027A020.v * (f64)x);
        ((gf32*)(p + 0x14))->v = PPC_FRSP(lbl_8027A020.v * (f64)y);
        ((gf32*)(p + 0x18))->v = PPC_FRSP(lbl_8027A020.v * (f64)z);
        ((gf32*)(p + 0x54))->v = PPC_FRSP(lbl_8027A020.v * (f64)((gf32*)DP(u8, t + 0xC))->v);
        t += 0x10;
    }
    E_U32(o, 0x0) = E_U32(o, 0x0) | (E_U32(d, 0x0) | 0x1000);
    file_sprintf_concat(buf, 1, (int)E_U32(chr, 0x1C), 0xA, 0, NULL);
    E_U32(o, 0x18) = GADDR(fn_800710B0(buf, 0));
    E_U32(o, 0x2C) = GA_RAW(fn_80114B0C(DP(void, E_U32(chr, 0x114)), mdl, i, -1));
    if (E_U32(o, 0x2C) == 0) E_U32(o, 0x2C) = GA_RAW(fn_80114AE4(mdl, i));
    ((gu16*)(o + 0x36))->v = (u16)E_U32(d, 0x10);
    ((gu16*)(o + 0x38))->v = (u16)E_U32(d, 0x14);
    E_U32(o, 0x44) = E_U32(d, 0x18);
    return o;
}

/* manejador 7 de lbl_80212BB0: descriptor en la base del script (+0x5C del registro del hilo 0) + pc[0], leído antes de
 * mirar x como el asm; hueco = pc[1]. x = 0: fn_800E7030 y sigue en pc + 2; x = 1: además, si da efecto, +0x36/+0x38
 * (u16) y +0x44 = pc[2..4], y sigue en pc + 5; otro x (comparación con signo): nada y sigue en pc. */
unsigned int* fn_800E8540(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc) {
    u32 s = E_U32(DP(u8, E_U32(seq, 0x14)), 0x5C) + ((gu32*)pc)[0].v;
    u8* o;

    if ((s32)x == 1) {
        o = DP(u8, GADDR(fn_800E7030(DP(void, a), DP(void, b), DP(void, s), (s32)((gu32*)pc)[1].v)));
        if (o != NULL) {
            ((gu16*)(o + 0x36))->v = (u16)((gu32*)pc)[2].v;
            ((gu16*)(o + 0x38))->v = (u16)((gu32*)pc)[3].v;
            E_U32(o, 0x44) = ((gu32*)pc)[4].v;
        }
        pc += 5;
    } else if ((s32)x == 0) {
        fn_800E7030(DP(void, a), DP(void, b), DP(void, s), (s32)((gu32*)pc)[1].v);
        pc += 2;
    }
    return pc;
}

/* RKO (09/10/26 23:13) — T5.58: fn_800E81C8 y fn_800E8C04, desde el asm. fn_800E8C04 es el manejador 1 de lbl_80212BB0
 * (0x2A/01, como fn_800E8540): apareció en la ejecución larga en cuanto se portó fn_800E8540 (1098 llamadas como stub, que
 * hacía repetir el 0x2A/01). Su creador fn_8014FCA0 (code_8014cb78.c; RKO (14/10/26 20:31) — T5.64: ya con C, con su
 * tarea fn_8014F880) seguía sin C en T5.58: devolvía NULL y no se creaba nada, así
 * que no quedan tareas vivas sin su C (ver code_8014cb78.c). */
extern const gf32 lbl_8027A038;   /* 0.0 */
void* fn_8014FCA0(u32 flags, void* v1, void* v2);
void PSMTXMultVec(const f32* m, const void* src, void* dst);
void* fn_800E81C8(void* chr, void* mdl, void* desc, void* vec, s32 i);
unsigned int* fn_800E8C04(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc);

/* efecto del personaje chr (modelo mdl) en el hueco i según el descriptor d (+0x0 flags, +0x4/+0x8 palabras, +0xC float,
 * +0x10 y +0x20 dos vectores de 4 floats, +0x30-+0x48 siete floats, +0x4C/+0x50 palabras) y el desplazamiento vec.
 * fn_8014FCA0(flags, d+0x10·0.1, d+0x20·0.1) crea el efecto o (los vectores van por la pila; fmul doble + frsp;
 * NULL → NULL). Después: +0x80 = matriz del hueco (fn_80114B0C con el +0x114 de chr, sin alternativa) o, si da 0, la del
 * modelo (fn_80114AE4), las dos en crudo; +0x84 = vec; +0x5C/+0x6C/+0x7C = la matriz por vec; +0x34-+0x4C = d+0x30-+0x48;
 * +0x94/+0x98/+0x10/+0x9C/+0xA0 = d+0x8/+0xC/+0x4/+0x4C/+0x50. Las copias lfs/stfs van como palabras. */
void* fn_800E81C8(void* chr, void* mdl, void* desc, void* vec, s32 i) {
    u8* d = (u8*)desc;
    gf32 v1[4], v2[4], w[3];
    u8* o;
    s32 k;

    for (k = 0; k < 4; k++) v1[k].v = PPC_FRSP(lbl_8027A020.v * (f64)((gf32*)(d + 0x10))[k].v);
    for (k = 0; k < 4; k++) v2[k].v = PPC_FRSP(lbl_8027A020.v * (f64)((gf32*)(d + 0x20))[k].v);
    o = DP(u8, GADDR(fn_8014FCA0(E_U32(d, 0x0), (void*)v1, (void*)v2)));
    if (o == NULL) return NULL;
    E_U32(o, 0x80) = GA_RAW(fn_80114B0C(DP(void, E_U32(chr, 0x114)), mdl, i, -1));
    if (E_U32(o, 0x80) == 0) E_U32(o, 0x80) = GA_RAW(fn_80114AE4(mdl, i));
    E_U32(o, 0x84) = E_U32(vec, 0x0);
    E_U32(o, 0x88) = E_U32(vec, 0x4);
    E_U32(o, 0x8C) = E_U32(vec, 0x8);
    PSMTXMultVec(DP(f32, E_U32(o, 0x80)), o + 0x84, (void*)w);
    E_U32(o, 0x5C) = E_U32(w, 0x0);
    E_U32(o, 0x6C) = E_U32(w, 0x4);
    E_U32(o, 0x7C) = E_U32(w, 0x8);
    for (k = 0; k < 7; k++) E_U32(o, 0x34 + k * 4) = E_U32(d, 0x30 + k * 4);
    E_U32(o, 0x94) = E_U32(d, 0x8);
    E_U32(o, 0x98) = E_U32(d, 0xC);
    E_U32(o, 0x10) = E_U32(d, 0x4);
    E_U32(o, 0x9C) = E_U32(d, 0x4C);
    E_U32(o, 0xA0) = E_U32(d, 0x50);
    return o;
}

/* manejador 1 de lbl_80212BB0; hueco = pc[0]. x = 0: descriptor en la base del script + pc[1] y desplazamiento 0, y
 * sigue en pc + 2; x = 1: descriptor en la base + pc[4] y desplazamiento pc[1..3]·0.1 (fmul doble + frsp), y sigue en
 * pc + 5; otro x (comparación con signo): nada y sigue en pc. */
unsigned int* fn_800E8C04(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc) {
    gf32 v[3];
    u32 s;

    if ((s32)x == 1) {
        f32 z = ((gf32*)pc)[3].v, y = ((gf32*)pc)[2].v, xx = ((gf32*)pc)[1].v;

        s = E_U32(DP(u8, E_U32(seq, 0x14)), 0x5C) + ((gu32*)pc)[4].v;
        v[2].v = PPC_FRSP(lbl_8027A020.v * (f64)z);
        v[1].v = PPC_FRSP(lbl_8027A020.v * (f64)y);
        v[0].v = PPC_FRSP(lbl_8027A020.v * (f64)xx);
        fn_800E81C8(DP(void, a), DP(void, b), DP(void, s), (void*)v, (s32)((gu32*)pc)[0].v);
        pc += 5;
    } else if ((s32)x == 0) {
        s = E_U32(DP(u8, E_U32(seq, 0x14)), 0x5C) + ((gu32*)pc)[1].v;
        ((gu32*)v)[0].v = ((const gu32*)&lbl_8027A038)->v;
        ((gu32*)v)[1].v = ((const gu32*)&lbl_8027A038)->v;
        ((gu32*)v)[2].v = ((const gu32*)&lbl_8027A038)->v;
        fn_800E81C8(DP(void, a), DP(void, b), DP(void, s), (void*)v, (s32)((gu32*)pc)[0].v);
        pc += 2;
    }
    return pc;
}

/* RKO (10/10/26 13:49) — T5.59: fn_800E72EC y fn_800E8698, desde el asm. fn_800E8698 es el manejador 5 de lbl_80212BB0
 * (0x2A/01, como fn_800E85E8): seguía en stub y el hilo repetía el 0x2A/01 en cada pasada. Su creador fn_80147E00 (hueco
 * entre code_80114b74.c y code_80148418.c) sigue sin C: devuelve NULL y no se crea nada (el pc sí avanza). */
void* fn_80147E00(void* chr, s32 n, s32 sh, u32 flags);
void* fn_800E72EC(void* chr, void* mdl, void* desc, s32 i, s32 n, s32 sh, void* vec);
unsigned int* fn_800E8698(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc);

/* efecto del personaje chr (modelo mdl) en el hueco i según el descriptor d (+0x0 flags, +0x4-+0x14 y +0x1C-+0x24
 * palabras, +0x18 float) y la posición vec. fn_80147E00(chr, n, sh, d+0x0) crea el efecto o (NULL → NULL). Después:
 * +0x38 = matriz del hueco (fn_80114B0C con el +0x114 de chr, sin alternativa) o, si da 0, la del modelo (fn_80114AE4),
 * las dos en crudo; +0x2C/+0x30/+0x34 = vec; +0x4 |= d+0x0; +0x4C/+0x50/+0x68/+0x6C/+0x70 = d+0x4…+0x14 (con +0x70 ≠ 0,
 * +0x4 |= 0x2000); +0x74 = d+0x18 · 0.1 (fmul doble + frsp); +0x78/+0x80/+0x84 = d+0x1C/+0x20/+0x24. Las copias
 * lfs/stfs van como palabras. */
void* fn_800E72EC(void* chr, void* mdl, void* desc, s32 i, s32 n, s32 sh, void* vec) {
    u8* d = (u8*)desc;
    u8* o;

    o = DP(u8, GADDR(fn_80147E00(chr, n, sh, E_U32(d, 0x0))));
    if (o == NULL) return NULL;
    E_U32(o, 0x38) = GA_RAW(fn_80114B0C(DP(void, E_U32(chr, 0x114)), mdl, i, -1));
    if (E_U32(o, 0x38) == 0) E_U32(o, 0x38) = GA_RAW(fn_80114AE4(mdl, i));
    E_U32(o, 0x2C) = E_U32(vec, 0x0);
    E_U32(o, 0x30) = E_U32(vec, 0x4);
    E_U32(o, 0x34) = E_U32(vec, 0x8);
    E_U32(o, 0x4) = E_U32(o, 0x4) | E_U32(d, 0x0);
    E_U32(o, 0x4C) = E_U32(d, 0x4);
    E_U32(o, 0x50) = E_U32(d, 0x8);
    E_U32(o, 0x68) = E_U32(d, 0xC);
    E_U32(o, 0x6C) = E_U32(d, 0x10);
    E_U32(o, 0x70) = E_U32(d, 0x14);
    if (E_U32(o, 0x70) != 0) E_U32(o, 0x4) |= 0x2000;
    ((gf32*)(o + 0x74))->v = PPC_FRSP(lbl_8027A020.v * (f64)((gf32*)(d + 0x18))->v);
    E_U32(o, 0x78) = E_U32(d, 0x1C);
    E_U32(o, 0x80) = E_U32(d, 0x20);
    E_U32(o, 0x84) = E_U32(d, 0x24);
    return o;
}

/* manejador 5 de lbl_80212BB0: descriptor en la base del script (+0x5C del registro del hilo 0) + pc[6], hueco = pc[0],
 * n/sh = pc[4]/pc[5] y posición pc[1..3]·0.1 (fmul doble + frsp). x = 0: fn_800E72EC y sigue en pc + 7; x = 1: además,
 * si da efecto, +0x68/+0x6C/+0x80 = pc[7..9], y sigue en pc + 10 (comparaciones con signo). Otro x: el asm llama igual a
 * fn_800E72EC pero con r0 sin escribir como descriptor, que ahí es el LR del mflr (0x800B1824, la vuelta del bctrl de
 * 0x2A/01 en 0x800B1820, su único llamador), y sigue en pc. No se reproduce: ningún script de la ISO lo pide (los 122
 * 0x2A/01 con el manejador 5 llevan x = 1; build/t559/eft2/scan2a01.py), así que el port no crea nada y sigue en pc. */
unsigned int* fn_800E8698(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc) {
    gf32 v[3];
    u32 s;
    u8* o;
    f32 z, y, xx;

    if ((s32)x != 0 && (s32)x != 1) return pc; /* ver arriba: desviación consciente en una rama inalcanzable */
    s = E_U32(DP(u8, E_U32(seq, 0x14)), 0x5C) + ((gu32*)pc)[6].v;
    z = ((gf32*)pc)[3].v;
    y = ((gf32*)pc)[2].v;
    xx = ((gf32*)pc)[1].v;
    v[2].v = PPC_FRSP(lbl_8027A020.v * (f64)z);
    v[1].v = PPC_FRSP(lbl_8027A020.v * (f64)y);
    v[0].v = PPC_FRSP(lbl_8027A020.v * (f64)xx);
    o = (u8*)fn_800E72EC(DP(void, a), DP(void, b), DP(void, s), (s32)((gu32*)pc)[0].v, (s32)((gu32*)pc)[4].v,
                         (s32)((gu32*)pc)[5].v, (void*)v);
    if (o != NULL && (s32)x == 1) {
        E_U32(o, 0x68) = ((gu32*)pc)[7].v;
        E_U32(o, 0x6C) = ((gu32*)pc)[8].v;
        E_U32(o, 0x80) = ((gu32*)pc)[9].v;
    }
    return (s32)x == 1 ? pc + 10 : pc + 7;
}

/* RKO (12/10/26 14:34) — T5.61: fn_800EA538, fn_800EC63C, fn_800E686C, fn_800E6B08 y fn_800E844C, desde el asm.
 * fn_800EA538 y fn_800EC63C son los manejadores 0x10 y 0x0E de lbl_80212C40 (la VM de efectos de EFT_SEQ_Exec,
 * code_800f7a88.c): (T, bloque de registros, pc) → pc siguiente, o NULL = esperar. Como stub, fn_800EA538 era el más
 * llamado de la frontera (462 891 llamadas en la ejecución larga de T5.60): cada script de efecto que llegaba a un 0x10
 * se quedaba esperando en él para siempre. fn_800E844C es el manejador 9 de lbl_80212BB0 (0x2A/01, despachado desde
 * seq12.c como fn_800E85E8; 1507 llamadas como stub, que hacía repetir el 0x2A/01) y crea un efecto con fn_800E6B08.
 * Convenciones (las de eft_scmd.c):
 *  - El subopcode va en el byte 2 de la palabra en pc; los operandos salen de EFT_REG_CMD1/CMD2 (eft_scmd.c) como
 *    direcciones de consola de su valor (un registro del bloque, una estructura del juego, una palabra del script…).
 *    Un operando cuyo descriptor no escribe nada deja en el asm la palabra que hubiera en su hueco de la pila (basura
 *    del llamante): en C empiezan en NULL (pauta de T5.49). Los huecos se reutilizan como en el asm (0x10/02/0C vuelve
 *    a decodificar a y b sobre los mismos).
 *  - Los descriptores de efecto del script son relativos al pc (GADDR(pc) + palabra, en u32 como el asm).
 *  - Las copias lfs/stfs sin aritmética van como palabras; las conversiones int → float con la constante 0x4330… de
 *    MWCC son PPC_FRSP((f64)x) (fsubs con la resta exacta); fmuls/fmadds/fadds/fsubs/fdivs con ppcfp.h (NaN de frA).
 *  - El resultado de los creadores de efectos va a +0x6C del bloque (y casi siempre también a +0x68, el r26 de la VM). */
struct HSD_GObj;
extern const gf32 lbl_8027A040;   /* 360/65536 (ángulo → grados) */
extern const gf32 lbl_8027A044;   /* 0.0 */
extern const gf32 lbl_8027A048;   /* 65536/360 (grados → ángulo) */
extern const gf32 lbl_8027A050;   /* 2π/65536 (ángulo → radianes) */
extern const gf32 lbl_8027A068;   /* 1.0 */
extern const gf32 lbl_8027A06C;   /* 1e-5 (vector nulo en 0x10/01/02) */
extern const gf64 lbl_8027A070;   /* 0.1 (doble) */
extern gu32 lbl_8027703C;         /* tabla de senos (f32, 0x4000 por vuelta; coseno = +0x1000 entradas) */
extern gu32 lbl_80277078;         /* .sbss: valor que lee 0x10/0x2D */

unsigned int* EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi(void* reg, unsigned int** a, unsigned int* pc);
unsigned int* EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi(void* reg, unsigned int** a, unsigned int** b,
                                                                       unsigned int* pc);
#define EH_CMD1 EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
#define EH_CMD2 EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi

/* callees con C del port */
void* fn_8001D71C(s32 i);
s32 fn_8001D6E8(s32 i);
void PSMTXCopy(const f32* src, f32* dst);
f32 PSVECMag(const void* v);
f32 fn_80062090(void);
s32 fn_800A02A8(void* m, void* slot, f32 x);
s32 fn_800A0198(void* m, void* slot, f32 x);
s32 handle_mot_flags(void* p);
s32 fn_8006EA3C(void* p, s32 n, f32 blend);
void fn_800655C4(u8* m, gf32* v);
void fn_8006593C(void* m, s32 ang);
void HSD_JObjSetupMatrixSub(void* jobj);
s32 fn_80042254(gf32* v);
s32 fn_800421C4(gf32* v);
void play_hiki_or_hiki2_sound(u32 x, s32 chr);
void fn_80072388(void* m);
void fn_800722F0(void* m);
void fn_80076664(void* m);
void fn_800766F4(void* m, u8* desc, int idx, int flag);
void fn_80076B90(void* m, int idx, u32 addr, u32 flags);
u8* fn_8004F570(u8* c);
u8* fn_8004F550(u8* c);
void fn_8011489C(void* c, s32 i, u32 v);
u32 fn_8011486C(void* c, s32 i);
void fn_8011484C(void* c, s32 i, u32 v);
u32 fn_8011482C(void* c, s32 i);
void fn_8011480C(void* c, s32 i, u32 v);
u32 fn_801147EC(void* c, s32 i);
void fn_801147D8(u32 unused, s32 i, u32 v);
u32 fn_801147C4(u32 unused, s32 i);
void* psCreateGeneratorID(s32 link, s32 bank, s32 id);
void* psAddGeneratorAppSRT(void* gp, s32 billboard);
void psSetPointJObj(s32 idx, void* jobj);
void psClearPointJObj(void);
void* psGenerateParticleID(s32 link, s32 bank, s32 id);
void psKillFamily(s32 id, s32 link);
/* callees sin C del port (stubs): de esta TU (fn_800E806C, fn_800E7408, fn_800E6CC8, fn_800E6EAC, fn_800E7FD4), de
 * code_8010a6ac.c (fn_8010F870), de modeldyn.c (fn_800711BC, fn_8007112C), del hueco tras code_8014cb78.c
 * (fn_80156BFC, fn_80164BB4, fn_80160740), del hueco 0x80115DBC-0x80148418 (fn_8011B624) y de mtx (PSMTXTranspose).
 * RKO (14/10/26 20:31) — T5.64: fn_80156BFC y fn_80160740 ya tienen C (code_80156bfc.c y code_8015f048.c). */
void PSMTXTranspose(const f32* src, f32* xpose);
void* fn_80156BFC(void* a, void* mdl_b, void* mdl_c, void* data);
void* fn_80164BB4(void* a, void* desc);
void* fn_80160740(void* chr, u32 kind);
void* fn_800E806C(void* desc, void* v1, void* v2, s32 i);
void* fn_800E7408(void* chr, void* mdl, s32 unused, void* desc, s32 x);
void* fn_800E6CC8(void* chr, void* mdl, s32 i, void* vec, void* desc);
void* fn_800E6EAC(void* chr, void* mdl, void* desc);
void* fn_800E7FD4(void* chr, void* mdl, void* desc);
void* fn_8010F870(void* ap, void* mp, s32 i);
void fn_8011B624(void* c, s32 x);
void fn_800711BC(void* p);
void fn_8007112C(void* p);
/* funciones de este bloque */
void fn_800E686C(u32 lo, u32 hi);
void* fn_800E6B08(void* chr, void* mdl, s32 i, void* vec, void* desc);
unsigned int* fn_800E844C(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc);
u32* fn_800EA538(void* t, void* reg, u32* pc);
u32* fn_800EC63C(void* t, void* reg, u32* pc);

/* palabra/float n del script en pc; palabra/float en la dirección de un operando (+ off), comprobando la ventana */
#define EH_PCW(pc, n)    (((gu32*)(pc))[n].v)
#define EH_PCF(pc, n)    (((gf32*)(pc))[n].v)
#define EH_OPW(p)        (DP(gu32, GA_RAW(p))->v)
#define EH_OPWO(p, o)    (DP(gu32, GA_RAW(p) + (o))->v)
#define EH_OPF(p)        (DP(gf32, GA_RAW(p))->v)
#define EH_OPFO(p, o)    (DP(gf32, GA_RAW(p) + (o))->v)
#define EH_F32(p, o)     (((gf32*)((u8*)(p) + (o)))->v)
#define EH_S16(p, o)     (((gs16*)((u8*)(p) + (o)))->v)
#define EH_U16(p, o)     (((gu16*)((u8*)(p) + (o)))->v)
/* objeto al que apunta el valor de un operando */
#define EH_OBJ(p)        DP(u8, EH_OPW(p))
/* descriptor relativo al pc: dirección de consola pc + palabra + k */
#define EH_REL(pc, n, k) (GA_RAW(pc) + EH_PCW(pc, n) + (k))
/* pila i de T (+0x34 + 4·i, índice en 32 bits como el slwi del asm) y su copia del modelo (+0x4) */
#define EH_STK(t, i)     DP(u8, DP(gu32, GADDR(t) + 0x34 + ((u32)(i) << 2))->v)
#define EH_COPY(t, i)    DP(u8, E_U32(EH_STK(t, i), 0x4))

/* int → float con la constante 0x4330… de MWCC (con signo / sin signo) y fsubs: la resta es exacta, queda el frsp */
static inline f32 eh_s2f(s32 v) { return PPC_FRSP((f64)v); }
static inline f32 eh_u2f(u32 v) { return PPC_FRSP((f64)v); }
/* escala por 0.1 de los floats del script (fmul en doble con lbl_8027A070 + frsp) */
static inline f32 eh_01(f32 x) { return PPC_FRSP(lbl_8027A070.v * (f64)x); }
/* seno y coseno de la tabla para el ángulo del personaje (2 - c+0x1B0) >> 2 (srawi), 0x4000 entradas */
static inline void eh_sincos(u8* c, f32* sn, f32* cs) {
    s32 k = (s32)(2u - E_U32(c, 0x1B0)) >> 2;
    u32 tb = lbl_8027703C.v;

    *sn = DP(gf32, tb + (((u32)k & 0x3FFF) << 2))->v;
    *cs = DP(gf32, tb + (((u32)(k + 0x1000) & 0x3FFF) << 2))->v;
}

/* RKO (12/10/26 14:34) — T5.61: matar las partículas de las 16 listas (lbl_8024AD70) cuyo tipo (+0x8, u8) está entre lo
 * y hi (cmplw, sin signo); se lee el siguiente (+0x0) antes de matar. Lo llama 0x0E/08. */
void fn_800E686C(u32 lo, u32 hi) {
    s32 i;
    u8 *p, *nx;

    for (i = 0; i < 0x10; i++) {
        for (p = DP(u8, lbl_8024AD70[i].v); p != NULL; p = nx) {
            u32 k = p[0x8];

            nx = DP(u8, E_U32(p, 0x0));
            if (k >= lo && k <= hi) psKillParticle(p);
        }
    }
}

/* Efecto del personaje chr (modelo mdl) en el hueco i según el descriptor d (+0x0 tipo para fn_80160740 con chr, +0x4…
 * +0x14 palabras, +0x18…+0x24 floats copiados, +0x28/+0x2C floats por 0.1, +0x30/+0x38 u16, +0x34/+0x3C…+0x44 palabras)
 * y la posición vec. fn_80160740(chr, d+0x0) crea el efecto o (NULL → NULL; C desde T5.64 en code_8015f048.c). Después:
 * +0x38/+0x3C/+0x40/+0x14/+0x18 = d+0x4…+0x14; +0x64…+0x70 = d+0x18…+0x24 (como palabras); +0x74 = d+0x28·0.1 (fmul doble
 * + frsp); si d+0x38 > 0 (con signo), +0x78 = d+0x2C·0.1 y luego (+0x74 − +0x78) / (float)(d+0x38 + d+0x3C) (releídos);
 * +0x44 (u16) = d+0x30, +0x54 = d+0x34, +0x4C (u16) = d+0x38, +0x58/+0x7C/+0x50 = d+0x3C/+0x40/+0x44. Con mdl: +0x1C =
 * matriz del hueco (fn_80114B0C con el +0x114 de chr, sin alternativa) o, si da 0, la del modelo (fn_80114AE4), las dos
 * en crudo; +0x20…+0x28 = vec·0.1 (los tres leídos antes de escribir) y, si +0x1C ≠ 0, +0x2C = la matriz por +0x20. */
void* fn_800E6B08(void* chr, void* mdl, s32 i, void* vec, void* desc) {
    u8* d = (u8*)desc;
    u8* o;
    f32 x, y, z;

    o = DP(u8, GADDR(fn_80160740(chr, E_U32(d, 0x0))));
    if (o == NULL) return NULL;
    E_U32(o, 0x38) = E_U32(d, 0x4);
    E_U32(o, 0x3C) = E_U32(d, 0x8);
    E_U32(o, 0x40) = E_U32(d, 0xC);
    E_U32(o, 0x14) = E_U32(d, 0x10);
    E_U32(o, 0x18) = E_U32(d, 0x14);
    E_U32(o, 0x64) = E_U32(d, 0x18);
    E_U32(o, 0x68) = E_U32(d, 0x1C);
    E_U32(o, 0x6C) = E_U32(d, 0x20);
    E_U32(o, 0x70) = E_U32(d, 0x24);
    EH_F32(o, 0x74) = eh_01(EH_F32(d, 0x28));
    if ((s32)E_U32(d, 0x38) > 0) {
        EH_F32(o, 0x78) = eh_01(EH_F32(d, 0x2C));
        EH_F32(o, 0x78) = PPC_FDIVS(PPC_FSUBS(EH_F32(o, 0x74), EH_F32(o, 0x78)),
                                    eh_s2f((s32)(E_U32(d, 0x38) + E_U32(d, 0x3C))));
    }
    EH_U16(o, 0x44) = (u16)E_U32(d, 0x30);
    E_U32(o, 0x54) = E_U32(d, 0x34);
    EH_U16(o, 0x4C) = (u16)E_U32(d, 0x38);
    E_U32(o, 0x58) = E_U32(d, 0x3C);
    E_U32(o, 0x7C) = E_U32(d, 0x40);
    E_U32(o, 0x50) = E_U32(d, 0x44);
    if (mdl != NULL) {
        E_U32(o, 0x1C) = GA_RAW(fn_80114B0C(DP(void, E_U32(chr, 0x114)), mdl, i, -1));
        if (E_U32(o, 0x1C) == 0) E_U32(o, 0x1C) = GA_RAW(fn_80114AE4(mdl, i));
        x = EH_F32(vec, 0x0);
        y = EH_F32(vec, 0x4);
        z = EH_F32(vec, 0x8);
        EH_F32(o, 0x20) = eh_01(x);
        EH_F32(o, 0x24) = eh_01(y);
        EH_F32(o, 0x28) = eh_01(z);
        if (E_U32(o, 0x1C) != 0) PSMTXMultVec(DP(f32, E_U32(o, 0x1C)), o + 0x20, o + 0x2C);
    }
    return o;
}

/* manejador 9 de lbl_80212BB0 (0x2A/01): descriptor en la base del script (+0x5C del registro del hilo 0) + pc[0], hueco
 * = pc[1] y posición desde pc[2] (sin escalar aquí: fn_800E6B08 la multiplica por 0.1). fn_800E6B08 con los valores
 * crudos de a y b; el resultado no se usa. Sigue en pc + 5 sea cual sea x (el asm no lo mira). */
unsigned int* fn_800E844C(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc) {
    u32 s = E_U32(DP(u8, E_U32(seq, 0x14)), 0x5C) + ((gu32*)pc)[0].v;

    (void)x;
    fn_800E6B08(DP(void, a), DP(void, b), (s32)((gu32*)pc)[1].v, pc + 2, DP(void, s));
    return pc + 5;
}

/* Manejador 0x10 de la VM de efectos (46 subopcodes, 0x00-0x2D; el 05 y los de fuera de la tabla devuelven el mismo
 * pc). Resumen por subopcode (a, b, c… = operandos; *x = su valor; d = descriptor relativo al pc):
 *  00 matriz de la cámara 0 (fn_8001D71C +0x54) según *b: 0 copia en *a, 1 traspuesta en *a, 2 *a = su dirección.
 *  01 vector en a según *b: 0/1 posición (+0xC) del +0x24/+0x28 de la cámara 0, 2 dirección normalizada +0x24 − +0x28
 *     (con módulo 0, x += 1e-5 y otra vez).
 *  02 creadores de efectos por el subtipo de la palabra tras a/b (tabla de 14; ver eh_cmd10_02).
 *  03 flags del objeto *a (≠ NULL) por la palabra tras a/b: 0-2/7 +0x0 |= 0x2000, 3 +0x10, 4-6 +0x4; 8 +0x0 |= 0x4000,
 *     9/0xA +0x4 |= 0x4000; 0x32: +0x8 = 1, +0x6C = 0xF, +0x80 = 0.
 *  04 efecto de fn_800E7FD4(*a, *b, d) (sin comprobar NULL, como el asm) con +0x54 y el bit 0x20000 según d+0x34, y sus
 *     nodos (+0x14) desde la tabla d+0x38 según el subtipo 0-4 (ver eh_cmd10_04).
 *  06 destruir el GObj *a. 07 a = posición del hueco *c (fn_8010F870) de *b más un desplazamiento girado por su ángulo.
 *  08 a = ángulo (*c, relativo al de *b, con su espejo) en radianes o grados según la palabra tras c (0-7).
 *  09 a = (*b + *c) en grados (0) o radianes (1). 0A/0B traducción de huecos con la tabla del personaje.
 *  0C accesores de las tablas por personaje (fn_8011489C… fn_801147C4) según *b, o fn_8011B624 si el tipo es 0x12.
 *  0D a = fn_80062090(). 0E r26 = copia del modelo de la pila pc[1]. 0F flags de las pilas *a (o todas si < 0).
 *  10 fn_800A02A8/fn_800A0198 en las copias de las pilas *a (o todas). 11 handle_mot_flags(*a). 12 fn_8006EA3C.
 *  13 esperar (NULL) hasta que *a tenga el bit 2. 14 r26 = +0x978 del personaje de T si existe y tiene el bit 1.
 *  15/16 posición y giro de la copia del modelo de la pila *a. 17 bit 4 de la pila *a según el ángulo de la cámara.
 *  18 a = matriz del hueco (fn_80114B0C). 19 fn_8006EA3C sobre +0x40/+0x80 de *a. 1A gira b por el ángulo de *a.
 *  1B a = ángulos del vector de la cámara de la escena. 1C psKillGenerator. 1D nada. 1E sonido. 1F-23/26 modelo.
 *  24/25/28 entradas de 0xA4 B de +0x104 de *a. 27 fn_80076B90. 29/2A r26 = fn_8004F570/fn_8004F550(*a).
 *  2B/2C +0x12A0 / +0x1280 del objeto *a (≠ NULL). 2D r26 = lbl_80277078. */
static u32* eh_cmd10_02(void* t, u8* reg, u32* pc, unsigned int** pa, unsigned int** pb);
static u32* eh_cmd10_04(u8* reg, u32* pc, unsigned int* a, unsigned int* b);
static u32* eh_cmd10_0C(u8* reg, u32* pc, unsigned int* a, unsigned int* b);

u32* fn_800EA538(void* t, void* reg, u32* pc) {
    u8* r = (u8*)reg;
    u32 w = EH_PCW(pc, 0);
    unsigned int *a = NULL, *b = NULL, *c = NULL, *d = NULL, *e = NULL;
    u8 *m, *p, *o;
    u32 v;
    s32 i, n, k;
    f32 sn, cs;
    gf32 vv[3];

    switch ((w >> 16) & 0xFF) {
    case 0x00:
        pc = EH_CMD2(reg, &a, &b, pc);
        m = (u8*)fn_8001D71C(0);
        switch ((s32)EH_OPW(b)) {
        case 0:
            PSMTXCopy(GP_RAW(f32, GA_RAW(m) + 0x54), DP(f32, EH_OPW(a)));
            break;
        case 1:
            PSMTXTranspose(GP_RAW(f32, GA_RAW(m) + 0x54), DP(f32, EH_OPW(a)));
            break;
        case 2:
            EH_OPW(a) = GA_RAW(m) + 0x54;
            break;
        }
        break;
    case 0x01:
        pc = EH_CMD2(reg, &a, &b, pc);
        m = (u8*)fn_8001D71C(0);
        switch ((s32)EH_OPW(b)) {
        case 0:
        case 1:
            p = DP(u8, E_U32(m, EH_OPW(b) == 0 ? 0x24 : 0x28));
            EH_OPWO(a, 0x0) = E_U32(p, 0xC);
            EH_OPWO(a, 0x4) = E_U32(p, 0x10);
            EH_OPWO(a, 0x8) = E_U32(p, 0x14);
            break;
        case 2: {
            u8* q = DP(u8, E_U32(m, 0x28));
            f32 mag, kk;

            p = DP(u8, E_U32(m, 0x24));
            vv[0].v = PPC_FSUBS(EH_F32(p, 0xC), EH_F32(q, 0xC));
            vv[1].v = PPC_FSUBS(EH_F32(p, 0x10), EH_F32(q, 0x10));
            vv[2].v = PPC_FSUBS(EH_F32(p, 0x14), EH_F32(q, 0x14));
            mag = PSVECMag((void*)vv);
            if (lbl_8027A044.v == mag) {
                vv[0].v = PPC_FADDS(vv[0].v, lbl_8027A06C.v);
                mag = PSVECMag((void*)vv);
            }
            kk = PPC_FDIVS(lbl_8027A068.v, mag);
            EH_OPFO(a, 0x0) = PPC_FMULS(vv[0].v, kk);
            EH_OPFO(a, 0x4) = PPC_FMULS(vv[1].v, kk);
            EH_OPFO(a, 0x8) = PPC_FMULS(vv[2].v, kk);
            break;
        }
        }
        break;
    case 0x02:
        pc = eh_cmd10_02(t, r, pc, &a, &b);
        break;
    case 0x03:
        pc = EH_CMD2(reg, &a, &b, pc);
        o = EH_OBJ(a);
        if (o != NULL) {
            switch ((s32)EH_PCW(pc, 0)) {
            case 0:
            case 1:
            case 2:
            case 7:
                E_U32(o, 0x0) |= 0x2000;
                break;
            case 3:
                E_U32(o, 0x10) |= 0x2000;
                break;
            case 4:
            case 5:
            case 6:
                E_U32(o, 0x4) |= 0x2000;
                break;
            case 8:
                E_U32(o, 0x0) |= 0x4000;
                break;
            case 9:
            case 0xA:
                E_U32(o, 0x4) |= 0x4000;
                break;
            case 0x32:
                E_U32(o, 0x8) = 1;
                E_U32(o, 0x6C) = 0xF;
                E_U32(o, 0x80) = 0;
                break;
            }
        }
        pc += 1;
        break;
    case 0x04:
        pc = EH_CMD2(reg, &a, &b, pc);
        pc = eh_cmd10_04(r, pc, a, b);
        break;
    case 0x06:
        pc = EH_CMD1(reg, &a, pc);
        fn_801D7E68(DP(struct HSD_GObj, EH_OPW(a)));
        break;
    case 0x07: {
        f32 dx, dy, dz, px, py, pz;
        u32 ang;

        pc = EH_CMD2(reg, &a, &b, pc);
        pc = EH_CMD1(reg, &c, pc);
        dx = eh_01(eh_s2f((s32)EH_PCW(pc, 0)));
        dy = eh_01(eh_s2f((s32)EH_PCW(pc, 1)));
        dz = eh_01(eh_s2f((s32)EH_PCW(pc, 2)));
        o = EH_OBJ(b);
        ang = E_U32(o, 0x1B0); /* el asm lo lee antes de fn_8010F870 */
        m = DP(u8, GADDR(fn_8010F870(DP(void, E_U32(o, 0x114)), DP(void, E_U32(o, 0x110)), (s32)EH_OPW(c))));
        k = (s32)(2u - ang) >> 2;
        sn = DP(gf32, lbl_8027703C.v + (((u32)k & 0x3FFF) << 2))->v;
        cs = DP(gf32, lbl_8027703C.v + (((u32)(k + 0x1000) & 0x3FFF) << 2))->v;
        px = EH_F32(m, 0xC);
        py = EH_F32(m, 0x1C);
        pz = EH_F32(m, 0x2C);
        {
            f32 x = PPC_FADDS(px, PPC_FMADDS(dx, cs, PPC_FMULS(dz, sn)));
            f32 y = PPC_FADDS(py, dy);
            f32 z = PPC_FADDS(pz, PPC_FMADDS(dx, -sn, PPC_FMULS(dz, cs)));

            EH_OPFO(a, 0x0) = x;
            EH_OPFO(a, 0x4) = y;
            EH_OPFO(a, 0x8) = z;
        }
        pc += 3;
        break;
    }
    case 0x08: {
        u32 sub;

        pc = EH_CMD2(reg, &a, &b, pc);
        pc = EH_CMD1(reg, &c, pc);
        sub = EH_PCW(pc, 0);
        v = EH_OPW(b); /* el asm lo lee en todos los casos y solo lo desreferencia en 0-3, 5 y 7 */
        switch (sub) {
        case 0: /* relativo al ángulo del personaje (+0x1B0), en radianes */
        case 2: /* … en grados */
            o = DP(u8, v);
            v = EH_OPW(c) - E_U32(o, 0x1B0);
            EH_OPF(a) = PPC_FMULS(sub == 0 ? lbl_8027A050.v : lbl_8027A040.v, eh_s2f((s32)v));
            break;
        case 1: /* … con el espejo del personaje (bit 4 de +0x0 de su +0x114: ángulo negado) */
        case 3: {
            u32 f, base;

            o = DP(u8, v);
            f = E_U32(DP(u8, E_U32(o, 0x114)), 0x0);
            base = E_U32(o, 0x1B0);
            v = (f & 4) ? -EH_OPW(c) : EH_OPW(c);
            EH_OPF(a) = PPC_FMULS(sub == 1 ? lbl_8027A050.v : lbl_8027A040.v, eh_s2f((s32)(v - base)));
            break;
        }
        case 4: /* absoluto */
        case 6:
            EH_OPF(a) = PPC_FMULS(sub == 4 ? lbl_8027A050.v : lbl_8027A040.v, eh_s2f((s32)EH_OPW(c)));
            break;
        case 5: /* absoluto con el espejo */
        case 7:
            o = DP(u8, v);
            v = (E_U32(DP(u8, E_U32(o, 0x114)), 0x0) & 4) ? -EH_OPW(c) : EH_OPW(c);
            EH_OPF(a) = PPC_FMULS(sub == 5 ? lbl_8027A050.v : lbl_8027A040.v, eh_s2f((s32)v));
            break;
        }
        pc += 1;
        break;
    }
    case 0x09:
        pc = EH_CMD2(reg, &a, &b, pc);
        pc = EH_CMD1(reg, &c, pc);
        v = EH_OPW(b) + EH_OPW(c);
        if ((s32)EH_PCW(pc, 0) == 1) {
            EH_OPF(a) = PPC_FMULS(lbl_8027A050.v, eh_s2f((s32)v));
        } else if ((s32)EH_PCW(pc, 0) == 0) {
            EH_OPF(a) = PPC_FMULS(lbl_8027A040.v, eh_s2f((s32)v));
        }
        pc += 1;
        break;
    case 0x0A: {
        u32 tb;
        s32 hi;

        pc = EH_CMD2(reg, &a, &b, pc);
        o = EH_OBJ(a);
        i = (s32)EH_OPW(b);
        tb = E_U32(o, (E_U32(o, 0x0) & 4) ? 0x28 : 0x24);
        if (i < DP(gs16, tb)->v) i = DP(gs16, tb + ((u32)i << 1) + 2)->v; /* lha + lha con el índice */
        tb = E_U32(DP(u8, E_U32(o, 0x3C)), 0x28);
        if (tb == 0) {
            hi = -1;
        } else {
            n = DP(gs16, tb)->v;
            hi = (n > 0 && i < n) ? i : -1;
        }
        v = hi < 0 ? 0 : E_U32(o, 0x8) + (u32)hi * 0xB4;
        E_U32(r, 0x6C) = v;
        E_U32(r, 0x68) = v;
        break;
    }
    case 0x0B: {
        u32 tb;

        pc = EH_CMD2(reg, &a, &b, pc);
        pc = EH_CMD1(reg, &c, pc);
        o = DP(u8, E_U32(EH_OBJ(b), 0x114));
        i = (s32)EH_OPW(c);
        tb = E_U32(o, (E_U32(o, 0x0) & 4) ? 0x28 : 0x24);
        if (i < DP(gs16, tb)->v) {
            EH_OPW(a) = (u32)(s32)DP(gs16, tb + ((u32)i << 1) + 2)->v;
        } else {
            EH_OPW(a) = (u32)i;
        }
        break;
    }
    case 0x0C:
        pc = EH_CMD2(reg, &a, &b, pc);
        pc = eh_cmd10_0C(r, pc, a, b);
        break;
    case 0x0D:
        pc = EH_CMD1(reg, &a, pc);
        EH_OPF(a) = fn_80062090();
        break;
    case 0x0E:
        v = E_U32(EH_STK(t, EH_PCW(pc, 1)), 0x4);
        pc += 2;
        E_U32(r, 0x6C) = v;
        E_U32(r, 0x68) = v;
        break;
    case 0x0F:
        pc = EH_CMD1(reg, &a, pc);
        i = (s32)EH_OPW(a);
        if (i < 0) {
            n = (s32)E_U32(t, 0x54);
            i = 0;
        } else {
            n = i + 1;
        }
        for (; i < n; i++) {
            p = EH_STK(t, i);
            E_U32(p, 0x0) = E_U32(p, 0x0) | EH_PCW(pc, 0);
            p = EH_STK(t, i);
            E_U32(p, 0x0) = E_U32(p, 0x0) & ~EH_PCW(pc, 1);
        }
        pc += 2;
        break;
    case 0x10: {
        f32 x;
        u32 also;

        pc = EH_CMD1(reg, &a, pc);
        x = EH_PCF(pc, 0);
        i = (s32)EH_OPW(a);
        also = EH_PCW(pc, 1);
        if (i < 0) {
            n = (s32)E_U32(t, 0x54);
            i = 0;
        } else {
            n = i + 1;
        }
        for (; i < n; i++) {
            m = EH_COPY(t, i);
            fn_800A02A8(m, DP(u8, E_U32(m, 0x3C) + 0x21C), x);
            if (also != 0) {
                m = EH_COPY(t, i);
                fn_800A0198(m, DP(u8, E_U32(m, 0x3C) + 0x168), x);
            }
        }
        pc += 2;
        break;
    }
    case 0x11:
        pc = EH_CMD1(reg, &a, pc);
        handle_mot_flags(DP(void, EH_OPW(a)));
        break;
    case 0x12:
        pc = EH_CMD2(reg, &a, &b, pc);
        v = (u32)fn_8006EA3C(DP(void, EH_OPW(a)), (s32)EH_OPW(b), EH_PCF(pc, 0));
        E_U32(r, 0x6C) = v;
        pc += 1;
        E_U32(r, 0x68) = v;
        break;
    case 0x13:
        pc = EH_CMD1(reg, &a, pc);
        if (!(E_U32(EH_OBJ(a), 0x0) & 2)) pc = NULL; /* esperar */
        break;
    case 0x14:
        pc += 1;
        v = 0;
        if (E_U32(t, 0x0) & 4) {
            o = DP(u8, E_U32(t, 0x8));
            if (o != NULL && (E_U32(o, 0x0) & 1)) v = E_U32(o, 0x978);
        }
        E_U32(r, 0x6C) = v;
        E_U32(r, 0x68) = v;
        break;
    case 0x15:
        pc = EH_CMD2(reg, &a, &b, pc);
        fn_800655C4(EH_COPY(t, EH_OPW(a)), (gf32*)b);
        break;
    case 0x16:
        pc = EH_CMD2(reg, &a, &b, pc);
        fn_8006593C(EH_COPY(t, EH_OPW(a)), (s32)EH_OPW(b));
        break;
    case 0x17: {
        u32 slot, lim, f;
        s32 cam, dd;
        u8* j;

        pc = EH_CMD2(reg, &a, &b, pc);
        i = (s32)EH_OPW(a);
        slot = EH_PCW(pc, 0);
        k = (s32)EH_OPW(b);
        lim = EH_PCW(pc, 1);
        cam = fn_8001D6E8(0);
        m = EH_COPY(t, i);
        j = DP(u8, E_U32(DP(u8, E_U32(m, 0x3C) + slot * 0xB4), 0xA8));
        if (j != NULL) { /* HSD_JObjSetupMatrix en línea (el aserto de NULL no puede saltar) */
            f = E_U32(j, 0x14);
            if (!(f & 0x00800000) && (f & 0x40)) HSD_JObjSetupMatrixSub(j);
        }
        dd = (s16)((u32)(s16)((u32)k + 0x4000) - (u32)cam);
        if (dd < 0) dd = -dd;
        p = EH_STK(t, i);
        if (dd < (s32)lim) {
            E_U32(p, 0x0) |= 4;
        } else {
            E_U32(p, 0x0) &= ~4u;
        }
        pc += 2;
        break;
    }
    case 0x18:
        pc = EH_CMD2(reg, &a, &b, pc);
        pc = EH_CMD1(reg, &c, pc);
        pc = EH_CMD1(reg, &d, pc);
        pc = EH_CMD1(reg, &e, pc);
        o = EH_OBJ(c);
        if (o == NULL) o = DP(u8, E_U32(t, 0x8)); /* sin *c, el personaje de T */
        v = GA_RAW(fn_80114B0C(DP(void, E_U32(o, 0x114)), DP(void, EH_OPW(b)), (s32)EH_OPW(d), (s32)EH_OPW(e)));
        EH_OPW(a) = v;
        break;
    case 0x19:
        pc = EH_CMD2(reg, &a, &b, pc);
        o = EH_OBJ(a);
        /* 0x80 |= 0x04000544 (con el bit 4 de +0x0 si la palabra tras a/b es 0, sin él si no); si no, 0x40 |= 0x02000140 */
        if (((E_U32(o, 0x0) & 4) != 0) == (EH_PCW(pc, 0) == 0)) {
            E_U32(o, 0x80) |= 0x04000544;
            p = o + 0x80;
        } else {
            E_U32(o, 0x40) |= 0x02000140;
            p = o + 0x40;
        }
        v = (u32)fn_8006EA3C(p, (s32)EH_OPW(b), lbl_8027A044.v);
        E_U32(r, 0x6C) = v;
        pc += 1;
        E_U32(r, 0x68) = v;
        break;
    case 0x1A: {
        f32 x, z;

        pc = EH_CMD2(reg, &a, &b, pc);
        eh_sincos(EH_OBJ(a), &sn, &cs);
        z = EH_OPFO(b, 0x8);
        x = EH_OPFO(b, 0x0);
        EH_OPFO(b, 0x0) = PPC_FMADDS(x, cs, PPC_FMULS(z, sn));
        EH_OPFO(b, 0x8) = PPC_FMADDS(x, -sn, PPC_FMULS(z, cs));
        break;
    }
    case 0x1B: {
        s32 ya, pa;

        pc = EH_CMD1(reg, &a, pc);
        p = DP(u8, E_U32(DP(u8, E_U32(lbl_802261D8, 0x221C)), 0x40));
        vv[0].v = PPC_FSUBS(EH_F32(p, 0xE4), EH_F32(p, 0xF0));
        vv[1].v = PPC_FSUBS(EH_F32(p, 0xE8), EH_F32(p, 0xF4));
        vv[2].v = PPC_FSUBS(EH_F32(p, 0xEC), EH_F32(p, 0xF8));
        ya = fn_80042254(vv);
        pa = fn_800421C4(vv);
        if (EH_PCW(pc, 0) == 0) {
            EH_OPFO(a, 0x0) = PPC_FMULS(lbl_8027A040.v, eh_s2f((s32)(0u - (u32)pa)));
            EH_OPFO(a, 0x4) = PPC_FMULS(lbl_8027A040.v, eh_s2f((s32)(0x8000u - (u32)ya)));
        }
        pc += 1;
        break;
    }
    case 0x1C:
        pc = EH_CMD1(reg, &a, pc);
        psKillGenerator(DP(void, EH_OPW(a)));
        break;
    case 0x1D:
        pc = EH_CMD2(reg, &a, &b, pc);
        pc += 1;
        break;
    case 0x1E:
        play_hiki_or_hiki2_sound(EH_PCW(pc, 1), (s32)EH_PCW(pc, 2));
        pc += 3;
        break;
    case 0x1F:
        pc = EH_CMD1(reg, &a, pc);
        fn_80072388(DP(void, EH_OPW(a)));
        break;
    case 0x20:
        pc = EH_CMD1(reg, &a, pc);
        fn_800722F0(DP(void, EH_OPW(a)));
        break;
    case 0x21:
        pc = EH_CMD1(reg, &a, pc);
        fn_800766F4(DP(void, EH_OPW(a)), DP(u8, EH_REL(pc, 1, 4)), (int)EH_PCW(pc, 0), 1);
        pc += 2;
        break;
    case 0x22:
        pc = EH_CMD1(reg, &a, pc);
        fn_800711BC(DP(void, EH_OPW(a)));
        break;
    case 0x23:
        pc = EH_CMD1(reg, &a, pc);
        if (EH_OPW(a) != 0) fn_80076664(DP(void, EH_OPW(a)));
        break;
    case 0x24: /* entrada (s16)(pc[0] >> 16) de las de 0xA4 B de +0x104 de *a: +0x0 |= 0x40, +0x5A (u16) = pc[0] */
    case 0x25: /* … +0x0 |= 0x10, +0x60 (u16) = pc[0] */
    {
        u32 base, op = (w >> 16) & 0xFF;

        pc = EH_CMD1(reg, &a, pc);
        k = (s16)(EH_PCW(pc, 0) >> 16);
        base = E_U32(EH_OBJ(a), 0x104);
        E_U32(DP(u8, base + (u32)k * 0xA4), 0x0) |= op == 0x24 ? 0x40 : 0x10;
        v = EH_PCW(pc, 0);
        k = (s16)(v >> 16);
        EH_U16(DP(u8, base + (u32)k * 0xA4), op == 0x24 ? 0x5A : 0x60) = (u16)v;
        pc += 1;
        break;
    }
    case 0x26:
        pc = EH_CMD1(reg, &a, pc);
        fn_8007112C(DP(void, EH_OPW(a)));
        break;
    case 0x27:
        pc = EH_CMD1(reg, &a, pc);
        fn_80076B90(DP(void, EH_OPW(a)), (int)EH_PCW(pc, 0), EH_REL(pc, 1, 4), (w >> 8) & 0xFF);
        pc += 2;
        break;
    case 0x28: {
        u32 base, ent;

        pc = EH_CMD1(reg, &a, pc);
        k = (s16)(EH_PCW(pc, 0) >> 16);
        base = E_U32(EH_OBJ(a), 0x104);
        ent = base + (u32)k * 0xA4;
        p = DP(u8, ent);
        EH_U16(p, 0x5A) = 0;
        EH_U16(p, 0x5C) = (u16)((w >> 8) & 0xFF);
        EH_U16(p, 0x5E) = (u16)EH_PCW(pc, 0);
        EH_U16(p, 0x60) = (u16)(EH_PCW(pc, 1) >> 16);
        EH_U16(p, 0x62) = (u16)EH_PCW(pc, 1);
        E_U32(p, 0x70) = EH_PCW(pc, 2);
        E_U32(p, 0x0) |= 0x400;
        pc += 3;
        break;
    }
    case 0x29:
        pc = EH_CMD1(reg, &a, pc);
        v = GA_RAW(fn_8004F570(DP(u8, EH_OPW(a))));
        E_U32(r, 0x6C) = v;
        E_U32(r, 0x68) = v;
        break;
    case 0x2A:
        pc = EH_CMD1(reg, &a, pc);
        v = GA_RAW(fn_8004F550(DP(u8, EH_OPW(a))));
        E_U32(r, 0x6C) = v;
        E_U32(r, 0x68) = v;
        break;
    case 0x2B:
        pc = EH_CMD2(reg, &a, &b, pc);
        o = EH_OBJ(a);
        if (o != NULL) E_U32(o, 0x12A0) = EH_OPW(b);
        break;
    case 0x2C:
        pc = EH_CMD2(reg, &a, &b, pc);
        o = EH_OBJ(a);
        if (o != NULL) EH_F32(o, 0x1280) = eh_s2f(PPC_FCTIWZ(PPC_FMULS(lbl_8027A048.v, EH_OPF(b))));
        break;
    case 0x2D:
        v = lbl_80277078.v;
        pc += 1;
        E_U32(r, 0x6C) = v;
        E_U32(r, 0x68) = v;
        break;
    }
    return pc;
}

/* 0x10/02: creadores de efectos. Tras a/b, la palabra s (subtipo, cmplwi: > 0xD no hace nada) y después sus operandos;
 * d = descriptor relativo al pc. 00 fn_800E7170(*a, *b, d, d + 0x28) → +0x6C. 01 fn_80156BFC(*a, *b, *c, d) → +0x6C.
 * 02 fn_80156BFC(*a, 0, 0, copia de 0x5C B de d con +0x0 |= 0x400000) y, si da efecto, +0x1C = *b, +0x20 = *c → +0x6C.
 * 03 objeto *a (≠ NULL): +0x34C = *b (float)·0.1, +0x350 = *c. 04 fn_800E806C(d, a, b, pc[0]). 05 fn_800E806C(d, vector
 * nulo, copia de c, pc[0]) y, si da efecto, +0x80 = *a, +0x84 = b (3 palabras) y +0x5C/+0x6C/+0x7C = +0x80 por +0x84.
 * 06 fn_800E7408(*a, *b, 0, d, 0). 07 fn_800E72EC(*a, *b, d, pc[0], pc[4], pc[5], pc[1..3]·0.1). 08 fn_800E6B08(*a, *b,
 * pc[0], pc + 1, d). 09 fn_800E6B08(*a, NULL, 0, NULL, d) y, si da efecto, +0x2C = b. 0A fn_800E6CC8(*a, *b, pc[0],
 * pc[1..3]·0.1, d) y +0x1280 = (float)(int)(65536/360 · pc[4]). 0B fn_800E6CC8(*a, NULL, 0, nulo, d) con escala, dos
 * vectores y +0x1280 desde c, d y e. 0C fn_800E6EAC con a y b decodificados de nuevo. 0D fn_80164BB4(*a, d) → +0x6C.
 * Salvo donde se dice, el resultado va a +0x6C y +0x68. */
static u32* eh_cmd10_02(void* t, u8* reg, u32* pc, unsigned int** pa, unsigned int** pb) {
    unsigned int *c = NULL, *d = NULL, *e = NULL;
    u8* o;
    u32 v;
    gf32 vv[3], ww[3];
    u8 buf[0x5C];

    (void)t;
    pc = EH_CMD2(reg, pa, pb, pc);
    v = EH_PCW(pc, 0);
    pc += 1;
    switch (v) {
    case 0x0:
        v = GA_RAW(fn_800E7170(DP(void, EH_OPW(*pa)), DP(void, EH_OPW(*pb)), DP(void, EH_REL(pc, 0, 0)),
                               DP(void, EH_REL(pc, 0, 0x28))));
        E_U32(reg, 0x6C) = v;
        pc += 1;
        break;
    case 0x1:
        pc = EH_CMD1(reg, &c, pc);
        v = GA_RAW(fn_80156BFC(DP(void, EH_OPW(*pa)), DP(void, EH_OPW(*pb)), DP(void, EH_OPW(c)),
                               DP(void, EH_REL(pc, 0, 0))));
        E_U32(reg, 0x6C) = v;
        pc += 1;
        break;
    case 0x2:
        pc = EH_CMD1(reg, &c, pc);
        o = EH_OBJ(*pa);
        memcpy(buf, DP(void, EH_REL(pc, 0, 0)), 0x5C);
        E_U32(buf, 0x0) |= 0x400000;
        o = DP(u8, GADDR(fn_80156BFC(o, NULL, NULL, buf)));
        if (o != NULL) {
            E_U32(o, 0x1C) = EH_OPW(*pb);
            E_U32(o, 0x20) = EH_OPW(c);
        }
        E_U32(reg, 0x6C) = GA_RAW(o);
        pc += 1;
        break;
    case 0x3:
        pc = EH_CMD1(reg, &c, pc);
        o = EH_OBJ(*pa);
        if (o != NULL) {
            EH_F32(o, 0x34C) = eh_01(EH_OPF(*pb));
            E_U32(o, 0x350) = EH_OPW(c);
        }
        break;
    case 0x4:
        fn_800E806C(DP(void, EH_REL(pc, 1, 4)), *pa, *pb, (s32)EH_PCW(pc, 0));
        pc += 2;
        break;
    case 0x5:
        pc = EH_CMD1(reg, &c, pc);
        ww[0].v = lbl_8027A044.v;
        ww[1].v = lbl_8027A044.v;
        ww[2].v = lbl_8027A044.v;
        ((gu32*)vv)[0].v = EH_OPWO(c, 0x0);
        ((gu32*)vv)[1].v = EH_OPWO(c, 0x4);
        ((gu32*)vv)[2].v = EH_OPWO(c, 0x8);
        o = DP(u8, GADDR(fn_800E806C(DP(void, EH_REL(pc, 1, 4)), (void*)ww, (void*)vv, (s32)EH_PCW(pc, 0))));
        if (o != NULL) {
            E_U32(o, 0x80) = EH_OPW(*pa);
            E_U32(o, 0x84) = EH_OPWO(*pb, 0x0);
            E_U32(o, 0x88) = EH_OPWO(*pb, 0x4);
            E_U32(o, 0x8C) = EH_OPWO(*pb, 0x8);
            PSMTXMultVec(DP(f32, E_U32(o, 0x80)), o + 0x84, (void*)ww);
            E_U32(o, 0x5C) = ((gu32*)ww)[0].v;
            E_U32(o, 0x6C) = ((gu32*)ww)[1].v;
            E_U32(o, 0x7C) = ((gu32*)ww)[2].v;
        }
        pc += 2;
        break;
    case 0x6:
        v = GA_RAW(fn_800E7408(DP(void, EH_OPW(*pa)), DP(void, EH_OPW(*pb)), 0, DP(void, EH_REL(pc, 0, 0)), 0));
        E_U32(reg, 0x6C) = v;
        pc += 1;
        E_U32(reg, 0x68) = v;
        break;
    case 0x7:
        vv[2].v = eh_01(EH_PCF(pc, 3));
        vv[0].v = eh_01(EH_PCF(pc, 1));
        vv[1].v = eh_01(EH_PCF(pc, 2));
        v = GA_RAW(fn_800E72EC(DP(void, EH_OPW(*pa)), DP(void, EH_OPW(*pb)), DP(void, EH_REL(pc, 6, 0x18)),
                               (s32)EH_PCW(pc, 0), (s32)EH_PCW(pc, 4), (s32)EH_PCW(pc, 5), (void*)vv));
        E_U32(reg, 0x6C) = v;
        pc += 7;
        E_U32(reg, 0x68) = v;
        break;
    case 0x8:
        v = GA_RAW(fn_800E6B08(DP(void, EH_OPW(*pa)), DP(void, EH_OPW(*pb)), (s32)EH_PCW(pc, 0), pc + 1,
                               DP(void, EH_REL(pc, 4, 0x10))));
        E_U32(reg, 0x6C) = v;
        pc += 5;
        E_U32(reg, 0x68) = v;
        break;
    case 0x9:
        o = DP(u8, GADDR(fn_800E6B08(DP(void, EH_OPW(*pa)), NULL, 0, NULL, DP(void, EH_REL(pc, 0, 0)))));
        if (o != NULL) {
            E_U32(o, 0x2C) = EH_OPWO(*pb, 0x0);
            E_U32(o, 0x30) = EH_OPWO(*pb, 0x4);
            E_U32(o, 0x34) = EH_OPWO(*pb, 0x8);
        }
        E_U32(reg, 0x6C) = GA_RAW(o);
        pc += 1;
        E_U32(reg, 0x68) = GA_RAW(o);
        break;
    case 0xA:
        vv[2].v = eh_01(EH_PCF(pc, 3));
        vv[1].v = eh_01(EH_PCF(pc, 2));
        vv[0].v = eh_01(EH_PCF(pc, 1));
        o = DP(u8, GADDR(fn_800E6CC8(DP(void, EH_OPW(*pa)), DP(void, EH_OPW(*pb)), (s32)EH_PCW(pc, 0), (void*)vv,
                                     DP(void, EH_REL(pc, 5, 0x14)))));
        if (o != NULL) EH_F32(o, 0x1280) = eh_s2f(PPC_FCTIWZ(PPC_FMULS(lbl_8027A048.v, EH_PCF(pc, 4))));
        E_U32(reg, 0x6C) = GA_RAW(o);
        pc += 6;
        E_U32(reg, 0x68) = GA_RAW(o);
        break;
    case 0xB: {
        u8* chr = EH_OBJ(*pa); /* el asm lo lee antes de decodificar c, d y e */
        f32 k;

        pc = EH_CMD1(reg, &c, pc);
        pc = EH_CMD1(reg, &d, pc);
        pc = EH_CMD1(reg, &e, pc);
        vv[0].v = lbl_8027A044.v;
        vv[1].v = lbl_8027A044.v;
        vv[2].v = lbl_8027A044.v;
        o = DP(u8, GADDR(fn_800E6CC8(chr, NULL, 0, (void*)vv, DP(void, EH_REL(pc, 0, 0)))));
        if (o != NULL) {
            EH_F32(o, 0x1280) = eh_s2f(PPC_FCTIWZ(PPC_FMULS(lbl_8027A048.v, EH_OPF(e))));
            E_U32(o, 0x4) |= 0x200000;
            E_U32(o, 0x48) = EH_OPWO(*pb, 0x0);
            E_U32(o, 0x4C) = EH_OPWO(*pb, 0x4);
            E_U32(o, 0x50) = EH_OPWO(*pb, 0x8);
            E_U32(o, 0xC48) = E_U32(o, 0x48);
            E_U32(o, 0xC4C) = E_U32(o, 0x4C);
            E_U32(o, 0xC50) = E_U32(o, 0x50);
            E_U32(o, 0x30) = E_U32(o, 0x48);
            E_U32(o, 0x34) = E_U32(o, 0x4C);
            E_U32(o, 0x38) = E_U32(o, 0x50);
            k = EH_OPF(d);
            EH_F32(o, 0x3C) = PPC_FMULS(EH_OPFO(c, 0x0), k);
            EH_F32(o, 0x40) = PPC_FMULS(EH_OPFO(c, 0x4), k);
            EH_F32(o, 0x44) = PPC_FMULS(EH_OPFO(c, 0x8), k);
        }
        E_U32(reg, 0x6C) = GA_RAW(o);
        pc += 1;
        E_U32(reg, 0x68) = GA_RAW(o);
        break;
    }
    case 0xC:
        pc = EH_CMD2(reg, pa, pb, pc);
        v = GA_RAW(fn_800E6EAC(DP(void, EH_OPW(*pa)), DP(void, EH_OPW(*pb)), DP(void, EH_REL(pc, 0, 0))));
        E_U32(reg, 0x6C) = v;
        pc += 1;
        E_U32(reg, 0x68) = v;
        break;
    case 0xD:
        v = GA_RAW(fn_80164BB4(DP(void, EH_OPW(*pa)), DP(void, EH_REL(pc, 0, 0))));
        E_U32(reg, 0x6C) = v;
        pc += 1;
        break;
    }
    return pc;
}

/* nodo de una lista de efecto (+0x0 dato, 1 = fin; +0x8 siguiente): hueco s (palabra de la tabla) del modelo mdl en
 * +0x14 y la matriz de su JObj en +0x18 (+0x44 del JObj de +0xA8 del hueco, sin comprobarlo; en u32 como el asm) */
static void eh_node_slot(u8* e, u32 s, u8* mdl) {
    E_U32(e, 0x14) = s;
    E_U32(e, 0x18) = DP(gu32, E_U32(mdl, 0x3C) + E_U32(e, 0x14) * 0xB4 + 0xA8)->v + 0x44;
}

/* 0x10/04: fn_800E7FD4(*a, *b, d) con d = pc + 4 + pc[1] (tras la palabra s) crea el efecto o, que el asm no comprueba
 * (NULL cae en los dos lados). d+0x34 ≠ 0: o+0x0 |= 0x20000 y o+0x54 = pc + d+0x34; si no, se quita el bit y +0x54 = 0.
 * Después, por subtipo s = pc[0] (con signo), los nodos de la lista de o (+0x14) desde la tabla d+0x38, y el pc sigue
 * 2 palabras después de las del subtipo (0-2) o tras el operando c (3-4):
 *  0 entradas de 3 palabras: hueco, +0x10 = palabra, +0x1C = float·0.1;
 *  1 de 6: hueco, +0x20…+0x28 = floats·0.1, +0x10, +0x1C = float·0.1;
 *  2 (o+0x0 |= 0x200000) de 4: hueco, +0x10, +0x2C/+0x30 = floats·0.1;
 *  3 de 3 (con c = operando tras s): +0x14 = 0, +0x18 = GameState, +0x10, +0x1C = float·0.1, +0x20…+0x28 = c (palabras);
 *  4 de 3 como 0 (con c) y además o+0x33/+0x37 (u8) = (int)((float)byte · *c);
 *  otro: nada, y el asm suma al pc un r29 que no escribió (basura del llamante; en C, 0). */
/* -Warray-bounds de GCC en E_U32(DP(u8, d), …) con d calculado desde el pc (GCC supone d = 0): falso positivo, como en
 * chr_phys.c (T5.32) */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Warray-bounds"
static u32* eh_cmd10_04(u8* reg, u32* pc, unsigned int* a, unsigned int* b) {
    unsigned int* c = NULL;
    u8 *mdl, *o, *e;
    u32 d, tb, n, x;
    s32 adv = 0, sub;

    mdl = EH_OBJ(b);
    d = EH_REL(pc, 1, 4);
    o = DP(u8, GADDR(fn_800E7FD4(DP(void, EH_OPW(a)), mdl, DP(void, d))));
    if (o == NULL) {
        /* guarda del port (desviación consciente, T5.29): el asm escribe en o sin comprobarlo (en la consola el
         * creador, fn_8014AAB0 vía fn_800E7FD4, tiene que dar efecto o se cae); en el port fn_8014AAB0 es stub (NULL) y
         * la VM caería. Sin efecto: el pc avanza como en el asm y el resultado es NULL. Retirarla cuando fn_8014AAB0
         * tenga C. */
        sub = (s32)EH_PCW(pc, 0);
        if (sub == 3 || sub == 4) {
            pc = EH_CMD1(reg, &c, pc + 2);
        } else if (sub >= 0 && sub <= 2) {
            pc += 2;
        }
        E_U32(reg, 0x6C) = 0;
        E_U32(reg, 0x68) = 0;
        return pc;
    }
    if (E_U32(DP(u8, d), 0x34) != 0) {
        E_U32(o, 0x0) |= 0x20000;
        E_U32(o, 0x54) = GA_RAW(pc) + E_U32(DP(u8, d), 0x34);
    } else {
        E_U32(o, 0x0) &= ~0x20000u;
        E_U32(o, 0x54) = 0;
    }
    tb = d + 0x38;
    sub = (s32)EH_PCW(pc, 0); /* el asm lo lee tras escribir +0x0/+0x54 */
    switch (sub) {
    case 0:
        for (n = E_U32(o, 0x14); (x = E_U32(DP(u8, n), 0x0)) != 1; n = E_U32(DP(u8, n), 0x8)) {
            e = DP(u8, x);
            eh_node_slot(e, E_U32(DP(u8, tb), 0x0), mdl);
            E_U32(e, 0x10) = E_U32(DP(u8, tb), 0x4);
            EH_F32(e, 0x1C) = eh_01(DP(gf32, tb + 0x8)->v);
            tb += 0xC;
        }
        adv = 2;
        break;
    case 1:
        for (n = E_U32(o, 0x14); (x = E_U32(DP(u8, n), 0x0)) != 1; n = E_U32(DP(u8, n), 0x8)) {
            e = DP(u8, x);
            eh_node_slot(e, E_U32(DP(u8, tb), 0x0), mdl);
            EH_F32(e, 0x20) = eh_01(DP(gf32, tb + 0x4)->v);
            EH_F32(e, 0x24) = eh_01(DP(gf32, tb + 0x8)->v);
            EH_F32(e, 0x28) = eh_01(DP(gf32, tb + 0xC)->v);
            E_U32(e, 0x10) = E_U32(DP(u8, tb), 0x10);
            EH_F32(e, 0x1C) = eh_01(DP(gf32, tb + 0x14)->v);
            tb += 0x18;
        }
        adv = 2;
        break;
    case 2:
        E_U32(o, 0x0) |= 0x200000;
        for (n = E_U32(o, 0x14); (x = E_U32(DP(u8, n), 0x0)) != 1; n = E_U32(DP(u8, n), 0x8)) {
            e = DP(u8, x);
            eh_node_slot(e, E_U32(DP(u8, tb), 0x0), mdl);
            E_U32(e, 0x10) = E_U32(DP(u8, tb), 0x4);
            EH_F32(e, 0x2C) = eh_01(DP(gf32, tb + 0x8)->v);
            EH_F32(e, 0x30) = eh_01(DP(gf32, tb + 0xC)->v);
            tb += 0x10;
        }
        adv = 2;
        break;
    case 3:
        pc = EH_CMD1(reg, &c, pc + 2);
        for (n = E_U32(o, 0x14); (x = E_U32(DP(u8, n), 0x0)) != 1; n = E_U32(DP(u8, n), 0x8)) {
            e = DP(u8, x);
            E_U32(e, 0x14) = 0;
            E_U32(e, 0x18) = GADDR(lbl_8022342C);
            E_U32(e, 0x10) = E_U32(DP(u8, tb), 0x4);
            EH_F32(e, 0x1C) = eh_01(DP(gf32, tb + 0x8)->v);
            tb += 0xC;
            E_U32(e, 0x20) = EH_OPWO(c, 0x0);
            E_U32(e, 0x24) = EH_OPWO(c, 0x4);
            E_U32(e, 0x28) = EH_OPWO(c, 0x8);
        }
        break;
    case 4:
        pc = EH_CMD1(reg, &c, pc + 2);
        for (n = E_U32(o, 0x14); (x = E_U32(DP(u8, n), 0x0)) != 1; n = E_U32(DP(u8, n), 0x8)) {
            e = DP(u8, x);
            eh_node_slot(e, E_U32(DP(u8, tb), 0x0), mdl);
            E_U32(e, 0x10) = E_U32(DP(u8, tb), 0x4);
            EH_F32(e, 0x1C) = eh_01(DP(gf32, tb + 0x8)->v);
            tb += 0xC;
        }
        o[0x33] = (u8)PPC_FCTIWZ(PPC_FMULS(eh_u2f(o[0x33]), EH_OPF(c)));
        o[0x37] = (u8)PPC_FCTIWZ(PPC_FMULS(eh_u2f(o[0x37]), EH_OPF(c)));
        break;
    }
    E_U32(reg, 0x6C) = GA_RAW(o);
    pc += adv;
    E_U32(reg, 0x68) = GA_RAW(o);
    return pc;
}
#pragma GCC diagnostic pop

/* 0x10/0C: con el personaje *a (NULL → tipo 0) de tipo +0x1C = 0, accesores de las tablas por personaje según *b (0-7,
 * cmplwi; operandos c y d tras a/b y la palabra que sigue como índice): pares escriben (fn_8011489C, fn_8011484C,
 * fn_8011480C, fn_801147D8 con *c, índice y *d) e impares leen a +0x6C/+0x68 (fn_8011486C, fn_8011482C, fn_801147EC,
 * fn_801147C4 con *c e índice). Con tipo 0x12 y *b = 0, fn_8011B624(*a, pc[1]) y el pc avanza 1 (lee la palabra
 * siguiente a la que salta, como el asm). Otros tipos: nada. */
static u32* eh_cmd10_0C(u8* reg, u32* pc, unsigned int* a, unsigned int* b) {
    unsigned int *c = NULL, *d = NULL;
    u8* chr = EH_OBJ(a);
    u32 sub = EH_OPW(b), kind = chr == NULL ? 0 : E_U32(chr, 0x1C), v;

    if ((s32)kind == 0x12) {
        if (sub == 0) {
            fn_8011B624(chr, (s32)EH_PCW(pc, 1));
            pc += 1;
        }
        return pc;
    }
    if ((s32)kind != 0) return pc;
    switch (sub) {
    case 0:
    case 2:
    case 4:
    case 6:
        pc = EH_CMD1(reg, &c, pc);
        pc = EH_CMD1(reg, &d, pc);
        if (sub == 0) {
            fn_8011489C(DP(void, EH_OPW(c)), (s32)EH_PCW(pc, 0), EH_OPW(d));
        } else if (sub == 2) {
            fn_8011484C(DP(void, EH_OPW(c)), (s32)EH_PCW(pc, 0), EH_OPW(d));
        } else if (sub == 4) {
            fn_8011480C(DP(void, EH_OPW(c)), (s32)EH_PCW(pc, 0), EH_OPW(d));
        } else {
            fn_801147D8(EH_OPW(c), (s32)EH_PCW(pc, 0), EH_OPW(d));
        }
        pc += 1;
        break;
    case 1:
    case 3:
    case 5:
    case 7:
        pc = EH_CMD1(reg, &c, pc);
        if (sub == 1) {
            v = fn_8011486C(DP(void, EH_OPW(c)), (s32)EH_PCW(pc, 0));
            E_U32(reg, 0x6C) = v;
        } else if (sub == 3) {
            v = fn_8011482C(DP(void, EH_OPW(c)), (s32)EH_PCW(pc, 0));
        } else if (sub == 5) {
            v = fn_801147EC(DP(void, EH_OPW(c)), (s32)EH_PCW(pc, 0));
        } else {
            v = fn_801147C4(EH_OPW(c), (s32)EH_PCW(pc, 0));
        }
        E_U32(reg, 0x6C) = v;
        pc += 1;
        E_U32(reg, 0x68) = v;
        break;
    }
    return pc;
}

/* Manejador 0x0E de la VM de efectos: partículas (12 subopcodes, 0x00-0x0B; el 05 y los de fuera de la tabla devuelven
 * el mismo pc). 00 r26 = +0x6C = psCreateGeneratorID(*a, *b, *c). 01 psCreateGeneratorIDJObjD (palabra tras los
 * operandos = 0) o …JObjS (≠ 0) con (*a, *b, *c, *d), y sigue tras esa palabra. 02 psAddGeneratorAppSRT(*a, byte bajo de
 * la palabra tras a) y sigue tras ella. 03/04 código 0xE1 en el +0x20 de *a con *b o con su byte 1 menos 0x20 (releído).
 * 06 psSetPointJObj(*b, *a). 07 psClearPointJObj(). 08 fn_800E686C(pc[1], pc[2]). 09 psGenerateParticleID(*a, *b, *c).
 * 0A psKillFamily(+0x1C u16, +0x19 u8 de *a). 0B *a ≠ NULL: +0x14 (u16) = 1. */
u32* fn_800EC63C(void* t, void* reg, u32* pc) {
    u8* r = (u8*)reg;
    unsigned int *a = NULL, *b = NULL, *c = NULL, *d = NULL;
    u8 *o, *p;
    u32 v;

    (void)t;
    switch ((EH_PCW(pc, 0) >> 16) & 0xFF) {
    case 0x0:
        pc = EH_CMD2(reg, &a, &b, pc);
        pc = EH_CMD1(reg, &c, pc);
        v = GA_RAW(psCreateGeneratorID((s32)EH_OPW(a), (s32)EH_OPW(b), (s32)EH_OPW(c)));
        E_U32(r, 0x6C) = v;
        E_U32(r, 0x68) = v;
        break;
    case 0x1:
        pc = EH_CMD2(reg, &a, &b, pc);
        pc = EH_CMD1(reg, &c, pc);
        pc = EH_CMD1(reg, &d, pc);
        if (EH_PCW(pc, 0) == 0) {
            v = GA_RAW(psCreateGeneratorIDJObjD((s32)EH_OPW(a), (s32)EH_OPW(b), (s32)EH_OPW(c), DP(void, EH_OPW(d))));
        } else {
            v = GA_RAW(psCreateGeneratorIDJObjS((s32)EH_OPW(a), (s32)EH_OPW(b), (s32)EH_OPW(c), DP(void, EH_OPW(d))));
        }
        E_U32(r, 0x6C) = v;
        E_U32(r, 0x68) = v;
        pc += 1;
        break;
    case 0x2:
        pc = EH_CMD1(reg, &a, pc);
        v = GA_RAW(psAddGeneratorAppSRT(DP(void, EH_OPW(a)), (u8)EH_PCW(pc, 0)));
        E_U32(r, 0x6C) = v;
        pc += 1;
        E_U32(r, 0x68) = v;
        break;
    case 0x3:
        pc = EH_CMD2(reg, &a, &b, pc);
        p = DP(u8, E_U32(EH_OBJ(a), 0x20));
        p[0] = 0xE1;
        p[1] = (u8)EH_OPW(b);
        break;
    case 0x4:
        pc = EH_CMD1(reg, &a, pc);
        o = EH_OBJ(a);
        p = DP(u8, E_U32(o, 0x20));
        p[0] = 0xE1;
        p[1] = (u8)(DP(u8, E_U32(o, 0x20))[1] - 0x20);
        break;
    case 0x6:
        pc = EH_CMD2(reg, &a, &b, pc);
        psSetPointJObj((s32)EH_OPW(b), DP(void, EH_OPW(a)));
        break;
    case 0x7:
        psClearPointJObj();
        pc += 1;
        break;
    case 0x8:
        fn_800E686C(EH_PCW(pc, 1), EH_PCW(pc, 2));
        pc += 3;
        break;
    case 0x9:
        pc = EH_CMD2(reg, &a, &b, pc);
        pc = EH_CMD1(reg, &c, pc);
        v = GA_RAW(psGenerateParticleID((s32)EH_OPW(a), (s32)EH_OPW(b), (s32)EH_OPW(c)));
        E_U32(r, 0x6C) = v;
        E_U32(r, 0x68) = v;
        break;
    case 0xA:
        pc = EH_CMD1(reg, &a, pc);
        o = EH_OBJ(a);
        psKillFamily(EH_U16(o, 0x1C), o[0x19]);
        break;
    case 0xB:
        pc = EH_CMD1(reg, &a, pc);
        o = EH_OBJ(a);
        if (o != NULL) EH_U16(o, 0x14) = 1;
        break;
    }
    return pc;
}

/* RKO (12/10/26 15:23) — T5.61: los creadores de efectos de esta TU que fn_800EA538 empieza a alcanzar (0x10/02 04-06 y
 * 0A-0C, 0x10/04), desde el asm: fn_800E7FD4, fn_800E806C, fn_800E6CC8, fn_800E6EAC y fn_800E7408. Envuelven a los
 * creadores de cada tipo de efecto (fn_8014AAB0, fn_8014FCA0, fn_8015376C, fn_80150DEC y fn_8014C994, en los huecos sin
 * TU tras code_80148418.c), todos stubs todavía (RKO (14/10/26 20:31) — T5.64: fn_8014AAB0, fn_8014FCA0 y fn_80150DEC ya
 * tienen C, con sus tareas y liberadores): devuelven NULL y no se crea nada (el C de aquí no hace nada antes de
 * crear, salvo fn_800E7408, que solo lee). Las copias lfs/stfs van como palabras; los floats del descriptor ·0.1 con
 * fmul doble + frsp (eh_01). */
extern gu32 lbl_802124F8[0x15];   /* .data: listas de efectos por tipo (fn_800E7408 sin el bit 0x400000) */
extern u8 lbl_802125F4[];         /* .data: tabla que acompaña a esas listas */
void* fn_8014AAB0(u32 kind, u32 b, void* chr, void* mdl, u32 c);
void* fn_8015376C(void* chr, u32 kind);
void* fn_80150DEC(void* chr, u32 a, u32 b, u32 c);
void* fn_8014C994(void* chr, void* mdl, void* list, void* tbl, u32 first, u32 a, u32 b, u32 flags);
void fn_8010FB5C(f32* m, s32 n, f32* v);

/* efecto de fn_8014AAB0(d+0x0, d+0x8, chr, mdl, d+0x4) con +0x28/+0x2C = d+0xC/+0x10 (floats como palabras),
 * +0x30…+0x3C = d+0x14…+0x20, +0x40/+0x42 (u16) = d+0x24/+0x28, +0x50 = d+0x2C y +0x4C = d+0x30 */
void* fn_800E7FD4(void* chr, void* mdl, void* desc) {
    u8* d = (u8*)desc;
    u8* o = DP(u8, GADDR(fn_8014AAB0(E_U32(d, 0x0), E_U32(d, 0x8), chr, mdl, E_U32(d, 0x4))));

    if (o == NULL) return NULL;
    E_U32(o, 0x28) = E_U32(d, 0xC);
    E_U32(o, 0x2C) = E_U32(d, 0x10);
    E_U32(o, 0x30) = E_U32(d, 0x14);
    E_U32(o, 0x34) = E_U32(d, 0x18);
    E_U32(o, 0x38) = E_U32(d, 0x1C);
    E_U32(o, 0x3C) = E_U32(d, 0x20);
    EH_U16(o, 0x40) = (u16)E_U32(d, 0x24);
    EH_U16(o, 0x42) = (u16)E_U32(d, 0x28);
    E_U32(o, 0x50) = E_U32(d, 0x2C);
    E_U32(o, 0x4C) = E_U32(d, 0x30);
    return o;
}

/* efecto de fn_8014FCA0(d+0x0, d+0x10·0.1, d+0x20·0.1) (dos vectores de 4 floats por la pila); con él, fn_8010FB5C(o +
 * 0x50, i, v2), +0x5C/+0x6C/+0x7C = v1, +0x34…+0x4C = d+0x30…+0x48, +0x94/+0x98/+0x10/+0x9C/+0xA0 = d+0x8/+0xC/+0x4/
 * +0x4C/+0x50 (palabras) */
void* fn_800E806C(void* desc, void* v1, void* v2, s32 i) {
    u8* d = (u8*)desc;
    gf32 va[4], vb[4];
    u8* o;
    s32 k;

    for (k = 0; k < 4; k++) va[k].v = eh_01(EH_F32(d, 0x10 + k * 4));
    for (k = 0; k < 4; k++) vb[k].v = eh_01(EH_F32(d, 0x20 + k * 4));
    o = DP(u8, GADDR(fn_8014FCA0(E_U32(d, 0x0), (void*)va, (void*)vb)));
    if (o == NULL) return NULL;
    fn_8010FB5C((f32*)(o + 0x50), i, (f32*)v2);
    E_U32(o, 0x5C) = E_U32(v1, 0x0);
    E_U32(o, 0x6C) = E_U32(v1, 0x4);
    E_U32(o, 0x7C) = E_U32(v1, 0x8);
    for (k = 0; k < 7; k++) E_U32(o, 0x34 + k * 4) = E_U32(d, 0x30 + k * 4);
    E_U32(o, 0x94) = E_U32(d, 0x8);
    E_U32(o, 0x98) = E_U32(d, 0xC);
    E_U32(o, 0x10) = E_U32(d, 0x4);
    E_U32(o, 0x9C) = E_U32(d, 0x4C);
    E_U32(o, 0xA0) = E_U32(d, 0x50);
    return o;
}

/* efecto de fn_8015376C(chr, d+0x0): +0x1278/+0x127C = d+0x4/+0x8, +0x24 = min(d+0xC · d+0x10, 0x80) (mullw y cmpwi,
 * con signo), +0x18 = fichero chr/cmn/1001, +0x1C/+0x20 = d+0x14/+0x18, +0x14 = mdl, +0x28 = d+0x10, +0x12B8/+0x12BC/
 * +0x12A0/+0x12A4 = d+0x1C…+0x28 (palabras), +0x12A8…+0x12B4 = d+0x2C…+0x38 ·0.1, +0x1284/+0x128C (u16) = d+0x3C/+0x44,
 * +0x1294/+0x1298/+0x12C0/+0x1290 = d+0x40/+0x48/+0x4C/+0x50. Con mdl: +0x2C = matriz del hueco i (fn_80114B0C con el
 * +0x114 de chr, sin alternativa) o la del modelo (fn_80114AE4), en crudo; +0x1260…+0x1268 = vec·0.1 (leídos antes de
 * escribir), +0x48 = +0x2C por +0x1260 (PSMTXMultVec, sin comprobar la matriz, como el asm) y +0xC48… = +0x48… */
void* fn_800E6CC8(void* chr, void* mdl, s32 i, void* vec, void* desc) {
    u8* d = (u8*)desc;
    u8* o;
    s32 n;
    f32 x, y, z;

    o = DP(u8, GADDR(fn_8015376C(chr, E_U32(d, 0x0))));
    if (o == NULL) return NULL;
    E_U32(o, 0x1278) = E_U32(d, 0x4);
    E_U32(o, 0x127C) = E_U32(d, 0x8);
    n = (s32)(E_U32(d, 0xC) * E_U32(d, 0x10));
    E_U32(o, 0x24) = (u32)(n > 0x80 ? 0x80 : n);
    E_U32(o, 0x18) = GADDR(fn_800710B0(lbl_802029B0, 0));
    E_U32(o, 0x1C) = E_U32(d, 0x14);
    E_U32(o, 0x20) = E_U32(d, 0x18);
    E_U32(o, 0x14) = GADDR(mdl);
    E_U32(o, 0x28) = E_U32(d, 0x10);
    E_U32(o, 0x12B8) = E_U32(d, 0x1C);
    E_U32(o, 0x12BC) = E_U32(d, 0x20);
    E_U32(o, 0x12A0) = E_U32(d, 0x24);
    E_U32(o, 0x12A4) = E_U32(d, 0x28);
    EH_F32(o, 0x12A8) = eh_01(EH_F32(d, 0x2C));
    EH_F32(o, 0x12AC) = eh_01(EH_F32(d, 0x30));
    EH_F32(o, 0x12B0) = eh_01(EH_F32(d, 0x34));
    EH_F32(o, 0x12B4) = eh_01(EH_F32(d, 0x38));
    EH_U16(o, 0x1284) = (u16)E_U32(d, 0x3C);
    E_U32(o, 0x1294) = E_U32(d, 0x40);
    EH_U16(o, 0x128C) = (u16)E_U32(d, 0x44);
    E_U32(o, 0x1298) = E_U32(d, 0x48);
    E_U32(o, 0x12C0) = E_U32(d, 0x4C);
    E_U32(o, 0x1290) = E_U32(d, 0x50);
    if (mdl != NULL) {
        E_U32(o, 0x2C) = GA_RAW(fn_80114B0C(DP(void, E_U32(chr, 0x114)), mdl, i, -1));
        if (E_U32(o, 0x2C) == 0) E_U32(o, 0x2C) = GA_RAW(fn_80114AE4(mdl, i));
        x = EH_F32(vec, 0x0);
        y = EH_F32(vec, 0x4);
        z = EH_F32(vec, 0x8);
        EH_F32(o, 0x1260) = eh_01(x);
        EH_F32(o, 0x1264) = eh_01(y);
        EH_F32(o, 0x1268) = eh_01(z);
        PSMTXMultVec(DP(f32, E_U32(o, 0x2C)), o + 0x1260, o + 0x48);
        E_U32(o, 0xC48) = E_U32(o, 0x48);
        E_U32(o, 0xC4C) = E_U32(o, 0x4C);
        E_U32(o, 0xC50) = E_U32(o, 0x50);
    }
    return o;
}

/* efecto de fn_80150DEC(chr, d+0x4, d+0x8, d+0xC): +0x0 |= d+0x0 | 0x1000, +0x18 = fichero chr/cmn/1001, +0x1C/+0x20 =
 * d+0x10/+0x14, +0x3C/+0x3E (u16) = d+0x18/+0x1C, +0x44 = d+0x20, +0x4C…+0x54 = d+0x24…+0x2C ·0.1, y a cada nodo de su
 * lista (+0x14; nodo +0x0 dato, 1 = fin; +0x8 siguiente), con la tabla t = d+0x30 (0x10 B por nodo: hueco y posición):
 * +0x38 = matriz del hueco (con el bit 0x20000 de +0x0, releído en cada nodo, la del modelo, fn_80114AE4; sin él,
 * fn_80114B0C con el +0x114 de chr y, si da 0, fn_80114AE4; en crudo) y +0x10…+0x18 = posición ·0.1 */
void* fn_800E6EAC(void* chr, void* mdl, void* desc) {
    u8* d = (u8*)desc;
    u32 t = GADDR(desc) + 0x30, n, x;
    u8 *o, *e;

    o = DP(u8, GADDR(fn_80150DEC(chr, E_U32(d, 0x4), E_U32(d, 0x8), E_U32(d, 0xC))));
    if (o == NULL) return NULL;
    E_U32(o, 0x0) = E_U32(o, 0x0) | (E_U32(d, 0x0) | 0x1000);
    E_U32(o, 0x18) = GADDR(fn_800710B0(lbl_802029B0, 0));
    E_U32(o, 0x1C) = E_U32(d, 0x10);
    E_U32(o, 0x20) = E_U32(d, 0x14);
    EH_U16(o, 0x3C) = (u16)E_U32(d, 0x18);
    EH_U16(o, 0x3E) = (u16)E_U32(d, 0x1C);
    E_U32(o, 0x44) = E_U32(d, 0x20);
    EH_F32(o, 0x4C) = eh_01(EH_F32(d, 0x24));
    EH_F32(o, 0x50) = eh_01(EH_F32(d, 0x28));
    EH_F32(o, 0x54) = eh_01(EH_F32(d, 0x2C));
    for (n = E_U32(o, 0x14); (x = E_U32(DP(u8, n), 0x0)) != 1; n = E_U32(DP(u8, n), 0x8)) {
        e = DP(u8, x);
        if (E_U32(o, 0x0) & 0x20000) {
            E_U32(e, 0x38) = GA_RAW(fn_80114AE4(mdl, (s32)E_U32(DP(u8, t), 0x0)));
        } else {
            E_U32(e, 0x38) = GA_RAW(fn_80114B0C(DP(void, E_U32(chr, 0x114)), mdl, (s32)E_U32(DP(u8, t), 0x0), -1));
            if (E_U32(e, 0x38) == 0) E_U32(e, 0x38) = GA_RAW(fn_80114AE4(mdl, (s32)E_U32(DP(u8, t), 0x0)));
        }
        EH_F32(e, 0x10) = eh_01(DP(gf32, t + 0x4)->v);
        EH_F32(e, 0x14) = eh_01(DP(gf32, t + 0x8)->v);
        EH_F32(e, 0x18) = eh_01(DP(gf32, t + 0xC)->v);
        t += 0x10;
    }
    return o;
}

/* Efectos en cadena de fn_8014C994. Nada si lbl_802233A8 +0x4 no tiene el bit 3. La lista de entradas y su tabla salen,
 * con el bit 0x400000 de d+0x0, de los desplazamientos d+0x38/+0x3C (desde la base del script de seq, +0x5C del bloque de
 * su +0x14, o desde d+0x38/d+0x3C sin seq); sin él, de lbl_802124F8[d+0x4] y lbl_802125F4. Por entrada (palabra inicial,
 * palabras ≥ 0 y un final con signo: −1 = sigue otra entrada, ≤ −2 = fin), fn_8014C994(chr, mdl, entrada, tabla, su
 * primera palabra, d+0x10, d+0x14, d+0x0) crea el efecto o (NULL → se acaba y devuelve NULL); +0x28 = fichero
 * chr/cmn/1001, +0x2C/+0x30 = d+0x8/+0xC, +0x6C…+0x78 = d+0x18…+0x24 ·0.1, +0x7C = d+0x28 (palabra), +0x10 |= 0x11000
 * (más 0x200000 sin el bit 0x1000000 de d+0x0), +0x8C (u16)/+0x90/+0x94 = d+0x2C/+0x30/+0x34, y GameState +0x860 + 4·k =
 * o. Devuelve el último efecto creado. Con la lista en 0 (lbl_802124F8 vacía) crea uno y acaba. */
void* fn_800E7408(void* chr, void* mdl, s32 unused, void* desc, s32 x) {
    u8* d = (u8*)desc;
    u32 l, tb, gs = GADDR(lbl_8022342C);
    u8* o;
    s32 w;

    (void)unused;
    if (!(E_U32(lbl_802233A8, 0x4) & 8)) return NULL;
    if (E_U32(d, 0x0) & 0x400000) {
        if (x != 0) {
            u32 base = E_U32(DP(u8, E_U32(DP(u8, (u32)x), 0x14)), 0x5C);

            l = base + E_U32(d, 0x38);
            tb = base + E_U32(d, 0x3C);
        } else {
            l = GADDR(d) + E_U32(d, 0x38) + 0x38;
            tb = GADDR(d) + E_U32(d, 0x3C) + 0x3C;
        }
    } else {
        l = DP(gu32, GADDR(lbl_802124F8) + (E_U32(d, 0x4) << 2))->v;
        tb = GADDR(lbl_802125F4);
    }
    for (;;) {
        o = DP(u8, GADDR(fn_8014C994(chr, mdl, DP(void, l), DP(void, tb), E_U32(DP(u8, l), 0x0), E_U32(d, 0x10),
                                     E_U32(d, 0x14), E_U32(d, 0x0))));
        if (o == NULL) break;
        E_U32(o, 0x28) = GADDR(fn_800710B0(lbl_802029B0, 0));
        E_U32(o, 0x2C) = E_U32(d, 0x8);
        E_U32(o, 0x30) = E_U32(d, 0xC);
        EH_F32(o, 0x6C) = eh_01(EH_F32(d, 0x18));
        EH_F32(o, 0x70) = eh_01(EH_F32(d, 0x1C));
        EH_F32(o, 0x74) = eh_01(EH_F32(d, 0x20));
        EH_F32(o, 0x78) = eh_01(EH_F32(d, 0x24));
        E_U32(o, 0x7C) = E_U32(d, 0x28);
        E_U32(o, 0x10) |= (E_U32(d, 0x0) & 0x01000000) ? 0x00011000 : 0x00211000;
        EH_U16(o, 0x8C) = (u16)E_U32(d, 0x2C);
        E_U32(o, 0x90) = E_U32(d, 0x30);
        E_U32(o, 0x94) = E_U32(d, 0x34);
        E_U32(DP(u8, gs), 0x860) = GA_RAW(o);
        gs += 4;
        if (l == 0) break;
        l += 4;
        while ((w = (s32)E_U32(DP(u8, l), 0x0)) >= 0) l += 4;
        if (w <= -2) break;
        l += 4;
    }
    return o;
}

/* RKO (12/10/26 14:33) — T5.61: fn_800F3480 y fn_800EED54, desde el asm: manejadores 0x0A y 0x0C de lbl_80212C40 (VM
 * de efectos, EFT_SEQ_Exec en code_800f7a88.c, firma (T, bloque de registros, pc) → pc siguiente). Como stub,
 * fn_800F3480 devolvía NULL (= esperar): cada script de efecto que llegaba a un 0x0A se quedaba en él para siempre (88 511
 * llamadas en la ejecución larga de T5.60). Las dos actúan sobre las pilas de la tarea T (+0x34 + 4·k, 0x10 B: +0x0
 * flags, +0x4 copia del modelo, +0x8 modelo; +0x54 nº de pilas) y sobre los huecos de la copia (copia +0x3C, 0xB4 B por
 * hueco: +0x4/+0x14/+0x34 vectores, +0x74 matriz, +0xA8 JObj, +0xB0 lista de DObj: +0x4 siguiente, +0x8 MObj).
 *  - Selector de pila: el valor i de un operando; i < 0 = todas (de 0 a T+0x54, leído una vez), si no, solo la i.
 *    Igual con el hueco (j < 0 = todos, de 0 al +0x38 del modelo de esa pila, releído por pila).
 *  - Las direcciones (T + 0x34 + 4·k, huecos + 0xB4·j, tablas) se calculan en 32 bits como el asm y se leen con DP.
 *  - Se relee todo lo que el asm relee tras cada escritura (palabras del script, punteros de pila, copia y huecos):
 *    las escrituras pueden pisarlos. Las copias lfs/stfs sin aritmética van como palabras.
 *  - Operandos con EFT_REG_CMD1/CMD2 (eft_scmd.c); un descriptor que no escribe deja el operando a NULL (pauta de
 *    T5.49; en el asm, basura del hueco de la pila del comando).
 *  - Un subopcode sin código (0x0A/03, 0x0A/18+, 0x0C/06+) devuelve el mismo pc, como el asm (la VM se queda en él).
 *  - Los «assert» del asm (stw a la dirección 1) cuando falta el DObj n-ésimo (0x0A/0E, 11 y 12) son GUEST_CRASH.
 *  - Ejecución larga (HEAD + este bloque, 36000 frames): solo se ejecuta 0x0A/00 (81 veces) y el script pasa a esperar en
 *    el 0x0B (fn_800EF210, aún stub). Con todo T5.61 integrado (revisión, 12/10/26 16:06): 0x0A/00 310 veces, 0x0A/0A y
 *    0x0A/15 4 y 0x0C/04 478, que llama cada vez a fn_8010FB5C (code_8010a6ac.c; como stub no orienta la matriz +0x74
 *    del hueco); fn_8010F6D8/F870/F8B8 siguen sin alcanzarse. */
#include "guest/gmem.h"
#include "guest/ppcfp.h"

struct HSD_JObj;
struct HSD_MObj;
extern const gf32 lbl_8027A04C; /* π/180 */
unsigned int* EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi(void* reg, unsigned int** a, unsigned int* pc);
unsigned int* EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi(void* reg, unsigned int** a, unsigned int** b,
                                                                     unsigned int* pc);
/* model_pos.c */
void fn_80065CA4(u8* m);
void movement_calculate(u8* m, s32 keep);
void fn_800651D8(u8* m);
void fn_800655C4(u8* m, gf32* v);
void movement_set_chr(u8* m, gf32* v);
/* scene_draw.c */
void fn_80063EE4(void* m, f32 frame);
/* jobj5.c / mobj.c */
void HSD_JObjSetFlagsAll(struct HSD_JObj* jobj, u32 flags);
void HSD_MObjSetFlags(struct HSD_MObj* mobj, u32 flags);
/* code_8010a6ac.c, sin C del port (T5.61) */
void fn_8010F6D8(void* m);
void* fn_8010F870(void* jt, void* m, s32 j);
void fn_8010FB5C(f32* m, s32 n, f32* v);
void fn_8010F8B8(f32* m, s32 a, s32 b, f32* v);

u32* fn_800F3480(void* t, void* reg, u32* pc);
u32* fn_800EED54(void* t, void* reg, u32* pc);

#define EH2_CMD1      EFT_REG_CMD1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPUi
#define EH2_CMD2      EFT_REG_CMD2__FP9_EFTSEQ_TP14_tag_EFT_REG_TPPUiPPUiPUi
/* palabra en la dirección de consola x (u32), con ventana */
#define EH2_AW(x)     (DP(gu32, (u32)(x))->v)
#define EH2_AS(x)     (DP(gs32, (u32)(x))->v)
/* palabra n del script */
#define EH2_PC(pc, n) (((gu32*)(pc))[n].v)
/* valor del operando (dirección que devuelve EFT_REG_CMD1/CMD2) */
#define EH2_OPW(p)    EH2_AW(GA_RAW(p))

/* dirección de la pila k de T (T + 0x34 + 4·k, en 32 bits) */
static u32 eh2_pila(void* t, s32 k) {
    return EH2_AW(GADDR(t) + 0x34 + ((u32)k << 2));
}

/* huecos de la copia del modelo de la pila k (copia +0x3C) */
static u32 eh2_huecos(void* t, s32 k) {
    return EH2_AW(EH2_AW(eh2_pila(t, k) + 0x4) + 0x3C);
}

/* selector de pila: i < 0 = de 0 a T+0x54; si no, [i, i + 1) */
static s32 eh2_rango(void* t, s32 i, s32* hi) {
    if (i < 0) {
        *hi = EH2_AS(GADDR(t) + 0x54);
        return 0;
    }
    *hi = (s32)((u32)i + 1);
    return i;
}

/* selector de hueco de la pila k: j < 0 = de 0 al +0x38 del modelo (pila +0x8); si no, [j, j + 1) */
static s32 eh2_rango_hueco(void* t, s32 k, s32 j, s32* hi) {
    if (j < 0) {
        *hi = EH2_AS(EH2_AW(eh2_pila(t, k) + 0x8) + 0x38);
        return 0;
    }
    *hi = (s32)((u32)j + 1);
    return j;
}

/* DObj n-ésimo de la lista d (+0x4 siguiente) con índice sin signo (cmplw); 0 si se acaba antes */
static u32 eh2_dobj_u(u32 d, u32 n) {
    u32 i;

    for (i = 0; i < n && d != 0; i++) d = EH2_AW(d + 0x4);
    return d;
}

/* lo mismo con índice con signo (cmpw) */
static u32 eh2_dobj_s(u32 d, s32 n) {
    s32 i;

    for (i = 0; i < n && d != 0; i++) d = EH2_AW(d + 0x4);
    return d;
}

/* 0x0A/05 y 0x0A/0F: en el material (MObj +0xC) del DObj d, +0x4 = w (bit 0 de fl) y +0xC = f (bit 1, float copiado
 * como palabra); w y f se leen en su momento (después de la escritura anterior) */
static void eh2_mat(u32 d, u32 fl, const gu32* w, const gu32* f) {
    if (fl & 1) EH2_AW(EH2_AW(EH2_AW(d + 0x8) + 0xC) + 0x4) = w->v;
    if (fl & 2) EH2_AW(EH2_AW(EH2_AW(d + 0x8) + 0xC) + 0xC) = f->v;
}

/* 0x0A/05 y 0x0A/0F: pila +0x0 |= 1 y, en cada hueco del selector j, eh2_mat sobre el DObj n-ésimo (n = *np1 ≥ 0,
 * releído por hueco) o sobre todos (n < 0, decidido una vez antes) */
static void eh2_mats(void* t, s32 lo, s32 hi, s32 j, const gu32* np1, u32 fl, const gu32* w, const gu32* f) {
    s32 k, jj, jhi;
    u32 off, d;

    if ((s32)np1->v >= 0) {
        for (k = lo; k < hi; k++) {
            EH2_AW(eh2_pila(t, k)) = EH2_AW(eh2_pila(t, k)) | 1;
            jj = eh2_rango_hueco(t, k, j, &jhi);
            for (off = (u32)jj * 0xB4; jj < jhi; jj++, off += 0xB4) {
                d = eh2_dobj_u(EH2_AW(eh2_huecos(t, k) + off + 0xB0), np1->v);
                if (d != 0) eh2_mat(d, fl, w, f);
            }
        }
    } else {
        for (k = lo; k < hi; k++) {
            EH2_AW(eh2_pila(t, k)) = EH2_AW(eh2_pila(t, k)) | 1;
            jj = eh2_rango_hueco(t, k, j, &jhi);
            for (off = (u32)jj * 0xB4; jj < jhi; jj++, off += 0xB4) {
                for (d = EH2_AW(eh2_huecos(t, k) + off + 0xB0); d != 0; d = EH2_AW(d + 0x4)) eh2_mat(d, fl, w, f);
            }
        }
    }
}

/* Manejador 0x0A (subopcode en el byte 2 de pc[0]); «sel» = selector de pila del primer operando (a), np = pc tras
 * los operandos. Copia = pila +0x4.
 *  00/14: copia +0x0 (00) o +0x4 (14) |= np[0] y &= ~np[1] en cada pila del selector; pc = np + 2.
 *  01: np[0] = 0 fn_80065CA4, 1 movement_calculate(·, 0), 2 fn_800651D8 de cada copia (otro valor: nada); np + 1.
 *  02: fn_80063EE4(copia, (f32)np[0]) por pila (u32 → float; np[0] releído por pila); np + 1.
 *  04: con P = valor de a, pila np[0] (selector), hueco np[1] (selector) y DObj np[2] (n-ésimo, sin signo; < 0 =
 *      todos): n-ésimo → P[+0x14 + 4·P+0x94] = dirección MObj + 0xC, P[+0x54 + 4·P+0x94] = palabra de MObj +0xC
 *      (la anterior), MObj +0xC = P y P+0x94++; todos → MObj +0xC = P; np + 3.
 *  05: pila sel, hueco np[0], DObj np[1], flags np[2], palabra np[3], float np[4] (eh2_mats); np + 5.
 *  06: fn_8010F6D8(copia) por pila; np + 1.
 *  07/08: fn_800655C4 / movement_set_chr(valor de a, b); np.
 *  09: como 01 con el modelo = valor de a (sin pilas); np + 1.
 *  0A: a = JObj del hueco np[0] del modelo (valor de b) + 0x44; np + 1.
 *  0B: a = fn_8010F870(+0x114 del personaje c (si es 0, el de T+0x8), modelo b, np[0]); np + 1.
 *  0C: a = fn_8010F870(+0x114 y +0x110 del personaje b (0 → T+0x8), valor de c); np.
 *  0D: a = JObj del hueco c del modelo del personaje b (0 → T+0x8), con la tabla de remapeo de su +0x114 (+0x28 si el
 *      bit 0x4 de +0x0, si no +0x24: s16 n y n entradas s16; c ≥ n se usa tal cual); np.
 *  0E: hueco np[0] >> 16, DObj n-ésimo (np[0] & 0xFFFF; si no existe, assert) y en su TObj (MObj +0x8) +0x64:
 *      +0x0 |= np[1], &= ~np[2], +0x4..+0x10 = np[3..6]; np + 7.
 *  0F: como 05 con la palabra y el float de dos operandos opcionales (bits 0 y 1 de np[2]) tras np[3]; pc = tras ellos.
 *  10: pila +0x0 |= 2 y, en el hueco (s8) np[0] >> 24 y el DObj n-ésimo (s8) np[0] >> 16 (< 0 = todos), el byte
 *      (np[0] >> 8) & 0xFF del bloque de MObj +0x10 = byte bajo de np[0]; np + 1.
 *  11/12: hueco np[0] >> 16, DObj np[0] & 0xFFFF (assert si no está): float b en (MObj +0x14) +0x10 (11) o en
 *      (TObj +0x64) +0x10 (12); np + 1.
 *  13: JObj del hueco np[0] (si lo hay) → su +0x7C (si lo hay) +0x10 = np[1]; np + 2.
 *  15: a = copia de la pila (valor de b); np.
 *  16: HSD_JObjSetFlagsAll(JObj del hueco np[0], np[1]) si hay JObj; np + 2.
 *  17: HSD_MObjSetFlags(MObj de cada DObj del hueco np[0], np[1]); np + 2. */
u32* fn_800F3480(void* t, void* reg, u32* pc) {
    unsigned int* a = NULL;
    unsigned int* b = NULL;
    unsigned int* c = NULL;
    unsigned int* d = NULL;
    u32* np;
    u32 v, w, off, dd, P;
    s32 k, lo, hi, i, j, jj, jhi, n;

    switch ((EH2_PC(pc, 0) >> 16) & 0xFF) {
    case 0x00:
    case 0x14:
        off = ((EH2_PC(pc, 0) >> 16) & 0xFF) == 0 ? 0x0 : 0x4;
        np = EH2_CMD1(reg, &a, pc);
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        for (k = lo; k < hi; k++) {
            EH2_AW(EH2_AW(eh2_pila(t, k) + 0x4) + off) = EH2_AW(EH2_AW(eh2_pila(t, k) + 0x4) + off) | EH2_PC(np, 0);
            EH2_AW(EH2_AW(eh2_pila(t, k) + 0x4) + off) = EH2_AW(EH2_AW(eh2_pila(t, k) + 0x4) + off) & ~EH2_PC(np, 1);
        }
        return np + 2;
    case 0x01:
        np = EH2_CMD1(reg, &a, pc);
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        v = EH2_PC(np, 0);
        if ((s32)v == 0) {
            for (k = lo; k < hi; k++) fn_80065CA4(DP(u8, EH2_AW(eh2_pila(t, k) + 0x4)));
        } else if ((s32)v == 1) {
            for (k = lo; k < hi; k++) movement_calculate(DP(u8, EH2_AW(eh2_pila(t, k) + 0x4)), 0);
        } else if ((s32)v == 2) {
            for (k = lo; k < hi; k++) fn_800651D8(DP(u8, EH2_AW(eh2_pila(t, k) + 0x4)));
        }
        return np + 1;
    case 0x02:
        np = EH2_CMD1(reg, &a, pc);
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        for (k = lo; k < hi; k++) {
            v = EH2_PC(np, 0);
            fn_80063EE4(DP(void, EH2_AW(eh2_pila(t, k) + 0x4)), PPC_FRSP((f64)v));
        }
        return np + 1;
    case 0x04:
        np = EH2_CMD1(reg, &a, pc);
        i = (s32)EH2_PC(np, 0);
        P = EH2_OPW(a);
        j = (s32)EH2_PC(np, 1);
        lo = eh2_rango(t, i, &hi);
        if ((s32)EH2_PC(np, 2) >= 0) {
            for (k = lo; k < hi; k++) {
                jj = eh2_rango_hueco(t, k, j, &jhi);
                for (off = (u32)jj * 0xB4; jj < jhi; jj++, off += 0xB4) {
                    dd = eh2_dobj_u(EH2_AW(eh2_huecos(t, k) + off + 0xB0), EH2_PC(np, 2));
                    if (dd == 0) continue;
                    EH2_AW(P + 0x14 + (EH2_AW(P + 0x94) << 2)) = EH2_AW(dd + 0x8) + 0xC;
                    EH2_AW(P + 0x54 + (EH2_AW(P + 0x94) << 2)) = EH2_AW(EH2_AW(dd + 0x8) + 0xC);
                    EH2_AW(EH2_AW(dd + 0x8) + 0xC) = P;
                    EH2_AW(P + 0x94) = EH2_AW(P + 0x94) + 1;
                }
            }
        } else {
            for (k = lo; k < hi; k++) {
                jj = eh2_rango_hueco(t, k, j, &jhi);
                for (off = (u32)jj * 0xB4; jj < jhi; jj++, off += 0xB4) {
                    for (dd = EH2_AW(eh2_huecos(t, k) + off + 0xB0); dd != 0; dd = EH2_AW(dd + 0x4)) {
                        EH2_AW(EH2_AW(dd + 0x8) + 0xC) = P;
                    }
                }
            }
        }
        return np + 3;
    case 0x05:
        np = EH2_CMD1(reg, &a, pc);
        j = (s32)EH2_PC(np, 0);
        i = (s32)EH2_OPW(a);
        v = EH2_PC(np, 2);
        lo = eh2_rango(t, i, &hi);
        eh2_mats(t, lo, hi, j, (const gu32*)np + 1, v, (const gu32*)np + 3, (const gu32*)np + 4);
        return np + 5;
    case 0x06:
        np = EH2_CMD1(reg, &a, pc);
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        for (k = lo; k < hi; k++) fn_8010F6D8(DP(void, EH2_AW(eh2_pila(t, k) + 0x4)));
        return np + 1;
    case 0x07:
        np = EH2_CMD2(reg, &a, &b, pc);
        fn_800655C4(DP(u8, EH2_OPW(a)), (gf32*)b);
        return np;
    case 0x08:
        np = EH2_CMD2(reg, &a, &b, pc);
        movement_set_chr(DP(u8, EH2_OPW(a)), (gf32*)b);
        return np;
    case 0x09:
        np = EH2_CMD1(reg, &a, pc);
        v = EH2_PC(np, 0);
        if ((s32)v == 0) {
            fn_80065CA4(DP(u8, EH2_OPW(a)));
        } else if ((s32)v == 1) {
            movement_calculate(DP(u8, EH2_OPW(a)), 0);
        } else if ((s32)v == 2) {
            fn_800651D8(DP(u8, EH2_OPW(a)));
        }
        return np + 1;
    case 0x0A:
        np = EH2_CMD2(reg, &a, &b, pc);
        EH2_OPW(a) = EH2_AW(EH2_AW(EH2_OPW(b) + 0x3C) + EH2_PC(np, 0) * 0xB4 + 0xA8) + 0x44;
        return np + 1;
    case 0x0B:
        np = EH2_CMD2(reg, &a, &b, pc);
        np = EH2_CMD1(reg, &c, np);
        v = EH2_OPW(c);
        if (v != 0) {
            EH2_OPW(a) = GA_RAW(fn_8010F870(DP(void, EH2_AW(v + 0x114)), DP(void, EH2_OPW(b)), (s32)EH2_PC(np, 0)));
        } else {
            EH2_OPW(a) = GA_RAW(fn_8010F870(DP(void, EH2_AW(EH2_AW(GADDR(t) + 0x8) + 0x114)), DP(void, EH2_OPW(b)),
                                            (s32)EH2_PC(np, 0)));
        }
        return np + 1;
    case 0x0C:
        np = EH2_CMD2(reg, &a, &b, pc);
        np = EH2_CMD1(reg, &c, np);
        v = EH2_OPW(b);
        if (v == 0) v = EH2_AW(GADDR(t) + 0x8);
        EH2_OPW(a) = GA_RAW(fn_8010F870(DP(void, EH2_AW(v + 0x114)), DP(void, EH2_AW(v + 0x110)), (s32)EH2_OPW(c)));
        return np;
    case 0x0D: {
        u32 q, tb;
        s32 m;

        np = EH2_CMD2(reg, &a, &b, pc);
        np = EH2_CMD1(reg, &c, np);
        v = EH2_OPW(b);
        if (v == 0) v = EH2_AW(GADDR(t) + 0x8);
        q = EH2_AW(v + 0x114);
        j = (s32)EH2_OPW(c);
        tb = (EH2_AW(q) & 4) ? EH2_AW(q + 0x28) : EH2_AW(q + 0x24);
        m = j;
        if (j < DP(gs16, tb)->v) m = DP(gs16, tb + ((u32)j << 1) + 2)->v;
        EH2_OPW(a) = EH2_AW(EH2_AW(EH2_AW(v + 0x110) + 0x3C) + (u32)m * 0xB4 + 0xA8);
        return np;
    }
    case 0x0E: {
        u32 x;

        np = EH2_CMD1(reg, &a, pc);
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        w = EH2_PC(np, 0);
        off = (w >> 16) * 0xB4;
        for (k = lo; k < hi; k++) {
            dd = eh2_dobj_s(EH2_AW(eh2_huecos(t, k) + 0xB0 + off), (s32)(w & 0xFFFF));
            if (dd == 0) GUEST_CRASH();
            x = EH2_AW(EH2_AW(EH2_AW(dd + 0x8) + 0x8) + 0x64);
            EH2_AW(x) = EH2_AW(x) | EH2_PC(np, 1);
            EH2_AW(x) = EH2_AW(x) & ~EH2_PC(np, 2);
            EH2_AW(x + 0x4) = EH2_PC(np, 3);
            EH2_AW(x + 0x8) = EH2_PC(np, 4);
            EH2_AW(x + 0xC) = EH2_PC(np, 5);
            EH2_AW(x + 0x10) = EH2_PC(np, 6);
        }
        return np + 7;
    }
    case 0x0F: {
        u32* q;

        np = EH2_CMD1(reg, &a, pc);
        v = EH2_PC(np, 2);
        i = (s32)EH2_OPW(a);
        j = (s32)EH2_PC(np, 0);
        q = np + 3;
        if (v & 1) q = EH2_CMD1(reg, &c, q);
        if (v & 2) q = EH2_CMD1(reg, &d, q);
        lo = eh2_rango(t, i, &hi);
        eh2_mats(t, lo, hi, j, (const gu32*)np + 1, v, (const gu32*)c, (const gu32*)d);
        return q;
    }
    case 0x10: {
        u32 bofs;

        np = EH2_CMD1(reg, &a, pc);
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        w = EH2_PC(np, 0);
        n = (s8)(w >> 16);
        j = (s8)(w >> 24);
        bofs = (w >> 8) & 0xFF;
        for (k = lo; k < hi; k++) {
            EH2_AW(eh2_pila(t, k)) = EH2_AW(eh2_pila(t, k)) | 2;
            jj = eh2_rango_hueco(t, k, j, &jhi);
            for (off = (u32)jj * 0xB4; jj < jhi; jj++, off += 0xB4) {
                if (n >= 0) {
                    dd = eh2_dobj_s(EH2_AW(eh2_huecos(t, k) + off + 0xB0), n);
                    if (dd != 0) *DP(u8, EH2_AW(EH2_AW(dd + 0x8) + 0x10) + bofs) = (u8)EH2_PC(np, 0);
                } else {
                    for (dd = EH2_AW(eh2_huecos(t, k) + off + 0xB0); dd != 0; dd = EH2_AW(dd + 0x4)) {
                        *DP(u8, EH2_AW(EH2_AW(dd + 0x8) + 0x10) + bofs) = (u8)EH2_PC(np, 0);
                    }
                }
            }
        }
        return np + 1;
    }
    case 0x11:
    case 0x12: {
        u32 sub = (EH2_PC(pc, 0) >> 16) & 0xFF;

        np = EH2_CMD2(reg, &a, &b, pc);
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        w = EH2_PC(np, 0);
        off = (w >> 16) * 0xB4;
        for (k = lo; k < hi; k++) {
            dd = eh2_dobj_s(EH2_AW(eh2_huecos(t, k) + 0xB0 + off), (s32)(w & 0xFFFF));
            if (dd == 0) GUEST_CRASH();
            if (sub == 0x11) {
                EH2_AW(EH2_AW(EH2_AW(dd + 0x8) + 0x14) + 0x10) = EH2_OPW(b);
            } else {
                EH2_AW(EH2_AW(EH2_AW(EH2_AW(dd + 0x8) + 0x8) + 0x64) + 0x10) = EH2_OPW(b);
            }
        }
        return np + 1;
    }
    case 0x13: {
        u32 jo, x;

        np = EH2_CMD1(reg, &a, pc);
        off = EH2_PC(np, 0) * 0xB4;
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        for (k = lo; k < hi; k++) {
            jo = EH2_AW(eh2_huecos(t, k) + 0xA8 + off);
            if (jo == 0) continue;
            x = EH2_AW(jo + 0x7C);
            if (x != 0) EH2_AW(x + 0x10) = EH2_PC(np, 1);
        }
        return np + 2;
    }
    case 0x15:
        np = EH2_CMD2(reg, &a, &b, pc);
        EH2_OPW(a) = EH2_AW(eh2_pila(t, (s32)EH2_OPW(b)) + 0x4);
        return np;
    case 0x16: {
        u32 jo;

        np = EH2_CMD1(reg, &a, pc);
        off = EH2_PC(np, 0);
        i = (s32)EH2_OPW(a);
        v = EH2_PC(np, 1);
        lo = eh2_rango(t, i, &hi);
        off *= 0xB4;
        for (k = lo; k < hi; k++) {
            jo = EH2_AW(eh2_huecos(t, k) + 0xA8 + off);
            if (jo != 0) HSD_JObjSetFlagsAll(DP(struct HSD_JObj, jo), v);
        }
        return np + 2;
    }
    case 0x17:
        np = EH2_CMD1(reg, &a, pc);
        off = EH2_PC(np, 0);
        i = (s32)EH2_OPW(a);
        v = EH2_PC(np, 1);
        lo = eh2_rango(t, i, &hi);
        off *= 0xB4;
        for (k = lo; k < hi; k++) {
            for (dd = EH2_AW(eh2_huecos(t, k) + 0xB0 + off); dd != 0; dd = EH2_AW(dd + 0x4)) {
                HSD_MObjSetFlags(DP(struct HSD_MObj, EH2_AW(dd + 0x8)), v);
            }
        }
        return np + 2;
    }
    return pc;
}

/* Manejador 0x0C (subopcode en el byte 2 de pc[0]); a = selector de pila (leído antes del operando c), b y c = los
 * otros operandos; huecos = copia (pila +0x4) +0x3C.
 *  00/01/02: en el hueco (valor de b, releído por pila) +0x4 (00), +0x14 (01) = los 3 floats de c, o +0x34 (02) = los
 *            3 floats de c por π/180 (fmuls; frA = la constante); pc = tras c.
 *  03: en cada hueco del selector valor de b (releído por pila; < 0 = todos, hasta el +0x38 del modelo) la palabra +0x0
 *      |= np[0] y &= ~np[1]; np + 2.
 *  04: fn_8010FB5C(matriz +0x74 del hueco np[0], np[1], b) por pila; np + 2.
 *  05: fn_8010F8B8(matriz +0x74 del hueco np[0], np[1], np[2], b) por pila; np + 3. */
u32* fn_800EED54(void* t, void* reg, u32* pc) {
    unsigned int* a = NULL;
    unsigned int* b = NULL;
    unsigned int* c = NULL;
    u32* np;
    u32 sub = (EH2_PC(pc, 0) >> 16) & 0xFF, dst, off;
    s32 k, lo, hi, i, jj, jhi;

    switch (sub) {
    case 0x00:
    case 0x01:
    case 0x02:
        np = EH2_CMD2(reg, &a, &b, pc);
        i = (s32)EH2_OPW(a);
        np = EH2_CMD1(reg, &c, np);
        lo = eh2_rango(t, i, &hi);
        for (k = lo; k < hi; k++) {
            if (sub == 0x02) {
                f32 kd = lbl_8027A04C.v;

                dst = eh2_huecos(t, k) + EH2_OPW(b) * 0xB4 + 0x34;
                DP(gf32, dst)->v = PPC_FMULS(kd, DP(gf32, GA_RAW(c))->v);
                DP(gf32, dst + 0x4)->v = PPC_FMULS(kd, DP(gf32, GA_RAW(c) + 0x4)->v);
                DP(gf32, dst + 0x8)->v = PPC_FMULS(kd, DP(gf32, GA_RAW(c) + 0x8)->v);
            } else {
                dst = eh2_huecos(t, k) + EH2_OPW(b) * 0xB4 + (sub == 0x00 ? 0x4 : 0x14);
                EH2_AW(dst) = EH2_AW(GA_RAW(c));
                EH2_AW(dst + 0x4) = EH2_AW(GA_RAW(c) + 0x4);
                EH2_AW(dst + 0x8) = EH2_AW(GA_RAW(c) + 0x8);
            }
        }
        return np;
    case 0x03:
        np = EH2_CMD2(reg, &a, &b, pc);
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        for (k = lo; k < hi; k++) {
            jj = eh2_rango_hueco(t, k, (s32)EH2_OPW(b), &jhi);
            for (off = (u32)jj * 0xB4; jj < jhi; jj++, off += 0xB4) {
                EH2_AW(eh2_huecos(t, k) + off) = EH2_AW(eh2_huecos(t, k) + off) | EH2_PC(np, 0);
                EH2_AW(eh2_huecos(t, k) + off) = EH2_AW(eh2_huecos(t, k) + off) & ~EH2_PC(np, 1);
            }
        }
        return np + 2;
    case 0x04:
        np = EH2_CMD2(reg, &a, &b, pc);
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        for (k = lo; k < hi; k++) {
            fn_8010FB5C(DP(f32, eh2_huecos(t, k) + EH2_PC(np, 0) * 0xB4 + 0x74), (s32)EH2_PC(np, 1), (f32*)b);
        }
        return np + 2;
    case 0x05:
        np = EH2_CMD2(reg, &a, &b, pc);
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        for (k = lo; k < hi; k++) {
            fn_8010F8B8(DP(f32, eh2_huecos(t, k) + EH2_PC(np, 0) * 0xB4 + 0x74), (s32)EH2_PC(np, 1),
                        (s32)EH2_PC(np, 2), (f32*)b);
        }
        return np + 3;
    }
    return pc;
}


/* RKO (12/10/26 17:23) — T5.62: fn_800EF210, desde el asm: manejador 0x0B de lbl_80212C40 (VM de efectos, EFT_SEQ_Exec en
 * code_800f7a88.c; firma (T, bloque de registros, pc) → pc siguiente, o NULL = esperar, aunque este nunca espera). Como
 * stub devolvía NULL: cada script de efecto que llegaba a un 0x0B se quedaba en él (330 996 llamadas en la ejecución
 * larga de T5.61, casi todas en 0x0B/00 y el resto en 03, 04 y 06). Trabaja sobre los huecos de las copias del modelo
 * de las pilas de T (pila = [T + 0x34 + 4·k], copia = pila +0x4, huecos = copia +0x3C, 0xB4 B por hueco: +0x0 flags,
 * +0x4/+0x14/+0x24 vectores de 4 floats, +0x34 ángulos (radianes), +0x3C, +0x74 matriz 3×4 (+0x80/+0x90/+0xA0 su
 * traslación y +0x90 en 0x1F), +0xA8 JObj, +0xB0 lista de DObj: +0x4 siguiente, +0x14 flags). Mismas convenciones que
 * fn_800F3480 (más arriba): selector de pila del primer operando (i < 0 = todas, de 0 a T+0x54), direcciones en 32
 * bits como el asm, relecturas de todo lo que el asm relee (pila, copia, huecos y palabras del script en cada pila),
 * copias lfs/stfs como palabras, operandos a NULL si su descriptor no escribe. «h» = huecos de la pila k + np[0]·0xB4
 * (np = pc tras los operandos). Resumen por subopcode (np + N = pc devuelto):
 *  00: en los huecos np[0] (selector, < 0 = todos hasta el +0x38 del modelo de la pila) h+0x0 |= np[1], &= ~np[2]; np+3.
 *  01: matriz h+0x74 = identidad; np+1.  02: h+0x74 = copia de la matriz *b; np+1.
 *  03: columna np[1] de h+0x74 = columna np[2] de la matriz *b, o (np[2] < 0) la columna −(np[2]+1) por −1; np+3.
 *  04: columna np[1] de h+0x74 = vector b; np+2.  05: fn_8010FDEC(h+0x74, b) (stub de code_8010a6ac.c); np+1.
 *  06/07/08: h+0x4/+0x14/+0x24 = 4 floats de np[1..4]; 09: h+0x34 = np[1..4]·π/180; np+5.
 *  0A/0B/0C: h+0x4/+0x14/+0x24 = vector b (3 floats); 0D: h+0x34 = b·π/180; np+1.
 *  0E/0F/10: h+0x4/+0x14/+0x24 += np[1..4]; 11: h+0x34 += np[1..4]·π/180 (fmadds); np+5.
 *  12/13/14: h+0x4/+0x14/+0x24 += b (3); 15: h+0x34 += b·π/180; np+1.  16/17: h+0x4/+0x14 ·= *b (4); np+1.
 *  18/19/1A: h+0x4/+0x14/+0x24 = 4 aleatorios en [np[1], np[2]) (HSD_Rand/65536); 1B: h+0x34, en grados → rad; np+3.
 *  1C: h+0x3C = un aleatorio en [np[1], np[2]) grados → rad (fmsubs); np+3.
 *  1D: en los huecos np[0] (selector) y su DObj n-ésimo np[1] (sin signo, releído por hueco; si falta, assert) o todos
 *      (np[1] < 0, decidido una vez), DObj +0x14 |= np[2], &= ~np[3], ^= np[4]; np+5.
 *  1E: h+0x74 = matriz del JObj del hueco np[1] del modelo (+0x110) del personaje T+0x8 (fn_800B7D80) si np[2] = 0;
 *      si no, solo su traslación (fn_800F3364: PSMTXTrans); np+3.
 *  1F: h+0x90 = float +0x174 del personaje T+0x8; np+1.
 *  20: columnas 0-2 de h+0x74 = las de la traspuesta de la matriz de la cámara 0 (+0x54 de fn_8001D71C(0)); np+1.
 *  21: con np[1] = tipo (16 bits altos: 0x40 → +0x4, 0x80 → +0x14, 0x100 → +0x34 por π/180) y bits 0-2 (componente),
 *      h+off+4·bit = *b (siempre el primer float de b); np+2.
 *  22/23: lo mismo sumando *b·(+1 / −1) (fmadds); np+2.
 *  24: lo mismo con un aleatorio en [np[2], np[3]) (0x100: en grados → rad); np+4.
 *  25: h+0x74 += vector b en la columna np[1]; np+2.  26: *a = JObj del hueco *c de la pila *b; np (tras c).
 *  27: h+0x74 (hueco np[0], leído una vez) = las columnas de la traspuesta de la cámara 0 permutadas según np[1]
 *      (0: 1←0 2←1 0←2; 1: 2←0 0←1 1←2; 2: identidad); np+2.
 *  28: columna np[1] >> 16 de h+0x74 = columna np[1] & 0xFFFF de la matriz del hueco *b (fn_8010F870 con +0x114 y
 *      +0x110 del personaje T+0x8); np+2.
 *  29: *a = dirección de la matriz h+0x74 del hueco np[0] de la pila *b; np+1.
 *  2A: traslación de h+0x74 (hueco np[0], una vez) = b + dirección aleatoria (fn_80110274 con dos ángulos aleatorios
 *      entre np[3]..np[4] y np[5]..np[6] grados) · rapidez aleatoria en [np[1], np[2]); np+7.
 *  2B: np[0] = 0: h+0x74 (hueco np[1] >> 16) = giro en x/y/z (np[1] & 0xFFFF = 0/1/2) de *b grados; 1: h+0x74 ·= ese
 *      giro (con otro eje, por la matriz de la pila sin escribir: en C, ceros); np+2.
 *  2C: *b = h+off+4·bit (tipos de 21; 0x100 por 180/π), siempre con la pila inicial del selector (el asm no la
 *      avanza: hi − lo veces la misma); np+4.  Otros: el mismo pc (la VM se queda en él).
 * Los ayudantes de la TU (call_PSMTX*, fn_800F3294…fn_800F3410, fn_800EEBEC) van también aquí; fn_800EEBEC la llama
 * además fn_800EC934 (el bloque de T5.62 de esa función no trae otra copia). Callees sin C del port: fn_8010FDEC
 * (0x0B/05) y PSMTXTranspose (0x0B/20 y 27: la traspuesta queda en ceros; su C, validado, espera en
 * build/t562/ef210/psmtxtranspose.c para port/src/os/mtx.c). La ejecución larga no llega a ninguno de los dos. */
extern const gf32 lbl_8027A088; /* 65536.0 (divisor de HSD_Rand) */
extern const gf32 lbl_8027A0A0; /* -1.0 */
extern const gf32 lbl_8027A0A4; /* 180/π */
u32 HSD_Rand(void);
void PSMTXIdentity(f32* m);
void PSMTXConcat(const f32* a, const f32* b, f32* ab);
void PSMTXTrans(f32* m, f32 x, f32 y, f32 z);
void PSMTXRotTrig(f32* m, char axis, f32 sinA, f32 cosA);
/* vecutil.c */
void dJointSetCharacterNoMotionDirection(gf32* d, gf32* s);
void fn_8007A67C(gf32* d, gf32* a, f32 k);
void fn_8007A6B0(gf32* d, gf32* a, gf32* b);
void fn_8007A7BC(gf32* d, gf32* s);
void fn_8007A7F4(gf32* d, gf32* a, f32 k);
void fn_8007A81C(gf32* d, gf32* a, gf32* b);
/* seq12.c */
u32 fn_800B7D80(void* m, s32 i);
/* code_8010a6ac.c (fn_8010FDEC, sin C del port) */
void fn_80110274(f32* out, s32 a, s32 b);
void fn_8010FDEC(f32* m, f32* v);
/* de este bloque */
void fn_800EEBEC(f32* v, f32* m);
void call_PSMTXConcat(f32* ab, f32* a, f32* b);
void fn_800F3294(f32* m, s32 axis, s32 ang);
void fn_800F32D4(f32* m, s32 i, f32* v);
void fn_800F3310(f32* d, s32 i, f32* s);
void call_PSMTXTranspose(f32* xpose, f32* src);
void fn_800F3364(f32* d, f32* s, f32* v);
void fn_800F33C0(f32* d, s32 i, s32 j, f32* s);
void fn_800F33EC(f32* d, s32 i, f32* v);
void fn_800F3410(f32* v, s32 i, f32* m);
void call_PSMTXCopy(f32* d, f32* s);
void call_PSMTXIdentity(f32* m);
u32* fn_800EF210(void* t, void* reg, u32* pc);

/* palabra i de p (p + 4·i): en 32 bits si p es de consola, como el asm (el índice sale del script); si es un local del
 * host (vectores y matrices en la pila de fn_800EF210, siempre con índices 0-11), aritmética normal */
/* RKO (07/11/26 12:30) — T7.12b (A): «es de consola» = gmem_es_ram (gmem.h), no «cabe en 32 bits»: con base variable la RAM de consola
 * no está en 0x8xxxxxxx y en un host de 32 bits todo cabe en 32 bits */
static gu32* eh3_at(void* p, u32 i) {
    if (gmem_es_ram(p)) return DP(gu32, GADDR(p) + (i << 2));
    return (gu32*)p + (s32)i;
}
#define EH3_W(p, i)  (eh3_at((p), (u32)(i))->v)
#define EH3_F(p, i)  (((gf32*)eh3_at((p), (u32)(i)))->v)
/* palabra/float en la dirección de consola x */
#define EH3_AW(x)    (DP(gu32, (u32)(x))->v)
#define EH3_AF(x)    (DP(gf32, (u32)(x))->v)
/* hueco j de la pila k (huecos + j·0xB4, en 32 bits) */
#define EH3_H(t, k, j) (eh2_huecos((t), (k)) + (u32)(j) * 0xB4)
/* aleatorio de HSD_Rand como float (xoris + la constante 0x4330… + fsubs: con signo) */
#define EH3_RND()    eh_s2f((s32)HSD_Rand())

/* v = traslación de m (m[3], m[7], m[11]) */
void fn_800EEBEC(f32* v, f32* m) {
    EH3_W(v, 0) = EH3_W(m, 3);
    EH3_W(v, 1) = EH3_W(m, 7);
    EH3_W(v, 2) = EH3_W(m, 11);
}

void call_PSMTXConcat(f32* ab, f32* a, f32* b) { PSMTXConcat(a, b, ab); }

/* giro en el eje axis (lo pasa tal cual) por el ángulo ang (0x10000 por vuelta) con la tabla de senos: (ang + 2) >> 2
 * (srawi), seno en k y coseno en k + 0x1000 (& 0x3FFF) */
void fn_800F3294(f32* m, s32 axis, s32 ang) {
    s32 k = (s32)((u32)ang + 2) >> 2;
    u32 tb = lbl_8027703C.v;

    PSMTXRotTrig(m, (char)axis, DP(gf32, tb + (((u32)k & 0x3FFF) << 2))->v,
                 DP(gf32, tb + ((((u32)k + 0x1000) & 0x3FFF) << 2))->v);
}

/* columna i de m += v (fadds m, v) */
void fn_800F32D4(f32* m, s32 i, f32* v) {
    EH3_F(m, i) = PPC_FADDS(EH3_F(m, i), EH3_F(v, 0));
    EH3_F(m, (u32)i + 4) = PPC_FADDS(EH3_F(m, (u32)i + 4), EH3_F(v, 1));
    EH3_F(m, (u32)i + 8) = PPC_FADDS(EH3_F(m, (u32)i + 8), EH3_F(v, 2));
}

/* columna i de d = columna i de s */
void fn_800F3310(f32* d, s32 i, f32* s) {
    EH3_W(d, i) = EH3_W(s, i);
    EH3_W(d, (u32)i + 4) = EH3_W(s, (u32)i + 4);
    EH3_W(d, (u32)i + 8) = EH3_W(s, (u32)i + 8);
}

void call_PSMTXTranspose(f32* xpose, f32* src) { PSMTXTranspose(src, xpose); }

/* d = traslación v (copiando antes s en d si son distintas, aunque PSMTXTrans la pisa entera) */
void fn_800F3364(f32* d, f32* s, f32* v) {
    if (d != s) PSMTXCopy(s, d);
    PSMTXTrans(d, EH3_F(v, 0), EH3_F(v, 1), EH3_F(v, 2));
}

/* columna i de d = columna j de s */
void fn_800F33C0(f32* d, s32 i, s32 j, f32* s) {
    EH3_W(d, i) = EH3_W(s, j);
    EH3_W(d, (u32)i + 4) = EH3_W(s, (u32)j + 4);
    EH3_W(d, (u32)i + 8) = EH3_W(s, (u32)j + 8);
}

/* columna i de d = v */
void fn_800F33EC(f32* d, s32 i, f32* v) {
    EH3_W(d, i) = EH3_W(v, 0);
    EH3_W(d, (u32)i + 4) = EH3_W(v, 1);
    EH3_W(d, (u32)i + 8) = EH3_W(v, 2);
}

/* v = columna i de m */
void fn_800F3410(f32* v, s32 i, f32* m) {
    EH3_W(v, 0) = EH3_W(m, i);
    EH3_W(v, 1) = EH3_W(m, (u32)i + 4);
    EH3_W(v, 2) = EH3_W(m, (u32)i + 8);
}

void call_PSMTXCopy(f32* d, f32* s) { PSMTXCopy(s, d); }

void call_PSMTXIdentity(f32* m) { PSMTXIdentity(m); }

/* desplazamiento en el hueco del tipo de 0x0B/21-24 y 2C (16 bits altos de la palabra); 0 = ninguno */
static u32 eh3_tipo(u32 w) {
    switch ((w >> 16) & 0xFFFF) {
    case 0x40:
        return 0x4;
    case 0x80:
        return 0x14;
    case 0x100:
        return 0x34;
    }
    return 0;
}

u32* fn_800EF210(void* t, void* reg, u32* pc) {
    unsigned int* a = NULL;
    unsigned int* b = NULL;
    unsigned int* c = NULL;
    u32* np;
    u32 sub = (EH2_PC(pc, 0) >> 16) & 0xFF;
    u32 w, off, base, h, x;
    s32 k, lo, hi, jj, jhi, n;
    f32 kd, flo, fhi, df;
    gf32 vv[3] = {{0}, {0}, {0}};
    gf32 mt[12];

    for (n = 0; n < 12; n++) mt[n].v = 0.0f; /* sin PSMTXTranspose (stub) o sin eje en 0x2B/01: ceros (pauta de T5.49) */
    switch (sub) {
    case 0x00:
        np = EH2_CMD1(reg, &a, pc);
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        for (k = lo; k < hi; k++) {
            jj = eh2_rango_hueco(t, k, (s32)EH2_PC(np, 0), &jhi);
            for (off = (u32)jj * 0xB4; jj < jhi; jj++, off += 0xB4) {
                EH3_AW(eh2_huecos(t, k) + off) = EH3_AW(eh2_huecos(t, k) + off) | EH2_PC(np, 1);
                EH3_AW(eh2_huecos(t, k) + off) = EH3_AW(eh2_huecos(t, k) + off) & ~EH2_PC(np, 2);
            }
        }
        return np + 3;
    case 0x01:
        np = EH2_CMD1(reg, &a, pc);
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        for (k = lo; k < hi; k++) call_PSMTXIdentity(DP(f32, EH3_H(t, k, EH2_PC(np, 0)) + 0x74));
        return np + 1;
    case 0x02:
        np = EH2_CMD2(reg, &a, &b, pc);
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        for (k = lo; k < hi; k++) call_PSMTXCopy(DP(f32, EH3_H(t, k, EH2_PC(np, 0)) + 0x74), DP(f32, EH2_OPW(b)));
        return np + 1;
    case 0x03:
        np = EH2_CMD2(reg, &a, &b, pc);
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        for (k = lo; k < hi; k++) {
            n = (s32)EH2_PC(np, 2);
            if (n < 0) {
                fn_800F3410((f32*)vv, (s32)(0u - ((u32)n + 1)), DP(f32, EH2_OPW(b)));
                fn_8007A7F4(vv, vv, lbl_8027A0A0.v);
                fn_800F33EC(DP(f32, EH3_H(t, k, EH2_PC(np, 0)) + 0x74), (s32)EH2_PC(np, 1), (f32*)vv);
            } else {
                fn_800F33C0(DP(f32, EH3_H(t, k, EH2_PC(np, 0)) + 0x74), (s32)EH2_PC(np, 1), n, DP(f32, EH2_OPW(b)));
            }
        }
        return np + 3;
    case 0x04:
        np = EH2_CMD2(reg, &a, &b, pc);
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        for (k = lo; k < hi; k++) {
            fn_800F33EC(DP(f32, EH3_H(t, k, EH2_PC(np, 0)) + 0x74), (s32)EH2_PC(np, 1), (f32*)b);
        }
        return np + 2;
    case 0x05:
        np = EH2_CMD2(reg, &a, &b, pc);
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        for (k = lo; k < hi; k++) fn_8010FDEC(DP(f32, EH3_H(t, k, EH2_PC(np, 0)) + 0x74), (f32*)b);
        return np + 1;
    case 0x06:
    case 0x07:
    case 0x08:
    case 0x09:
        np = EH2_CMD1(reg, &a, pc);
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        if (sub == 0x09) {
            kd = lbl_8027A04C.v;
            for (k = lo; k < hi; k++) {
                h = EH3_H(t, k, EH2_PC(np, 0)) + 0x34;
                for (n = 0; n < 4; n++) EH3_AF(h + 4 * n) = PPC_FMULS(kd, ((gf32*)np)[1 + n].v);
            }
        } else {
            off = sub == 0x06 ? 0x4 : sub == 0x07 ? 0x14 : 0x24;
            for (k = lo; k < hi; k++) fn_8007A7BC(DP(gf32, EH3_H(t, k, EH2_PC(np, 0)) + off), (gf32*)(np + 1));
        }
        return np + 5;
    case 0x0A:
    case 0x0B:
    case 0x0C:
    case 0x0D:
        np = EH2_CMD2(reg, &a, &b, pc);
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        for (k = lo; k < hi; k++) {
            if (sub == 0x0D) {
                kd = lbl_8027A04C.v;
                h = EH3_H(t, k, EH2_PC(np, 0)) + 0x34;
                EH3_AF(h) = PPC_FMULS(kd, EH3_F(b, 0));
                EH3_AF(h + 0x4) = PPC_FMULS(kd, EH3_F(b, 1));
                EH3_AF(h + 0x8) = PPC_FMULS(kd, EH3_F(b, 2));
            } else {
                off = sub == 0x0A ? 0x4 : sub == 0x0B ? 0x14 : 0x24;
                dJointSetCharacterNoMotionDirection(DP(gf32, EH3_H(t, k, EH2_PC(np, 0)) + off), (gf32*)b);
            }
        }
        return np + 1;
    case 0x0E:
    case 0x0F:
    case 0x10:
    case 0x11:
        np = EH2_CMD1(reg, &a, pc);
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        for (k = lo; k < hi; k++) {
            if (sub == 0x11) {
                kd = lbl_8027A04C.v;
                h = EH3_H(t, k, EH2_PC(np, 0)) + 0x34;
                for (n = 0; n < 4; n++) EH3_AF(h + 4 * n) = PPC_FMADDS(kd, ((gf32*)np)[1 + n].v, EH3_AF(h + 4 * n));
            } else {
                gf32* p;

                off = sub == 0x0E ? 0x4 : sub == 0x0F ? 0x14 : 0x24;
                p = DP(gf32, EH3_H(t, k, EH2_PC(np, 0)) + off);
                fn_8007A6B0(p, p, (gf32*)(np + 1));
            }
        }
        return np + 5;
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
        np = EH2_CMD2(reg, &a, &b, pc);
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        for (k = lo; k < hi; k++) {
            if (sub == 0x15) {
                kd = lbl_8027A04C.v;
                h = EH3_H(t, k, EH2_PC(np, 0)) + 0x34;
                for (n = 0; n < 3; n++) EH3_AF(h + 4 * n) = PPC_FMADDS(kd, EH3_F(b, n), EH3_AF(h + 4 * n));
            } else {
                gf32* p;

                off = sub == 0x12 ? 0x4 : sub == 0x13 ? 0x14 : 0x24;
                p = DP(gf32, EH3_H(t, k, EH2_PC(np, 0)) + off);
                fn_8007A81C(p, p, (gf32*)b);
            }
        }
        return np + 1;
    case 0x16:
    case 0x17:
        np = EH2_CMD2(reg, &a, &b, pc);
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        off = sub == 0x16 ? 0x4 : 0x14;
        for (k = lo; k < hi; k++) {
            gf32* p = DP(gf32, EH3_H(t, k, EH2_PC(np, 0)) + off);

            fn_8007A67C(p, p, EH3_F(b, 0));
        }
        return np + 1;
    case 0x18:
    case 0x19:
    case 0x1A:
    case 0x1B:
        np = EH2_CMD1(reg, &a, pc);
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        flo = ((gf32*)np)[1].v;
        fhi = ((gf32*)np)[2].v;
        if (sub == 0x1B) {
            kd = lbl_8027A04C.v;
            flo = PPC_FMULS(kd, flo);
            fhi = PPC_FMULS(kd, fhi);
            off = 0x34;
        } else {
            off = sub == 0x18 ? 0x4 : sub == 0x19 ? 0x14 : 0x24;
        }
        df = PPC_FSUBS(fhi, flo);
        for (k = lo; k < hi; k++) {
            h = EH3_H(t, k, EH2_PC(np, 0)) + off;
            for (n = 0; n < 4; n++) {
                EH3_AF(h + 4 * n) = PPC_FADDS(flo, PPC_FDIVS(PPC_FMULS(df, EH3_RND()), lbl_8027A088.v));
            }
        }
        return np + 3;
    case 0x1C:
        np = EH2_CMD1(reg, &a, pc);
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        kd = lbl_8027A04C.v;
        for (k = lo; k < hi; k++) {
            f32 r;

            flo = PPC_FMULS(kd, ((gf32*)np)[1].v);
            r = EH3_RND();
            df = PPC_FMSUBS(kd, ((gf32*)np)[2].v, flo);
            EH3_AF(EH3_H(t, k, EH2_PC(np, 0)) + 0x3C) = PPC_FADDS(flo, PPC_FDIVS(PPC_FMULS(df, r), lbl_8027A088.v));
        }
        return np + 3;
    case 0x1D: {
        s32 j;

        np = EH2_CMD1(reg, &a, pc);
        j = (s32)EH2_PC(np, 0);
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        if ((s32)EH2_PC(np, 1) >= 0) {
            for (k = lo; k < hi; k++) {
                jj = eh2_rango_hueco(t, k, j, &jhi);
                for (off = (u32)jj * 0xB4; jj < jhi; jj++, off += 0xB4) {
                    x = eh2_dobj_u(EH3_AW(eh2_huecos(t, k) + off + 0xB0), EH2_PC(np, 1));
                    if (x == 0) GUEST_CRASH();
                    EH3_AW(x + 0x14) = EH3_AW(x + 0x14) | EH2_PC(np, 2);
                    EH3_AW(x + 0x14) = EH3_AW(x + 0x14) & ~EH2_PC(np, 3);
                    EH3_AW(x + 0x14) = EH3_AW(x + 0x14) ^ EH2_PC(np, 4);
                }
            }
        } else {
            for (k = lo; k < hi; k++) {
                jj = eh2_rango_hueco(t, k, j, &jhi);
                for (off = (u32)jj * 0xB4; jj < jhi; jj++, off += 0xB4) {
                    for (x = EH3_AW(eh2_huecos(t, k) + off + 0xB0); x != 0; x = EH3_AW(x + 0x4)) {
                        EH3_AW(x + 0x14) = EH3_AW(x + 0x14) | EH2_PC(np, 2);
                        EH3_AW(x + 0x14) = EH3_AW(x + 0x14) & ~EH2_PC(np, 3);
                        EH3_AW(x + 0x14) = EH3_AW(x + 0x14) ^ EH2_PC(np, 4);
                    }
                }
            }
        }
        return np + 5;
    }
    case 0x1E:
        np = EH2_CMD1(reg, &a, pc);
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        if (EH2_PC(np, 2) == 0) {
            for (k = lo; k < hi; k++) {
                x = fn_800B7D80(DP(void, EH3_AW(EH3_AW(GADDR(t) + 0x8) + 0x110)), (s32)EH2_PC(np, 1));
                call_PSMTXCopy(DP(f32, EH3_H(t, k, EH2_PC(np, 0)) + 0x74), DP(f32, x));
            }
        } else {
            x = fn_800B7D80(DP(void, EH3_AW(EH3_AW(GADDR(t) + 0x8) + 0x110)), (s32)EH2_PC(np, 1));
            fn_800EEBEC((f32*)vv, DP(f32, x));
            for (k = lo; k < hi; k++) {
                f32* m = DP(f32, EH3_H(t, k, EH2_PC(np, 0)) + 0x74);

                fn_800F3364(m, m, (f32*)vv);
            }
        }
        return np + 3;
    case 0x1F:
        np = EH2_CMD1(reg, &a, pc);
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        for (k = lo; k < hi; k++) {
            EH3_AW(EH3_H(t, k, EH2_PC(np, 0)) + 0x90) = EH3_AW(EH3_AW(GADDR(t) + 0x8) + 0x174);
        }
        return np + 1;
    case 0x20: {
        void* cm;

        np = EH2_CMD1(reg, &a, pc);
        cm = fn_8001D71C(0);
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        call_PSMTXTranspose((f32*)mt, GP_RAW(f32, GA_RAW(cm) + 0x54));
        for (k = lo; k < hi; k++) {
            for (n = 0; n < 3; n++) fn_800F3310(DP(f32, EH3_H(t, k, EH2_PC(np, 0)) + 0x74), n, (f32*)mt);
        }
        return np + 1;
    }
    case 0x21:
    case 0x22:
    case 0x23: {
        f32 sg = 0.0f;

        np = EH2_CMD2(reg, &a, &b, pc);
        w = EH2_PC(np, 1);
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        if (sub != 0x21) sg = sub == 0x22 ? lbl_8027A068.v : lbl_8027A0A0.v;
        base = eh3_tipo(w);
        if (base == 0) return np + 2;
        for (n = 0; n < 3; n++) {
            if (!(w & (1u << n))) continue;
            for (k = lo; k < hi; k++) {
                h = EH3_H(t, k, EH2_PC(np, 0)) + base + 4 * n;
                if (sub == 0x21) {
                    if (base == 0x34) {
                        EH3_AF(h) = PPC_FMULS(lbl_8027A04C.v, EH3_F(b, 0));
                    } else {
                        EH3_AW(h) = EH3_W(b, 0);
                    }
                } else if (base == 0x34) {
                    EH3_AF(h) = PPC_FMADDS(lbl_8027A04C.v, PPC_FMULS(EH3_F(b, 0), sg), EH3_AF(h));
                } else {
                    EH3_AF(h) = PPC_FMADDS(EH3_F(b, 0), sg, EH3_AF(h));
                }
            }
        }
        return np + 2;
    }
    case 0x24:
        np = EH2_CMD2(reg, &a, &b, pc);
        flo = ((gf32*)np)[2].v;
        fhi = ((gf32*)np)[3].v;
        w = EH2_PC(np, 1);
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        base = eh3_tipo(w);
        if (base == 0) return np + 4;
        if (base == 0x34) {
            kd = lbl_8027A04C.v;
            flo = PPC_FMULS(kd, flo);
            fhi = PPC_FMULS(kd, fhi);
        }
        for (n = 0; n < 3; n++) {
            if (!(w & (1u << n))) continue;
            df = PPC_FSUBS(fhi, flo);
            for (k = lo; k < hi; k++) {
                f32 r = EH3_RND();

                EH3_AF(EH3_H(t, k, EH2_PC(np, 0)) + base + 4 * n) =
                    PPC_FADDS(flo, PPC_FDIVS(PPC_FMULS(df, r), lbl_8027A088.v));
            }
        }
        return np + 4;
    case 0x25:
        np = EH2_CMD2(reg, &a, &b, pc);
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        for (k = lo; k < hi; k++) {
            fn_800F32D4(DP(f32, EH3_H(t, k, EH2_PC(np, 0)) + 0x74), (s32)EH2_PC(np, 1), (f32*)b);
        }
        return np + 2;
    case 0x26:
        np = EH2_CMD2(reg, &a, &b, pc);
        np = EH2_CMD1(reg, &c, np);
        x = EH3_AW(EH3_H(t, (s32)EH2_OPW(b), EH2_OPW(c)) + 0xA8);
        EH2_OPW(a) = x;
        return np;
    case 0x27: {
        void* cm;
        s32 mode;

        np = EH2_CMD1(reg, &a, pc);
        cm = fn_8001D71C(0);
        off = EH2_PC(np, 0) * 0xB4;
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        call_PSMTXTranspose((f32*)mt, GP_RAW(f32, GA_RAW(cm) + 0x54));
        mode = (s32)EH2_PC(np, 1);
        if (mode >= 0 && mode < 3) {
            /* columna destino ← columna origen de la traspuesta, en el orden del asm */
            static const s8 perm[3][6] = {{1, 0, 2, 1, 0, 2}, {2, 0, 0, 1, 1, 2}, {0, 0, 1, 1, 2, 2}};

            for (k = lo; k < hi; k++) {
                for (n = 0; n < 3; n++) {
                    fn_800F33C0(DP(f32, eh2_huecos(t, k) + off + 0x74), perm[mode][2 * n], perm[mode][2 * n + 1],
                                (f32*)mt);
                }
            }
        }
        return np + 2;
    }
    case 0x28: {
        void* m;
        u32 o;

        np = EH2_CMD2(reg, &a, &b, pc);
        w = EH2_PC(np, 1);
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        o = EH3_AW(GADDR(t) + 0x8);
        m = fn_8010F870(DP(void, EH3_AW(o + 0x114)), DP(void, EH3_AW(o + 0x110)), (s32)EH2_OPW(b));
        for (k = lo; k < hi; k++) {
            fn_800F33C0(DP(f32, EH3_H(t, k, EH2_PC(np, 0)) + 0x74), (s32)(w >> 16), (s32)(w & 0xFFFF), (f32*)m);
        }
        return np + 2;
    }
    case 0x29:
        np = EH2_CMD2(reg, &a, &b, pc);
        x = EH3_H(t, (s32)EH2_OPW(b), EH2_PC(np, 0)) + 0x74;
        EH2_OPW(a) = x;
        return np + 1;
    case 0x2A: {
        s32 a0, a1, a2, a3, ia, ib;
        f32 sp;

        np = EH2_CMD2(reg, &a, &b, pc);
        kd = lbl_8027A048.v;
        a0 = PPC_FCTIWZ(PPC_FMULS(kd, ((gf32*)np)[3].v));
        a1 = PPC_FCTIWZ(PPC_FMULS(kd, ((gf32*)np)[4].v));
        a2 = PPC_FCTIWZ(PPC_FMULS(kd, ((gf32*)np)[5].v));
        a3 = PPC_FCTIWZ(PPC_FMULS(kd, ((gf32*)np)[6].v));
        n = (s32)EH2_OPW(a);
        off = EH2_PC(np, 0) * 0xB4;
        lo = eh2_rango(t, n, &hi);
        for (k = lo; k < hi; k++) {
            sp = ((gf32*)np)[1].v;
            df = EH3_RND();
            sp = PPC_FADDS(sp, PPC_FDIVS(PPC_FMULS(PPC_FSUBS(((gf32*)np)[2].v, sp), df), lbl_8027A088.v));
            /* (mullw + srawi/addze: división con signo por 65536 hacia cero) */
            ia = (s32)((u32)a0 + (u32)((s32)(((u32)a1 - (u32)a0) * (HSD_Rand() & 0xFFFF)) / 0x10000));
            ib = (s32)((u32)a2 + (u32)((s32)(((u32)a3 - (u32)a2) * (HSD_Rand() & 0xFFFF)) / 0x10000));
            fn_80110274((f32*)vv, ia, ib);
            EH3_AF(eh2_huecos(t, k) + off + 0x80) = PPC_FMADDS(vv[0].v, sp, EH3_F(b, 0));
            EH3_AF(eh2_huecos(t, k) + off + 0x90) = PPC_FMADDS(vv[1].v, sp, EH3_F(b, 1));
            EH3_AF(eh2_huecos(t, k) + off + 0xA0) = PPC_FMADDS(vv[2].v, sp, EH3_F(b, 2));
        }
        return np + 7;
    }
    case 0x2B: {
        s32 mode, ax;
        f32* m;

        np = EH2_CMD2(reg, &a, &b, pc);
        w = EH2_PC(np, 1);
        ax = (s32)(w & 0xFFFF);
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        mode = (s32)EH2_PC(np, 0);
        if (mode != 0 && mode != 1) return np + 2;
        off = (w >> 16) * 0xB4;
        for (k = lo; k < hi; k++) {
            m = DP(f32, eh2_huecos(t, k) + off + 0x74);
            if (ax >= 0 && ax < 3) {
                fn_800F3294(mode == 0 ? m : (f32*)mt, 0x58 + ax,
                            PPC_FCTIWZ(PPC_FMULS(lbl_8027A048.v, EH3_F(b, 0))));
            }
            if (mode == 1) call_PSMTXConcat(m, m, (f32*)mt);
        }
        return np + 2;
    }
    case 0x2C:
        np = EH2_CMD2(reg, &a, &b, pc);
        w = EH2_PC(np, 1);
        lo = eh2_rango(t, (s32)EH2_OPW(a), &hi);
        base = eh3_tipo(w);
        if (base == 0) return np + 4;
        /* el asm no avanza la pila en este bucle (lwzx con el índice inicial fijo): hi − lo veces la pila lo */
        for (n = 0; n < 3; n++) {
            if (!(w & (1u << n))) continue;
            for (k = lo; k < hi; k++) {
                h = EH3_H(t, lo, EH2_PC(np, 0)) + base + 4 * n;
                if (base == 0x34) {
                    EH3_F(b, 0) = PPC_FMULS(lbl_8027A0A4.v, EH3_AF(h));
                } else {
                    EH3_W(b, 0) = EH3_AW(h);
                }
            }
        }
        return np + 4;
    }
    return pc;
}

/* RKO (12/10/26 17:43) — T5.62: fn_800E8808, desde el asm: manejador de lbl_80212BB0 (0x2A/01 de la VM principal,
 * seq12.c), que la ejecución larga con fn_800EF210 en C alcanza ahora (201 llamadas como stub: devolvía NULL y el 0x2A/01
 * se repetía). Con x = 0, 1, 3 o 4, fn_800E7600(a, b, x, pc, descriptor) con el descriptor en la base del script (+0x5C
 * del bloque de registros del hilo 0, seq +0x14) + pc[4], pc[5], pc[6] o pc[7], y sigue en pc + 5, 6, 7 u 8. Con x = 2 u
 * otro valor (comparación con signo) no llama a nada y el asm devuelve pc + 4·r30 con el r30 del llamante (el pc del
 * opcode 0x2A: basura); en C, el mismo pc (pauta de T5.49). El resultado de fn_800E7600 (más abajo) no se usa. */
void* fn_800E7600(void* chr, void* mdl, s32 x, u32* pc, void* desc);
unsigned int* fn_800E8808(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc);

unsigned int* fn_800E8808(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc) {
    s32 k;

    switch ((s32)x) {
    case 0:
        k = 4;
        break;
    case 1:
        k = 5;
        break;
    case 3:
        k = 6;
        break;
    case 4:
        k = 7;
        break;
    default:
        return pc;
    }
    fn_800E7600(DP(void, a), DP(void, b), (s32)x, (u32*)pc,
                DP(void, E_U32(DP(u8, E_U32(seq, 0x14)), 0x5C) + ((gu32*)pc)[k].v));
    return pc + k + 1;
}

/* RKO (12/10/26 17:52) — T5.62: fn_800E7600, desde el asm: el creador de efectos al que llama fn_800E8808 (0x2A/01).
 * chr = personaje (mdl = 0 → su +0x110), p = palabras del script tras el 0x2A, d = descriptor. Cada efecto o sale de
 * fn_80149B60(chr, d+0x0) (del hueco tras code_80148418.c; con C desde T5.64 en code_8014849c.c; NULL → devuelve NULL)
 * y acaba con la cola común eh4_cola (+0x40 = d+0x0 | marcas, fichero chr/cmn/1001, ángulos d+0x4/+0x8/+0x3C en grados →
 * 0x10000 por vuelta con fctiwz, u16 y palabras del descriptor y +0x70/+0x74 = d+0x30/+0x34 · 0.1 en doble). Por x:
 *  0/4: +0x7C/+0x80 = matriz de los huecos p[0] y p[1] (x = 4: p[4]) (fn_80114B0C con el +0x114 de chr y, si da 0,
 *       fn_80114AE4), giro fn_80110214(o+0x1C, 0x8000 − p[2], p[3] + 0x4000) (x = 4: p[5]/p[6]; con el bit 2 de +0x0
 *       del +0x114, p[3] → 0x10000 − p[3]); x = 4 además +0x10…+0x18 = p[1..3] · 0.1.
 *  1: p[1] efectos en corona alrededor de la traslación de la matriz del hueco p[0] (sin alternativa): radio aleatorio
 *     en [p[3], p[4]) · 0.1 (fmul/fmadd en doble), ángulo += 0x10000 / p[1] (divw), y = 0 (lbl_8027A038), y
 *     fn_80110274(o+0x34, p[2] en grados, 0x18000 − ángulo).
 *  2: lo mismo con p[3] efectos alrededor del punto p[0..2] (y = p[1]), radio en [p[5], p[6]) y p[4] en grados.
 *  3: +0x28…+0x3C = p[0..5].
 * Las marcas de +0x40 son 0x1000 (0 y 4) o 0x181000 (1-3). Con x fuera de 0-4, o con 0 efectos en 1/2, el asm devuelve
 * r31 sin escribir (basura del llamante); en C, NULL (pauta de T5.49). */
#include "guest/ppcint.h"
extern const gf64 lbl_8027A020; /* 0.1 (doble) */
extern const gf32 lbl_8027A030; /* 65536/360 */
extern const gf32 lbl_8027A034; /* 65536.0 */
extern const gf32 lbl_8027A038; /* 0.0 */
void* fn_80149B60(void* chr, u32 kind);
void* fn_80114AE4(void* mp, s32 i);
void fn_80110214(f32* out, s32 a, s32 b);

/* cola común de los efectos de fn_800E7600, en el orden de escritura del asm */
static void eh4_cola(u8* o, u8* d, u32 marcas) {
    E_U32(o, 0x40) = E_U32(d, 0x0) | marcas;
    E_U32(o, 0x48) = GADDR(fn_800710B0(lbl_802029B0, 0));
    E_U32(o, 0x4C) = E_U32(d, 0xC);
    E_U32(o, 0x50) = E_U32(d, 0x10);
    E_U32(o, 0x84) = (u32)PPC_FCTIWZ(PPC_FMULS(lbl_8027A030.v, EH_F32(d, 0x4)));
    E_U32(o, 0x88) = (u32)PPC_FCTIWZ(PPC_FMULS(lbl_8027A030.v, EH_F32(d, 0x8)));
    E_U32(o, 0x8C) = (u32)PPC_FCTIWZ(PPC_FMULS(lbl_8027A030.v, EH_F32(d, 0x3C)));
    EH_U16(o, 0x5A) = (u16)E_U32(d, 0x44);
    EH_U16(o, 0x5C) = (u16)E_U32(d, 0x14);
    EH_U16(o, 0x62) = (u16)E_U32(d, 0x18);
    EH_U16(o, 0x64) = (u16)E_U32(d, 0x1C);
    EH_U16(o, 0x60) = (u16)E_U32(d, 0x20);
    EH_U16(o, 0x5E) = (u16)E_U32(d, 0x2C);
    E_U32(o, 0x90) = E_U32(d, 0x38);
    EH_U16(o, 0x68) = (u16)E_U32(d, 0x24);
    E_U32(o, 0x6C) = E_U32(d, 0x28);
    E_U32(o, 0x78) = E_U32(d, 0x40);
    EH_F32(o, 0x70) = PPC_FRSP(lbl_8027A020.v * (f64)EH_F32(d, 0x30));
    EH_F32(o, 0x74) = PPC_FRSP(lbl_8027A020.v * (f64)EH_F32(d, 0x34));
}

/* matriz del hueco i del personaje en +off del efecto: fn_80114B0C con su +0x114 y, si da 0, la del modelo (en crudo) */
static void eh4_hueco(u8* o, u32 off, u8* c, u32 m, s32 i) {
    E_U32(o, off) = GA_RAW(fn_80114B0C(DP(void, E_U32(c, 0x114)), DP(void, m), i, -1));
    if (E_U32(o, off) == 0) E_U32(o, off) = GA_RAW(fn_80114AE4(DP(void, m), i));
}

void* fn_800E7600(void* chr, void* mdl, s32 x, u32* pc, void* desc) {
    u8* c = (u8*)chr;
    u8* d = (u8*)desc;
    gu32* p = (gu32*)pc;
    u8* o = NULL;
    u32 m = GADDR(mdl), tb;
    s32 i, n, step, ang, k, a2;
    u32 wy;
    f32 lo, rnd, rad, vx, vz, cs, sn;
    f64 rd;

    if (m == 0) m = E_U32(c, 0x110);
    switch (x) {
    case 0:
    case 4:
        o = DP(u8, GADDR(fn_80149B60(chr, E_U32(d, 0x0))));
        if (o == NULL) return NULL;
        eh4_hueco(o, 0x7C, c, m, (s32)p[0].v);
        eh4_hueco(o, 0x80, c, m, (s32)p[x == 0 ? 1 : 4].v);
        a2 = (s32)p[x == 0 ? 3 : 6].v;
        if (E_U32(DP(u8, E_U32(c, 0x114)), 0x0) & 4) a2 = (s32)((u32)a2 + ((0x8000u - (u32)a2) << 1));
        fn_80110214((f32*)(o + 0x1C), (s32)(0x8000u - p[x == 0 ? 2 : 5].v), (s32)((u32)a2 + 0x4000));
        eh4_cola(o, d, 0x1000);
        if (x == 4) {
            f32 x0 = PPC_FRSP(lbl_8027A020.v * (f64)((gf32*)p)[1].v);
            f32 x1 = PPC_FRSP(lbl_8027A020.v * (f64)((gf32*)p)[2].v);
            f32 x2 = PPC_FRSP(lbl_8027A020.v * (f64)((gf32*)p)[3].v);

            EH_F32(o, 0x10) = x0;
            EH_F32(o, 0x14) = x1;
            EH_F32(o, 0x18) = x2;
        }
        return o;
    case 1:
    case 2:
        n = (s32)p[x == 1 ? 1 : 3].v;
        step = PPC_DIVW(0x10000, n);
        o = NULL;
        for (i = 0, ang = 0; i < n; i++) {
            o = DP(u8, GADDR(fn_80149B60(chr, E_U32(d, 0x0))));
            if (o == NULL) return NULL;
            if (x == 1) {
                u32 mt;

                E_U32(o, 0x7C) = GA_RAW(fn_80114B0C(DP(void, E_U32(c, 0x114)), DP(void, m), (s32)p[0].v, -1));
                mt = E_U32(o, 0x7C);
                lo = ((gf32*)p)[3].v;
                vx = DP(gf32, mt + 0xC)->v;
                vz = DP(gf32, mt + 0x2C)->v;
                wy = ((const gu32*)&lbl_8027A038)->v;
                rnd = eh_s2f((s32)HSD_Rand());
                rad = PPC_FSUBS(((gf32*)p)[4].v, lo);
            } else {
                vx = ((gf32*)p)[0].v;
                wy = p[1].v; /* el y se copia como palabra (lfs/stfs por la pila) */
                vz = ((gf32*)p)[2].v;
                lo = ((gf32*)p)[5].v;
                rnd = eh_s2f((s32)HSD_Rand());
                rad = PPC_FSUBS(((gf32*)p)[6].v, lo);
            }
            k = (s32)((u32)ang + 2) >> 2;
            tb = lbl_8027703C.v;
            cs = DP(gf32, tb + ((((u32)k + 0x1000) & 0x3FFF) << 2))->v;
            sn = DP(gf32, tb + (((u32)k & 0x3FFF) << 2))->v;
            rad = PPC_FADDS(lo, PPC_FDIVS(PPC_FMULS(rad, rnd), lbl_8027A034.v));
            rd = lbl_8027A020.v * (f64)rad;
            EH_F32(o, 0x28) = PPC_FRSP(PPC_FMADD(rd, cs, vx));
            E_U32(o, 0x2C) = wy;
            EH_F32(o, 0x30) = PPC_FRSP(PPC_FMADD(rd, sn, vz));
            fn_80110274((f32*)(o + 0x34), PPC_FCTIWZ(PPC_FMULS(lbl_8027A030.v, ((gf32*)p)[x == 1 ? 2 : 4].v)),
                        (s32)(0x18000u - (u32)ang));
            eh4_cola(o, d, 0x181000);
            ang = (s32)((u32)ang + (u32)step);
        }
        return o;
    case 3:
        o = DP(u8, GADDR(fn_80149B60(chr, E_U32(d, 0x0))));
        if (o == NULL) return NULL;
        for (i = 0; i < 6; i++) E_U32(o, 0x28 + 4 * i) = p[i].v;
        eh4_cola(o, d, 0x181000);
        return o;
    }
    return NULL;
}

/* RKO (12/10/26 19:50) — T5.62: fn_800E84A0, desde el asm: manejador 8 de lbl_80212BB0 (0x2A/01 de la VM principal,
 * seq12.c), al que llega la ejecución larga en cuanto fn_800E8808 deja de quedarse en su 0x2A/01 (170 llamadas como
 * stub, que devolvía NULL). Descriptor en la base del script (+0x5C del registro del hilo 0, seq +0x14) + pc[0], leído
 * antes de mirar x. x = 0: fn_800E6EAC(a, b, descriptor) y sigue en pc + 1; x = 1: además, si da efecto, +0x3C/+0x3E
 * (u16) y +0x44 = pc[1..3], y sigue en pc + 4; otro x (comparación con signo): nada y sigue en pc. */
unsigned int* fn_800E84A0(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc);

unsigned int* fn_800E84A0(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc) {
    u32 s = E_U32(DP(u8, E_U32(seq, 0x14)), 0x5C);
    u8* o;

    s += ((gu32*)pc)[0].v;
    if ((s32)x == 1) {
        o = DP(u8, GADDR(fn_800E6EAC(DP(void, a), DP(void, b), DP(void, s))));
        if (o != NULL) {
            ((gu16*)(o + 0x3C))->v = (u16)((gu32*)pc)[1].v;
            ((gu16*)(o + 0x3E))->v = (u16)((gu32*)pc)[2].v;
            E_U32(o, 0x44) = ((gu32*)pc)[3].v;
        }
        return pc + 4;
    }
    if ((s32)x == 0) {
        fn_800E6EAC(DP(void, a), DP(void, b), DP(void, s));
        return pc + 1;
    }
    return pc;
}

/* RKO (12/10/26 17:24) — T5.62 (e9594): fn_800E9594 y fn_800EC934, desde el asm: manejadores 0x11 y 0x0D de
 * lbl_80212C40 (VM de efectos de EFT_SEQ_Exec, code_800f7a88.c), con la firma y las convenciones de fn_800EA538 (T5.61:
 * operandos de EFT_REG_CMD1/CMD2 que empiezan en NULL, copias lfs/stfs como palabras, int → float con eh_s2f/eh_u2f,
 * ppcfp.h con el NaN de frA). Como stub, fn_800E9594 era el tercero más llamado de la frontera (105 322 llamadas en la
 * ejecución larga de T5.61): cada script de efecto que llegaba a un 0x11 se quedaba esperando en él para siempre.
 * Con ellas van los ayudantes de la TU que usa fn_800EC934 (fn_800EEBC0-fn_800EED30 menos fn_800EEBEC, que va en el
 * bloque de fn_800EF210 de T5.62 con la firma (f32* v, f32* m); fn_800EEC18/fn_800EED0C los llaman también
 * code_80115dbc.c, code_80124ec4.c y code_80129894.c).
 * Nodos de animación de fn_800EC934 (0x0D):
 *  - Pool lbl_80277380: puntero a la cabeza de una lista libre de bloques (+0x0 siguiente libre). fn_800EED30 saca uno y
 *    devuelve bloque + 4 (el nodo n); fn_800EEC08 lo devuelve (escribe en n − 4).
 *  - Lista doble de T con centinela en T+0x58 (+0x0 dato: 1 en el centinela; +0x4 siguiente; +0x8 anterior):
 *    fn_800EED0C engancha al final (T+0x60 = último) el enlace n + 4 con dato n; fn_800EEC18 desengancha.
 *  - Nodo n: +0x0 u16 tipo y desde +0x10 los datos de cada tipo (incremento por frame, destino, frames):
 *    0 vector (+0x10 incremento, +0x1C destino, +0x20 frames); 1 entero (+0x10, +0x14, +0x18); 2 float (ídem);
 *    3/4 pareja de palabras/floats (+0x10/+0x14, +0x18 destino, +0x1C frames); 5 ángulos (+0x10 y +0x1C vectores, +0x28
 *    destino, +0x2C frames); 6 color (+0x10 actual, +0x20 incremento, +0x30 destino, +0x34 frames); 7 órbita y 8/9
 *    dirección aleatoria (+0x28/+0x2C, +0x40/+0x44 en el 9). Los huecos son los del modelo de la copia de cada pila
 *    (T+0x34+4·i → +0x4 → +0x3C, 0xB4 B); su lista de +0xB0 lleva en +0x8 → +0xC el material (+0x4 color, +0xC float).
 *  - El resultado (último nodo creado) va a +0x6C del bloque de registros; si el bucle no crea ninguno, el asm guarda lo
 *    que hubiera en el registro no volátil del llamante (en C, NULL: pauta de T5.49). Lo mismo con el hueco destino de
 *    0x07/0x08/0x12 cuando no hay flag 0x40/0x80/0x100 (en C, 0 y el del nodo anterior).
 * Callees que en T5.61 eran stubs: fn_800E42F0 (code_800d9434.c, 0x11/20; la porta T5.62 en ese fichero),
 * fn_801102D4 y fn_8010FDEC (code_8010a6ac.c, 0x0D/13-15; bloque validado en build/t562/e9594/bloque_8010a6ac.c). */
#include "guest/ppcint.h"

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Warray-bounds"   /* cadenas DP() que pueden ser NULL: falso positivo (T5.32) */

extern const gf32 lbl_8027A04C;   /* π/180 */
extern const gf32 lbl_8027A088;   /* 65536.0 */
extern const gf64 lbl_8027A090;   /* 360.0 (doble) */
extern const gf64 lbl_8027A098;   /* 65536.0 (doble) */
extern gu32 lbl_80277380;         /* pool de nodos de animación (puntero a la cabeza de su lista libre) */
extern gu32 lbl_802773E8;         /* máscara de 0x11/13 */
extern u8 lbl_80203460[];         /* .rodata: 8 entradas de 4 floats (mínimo, base, máximo, cuarto valor) de 0x11/1E */
extern u8 lbl_802034E0[];         /* .rodata: ídem para 0x11/1F */

u32 HSD_Rand(void);
s32 MATH_atan2(f32 y, f32 x);
s32 sound_queue_add(s32 id, s32 snd, s32 vol, s32 delay, s32 extra);
s32 get_disable_water(void);
void fn_8007A638(gf32* d, gf32* a, gf32* b);
void fn_8007A788(gf32* d, gf32* a, gf32* b);
void fn_8007A7F4(gf32* d, gf32* a, f32 k);
void dJointSetCharacterNoMotionDirection(gf32* d, gf32* s);
void fn_80021C8C(void* dst, void* src);
void PSMTXMultVecSR(const f32* m, const void* src, void* dst);
/* sin C del port: code_800d9434.c y code_8010a6ac.c */
s32 fn_800E42F0(void* c);
void fn_8010FDEC(f32* m, f32* v);
void fn_801102D4(f32* out, f32 a, f32 b);
/* del bloque de fn_800EF210 (T5.62): v = traslación (m[3], m[7], m[11]) de la matriz 3×4 m */
void fn_800EEBEC(f32* v, f32* m);
/* funciones de este bloque */
void fn_800EEBC0(gf32* d, gf32* s);
void fn_800EEC08(void* pool, void* p);
void fn_800EEC18(void* n);
void fn_800EEC2C(gf32* d, gf32* s, f32 x);
void fn_800EEC5C(gf32* d, gf32* s, f32 x);
void fn_800EEC98(gf32* d, u8* s);
void fn_800EED0C(void* data, void* node, void* list);
void* fn_800EED30(void* pool);
u32* fn_800E9594(void* t, void* reg, u32* pc);
u32* fn_800EC934(void* t, void* reg, u32* pc);

/* palabra / float en una dirección de consola u32 (comprobando la ventana) */
#define E95_W(x)   (DP(gu32, (u32)(x))->v)
#define E95_F(x)   (DP(gf32, (u32)(x))->v)
/* entrada k de la tabla de senos (0x4000 por vuelta; el coseno es k + 0x1000) */
#define E95_TAB(k) (DP(gf32, lbl_8027703C.v + (((u32)(k) & 0x3FFF) << 2))->v)
/* bloque libre del pool (nodo n = bloque + 4) o NULL; enganchar n (enlace n + 4) al final de la lista de T (+0x58) */
#define EC9_POP()      ((u8*)fn_800EED30(DP(void, lbl_80277380.v)))
#define EC9_LINK(t, n) fn_800EED0C((n), (n) + 4, (u8*)(t) + 0x58)
/* base de los huecos (0xB4 B) del modelo de la copia de la pila i de T */
#define EC9_HUE(t, i)  E_U32(EH_COPY(t, i), 0x3C)

/* ángulo de 16 bits (fctiwz) → índice de la tabla de senos: (a + 2) >> 2 (addi + srawi) */
static inline s32 e95_idx(s32 an) { return (s32)((u32)an + 2u) >> 2; }

/* RKO (12/10/26 17:24) — T5.62 (e9594): ayudantes de fn_800EC934 */
/* d = s · π/180 (fmuls con la constante como frA) */
void fn_800EEBC0(gf32* d, gf32* s) {
    d[0].v = PPC_FMULS(lbl_8027A04C.v, s[0].v);
    d[1].v = PPC_FMULS(lbl_8027A04C.v, s[1].v);
    d[2].v = PPC_FMULS(lbl_8027A04C.v, s[2].v);
}

/* devolver al pool el bloque del nodo p (p − 4, en u32 como el stwu): su +0x0 = la cabeza (leída antes), cabeza = él */
void fn_800EEC08(void* pool, void* p) {
    u32 h = E_U32(pool, 0x0);
    u32 q = GADDR(p) - 4;

    E_U32(DP(u8, q), 0x0) = h;
    E_U32(pool, 0x0) = q;
}

/* desenganchar el enlace n de su lista doble: (n+0x4)->+0x8 = n+0x8 y (n+0x8)->+0x4 = n+0x4 (n no cambia) */
void fn_800EEC18(void* n) {
    u32 x = E_U32(n, 0x4);
    u32 y = E_U32(n, 0x8);

    E_U32(DP(u8, x), 0x8) = y;
    E_U32(DP(u8, y), 0x4) = x;
}

/* d = s · (1 / x) (3 floats; fdivs 1.0 / x y fmuls con s como frA) */
void fn_800EEC2C(gf32* d, gf32* s, f32 x) {
    f32 k = PPC_FDIVS(lbl_8027A068.v, x);

    d[0].v = PPC_FMULS(s[0].v, k);
    d[1].v = PPC_FMULS(s[1].v, k);
    d[2].v = PPC_FMULS(s[2].v, k);
}

/* lo mismo con 4 floats */
void fn_800EEC5C(gf32* d, gf32* s, f32 x) {
    f32 k = PPC_FDIVS(lbl_8027A068.v, x);

    d[0].v = PPC_FMULS(s[0].v, k);
    d[1].v = PPC_FMULS(s[1].v, k);
    d[2].v = PPC_FMULS(s[2].v, k);
    d[3].v = PPC_FMULS(s[3].v, k);
}

/* d = los 4 bytes de s como floats (sin signo; cada byte se lee tras escribir el float anterior) */
void fn_800EEC98(gf32* d, u8* s) {
    d[0].v = eh_u2f(s[0]);
    d[1].v = eh_u2f(s[1]);
    d[2].v = eh_u2f(s[2]);
    d[3].v = eh_u2f(s[3]);
}

/* enganchar el enlace node (con su dato) al final de la lista doble con centinela list: el último (+0x8 de list) apunta
 * a node, node = {dato, list, último releído} y list+0x8 = node */
void fn_800EED0C(void* data, void* node, void* list) {
    u8* l = (u8*)list;
    u8* n = (u8*)node;

    E_U32(DP(u8, E_U32(l, 0x8)), 0x4) = GADDR(n);
    E_U32(n, 0x0) = GADDR(data);
    E_U32(n, 0x4) = GADDR(l);
    E_U32(n, 0x8) = E_U32(l, 0x8);
    E_U32(l, 0x8) = GADDR(n);
}

/* sacar un bloque de la lista libre *pool: NULL si está vacía; si no, *pool = su siguiente y se devuelve bloque + 4 */
void* fn_800EED30(void* pool) {
    u32 p = E_U32(pool, 0x0);

    if (p == 0) return NULL;
    E_U32(pool, 0x0) = E_U32(DP(u8, p), 0x0);
    return DP(void, p + 4);
}

/* Manejador 0x11 de la VM de efectos (33 subopcodes, 0x00-0x20; 0x03, 0x14-0x1D y los de fuera de la tabla devuelven el
 * mismo pc). a, b, c… = operandos; *x = su valor; ang16 = ángulo de 16 bits (0x10000 por vuelta).
 *  00/01 interpolar a fracción (*b − 1) / *c los materiales de los huecos de la pila *a: +0x8 → +0x3C (original) y +0x4 →
 *     +0x3C (copia), listas de +0xB0 a la par (+0x4 siguiente; +0x8 → +0xC material). 00: los 4 bytes de color (+0x4…
 *     +0x7; fctiwz, byte bajo); 01: el float de +0xC. Antes, bit 1 en +0x0 de la pila. El nº de huecos (+0x38 del
 *     original) y la pila se releen en cada vuelta.
 *  02 a = (360/65536)·((*d << 4) − 0x4000, ángulo del personaje *b: con el bit 4 de +0x114→+0x0, −(+0x1B0 + (*c << 4)),
 *     si no, (*c << 4) − +0x1B0; 0).
 *  04 a = b + (d girado en y por el ángulo de *c grados). 05/06 ángulo horizontal (fn_80042254, con el espejo del bit 4) /
 *     vertical (fn_800421C4 − 0x4000) en grados entre los huecos *c y *d del personaje *b (fn_80114B0C sin alternativa),
 *     relativo a *e. 07 +0x14 (u16) = *b en las familias (lbl_80277830) con el +0x1C de *a.
 *  08/09 grados → radianes (vector / escalar). 0A ang16 → radianes. 0B a = *d · (sen *b · sen *c, −cos *c, cos *b · sen *c)
 *     (grados). 0C *a = fn_80114B0C(*b, +0x3C de *b, *c, *d). 0D a = las 3 palabras de *b. 0E *a = la palabra de *b.
 *  0F a = b + (e girado por el ángulo relativo *d del personaje *c). 10 a = b + e girado por *c (horizontal) y *d.
 *  11 sound_queue_add(0x300, pc[1], 0x7F00, 0, 0). 12 r26 = +0x6C = get_disable_water(). 13 lbl_802773E8 |= pc[1] y
 *     luego &= ~pc[2]. 1E/1F con la entrada *a de lbl_80203460/lbl_802034E0: *b = mínimo, *c = base + (máximo − base) ·
 *     azar/65536 con signo al azar, *d = el cuarto float (palabra). 20 r26 = +0x6C = fn_800E42F0(*a). */
u32* fn_800E9594(void* t, void* reg, u32* pc) {
    u8* r = (u8*)reg;
    u32 sub = (EH_PCW(pc, 0) >> 16) & 0xFF;
    unsigned int *a = NULL, *b = NULL, *c = NULL, *d = NULL, *e = NULL;
    u8 *o, *ap, *m;
    u32 v, ix, j, p, q;
    s32 i, k, k1, k2, an;
    f32 kf, x, y, z, b0, b1, b2, d0, d1, d2, sn, cs;
    gf32 vv[3];

    switch (sub) {
    case 0x00:
    case 0x01:
        pc = EH_CMD2(reg, &a, &b, pc);
        pc = EH_CMD1(reg, &c, pc);
        kf = PPC_FDIVS(eh_s2f((s32)(EH_OPW(b) - 1)), eh_s2f((s32)EH_OPW(c)));
        E_U32(EH_STK(t, EH_OPW(a)), 0x0) |= 1;
        for (i = 0, j = 0;; i++, j += 0xB4) {
            ix = EH_OPW(a);
            if (i >= (s32)E_U32(DP(u8, E_U32(EH_STK(t, ix), 0x8)), 0x38)) break;
            p = E95_W(E_U32(DP(u8, E_U32(EH_STK(t, ix), 0x8)), 0x3C) + j + 0xB0);
            q = E95_W(E_U32(DP(u8, E_U32(EH_STK(t, ix), 0x4)), 0x3C) + j + 0xB0);
            for (; p != 0; p = E_U32(DP(u8, p), 0x4), q = E_U32(DP(u8, q), 0x4)) {
                if (sub == 0x00) {
                    for (k = 4; k < 8; k++) {
                        u8* sc = DP(u8, E_U32(DP(u8, E_U32(DP(u8, p), 0x8)), 0xC));
                        u8* dc = DP(u8, E_U32(DP(u8, E_U32(DP(u8, q), 0x8)), 0xC));

                        dc[k] = (u8)PPC_FCTIWZ(PPC_FMULS(kf, eh_u2f(sc[k])));
                    }
                } else {
                    u8* sc = DP(u8, E_U32(DP(u8, E_U32(DP(u8, p), 0x8)), 0xC));
                    u8* dc = DP(u8, E_U32(DP(u8, E_U32(DP(u8, q), 0x8)), 0xC));

                    EH_F32(dc, 0xC) = PPC_FMULS(kf, EH_F32(sc, 0xC));
                }
            }
        }
        break;
    case 0x02:
        pc = EH_CMD2(reg, &a, &b, pc);
        pc = EH_CMD1(reg, &c, pc);
        pc = EH_CMD1(reg, &d, pc);
        o = EH_OBJ(b);
        v = EH_OPW(c) << 4;
        ix = EH_OPW(d);
        if (E_U32(DP(u8, E_U32(o, 0x114)), 0x0) & 4) {
            an = (s32)(0u - (E_U32(o, 0x1B0) + v));
        } else {
            an = (s32)(v - E_U32(o, 0x1B0));
        }
        x = PPC_FMULS(lbl_8027A040.v, eh_s2f((s32)((ix << 4) - 0x4000)));
        y = PPC_FMULS(lbl_8027A040.v, eh_s2f(an));
        EH_OPFO(a, 0x0) = x;
        EH_OPFO(a, 0x4) = y;
        EH_OPFO(a, 0x8) = lbl_8027A044.v;
        break;
    case 0x04:
        pc = EH_CMD2(reg, &a, &b, pc);
        pc = EH_CMD1(reg, &c, pc);
        pc = EH_CMD1(reg, &d, pc);
        an = PPC_FCTIWZ(PPC_FMULS(lbl_8027A048.v, EH_OPF(c)));
        d2 = EH_OPFO(d, 0x8);
        b0 = EH_OPFO(b, 0x0);
        b1 = EH_OPFO(b, 0x4);
        d1 = EH_OPFO(d, 0x4);
        d0 = EH_OPFO(d, 0x0);
        b2 = EH_OPFO(b, 0x8);
        y = PPC_FADDS(b1, d1);
        k1 = e95_idx(an);
        sn = E95_TAB(k1);
        cs = E95_TAB((u32)k1 + 0x1000);
        x = PPC_FADDS(b0, PPC_FMADDS(d0, cs, PPC_FMULS(d2, sn)));
        z = PPC_FADDS(b2, PPC_FMADDS(d0, -sn, PPC_FMULS(d2, cs)));
        EH_OPFO(a, 0x0) = x;
        EH_OPFO(a, 0x4) = y;
        EH_OPFO(a, 0x8) = z;
        break;
    case 0x05:
    case 0x06:
        pc = EH_CMD2(reg, &a, &b, pc);
        pc = EH_CMD1(reg, &c, pc);
        pc = EH_CMD1(reg, &d, pc);
        pc = EH_CMD1(reg, &e, pc);
        o = EH_OBJ(b);
        v = EH_OPW(e);
        ix = EH_OPW(d);
        j = EH_OPW(c);
        ap = DP(u8, E_U32(o, 0x114));
        m = (u8*)fn_80114B0C(ap, DP(void, E_U32(ap, 0x3C)), (s32)j, -1);
        x = EH_F32(m, 0xC);
        y = EH_F32(m, 0x1C);
        z = EH_F32(m, 0x2C);
        ap = DP(u8, E_U32(o, 0x114));
        m = (u8*)fn_80114B0C(ap, DP(void, E_U32(ap, 0x3C)), (s32)ix, -1);
        vv[0].v = PPC_FSUBS(x, EH_F32(m, 0xC));
        vv[1].v = PPC_FSUBS(y, EH_F32(m, 0x1C));
        vv[2].v = PPC_FSUBS(z, EH_F32(m, 0x2C));
        if (sub == 0x05) {
            if (E_U32(DP(u8, E_U32(o, 0x114)), 0x0) & 4) {
                an = (s32)(0u - (u32)fn_80042254(vv) - v);
            } else {
                an = (s32)(v - (u32)fn_80042254(vv));
            }
        } else {
            an = (s32)((u32)fn_800421C4(vv) + v - 0x4000);
        }
        EH_OPF(a) = PPC_FMULS(lbl_8027A040.v, eh_s2f(an));
        break;
    case 0x07:
        pc = EH_CMD2(reg, &a, &b, pc);
        v = EH_OPW(b) & 0xFFFF;
        ix = EH_OPW(a);
        for (p = lbl_80277830.v; p != 0; p = E_U32(DP(u8, p), 0x0)) {
            if (EH_U16(DP(u8, p), 0x1C) == EH_U16(DP(u8, ix), 0x1C)) EH_U16(DP(u8, p), 0x14) = (u16)v;
        }
        break;
    case 0x08:
        pc = EH_CMD2(reg, &a, &b, pc);
        b0 = EH_OPFO(b, 0x0);
        b1 = EH_OPFO(b, 0x4);
        b2 = EH_OPFO(b, 0x8);
        x = PPC_FMULS(lbl_8027A04C.v, b0);
        y = PPC_FMULS(lbl_8027A04C.v, b1);
        z = PPC_FMULS(lbl_8027A04C.v, b2);
        EH_OPFO(a, 0x0) = x;
        EH_OPFO(a, 0x4) = y;
        EH_OPFO(a, 0x8) = z;
        break;
    case 0x09:
        pc = EH_CMD2(reg, &a, &b, pc);
        EH_OPF(a) = PPC_FMULS(lbl_8027A04C.v, EH_OPF(b));
        break;
    case 0x0A:
        pc = EH_CMD2(reg, &a, &b, pc);
        EH_OPF(a) = PPC_FMULS(lbl_8027A050.v, eh_s2f((s32)EH_OPW(b)));
        break;
    case 0x0B:
        pc = EH_CMD2(reg, &a, &b, pc);
        pc = EH_CMD1(reg, &c, pc);
        pc = EH_CMD1(reg, &d, pc);
        k1 = e95_idx(PPC_FCTIWZ(PPC_FMULS(lbl_8027A048.v, EH_OPF(b))));
        k2 = e95_idx(PPC_FCTIWZ(PPC_FMULS(lbl_8027A048.v, EH_OPF(c))));
        d0 = EH_OPF(d);
        sn = E95_TAB(k1);
        cs = E95_TAB((u32)k1 + 0x1000);
        b1 = E95_TAB(k2);
        b2 = E95_TAB((u32)k2 + 0x1000);
        x = PPC_FMULS(PPC_FMULS(d0, sn), b1);
        y = PPC_FMULS(d0, -b2);
        z = PPC_FMULS(PPC_FMULS(d0, cs), b1);
        EH_OPFO(a, 0x0) = x;
        EH_OPFO(a, 0x4) = y;
        EH_OPFO(a, 0x8) = z;
        break;
    case 0x0C:
        pc = EH_CMD2(reg, &a, &b, pc);
        pc = EH_CMD1(reg, &c, pc);
        pc = EH_CMD1(reg, &d, pc);
        o = EH_OBJ(b);
        v = GA_RAW(fn_80114B0C(o, DP(void, E_U32(o, 0x3C)), (s32)EH_OPW(c), (s32)EH_OPW(d)));
        EH_OPW(a) = v;
        break;
    case 0x0D:
        pc = EH_CMD2(reg, &a, &b, pc);
        o = EH_OBJ(b);
        EH_OPWO(a, 0x0) = E_U32(o, 0x0);
        EH_OPWO(a, 0x4) = E_U32(o, 0x4);
        EH_OPWO(a, 0x8) = E_U32(o, 0x8);
        break;
    case 0x0E:
        pc = EH_CMD2(reg, &a, &b, pc);
        EH_OPW(a) = E_U32(EH_OBJ(b), 0x0);
        break;
    case 0x0F:
        pc = EH_CMD2(reg, &a, &b, pc);
        pc = EH_CMD1(reg, &c, pc);
        pc = EH_CMD1(reg, &d, pc);
        pc = EH_CMD1(reg, &e, pc);
        o = EH_OBJ(c);
        b0 = EH_OPFO(b, 0x0);
        b1 = EH_OPFO(b, 0x4);
        b2 = EH_OPFO(b, 0x8);
        d0 = EH_OPFO(e, 0x0);
        d1 = EH_OPFO(e, 0x4);
        d2 = EH_OPFO(e, 0x8);
        v = EH_OPW(d);
        if (E_U32(DP(u8, E_U32(o, 0x114)), 0x0) & 4) {
            an = (s32)(0u - (E_U32(o, 0x1B0) + v));
        } else {
            an = (s32)(v - E_U32(o, 0x1B0));
        }
        k1 = e95_idx(an);
        sn = E95_TAB(k1);
        cs = E95_TAB((u32)k1 + 0x1000);
        x = PPC_FADDS(b0, PPC_FMADDS(d0, cs, PPC_FMULS(d2, sn)));
        y = PPC_FADDS(b1, d1);
        z = PPC_FADDS(b2, PPC_FMADDS(d0, -sn, PPC_FMULS(d2, cs)));
        EH_OPFO(a, 0x0) = x;
        EH_OPFO(a, 0x4) = y;
        EH_OPFO(a, 0x8) = z;
        break;
    case 0x10:
        pc = EH_CMD2(reg, &a, &b, pc);
        pc = EH_CMD1(reg, &c, pc);
        pc = EH_CMD1(reg, &d, pc);
        pc = EH_CMD1(reg, &e, pc);
        k1 = e95_idx(PPC_FCTIWZ(PPC_FMULS(lbl_8027A048.v, EH_OPF(c))));
        k2 = e95_idx(PPC_FCTIWZ(PPC_FMULS(lbl_8027A048.v, EH_OPF(d))));
        d2 = EH_OPFO(e, 0x8);
        d0 = EH_OPFO(e, 0x0);
        d1 = EH_OPFO(e, 0x4);
        b0 = EH_OPFO(b, 0x0);
        b1 = EH_OPFO(b, 0x4);
        b2 = EH_OPFO(b, 0x8);
        sn = E95_TAB(k1);
        cs = E95_TAB((u32)k1 + 0x1000);
        kf = E95_TAB((u32)k2 + 0x1000);
        x = PPC_FADDS(b0, PPC_FMADDS(d0, cs, PPC_FMULS(d2, sn)));
        z = PPC_FADDS(b2, PPC_FMADDS(d0, -sn, PPC_FMULS(d2, cs)));
        y = PPC_FMADDS(d1, -kf, b1);
        EH_OPFO(a, 0x0) = x;
        EH_OPFO(a, 0x4) = y;
        EH_OPFO(a, 0x8) = z;
        break;
    case 0x11:
        sound_queue_add(0x300, (s32)EH_PCW(pc, 1), 0x7F00, 0, 0);
        pc += 2;
        break;
    case 0x12:
        pc += 1;
        v = (u32)get_disable_water();
        E_U32(r, 0x6C) = v;
        E_U32(r, 0x68) = v;
        break;
    case 0x13:
        v = lbl_802773E8.v | EH_PCW(pc, 1);
        lbl_802773E8.v = v;
        lbl_802773E8.v = v & ~EH_PCW(pc, 2);
        pc += 3;
        break;
    case 0x1E:
    case 0x1F: {
        u32 tb, rr;
        s32 lo, base, hi;

        pc = EH_CMD2(reg, &a, &b, pc);
        pc = EH_CMD1(reg, &c, pc);
        pc = EH_CMD1(reg, &d, pc);
        tb = GADDR(sub == 0x1E ? lbl_80203460 : lbl_802034E0) + (EH_OPW(a) << 4);
        lo = PPC_FCTIWZ(E95_F(tb + 0x0));
        base = PPC_FCTIWZ(E95_F(tb + 0x4));
        EH_OPW(b) = (u32)lo;
        rr = HSD_Rand();
        hi = PPC_FCTIWZ(E95_F(tb + 0x8));
        EH_OPW(c) = (u32)base + (u32)((s32)(((u32)hi - (u32)base) * (rr & 0xFFFF)) / 0x10000);
        rr = HSD_Rand();
        v = EH_OPW(c);
        if ((((rr & 0xFFFF) << 1) >> 16) == 0) v = 0u - v;
        EH_OPW(c) = v;
        EH_OPW(d) = E95_W(tb + 0xC);
        break;
    }
    case 0x20:
        pc = EH_CMD1(reg, &a, pc);
        v = (u32)fn_800E42F0(DP(void, EH_OPW(a)));
        E_U32(r, 0x6C) = v;
        E_U32(r, 0x68) = v;
        break;
    }
    return pc;
}

/* pilas que toca un subopcode de fn_800EC934: *b < 0 → todas (0 … T+0x54), si no, solo *b (el + 1 en u32 como el addi) */
static s32 ec9_pilas(void* t, u32 bv, s32* hi) {
    if ((s32)bv < 0) {
        *hi = (s32)E_U32(t, 0x54);
        return 0;
    }
    *hi = (s32)(bv + 1);
    return (s32)bv;
}

/* hueco destino de la pila i según los flags (0x40 → +0x4, 0x80 → +0x14, 0x100 → +0x34; sin ninguno, prev) */
static u32 ec9_dest(void* t, s32 i, u32 fl, u32 hb, u32 prev) {
    if (fl & 0x40) return EC9_HUE(t, i) + (hb + 0x4);
    if (fl & 0x80) return EC9_HUE(t, i) + (hb + 0x14);
    if (fl & 0x100) return EC9_HUE(t, i) + (hb + 0x34);
    return prev;
}

/* lo + (*hia − lo) · HSD_Rand() / 65536 (fsubs, fmuls, fdivs y fadds; *hia se lee tras HSD_Rand, como el asm) */
static f32 ec9_rnd(f32 lo, u32 hia) {
    u32 rr = HSD_Rand();

    return PPC_FADDS(lo, PPC_FDIVS(PPC_FMULS(PPC_FSUBS(E95_F(hia), lo), eh_s2f((s32)rr)), lbl_8027A088.v));
}

/* segundo vector de los tipos 8/9: dst = v · *e si *c es 0.0 (fcmpu: con NaN no), si no, v · (*e · (f / *c)) */
static void ec9_par(u8* dst, gf32* v, f32 f, unsigned int* c, unsigned int* e) {
    f32 cv = EH_OPF(c);

    if (lbl_8027A044.v == cv) {
        fn_8007A7F4((gf32*)dst, v, EH_OPF(e));
    } else {
        fn_8007A7F4((gf32*)dst, v, PPC_FMULS(EH_OPF(e), PPC_FDIVS(f, cv)));
    }
}

/* 0x0D/01-02: nodo para el elemento p de la lista de un hueco (+0x8 → +0xC: material). 01: tipo 2, float +0xC del
 * material hacia pc[2]; 02: tipo 6, color de 4 bytes (+0x4) hacia los bytes de pc[2]. NULL si el pool está vacío. */
static u8* ec9_mat(void* t, u32 sub, u32 p, unsigned int* a, u32* pc) {
    u8* n = EC9_POP();
    gf32 tmp[4];

    if (n == NULL) return NULL;
    EC9_LINK(t, n);
    if (sub == 0x01) {
        EH_U16(n, 0x0) = 2;
        E_U32(n, 0x18) = EH_OPW(a);
        E_U32(n, 0x14) = E_U32(DP(u8, E_U32(DP(u8, p), 0x8)), 0xC) + 0xC;
        EH_F32(n, 0x10) = PPC_FDIVS(PPC_FSUBS(EH_PCF(pc, 2), E95_F(E_U32(n, 0x14))), eh_s2f((s32)E_U32(n, 0x18)));
    } else {
        EH_U16(n, 0x0) = 6;
        E_U32(n, 0x34) = EH_OPW(a);
        E_U32(n, 0x30) = E_U32(DP(u8, E_U32(DP(u8, p), 0x8)), 0xC) + 0x4;
        fn_800EEC98((gf32*)(n + 0x10), DP(u8, E_U32(n, 0x30)));
        fn_800EEC98(tmp, (u8*)(pc + 2));
        fn_8007A638(tmp, tmp, (gf32*)(n + 0x10));
        fn_800EEC5C((gf32*)(n + 0x20), tmp, eh_s2f((s32)E_U32(n, 0x34)));
    }
    return n;
}

/* 0x0D/07-08: ángulos (tipo 5, con la dirección sv normalizada y escalada por el float de sa) o, si los 3 bits bajos
 * de w1 no son 7, un nodo por eje marcado en w1 (tipo 4: +0x10 el float k de sv, +0x14 el de sa). Con el flag 0x100
 * todo va por π/180; sin él, se copian las palabras. Destino: hueco w0 >> 16 de cada pila según ec9_dest (+ 4·eje). */
static u32* ec9_ang(void* t, u8* r, unsigned int* a, u32 bv, u32 w0, u32 w1, u32 sv, u32 sa, u32* ret) {
    u32 hb = (w0 >> 16) * 0xB4, fl = w0 & 0xFFFF, dst = 0;
    s32 i, i1, k;
    u8* n = NULL;
    gf32 tmp[3];

    i = ec9_pilas(t, bv, &i1);
    if ((w1 & 7) == 7) {
        fn_80021C8C((void*)tmp, DP(void, sv));
        fn_8007A7F4(tmp, tmp, E95_F(sa));
        for (; i < i1; i++) {
            n = EC9_POP();
            if (n == NULL) return ret;
            dst = ec9_dest(t, i, fl, hb, dst);
            EC9_LINK(t, n);
            EH_U16(n, 0x0) = 5;
            E_U32(n, 0x2C) = EH_OPW(a);
            E_U32(n, 0x28) = dst;
            if (fl & 0x100) {
                EH_F32(n, 0x10) = PPC_FMULS(lbl_8027A04C.v, E95_F(sv + 0x0));
                EH_F32(n, 0x14) = PPC_FMULS(lbl_8027A04C.v, E95_F(sv + 0x4));
                EH_F32(n, 0x18) = PPC_FMULS(lbl_8027A04C.v, E95_F(sv + 0x8));
                EH_F32(n, 0x1C) = PPC_FMULS(lbl_8027A04C.v, tmp[0].v);
                EH_F32(n, 0x20) = PPC_FMULS(lbl_8027A04C.v, tmp[1].v);
                EH_F32(n, 0x24) = PPC_FMULS(lbl_8027A04C.v, tmp[2].v);
            } else {
                dJointSetCharacterNoMotionDirection((gf32*)(n + 0x10), DP(gf32, sv));
                dJointSetCharacterNoMotionDirection((gf32*)(n + 0x1C), tmp);
            }
        }
    } else {
        for (; i < i1; i++) {
            for (k = 0; k <= 2; k++) {
                if (!(w1 & (1u << k))) continue;
                n = EC9_POP();
                if (n == NULL) return ret;
                dst = ec9_dest(t, i, fl, hb, dst);
                EC9_LINK(t, n);
                EH_U16(n, 0x0) = 4;
                E_U32(n, 0x1C) = EH_OPW(a);
                E_U32(n, 0x18) = dst + (u32)k * 4;
                if (fl & 0x100) {
                    EH_F32(n, 0x10) = PPC_FMULS(lbl_8027A04C.v, E95_F(sv + (u32)k * 4));
                    EH_F32(n, 0x14) = PPC_FMULS(lbl_8027A04C.v, E95_F(sa));
                } else {
                    E_U32(n, 0x10) = E95_W(sv + (u32)k * 4);
                    E_U32(n, 0x14) = E95_W(sa);
                }
            }
        }
    }
    E_U32(r, 0x6C) = GADDR(n);
    return ret;
}

/* Manejador 0x0D de la VM de efectos: animaciones (27 subopcodes, 0x00-0x1A; los de fuera de la tabla devuelven el mismo
 * pc). Cada uno crea nodos en la lista de T (ver la cabecera) con el pool de lbl_80277380; si se acaba, devuelve ya el pc
 * siguiente sin guardar el resultado. «Pilas» = *b (< 0: todas las de T+0x54); hueco = el de la copia del modelo.
 *  00 un nodo entero (tipo 1: +0x14 = *b + 4, +0x10 = (pc[0] − ese entero) / *a, divw) y otro float (tipo 2: +0x14 =
 *     *b + 0xC, +0x10 = (pc[1] − ese float) / *a) para el mismo objeto, frames = *a; no guarda resultado.
 *  01/02 nodos por material (ec9_mat) del elemento pc[1] (≥ 0; < 0: todos) de la lista de +0xB0 de los huecos pc[0] (< 0:
 *     todos) de las pilas, con el bit 1 en +0x0 de cada pila.
 *  03/04 y 05/06 vector (tipo 0) hacia pc+1 / hacia c desde el +0x4 (03/05) o el +0x14 (04/06) del hueco pc[0].
 *  07/08 ec9_ang con los datos en el script (pc+2 y pc[5]) o en los operandos c y d.
 *  09/0A entero (fctiwz) / float hacia el script desde *b. 0B/0C pareja de palabras / floats del script hacia b.
 *  0D/0E float hacia pc[1] desde el material +0x8 → +0x8 → +0x64 (+0x4 / +0x10) del elemento pc[0] & 0xFFFF del hueco
 *     pc[0] >> 16 (si no existe, el aserto del juego).
 *  0F quitar el nodo con dato *a (desde el último). 10 quitar todos.
 *  11 órbita (tipo 7) del hueco pc[0] (+0x74, matriz) alrededor de c: distancia, ángulo (MATH_atan2) y giro al azar entre
 *     *d y *e grados, con la duración *f escalada.
 *  12 por eje marcado en pc[1]: float al azar entre *c y *d y su proporción de *e (tipo 4), con el flag 0x100 por π/180.
 *  13/14/15 dirección al azar (tipo 8): ángulos al azar (fn_801102D4) entre pc[0..3], el vector normalizado *f, o al azar
 *     en un cono girado por la matriz de *f (fn_8010FDEC + PSMTXMultVecSR); módulo al azar entre *c y *d y proporción *e.
 *  16 como 14 (tipo 9) con +0x10 = bloque de registros, +0x18 y +0x1C = *g y *h, +0x20/+0x24 = pc[0..1] y +0x14 = pc+2 +
 *     pc[2] (0 si pc[2] = 0).
 *  17/18/19 vector (tipo 0) desde el +0x4 / +0x14 / +0x34 (este en radianes) del hueco *c hacia d. 1A vector hacia el
 *     script desde b. */
u32* fn_800EC934(void* t, void* reg, u32* pc) {
    u8* r = (u8*)reg;
    u32 sub = (EH_PCW(pc, 0) >> 16) & 0xFF;
    unsigned int *a = NULL, *b = NULL, *c = NULL, *d = NULL, *e = NULL, *f = NULL, *g = NULL, *h = NULL;
    u8 *n = NULL, *n2, *s;
    u32 v, hv, w0, w1, hb, fl, p, q, dst = 0;
    s32 i, i1, j, j1, k;
    f32 f25, ra, rb;
    gf32 tmp[4], tm2[3], mtx[12];

    switch (sub) {
    case 0x00:
        pc = EH_CMD2(reg, &a, &b, pc);
        v = EH_OPW(b);
        n = EC9_POP();
        if (n == NULL) return pc + 2;
        n2 = EC9_POP();
        if (n2 == NULL) return pc + 2;
        EC9_LINK(t, n);
        EC9_LINK(t, n2);
        EH_U16(n, 0x0) = 1;
        EH_U16(n2, 0x0) = 2;
        E_U32(n, 0x18) = EH_OPW(a);
        E_U32(n2, 0x18) = EH_OPW(a);
        E_U32(n, 0x14) = v + 0x4;
        E_U32(n2, 0x14) = v + 0xC;
        s = DP(u8, v);
        E_U32(n, 0x10) = (u32)PPC_DIVW((s32)(EH_PCW(pc, 0) - E_U32(s, 0x4)), (s32)E_U32(n, 0x18));
        EH_F32(n2, 0x10) = PPC_FDIVS(PPC_FSUBS(EH_PCF(pc, 1), EH_F32(s, 0xC)), eh_s2f((s32)E_U32(n2, 0x18)));
        return pc + 2;
    case 0x01:
    case 0x02:
        pc = EH_CMD2(reg, &a, &b, pc);
        hv = EH_PCW(pc, 0);
        i = ec9_pilas(t, EH_OPW(b), &i1);
        if ((s32)EH_PCW(pc, 1) >= 0) {
            for (; i < i1; i++) {
                E_U32(EH_STK(t, i), 0x0) |= 1;
                if ((s32)hv < 0) {
                    j = 0;
                    j1 = (s32)E_U32(DP(u8, E_U32(EH_STK(t, i), 0x8)), 0x38);
                } else {
                    j1 = (s32)(hv + 1);
                    j = (s32)hv;
                }
                for (; j < j1; j++) {
                    u32 lim = EH_PCW(pc, 1), kk = 0;

                    p = E95_W(EC9_HUE(t, i) + ((u32)j * 0xB4 + 0xB0));
                    while (kk < lim && p != 0) {
                        p = E_U32(DP(u8, p), 0x4);
                        kk++;
                    }
                    if (p != 0) {
                        n = ec9_mat(t, sub, p, a, pc);
                        if (n == NULL) return pc + 3;
                    }
                }
            }
        } else {
            for (; i < i1; i++) {
                E_U32(EH_STK(t, i), 0x0) |= 1;
                if ((s32)hv < 0) {
                    j = 0;
                    j1 = (s32)E_U32(DP(u8, E_U32(EH_STK(t, i), 0x8)), 0x38);
                } else {
                    j1 = (s32)(hv + 1);
                    j = (s32)hv;
                }
                for (; j < j1; j++) {
                    for (p = E95_W(EC9_HUE(t, i) + ((u32)j * 0xB4 + 0xB0)); p != 0; p = E_U32(DP(u8, p), 0x4)) {
                        n = ec9_mat(t, sub, p, a, pc);
                        if (n == NULL) return pc + 3;
                    }
                }
            }
        }
        E_U32(r, 0x6C) = GADDR(n);
        return pc + 3;
    case 0x03:
    case 0x04:
    case 0x05:
    case 0x06: {
        u32 vec;

        pc = EH_CMD2(reg, &a, &b, pc);
        v = EH_OPW(b);
        if (sub >= 0x05) {
            pc = EH_CMD1(reg, &c, pc);
            vec = GA_RAW(c);
        } else {
            vec = GA_RAW(pc + 1);
        }
        i = ec9_pilas(t, v, &i1);
        for (; i < i1; i++) {
            n = EC9_POP();
            if (n == NULL) return sub >= 0x05 ? pc : pc + 4;
            EC9_LINK(t, n);
            EH_U16(n, 0x0) = 0;
            E_U32(n, 0x20) = EH_OPW(a);
            E_U32(n, 0x1C) = EC9_HUE(t, i) + (EH_PCW(pc, 0) * 0xB4 + ((sub & 1) ? 0x4 : 0x14));
            fn_8007A788(tmp, DP(gf32, vec), DP(gf32, E_U32(n, 0x1C)));
            fn_800EEC2C((gf32*)(n + 0x10), tmp, eh_s2f((s32)E_U32(n, 0x20)));
        }
        E_U32(r, 0x6C) = GADDR(n);
        return sub >= 0x05 ? pc + 1 : pc + 4;
    }
    case 0x07:
        pc = EH_CMD2(reg, &a, &b, pc);
        w0 = EH_PCW(pc, 0);
        v = EH_OPW(b);
        w1 = EH_PCW(pc, 1);
        return ec9_ang(t, r, a, v, w0, w1, GA_RAW(pc + 2), GA_RAW(pc + 5), pc + 6);
    case 0x08:
        pc = EH_CMD2(reg, &a, &b, pc);
        v = EH_OPW(b);
        pc = EH_CMD1(reg, &c, pc);
        pc = EH_CMD1(reg, &d, pc);
        return ec9_ang(t, r, a, v, EH_PCW(pc, 0), EH_PCW(pc, 1), GA_RAW(c), GA_RAW(d), pc + 2);
    case 0x09:
    case 0x0A:
        pc = EH_CMD2(reg, &a, &b, pc);
        n = EC9_POP();
        if (n == NULL) return pc;
        EC9_LINK(t, n);
        EH_U16(n, 0x0) = (u16)(sub == 0x09 ? 1 : 2);
        E_U32(n, 0x18) = EH_OPW(a);
        E_U32(n, 0x14) = GA_RAW(b);
        if (sub == 0x09) {
            /* lfsu f3, 4(pc): el float es pc[1] y el pc siguiente, pc + 1 */
            pc += 1;
            E_U32(n, 0x10) = (u32)PPC_FCTIWZ(PPC_FDIVS(PPC_FSUBS(EH_PCF(pc, 0), EH_OPF(b)), eh_s2f((s32)E_U32(n, 0x18))));
        } else {
            EH_F32(n, 0x10) = PPC_FDIVS(PPC_FSUBS(EH_PCF(pc, 0), EH_OPF(b)), eh_s2f((s32)E_U32(n, 0x18)));
            pc += 1;
        }
        E_U32(r, 0x6C) = GADDR(n);
        return pc;
    case 0x0B:
    case 0x0C:
        pc = EH_CMD2(reg, &a, &b, pc);
        n = EC9_POP();
        if (n == NULL) return pc + 2;
        EC9_LINK(t, n);
        EH_U16(n, 0x0) = (u16)(sub == 0x0B ? 3 : 4);
        E_U32(n, 0x1C) = EH_OPW(a);
        E_U32(n, 0x18) = GA_RAW(b);
        E_U32(n, 0x10) = EH_PCW(pc, 0);
        E_U32(n, 0x14) = EH_PCW(pc, 1);
        E_U32(r, 0x6C) = GADDR(n);
        return pc + 2;
    case 0x0D:
    case 0x0E:
        pc = EH_CMD2(reg, &a, &b, pc);
        i = ec9_pilas(t, EH_OPW(b), &i1);
        w0 = EH_PCW(pc, 0);
        hb = (w0 >> 16) * 0xB4;
        for (; i < i1; i++) {
            p = E95_W(hb + (EC9_HUE(t, i) + 0xB0));
            for (k = 0; k < (s32)(w0 & 0xFFFF) && p != 0; k++) p = E_U32(DP(u8, p), 0x4);
            if (p == 0) GUEST_CRASH();
            q = E_U32(DP(u8, E_U32(DP(u8, E_U32(DP(u8, p), 0x8)), 0x8)), 0x64);
            n = EC9_POP();
            if (n == NULL) return pc + 2;
            EC9_LINK(t, n);
            EH_U16(n, 0x0) = 2;
            E_U32(n, 0x18) = EH_OPW(a);
            E_U32(n, 0x14) = q + (sub == 0x0D ? 0x4 : 0x10);
            EH_F32(n, 0x10) =
                PPC_FDIVS(PPC_FSUBS(EH_PCF(pc, 1), E95_F(E_U32(n, 0x14))), eh_s2f((s32)E_U32(n, 0x18)));
        }
        E_U32(r, 0x6C) = GADDR(n);
        return pc + 2;
    case 0x0F:
    case 0x10:
        if (sub == 0x0F) pc = EH_CMD1(reg, &a, pc);
        for (p = E_U32(t, 0x60);; p = E_U32(DP(u8, p), 0x8)) {
            q = E_U32(DP(u8, p), 0x0);
            if (q == 1) break;
            if (sub == 0x0F && (s32)q != (s32)EH_OPW(a)) continue;
            fn_800EEC18(DP(void, q + 4));
            fn_800EEC08(DP(void, lbl_80277380.v), DP(void, q));
            if (sub == 0x0F) return pc;
        }
        return sub == 0x0F ? pc : pc + 1;
    case 0x11: {
        s32 a1, a2;
        u32 dl, rr;

        pc = EH_CMD2(reg, &a, &b, pc);
        hv = EH_PCW(pc, 0);
        v = EH_OPW(b);
        pc = EH_CMD1(reg, &c, pc + 1);
        pc = EH_CMD1(reg, &d, pc);
        pc = EH_CMD1(reg, &e, pc);
        pc = EH_CMD1(reg, &f, pc);
        a1 = PPC_FCTIWZ(PPC_FMULS(lbl_8027A048.v, EH_OPF(d)));
        a2 = PPC_FCTIWZ(PPC_FMULS(lbl_8027A048.v, EH_OPF(e)));
        i = ec9_pilas(t, v, &i1);
        dl = (u32)a2 - (u32)a1;
        hb = hv * 0xB4 + 0x74;
        for (; i < i1; i++) {
            n = EC9_POP();
            if (n == NULL) return pc;
            EC9_LINK(t, n);
            EH_U16(n, 0x0) = 7;
            E_U32(n, 0x30) = EH_OPW(a);
            E_U32(n, 0x2C) = EC9_HUE(t, i) + hb;
            dJointSetCharacterNoMotionDirection((gf32*)(n + 0x10), (gf32*)c);
            fn_800EEBEC((f32*)tmp, (f32*)DP(gf32, E_U32(n, 0x2C)));
            fn_8007A788(tm2, (gf32*)(n + 0x10), tmp);
            EH_F32(n, 0x1C) = PSVECMag((void*)tm2);
            E_U32(n, 0x20) = (u32)MATH_atan2(tm2[0].v, tm2[2].v);
            rr = HSD_Rand();
            E_U32(n, 0x24) = (u32)a1 + (u32)((s32)(dl * (rr & 0xFFFF)) / 0x10000);
            if (a1 == 0) {
                E_U32(n, 0x28) = (u32)PPC_FCTIWZ(PPC_FMULS(lbl_8027A048.v, EH_OPF(f)));
            } else {
                E_U32(n, 0x28) = (u32)PPC_FCTIWZ(PPC_FMULS(
                    lbl_8027A048.v, PPC_FMULS(EH_OPF(f), PPC_FDIVS(eh_s2f((s32)E_U32(n, 0x24)), eh_s2f(a1)))));
            }
        }
        E_U32(r, 0x6C) = GADDR(n);
        return pc;
    }
    case 0x12:
        pc = EH_CMD2(reg, &a, &b, pc);
        w0 = EH_PCW(pc, 0);
        v = EH_OPW(b);
        w1 = EH_PCW(pc, 1);
        pc = EH_CMD1(reg, &c, pc + 2);
        pc = EH_CMD1(reg, &d, pc);
        pc = EH_CMD1(reg, &e, pc);
        i = ec9_pilas(t, v, &i1);
        hb = (w0 >> 16) * 0xB4;
        fl = w0 & 0xFFFF;
        for (; i < i1; i++) {
            for (k = 0; k <= 2; k++) {
                f32 cv;

                if (!(w1 & (1u << k))) continue;
                n = EC9_POP();
                if (n == NULL) return pc;
                dst = ec9_dest(t, i, fl, hb, dst);
                EC9_LINK(t, n);
                EH_U16(n, 0x0) = 4;
                E_U32(n, 0x1C) = EH_OPW(a);
                E_U32(n, 0x18) = dst + (u32)k * 4;
                EH_F32(n, 0x10) = ec9_rnd(EH_OPF(c), GA_RAW(d));
                cv = EH_OPF(c);
                if (lbl_8027A044.v == cv) {
                    E_U32(n, 0x14) = EH_OPW(e);
                } else {
                    EH_F32(n, 0x14) = PPC_FMULS(EH_OPF(e), PPC_FDIVS(EH_F32(n, 0x10), cv));
                }
                if (fl & 0x100) {
                    EH_F32(n, 0x10) = PPC_FMULS(lbl_8027A04C.v, EH_F32(n, 0x10));
                    EH_F32(n, 0x14) = PPC_FMULS(lbl_8027A04C.v, EH_F32(n, 0x14));
                }
            }
        }
        E_U32(r, 0x6C) = GADDR(n);
        return pc;
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
        pc = EH_CMD2(reg, &a, &b, pc);
        hv = EH_PCW(pc, 0);
        v = EH_OPW(b);
        pc = EH_CMD1(reg, &c, pc + 1);
        pc = EH_CMD1(reg, &d, pc);
        pc = EH_CMD1(reg, &e, pc);
        if (sub != 0x13) pc = EH_CMD1(reg, &f, pc);
        if (sub == 0x16) {
            pc = EH_CMD1(reg, &g, pc);
            pc = EH_CMD1(reg, &h, pc);
        }
        if (sub == 0x15) {
            fn_8010FDEC((f32*)mtx, (f32*)f);
        } else if (sub != 0x13) {
            fn_80021C8C((void*)tmp, (void*)f);
        }
        i = ec9_pilas(t, v, &i1);
        hb = hv * 0xB4 + 0x74;
        for (; i < i1; i++) {
            n = EC9_POP();
            if (n == NULL) return sub == 0x13 ? pc + 4 : sub == 0x15 ? pc + 2 : sub == 0x16 ? pc + 3 : pc;
            EC9_LINK(t, n);
            EH_U16(n, 0x0) = (u16)(sub == 0x16 ? 9 : 8);
            if (sub == 0x16) {
                E_U32(n, 0x44) = EH_OPW(a);
                E_U32(n, 0x40) = EC9_HUE(t, i) + hb;
            } else {
                E_U32(n, 0x2C) = EH_OPW(a);
                E_U32(n, 0x28) = EC9_HUE(t, i) + hb;
            }
            if (sub == 0x13) {
                ra = ec9_rnd(EH_PCF(pc, 0), GA_RAW(pc + 1));
                rb = ec9_rnd(EH_PCF(pc, 2), GA_RAW(pc + 3));
                fn_801102D4((f32*)tmp, ra, rb);
            } else if (sub == 0x15) {
                u32 rr = HSD_Rand();
                f32 p0 = EH_PCF(pc, 0);

                rb = PPC_FRSP(lbl_8027A090.v * (f64)(s32)rr / lbl_8027A098.v);
                ra = ec9_rnd(p0, GA_RAW(pc + 1));
                fn_801102D4((f32*)tmp, ra, rb);
                PSMTXMultVecSR((f32*)mtx, (void*)tmp, (void*)tmp);
            }
            f25 = ec9_rnd(EH_OPF(c), GA_RAW(d));
            fn_8007A7F4((gf32*)(n + (sub == 0x16 ? 0x28 : 0x10)), tmp, f25);
            ec9_par(n + (sub == 0x16 ? 0x34 : 0x1C), tmp, f25, c, e);
            if (sub == 0x16) {
                E_U32(n, 0x10) = GADDR(reg);
                E_U32(n, 0x18) = EH_OPW(g);
                E_U32(n, 0x1C) = EH_OPW(h);
                E_U32(n, 0x20) = EH_PCW(pc, 0);
                E_U32(n, 0x24) = EH_PCW(pc, 1);
                if (EH_PCW(pc, 2) != 0) {
                    E_U32(n, 0x14) = GA_RAW(pc + 2) + EH_PCW(pc, 2);
                } else {
                    E_U32(n, 0x14) = 0;
                }
            }
        }
        E_U32(r, 0x6C) = GADDR(n);
        return sub == 0x13 ? pc + 4 : sub == 0x15 ? pc + 2 : sub == 0x16 ? pc + 3 : pc;
    case 0x17:
    case 0x18:
    case 0x19:
        pc = EH_CMD2(reg, &a, &b, pc);
        v = EH_OPW(b);
        pc = EH_CMD1(reg, &c, pc);
        pc = EH_CMD1(reg, &d, pc);
        i = ec9_pilas(t, v, &i1);
        for (; i < i1; i++) {
            n = EC9_POP();
            if (n == NULL) return pc;
            EC9_LINK(t, n);
            EH_U16(n, 0x0) = 0;
            E_U32(n, 0x20) = EH_OPW(a);
            E_U32(n, 0x1C) = EC9_HUE(t, i) + (EH_OPW(c) * 0xB4 + (sub == 0x17 ? 0x4 : sub == 0x18 ? 0x14 : 0x34));
            if (sub == 0x19) {
                fn_800EEBC0(tmp, (gf32*)d);
                fn_8007A788(tmp, tmp, DP(gf32, E_U32(n, 0x1C)));
            } else {
                fn_8007A788(tmp, (gf32*)d, DP(gf32, E_U32(n, 0x1C)));
            }
            fn_800EEC2C((gf32*)(n + 0x10), tmp, eh_s2f((s32)E_U32(n, 0x20)));
        }
        E_U32(r, 0x6C) = GADDR(n);
        return pc;
    case 0x1A:
        pc = EH_CMD2(reg, &a, &b, pc);
        n = EC9_POP();
        if (n == NULL) return pc + 3;
        EC9_LINK(t, n);
        EH_U16(n, 0x0) = 0;
        E_U32(n, 0x20) = EH_OPW(a);
        E_U32(n, 0x1C) = GA_RAW(b);
        fn_8007A788(tmp, (gf32*)pc, DP(gf32, E_U32(n, 0x1C)));
        fn_800EEC2C((gf32*)(n + 0x10), tmp, eh_s2f((s32)E_U32(n, 0x20)));
        E_U32(r, 0x6C) = GADDR(n);
        return pc + 3;
    }
    return pc;
}

#undef E95_W
#undef E95_F
#undef E95_TAB
#undef EC9_POP
#undef EC9_LINK
#undef EC9_HUE
#pragma GCC diagnostic pop

/* RKO (14/10/26 19:11) — T5.64: fn_800E8374, desde el asm: manejador 0xE de lbl_80212BB0 (0x2A/01 de la VM, con los
 * valores crudos de a y b y el subopcode bajo x, que no mira). Crea el efecto de fn_80151A70 (code_8014fdf0.c) para el
 * personaje a con el descriptor de la base del script (+0x5C del registro del hilo 0, como fn_800E85E8) + pc[0], sin
 * mirar el resultado, y sigue en pc + 1. Como stub devolvía NULL y el hilo repetía el 0x2A/01 (718 llamadas en la
 * ejecución larga de T5.63). */
void* fn_80151A70(void* chr, void* desc);
unsigned int* fn_800E8374(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc);

unsigned int* fn_800E8374(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc) {
    u32 s = E_U32(DP(u8, E_U32(seq, 0x14)), 0x5C) + ((gu32*)pc)[0].v;

    (void)b;
    (void)x;
    fn_80151A70(DP(void, a), DP(void, s));
    return pc + 1;
}

/* RKO (15/10/26 14:40) — T5.65 (eventos): el resto de la tabla lbl_80212BB0 (0x2A/01 de la VM, despachada desde seq12.c
 * con (seq, a, b, x, pc): los valores crudos de a y b y el subopcode bajo x; devuelven el pc siguiente), desde el asm.
 * «Descriptor» = la base del script (+0x5C del bloque del hilo 0, seq+0x14) + pc[0], como fn_800E85E8.
 *  - fn_800E891C (2): efecto de fn_800E7FD4(a, b, d) (code_800e657c.c, ya en C). Si lo hay: con d+0x34 != 0 (un puntero
 *    a una palabra), +0x0 |= 0x20000 y +0x54 = base del script (releída) + esa palabra; si no, se quita el bit y +0x54 = 0.
 *    Después, según x (con signo), a cada nodo de su lista (+0x14; nodo +0x0 dato, 1 = fin; +0x8 siguiente) con la tabla
 *    t = d + 0x38: con los bits 0xC0000 de +0x0 (releídos en cada nodo), +0x14 = t[0]; sin ellos, +0x18 = matriz del
 *    hueco t[0] (fn_80114B0C con el +0x114 de a y el modelo b, sin alternativa; en crudo) y, en x = 0 y 1, si da 0 (se
 *    relee), la del modelo (fn_80114AE4). x = 0: +0x10 = t[1], +0x1C = t[2]·0.1 (fmul doble + frsp); t += 0xC. x = 1:
 *    +0x20/+0x24/+0x28 = t[1..3]·0.1, +0x10 = t[4], +0x1C = t[5]·0.1; t += 0x18. x = 2: antes +0x0 |= 0x200000; +0x10 =
 *    t[1], +0x2C/+0x30 = t[2..3]·0.1; t += 0x10. Sigue en pc + 1 con x = 0, 1 o 2 (haya efecto o no) y en pc si no.
 *  - fn_800E87B4 (4): fn_800E7408(a, b, x, descriptor, seq) (el último, la dirección del seq: fn_800E7408 lee la base del
 *    script de su +0x14); pc + 1.
 *  - fn_800E83B8 (0xD): x no se lee. fn_800E6CC8(a, b, pc[1], pc + 2, descriptor) y, si da efecto, +0x1280 =
 *    (float)(int)(65536/360 · pc[5]) (fmuls + fctiwz y vuelta con signo); pc + 6.
 *  - return_0_1 … return_0_9 (0x13 … 0xA y 0): devuelven 0 también en la consola (el hilo espera en el opcode). */
extern const gf32 lbl_8027A030;   /* 182.04445 (65536/360) */
unsigned int* fn_800E891C(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc);
unsigned int* fn_800E87B4(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc);
unsigned int* fn_800E83B8(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc);
unsigned int* return_0_1(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc);
unsigned int* return_0_2(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc);
unsigned int* return_0_3(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc);
unsigned int* return_0_4(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc);
unsigned int* return_0_5(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc);
unsigned int* return_0_6(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc);
unsigned int* return_0_7(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc);
unsigned int* return_0_8(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc);
unsigned int* return_0_9(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc);

#define E65D_BASE(seq) E_U32(DP(u8, E_U32(seq, 0x14)), 0x5C)
#define E65D_T(t, i)   (DP(gu32, (t) + 4u * (i))->v)
#define E65D_TF(t, i)  PPC_FRSP(lbl_8027A020.v * (f64)DP(gf32, (t) + 4u * (i))->v)

/* matriz del hueco t[0] de a (modelo b) en p+0x18, en crudo; con alt, si da 0 (releído), la del modelo */
static void e65d_hueco(u8* p, u32 a, u32 b, u32 t, int alt) {
    E_U32(p, 0x18) = GA_RAW(fn_80114B0C(DP(void, E_U32(DP(u8, a), 0x114)), DP(void, b), (s32)E65D_T(t, 0), -1));
    if (alt && E_U32(p, 0x18) == 0) E_U32(p, 0x18) = GA_RAW(fn_80114AE4(DP(void, b), (s32)E65D_T(t, 0)));
}

unsigned int* fn_800E891C(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc) {
    u32 s = E65D_BASE(seq) + ((gu32*)pc)[0].v, t, n, e;
    u8* d = DP(u8, s);
    u8* o;

    o = DP(u8, GADDR(fn_800E7FD4(DP(void, a), DP(void, b), d)));
    if (o != NULL) {
        if (E_U32(d, 0x34) != 0) {
            E_U32(o, 0x0) = E_U32(o, 0x0) | 0x20000;
            E_U32(o, 0x54) = E65D_BASE(seq) + E_U32(DP(u8, E_U32(d, 0x34)), 0x0);
        } else {
            E_U32(o, 0x0) = E_U32(o, 0x0) & ~0x20000u;
            E_U32(o, 0x54) = 0;
        }
        t = s + 0x38;
        switch ((s32)x) {
        case 0:
            for (n = E_U32(o, 0x14); (e = E_U32(DP(u8, n), 0x0)) != 1; n = E_U32(DP(u8, n), 0x8)) {
                u8* p = DP(u8, e);

                if (E_U32(o, 0x0) & 0xC0000)
                    E_U32(p, 0x14) = E65D_T(t, 0);
                else
                    e65d_hueco(p, a, b, t, 1);
                E_U32(p, 0x10) = E65D_T(t, 1);
                EH_F32(p, 0x1C) = E65D_TF(t, 2);
                t += 0xC;
            }
            break;
        case 1:
            for (n = E_U32(o, 0x14); (e = E_U32(DP(u8, n), 0x0)) != 1; n = E_U32(DP(u8, n), 0x8)) {
                u8* p = DP(u8, e);
                f32 fx, fy, fz;

                if (E_U32(o, 0x0) & 0xC0000)
                    E_U32(p, 0x14) = E65D_T(t, 0);
                else
                    e65d_hueco(p, a, b, t, 1);
                fx = E65D_TF(t, 1);
                fy = E65D_TF(t, 2);
                fz = E65D_TF(t, 3);
                EH_F32(p, 0x20) = fx;
                EH_F32(p, 0x24) = fy;
                EH_F32(p, 0x28) = fz;
                E_U32(p, 0x10) = E65D_T(t, 4);
                EH_F32(p, 0x1C) = E65D_TF(t, 5);
                t += 0x18;
            }
            break;
        case 2:
            E_U32(o, 0x0) = E_U32(o, 0x0) | 0x200000;
            for (n = E_U32(o, 0x14); (e = E_U32(DP(u8, n), 0x0)) != 1; n = E_U32(DP(u8, n), 0x8)) {
                u8* p = DP(u8, e);

                if (E_U32(o, 0x0) & 0xC0000)
                    E_U32(p, 0x14) = E65D_T(t, 0);
                else
                    e65d_hueco(p, a, b, t, 0);
                E_U32(p, 0x10) = E65D_T(t, 1);
                EH_F32(p, 0x2C) = E65D_TF(t, 2);
                EH_F32(p, 0x30) = E65D_TF(t, 3);
                t += 0x10;
            }
            break;
        default:
            break;
        }
    }
    if ((s32)x == 0 || (s32)x == 1 || (s32)x == 2) return pc + 1;
    return pc;
}

unsigned int* fn_800E87B4(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc) {
    u32 s = E65D_BASE(seq) + ((gu32*)pc)[0].v;

    fn_800E7408(DP(void, a), DP(void, b), (s32)x, DP(void, s), (s32)GADDR(seq));
    return pc + 1;
}

unsigned int* fn_800E83B8(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc) {
    u32 s = E65D_BASE(seq) + ((gu32*)pc)[0].v;
    u8* o;

    (void)x;
    o = DP(u8, GADDR(fn_800E6CC8(DP(void, a), DP(void, b), (s32)((gu32*)pc)[1].v, pc + 2, DP(void, s))));
    if (o != NULL)
        EH_F32(o, 0x1280) = (f32)PPC_FCTIWZ(PPC_FMULS(lbl_8027A030.v, ((gf32*)pc)[5].v));
    return pc + 6;
}

/* manejadores vacíos de lbl_80212BB0 (li r3, 0; blr) */
unsigned int* return_0_1(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc) {
    (void)seq;
    (void)a;
    (void)b;
    (void)x;
    (void)pc;
    return NULL;
}

unsigned int* return_0_2(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc) {
    (void)seq;
    (void)a;
    (void)b;
    (void)x;
    (void)pc;
    return NULL;
}

unsigned int* return_0_3(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc) {
    (void)seq;
    (void)a;
    (void)b;
    (void)x;
    (void)pc;
    return NULL;
}

unsigned int* return_0_4(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc) {
    (void)seq;
    (void)a;
    (void)b;
    (void)x;
    (void)pc;
    return NULL;
}

unsigned int* return_0_5(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc) {
    (void)seq;
    (void)a;
    (void)b;
    (void)x;
    (void)pc;
    return NULL;
}

unsigned int* return_0_6(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc) {
    (void)seq;
    (void)a;
    (void)b;
    (void)x;
    (void)pc;
    return NULL;
}

unsigned int* return_0_7(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc) {
    (void)seq;
    (void)a;
    (void)b;
    (void)x;
    (void)pc;
    return NULL;
}

unsigned int* return_0_8(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc) {
    (void)seq;
    (void)a;
    (void)b;
    (void)x;
    (void)pc;
    return NULL;
}

unsigned int* return_0_9(struct _SEQ_T* seq, u32 a, u32 b, u32 x, unsigned int* pc) {
    (void)seq;
    (void)a;
    (void)b;
    (void)x;
    (void)pc;
    return NULL;
}
#undef E65D_BASE
#undef E65D_T
#undef E65D_TF
/* RKO (16/10/26 19:15) — T5.68 (personajes): fn_800E6A94(c), desde el asm (una llamada desde fn_800185D4 en tres de los
 * escenarios tools/pad/chr_vs_*.pad): GameState +0x860 = c, +0x864 = matriz del hueco 0 de c (fn_80114B0C con su +0x114 y
 * su +0x110 —no el +0x3C del +0x114—, sin alternativa; en crudo) y, si no es nula, +0x54 = 0, evento 0x1E en +0x58 y
 * mensaje 0x800 a las tareas de prioridad 0x10, una vez. */
int TskSendMsgTOT(int prio, int msg, int cnt);
void* fn_80114B0C(void* ap, void* mp, s32 i, s32 alt);
void fn_800E6A94(void* c);

void fn_800E6A94(void* c) {
    u32 j;

    ((gu32*)(lbl_8022342C + 0x860))->v = GADDR(c);
    j = GA_RAW(fn_80114B0C(DP(void, ((gu32*)((u8*)c + 0x114))->v), DP(void, ((gu32*)((u8*)c + 0x110))->v), 0, -1));
    ((gu32*)(lbl_8022342C + 0x864))->v = j;
    if (j == 0) return;
    ((gs32*)(lbl_8022342C + 0x54))->v = 0;
    ((gs32*)(lbl_8022342C + 0x58))->v = 0x1E;
    TskSendMsgTOT(0x10, 0x800, 1);
}

/* RKO (30/10/26 08:35) — T5.79 (P1): return_param_3, la entrada 0x0F de lbl_80212C40 (la VM de efectos, EFT_SEQ_Exec de
 * code_800f7a88.c), desde el asm (mr r3, r5): devuelve el pc sin avanzarlo, así que la VM volvería a ejecutar ese opcode
 * sin ceder (en la consola igual). Ningún escenario la alcanza; validada con ppcdiff. */
u32* return_param_3(void* t, void* reg, u32* pc);

u32* return_param_3(void* t, void* reg, u32* pc) {
    (void)t;
    (void)reg;
    return pc;
}
#endif
