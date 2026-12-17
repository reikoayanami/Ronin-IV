/* RKO (12/10/26 14:28) — T5.61: game/code_80133afc.c (0x80133AFC-0x80145BB4, G4NJDA; quinto tramo del hueco entre code_80114b74.c y code_80148418.c, hasta las entradas del personaje 0x16; sin parches de SCON4; decomp propio desde el asm de GNT4): manejadores por tipo de proyectil de lbl_80213490 (fn_80133AFC, fn_8013ED4C, fn_8013F5C0, fn_801430E8 y vecinos). En el DOL, su asm original; en el port, C de lo que se alcanza. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void HSD_Rand();
void MATH_atan2();
void PSMTXConcat();
void PSMTXCopy();
void PSMTXIdentity();
void PSMTXMultVec();
void PSMTXRotTrig();
void PSMTXTrans();
void PSVECCrossProduct();
void PSVECMag();
void TskSendMsg();
void TskSendMsgTOT();
void acos();
void fn_8001E990();
void fn_800421C4();
void fn_80042254();
void fn_8004F234();
void fn_8004F550();
void fn_80062090();
void fn_80063EE4();
void fn_80065C18();
void fn_80070CE8();
void fn_800E143C();
void fn_800E14F0();
void fn_800E151C();
void fn_800E1560();
void fn_800E413C();
void fn_800E415C();
void fn_80102A28();
void fn_80103088();
void fn_8010335C();
void fn_801062B0();
void fn_801067C4();
void fn_80107314();
void fn_801080FC();
void fn_801083B0();
void fn_80108674();
void fn_80108C7C();
void fn_80108D1C();
void fn_80108D6C();
void fn_80109278();
void fn_8010BE28();
void fn_8010BF54();
void fn_8010C084();
void fn_8010C100();
void fn_8010C448();
void fn_8010C47C();
void fn_801147EC();
void fn_8011482C();
void fn_80114AE4();
void fn_80114B0C();
void fn_8011D8C0();
void fn_801295E4();
void fn_80132300();
void fn_80132790();
void get_disable_water();
extern u8 lbl_80205088[];
extern u8 lbl_80205098[];
extern u8 lbl_8022342C[];
extern u8 lbl_802261C8[];
extern u8 lbl_802261D8[];
extern u8 lbl_80243A50[];
extern u8 lbl_8027703C[4];
extern u8 lbl_80277410[8];
extern u8 lbl_80277418[4];
extern const gf32 lbl_8027ACE0;
extern const gf32 lbl_8027ACE4;
extern const gf32 lbl_8027ACE8;
extern const gf32 lbl_8027ACEC;
extern const gf64 lbl_8027ACF0;
extern const gf32 lbl_8027ACF8;
extern const gf32 lbl_8027ACFC;
extern const gf32 lbl_8027AD00;
extern const gf64 lbl_8027AD08;
extern const gf64 lbl_8027AD10;
extern const gf32 lbl_8027AD18;
extern const gf32 lbl_8027AD1C;
extern const gf32 lbl_8027AD20;
extern const gf32 lbl_8027AD24;
extern const gf32 lbl_8027AD28;
extern const gf32 lbl_8027AD2C;
extern const gf64 lbl_8027AD30;
extern const gf32 lbl_8027AD38;
extern const gf32 lbl_8027AD3C;
extern const gf32 lbl_8027AD40;
extern const gf32 lbl_8027AD44;
extern const gf64 lbl_8027AD48;
extern const gf64 lbl_8027AD50;
extern const gf32 lbl_8027AD58;
extern const gf32 lbl_8027AD5C;
extern const gf32 lbl_8027AD60;
extern const gf64 lbl_8027AD68;
extern const gf64 lbl_8027AD70;
extern const gf32 lbl_8027AD78;
extern const gf32 lbl_8027AD7C;
extern const gf32 lbl_8027AD80;
extern const gf32 lbl_8027AD84;
extern const gf32 lbl_8027AD88;
extern const gf32 lbl_8027AD8C;
extern const gf32 lbl_8027AD90;
extern const gf32 lbl_8027AD94;
extern const gf32 lbl_8027AD98;
extern const gf32 lbl_8027AD9C;
extern const gf32 lbl_8027ADA0;
extern const gf32 lbl_8027ADA4;
extern const gf32 lbl_8027ADA8;
extern const gf32 lbl_8027ADAC;
extern const gf32 lbl_8027ADB0;
extern const gf32 lbl_8027ADB4;
extern const gf32 lbl_8027ADB8;
extern const gf32 lbl_8027ADBC;
extern const gf32 lbl_8027ADC0;
extern const gf32 lbl_8027ADC4;
extern const gf64 lbl_8027ADC8;
extern const gf32 lbl_8027ADD0;
extern const gf32 lbl_8027ADD4;
extern const gf32 lbl_8027ADD8;
extern const gf32 lbl_8027ADDC;
extern const gf64 lbl_8027ADE0;
extern const gf32 lbl_8027ADE8;
extern const gf32 lbl_8027ADEC;
extern const gf64 lbl_8027ADF0;
extern const gf32 lbl_8027ADF8;
extern const gf32 lbl_8027ADFC;
extern const gf32 lbl_8027AE00;
extern const gf32 lbl_8027AE04;
extern const gf64 lbl_8027AE08;
extern const gf32 lbl_8027AE10;
extern const gf32 lbl_8027AE14;
extern const gf32 lbl_8027AE18;
extern const gf64 lbl_8027AE20;
extern const gf64 lbl_8027AE28;
extern const gf32 lbl_8027AE30;
extern const gf32 lbl_8027AE34;
extern const gf64 lbl_8027AE38;
extern const gf32 lbl_8027AE40;
extern const gf32 lbl_8027AE44;
extern const gf32 lbl_8027AE48;
extern const gf32 lbl_8027AE4C;
extern const gf32 lbl_8027AE50;
extern const gf32 lbl_8027AE54;
extern const gf64 lbl_8027AE58;
extern const gf32 lbl_8027AE60;
extern const gf32 lbl_8027AE64;
extern const gf32 lbl_8027AE68;
extern const gf32 lbl_8027AE6C;
extern const gf32 lbl_8027AE70;
extern const gf32 lbl_8027AE74;
extern const gf32 lbl_8027AE78;
extern const gf64 lbl_8027AE80;
extern const gf32 lbl_8027AE88;
extern const gf32 lbl_8027AE8C;
extern const gf64 lbl_8027AE90;
extern const gf32 lbl_8027AE98;
extern const gf32 lbl_8027AE9C;
extern const gf32 lbl_8027AEA0;
extern const gf32 lbl_8027AEA4;
extern const gf32 lbl_8027AEA8;
extern const gf32 lbl_8027AEAC;
extern const gf32 lbl_8027AEB0;
extern const gf64 lbl_8027AEB8;
extern const gf64 lbl_8027AEC0;
extern const gf32 lbl_8027AEC8;
extern const gf32 lbl_8027AECC;
extern const gf32 lbl_8027AED0;
extern const gf64 lbl_8027AED8;
extern const gf32 lbl_8027AEE0;
extern const gf64 lbl_8027AEE8;
extern const gf64 lbl_8027AEF0;
extern const gf32 lbl_8027AEF8;
extern const gf64 lbl_8027AF00;
extern const gf32 lbl_8027AF08;
extern const gf32 lbl_8027AF0C;
extern const gf64 lbl_8027AF10;
extern const gf32 lbl_8027AF18;
extern const gf32 lbl_8027AF1C;
extern const gf32 lbl_8027AF20;
extern const gf32 lbl_8027AF24;
extern const gf32 lbl_8027AF28;
extern const gf32 lbl_8027AF2C;
extern const gf32 lbl_8027AF30;
extern const gf32 lbl_8027AF34;
extern const gf64 lbl_8027AF38;
extern const gf32 lbl_8027AF40;
extern const gf32 lbl_8027AF44;
extern const gf64 lbl_8027AF48;
extern const gf32 lbl_8027AF50;
extern const gf32 lbl_8027AF54;
extern const gf32 lbl_8027AF58;
extern const gf32 lbl_8027AF5C;
extern const gf64 lbl_8027AF60;
extern const gf32 lbl_8027AF68;
extern const gf32 lbl_8027AF6C;
extern const gf64 lbl_8027AF70;
extern const gf64 lbl_8027AF78;
extern const gf64 lbl_8027AF80;
extern const gf64 lbl_8027AF88;
extern const gf32 lbl_8027AF90;
extern const gf32 lbl_8027AF94;
extern const gf32 lbl_8027AF98;
extern const gf32 lbl_8027AF9C;
extern const gf32 lbl_8027AFA0;
extern const gf64 lbl_8027AFA8;
extern const gf64 lbl_8027AFB0;
extern const gf64 lbl_8027AFB8;
extern const gf64 lbl_8027AFC0;
extern const gf32 lbl_8027AFC8;
extern const gf32 lbl_8027AFCC;
extern const gf64 lbl_8027AFD0;
extern const gf32 lbl_8027AFD8;
extern const gf64 lbl_8027AFE0;
extern const gf32 lbl_8027AFE8;
extern const gf32 lbl_8027AFEC;
extern const gf32 lbl_8027AFF0;
extern const gf32 lbl_8027AFF4;
extern const gf32 lbl_8027AFF8;
extern const gf32 lbl_8027AFFC;
extern const gf32 lbl_8027B000;
extern const gf32 lbl_8027B004;
extern const gf32 lbl_8027B008;
extern const gf32 lbl_8027B00C;
extern const gf32 lbl_8027B010;
extern const gf32 lbl_8027B014;
extern const gf32 lbl_8027B018;
extern const gf32 lbl_8027B01C;
extern const gf32 lbl_8027B020;
extern const gf64 lbl_8027B028;
extern const gf64 lbl_8027B030;
extern const gf64 lbl_8027B038;
extern const gf32 lbl_8027B040;
extern const gf32 lbl_8027B044;
extern const gf32 lbl_8027B048;
extern const gf64 lbl_8027B050;
extern const gf32 lbl_8027B058;
extern const gf64 lbl_8027B060;
extern const gf64 lbl_8027B068;
extern const gf32 lbl_8027B070;
extern const gf32 lbl_8027B074;
extern const gf64 lbl_8027B078;
void play_hiki_or_hiki2_sound();
void psAddGeneratorAppSRT();
void psCreateGeneratorID();
void psKillFamily();
void sound_queue_add();
void fn_80133AFC();
void fn_80133F34();
void fn_80134308();
void fn_8013441C();
void fn_80134818();
void fn_80134CC0();
void fn_80135000();
void fn_801353B0();
void fn_801356E8();
void fn_80136744();
void fn_80136B10();
void fn_80137844();
void fn_80137E34();
void fn_8013815C();
void fn_8013894C();
void fn_801391A0();
void fn_801393F8();
void fn_801396FC();
void fn_801399D8();
void fn_80139E3C();
void fn_8013A200();
void fn_8013A50C();
void fn_8013ABE4();
void fn_8013B2A4();
void fn_8013BC0C();
void fn_8013C0A4();
void fn_8013D078();
void fn_8013E0E8();
void fn_8013E444();
void fn_8013ED4C();
void fn_8013F1A0();
void fn_8013F5C0();
void fn_8013FA28();
void fn_8013FE48();
void fn_80140494();
void fn_80140B50();
void fn_8014122C();
void fn_80141318();
void fn_801418A0();
void fn_80141A28();
void fn_80141D58();
void fn_801421C8();
void fn_80142600();
void fn_8014283C();
void fn_80142B20();
void fn_801430E8();
void fn_801440E8();
void fn_80144930();
void fn_801449BC();
void fn_80144E14();
void fn_80145AE8();
void fn_80145BAC();
void fn_80145BB0();

asm void fn_80133AFC() {
    nofralloc
    stwu r1, -0xb0(r1)
    mflr r0
    stw r0, 0xb4(r1)
    stmw r23, 0x8c(r1)
    mr r23, r3
    li r28, 0x0
    addi r29, r23, 0xc4
    lwz r0, 0xb8(r3)
    cmpwi r0, 0x32
    beq lbl_80133F1C
    bge lbl_80133B4C
    cmpwi r0, 0xa
    beq lbl_80133EB8
    bge lbl_80133B40
    cmpwi r0, 0x0
    beq lbl_80133B78
    b lbl_80133F1C
lbl_80133B40:
    cmpwi r0, 0x28
    beq lbl_80133F1C
    b lbl_80133F1C
lbl_80133B4C:
    cmpwi r0, 0xef
    beq lbl_80133EEC
    bge lbl_80133B68
    cmpwi r0, 0x3c
    beq lbl_80133F1C
    blt lbl_80133F1C
    b lbl_80133F1C
lbl_80133B68:
    cmpwi r0, 0xf1
    beq lbl_80133F10
    bge lbl_80133F1C
    b lbl_80133F08
lbl_80133B78:
    lwz r27, 0x4(r29)
    lwz r26, 0x14(r29)
    lwz r3, 0x114(r27)
    lha r5, 0x1c(r29)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r29)
    bl fn_80114B0C
    mr r0, r3
    addi r3, r1, 0x44
    mr r25, r0
    bl PSMTXIdentity
    lwz r0, 0x28(r29)
    addi r3, r1, 0x14
    lwz r6, 0x1b0(r27)
    li r4, 0x58
    subfic r7, r0, 0x4000
    lwz r5, 0x24(r29)
    addi r0, r7, 0x2
    lwz r8, lbl_8027703C(r13)
    srawi r7, r0, 2
    subf r6, r6, r5
    addi r0, r7, 0x1000
    rlwinm r5, r7, 2, 16, 29
    addis r24, r6, 0x1
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r8, r5
    lfsx f2, r8, r0
    addi r24, r24, -0x8000
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    addi r0, r24, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r31, r5, 2, 16, 29
    rlwinm r30, r0, 2, 16, 29
    lfsx f1, r6, r31
    lfsx f2, r6, r30
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lwz r4, lbl_8027703C(r13)
    addi r3, r1, 0x44
    lfs f7, 0xc(r25)
    lfsx f0, r4, r31
    lfs f2, 0x74(r29)
    lfsx f4, r4, r30
    fneg f1, f0
    fmuls f3, f2, f0
    lfs f5, 0x6c(r29)
    fmuls f0, f2, f4
    lfs f6, 0x1c(r25)
    lfs f2, 0x70(r29)
    fmadds f3, f5, f4, f3
    lfs f4, 0x2c(r25)
    fmadds f0, f5, f1, f0
    fadds f1, f6, f2
    stfs f6, 0xc(r1)
    fadds f2, f7, f3
    stfs f7, 0x8(r1)
    fadds f0, f4, f0
    stfs f2, 0x3c(r29)
    stfs f1, 0x40(r29)
    stfs f0, 0x44(r29)
    stfs f4, 0x10(r1)
    lwz r4, 0x3c(r26)
    stfs f2, 0x8(r1)
    addi r4, r4, 0x74
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    bl PSMTXCopy
    lwz r5, 0x3c(r26)
    li r0, 0x0
    lfs f0, lbl_8027ACE0(r2)
    mr r3, r25
    lwz r4, 0x0(r5)
    ori r4, r4, 0x20
    stw r4, 0x0(r5)
    lwz r5, lbl_8027703C(r13)
    lwz r4, 0x28(r29)
    lfs f2, 0x38(r29)
    addi r4, r4, 0x2
    lfsx f1, r5, r31
    srawi r4, r4, 2
    rlwinm r6, r4, 2, 16, 29
    fmuls f2, f2, f1
    lfsx f1, r5, r6
    addi r4, r4, 0x1000
    rlwinm r4, r4, 2, 16, 29
    fmuls f1, f2, f1
    stfs f1, 0x54(r29)
    lwz r5, lbl_8027703C(r13)
    lfs f2, 0x38(r29)
    lfsx f1, r5, r4
    fneg f1, f1
    fmuls f1, f2, f1
    stfs f1, 0x58(r29)
    lwz r4, lbl_8027703C(r13)
    lfs f3, 0x38(r29)
    lfsx f2, r4, r30
    lfsx f1, r4, r6
    fmuls f2, f3, f2
    fmuls f1, f2, f1
    stfs f1, 0x5c(r29)
    stw r24, 0x2c(r29)
    lwz r4, 0x28(r29)
    stw r4, 0x30(r29)
    lwz r4, 0x2c(r29)
    neg r4, r4
    stw r4, 0x30(r23)
    stw r0, 0x34(r23)
    stw r0, 0x38(r23)
    lwz r4, 0x58(r23)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    lbz r4, 0x8(r29)
    li r5, 0x0
    lwz r3, 0x978(r27)
    addi r4, r4, 0x4
    bl psCreateGeneratorID
    mr. r26, r3
    beq lbl_80133F1C
    li r4, 0x1
    bl psAddGeneratorAppSRT
    xoris r4, r24, 0x8000
    lis r0, 0x4330
    stw r4, 0x7c(r1)
    mr r23, r3
    lfs f2, lbl_8027ACE4(r2)
    li r3, 0x0
    stw r0, 0x78(r1)
    lfd f1, lbl_8027ACF0(r2)
    stfs f2, 0x24(r23)
    lfd f0, 0x78(r1)
    lfs f7, lbl_8027ACE0(r2)
    stfs f2, 0x28(r23)
    fsubs f0, f0, f1
    lfs f1, lbl_8027ACE8(r2)
    stfs f2, 0x2c(r23)
    fmuls f6, f1, f0
    stfs f7, 0x14(r23)
    stfs f6, 0x18(r23)
    stfs f7, 0x1c(r23)
    lwz r4, 0x1b0(r27)
    lwz r0, 0x24(r29)
    lwz r5, lbl_8027703C(r13)
    subf r4, r4, r0
    lfs f1, 0xac(r29)
    addi r0, r4, 0x2
    lfs f3, 0xa4(r29)
    srawi r4, r0, 2
    lfs f5, 0xc(r25)
    rlwinm r27, r4, 2, 16, 29
    stfs f7, 0x8(r1)
    lfsx f0, r5, r27
    addi r0, r4, 0x1000
    rlwinm r24, r0, 2, 16, 29
    lfs f4, 0x1c(r25)
    fmuls f0, f1, f0
    lfsx f2, r5, r24
    stfs f6, 0xc(r1)
    lfs f1, 0x2c(r25)
    fmadds f0, f3, f2, f0
    stfs f7, 0x10(r1)
    stfs f5, 0x8(r1)
    fadds f0, f5, f0
    stfs f4, 0xc(r1)
    stfs f1, 0x10(r1)
    stfs f0, 0x8(r1)
    bl fn_80062090
    lwz r3, lbl_8027703C(r13)
    frsp f0, f1
    lfs f3, 0xac(r29)
    lfsx f4, r3, r27
    lfsx f2, r3, r24
    fneg f4, f4
    lfs f5, 0xa4(r29)
    fmuls f3, f3, f2
    lfs f2, 0x8(r1)
    lfs f6, 0x10(r1)
    stfs f2, 0x8(r23)
    fmadds f2, f5, f4, f3
    stfs f0, 0xc(r23)
    fadds f0, f6, f2
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r23)
    stw r26, 0x94(r29)
    stfs f0, 0x10(r1)
    stw r23, 0x9c(r29)
    b lbl_80133F1C
lbl_80133EB8:
    lfs f0, 0x54(r29)
    mr r3, r29
    lfs f1, lbl_8027ACEC(r2)
    fmuls f0, f0, f1
    stfs f0, 0x54(r29)
    lfs f0, 0x58(r29)
    fmuls f0, f0, f1
    stfs f0, 0x58(r29)
    lfs f0, 0x5c(r29)
    fmuls f0, f0, f1
    stfs f0, 0x5c(r29)
    bl fn_8010C448
    b lbl_80133F1C
lbl_80133EEC:
    lwz r3, 0xc0(r23)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r23)
    bgt lbl_80133F1C
    lwz r0, 0xbc(r23)
    stw r0, 0xb8(r23)
    b lbl_80133F1C
lbl_80133F08:
    li r0, 0xf1
    stw r0, 0xb8(r23)
lbl_80133F10:
    li r0, -0x1
    li r28, 0x1
    stw r0, 0xb8(r23)
lbl_80133F1C:
    mr r3, r28
    lmw r23, 0x8c(r1)
    lwz r0, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void fn_80133F34() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stmw r25, 0x84(r1)
    mr r27, r3
    li r30, 0x0
    lwz r0, 0xb8(r3)
    lwz r31, 0xc8(r3)
    cmpwi r0, 0x32
    beq lbl_801342F0
    bge lbl_80133F9C
    cmpwi r0, 0xb
    beq lbl_80134270
    bge lbl_80133F84
    cmpwi r0, 0x0
    beq lbl_80133FC8
    blt lbl_801342F0
    cmpwi r0, 0xa
    bge lbl_8013419C
    b lbl_801342F0
lbl_80133F84:
    cmpwi r0, 0x28
    bge lbl_801342F0
    cmpwi r0, 0xd
    bge lbl_801342F0
    b lbl_801342AC
    b lbl_801342F0
lbl_80133F9C:
    cmpwi r0, 0xef
    beq lbl_801342C0
    bge lbl_80133FB8
    cmpwi r0, 0x3c
    beq lbl_801342F0
    blt lbl_801342F0
    b lbl_801342F0
lbl_80133FB8:
    cmpwi r0, 0xf1
    beq lbl_801342E4
    bge lbl_801342F0
    b lbl_801342DC
lbl_80133FC8:
    lwz r0, 0xec(r27)
    addi r3, r1, 0x50
    lwz r5, 0x1b0(r31)
    lwz r4, 0xe8(r27)
    subfic r25, r0, 0x4000
    lwz r29, 0xd8(r27)
    subf r28, r5, r4
    bl PSMTXIdentity
    addi r0, r25, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x20
    addi r0, r5, 0x1000
    li r4, 0x58
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x50
    addi r3, r1, 0x20
    mr r5, r4
    bl PSMTXConcat
    addi r0, r28, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x20
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r26, r5, 2, 16, 29
    rlwinm r25, r0, 2, 16, 29
    lfsx f1, r6, r26
    lfsx f2, r6, r25
    bl PSMTXRotTrig
    addi r4, r1, 0x50
    addi r3, r1, 0x20
    mr r5, r4
    bl PSMTXConcat
    lwz r3, 0x114(r31)
    lha r5, 0xe0(r27)
    lwz r4, 0x3c(r3)
    lha r6, 0xe2(r27)
    bl fn_80114B0C
    lwz r4, lbl_8027703C(r13)
    lfs f5, 0xc(r3)
    lfs f1, 0x138(r27)
    lfsx f0, r4, r26
    lfs f4, 0x1c(r3)
    fmuls f0, f1, f0
    lfs f2, 0x130(r27)
    lfsx f1, r4, r25
    lfs f3, 0x2c(r3)
    li r3, 0x0
    fmadds f0, f2, f1, f0
    stfs f5, 0x14(r1)
    fadds f0, f5, f0
    stfs f4, 0x18(r1)
    stfs f3, 0x1c(r1)
    stfs f0, 0x14(r1)
    bl fn_80062090
    lwz r4, lbl_8027703C(r13)
    addi r3, r1, 0x50
    lfs f0, 0x134(r27)
    lfsx f3, r4, r26
    lfs f2, 0x138(r27)
    fadds f5, f0, f1
    lfsx f0, r4, r25
    fneg f3, f3
    lfs f4, 0x130(r27)
    fmuls f1, f2, f0
    lfs f0, 0x14(r1)
    lfs f2, 0x1c(r1)
    stfs f0, 0x100(r27)
    fmadds f0, f4, f3, f1
    stfs f5, 0x104(r27)
    fadds f0, f2, f0
    stfs f5, 0x18(r1)
    stfs f0, 0x108(r27)
    lwz r4, 0x3c(r29)
    stfs f0, 0x1c(r1)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r3, 0x3c(r29)
    li r4, 0x0
    li r5, 0x0
    lwz r0, 0x0(r3)
    ori r0, r0, 0x20
    stw r0, 0x0(r3)
    stw r28, 0xf0(r27)
    lwz r0, 0xec(r27)
    stw r0, 0xf4(r27)
    lwz r0, 0xf0(r27)
    neg r0, r0
    stw r0, 0x30(r27)
    stw r4, 0x34(r27)
    stw r4, 0x38(r27)
    lwz r0, 0x0(r29)
    ori r0, r0, 0x40
    stw r0, 0x0(r29)
    b lbl_80134170
lbl_80134158:
    lwz r3, 0x3c(r29)
    addi r5, r5, 0x1
    lwzx r0, r3, r4
    ori r0, r0, 0x2
    stwx r0, r3, r4
    addi r4, r4, 0xb4
lbl_80134170:
    lwz r0, 0x38(r29)
    cmpw r5, r0
    blt lbl_80134158
    lwz r4, 0x3c(r29)
    mr r3, r29
    lfs f1, lbl_8027ACFC(r2)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x0(r4)
    bl fn_80063EE4
    b lbl_801342F0
lbl_8013419C:
    lwz r3, 0x114(r31)
    lha r5, 0xe0(r27)
    lwz r4, 0x3c(r3)
    lha r6, 0xe2(r27)
    bl fn_80114B0C
    lwz r4, 0xf0(r27)
    lfs f5, 0xc(r3)
    addi r0, r4, 0x2
    lfs f4, 0x1c(r3)
    srawi r4, r0, 2
    lwz r5, lbl_8027703C(r13)
    rlwinm r0, r4, 2, 16, 29
    lfs f3, 0x2c(r3)
    lfs f1, 0x138(r27)
    addi r3, r4, 0x1000
    lfsx f0, r5, r0
    rlwinm r0, r3, 2, 16, 29
    lfs f2, 0x130(r27)
    li r3, 0x0
    fmuls f0, f1, f0
    lfsx f1, r5, r0
    stfs f5, 0x8(r1)
    fmadds f0, f2, f1, f0
    stfs f4, 0xc(r1)
    stfs f3, 0x10(r1)
    fadds f0, f5, f0
    stfs f0, 0x8(r1)
    bl fn_80062090
    lwz r3, 0xf0(r27)
    lfs f0, 0x134(r27)
    addi r0, r3, 0x2
    lwz r4, lbl_8027703C(r13)
    srawi r3, r0, 2
    fadds f5, f0, f1
    addi r0, r3, 0x1000
    lfs f2, 0x138(r27)
    rlwinm r3, r3, 2, 16, 29
    lfs f4, 0x130(r27)
    rlwinm r0, r0, 2, 16, 29
    lfsx f0, r4, r3
    lfsx f1, r4, r0
    fneg f3, f0
    lfs f0, 0x8(r1)
    fmuls f1, f2, f1
    lfs f2, 0x10(r1)
    stfs f0, 0x100(r27)
    fmadds f0, f4, f3, f1
    stfs f5, 0x104(r27)
    stfs f5, 0xc(r1)
    fadds f0, f2, f0
    stfs f0, 0x10(r1)
    stfs f0, 0x108(r27)
    b lbl_801342F0
lbl_80134270:
    lwz r3, 0x5c(r27)
    cmplwi r3, 0x0
    beq lbl_801342F0
    lwz r3, 0x6c(r3)
    cmplwi r3, 0x0
    beq lbl_801342F0
    lha r0, 0xc4(r3)
    cmpwi r0, 0x3d
    bne lbl_801342F0
    lis r3, 0xc000
    lwz r4, 0x130(r31)
    subi r0, r3, 0x5
    and r0, r4, r0
    stw r0, 0x130(r31)
    b lbl_801342F0
lbl_801342AC:
    lwz r0, 0x130(r31)
    oris r0, r0, 0x4000
    ori r0, r0, 0x4
    stw r0, 0x130(r31)
    b lbl_801342F0
lbl_801342C0:
    lwz r3, 0xc0(r27)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r27)
    bgt lbl_801342F0
    lwz r0, 0xbc(r27)
    stw r0, 0xb8(r27)
    b lbl_801342F0
lbl_801342DC:
    li r0, 0xf1
    stw r0, 0xb8(r27)
lbl_801342E4:
    li r0, -0x1
    li r30, 0x1
    stw r0, 0xb8(r27)
lbl_801342F0:
    mr r3, r30
    lmw r25, 0x84(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_80134308() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    li r5, 0x8
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    stw r30, 0x38(r1)
    stw r29, 0x34(r1)
    mr r29, r4
    stw r28, 0x30(r1)
    mr r28, r3
    lwz r3, 0xc8(r3)
    lbz r4, 0xcc(r28)
    lwz r30, 0xd8(r28)
    lwz r3, 0x978(r3)
    addi r4, r4, 0x4
    bl psCreateGeneratorID
    mr. r31, r3
    beq lbl_801343FC
    li r4, 0x1
    bl psAddGeneratorAppSRT
    lwz r4, 0xf4(r28)
    lis r5, 0x4330
    lwz r7, 0xf0(r28)
    mulli r0, r29, 0xb4
    subfic r6, r4, 0x4000
    lfs f1, lbl_8027ACFC(r2)
    xoris r4, r7, 0x8000
    stw r5, 0x18(r1)
    xoris r6, r6, 0x8000
    stw r6, 0x1c(r1)
    lfd f4, lbl_8027AD08(r2)
    lfd f0, 0x18(r1)
    stw r4, 0x24(r1)
    fsubs f2, f0, f4
    lfs f5, lbl_8027ACF8(r2)
    stw r5, 0x20(r1)
    lfs f0, lbl_8027AD00(r2)
    fmuls f3, f5, f2
    lfd f2, 0x20(r1)
    stfs f1, 0x10(r1)
    fsubs f2, f2, f4
    stfs f3, 0x14(r3)
    fmuls f2, f5, f2
    stfs f3, 0x8(r1)
    stfs f2, 0x18(r3)
    stfs f1, 0x1c(r3)
    lwz r4, 0x3c(r30)
    stfs f2, 0xc(r1)
    add r4, r4, r0
    lwz r4, 0xa8(r4)
    lfs f1, 0x50(r4)
    stfs f1, 0x8(r3)
    lfs f1, 0x60(r4)
    stfs f1, 0xc(r3)
    lfs f1, 0x70(r4)
    stfs f1, 0x10(r3)
    stfs f0, 0x24(r3)
    stfs f0, 0x28(r3)
    stfs f0, 0x2c(r3)
    stw r31, 0x158(r28)
    stw r3, 0x160(r28)
lbl_801343FC:
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    lwz r29, 0x34(r1)
    lwz r28, 0x30(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8013441C() {
    nofralloc
    stwu r1, -0xb0(r1)
    mflr r0
    stw r0, 0xb4(r1)
    stmw r26, 0x98(r1)
    mr r28, r3
    li r31, 0x0
    lwz r0, 0xb8(r3)
    cmpwi r0, 0x32
    beq lbl_80134800
    bge lbl_80134468
    cmpwi r0, 0xa
    beq lbl_80134660
    bge lbl_8013445C
    cmpwi r0, 0x0
    beq lbl_80134494
    b lbl_80134800
lbl_8013445C:
    cmpwi r0, 0x2a
    bge lbl_80134800
    b lbl_80134800
lbl_80134468:
    cmpwi r0, 0xef
    beq lbl_801347D0
    bge lbl_80134484
    cmpwi r0, 0x3c
    beq lbl_80134800
    blt lbl_80134800
    b lbl_80134800
lbl_80134484:
    cmpwi r0, 0xf1
    beq lbl_801347F4
    bge lbl_80134800
    b lbl_801347EC
lbl_80134494:
    lwz r30, 0xc8(r28)
    addi r3, r1, 0x50
    lwz r0, 0xec(r28)
    lwz r5, 0x1b0(r30)
    lwz r4, 0xe8(r28)
    subfic r26, r0, 0x4000
    lwz r29, 0xd8(r28)
    subf r27, r5, r4
    bl PSMTXIdentity
    addi r0, r26, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x20
    addi r0, r5, 0x1000
    li r4, 0x58
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x50
    addi r3, r1, 0x20
    mr r5, r4
    bl PSMTXConcat
    addi r0, r27, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x20
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r27, r5, 2, 16, 29
    rlwinm r26, r0, 2, 16, 29
    lfsx f1, r6, r27
    lfsx f2, r6, r26
    bl PSMTXRotTrig
    addi r4, r1, 0x50
    addi r3, r1, 0x20
    mr r5, r4
    bl PSMTXConcat
    lwz r3, 0x114(r30)
    lha r5, 0xe0(r28)
    lwz r4, 0x3c(r3)
    lha r6, 0xe2(r28)
    bl fn_80114B0C
    lwz r4, lbl_8027703C(r13)
    lfs f8, 0xc(r3)
    lfsx f0, r4, r27
    lfs f3, 0x138(r28)
    lfsx f4, r4, r26
    fneg f1, f0
    fmuls f2, f3, f0
    lfs f5, 0x130(r28)
    fmuls f0, f3, f4
    lfs f7, 0x1c(r3)
    lfs f6, 0x2c(r3)
    fmadds f3, f5, f4, f2
    lfs f2, 0x134(r28)
    fmadds f0, f5, f1, f0
    stfs f8, 0x14(r1)
    addi r3, r1, 0x50
    fadds f3, f8, f3
    fadds f1, f7, f2
    stfs f7, 0x18(r1)
    fadds f0, f6, f0
    stfs f3, 0x100(r28)
    stfs f1, 0x104(r28)
    stfs f0, 0x108(r28)
    stfs f6, 0x1c(r1)
    lwz r4, 0x3c(r29)
    stfs f3, 0x14(r1)
    addi r4, r4, 0x74
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl PSMTXCopy
    lwz r3, 0x3c(r29)
    li r4, 0x0
    li r5, 0x0
    lwz r0, 0x0(r3)
    ori r0, r0, 0x20
    stw r0, 0x0(r3)
    lwz r3, 0x1b0(r30)
    lwz r0, 0xe8(r28)
    subf r0, r3, r0
    stw r0, 0xf0(r28)
    lwz r0, 0xec(r28)
    stw r0, 0xf4(r28)
    lwz r0, 0xf0(r28)
    neg r0, r0
    stw r0, 0x30(r28)
    stw r4, 0x34(r28)
    stw r4, 0x38(r28)
    lwz r0, 0x0(r29)
    ori r0, r0, 0x40
    stw r0, 0x0(r29)
    b lbl_80134628
lbl_80134610:
    lwz r3, 0x3c(r29)
    addi r5, r5, 0x1
    lwzx r0, r3, r4
    ori r0, r0, 0x2
    stwx r0, r3, r4
    addi r4, r4, 0xb4
lbl_80134628:
    lwz r0, 0x38(r29)
    cmpw r5, r0
    blt lbl_80134610
    lwz r4, 0x3c(r29)
    mr r3, r29
    lfs f1, lbl_8027ACFC(r2)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x0(r4)
    bl fn_80063EE4
    li r0, 0x0
    stw r0, 0x180(r28)
    stw r0, 0x184(r28)
    b lbl_80134800
lbl_80134660:
    lwz r0, 0x180(r28)
    lwz r3, 0xc8(r28)
    cmpwi r0, 0x0
    beq lbl_80134778
    lbz r4, 0xcc(r28)
    li r5, 0x4
    lwz r3, 0x978(r3)
    addi r4, r4, 0x4
    bl psCreateGeneratorID
    mr. r29, r3
    beq lbl_80134770
    li r4, 0x1
    bl psAddGeneratorAppSRT
    lwz r0, 0xf4(r28)
    lis r6, 0x4330
    lwz r4, 0xf0(r28)
    subfic r0, r0, 0x4000
    lfs f1, lbl_8027ACFC(r2)
    xoris r0, r0, 0x8000
    xoris r5, r4, 0x8000
    stw r0, 0x84(r1)
    addi r0, r4, 0x2
    srawi r4, r0, 2
    lfd f5, lbl_8027AD08(r2)
    stw r6, 0x80(r1)
    addi r0, r4, 0x1000
    lfs f6, lbl_8027ACF8(r2)
    rlwinm r4, r4, 2, 16, 29
    lfd f0, 0x80(r1)
    rlwinm r0, r0, 2, 16, 29
    stw r5, 0x8c(r1)
    fsubs f2, f0, f5
    lfd f3, lbl_8027AD10(r2)
    stw r6, 0x88(r1)
    lfs f0, lbl_8027AD00(r2)
    fmuls f4, f6, f2
    lfd f2, 0x88(r1)
    stfs f1, 0x10(r1)
    fsubs f2, f2, f5
    stfs f4, 0x14(r3)
    fmuls f2, f6, f2
    stfs f4, 0x8(r1)
    stfs f2, 0x18(r3)
    stfs f1, 0x1c(r3)
    lfs f1, 0x100(r28)
    stfs f2, 0xc(r1)
    stfs f1, 0x8(r3)
    lfs f1, 0x104(r28)
    stfs f1, 0xc(r3)
    lfs f1, 0x108(r28)
    stfs f1, 0x10(r3)
    lwz r5, lbl_8027703C(r13)
    lfs f1, 0x8(r3)
    lfsx f2, r5, r4
    fmadd f1, f3, f2, f1
    frsp f1, f1
    stfs f1, 0x8(r3)
    lwz r4, lbl_8027703C(r13)
    lfs f1, 0x10(r3)
    lfsx f2, r4, r0
    fmadd f1, f3, f2, f1
    frsp f1, f1
    stfs f1, 0x10(r3)
    stfs f0, 0x24(r3)
    stfs f0, 0x28(r3)
    stfs f0, 0x2c(r3)
    stw r29, 0x158(r28)
    stw r3, 0x160(r28)
lbl_80134770:
    li r0, 0x0
    stw r0, 0x180(r28)
lbl_80134778:
    lwz r0, 0x184(r28)
    cmpwi r0, 0x0
    beq lbl_80134800
    li r26, 0x0
lbl_80134788:
    mr r3, r28
    li r4, 0x6
    bl fn_80134308
    mr r3, r28
    li r4, 0x7
    bl fn_80134308
    mr r3, r28
    li r4, 0x8
    bl fn_80134308
    mr r3, r28
    li r4, 0x9
    bl fn_80134308
    addi r26, r26, 0x1
    cmpwi r26, 0x2
    blt lbl_80134788
    li r0, 0x0
    stw r0, 0x184(r28)
    b lbl_80134800
lbl_801347D0:
    lwz r3, 0xc0(r28)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r28)
    bgt lbl_80134800
    lwz r0, 0xbc(r28)
    stw r0, 0xb8(r28)
    b lbl_80134800
lbl_801347EC:
    li r0, 0xf1
    stw r0, 0xb8(r28)
lbl_801347F4:
    li r0, -0x1
    li r31, 0x1
    stw r0, 0xb8(r28)
lbl_80134800:
    mr r3, r31
    lmw r26, 0x98(r1)
    lwz r0, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void fn_80134818() {
    nofralloc
    stwu r1, -0xb0(r1)
    mflr r0
    stw r0, 0xb4(r1)
    stmw r25, 0x94(r1)
    mr r26, r3
    li r30, 0x0
    addi r31, r26, 0xc4
    lwz r0, 0xb8(r3)
    cmpwi r0, 0x28
    beq lbl_80134CA8
    bge lbl_80134874
    cmpwi r0, 0xf
    beq lbl_80134B74
    bge lbl_80134868
    cmpwi r0, 0xa
    beq lbl_80134C58
    bge lbl_80134CA8
    cmpwi r0, 0x0
    beq lbl_801348B0
    b lbl_80134CA8
lbl_80134868:
    cmpwi r0, 0x14
    beq lbl_80134C64
    b lbl_80134CA8
lbl_80134874:
    cmpwi r0, 0xee
    beq lbl_80134CA8
    bge lbl_80134898
    cmpwi r0, 0x3c
    beq lbl_80134CA8
    bge lbl_80134CA8
    cmpwi r0, 0x32
    beq lbl_80134CA8
    b lbl_80134CA8
lbl_80134898:
    cmpwi r0, 0xf1
    beq lbl_80134C9C
    bge lbl_80134CA8
    cmpwi r0, 0xf0
    bge lbl_80134C94
    b lbl_80134C78
lbl_801348B0:
    lwz r29, 0x4(r31)
    lwz r28, 0x14(r31)
    lwz r3, 0x114(r29)
    lha r5, 0x1c(r31)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r31)
    bl fn_80114B0C
    mr r0, r3
    addi r3, r1, 0x50
    mr r27, r0
    bl PSMTXIdentity
    lwz r0, 0x28(r31)
    addi r3, r1, 0x20
    lwz r6, 0x1b0(r29)
    li r4, 0x58
    subfic r5, r0, 0x4000
    lwz r8, lbl_8027703C(r13)
    addi r0, r5, 0x2
    lwz r5, 0x24(r31)
    srawi r7, r0, 2
    addi r0, r7, 0x1000
    subf r25, r6, r5
    rlwinm r5, r7, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r8, r5
    lfsx f2, r8, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x50
    addi r3, r1, 0x20
    mr r5, r4
    bl PSMTXConcat
    addi r0, r25, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x20
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x50
    addi r3, r1, 0x20
    mr r5, r4
    bl PSMTXConcat
    lwz r4, 0x1b0(r29)
    addi r3, r1, 0x50
    lwz r0, 0x24(r31)
    lfs f9, 0xc(r27)
    subf r4, r4, r0
    lfs f8, 0x1c(r27)
    addi r0, r4, 0x2
    lwz r5, lbl_8027703C(r13)
    srawi r4, r0, 2
    lfs f2, 0x70(r31)
    rlwinm r0, r4, 2, 16, 29
    lfs f4, 0x74(r31)
    lfsx f0, r5, r0
    addi r0, r4, 0x1000
    rlwinm r0, r0, 2, 16, 29
    lfs f7, 0x2c(r27)
    fmuls f3, f4, f0
    lfsx f5, r5, r0
    lfs f6, 0x6c(r31)
    fneg f1, f0
    fmuls f0, f4, f5
    stfs f9, 0x14(r1)
    fmadds f3, f6, f5, f3
    stfs f8, 0x18(r1)
    fmadds f0, f6, f1, f0
    fadds f2, f8, f2
    stfs f7, 0x1c(r1)
    fadds f1, f9, f3
    fadds f0, f7, f0
    stfs f2, 0x18(r1)
    stfs f1, 0x3c(r31)
    stfs f2, 0x40(r31)
    stfs f0, 0x44(r31)
    lwz r4, 0x3c(r28)
    stfs f1, 0x14(r1)
    addi r4, r4, 0x74
    stfs f0, 0x1c(r1)
    bl PSMTXCopy
    lwz r6, 0x3c(r28)
    li r0, 0x0
    lfs f1, lbl_8027AD00(r2)
    mr r3, r31
    lwz r5, 0x0(r6)
    li r4, 0x0
    ori r5, r5, 0x20
    stw r5, 0x0(r6)
    lwz r7, 0x1b0(r29)
    lwz r6, 0x24(r31)
    lwz r5, 0x28(r31)
    subf r6, r7, r6
    lwz r7, lbl_8027703C(r13)
    addi r6, r6, 0x2
    addi r5, r5, 0x2
    srawi r9, r6, 2
    lfs f2, 0x38(r31)
    rlwinm r6, r9, 2, 16, 29
    srawi r5, r5, 2
    lfsx f0, r7, r6
    addi r6, r5, 0x1000
    rlwinm r8, r5, 2, 16, 29
    addi r5, r9, 0x1000
    fmuls f2, f2, f0
    lfsx f0, r7, r8
    rlwinm r6, r6, 2, 16, 29
    rlwinm r5, r5, 2, 16, 29
    fmuls f0, f2, f0
    stfs f0, 0x54(r31)
    lwz r7, lbl_8027703C(r13)
    lfs f2, 0x38(r31)
    lfsx f0, r7, r6
    fneg f0, f0
    fmuls f0, f2, f0
    stfs f0, 0x58(r31)
    lwz r6, lbl_8027703C(r13)
    lfs f3, 0x38(r31)
    lfsx f2, r6, r5
    lfsx f0, r6, r8
    fmuls f2, f3, f2
    fmuls f0, f2, f0
    stfs f0, 0x5c(r31)
    lwz r6, 0x1b0(r29)
    lwz r5, 0x24(r31)
    subf r5, r6, r5
    stw r5, 0x2c(r31)
    lwz r5, 0x28(r31)
    stw r5, 0x30(r31)
    lwz r5, 0x2c(r31)
    neg r5, r5
    stw r5, 0x30(r26)
    stw r0, 0x34(r26)
    stw r0, 0x38(r26)
    bl fn_8010C47C
    lwz r4, 0x58(r26)
    mr r3, r27
    lfs f0, lbl_8027ACFC(r2)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    lwz r0, 0x0(r28)
    li r5, 0x0
    li r4, 0x0
    ori r0, r0, 0x40
    stw r0, 0x0(r28)
    b lbl_80134B48
lbl_80134B30:
    lwz r3, 0x3c(r28)
    addi r5, r5, 0x1
    lwzx r0, r3, r4
    ori r0, r0, 0x2
    stwx r0, r3, r4
    addi r4, r4, 0xb4
lbl_80134B48:
    lwz r0, 0x38(r28)
    cmpw r5, r0
    blt lbl_80134B30
    lwz r4, 0x3c(r28)
    mr r3, r28
    lfs f1, lbl_8027ACFC(r2)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x0(r4)
    bl fn_80063EE4
    b lbl_80134CA8
lbl_80134B74:
    lwz r3, 0x4(r31)
    li r5, 0x0
    lbz r4, 0x8(r31)
    lwz r3, 0x978(r3)
    addi r4, r4, 0x4
    bl psCreateGeneratorID
    mr. r27, r3
    beq lbl_80134C50
    li r4, 0x1
    bl psAddGeneratorAppSRT
    lfs f2, lbl_8027AD18(r2)
    lis r0, 0x4330
    lfs f1, 0x34(r31)
    lfs f0, lbl_8027ACFC(r2)
    fmuls f1, f2, f1
    stw r0, 0x80(r1)
    lfd f3, lbl_8027AD08(r2)
    stw r0, 0x88(r1)
    lfs f4, lbl_8027ACF8(r2)
    stfs f1, 0x24(r3)
    stfs f1, 0x28(r3)
    stfs f1, 0x2c(r3)
    lwz r4, 0x30(r31)
    lwz r5, 0x2c(r31)
    subi r0, r4, 0x4000
    stfs f0, 0x10(r1)
    xoris r4, r0, 0x8000
    xoris r0, r5, 0x8000
    stw r4, 0x84(r1)
    stw r0, 0x8c(r1)
    lfd f2, 0x80(r1)
    lfd f1, 0x88(r1)
    fsubs f2, f2, f3
    fsubs f1, f1, f3
    fmuls f2, f4, f2
    fmuls f1, f4, f1
    stfs f2, 0x14(r3)
    stfs f1, 0x18(r3)
    stfs f0, 0x1c(r3)
    lwz r4, 0x14(r31)
    stfs f2, 0x8(r1)
    lwz r4, 0x3c(r4)
    stfs f1, 0xc(r1)
    lwz r4, 0x42c(r4)
    lfs f2, 0x50(r4)
    lfs f1, 0x60(r4)
    lfs f0, 0x70(r4)
    stfs f2, 0x8(r1)
    stfs f2, 0x8(r3)
    stfs f1, 0xc(r3)
    stfs f0, 0x10(r3)
    stw r27, 0x94(r31)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    stw r3, 0x9c(r31)
lbl_80134C50:
    li r0, 0xa
    stw r0, 0xb8(r26)
lbl_80134C58:
    mr r3, r31
    bl fn_8010C448
    b lbl_80134CA8
lbl_80134C64:
    lfs f1, lbl_8027AD1C(r2)
    mr r3, r31
    li r4, 0x0
    bl fn_8010C47C
    b lbl_80134CA8
lbl_80134C78:
    lwz r3, 0xc0(r26)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r26)
    bgt lbl_80134CA8
    lwz r0, 0xbc(r26)
    stw r0, 0xb8(r26)
    b lbl_80134CA8
lbl_80134C94:
    li r0, 0xf1
    stw r0, 0xb8(r26)
lbl_80134C9C:
    li r0, -0x1
    li r30, 0x1
    stw r0, 0xb8(r26)
lbl_80134CA8:
    mr r3, r30
    lmw r25, 0x94(r1)
    lwz r0, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void fn_80134CC0() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stmw r24, 0x80(r1)
    mr r26, r3
    li r30, 0x0
    addi r31, r26, 0xc4
    lwz r0, 0xb8(r3)
    cmpwi r0, 0x32
    beq lbl_80134FE8
    bge lbl_80134D1C
    cmpwi r0, 0xf
    beq lbl_80134FA4
    bge lbl_80134D10
    cmpwi r0, 0xa
    beq lbl_80134FE8
    bge lbl_80134FE8
    cmpwi r0, 0x0
    beq lbl_80134D48
    b lbl_80134FE8
lbl_80134D10:
    cmpwi r0, 0x28
    beq lbl_80134FE8
    b lbl_80134FE8
lbl_80134D1C:
    cmpwi r0, 0xef
    beq lbl_80134FB8
    bge lbl_80134D38
    cmpwi r0, 0x3c
    beq lbl_80134FE8
    blt lbl_80134FE8
    b lbl_80134FE8
lbl_80134D38:
    cmpwi r0, 0xf1
    beq lbl_80134FDC
    bge lbl_80134FE8
    b lbl_80134FD4
lbl_80134D48:
    lwz r29, 0x4(r31)
    lwz r28, 0x14(r31)
    lwz r3, 0x114(r29)
    lha r5, 0x1c(r31)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r31)
    bl fn_80114B0C
    mr r0, r3
    addi r3, r1, 0x44
    mr r27, r0
    bl PSMTXIdentity
    lwz r0, 0x28(r31)
    addi r3, r1, 0x14
    lwz r6, 0x1b0(r29)
    li r4, 0x58
    subfic r5, r0, 0x4000
    lwz r8, lbl_8027703C(r13)
    addi r0, r5, 0x2
    lwz r5, 0x24(r31)
    srawi r7, r0, 2
    addi r0, r7, 0x1000
    subf r24, r6, r5
    rlwinm r5, r7, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r8, r5
    lfsx f2, r8, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    addi r0, r24, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lwz r4, 0x1b0(r29)
    li r3, 0x0
    lwz r0, 0x24(r31)
    lfs f5, 0xc(r27)
    subf r4, r4, r0
    lfs f4, 0x1c(r27)
    addi r0, r4, 0x2
    lwz r5, lbl_8027703C(r13)
    srawi r4, r0, 2
    lfs f3, 0x2c(r27)
    rlwinm r24, r4, 2, 16, 29
    lfs f1, 0x74(r31)
    lfsx f0, r5, r24
    addi r0, r4, 0x1000
    rlwinm r25, r0, 2, 16, 29
    lfs f2, 0x6c(r31)
    fmuls f0, f1, f0
    lfsx f1, r5, r25
    stfs f5, 0x8(r1)
    fmadds f0, f2, f1, f0
    stfs f4, 0xc(r1)
    stfs f3, 0x10(r1)
    fadds f0, f5, f0
    stfs f0, 0x8(r1)
    bl fn_80062090
    lwz r4, lbl_8027703C(r13)
    frsp f0, f1
    lfs f3, 0x74(r31)
    addi r3, r1, 0x44
    lfsx f4, r4, r24
    lfsx f2, r4, r25
    fneg f4, f4
    lfs f5, 0x6c(r31)
    fmuls f3, f3, f2
    lfs f2, 0x8(r1)
    lfs f6, 0x10(r1)
    stfs f2, 0x3c(r31)
    fmadds f2, f5, f4, f3
    stfs f0, 0x40(r31)
    fadds f0, f6, f2
    stfs f1, 0xc(r1)
    stfs f0, 0x44(r31)
    lwz r4, 0x3c(r28)
    stfs f0, 0x10(r1)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r6, 0x3c(r28)
    li r0, 0x0
    lfs f1, lbl_8027AD00(r2)
    mr r3, r31
    lwz r5, 0x0(r6)
    li r4, 0x0
    ori r5, r5, 0x20
    stw r5, 0x0(r6)
    lwz r6, 0x1b0(r29)
    lwz r5, 0x24(r31)
    subf r5, r6, r5
    stw r5, 0x2c(r31)
    lwz r5, 0x28(r31)
    stw r5, 0x30(r31)
    lwz r5, 0x2c(r31)
    neg r5, r5
    stw r5, 0x30(r26)
    stw r0, 0x34(r26)
    stw r0, 0x38(r26)
    bl fn_8010C47C
    lwz r4, 0x58(r26)
    mr r3, r27
    lfs f0, lbl_8027ACFC(r2)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    lwz r0, 0x0(r28)
    li r5, 0x0
    li r4, 0x0
    ori r0, r0, 0x40
    stw r0, 0x0(r28)
    b lbl_80134F78
lbl_80134F60:
    lwz r3, 0x3c(r28)
    addi r5, r5, 0x1
    lwzx r0, r3, r4
    ori r0, r0, 0x2
    stwx r0, r3, r4
    addi r4, r4, 0xb4
lbl_80134F78:
    lwz r0, 0x38(r28)
    cmpw r5, r0
    blt lbl_80134F60
    lwz r4, 0x3c(r28)
    mr r3, r28
    lfs f1, lbl_8027ACFC(r2)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x0(r4)
    bl fn_80063EE4
    b lbl_80134FE8
lbl_80134FA4:
    lfs f1, lbl_8027AD20(r2)
    mr r3, r31
    li r4, 0x0
    bl fn_8010C47C
    b lbl_80134FE8
lbl_80134FB8:
    lwz r3, 0xc0(r26)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r26)
    bgt lbl_80134FE8
    lwz r0, 0xbc(r26)
    stw r0, 0xb8(r26)
    b lbl_80134FE8
lbl_80134FD4:
    li r0, 0xf1
    stw r0, 0xb8(r26)
lbl_80134FDC:
    li r0, -0x1
    li r30, 0x1
    stw r0, 0xb8(r26)
lbl_80134FE8:
    mr r3, r30
    lmw r24, 0x80(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_80135000() {
    nofralloc
    stwu r1, -0xb0(r1)
    mflr r0
    stw r0, 0xb4(r1)
    stfd f31, 0xa0(r1)
    psq_st f31, 0xa8(r1), 0, 0
    stmw r24, 0x80(r1)
    mr r27, r3
    li r30, 0x0
    lwz r0, 0xb8(r3)
    addi r31, r27, 0xc4
    cmpwi r0, 0x28
    beq lbl_80135390
    bge lbl_80135064
    cmpwi r0, 0xf
    beq lbl_80135390
    bge lbl_80135058
    cmpwi r0, 0xa
    beq lbl_80135354
    bge lbl_80135390
    cmpwi r0, 0x0
    beq lbl_801350A0
    b lbl_80135390
lbl_80135058:
    cmpwi r0, 0x14
    beq lbl_801352F8
    b lbl_80135390
lbl_80135064:
    cmpwi r0, 0xee
    beq lbl_80135390
    bge lbl_80135088
    cmpwi r0, 0x3c
    beq lbl_80135390
    bge lbl_80135390
    cmpwi r0, 0x32
    beq lbl_80135390
    b lbl_80135390
lbl_80135088:
    cmpwi r0, 0xf1
    beq lbl_80135384
    bge lbl_80135390
    cmpwi r0, 0xf0
    bge lbl_8013537C
    b lbl_80135360
lbl_801350A0:
    lwz r4, 0x4(r31)
    addi r3, r1, 0x8
    lwz r28, 0x14(r31)
    lwz r29, 0x40(r4)
    lfs f1, 0x19c(r4)
    lfs f0, 0x19c(r29)
    fsubs f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x1a0(r4)
    lfs f0, 0x1a0(r29)
    fsubs f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0x1a4(r4)
    lfs f0, 0x1a4(r29)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    bl fn_80042254
    lwz r0, 0x28(r31)
    mr r26, r3
    addi r3, r1, 0x44
    subfic r24, r0, 0x4000
    bl PSMTXIdentity
    addi r0, r24, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x58
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    addi r0, r26, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r25, r5, 2, 16, 29
    rlwinm r24, r0, 2, 16, 29
    lfsx f1, r6, r25
    lfsx f2, r6, r24
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    li r3, 0x2
    bl fn_80108C7C
    lfs f0, lbl_8027AD24(r2)
    lwz r3, 0x114(r29)
    fmuls f31, f1, f0
    lha r5, 0x1c(r31)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r31)
    bl fn_80114B0C
    lfs f6, 0xc(r3)
    lwz r4, lbl_8027703C(r13)
    stfs f6, 0x8(r1)
    lfs f0, 0x1c(r3)
    stfs f0, 0xc(r1)
    lfs f5, 0x2c(r3)
    li r3, 0x0
    stfs f5, 0x10(r1)
    lfsx f3, r4, r25
    lfsx f4, r4, r24
    fmuls f2, f31, f3
    fneg f1, f3
    fmuls f0, f31, f4
    fmadds f2, f31, f4, f2
    fmadds f0, f31, f1, f0
    fadds f2, f6, f2
    fadds f0, f5, f0
    stfs f2, 0x8(r1)
    stfs f0, 0x10(r1)
    lfs f0, 0x74(r31)
    lfs f1, 0x6c(r31)
    fmuls f0, f0, f3
    fmadds f0, f1, f4, f0
    fadds f0, f2, f0
    stfs f0, 0x8(r1)
    bl fn_80062090
    stfs f1, 0xc(r1)
    addi r3, r1, 0x44
    lwz r4, lbl_8027703C(r13)
    lfs f1, 0x74(r31)
    lfsx f2, r4, r25
    lfsx f0, r4, r24
    fneg f2, f2
    lfs f3, 0x6c(r31)
    fmuls f1, f1, f0
    lfs f4, 0x10(r1)
    lfs f0, 0x8(r1)
    fmadds f1, f3, f2, f1
    fadds f1, f4, f1
    stfs f1, 0x10(r1)
    stfs f0, 0x3c(r31)
    lfs f0, 0xc(r1)
    stfs f0, 0x40(r31)
    lfs f0, 0x10(r1)
    stfs f0, 0x44(r31)
    lwz r4, 0x3c(r28)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r7, 0x3c(r28)
    neg r5, r26
    li r0, 0x0
    lfs f1, lbl_8027AD00(r2)
    lwz r6, 0x0(r7)
    mr r3, r31
    li r4, 0x0
    ori r6, r6, 0x20
    stw r6, 0x0(r7)
    stw r5, 0x2c(r31)
    lwz r5, 0x28(r31)
    stw r5, 0x30(r31)
    lwz r5, 0x2c(r31)
    neg r5, r5
    stw r5, 0x30(r27)
    stw r0, 0x34(r27)
    stw r0, 0x38(r27)
    bl fn_8010C47C
    lwz r0, 0x0(r28)
    li r5, 0x0
    li r4, 0x0
    ori r0, r0, 0x40
    stw r0, 0x0(r28)
    b lbl_801352CC
lbl_801352B4:
    lwz r3, 0x3c(r28)
    addi r5, r5, 0x1
    lwzx r0, r3, r4
    ori r0, r0, 0x2
    stwx r0, r3, r4
    addi r4, r4, 0xb4
lbl_801352CC:
    lwz r0, 0x38(r28)
    cmpw r5, r0
    blt lbl_801352B4
    lwz r4, 0x3c(r28)
    mr r3, r28
    lfs f1, lbl_8027ACFC(r2)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x0(r4)
    bl fn_80063EE4
    b lbl_80135390
lbl_801352F8:
    lwz r3, 0x14(r31)
    li r6, 0x0
    li r5, 0x0
    lwz r0, 0x0(r3)
    ori r0, r0, 0x40
    stw r0, 0x0(r3)
    b lbl_8013532C
lbl_80135314:
    lwz r4, 0x3c(r3)
    addi r6, r6, 0x1
    lwzx r0, r4, r5
    ori r0, r0, 0x2
    stwx r0, r4, r5
    addi r5, r5, 0xb4
lbl_8013532C:
    lwz r0, 0x38(r3)
    cmpw r6, r0
    blt lbl_80135314
    lwz r4, 0x3c(r3)
    lfs f1, lbl_8027ACFC(r2)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x0(r4)
    bl fn_80063EE4
    b lbl_80135390
lbl_80135354:
    mr r3, r31
    bl fn_801062B0
    b lbl_80135390
lbl_80135360:
    lwz r3, 0xc0(r27)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r27)
    bgt lbl_80135390
    lwz r0, 0xbc(r27)
    stw r0, 0xb8(r27)
    b lbl_80135390
lbl_8013537C:
    li r0, 0xf1
    stw r0, 0xb8(r27)
lbl_80135384:
    li r0, -0x1
    li r30, 0x1
    stw r0, 0xb8(r27)
lbl_80135390:
    mr r3, r30
    psq_l f31, 0xa8(r1), 0, 0
    lfd f31, 0xa0(r1)
    lmw r24, 0x80(r1)
    lwz r0, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void fn_801353B0() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stmw r24, 0x80(r1)
    mr r26, r3
    li r30, 0x0
    addi r31, r26, 0xc4
    lwz r0, 0xb8(r3)
    cmpwi r0, 0x32
    beq lbl_801356D0
    bge lbl_8013540C
    cmpwi r0, 0xf
    beq lbl_801356D0
    bge lbl_80135400
    cmpwi r0, 0xa
    beq lbl_80135694
    bge lbl_801356D0
    cmpwi r0, 0x0
    beq lbl_80135438
    b lbl_801356D0
lbl_80135400:
    cmpwi r0, 0x28
    beq lbl_801356D0
    b lbl_801356D0
lbl_8013540C:
    cmpwi r0, 0xef
    beq lbl_801356A0
    bge lbl_80135428
    cmpwi r0, 0x3c
    beq lbl_801356D0
    blt lbl_801356D0
    b lbl_801356D0
lbl_80135428:
    cmpwi r0, 0xf1
    beq lbl_801356C4
    bge lbl_801356D0
    b lbl_801356BC
lbl_80135438:
    lwz r29, 0x4(r31)
    lwz r28, 0x14(r31)
    lwz r3, 0x114(r29)
    lha r5, 0x1c(r31)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r31)
    bl fn_80114B0C
    mr r0, r3
    addi r3, r1, 0x44
    mr r27, r0
    bl PSMTXIdentity
    lwz r0, 0x28(r31)
    addi r3, r1, 0x14
    lwz r6, 0x1b0(r29)
    li r4, 0x58
    subfic r5, r0, 0x4000
    lwz r8, lbl_8027703C(r13)
    addi r0, r5, 0x2
    lwz r5, 0x24(r31)
    srawi r7, r0, 2
    addi r0, r7, 0x1000
    subf r24, r6, r5
    rlwinm r5, r7, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r8, r5
    lfsx f2, r8, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    addi r0, r24, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lwz r4, 0x1b0(r29)
    li r3, 0x0
    lwz r0, 0x24(r31)
    lfs f5, 0xc(r27)
    subf r4, r4, r0
    lfs f4, 0x1c(r27)
    addi r0, r4, 0x2
    lwz r5, lbl_8027703C(r13)
    srawi r4, r0, 2
    lfs f3, 0x2c(r27)
    rlwinm r24, r4, 2, 16, 29
    lfs f1, 0x74(r31)
    lfsx f0, r5, r24
    addi r0, r4, 0x1000
    rlwinm r25, r0, 2, 16, 29
    lfs f2, 0x6c(r31)
    fmuls f0, f1, f0
    lfsx f1, r5, r25
    stfs f5, 0x8(r1)
    fmadds f0, f2, f1, f0
    stfs f4, 0xc(r1)
    stfs f3, 0x10(r1)
    fadds f0, f5, f0
    stfs f0, 0x8(r1)
    bl fn_80062090
    lwz r4, lbl_8027703C(r13)
    frsp f0, f1
    lfs f3, 0x74(r31)
    addi r3, r1, 0x44
    lfsx f4, r4, r24
    lfsx f2, r4, r25
    fneg f4, f4
    lfs f5, 0x6c(r31)
    fmuls f3, f3, f2
    lfs f2, 0x8(r1)
    lfs f6, 0x10(r1)
    stfs f2, 0x3c(r31)
    fmadds f2, f5, f4, f3
    stfs f0, 0x40(r31)
    fadds f0, f6, f2
    stfs f1, 0xc(r1)
    stfs f0, 0x44(r31)
    lwz r4, 0x3c(r28)
    stfs f0, 0x10(r1)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r6, 0x3c(r28)
    li r0, 0x0
    lfs f1, lbl_8027AD00(r2)
    mr r3, r31
    lwz r5, 0x0(r6)
    li r4, 0x0
    ori r5, r5, 0x20
    stw r5, 0x0(r6)
    lwz r6, 0x1b0(r29)
    lwz r5, 0x24(r31)
    subf r5, r6, r5
    stw r5, 0x2c(r31)
    lwz r5, 0x28(r31)
    stw r5, 0x30(r31)
    lwz r5, 0x2c(r31)
    neg r5, r5
    stw r5, 0x30(r26)
    stw r0, 0x34(r26)
    stw r0, 0x38(r26)
    bl fn_8010C47C
    lwz r4, 0x58(r26)
    mr r3, r27
    lfs f0, lbl_8027ACFC(r2)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    lwz r0, 0x0(r28)
    li r5, 0x0
    li r4, 0x0
    ori r0, r0, 0x40
    stw r0, 0x0(r28)
    b lbl_80135668
lbl_80135650:
    lwz r3, 0x3c(r28)
    addi r5, r5, 0x1
    lwzx r0, r3, r4
    ori r0, r0, 0x2
    stwx r0, r3, r4
    addi r4, r4, 0xb4
lbl_80135668:
    lwz r0, 0x38(r28)
    cmpw r5, r0
    blt lbl_80135650
    lwz r4, 0x3c(r28)
    mr r3, r28
    lfs f1, lbl_8027ACFC(r2)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x0(r4)
    bl fn_80063EE4
    b lbl_801356D0
lbl_80135694:
    mr r3, r31
    bl fn_801062B0
    b lbl_801356D0
lbl_801356A0:
    lwz r3, 0xc0(r26)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r26)
    bgt lbl_801356D0
    lwz r0, 0xbc(r26)
    stw r0, 0xb8(r26)
    b lbl_801356D0
lbl_801356BC:
    li r0, 0xf1
    stw r0, 0xb8(r26)
lbl_801356C4:
    li r0, -0x1
    li r30, 0x1
    stw r0, 0xb8(r26)
lbl_801356D0:
    mr r3, r30
    lmw r24, 0x80(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_801356E8() {
    nofralloc
    stwu r1, -0x110(r1)
    mflr r0
    stw r0, 0x114(r1)
    stfd f31, 0x100(r1)
    psq_st f31, 0x108(r1), 0, 0
    stmw r26, 0xe8(r1)
    mr r26, r3
    li r30, 0x0
    lwz r0, 0xb8(r3)
    addi r31, r26, 0xc4
    cmpwi r0, 0x24
    beq lbl_8013645C
    bge lbl_80135770
    cmpwi r0, 0xd
    beq lbl_8013624C
    bge lbl_8013574C
    cmpwi r0, 0xa
    beq lbl_80135BAC
    bge lbl_80135740
    cmpwi r0, 0x0
    beq lbl_801357C8
    b lbl_80136724
lbl_80135740:
    cmpwi r0, 0xc
    bge lbl_80136048
    b lbl_80135E2C
lbl_8013574C:
    cmpwi r0, 0x1f
    beq lbl_801362B4
    bge lbl_80135764
    cmpwi r0, 0x1e
    bge lbl_80136258
    b lbl_80136724
lbl_80135764:
    cmpwi r0, 0x23
    bge lbl_801362D8
    b lbl_80136724
lbl_80135770:
    cmpwi r0, 0x3c
    beq lbl_801366E0
    bge lbl_801357A0
    cmpwi r0, 0x29
    beq lbl_80136684
    bge lbl_80135794
    cmpwi r0, 0x28
    bge lbl_801364A8
    b lbl_80136724
lbl_80135794:
    cmpwi r0, 0x32
    beq lbl_80136724
    b lbl_80136724
lbl_801357A0:
    cmpwi r0, 0xf0
    beq lbl_80136710
    bge lbl_801357BC
    cmpwi r0, 0xee
    beq lbl_80136724
    bge lbl_801366F4
    b lbl_80136724
lbl_801357BC:
    cmpwi r0, 0xf2
    bge lbl_80136724
    b lbl_80136718
lbl_801357C8:
    lwz r29, 0x4(r31)
    lwz r28, 0x14(r31)
    lwz r3, 0x114(r29)
    lha r5, 0x1c(r31)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r31)
    bl fn_80114B0C
    mr r0, r3
    addi r3, r1, 0x6c
    mr r27, r0
    bl PSMTXIdentity
    lwz r0, 0x28(r31)
    lis r4, 0x4330
    stw r4, 0xa0(r1)
    addi r3, r1, 0x6c
    subfic r0, r0, 0x4000
    lwz r6, 0x1b0(r29)
    xoris r0, r0, 0x8000
    stw r4, 0xa8(r1)
    lwz r5, 0x24(r31)
    stw r0, 0xa4(r1)
    subf r0, r6, r5
    lfd f3, lbl_8027AD30(r2)
    lfd f0, 0xa0(r1)
    xoris r0, r0, 0x8000
    stw r0, 0xac(r1)
    fsubs f0, f0, f3
    lfs f4, lbl_8027AD28(r2)
    lfd f1, 0xa8(r1)
    lwz r4, 0x3c(r28)
    fmuls f2, f4, f0
    lfs f0, lbl_8027AD2C(r2)
    fsubs f1, f1, f3
    stfs f2, 0xe8(r4)
    fmuls f1, f4, f1
    lwz r4, 0x3c(r28)
    stfs f1, 0x38(r4)
    lwz r4, 0x3c(r28)
    stfs f0, 0x250(r4)
    lwz r4, 0x3c(r28)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x4
    stw r0, 0x0(r4)
    lwz r4, 0x3c(r28)
    lwz r0, 0xb4(r4)
    ori r0, r0, 0x4
    stw r0, 0xb4(r4)
    lwz r4, 0x3c(r28)
    lwz r0, 0x21c(r4)
    ori r0, r0, 0x4
    stw r0, 0x21c(r4)
    lwz r4, 0x1b0(r29)
    lwz r0, 0x24(r31)
    lfs f8, 0x1c(r27)
    subf r4, r4, r0
    lwz r6, lbl_8027703C(r13)
    addi r0, r4, 0x2
    lfs f0, 0x70(r31)
    srawi r5, r0, 2
    lfs f4, 0x74(r31)
    rlwinm r0, r5, 2, 16, 29
    lfs f9, 0xc(r27)
    lfsx f1, r6, r0
    addi r4, r5, 0x1000
    rlwinm r0, r4, 2, 16, 29
    lfs f6, 0x6c(r31)
    fmuls f3, f4, f1
    lfsx f5, r6, r0
    fadds f2, f8, f0
    lfs f7, 0x2c(r27)
    fneg f1, f1
    stfs f8, 0x64(r1)
    fmuls f0, f4, f5
    stfs f9, 0x60(r1)
    fmadds f3, f6, f5, f3
    stfs f7, 0x68(r1)
    fmadds f0, f6, f1, f0
    fadds f1, f9, f3
    stfs f2, 0x64(r1)
    fadds f0, f7, f0
    stfs f1, 0x3c(r31)
    stfs f2, 0x40(r31)
    stfs f0, 0x44(r31)
    lwz r4, 0x3c(r28)
    stfs f1, 0x60(r1)
    addi r4, r4, 0x74
    stfs f0, 0x68(r1)
    bl PSMTXCopy
    lwz r6, 0x3c(r28)
    li r0, 0x0
    lfs f1, lbl_8027AD38(r2)
    mr r3, r31
    lwz r5, 0x0(r6)
    li r4, 0x0
    ori r5, r5, 0x20
    stw r5, 0x0(r6)
    lwz r6, 0x1b0(r29)
    lwz r5, 0x24(r31)
    subf r5, r6, r5
    stw r5, 0x2c(r31)
    lwz r5, 0x28(r31)
    stw r5, 0x30(r31)
    lwz r5, 0x2c(r31)
    neg r5, r5
    stw r5, 0x30(r26)
    stw r0, 0x34(r26)
    stw r0, 0x38(r26)
    bl fn_8010C47C
    lwz r4, 0x58(r26)
    mr r3, r27
    lfs f0, lbl_8027AD2C(r2)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    bl HSD_Rand
    rlwinm r3, r3, 10, 6, 21
    lwz r0, 0x1b0(r29)
    srawi r3, r3, 16
    addze r3, r3
    neg r0, r0
    addi r3, r3, 0x600
    slwi r3, r3, 4
    add r26, r0, r3
    bl HSD_Rand
    clrlwi r3, r3, 16
    addi r0, r26, 0x2
    mulli r3, r3, 0x380
    lwz r4, lbl_8027703C(r13)
    lfs f1, 0x38(r31)
    srawi r3, r3, 16
    addze r3, r3
    srawi r5, r0, 2
    addi r0, r3, 0x480
    slwi r6, r0, 4
    rlwinm r3, r5, 2, 16, 29
    lfsx f0, r4, r3
    addi r0, r6, 0x2
    srawi r3, r0, 2
    addi r0, r5, 0x1000
    fmuls f1, f1, f0
    rlwinm r5, r3, 2, 16, 29
    addi r3, r3, 0x1000
    lfsx f0, r4, r5
    rlwinm r3, r3, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    fmuls f0, f1, f0
    stfs f0, 0x54(r31)
    lwz r4, lbl_8027703C(r13)
    lfs f1, 0x38(r31)
    lfsx f0, r4, r3
    fneg f0, f0
    fmuls f0, f1, f0
    stfs f0, 0x58(r31)
    lwz r3, lbl_8027703C(r13)
    lfs f2, 0x38(r31)
    lfsx f1, r3, r0
    lfsx f0, r3, r5
    fmuls f1, f2, f1
    fmuls f0, f1, f0
    stfs f0, 0x5c(r31)
    bl HSD_Rand
    clrlwi r3, r3, 16
    lis r0, 0x4330
    mulli r3, r3, 0x50
    stw r0, 0xb0(r1)
    lfd f3, lbl_8027AD30(r2)
    lfs f1, lbl_8027AD3C(r2)
    srawi r3, r3, 16
    stw r0, 0xc0(r1)
    addze r3, r3
    lfs f0, lbl_8027AD28(r2)
    subi r0, r3, 0x28
    xoris r0, r0, 0x8000
    stw r0, 0xb4(r1)
    lfd f2, 0xb0(r1)
    fsubs f2, f2, f3
    fmuls f1, f1, f2
    fctiwz f1, f1
    stfd f1, 0xb8(r1)
    lwz r0, 0xbc(r1)
    xoris r0, r0, 0x8000
    stw r0, 0xc4(r1)
    lfd f1, 0xc0(r1)
    fsubs f1, f1, f3
    fmuls f0, f0, f1
    stfs f0, 0x60(r31)
    bl HSD_Rand
    clrlwi r3, r3, 16
    lis r0, 0x4330
    mulli r4, r3, 0x50
    lfs f1, lbl_8027AD2C(r2)
    stw r0, 0xc8(r1)
    li r3, 0x0
    lfd f6, lbl_8027AD30(r2)
    fmr f2, f1
    srawi r4, r4, 16
    lfs f4, lbl_8027AD3C(r2)
    addze r4, r4
    stw r0, 0xd8(r1)
    subi r0, r4, 0x28
    lfs f0, lbl_8027AD28(r2)
    xoris r0, r0, 0x8000
    fmr f3, f1
    stw r0, 0xcc(r1)
    lfd f5, 0xc8(r1)
    fsubs f5, f5, f6
    fmuls f4, f4, f5
    fctiwz f4, f4
    stfd f4, 0xd0(r1)
    lwz r0, 0xd4(r1)
    xoris r0, r0, 0x8000
    stw r0, 0xdc(r1)
    lfd f4, 0xd8(r1)
    fsubs f4, f4, f6
    fmuls f0, f0, f4
    stfs f0, 0x64(r31)
    bl fn_80108674
    lfs f1, lbl_8027AD2C(r2)
    li r0, 0x0
    lfs f0, lbl_8027AD40(r2)
    stfs f1, 0x34(r31)
    stfs f0, 0xc8(r31)
    lfs f0, 0x3c(r31)
    stfs f0, 0xe0(r31)
    lfs f0, 0x40(r31)
    stfs f0, 0xe4(r31)
    lfs f0, 0x44(r31)
    stfs f0, 0xe8(r31)
    stw r0, 0xbc(r31)
    bl HSD_Rand
    clrlwi r3, r3, 16
    li r0, 0x0
    mulli r3, r3, 0xa
    srawi r3, r3, 16
    addze r3, r3
    subi r3, r3, 0x5
    stw r3, 0xc0(r31)
    stw r0, 0xc4(r31)
    b lbl_80136724
lbl_80135BAC:
    lis r3, lbl_80205088@ha
    lwz r28, 0x4(r31)
    addi r6, r3, lbl_80205088@l
    lwz r27, 0x14(r31)
    lwz r5, 0x0(r6)
    lwz r4, 0x4(r6)
    lwz r3, 0x8(r6)
    lwz r0, 0xc(r6)
    stw r5, 0x38(r1)
    stw r4, 0x3c(r1)
    stw r3, 0x40(r1)
    stw r0, 0x44(r1)
    bl HSD_Rand
    rlwinm r0, r3, 3, 13, 28
    addi r3, r1, 0x38
    srawi r0, r0, 16
    li r6, -0x1
    addze r0, r0
    slwi r0, r0, 1
    lhax r5, r3, r0
    stw r5, lbl_80277410(r13)
    lwz r3, 0x40(r28)
    lwz r3, 0x114(r3)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lfs f2, 0xc(r3)
    stfs f2, 0x54(r1)
    lfs f1, 0x1c(r3)
    stfs f1, 0x58(r1)
    lfs f5, 0x2c(r3)
    addi r3, r1, 0x54
    stfs f5, 0x5c(r1)
    lwz r4, 0x14(r31)
    lwz r4, 0x3c(r4)
    lwz r4, 0xa8(r4)
    lfs f0, 0x50(r4)
    lfs f4, 0x60(r4)
    lfs f3, 0x70(r4)
    fsubs f2, f0, f2
    fsubs f1, f4, f1
    stfs f0, 0x48(r1)
    fsubs f0, f3, f5
    stfs f4, 0x4c(r1)
    stfs f3, 0x50(r1)
    stfs f2, 0x54(r1)
    stfs f1, 0x58(r1)
    stfs f0, 0x5c(r1)
    bl fn_80042254
    lwz r0, 0x2c(r31)
    add r0, r3, r0
    addi r3, r1, 0x54
    slwi r0, r0, 16
    srawi r28, r0, 16
    bl fn_800421C4
    lwz r4, 0x30(r31)
    subfic r0, r3, 0x4000
    cmpwi r28, 0x444
    subf r0, r4, r0
    slwi r0, r0, 16
    srawi r6, r0, 16
    ble lbl_80135CA8
    li r28, 0x444
    b lbl_80135CB4
lbl_80135CA8:
    cmpwi r28, -0x444
    bge lbl_80135CB4
    li r28, -0x444
lbl_80135CB4:
    cmpwi r6, 0x444
    ble lbl_80135CC4
    li r6, 0x444
    b lbl_80135CD0
lbl_80135CC4:
    cmpwi r6, -0x444
    bge lbl_80135CD0
    li r6, -0x444
lbl_80135CD0:
    lwz r4, 0x2c(r31)
    lis r5, 0x4330
    xoris r3, r28, 0x8000
    xoris r0, r6, 0x8000
    subf r4, r28, r4
    stw r3, 0xdc(r1)
    lfd f4, lbl_8027AD30(r2)
    mr r3, r31
    stw r4, 0x2c(r31)
    lfs f5, lbl_8027AD28(r2)
    lwz r4, 0x30(r31)
    stw r5, 0xd8(r1)
    add r4, r4, r6
    lfs f1, lbl_8027AD44(r2)
    stw r4, 0x30(r31)
    lfd f0, 0xd8(r1)
    lwz r4, 0x2c(r31)
    fsubs f3, f0, f4
    stw r0, 0xd4(r1)
    neg r0, r4
    stw r0, 0x30(r26)
    lwz r4, 0x3c(r27)
    stw r5, 0xd0(r1)
    lfs f2, 0x38(r4)
    lfd f0, 0xd0(r1)
    fnmsubs f3, f5, f3, f2
    fsubs f2, f0, f4
    stfs f3, 0x38(r4)
    lwz r4, 0x3c(r27)
    lfs f0, 0xe8(r4)
    fnmsubs f0, f5, f2, f0
    stfs f0, 0xe8(r4)
    lwz r4, 0x3c(r27)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x4
    stw r0, 0x0(r4)
    lwz r4, 0x3c(r27)
    lwz r0, 0xb4(r4)
    ori r0, r0, 0x4
    stw r0, 0xb4(r4)
    lfs f0, 0x54(r31)
    fmuls f0, f0, f1
    stfs f0, 0x54(r31)
    lfs f0, 0x58(r31)
    fmuls f0, f0, f1
    stfs f0, 0x58(r31)
    lfs f0, 0x5c(r31)
    fmuls f0, f0, f1
    stfs f0, 0x5c(r31)
    bl fn_8010C448
    lfs f2, 0xc8(r31)
    lfd f1, lbl_8027AD48(r2)
    lfd f0, lbl_8027AD50(r2)
    fmul f1, f2, f1
    frsp f1, f1
    stfs f1, 0xc8(r31)
    lfs f2, 0x34(r31)
    lfs f1, 0xc8(r31)
    fadds f1, f2, f1
    stfs f1, 0x34(r31)
    lfs f1, 0x34(r31)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_80135E14
    lfs f0, lbl_8027AD38(r2)
    li r0, 0xb
    stfs f0, 0x34(r31)
    stw r0, 0xb8(r26)
    bl HSD_Rand
    clrlwi r0, r3, 16
    mulli r0, r0, 0xc
    srawi r0, r0, 16
    addze r3, r0
    addi r0, r3, 0x8
    stw r0, 0xbc(r31)
    lfs f0, 0x3c(r31)
    stfs f0, 0xe0(r31)
    lfs f0, 0x40(r31)
    stfs f0, 0xe4(r31)
    lfs f0, 0x44(r31)
    stfs f0, 0xe8(r31)
lbl_80135E14:
    lfs f1, 0x34(r31)
    li r3, 0x0
    fmr f2, f1
    fmr f3, f1
    bl fn_80108674
    b lbl_80136724
lbl_80135E2C:
    lwz r3, 0x4(r31)
    li r6, -0x1
    lwz r27, 0x14(r31)
    lwz r3, 0x40(r3)
    lwz r5, lbl_80277410(r13)
    lwz r3, 0x114(r3)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lfs f2, 0xc(r3)
    stfs f2, 0x2c(r1)
    lfs f1, 0x1c(r3)
    stfs f1, 0x30(r1)
    lfs f5, 0x2c(r3)
    addi r3, r1, 0x2c
    stfs f5, 0x34(r1)
    lwz r4, 0x14(r31)
    lwz r4, 0x3c(r4)
    lwz r4, 0xa8(r4)
    lfs f0, 0x50(r4)
    lfs f4, 0x60(r4)
    lfs f3, 0x70(r4)
    fsubs f2, f0, f2
    fsubs f1, f4, f1
    stfs f0, 0x20(r1)
    fsubs f0, f3, f5
    stfs f4, 0x24(r1)
    stfs f3, 0x28(r1)
    stfs f2, 0x2c(r1)
    stfs f1, 0x30(r1)
    stfs f0, 0x34(r1)
    bl fn_80042254
    lwz r0, 0x2c(r31)
    add r0, r3, r0
    addi r3, r1, 0x2c
    slwi r0, r0, 16
    srawi r28, r0, 16
    bl fn_800421C4
    lwz r4, 0x30(r31)
    subfic r0, r3, 0x4000
    cmpwi r28, 0x444
    subf r0, r4, r0
    slwi r0, r0, 16
    srawi r6, r0, 16
    ble lbl_80135EE4
    li r28, 0x444
    b lbl_80135EF0
lbl_80135EE4:
    cmpwi r28, -0x444
    bge lbl_80135EF0
    li r28, -0x444
lbl_80135EF0:
    cmpwi r6, 0x444
    ble lbl_80135F00
    li r6, 0x444
    b lbl_80135F0C
lbl_80135F00:
    cmpwi r6, -0x444
    bge lbl_80135F0C
    li r6, -0x444
lbl_80135F0C:
    lwz r5, 0x2c(r31)
    lis r4, 0x4330
    xoris r3, r28, 0x8000
    xoris r0, r6, 0x8000
    subf r5, r28, r5
    stw r3, 0xdc(r1)
    lfd f4, lbl_8027AD30(r2)
    stw r5, 0x2c(r31)
    lfs f5, lbl_8027AD28(r2)
    lwz r3, 0x30(r31)
    stw r4, 0xd8(r1)
    add r3, r3, r6
    lfs f1, lbl_8027AD3C(r2)
    stw r3, 0x30(r31)
    lfd f0, 0xd8(r1)
    lwz r3, 0x2c(r31)
    stw r0, 0xd4(r1)
    fsubs f3, f0, f4
    neg r0, r3
    stw r0, 0x30(r26)
    lwz r3, 0x3c(r27)
    stw r4, 0xd0(r1)
    lfs f2, 0x38(r3)
    lfd f0, 0xd0(r1)
    fnmsubs f3, f5, f3, f2
    stw r4, 0xc8(r1)
    fsubs f2, f0, f4
    stfs f3, 0x38(r3)
    lwz r3, 0x3c(r27)
    lfs f0, 0xe8(r3)
    fnmsubs f0, f5, f2, f0
    stfs f0, 0xe8(r3)
    lwz r3, 0x3c(r27)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x4
    stw r0, 0x0(r3)
    lwz r3, 0x3c(r27)
    lwz r0, 0xb4(r3)
    ori r0, r0, 0x4
    stw r0, 0xb4(r3)
    lfs f3, 0xe0(r31)
    lwz r4, lbl_8027703C(r13)
    stfs f3, 0x2c(r1)
    lfs f2, 0xe4(r31)
    stfs f2, 0x30(r1)
    lfs f0, 0xe8(r31)
    stfs f0, 0x34(r1)
    lwz r0, 0xc4(r31)
    xoris r0, r0, 0x8000
    stw r0, 0xcc(r1)
    lfd f0, 0xc8(r1)
    fsubs f0, f0, f4
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0xc0(r1)
    lwz r3, 0xc4(r1)
    addi r0, r3, 0x2
    rlwinm r0, r0, 0, 16, 29
    lfsx f0, r4, r0
    fadds f0, f2, f0
    stfs f0, 0x30(r1)
    stfs f3, 0x3c(r31)
    lfs f0, 0x30(r1)
    stfs f0, 0x40(r31)
    lfs f0, 0x34(r1)
    stfs f0, 0x44(r31)
    lwz r3, 0xc4(r31)
    lwz r0, 0xc0(r31)
    add r0, r3, r0
    stw r0, 0xc4(r31)
    lwz r3, 0xbc(r31)
    subi r0, r3, 0x1
    stw r0, 0xbc(r31)
    lwz r0, 0xbc(r31)
    cmpwi r0, 0x0
    bgt lbl_80136724
    li r0, 0xc
    stw r0, 0xb8(r26)
    b lbl_80136724
lbl_80136048:
    lwz r3, 0x4(r31)
    li r6, -0x1
    lwz r27, 0x14(r31)
    lwz r3, 0x40(r3)
    lwz r5, lbl_80277410(r13)
    lwz r3, 0x114(r3)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lfs f2, 0xc(r3)
    stfs f2, 0x14(r1)
    lfs f1, 0x1c(r3)
    stfs f1, 0x18(r1)
    lfs f5, 0x2c(r3)
    addi r3, r1, 0x14
    stfs f5, 0x1c(r1)
    lwz r4, 0x14(r31)
    lwz r4, 0x3c(r4)
    lwz r4, 0xa8(r4)
    lfs f0, 0x50(r4)
    lfs f4, 0x60(r4)
    lfs f3, 0x70(r4)
    fsubs f2, f0, f2
    fsubs f1, f4, f1
    stfs f0, 0x8(r1)
    fsubs f0, f3, f5
    stfs f4, 0xc(r1)
    stfs f3, 0x10(r1)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl fn_80042254
    lwz r0, 0x2c(r31)
    add r0, r3, r0
    addi r3, r1, 0x14
    slwi r0, r0, 16
    srawi r28, r0, 16
    bl fn_800421C4
    lwz r4, 0x30(r31)
    subfic r0, r3, 0x4000
    cmpwi r28, 0x444
    subf r0, r4, r0
    slwi r0, r0, 16
    srawi r6, r0, 16
    ble lbl_80136100
    li r28, 0x444
    b lbl_8013610C
lbl_80136100:
    cmpwi r28, -0x444
    bge lbl_8013610C
    li r28, -0x444
lbl_8013610C:
    cmpwi r6, 0x444
    ble lbl_8013611C
    li r6, 0x444
    b lbl_80136128
lbl_8013611C:
    cmpwi r6, -0x444
    bge lbl_80136128
    li r6, -0x444
lbl_80136128:
    lwz r5, 0x2c(r31)
    lis r4, 0x4330
    xoris r0, r28, 0x8000
    xoris r3, r6, 0x8000
    subf r5, r28, r5
    stw r0, 0xdc(r1)
    lfd f3, lbl_8027AD30(r2)
    li r0, 0xd
    stw r5, 0x2c(r31)
    lfs f4, lbl_8027AD28(r2)
    lwz r5, 0x30(r31)
    stw r4, 0xd8(r1)
    add r5, r5, r6
    stw r5, 0x30(r31)
    lfd f0, 0xd8(r1)
    lwz r5, 0x2c(r31)
    stw r3, 0xd4(r1)
    fsubs f2, f0, f3
    neg r3, r5
    stw r3, 0x30(r26)
    lwz r3, 0x3c(r27)
    stw r4, 0xd0(r1)
    lfs f1, 0x38(r3)
    lfd f0, 0xd0(r1)
    fnmsubs f2, f4, f2, f1
    fsubs f1, f0, f3
    stfs f2, 0x38(r3)
    lwz r3, 0x3c(r27)
    lfs f0, 0xe8(r3)
    fnmsubs f0, f4, f1, f0
    stfs f0, 0xe8(r3)
    lwz r4, 0x3c(r27)
    lwz r3, 0x0(r4)
    ori r3, r3, 0x4
    stw r3, 0x0(r4)
    lwz r4, 0x3c(r27)
    lwz r3, 0xb4(r4)
    ori r3, r3, 0x4
    stw r3, 0xb4(r4)
    lwz r4, 0x2c(r31)
    lwz r3, 0x30(r31)
    addi r4, r4, 0x2
    lwz r5, lbl_8027703C(r13)
    srawi r8, r4, 2
    addi r3, r3, 0x2
    rlwinm r4, r8, 2, 16, 29
    lfs f1, 0x38(r31)
    srawi r6, r3, 2
    lfsx f0, r5, r4
    rlwinm r7, r6, 2, 16, 29
    addi r3, r8, 0x1000
    fmuls f1, f1, f0
    lfsx f0, r5, r7
    addi r4, r6, 0x1000
    rlwinm r3, r3, 2, 16, 29
    rlwinm r4, r4, 2, 16, 29
    fmuls f0, f1, f0
    stfs f0, 0x54(r31)
    lwz r5, lbl_8027703C(r13)
    lfs f1, 0x38(r31)
    lfsx f0, r5, r4
    fneg f0, f0
    fmuls f0, f1, f0
    stfs f0, 0x58(r31)
    lwz r4, lbl_8027703C(r13)
    lfs f2, 0x38(r31)
    lfsx f1, r4, r3
    lfsx f0, r4, r7
    fmuls f1, f2, f1
    fmuls f0, f1, f0
    stfs f0, 0x5c(r31)
    stw r0, 0xb8(r26)
    b lbl_80136724
lbl_8013624C:
    mr r3, r31
    bl fn_8010C448
    b lbl_80136724
lbl_80136258:
    lfs f0, lbl_8027AD2C(r2)
    stfs f0, 0x54(r31)
    stfs f0, 0x58(r31)
    stfs f0, 0x5c(r31)
    stfs f0, 0x88(r31)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lis r3, 0x4330
    stw r0, 0xdc(r1)
    li r0, 0x1f
    lfd f3, lbl_8027AD30(r2)
    stw r3, 0xd8(r1)
    lfs f2, lbl_8027AD58(r2)
    lfd f0, 0xd8(r1)
    lfs f1, lbl_8027AD5C(r2)
    fsubs f3, f0, f3
    lfs f0, lbl_8027AD2C(r2)
    fmuls f2, f2, f3
    fdivs f1, f2, f1
    stfs f1, 0x84(r31)
    stfs f0, 0x8c(r31)
    stfs f0, 0x90(r31)
    stw r0, 0xb8(r26)
lbl_801362B4:
    mr r3, r31
    bl fn_8010C084
    mr r3, r26
    bl fn_80107314
    lfs f1, lbl_8027AD60(r2)
    li r3, 0x0
    li r4, 0x2
    bl fn_801080FC
    b lbl_80136724
lbl_801362D8:
    lwz r27, 0x14(r31)
    bl HSD_Rand
    slwi r3, r3, 16
    lis r0, 0x4330
    srawi r3, r3, 16
    stw r0, 0xd8(r1)
    addze r4, r3
    lfd f1, lbl_8027AD30(r2)
    xoris r0, r4, 0x8000
    lfs f2, lbl_8027AD28(r2)
    stw r0, 0xdc(r1)
    lwz r3, 0x3c(r27)
    lfd f0, 0xd8(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    stfs f0, 0x38(r3)
    lwz r3, 0x3c(r27)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x4
    stw r0, 0x0(r3)
    lwz r0, 0x2c(r31)
    add r0, r0, r4
    stw r0, 0x2c(r31)
    lwz r0, 0x2c(r31)
    neg r0, r0
    stw r0, 0x30(r26)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xd4(r1)
    lfd f1, lbl_8027AD30(r2)
    stw r0, 0xd0(r1)
    lwz r3, 0x2c(r31)
    lfd f0, 0xd0(r1)
    lfd f4, lbl_8027AD68(r2)
    addi r0, r3, 0x2
    fsub f0, f0, f1
    srawi r3, r0, 2
    addi r0, r3, 0x1000
    lfd f2, lbl_8027AD70(r2)
    lwz r4, lbl_8027703C(r13)
    rlwinm r3, r3, 2, 16, 29
    fmul f3, f4, f0
    lfs f1, 0x38(r31)
    lfsx f0, r4, r3
    rlwinm r0, r0, 2, 16, 29
    fmuls f0, f1, f0
    fdiv f2, f3, f2
    stfs f0, 0x54(r31)
    lwz r3, lbl_8027703C(r13)
    lfs f1, 0x38(r31)
    lfsx f0, r3, r0
    fmuls f0, f1, f0
    fadd f1, f4, f2
    stfs f0, 0x5c(r31)
    frsp f1, f1
    lfs f0, 0x54(r31)
    fmuls f0, f0, f1
    stfs f0, 0x54(r31)
    lfs f0, 0x5c(r31)
    fmuls f0, f0, f1
    stfs f0, 0x5c(r31)
    lfs f0, 0x54(r31)
    fneg f0, f0
    stfs f0, 0x54(r31)
    lfs f0, 0x5c(r31)
    fneg f0, f0
    stfs f0, 0x5c(r31)
    bl HSD_Rand
    clrlwi r0, r3, 16
    lis r3, 0x4330
    mulli r4, r0, 0x14
    stw r3, 0xc8(r1)
    lfd f1, lbl_8027AD30(r2)
    li r0, 0x24
    lfs f2, lbl_8027AD3C(r2)
    srawi r4, r4, 16
    addze r4, r4
    stw r3, 0xb8(r1)
    addi r3, r4, 0x28
    lfs f3, lbl_8027AD28(r2)
    neg r3, r3
    xoris r3, r3, 0x8000
    stw r3, 0xcc(r1)
    lfd f0, 0xc8(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0xc0(r1)
    lwz r3, 0xc4(r1)
    xoris r3, r3, 0x8000
    stw r3, 0xbc(r1)
    lfd f0, 0xb8(r1)
    fsubs f0, f0, f1
    fmuls f0, f3, f0
    stfs f0, 0x60(r31)
    stw r0, 0xb8(r26)
lbl_8013645C:
    lwz r27, 0x14(r31)
    mr r3, r31
    bl fn_8010C084
    lwz r4, 0x3c(r27)
    mr r3, r26
    lfs f0, 0x60(r31)
    lfs f1, 0x250(r4)
    fadds f0, f1, f0
    stfs f0, 0x250(r4)
    lwz r4, 0x3c(r27)
    lwz r0, 0x21c(r4)
    ori r0, r0, 0x4
    stw r0, 0x21c(r4)
    bl fn_80107314
    lfs f1, lbl_8027AD60(r2)
    li r3, 0x0
    li r4, 0x2
    bl fn_801080FC
    b lbl_80136724
lbl_801364A8:
    lwz r0, 0x10(r26)
    lwz r27, 0x14(r31)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_801364E0
    li r4, 0x4
    bl fn_8010BF54
    li r3, 0x300
    li r4, 0x20e
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    lfs f31, 0x38(r31)
    b lbl_801364EC
lbl_801364E0:
    lfs f1, lbl_8027AD78(r2)
    lfs f0, 0x38(r31)
    fmuls f31, f1, f0
lbl_801364EC:
    lfs f1, lbl_8027AD2C(r2)
    lfs f0, lbl_8027AD7C(r2)
    stfs f1, 0x84(r31)
    fmuls f0, f0, f31
    stfs f1, 0x88(r31)
    stfs f1, 0x8c(r31)
    stfs f0, 0x90(r31)
    bl HSD_Rand
    clrlwi r3, r3, 16
    lis r0, 0x4330
    mulli r3, r3, 0x2aaa
    stw r0, 0xd8(r1)
    lfd f1, lbl_8027AD30(r2)
    lfs f2, lbl_8027AD28(r2)
    srawi r0, r3, 16
    lwz r3, 0x3c(r27)
    addze r4, r0
    subi r4, r4, 0x1555
    xoris r0, r4, 0x8000
    stw r0, 0xdc(r1)
    lfd f0, 0xd8(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    stfs f0, 0x38(r3)
    lwz r3, 0x3c(r27)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x4
    stw r0, 0x0(r3)
    lwz r0, 0x2c(r31)
    add r0, r0, r4
    stw r0, 0x2c(r31)
    lwz r0, 0x2c(r31)
    neg r0, r0
    stw r0, 0x30(r26)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xd4(r1)
    lfd f1, lbl_8027AD30(r2)
    stw r0, 0xd0(r1)
    lwz r3, 0x2c(r31)
    lfd f0, 0xd0(r1)
    lfs f3, lbl_8027AD80(r2)
    addi r0, r3, 0x2
    fsubs f0, f0, f1
    srawi r3, r0, 2
    addi r0, r3, 0x1000
    lfs f1, lbl_8027AD5C(r2)
    lwz r4, lbl_8027703C(r13)
    rlwinm r3, r3, 2, 16, 29
    fmuls f2, f3, f0
    lfsx f0, r4, r3
    rlwinm r0, r0, 2, 16, 29
    fmuls f0, f31, f0
    fdivs f1, f2, f1
    stfs f0, 0x54(r31)
    lwz r3, lbl_8027703C(r13)
    lfsx f0, r3, r0
    fmuls f0, f31, f0
    fadds f1, f3, f1
    stfs f0, 0x5c(r31)
    lfs f0, 0x54(r31)
    fmuls f0, f0, f1
    stfs f0, 0x54(r31)
    lfs f0, 0x5c(r31)
    fmuls f0, f0, f1
    stfs f0, 0x5c(r31)
    lfs f0, 0x54(r31)
    fneg f0, f0
    stfs f0, 0x54(r31)
    lfs f0, 0x5c(r31)
    fneg f0, f0
    stfs f0, 0x5c(r31)
    bl HSD_Rand
    clrlwi r0, r3, 16
    lis r3, 0x4330
    mulli r4, r0, 0x14
    stw r3, 0xc8(r1)
    lfd f1, lbl_8027AD30(r2)
    li r0, 0x29
    lfs f2, lbl_8027AD3C(r2)
    srawi r4, r4, 16
    addze r4, r4
    stw r3, 0xb8(r1)
    addi r3, r4, 0x28
    lfs f3, lbl_8027AD28(r2)
    neg r3, r3
    xoris r3, r3, 0x8000
    stw r3, 0xcc(r1)
    lfd f0, 0xc8(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0xc0(r1)
    lwz r3, 0xc4(r1)
    xoris r3, r3, 0x8000
    stw r3, 0xbc(r1)
    lfd f0, 0xb8(r1)
    fsubs f0, f0, f1
    fmuls f0, f3, f0
    stfs f0, 0x60(r31)
    stw r0, 0xb8(r26)
lbl_80136684:
    lwz r27, 0x14(r31)
    mr r3, r31
    bl fn_8010C084
    lwz r4, 0x3c(r27)
    mr r3, r26
    lfs f0, 0x60(r31)
    lfs f1, 0x250(r4)
    fadds f0, f1, f0
    stfs f0, 0x250(r4)
    lwz r4, 0x3c(r27)
    lwz r0, 0x21c(r4)
    ori r0, r0, 0x4
    stw r0, 0x21c(r4)
    bl fn_80107314
    lfs f1, lbl_8027AD2C(r2)
    li r3, 0x4
    li r4, 0x1
    bl fn_801080FC
    lfs f1, lbl_8027AD60(r2)
    li r3, 0x0
    li r4, 0x2
    bl fn_801080FC
    b lbl_80136724
lbl_801366E0:
    lfs f1, lbl_8027AD84(r2)
    mr r3, r31
    li r4, 0x0
    bl fn_8010C47C
    b lbl_80136724
lbl_801366F4:
    lwz r3, 0xc0(r26)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r26)
    bgt lbl_80136724
    lwz r0, 0xbc(r26)
    stw r0, 0xb8(r26)
    b lbl_80136724
lbl_80136710:
    li r0, 0xf1
    stw r0, 0xb8(r26)
lbl_80136718:
    li r0, -0x1
    li r30, 0x1
    stw r0, 0xb8(r26)
lbl_80136724:
    mr r3, r30
    psq_l f31, 0x108(r1), 0, 0
    lfd f31, 0x100(r1)
    lmw r26, 0xe8(r1)
    lwz r0, 0x114(r1)
    mtlr r0
    addi r1, r1, 0x110
    blr
}

asm void fn_80136744() {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    stw r0, 0x84(r1)
    stmw r25, 0x64(r1)
    mr r25, r3
    li r29, 0x0
    addi r30, r25, 0xc4
    lwz r0, 0xb8(r3)
    cmpwi r0, 0x32
    beq lbl_80136AF8
    bge lbl_80136794
    cmpwi r0, 0xa
    beq lbl_80136ABC
    bge lbl_80136788
    cmpwi r0, 0x0
    beq lbl_801367C0
    b lbl_80136AF8
lbl_80136788:
    cmpwi r0, 0x28
    beq lbl_80136AF8
    b lbl_80136AF8
lbl_80136794:
    cmpwi r0, 0xef
    beq lbl_80136AC8
    bge lbl_801367B0
    cmpwi r0, 0x3c
    beq lbl_80136AF8
    blt lbl_80136AF8
    b lbl_80136AF8
lbl_801367B0:
    cmpwi r0, 0xf1
    beq lbl_80136AEC
    bge lbl_80136AF8
    b lbl_80136AE4
lbl_801367C0:
    lwz r28, 0x4(r30)
    li r4, 0x0
    lwz r26, 0x14(r30)
    mr r3, r28
    bl fn_801147EC
    lwz r27, 0x954(r28)
    mr r31, r3
    cmplwi r27, 0x0
    bne lbl_801367E8
    lwz r27, 0x40(r28)
lbl_801367E8:
    cmplwi r31, 0x0
    bne lbl_80136800
    li r0, -0x1
    li r29, 0x1
    stw r0, 0xb8(r25)
    b lbl_80136AF8
lbl_80136800:
    mr r3, r31
    bl fn_80065C18
    lha r0, 0x1c(r30)
    addi r3, r1, 0x20
    lwz r4, 0x3c(r31)
    mulli r0, r0, 0xb4
    add r4, r4, r0
    lwz r4, 0xa8(r4)
    addi r31, r4, 0x44
    bl PSMTXIdentity
    lfs f1, 0xc(r31)
    addi r3, r1, 0x20
    stfs f1, 0x14(r1)
    lfs f0, 0x1c(r31)
    stfs f0, 0x18(r1)
    lfs f0, 0x2c(r31)
    stfs f0, 0x1c(r1)
    stfs f1, 0x3c(r30)
    lfs f0, 0x18(r1)
    stfs f0, 0x40(r30)
    lfs f0, 0x1c(r1)
    stfs f0, 0x44(r30)
    lwz r4, 0x3c(r26)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r6, 0x3c(r26)
    li r0, 0x0
    lfs f1, lbl_8027AD38(r2)
    mr r3, r30
    lwz r5, 0x0(r6)
    li r4, 0x0
    ori r5, r5, 0x20
    stw r5, 0x0(r6)
    lwz r6, 0x1b0(r28)
    lwz r5, 0x24(r30)
    subf r5, r6, r5
    stw r5, 0x2c(r30)
    lwz r5, 0x28(r30)
    stw r5, 0x30(r30)
    lwz r5, 0x2c(r30)
    neg r5, r5
    stw r5, 0x30(r25)
    stw r0, 0x34(r25)
    stw r0, 0x38(r25)
    bl fn_8010C47C
    lwz r4, 0x58(r25)
    mr r3, r31
    lfs f0, lbl_8027AD2C(r2)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    lwz r3, 0x114(r27)
    li r5, 0x5
    li r6, -0x1
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lfs f2, 0xc(r3)
    stfs f2, 0x14(r1)
    lfs f1, 0x1c(r3)
    stfs f1, 0x18(r1)
    lfs f5, 0x2c(r3)
    addi r3, r1, 0x14
    stfs f5, 0x1c(r1)
    lfs f0, 0x3c(r30)
    lfs f4, 0x40(r30)
    lfs f3, 0x44(r30)
    fsubs f2, f0, f2
    fsubs f1, f4, f1
    stfs f0, 0x8(r1)
    fsubs f0, f3, f5
    stfs f4, 0xc(r1)
    stfs f3, 0x10(r1)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl fn_80042254
    lwz r0, 0x2c(r30)
    add r0, r3, r0
    addi r3, r1, 0x14
    slwi r0, r0, 16
    srawi r27, r0, 16
    bl fn_800421C4
    lwz r5, 0x30(r30)
    subfic r0, r3, 0x4000
    lis r4, 0x4330
    lwz r3, 0x2c(r30)
    subf r5, r5, r0
    xoris r0, r27, 0x8000
    slwi r5, r5, 16
    subf r3, r27, r3
    srawi r5, r5, 16
    stw r3, 0x2c(r30)
    xoris r3, r5, 0x8000
    lfd f3, lbl_8027AD30(r2)
    stw r3, 0x54(r1)
    lwz r3, 0x30(r30)
    stw r4, 0x50(r1)
    add r3, r3, r5
    lfs f4, lbl_8027AD28(r2)
    lfd f0, 0x50(r1)
    stw r3, 0x30(r30)
    fsubs f1, f0, f3
    lfs f0, lbl_8027AD2C(r2)
    stw r0, 0x5c(r1)
    lwz r3, 0x2c(r30)
    fmuls f2, f4, f1
    stw r4, 0x58(r1)
    neg r0, r3
    lfd f1, 0x58(r1)
    stw r0, 0x30(r25)
    fneg f2, f2
    fsubs f1, f1, f3
    lwz r3, 0x3c(r26)
    fmuls f1, f4, f1
    stfs f2, 0xe8(r3)
    lwz r3, 0x3c(r26)
    fneg f1, f1
    stfs f1, 0x38(r3)
    lwz r3, 0x3c(r26)
    stfs f0, 0x250(r3)
    lwz r3, 0x3c(r26)
    lwz r0, 0xb4(r3)
    ori r0, r0, 0x4
    stw r0, 0xb4(r3)
    lwz r3, 0x3c(r26)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x4
    stw r0, 0x0(r3)
    lwz r3, 0x3c(r26)
    lwz r0, 0x21c(r3)
    ori r0, r0, 0x4
    stw r0, 0x21c(r3)
    lwz r4, 0x2c(r30)
    lwz r3, 0x30(r30)
    addi r0, r4, 0x2
    lwz r4, lbl_8027703C(r13)
    srawi r6, r0, 2
    lfs f2, 0x38(r30)
    addi r0, r3, 0x2
    rlwinm r3, r6, 2, 16, 29
    lfsx f1, r4, r3
    srawi r5, r0, 2
    addi r0, r6, 0x1000
    rlwinm r6, r5, 2, 16, 29
    fmuls f1, f2, f1
    lfsx f0, r4, r6
    addi r3, r5, 0x1000
    rlwinm r3, r3, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    fmuls f0, f1, f0
    stfs f0, 0x54(r30)
    lwz r4, lbl_8027703C(r13)
    lfs f1, 0x38(r30)
    lfsx f0, r4, r3
    fneg f0, f0
    fmuls f0, f1, f0
    stfs f0, 0x58(r30)
    lwz r3, lbl_8027703C(r13)
    lfs f2, 0x38(r30)
    lfsx f1, r3, r0
    lfsx f0, r3, r6
    fmuls f1, f2, f1
    fmuls f0, f1, f0
    stfs f0, 0x5c(r30)
    b lbl_80136AF8
lbl_80136ABC:
    mr r3, r30
    bl fn_8010C448
    b lbl_80136AF8
lbl_80136AC8:
    lwz r3, 0xc0(r25)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r25)
    bgt lbl_80136AF8
    lwz r0, 0xbc(r25)
    stw r0, 0xb8(r25)
    b lbl_80136AF8
lbl_80136AE4:
    li r0, 0xf1
    stw r0, 0xb8(r25)
lbl_80136AEC:
    li r0, -0x1
    li r29, 0x1
    stw r0, 0xb8(r25)
lbl_80136AF8:
    mr r3, r29
    lmw r25, 0x64(r1)
    lwz r0, 0x84(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void fn_80136B10() {
    nofralloc
    stwu r1, -0xd0(r1)
    mflr r0
    stw r0, 0xd4(r1)
    stfd f31, 0xc0(r1)
    psq_st f31, 0xc8(r1), 0, 0
    stmw r26, 0xa8(r1)
    mr r26, r3
    li r30, 0x0
    lwz r0, 0xb8(r3)
    addi r31, r26, 0xc4
    cmpwi r0, 0x23
    beq lbl_801373BC
    bge lbl_80136B98
    cmpwi r0, 0x14
    beq lbl_80137130
    bge lbl_80136B74
    cmpwi r0, 0xa
    beq lbl_80136EB0
    bge lbl_80136B68
    cmpwi r0, 0x0
    beq lbl_80136BF8
    b lbl_80137824
lbl_80136B68:
    cmpwi r0, 0xf
    beq lbl_80136F34
    b lbl_80137824
lbl_80136B74:
    cmpwi r0, 0x1e
    beq lbl_8013733C
    bge lbl_80136B8C
    cmpwi r0, 0x19
    beq lbl_80137330
    b lbl_80137824
lbl_80136B8C:
    cmpwi r0, 0x20
    bge lbl_80137824
    b lbl_80137398
lbl_80136B98:
    cmpwi r0, 0x3c
    beq lbl_801377E0
    bge lbl_80136BD0
    cmpwi r0, 0x29
    beq lbl_80137784
    bge lbl_80136BC4
    cmpwi r0, 0x28
    bge lbl_8013758C
    cmpwi r0, 0x25
    bge lbl_80137824
    b lbl_80137540
lbl_80136BC4:
    cmpwi r0, 0x32
    beq lbl_80137824
    b lbl_80137824
lbl_80136BD0:
    cmpwi r0, 0xf0
    beq lbl_80137810
    bge lbl_80136BEC
    cmpwi r0, 0xee
    beq lbl_80137824
    bge lbl_801377F4
    b lbl_80137824
lbl_80136BEC:
    cmpwi r0, 0xf2
    bge lbl_80137824
    b lbl_80137818
lbl_80136BF8:
    lwz r29, 0x4(r31)
    lwz r28, 0x14(r31)
    lwz r3, 0x114(r29)
    lha r5, 0x1c(r31)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r31)
    bl fn_80114B0C
    mr r0, r3
    addi r3, r1, 0x50
    mr r27, r0
    bl PSMTXIdentity
    lwz r0, 0x28(r31)
    lis r4, 0x4330
    stw r4, 0x80(r1)
    addi r3, r1, 0x50
    subfic r0, r0, 0x4000
    lwz r6, 0x1b0(r29)
    xoris r0, r0, 0x8000
    stw r4, 0x88(r1)
    lwz r5, 0x24(r31)
    stw r0, 0x84(r1)
    subf r0, r6, r5
    lfd f3, lbl_8027AD30(r2)
    lfd f0, 0x80(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x8c(r1)
    fsubs f0, f0, f3
    lfs f4, lbl_8027AD28(r2)
    lfd f1, 0x88(r1)
    lwz r4, 0x3c(r28)
    fmuls f2, f4, f0
    lfs f0, lbl_8027AD2C(r2)
    fsubs f1, f1, f3
    stfs f2, 0xe8(r4)
    fmuls f1, f4, f1
    lwz r4, 0x3c(r28)
    stfs f1, 0x38(r4)
    lwz r4, 0x3c(r28)
    stfs f0, 0x250(r4)
    lwz r4, 0x3c(r28)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x4
    stw r0, 0x0(r4)
    lwz r4, 0x3c(r28)
    lwz r0, 0xb4(r4)
    ori r0, r0, 0x4
    stw r0, 0xb4(r4)
    lwz r4, 0x3c(r28)
    lwz r0, 0x21c(r4)
    ori r0, r0, 0x4
    stw r0, 0x21c(r4)
    lwz r4, 0x1b0(r29)
    lwz r0, 0x24(r31)
    lfs f8, 0x1c(r27)
    subf r4, r4, r0
    lwz r6, lbl_8027703C(r13)
    addi r0, r4, 0x2
    lfs f0, 0x70(r31)
    srawi r5, r0, 2
    lfs f4, 0x74(r31)
    rlwinm r0, r5, 2, 16, 29
    lfs f9, 0xc(r27)
    lfsx f1, r6, r0
    addi r4, r5, 0x1000
    rlwinm r0, r4, 2, 16, 29
    lfs f6, 0x6c(r31)
    fmuls f3, f4, f1
    lfsx f5, r6, r0
    fadds f2, f8, f0
    lfs f7, 0x2c(r27)
    fneg f1, f1
    stfs f8, 0x48(r1)
    fmuls f0, f4, f5
    stfs f9, 0x44(r1)
    fmadds f3, f6, f5, f3
    stfs f7, 0x4c(r1)
    fmadds f0, f6, f1, f0
    fadds f1, f9, f3
    stfs f2, 0x48(r1)
    fadds f0, f7, f0
    stfs f1, 0x3c(r31)
    stfs f2, 0x40(r31)
    stfs f0, 0x44(r31)
    lwz r4, 0x3c(r28)
    stfs f1, 0x44(r1)
    addi r4, r4, 0x74
    stfs f0, 0x4c(r1)
    bl PSMTXCopy
    lwz r6, 0x3c(r28)
    li r0, 0x0
    lfs f1, lbl_8027AD38(r2)
    mr r3, r31
    lwz r5, 0x0(r6)
    li r4, 0x0
    ori r5, r5, 0x20
    stw r5, 0x0(r6)
    lwz r7, 0x1b0(r29)
    lwz r6, 0x24(r31)
    lwz r5, 0x28(r31)
    subf r6, r7, r6
    lwz r7, lbl_8027703C(r13)
    addi r6, r6, 0x2
    addi r5, r5, 0x2
    srawi r9, r6, 2
    lfs f2, 0x38(r31)
    rlwinm r6, r9, 2, 16, 29
    srawi r5, r5, 2
    lfsx f0, r7, r6
    addi r6, r5, 0x1000
    rlwinm r8, r5, 2, 16, 29
    addi r5, r9, 0x1000
    fmuls f2, f2, f0
    lfsx f0, r7, r8
    rlwinm r6, r6, 2, 16, 29
    rlwinm r5, r5, 2, 16, 29
    fmuls f0, f2, f0
    stfs f0, 0x54(r31)
    lwz r7, lbl_8027703C(r13)
    lfs f2, 0x38(r31)
    lfsx f0, r7, r6
    fneg f0, f0
    fmuls f0, f2, f0
    stfs f0, 0x58(r31)
    lwz r6, lbl_8027703C(r13)
    lfs f3, 0x38(r31)
    lfsx f2, r6, r5
    lfsx f0, r6, r8
    fmuls f2, f3, f2
    fmuls f0, f2, f0
    stfs f0, 0x5c(r31)
    lwz r6, 0x1b0(r29)
    lwz r5, 0x24(r31)
    subf r5, r6, r5
    stw r5, 0x2c(r31)
    lwz r5, 0x28(r31)
    stw r5, 0x30(r31)
    lwz r5, 0x2c(r31)
    neg r5, r5
    stw r5, 0x30(r26)
    stw r0, 0x34(r26)
    stw r0, 0x38(r26)
    bl fn_8010C47C
    lwz r4, 0x58(r26)
    mr r3, r27
    lfs f0, lbl_8027AD2C(r2)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    lfs f0, 0x3c(r31)
    stfs f0, 0xe0(r31)
    lfs f0, 0x40(r31)
    stfs f0, 0xe4(r31)
    lfs f0, 0x44(r31)
    stfs f0, 0xe8(r31)
    bl HSD_Rand
    clrlwi r3, r3, 16
    li r0, 0x0
    mulli r3, r3, 0xa
    srawi r3, r3, 16
    addze r3, r3
    subi r3, r3, 0x5
    stw r3, 0xc0(r31)
    stw r0, 0xc4(r31)
    b lbl_80137824
lbl_80136EB0:
    lwz r3, 0xc4(r31)
    lis r0, 0x4330
    lfs f4, 0xe4(r31)
    xoris r3, r3, 0x8000
    lfs f5, 0xe0(r31)
    stw r3, 0x8c(r1)
    lfs f3, 0xe8(r31)
    stw r0, 0x88(r1)
    lfd f1, lbl_8027AD30(r2)
    lfd f0, 0x88(r1)
    lfs f2, lbl_8027AD3C(r2)
    fsubs f0, f0, f1
    lwz r4, lbl_8027703C(r13)
    stfs f4, 0x3c(r1)
    fmuls f0, f2, f0
    stfs f5, 0x38(r1)
    stfs f3, 0x40(r1)
    fctiwz f0, f0
    stfd f0, 0x80(r1)
    lwz r3, 0x84(r1)
    addi r0, r3, 0x2
    rlwinm r0, r0, 0, 16, 29
    lfsx f0, r4, r0
    fadds f0, f4, f0
    stfs f5, 0x3c(r31)
    stfs f0, 0x40(r31)
    stfs f3, 0x44(r31)
    lwz r3, 0xc4(r31)
    lwz r0, 0xc0(r31)
    stfs f0, 0x3c(r1)
    add r0, r3, r0
    stw r0, 0xc4(r31)
    b lbl_80137824
lbl_80136F34:
    lwz r3, 0x4(r31)
    li r5, 0x5
    lwz r27, 0x14(r31)
    li r6, -0x1
    lwz r3, 0x40(r3)
    lwz r3, 0x114(r3)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lfs f2, 0xc(r3)
    stfs f2, 0x2c(r1)
    lfs f1, 0x1c(r3)
    stfs f1, 0x30(r1)
    lfs f5, 0x2c(r3)
    addi r3, r1, 0x2c
    stfs f5, 0x34(r1)
    lwz r4, 0x14(r31)
    lwz r4, 0x3c(r4)
    lwz r4, 0xa8(r4)
    lfs f0, 0x50(r4)
    lfs f4, 0x60(r4)
    lfs f3, 0x70(r4)
    fsubs f2, f0, f2
    fsubs f1, f4, f1
    stfs f0, 0x20(r1)
    fsubs f0, f3, f5
    stfs f4, 0x24(r1)
    stfs f3, 0x28(r1)
    stfs f2, 0x2c(r1)
    stfs f1, 0x30(r1)
    stfs f0, 0x34(r1)
    bl fn_80042254
    lwz r0, 0x2c(r31)
    add r0, r3, r0
    addi r3, r1, 0x2c
    slwi r0, r0, 16
    srawi r28, r0, 16
    bl fn_800421C4
    lwz r4, 0x30(r31)
    subfic r0, r3, 0x4000
    cmpwi r28, 0x222
    subf r0, r4, r0
    slwi r0, r0, 16
    srawi r6, r0, 16
    ble lbl_80136FEC
    li r28, 0x222
    b lbl_80136FF8
lbl_80136FEC:
    cmpwi r28, -0x222
    bge lbl_80136FF8
    li r28, -0x222
lbl_80136FF8:
    cmpwi r6, 0x222
    ble lbl_80137008
    li r6, 0x222
    b lbl_80137014
lbl_80137008:
    cmpwi r6, -0x222
    bge lbl_80137014
    li r6, -0x222
lbl_80137014:
    lwz r5, 0x2c(r31)
    lis r4, 0x4330
    xoris r3, r28, 0x8000
    xoris r0, r6, 0x8000
    subf r5, r28, r5
    stw r3, 0x8c(r1)
    lfd f4, lbl_8027AD30(r2)
    stw r5, 0x2c(r31)
    lfs f5, lbl_8027AD28(r2)
    lwz r3, 0x30(r31)
    stw r4, 0x88(r1)
    add r3, r3, r6
    lfs f1, lbl_8027AD3C(r2)
    stw r3, 0x30(r31)
    lfd f0, 0x88(r1)
    lwz r3, 0x2c(r31)
    stw r0, 0x84(r1)
    fsubs f3, f0, f4
    neg r0, r3
    stw r0, 0x30(r26)
    lwz r3, 0x3c(r27)
    stw r4, 0x80(r1)
    lfs f2, 0x38(r3)
    lfd f0, 0x80(r1)
    fnmsubs f3, f5, f3, f2
    stw r4, 0x90(r1)
    fsubs f2, f0, f4
    stfs f3, 0x38(r3)
    lwz r3, 0x3c(r27)
    lfs f0, 0xe8(r3)
    fnmsubs f0, f5, f2, f0
    stfs f0, 0xe8(r3)
    lwz r3, 0x3c(r27)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x4
    stw r0, 0x0(r3)
    lwz r3, 0x3c(r27)
    lwz r0, 0xb4(r3)
    ori r0, r0, 0x4
    stw r0, 0xb4(r3)
    lfs f3, 0xe0(r31)
    lwz r4, lbl_8027703C(r13)
    stfs f3, 0x2c(r1)
    lfs f2, 0xe4(r31)
    stfs f2, 0x30(r1)
    lfs f0, 0xe8(r31)
    stfs f0, 0x34(r1)
    lwz r0, 0xc4(r31)
    xoris r0, r0, 0x8000
    stw r0, 0x94(r1)
    lfd f0, 0x90(r1)
    fsubs f0, f0, f4
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x98(r1)
    lwz r3, 0x9c(r1)
    addi r0, r3, 0x2
    rlwinm r0, r0, 0, 16, 29
    lfsx f0, r4, r0
    fadds f0, f2, f0
    stfs f0, 0x30(r1)
    stfs f3, 0x3c(r31)
    lfs f0, 0x30(r1)
    stfs f0, 0x40(r31)
    lfs f0, 0x34(r1)
    stfs f0, 0x44(r31)
    lwz r3, 0xc4(r31)
    lwz r0, 0xc0(r31)
    add r0, r3, r0
    stw r0, 0xc4(r31)
    b lbl_80137824
lbl_80137130:
    lwz r3, 0x4(r31)
    li r5, 0x5
    lwz r27, 0x14(r31)
    li r6, -0x1
    lwz r3, 0x40(r3)
    lwz r3, 0x114(r3)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lfs f2, 0xc(r3)
    stfs f2, 0x14(r1)
    lfs f1, 0x1c(r3)
    stfs f1, 0x18(r1)
    lfs f5, 0x2c(r3)
    addi r3, r1, 0x14
    stfs f5, 0x1c(r1)
    lwz r4, 0x14(r31)
    lwz r4, 0x3c(r4)
    lwz r4, 0xa8(r4)
    lfs f0, 0x50(r4)
    lfs f4, 0x60(r4)
    lfs f3, 0x70(r4)
    fsubs f2, f0, f2
    fsubs f1, f4, f1
    stfs f0, 0x8(r1)
    fsubs f0, f3, f5
    stfs f4, 0xc(r1)
    stfs f3, 0x10(r1)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl fn_80042254
    lwz r0, 0x2c(r31)
    add r0, r3, r0
    addi r3, r1, 0x14
    slwi r0, r0, 16
    srawi r28, r0, 16
    bl fn_800421C4
    lwz r4, 0x30(r31)
    subfic r0, r3, 0x4000
    cmpwi r28, 0x222
    subf r0, r4, r0
    slwi r0, r0, 16
    srawi r6, r0, 16
    ble lbl_801371E8
    li r28, 0x222
    b lbl_801371F4
lbl_801371E8:
    cmpwi r28, -0x222
    bge lbl_801371F4
    li r28, -0x222
lbl_801371F4:
    cmpwi r6, 0x222
    ble lbl_80137204
    li r6, 0x222
    b lbl_80137210
lbl_80137204:
    cmpwi r6, -0x222
    bge lbl_80137210
    li r6, -0x222
lbl_80137210:
    lwz r5, 0x2c(r31)
    lis r4, 0x4330
    xoris r0, r28, 0x8000
    xoris r3, r6, 0x8000
    subf r5, r28, r5
    stw r0, 0x9c(r1)
    lfd f3, lbl_8027AD30(r2)
    li r0, 0x19
    stw r5, 0x2c(r31)
    lfs f4, lbl_8027AD28(r2)
    lwz r5, 0x30(r31)
    stw r4, 0x98(r1)
    add r5, r5, r6
    stw r5, 0x30(r31)
    lfd f0, 0x98(r1)
    lwz r5, 0x2c(r31)
    stw r3, 0x94(r1)
    fsubs f2, f0, f3
    neg r3, r5
    stw r3, 0x30(r26)
    lwz r3, 0x3c(r27)
    stw r4, 0x90(r1)
    lfs f1, 0x38(r3)
    lfd f0, 0x90(r1)
    fnmsubs f2, f4, f2, f1
    fsubs f1, f0, f3
    stfs f2, 0x38(r3)
    lwz r3, 0x3c(r27)
    lfs f0, 0xe8(r3)
    fnmsubs f0, f4, f1, f0
    stfs f0, 0xe8(r3)
    lwz r4, 0x3c(r27)
    lwz r3, 0x0(r4)
    ori r3, r3, 0x4
    stw r3, 0x0(r4)
    lwz r4, 0x3c(r27)
    lwz r3, 0xb4(r4)
    ori r3, r3, 0x4
    stw r3, 0xb4(r4)
    lwz r4, 0x2c(r31)
    lwz r3, 0x30(r31)
    addi r4, r4, 0x2
    lwz r5, lbl_8027703C(r13)
    srawi r8, r4, 2
    addi r3, r3, 0x2
    rlwinm r4, r8, 2, 16, 29
    lfs f1, 0x38(r31)
    srawi r6, r3, 2
    lfsx f0, r5, r4
    rlwinm r7, r6, 2, 16, 29
    addi r3, r8, 0x1000
    fmuls f1, f1, f0
    lfsx f0, r5, r7
    addi r4, r6, 0x1000
    rlwinm r3, r3, 2, 16, 29
    rlwinm r4, r4, 2, 16, 29
    fmuls f0, f1, f0
    stfs f0, 0x54(r31)
    lwz r5, lbl_8027703C(r13)
    lfs f1, 0x38(r31)
    lfsx f0, r5, r4
    fneg f0, f0
    fmuls f0, f1, f0
    stfs f0, 0x58(r31)
    lwz r4, lbl_8027703C(r13)
    lfs f2, 0x38(r31)
    lfsx f1, r4, r3
    lfsx f0, r4, r7
    fmuls f1, f2, f1
    fmuls f0, f1, f0
    stfs f0, 0x5c(r31)
    stw r0, 0xb8(r26)
lbl_80137330:
    mr r3, r31
    bl fn_8010C448
    b lbl_80137824
lbl_8013733C:
    lfs f0, lbl_8027AD2C(r2)
    stfs f0, 0x54(r31)
    stfs f0, 0x58(r31)
    stfs f0, 0x5c(r31)
    stfs f0, 0x88(r31)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lis r3, 0x4330
    stw r0, 0x9c(r1)
    li r0, 0x1f
    lfd f3, lbl_8027AD30(r2)
    stw r3, 0x98(r1)
    lfs f2, lbl_8027AD58(r2)
    lfd f0, 0x98(r1)
    lfs f1, lbl_8027AD5C(r2)
    fsubs f3, f0, f3
    lfs f0, lbl_8027AD2C(r2)
    fmuls f2, f2, f3
    fdivs f1, f2, f1
    stfs f1, 0x84(r31)
    stfs f0, 0x8c(r31)
    stfs f0, 0x90(r31)
    stw r0, 0xb8(r26)
lbl_80137398:
    mr r3, r31
    bl fn_8010C084
    mr r3, r26
    bl fn_80107314
    lfs f1, lbl_8027AD60(r2)
    li r3, 0x0
    li r4, 0x2
    bl fn_801080FC
    b lbl_80137824
lbl_801373BC:
    lwz r27, 0x14(r31)
    bl HSD_Rand
    slwi r3, r3, 16
    lis r0, 0x4330
    srawi r3, r3, 16
    stw r0, 0x98(r1)
    addze r4, r3
    lfd f1, lbl_8027AD30(r2)
    xoris r0, r4, 0x8000
    lfs f2, lbl_8027AD28(r2)
    stw r0, 0x9c(r1)
    lwz r3, 0x3c(r27)
    lfd f0, 0x98(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    stfs f0, 0x38(r3)
    lwz r3, 0x3c(r27)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x4
    stw r0, 0x0(r3)
    lwz r0, 0x2c(r31)
    add r0, r0, r4
    stw r0, 0x2c(r31)
    lwz r0, 0x2c(r31)
    neg r0, r0
    stw r0, 0x30(r26)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x94(r1)
    lfd f1, lbl_8027AD30(r2)
    stw r0, 0x90(r1)
    lwz r3, 0x2c(r31)
    lfd f0, 0x90(r1)
    lfd f4, lbl_8027AD68(r2)
    addi r0, r3, 0x2
    fsub f0, f0, f1
    srawi r3, r0, 2
    addi r0, r3, 0x1000
    lfd f2, lbl_8027AD70(r2)
    lwz r4, lbl_8027703C(r13)
    rlwinm r3, r3, 2, 16, 29
    fmul f3, f4, f0
    lfs f1, 0x38(r31)
    lfsx f0, r4, r3
    rlwinm r0, r0, 2, 16, 29
    fmuls f0, f1, f0
    fdiv f2, f3, f2
    stfs f0, 0x54(r31)
    lwz r3, lbl_8027703C(r13)
    lfs f1, 0x38(r31)
    lfsx f0, r3, r0
    fmuls f0, f1, f0
    fadd f1, f4, f2
    stfs f0, 0x5c(r31)
    frsp f1, f1
    lfs f0, 0x54(r31)
    fmuls f0, f0, f1
    stfs f0, 0x54(r31)
    lfs f0, 0x5c(r31)
    fmuls f0, f0, f1
    stfs f0, 0x5c(r31)
    lfs f0, 0x54(r31)
    fneg f0, f0
    stfs f0, 0x54(r31)
    lfs f0, 0x5c(r31)
    fneg f0, f0
    stfs f0, 0x5c(r31)
    bl HSD_Rand
    clrlwi r0, r3, 16
    lis r3, 0x4330
    mulli r4, r0, 0x14
    stw r3, 0x88(r1)
    lfd f1, lbl_8027AD30(r2)
    li r0, 0x24
    lfs f2, lbl_8027AD3C(r2)
    srawi r4, r4, 16
    addze r4, r4
    stw r3, 0xa0(r1)
    addi r3, r4, 0x28
    lfs f3, lbl_8027AD28(r2)
    neg r3, r3
    xoris r3, r3, 0x8000
    stw r3, 0x8c(r1)
    lfd f0, 0x88(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x80(r1)
    lwz r3, 0x84(r1)
    xoris r3, r3, 0x8000
    stw r3, 0xa4(r1)
    lfd f0, 0xa0(r1)
    fsubs f0, f0, f1
    fmuls f0, f3, f0
    stfs f0, 0x60(r31)
    stw r0, 0xb8(r26)
lbl_80137540:
    lwz r27, 0x14(r31)
    mr r3, r31
    bl fn_8010C084
    lwz r4, 0x3c(r27)
    mr r3, r26
    lfs f0, 0x60(r31)
    lfs f1, 0x250(r4)
    fadds f0, f1, f0
    stfs f0, 0x250(r4)
    lwz r4, 0x3c(r27)
    lwz r0, 0x21c(r4)
    ori r0, r0, 0x4
    stw r0, 0x21c(r4)
    bl fn_80107314
    lfs f1, lbl_8027AD60(r2)
    li r3, 0x0
    li r4, 0x2
    bl fn_801080FC
    b lbl_80137824
lbl_8013758C:
    lwz r0, 0x10(r26)
    lwz r27, 0x14(r31)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_801375C4
    li r4, 0x4
    bl fn_8010BF54
    li r3, 0x300
    li r4, 0x20e
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    lfs f31, 0x38(r31)
    b lbl_801375D0
lbl_801375C4:
    lfs f1, lbl_8027AD78(r2)
    lfs f0, 0x38(r31)
    fmuls f31, f1, f0
lbl_801375D0:
    lfs f1, lbl_8027AD2C(r2)
    lfs f0, lbl_8027AD7C(r2)
    stfs f1, 0x84(r31)
    fmuls f0, f0, f31
    stfs f1, 0x88(r31)
    stfs f1, 0x8c(r31)
    stfs f0, 0x90(r31)
    bl HSD_Rand
    clrlwi r3, r3, 16
    lis r0, 0x4330
    mulli r3, r3, 0x2aaa
    stw r0, 0xa0(r1)
    lfd f2, lbl_8027AD30(r2)
    lfs f3, lbl_8027AD28(r2)
    srawi r0, r3, 16
    lwz r3, 0x3c(r27)
    addze r4, r0
    lfs f0, lbl_8027AD2C(r2)
    subi r4, r4, 0x1555
    xoris r0, r4, 0x8000
    stw r0, 0xa4(r1)
    lfd f1, 0xa0(r1)
    fsubs f1, f1, f2
    fmuls f1, f3, f1
    stfs f1, 0x38(r3)
    lwz r3, 0x3c(r27)
    stfs f0, 0x1a4(r3)
    lwz r3, 0x3c(r27)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x4
    stw r0, 0x0(r3)
    lwz r3, 0x3c(r27)
    lwz r0, 0x168(r3)
    ori r0, r0, 0x4
    stw r0, 0x168(r3)
    lwz r0, 0x2c(r31)
    add r0, r0, r4
    stw r0, 0x2c(r31)
    lwz r0, 0x2c(r31)
    neg r0, r0
    stw r0, 0x30(r26)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x9c(r1)
    lfd f1, lbl_8027AD30(r2)
    stw r0, 0x98(r1)
    lwz r3, 0x2c(r31)
    lfd f0, 0x98(r1)
    lfs f3, lbl_8027AD80(r2)
    addi r0, r3, 0x2
    fsubs f0, f0, f1
    srawi r3, r0, 2
    addi r0, r3, 0x1000
    lfs f1, lbl_8027AD5C(r2)
    lwz r4, lbl_8027703C(r13)
    rlwinm r3, r3, 2, 16, 29
    fmuls f2, f3, f0
    lfsx f0, r4, r3
    rlwinm r0, r0, 2, 16, 29
    fmuls f0, f31, f0
    fdivs f1, f2, f1
    stfs f0, 0x54(r31)
    lwz r3, lbl_8027703C(r13)
    lfsx f0, r3, r0
    fmuls f0, f31, f0
    fadds f1, f3, f1
    stfs f0, 0x5c(r31)
    lfs f0, 0x54(r31)
    fmuls f0, f0, f1
    stfs f0, 0x54(r31)
    lfs f0, 0x5c(r31)
    fmuls f0, f0, f1
    stfs f0, 0x5c(r31)
    lfs f0, 0x54(r31)
    fneg f0, f0
    stfs f0, 0x54(r31)
    lfs f0, 0x5c(r31)
    fneg f0, f0
    stfs f0, 0x5c(r31)
    bl HSD_Rand
    clrlwi r0, r3, 16
    lis r3, 0x4330
    mulli r4, r0, 0x14
    stw r3, 0x90(r1)
    lfd f1, lbl_8027AD30(r2)
    li r0, 0x29
    lfs f2, lbl_8027AD3C(r2)
    srawi r4, r4, 16
    addze r4, r4
    stw r3, 0x80(r1)
    addi r3, r4, 0x28
    lfs f3, lbl_8027AD28(r2)
    neg r3, r3
    xoris r3, r3, 0x8000
    stw r3, 0x94(r1)
    lfd f0, 0x90(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x88(r1)
    lwz r3, 0x8c(r1)
    xoris r3, r3, 0x8000
    stw r3, 0x84(r1)
    lfd f0, 0x80(r1)
    fsubs f0, f0, f1
    fmuls f0, f3, f0
    stfs f0, 0x60(r31)
    stw r0, 0xb8(r26)
lbl_80137784:
    lwz r27, 0x14(r31)
    mr r3, r31
    bl fn_8010C084
    lwz r4, 0x3c(r27)
    mr r3, r26
    lfs f0, 0x60(r31)
    lfs f1, 0x250(r4)
    fadds f0, f1, f0
    stfs f0, 0x250(r4)
    lwz r4, 0x3c(r27)
    lwz r0, 0x21c(r4)
    ori r0, r0, 0x4
    stw r0, 0x21c(r4)
    bl fn_80107314
    lfs f1, lbl_8027AD2C(r2)
    li r3, 0x4
    li r4, 0x1
    bl fn_801080FC
    lfs f1, lbl_8027AD60(r2)
    li r3, 0x0
    li r4, 0x2
    bl fn_801080FC
    b lbl_80137824
lbl_801377E0:
    lfs f1, lbl_8027AD84(r2)
    mr r3, r31
    li r4, 0x0
    bl fn_8010C47C
    b lbl_80137824
lbl_801377F4:
    lwz r3, 0xc0(r26)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r26)
    bgt lbl_80137824
    lwz r0, 0xbc(r26)
    stw r0, 0xb8(r26)
    b lbl_80137824
lbl_80137810:
    li r0, 0xf1
    stw r0, 0xb8(r26)
lbl_80137818:
    li r0, -0x1
    li r30, 0x1
    stw r0, 0xb8(r26)
lbl_80137824:
    mr r3, r30
    psq_l f31, 0xc8(r1), 0, 0
    lfd f31, 0xc0(r1)
    lmw r26, 0xa8(r1)
    lwz r0, 0xd4(r1)
    mtlr r0
    addi r1, r1, 0xd0
    blr
}

asm void fn_80137844() {
    nofralloc
    stwu r1, -0xd0(r1)
    mflr r0
    stw r0, 0xd4(r1)
    stfd f31, 0xc0(r1)
    psq_st f31, 0xc8(r1), 0, 0
    stmw r25, 0xa4(r1)
    mr r26, r3
    li r30, 0x0
    lwz r0, 0xb8(r3)
    addi r31, r26, 0xc4
    cmpwi r0, 0x32
    beq lbl_80137E14
    bge lbl_801378A8
    cmpwi r0, 0xa
    beq lbl_80137B8C
    bge lbl_80137890
    cmpwi r0, 0x0
    beq lbl_801378D4
    b lbl_80137E14
lbl_80137890:
    cmpwi r0, 0x29
    beq lbl_80137D74
    bge lbl_80137E14
    cmpwi r0, 0x28
    bge lbl_80137B98
    b lbl_80137E14
lbl_801378A8:
    cmpwi r0, 0xef
    beq lbl_80137DE4
    bge lbl_801378C4
    cmpwi r0, 0x3c
    beq lbl_80137DD0
    blt lbl_80137E14
    b lbl_80137E14
lbl_801378C4:
    cmpwi r0, 0xf1
    beq lbl_80137E08
    bge lbl_80137E14
    b lbl_80137E00
lbl_801378D4:
    lwz r29, 0x4(r31)
    lwz r28, 0x14(r31)
    lwz r3, 0x114(r29)
    lha r5, 0x1c(r31)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r31)
    bl fn_80114B0C
    mr r0, r3
    addi r3, r1, 0x44
    mr r27, r0
    bl PSMTXIdentity
    lwz r0, 0x28(r31)
    addi r3, r1, 0x14
    lwz r6, 0x1b0(r29)
    li r4, 0x58
    subfic r5, r0, 0x4000
    lwz r8, lbl_8027703C(r13)
    addi r0, r5, 0x2
    lwz r5, 0x24(r31)
    srawi r7, r0, 2
    addi r0, r7, 0x1000
    subf r25, r6, r5
    rlwinm r5, r7, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r8, r5
    lfsx f2, r8, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    addi r0, r25, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lwz r4, 0x1b0(r29)
    addi r3, r1, 0x44
    lwz r0, 0x24(r31)
    lfs f9, 0xc(r27)
    subf r4, r4, r0
    lfs f8, 0x1c(r27)
    addi r0, r4, 0x2
    lwz r5, lbl_8027703C(r13)
    srawi r4, r0, 2
    lfs f2, 0x70(r31)
    rlwinm r0, r4, 2, 16, 29
    lfs f4, 0x74(r31)
    lfsx f0, r5, r0
    addi r0, r4, 0x1000
    rlwinm r0, r0, 2, 16, 29
    lfs f7, 0x2c(r27)
    fmuls f3, f4, f0
    lfsx f5, r5, r0
    lfs f6, 0x6c(r31)
    fneg f1, f0
    fmuls f0, f4, f5
    stfs f9, 0x8(r1)
    fmadds f3, f6, f5, f3
    stfs f8, 0xc(r1)
    fmadds f0, f6, f1, f0
    fadds f2, f8, f2
    stfs f7, 0x10(r1)
    fadds f1, f9, f3
    fadds f0, f7, f0
    stfs f2, 0xc(r1)
    stfs f1, 0x3c(r31)
    stfs f2, 0x40(r31)
    stfs f0, 0x44(r31)
    lwz r4, 0x3c(r28)
    stfs f1, 0x8(r1)
    addi r4, r4, 0x74
    stfs f0, 0x10(r1)
    bl PSMTXCopy
    lwz r6, 0x3c(r28)
    li r0, 0x0
    lfs f1, lbl_8027AD38(r2)
    mr r3, r31
    lwz r5, 0x0(r6)
    li r4, 0x0
    ori r5, r5, 0x20
    stw r5, 0x0(r6)
    lwz r7, 0x1b0(r29)
    lwz r6, 0x24(r31)
    lwz r5, 0x28(r31)
    subf r6, r7, r6
    lwz r7, lbl_8027703C(r13)
    addi r6, r6, 0x2
    addi r5, r5, 0x2
    srawi r9, r6, 2
    lfs f2, 0x38(r31)
    rlwinm r6, r9, 2, 16, 29
    srawi r5, r5, 2
    lfsx f0, r7, r6
    addi r6, r5, 0x1000
    rlwinm r8, r5, 2, 16, 29
    addi r5, r9, 0x1000
    fmuls f2, f2, f0
    lfsx f0, r7, r8
    rlwinm r6, r6, 2, 16, 29
    rlwinm r5, r5, 2, 16, 29
    fmuls f0, f2, f0
    stfs f0, 0x54(r31)
    lwz r7, lbl_8027703C(r13)
    lfs f2, 0x38(r31)
    lfsx f0, r7, r6
    fneg f0, f0
    fmuls f0, f2, f0
    stfs f0, 0x58(r31)
    lwz r6, lbl_8027703C(r13)
    lfs f3, 0x38(r31)
    lfsx f2, r6, r5
    lfsx f0, r6, r8
    fmuls f2, f3, f2
    fmuls f0, f2, f0
    stfs f0, 0x5c(r31)
    lwz r6, 0x1b0(r29)
    lwz r5, 0x24(r31)
    subf r5, r6, r5
    stw r5, 0x2c(r31)
    lwz r5, 0x28(r31)
    stw r5, 0x30(r31)
    lwz r5, 0x2c(r31)
    neg r5, r5
    stw r5, 0x30(r26)
    stw r0, 0x34(r26)
    stw r0, 0x38(r26)
    bl fn_8010C47C
    lwz r4, 0x58(r26)
    mr r3, r27
    lfs f0, lbl_8027AD2C(r2)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    lfs f0, lbl_8027AD2C(r2)
    lwz r3, 0x3c(r28)
    stfs f0, 0xe8(r3)
    lwz r3, 0x3c(r28)
    stfs f0, 0x38(r3)
    lwz r3, 0x3c(r28)
    stfs f0, 0x250(r3)
    lwz r3, 0x3c(r28)
    lwz r0, 0xb4(r3)
    ori r0, r0, 0x4
    stw r0, 0xb4(r3)
    lwz r3, 0x3c(r28)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x4
    stw r0, 0x0(r3)
    lwz r3, 0x3c(r28)
    lwz r0, 0x21c(r3)
    ori r0, r0, 0x4
    stw r0, 0x21c(r3)
    b lbl_80137E14
lbl_80137B8C:
    mr r3, r31
    bl fn_8010C448
    b lbl_80137E14
lbl_80137B98:
    lwz r0, 0x10(r26)
    lwz r25, 0x14(r31)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80137BD0
    li r4, 0x4
    bl fn_8010BF54
    li r3, 0x300
    li r4, 0x20e
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    lfs f31, 0x38(r31)
    b lbl_80137BDC
lbl_80137BD0:
    lfs f1, lbl_8027AD78(r2)
    lfs f0, 0x38(r31)
    fmuls f31, f1, f0
lbl_80137BDC:
    lfs f1, lbl_8027AD2C(r2)
    lfs f0, lbl_8027AD7C(r2)
    stfs f1, 0x84(r31)
    fmuls f0, f0, f31
    stfs f1, 0x88(r31)
    stfs f1, 0x8c(r31)
    stfs f0, 0x90(r31)
    bl HSD_Rand
    clrlwi r3, r3, 16
    lis r0, 0x4330
    mulli r3, r3, 0x2aaa
    stw r0, 0x78(r1)
    lfd f1, lbl_8027AD30(r2)
    lfs f2, lbl_8027AD28(r2)
    srawi r0, r3, 16
    lwz r3, 0x3c(r25)
    addze r4, r0
    subi r4, r4, 0x1555
    xoris r0, r4, 0x8000
    stw r0, 0x7c(r1)
    lfd f0, 0x78(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    stfs f0, 0x38(r3)
    lwz r3, 0x3c(r25)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x4
    stw r0, 0x0(r3)
    lwz r0, 0x2c(r31)
    add r0, r0, r4
    stw r0, 0x2c(r31)
    lwz r0, 0x2c(r31)
    neg r0, r0
    stw r0, 0x30(r26)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x84(r1)
    lfd f1, lbl_8027AD30(r2)
    stw r0, 0x80(r1)
    lwz r3, 0x2c(r31)
    lfd f0, 0x80(r1)
    lfs f3, lbl_8027AD80(r2)
    addi r0, r3, 0x2
    fsubs f0, f0, f1
    srawi r3, r0, 2
    addi r0, r3, 0x1000
    lfs f1, lbl_8027AD5C(r2)
    lwz r4, lbl_8027703C(r13)
    rlwinm r3, r3, 2, 16, 29
    fmuls f2, f3, f0
    lfsx f0, r4, r3
    rlwinm r0, r0, 2, 16, 29
    fmuls f0, f31, f0
    fdivs f1, f2, f1
    stfs f0, 0x54(r31)
    lwz r3, lbl_8027703C(r13)
    lfsx f0, r3, r0
    fmuls f0, f31, f0
    fadds f1, f3, f1
    stfs f0, 0x5c(r31)
    lfs f0, 0x54(r31)
    fmuls f0, f0, f1
    stfs f0, 0x54(r31)
    lfs f0, 0x5c(r31)
    fmuls f0, f0, f1
    stfs f0, 0x5c(r31)
    lfs f0, 0x54(r31)
    fneg f0, f0
    stfs f0, 0x54(r31)
    lfs f0, 0x5c(r31)
    fneg f0, f0
    stfs f0, 0x5c(r31)
    bl HSD_Rand
    clrlwi r0, r3, 16
    lis r3, 0x4330
    mulli r4, r0, 0x14
    stw r3, 0x88(r1)
    lfd f1, lbl_8027AD30(r2)
    li r0, 0x29
    lfs f2, lbl_8027AD3C(r2)
    srawi r4, r4, 16
    addze r4, r4
    stw r3, 0x98(r1)
    addi r3, r4, 0x28
    lfs f3, lbl_8027AD28(r2)
    neg r3, r3
    xoris r3, r3, 0x8000
    stw r3, 0x8c(r1)
    lfd f0, 0x88(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x90(r1)
    lwz r3, 0x94(r1)
    xoris r3, r3, 0x8000
    stw r3, 0x9c(r1)
    lfd f0, 0x98(r1)
    fsubs f0, f0, f1
    fmuls f0, f3, f0
    stfs f0, 0x60(r31)
    stw r0, 0xb8(r26)
lbl_80137D74:
    lwz r25, 0x14(r31)
    mr r3, r31
    bl fn_8010C084
    lwz r4, 0x3c(r25)
    mr r3, r26
    lfs f0, 0x60(r31)
    lfs f1, 0x250(r4)
    fadds f0, f1, f0
    stfs f0, 0x250(r4)
    lwz r4, 0x3c(r25)
    lwz r0, 0x21c(r4)
    ori r0, r0, 0x4
    stw r0, 0x21c(r4)
    bl fn_80107314
    lfs f1, lbl_8027AD2C(r2)
    li r3, 0x4
    li r4, 0x1
    bl fn_801080FC
    lfs f1, lbl_8027AD60(r2)
    li r3, 0x0
    li r4, 0x2
    bl fn_801080FC
    b lbl_80137E14
lbl_80137DD0:
    lfs f1, lbl_8027AD84(r2)
    mr r3, r31
    li r4, 0x0
    bl fn_8010C47C
    b lbl_80137E14
lbl_80137DE4:
    lwz r3, 0xc0(r26)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r26)
    bgt lbl_80137E14
    lwz r0, 0xbc(r26)
    stw r0, 0xb8(r26)
    b lbl_80137E14
lbl_80137E00:
    li r0, 0xf1
    stw r0, 0xb8(r26)
lbl_80137E08:
    li r0, -0x1
    li r30, 0x1
    stw r0, 0xb8(r26)
lbl_80137E14:
    mr r3, r30
    psq_l f31, 0xc8(r1), 0, 0
    lfd f31, 0xc0(r1)
    lmw r25, 0xa4(r1)
    lwz r0, 0xd4(r1)
    mtlr r0
    addi r1, r1, 0xd0
    blr
}

asm void fn_80137E34() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stmw r26, 0x48(r1)
    mr r27, r3
    li r30, 0x0
    addi r31, r27, 0xc4
    lwz r0, 0xb8(r3)
    cmpwi r0, 0x32
    beq lbl_80138144
    bge lbl_80137E84
    cmpwi r0, 0xa
    beq lbl_801380F0
    bge lbl_80137E78
    cmpwi r0, 0x0
    beq lbl_80137EB0
    b lbl_80138144
lbl_80137E78:
    cmpwi r0, 0x28
    beq lbl_80138144
    b lbl_80138144
lbl_80137E84:
    cmpwi r0, 0xef
    beq lbl_80138114
    bge lbl_80137EA0
    cmpwi r0, 0x3c
    beq lbl_80138144
    blt lbl_80138144
    b lbl_80138144
lbl_80137EA0:
    cmpwi r0, 0xf1
    beq lbl_80138138
    bge lbl_80138144
    b lbl_80138130
lbl_80137EB0:
    lwz r29, 0x4(r31)
    addi r3, r1, 0x8
    lwz r26, 0x14(r31)
    bl PSMTXIdentity
    lwz r3, 0x114(r29)
    li r5, 0x6
    li r6, -0x1
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lwz r4, 0x3c(r26)
    mr r28, r3
    addi r4, r4, 0x128
    bl PSMTXCopy
    lwz r4, 0x3c(r26)
    lis r3, 0x800
    lfs f0, lbl_8027AD2C(r2)
    addi r0, r3, 0x4400
    stfs f0, 0x134(r4)
    stfs f0, 0x144(r4)
    stfs f0, 0x154(r4)
    lfs f0, 0xc(r28)
    stfs f0, 0x3c(r31)
    lfs f0, 0x1c(r28)
    stfs f0, 0x40(r31)
    lfs f0, 0x2c(r28)
    stfs f0, 0x44(r31)
    lwz r3, 0x140(r29)
    and. r0, r3, r0
    beq lbl_80137F60
    lwz r3, 0x288(r29)
    lis r0, 0x4330
    stw r0, 0x38(r1)
    xoris r0, r3, 0x8000
    lfd f2, lbl_8027AD30(r2)
    stw r0, 0x3c(r1)
    lfs f3, lbl_8027AD88(r2)
    lfd f1, 0x38(r1)
    lfs f0, lbl_8027AD8C(r2)
    fsubs f1, f1, f2
    fmuls f3, f3, f1
    fcmpo cr0, f3, f0
    ble lbl_80137F98
    fmr f3, f0
    b lbl_80137F98
lbl_80137F60:
    lwz r3, 0x288(r29)
    lis r0, 0x4330
    stw r0, 0x38(r1)
    xoris r0, r3, 0x8000
    lfd f2, lbl_8027AD30(r2)
    stw r0, 0x3c(r1)
    lfs f3, lbl_8027AD90(r2)
    lfd f1, 0x38(r1)
    lfs f0, lbl_8027AD94(r2)
    fsubs f1, f1, f2
    fmuls f3, f3, f1
    fcmpo cr0, f3, f0
    ble lbl_80137F98
    fmr f3, f0
lbl_80137F98:
    lwz r3, 0x890(r29)
    lis r0, 0x4330
    lwz r5, lbl_8027703C(r13)
    neg r3, r3
    lwz r6, 0x88c(r29)
    addi r4, r3, 0x2
    lfs f5, lbl_8027AD2C(r2)
    srawi r7, r4, 2
    addi r3, r6, 0x2
    rlwinm r4, r7, 2, 16, 29
    stw r0, 0x40(r1)
    lfsx f1, r5, r4
    rlwinm r6, r3, 0, 16, 29
    addi r3, r7, 0x1000
    lfsx f0, r5, r6
    fmuls f1, f3, f1
    rlwinm r3, r3, 2, 16, 29
    stw r0, 0x38(r1)
    lfd f4, lbl_8027AD30(r2)
    fmuls f0, f1, f0
    lfs f2, lbl_8027AD78(r2)
    stfs f0, 0x54(r31)
    lwz r4, lbl_8027703C(r13)
    lfsx f1, r4, r3
    lfsx f0, r4, r6
    fmuls f1, f3, f1
    fmuls f0, f1, f0
    stfs f0, 0x5c(r31)
    lwz r3, 0x88c(r29)
    stfs f5, 0x84(r31)
    addi r0, r3, 0x2
    srawi r3, r0, 2
    stfs f5, 0x88(r31)
    addi r0, r3, 0x1000
    rlwinm r0, r0, 2, 16, 29
    stfs f5, 0x8c(r31)
    lwz r4, 0x288(r29)
    lwz r3, lbl_8027703C(r13)
    xoris r4, r4, 0x8000
    stw r4, 0x44(r1)
    lfsx f0, r3, r0
    lfd f1, 0x40(r1)
    stw r4, 0x3c(r1)
    fneg f0, f0
    fsubs f1, f1, f4
    lfd f3, 0x38(r1)
    fsubs f3, f3, f4
    fmuls f0, f1, f0
    fmadds f0, f3, f2, f0
    stfs f0, 0x90(r31)
    lfs f0, 0x90(r31)
    fcmpo cr0, f0, f5
    bge lbl_80138070
    stfs f5, 0x90(r31)
lbl_80138070:
    lwz r4, 0x890(r29)
    li r0, 0x0
    lfs f1, lbl_8027AD38(r2)
    mr r3, r31
    neg r5, r4
    li r4, 0x1
    stw r5, 0x2c(r31)
    lwz r5, 0x88c(r29)
    stw r5, 0x30(r31)
    lwz r5, 0x2c(r31)
    neg r5, r5
    stw r5, 0x30(r27)
    stw r0, 0x34(r27)
    stw r0, 0x38(r27)
    bl fn_8010C47C
    lwz r4, 0x58(r27)
    mr r3, r28
    lfs f0, lbl_8027AD2C(r2)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    b lbl_80138144
lbl_801380F0:
    mr r3, r31
    bl fn_8010C084
    mr r3, r27
    bl fn_80107314
    lfs f1, lbl_8027AD94(r2)
    li r3, 0x2
    li r4, 0x2
    bl fn_801080FC
    b lbl_80138144
lbl_80138114:
    lwz r3, 0xc0(r27)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r27)
    bgt lbl_80138144
    lwz r0, 0xbc(r27)
    stw r0, 0xb8(r27)
    b lbl_80138144
lbl_80138130:
    li r0, 0xf1
    stw r0, 0xb8(r27)
lbl_80138138:
    li r0, -0x1
    li r30, 0x1
    stw r0, 0xb8(r27)
lbl_80138144:
    mr r3, r30
    lmw r26, 0x48(r1)
    lwz r0, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_8013815C() {
    nofralloc
    stwu r1, -0x1b0(r1)
    mflr r0
    stw r0, 0x1b4(r1)
    stfd f31, 0x1a0(r1)
    psq_st f31, 0x1a8(r1), 0, 0
    stmw r25, 0x184(r1)
    mr r26, r3
    li r29, 0x0
    lwz r0, 0xb8(r3)
    addi r30, r26, 0xc4
    cmpwi r0, 0x29
    beq lbl_8013886C
    bge lbl_801381CC
    cmpwi r0, 0xa
    beq lbl_801385B8
    bge lbl_801381B4
    cmpwi r0, 0x1
    beq lbl_80138358
    bge lbl_8013892C
    cmpwi r0, 0x0
    bge lbl_80138208
    b lbl_8013892C
lbl_801381B4:
    cmpwi r0, 0xf
    beq lbl_80138644
    blt lbl_8013892C
    cmpwi r0, 0x28
    bge lbl_80138678
    b lbl_8013892C
lbl_801381CC:
    cmpwi r0, 0xee
    beq lbl_8013892C
    bge lbl_801381F0
    cmpwi r0, 0x3c
    beq lbl_801388E8
    bge lbl_8013892C
    cmpwi r0, 0x32
    beq lbl_8013892C
    b lbl_8013892C
lbl_801381F0:
    cmpwi r0, 0xf1
    beq lbl_80138920
    bge lbl_8013892C
    cmpwi r0, 0xf0
    bge lbl_80138918
    b lbl_801388FC
lbl_80138208:
    lwz r3, 0x4(r30)
    lwz r31, 0x14(r30)
    lwz r3, 0x114(r3)
    lha r5, 0x1c(r30)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r30)
    bl fn_80114B0C
    addi r4, r1, 0x11c
    mr r27, r3
    bl PSMTXCopy
    lwz r6, lbl_8027703C(r13)
    addi r3, r1, 0xec
    li r4, 0x5a
    addis r5, r6, 0x1
    lfs f1, 0x4000(r6)
    lfs f2, -0x8000(r5)
    bl PSMTXRotTrig
    addi r4, r1, 0x11c
    addi r3, r1, 0xec
    mr r5, r4
    bl PSMTXConcat
    lfs f2, 0xc(r27)
    addi r3, r1, 0x11c
    lfs f1, 0x1c(r27)
    lfs f0, 0x2c(r27)
    stfs f2, 0x20(r1)
    stfs f2, 0x3c(r30)
    stfs f1, 0x40(r30)
    stfs f0, 0x44(r30)
    lwz r4, 0x3c(r31)
    stfs f1, 0x24(r1)
    addi r4, r4, 0x74
    stfs f0, 0x28(r1)
    bl PSMTXCopy
    lwz r5, 0x3c(r31)
    mr r3, r30
    lfs f1, lbl_8027AD98(r2)
    li r4, 0x1
    lwz r0, 0x0(r5)
    ori r0, r0, 0x20
    stw r0, 0x0(r5)
    bl fn_8010C47C
    lwz r4, 0x58(r26)
    mr r3, r27
    lfs f0, lbl_8027AD9C(r2)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    lfs f0, lbl_8027AD9C(r2)
    lwz r3, 0x3c(r31)
    stfs f0, 0x38(r3)
    lwz r3, 0x3c(r31)
    stfs f0, 0xe8(r3)
    lwz r3, 0x3c(r31)
    stfs f0, 0x1a4(r3)
    lwz r3, 0x3c(r31)
    stfs f0, 0x254(r3)
    lwz r3, 0x3c(r31)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x4
    stw r0, 0x0(r3)
    lwz r3, 0x3c(r31)
    lwz r0, 0xb4(r3)
    ori r0, r0, 0x4
    stw r0, 0xb4(r3)
    lwz r3, 0x3c(r31)
    lwz r0, 0x168(r3)
    ori r0, r0, 0x4
    stw r0, 0x168(r3)
    lwz r3, 0x3c(r31)
    lwz r0, 0x21c(r3)
    ori r0, r0, 0x4
    stw r0, 0x21c(r3)
    b lbl_8013892C
lbl_80138358:
    lwz r28, 0x4(r30)
    lwz r27, 0x14(r30)
    lwz r3, 0x114(r28)
    lha r5, 0x1c(r30)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r30)
    bl fn_80114B0C
    mr r31, r3
    addi r3, r1, 0xbc
    bl PSMTXIdentity
    lwz r0, 0x28(r30)
    addi r3, r1, 0x8c
    lwz r6, 0x1b0(r28)
    li r4, 0x58
    subfic r5, r0, 0x4000
    lwz r8, lbl_8027703C(r13)
    addi r0, r5, 0x2
    lwz r5, 0x24(r30)
    srawi r7, r0, 2
    addi r0, r7, 0x1000
    subf r25, r6, r5
    rlwinm r5, r7, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r8, r5
    lfsx f2, r8, r0
    bl PSMTXRotTrig
    addi r4, r1, 0xbc
    addi r3, r1, 0x8c
    mr r5, r4
    bl PSMTXConcat
    addi r0, r25, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x8c
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0xbc
    addi r3, r1, 0x8c
    mr r5, r4
    bl PSMTXConcat
    lwz r4, 0x1b0(r28)
    addi r3, r1, 0xbc
    lwz r0, 0x24(r30)
    lfs f9, 0xc(r31)
    subf r4, r4, r0
    lfs f8, 0x1c(r31)
    addi r0, r4, 0x2
    lwz r5, lbl_8027703C(r13)
    srawi r4, r0, 2
    lfs f2, 0x70(r30)
    rlwinm r0, r4, 2, 16, 29
    lfs f4, 0x74(r30)
    lfsx f0, r5, r0
    addi r0, r4, 0x1000
    rlwinm r0, r0, 2, 16, 29
    lfs f7, 0x2c(r31)
    fmuls f3, f4, f0
    lfsx f5, r5, r0
    lfs f6, 0x6c(r30)
    fneg f1, f0
    fmuls f0, f4, f5
    stfs f9, 0x14(r1)
    fmadds f3, f6, f5, f3
    stfs f8, 0x18(r1)
    fmadds f0, f6, f1, f0
    fadds f2, f8, f2
    stfs f7, 0x1c(r1)
    fadds f1, f9, f3
    fadds f0, f7, f0
    stfs f2, 0x18(r1)
    stfs f1, 0x3c(r30)
    stfs f2, 0x40(r30)
    stfs f0, 0x44(r30)
    lwz r4, 0x3c(r27)
    stfs f1, 0x14(r1)
    addi r4, r4, 0x74
    stfs f0, 0x1c(r1)
    bl PSMTXCopy
    lwz r4, 0x3c(r27)
    li r0, 0x0
    lwz r3, 0x0(r4)
    ori r3, r3, 0x20
    stw r3, 0x0(r4)
    lwz r5, 0x1b0(r28)
    lwz r4, 0x24(r30)
    lwz r3, 0x28(r30)
    subf r4, r5, r4
    lwz r5, lbl_8027703C(r13)
    addi r4, r4, 0x2
    addi r3, r3, 0x2
    srawi r7, r4, 2
    lfs f1, 0x38(r30)
    rlwinm r4, r7, 2, 16, 29
    srawi r3, r3, 2
    lfsx f0, r5, r4
    addi r4, r3, 0x1000
    rlwinm r6, r3, 2, 16, 29
    addi r3, r7, 0x1000
    fmuls f1, f1, f0
    lfsx f0, r5, r6
    rlwinm r4, r4, 2, 16, 29
    rlwinm r3, r3, 2, 16, 29
    fmuls f0, f1, f0
    stfs f0, 0x54(r30)
    lwz r5, lbl_8027703C(r13)
    lfs f1, 0x38(r30)
    lfsx f0, r5, r4
    fneg f0, f0
    fmuls f0, f1, f0
    stfs f0, 0x58(r30)
    lwz r4, lbl_8027703C(r13)
    lfs f2, 0x38(r30)
    lfsx f1, r4, r3
    lfsx f0, r4, r6
    fmuls f1, f2, f1
    fmuls f0, f1, f0
    stfs f0, 0x5c(r30)
    lwz r4, 0x1b0(r28)
    lwz r3, 0x24(r30)
    subf r3, r4, r3
    stw r3, 0x2c(r30)
    lwz r3, 0x28(r30)
    stw r3, 0x30(r30)
    lwz r3, 0x2c(r30)
    neg r3, r3
    stw r3, 0x30(r26)
    stw r0, 0x34(r26)
    stw r0, 0x38(r26)
    lwz r3, 0x114(r28)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80138594
    lfs f1, lbl_8027ADA0(r2)
    lfs f0, lbl_8027ADA4(r2)
    stfs f1, 0x64(r30)
    lwz r3, 0x3c(r27)
    stfs f0, 0x1a4(r3)
    b lbl_801385A4
lbl_80138594:
    lfs f0, lbl_8027ADA4(r2)
    stfs f0, 0x64(r30)
    lwz r3, 0x3c(r27)
    stfs f0, 0x1a4(r3)
lbl_801385A4:
    lwz r3, 0x3c(r27)
    lwz r0, 0x168(r3)
    ori r0, r0, 0x4
    stw r0, 0x168(r3)
    b lbl_8013892C
lbl_801385B8:
    lwz r3, 0x4(r30)
    lwz r25, 0x14(r30)
    lwz r3, 0x114(r3)
    lha r5, 0x1c(r30)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r30)
    bl fn_80114B0C
    mr r26, r3
    addi r4, r1, 0x5c
    bl PSMTXCopy
    lwz r6, lbl_8027703C(r13)
    addi r3, r1, 0x2c
    li r4, 0x5a
    addis r5, r6, 0x1
    lfs f1, 0x4000(r6)
    lfs f2, -0x8000(r5)
    bl PSMTXRotTrig
    addi r4, r1, 0x5c
    addi r3, r1, 0x2c
    mr r5, r4
    bl PSMTXConcat
    lwz r4, 0x3c(r25)
    addi r3, r1, 0x5c
    addi r4, r4, 0x74
    bl PSMTXCopy
    lfs f2, 0xc(r26)
    lfs f1, 0x1c(r26)
    lfs f0, 0x2c(r26)
    stfs f2, 0x8(r1)
    stfs f2, 0x3c(r30)
    stfs f1, 0x40(r30)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    stfs f0, 0x44(r30)
    b lbl_8013892C
lbl_80138644:
    lwz r5, 0x14(r30)
    mr r3, r30
    lfs f0, 0x64(r30)
    lwz r4, 0x3c(r5)
    lfs f1, 0x254(r4)
    fadds f0, f1, f0
    stfs f0, 0x254(r4)
    lwz r4, 0x3c(r5)
    lwz r0, 0x21c(r4)
    ori r0, r0, 0x4
    stw r0, 0x21c(r4)
    bl fn_8010C448
    b lbl_8013892C
lbl_80138678:
    lwz r0, 0x10(r26)
    lwz r25, 0x14(r30)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_801386B0
    li r4, 0x0
    bl fn_8010BF54
    li r3, 0x300
    li r4, 0x20e
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    lfs f31, 0x38(r30)
    b lbl_801386BC
lbl_801386B0:
    lfs f1, lbl_8027ADA8(r2)
    lfs f0, 0x38(r30)
    fmuls f31, f1, f0
lbl_801386BC:
    lfs f1, lbl_8027AD9C(r2)
    lfs f0, lbl_8027ADAC(r2)
    stfs f1, 0x84(r30)
    fmuls f0, f0, f31
    stfs f1, 0x88(r30)
    stfs f1, 0x8c(r30)
    stfs f0, 0x90(r30)
    bl HSD_Rand
    rlwinm r3, r3, 14, 2, 17
    lis r0, 0x4330
    srawi r3, r3, 16
    stw r0, 0x150(r1)
    addze r3, r3
    lfd f2, lbl_8027ADC8(r2)
    subi r4, r3, 0x2000
    lfs f3, lbl_8027ADB0(r2)
    xoris r0, r4, 0x8000
    lwz r3, 0x3c(r25)
    stw r0, 0x154(r1)
    lfs f0, lbl_8027ADB4(r2)
    lfd f1, 0x150(r1)
    fsubs f1, f1, f2
    fmuls f1, f3, f1
    stfs f1, 0x38(r3)
    lwz r3, 0x3c(r25)
    stfs f0, 0x1a4(r3)
    lwz r3, 0x3c(r25)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x4
    stw r0, 0x0(r3)
    lwz r3, 0x3c(r25)
    lwz r0, 0x168(r3)
    ori r0, r0, 0x4
    stw r0, 0x168(r3)
    lwz r0, 0x2c(r30)
    add r0, r0, r4
    stw r0, 0x2c(r30)
    lwz r0, 0x2c(r30)
    neg r0, r0
    stw r0, 0x30(r26)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x15c(r1)
    lfd f1, lbl_8027ADC8(r2)
    stw r0, 0x158(r1)
    lwz r3, 0x2c(r30)
    lfd f0, 0x158(r1)
    lfs f3, lbl_8027ADB8(r2)
    addi r0, r3, 0x2
    fsubs f0, f0, f1
    srawi r3, r0, 2
    addi r0, r3, 0x1000
    lfs f1, lbl_8027ADBC(r2)
    lwz r4, lbl_8027703C(r13)
    rlwinm r3, r3, 2, 16, 29
    fmuls f2, f3, f0
    lfsx f0, r4, r3
    rlwinm r0, r0, 2, 16, 29
    fmuls f0, f31, f0
    fdivs f1, f2, f1
    stfs f0, 0x54(r30)
    lwz r3, lbl_8027703C(r13)
    lfsx f0, r3, r0
    fmuls f0, f31, f0
    fadds f1, f3, f1
    stfs f0, 0x5c(r30)
    lfs f0, 0x54(r30)
    fmuls f0, f0, f1
    stfs f0, 0x54(r30)
    lfs f0, 0x5c(r30)
    fmuls f0, f0, f1
    stfs f0, 0x5c(r30)
    lfs f0, 0x54(r30)
    fneg f0, f0
    stfs f0, 0x54(r30)
    lfs f0, 0x5c(r30)
    fneg f0, f0
    stfs f0, 0x5c(r30)
    bl HSD_Rand
    clrlwi r0, r3, 16
    lis r3, 0x4330
    mulli r4, r0, 0xa
    stw r3, 0x160(r1)
    lfd f1, lbl_8027ADC8(r2)
    li r0, 0x29
    lfs f2, lbl_8027ADC0(r2)
    srawi r4, r4, 16
    addze r4, r4
    stw r3, 0x170(r1)
    addi r3, r4, 0x5
    lfs f3, lbl_8027ADB0(r2)
    neg r3, r3
    xoris r3, r3, 0x8000
    stw r3, 0x164(r1)
    lfd f0, 0x160(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x168(r1)
    lwz r3, 0x16c(r1)
    xoris r3, r3, 0x8000
    stw r3, 0x174(r1)
    lfd f0, 0x170(r1)
    fsubs f0, f0, f1
    fmuls f0, f3, f0
    stfs f0, 0x64(r30)
    stw r0, 0xb8(r26)
lbl_8013886C:
    lwz r25, 0x14(r30)
    mr r3, r30
    bl fn_8010C084
    lwz r4, 0x3c(r25)
    mr r3, r26
    lfs f0, 0x64(r30)
    lfs f1, 0x254(r4)
    fadds f0, f1, f0
    stfs f0, 0x254(r4)
    lwz r4, 0x3c(r25)
    lwz r0, 0x21c(r4)
    ori r0, r0, 0x4
    stw r0, 0x21c(r4)
    bl fn_80107314
    lfs f1, lbl_8027AD9C(r2)
    li r3, 0x4
    li r4, 0x1
    bl fn_801080FC
    lfs f1, lbl_8027AD9C(r2)
    li r3, 0x5
    li r4, 0x1
    bl fn_801080FC
    lfs f1, lbl_8027AD9C(r2)
    li r3, 0x6
    li r4, 0x1
    bl fn_801080FC
    lfs f1, lbl_8027AD9C(r2)
    li r3, 0x7
    li r4, 0x1
    bl fn_801080FC
    b lbl_8013892C
lbl_801388E8:
    lfs f1, lbl_8027ADC4(r2)
    mr r3, r30
    li r4, 0x1
    bl fn_8010C47C
    b lbl_8013892C
lbl_801388FC:
    lwz r3, 0xc0(r26)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r26)
    bgt lbl_8013892C
    lwz r0, 0xbc(r26)
    stw r0, 0xb8(r26)
    b lbl_8013892C
lbl_80138918:
    li r0, 0xf1
    stw r0, 0xb8(r26)
lbl_80138920:
    li r0, -0x1
    li r29, 0x1
    stw r0, 0xb8(r26)
lbl_8013892C:
    mr r3, r29
    psq_l f31, 0x1a8(r1), 0, 0
    lfd f31, 0x1a0(r1)
    lmw r25, 0x184(r1)
    lwz r0, 0x1b4(r1)
    mtlr r0
    addi r1, r1, 0x1b0
    blr
}

asm void fn_8013894C() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stmw r26, 0x88(r1)
    mr r26, r3
    li r29, 0x0
    addi r30, r26, 0xc4
    lwz r0, 0xb8(r3)
    cmpwi r0, 0x32
    beq lbl_80139188
    bge lbl_801389B4
    cmpwi r0, 0xf
    beq lbl_80139030
    bge lbl_8013899C
    cmpwi r0, 0xa
    beq lbl_80138C70
    bge lbl_80139188
    cmpwi r0, 0x0
    beq lbl_801389E0
    b lbl_80139188
lbl_8013899C:
    cmpwi r0, 0x29
    beq lbl_8013910C
    bge lbl_80139188
    cmpwi r0, 0x28
    bge lbl_80139074
    b lbl_80139188
lbl_801389B4:
    cmpwi r0, 0xef
    beq lbl_80139158
    bge lbl_801389D0
    cmpwi r0, 0x3c
    beq lbl_80139188
    blt lbl_80139188
    b lbl_80139188
lbl_801389D0:
    cmpwi r0, 0xf1
    beq lbl_8013917C
    bge lbl_80139188
    b lbl_80139174
lbl_801389E0:
    lwz r31, 0x4(r30)
    lwz r28, 0x14(r30)
    lwz r3, 0x114(r31)
    lha r5, 0x1c(r30)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r30)
    bl fn_80114B0C
    mr r0, r3
    addi r3, r1, 0x2c
    mr r27, r0
    bl PSMTXIdentity
    lwz r0, 0x28(r30)
    lis r4, 0x4330
    stw r4, 0x60(r1)
    addi r3, r1, 0x2c
    subfic r0, r0, 0x4000
    lwz r6, 0x1b0(r31)
    xoris r0, r0, 0x8000
    stw r4, 0x68(r1)
    lwz r5, 0x24(r30)
    stw r0, 0x64(r1)
    subf r0, r6, r5
    lfd f3, lbl_8027ADC8(r2)
    lfd f0, 0x60(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x6c(r1)
    fsubs f0, f0, f3
    lfs f4, lbl_8027ADB0(r2)
    lfd f1, 0x68(r1)
    lwz r4, 0x3c(r28)
    fmuls f2, f4, f0
    lfs f0, lbl_8027AD9C(r2)
    fsubs f1, f1, f3
    stfs f2, 0xe8(r4)
    fmuls f1, f4, f1
    lwz r4, 0x3c(r28)
    stfs f1, 0x38(r4)
    lwz r4, 0x3c(r28)
    stfs f0, 0x19c(r4)
    lwz r4, 0x3c(r28)
    lwz r0, 0xb4(r4)
    ori r0, r0, 0x4
    stw r0, 0xb4(r4)
    lwz r4, 0x3c(r28)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x4
    stw r0, 0x0(r4)
    lwz r4, 0x3c(r28)
    lwz r0, 0x168(r4)
    ori r0, r0, 0x4
    stw r0, 0x168(r4)
    lwz r4, 0x1b0(r31)
    lwz r0, 0x24(r30)
    lfs f8, 0x1c(r27)
    subf r4, r4, r0
    lwz r6, lbl_8027703C(r13)
    addi r0, r4, 0x2
    lfs f0, 0x70(r30)
    srawi r5, r0, 2
    lfs f4, 0x74(r30)
    rlwinm r0, r5, 2, 16, 29
    lfs f9, 0xc(r27)
    lfsx f1, r6, r0
    addi r4, r5, 0x1000
    rlwinm r0, r4, 2, 16, 29
    lfs f6, 0x6c(r30)
    fmuls f3, f4, f1
    lfsx f5, r6, r0
    fadds f2, f8, f0
    lfs f7, 0x2c(r27)
    fneg f1, f1
    stfs f8, 0x24(r1)
    fmuls f0, f4, f5
    stfs f9, 0x20(r1)
    fmadds f3, f6, f5, f3
    stfs f7, 0x28(r1)
    fmadds f0, f6, f1, f0
    fadds f1, f9, f3
    stfs f2, 0x24(r1)
    fadds f0, f7, f0
    stfs f1, 0x3c(r30)
    stfs f2, 0x40(r30)
    stfs f0, 0x44(r30)
    lwz r4, 0x3c(r28)
    stfs f1, 0x20(r1)
    addi r4, r4, 0x74
    stfs f0, 0x28(r1)
    bl PSMTXCopy
    lwz r6, 0x3c(r28)
    li r0, 0x0
    lfs f1, lbl_8027AD98(r2)
    mr r3, r30
    lwz r5, 0x0(r6)
    li r4, 0x1
    ori r5, r5, 0x20
    stw r5, 0x0(r6)
    lwz r7, 0x1b0(r31)
    lwz r6, 0x24(r30)
    lwz r5, 0x28(r30)
    subf r6, r7, r6
    lwz r7, lbl_8027703C(r13)
    addi r6, r6, 0x2
    addi r5, r5, 0x2
    srawi r9, r6, 2
    lfs f2, 0x38(r30)
    rlwinm r6, r9, 2, 16, 29
    srawi r5, r5, 2
    lfsx f0, r7, r6
    addi r6, r5, 0x1000
    rlwinm r8, r5, 2, 16, 29
    addi r5, r9, 0x1000
    fmuls f2, f2, f0
    lfsx f0, r7, r8
    rlwinm r6, r6, 2, 16, 29
    rlwinm r5, r5, 2, 16, 29
    fmuls f0, f2, f0
    stfs f0, 0x54(r30)
    lwz r7, lbl_8027703C(r13)
    lfs f2, 0x38(r30)
    lfsx f0, r7, r6
    fneg f0, f0
    fmuls f0, f2, f0
    stfs f0, 0x58(r30)
    lwz r6, lbl_8027703C(r13)
    lfs f3, 0x38(r30)
    lfsx f2, r6, r5
    lfsx f0, r6, r8
    fmuls f2, f3, f2
    fmuls f0, f2, f0
    stfs f0, 0x5c(r30)
    lwz r6, 0x1b0(r31)
    lwz r5, 0x24(r30)
    subf r5, r6, r5
    stw r5, 0x2c(r30)
    lwz r5, 0x28(r30)
    stw r5, 0x30(r30)
    lwz r5, 0x2c(r30)
    neg r5, r5
    stw r5, 0x30(r26)
    stw r0, 0x34(r26)
    stw r0, 0x38(r26)
    bl fn_8010C47C
    lwz r0, 0x0(r28)
    mr r3, r27
    lfs f0, lbl_8027AD9C(r2)
    ori r0, r0, 0x80
    stw r0, 0x0(r28)
    lwz r4, 0x58(r26)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    lfs f0, lbl_8027ADD0(r2)
    stfs f0, 0x64(r30)
    b lbl_80139188
lbl_80138C70:
    lwz r3, 0x4(r30)
    lwz r27, 0x14(r30)
    lwz r4, 0x954(r3)
    cmplwi r4, 0x0
    bne lbl_80138C88
    lwz r4, 0x40(r3)
lbl_80138C88:
    lwz r0, 0xbc(r30)
    addi r3, r1, 0x14
    lwz r4, 0x110(r4)
    mulli r0, r0, 0xb4
    lwz r4, 0x3c(r4)
    add r4, r4, r0
    lwz r4, 0xa8(r4)
    lfs f2, 0x50(r4)
    stfs f2, 0x14(r1)
    lfs f1, 0x60(r4)
    stfs f1, 0x18(r1)
    lfs f5, 0x70(r4)
    stfs f5, 0x1c(r1)
    lwz r4, 0x14(r30)
    lwz r4, 0x3c(r4)
    lwz r4, 0xa8(r4)
    lfs f0, 0x50(r4)
    lfs f4, 0x60(r4)
    lfs f3, 0x70(r4)
    fsubs f2, f0, f2
    fsubs f1, f4, f1
    stfs f0, 0x8(r1)
    fsubs f0, f3, f5
    stfs f4, 0xc(r1)
    stfs f3, 0x10(r1)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl fn_80042254
    lwz r0, 0x2c(r30)
    add r0, r3, r0
    addi r3, r1, 0x14
    slwi r0, r0, 16
    srawi r31, r0, 16
    bl fn_800421C4
    lwz r4, 0x30(r30)
    subfic r0, r3, 0x4000
    cmpwi r31, 0x71c
    subf r0, r4, r0
    slwi r0, r0, 16
    srawi r6, r0, 16
    ble lbl_80138D38
    li r31, 0x71c
    b lbl_80138D44
lbl_80138D38:
    cmpwi r31, -0x71c
    bge lbl_80138D44
    li r31, -0x71c
lbl_80138D44:
    cmpwi r6, 0x71c
    ble lbl_80138D54
    li r6, 0x71c
    b lbl_80138D60
lbl_80138D54:
    cmpwi r6, -0x71c
    bge lbl_80138D60
    li r6, -0x71c
lbl_80138D60:
    srawi r5, r31, 31
    srawi r3, r6, 31
    xor r4, r5, r31
    xor r0, r3, r6
    subf r4, r5, r4
    subf r0, r3, r0
    cmpw r4, r0
    ble lbl_80138DB0
    xoris r3, r31, 0x8000
    lis r0, 0x4330
    stw r3, 0x6c(r1)
    lfd f1, lbl_8027ADC8(r2)
    stw r0, 0x68(r1)
    lfs f2, lbl_8027ADD4(r2)
    lfd f0, 0x68(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fabs f0, f0
    frsp f2, f0
    b lbl_80138DDC
lbl_80138DB0:
    xoris r3, r6, 0x8000
    lis r0, 0x4330
    stw r3, 0x6c(r1)
    lfd f1, lbl_8027ADC8(r2)
    stw r0, 0x68(r1)
    lfs f2, lbl_8027ADD4(r2)
    lfd f0, 0x68(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fabs f0, f0
    frsp f2, f0
lbl_80138DDC:
    lfs f1, 0x38(r30)
    lis r4, 0x4330
    lfs f0, lbl_8027ADD8(r2)
    xoris r3, r31, 0x8000
    lwz r0, 0x2c(r30)
    fdivs f0, f1, f0
    stw r3, 0x6c(r1)
    subf r5, r31, r0
    xoris r0, r6, 0x8000
    stw r5, 0x2c(r30)
    lfd f5, lbl_8027ADC8(r2)
    lwz r5, 0x30(r30)
    fnmsubs f7, f0, f2, f1
    stw r4, 0x68(r1)
    add r3, r5, r6
    lfs f6, lbl_8027ADB0(r2)
    stw r3, 0x30(r30)
    lfd f0, 0x68(r1)
    lwz r3, 0x2c(r30)
    fsubs f1, f0, f5
    stw r0, 0x64(r1)
    neg r3, r3
    lfs f3, lbl_8027ADC0(r2)
    stw r3, 0x30(r26)
    lwz r3, 0x3c(r27)
    stw r4, 0x60(r1)
    lfs f0, 0x38(r3)
    stw r4, 0x70(r1)
    fnmsubs f4, f6, f1, f0
    lfd f0, 0x60(r1)
    lfs f1, lbl_8027ADDC(r2)
    fsubs f2, f0, f5
    stfs f4, 0x38(r3)
    lwz r3, 0x3c(r27)
    lfs f0, 0xe8(r3)
    fnmsubs f0, f6, f2, f0
    stfs f0, 0xe8(r3)
    lwz r3, 0x3c(r27)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x4
    stw r0, 0x0(r3)
    lwz r3, 0x3c(r27)
    lwz r0, 0xb4(r3)
    ori r0, r0, 0x4
    stw r0, 0xb4(r3)
    lwz r3, 0x2c(r30)
    lwz r5, 0x30(r30)
    addi r0, r3, 0x2
    lwz r4, lbl_8027703C(r13)
    srawi r6, r0, 2
    rlwinm r3, r6, 2, 16, 29
    addi r0, r5, 0x2
    lfsx f2, r4, r3
    srawi r5, r0, 2
    addi r0, r5, 0x1000
    rlwinm r5, r5, 2, 16, 29
    fmuls f2, f7, f2
    lfsx f0, r4, r5
    rlwinm r3, r0, 2, 16, 29
    addi r0, r6, 0x1000
    fmuls f0, f2, f0
    rlwinm r0, r0, 2, 16, 29
    stfs f0, 0x54(r30)
    lwz r4, lbl_8027703C(r13)
    lfsx f0, r4, r3
    fneg f0, f0
    fmuls f0, f7, f0
    stfs f0, 0x58(r30)
    lwz r3, lbl_8027703C(r13)
    lfsx f2, r3, r0
    lfsx f0, r3, r5
    fmuls f2, f7, f2
    fmuls f0, f2, f0
    stfs f0, 0x5c(r30)
    lwz r0, 0xc0(r30)
    lwz r4, 0x3c(r27)
    xoris r0, r0, 0x8000
    stw r0, 0x74(r1)
    lfs f0, 0x1a4(r4)
    lfd f2, 0x70(r1)
    fmuls f0, f1, f0
    fsubs f1, f2, f5
    fctiwz f0, f0
    fmuls f1, f3, f1
    stfd f0, 0x80(r1)
    fctiwz f0, f1
    lwz r5, 0x84(r1)
    stfd f0, 0x78(r1)
    lwz r3, 0x7c(r1)
    cmpw r5, r3
    bge lbl_80138F64
    addi r0, r5, 0x16c
    cmpw r0, r3
    ble lbl_80138F5C
    mr r5, r3
    b lbl_80138F80
lbl_80138F5C:
    addi r5, r5, 0x16c
    b lbl_80138F80
lbl_80138F64:
    ble lbl_80138F80
    subi r0, r5, 0x16c
    cmpw r0, r3
    bge lbl_80138F7C
    mr r5, r3
    b lbl_80138F80
lbl_80138F7C:
    subi r5, r5, 0x16c
lbl_80138F80:
    xoris r3, r5, 0x8000
    lis r0, 0x4330
    stw r3, 0x84(r1)
    mr r3, r30
    lfd f1, lbl_8027ADC8(r2)
    stw r0, 0x80(r1)
    lfs f2, lbl_8027ADB0(r2)
    lfd f0, 0x80(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    stfs f0, 0x1a4(r4)
    lwz r4, 0x3c(r27)
    lwz r0, 0x168(r4)
    ori r0, r0, 0x4
    stw r0, 0x168(r4)
    lwz r4, 0x3c(r27)
    lfs f0, 0x64(r30)
    lfs f1, 0x254(r4)
    fadds f0, f1, f0
    stfs f0, 0x254(r4)
    lwz r4, 0x3c(r27)
    lwz r0, 0x21c(r4)
    ori r0, r0, 0x4
    stw r0, 0x21c(r4)
    bl fn_8010C448
    mr r3, r26
    bl fn_80107314
    lfs f1, lbl_8027AD9C(r2)
    li r3, 0x4
    li r4, 0x1
    bl fn_801080FC
    lfs f1, lbl_8027AD9C(r2)
    li r3, 0x5
    li r4, 0x1
    bl fn_801080FC
    lfs f1, lbl_8027AD9C(r2)
    li r3, 0x6
    li r4, 0x1
    bl fn_801080FC
    lfs f1, lbl_8027AD9C(r2)
    li r3, 0x7
    li r4, 0x1
    bl fn_801080FC
    b lbl_80139188
lbl_80139030:
    lwz r27, 0x14(r30)
    li r3, 0x0
    bl fn_80062090
    lfd f2, lbl_8027ADE0(r2)
    li r0, 0xee
    lfs f0, lbl_8027ADE8(r2)
    fadd f1, f2, f1
    frsp f1, f1
    stfs f1, 0x40(r30)
    lwz r3, 0x3c(r27)
    stfs f0, 0x254(r3)
    lwz r4, 0x3c(r27)
    lwz r3, 0x21c(r4)
    ori r3, r3, 0x4
    stw r3, 0x21c(r4)
    stw r0, 0xb8(r26)
    b lbl_80139188
lbl_80139074:
    lfs f1, lbl_8027ADEC(r2)
    lfs f0, lbl_8027AD9C(r2)
    stfs f1, 0x84(r30)
    lfs f1, lbl_8027ADAC(r2)
    stfs f0, 0x88(r30)
    stfs f0, 0x8c(r30)
    lfs f0, 0x38(r30)
    fmuls f0, f1, f0
    stfs f0, 0x90(r30)
    bl HSD_Rand
    clrlwi r0, r3, 16
    lis r3, 0x4330
    mulli r4, r0, 0x28
    stw r3, 0x80(r1)
    lfd f1, lbl_8027ADC8(r2)
    li r0, 0x29
    lfs f2, lbl_8027ADC0(r2)
    srawi r4, r4, 16
    addze r4, r4
    stw r3, 0x70(r1)
    subi r3, r4, 0x14
    lfs f3, lbl_8027ADB0(r2)
    neg r3, r3
    xoris r3, r3, 0x8000
    stw r3, 0x84(r1)
    lfd f0, 0x80(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x78(r1)
    lwz r3, 0x7c(r1)
    xoris r3, r3, 0x8000
    stw r3, 0x74(r1)
    lfd f0, 0x70(r1)
    fsubs f0, f0, f1
    fmuls f0, f3, f0
    stfs f0, 0x64(r30)
    stw r0, 0xb8(r26)
lbl_8013910C:
    lwz r27, 0x14(r30)
    mr r3, r30
    bl fn_8010C084
    lwz r4, 0x3c(r27)
    mr r3, r26
    lfs f0, 0x64(r30)
    lfs f1, 0x254(r4)
    fadds f0, f1, f0
    stfs f0, 0x254(r4)
    lwz r4, 0x3c(r27)
    lwz r0, 0x21c(r4)
    ori r0, r0, 0x4
    stw r0, 0x21c(r4)
    bl fn_80107314
    lfs f1, lbl_8027ADF0(r2)
    li r3, 0x0
    li r4, 0x2
    bl fn_801080FC
    b lbl_80139188
lbl_80139158:
    lwz r3, 0xc0(r26)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r26)
    bgt lbl_80139188
    lwz r0, 0xbc(r26)
    stw r0, 0xb8(r26)
    b lbl_80139188
lbl_80139174:
    li r0, 0xf1
    stw r0, 0xb8(r26)
lbl_8013917C:
    li r0, -0x1
    li r29, 0x1
    stw r0, 0xb8(r26)
lbl_80139188:
    mr r3, r29
    lmw r26, 0x88(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_801391A0() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stmw r26, 0x88(r1)
    mr r27, r3
    li r31, 0x0
    lwz r0, 0xb8(r3)
    lwz r3, 0xc8(r3)
    cmpwi r0, 0x3c
    lwz r30, 0xd8(r27)
    lwz r4, 0x40(r3)
    mr r29, r3
    beq lbl_801393E0
    bge lbl_801391FC
    cmpwi r0, 0xa
    beq lbl_80139370
    bge lbl_801391F0
    cmpwi r0, 0x0
    beq lbl_80139224
    b lbl_801393E0
lbl_801391F0:
    cmpwi r0, 0x32
    beq lbl_801393E0
    b lbl_801393E0
lbl_801391FC:
    cmpwi r0, 0xf0
    beq lbl_801393CC
    bge lbl_80139218
    cmpwi r0, 0xee
    beq lbl_801393E0
    bge lbl_801393B0
    b lbl_801393E0
lbl_80139218:
    cmpwi r0, 0xf2
    bge lbl_801393E0
    b lbl_801393D4
lbl_80139224:
    lwz r4, 0x1b0(r4)
    addi r3, r1, 0x50
    lwz r0, 0xe8(r27)
    lwz r26, 0xec(r27)
    subf r28, r4, r0
    bl PSMTXIdentity
    subi r0, r26, 0x3ffe
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x20
    addi r0, r5, 0x1000
    li r4, 0x58
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x50
    addi r3, r1, 0x20
    mr r5, r4
    bl PSMTXConcat
    addi r0, r28, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x20
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x50
    addi r3, r1, 0x20
    mr r5, r4
    bl PSMTXConcat
    lwz r3, 0xc8(r27)
    li r4, 0x2
    bl fn_8011482C
    lwz r4, 0x3c(r3)
    li r6, -0x1
    lwz r5, 0x180(r27)
    bl fn_80114B0C
    lfs f2, 0xc(r3)
    lfs f1, 0x1c(r3)
    lfs f0, 0x2c(r3)
    addi r3, r1, 0x50
    stfs f2, 0x14(r1)
    stfs f2, 0x100(r27)
    stfs f1, 0x104(r27)
    stfs f0, 0x108(r27)
    lwz r4, 0x3c(r30)
    stfs f1, 0x18(r1)
    addi r4, r4, 0x74
    stfs f0, 0x1c(r1)
    bl PSMTXCopy
    lwz r6, 0x3c(r30)
    li r0, 0x0
    lfs f1, lbl_8027ADF8(r2)
    mr r3, r29
    lwz r5, 0x0(r6)
    addi r4, r27, 0x188
    fmr f2, f1
    lfs f3, lbl_8027ADFC(r2)
    ori r5, r5, 0x20
    lfs f4, lbl_8027AE00(r2)
    stw r5, 0x0(r6)
    li r5, 0x3
    stw r28, 0xf0(r27)
    li r6, 0x0
    lfs f5, lbl_8027AE04(r2)
    li r7, 0x400
    lwz r9, 0xec(r27)
    li r8, 0x0
    stw r9, 0xf4(r27)
    lwz r9, 0xf0(r27)
    neg r9, r9
    stw r9, 0x30(r27)
    stw r0, 0x34(r27)
    stw r0, 0x38(r27)
    stw r0, 0x188(r27)
    bl fn_8011D8C0
    b lbl_801393E0
lbl_80139370:
    li r4, 0x2
    bl fn_8011482C
    lwz r4, 0x3c(r3)
    li r6, -0x1
    lwz r5, 0x180(r27)
    bl fn_80114B0C
    lfs f2, 0xc(r3)
    lfs f1, 0x1c(r3)
    lfs f0, 0x2c(r3)
    stfs f2, 0x8(r1)
    stfs f2, 0x100(r27)
    stfs f1, 0x104(r27)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    stfs f0, 0x108(r27)
    b lbl_801393E0
lbl_801393B0:
    lwz r3, 0xc0(r27)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r27)
    bgt lbl_801393E0
    lwz r0, 0xbc(r27)
    stw r0, 0xb8(r27)
    b lbl_801393E0
lbl_801393CC:
    li r0, 0xf1
    stw r0, 0xb8(r27)
lbl_801393D4:
    li r0, -0x1
    li r31, 0x1
    stw r0, 0xb8(r27)
lbl_801393E0:
    mr r3, r31
    lmw r26, 0x88(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_801393F8() {
    nofralloc
    stwu r1, -0xb0(r1)
    mflr r0
    stw r0, 0xb4(r1)
    stmw r25, 0x94(r1)
    mr r28, r3
    li r31, 0x0
    lwz r0, 0xb8(r3)
    cmpwi r0, 0x3c
    beq lbl_801396E4
    bge lbl_80139450
    cmpwi r0, 0x28
    beq lbl_801396E4
    bge lbl_80139444
    cmpwi r0, 0xa
    beq lbl_80139634
    bge lbl_801396E4
    cmpwi r0, 0x0
    beq lbl_8013947C
    b lbl_801396E4
lbl_80139444:
    cmpwi r0, 0x32
    beq lbl_801396E4
    b lbl_801396E4
lbl_80139450:
    cmpwi r0, 0xef
    beq lbl_801396B4
    bge lbl_8013946C
    cmpwi r0, 0x50
    beq lbl_80139674
    blt lbl_801396E4
    b lbl_801396E4
lbl_8013946C:
    cmpwi r0, 0xf1
    beq lbl_801396D8
    bge lbl_801396E4
    b lbl_801396D0
lbl_8013947C:
    lwz r25, 0xc8(r28)
    lwz r30, 0xd8(r28)
    lwz r3, 0x114(r25)
    lha r5, 0xe0(r28)
    lwz r4, 0x3c(r3)
    lha r6, 0xe2(r28)
    bl fn_80114B0C
    mr r27, r3
    addi r3, r1, 0x5c
    bl PSMTXIdentity
    lwz r0, 0xec(r28)
    addi r3, r1, 0x2c
    lwz r6, 0x1b0(r25)
    li r4, 0x58
    subfic r5, r0, 0x4000
    lwz r8, lbl_8027703C(r13)
    addi r0, r5, 0x2
    lwz r5, 0xe8(r28)
    srawi r7, r0, 2
    addi r0, r7, 0x1000
    subf r29, r6, r5
    rlwinm r5, r7, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r8, r5
    lfsx f2, r8, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x5c
    addi r3, r1, 0x2c
    mr r5, r4
    bl PSMTXConcat
    addi r0, r29, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x2c
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r26, r5, 2, 16, 29
    rlwinm r25, r0, 2, 16, 29
    lfsx f1, r6, r26
    lfsx f2, r6, r25
    bl PSMTXRotTrig
    addi r4, r1, 0x5c
    addi r3, r1, 0x2c
    mr r5, r4
    bl PSMTXConcat
    lwz r4, lbl_8027703C(r13)
    addi r3, r1, 0x5c
    lfs f7, 0xc(r27)
    lfsx f0, r4, r26
    lfs f2, 0x138(r28)
    lfsx f4, r4, r25
    fneg f1, f0
    fmuls f3, f2, f0
    lfs f5, 0x130(r28)
    fmuls f0, f2, f4
    lfs f6, 0x1c(r27)
    lfs f2, 0x134(r28)
    fmadds f3, f5, f4, f3
    lfs f4, 0x2c(r27)
    fmadds f0, f5, f1, f0
    fadds f1, f6, f2
    stfs f6, 0x24(r1)
    fadds f2, f7, f3
    stfs f7, 0x20(r1)
    fadds f0, f4, f0
    stfs f2, 0x100(r28)
    stfs f1, 0x104(r28)
    stfs f0, 0x108(r28)
    stfs f4, 0x28(r1)
    lwz r4, 0x3c(r30)
    stfs f2, 0x20(r1)
    addi r4, r4, 0x74
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    bl PSMTXCopy
    lwz r3, 0x3c(r30)
    li r4, 0x0
    li r5, 0x0
    lwz r0, 0x0(r3)
    ori r0, r0, 0x20
    stw r0, 0x0(r3)
    stw r29, 0xf0(r28)
    lwz r0, 0xec(r28)
    stw r0, 0xf4(r28)
    lwz r0, 0xf0(r28)
    neg r0, r0
    stw r0, 0x30(r28)
    stw r4, 0x34(r28)
    stw r4, 0x38(r28)
    lwz r0, 0x0(r30)
    ori r0, r0, 0x40
    stw r0, 0x0(r30)
    b lbl_80139608
lbl_801395F0:
    lwz r3, 0x3c(r30)
    addi r5, r5, 0x1
    lwzx r0, r3, r4
    ori r0, r0, 0x2
    stwx r0, r3, r4
    addi r4, r4, 0xb4
lbl_80139608:
    lwz r0, 0x38(r30)
    cmpw r5, r0
    blt lbl_801395F0
    lwz r4, 0x3c(r30)
    mr r3, r30
    lfs f1, lbl_8027ADFC(r2)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x0(r4)
    bl fn_80063EE4
    b lbl_801396E4
lbl_80139634:
    lwz r3, 0xc8(r28)
    lha r5, 0xe0(r28)
    lwz r3, 0x114(r3)
    lha r6, 0xe2(r28)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lfs f2, 0xc(r3)
    lfs f1, 0x1c(r3)
    lfs f0, 0x2c(r3)
    stfs f2, 0x14(r1)
    stfs f2, 0x100(r28)
    stfs f1, 0x104(r28)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    stfs f0, 0x108(r28)
    b lbl_801396E4
lbl_80139674:
    lwz r3, 0xc8(r28)
    lha r5, 0xe0(r28)
    lwz r3, 0x114(r3)
    lha r6, 0xe2(r28)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lfs f2, 0xc(r3)
    lfs f1, 0x1c(r3)
    lfs f0, 0x2c(r3)
    stfs f2, 0x8(r1)
    stfs f2, 0x100(r28)
    stfs f1, 0x104(r28)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    stfs f0, 0x108(r28)
    b lbl_801396E4
lbl_801396B4:
    lwz r3, 0xc0(r28)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r28)
    bgt lbl_801396E4
    lwz r0, 0xbc(r28)
    stw r0, 0xb8(r28)
    b lbl_801396E4
lbl_801396D0:
    li r0, 0xf1
    stw r0, 0xb8(r28)
lbl_801396D8:
    li r0, -0x1
    li r31, 0x1
    stw r0, 0xb8(r28)
lbl_801396E4:
    mr r3, r31
    lmw r25, 0x94(r1)
    lwz r0, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void fn_801396FC() {
    nofralloc
    stwu r1, -0x90(r1)
    mflr r0
    stw r0, 0x94(r1)
    stmw r26, 0x78(r1)
    mr r27, r3
    li r28, 0x0
    lwz r0, 0xb8(r3)
    lwz r4, 0xc8(r3)
    cmpwi r0, 0xa
    lwz r30, 0xd8(r3)
    lwz r29, 0x40(r4)
    beq lbl_801399C0
    bge lbl_8013973C
    cmpwi r0, 0x0
    beq lbl_80139754
    b lbl_801399C0
lbl_8013973C:
    cmpwi r0, 0xf1
    beq lbl_801399B4
    bge lbl_801399C0
    cmpwi r0, 0xf0
    bge lbl_801399AC
    b lbl_801399C0
lbl_80139754:
    lfs f1, 0x19c(r4)
    addi r3, r1, 0x8
    lfs f0, 0x19c(r29)
    fsubs f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x1a0(r4)
    lfs f0, 0x1a0(r29)
    fsubs f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0x1a4(r4)
    lfs f0, 0x1a4(r29)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    bl fn_80042254
    lwz r0, 0xec(r27)
    mr r31, r3
    addi r3, r1, 0x44
    neg r26, r0
    bl PSMTXIdentity
    addi r0, r26, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x58
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    addi r0, r31, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lwz r3, 0x114(r29)
    lha r5, 0xe0(r27)
    lwz r4, 0x3c(r3)
    lha r6, 0xe2(r27)
    bl fn_80114B0C
    lfs f0, 0xc(r3)
    stfs f0, 0x8(r1)
    lfs f0, 0x1c(r3)
    stfs f0, 0xc(r1)
    lfs f0, 0x2c(r3)
    addi r3, r1, 0x8
    stfs f0, 0x10(r1)
    bl fn_80042254
    addi r0, r3, 0x4002
    lwz r4, lbl_8027703C(r13)
    srawi r3, r0, 2
    lfs f6, lbl_8027ADFC(r2)
    addi r0, r3, 0x1000
    lfs f7, 0x8(r1)
    rlwinm r26, r3, 2, 16, 29
    lfs f2, 0x10(r1)
    lfsx f4, r4, r26
    rlwinm r29, r0, 2, 16, 29
    lfsx f5, r4, r29
    li r3, 0x0
    fmuls f3, f6, f4
    fneg f1, f4
    fmuls f0, f6, f5
    fmadds f3, f6, f5, f3
    fmadds f0, f6, f1, f0
    fsubs f3, f7, f3
    fsubs f0, f2, f0
    stfs f3, 0x8(r1)
    stfs f0, 0x10(r1)
    lfs f0, 0x138(r27)
    lfs f1, 0x130(r27)
    fmuls f0, f0, f4
    fmadds f0, f1, f5, f0
    fadds f0, f3, f0
    stfs f0, 0x8(r1)
    bl fn_80062090
    lfs f0, 0x134(r27)
    addi r3, r1, 0x44
    lwz r4, lbl_8027703C(r13)
    fadds f1, f0, f1
    lfs f5, 0x10(r1)
    lfs f0, 0x8(r1)
    stfs f1, 0xc(r1)
    lfsx f3, r4, r26
    lfs f2, 0x138(r27)
    lfsx f1, r4, r29
    fneg f3, f3
    lfs f4, 0x130(r27)
    fmuls f1, f2, f1
    fmadds f1, f4, f3, f1
    fadds f1, f5, f1
    stfs f1, 0x10(r1)
    stfs f0, 0x100(r27)
    lfs f0, 0xc(r1)
    stfs f0, 0x104(r27)
    lfs f0, 0x10(r1)
    stfs f0, 0x108(r27)
    lwz r4, 0x3c(r30)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r4, 0x3c(r30)
    neg r0, r31
    li r5, 0x0
    li r6, 0x0
    lwz r3, 0x0(r4)
    ori r3, r3, 0x20
    stw r3, 0x0(r4)
    stw r0, 0xf0(r27)
    lwz r0, 0xec(r27)
    stw r0, 0xf4(r27)
    lwz r0, 0xf0(r27)
    neg r0, r0
    stw r0, 0x30(r27)
    stw r5, 0x34(r27)
    stw r5, 0x38(r27)
    lwz r0, 0x0(r30)
    ori r0, r0, 0x40
    stw r0, 0x0(r30)
    b lbl_80139980
lbl_80139968:
    lwz r3, 0x3c(r30)
    addi r6, r6, 0x1
    lwzx r0, r3, r5
    ori r0, r0, 0x2
    stwx r0, r3, r5
    addi r5, r5, 0xb4
lbl_80139980:
    lwz r0, 0x38(r30)
    cmpw r6, r0
    blt lbl_80139968
    lwz r4, 0x3c(r30)
    mr r3, r30
    lfs f1, lbl_8027ADFC(r2)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x0(r4)
    bl fn_80063EE4
    b lbl_801399C0
lbl_801399AC:
    li r0, 0xf1
    stw r0, 0xb8(r27)
lbl_801399B4:
    li r0, -0x1
    li r28, 0x1
    stw r0, 0xb8(r27)
lbl_801399C0:
    mr r3, r28
    lmw r26, 0x78(r1)
    lwz r0, 0x94(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}

asm void fn_801399D8() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stmw r25, 0x84(r1)
    mr r26, r3
    li r30, 0x0
    addi r31, r26, 0xc4
    lwz r0, 0xb8(r3)
    cmpwi r0, 0x32
    beq lbl_80139E24
    bge lbl_80139A34
    cmpwi r0, 0xf
    beq lbl_80139CD0
    bge lbl_80139A28
    cmpwi r0, 0xa
    beq lbl_80139CC4
    bge lbl_80139E24
    cmpwi r0, 0x0
    beq lbl_80139A68
    b lbl_80139E24
lbl_80139A28:
    cmpwi r0, 0x28
    beq lbl_80139E24
    b lbl_80139E24
lbl_80139A34:
    cmpwi r0, 0xef
    beq lbl_80139DF4
    bge lbl_80139A58
    cmpwi r0, 0x3c
    beq lbl_80139E24
    blt lbl_80139E24
    cmpwi r0, 0xee
    bge lbl_80139DB4
    b lbl_80139E24
lbl_80139A58:
    cmpwi r0, 0xf1
    beq lbl_80139E18
    bge lbl_80139E24
    b lbl_80139E10
lbl_80139A68:
    lwz r29, 0x4(r31)
    lwz r28, 0x14(r31)
    lwz r3, 0x114(r29)
    lha r5, 0x1c(r31)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r31)
    bl fn_80114B0C
    mr r0, r3
    addi r3, r1, 0x44
    mr r27, r0
    bl PSMTXIdentity
    lwz r0, 0x28(r31)
    addi r3, r1, 0x14
    lwz r6, 0x1b0(r29)
    li r4, 0x58
    subfic r5, r0, 0x4000
    lwz r8, lbl_8027703C(r13)
    addi r0, r5, 0x2
    lwz r5, 0x24(r31)
    srawi r7, r0, 2
    addi r0, r7, 0x1000
    subf r25, r6, r5
    rlwinm r5, r7, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r8, r5
    lfsx f2, r8, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    addi r0, r25, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lwz r4, 0x1b0(r29)
    addi r3, r1, 0x44
    lwz r0, 0x24(r31)
    lfs f9, 0xc(r27)
    subf r4, r4, r0
    lfs f8, 0x1c(r27)
    addi r0, r4, 0x2
    lwz r5, lbl_8027703C(r13)
    srawi r4, r0, 2
    lfs f2, 0x70(r31)
    rlwinm r0, r4, 2, 16, 29
    lfs f4, 0x74(r31)
    lfsx f0, r5, r0
    addi r0, r4, 0x1000
    rlwinm r0, r0, 2, 16, 29
    lfs f7, 0x2c(r27)
    fmuls f3, f4, f0
    lfsx f5, r5, r0
    lfs f6, 0x6c(r31)
    fneg f1, f0
    fmuls f0, f4, f5
    stfs f9, 0x8(r1)
    fmadds f3, f6, f5, f3
    stfs f8, 0xc(r1)
    fmadds f0, f6, f1, f0
    fadds f2, f8, f2
    stfs f7, 0x10(r1)
    fadds f1, f9, f3
    fadds f0, f7, f0
    stfs f2, 0xc(r1)
    stfs f1, 0x3c(r31)
    stfs f2, 0x40(r31)
    stfs f0, 0x44(r31)
    lwz r4, 0x3c(r28)
    stfs f1, 0x8(r1)
    addi r4, r4, 0x74
    stfs f0, 0x10(r1)
    bl PSMTXCopy
    lwz r5, 0x3c(r28)
    li r0, 0x0
    lfs f0, lbl_8027AE08(r2)
    mr r3, r27
    lwz r4, 0x0(r5)
    ori r4, r4, 0x20
    stw r4, 0x0(r5)
    lwz r6, 0x1b0(r29)
    lwz r5, 0x24(r31)
    lwz r4, 0x28(r31)
    subf r5, r6, r5
    lwz r6, lbl_8027703C(r13)
    addi r5, r5, 0x2
    addi r4, r4, 0x2
    srawi r8, r5, 2
    lfs f2, 0x38(r31)
    rlwinm r5, r8, 2, 16, 29
    srawi r4, r4, 2
    lfsx f1, r6, r5
    addi r5, r4, 0x1000
    rlwinm r7, r4, 2, 16, 29
    addi r4, r8, 0x1000
    fmuls f2, f2, f1
    lfsx f1, r6, r7
    rlwinm r5, r5, 2, 16, 29
    rlwinm r4, r4, 2, 16, 29
    fmuls f1, f2, f1
    stfs f1, 0x54(r31)
    lwz r6, lbl_8027703C(r13)
    lfs f2, 0x38(r31)
    lfsx f1, r6, r5
    fneg f1, f1
    fmuls f1, f2, f1
    stfs f1, 0x58(r31)
    lwz r5, lbl_8027703C(r13)
    lfs f3, 0x38(r31)
    lfsx f2, r5, r4
    lfsx f1, r5, r7
    fmuls f2, f3, f2
    fmuls f1, f2, f1
    stfs f1, 0x5c(r31)
    lwz r5, 0x1b0(r29)
    lwz r4, 0x24(r31)
    subf r4, r5, r4
    stw r4, 0x2c(r31)
    lwz r4, 0x28(r31)
    stw r4, 0x30(r31)
    lwz r4, 0x2c(r31)
    neg r4, r4
    stw r4, 0x30(r26)
    stw r0, 0x34(r26)
    stw r0, 0x38(r26)
    lwz r4, 0x58(r26)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    b lbl_80139E24
lbl_80139CC4:
    mr r3, r31
    bl fn_8010C448
    b lbl_80139E24
lbl_80139CD0:
    lwz r0, 0x180(r26)
    lwz r3, 0x4(r31)
    cmpwi r0, 0x1
    beq lbl_80139CFC
    bge lbl_80139CE8
    b lbl_80139CF4
lbl_80139CE8:
    cmpwi r0, 0x3
    bge lbl_80139CF4
    b lbl_80139D04
lbl_80139CF4:
    li r5, 0x3
    b lbl_80139D08
lbl_80139CFC:
    li r5, 0x0
    b lbl_80139D08
lbl_80139D04:
    li r5, 0x2
lbl_80139D08:
    lbz r4, 0x8(r31)
    lwz r3, 0x978(r3)
    addi r4, r4, 0x4
    bl psCreateGeneratorID
    mr. r27, r3
    beq lbl_80139D54
    li r4, 0x1
    bl psAddGeneratorAppSRT
    lwz r4, 0x14(r31)
    lwz r4, 0x3c(r4)
    lwz r4, 0xa8(r4)
    lfs f0, 0x50(r4)
    stfs f0, 0x8(r3)
    lfs f0, 0x60(r4)
    stfs f0, 0xc(r3)
    lfs f0, 0x70(r4)
    stfs f0, 0x10(r3)
    stw r27, 0x94(r31)
    stw r3, 0x9c(r31)
lbl_80139D54:
    li r3, 0x300
    li r4, 0x223
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    li r0, 0xee
    li r3, 0x0
    stw r0, 0xb8(r26)
    bl fn_8004F234
    cmpwi r3, 0x0
    beq lbl_80139E24
    lwz r3, 0x4(r31)
    bl fn_8004F550
    bl fn_8004F234
    cmpwi r3, 0x0
    bne lbl_80139E24
    lwz r4, 0x94(r31)
    lhz r3, 0x1c(r4)
    lbz r4, 0x19(r4)
    bl psKillFamily
    li r0, 0xf0
    stw r0, 0xb8(r26)
    b lbl_80139E24
lbl_80139DB4:
    li r3, 0x0
    bl fn_8004F234
    cmpwi r3, 0x0
    beq lbl_80139E24
    lwz r3, 0x4(r31)
    bl fn_8004F550
    bl fn_8004F234
    cmpwi r3, 0x0
    bne lbl_80139E24
    lwz r4, 0x94(r31)
    lhz r3, 0x1c(r4)
    lbz r4, 0x19(r4)
    bl psKillFamily
    li r0, 0xf0
    stw r0, 0xb8(r26)
    b lbl_80139E24
lbl_80139DF4:
    lwz r3, 0xc0(r26)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r26)
    bgt lbl_80139E24
    lwz r0, 0xbc(r26)
    stw r0, 0xb8(r26)
    b lbl_80139E24
lbl_80139E10:
    li r0, 0xf1
    stw r0, 0xb8(r26)
lbl_80139E18:
    li r0, -0x1
    li r30, 0x1
    stw r0, 0xb8(r26)
lbl_80139E24:
    mr r3, r30
    lmw r25, 0x84(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_80139E3C() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stmw r27, 0x8c(r1)
    mr r27, r3
    li r31, 0x0
    lwz r0, 0xb8(r3)
    cmpwi r0, 0x32
    beq lbl_8013A1E8
    bge lbl_80139E94
    cmpwi r0, 0xf
    beq lbl_8013A158
    bge lbl_80139E88
    cmpwi r0, 0xa
    beq lbl_8013A118
    bge lbl_8013A1E8
    cmpwi r0, 0x0
    beq lbl_80139EC0
    b lbl_8013A1E8
lbl_80139E88:
    cmpwi r0, 0x28
    beq lbl_8013A1E8
    b lbl_8013A1E8
lbl_80139E94:
    cmpwi r0, 0xef
    beq lbl_8013A1B8
    bge lbl_80139EB0
    cmpwi r0, 0x3c
    beq lbl_8013A1E8
    blt lbl_8013A1E8
    b lbl_8013A1E8
lbl_80139EB0:
    cmpwi r0, 0xf1
    beq lbl_8013A1DC
    bge lbl_8013A1E8
    b lbl_8013A1D4
lbl_80139EC0:
    lwz r30, 0xc8(r27)
    lwz r29, 0xd8(r27)
    lwz r3, 0x114(r30)
    lha r5, 0xe0(r27)
    lwz r4, 0x3c(r3)
    lha r6, 0xe2(r27)
    bl fn_80114B0C
    mr r0, r3
    addi r3, r1, 0x50
    mr r28, r0
    bl PSMTXIdentity
    lwz r5, 0x1b0(r30)
    addi r3, r1, 0x20
    lwz r0, 0xe8(r27)
    li r4, 0x59
    lwz r6, lbl_8027703C(r13)
    subf r5, r5, r0
    addis r5, r5, 0x1
    subi r0, r5, 0x7ffe
    srawi r5, r0, 2
    addi r0, r5, 0x1000
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x50
    addi r3, r1, 0x20
    mr r5, r4
    bl PSMTXConcat
    lwz r4, 0x1b0(r30)
    addi r3, r1, 0x50
    lwz r0, 0xe8(r27)
    lfs f9, 0xc(r28)
    subf r4, r4, r0
    lfs f8, 0x1c(r28)
    addi r0, r4, 0x2
    lwz r5, lbl_8027703C(r13)
    srawi r4, r0, 2
    lfs f2, 0x134(r27)
    rlwinm r0, r4, 2, 16, 29
    lfs f4, 0x138(r27)
    lfsx f0, r5, r0
    addi r0, r4, 0x1000
    rlwinm r0, r0, 2, 16, 29
    lfs f7, 0x2c(r28)
    fmuls f3, f4, f0
    lfsx f5, r5, r0
    lfs f6, 0x130(r27)
    fneg f1, f0
    fmuls f0, f4, f5
    stfs f9, 0x14(r1)
    fmadds f3, f6, f5, f3
    stfs f8, 0x18(r1)
    fmadds f0, f6, f1, f0
    fadds f2, f8, f2
    stfs f7, 0x1c(r1)
    fadds f1, f9, f3
    fadds f0, f7, f0
    stfs f2, 0x18(r1)
    stfs f1, 0x100(r27)
    stfs f2, 0x104(r27)
    stfs f0, 0x108(r27)
    lwz r4, 0x3c(r29)
    stfs f1, 0x14(r1)
    addi r4, r4, 0x74
    stfs f0, 0x1c(r1)
    bl PSMTXCopy
    lwz r5, 0x3c(r29)
    li r0, 0x0
    lfs f0, lbl_8027AE10(r2)
    mr r3, r28
    lwz r4, 0x0(r5)
    ori r4, r4, 0x20
    stw r4, 0x0(r5)
    lwz r5, 0x1b0(r30)
    lwz r4, 0xe8(r27)
    subf r4, r5, r4
    stw r4, 0xf0(r27)
    lwz r4, 0xec(r27)
    stw r4, 0xf4(r27)
    lwz r4, 0xf0(r27)
    neg r4, r4
    stw r4, 0x30(r27)
    stw r0, 0x34(r27)
    stw r0, 0x38(r27)
    lwz r4, 0x58(r27)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    lbz r4, 0xcc(r27)
    li r5, 0x0
    lwz r3, 0x978(r30)
    addi r4, r4, 0x4
    bl psCreateGeneratorID
    mr. r28, r3
    beq lbl_8013A108
    li r4, 0x1
    bl psAddGeneratorAppSRT
    lfs f0, lbl_8027AE14(r2)
    lfs f1, 0x18(r1)
    stfs f0, 0x24(r3)
    lfs f8, 0x14(r1)
    stfs f0, 0x28(r3)
    lfs f2, 0x1c(r1)
    stfs f0, 0x2c(r3)
    lwz r4, 0x1b0(r30)
    lwz r0, 0xe8(r27)
    lfs f0, 0x16c(r27)
    subf r4, r4, r0
    lwz r5, lbl_8027703C(r13)
    addi r0, r4, 0x2
    fadds f3, f1, f0
    srawi r4, r0, 2
    lfs f5, 0x170(r27)
    rlwinm r0, r4, 2, 16, 29
    lfs f7, 0x168(r27)
    lfsx f1, r5, r0
    addi r0, r4, 0x1000
    stfs f3, 0x18(r1)
    rlwinm r0, r0, 2, 16, 29
    fmuls f0, f5, f1
    lfsx f6, r5, r0
    fneg f1, f1
    fmadds f4, f7, f6, f0
    fmuls f0, f5, f6
    fadds f4, f8, f4
    fmadds f0, f7, f1, f0
    stfs f4, 0x8(r3)
    fadds f0, f2, f0
    stfs f3, 0xc(r3)
    stfs f0, 0x10(r3)
    stw r28, 0x158(r27)
    stfs f4, 0x14(r1)
    stfs f0, 0x1c(r1)
    stw r3, 0x160(r27)
lbl_8013A108:
    mr r3, r29
    li r4, 0x1
    bl fn_80070CE8
    b lbl_8013A1E8
lbl_8013A118:
    lwz r3, 0xc8(r27)
    lha r5, 0xe0(r27)
    lwz r3, 0x114(r3)
    lha r6, 0xe2(r27)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lfs f2, 0xc(r3)
    lfs f1, 0x1c(r3)
    lfs f0, 0x2c(r3)
    stfs f2, 0x8(r1)
    stfs f2, 0x100(r27)
    stfs f1, 0x104(r27)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    stfs f0, 0x108(r27)
    b lbl_8013A1E8
lbl_8013A158:
    lwz r3, 0xc8(r27)
    li r5, 0x2
    lbz r4, 0xcc(r27)
    lwz r29, 0xd8(r27)
    lwz r3, 0x978(r3)
    addi r4, r4, 0x4
    bl psCreateGeneratorID
    mr. r28, r3
    beq lbl_8013A1AC
    li r4, 0x1
    bl psAddGeneratorAppSRT
    lwz r4, 0x3c(r29)
    lwz r4, 0x378(r4)
    lfs f0, 0x50(r4)
    stfs f0, 0x8(r3)
    lfs f0, 0x60(r4)
    stfs f0, 0xc(r3)
    lfs f0, 0x70(r4)
    stfs f0, 0x10(r3)
    stw r28, 0x15c(r27)
    stw r3, 0x164(r27)
lbl_8013A1AC:
    li r0, 0xee
    stw r0, 0xb8(r27)
    b lbl_8013A1E8
lbl_8013A1B8:
    lwz r3, 0xc0(r27)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r27)
    bgt lbl_8013A1E8
    lwz r0, 0xbc(r27)
    stw r0, 0xb8(r27)
    b lbl_8013A1E8
lbl_8013A1D4:
    li r0, 0xf1
    stw r0, 0xb8(r27)
lbl_8013A1DC:
    li r0, -0x1
    li r31, 0x1
    stw r0, 0xb8(r27)
lbl_8013A1E8:
    mr r3, r31
    lmw r27, 0x8c(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_8013A200() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stmw r25, 0x84(r1)
    mr r26, r3
    li r28, 0x0
    lwz r0, 0xb8(r3)
    lwz r30, 0xc8(r3)
    cmpwi r0, 0x32
    lwz r27, 0xd8(r3)
    beq lbl_8013A4F4
    bge lbl_8013A264
    cmpwi r0, 0xb
    beq lbl_8013A474
    bge lbl_8013A24C
    cmpwi r0, 0x0
    beq lbl_8013A290
    blt lbl_8013A4F4
    b lbl_8013A4F4
lbl_8013A24C:
    cmpwi r0, 0x28
    beq lbl_8013A4F4
    bge lbl_8013A4F4
    cmpwi r0, 0xd
    bge lbl_8013A4F4
    b lbl_8013A4B0
lbl_8013A264:
    cmpwi r0, 0xef
    beq lbl_8013A4C4
    bge lbl_8013A280
    cmpwi r0, 0x3c
    beq lbl_8013A4F4
    blt lbl_8013A4F4
    b lbl_8013A4F4
lbl_8013A280:
    cmpwi r0, 0xf1
    beq lbl_8013A4E8
    bge lbl_8013A4F4
    b lbl_8013A4E0
lbl_8013A290:
    lwz r3, 0x114(r30)
    lha r5, 0xe0(r26)
    lwz r4, 0x3c(r3)
    lha r6, 0xe2(r26)
    bl fn_80114B0C
    mr r31, r3
    addi r3, r1, 0x44
    bl PSMTXIdentity
    lwz r0, 0xec(r26)
    addi r3, r1, 0x14
    lwz r6, 0x1b0(r30)
    li r4, 0x58
    subfic r5, r0, 0x4000
    lwz r8, lbl_8027703C(r13)
    addi r0, r5, 0x2
    lwz r5, 0xe8(r26)
    srawi r7, r0, 2
    addi r0, r7, 0x1000
    subf r25, r6, r5
    rlwinm r5, r7, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r8, r5
    lfsx f2, r8, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    addi r0, r25, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lwz r4, 0x1b0(r30)
    addi r3, r1, 0x44
    lwz r0, 0xe8(r26)
    lfs f9, 0xc(r31)
    subf r29, r4, r0
    lfs f8, 0x1c(r31)
    addi r0, r29, 0x2
    lwz r5, lbl_8027703C(r13)
    srawi r4, r0, 2
    lfs f2, 0x134(r26)
    rlwinm r25, r4, 2, 16, 29
    lfs f4, 0x138(r26)
    lfsx f0, r5, r25
    addi r0, r4, 0x1000
    rlwinm r30, r0, 2, 16, 29
    lfs f7, 0x2c(r31)
    fmuls f3, f4, f0
    lfsx f5, r5, r30
    lfs f6, 0x130(r26)
    fneg f1, f0
    fmuls f0, f4, f5
    stfs f9, 0x8(r1)
    fmadds f3, f6, f5, f3
    stfs f8, 0xc(r1)
    fmadds f0, f6, f1, f0
    fadds f2, f8, f2
    stfs f7, 0x10(r1)
    fadds f1, f9, f3
    fadds f0, f7, f0
    stfs f2, 0xc(r1)
    stfs f1, 0x100(r26)
    stfs f2, 0x104(r26)
    stfs f0, 0x108(r26)
    lwz r4, 0x3c(r27)
    stfs f1, 0x8(r1)
    addi r4, r4, 0x74
    stfs f0, 0x10(r1)
    bl PSMTXCopy
    lwz r4, 0x3c(r27)
    li r0, 0x0
    lwz r3, 0x0(r4)
    ori r3, r3, 0x20
    stw r3, 0x0(r4)
    lwz r4, lbl_8027703C(r13)
    lwz r3, 0xec(r26)
    lfs f1, 0xfc(r26)
    addi r3, r3, 0x2
    lfsx f0, r4, r25
    srawi r3, r3, 2
    rlwinm r5, r3, 2, 16, 29
    fmuls f1, f1, f0
    lfsx f0, r4, r5
    addi r3, r3, 0x1000
    rlwinm r3, r3, 2, 16, 29
    fmuls f0, f1, f0
    stfs f0, 0x118(r26)
    lwz r4, lbl_8027703C(r13)
    lfs f1, 0xfc(r26)
    lfsx f0, r4, r3
    fneg f0, f0
    fmuls f0, f1, f0
    stfs f0, 0x11c(r26)
    lwz r3, lbl_8027703C(r13)
    lfs f2, 0xfc(r26)
    lfsx f1, r3, r30
    lfsx f0, r3, r5
    fmuls f1, f2, f1
    fmuls f0, f1, f0
    stfs f0, 0x120(r26)
    stw r29, 0xf0(r26)
    lwz r3, 0xec(r26)
    stw r3, 0xf4(r26)
    lwz r3, 0xf0(r26)
    neg r3, r3
    stw r3, 0x30(r26)
    stw r0, 0x34(r26)
    stw r0, 0x38(r26)
    b lbl_8013A4F4
lbl_8013A474:
    lwz r3, 0x5c(r26)
    cmplwi r3, 0x0
    beq lbl_8013A4F4
    lwz r3, 0x6c(r3)
    cmplwi r3, 0x0
    beq lbl_8013A4F4
    lha r0, 0xc4(r3)
    cmpwi r0, 0x3d
    bne lbl_8013A4F4
    lis r3, 0xc000
    lwz r4, 0x130(r30)
    subi r0, r3, 0x5
    and r0, r4, r0
    stw r0, 0x130(r30)
    b lbl_8013A4F4
lbl_8013A4B0:
    lwz r0, 0x130(r30)
    oris r0, r0, 0x4000
    ori r0, r0, 0x4
    stw r0, 0x130(r30)
    b lbl_8013A4F4
lbl_8013A4C4:
    lwz r3, 0xc0(r26)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r26)
    bgt lbl_8013A4F4
    lwz r0, 0xbc(r26)
    stw r0, 0xb8(r26)
    b lbl_8013A4F4
lbl_8013A4E0:
    li r0, 0xf1
    stw r0, 0xb8(r26)
lbl_8013A4E8:
    li r0, -0x1
    li r28, 0x1
    stw r0, 0xb8(r26)
lbl_8013A4F4:
    mr r3, r28
    lmw r25, 0x84(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_8013A50C() {
    nofralloc
    stwu r1, -0x130(r1)
    mflr r0
    stw r0, 0x134(r1)
    stmw r24, 0x110(r1)
    mr r27, r3
    li r30, 0x0
    addi r31, r27, 0xc4
    lwz r0, 0xb8(r3)
    cmpwi r0, 0x32
    beq lbl_8013ABCC
    bge lbl_8013A568
    cmpwi r0, 0xf
    beq lbl_8013AA64
    bge lbl_8013A55C
    cmpwi r0, 0xa
    beq lbl_8013A93C
    bge lbl_8013ABCC
    cmpwi r0, 0x0
    beq lbl_8013A594
    b lbl_8013ABCC
lbl_8013A55C:
    cmpwi r0, 0x28
    beq lbl_8013ABCC
    b lbl_8013ABCC
lbl_8013A568:
    cmpwi r0, 0xef
    beq lbl_8013AB9C
    bge lbl_8013A584
    cmpwi r0, 0x3c
    beq lbl_8013ABCC
    blt lbl_8013ABCC
    b lbl_8013ABCC
lbl_8013A584:
    cmpwi r0, 0xf1
    beq lbl_8013ABC0
    bge lbl_8013ABCC
    b lbl_8013ABB8
lbl_8013A594:
    lwz r29, 0x4(r31)
    li r6, -0x1
    lwz r28, 0x14(r31)
    lwz r3, 0x114(r29)
    lha r5, 0x1e(r31)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lfs f2, 0xc(r3)
    li r6, -0x1
    lfs f1, 0x1c(r3)
    lfs f0, 0x2c(r3)
    lwz r3, 0x114(r29)
    stfs f2, 0x30(r1)
    lwz r4, 0x3c(r3)
    stfs f1, 0x34(r1)
    lha r5, 0x20(r31)
    stfs f0, 0x38(r1)
    bl fn_80114B0C
    lfs f4, 0x2c(r3)
    lfs f0, 0x38(r1)
    lfs f3, 0xc(r3)
    lfs f1, 0x30(r1)
    fsubs f0, f0, f4
    lfs f5, 0x1c(r3)
    fsubs f1, f1, f3
    lfs f2, 0x34(r1)
    stfs f3, 0x24(r1)
    fsubs f3, f2, f5
    fneg f2, f0
    stfs f5, 0x28(r1)
    stfs f4, 0x2c(r1)
    stfs f1, 0x3c(r1)
    stfs f3, 0x40(r1)
    stfs f0, 0x44(r1)
    bl MATH_atan2
    lfs f0, 0x3c(r1)
    neg r25, r3
    lfs f1, 0x44(r1)
    fmuls f2, f0, f0
    lfs f0, lbl_8027AE18(r2)
    fmuls f1, f1, f1
    fadds f2, f2, f1
    fcmpo cr0, f2, f0
    ble lbl_8013A690
    frsqrte f1, f2
    lfd f4, lbl_8027AE20(r2)
    lfd f3, lbl_8027AE28(r2)
    fmul f0, f1, f1
    fmul f1, f4, f1
    fnmsub f0, f2, f0, f3
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f4, f1
    fnmsub f0, f2, f0, f3
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f4, f1
    fnmsub f0, f2, f0, f3
    fmul f0, f1, f0
    fmul f0, f2, f0
    frsp f0, f0
    stfs f0, 0x8(r1)
    lfs f2, 0x8(r1)
lbl_8013A690:
    lfs f1, 0x40(r1)
    bl MATH_atan2
    lwz r4, 0x114(r29)
    lwz r0, 0x0(r4)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8013A6B4
    lwz r0, 0x24(r31)
    subf r26, r25, r0
    b lbl_8013A6BC
lbl_8013A6B4:
    lwz r0, 0x24(r31)
    add r26, r0, r25
lbl_8013A6BC:
    lwz r0, 0x28(r31)
    subfic r0, r0, 0x4000
    subf r25, r3, r0
    addi r3, r1, 0xd8
    bl PSMTXIdentity
    addi r0, r25, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0xa8
    addi r0, r5, 0x1000
    li r4, 0x58
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0xd8
    addi r3, r1, 0xa8
    mr r5, r4
    bl PSMTXConcat
    addi r0, r26, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0xa8
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r26, r5, 2, 16, 29
    rlwinm r25, r0, 2, 16, 29
    lfsx f1, r6, r26
    lfsx f2, r6, r25
    bl PSMTXRotTrig
    addi r4, r1, 0xd8
    addi r3, r1, 0xa8
    mr r5, r4
    bl PSMTXConcat
    lwz r3, 0x114(r29)
    li r6, -0x1
    lha r5, 0x1c(r31)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lwz r4, lbl_8027703C(r13)
    mr r24, r3
    lfs f7, 0xc(r24)
    addi r3, r1, 0xa8
    lfsx f0, r4, r26
    lfs f3, 0x74(r31)
    lfsx f4, r4, r25
    fneg f1, f0
    fmuls f2, f3, f0
    lfs f5, 0x6c(r31)
    fmuls f0, f3, f4
    lfs f6, 0x1c(r24)
    stfs f7, 0x3c(r1)
    fmadds f3, f5, f4, f2
    fmadds f0, f5, f1, f0
    lfs f4, 0x2c(r24)
    lfs f2, 0x70(r31)
    fadds f1, f7, f3
    stfs f6, 0x40(r1)
    fadds f2, f6, f2
    fadds f3, f4, f0
    stfs f4, 0x44(r1)
    stfs f1, 0x3c(r1)
    stfs f2, 0x40(r1)
    stfs f3, 0x44(r1)
    bl PSMTXTrans
    addi r4, r1, 0xd8
    addi r3, r1, 0xa8
    mr r5, r4
    bl PSMTXConcat
    lfs f0, 0x3c(r1)
    addi r3, r1, 0xd8
    lfs f1, 0x40(r1)
    stfs f0, 0x3c(r31)
    lfs f0, 0x44(r1)
    stfs f1, 0x40(r31)
    stfs f0, 0x44(r31)
    lwz r4, 0x3c(r28)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r5, 0x3c(r28)
    mr r3, r31
    lfs f1, lbl_8027AE30(r2)
    li r4, 0x0
    lwz r0, 0x0(r5)
    ori r0, r0, 0x20
    stw r0, 0x0(r5)
    bl fn_8010C47C
    lwz r5, 0x1b0(r29)
    li r0, 0x0
    lwz r4, 0x24(r31)
    mr r3, r24
    lfs f0, lbl_8027AE18(r2)
    subf r4, r5, r4
    stw r4, 0x2c(r31)
    lwz r4, 0x28(r31)
    stw r4, 0x30(r31)
    lwz r4, 0x2c(r31)
    neg r4, r4
    stw r4, 0x30(r27)
    stw r0, 0x34(r27)
    stw r0, 0x38(r27)
    lwz r4, 0x58(r27)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    lwz r0, 0x0(r28)
    li r5, 0x0
    li r4, 0x0
    ori r0, r0, 0x40
    stw r0, 0x0(r28)
    b lbl_8013A8BC
lbl_8013A8A4:
    lwz r3, 0x3c(r28)
    addi r5, r5, 0x1
    lwzx r0, r3, r4
    ori r0, r0, 0x2
    stwx r0, r3, r4
    addi r4, r4, 0xb4
lbl_8013A8BC:
    lwz r0, 0x38(r28)
    cmpw r5, r0
    blt lbl_8013A8A4
    lwz r4, 0x3c(r28)
    mr r3, r28
    lfs f1, lbl_8027AE18(r2)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x0(r4)
    bl fn_80063EE4
    lwz r3, 0x114(r29)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8013A8FC
    lfs f0, lbl_8027AE34(r2)
    b lbl_8013A900
lbl_8013A8FC:
    lfs f0, lbl_8027AE18(r2)
lbl_8013A900:
    lwz r4, 0x3c(r28)
    li r0, -0xb
    lfs f1, lbl_8027AE18(r2)
    mr r3, r28
    stfs f0, 0x1a4(r4)
    lwz r5, 0x3c(r28)
    lwz r4, 0x168(r5)
    ori r4, r4, 0x1e4
    stw r4, 0x168(r5)
    lwz r5, 0x3c(r28)
    lwz r4, 0x168(r5)
    and r0, r4, r0
    stw r0, 0x168(r5)
    bl fn_80063EE4
    b lbl_8013ABCC
lbl_8013A93C:
    lwz r24, 0x4(r31)
    li r6, -0x1
    lwz r25, 0x14(r31)
    lwz r3, 0x114(r24)
    lha r5, 0x1c(r31)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    mr r27, r3
    addi r3, r1, 0x78
    lfs f0, 0x8(r27)
    lfs f2, 0x18(r27)
    lfs f1, 0x28(r27)
    stfs f0, 0x18(r1)
    stfs f0, 0x7c(r1)
    stfs f2, 0x8c(r1)
    stfs f1, 0x9c(r1)
    lfs f0, 0x0(r27)
    lfs f4, 0x10(r27)
    lfs f3, 0x20(r27)
    stfs f2, 0x1c(r1)
    stfs f1, 0x20(r1)
    stfs f0, 0x80(r1)
    stfs f4, 0x90(r1)
    stfs f3, 0xa0(r1)
    lfs f2, 0x4(r27)
    stfs f0, 0x18(r1)
    lfs f1, 0x14(r27)
    lfs f0, 0x24(r27)
    stfs f4, 0x1c(r1)
    stfs f3, 0x20(r1)
    stfs f2, 0x78(r1)
    stfs f1, 0x88(r1)
    stfs f0, 0x98(r1)
    lwz r4, 0x3c(r25)
    stfs f2, 0x18(r1)
    addi r4, r4, 0x74
    stfs f1, 0x1c(r1)
    stfs f0, 0x20(r1)
    bl PSMTXCopy
    lwz r3, 0x1b0(r24)
    lwz r0, 0x24(r31)
    lfs f9, 0xc(r27)
    subf r3, r3, r0
    lfs f8, 0x1c(r27)
    addi r0, r3, 0x2
    lwz r4, lbl_8027703C(r13)
    srawi r3, r0, 2
    lfs f2, 0x70(r31)
    rlwinm r0, r3, 2, 16, 29
    lfs f4, 0x74(r31)
    lfsx f0, r4, r0
    addi r0, r3, 0x1000
    rlwinm r0, r0, 2, 16, 29
    lfs f7, 0x2c(r27)
    fmuls f3, f4, f0
    lfsx f5, r4, r0
    lfs f6, 0x6c(r31)
    fneg f1, f0
    fmuls f0, f4, f5
    stfs f9, 0x18(r1)
    fmadds f3, f6, f5, f3
    stfs f8, 0x1c(r1)
    fmadds f0, f6, f1, f0
    fadds f2, f8, f2
    stfs f7, 0x20(r1)
    fadds f1, f9, f3
    fadds f0, f7, f0
    stfs f2, 0x1c(r1)
    stfs f1, 0x3c(r31)
    stfs f2, 0x40(r31)
    stfs f1, 0x18(r1)
    stfs f0, 0x20(r1)
    stfs f0, 0x44(r31)
    b lbl_8013ABCC
lbl_8013AA64:
    lwz r24, 0x4(r31)
    li r6, -0x1
    lwz r25, 0x14(r31)
    lwz r3, 0x114(r24)
    lha r5, 0x1c(r31)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    mr r27, r3
    addi r3, r1, 0x48
    lfs f0, 0x8(r27)
    lfs f2, 0x18(r27)
    lfs f1, 0x28(r27)
    stfs f0, 0xc(r1)
    stfs f0, 0x4c(r1)
    stfs f2, 0x5c(r1)
    stfs f1, 0x6c(r1)
    lfs f0, 0x0(r27)
    lfs f4, 0x10(r27)
    lfs f3, 0x20(r27)
    stfs f2, 0x10(r1)
    stfs f1, 0x14(r1)
    stfs f0, 0x50(r1)
    stfs f4, 0x60(r1)
    stfs f3, 0x70(r1)
    lfs f2, 0x4(r27)
    stfs f0, 0xc(r1)
    lfs f1, 0x14(r27)
    lfs f0, 0x24(r27)
    stfs f4, 0x10(r1)
    stfs f3, 0x14(r1)
    stfs f2, 0x48(r1)
    stfs f1, 0x58(r1)
    stfs f0, 0x68(r1)
    lwz r4, 0x3c(r25)
    stfs f2, 0xc(r1)
    addi r4, r4, 0x74
    stfs f1, 0x10(r1)
    stfs f0, 0x14(r1)
    bl PSMTXCopy
    lwz r5, 0x1b0(r24)
    mr r3, r31
    lwz r0, 0x24(r31)
    li r4, 0x0
    lfs f9, 0xc(r27)
    subf r5, r5, r0
    lfs f8, 0x1c(r27)
    addi r0, r5, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    lfs f2, 0x70(r31)
    rlwinm r0, r5, 2, 16, 29
    lfs f4, 0x74(r31)
    lfsx f0, r6, r0
    addi r0, r5, 0x1000
    rlwinm r0, r0, 2, 16, 29
    lfs f7, 0x2c(r27)
    fmuls f3, f4, f0
    lfsx f5, r6, r0
    lfs f6, 0x6c(r31)
    fneg f1, f0
    fmuls f0, f4, f5
    stfs f9, 0xc(r1)
    fmadds f3, f6, f5, f3
    stfs f8, 0x10(r1)
    fmadds f0, f6, f1, f0
    lfs f1, lbl_8027AE38(r2)
    fadds f2, f8, f2
    stfs f7, 0x14(r1)
    fadds f3, f9, f3
    fadds f0, f7, f0
    stfs f2, 0x10(r1)
    stfs f3, 0x3c(r31)
    stfs f2, 0x40(r31)
    stfs f3, 0xc(r1)
    stfs f0, 0x14(r1)
    stfs f0, 0x44(r31)
    bl fn_8010C47C
    b lbl_8013ABCC
lbl_8013AB9C:
    lwz r3, 0xc0(r27)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r27)
    bgt lbl_8013ABCC
    lwz r0, 0xbc(r27)
    stw r0, 0xb8(r27)
    b lbl_8013ABCC
lbl_8013ABB8:
    li r0, 0xf1
    stw r0, 0xb8(r27)
lbl_8013ABC0:
    li r0, -0x1
    li r30, 0x1
    stw r0, 0xb8(r27)
lbl_8013ABCC:
    mr r3, r30
    lmw r24, 0x110(r1)
    lwz r0, 0x134(r1)
    mtlr r0
    addi r1, r1, 0x130
    blr
}

asm void fn_8013ABE4() {
    nofralloc
    stwu r1, -0xb0(r1)
    mflr r0
    stw r0, 0xb4(r1)
    stmw r24, 0x90(r1)
    mr r26, r3
    li r30, 0x0
    addi r31, r26, 0xc4
    lwz r0, 0xb8(r3)
    lwz r3, 0xc8(r3)
    cmpwi r0, 0x3c
    lwz r29, 0xd8(r26)
    mr r28, r3
    beq lbl_8013B250
    bge lbl_8013AC4C
    cmpwi r0, 0x28
    beq lbl_8013B088
    bge lbl_8013AC40
    cmpwi r0, 0xa
    beq lbl_8013B014
    bge lbl_8013B28C
    cmpwi r0, 0x0
    beq lbl_8013AC78
    b lbl_8013B28C
lbl_8013AC40:
    cmpwi r0, 0x32
    beq lbl_8013B250
    b lbl_8013B28C
lbl_8013AC4C:
    cmpwi r0, 0xef
    beq lbl_8013B25C
    bge lbl_8013AC68
    cmpwi r0, 0x46
    beq lbl_8013B28C
    blt lbl_8013B28C
    b lbl_8013B28C
lbl_8013AC68:
    cmpwi r0, 0xf1
    beq lbl_8013B280
    bge lbl_8013B28C
    b lbl_8013B278
lbl_8013AC78:
    lwz r4, 0x954(r3)
    cmplwi r4, 0x0
    bne lbl_8013AC88
    lwz r4, 0x40(r3)
lbl_8013AC88:
    lwz r0, 0x9c(r26)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_8013AC9C
    mr r3, r4
    b lbl_8013ACA0
lbl_8013AC9C:
    mr r3, r28
lbl_8013ACA0:
    lwz r3, 0x114(r3)
    lha r5, 0x1c(r31)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r31)
    bl fn_80114B0C
    mr r0, r3
    addi r3, r1, 0x50
    mr r27, r0
    bl PSMTXIdentity
    lwz r0, 0x9c(r26)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_8013ACD8
    lwz r24, 0x24(r31)
    b lbl_8013ACE4
lbl_8013ACD8:
    lwz r3, 0x1b0(r28)
    lwz r0, 0x24(r31)
    subf r24, r3, r0
lbl_8013ACE4:
    lwz r0, 0x28(r31)
    addi r3, r1, 0x20
    lwz r6, lbl_8027703C(r13)
    li r4, 0x58
    subfic r5, r0, 0x4000
    addi r0, r5, 0x2
    srawi r5, r0, 2
    addi r0, r5, 0x1000
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x50
    addi r3, r1, 0x20
    mr r5, r4
    bl PSMTXConcat
    addi r0, r24, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x20
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r25, r5, 2, 16, 29
    rlwinm r24, r0, 2, 16, 29
    lfsx f1, r6, r25
    lfsx f2, r6, r24
    bl PSMTXRotTrig
    addi r4, r1, 0x50
    addi r3, r1, 0x20
    mr r5, r4
    bl PSMTXConcat
    lwz r4, lbl_8027703C(r13)
    addi r3, r1, 0x20
    lfs f7, 0xc(r27)
    lfsx f0, r4, r25
    lfs f2, 0x74(r31)
    lfs f6, 0x1c(r27)
    fneg f1, f0
    fmuls f3, f2, f0
    lfsx f4, r4, r24
    lfs f5, 0x6c(r31)
    fmuls f0, f2, f4
    lfs f2, 0x70(r31)
    fmadds f3, f5, f4, f3
    lfs f4, 0x2c(r27)
    fadds f2, f6, f2
    fmadds f0, f5, f1, f0
    fadds f1, f7, f3
    stfs f6, 0x18(r1)
    stfs f7, 0x14(r1)
    fadds f3, f4, f0
    stfs f1, 0x3c(r31)
    stfs f4, 0x1c(r1)
    stfs f2, 0x40(r31)
    stfs f1, 0x14(r1)
    stfs f2, 0x18(r1)
    stfs f3, 0x1c(r1)
    stfs f3, 0x44(r31)
    bl PSMTXTrans
    addi r4, r1, 0x50
    addi r3, r1, 0x20
    mr r5, r4
    bl PSMTXConcat
    lfs f0, 0x14(r1)
    addi r3, r1, 0x50
    lfs f1, 0x18(r1)
    stfs f0, 0x3c(r31)
    lfs f0, 0x1c(r1)
    stfs f1, 0x40(r31)
    stfs f0, 0x44(r31)
    lwz r4, 0x3c(r29)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r6, 0x3c(r29)
    li r0, 0x0
    lfs f1, lbl_8027AE40(r2)
    mr r3, r31
    lwz r5, 0x0(r6)
    li r4, 0x1
    ori r5, r5, 0x20
    stw r5, 0x0(r6)
    lwz r7, 0x1b0(r28)
    lwz r6, 0x24(r31)
    lwz r5, 0x28(r31)
    subf r6, r7, r6
    lwz r7, lbl_8027703C(r13)
    addi r6, r6, 0x2
    addi r5, r5, 0x2
    srawi r9, r6, 2
    lfs f2, 0x38(r31)
    rlwinm r6, r9, 2, 16, 29
    srawi r5, r5, 2
    lfsx f0, r7, r6
    addi r6, r5, 0x1000
    rlwinm r8, r5, 2, 16, 29
    addi r5, r9, 0x1000
    fmuls f2, f2, f0
    lfsx f0, r7, r8
    rlwinm r6, r6, 2, 16, 29
    rlwinm r5, r5, 2, 16, 29
    fmuls f0, f2, f0
    stfs f0, 0x54(r31)
    lwz r7, lbl_8027703C(r13)
    lfs f2, 0x38(r31)
    lfsx f0, r7, r6
    fneg f0, f0
    fmuls f0, f2, f0
    stfs f0, 0x58(r31)
    lwz r6, lbl_8027703C(r13)
    lfs f3, 0x38(r31)
    lfsx f2, r6, r5
    lfsx f0, r6, r8
    fmuls f2, f3, f2
    fmuls f0, f2, f0
    stfs f0, 0x5c(r31)
    lwz r6, 0x1b0(r28)
    lwz r5, 0x24(r31)
    subf r5, r6, r5
    stw r5, 0x2c(r31)
    lwz r5, 0x28(r31)
    stw r5, 0x30(r31)
    lwz r5, 0x2c(r31)
    neg r5, r5
    stw r5, 0x30(r26)
    stw r0, 0x34(r26)
    stw r0, 0x38(r26)
    bl fn_8010C47C
    lwz r4, 0x58(r26)
    mr r3, r27
    lfs f0, lbl_8027AE44(r2)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    lfs f1, lbl_8027AE48(r2)
    lfs f0, lbl_8027AE44(r2)
    stfs f1, 0x64(r31)
    lwz r3, 0x3c(r29)
    stfs f0, 0x38(r3)
    lwz r3, 0x3c(r29)
    stfs f0, 0xe8(r3)
    bl HSD_Rand
    rlwinm r3, r3, 14, 2, 17
    lis r0, 0x4330
    srawi r4, r3, 16
    stw r0, 0x80(r1)
    addze r4, r4
    lis r3, lbl_8022342C@ha
    subi r4, r4, 0x2000
    lfd f2, lbl_8027AE58(r2)
    xoris r0, r4, 0x8000
    addi r5, r3, lbl_8022342C@l
    stw r0, 0x84(r1)
    mr r3, r29
    lfs f0, lbl_8027AE4C(r2)
    li r4, 0x0
    lfd f1, 0x80(r1)
    lwz r6, 0x3c(r29)
    fsubs f1, f1, f2
    fmuls f0, f0, f1
    stfs f0, 0x1a4(r6)
    lwz r6, 0x3c(r29)
    lwz r0, 0x0(r6)
    ori r0, r0, 0x4
    stw r0, 0x0(r6)
    lwz r6, 0x3c(r29)
    lwz r0, 0xb4(r6)
    ori r0, r0, 0x4
    stw r0, 0xb4(r6)
    lwz r6, 0x3c(r29)
    lwz r0, 0x168(r6)
    ori r0, r0, 0x4
    stw r0, 0x168(r6)
    stw r28, 0x860(r5)
    bl fn_80114AE4
    lis r5, lbl_8022342C@ha
    addi r4, r31, 0xd4
    addi r8, r5, lbl_8022342C@l
    addi r7, r26, 0x10
    addi r6, r26, 0xb8
    stw r3, 0x864(r8)
    li r0, 0x8
    li r3, 0x10
    stw r4, 0x868(r8)
    li r4, 0x800
    li r5, 0x1
    stw r7, 0x86c(r8)
    stw r6, 0x870(r8)
    lwz r6, 0x4(r28)
    addi r6, r6, 0x1
    stw r0, 0x58(r8)
    stw r6, 0x54(r8)
    bl TskSendMsgTOT
    b lbl_8013B28C
lbl_8013B014:
    mr r3, r31
    bl fn_8010C448
    li r3, 0x0
    bl fn_80062090
    lfs f2, 0x40(r31)
    fcmpo cr0, f2, f1
    bge lbl_8013B28C
    lis r3, lbl_8022342C@ha
    li r6, 0x0
    addi r7, r3, lbl_8022342C@l
    li r0, 0xa
    stw r28, 0x860(r7)
    li r3, 0x10
    li r4, 0x800
    li r5, 0x1
    stw r6, 0x864(r7)
    lfs f0, 0x3c(r31)
    stfs f0, 0xae0(r7)
    stfs f2, 0xae4(r7)
    lfs f0, 0x44(r31)
    stfs f0, 0xae8(r7)
    lwz r6, 0x4(r28)
    addi r6, r6, 0x1
    stw r0, 0x58(r7)
    stw r6, 0x54(r7)
    bl TskSendMsgTOT
    li r0, 0xf0
    stw r0, 0xb8(r26)
    b lbl_8013B28C
lbl_8013B088:
    mr r3, r29
    li r4, 0x0
    bl fn_80114AE4
    lis r4, lbl_8022342C@ha
    lfs f1, lbl_8027AE44(r2)
    addi r6, r4, lbl_8022342C@l
    lfs f0, lbl_8027AE50(r2)
    stw r28, 0x860(r6)
    addi r4, r1, 0x8
    mr r24, r3
    lfs f2, 0x3c(r31)
    mr r5, r4
    stfs f2, 0xae0(r6)
    lfs f2, 0x40(r31)
    stfs f2, 0xae4(r6)
    lfs f2, 0x44(r31)
    stfs f2, 0xae8(r6)
    stfs f1, 0x8(r1)
    stfs f0, 0xc(r1)
    stfs f0, 0x10(r1)
    bl PSMTXMultVec
    lfs f1, 0x8(r1)
    addi r3, r1, 0x8
    lfs f0, 0x3c(r31)
    lfs f2, 0xc(r1)
    fsubs f0, f1, f0
    lfs f1, 0x10(r1)
    stfs f0, 0x8(r1)
    lfs f0, 0x40(r31)
    fsubs f0, f2, f0
    stfs f0, 0xc(r1)
    lfs f0, 0x44(r31)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    bl PSVECMag
    lfs f0, lbl_8027AE44(r2)
    fcmpu cr0, f0, f1
    beq lbl_8013B154
    lfs f0, lbl_8027AE40(r2)
    lis r3, lbl_8022342C@ha
    lfs f2, 0x8(r1)
    addi r3, r3, lbl_8022342C@l
    fdivs f3, f0, f1
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0xaf0(r3)
    stfs f1, 0xaf4(r3)
    stfs f0, 0xaf8(r3)
lbl_8013B154:
    lwz r4, 0x4(r28)
    lis r3, lbl_8022342C@ha
    addi r27, r3, lbl_8022342C@l
    li r0, 0xb
    addi r5, r4, 0x1
    stw r0, 0x58(r27)
    li r3, 0x10
    li r4, 0x800
    stw r5, 0x54(r27)
    li r5, 0x1
    bl TskSendMsgTOT
    lfs f2, lbl_8027AE44(r2)
    addi r4, r1, 0x8
    lfs f1, lbl_8027AE54(r2)
    mr r3, r24
    lfs f0, lbl_8027AE50(r2)
    mr r5, r4
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    bl PSMTXMultVec
    lfs f1, 0x8(r1)
    addi r3, r1, 0x8
    lfs f0, 0x3c(r31)
    lfs f2, 0xc(r1)
    fsubs f0, f1, f0
    lfs f1, 0x10(r1)
    stfs f0, 0x8(r1)
    lfs f0, 0x40(r31)
    fsubs f0, f2, f0
    stfs f0, 0xc(r1)
    lfs f0, 0x44(r31)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    bl PSVECMag
    lfs f0, lbl_8027AE44(r2)
    fcmpu cr0, f0, f1
    beq lbl_8013B220
    lfs f0, lbl_8027AE40(r2)
    lis r3, lbl_8022342C@ha
    lfs f2, 0x8(r1)
    addi r3, r3, lbl_8022342C@l
    fdivs f3, f0, f1
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0xaf0(r3)
    stfs f1, 0xaf4(r3)
    stfs f0, 0xaf8(r3)
lbl_8013B220:
    lwz r5, 0x4(r28)
    li r0, 0xb
    li r3, 0x10
    li r4, 0x800
    addi r6, r5, 0x1
    stw r0, 0x58(r27)
    li r5, 0x1
    stw r6, 0x54(r27)
    bl TskSendMsgTOT
    li r0, 0xa
    stw r0, 0xb8(r26)
    b lbl_8013B28C
lbl_8013B250:
    li r0, 0xf0
    stw r0, 0xb8(r26)
    b lbl_8013B28C
lbl_8013B25C:
    lwz r3, 0xc0(r26)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r26)
    bgt lbl_8013B28C
    lwz r0, 0xbc(r26)
    stw r0, 0xb8(r26)
    b lbl_8013B28C
lbl_8013B278:
    li r0, 0xf1
    stw r0, 0xb8(r26)
lbl_8013B280:
    li r0, -0x1
    li r30, 0x1
    stw r0, 0xb8(r26)
lbl_8013B28C:
    mr r3, r30
    lmw r24, 0x90(r1)
    lwz r0, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void fn_8013B2A4() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stmw r26, 0x88(r1)
    mr r26, r3
    li r29, 0x0
    addi r30, r26, 0xc4
    lwz r0, 0xb8(r3)
    lwz r31, 0xc8(r3)
    cmpwi r0, 0x32
    lwz r28, 0xd8(r3)
    lwz r27, 0x40(r31)
    beq lbl_8013BBF4
    bge lbl_8013B30C
    cmpwi r0, 0xf
    beq lbl_8013B724
    bge lbl_8013B300
    cmpwi r0, 0xa
    beq lbl_8013B68C
    bge lbl_8013BBF4
    cmpwi r0, 0x0
    beq lbl_8013B338
    b lbl_8013BBF4
lbl_8013B300:
    cmpwi r0, 0x28
    beq lbl_8013BBF4
    b lbl_8013BBF4
lbl_8013B30C:
    cmpwi r0, 0xef
    beq lbl_8013BB8C
    bge lbl_8013B328
    cmpwi r0, 0x3c
    beq lbl_8013BB74
    blt lbl_8013BBF4
    b lbl_8013BBF4
lbl_8013B328:
    cmpwi r0, 0xf1
    beq lbl_8013BBE8
    bge lbl_8013BBF4
    b lbl_8013BBA8
lbl_8013B338:
    lwz r0, 0x0(r28)
    ori r0, r0, 0x1
    stw r0, 0x0(r28)
    lwz r3, 0x114(r31)
    lha r5, 0x1c(r30)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r30)
    bl fn_80114B0C
    mr r0, r3
    addi r3, r1, 0x44
    mr r27, r0
    bl PSMTXIdentity
    lwz r0, 0xbc(r30)
    cmpwi r0, 0x0
    ble lbl_8013B3A4
    lis r3, lbl_80205098@ha
    slwi r0, r0, 3
    addi r3, r3, lbl_80205098@l
    lwzx r0, r3, r0
    slwi r0, r0, 4
    stw r0, 0x24(r30)
    lwz r0, 0xbc(r30)
    slwi r0, r0, 3
    add r3, r3, r0
    lwz r0, 0x4(r3)
    slwi r0, r0, 4
    stw r0, 0x28(r30)
lbl_8013B3A4:
    lwz r0, 0x28(r30)
    lis r4, 0x4330
    stw r4, 0x78(r1)
    addi r3, r1, 0x44
    subfic r0, r0, 0x4000
    lwz r6, 0x1b0(r31)
    xoris r0, r0, 0x8000
    stw r4, 0x80(r1)
    lwz r5, 0x24(r30)
    stw r0, 0x7c(r1)
    subf r0, r6, r5
    lfd f3, lbl_8027AE58(r2)
    lfd f0, 0x78(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x84(r1)
    fsubs f0, f0, f3
    lfs f4, lbl_8027AE4C(r2)
    lfd f1, 0x80(r1)
    lwz r4, 0x3c(r28)
    fmuls f2, f4, f0
    lfs f0, lbl_8027AE44(r2)
    fsubs f1, f1, f3
    stfs f2, 0xe8(r4)
    fmuls f1, f4, f1
    lwz r4, 0x3c(r28)
    stfs f1, 0x38(r4)
    lwz r4, 0x3c(r28)
    stfs f0, 0x1a4(r4)
    lwz r4, 0x3c(r28)
    lwz r0, 0xb4(r4)
    ori r0, r0, 0x4
    stw r0, 0xb4(r4)
    lwz r4, 0x3c(r28)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x4
    stw r0, 0x0(r4)
    lwz r4, 0x3c(r28)
    lwz r0, 0x168(r4)
    ori r0, r0, 0x4
    stw r0, 0x168(r4)
    lwz r4, 0x1b0(r31)
    lwz r0, 0x24(r30)
    lfs f8, 0x1c(r27)
    subf r4, r4, r0
    lwz r6, lbl_8027703C(r13)
    addi r0, r4, 0x2
    lfs f0, 0x70(r30)
    srawi r5, r0, 2
    lfs f4, 0x74(r30)
    rlwinm r0, r5, 2, 16, 29
    lfs f9, 0xc(r27)
    lfsx f1, r6, r0
    addi r4, r5, 0x1000
    rlwinm r0, r4, 2, 16, 29
    lfs f6, 0x6c(r30)
    fmuls f3, f4, f1
    lfsx f5, r6, r0
    fadds f2, f8, f0
    lfs f7, 0x2c(r27)
    fneg f1, f1
    stfs f8, 0x3c(r1)
    fmuls f0, f4, f5
    stfs f9, 0x38(r1)
    fmadds f3, f6, f5, f3
    stfs f7, 0x40(r1)
    fmadds f0, f6, f1, f0
    fadds f1, f9, f3
    stfs f2, 0x3c(r1)
    fadds f0, f7, f0
    stfs f1, 0x3c(r30)
    stfs f2, 0x40(r30)
    stfs f0, 0x44(r30)
    lwz r4, 0x3c(r28)
    stfs f1, 0x38(r1)
    addi r4, r4, 0x74
    stfs f0, 0x40(r1)
    bl PSMTXCopy
    lwz r5, 0x3c(r28)
    li r0, 0x0
    lfs f0, lbl_8027AE44(r2)
    mr r3, r27
    lwz r4, 0x0(r5)
    ori r4, r4, 0x20
    stw r4, 0x0(r5)
    lwz r6, 0x1b0(r31)
    lwz r5, 0x24(r30)
    lwz r4, 0x28(r30)
    subf r5, r6, r5
    lwz r6, lbl_8027703C(r13)
    addi r5, r5, 0x2
    addi r4, r4, 0x2
    srawi r8, r5, 2
    lfs f2, 0x38(r30)
    rlwinm r5, r8, 2, 16, 29
    srawi r4, r4, 2
    lfsx f1, r6, r5
    addi r5, r4, 0x1000
    rlwinm r7, r4, 2, 16, 29
    addi r4, r8, 0x1000
    fmuls f2, f2, f1
    lfsx f1, r6, r7
    rlwinm r5, r5, 2, 16, 29
    rlwinm r4, r4, 2, 16, 29
    fmuls f1, f2, f1
    stfs f1, 0x54(r30)
    lwz r6, lbl_8027703C(r13)
    lfs f2, 0x38(r30)
    lfsx f1, r6, r5
    fneg f1, f1
    fmuls f1, f2, f1
    stfs f1, 0x58(r30)
    lwz r5, lbl_8027703C(r13)
    lfs f3, 0x38(r30)
    lfsx f2, r5, r4
    lfsx f1, r5, r7
    fmuls f2, f3, f2
    fmuls f1, f2, f1
    stfs f1, 0x5c(r30)
    lwz r5, 0x1b0(r31)
    lwz r4, 0x24(r30)
    subf r4, r5, r4
    stw r4, 0x2c(r30)
    lwz r4, 0x28(r30)
    stw r4, 0x30(r30)
    lwz r4, 0x2c(r30)
    neg r4, r4
    stw r4, 0x30(r26)
    stw r0, 0x34(r26)
    stw r0, 0x38(r26)
    lwz r4, 0x58(r26)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    lbz r4, 0x8(r30)
    li r5, 0x1
    lwz r3, 0x978(r31)
    addi r4, r4, 0x4
    bl psCreateGeneratorID
    mr. r26, r3
    beq lbl_8013BBF4
    li r4, 0x0
    bl psAddGeneratorAppSRT
    lwz r0, 0x30(r30)
    lis r4, 0x4330
    lwz r6, 0x2c(r30)
    subfic r0, r0, 0x4000
    lfs f0, lbl_8027AE44(r2)
    xoris r5, r0, 0x8000
    xoris r0, r6, 0x8000
    stw r5, 0x84(r1)
    lfd f3, lbl_8027AE58(r2)
    stw r4, 0x80(r1)
    lfs f4, lbl_8027AE4C(r2)
    lfd f1, 0x80(r1)
    stw r0, 0x7c(r1)
    fsubs f1, f1, f3
    stw r4, 0x78(r1)
    fmuls f2, f4, f1
    lfd f1, 0x78(r1)
    stfs f0, 0x40(r1)
    fsubs f1, f1, f3
    stfs f2, 0x14(r3)
    fmuls f1, f4, f1
    stfs f2, 0x38(r1)
    stfs f1, 0x18(r3)
    stfs f0, 0x1c(r3)
    lfs f0, 0x3c(r30)
    stfs f1, 0x3c(r1)
    stfs f0, 0x8(r3)
    lfs f0, 0x40(r30)
    stfs f0, 0xc(r3)
    lfs f0, 0x44(r30)
    stfs f0, 0x10(r3)
    stw r26, 0x94(r30)
    stw r3, 0x9c(r30)
    b lbl_8013BBF4
lbl_8013B68C:
    mr r3, r30
    bl fn_8010C448
    lwz r3, 0x9c(r30)
    cmplwi r3, 0x0
    beq lbl_8013BBF4
    lfs f1, 0x3c(r30)
    lis r0, 0x4330
    lfs f0, lbl_8027AE44(r2)
    stfs f1, 0x8(r3)
    lfd f3, lbl_8027AE58(r2)
    lfs f1, 0x40(r30)
    stw r0, 0x80(r1)
    lfs f4, lbl_8027AE4C(r2)
    stfs f1, 0xc(r3)
    lfs f1, 0x44(r30)
    stw r0, 0x78(r1)
    stfs f1, 0x10(r3)
    lwz r0, 0x30(r30)
    lwz r5, 0x2c(r30)
    subfic r0, r0, 0x4000
    lwz r3, 0x9c(r30)
    xoris r4, r0, 0x8000
    xoris r0, r5, 0x8000
    stw r4, 0x84(r1)
    stw r0, 0x7c(r1)
    lfd f2, 0x80(r1)
    lfd f1, 0x78(r1)
    fsubs f2, f2, f3
    stfs f0, 0x34(r1)
    fsubs f1, f1, f3
    fmuls f2, f4, f2
    fmuls f1, f4, f1
    stfs f2, 0x14(r3)
    stfs f1, 0x18(r3)
    stfs f2, 0x2c(r1)
    stfs f1, 0x30(r1)
    stfs f0, 0x1c(r3)
    b lbl_8013BBF4
lbl_8013B724:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x221c(r3)
    lwz r0, 0x14(r3)
    cmpwi r0, 0x0
    beq lbl_8013BAD4
    lwz r3, 0x114(r27)
    li r5, 0x5
    li r6, -0x1
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lfs f2, 0xc(r3)
    stfs f2, 0x20(r1)
    lfs f1, 0x1c(r3)
    stfs f1, 0x24(r1)
    lfs f5, 0x2c(r3)
    addi r3, r1, 0x14
    stfs f5, 0x28(r1)
    lwz r4, 0x14(r30)
    lwz r4, 0x3c(r4)
    lwz r4, 0xa8(r4)
    lfs f0, 0x50(r4)
    lfs f4, 0x60(r4)
    lfs f3, 0x70(r4)
    fsubs f2, f0, f2
    fsubs f1, f4, f1
    stfs f0, 0x8(r1)
    fsubs f0, f3, f5
    stfs f4, 0xc(r1)
    stfs f3, 0x10(r1)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl fn_80042254
    lwz r0, 0x2c(r30)
    add r0, r3, r0
    addi r3, r1, 0x14
    slwi r0, r0, 16
    srawi r31, r0, 16
    bl fn_800421C4
    lwz r4, 0x30(r30)
    subfic r0, r3, 0x4000
    cmpwi r31, 0x38e
    subf r0, r4, r0
    slwi r0, r0, 16
    srawi r10, r0, 16
    ble lbl_8013B7E8
    li r31, 0x38e
    b lbl_8013B7F4
lbl_8013B7E8:
    cmpwi r31, -0x38e
    bge lbl_8013B7F4
    li r31, -0x38e
lbl_8013B7F4:
    cmpwi r10, 0x222
    ble lbl_8013B804
    li r10, 0x222
    b lbl_8013B810
lbl_8013B804:
    cmpwi r10, -0x222
    bge lbl_8013B810
    li r10, -0x222
lbl_8013B810:
    lwz r0, 0x2c(r30)
    lis r7, 0x4330
    srawi r5, r31, 31
    xoris r8, r31, 0x8000
    subf r0, r31, r0
    xoris r6, r10, 0x8000
    stw r0, 0x2c(r30)
    srawi r3, r10, 31
    xor r4, r5, r31
    lfd f2, lbl_8027AE58(r2)
    lwz r9, 0x30(r30)
    xor r0, r3, r10
    stw r8, 0x84(r1)
    subf r4, r5, r4
    add r5, r9, r10
    subf r0, r3, r0
    stw r5, 0x30(r30)
    cmpw r4, r0
    lfs f3, lbl_8027AE4C(r2)
    lwz r0, 0x2c(r30)
    stw r7, 0x80(r1)
    neg r0, r0
    stw r0, 0x30(r26)
    lfd f0, 0x80(r1)
    lwz r3, 0x3c(r28)
    fsubs f1, f0, f2
    stw r6, 0x7c(r1)
    lfs f0, 0x38(r3)
    stw r7, 0x78(r1)
    fnmsubs f1, f3, f1, f0
    lfd f0, 0x78(r1)
    stfs f1, 0x38(r3)
    fsubs f1, f0, f2
    lwz r3, 0x3c(r28)
    lfs f0, 0xe8(r3)
    fnmsubs f0, f3, f1, f0
    stfs f0, 0xe8(r3)
    lwz r3, 0x3c(r28)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x4
    stw r0, 0x0(r3)
    lwz r3, 0x3c(r28)
    lwz r0, 0xb4(r3)
    ori r0, r0, 0x4
    stw r0, 0xb4(r3)
    ble lbl_8013B8EC
    stw r8, 0x84(r1)
    lfs f1, lbl_8027AE60(r2)
    stw r7, 0x80(r1)
    lfd f0, 0x80(r1)
    fsubs f0, f0, f2
    fmuls f0, f1, f0
    fabs f0, f0
    frsp f2, f0
    b lbl_8013B90C
lbl_8013B8EC:
    stw r6, 0x84(r1)
    lfs f1, lbl_8027AE60(r2)
    stw r7, 0x80(r1)
    lfd f0, 0x80(r1)
    fsubs f0, f0, f2
    fmuls f0, f1, f0
    fabs f0, f0
    frsp f2, f0
lbl_8013B90C:
    lfs f1, 0x38(r30)
    li r4, 0x0
    lfs f0, lbl_8027AE64(r2)
    lwz r5, 0x2c(r30)
    fdivs f0, f1, f0
    lwz r3, 0x30(r30)
    addi r0, r5, 0x2
    lwz r5, lbl_8027703C(r13)
    srawi r7, r0, 2
    addi r0, r3, 0x2
    srawi r3, r0, 2
    rlwinm r0, r7, 2, 16, 29
    fnmsubs f2, f0, f2, f1
    lfsx f1, r5, r0
    rlwinm r6, r3, 2, 16, 29
    addi r3, r3, 0x1000
    lfsx f0, r5, r6
    addi r0, r7, 0x1000
    fmuls f1, f2, f1
    rlwinm r3, r3, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    fmuls f0, f1, f0
    stfs f0, 0x54(r30)
    lwz r5, lbl_8027703C(r13)
    lfsx f0, r5, r3
    fneg f0, f0
    fmuls f0, f2, f0
    stfs f0, 0x58(r30)
    lwz r3, lbl_8027703C(r13)
    lfsx f1, r3, r0
    lfsx f0, r3, r6
    fmuls f1, f2, f1
    fmuls f0, f1, f0
    stfs f0, 0x5c(r30)
    lwz r3, 0x14(r30)
    bl fn_80114AE4
    lwz r7, 0x114(r27)
    mr r27, r3
    li r5, 0x5
    li r6, -0x1
    lwz r4, 0x3c(r7)
    mr r3, r7
    bl fn_80114B0C
    lfs f0, 0x8(r27)
    stfs f0, 0x20(r1)
    lfs f0, 0x18(r27)
    stfs f0, 0x24(r1)
    lfs f0, 0x28(r27)
    stfs f0, 0x28(r1)
    lfs f3, 0xc(r3)
    stfs f3, 0x14(r1)
    lfs f2, 0x1c(r3)
    stfs f2, 0x18(r1)
    lfs f1, 0x2c(r3)
    addi r3, r1, 0x20
    stfs f1, 0x1c(r1)
    lfs f0, 0x3c(r30)
    fsubs f0, f3, f0
    stfs f0, 0x14(r1)
    lfs f0, 0x40(r30)
    fsubs f0, f2, f0
    stfs f0, 0x18(r1)
    lfs f0, 0x44(r30)
    fsubs f0, f1, f0
    stfs f0, 0x1c(r1)
    bl PSVECMag
    lfs f0, lbl_8027AE44(r2)
    fcmpu cr0, f0, f1
    beq lbl_8013BA4C
    lfs f0, lbl_8027AE40(r2)
    lfs f2, 0x20(r1)
    fdivs f3, f0, f1
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
lbl_8013BA4C:
    addi r3, r1, 0x14
    bl PSVECMag
    lfs f0, lbl_8027AE44(r2)
    fcmpu cr0, f0, f1
    beq lbl_8013BA8C
    lfs f0, lbl_8027AE40(r2)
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
lbl_8013BA8C:
    lfs f1, 0x24(r1)
    lfs f0, 0x18(r1)
    lfs f2, 0x20(r1)
    fmuls f0, f1, f0
    lfs f1, 0x14(r1)
    lfs f4, 0x28(r1)
    lfs f3, 0x1c(r1)
    fmadds f0, f2, f1, f0
    fmadds f1, f4, f3, f0
    bl acos
    frsp f2, f1
    lfs f1, lbl_8027AE68(r2)
    lfs f0, lbl_8027AE6C(r2)
    fmuls f1, f1, f2
    fcmpo cr0, f1, f0
    ble lbl_8013BAD4
    li r0, 0xa
    stw r0, 0xb8(r26)
lbl_8013BAD4:
    mr r3, r30
    bl fn_8010C448
    lwz r3, 0x9c(r30)
    cmplwi r3, 0x0
    beq lbl_8013BBF4
    lfs f0, 0x3c(r30)
    lis r0, 0x4330
    stw r0, 0x80(r1)
    lfd f3, lbl_8027AE58(r2)
    stfs f0, 0x8(r3)
    lfs f4, lbl_8027AE4C(r2)
    lfs f1, 0x40(r30)
    stw r0, 0x78(r1)
    lfs f0, lbl_8027AE44(r2)
    stfs f1, 0xc(r3)
    lfs f1, 0x44(r30)
    stfs f1, 0x10(r3)
    lwz r0, 0x30(r30)
    lwz r4, 0x2c(r30)
    subfic r0, r0, 0x4000
    xoris r3, r0, 0x8000
    xoris r0, r4, 0x8000
    stw r3, 0x84(r1)
    stw r0, 0x7c(r1)
    lfd f2, 0x80(r1)
    lfd f1, 0x78(r1)
    fsubs f2, f2, f3
    stfs f0, 0x28(r1)
    fsubs f0, f1, f3
    fmuls f1, f4, f2
    fmuls f0, f4, f0
    stfs f1, 0x20(r1)
    stfs f0, 0x24(r1)
    lwz r3, 0x9c(r30)
    stfs f1, 0x14(r3)
    lfs f0, 0x24(r1)
    stfs f0, 0x18(r3)
    lfs f0, 0x28(r1)
    stfs f0, 0x1c(r3)
    b lbl_8013BBF4
lbl_8013BB74:
    lwz r3, 0x94(r30)
    cmplwi r3, 0x0
    beq lbl_8013BBF4
    li r0, 0x1
    sth r0, 0x14(r3)
    b lbl_8013BBF4
lbl_8013BB8C:
    lwz r3, 0xc0(r26)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r26)
    bgt lbl_8013BBF4
    lwz r0, 0xbc(r26)
    stw r0, 0xb8(r26)
    b lbl_8013BBF4
lbl_8013BBA8:
    lwz r3, 0x9c(r30)
    cmplwi r3, 0x0
    beq lbl_8013BBE0
    lfs f0, 0x3c(r30)
    stfs f0, 0x8(r3)
    lfs f0, 0x40(r30)
    stfs f0, 0xc(r3)
    lfs f0, 0x44(r30)
    stfs f0, 0x10(r3)
    lwz r3, 0x94(r30)
    cmplwi r3, 0x0
    beq lbl_8013BBE0
    li r0, 0x1
    sth r0, 0x14(r3)
lbl_8013BBE0:
    li r0, 0xf1
    stw r0, 0xb8(r26)
lbl_8013BBE8:
    li r0, -0x1
    li r29, 0x1
    stw r0, 0xb8(r26)
lbl_8013BBF4:
    mr r3, r29
    lmw r26, 0x88(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_8013BC0C() {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    stmw r26, 0x58(r1)
    mr r26, r3
    li r30, 0x0
    addi r31, r26, 0xc4
    lwz r0, 0xb8(r3)
    cmpwi r0, 0x32
    beq lbl_8013C08C
    bge lbl_8013BC5C
    cmpwi r0, 0xa
    beq lbl_8013BFE4
    bge lbl_8013BC50
    cmpwi r0, 0x0
    beq lbl_8013BC88
    b lbl_8013C08C
lbl_8013BC50:
    cmpwi r0, 0x28
    beq lbl_8013C08C
    b lbl_8013C08C
lbl_8013BC5C:
    cmpwi r0, 0xef
    beq lbl_8013C024
    bge lbl_8013BC78
    cmpwi r0, 0x3c
    beq lbl_8013C00C
    blt lbl_8013C08C
    b lbl_8013C08C
lbl_8013BC78:
    cmpwi r0, 0xf1
    beq lbl_8013C080
    bge lbl_8013C08C
    b lbl_8013C040
lbl_8013BC88:
    lwz r28, 0x14(r31)
    lwz r29, 0x4(r31)
    lwz r0, 0x0(r28)
    ori r0, r0, 0x1
    stw r0, 0x0(r28)
    lwz r3, 0x114(r29)
    lha r5, 0x1c(r31)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r31)
    bl fn_80114B0C
    mr r0, r3
    addi r3, r1, 0x14
    mr r27, r0
    bl PSMTXIdentity
    lwz r0, 0xbc(r31)
    cmpwi r0, 0x0
    ble lbl_8013BCFC
    lis r3, lbl_80205098@ha
    slwi r0, r0, 3
    addi r3, r3, lbl_80205098@l
    lwzx r0, r3, r0
    slwi r0, r0, 4
    stw r0, 0x24(r31)
    lwz r0, 0xbc(r31)
    slwi r0, r0, 3
    add r3, r3, r0
    lwz r0, 0x4(r3)
    slwi r0, r0, 4
    stw r0, 0x28(r31)
lbl_8013BCFC:
    lwz r0, 0x28(r31)
    lis r4, 0x4330
    stw r4, 0x48(r1)
    addi r3, r1, 0x14
    subfic r0, r0, 0x4000
    lwz r6, 0x1b0(r29)
    xoris r0, r0, 0x8000
    stw r4, 0x50(r1)
    lwz r5, 0x24(r31)
    stw r0, 0x4c(r1)
    subf r0, r6, r5
    lfd f3, lbl_8027AE58(r2)
    lfd f0, 0x48(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x54(r1)
    fsubs f0, f0, f3
    lfs f4, lbl_8027AE4C(r2)
    lfd f1, 0x50(r1)
    lwz r4, 0x3c(r28)
    fmuls f2, f4, f0
    lfs f0, lbl_8027AE44(r2)
    fsubs f1, f1, f3
    stfs f2, 0xe8(r4)
    fmuls f1, f4, f1
    lwz r4, 0x3c(r28)
    stfs f1, 0x38(r4)
    lwz r4, 0x3c(r28)
    stfs f0, 0x1a4(r4)
    lwz r4, 0x3c(r28)
    lwz r0, 0xb4(r4)
    ori r0, r0, 0x4
    stw r0, 0xb4(r4)
    lwz r4, 0x3c(r28)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x4
    stw r0, 0x0(r4)
    lwz r4, 0x3c(r28)
    lwz r0, 0x168(r4)
    ori r0, r0, 0x4
    stw r0, 0x168(r4)
    lwz r4, 0x1b0(r29)
    lwz r0, 0x24(r31)
    lfs f8, 0x1c(r27)
    subf r4, r4, r0
    lwz r6, lbl_8027703C(r13)
    addi r0, r4, 0x2
    lfs f0, 0x70(r31)
    srawi r5, r0, 2
    lfs f4, 0x74(r31)
    rlwinm r0, r5, 2, 16, 29
    lfs f9, 0xc(r27)
    lfsx f1, r6, r0
    addi r4, r5, 0x1000
    rlwinm r0, r4, 2, 16, 29
    lfs f6, 0x6c(r31)
    fmuls f3, f4, f1
    lfsx f5, r6, r0
    fadds f2, f8, f0
    lfs f7, 0x2c(r27)
    fneg f1, f1
    stfs f8, 0xc(r1)
    fmuls f0, f4, f5
    stfs f9, 0x8(r1)
    fmadds f3, f6, f5, f3
    stfs f7, 0x10(r1)
    fmadds f0, f6, f1, f0
    fadds f1, f9, f3
    stfs f2, 0xc(r1)
    fadds f0, f7, f0
    stfs f1, 0x3c(r31)
    stfs f2, 0x40(r31)
    stfs f0, 0x44(r31)
    lwz r4, 0x3c(r28)
    stfs f1, 0x8(r1)
    addi r4, r4, 0x74
    stfs f0, 0x10(r1)
    bl PSMTXCopy
    lwz r5, 0x3c(r28)
    li r0, 0x0
    lfs f0, lbl_8027AE44(r2)
    mr r3, r27
    lwz r4, 0x0(r5)
    ori r4, r4, 0x20
    stw r4, 0x0(r5)
    lwz r6, 0x1b0(r29)
    lwz r5, 0x24(r31)
    lwz r4, 0x28(r31)
    subf r5, r6, r5
    lwz r6, lbl_8027703C(r13)
    addi r5, r5, 0x2
    addi r4, r4, 0x2
    srawi r8, r5, 2
    lfs f2, 0x38(r31)
    rlwinm r5, r8, 2, 16, 29
    srawi r4, r4, 2
    lfsx f1, r6, r5
    addi r5, r4, 0x1000
    rlwinm r7, r4, 2, 16, 29
    addi r4, r8, 0x1000
    fmuls f2, f2, f1
    lfsx f1, r6, r7
    rlwinm r5, r5, 2, 16, 29
    rlwinm r4, r4, 2, 16, 29
    fmuls f1, f2, f1
    stfs f1, 0x54(r31)
    lwz r6, lbl_8027703C(r13)
    lfs f2, 0x38(r31)
    lfsx f1, r6, r5
    fneg f1, f1
    fmuls f1, f2, f1
    stfs f1, 0x58(r31)
    lwz r5, lbl_8027703C(r13)
    lfs f3, 0x38(r31)
    lfsx f2, r5, r4
    lfsx f1, r5, r7
    fmuls f2, f3, f2
    fmuls f1, f2, f1
    stfs f1, 0x5c(r31)
    lwz r5, 0x1b0(r29)
    lwz r4, 0x24(r31)
    subf r4, r5, r4
    stw r4, 0x2c(r31)
    lwz r4, 0x28(r31)
    stw r4, 0x30(r31)
    lwz r4, 0x2c(r31)
    neg r4, r4
    stw r4, 0x30(r26)
    stw r0, 0x34(r26)
    stw r0, 0x38(r26)
    lwz r4, 0x58(r26)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    lbz r4, 0x8(r31)
    li r5, 0x1
    lwz r3, 0x978(r29)
    addi r4, r4, 0x4
    bl psCreateGeneratorID
    mr. r26, r3
    beq lbl_8013C08C
    li r4, 0x0
    bl psAddGeneratorAppSRT
    lwz r0, 0x30(r31)
    lis r4, 0x4330
    lwz r6, 0x2c(r31)
    subfic r0, r0, 0x4000
    lfs f0, lbl_8027AE44(r2)
    xoris r5, r0, 0x8000
    xoris r0, r6, 0x8000
    stw r5, 0x54(r1)
    lfd f3, lbl_8027AE58(r2)
    stw r4, 0x50(r1)
    lfs f4, lbl_8027AE4C(r2)
    lfd f1, 0x50(r1)
    stw r0, 0x4c(r1)
    fsubs f1, f1, f3
    stw r4, 0x48(r1)
    fmuls f2, f4, f1
    lfd f1, 0x48(r1)
    stfs f0, 0x10(r1)
    fsubs f1, f1, f3
    stfs f2, 0x14(r3)
    fmuls f1, f4, f1
    stfs f2, 0x8(r1)
    stfs f1, 0x18(r3)
    stfs f0, 0x1c(r3)
    lfs f0, 0x3c(r31)
    stfs f1, 0xc(r1)
    stfs f0, 0x8(r3)
    lfs f0, 0x40(r31)
    stfs f0, 0xc(r3)
    lfs f0, 0x44(r31)
    stfs f0, 0x10(r3)
    stw r26, 0x94(r31)
    stw r3, 0x9c(r31)
    b lbl_8013C08C
lbl_8013BFE4:
    mr r3, r31
    bl fn_8010C448
    lwz r3, 0x9c(r31)
    lfs f0, 0x3c(r31)
    stfs f0, 0x8(r3)
    lfs f0, 0x40(r31)
    stfs f0, 0xc(r3)
    lfs f0, 0x44(r31)
    stfs f0, 0x10(r3)
    b lbl_8013C08C
lbl_8013C00C:
    lwz r3, 0x94(r31)
    cmplwi r3, 0x0
    beq lbl_8013C08C
    li r0, 0x1
    sth r0, 0x14(r3)
    b lbl_8013C08C
lbl_8013C024:
    lwz r3, 0xc0(r26)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r26)
    bgt lbl_8013C08C
    lwz r0, 0xbc(r26)
    stw r0, 0xb8(r26)
    b lbl_8013C08C
lbl_8013C040:
    lwz r3, 0x9c(r31)
    cmplwi r3, 0x0
    beq lbl_8013C078
    lfs f0, 0x3c(r31)
    stfs f0, 0x8(r3)
    lfs f0, 0x40(r31)
    stfs f0, 0xc(r3)
    lfs f0, 0x44(r31)
    stfs f0, 0x10(r3)
    lwz r3, 0x94(r31)
    cmplwi r3, 0x0
    beq lbl_8013C078
    li r0, 0x1
    sth r0, 0x14(r3)
lbl_8013C078:
    li r0, 0xf1
    stw r0, 0xb8(r26)
lbl_8013C080:
    li r0, -0x1
    li r30, 0x1
    stw r0, 0xb8(r26)
lbl_8013C08C:
    mr r3, r30
    lmw r26, 0x58(r1)
    lwz r0, 0x74(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}

asm void fn_8013C0A4() {
    nofralloc
    stwu r1, -0x100(r1)
    mflr r0
    stw r0, 0x104(r1)
    stfd f31, 0xf0(r1)
    psq_st f31, 0xf8(r1), 0, 0
    stmw r25, 0xd4(r1)
    mr r31, r3
    li r28, 0x0
    lwz r0, 0xb8(r3)
    addi r29, r31, 0xc4
    cmpwi r0, 0x29
    beq lbl_8013CFB8
    bge lbl_8013C120
    cmpwi r0, 0xf
    beq lbl_8013CB28
    bge lbl_8013C108
    cmpwi r0, 0xa
    beq lbl_8013C4A0
    bge lbl_8013C0FC
    cmpwi r0, 0x0
    beq lbl_8013C15C
    b lbl_8013D058
lbl_8013C0FC:
    cmpwi r0, 0xc
    bge lbl_8013D058
    b lbl_8013C7CC
lbl_8013C108:
    cmpwi r0, 0x14
    beq lbl_8013CB34
    blt lbl_8013D058
    cmpwi r0, 0x28
    bge lbl_8013CDC4
    b lbl_8013D058
lbl_8013C120:
    cmpwi r0, 0xee
    beq lbl_8013D058
    bge lbl_8013C144
    cmpwi r0, 0x3c
    beq lbl_8013D014
    bge lbl_8013D058
    cmpwi r0, 0x32
    beq lbl_8013D058
    b lbl_8013D058
lbl_8013C144:
    cmpwi r0, 0xf1
    beq lbl_8013D04C
    bge lbl_8013D058
    cmpwi r0, 0xf0
    bge lbl_8013D044
    b lbl_8013D028
lbl_8013C15C:
    lwz r30, 0x4(r29)
    lwz r26, 0x14(r29)
    lwz r3, 0x114(r30)
    lwz r27, 0x40(r30)
    lwz r4, 0x3c(r3)
    lha r5, 0x1c(r29)
    lha r6, 0x1e(r29)
    bl fn_80114B0C
    mr r0, r3
    addi r3, r1, 0x74
    mr r25, r0
    bl PSMTXIdentity
    lwz r0, 0x28(r29)
    lis r4, 0x4330
    stw r4, 0xa8(r1)
    addi r3, r1, 0x74
    subfic r0, r0, 0x4000
    lwz r6, 0x1b0(r30)
    xoris r0, r0, 0x8000
    stw r4, 0xb0(r1)
    lwz r5, 0x24(r29)
    stw r0, 0xac(r1)
    subf r0, r6, r5
    lfd f3, lbl_8027AEB8(r2)
    lfd f0, 0xa8(r1)
    xoris r0, r0, 0x8000
    stw r0, 0xb4(r1)
    fsubs f0, f0, f3
    lfs f4, lbl_8027AE70(r2)
    lfd f1, 0xb0(r1)
    lwz r4, 0x3c(r26)
    fmuls f2, f4, f0
    lfs f0, lbl_8027AE74(r2)
    fsubs f1, f1, f3
    stfs f2, 0xe8(r4)
    fmuls f1, f4, f1
    lwz r4, 0x3c(r26)
    stfs f1, 0x38(r4)
    lwz r4, 0x3c(r26)
    stfs f0, 0x1a4(r4)
    lwz r4, 0x3c(r26)
    lwz r0, 0xb4(r4)
    ori r0, r0, 0x4
    stw r0, 0xb4(r4)
    lwz r4, 0x3c(r26)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x4
    stw r0, 0x0(r4)
    lwz r4, 0x3c(r26)
    lwz r0, 0x168(r4)
    ori r0, r0, 0x4
    stw r0, 0x168(r4)
    lwz r4, 0x1b0(r30)
    lwz r0, 0x24(r29)
    lfs f8, 0x1c(r25)
    subf r4, r4, r0
    lwz r6, lbl_8027703C(r13)
    addi r0, r4, 0x2
    lfs f0, 0x70(r29)
    srawi r5, r0, 2
    lfs f4, 0x74(r29)
    rlwinm r0, r5, 2, 16, 29
    lfs f9, 0xc(r25)
    lfsx f1, r6, r0
    addi r4, r5, 0x1000
    rlwinm r0, r4, 2, 16, 29
    lfs f6, 0x6c(r29)
    fmuls f3, f4, f1
    lfsx f5, r6, r0
    fadds f2, f8, f0
    lfs f7, 0x2c(r25)
    fneg f1, f1
    stfs f8, 0x6c(r1)
    fmuls f0, f4, f5
    stfs f9, 0x68(r1)
    fmadds f3, f6, f5, f3
    stfs f7, 0x70(r1)
    fmadds f0, f6, f1, f0
    fadds f1, f9, f3
    stfs f2, 0x6c(r1)
    fadds f0, f7, f0
    stfs f1, 0x3c(r29)
    stfs f2, 0x40(r29)
    stfs f0, 0x44(r29)
    lwz r4, 0x3c(r26)
    stfs f1, 0x68(r1)
    addi r4, r4, 0x74
    stfs f0, 0x70(r1)
    bl PSMTXCopy
    lwz r6, 0x3c(r26)
    li r0, 0x0
    lfs f1, lbl_8027AE78(r2)
    mr r3, r29
    lwz r5, 0x0(r6)
    li r4, 0x1
    ori r5, r5, 0x20
    stw r5, 0x0(r6)
    lwz r7, 0x1b0(r30)
    lwz r6, 0x24(r29)
    lwz r5, 0x28(r29)
    subf r6, r7, r6
    lwz r7, lbl_8027703C(r13)
    addi r6, r6, 0x2
    addi r5, r5, 0x2
    srawi r9, r6, 2
    lfs f2, 0x38(r29)
    rlwinm r6, r9, 2, 16, 29
    srawi r5, r5, 2
    lfsx f0, r7, r6
    addi r6, r5, 0x1000
    rlwinm r8, r5, 2, 16, 29
    addi r5, r9, 0x1000
    fmuls f2, f2, f0
    lfsx f0, r7, r8
    rlwinm r6, r6, 2, 16, 29
    rlwinm r5, r5, 2, 16, 29
    fmuls f0, f2, f0
    stfs f0, 0x54(r29)
    lwz r7, lbl_8027703C(r13)
    lfs f2, 0x38(r29)
    lfsx f0, r7, r6
    fneg f0, f0
    fmuls f0, f2, f0
    stfs f0, 0x58(r29)
    lwz r6, lbl_8027703C(r13)
    lfs f3, 0x38(r29)
    lfsx f2, r6, r5
    lfsx f0, r6, r8
    fmuls f2, f3, f2
    fmuls f0, f2, f0
    stfs f0, 0x5c(r29)
    lwz r6, 0x1b0(r30)
    lwz r5, 0x24(r29)
    subf r5, r6, r5
    stw r5, 0x2c(r29)
    lwz r5, 0x28(r29)
    stw r5, 0x30(r29)
    lwz r5, 0x2c(r29)
    neg r5, r5
    stw r5, 0x30(r31)
    stw r0, 0x34(r31)
    stw r0, 0x38(r31)
    bl fn_8010C47C
    lwz r4, 0x58(r31)
    mr r3, r25
    lfs f0, lbl_8027AE74(r2)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    lwz r0, 0x12c(r30)
    rlwinm. r0, r0, 0, 9, 9
    bne lbl_8013C414
    lwz r3, 0x40(r30)
    lwz r0, 0x2f0(r3)
    cmpwi r0, 0x0
    bgt lbl_8013C414
    lwz r3, 0x128(r27)
    rlwinm. r0, r3, 0, 13, 13
    bne lbl_8013C414
    lwz r0, 0x128(r30)
    rlwinm. r0, r0, 0, 14, 15
    beq lbl_8013C490
    rlwinm. r0, r3, 0, 4, 4
    bne lbl_8013C490
lbl_8013C414:
    lwz r3, 0x110(r30)
    li r0, 0x0
    lfd f1, lbl_8027AE80(r2)
    lwz r3, 0x3c(r3)
    lwz r3, 0x4e0(r3)
    lfs f0, 0x50(r3)
    stfs f0, 0xe0(r29)
    lfs f0, 0x60(r3)
    stfs f0, 0xe4(r29)
    lfs f0, 0x70(r3)
    stfs f0, 0xe8(r29)
    lwz r3, 0x1b0(r30)
    lwz r4, lbl_8027703C(r13)
    neg r3, r3
    addi r3, r3, 0x2
    srawi r5, r3, 2
    rlwinm r3, r5, 2, 16, 29
    lfsx f0, r4, r3
    addi r3, r5, 0x1000
    rlwinm r3, r3, 2, 16, 29
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0xe0(r29)
    lwz r4, lbl_8027703C(r13)
    lfsx f0, r4, r3
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0xe8(r29)
    stw r0, 0xbc(r29)
    stw r0, 0xc0(r29)
    b lbl_8013D058
lbl_8013C490:
    stw r27, 0xbc(r29)
    li r0, 0x0
    stw r0, 0xc0(r29)
    b lbl_8013D058
lbl_8013C4A0:
    lwz r25, 0xbc(r29)
    li r27, 0x0
    lwz r26, 0x14(r29)
    li r5, 0x5
    lwz r3, 0x114(r25)
    li r6, -0x1
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lwz r4, 0x14(r29)
    lfs f0, 0xc(r3)
    lwz r4, 0x3c(r4)
    lfs f7, 0x1c(r3)
    lwz r4, 0xa8(r4)
    lfs f6, 0x2c(r3)
    addi r3, r1, 0x50
    lfs f5, 0x50(r4)
    lfs f4, 0x60(r4)
    lfs f3, 0x70(r4)
    fsubs f2, f5, f0
    fsubs f1, f4, f7
    stfs f0, 0x5c(r1)
    fsubs f0, f3, f6
    stfs f7, 0x60(r1)
    stfs f6, 0x64(r1)
    stfs f5, 0x44(r1)
    stfs f4, 0x48(r1)
    stfs f3, 0x4c(r1)
    stfs f2, 0x50(r1)
    stfs f1, 0x54(r1)
    stfs f0, 0x58(r1)
    bl fn_80042254
    lwz r0, 0x2c(r29)
    add r0, r3, r0
    addi r3, r1, 0x50
    slwi r0, r0, 16
    srawi r30, r0, 16
    bl fn_800421C4
    lwz r4, 0x30(r29)
    subfic r0, r3, 0x4000
    cmpwi r30, 0x38e
    subf r0, r4, r0
    slwi r0, r0, 16
    srawi r10, r0, 16
    ble lbl_8013C558
    li r30, 0x38e
    b lbl_8013C56C
lbl_8013C558:
    cmpwi r30, -0x38e
    bge lbl_8013C568
    li r30, -0x38e
    b lbl_8013C56C
lbl_8013C568:
    li r27, 0x1
lbl_8013C56C:
    cmpwi r10, 0x222
    ble lbl_8013C57C
    li r10, 0x222
    b lbl_8013C590
lbl_8013C57C:
    cmpwi r10, -0x222
    bge lbl_8013C58C
    li r10, -0x222
    b lbl_8013C590
lbl_8013C58C:
    addi r27, r27, 0x1
lbl_8013C590:
    lwz r0, 0x2c(r29)
    lis r7, 0x4330
    srawi r5, r30, 31
    xoris r8, r30, 0x8000
    subf r0, r30, r0
    xoris r6, r10, 0x8000
    stw r0, 0x2c(r29)
    srawi r3, r10, 31
    xor r4, r5, r30
    lfd f2, lbl_8027AEB8(r2)
    lwz r9, 0x30(r29)
    xor r0, r3, r10
    stw r8, 0xb4(r1)
    subf r4, r5, r4
    add r5, r9, r10
    subf r0, r3, r0
    stw r5, 0x30(r29)
    cmpw r4, r0
    lfs f3, lbl_8027AE70(r2)
    lwz r0, 0x2c(r29)
    stw r7, 0xb0(r1)
    neg r0, r0
    stw r0, 0x30(r31)
    lfd f0, 0xb0(r1)
    lwz r3, 0x3c(r26)
    fsubs f1, f0, f2
    stw r6, 0xac(r1)
    lfs f0, 0x38(r3)
    stw r7, 0xa8(r1)
    fnmsubs f1, f3, f1, f0
    lfd f0, 0xa8(r1)
    stfs f1, 0x38(r3)
    fsubs f1, f0, f2
    lwz r3, 0x3c(r26)
    lfs f0, 0xe8(r3)
    fnmsubs f0, f3, f1, f0
    stfs f0, 0xe8(r3)
    lwz r3, 0x3c(r26)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x4
    stw r0, 0x0(r3)
    lwz r3, 0x3c(r26)
    lwz r0, 0xb4(r3)
    ori r0, r0, 0x4
    stw r0, 0xb4(r3)
    ble lbl_8013C66C
    stw r8, 0xb4(r1)
    lfs f1, lbl_8027AE88(r2)
    stw r7, 0xb0(r1)
    lfd f0, 0xb0(r1)
    fsubs f0, f0, f2
    fmuls f0, f1, f0
    fabs f0, f0
    frsp f2, f0
    b lbl_8013C68C
lbl_8013C66C:
    stw r6, 0xb4(r1)
    lfs f1, lbl_8027AE88(r2)
    stw r7, 0xb0(r1)
    lfd f0, 0xb0(r1)
    fsubs f0, f0, f2
    fmuls f0, f1, f0
    fabs f0, f0
    frsp f2, f0
lbl_8013C68C:
    lfs f1, 0x38(r29)
    lfs f0, lbl_8027AE8C(r2)
    lwz r4, 0x2c(r29)
    fdivs f0, f1, f0
    lwz r3, 0x30(r29)
    addi r0, r4, 0x2
    lwz r4, lbl_8027703C(r13)
    srawi r6, r0, 2
    addi r0, r3, 0x2
    srawi r3, r0, 2
    rlwinm r0, r6, 2, 16, 29
    fnmsubs f2, f0, f2, f1
    lfsx f1, r4, r0
    rlwinm r5, r3, 2, 16, 29
    addi r3, r3, 0x1000
    lfsx f0, r4, r5
    addi r0, r6, 0x1000
    fmuls f1, f2, f1
    rlwinm r3, r3, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    fmuls f0, f1, f0
    stfs f0, 0x54(r29)
    lwz r4, lbl_8027703C(r13)
    lfsx f0, r4, r3
    fneg f0, f0
    fmuls f0, f2, f0
    stfs f0, 0x58(r29)
    lwz r3, lbl_8027703C(r13)
    lfsx f1, r3, r0
    lfsx f0, r3, r5
    fmuls f1, f2, f1
    fmuls f0, f1, f0
    stfs f0, 0x5c(r29)
    lwz r3, 0xc0(r29)
    addi r0, r3, 0x1
    cmpwi r0, 0x3c
    stw r0, 0xc0(r29)
    blt lbl_8013C72C
    li r0, 0xb
    stw r0, 0xb8(r31)
lbl_8013C72C:
    cmpwi r27, 0x2
    bne lbl_8013C73C
    li r0, 0xb
    stw r0, 0xb8(r31)
lbl_8013C73C:
    lwz r3, 0x128(r25)
    rlwinm. r0, r3, 0, 13, 13
    bne lbl_8013C770
    rlwinm. r0, r3, 0, 14, 15
    beq lbl_8013C758
    rlwinm. r0, r3, 0, 4, 4
    beq lbl_8013C770
lbl_8013C758:
    lwz r0, 0x0(r25)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_8013C770
    lwz r0, 0x2f0(r25)
    cmpwi r0, 0x0
    ble lbl_8013C7A0
lbl_8013C770:
    lfs f31, 0x64(r1)
    li r3, 0x0
    bl fn_80062090
    lfd f2, lbl_8027AE90(r2)
    li r0, 0x14
    lfs f0, 0x5c(r1)
    fsub f1, f1, f2
    stfs f0, 0xe0(r29)
    frsp f1, f1
    stfs f1, 0xe4(r29)
    stfs f31, 0xe8(r29)
    stw r0, 0xb8(r31)
lbl_8013C7A0:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x221c(r3)
    lwz r0, 0x14(r3)
    cmpwi r0, 0x0
    bne lbl_8013C7C0
    li r0, 0xf
    stw r0, 0xb8(r31)
lbl_8013C7C0:
    mr r3, r29
    bl fn_8010C448
    b lbl_8013D058
lbl_8013C7CC:
    lwz r3, 0xc0(r29)
    lwz r25, 0xbc(r29)
    cmpwi r3, 0x3
    lwz r26, 0x14(r29)
    blt lbl_8013CA68
    lwz r3, 0x114(r25)
    li r5, 0x5
    li r6, -0x1
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lwz r4, 0x14(r29)
    lfs f0, 0xc(r3)
    lwz r4, 0x3c(r4)
    lfs f7, 0x1c(r3)
    lwz r4, 0xa8(r4)
    lfs f6, 0x2c(r3)
    addi r3, r1, 0x2c
    lfs f5, 0x50(r4)
    lfs f4, 0x60(r4)
    lfs f3, 0x70(r4)
    fsubs f2, f5, f0
    fsubs f1, f4, f7
    stfs f0, 0x38(r1)
    fsubs f0, f3, f6
    stfs f7, 0x3c(r1)
    stfs f6, 0x40(r1)
    stfs f5, 0x20(r1)
    stfs f4, 0x24(r1)
    stfs f3, 0x28(r1)
    stfs f2, 0x2c(r1)
    stfs f1, 0x30(r1)
    stfs f0, 0x34(r1)
    bl fn_80042254
    lwz r0, 0x2c(r29)
    add r0, r3, r0
    addi r3, r1, 0x2c
    slwi r0, r0, 16
    srawi r30, r0, 16
    bl fn_800421C4
    lwz r4, 0x30(r29)
    subfic r0, r3, 0x4000
    cmpwi r30, 0xe38
    subf r0, r4, r0
    slwi r0, r0, 16
    srawi r10, r0, 16
    bgt lbl_8013C89C
    cmpwi r30, -0xe38
    blt lbl_8013C89C
    cmpwi r10, 0xaaa
    bgt lbl_8013C89C
    cmpwi r10, -0xaaa
    bge lbl_8013C8A4
lbl_8013C89C:
    li r0, 0xf
    stw r0, 0xb8(r31)
lbl_8013C8A4:
    cmpwi r30, 0x38e
    ble lbl_8013C8B4
    li r30, 0x38e
    b lbl_8013C8C0
lbl_8013C8B4:
    cmpwi r30, -0x38e
    bge lbl_8013C8C0
    li r30, -0x38e
lbl_8013C8C0:
    cmpwi r10, 0x222
    ble lbl_8013C8D0
    li r10, 0x222
    b lbl_8013C8DC
lbl_8013C8D0:
    cmpwi r10, -0x222
    bge lbl_8013C8DC
    li r10, -0x222
lbl_8013C8DC:
    lwz r0, 0x2c(r29)
    lis r7, 0x4330
    srawi r5, r30, 31
    xoris r8, r30, 0x8000
    subf r0, r30, r0
    xoris r6, r10, 0x8000
    stw r0, 0x2c(r29)
    srawi r3, r10, 31
    xor r4, r5, r30
    lfd f2, lbl_8027AEB8(r2)
    lwz r9, 0x30(r29)
    xor r0, r3, r10
    stw r8, 0xb4(r1)
    subf r4, r5, r4
    add r5, r9, r10
    subf r0, r3, r0
    stw r5, 0x30(r29)
    cmpw r4, r0
    lfs f3, lbl_8027AE70(r2)
    lwz r0, 0x2c(r29)
    stw r7, 0xb0(r1)
    neg r0, r0
    stw r0, 0x30(r31)
    lfd f0, 0xb0(r1)
    lwz r3, 0x3c(r26)
    fsubs f1, f0, f2
    stw r6, 0xac(r1)
    lfs f0, 0x38(r3)
    stw r7, 0xa8(r1)
    fnmsubs f1, f3, f1, f0
    lfd f0, 0xa8(r1)
    stfs f1, 0x38(r3)
    fsubs f1, f0, f2
    lwz r3, 0x3c(r26)
    lfs f0, 0xe8(r3)
    fnmsubs f0, f3, f1, f0
    stfs f0, 0xe8(r3)
    lwz r3, 0x3c(r26)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x4
    stw r0, 0x0(r3)
    lwz r3, 0x3c(r26)
    lwz r0, 0xb4(r3)
    ori r0, r0, 0x4
    stw r0, 0xb4(r3)
    ble lbl_8013C9B8
    stw r8, 0xb4(r1)
    lfs f1, lbl_8027AE88(r2)
    stw r7, 0xb0(r1)
    lfd f0, 0xb0(r1)
    fsubs f0, f0, f2
    fmuls f0, f1, f0
    fabs f0, f0
    frsp f2, f0
    b lbl_8013C9D8
lbl_8013C9B8:
    stw r6, 0xb4(r1)
    lfs f1, lbl_8027AE88(r2)
    stw r7, 0xb0(r1)
    lfd f0, 0xb0(r1)
    fsubs f0, f0, f2
    fmuls f0, f1, f0
    fabs f0, f0
    frsp f2, f0
lbl_8013C9D8:
    lfs f1, 0x38(r29)
    li r0, 0x0
    lfs f0, lbl_8027AE8C(r2)
    lwz r4, 0x2c(r29)
    fdivs f0, f1, f0
    lwz r3, 0x30(r29)
    addi r4, r4, 0x2
    lwz r5, lbl_8027703C(r13)
    srawi r7, r4, 2
    addi r3, r3, 0x2
    srawi r4, r3, 2
    rlwinm r3, r7, 2, 16, 29
    fnmsubs f2, f0, f2, f1
    lfsx f1, r5, r3
    rlwinm r6, r4, 2, 16, 29
    addi r4, r4, 0x1000
    lfsx f0, r5, r6
    addi r3, r7, 0x1000
    fmuls f1, f2, f1
    rlwinm r4, r4, 2, 16, 29
    rlwinm r3, r3, 2, 16, 29
    fmuls f0, f1, f0
    stfs f0, 0x54(r29)
    lwz r5, lbl_8027703C(r13)
    lfsx f0, r5, r4
    fneg f0, f0
    fmuls f0, f2, f0
    stfs f0, 0x58(r29)
    lwz r4, lbl_8027703C(r13)
    lfsx f1, r4, r3
    lfsx f0, r4, r6
    fmuls f1, f2, f1
    fmuls f0, f1, f0
    stfs f0, 0x5c(r29)
    stw r0, 0xc0(r29)
    b lbl_8013CA70
lbl_8013CA68:
    addi r0, r3, 0x1
    stw r0, 0xc0(r29)
lbl_8013CA70:
    lwz r3, 0x128(r25)
    rlwinm. r0, r3, 0, 13, 13
    bne lbl_8013CAA4
    rlwinm. r0, r3, 0, 14, 15
    beq lbl_8013CA8C
    rlwinm. r0, r3, 0, 4, 4
    beq lbl_8013CAA4
lbl_8013CA8C:
    lwz r0, 0x0(r25)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_8013CAA4
    lwz r0, 0x2f0(r25)
    cmpwi r0, 0x0
    ble lbl_8013CAFC
lbl_8013CAA4:
    lwz r3, 0x114(r25)
    li r5, 0x5
    li r6, -0x1
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lfs f1, 0xc(r3)
    lfs f0, 0x1c(r3)
    lfs f31, 0x2c(r3)
    li r3, 0x0
    stfs f1, 0x38(r1)
    stfs f0, 0x3c(r1)
    stfs f31, 0x40(r1)
    bl fn_80062090
    lfd f2, lbl_8027AE90(r2)
    li r0, 0x14
    lfs f0, 0x38(r1)
    fsub f1, f1, f2
    stfs f0, 0xe0(r29)
    frsp f1, f1
    stfs f1, 0xe4(r29)
    stfs f31, 0xe8(r29)
    stw r0, 0xb8(r31)
lbl_8013CAFC:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x221c(r3)
    lwz r0, 0x14(r3)
    cmpwi r0, 0x0
    bne lbl_8013CB1C
    li r0, 0xf
    stw r0, 0xb8(r31)
lbl_8013CB1C:
    mr r3, r29
    bl fn_8010C448
    b lbl_8013D058
lbl_8013CB28:
    mr r3, r29
    bl fn_8010C448
    b lbl_8013D058
lbl_8013CB34:
    lwz r25, 0x14(r29)
    addi r3, r1, 0x14
    lfs f2, 0xe0(r29)
    li r26, 0x0
    stfs f2, 0x14(r1)
    lfs f1, 0xe4(r29)
    stfs f1, 0x18(r1)
    lfs f5, 0xe8(r29)
    stfs f5, 0x1c(r1)
    lwz r4, 0x3c(r25)
    lwz r4, 0xa8(r4)
    lfs f0, 0x50(r4)
    lfs f4, 0x60(r4)
    lfs f3, 0x70(r4)
    fsubs f2, f0, f2
    fsubs f1, f4, f1
    stfs f0, 0x8(r1)
    fsubs f0, f3, f5
    stfs f4, 0xc(r1)
    stfs f3, 0x10(r1)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl fn_80042254
    lwz r0, 0x2c(r29)
    add r0, r3, r0
    addi r3, r1, 0x14
    slwi r0, r0, 16
    srawi r27, r0, 16
    bl fn_800421C4
    lwz r4, 0x30(r29)
    subfic r0, r3, 0x4000
    cmpwi r27, 0x38e
    subf r0, r4, r0
    slwi r0, r0, 16
    srawi r10, r0, 16
    ble lbl_8013CBD0
    li r27, 0x38e
    b lbl_8013CBE4
lbl_8013CBD0:
    cmpwi r27, -0x38e
    bge lbl_8013CBE0
    li r27, -0x38e
    b lbl_8013CBE4
lbl_8013CBE0:
    li r26, 0x1
lbl_8013CBE4:
    cmpwi r10, 0x222
    ble lbl_8013CBF4
    li r10, 0x222
    b lbl_8013CC08
lbl_8013CBF4:
    cmpwi r10, -0x222
    bge lbl_8013CC04
    li r10, -0x222
    b lbl_8013CC08
lbl_8013CC04:
    addi r26, r26, 0x1
lbl_8013CC08:
    lwz r0, 0x2c(r29)
    lis r7, 0x4330
    srawi r5, r27, 31
    xoris r8, r27, 0x8000
    subf r0, r27, r0
    xoris r6, r10, 0x8000
    stw r0, 0x2c(r29)
    srawi r3, r10, 31
    xor r4, r5, r27
    lfd f2, lbl_8027AEB8(r2)
    lwz r9, 0x30(r29)
    xor r0, r3, r10
    stw r8, 0xb4(r1)
    subf r4, r5, r4
    add r5, r9, r10
    subf r0, r3, r0
    stw r5, 0x30(r29)
    cmpw r4, r0
    lfs f3, lbl_8027AE70(r2)
    lwz r0, 0x2c(r29)
    stw r7, 0xb0(r1)
    neg r0, r0
    stw r0, 0x30(r31)
    lfd f0, 0xb0(r1)
    lwz r3, 0x3c(r25)
    fsubs f1, f0, f2
    stw r6, 0xac(r1)
    lfs f0, 0x38(r3)
    stw r7, 0xa8(r1)
    fnmsubs f1, f3, f1, f0
    lfd f0, 0xa8(r1)
    stfs f1, 0x38(r3)
    fsubs f1, f0, f2
    lwz r3, 0x3c(r25)
    lfs f0, 0xe8(r3)
    fnmsubs f0, f3, f1, f0
    stfs f0, 0xe8(r3)
    lwz r3, 0x3c(r25)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x4
    stw r0, 0x0(r3)
    lwz r3, 0x3c(r25)
    lwz r0, 0xb4(r3)
    ori r0, r0, 0x4
    stw r0, 0xb4(r3)
    ble lbl_8013CCE4
    stw r8, 0xb4(r1)
    lfs f1, lbl_8027AE88(r2)
    stw r7, 0xb0(r1)
    lfd f0, 0xb0(r1)
    fsubs f0, f0, f2
    fmuls f0, f1, f0
    fabs f0, f0
    frsp f2, f0
    b lbl_8013CD04
lbl_8013CCE4:
    stw r6, 0xb4(r1)
    lfs f1, lbl_8027AE88(r2)
    stw r7, 0xb0(r1)
    lfd f0, 0xb0(r1)
    fsubs f0, f0, f2
    fmuls f0, f1, f0
    fabs f0, f0
    frsp f2, f0
lbl_8013CD04:
    lfs f1, 0x38(r29)
    cmpwi r26, 0x2
    lfs f0, lbl_8027AE8C(r2)
    lwz r4, 0x2c(r29)
    fdivs f0, f1, f0
    lwz r3, 0x30(r29)
    addi r0, r4, 0x2
    lwz r4, lbl_8027703C(r13)
    srawi r6, r0, 2
    addi r0, r3, 0x2
    srawi r3, r0, 2
    rlwinm r0, r6, 2, 16, 29
    fnmsubs f2, f0, f2, f1
    lfsx f1, r4, r0
    rlwinm r5, r3, 2, 16, 29
    addi r3, r3, 0x1000
    lfsx f0, r4, r5
    addi r0, r6, 0x1000
    fmuls f1, f2, f1
    rlwinm r3, r3, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    fmuls f0, f1, f0
    stfs f0, 0x54(r29)
    lwz r4, lbl_8027703C(r13)
    lfsx f0, r4, r3
    fneg f0, f0
    fmuls f0, f2, f0
    stfs f0, 0x58(r29)
    lwz r3, lbl_8027703C(r13)
    lfsx f1, r3, r0
    lfsx f0, r3, r5
    fmuls f1, f2, f1
    fmuls f0, f1, f0
    stfs f0, 0x5c(r29)
    bne lbl_8013CD98
    li r0, 0xf
    stw r0, 0xb8(r31)
lbl_8013CD98:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x221c(r3)
    lwz r0, 0x14(r3)
    cmpwi r0, 0x0
    bne lbl_8013CDB8
    li r0, 0xf
    stw r0, 0xb8(r31)
lbl_8013CDB8:
    mr r3, r29
    bl fn_8010C448
    b lbl_8013D058
lbl_8013CDC4:
    lwz r0, 0x10(r31)
    lwz r25, 0x14(r29)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_8013CDFC
    li r4, 0x0
    bl fn_8010BF54
    li r3, 0x300
    li r4, 0x20e
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    lfs f31, 0x38(r29)
    b lbl_8013CE08
lbl_8013CDFC:
    lfs f1, lbl_8027AE98(r2)
    lfs f0, 0x38(r29)
    fmuls f31, f1, f0
lbl_8013CE08:
    lfs f1, lbl_8027AE74(r2)
    lfs f0, lbl_8027AE9C(r2)
    stfs f1, 0x84(r29)
    fmuls f0, f0, f31
    stfs f1, 0x88(r29)
    stfs f1, 0x8c(r29)
    stfs f0, 0x90(r29)
    bl HSD_Rand
    rlwinm r3, r3, 14, 2, 17
    lis r0, 0x4330
    srawi r3, r3, 16
    stw r0, 0xb0(r1)
    addze r3, r3
    lfd f2, lbl_8027AEB8(r2)
    subi r4, r3, 0x2000
    lfs f3, lbl_8027AE70(r2)
    xoris r0, r4, 0x8000
    lwz r3, 0x3c(r25)
    stw r0, 0xb4(r1)
    lfs f0, lbl_8027AEA0(r2)
    lfd f1, 0xb0(r1)
    fsubs f1, f1, f2
    fmuls f1, f3, f1
    stfs f1, 0x38(r3)
    lwz r3, 0x3c(r25)
    stfs f0, 0x1a4(r3)
    lwz r3, 0x3c(r25)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x4
    stw r0, 0x0(r3)
    lwz r3, 0x3c(r25)
    lwz r0, 0x168(r3)
    ori r0, r0, 0x4
    stw r0, 0x168(r3)
    lwz r0, 0x2c(r29)
    add r0, r0, r4
    stw r0, 0x2c(r29)
    lwz r0, 0x2c(r29)
    neg r0, r0
    stw r0, 0x30(r31)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xac(r1)
    lfd f1, lbl_8027AEB8(r2)
    stw r0, 0xa8(r1)
    lwz r3, 0x2c(r29)
    lfd f0, 0xa8(r1)
    lfs f3, lbl_8027AEA4(r2)
    addi r0, r3, 0x2
    fsubs f0, f0, f1
    srawi r3, r0, 2
    addi r0, r3, 0x1000
    lfs f1, lbl_8027AEA8(r2)
    lwz r4, lbl_8027703C(r13)
    rlwinm r3, r3, 2, 16, 29
    fmuls f2, f3, f0
    lfsx f0, r4, r3
    rlwinm r0, r0, 2, 16, 29
    fmuls f0, f31, f0
    fdivs f1, f2, f1
    stfs f0, 0x54(r29)
    lwz r3, lbl_8027703C(r13)
    lfsx f0, r3, r0
    fmuls f0, f31, f0
    fadds f1, f3, f1
    stfs f0, 0x5c(r29)
    lfs f0, 0x54(r29)
    fmuls f0, f0, f1
    stfs f0, 0x54(r29)
    lfs f0, 0x5c(r29)
    fmuls f0, f0, f1
    stfs f0, 0x5c(r29)
    lfs f0, 0x54(r29)
    fneg f0, f0
    stfs f0, 0x54(r29)
    lfs f0, 0x5c(r29)
    fneg f0, f0
    stfs f0, 0x5c(r29)
    bl HSD_Rand
    clrlwi r0, r3, 16
    lis r3, 0x4330
    mulli r4, r0, 0x14
    stw r3, 0xb8(r1)
    lfd f1, lbl_8027AEB8(r2)
    li r0, 0x29
    lfs f2, lbl_8027AEAC(r2)
    srawi r4, r4, 16
    addze r4, r4
    stw r3, 0xc8(r1)
    addi r3, r4, 0x28
    lfs f3, lbl_8027AE70(r2)
    neg r3, r3
    xoris r3, r3, 0x8000
    stw r3, 0xbc(r1)
    lfd f0, 0xb8(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0xc0(r1)
    lwz r3, 0xc4(r1)
    xoris r3, r3, 0x8000
    stw r3, 0xcc(r1)
    lfd f0, 0xc8(r1)
    fsubs f0, f0, f1
    fmuls f0, f3, f0
    stfs f0, 0x64(r29)
    stw r0, 0xb8(r31)
lbl_8013CFB8:
    lwz r25, 0x14(r29)
    mr r3, r29
    bl fn_8010C084
    lwz r4, 0x3c(r25)
    mr r3, r31
    lfs f0, 0x64(r29)
    lfs f1, 0x254(r4)
    fadds f0, f1, f0
    stfs f0, 0x254(r4)
    lwz r4, 0x3c(r25)
    lwz r0, 0x21c(r4)
    ori r0, r0, 0x4
    stw r0, 0x21c(r4)
    bl fn_80107314
    lfs f1, lbl_8027AE74(r2)
    li r3, 0x4
    li r4, 0x1
    bl fn_801080FC
    lfs f1, lbl_8027AE78(r2)
    li r3, 0x0
    li r4, 0x2
    bl fn_801080FC
    b lbl_8013D058
lbl_8013D014:
    lfs f1, lbl_8027AEB0(r2)
    mr r3, r29
    li r4, 0x1
    bl fn_8010C47C
    b lbl_8013D058
lbl_8013D028:
    lwz r3, 0xc0(r31)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r31)
    bgt lbl_8013D058
    lwz r0, 0xbc(r31)
    stw r0, 0xb8(r31)
    b lbl_8013D058
lbl_8013D044:
    li r0, 0xf1
    stw r0, 0xb8(r31)
lbl_8013D04C:
    li r0, -0x1
    li r28, 0x1
    stw r0, 0xb8(r31)
lbl_8013D058:
    mr r3, r28
    psq_l f31, 0xf8(r1), 0, 0
    lfd f31, 0xf0(r1)
    lmw r25, 0xd4(r1)
    lwz r0, 0x104(r1)
    mtlr r0
    addi r1, r1, 0x100
    blr
}

asm void fn_8013D078() {
    nofralloc
    stwu r1, -0x100(r1)
    mflr r0
    stw r0, 0x104(r1)
    stfd f31, 0xf0(r1)
    psq_st f31, 0xf8(r1), 0, 0
    stmw r25, 0xd4(r1)
    mr r31, r3
    li r28, 0x0
    lwz r0, 0xb8(r3)
    addi r29, r31, 0xc4
    cmpwi r0, 0x29
    beq lbl_8013E028
    bge lbl_8013D0F4
    cmpwi r0, 0xf
    beq lbl_8013DB4C
    bge lbl_8013D0DC
    cmpwi r0, 0xa
    beq lbl_8013D47C
    bge lbl_8013D0D0
    cmpwi r0, 0x0
    beq lbl_8013D130
    b lbl_8013E0C8
lbl_8013D0D0:
    cmpwi r0, 0xc
    bge lbl_8013E0C8
    b lbl_8013D7CC
lbl_8013D0DC:
    cmpwi r0, 0x14
    beq lbl_8013DB80
    blt lbl_8013E0C8
    cmpwi r0, 0x28
    bge lbl_8013DE34
    b lbl_8013E0C8
lbl_8013D0F4:
    cmpwi r0, 0xee
    beq lbl_8013E0C8
    bge lbl_8013D118
    cmpwi r0, 0x3c
    beq lbl_8013E084
    bge lbl_8013E0C8
    cmpwi r0, 0x32
    beq lbl_8013E0C8
    b lbl_8013E0C8
lbl_8013D118:
    cmpwi r0, 0xf1
    beq lbl_8013E0BC
    bge lbl_8013E0C8
    cmpwi r0, 0xf0
    bge lbl_8013E0B4
    b lbl_8013E098
lbl_8013D130:
    lwz r30, 0x4(r29)
    lwz r26, 0x14(r29)
    lwz r3, 0x114(r30)
    lwz r27, 0x40(r30)
    lwz r4, 0x3c(r3)
    lha r5, 0x1c(r29)
    lha r6, 0x1e(r29)
    bl fn_80114B0C
    mr r0, r3
    addi r3, r1, 0x74
    mr r25, r0
    bl PSMTXIdentity
    lwz r0, 0x28(r29)
    lis r4, 0x4330
    stw r4, 0xa8(r1)
    addi r3, r1, 0x74
    subfic r0, r0, 0x4000
    lwz r6, 0x1b0(r30)
    xoris r0, r0, 0x8000
    stw r4, 0xb0(r1)
    lwz r5, 0x24(r29)
    stw r0, 0xac(r1)
    subf r0, r6, r5
    lfd f3, lbl_8027AEB8(r2)
    lfd f0, 0xa8(r1)
    xoris r0, r0, 0x8000
    stw r0, 0xb4(r1)
    fsubs f0, f0, f3
    lfs f4, lbl_8027AE70(r2)
    lfd f1, 0xb0(r1)
    lwz r4, 0x3c(r26)
    fmuls f2, f4, f0
    lfs f0, lbl_8027AE74(r2)
    fsubs f1, f1, f3
    stfs f2, 0xe8(r4)
    fmuls f1, f4, f1
    lwz r4, 0x3c(r26)
    stfs f1, 0x38(r4)
    lwz r4, 0x3c(r26)
    stfs f0, 0x1a4(r4)
    lwz r4, 0x3c(r26)
    lwz r0, 0xb4(r4)
    ori r0, r0, 0x4
    stw r0, 0xb4(r4)
    lwz r4, 0x3c(r26)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x4
    stw r0, 0x0(r4)
    lwz r4, 0x3c(r26)
    lwz r0, 0x168(r4)
    ori r0, r0, 0x4
    stw r0, 0x168(r4)
    lwz r4, 0x1b0(r30)
    lwz r0, 0x24(r29)
    lfs f8, 0x1c(r25)
    subf r4, r4, r0
    lwz r6, lbl_8027703C(r13)
    addi r0, r4, 0x2
    lfs f0, 0x70(r29)
    srawi r5, r0, 2
    lfs f4, 0x74(r29)
    rlwinm r0, r5, 2, 16, 29
    lfs f9, 0xc(r25)
    lfsx f1, r6, r0
    addi r4, r5, 0x1000
    rlwinm r0, r4, 2, 16, 29
    lfs f6, 0x6c(r29)
    fmuls f3, f4, f1
    lfsx f5, r6, r0
    fadds f2, f8, f0
    lfs f7, 0x2c(r25)
    fneg f1, f1
    stfs f8, 0x6c(r1)
    fmuls f0, f4, f5
    stfs f9, 0x68(r1)
    fmadds f3, f6, f5, f3
    stfs f7, 0x70(r1)
    fmadds f0, f6, f1, f0
    fadds f1, f9, f3
    stfs f2, 0x6c(r1)
    fadds f0, f7, f0
    stfs f1, 0x3c(r29)
    stfs f2, 0x40(r29)
    stfs f0, 0x44(r29)
    lwz r4, 0x3c(r26)
    stfs f1, 0x68(r1)
    addi r4, r4, 0x74
    stfs f0, 0x70(r1)
    bl PSMTXCopy
    lwz r6, 0x3c(r26)
    li r0, 0x0
    lfs f1, lbl_8027AE78(r2)
    mr r3, r29
    lwz r5, 0x0(r6)
    li r4, 0x1
    ori r5, r5, 0x20
    stw r5, 0x0(r6)
    lwz r7, 0x1b0(r30)
    lwz r6, 0x24(r29)
    lwz r5, 0x28(r29)
    subf r6, r7, r6
    lwz r7, lbl_8027703C(r13)
    addi r6, r6, 0x2
    addi r5, r5, 0x2
    srawi r9, r6, 2
    lfs f2, 0x38(r29)
    rlwinm r6, r9, 2, 16, 29
    srawi r5, r5, 2
    lfsx f0, r7, r6
    addi r6, r5, 0x1000
    rlwinm r8, r5, 2, 16, 29
    addi r5, r9, 0x1000
    fmuls f2, f2, f0
    lfsx f0, r7, r8
    rlwinm r6, r6, 2, 16, 29
    rlwinm r5, r5, 2, 16, 29
    fmuls f0, f2, f0
    stfs f0, 0x54(r29)
    lwz r7, lbl_8027703C(r13)
    lfs f2, 0x38(r29)
    lfsx f0, r7, r6
    fneg f0, f0
    fmuls f0, f2, f0
    stfs f0, 0x58(r29)
    lwz r6, lbl_8027703C(r13)
    lfs f3, 0x38(r29)
    lfsx f2, r6, r5
    lfsx f0, r6, r8
    fmuls f2, f3, f2
    fmuls f0, f2, f0
    stfs f0, 0x5c(r29)
    lwz r6, 0x1b0(r30)
    lwz r5, 0x24(r29)
    subf r5, r6, r5
    stw r5, 0x2c(r29)
    lwz r5, 0x28(r29)
    stw r5, 0x30(r29)
    lwz r5, 0x2c(r29)
    neg r5, r5
    stw r5, 0x30(r31)
    stw r0, 0x34(r31)
    stw r0, 0x38(r31)
    bl fn_8010C47C
    lwz r4, 0x58(r31)
    mr r3, r25
    lfs f0, lbl_8027AE74(r2)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    lfs f0, lbl_8027AEC0(r2)
    stfs f0, 0x64(r29)
    lwz r0, 0x12c(r30)
    rlwinm. r0, r0, 0, 9, 9
    bne lbl_8013D3F0
    lwz r3, 0x40(r30)
    lwz r0, 0x2f0(r3)
    cmpwi r0, 0x0
    bgt lbl_8013D3F0
    lwz r3, 0x128(r27)
    rlwinm. r0, r3, 0, 13, 13
    bne lbl_8013D3F0
    lwz r0, 0x128(r30)
    rlwinm. r0, r0, 0, 14, 15
    beq lbl_8013D46C
    rlwinm. r0, r3, 0, 4, 4
    bne lbl_8013D46C
lbl_8013D3F0:
    lwz r3, 0x110(r30)
    li r0, 0x0
    lfd f1, lbl_8027AE80(r2)
    lwz r3, 0x3c(r3)
    lwz r3, 0x4e0(r3)
    lfs f0, 0x50(r3)
    stfs f0, 0xe0(r29)
    lfs f0, 0x60(r3)
    stfs f0, 0xe4(r29)
    lfs f0, 0x70(r3)
    stfs f0, 0xe8(r29)
    lwz r3, 0x1b0(r30)
    lwz r4, lbl_8027703C(r13)
    neg r3, r3
    addi r3, r3, 0x2
    srawi r5, r3, 2
    rlwinm r3, r5, 2, 16, 29
    lfsx f0, r4, r3
    addi r3, r5, 0x1000
    rlwinm r3, r3, 2, 16, 29
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0xe0(r29)
    lwz r4, lbl_8027703C(r13)
    lfsx f0, r4, r3
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0xe8(r29)
    stw r0, 0xbc(r29)
    stw r0, 0xc0(r29)
    b lbl_8013E0C8
lbl_8013D46C:
    stw r27, 0xbc(r29)
    li r0, 0x0
    stw r0, 0xc0(r29)
    b lbl_8013E0C8
lbl_8013D47C:
    lwz r25, 0xbc(r29)
    li r27, 0x0
    lwz r26, 0x14(r29)
    li r5, 0x5
    lwz r3, 0x114(r25)
    li r6, -0x1
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lwz r4, 0x14(r29)
    lfs f0, 0xc(r3)
    lwz r4, 0x3c(r4)
    lfs f7, 0x1c(r3)
    lwz r4, 0xa8(r4)
    lfs f6, 0x2c(r3)
    addi r3, r1, 0x50
    lfs f5, 0x50(r4)
    lfs f4, 0x60(r4)
    lfs f3, 0x70(r4)
    fsubs f2, f5, f0
    fsubs f1, f4, f7
    stfs f0, 0x5c(r1)
    fsubs f0, f3, f6
    stfs f7, 0x60(r1)
    stfs f6, 0x64(r1)
    stfs f5, 0x44(r1)
    stfs f4, 0x48(r1)
    stfs f3, 0x4c(r1)
    stfs f2, 0x50(r1)
    stfs f1, 0x54(r1)
    stfs f0, 0x58(r1)
    bl fn_80042254
    lwz r0, 0x2c(r29)
    add r0, r3, r0
    addi r3, r1, 0x50
    slwi r0, r0, 16
    srawi r30, r0, 16
    bl fn_800421C4
    lwz r4, 0x30(r29)
    subfic r0, r3, 0x4000
    cmpwi r30, 0x38e
    subf r0, r4, r0
    slwi r0, r0, 16
    srawi r10, r0, 16
    ble lbl_8013D534
    li r30, 0x38e
    b lbl_8013D548
lbl_8013D534:
    cmpwi r30, -0x38e
    bge lbl_8013D544
    li r30, -0x38e
    b lbl_8013D548
lbl_8013D544:
    li r27, 0x1
lbl_8013D548:
    cmpwi r10, 0x222
    ble lbl_8013D558
    li r10, 0x222
    b lbl_8013D56C
lbl_8013D558:
    cmpwi r10, -0x222
    bge lbl_8013D568
    li r10, -0x222
    b lbl_8013D56C
lbl_8013D568:
    addi r27, r27, 0x1
lbl_8013D56C:
    lwz r0, 0x2c(r29)
    lis r7, 0x4330
    srawi r5, r30, 31
    xoris r8, r30, 0x8000
    subf r0, r30, r0
    xoris r6, r10, 0x8000
    stw r0, 0x2c(r29)
    srawi r3, r10, 31
    xor r4, r5, r30
    lfd f2, lbl_8027AEB8(r2)
    lwz r9, 0x30(r29)
    xor r0, r3, r10
    stw r8, 0xb4(r1)
    subf r4, r5, r4
    add r5, r9, r10
    subf r0, r3, r0
    stw r5, 0x30(r29)
    cmpw r4, r0
    lfs f3, lbl_8027AE70(r2)
    lwz r0, 0x2c(r29)
    stw r7, 0xb0(r1)
    neg r0, r0
    stw r0, 0x30(r31)
    lfd f0, 0xb0(r1)
    lwz r3, 0x3c(r26)
    fsubs f1, f0, f2
    stw r6, 0xac(r1)
    lfs f0, 0x38(r3)
    stw r7, 0xa8(r1)
    fnmsubs f1, f3, f1, f0
    lfd f0, 0xa8(r1)
    stfs f1, 0x38(r3)
    fsubs f1, f0, f2
    lwz r3, 0x3c(r26)
    lfs f0, 0xe8(r3)
    fnmsubs f0, f3, f1, f0
    stfs f0, 0xe8(r3)
    lwz r3, 0x3c(r26)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x4
    stw r0, 0x0(r3)
    lwz r3, 0x3c(r26)
    lwz r0, 0xb4(r3)
    ori r0, r0, 0x4
    stw r0, 0xb4(r3)
    ble lbl_8013D648
    stw r8, 0xb4(r1)
    lfs f1, lbl_8027AE88(r2)
    stw r7, 0xb0(r1)
    lfd f0, 0xb0(r1)
    fsubs f0, f0, f2
    fmuls f0, f1, f0
    fabs f0, f0
    frsp f2, f0
    b lbl_8013D668
lbl_8013D648:
    stw r6, 0xb4(r1)
    lfs f1, lbl_8027AE88(r2)
    stw r7, 0xb0(r1)
    lfd f0, 0xb0(r1)
    fsubs f0, f0, f2
    fmuls f0, f1, f0
    fabs f0, f0
    frsp f2, f0
lbl_8013D668:
    lfs f1, 0x38(r29)
    lfs f0, lbl_8027AE8C(r2)
    lwz r4, 0x2c(r29)
    fdivs f0, f1, f0
    lwz r3, 0x30(r29)
    addi r0, r4, 0x2
    lwz r4, lbl_8027703C(r13)
    srawi r6, r0, 2
    addi r0, r3, 0x2
    srawi r3, r0, 2
    rlwinm r0, r6, 2, 16, 29
    fnmsubs f2, f0, f2, f1
    lfsx f1, r4, r0
    rlwinm r5, r3, 2, 16, 29
    addi r3, r3, 0x1000
    lfsx f0, r4, r5
    addi r0, r6, 0x1000
    fmuls f1, f2, f1
    rlwinm r3, r3, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    fmuls f0, f1, f0
    stfs f0, 0x54(r29)
    lwz r4, lbl_8027703C(r13)
    lfsx f0, r4, r3
    fneg f0, f0
    fmuls f0, f2, f0
    stfs f0, 0x58(r29)
    lwz r3, lbl_8027703C(r13)
    lfsx f1, r3, r0
    lfsx f0, r3, r5
    fmuls f1, f2, f1
    fmuls f0, f1, f0
    stfs f0, 0x5c(r29)
    lwz r3, 0x3c(r26)
    lfs f0, 0x64(r29)
    lfs f1, 0x254(r3)
    fadds f0, f1, f0
    stfs f0, 0x254(r3)
    lwz r3, 0x3c(r26)
    lwz r0, 0x21c(r3)
    ori r0, r0, 0x4
    stw r0, 0x21c(r3)
    lwz r3, 0xc0(r29)
    addi r0, r3, 0x1
    cmpwi r0, 0x3c
    stw r0, 0xc0(r29)
    blt lbl_8013D72C
    li r0, 0xb
    stw r0, 0xb8(r31)
lbl_8013D72C:
    cmpwi r27, 0x2
    bne lbl_8013D73C
    li r0, 0xb
    stw r0, 0xb8(r31)
lbl_8013D73C:
    lwz r3, 0x128(r25)
    rlwinm. r0, r3, 0, 13, 13
    bne lbl_8013D770
    rlwinm. r0, r3, 0, 14, 15
    beq lbl_8013D758
    rlwinm. r0, r3, 0, 4, 4
    beq lbl_8013D770
lbl_8013D758:
    lwz r0, 0x0(r25)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_8013D770
    lwz r0, 0x2f0(r25)
    cmpwi r0, 0x0
    ble lbl_8013D7A0
lbl_8013D770:
    lfs f31, 0x64(r1)
    li r3, 0x0
    bl fn_80062090
    lfd f2, lbl_8027AE90(r2)
    li r0, 0x14
    lfs f0, 0x5c(r1)
    fsub f1, f1, f2
    stfs f0, 0xe0(r29)
    frsp f1, f1
    stfs f1, 0xe4(r29)
    stfs f31, 0xe8(r29)
    stw r0, 0xb8(r31)
lbl_8013D7A0:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x221c(r3)
    lwz r0, 0x14(r3)
    cmpwi r0, 0x0
    bne lbl_8013D7C0
    li r0, 0xf
    stw r0, 0xb8(r31)
lbl_8013D7C0:
    mr r3, r29
    bl fn_8010C448
    b lbl_8013E0C8
lbl_8013D7CC:
    lwz r3, 0xc0(r29)
    lwz r25, 0xbc(r29)
    cmpwi r3, 0x3
    lwz r26, 0x14(r29)
    blt lbl_8013DA68
    lwz r3, 0x114(r25)
    li r5, 0x5
    li r6, -0x1
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lwz r4, 0x14(r29)
    lfs f0, 0xc(r3)
    lwz r4, 0x3c(r4)
    lfs f7, 0x1c(r3)
    lwz r4, 0xa8(r4)
    lfs f6, 0x2c(r3)
    addi r3, r1, 0x2c
    lfs f5, 0x50(r4)
    lfs f4, 0x60(r4)
    lfs f3, 0x70(r4)
    fsubs f2, f5, f0
    fsubs f1, f4, f7
    stfs f0, 0x38(r1)
    fsubs f0, f3, f6
    stfs f7, 0x3c(r1)
    stfs f6, 0x40(r1)
    stfs f5, 0x20(r1)
    stfs f4, 0x24(r1)
    stfs f3, 0x28(r1)
    stfs f2, 0x2c(r1)
    stfs f1, 0x30(r1)
    stfs f0, 0x34(r1)
    bl fn_80042254
    lwz r0, 0x2c(r29)
    add r0, r3, r0
    addi r3, r1, 0x2c
    slwi r0, r0, 16
    srawi r30, r0, 16
    bl fn_800421C4
    lwz r4, 0x30(r29)
    subfic r0, r3, 0x4000
    cmpwi r30, 0xe38
    subf r0, r4, r0
    slwi r0, r0, 16
    srawi r10, r0, 16
    bgt lbl_8013D89C
    cmpwi r30, -0xe38
    blt lbl_8013D89C
    cmpwi r10, 0xaaa
    bgt lbl_8013D89C
    cmpwi r10, -0xaaa
    bge lbl_8013D8A4
lbl_8013D89C:
    li r0, 0xf
    stw r0, 0xb8(r31)
lbl_8013D8A4:
    cmpwi r30, 0x38e
    ble lbl_8013D8B4
    li r30, 0x38e
    b lbl_8013D8C0
lbl_8013D8B4:
    cmpwi r30, -0x38e
    bge lbl_8013D8C0
    li r30, -0x38e
lbl_8013D8C0:
    cmpwi r10, 0x222
    ble lbl_8013D8D0
    li r10, 0x222
    b lbl_8013D8DC
lbl_8013D8D0:
    cmpwi r10, -0x222
    bge lbl_8013D8DC
    li r10, -0x222
lbl_8013D8DC:
    lwz r0, 0x2c(r29)
    lis r7, 0x4330
    srawi r5, r30, 31
    xoris r8, r30, 0x8000
    subf r0, r30, r0
    xoris r6, r10, 0x8000
    stw r0, 0x2c(r29)
    srawi r3, r10, 31
    xor r4, r5, r30
    lfd f2, lbl_8027AEB8(r2)
    lwz r9, 0x30(r29)
    xor r0, r3, r10
    stw r8, 0xb4(r1)
    subf r4, r5, r4
    add r5, r9, r10
    subf r0, r3, r0
    stw r5, 0x30(r29)
    cmpw r4, r0
    lfs f3, lbl_8027AE70(r2)
    lwz r0, 0x2c(r29)
    stw r7, 0xb0(r1)
    neg r0, r0
    stw r0, 0x30(r31)
    lfd f0, 0xb0(r1)
    lwz r3, 0x3c(r26)
    fsubs f1, f0, f2
    stw r6, 0xac(r1)
    lfs f0, 0x38(r3)
    stw r7, 0xa8(r1)
    fnmsubs f1, f3, f1, f0
    lfd f0, 0xa8(r1)
    stfs f1, 0x38(r3)
    fsubs f1, f0, f2
    lwz r3, 0x3c(r26)
    lfs f0, 0xe8(r3)
    fnmsubs f0, f3, f1, f0
    stfs f0, 0xe8(r3)
    lwz r3, 0x3c(r26)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x4
    stw r0, 0x0(r3)
    lwz r3, 0x3c(r26)
    lwz r0, 0xb4(r3)
    ori r0, r0, 0x4
    stw r0, 0xb4(r3)
    ble lbl_8013D9B8
    stw r8, 0xb4(r1)
    lfs f1, lbl_8027AE88(r2)
    stw r7, 0xb0(r1)
    lfd f0, 0xb0(r1)
    fsubs f0, f0, f2
    fmuls f0, f1, f0
    fabs f0, f0
    frsp f2, f0
    b lbl_8013D9D8
lbl_8013D9B8:
    stw r6, 0xb4(r1)
    lfs f1, lbl_8027AE88(r2)
    stw r7, 0xb0(r1)
    lfd f0, 0xb0(r1)
    fsubs f0, f0, f2
    fmuls f0, f1, f0
    fabs f0, f0
    frsp f2, f0
lbl_8013D9D8:
    lfs f1, 0x38(r29)
    li r0, 0x0
    lfs f0, lbl_8027AE8C(r2)
    lwz r4, 0x2c(r29)
    fdivs f0, f1, f0
    lwz r3, 0x30(r29)
    addi r4, r4, 0x2
    lwz r5, lbl_8027703C(r13)
    srawi r7, r4, 2
    addi r3, r3, 0x2
    srawi r4, r3, 2
    rlwinm r3, r7, 2, 16, 29
    fnmsubs f2, f0, f2, f1
    lfsx f1, r5, r3
    rlwinm r6, r4, 2, 16, 29
    addi r4, r4, 0x1000
    lfsx f0, r5, r6
    addi r3, r7, 0x1000
    fmuls f1, f2, f1
    rlwinm r4, r4, 2, 16, 29
    rlwinm r3, r3, 2, 16, 29
    fmuls f0, f1, f0
    stfs f0, 0x54(r29)
    lwz r5, lbl_8027703C(r13)
    lfsx f0, r5, r4
    fneg f0, f0
    fmuls f0, f2, f0
    stfs f0, 0x58(r29)
    lwz r4, lbl_8027703C(r13)
    lfsx f1, r4, r3
    lfsx f0, r4, r6
    fmuls f1, f2, f1
    fmuls f0, f1, f0
    stfs f0, 0x5c(r29)
    stw r0, 0xc0(r29)
    b lbl_8013DA70
lbl_8013DA68:
    addi r0, r3, 0x1
    stw r0, 0xc0(r29)
lbl_8013DA70:
    lwz r3, 0x3c(r26)
    lfs f0, 0x64(r29)
    lfs f1, 0x254(r3)
    fadds f0, f1, f0
    stfs f0, 0x254(r3)
    lwz r3, 0x3c(r26)
    lwz r0, 0x21c(r3)
    ori r0, r0, 0x4
    stw r0, 0x21c(r3)
    lwz r3, 0x128(r25)
    rlwinm. r0, r3, 0, 13, 13
    bne lbl_8013DAC8
    rlwinm. r0, r3, 0, 14, 15
    beq lbl_8013DAB0
    rlwinm. r0, r3, 0, 4, 4
    beq lbl_8013DAC8
lbl_8013DAB0:
    lwz r0, 0x0(r25)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_8013DAC8
    lwz r0, 0x2f0(r25)
    cmpwi r0, 0x0
    ble lbl_8013DB20
lbl_8013DAC8:
    lwz r3, 0x114(r25)
    li r5, 0x5
    li r6, -0x1
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lfs f1, 0xc(r3)
    lfs f0, 0x1c(r3)
    lfs f31, 0x2c(r3)
    li r3, 0x0
    stfs f1, 0x38(r1)
    stfs f0, 0x3c(r1)
    stfs f31, 0x40(r1)
    bl fn_80062090
    lfd f2, lbl_8027AE90(r2)
    li r0, 0x14
    lfs f0, 0x38(r1)
    fsub f1, f1, f2
    stfs f0, 0xe0(r29)
    frsp f1, f1
    stfs f1, 0xe4(r29)
    stfs f31, 0xe8(r29)
    stw r0, 0xb8(r31)
lbl_8013DB20:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x221c(r3)
    lwz r0, 0x14(r3)
    cmpwi r0, 0x0
    bne lbl_8013DB40
    li r0, 0xf
    stw r0, 0xb8(r31)
lbl_8013DB40:
    mr r3, r29
    bl fn_8010C448
    b lbl_8013E0C8
lbl_8013DB4C:
    lwz r5, 0x14(r29)
    mr r3, r29
    lfs f0, 0x64(r29)
    lwz r4, 0x3c(r5)
    lfs f1, 0x254(r4)
    fadds f0, f1, f0
    stfs f0, 0x254(r4)
    lwz r4, 0x3c(r5)
    lwz r0, 0x21c(r4)
    ori r0, r0, 0x4
    stw r0, 0x21c(r4)
    bl fn_8010C448
    b lbl_8013E0C8
lbl_8013DB80:
    lwz r25, 0x14(r29)
    addi r3, r1, 0x14
    lfs f2, 0xe0(r29)
    li r26, 0x0
    stfs f2, 0x14(r1)
    lfs f1, 0xe4(r29)
    stfs f1, 0x18(r1)
    lfs f5, 0xe8(r29)
    stfs f5, 0x1c(r1)
    lwz r4, 0x3c(r25)
    lwz r4, 0xa8(r4)
    lfs f0, 0x50(r4)
    lfs f4, 0x60(r4)
    lfs f3, 0x70(r4)
    fsubs f2, f0, f2
    fsubs f1, f4, f1
    stfs f0, 0x8(r1)
    fsubs f0, f3, f5
    stfs f4, 0xc(r1)
    stfs f3, 0x10(r1)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl fn_80042254
    lwz r0, 0x2c(r29)
    add r0, r3, r0
    addi r3, r1, 0x14
    slwi r0, r0, 16
    srawi r27, r0, 16
    bl fn_800421C4
    lwz r4, 0x30(r29)
    subfic r0, r3, 0x4000
    cmpwi r27, 0x38e
    subf r0, r4, r0
    slwi r0, r0, 16
    srawi r10, r0, 16
    ble lbl_8013DC1C
    li r27, 0x38e
    b lbl_8013DC30
lbl_8013DC1C:
    cmpwi r27, -0x38e
    bge lbl_8013DC2C
    li r27, -0x38e
    b lbl_8013DC30
lbl_8013DC2C:
    li r26, 0x1
lbl_8013DC30:
    cmpwi r10, 0x222
    ble lbl_8013DC40
    li r10, 0x222
    b lbl_8013DC54
lbl_8013DC40:
    cmpwi r10, -0x222
    bge lbl_8013DC50
    li r10, -0x222
    b lbl_8013DC54
lbl_8013DC50:
    addi r26, r26, 0x1
lbl_8013DC54:
    lwz r0, 0x2c(r29)
    lis r7, 0x4330
    srawi r5, r27, 31
    xoris r8, r27, 0x8000
    subf r0, r27, r0
    xoris r6, r10, 0x8000
    stw r0, 0x2c(r29)
    srawi r3, r10, 31
    xor r4, r5, r27
    lfd f2, lbl_8027AEB8(r2)
    lwz r9, 0x30(r29)
    xor r0, r3, r10
    stw r8, 0xb4(r1)
    subf r4, r5, r4
    add r5, r9, r10
    subf r0, r3, r0
    stw r5, 0x30(r29)
    cmpw r4, r0
    lfs f3, lbl_8027AE70(r2)
    lwz r0, 0x2c(r29)
    stw r7, 0xb0(r1)
    neg r0, r0
    stw r0, 0x30(r31)
    lfd f0, 0xb0(r1)
    lwz r3, 0x3c(r25)
    fsubs f1, f0, f2
    stw r6, 0xac(r1)
    lfs f0, 0x38(r3)
    stw r7, 0xa8(r1)
    fnmsubs f1, f3, f1, f0
    lfd f0, 0xa8(r1)
    stfs f1, 0x38(r3)
    fsubs f1, f0, f2
    lwz r3, 0x3c(r25)
    lfs f0, 0xe8(r3)
    fnmsubs f0, f3, f1, f0
    stfs f0, 0xe8(r3)
    lwz r3, 0x3c(r25)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x4
    stw r0, 0x0(r3)
    lwz r3, 0x3c(r25)
    lwz r0, 0xb4(r3)
    ori r0, r0, 0x4
    stw r0, 0xb4(r3)
    ble lbl_8013DD30
    stw r8, 0xb4(r1)
    lfs f1, lbl_8027AE88(r2)
    stw r7, 0xb0(r1)
    lfd f0, 0xb0(r1)
    fsubs f0, f0, f2
    fmuls f0, f1, f0
    fabs f0, f0
    frsp f2, f0
    b lbl_8013DD50
lbl_8013DD30:
    stw r6, 0xb4(r1)
    lfs f1, lbl_8027AE88(r2)
    stw r7, 0xb0(r1)
    lfd f0, 0xb0(r1)
    fsubs f0, f0, f2
    fmuls f0, f1, f0
    fabs f0, f0
    frsp f2, f0
lbl_8013DD50:
    lfs f1, 0x38(r29)
    cmpwi r26, 0x2
    lfs f0, lbl_8027AE8C(r2)
    lwz r4, 0x2c(r29)
    fdivs f0, f1, f0
    lwz r3, 0x30(r29)
    addi r0, r4, 0x2
    lwz r4, lbl_8027703C(r13)
    srawi r6, r0, 2
    addi r0, r3, 0x2
    srawi r3, r0, 2
    rlwinm r0, r6, 2, 16, 29
    fnmsubs f2, f0, f2, f1
    lfsx f1, r4, r0
    rlwinm r5, r3, 2, 16, 29
    addi r3, r3, 0x1000
    lfsx f0, r4, r5
    addi r0, r6, 0x1000
    fmuls f1, f2, f1
    rlwinm r3, r3, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    fmuls f0, f1, f0
    stfs f0, 0x54(r29)
    lwz r4, lbl_8027703C(r13)
    lfsx f0, r4, r3
    fneg f0, f0
    fmuls f0, f2, f0
    stfs f0, 0x58(r29)
    lwz r3, lbl_8027703C(r13)
    lfsx f1, r3, r0
    lfsx f0, r3, r5
    fmuls f1, f2, f1
    fmuls f0, f1, f0
    stfs f0, 0x5c(r29)
    lwz r3, 0x3c(r25)
    lfs f0, 0x64(r29)
    lfs f1, 0x254(r3)
    fadds f0, f1, f0
    stfs f0, 0x254(r3)
    lwz r3, 0x3c(r25)
    lwz r0, 0x21c(r3)
    ori r0, r0, 0x4
    stw r0, 0x21c(r3)
    bne lbl_8013DE08
    li r0, 0xf
    stw r0, 0xb8(r31)
lbl_8013DE08:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x221c(r3)
    lwz r0, 0x14(r3)
    cmpwi r0, 0x0
    bne lbl_8013DE28
    li r0, 0xf
    stw r0, 0xb8(r31)
lbl_8013DE28:
    mr r3, r29
    bl fn_8010C448
    b lbl_8013E0C8
lbl_8013DE34:
    lwz r0, 0x10(r31)
    lwz r25, 0x14(r29)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_8013DE6C
    li r4, 0x0
    bl fn_8010BF54
    li r3, 0x300
    li r4, 0x20e
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    lfs f31, 0x38(r29)
    b lbl_8013DE78
lbl_8013DE6C:
    lfs f1, lbl_8027AE98(r2)
    lfs f0, 0x38(r29)
    fmuls f31, f1, f0
lbl_8013DE78:
    lfs f1, lbl_8027AE74(r2)
    lfs f0, lbl_8027AE9C(r2)
    stfs f1, 0x84(r29)
    fmuls f0, f0, f31
    stfs f1, 0x88(r29)
    stfs f1, 0x8c(r29)
    stfs f0, 0x90(r29)
    bl HSD_Rand
    rlwinm r3, r3, 14, 2, 17
    lis r0, 0x4330
    srawi r3, r3, 16
    stw r0, 0xb0(r1)
    addze r3, r3
    lfd f2, lbl_8027AEB8(r2)
    subi r4, r3, 0x2000
    lfs f3, lbl_8027AE70(r2)
    xoris r0, r4, 0x8000
    lwz r3, 0x3c(r25)
    stw r0, 0xb4(r1)
    lfs f0, lbl_8027AEA0(r2)
    lfd f1, 0xb0(r1)
    fsubs f1, f1, f2
    fmuls f1, f3, f1
    stfs f1, 0x38(r3)
    lwz r3, 0x3c(r25)
    stfs f0, 0x1a4(r3)
    lwz r3, 0x3c(r25)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x4
    stw r0, 0x0(r3)
    lwz r3, 0x3c(r25)
    lwz r0, 0x168(r3)
    ori r0, r0, 0x4
    stw r0, 0x168(r3)
    lwz r0, 0x2c(r29)
    add r0, r0, r4
    stw r0, 0x2c(r29)
    lwz r0, 0x2c(r29)
    neg r0, r0
    stw r0, 0x30(r31)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xac(r1)
    lfd f1, lbl_8027AEB8(r2)
    stw r0, 0xa8(r1)
    lwz r3, 0x2c(r29)
    lfd f0, 0xa8(r1)
    lfs f3, lbl_8027AEA4(r2)
    addi r0, r3, 0x2
    fsubs f0, f0, f1
    srawi r3, r0, 2
    addi r0, r3, 0x1000
    lfs f1, lbl_8027AEA8(r2)
    lwz r4, lbl_8027703C(r13)
    rlwinm r3, r3, 2, 16, 29
    fmuls f2, f3, f0
    lfsx f0, r4, r3
    rlwinm r0, r0, 2, 16, 29
    fmuls f0, f31, f0
    fdivs f1, f2, f1
    stfs f0, 0x54(r29)
    lwz r3, lbl_8027703C(r13)
    lfsx f0, r3, r0
    fmuls f0, f31, f0
    fadds f1, f3, f1
    stfs f0, 0x5c(r29)
    lfs f0, 0x54(r29)
    fmuls f0, f0, f1
    stfs f0, 0x54(r29)
    lfs f0, 0x5c(r29)
    fmuls f0, f0, f1
    stfs f0, 0x5c(r29)
    lfs f0, 0x54(r29)
    fneg f0, f0
    stfs f0, 0x54(r29)
    lfs f0, 0x5c(r29)
    fneg f0, f0
    stfs f0, 0x5c(r29)
    bl HSD_Rand
    clrlwi r0, r3, 16
    lis r3, 0x4330
    mulli r4, r0, 0x14
    stw r3, 0xb8(r1)
    lfd f1, lbl_8027AEB8(r2)
    li r0, 0x29
    lfs f2, lbl_8027AEAC(r2)
    srawi r4, r4, 16
    addze r4, r4
    stw r3, 0xc8(r1)
    addi r3, r4, 0x28
    lfs f3, lbl_8027AE70(r2)
    neg r3, r3
    xoris r3, r3, 0x8000
    stw r3, 0xbc(r1)
    lfd f0, 0xb8(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0xc0(r1)
    lwz r3, 0xc4(r1)
    xoris r3, r3, 0x8000
    stw r3, 0xcc(r1)
    lfd f0, 0xc8(r1)
    fsubs f0, f0, f1
    fmuls f0, f3, f0
    stfs f0, 0x64(r29)
    stw r0, 0xb8(r31)
lbl_8013E028:
    lwz r25, 0x14(r29)
    mr r3, r29
    bl fn_8010C084
    lwz r4, 0x3c(r25)
    mr r3, r31
    lfs f0, 0x64(r29)
    lfs f1, 0x254(r4)
    fadds f0, f1, f0
    stfs f0, 0x254(r4)
    lwz r4, 0x3c(r25)
    lwz r0, 0x21c(r4)
    ori r0, r0, 0x4
    stw r0, 0x21c(r4)
    bl fn_80107314
    lfs f1, lbl_8027AE74(r2)
    li r3, 0x4
    li r4, 0x1
    bl fn_801080FC
    lfs f1, lbl_8027AE78(r2)
    li r3, 0x0
    li r4, 0x2
    bl fn_801080FC
    b lbl_8013E0C8
lbl_8013E084:
    lfs f1, lbl_8027AEB0(r2)
    mr r3, r29
    li r4, 0x1
    bl fn_8010C47C
    b lbl_8013E0C8
lbl_8013E098:
    lwz r3, 0xc0(r31)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r31)
    bgt lbl_8013E0C8
    lwz r0, 0xbc(r31)
    stw r0, 0xb8(r31)
    b lbl_8013E0C8
lbl_8013E0B4:
    li r0, 0xf1
    stw r0, 0xb8(r31)
lbl_8013E0BC:
    li r0, -0x1
    li r28, 0x1
    stw r0, 0xb8(r31)
lbl_8013E0C8:
    mr r3, r28
    psq_l f31, 0xf8(r1), 0, 0
    lfd f31, 0xf0(r1)
    lmw r25, 0xd4(r1)
    lwz r0, 0x104(r1)
    mtlr r0
    addi r1, r1, 0x100
    blr
}

asm void fn_8013E0E8() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stmw r25, 0x84(r1)
    mr r26, r3
    li r27, 0x0
    lwz r0, 0xb8(r3)
    lwz r29, 0xc8(r3)
    cmpwi r0, 0x32
    lwz r28, 0xd8(r3)
    beq lbl_8013E42C
    bge lbl_8013E13C
    cmpwi r0, 0xa
    beq lbl_8013E34C
    bge lbl_8013E130
    cmpwi r0, 0x0
    beq lbl_8013E168
    b lbl_8013E42C
lbl_8013E130:
    cmpwi r0, 0x28
    beq lbl_8013E42C
    b lbl_8013E42C
lbl_8013E13C:
    cmpwi r0, 0xef
    beq lbl_8013E3FC
    bge lbl_8013E158
    cmpwi r0, 0x3c
    beq lbl_8013E42C
    blt lbl_8013E42C
    b lbl_8013E42C
lbl_8013E158:
    cmpwi r0, 0xf1
    beq lbl_8013E420
    bge lbl_8013E42C
    b lbl_8013E418
lbl_8013E168:
    lwz r3, 0x114(r29)
    lha r5, 0xe0(r26)
    lwz r4, 0x3c(r3)
    lha r6, 0xe2(r26)
    bl fn_80114B0C
    mr r31, r3
    addi r3, r1, 0x50
    bl PSMTXIdentity
    lwz r0, 0xec(r26)
    addi r3, r1, 0x20
    lwz r6, 0x1b0(r29)
    li r4, 0x58
    subfic r5, r0, 0x4000
    lwz r8, lbl_8027703C(r13)
    addi r0, r5, 0x2
    lwz r5, 0xe8(r26)
    srawi r7, r0, 2
    addi r0, r7, 0x1000
    subf r25, r6, r5
    rlwinm r5, r7, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r8, r5
    lfsx f2, r8, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x50
    addi r3, r1, 0x20
    mr r5, r4
    bl PSMTXConcat
    addi r0, r25, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x20
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x50
    addi r3, r1, 0x20
    mr r5, r4
    bl PSMTXConcat
    lwz r4, 0x1b0(r29)
    addi r3, r1, 0x50
    lwz r0, 0xe8(r26)
    lfs f9, 0xc(r31)
    subf r29, r4, r0
    lfs f8, 0x1c(r31)
    addi r0, r29, 0x2
    lwz r5, lbl_8027703C(r13)
    srawi r4, r0, 2
    lfs f2, 0x134(r26)
    rlwinm r25, r4, 2, 16, 29
    lfs f4, 0x138(r26)
    lfsx f0, r5, r25
    addi r0, r4, 0x1000
    rlwinm r30, r0, 2, 16, 29
    lfs f7, 0x2c(r31)
    fmuls f3, f4, f0
    lfsx f5, r5, r30
    lfs f6, 0x130(r26)
    fneg f1, f0
    fmuls f0, f4, f5
    stfs f9, 0x14(r1)
    fmadds f3, f6, f5, f3
    stfs f8, 0x18(r1)
    fmadds f0, f6, f1, f0
    fadds f2, f8, f2
    stfs f7, 0x1c(r1)
    fadds f1, f9, f3
    fadds f0, f7, f0
    stfs f2, 0x18(r1)
    stfs f1, 0x100(r26)
    stfs f2, 0x104(r26)
    stfs f0, 0x108(r26)
    lwz r4, 0x3c(r28)
    stfs f1, 0x14(r1)
    addi r4, r4, 0x74
    stfs f0, 0x1c(r1)
    bl PSMTXCopy
    lwz r4, 0x3c(r28)
    li r0, 0x0
    lwz r3, 0x0(r4)
    ori r3, r3, 0x20
    stw r3, 0x0(r4)
    lwz r4, lbl_8027703C(r13)
    lwz r3, 0xec(r26)
    lfs f1, 0xfc(r26)
    addi r3, r3, 0x2
    lfsx f0, r4, r25
    srawi r3, r3, 2
    rlwinm r5, r3, 2, 16, 29
    fmuls f1, f1, f0
    lfsx f0, r4, r5
    addi r3, r3, 0x1000
    rlwinm r3, r3, 2, 16, 29
    fmuls f0, f1, f0
    stfs f0, 0x118(r26)
    lwz r4, lbl_8027703C(r13)
    lfs f1, 0xfc(r26)
    lfsx f0, r4, r3
    fneg f0, f0
    fmuls f0, f1, f0
    stfs f0, 0x11c(r26)
    lwz r3, lbl_8027703C(r13)
    lfs f2, 0xfc(r26)
    lfsx f1, r3, r30
    lfsx f0, r3, r5
    fmuls f1, f2, f1
    fmuls f0, f1, f0
    stfs f0, 0x120(r26)
    stw r29, 0xf0(r26)
    lwz r3, 0xec(r26)
    stw r3, 0xf4(r26)
    lwz r3, 0xf0(r26)
    neg r3, r3
    stw r3, 0x30(r26)
    stw r0, 0x34(r26)
    stw r0, 0x38(r26)
    b lbl_8013E42C
lbl_8013E34C:
    lwz r3, 0x114(r29)
    lha r5, 0xe0(r26)
    lwz r4, 0x3c(r3)
    lha r6, 0xe2(r26)
    bl fn_80114B0C
    lwz r4, 0xf0(r26)
    lfs f7, 0xc(r3)
    addi r4, r4, 0x2
    lfs f6, 0x1c(r3)
    srawi r5, r4, 2
    lwz r6, lbl_8027703C(r13)
    rlwinm r0, r5, 2, 16, 29
    srawi r7, r4, 2
    lfsx f0, r6, r0
    addi r4, r5, 0x1000
    lfs f2, 0x138(r26)
    addi r0, r7, 0x1000
    rlwinm r5, r4, 2, 16, 29
    rlwinm r4, r7, 2, 16, 29
    lfsx f1, r6, r4
    rlwinm r0, r0, 2, 16, 29
    fmuls f3, f2, f0
    lfsx f0, r6, r0
    lfs f5, 0x130(r26)
    fneg f1, f1
    fmuls f0, f2, f0
    lfsx f4, r6, r5
    fmadds f3, f5, f4, f3
    lfs f2, 0x134(r26)
    fmadds f0, f5, f1, f0
    lfs f4, 0x2c(r3)
    fadds f2, f6, f2
    stfs f6, 0xc(r1)
    fadds f1, f7, f3
    stfs f7, 0x8(r1)
    fadds f0, f4, f0
    stfs f4, 0x10(r1)
    stfs f1, 0x100(r26)
    stfs f2, 0x104(r26)
    stfs f1, 0x8(r1)
    stfs f2, 0xc(r1)
    stfs f0, 0x10(r1)
    stfs f0, 0x108(r26)
    b lbl_8013E42C
lbl_8013E3FC:
    lwz r3, 0xc0(r26)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r26)
    bgt lbl_8013E42C
    lwz r0, 0xbc(r26)
    stw r0, 0xb8(r26)
    b lbl_8013E42C
lbl_8013E418:
    li r0, 0xf1
    stw r0, 0xb8(r26)
lbl_8013E420:
    li r0, -0x1
    li r27, 0x1
    stw r0, 0xb8(r26)
lbl_8013E42C:
    mr r3, r27
    lmw r25, 0x84(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_8013E444() {
    nofralloc
    stwu r1, -0xf0(r1)
    mflr r0
    stw r0, 0xf4(r1)
    stmw r24, 0xd0(r1)
    mr r24, r3
    li r27, 0x0
    addi r29, r24, 0xc4
    lwz r0, 0xb8(r3)
    lwz r3, 0xc8(r3)
    cmpwi r0, 0x32
    lwz r30, 0x40(r3)
    mr r28, r3
    beq lbl_8013ED34
    bge lbl_8013E4B8
    cmpwi r0, 0xb
    beq lbl_8013E918
    bge lbl_8013E4A0
    cmpwi r0, 0x0
    beq lbl_8013E4E4
    blt lbl_8013ED34
    cmpwi r0, 0xa
    bge lbl_8013E820
    b lbl_8013ED34
lbl_8013E4A0:
    cmpwi r0, 0x28
    beq lbl_8013ED34
    bge lbl_8013ED34
    cmpwi r0, 0xd
    bge lbl_8013ED34
    b lbl_8013EB0C
lbl_8013E4B8:
    cmpwi r0, 0xef
    beq lbl_8013ED00
    bge lbl_8013E4D4
    cmpwi r0, 0x3c
    beq lbl_8013ED34
    blt lbl_8013ED34
    b lbl_8013ED34
lbl_8013E4D4:
    cmpwi r0, 0xf1
    beq lbl_8013ED28
    bge lbl_8013ED34
    b lbl_8013ED1C
lbl_8013E4E4:
    lwz r3, 0x114(r3)
    lwz r26, 0x14(r29)
    lwz r4, 0x3c(r3)
    lha r5, 0x1c(r29)
    lha r6, 0x1e(r29)
    bl fn_80114B0C
    mr r0, r3
    addi r3, r1, 0x70
    mr r25, r0
    bl PSMTXIdentity
    lwz r0, 0x28(r29)
    addi r3, r1, 0x40
    lwz r6, 0x1b0(r28)
    li r4, 0x58
    subfic r5, r0, 0x4000
    lwz r8, lbl_8027703C(r13)
    addi r0, r5, 0x2
    lwz r5, 0x24(r29)
    srawi r7, r0, 2
    addi r0, r7, 0x1000
    subf r30, r6, r5
    rlwinm r5, r7, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r8, r5
    lfsx f2, r8, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x70
    addi r3, r1, 0x40
    mr r5, r4
    bl PSMTXConcat
    addi r0, r30, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x40
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x70
    addi r3, r1, 0x40
    mr r5, r4
    bl PSMTXConcat
    lwz r4, 0x1b0(r28)
    addi r3, r1, 0x70
    lwz r0, 0x24(r29)
    lfs f9, 0xc(r25)
    subf r4, r4, r0
    lfs f8, 0x1c(r25)
    addi r0, r4, 0x2
    lwz r5, lbl_8027703C(r13)
    srawi r4, r0, 2
    lfs f2, 0x70(r29)
    rlwinm r31, r4, 2, 16, 29
    lfs f4, 0x74(r29)
    lfsx f0, r5, r31
    addi r0, r4, 0x1000
    rlwinm r30, r0, 2, 16, 29
    lfs f7, 0x2c(r25)
    fmuls f3, f4, f0
    lfsx f5, r5, r30
    lfs f6, 0x6c(r29)
    fneg f1, f0
    fmuls f0, f4, f5
    stfs f9, 0x28(r1)
    fmadds f3, f6, f5, f3
    stfs f8, 0x2c(r1)
    fmadds f0, f6, f1, f0
    fadds f2, f8, f2
    stfs f7, 0x30(r1)
    fadds f1, f9, f3
    fadds f0, f7, f0
    stfs f2, 0x2c(r1)
    stfs f1, 0x3c(r29)
    stfs f2, 0x40(r29)
    stfs f0, 0x44(r29)
    lwz r4, 0x3c(r26)
    stfs f1, 0x28(r1)
    addi r4, r4, 0x74
    stfs f0, 0x30(r1)
    bl PSMTXCopy
    lwz r5, 0x3c(r26)
    li r0, 0x0
    lfs f0, lbl_8027AEC8(r2)
    mr r3, r25
    lwz r4, 0x0(r5)
    ori r4, r4, 0x20
    stw r4, 0x0(r5)
    lwz r5, lbl_8027703C(r13)
    lwz r4, 0x28(r29)
    lfs f2, 0x38(r29)
    addi r4, r4, 0x2
    lfsx f1, r5, r31
    srawi r4, r4, 2
    rlwinm r6, r4, 2, 16, 29
    fmuls f2, f2, f1
    lfsx f1, r5, r6
    addi r4, r4, 0x1000
    rlwinm r4, r4, 2, 16, 29
    fmuls f1, f2, f1
    stfs f1, 0x54(r29)
    lwz r5, lbl_8027703C(r13)
    lfs f2, 0x38(r29)
    lfsx f1, r5, r4
    fneg f1, f1
    fmuls f1, f2, f1
    stfs f1, 0x58(r29)
    lwz r4, lbl_8027703C(r13)
    lfs f3, 0x38(r29)
    lfsx f2, r4, r30
    lfsx f1, r4, r6
    fmuls f2, f3, f2
    fmuls f1, f2, f1
    stfs f1, 0x5c(r29)
    lwz r5, 0x1b0(r28)
    lwz r4, 0x24(r29)
    subf r4, r5, r4
    stw r4, 0x2c(r29)
    lwz r4, 0x28(r29)
    stw r4, 0x30(r29)
    lwz r4, 0x2c(r29)
    neg r4, r4
    stw r4, 0x30(r24)
    stw r0, 0x34(r24)
    stw r0, 0x38(r24)
    lwz r4, 0x58(r24)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    lis r3, lbl_8022342C@ha
    li r4, 0x0
    addi r5, r3, lbl_8022342C@l
    addi r0, r29, 0x3c
    stw r4, 0x60(r5)
    mr r3, r28
    lwz r4, 0xc(r29)
    stw r4, 0x64(r5)
    stw r0, 0x860(r5)
    lwz r4, 0xd4(r29)
    bl fn_80103088
    lis r4, lbl_8022342C@ha
    li r3, 0x1
    addi r4, r4, lbl_8022342C@l
    lwz r0, 0x864(r4)
    stw r0, 0xd4(r29)
    lwz r0, 0x868(r4)
    stw r0, 0xd8(r29)
    bl fn_80108C7C
    stfs f1, 0xc8(r29)
    li r3, 0x2
    bl fn_80108C7C
    stfs f1, 0xcc(r29)
    li r3, 0x1
    lfs f0, lbl_8027AECC(r2)
    stfs f0, 0xd0(r29)
    lfs f0, 0x3c(r29)
    stfs f0, 0xe0(r29)
    lfs f0, 0x40(r29)
    stfs f0, 0xe4(r29)
    lfs f0, 0x44(r29)
    stfs f0, 0xe8(r29)
    lwz r4, 0xd4(r29)
    lfs f0, 0x0(r4)
    stfs f0, 0x34(r29)
    lfs f1, 0xc8(r29)
    lfs f0, 0x34(r29)
    fmuls f1, f1, f0
    bl fn_80108D1C
    lfs f1, 0xcc(r29)
    li r3, 0x2
    lfs f0, 0x34(r29)
    fmuls f1, f1, f0
    bl fn_80108D1C
    lfs f1, 0xd0(r29)
    li r0, 0x0
    lfs f2, lbl_8027AEC8(r2)
    lfs f0, 0x34(r29)
    lwz r3, 0xd8(r29)
    fmuls f3, f1, f0
    stfs f2, 0x28(r1)
    stfs f2, 0x0(r3)
    stfs f3, 0x4(r3)
    stfs f2, 0x8(r3)
    lfs f1, 0xd0(r29)
    lfs f0, 0x34(r29)
    stfs f3, 0x2c(r1)
    fmuls f0, f1, f0
    stfs f2, 0x30(r1)
    stfs f0, 0x70(r29)
    lfs f1, 0x40(r29)
    lfs f0, 0x70(r29)
    fadds f0, f1, f0
    stfs f0, 0x40(r29)
    stw r0, 0xc4(r29)
    b lbl_8013ED34
lbl_8013E820:
    lwz r3, 0xd4(r29)
    lfd f0, lbl_8027AED8(r2)
    lfs f1, 0x0(r3)
    lfs f2, lbl_8027AED0(r2)
    stfs f1, 0x34(r29)
    lfs f4, 0xc8(r29)
    lfs f1, 0x34(r29)
    fmul f3, f0, f4
    fmuls f1, f4, f1
    frsp f3, f3
    bl fn_800E413C
    li r3, 0x1
    bl fn_80108D1C
    lfs f4, 0xcc(r29)
    lfd f0, lbl_8027AED8(r2)
    lfs f1, 0x34(r29)
    fmul f3, f0, f4
    lfs f2, lbl_8027AED0(r2)
    fmuls f1, f4, f1
    frsp f3, f3
    bl fn_800E413C
    li r3, 0x2
    bl fn_80108D1C
    lfs f0, 0xe0(r29)
    mr r3, r29
    lfs f1, lbl_8027AEE0(r2)
    stfs f0, 0x3c(r29)
    lfs f0, 0xe4(r29)
    stfs f0, 0x40(r29)
    lfs f0, 0xe8(r29)
    stfs f0, 0x44(r29)
    lfs f0, 0x54(r29)
    fmuls f0, f0, f1
    stfs f0, 0x54(r29)
    lfs f0, 0x58(r29)
    fmuls f0, f0, f1
    stfs f0, 0x58(r29)
    lfs f0, 0x5c(r29)
    fmuls f0, f0, f1
    stfs f0, 0x5c(r29)
    bl fn_8010C448
    lfs f1, 0x3c(r29)
    lfs f0, lbl_8027AEC8(r2)
    stfs f1, 0xe0(r29)
    lfs f1, 0x40(r29)
    stfs f0, 0x34(r1)
    stfs f1, 0xe4(r29)
    lfs f1, 0x44(r29)
    stfs f0, 0x3c(r1)
    stfs f1, 0xe8(r29)
    lfs f2, 0xd0(r29)
    lfs f1, 0x34(r29)
    lwz r3, 0xd8(r29)
    fmuls f1, f2, f1
    stfs f0, 0x0(r3)
    stfs f1, 0x4(r3)
    stfs f0, 0x8(r3)
    lfs f0, 0x40(r29)
    stfs f1, 0x38(r1)
    fadds f0, f0, f1
    stfs f0, 0x40(r29)
    b lbl_8013ED34
lbl_8013E918:
    lwz r5, 0xc(r29)
    addi r6, r29, 0x3c
    li r4, 0x1
    li r7, 0x0
    bl fn_8010335C
    lwz r0, 0xc4(r29)
    cmpwi r0, 0x0
    beq lbl_8013ED34
    bl HSD_Rand
    rlwinm r0, r3, 1, 15, 30
    srawi r0, r0, 16
    addze. r0, r0
    bne lbl_8013E988
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xa4(r1)
    lfd f3, lbl_8027AF00(r2)
    stw r0, 0xa0(r1)
    lfd f1, lbl_8027AEE8(r2)
    lfd f2, 0xa0(r1)
    lfd f0, lbl_8027AEF0(r2)
    fsub f2, f2, f3
    fmul f1, f1, f2
    fdiv f0, f1, f0
    frsp f0, f0
    fneg f1, f0
    b lbl_8013E9BC
lbl_8013E988:
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xac(r1)
    lfd f3, lbl_8027AF00(r2)
    stw r0, 0xa8(r1)
    lfd f1, lbl_8027AEE8(r2)
    lfd f2, 0xa8(r1)
    lfd f0, lbl_8027AEF0(r2)
    fsub f2, f2, f3
    fmul f1, f1, f2
    fdiv f1, f1, f0
    frsp f1, f1
lbl_8013E9BC:
    lfs f0, 0x3c(r29)
    fadds f0, f0, f1
    stfs f0, 0x18(r1)
    bl HSD_Rand
    rlwinm r0, r3, 1, 15, 30
    srawi r0, r0, 16
    addze. r0, r0
    bne lbl_8013EA18
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xb4(r1)
    lfd f3, lbl_8027AF00(r2)
    stw r0, 0xb0(r1)
    lfd f1, lbl_8027AEE8(r2)
    lfd f2, 0xb0(r1)
    lfd f0, lbl_8027AEF0(r2)
    fsub f2, f2, f3
    fmul f1, f1, f2
    fdiv f0, f1, f0
    frsp f0, f0
    fneg f1, f0
    b lbl_8013EA4C
lbl_8013EA18:
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xbc(r1)
    lfd f3, lbl_8027AF00(r2)
    stw r0, 0xb8(r1)
    lfd f1, lbl_8027AEE8(r2)
    lfd f2, 0xb8(r1)
    lfd f0, lbl_8027AEF0(r2)
    fsub f2, f2, f3
    fmul f1, f1, f2
    fdiv f1, f1, f0
    frsp f1, f1
lbl_8013EA4C:
    lfs f0, 0x40(r29)
    fadds f0, f0, f1
    stfs f0, 0x1c(r1)
    bl HSD_Rand
    rlwinm r0, r3, 1, 15, 30
    srawi r0, r0, 16
    addze. r0, r0
    bne lbl_8013EAA8
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xc4(r1)
    lfd f3, lbl_8027AF00(r2)
    stw r0, 0xc0(r1)
    lfd f1, lbl_8027AEE8(r2)
    lfd f2, 0xc0(r1)
    lfd f0, lbl_8027AEF0(r2)
    fsub f2, f2, f3
    fmul f1, f1, f2
    fdiv f0, f1, f0
    frsp f0, f0
    fneg f2, f0
    b lbl_8013EADC
lbl_8013EAA8:
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xcc(r1)
    lfd f3, lbl_8027AF00(r2)
    stw r0, 0xc8(r1)
    lfd f1, lbl_8027AEE8(r2)
    lfd f2, 0xc8(r1)
    lfd f0, lbl_8027AEF0(r2)
    fsub f2, f2, f3
    fmul f1, f1, f2
    fdiv f2, f1, f0
    frsp f2, f2
lbl_8013EADC:
    lfs f0, 0x44(r29)
    mr r3, r28
    lfs f1, lbl_8027AEF8(r2)
    mr r4, r30
    fadds f0, f0, f2
    addi r5, r1, 0x18
    li r6, 0x4
    stfs f0, 0x20(r1)
    bl fn_80102A28
    li r0, 0x0
    stw r0, 0xc4(r29)
    b lbl_8013ED34
lbl_8013EB0C:
    lwz r5, 0xc(r29)
    addi r6, r29, 0x3c
    li r4, 0x1
    li r7, 0x8
    bl fn_8010335C
    lwz r0, 0xc4(r29)
    cmpwi r0, 0x0
    beq lbl_8013ED34
    bl HSD_Rand
    rlwinm r0, r3, 1, 15, 30
    srawi r0, r0, 16
    addze. r0, r0
    bne lbl_8013EB7C
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xcc(r1)
    lfd f3, lbl_8027AF00(r2)
    stw r0, 0xc8(r1)
    lfd f1, lbl_8027AEE8(r2)
    lfd f2, 0xc8(r1)
    lfd f0, lbl_8027AEF0(r2)
    fsub f2, f2, f3
    fmul f1, f1, f2
    fdiv f0, f1, f0
    frsp f0, f0
    fneg f1, f0
    b lbl_8013EBB0
lbl_8013EB7C:
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xc4(r1)
    lfd f3, lbl_8027AF00(r2)
    stw r0, 0xc0(r1)
    lfd f1, lbl_8027AEE8(r2)
    lfd f2, 0xc0(r1)
    lfd f0, lbl_8027AEF0(r2)
    fsub f2, f2, f3
    fmul f1, f1, f2
    fdiv f1, f1, f0
    frsp f1, f1
lbl_8013EBB0:
    lfs f0, 0x3c(r29)
    fadds f0, f0, f1
    stfs f0, 0x8(r1)
    bl HSD_Rand
    rlwinm r0, r3, 1, 15, 30
    srawi r0, r0, 16
    addze. r0, r0
    bne lbl_8013EC0C
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xbc(r1)
    lfd f3, lbl_8027AF00(r2)
    stw r0, 0xb8(r1)
    lfd f1, lbl_8027AEE8(r2)
    lfd f2, 0xb8(r1)
    lfd f0, lbl_8027AEF0(r2)
    fsub f2, f2, f3
    fmul f1, f1, f2
    fdiv f0, f1, f0
    frsp f0, f0
    fneg f1, f0
    b lbl_8013EC40
lbl_8013EC0C:
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xb4(r1)
    lfd f3, lbl_8027AF00(r2)
    stw r0, 0xb0(r1)
    lfd f1, lbl_8027AEE8(r2)
    lfd f2, 0xb0(r1)
    lfd f0, lbl_8027AEF0(r2)
    fsub f2, f2, f3
    fmul f1, f1, f2
    fdiv f1, f1, f0
    frsp f1, f1
lbl_8013EC40:
    lfs f0, 0x40(r29)
    fadds f0, f0, f1
    stfs f0, 0xc(r1)
    bl HSD_Rand
    rlwinm r0, r3, 1, 15, 30
    srawi r0, r0, 16
    addze. r0, r0
    bne lbl_8013EC9C
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xac(r1)
    lfd f3, lbl_8027AF00(r2)
    stw r0, 0xa8(r1)
    lfd f1, lbl_8027AEE8(r2)
    lfd f2, 0xa8(r1)
    lfd f0, lbl_8027AEF0(r2)
    fsub f2, f2, f3
    fmul f1, f1, f2
    fdiv f0, f1, f0
    frsp f0, f0
    fneg f2, f0
    b lbl_8013ECD0
lbl_8013EC9C:
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xa4(r1)
    lfd f3, lbl_8027AF00(r2)
    stw r0, 0xa0(r1)
    lfd f1, lbl_8027AEE8(r2)
    lfd f2, 0xa0(r1)
    lfd f0, lbl_8027AEF0(r2)
    fsub f2, f2, f3
    fmul f1, f1, f2
    fdiv f2, f1, f0
    frsp f2, f2
lbl_8013ECD0:
    lfs f0, 0x44(r29)
    mr r3, r28
    lfs f1, lbl_8027AEF8(r2)
    mr r4, r30
    fadds f0, f0, f2
    addi r5, r1, 0x8
    li r6, 0x4
    stfs f0, 0x10(r1)
    bl fn_80102A28
    li r0, 0x0
    stw r0, 0xc4(r29)
    b lbl_8013ED34
lbl_8013ED00:
    lwz r3, 0xc0(r24)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r24)
    bgt lbl_8013ED34
    lwz r0, 0xbc(r24)
    stw r0, 0xb8(r24)
    b lbl_8013ED34
lbl_8013ED1C:
    li r0, 0xf1
    stw r0, 0xb8(r24)
    b lbl_8013ED34
lbl_8013ED28:
    li r0, -0x1
    li r27, 0x1
    stw r0, 0xb8(r24)
lbl_8013ED34:
    mr r3, r27
    lmw r24, 0xd0(r1)
    lwz r0, 0xf4(r1)
    mtlr r0
    addi r1, r1, 0xf0
    blr
}

asm void fn_8013ED4C() {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    stmw r26, 0x58(r1)
    mr r26, r3
    li r30, 0x0
    addi r31, r26, 0xc4
    lwz r0, 0xb8(r3)
    cmpwi r0, 0x32
    beq lbl_8013F188
    bge lbl_8013ED9C
    cmpwi r0, 0xa
    beq lbl_8013F0E8
    bge lbl_8013ED90
    cmpwi r0, 0x0
    beq lbl_8013EDC8
    b lbl_8013F188
lbl_8013ED90:
    cmpwi r0, 0x28
    beq lbl_8013F188
    b lbl_8013F188
lbl_8013ED9C:
    cmpwi r0, 0xef
    beq lbl_8013F128
    bge lbl_8013EDB8
    cmpwi r0, 0x3c
    beq lbl_8013F110
    blt lbl_8013F188
    b lbl_8013F188
lbl_8013EDB8:
    cmpwi r0, 0xf1
    beq lbl_8013F17C
    bge lbl_8013F188
    b lbl_8013F144
lbl_8013EDC8:
    lwz r28, 0x14(r31)
    lwz r29, 0x4(r31)
    lwz r0, 0x0(r28)
    ori r0, r0, 0x1
    stw r0, 0x0(r28)
    lwz r3, 0x114(r29)
    lha r5, 0x1c(r31)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r31)
    bl fn_80114B0C
    mr r0, r3
    addi r3, r1, 0x14
    mr r27, r0
    bl PSMTXIdentity
    lwz r0, 0x28(r31)
    lis r4, 0x4330
    stw r4, 0x48(r1)
    addi r3, r1, 0x14
    subfic r0, r0, 0x4000
    lwz r6, 0x1b0(r29)
    xoris r0, r0, 0x8000
    stw r4, 0x50(r1)
    lwz r5, 0x24(r31)
    stw r0, 0x4c(r1)
    subf r0, r6, r5
    lfd f3, lbl_8027AF00(r2)
    lfd f0, 0x48(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x54(r1)
    fsubs f0, f0, f3
    lfs f4, lbl_8027AF08(r2)
    lfd f1, 0x50(r1)
    lwz r4, 0x3c(r28)
    fmuls f2, f4, f0
    lfs f0, lbl_8027AEC8(r2)
    fsubs f1, f1, f3
    stfs f2, 0xe8(r4)
    fmuls f1, f4, f1
    lwz r4, 0x3c(r28)
    stfs f1, 0x38(r4)
    lwz r4, 0x3c(r28)
    stfs f0, 0x1a4(r4)
    lwz r4, 0x3c(r28)
    lwz r0, 0xb4(r4)
    ori r0, r0, 0x4
    stw r0, 0xb4(r4)
    lwz r4, 0x3c(r28)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x4
    stw r0, 0x0(r4)
    lwz r4, 0x3c(r28)
    lwz r0, 0x168(r4)
    ori r0, r0, 0x4
    stw r0, 0x168(r4)
    lwz r4, 0x1b0(r29)
    lwz r0, 0x24(r31)
    lfs f8, 0x1c(r27)
    subf r4, r4, r0
    lwz r6, lbl_8027703C(r13)
    addi r0, r4, 0x2
    lfs f0, 0x70(r31)
    srawi r5, r0, 2
    lfs f4, 0x74(r31)
    rlwinm r0, r5, 2, 16, 29
    lfs f9, 0xc(r27)
    lfsx f1, r6, r0
    addi r4, r5, 0x1000
    rlwinm r0, r4, 2, 16, 29
    lfs f6, 0x6c(r31)
    fmuls f3, f4, f1
    lfsx f5, r6, r0
    fadds f2, f8, f0
    lfs f7, 0x2c(r27)
    fneg f1, f1
    stfs f8, 0xc(r1)
    fmuls f0, f4, f5
    stfs f9, 0x8(r1)
    fmadds f3, f6, f5, f3
    stfs f7, 0x10(r1)
    fmadds f0, f6, f1, f0
    fadds f1, f9, f3
    stfs f2, 0xc(r1)
    fadds f0, f7, f0
    stfs f1, 0x3c(r31)
    stfs f2, 0x40(r31)
    stfs f0, 0x44(r31)
    lwz r4, 0x3c(r28)
    stfs f1, 0x8(r1)
    addi r4, r4, 0x74
    stfs f0, 0x10(r1)
    bl PSMTXCopy
    lwz r5, 0x3c(r28)
    li r0, 0x0
    lfs f0, lbl_8027AEC8(r2)
    mr r3, r27
    lwz r4, 0x0(r5)
    ori r4, r4, 0x20
    stw r4, 0x0(r5)
    lwz r6, 0x1b0(r29)
    lwz r5, 0x24(r31)
    lwz r4, 0x28(r31)
    subf r5, r6, r5
    lwz r6, lbl_8027703C(r13)
    addi r5, r5, 0x2
    addi r4, r4, 0x2
    srawi r8, r5, 2
    lfs f2, 0x38(r31)
    rlwinm r5, r8, 2, 16, 29
    srawi r4, r4, 2
    lfsx f1, r6, r5
    addi r5, r4, 0x1000
    rlwinm r7, r4, 2, 16, 29
    addi r4, r8, 0x1000
    fmuls f2, f2, f1
    lfsx f1, r6, r7
    rlwinm r5, r5, 2, 16, 29
    rlwinm r4, r4, 2, 16, 29
    fmuls f1, f2, f1
    stfs f1, 0x54(r31)
    lwz r6, lbl_8027703C(r13)
    lfs f2, 0x38(r31)
    lfsx f1, r6, r5
    fneg f1, f1
    fmuls f1, f2, f1
    stfs f1, 0x58(r31)
    lwz r5, lbl_8027703C(r13)
    lfs f3, 0x38(r31)
    lfsx f2, r5, r4
    lfsx f1, r5, r7
    fmuls f2, f3, f2
    fmuls f1, f2, f1
    stfs f1, 0x5c(r31)
    lwz r5, 0x1b0(r29)
    lwz r4, 0x24(r31)
    subf r4, r5, r4
    stw r4, 0x2c(r31)
    lwz r4, 0x28(r31)
    stw r4, 0x30(r31)
    lwz r4, 0x2c(r31)
    neg r4, r4
    stw r4, 0x30(r26)
    stw r0, 0x34(r26)
    stw r0, 0x38(r26)
    lwz r4, 0x58(r26)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    lbz r4, 0x8(r31)
    li r5, 0x7
    lwz r3, 0x978(r29)
    addi r4, r4, 0x4
    bl psCreateGeneratorID
    mr. r26, r3
    beq lbl_8013F188
    li r4, 0x0
    bl psAddGeneratorAppSRT
    lwz r0, 0x30(r31)
    lis r4, 0x4330
    lwz r6, 0x2c(r31)
    subfic r0, r0, 0x4000
    lfs f0, lbl_8027AEC8(r2)
    xoris r5, r0, 0x8000
    xoris r0, r6, 0x8000
    stw r5, 0x54(r1)
    lfd f3, lbl_8027AF00(r2)
    stw r4, 0x50(r1)
    lfs f4, lbl_8027AF08(r2)
    lfd f1, 0x50(r1)
    stw r0, 0x4c(r1)
    fsubs f1, f1, f3
    stw r4, 0x48(r1)
    fmuls f2, f4, f1
    lfd f1, 0x48(r1)
    stfs f0, 0x10(r1)
    fsubs f1, f1, f3
    stfs f2, 0x14(r3)
    fmuls f1, f4, f1
    stfs f2, 0x8(r1)
    stfs f1, 0x18(r3)
    stfs f0, 0x1c(r3)
    lfs f0, 0x3c(r31)
    stfs f1, 0xc(r1)
    stfs f0, 0x8(r3)
    lfs f0, 0x40(r31)
    stfs f0, 0xc(r3)
    lfs f0, 0x44(r31)
    stfs f0, 0x10(r3)
    stw r26, 0x94(r31)
    stw r3, 0x9c(r31)
    b lbl_8013F188
lbl_8013F0E8:
    mr r3, r31
    bl fn_8010C448
    lwz r3, 0x9c(r31)
    lfs f0, 0x3c(r31)
    stfs f0, 0x8(r3)
    lfs f0, 0x40(r31)
    stfs f0, 0xc(r3)
    lfs f0, 0x44(r31)
    stfs f0, 0x10(r3)
    b lbl_8013F188
lbl_8013F110:
    lwz r3, 0x94(r31)
    cmplwi r3, 0x0
    beq lbl_8013F188
    li r0, 0x1
    sth r0, 0x14(r3)
    b lbl_8013F188
lbl_8013F128:
    lwz r3, 0xc0(r26)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r26)
    bgt lbl_8013F188
    lwz r0, 0xbc(r26)
    stw r0, 0xb8(r26)
    b lbl_8013F188
lbl_8013F144:
    lwz r3, 0x9c(r31)
    lfs f0, 0x3c(r31)
    stfs f0, 0x8(r3)
    lfs f0, 0x40(r31)
    stfs f0, 0xc(r3)
    lfs f0, 0x44(r31)
    stfs f0, 0x10(r3)
    lwz r3, 0x94(r31)
    cmplwi r3, 0x0
    beq lbl_8013F174
    li r0, 0x1
    sth r0, 0x14(r3)
lbl_8013F174:
    li r0, 0xf1
    stw r0, 0xb8(r26)
lbl_8013F17C:
    li r0, -0x1
    li r30, 0x1
    stw r0, 0xb8(r26)
lbl_8013F188:
    mr r3, r30
    lmw r26, 0x58(r1)
    lwz r0, 0x74(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}

asm void fn_8013F1A0() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r5, lbl_802261D8@ha
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    mr r30, r4
    stw r29, 0x24(r1)
    lwz r31, 0x4(r3)
    addi r3, r5, lbl_802261D8@l
    lwz r0, 0x90(r3)
    cmpwi r0, 0x17
    beq lbl_8013F318
    lwz r3, 0x978(r31)
    li r4, 0x1
    li r5, 0x12
    bl psCreateGeneratorID
    cmplwi r3, 0x0
    beq lbl_8013F274
    li r4, 0x1
    bl psAddGeneratorAppSRT
    lfs f0, 0x0(r30)
    mr r29, r3
    li r3, 0x0
    stfs f0, 0x8(r29)
    lfs f0, 0x4(r30)
    stfs f0, 0xc(r29)
    lfs f0, 0x8(r30)
    stfs f0, 0x10(r29)
    bl fn_80062090
    stfs f1, 0xc(r29)
    lis r0, 0x4330
    lfs f4, lbl_8027AEC8(r2)
    lwz r3, 0x1b0(r31)
    stw r0, 0x18(r1)
    neg r0, r3
    lfd f2, lbl_8027AF00(r2)
    xoris r0, r0, 0x8000
    lfs f3, lbl_8027AF08(r2)
    stw r0, 0x1c(r1)
    lfs f0, lbl_8027AF0C(r2)
    lfd f1, 0x18(r1)
    stfs f4, 0x14(r29)
    fsubs f1, f1, f2
    stfs f4, 0x8(r1)
    fmuls f1, f3, f1
    stfs f4, 0x10(r1)
    stfs f1, 0x18(r29)
    stfs f4, 0x1c(r29)
    stfs f0, 0x24(r29)
    stfs f0, 0x28(r29)
    stfs f1, 0xc(r1)
    stfs f0, 0x2c(r29)
lbl_8013F274:
    lwz r3, 0x978(r31)
    li r4, 0x1
    li r5, 0x9
    bl psCreateGeneratorID
    cmplwi r3, 0x0
    beq lbl_8013F504
    li r4, 0x1
    bl psAddGeneratorAppSRT
    lfs f0, 0x0(r30)
    mr r29, r3
    li r3, 0x0
    stfs f0, 0x8(r29)
    lfs f0, 0x4(r30)
    stfs f0, 0xc(r29)
    lfs f0, 0x8(r30)
    stfs f0, 0x10(r29)
    bl fn_80062090
    stfs f1, 0xc(r29)
    lis r0, 0x4330
    lfs f4, lbl_8027AEC8(r2)
    lwz r3, 0x1b0(r31)
    stw r0, 0x18(r1)
    neg r0, r3
    lfd f2, lbl_8027AF00(r2)
    xoris r0, r0, 0x8000
    lfs f3, lbl_8027AF08(r2)
    stw r0, 0x1c(r1)
    lfs f0, lbl_8027AECC(r2)
    lfd f1, 0x18(r1)
    stfs f4, 0x14(r29)
    fsubs f1, f1, f2
    stfs f4, 0x8(r1)
    fmuls f1, f3, f1
    stfs f4, 0x10(r1)
    stfs f1, 0x18(r29)
    stfs f4, 0x1c(r29)
    stfs f0, 0x24(r29)
    stfs f0, 0x28(r29)
    stfs f1, 0xc(r1)
    stfs f0, 0x2c(r29)
    b lbl_8013F504
lbl_8013F318:
    lwz r3, 0x978(r31)
    li r4, 0x1
    li r5, 0x12
    bl psCreateGeneratorID
    cmplwi r3, 0x0
    beq lbl_8013F3B8
    li r4, 0x1
    bl psAddGeneratorAppSRT
    lfs f0, 0x0(r30)
    mr r29, r3
    li r3, 0x0
    stfs f0, 0x8(r29)
    lfs f0, 0x4(r30)
    stfs f0, 0xc(r29)
    lfs f0, 0x8(r30)
    stfs f0, 0x10(r29)
    bl fn_80062090
    stfs f1, 0xc(r29)
    lis r0, 0x4330
    lfs f4, lbl_8027AEC8(r2)
    lwz r3, 0x1b0(r31)
    stw r0, 0x18(r1)
    neg r0, r3
    lfd f2, lbl_8027AF00(r2)
    xoris r0, r0, 0x8000
    lfs f3, lbl_8027AF08(r2)
    stw r0, 0x1c(r1)
    lfs f0, lbl_8027AF0C(r2)
    lfd f1, 0x18(r1)
    stfs f4, 0x14(r29)
    fsubs f1, f1, f2
    stfs f4, 0x8(r1)
    fmuls f1, f3, f1
    stfs f4, 0x10(r1)
    stfs f1, 0x18(r29)
    stfs f4, 0x1c(r29)
    stfs f0, 0x24(r29)
    stfs f0, 0x28(r29)
    stfs f1, 0xc(r1)
    stfs f0, 0x2c(r29)
lbl_8013F3B8:
    lwz r3, 0x978(r31)
    li r4, 0x1
    li r5, 0x9
    bl psCreateGeneratorID
    cmplwi r3, 0x0
    beq lbl_8013F458
    li r4, 0x1
    bl psAddGeneratorAppSRT
    lfs f0, 0x0(r30)
    mr r29, r3
    li r3, 0x0
    stfs f0, 0x8(r29)
    lfs f0, 0x4(r30)
    stfs f0, 0xc(r29)
    lfs f0, 0x8(r30)
    stfs f0, 0x10(r29)
    bl fn_80062090
    stfs f1, 0xc(r29)
    lis r0, 0x4330
    lfs f4, lbl_8027AEC8(r2)
    lwz r3, 0x1b0(r31)
    stw r0, 0x18(r1)
    neg r0, r3
    lfd f2, lbl_8027AF00(r2)
    xoris r0, r0, 0x8000
    lfs f3, lbl_8027AF08(r2)
    stw r0, 0x1c(r1)
    lfs f0, lbl_8027AECC(r2)
    lfd f1, 0x18(r1)
    stfs f4, 0x14(r29)
    fsubs f1, f1, f2
    stfs f4, 0x8(r1)
    fmuls f1, f3, f1
    stfs f4, 0x10(r1)
    stfs f1, 0x18(r29)
    stfs f4, 0x1c(r29)
    stfs f0, 0x24(r29)
    stfs f0, 0x28(r29)
    stfs f1, 0xc(r1)
    stfs f0, 0x2c(r29)
lbl_8013F458:
    bl get_disable_water
    cmpwi r3, 0x0
    bne lbl_8013F504
    lwz r3, 0x978(r31)
    li r4, 0x3
    li r5, 0x1
    bl psCreateGeneratorID
    cmplwi r3, 0x0
    beq lbl_8013F504
    li r4, 0x1
    bl psAddGeneratorAppSRT
    lfs f0, 0x0(r30)
    mr r29, r3
    li r3, 0x0
    stfs f0, 0x8(r29)
    lfs f0, 0x4(r30)
    stfs f0, 0xc(r29)
    lfs f0, 0x8(r30)
    stfs f0, 0x10(r29)
    bl fn_80062090
    stfs f1, 0xc(r29)
    lis r0, 0x4330
    lfs f4, lbl_8027AEC8(r2)
    lwz r3, 0x1b0(r31)
    stw r0, 0x18(r1)
    neg r0, r3
    lfd f2, lbl_8027AF00(r2)
    xoris r0, r0, 0x8000
    lfs f3, lbl_8027AF08(r2)
    stw r0, 0x1c(r1)
    lfs f0, lbl_8027AECC(r2)
    lfd f1, 0x18(r1)
    stfs f4, 0x14(r29)
    fsubs f1, f1, f2
    stfs f4, 0x8(r1)
    fmuls f1, f3, f1
    stfs f4, 0x10(r1)
    stfs f1, 0x18(r29)
    stfs f4, 0x1c(r29)
    stfs f0, 0x24(r29)
    stfs f0, 0x28(r29)
    stfs f1, 0xc(r1)
    stfs f0, 0x2c(r29)
lbl_8013F504:
    lwz r3, 0x978(r31)
    li r4, 0x1
    li r5, 0x15
    bl psCreateGeneratorID
    cmplwi r3, 0x0
    beq lbl_8013F5A4
    li r4, 0x1
    bl psAddGeneratorAppSRT
    lfs f0, 0x0(r30)
    mr r29, r3
    li r3, 0x0
    stfs f0, 0x8(r29)
    lfs f0, 0x4(r30)
    stfs f0, 0xc(r29)
    lfs f0, 0x8(r30)
    stfs f0, 0x10(r29)
    bl fn_80062090
    stfs f1, 0xc(r29)
    lis r0, 0x4330
    lfs f4, lbl_8027AEC8(r2)
    lwz r3, 0x1b0(r31)
    stw r0, 0x18(r1)
    neg r0, r3
    lfd f2, lbl_8027AF00(r2)
    xoris r0, r0, 0x8000
    lfs f3, lbl_8027AF08(r2)
    stw r0, 0x1c(r1)
    lfs f0, lbl_8027AF10(r2)
    lfd f1, 0x18(r1)
    stfs f4, 0x14(r29)
    fsubs f1, f1, f2
    stfs f4, 0x8(r1)
    fmuls f1, f3, f1
    stfs f4, 0x10(r1)
    stfs f1, 0x18(r29)
    stfs f4, 0x1c(r29)
    stfs f0, 0x24(r29)
    stfs f0, 0x28(r29)
    stfs f1, 0xc(r1)
    stfs f0, 0x2c(r29)
lbl_8013F5A4:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8013F5C0() {
    nofralloc
    stwu r1, -0xb0(r1)
    mflr r0
    stw r0, 0xb4(r1)
    stfd f31, 0xa0(r1)
    psq_st f31, 0xa8(r1), 0, 0
    stmw r25, 0x84(r1)
    mr r26, r3
    li r28, 0x0
    lwz r0, 0xb8(r3)
    addi r31, r26, 0xc4
    lwz r30, 0xd8(r3)
    cmpwi r0, 0x50
    lwz r29, 0xc8(r3)
    beq lbl_8013F9B4
    bge lbl_8013F620
    cmpwi r0, 0xa
    beq lbl_8013F8DC
    bge lbl_8013F614
    cmpwi r0, 0x0
    beq lbl_8013F648
    b lbl_8013FA08
lbl_8013F614:
    cmpwi r0, 0x32
    beq lbl_8013FA08
    b lbl_8013FA08
lbl_8013F620:
    cmpwi r0, 0xf0
    beq lbl_8013F9F4
    bge lbl_8013F63C
    cmpwi r0, 0xee
    beq lbl_8013FA08
    bge lbl_8013F9D8
    b lbl_8013FA08
lbl_8013F63C:
    cmpwi r0, 0xf2
    bge lbl_8013FA08
    b lbl_8013F9FC
lbl_8013F648:
    lwz r3, 0x114(r29)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8013F66C
    lwz r3, 0x1b0(r29)
    lwz r0, 0x24(r31)
    add r0, r3, r0
    neg r27, r0
    b lbl_8013F678
lbl_8013F66C:
    lwz r3, 0x1b0(r29)
    lwz r0, 0x24(r31)
    subf r27, r3, r0
lbl_8013F678:
    lwz r0, 0x28(r31)
    addi r3, r1, 0x50
    subfic r25, r0, 0x4000
    bl PSMTXIdentity
    addi r0, r25, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x20
    addi r0, r5, 0x1000
    li r4, 0x58
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x50
    addi r3, r1, 0x20
    mr r5, r4
    bl PSMTXConcat
    addi r0, r27, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x20
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x50
    addi r3, r1, 0x20
    mr r5, r4
    bl PSMTXConcat
    lwz r3, 0x114(r29)
    li r6, -0x1
    lha r5, 0x1c(r31)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lwz r0, 0x1b0(r29)
    lfs f5, 0xc(r3)
    neg r4, r0
    lfs f4, 0x1c(r3)
    addi r0, r4, 0x2
    lfs f3, 0x2c(r3)
    srawi r3, r0, 2
    lwz r4, lbl_8027703C(r13)
    rlwinm r0, r3, 2, 16, 29
    lfs f1, 0x74(r31)
    lfsx f0, r4, r0
    addi r0, r3, 0x1000
    rlwinm r0, r0, 2, 16, 29
    lfs f2, 0x6c(r31)
    fmuls f0, f1, f0
    lfsx f1, r4, r0
    stfs f5, 0x14(r1)
    li r3, 0x0
    fmadds f0, f2, f1, f0
    stfs f4, 0x18(r1)
    stfs f3, 0x1c(r1)
    fadds f0, f5, f0
    stfs f0, 0x14(r1)
    bl fn_80062090
    lwz r0, 0x1b0(r29)
    addi r3, r1, 0x20
    lfs f0, 0x70(r31)
    neg r4, r0
    lwz r5, lbl_8027703C(r13)
    addi r0, r4, 0x2
    fadds f2, f0, f1
    srawi r4, r0, 2
    lfs f1, 0x74(r31)
    addi r0, r4, 0x1000
    lfs f4, 0x6c(r31)
    rlwinm r4, r4, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f3, r5, r4
    lfsx f0, r5, r0
    fneg f3, f3
    lfs f5, 0x1c(r1)
    fmuls f0, f1, f0
    stfs f2, 0x18(r1)
    lfs f1, 0x14(r1)
    fmadds f0, f4, f3, f0
    fadds f3, f5, f0
    stfs f3, 0x1c(r1)
    bl PSMTXTrans
    addi r4, r1, 0x50
    addi r3, r1, 0x20
    mr r5, r4
    bl PSMTXConcat
    lfs f0, 0x14(r1)
    addi r3, r1, 0x50
    lfs f1, 0x18(r1)
    stfs f0, 0x3c(r31)
    lfs f0, 0x1c(r1)
    stfs f1, 0x40(r31)
    stfs f0, 0x44(r31)
    lwz r4, 0x3c(r30)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r4, 0x3c(r30)
    li r0, 0x0
    lwz r3, 0x0(r4)
    ori r3, r3, 0x20
    stw r3, 0x0(r4)
    lwz r4, 0x1b0(r29)
    lwz r3, 0x28(r31)
    neg r4, r4
    lwz r5, lbl_8027703C(r13)
    addi r4, r4, 0x2
    addi r3, r3, 0x2
    rlwinm r4, r4, 0, 16, 29
    lfs f1, 0x38(r31)
    lfsx f0, r5, r4
    srawi r4, r3, 2
    addi r3, r4, 0x1000
    rlwinm r6, r4, 2, 16, 29
    fmuls f1, f1, f0
    lfsx f0, r5, r6
    rlwinm r3, r3, 2, 16, 29
    fmuls f0, f1, f0
    stfs f0, 0x54(r31)
    lwz r4, lbl_8027703C(r13)
    lfs f1, 0x38(r31)
    lfsx f0, r4, r3
    fneg f0, f0
    fmuls f0, f1, f0
    stfs f0, 0x58(r31)
    lwz r3, 0x1b0(r29)
    lwz r4, lbl_8027703C(r13)
    neg r3, r3
    lfs f2, 0x38(r31)
    addi r3, r3, 0x2
    lfsx f0, r4, r6
    srawi r3, r3, 2
    addi r3, r3, 0x1000
    rlwinm r3, r3, 2, 16, 29
    lfsx f1, r4, r3
    fmuls f1, f2, f1
    fmuls f0, f1, f0
    stfs f0, 0x5c(r31)
    stw r27, 0x2c(r31)
    lwz r3, 0x28(r31)
    stw r3, 0x30(r31)
    lwz r3, 0x2c(r31)
    neg r3, r3
    stw r3, 0x30(r26)
    stw r0, 0x34(r26)
    stw r0, 0x38(r26)
    stw r0, 0xbc(r31)
    stw r0, 0xc0(r31)
    b lbl_8013FA08
lbl_8013F8DC:
    li r3, 0x2
    bl fn_80108C7C
    lwz r3, 0x14(r31)
    fmr f31, f1
    lwz r3, 0x3c(r3)
    lwz r3, 0x594(r3)
    lfs f0, 0x50(r3)
    stfs f0, 0x8(r1)
    lfs f0, 0x60(r3)
    stfs f0, 0xc(r1)
    lfs f0, 0x70(r3)
    stfs f0, 0x10(r1)
    lfs f1, 0x40(r31)
    lfs f0, 0xc8(r31)
    fcmpo cr0, f1, f0
    bge lbl_8013F984
    mr r3, r31
    bl fn_8010C448
    lfs f1, 0xc(r1)
    lfs f0, lbl_8027AEC8(r2)
    fadds f1, f1, f31
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_8013FA08
    lwz r0, 0xbc(r31)
    cmpwi r0, 0x0
    bne lbl_8013FA08
    mr r3, r31
    addi r4, r1, 0x8
    bl fn_8013F1A0
    lwz r3, 0x858(r29)
    li r4, -0x1
    srwi r0, r3, 31
    add r0, r0, r3
    srawi r3, r0, 1
    bl fn_8001E990
    li r3, 0xb48
    li r4, 0x1e
    bl play_hiki_or_hiki2_sound
    li r0, 0x1
    stw r0, 0xbc(r31)
    b lbl_8013FA08
lbl_8013F984:
    lwz r3, 0xc0(r31)
    addi r0, r3, 0x1
    stw r0, 0xc0(r31)
    lwz r0, 0xc0(r31)
    cmpwi r0, 0x5
    ble lbl_8013FA08
    mr r3, r31
    addi r4, r1, 0x8
    bl fn_8013F1A0
    li r0, 0xee
    stw r0, 0xb8(r26)
    b lbl_8013FA08
lbl_8013F9B4:
    lwz r0, 0x28(r31)
    mr r3, r29
    lwz r5, 0x2c(r31)
    addi r4, r31, 0x3c
    lfs f1, 0x34(r31)
    subfic r6, r0, 0x4000
    li r7, 0xf
    bl fn_801295E4
    b lbl_8013F9F4
lbl_8013F9D8:
    lwz r3, 0xc0(r26)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r26)
    bgt lbl_8013FA08
    lwz r0, 0xbc(r26)
    stw r0, 0xb8(r26)
    b lbl_8013FA08
lbl_8013F9F4:
    li r0, 0xf1
    stw r0, 0xb8(r26)
lbl_8013F9FC:
    li r0, -0x1
    li r28, 0x1
    stw r0, 0xb8(r26)
lbl_8013FA08:
    mr r3, r28
    psq_l f31, 0xa8(r1), 0, 0
    lfd f31, 0xa0(r1)
    lmw r25, 0x84(r1)
    lwz r0, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void fn_8013FA28() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stmw r24, 0x80(r1)
    mr r24, r3
    li r30, 0x0
    addi r31, r24, 0xc4
    lwz r0, 0xb8(r3)
    cmpwi r0, 0x32
    beq lbl_8013FE30
    bge lbl_8013FA78
    cmpwi r0, 0xa
    beq lbl_8013FDF4
    bge lbl_8013FA6C
    cmpwi r0, 0x0
    beq lbl_8013FAA4
    b lbl_8013FE30
lbl_8013FA6C:
    cmpwi r0, 0x2a
    bge lbl_8013FE30
    b lbl_8013FE30
lbl_8013FA78:
    cmpwi r0, 0xef
    beq lbl_8013FE00
    bge lbl_8013FA94
    cmpwi r0, 0x3c
    beq lbl_8013FE30
    blt lbl_8013FE30
    b lbl_8013FE30
lbl_8013FA94:
    cmpwi r0, 0xf1
    beq lbl_8013FE24
    bge lbl_8013FE30
    b lbl_8013FE1C
lbl_8013FAA4:
    lwz r29, 0x4(r31)
    lwz r28, 0x14(r31)
    lwz r3, 0x114(r29)
    lha r5, 0x1c(r31)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r31)
    bl fn_80114B0C
    mr r0, r3
    addi r3, r1, 0x44
    mr r27, r0
    bl PSMTXIdentity
    lwz r0, 0x28(r31)
    lwz r4, 0x1b0(r29)
    lwz r3, 0x24(r31)
    subfic r26, r0, 0x4000
    subf r25, r4, r3
    bl HSD_Rand
    rlwinm r0, r3, 1, 15, 30
    srawi r0, r0, 16
    addze. r0, r0
    bne lbl_8013FB0C
    bl HSD_Rand
    rlwinm r0, r3, 15, 1, 16
    srawi r0, r0, 16
    addze r3, r0
    b lbl_8013FB20
lbl_8013FB0C:
    bl HSD_Rand
    rlwinm r0, r3, 15, 1, 16
    srawi r0, r0, 16
    addze r0, r0
    neg r3, r0
lbl_8013FB20:
    addi r0, r3, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x5a
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    addi r0, r26, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x58
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    addi r0, r25, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lwz r4, 0x1b0(r29)
    addi r3, r1, 0x14
    lwz r0, 0x24(r31)
    lfs f7, 0x1c(r27)
    subf r4, r4, r0
    lfs f0, 0x70(r31)
    addi r0, r4, 0x2
    lfs f8, 0xc(r27)
    srawi r5, r0, 2
    lwz r6, lbl_8027703C(r13)
    addi r0, r5, 0x1000
    fadds f2, f7, f0
    rlwinm r4, r0, 2, 16, 29
    lfs f0, 0x74(r31)
    rlwinm r0, r5, 2, 16, 29
    lfsx f4, r6, r4
    lfsx f3, r6, r0
    lfs f5, 0x6c(r31)
    fneg f1, f3
    lfs f6, 0x2c(r27)
    fmuls f3, f0, f3
    stfs f7, 0xc(r1)
    fmuls f0, f0, f4
    stfs f8, 0x8(r1)
    fmadds f3, f5, f4, f3
    fmadds f0, f5, f1, f0
    stfs f6, 0x10(r1)
    fadds f1, f8, f3
    stfs f2, 0xc(r1)
    fadds f3, f6, f0
    stfs f1, 0x8(r1)
    stfs f3, 0x10(r1)
    bl PSMTXTrans
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lfs f0, 0x8(r1)
    addi r3, r1, 0x44
    lfs f1, 0xc(r1)
    stfs f0, 0x3c(r31)
    lfs f0, 0x10(r1)
    stfs f1, 0x40(r31)
    stfs f0, 0x44(r31)
    lwz r4, 0x3c(r28)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r5, 0x3c(r28)
    li r0, 0x0
    lfs f0, lbl_8027AEC8(r2)
    mr r3, r27
    lwz r4, 0x0(r5)
    ori r4, r4, 0x20
    stw r4, 0x0(r5)
    lwz r6, 0x1b0(r29)
    lwz r5, 0x24(r31)
    lwz r4, 0x28(r31)
    subf r5, r6, r5
    lwz r6, lbl_8027703C(r13)
    addi r5, r5, 0x2
    addi r4, r4, 0x2
    srawi r8, r5, 2
    lfs f2, 0x38(r31)
    rlwinm r5, r8, 2, 16, 29
    srawi r4, r4, 2
    lfsx f1, r6, r5
    addi r5, r4, 0x1000
    rlwinm r7, r4, 2, 16, 29
    addi r4, r8, 0x1000
    fmuls f2, f2, f1
    lfsx f1, r6, r7
    rlwinm r5, r5, 2, 16, 29
    rlwinm r4, r4, 2, 16, 29
    fmuls f1, f2, f1
    stfs f1, 0x54(r31)
    lwz r6, lbl_8027703C(r13)
    lfs f2, 0x38(r31)
    lfsx f1, r6, r5
    fneg f1, f1
    fmuls f1, f2, f1
    stfs f1, 0x58(r31)
    lwz r5, lbl_8027703C(r13)
    lfs f3, 0x38(r31)
    lfsx f2, r5, r4
    lfsx f1, r5, r7
    fmuls f2, f3, f2
    fmuls f1, f2, f1
    stfs f1, 0x5c(r31)
    lwz r5, 0x1b0(r29)
    lwz r4, 0x24(r31)
    subf r4, r5, r4
    stw r4, 0x2c(r31)
    lwz r4, 0x28(r31)
    stw r4, 0x30(r31)
    lwz r4, 0x2c(r31)
    neg r4, r4
    stw r4, 0x30(r24)
    stw r0, 0x34(r24)
    stw r0, 0x38(r24)
    lwz r4, 0x58(r24)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    lwz r0, 0x0(r28)
    li r5, 0x0
    li r4, 0x0
    ori r0, r0, 0x40
    stw r0, 0x0(r28)
    b lbl_8013FDC8
lbl_8013FDB0:
    lwz r3, 0x3c(r28)
    addi r5, r5, 0x1
    lwzx r0, r3, r4
    ori r0, r0, 0x2
    stwx r0, r3, r4
    addi r4, r4, 0xb4
lbl_8013FDC8:
    lwz r0, 0x38(r28)
    cmpw r5, r0
    blt lbl_8013FDB0
    lwz r4, 0x3c(r28)
    mr r3, r28
    lfs f1, lbl_8027AEC8(r2)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x0(r4)
    bl fn_80063EE4
    b lbl_8013FE30
lbl_8013FDF4:
    mr r3, r31
    bl fn_801062B0
    b lbl_8013FE30
lbl_8013FE00:
    lwz r3, 0xc0(r24)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r24)
    bgt lbl_8013FE30
    lwz r0, 0xbc(r24)
    stw r0, 0xb8(r24)
    b lbl_8013FE30
lbl_8013FE1C:
    li r0, 0xf1
    stw r0, 0xb8(r24)
lbl_8013FE24:
    li r0, -0x1
    li r30, 0x1
    stw r0, 0xb8(r24)
lbl_8013FE30:
    mr r3, r30
    lmw r24, 0x80(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_8013FE48() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stmw r25, 0x84(r1)
    mr r28, r3
    li r29, 0x0
    lwz r0, 0xb8(r3)
    lwz r31, 0xc8(r3)
    cmpwi r0, 0x3c
    lwz r30, 0x68(r3)
    beq lbl_8014047C
    bge lbl_8013FEA8
    cmpwi r0, 0x28
    beq lbl_8014047C
    bge lbl_8013FE9C
    cmpwi r0, 0xa
    beq lbl_80140248
    bge lbl_8014047C
    cmpwi r0, 0x0
    beq lbl_8013FED4
    b lbl_8014047C
lbl_8013FE9C:
    cmpwi r0, 0x32
    beq lbl_8014047C
    b lbl_8014047C
lbl_8013FEA8:
    cmpwi r0, 0xef
    beq lbl_8014044C
    bge lbl_8013FEC4
    cmpwi r0, 0x50
    beq lbl_8014036C
    blt lbl_8014047C
    b lbl_8014047C
lbl_8013FEC4:
    cmpwi r0, 0xf1
    beq lbl_80140470
    bge lbl_8014047C
    b lbl_80140468
lbl_8013FED4:
    lis r3, lbl_802261D8@ha
    lwz r4, 0x40(r31)
    addi r3, r3, lbl_802261D8@l
    lwz r30, 0xd8(r28)
    lwz r0, 0x8(r3)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_8013FF10
    lwz r0, 0x188(r28)
    cmpwi r0, 0x0
    bne lbl_80140468
    cmplwi r4, 0x0
    beq lbl_80140468
    lwz r0, 0x4(r4)
    stw r0, 0x188(r28)
    b lbl_8013FFEC
lbl_8013FF10:
    lis r3, lbl_802261C8@ha
    li r0, 0x2
    addi r4, r3, lbl_802261C8@l
    li r7, 0x0
    mtctr r0
lbl_8013FF24:
    lwz r0, 0x970(r31)
    lwz r3, 0x0(r4)
    cmplw r0, r3
    beq lbl_8013FF80
    lwz r6, 0xc(r3)
    b lbl_8013FF78
lbl_8013FF3C:
    lwz r5, 0x0(r6)
    cmplwi r5, 0x0
    beq lbl_8013FF74
    lwz r3, 0x0(r5)
    rlwinm. r0, r3, 0, 7, 7
    bne lbl_8013FF74
    clrlwi. r0, r3, 31
    beq lbl_8013FF74
    rlwinm. r0, r3, 0, 27, 27
    bne lbl_8013FF74
    lwz r3, 0x4(r5)
    lwz r0, 0x188(r28)
    cmpw r3, r0
    beq lbl_8013FFEC
lbl_8013FF74:
    lwz r6, 0xc(r6)
lbl_8013FF78:
    cmplwi r6, 0x0
    bne lbl_8013FF3C
lbl_8013FF80:
    lwz r0, 0x970(r31)
    lwzu r3, 0x4(r4)
    cmplw r0, r3
    beq lbl_8013FFDC
    lwz r6, 0xc(r3)
    b lbl_8013FFD4
lbl_8013FF98:
    lwz r5, 0x0(r6)
    cmplwi r5, 0x0
    beq lbl_8013FFD0
    lwz r3, 0x0(r5)
    rlwinm. r0, r3, 0, 7, 7
    bne lbl_8013FFD0
    clrlwi. r0, r3, 31
    beq lbl_8013FFD0
    rlwinm. r0, r3, 0, 27, 27
    bne lbl_8013FFD0
    lwz r3, 0x4(r5)
    lwz r0, 0x188(r28)
    cmpw r3, r0
    beq lbl_8013FFEC
lbl_8013FFD0:
    lwz r6, 0xc(r6)
lbl_8013FFD4:
    cmplwi r6, 0x0
    bne lbl_8013FF98
lbl_8013FFDC:
    addi r4, r4, 0x4
    addi r7, r7, 0x1
    bdnz lbl_8013FF24
    b lbl_80140468
lbl_8013FFEC:
    lwz r0, 0xec(r28)
    addi r3, r1, 0x44
    lwz r5, 0x1b0(r31)
    lwz r4, 0xe8(r28)
    subfic r25, r0, 0x4000
    subf r26, r5, r4
    bl PSMTXIdentity
    addi r0, r25, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x58
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    addi r0, r26, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r27, r5, 2, 16, 29
    rlwinm r26, r0, 2, 16, 29
    lfsx f1, r6, r27
    lfsx f2, r6, r26
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lwz r3, 0x114(r31)
    lha r5, 0xe0(r28)
    lwz r4, 0x3c(r3)
    lha r6, 0xe2(r28)
    bl fn_80114B0C
    lwz r4, lbl_8027703C(r13)
    mr r25, r3
    lfs f5, 0xc(r25)
    li r3, 0x0
    lfs f1, 0x138(r28)
    lfsx f0, r4, r27
    lfs f4, 0x1c(r25)
    fmuls f0, f1, f0
    lfs f2, 0x130(r28)
    lfsx f1, r4, r26
    lfs f3, 0x2c(r25)
    fmadds f0, f2, f1, f0
    stfs f5, 0x8(r1)
    stfs f4, 0xc(r1)
    fadds f0, f5, f0
    stfs f3, 0x10(r1)
    stfs f0, 0x8(r1)
    bl fn_80062090
    lwz r4, lbl_8027703C(r13)
    frsp f2, f1
    stfs f1, 0xc(r1)
    addi r3, r1, 0x14
    lfsx f4, r4, r27
    lfs f3, 0x138(r28)
    lfsx f0, r4, r26
    fneg f4, f4
    lfs f5, 0x130(r28)
    fmuls f0, f3, f0
    lfs f3, 0x10(r1)
    lfs f1, 0x8(r1)
    fmadds f0, f5, f4, f0
    fadds f3, f3, f0
    stfs f3, 0x10(r1)
    bl PSMTXTrans
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lfs f0, 0x8(r1)
    addi r3, r1, 0x44
    lfs f1, 0xc(r1)
    stfs f0, 0x100(r28)
    lfs f0, 0x10(r1)
    stfs f1, 0x104(r28)
    stfs f0, 0x108(r28)
    lwz r4, 0x3c(r30)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r5, 0x3c(r30)
    li r0, 0x0
    lfs f0, lbl_8027AF18(r2)
    mr r3, r25
    lwz r4, 0x0(r5)
    ori r4, r4, 0x20
    stw r4, 0x0(r5)
    lwz r5, 0x1b0(r31)
    lwz r4, 0xe8(r28)
    subf r4, r5, r4
    stw r4, 0xf0(r28)
    lwz r4, 0xec(r28)
    stw r4, 0xf4(r28)
    lwz r4, 0xf0(r28)
    neg r4, r4
    stw r4, 0x30(r28)
    stw r0, 0x34(r28)
    stw r0, 0x38(r28)
    lwz r4, 0x58(r28)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    lwz r0, 0x180(r28)
    cmpwi r0, 0x0
    beq lbl_8014047C
    lwz r4, 0x4(r31)
    lis r3, lbl_8022342C@ha
    addi r30, r3, lbl_8022342C@l
    li r0, 0x47f
    addi r4, r4, 0x1
    stw r0, 0x58(r30)
    li r3, 0x800
    stw r4, 0x54(r30)
    lwz r0, 0x184(r28)
    stw r0, 0x64(r30)
    lwz r0, 0xd0(r28)
    stw r0, 0x68(r30)
    lwz r0, 0x188(r28)
    stw r0, 0x6c(r30)
    stw r28, 0x860(r30)
    lwz r0, 0x198(r28)
    stw r0, 0x864(r30)
    bl TskSendMsg
    lwz r3, 0x860(r30)
    li r0, 0x0
    stw r3, 0x198(r28)
    lwz r3, 0x198(r28)
    addi r3, r3, 0x98
    stw r3, 0x13c(r28)
    stw r0, 0x180(r28)
    b lbl_8014047C
lbl_80140248:
    lwz r0, 0x180(r28)
    cmpwi r0, 0x0
    beq lbl_80140298
    lwz r5, 0x4(r31)
    lis r3, lbl_8022342C@ha
    addi r4, r3, lbl_8022342C@l
    li r0, 0x47f
    addi r5, r5, 0x1
    stw r0, 0x58(r4)
    li r3, 0x800
    stw r5, 0x54(r4)
    lwz r0, 0x184(r28)
    stw r0, 0x64(r4)
    lwz r0, 0xd0(r28)
    stw r0, 0x68(r4)
    lwz r0, 0x198(r28)
    stw r0, 0x864(r4)
    bl TskSendMsg
    li r0, 0x0
    stw r0, 0x180(r28)
lbl_80140298:
    cmplwi r30, 0x0
    beq lbl_801402DC
    lwz r4, 0x198(r28)
    lwz r0, 0x24(r4)
    andi. r0, r0, 0x9
    bne lbl_801402DC
    lwz r0, 0x140(r30)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_801402C8
    lwz r0, 0x14c(r30)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_801402DC
lbl_801402C8:
    li r3, 0x9
    li r0, 0x50
    stw r3, 0x24(r4)
    stw r30, 0x13c(r4)
    stw r0, 0xb8(r28)
lbl_801402DC:
    lwz r3, 0x13c(r28)
    lfs f0, 0x0(r3)
    stfs f0, 0x100(r28)
    lfs f0, 0x4(r3)
    stfs f0, 0x104(r28)
    lfs f0, 0x8(r3)
    stfs f0, 0x108(r28)
    lwz r0, 0x1b0(r31)
    lwz r4, lbl_8027703C(r13)
    neg r3, r0
    lfs f1, 0x138(r28)
    addi r0, r3, 0x2
    lfs f2, 0x130(r28)
    srawi r3, r0, 2
    lfs f3, 0x100(r28)
    rlwinm r5, r3, 2, 16, 29
    lfsx f0, r4, r5
    addi r0, r3, 0x1000
    rlwinm r0, r0, 2, 16, 29
    fmuls f0, f1, f0
    lfsx f1, r4, r0
    fmadds f0, f2, f1, f0
    fadds f0, f3, f0
    stfs f0, 0x100(r28)
    lwz r3, lbl_8027703C(r13)
    lfs f1, 0x138(r28)
    lfsx f2, r3, r5
    lfsx f0, r3, r0
    fneg f2, f2
    lfs f3, 0x130(r28)
    fmuls f0, f1, f0
    lfs f1, 0x108(r28)
    fmadds f0, f3, f2, f0
    fadds f0, f1, f0
    stfs f0, 0x108(r28)
    b lbl_8014047C
lbl_8014036C:
    lwz r0, 0x180(r28)
    cmpwi r0, 0x0
    beq lbl_801403BC
    lwz r5, 0x4(r31)
    lis r3, lbl_8022342C@ha
    addi r4, r3, lbl_8022342C@l
    li r0, 0x47f
    addi r5, r5, 0x1
    stw r0, 0x58(r4)
    li r3, 0x800
    stw r5, 0x54(r4)
    lwz r0, 0x184(r28)
    stw r0, 0x64(r4)
    lwz r0, 0xd0(r28)
    stw r0, 0x68(r4)
    lwz r0, 0x198(r28)
    stw r0, 0x864(r4)
    bl TskSendMsg
    li r0, 0x0
    stw r0, 0x180(r28)
lbl_801403BC:
    lwz r3, 0x13c(r28)
    lfs f0, 0x0(r3)
    stfs f0, 0x100(r28)
    lfs f0, 0x4(r3)
    stfs f0, 0x104(r28)
    lfs f0, 0x8(r3)
    stfs f0, 0x108(r28)
    lwz r0, 0x1b0(r31)
    lwz r4, lbl_8027703C(r13)
    neg r3, r0
    lfs f1, 0x138(r28)
    addi r0, r3, 0x2
    lfs f2, 0x130(r28)
    srawi r3, r0, 2
    lfs f3, 0x100(r28)
    rlwinm r5, r3, 2, 16, 29
    lfsx f0, r4, r5
    addi r0, r3, 0x1000
    rlwinm r0, r0, 2, 16, 29
    fmuls f0, f1, f0
    lfsx f1, r4, r0
    fmadds f0, f2, f1, f0
    fadds f0, f3, f0
    stfs f0, 0x100(r28)
    lwz r3, lbl_8027703C(r13)
    lfs f1, 0x138(r28)
    lfsx f2, r3, r5
    lfsx f0, r3, r0
    fneg f2, f2
    lfs f3, 0x130(r28)
    fmuls f0, f1, f0
    lfs f1, 0x108(r28)
    fmadds f0, f3, f2, f0
    fadds f0, f1, f0
    stfs f0, 0x108(r28)
    b lbl_8014047C
lbl_8014044C:
    lwz r3, 0xc0(r28)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r28)
    bgt lbl_8014047C
    lwz r0, 0xbc(r28)
    stw r0, 0xb8(r28)
    b lbl_8014047C
lbl_80140468:
    li r0, 0xf1
    stw r0, 0xb8(r28)
lbl_80140470:
    li r0, -0x1
    li r29, 0x1
    stw r0, 0xb8(r28)
lbl_8014047C:
    mr r3, r29
    lmw r25, 0x84(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_80140494() {
    nofralloc
    stwu r1, -0x1a0(r1)
    mflr r0
    stw r0, 0x1a4(r1)
    stfd f31, 0x190(r1)
    psq_st f31, 0x198(r1), 0, 0
    stmw r25, 0x174(r1)
    mr r26, r3
    li r29, 0x0
    lwz r0, 0xb8(r3)
    addi r30, r26, 0xc4
    cmpwi r0, 0x28
    beq lbl_80140B30
    bge lbl_80140504
    cmpwi r0, 0xa
    beq lbl_801408D8
    bge lbl_801404EC
    cmpwi r0, 0x1
    beq lbl_8014069C
    bge lbl_80140B30
    cmpwi r0, 0x0
    bge lbl_80140540
    b lbl_80140B30
lbl_801404EC:
    cmpwi r0, 0x14
    beq lbl_80140964
    bge lbl_80140B30
    cmpwi r0, 0xf
    beq lbl_80140AB8
    b lbl_80140B30
lbl_80140504:
    cmpwi r0, 0xee
    beq lbl_80140B30
    bge lbl_80140528
    cmpwi r0, 0x3c
    beq lbl_80140AEC
    bge lbl_80140B30
    cmpwi r0, 0x32
    beq lbl_80140B30
    b lbl_80140B30
lbl_80140528:
    cmpwi r0, 0xf1
    beq lbl_80140B24
    bge lbl_80140B30
    cmpwi r0, 0xf0
    bge lbl_80140B1C
    b lbl_80140B00
lbl_80140540:
    lwz r3, 0x4(r30)
    lwz r31, 0x14(r30)
    lwz r3, 0x114(r3)
    lha r5, 0x1c(r30)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r30)
    bl fn_80114B0C
    addi r4, r1, 0x134
    mr r27, r3
    bl PSMTXCopy
    lwz r6, lbl_8027703C(r13)
    addi r3, r1, 0x104
    li r4, 0x5a
    addis r5, r6, 0x1
    lfs f1, 0x4000(r6)
    lfs f2, -0x8000(r5)
    bl PSMTXRotTrig
    addi r4, r1, 0x134
    addi r3, r1, 0x104
    mr r5, r4
    bl PSMTXConcat
    lfs f2, 0xc(r27)
    addi r3, r1, 0x134
    lfs f1, 0x1c(r27)
    lfs f0, 0x2c(r27)
    stfs f2, 0x38(r1)
    stfs f2, 0x3c(r30)
    stfs f1, 0x40(r30)
    stfs f0, 0x44(r30)
    lwz r4, 0x3c(r31)
    stfs f1, 0x3c(r1)
    addi r4, r4, 0x74
    stfs f0, 0x40(r1)
    bl PSMTXCopy
    lwz r5, 0x3c(r31)
    mr r3, r30
    lfs f1, lbl_8027AF1C(r2)
    li r4, 0x1
    lwz r0, 0x0(r5)
    ori r0, r0, 0x20
    stw r0, 0x0(r5)
    bl fn_8010C47C
    lwz r4, 0x58(r26)
    mr r3, r27
    lfs f0, lbl_8027AF18(r2)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    lwz r0, 0x0(r31)
    lfs f0, lbl_8027AF18(r2)
    ori r0, r0, 0x80
    stw r0, 0x0(r31)
    lwz r3, 0x3c(r31)
    stfs f0, 0x38(r3)
    lwz r3, 0x3c(r31)
    stfs f0, 0xe8(r3)
    lwz r3, 0x3c(r31)
    stfs f0, 0x1a4(r3)
    lwz r3, 0x3c(r31)
    stfs f0, 0x254(r3)
    lwz r3, 0x3c(r31)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x4
    stw r0, 0x0(r3)
    lwz r3, 0x3c(r31)
    lwz r0, 0xb4(r3)
    ori r0, r0, 0x4
    stw r0, 0xb4(r3)
    lwz r3, 0x3c(r31)
    lwz r0, 0x168(r3)
    ori r0, r0, 0x4
    stw r0, 0x168(r3)
    lwz r3, 0x3c(r31)
    lwz r0, 0x21c(r3)
    ori r0, r0, 0x4
    stw r0, 0x21c(r3)
    b lbl_80140B30
lbl_8014069C:
    lwz r28, 0x4(r30)
    lwz r27, 0x14(r30)
    lwz r3, 0x114(r28)
    lha r5, 0x1c(r30)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r30)
    bl fn_80114B0C
    mr r31, r3
    addi r3, r1, 0xd4
    bl PSMTXIdentity
    lwz r0, 0x28(r30)
    addi r3, r1, 0xa4
    lwz r6, 0x1b0(r28)
    li r4, 0x58
    subfic r5, r0, 0x4000
    lwz r8, lbl_8027703C(r13)
    addi r0, r5, 0x2
    lwz r5, 0x24(r30)
    srawi r7, r0, 2
    addi r0, r7, 0x1000
    subf r25, r6, r5
    rlwinm r5, r7, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r8, r5
    lfsx f2, r8, r0
    bl PSMTXRotTrig
    addi r4, r1, 0xd4
    addi r3, r1, 0xa4
    mr r5, r4
    bl PSMTXConcat
    addi r0, r25, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0xa4
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0xd4
    addi r3, r1, 0xa4
    mr r5, r4
    bl PSMTXConcat
    lwz r4, 0x1b0(r28)
    addi r3, r1, 0xd4
    lwz r0, 0x24(r30)
    lfs f9, 0xc(r31)
    subf r4, r4, r0
    lfs f8, 0x1c(r31)
    addi r0, r4, 0x2
    lwz r5, lbl_8027703C(r13)
    srawi r4, r0, 2
    lfs f2, 0x70(r30)
    rlwinm r0, r4, 2, 16, 29
    lfs f4, 0x74(r30)
    lfsx f0, r5, r0
    addi r0, r4, 0x1000
    rlwinm r0, r0, 2, 16, 29
    lfs f7, 0x2c(r31)
    fmuls f3, f4, f0
    lfsx f5, r5, r0
    lfs f6, 0x6c(r30)
    fneg f1, f0
    fmuls f0, f4, f5
    stfs f9, 0x2c(r1)
    fmadds f3, f6, f5, f3
    stfs f8, 0x30(r1)
    fmadds f0, f6, f1, f0
    fadds f2, f8, f2
    stfs f7, 0x34(r1)
    fadds f1, f9, f3
    fadds f0, f7, f0
    stfs f2, 0x30(r1)
    stfs f1, 0x3c(r30)
    stfs f2, 0x40(r30)
    stfs f0, 0x44(r30)
    lwz r4, 0x3c(r27)
    stfs f1, 0x2c(r1)
    addi r4, r4, 0x74
    stfs f0, 0x34(r1)
    bl PSMTXCopy
    lwz r4, 0x3c(r27)
    li r0, 0x0
    lwz r3, 0x0(r4)
    ori r3, r3, 0x20
    stw r3, 0x0(r4)
    lwz r5, 0x1b0(r28)
    lwz r4, 0x24(r30)
    lwz r3, 0x28(r30)
    subf r4, r5, r4
    lwz r5, lbl_8027703C(r13)
    addi r4, r4, 0x2
    addi r3, r3, 0x2
    srawi r7, r4, 2
    lfs f1, 0x38(r30)
    rlwinm r4, r7, 2, 16, 29
    srawi r3, r3, 2
    lfsx f0, r5, r4
    addi r4, r3, 0x1000
    rlwinm r6, r3, 2, 16, 29
    addi r3, r7, 0x1000
    fmuls f1, f1, f0
    lfsx f0, r5, r6
    rlwinm r4, r4, 2, 16, 29
    rlwinm r3, r3, 2, 16, 29
    fmuls f0, f1, f0
    stfs f0, 0x54(r30)
    lwz r5, lbl_8027703C(r13)
    lfs f1, 0x38(r30)
    lfsx f0, r5, r4
    fneg f0, f0
    fmuls f0, f1, f0
    stfs f0, 0x58(r30)
    lwz r4, lbl_8027703C(r13)
    lfs f2, 0x38(r30)
    lfsx f1, r4, r3
    lfsx f0, r4, r6
    fmuls f1, f2, f1
    fmuls f0, f1, f0
    stfs f0, 0x5c(r30)
    lwz r4, 0x1b0(r28)
    lwz r3, 0x24(r30)
    subf r3, r4, r3
    stw r3, 0x2c(r30)
    lwz r3, 0x28(r30)
    stw r3, 0x30(r30)
    lwz r3, 0x2c(r30)
    neg r3, r3
    stw r3, 0x30(r26)
    stw r0, 0x34(r26)
    stw r0, 0x38(r26)
    lwz r3, 0x114(r28)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_801408CC
    lfs f0, lbl_8027AF20(r2)
    stfs f0, 0x64(r30)
    b lbl_80140B30
lbl_801408CC:
    lfs f0, lbl_8027AF24(r2)
    stfs f0, 0x64(r30)
    b lbl_80140B30
lbl_801408D8:
    lwz r3, 0x4(r30)
    lwz r25, 0x14(r30)
    lwz r3, 0x114(r3)
    lha r5, 0x1c(r30)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r30)
    bl fn_80114B0C
    mr r26, r3
    addi r4, r1, 0x74
    bl PSMTXCopy
    lwz r6, lbl_8027703C(r13)
    addi r3, r1, 0x44
    li r4, 0x5a
    addis r5, r6, 0x1
    lfs f1, 0x4000(r6)
    lfs f2, -0x8000(r5)
    bl PSMTXRotTrig
    addi r4, r1, 0x74
    addi r3, r1, 0x44
    mr r5, r4
    bl PSMTXConcat
    lwz r4, 0x3c(r25)
    addi r3, r1, 0x74
    addi r4, r4, 0x74
    bl PSMTXCopy
    lfs f2, 0xc(r26)
    lfs f1, 0x1c(r26)
    lfs f0, 0x2c(r26)
    stfs f2, 0x20(r1)
    stfs f2, 0x3c(r30)
    stfs f1, 0x40(r30)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    stfs f0, 0x44(r30)
    b lbl_80140B30
lbl_80140964:
    lwz r3, 0x4(r30)
    lwz r4, 0x954(r3)
    cmplwi r4, 0x0
    bne lbl_80140978
    lwz r4, 0x40(r3)
lbl_80140978:
    lwz r3, 0x114(r4)
    li r5, 0x6
    li r6, -0x1
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lfs f3, 0xc(r3)
    lfs f0, 0x3c(r30)
    lfs f2, 0x1c(r3)
    lfs f1, 0x2c(r3)
    fsubs f0, f0, f3
    stfs f3, 0x14(r1)
    addi r3, r1, 0x8
    stfs f0, 0x8(r1)
    lfs f0, 0x40(r30)
    stfs f2, 0x18(r1)
    fsubs f0, f0, f2
    stfs f1, 0x1c(r1)
    stfs f0, 0xc(r1)
    lfs f0, 0x44(r30)
    fsubs f0, f0, f1
    stfs f0, 0x10(r1)
    bl PSVECMag
    fmr f31, f1
    addi r3, r30, 0x54
    bl PSVECMag
    lfs f0, lbl_8027AF18(r2)
    fcmpu cr0, f0, f1
    beq lbl_80140A18
    lfs f2, lbl_8027AF1C(r2)
    lfs f0, 0x54(r30)
    fdivs f1, f2, f1
    fmuls f0, f0, f1
    stfs f0, 0x8(r1)
    lfs f0, 0x58(r30)
    fmuls f0, f0, f1
    stfs f0, 0xc(r1)
    lfs f0, 0x5c(r30)
    fmuls f0, f0, f1
    stfs f0, 0x10(r1)
    b lbl_80140A5C
lbl_80140A18:
    lfs f1, 0x54(r30)
    addi r3, r30, 0x54
    lfs f0, lbl_8027AF28(r2)
    fadds f0, f1, f0
    stfs f0, 0x54(r30)
    bl PSVECMag
    lfs f2, lbl_8027AF1C(r2)
    lfs f0, 0x54(r30)
    fdivs f1, f2, f1
    fmuls f0, f0, f1
    stfs f0, 0x8(r1)
    lfs f0, 0x58(r30)
    fmuls f0, f0, f1
    stfs f0, 0xc(r1)
    lfs f0, 0x5c(r30)
    fmuls f0, f0, f1
    stfs f0, 0x10(r1)
lbl_80140A5C:
    lfs f2, 0x8(r1)
    li r0, 0xf
    lfs f0, 0xc(r1)
    lfs f1, 0x10(r1)
    fmuls f5, f2, f31
    fmuls f4, f0, f31
    lfs f0, 0x14(r1)
    fmuls f3, f1, f31
    lfs f2, 0x18(r1)
    fsubs f0, f0, f5
    stfs f5, 0x8(r1)
    lfs f1, 0x1c(r1)
    stfs f4, 0xc(r1)
    stfs f3, 0x10(r1)
    stfs f0, 0x3c(r30)
    lfs f0, 0xc(r1)
    fsubs f0, f2, f0
    stfs f0, 0x40(r30)
    lfs f0, 0x10(r1)
    fsubs f0, f1, f0
    stfs f0, 0x44(r30)
    stw r0, 0xb8(r26)
    b lbl_80140B30
lbl_80140AB8:
    lwz r5, 0x14(r30)
    mr r3, r30
    lfs f0, 0x64(r30)
    lwz r4, 0x3c(r5)
    lfs f1, 0x254(r4)
    fadds f0, f1, f0
    stfs f0, 0x254(r4)
    lwz r4, 0x3c(r5)
    lwz r0, 0x21c(r4)
    ori r0, r0, 0x4
    stw r0, 0x21c(r4)
    bl fn_8010C448
    b lbl_80140B30
lbl_80140AEC:
    lfs f1, lbl_8027AF2C(r2)
    mr r3, r30
    li r4, 0x1
    bl fn_8010C47C
    b lbl_80140B30
lbl_80140B00:
    lwz r3, 0xc0(r26)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r26)
    bgt lbl_80140B30
    lwz r0, 0xbc(r26)
    stw r0, 0xb8(r26)
    b lbl_80140B30
lbl_80140B1C:
    li r0, 0xf1
    stw r0, 0xb8(r26)
lbl_80140B24:
    li r0, -0x1
    li r29, 0x1
    stw r0, 0xb8(r26)
lbl_80140B30:
    mr r3, r29
    psq_l f31, 0x198(r1), 0, 0
    lfd f31, 0x190(r1)
    lmw r25, 0x174(r1)
    lwz r0, 0x1a4(r1)
    mtlr r0
    addi r1, r1, 0x1a0
    blr
}

asm void fn_80140B50() {
    nofralloc
    stwu r1, -0x1a0(r1)
    mflr r0
    stw r0, 0x1a4(r1)
    stfd f31, 0x190(r1)
    psq_st f31, 0x198(r1), 0, 0
    stmw r25, 0x174(r1)
    mr r26, r3
    li r29, 0x0
    lwz r0, 0xb8(r3)
    addi r30, r26, 0xc4
    cmpwi r0, 0x28
    beq lbl_8014120C
    bge lbl_80140BC0
    cmpwi r0, 0xa
    beq lbl_80140FB4
    bge lbl_80140BA8
    cmpwi r0, 0x1
    beq lbl_80140D68
    bge lbl_8014120C
    cmpwi r0, 0x0
    bge lbl_80140BFC
    b lbl_8014120C
lbl_80140BA8:
    cmpwi r0, 0x14
    beq lbl_80141050
    bge lbl_8014120C
    cmpwi r0, 0xf
    beq lbl_80141194
    b lbl_8014120C
lbl_80140BC0:
    cmpwi r0, 0xee
    beq lbl_8014120C
    bge lbl_80140BE4
    cmpwi r0, 0x3c
    beq lbl_801411C8
    bge lbl_8014120C
    cmpwi r0, 0x32
    beq lbl_8014120C
    b lbl_8014120C
lbl_80140BE4:
    cmpwi r0, 0xf1
    beq lbl_80141200
    bge lbl_8014120C
    cmpwi r0, 0xf0
    bge lbl_801411F8
    b lbl_801411DC
lbl_80140BFC:
    lwz r3, 0x4(r30)
    lwz r31, 0x14(r30)
    lwz r4, 0x954(r3)
    cmplwi r4, 0x0
    bne lbl_80140C14
    lwz r4, 0x40(r3)
lbl_80140C14:
    lwz r3, 0x114(r4)
    lha r5, 0x1c(r30)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r30)
    bl fn_80114B0C
    addi r4, r1, 0x134
    mr r27, r3
    bl PSMTXCopy
    lwz r6, lbl_8027703C(r13)
    addi r3, r1, 0x104
    li r4, 0x5a
    addis r5, r6, 0x1
    lfs f1, 0x4000(r6)
    lfs f2, -0x8000(r5)
    bl PSMTXRotTrig
    addi r4, r1, 0x134
    addi r3, r1, 0x104
    mr r5, r4
    bl PSMTXConcat
    lfs f2, 0xc(r27)
    addi r3, r1, 0x134
    lfs f1, 0x1c(r27)
    lfs f0, 0x2c(r27)
    stfs f2, 0x38(r1)
    stfs f2, 0x3c(r30)
    stfs f1, 0x40(r30)
    stfs f0, 0x44(r30)
    lwz r4, 0x3c(r31)
    stfs f1, 0x3c(r1)
    addi r4, r4, 0x74
    stfs f0, 0x40(r1)
    bl PSMTXCopy
    lwz r5, 0x3c(r31)
    mr r3, r30
    lfs f1, lbl_8027AF1C(r2)
    li r4, 0x1
    lwz r0, 0x0(r5)
    ori r0, r0, 0x20
    stw r0, 0x0(r5)
    bl fn_8010C47C
    lwz r4, 0x58(r26)
    mr r3, r27
    lfs f0, lbl_8027AF18(r2)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    lwz r0, 0x0(r31)
    lfs f0, lbl_8027AF18(r2)
    ori r0, r0, 0x80
    stw r0, 0x0(r31)
    lwz r3, 0x3c(r31)
    stfs f0, 0x38(r3)
    lwz r3, 0x3c(r31)
    stfs f0, 0xe8(r3)
    lwz r3, 0x3c(r31)
    stfs f0, 0x1a4(r3)
    lwz r3, 0x3c(r31)
    stfs f0, 0x254(r3)
    lwz r3, 0x3c(r31)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x4
    stw r0, 0x0(r3)
    lwz r3, 0x3c(r31)
    lwz r0, 0xb4(r3)
    ori r0, r0, 0x4
    stw r0, 0xb4(r3)
    lwz r3, 0x3c(r31)
    lwz r0, 0x168(r3)
    ori r0, r0, 0x4
    stw r0, 0x168(r3)
    lwz r3, 0x3c(r31)
    lwz r0, 0x21c(r3)
    ori r0, r0, 0x4
    stw r0, 0x21c(r3)
    b lbl_8014120C
lbl_80140D68:
    lwz r3, 0x4(r30)
    lwz r27, 0x14(r30)
    lwz r28, 0x954(r3)
    cmplwi r28, 0x0
    bne lbl_80140D80
    lwz r28, 0x40(r3)
lbl_80140D80:
    lwz r3, 0x114(r28)
    lha r5, 0x1c(r30)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r30)
    bl fn_80114B0C
    mr r31, r3
    addi r3, r1, 0xd4
    bl PSMTXIdentity
    lwz r0, 0x28(r30)
    addi r3, r1, 0xa4
    lwz r6, 0x1b0(r28)
    li r4, 0x58
    subfic r5, r0, 0x4000
    lwz r8, lbl_8027703C(r13)
    addi r0, r5, 0x2
    lwz r5, 0x24(r30)
    srawi r7, r0, 2
    addi r0, r7, 0x1000
    subf r25, r6, r5
    rlwinm r5, r7, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r8, r5
    lfsx f2, r8, r0
    bl PSMTXRotTrig
    addi r4, r1, 0xd4
    addi r3, r1, 0xa4
    mr r5, r4
    bl PSMTXConcat
    addi r0, r25, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0xa4
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0xd4
    addi r3, r1, 0xa4
    mr r5, r4
    bl PSMTXConcat
    lwz r4, 0x1b0(r28)
    addi r3, r1, 0xd4
    lwz r0, 0x24(r30)
    lfs f9, 0xc(r31)
    subf r4, r4, r0
    lfs f8, 0x1c(r31)
    addi r0, r4, 0x2
    lwz r5, lbl_8027703C(r13)
    srawi r4, r0, 2
    lfs f2, 0x70(r30)
    rlwinm r0, r4, 2, 16, 29
    lfs f4, 0x74(r30)
    lfsx f0, r5, r0
    addi r0, r4, 0x1000
    rlwinm r0, r0, 2, 16, 29
    lfs f7, 0x2c(r31)
    fmuls f3, f4, f0
    lfsx f5, r5, r0
    lfs f6, 0x6c(r30)
    fneg f1, f0
    fmuls f0, f4, f5
    stfs f9, 0x2c(r1)
    fmadds f3, f6, f5, f3
    stfs f8, 0x30(r1)
    fmadds f0, f6, f1, f0
    fadds f2, f8, f2
    stfs f7, 0x34(r1)
    fadds f1, f9, f3
    fadds f0, f7, f0
    stfs f2, 0x30(r1)
    stfs f1, 0x3c(r30)
    stfs f2, 0x40(r30)
    stfs f0, 0x44(r30)
    lwz r4, 0x3c(r27)
    stfs f1, 0x2c(r1)
    addi r4, r4, 0x74
    stfs f0, 0x34(r1)
    bl PSMTXCopy
    lwz r4, 0x3c(r27)
    li r0, 0x0
    lwz r3, 0x0(r4)
    ori r3, r3, 0x20
    stw r3, 0x0(r4)
    lwz r5, 0x1b0(r28)
    lwz r4, 0x24(r30)
    lwz r3, 0x28(r30)
    subf r4, r5, r4
    lwz r5, lbl_8027703C(r13)
    addi r4, r4, 0x2
    addi r3, r3, 0x2
    srawi r7, r4, 2
    lfs f1, 0x38(r30)
    rlwinm r4, r7, 2, 16, 29
    srawi r3, r3, 2
    lfsx f0, r5, r4
    addi r4, r3, 0x1000
    rlwinm r6, r3, 2, 16, 29
    addi r3, r7, 0x1000
    fmuls f1, f1, f0
    lfsx f0, r5, r6
    rlwinm r4, r4, 2, 16, 29
    rlwinm r3, r3, 2, 16, 29
    fmuls f0, f1, f0
    stfs f0, 0x54(r30)
    lwz r5, lbl_8027703C(r13)
    lfs f1, 0x38(r30)
    lfsx f0, r5, r4
    fneg f0, f0
    fmuls f0, f1, f0
    stfs f0, 0x58(r30)
    lwz r4, lbl_8027703C(r13)
    lfs f2, 0x38(r30)
    lfsx f1, r4, r3
    lfsx f0, r4, r6
    fmuls f1, f2, f1
    fmuls f0, f1, f0
    stfs f0, 0x5c(r30)
    lwz r4, 0x1b0(r28)
    lwz r3, 0x24(r30)
    subf r3, r4, r3
    stw r3, 0x2c(r30)
    lwz r3, 0x28(r30)
    stw r3, 0x30(r30)
    lwz r3, 0x2c(r30)
    neg r3, r3
    stw r3, 0x30(r26)
    stw r0, 0x34(r26)
    stw r0, 0x38(r26)
    lwz r3, 0x114(r28)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80140FA8
    lfs f0, lbl_8027AF20(r2)
    stfs f0, 0x64(r30)
    b lbl_8014120C
lbl_80140FA8:
    lfs f0, lbl_8027AF24(r2)
    stfs f0, 0x64(r30)
    b lbl_8014120C
lbl_80140FB4:
    lwz r3, 0x4(r30)
    lwz r25, 0x14(r30)
    lwz r4, 0x954(r3)
    cmplwi r4, 0x0
    bne lbl_80140FCC
    lwz r4, 0x40(r3)
lbl_80140FCC:
    lwz r3, 0x114(r4)
    lha r5, 0x1c(r30)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r30)
    bl fn_80114B0C
    mr r26, r3
    addi r4, r1, 0x74
    bl PSMTXCopy
    lwz r6, lbl_8027703C(r13)
    addi r3, r1, 0x44
    li r4, 0x5a
    addis r5, r6, 0x1
    lfs f1, 0x4000(r6)
    lfs f2, -0x8000(r5)
    bl PSMTXRotTrig
    addi r4, r1, 0x74
    addi r3, r1, 0x44
    mr r5, r4
    bl PSMTXConcat
    lwz r4, 0x3c(r25)
    addi r3, r1, 0x74
    addi r4, r4, 0x74
    bl PSMTXCopy
    lfs f2, 0xc(r26)
    lfs f1, 0x1c(r26)
    lfs f0, 0x2c(r26)
    stfs f2, 0x20(r1)
    stfs f2, 0x3c(r30)
    stfs f1, 0x40(r30)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    stfs f0, 0x44(r30)
    b lbl_8014120C
lbl_80141050:
    lwz r3, 0x4(r30)
    li r5, 0x6
    li r6, -0x1
    lwz r3, 0x114(r3)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lfs f3, 0xc(r3)
    lfs f0, 0x3c(r30)
    lfs f2, 0x1c(r3)
    lfs f1, 0x2c(r3)
    fsubs f0, f0, f3
    stfs f3, 0x14(r1)
    addi r3, r1, 0x8
    stfs f0, 0x8(r1)
    lfs f0, 0x40(r30)
    stfs f2, 0x18(r1)
    fsubs f0, f0, f2
    stfs f1, 0x1c(r1)
    stfs f0, 0xc(r1)
    lfs f0, 0x44(r30)
    fsubs f0, f0, f1
    stfs f0, 0x10(r1)
    bl PSVECMag
    fmr f31, f1
    addi r3, r30, 0x54
    bl PSVECMag
    lfs f0, lbl_8027AF18(r2)
    fcmpu cr0, f0, f1
    beq lbl_801410F4
    lfs f2, lbl_8027AF1C(r2)
    lfs f0, 0x54(r30)
    fdivs f1, f2, f1
    fmuls f0, f0, f1
    stfs f0, 0x8(r1)
    lfs f0, 0x58(r30)
    fmuls f0, f0, f1
    stfs f0, 0xc(r1)
    lfs f0, 0x5c(r30)
    fmuls f0, f0, f1
    stfs f0, 0x10(r1)
    b lbl_80141138
lbl_801410F4:
    lfs f1, 0x54(r30)
    addi r3, r30, 0x54
    lfs f0, lbl_8027AF28(r2)
    fadds f0, f1, f0
    stfs f0, 0x54(r30)
    bl PSVECMag
    lfs f2, lbl_8027AF1C(r2)
    lfs f0, 0x54(r30)
    fdivs f1, f2, f1
    fmuls f0, f0, f1
    stfs f0, 0x8(r1)
    lfs f0, 0x58(r30)
    fmuls f0, f0, f1
    stfs f0, 0xc(r1)
    lfs f0, 0x5c(r30)
    fmuls f0, f0, f1
    stfs f0, 0x10(r1)
lbl_80141138:
    lfs f2, 0x8(r1)
    li r0, 0xf
    lfs f0, 0xc(r1)
    lfs f1, 0x10(r1)
    fmuls f5, f2, f31
    fmuls f4, f0, f31
    lfs f0, 0x14(r1)
    fmuls f3, f1, f31
    lfs f2, 0x18(r1)
    fsubs f0, f0, f5
    stfs f5, 0x8(r1)
    lfs f1, 0x1c(r1)
    stfs f4, 0xc(r1)
    stfs f3, 0x10(r1)
    stfs f0, 0x3c(r30)
    lfs f0, 0xc(r1)
    fsubs f0, f2, f0
    stfs f0, 0x40(r30)
    lfs f0, 0x10(r1)
    fsubs f0, f1, f0
    stfs f0, 0x44(r30)
    stw r0, 0xb8(r26)
    b lbl_8014120C
lbl_80141194:
    lwz r5, 0x14(r30)
    mr r3, r30
    lfs f0, 0x64(r30)
    lwz r4, 0x3c(r5)
    lfs f1, 0x254(r4)
    fadds f0, f1, f0
    stfs f0, 0x254(r4)
    lwz r4, 0x3c(r5)
    lwz r0, 0x21c(r4)
    ori r0, r0, 0x4
    stw r0, 0x21c(r4)
    bl fn_8010C448
    b lbl_8014120C
lbl_801411C8:
    lfs f1, lbl_8027AF2C(r2)
    mr r3, r30
    li r4, 0x1
    bl fn_8010C47C
    b lbl_8014120C
lbl_801411DC:
    lwz r3, 0xc0(r26)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r26)
    bgt lbl_8014120C
    lwz r0, 0xbc(r26)
    stw r0, 0xb8(r26)
    b lbl_8014120C
lbl_801411F8:
    li r0, 0xf1
    stw r0, 0xb8(r26)
lbl_80141200:
    li r0, -0x1
    li r29, 0x1
    stw r0, 0xb8(r26)
lbl_8014120C:
    mr r3, r29
    psq_l f31, 0x198(r1), 0, 0
    lfd f31, 0x190(r1)
    lmw r25, 0x174(r1)
    lwz r0, 0x1a4(r1)
    mtlr r0
    addi r1, r1, 0x1a0
    blr
}

asm void fn_8014122C() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    li r5, 0xd
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    stw r29, 0x24(r1)
    mr r29, r3
    lwz r3, 0x4(r3)
    lbz r4, 0x8(r29)
    lwz r30, 0xdc(r29)
    lwz r3, 0x978(r3)
    addi r4, r4, 0x4
    bl psCreateGeneratorID
    mr. r31, r3
    beq lbl_801412FC
    li r4, 0x1
    bl psAddGeneratorAppSRT
    lfs f0, 0x3c(r29)
    lis r4, 0x1
    lfs f3, lbl_8027AF30(r2)
    lis r0, 0x4330
    stfs f0, 0x8(r3)
    addi r4, r4, -0x8000
    lfd f1, lbl_8027AF38(r2)
    lfs f0, 0x40(r29)
    stw r0, 0x18(r1)
    lfs f2, lbl_8027AF34(r2)
    stfs f0, 0xc(r3)
    lfs f0, 0x44(r29)
    stfs f3, 0x8(r1)
    stfs f0, 0x10(r3)
    lwz r5, 0x1ac(r30)
    lwz r0, 0x24(r29)
    subf r4, r5, r4
    stfs f3, 0x10(r1)
    add r0, r4, r0
    xoris r0, r0, 0x8000
    stfs f3, 0x14(r3)
    stw r0, 0x1c(r1)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    stfs f0, 0x18(r3)
    stfs f3, 0x1c(r3)
    lfs f1, 0x34(r29)
    stfs f0, 0xc(r1)
    stfs f1, 0x24(r3)
    stfs f1, 0x28(r3)
    stfs f1, 0x2c(r3)
    stw r31, 0x94(r29)
    stw r3, 0x9c(r29)
lbl_801412FC:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_80141318() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stmw r23, 0x7c(r1)
    mr r25, r3
    li r30, 0x0
    addi r31, r25, 0xc4
    lwz r0, 0xb8(r3)
    cmpwi r0, 0x32
    beq lbl_80141888
    bge lbl_80141368
    cmpwi r0, 0xa
    beq lbl_8014179C
    bge lbl_8014135C
    cmpwi r0, 0x0
    beq lbl_80141394
    b lbl_80141888
lbl_8014135C:
    cmpwi r0, 0x28
    beq lbl_80141888
    b lbl_80141888
lbl_80141368:
    cmpwi r0, 0xef
    beq lbl_80141858
    bge lbl_80141384
    cmpwi r0, 0x3c
    beq lbl_80141888
    blt lbl_80141888
    b lbl_80141888
lbl_80141384:
    cmpwi r0, 0xf1
    beq lbl_8014187C
    bge lbl_80141888
    b lbl_80141874
lbl_80141394:
    lis r3, lbl_802261C8@ha
    li r0, 0x2
    addi r3, r3, lbl_802261C8@l
    lwz r29, 0x4(r31)
    lwz r27, 0x14(r31)
    li r7, 0x0
    li r6, 0x0
    mtctr r0
lbl_801413B4:
    lwz r0, 0x970(r29)
    lwz r4, 0x0(r3)
    cmplw r0, r4
    beq lbl_80141418
    lwz r5, 0xc(r4)
    b lbl_80141410
lbl_801413CC:
    lwz r28, 0x0(r5)
    cmplwi r28, 0x0
    beq lbl_8014140C
    lwz r4, 0x0(r28)
    rlwinm. r0, r4, 0, 7, 7
    bne lbl_8014140C
    clrlwi. r0, r4, 31
    addi r7, r7, 0x1
    beq lbl_8014140C
    rlwinm. r0, r4, 0, 27, 27
    bne lbl_8014140C
    lwz r0, 0xc4(r31)
    cmpw r7, r0
    bne lbl_8014140C
    stw r28, 0xdc(r31)
    b lbl_8014148C
lbl_8014140C:
    lwz r5, 0xc(r5)
lbl_80141410:
    cmplwi r5, 0x0
    bne lbl_801413CC
lbl_80141418:
    lwz r0, 0x970(r29)
    lwzu r4, 0x4(r3)
    cmplw r0, r4
    beq lbl_8014147C
    lwz r5, 0xc(r4)
    b lbl_80141474
lbl_80141430:
    lwz r28, 0x0(r5)
    cmplwi r28, 0x0
    beq lbl_80141470
    lwz r4, 0x0(r28)
    rlwinm. r0, r4, 0, 7, 7
    bne lbl_80141470
    clrlwi. r0, r4, 31
    addi r7, r7, 0x1
    beq lbl_80141470
    rlwinm. r0, r4, 0, 27, 27
    bne lbl_80141470
    lwz r0, 0xc4(r31)
    cmpw r7, r0
    bne lbl_80141470
    stw r28, 0xdc(r31)
    b lbl_8014148C
lbl_80141470:
    lwz r5, 0xc(r5)
lbl_80141474:
    cmplwi r5, 0x0
    bne lbl_80141430
lbl_8014147C:
    addi r3, r3, 0x4
    addi r6, r6, 0x1
    bdnz lbl_801413B4
    b lbl_80141874
lbl_8014148C:
    lwz r3, 0x114(r28)
    lha r5, 0x1c(r31)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r31)
    bl fn_80114B0C
    mr r0, r3
    addi r3, r1, 0x44
    mr r26, r0
    bl PSMTXIdentity
    lwz r0, 0x28(r31)
    addi r3, r1, 0x14
    lwz r6, 0x1ac(r28)
    li r4, 0x58
    subfic r5, r0, 0x4000
    lwz r8, lbl_8027703C(r13)
    addi r0, r5, 0x2
    lwz r5, 0x24(r31)
    srawi r7, r0, 2
    addi r0, r7, 0x1000
    add r23, r6, r5
    rlwinm r5, r7, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r8, r5
    lfsx f2, r8, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    addi r0, r23, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lis r3, 0x1
    lwz r4, 0x1ac(r28)
    addi r3, r3, -0x8000
    lwz r0, 0x24(r31)
    subf r3, r4, r3
    lfs f5, 0xc(r26)
    add r3, r3, r0
    lfs f4, 0x1c(r26)
    addi r0, r3, 0x2
    lfs f3, 0x2c(r26)
    srawi r3, r0, 2
    lwz r4, lbl_8027703C(r13)
    rlwinm r23, r3, 2, 16, 29
    lfs f1, 0x74(r31)
    lfsx f0, r4, r23
    addi r0, r3, 0x1000
    rlwinm r24, r0, 2, 16, 29
    lfs f2, 0x6c(r31)
    fmuls f0, f1, f0
    lfsx f1, r4, r24
    stfs f5, 0x8(r1)
    li r3, 0x0
    fmadds f0, f2, f1, f0
    stfs f4, 0xc(r1)
    stfs f3, 0x10(r1)
    fadds f0, f5, f0
    stfs f0, 0x8(r1)
    bl fn_80062090
    lwz r4, lbl_8027703C(r13)
    addi r3, r1, 0x44
    lfs f0, 0x70(r31)
    lfsx f3, r4, r23
    lfs f2, 0x74(r31)
    fadds f5, f0, f1
    lfsx f0, r4, r24
    fneg f3, f3
    lfs f4, 0x6c(r31)
    fmuls f1, f2, f0
    lfs f0, 0x8(r1)
    lfs f2, 0x10(r1)
    stfs f0, 0x3c(r31)
    fmadds f0, f4, f3, f1
    stfs f5, 0x40(r31)
    fadds f0, f2, f0
    stfs f5, 0xc(r1)
    stfs f0, 0x44(r31)
    lwz r4, 0x3c(r27)
    stfs f0, 0x10(r1)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r5, 0x3c(r27)
    lis r3, 0x1
    addi r7, r3, -0x8000
    li r0, 0x0
    lwz r4, 0x0(r5)
    mr r3, r26
    lfs f0, lbl_8027AF30(r2)
    ori r4, r4, 0x20
    stw r4, 0x0(r5)
    lwz r4, 0x1ac(r28)
    lwz r5, 0x24(r31)
    subf r6, r4, r7
    lwz r4, 0x28(r31)
    addi r5, r5, 0x2
    lwz r8, lbl_8027703C(r13)
    add r5, r6, r5
    addi r4, r4, 0x2
    srawi r6, r5, 2
    lfs f2, 0x38(r31)
    rlwinm r5, r6, 2, 16, 29
    srawi r4, r4, 2
    lfsx f1, r8, r5
    addi r5, r4, 0x1000
    rlwinm r9, r4, 2, 16, 29
    addi r4, r6, 0x1000
    fmuls f2, f2, f1
    lfsx f1, r8, r9
    rlwinm r5, r5, 2, 16, 29
    rlwinm r4, r4, 2, 16, 29
    fmuls f1, f2, f1
    stfs f1, 0x54(r31)
    lwz r6, lbl_8027703C(r13)
    lfs f2, 0x38(r31)
    lfsx f1, r6, r5
    fneg f1, f1
    fmuls f1, f2, f1
    stfs f1, 0x58(r31)
    lwz r5, lbl_8027703C(r13)
    lfs f3, 0x38(r31)
    lfsx f2, r5, r4
    lfsx f1, r5, r9
    fmuls f2, f3, f2
    fmuls f1, f2, f1
    stfs f1, 0x5c(r31)
    lwz r5, 0x1ac(r28)
    lwz r4, 0x24(r31)
    subf r5, r5, r7
    add r4, r5, r4
    stw r4, 0x2c(r31)
    lwz r4, 0x28(r31)
    stw r4, 0x30(r31)
    lwz r4, 0x2c(r31)
    neg r4, r4
    stw r4, 0x30(r25)
    stw r0, 0x34(r25)
    stw r0, 0x38(r25)
    lwz r4, 0x58(r25)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    lwz r5, 0xbc(r31)
    cmpwi r5, 0x0
    beq lbl_8014178C
    cmpwi r5, 0x1
    beq lbl_80141734
    b lbl_80141784
lbl_80141734:
    lwz r4, 0x4(r29)
    lis r3, lbl_8022342C@ha
    addi r26, r3, lbl_8022342C@l
    li r0, 0x480
    addi r4, r4, 0x1
    stw r0, 0x58(r26)
    li r3, 0x800
    stw r4, 0x54(r26)
    stw r5, 0x60(r26)
    lwz r0, 0xc(r31)
    stw r0, 0x64(r26)
    lwz r0, 0xd4(r31)
    stw r0, 0x860(r26)
    stw r25, 0x864(r26)
    stw r28, 0x868(r26)
    bl TskSendMsg
    lwz r0, 0x860(r26)
    stw r0, 0x78(r31)
    lwz r0, 0x864(r26)
    stw r0, 0xd4(r31)
lbl_80141784:
    li r0, 0x0
    stw r0, 0xbc(r31)
lbl_8014178C:
    li r0, 0x0
    stw r0, 0xc0(r31)
    stw r0, 0xc4(r31)
    b lbl_80141888
lbl_8014179C:
    lwz r0, 0xc0(r31)
    lwz r23, 0x4(r31)
    cmpwi r0, 0x0
    beq lbl_801417BC
    mr r3, r31
    bl fn_8014122C
    li r0, 0x0
    stw r0, 0xc0(r31)
lbl_801417BC:
    lwz r6, 0xbc(r31)
    cmpwi r6, 0x0
    beq lbl_80141820
    cmpwi r6, 0x1
    beq lbl_801417D4
    b lbl_80141818
lbl_801417D4:
    lwz r4, 0x4(r23)
    lis r3, lbl_8022342C@ha
    addi r5, r3, lbl_8022342C@l
    li r0, 0x480
    addi r4, r4, 0x1
    stw r0, 0x58(r5)
    li r0, 0x0
    li r3, 0x800
    stw r4, 0x54(r5)
    stw r6, 0x60(r5)
    lwz r4, 0xc(r31)
    stw r4, 0x64(r5)
    lwz r4, 0xd4(r31)
    stw r4, 0x860(r5)
    stw r0, 0x864(r5)
    stw r25, 0x868(r5)
    bl TskSendMsg
lbl_80141818:
    li r0, 0x0
    stw r0, 0xbc(r31)
lbl_80141820:
    mr r3, r31
    bl fn_8010C448
    lwz r4, 0x94(r31)
    cmplwi r4, 0x0
    beq lbl_80141888
    lwz r0, 0xc4(r31)
    cmpwi r0, 0x0
    beq lbl_80141888
    lhz r3, 0x1c(r4)
    lbz r4, 0x19(r4)
    bl psKillFamily
    li r0, 0x0
    stw r0, 0xc4(r31)
    b lbl_80141888
lbl_80141858:
    lwz r3, 0xc0(r25)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r25)
    bgt lbl_80141888
    lwz r0, 0xbc(r25)
    stw r0, 0xb8(r25)
    b lbl_80141888
lbl_80141874:
    li r0, 0xf1
    stw r0, 0xb8(r25)
lbl_8014187C:
    li r0, -0x1
    li r30, 0x1
    stw r0, 0xb8(r25)
lbl_80141888:
    mr r3, r30
    lmw r23, 0x7c(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_801418A0() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    li r5, 0xb
    stw r0, 0x44(r1)
    stmw r27, 0x2c(r1)
    mr r31, r3
    lwz r28, 0xc8(r3)
    lbz r4, 0xcc(r3)
    lwz r3, 0x978(r28)
    addi r4, r4, 0x4
    bl psCreateGeneratorID
    mr. r29, r3
    beq lbl_80141A14
    li r4, 0x1
    bl psAddGeneratorAppSRT
    lis r4, 0x1
    lwz r5, 0xf4(r31)
    addi r0, r4, -0x8000
    lfs f0, lbl_8027AF30(r2)
    subf r0, r5, r0
    lis r4, 0x4330
    xoris r0, r0, 0x8000
    stw r4, 0x18(r1)
    lwz r27, 0xf0(r31)
    mr r30, r3
    stw r0, 0x1c(r1)
    lfd f3, lbl_8027AF38(r2)
    xoris r0, r27, 0x8000
    lfd f1, 0x18(r1)
    lfs f4, lbl_8027AF34(r2)
    fsubs f1, f1, f3
    stw r0, 0x24(r1)
    stw r4, 0x20(r1)
    fmuls f2, f4, f1
    lfd f1, 0x20(r1)
    stfs f0, 0x10(r1)
    fsubs f1, f1, f3
    stfs f2, 0x14(r3)
    fmuls f1, f4, f1
    stfs f2, 0x8(r1)
    stfs f1, 0x18(r3)
    stfs f0, 0x1c(r3)
    lwz r3, 0x114(r28)
    stfs f1, 0xc(r1)
    lwz r4, 0x3c(r3)
    lha r5, 0xe0(r31)
    lha r6, 0xe2(r31)
    bl fn_80114B0C
    lfs f1, 0xc(r3)
    addi r0, r27, 0x2
    lfs f0, lbl_8027AF40(r2)
    srawi r4, r0, 2
    stfs f1, 0x8(r30)
    addi r0, r4, 0x1000
    rlwinm r4, r4, 2, 16, 29
    lfs f1, 0x1c(r3)
    rlwinm r0, r0, 2, 16, 29
    stfs f0, 0x8(r1)
    stfs f1, 0xc(r30)
    lfs f1, 0x2c(r3)
    stfs f0, 0xc(r1)
    stfs f1, 0x10(r30)
    lwz r3, lbl_8027703C(r13)
    lfs f2, 0x138(r31)
    lfsx f1, r3, r4
    lfs f3, 0x130(r31)
    fmuls f1, f2, f1
    lfsx f2, r3, r0
    lfs f4, 0x8(r30)
    stfs f0, 0x10(r1)
    fmadds f1, f3, f2, f1
    fadds f1, f4, f1
    stfs f1, 0x8(r30)
    lfs f2, 0xc(r30)
    lfs f1, 0x134(r31)
    fadds f1, f2, f1
    stfs f1, 0xc(r30)
    lwz r3, lbl_8027703C(r13)
    lfs f2, 0x138(r31)
    lfsx f3, r3, r4
    lfsx f1, r3, r0
    fneg f3, f3
    lfs f4, 0x130(r31)
    fmuls f1, f2, f1
    lfs f2, 0x10(r30)
    fmadds f1, f4, f3, f1
    fadds f1, f2, f1
    stfs f1, 0x10(r30)
    stfs f0, 0x24(r30)
    stfs f0, 0x28(r30)
    stfs f0, 0x2c(r30)
    stw r29, 0x158(r31)
    stw r30, 0x160(r31)
lbl_80141A14:
    lmw r27, 0x2c(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_80141A28() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stmw r24, 0x80(r1)
    mr r24, r3
    li r27, 0x0
    addi r28, r24, 0xc4
    lwz r0, 0xb8(r3)
    cmpwi r0, 0x32
    beq lbl_80141D40
    bge lbl_80141A78
    cmpwi r0, 0xa
    beq lbl_80141CDC
    bge lbl_80141A6C
    cmpwi r0, 0x0
    beq lbl_80141AA4
    b lbl_80141D40
lbl_80141A6C:
    cmpwi r0, 0x28
    beq lbl_80141D40
    b lbl_80141D40
lbl_80141A78:
    cmpwi r0, 0xef
    beq lbl_80141D10
    bge lbl_80141A94
    cmpwi r0, 0x3c
    beq lbl_80141D40
    blt lbl_80141D40
    b lbl_80141D40
lbl_80141A94:
    cmpwi r0, 0xf1
    beq lbl_80141D34
    bge lbl_80141D40
    b lbl_80141D2C
lbl_80141AA4:
    lwz r29, 0x4(r28)
    lwz r26, 0x14(r28)
    lwz r3, 0x114(r29)
    lha r5, 0x1c(r28)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r28)
    bl fn_80114B0C
    mr r0, r3
    addi r3, r1, 0x44
    mr r25, r0
    bl PSMTXIdentity
    lwz r0, 0x28(r28)
    addi r3, r1, 0x14
    lwz r6, 0x1b0(r29)
    li r4, 0x58
    subfic r5, r0, 0x4000
    lwz r8, lbl_8027703C(r13)
    addi r0, r5, 0x2
    lwz r5, 0x24(r28)
    srawi r7, r0, 2
    addi r0, r7, 0x1000
    subf r30, r6, r5
    rlwinm r5, r7, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r8, r5
    lfsx f2, r8, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    addi r0, r30, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lwz r4, 0x1b0(r29)
    addi r3, r1, 0x44
    lwz r0, 0x24(r28)
    lfs f9, 0xc(r25)
    subf r29, r4, r0
    lfs f8, 0x1c(r25)
    addi r0, r29, 0x2
    lwz r5, lbl_8027703C(r13)
    srawi r4, r0, 2
    lfs f2, 0x70(r28)
    rlwinm r31, r4, 2, 16, 29
    lfs f4, 0x74(r28)
    lfsx f0, r5, r31
    addi r0, r4, 0x1000
    rlwinm r30, r0, 2, 16, 29
    lfs f7, 0x2c(r25)
    fmuls f3, f4, f0
    lfsx f5, r5, r30
    lfs f6, 0x6c(r28)
    fneg f1, f0
    fmuls f0, f4, f5
    stfs f9, 0x8(r1)
    fmadds f3, f6, f5, f3
    stfs f8, 0xc(r1)
    fmadds f0, f6, f1, f0
    fadds f2, f8, f2
    stfs f7, 0x10(r1)
    fadds f1, f9, f3
    fadds f0, f7, f0
    stfs f2, 0xc(r1)
    stfs f1, 0x3c(r28)
    stfs f2, 0x40(r28)
    stfs f0, 0x44(r28)
    lwz r4, 0x3c(r26)
    stfs f1, 0x8(r1)
    addi r4, r4, 0x74
    stfs f0, 0x10(r1)
    bl PSMTXCopy
    lwz r5, 0x3c(r26)
    li r0, 0x0
    lfs f0, lbl_8027AF30(r2)
    mr r3, r25
    lwz r4, 0x0(r5)
    ori r4, r4, 0x20
    stw r4, 0x0(r5)
    lwz r5, lbl_8027703C(r13)
    lwz r4, 0x28(r28)
    lfs f2, 0x38(r28)
    addi r4, r4, 0x2
    lfsx f1, r5, r31
    srawi r4, r4, 2
    rlwinm r6, r4, 2, 16, 29
    fmuls f2, f2, f1
    lfsx f1, r5, r6
    addi r4, r4, 0x1000
    rlwinm r4, r4, 2, 16, 29
    fmuls f1, f2, f1
    stfs f1, 0x54(r28)
    lwz r5, lbl_8027703C(r13)
    lfs f2, 0x38(r28)
    lfsx f1, r5, r4
    fneg f1, f1
    fmuls f1, f2, f1
    stfs f1, 0x58(r28)
    lwz r4, lbl_8027703C(r13)
    lfs f3, 0x38(r28)
    lfsx f2, r4, r30
    lfsx f1, r4, r6
    fmuls f2, f3, f2
    fmuls f1, f2, f1
    stfs f1, 0x5c(r28)
    stw r29, 0x2c(r28)
    lwz r4, 0x28(r28)
    stw r4, 0x30(r28)
    lwz r4, 0x2c(r28)
    neg r4, r4
    stw r4, 0x30(r24)
    stw r0, 0x34(r24)
    stw r0, 0x38(r24)
    lwz r4, 0x58(r24)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    mr r3, r24
    bl fn_801418A0
    b lbl_80141D40
lbl_80141CDC:
    lfs f0, 0x54(r28)
    mr r3, r28
    lfs f1, lbl_8027AF44(r2)
    fmuls f0, f0, f1
    stfs f0, 0x54(r28)
    lfs f0, 0x58(r28)
    fmuls f0, f0, f1
    stfs f0, 0x58(r28)
    lfs f0, 0x5c(r28)
    fmuls f0, f0, f1
    stfs f0, 0x5c(r28)
    bl fn_8010C448
    b lbl_80141D40
lbl_80141D10:
    lwz r3, 0xc0(r24)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r24)
    bgt lbl_80141D40
    lwz r0, 0xbc(r24)
    stw r0, 0xb8(r24)
    b lbl_80141D40
lbl_80141D2C:
    li r0, 0xf1
    stw r0, 0xb8(r24)
lbl_80141D34:
    li r0, -0x1
    li r27, 0x1
    stw r0, 0xb8(r24)
lbl_80141D40:
    mr r3, r27
    lmw r24, 0x80(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_80141D58() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stmw r24, 0x80(r1)
    mr r27, r3
    li r30, 0x0
    lwz r0, 0xb8(r3)
    lwz r31, 0xc8(r3)
    cmpwi r0, 0x32
    beq lbl_801421B0
    bge lbl_80141DB4
    cmpwi r0, 0xf
    beq lbl_80142150
    bge lbl_80141DA8
    cmpwi r0, 0xa
    beq lbl_801420B0
    bge lbl_801421B0
    cmpwi r0, 0x0
    beq lbl_80141DF0
    b lbl_801421B0
lbl_80141DA8:
    cmpwi r0, 0x28
    beq lbl_801421B0
    b lbl_801421B0
lbl_80141DB4:
    cmpwi r0, 0xee
    beq lbl_80142164
    bge lbl_80141DD8
    cmpwi r0, 0x50
    beq lbl_801421B0
    bge lbl_801421B0
    cmpwi r0, 0x3c
    beq lbl_801421B0
    b lbl_801421B0
lbl_80141DD8:
    cmpwi r0, 0xf1
    beq lbl_801421A4
    bge lbl_801421B0
    cmpwi r0, 0xf0
    bge lbl_8014219C
    b lbl_80142180
lbl_80141DF0:
    lwz r29, 0x954(r31)
    lwz r28, 0xd8(r27)
    cmplwi r29, 0x0
    bne lbl_80141E04
    lwz r29, 0x40(r31)
lbl_80141E04:
    lfs f1, 0x19c(r31)
    addi r3, r1, 0x8
    lfs f0, 0x19c(r29)
    fsubs f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x1a0(r31)
    lfs f0, 0x1a0(r29)
    fsubs f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0x1a4(r31)
    lfs f0, 0x1a4(r29)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    bl fn_80042254
    lis r4, 0x1
    lwz r5, 0xec(r27)
    addi r0, r4, -0x8000
    mr r26, r3
    subf r24, r5, r0
    addi r3, r1, 0x44
    bl PSMTXIdentity
    addi r0, r24, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x58
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    addi r0, r26, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r25, r5, 2, 16, 29
    rlwinm r24, r0, 2, 16, 29
    lfsx f1, r6, r25
    lfsx f2, r6, r24
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lwz r3, 0x114(r29)
    lha r5, 0xe0(r27)
    lwz r4, 0x3c(r3)
    lha r6, 0xe2(r27)
    bl fn_80114B0C
    lfs f0, 0xc(r3)
    stfs f0, 0x8(r1)
    lfs f0, 0x1c(r3)
    stfs f0, 0xc(r1)
    lfs f0, 0x2c(r3)
    li r3, 0x2
    stfs f0, 0x10(r1)
    bl fn_80108C7C
    lfs f0, lbl_8027AF48(r2)
    li r3, 0x0
    lwz r4, lbl_8027703C(r13)
    fmuls f7, f1, f0
    lfs f6, 0x8(r1)
    lfsx f4, r4, r25
    lfsx f5, r4, r24
    fmuls f3, f7, f4
    lfs f2, 0x10(r1)
    fneg f1, f4
    fmuls f0, f7, f5
    fmadds f3, f7, f5, f3
    fmadds f0, f7, f1, f0
    fadds f3, f6, f3
    fadds f0, f2, f0
    stfs f3, 0x8(r1)
    stfs f0, 0x10(r1)
    lfs f0, 0x138(r27)
    lfs f1, 0x130(r27)
    fmuls f0, f0, f4
    fmadds f0, f1, f5, f0
    fadds f0, f3, f0
    stfs f0, 0x8(r1)
    bl fn_80062090
    lfs f0, 0x134(r27)
    addi r3, r1, 0x14
    lwz r4, lbl_8027703C(r13)
    fadds f2, f0, f1
    lfs f6, 0x10(r1)
    lfs f1, 0x8(r1)
    stfs f2, 0xc(r1)
    lfsx f4, r4, r25
    lfs f3, 0x138(r27)
    lfsx f0, r4, r24
    fneg f4, f4
    lfs f5, 0x130(r27)
    fmuls f0, f3, f0
    fmadds f0, f5, f4, f0
    fadds f3, f6, f0
    stfs f3, 0x10(r1)
    bl PSMTXTrans
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lfs f0, 0x8(r1)
    addi r3, r1, 0x44
    stfs f0, 0x100(r27)
    lfs f0, 0xc(r1)
    stfs f0, 0x104(r27)
    lfs f0, 0x10(r1)
    stfs f0, 0x108(r27)
    lwz r4, 0x3c(r28)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r4, 0x3c(r28)
    neg r0, r26
    li r5, 0x0
    lwz r3, 0x0(r4)
    ori r3, r3, 0x20
    stw r3, 0x0(r4)
    stw r0, 0xf0(r27)
    lwz r0, 0xec(r27)
    stw r0, 0xf4(r27)
    lwz r0, 0xf0(r27)
    neg r0, r0
    stw r0, 0x30(r27)
    stw r5, 0x34(r27)
    stw r5, 0x38(r27)
    lwz r6, 0x180(r27)
    cmpwi r6, 0x0
    beq lbl_80142088
    cmpwi r6, 0x1
    beq lbl_80142030
    b lbl_80142080
lbl_80142030:
    lwz r4, 0x4(r31)
    lis r3, lbl_8022342C@ha
    addi r28, r3, lbl_8022342C@l
    li r0, 0x480
    addi r4, r4, 0x1
    stw r0, 0x58(r28)
    li r3, 0x800
    stw r4, 0x54(r28)
    stw r6, 0x60(r28)
    lwz r0, 0xd0(r27)
    stw r0, 0x64(r28)
    lwz r0, 0x198(r27)
    stw r0, 0x860(r28)
    stw r27, 0x864(r28)
    stw r5, 0x868(r28)
    bl TskSendMsg
    lwz r0, 0x860(r28)
    stw r0, 0x13c(r27)
    lwz r0, 0x864(r28)
    stw r0, 0x198(r27)
lbl_80142080:
    li r0, 0x0
    stw r0, 0x180(r27)
lbl_80142088:
    lwz r3, 0x13c(r27)
    li r0, 0xee
    lfs f0, 0x0(r3)
    stfs f0, 0x100(r27)
    lfs f0, 0x4(r3)
    stfs f0, 0x104(r27)
    lfs f0, 0x8(r3)
    stfs f0, 0x108(r27)
    stw r0, 0xb8(r27)
    b lbl_801421B0
lbl_801420B0:
    lwz r6, 0x180(r27)
    cmpwi r6, 0x0
    beq lbl_80142114
    cmpwi r6, 0x1
    beq lbl_801420C8
    b lbl_8014210C
lbl_801420C8:
    lwz r4, 0x4(r31)
    lis r3, lbl_8022342C@ha
    addi r5, r3, lbl_8022342C@l
    li r0, 0x480
    addi r4, r4, 0x1
    stw r0, 0x58(r5)
    li r0, 0x0
    li r3, 0x800
    stw r4, 0x54(r5)
    stw r6, 0x60(r5)
    lwz r4, 0xd0(r27)
    stw r4, 0x64(r5)
    lwz r4, 0x198(r27)
    stw r4, 0x860(r5)
    stw r27, 0x864(r5)
    stw r0, 0x868(r5)
    bl TskSendMsg
lbl_8014210C:
    li r0, 0x0
    stw r0, 0x180(r27)
lbl_80142114:
    lwz r3, 0x13c(r27)
    lfs f0, 0x0(r3)
    stfs f0, 0x100(r27)
    lfs f0, 0x4(r3)
    stfs f0, 0x104(r27)
    lfs f0, 0x8(r3)
    stfs f0, 0x108(r27)
    lwz r0, 0x184(r27)
    cmpwi r0, 0x0
    beq lbl_801421B0
    mr r3, r27
    bl fn_8010BE28
    li r0, 0x0
    stw r0, 0x184(r27)
    b lbl_801421B0
lbl_80142150:
    lwz r3, 0x198(r27)
    lbz r0, 0x0(r3)
    ori r0, r0, 0x1
    stb r0, 0x0(r3)
    b lbl_801421B0
lbl_80142164:
    lwz r3, 0x198(r27)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_801421B0
    li r0, 0xa
    stw r0, 0xb8(r27)
    b lbl_801421B0
lbl_80142180:
    lwz r3, 0xc0(r27)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r27)
    bgt lbl_801421B0
    lwz r0, 0xbc(r27)
    stw r0, 0xb8(r27)
    b lbl_801421B0
lbl_8014219C:
    li r0, 0xf1
    stw r0, 0xb8(r27)
lbl_801421A4:
    li r0, -0x1
    li r30, 0x1
    stw r0, 0xb8(r27)
lbl_801421B0:
    mr r3, r30
    lmw r24, 0x80(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_801421C8() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stmw r25, 0x84(r1)
    mr r28, r3
    li r30, 0x0
    lwz r0, 0xb8(r3)
    lwz r31, 0xc8(r3)
    cmpwi r0, 0x32
    beq lbl_801425E8
    bge lbl_80142224
    cmpwi r0, 0xf
    beq lbl_80142588
    bge lbl_80142218
    cmpwi r0, 0xa
    beq lbl_801424E8
    bge lbl_801425E8
    cmpwi r0, 0x0
    beq lbl_80142260
    b lbl_801425E8
lbl_80142218:
    cmpwi r0, 0x28
    beq lbl_801425E8
    b lbl_801425E8
lbl_80142224:
    cmpwi r0, 0xee
    beq lbl_8014259C
    bge lbl_80142248
    cmpwi r0, 0x50
    beq lbl_801425E8
    bge lbl_801425E8
    cmpwi r0, 0x3c
    beq lbl_801425E8
    b lbl_801425E8
lbl_80142248:
    cmpwi r0, 0xf1
    beq lbl_801425DC
    bge lbl_801425E8
    cmpwi r0, 0xf0
    bge lbl_801425D4
    b lbl_801425B8
lbl_80142260:
    lwz r0, 0xec(r28)
    addi r3, r1, 0x44
    lwz r5, 0x1b0(r31)
    lwz r4, 0xe8(r28)
    subfic r25, r0, 0x4000
    lwz r29, 0xd8(r28)
    subf r26, r5, r4
    bl PSMTXIdentity
    addi r0, r25, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x58
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    addi r0, r26, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r27, r5, 2, 16, 29
    rlwinm r26, r0, 2, 16, 29
    lfsx f1, r6, r27
    lfsx f2, r6, r26
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lwz r3, 0x114(r31)
    lha r5, 0xe0(r28)
    lwz r4, 0x3c(r3)
    lha r6, 0xe2(r28)
    bl fn_80114B0C
    lwz r4, lbl_8027703C(r13)
    mr r25, r3
    lfs f5, 0xc(r25)
    li r3, 0x0
    lfs f1, 0x138(r28)
    lfsx f0, r4, r27
    lfs f4, 0x1c(r25)
    fmuls f0, f1, f0
    lfs f2, 0x130(r28)
    lfsx f1, r4, r26
    lfs f3, 0x2c(r25)
    fmadds f0, f2, f1, f0
    stfs f5, 0x8(r1)
    stfs f4, 0xc(r1)
    fadds f0, f5, f0
    stfs f3, 0x10(r1)
    stfs f0, 0x8(r1)
    bl fn_80062090
    lwz r4, lbl_8027703C(r13)
    frsp f2, f1
    stfs f1, 0xc(r1)
    addi r3, r1, 0x14
    lfsx f4, r4, r27
    lfs f3, 0x138(r28)
    lfsx f0, r4, r26
    fneg f4, f4
    lfs f5, 0x130(r28)
    fmuls f0, f3, f0
    lfs f3, 0x10(r1)
    lfs f1, 0x8(r1)
    fmadds f0, f5, f4, f0
    fadds f3, f3, f0
    stfs f3, 0x10(r1)
    bl PSMTXTrans
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lfs f0, 0x8(r1)
    addi r3, r1, 0x44
    lfs f1, 0xc(r1)
    stfs f0, 0x100(r28)
    lfs f0, 0x10(r1)
    stfs f1, 0x104(r28)
    stfs f0, 0x108(r28)
    lwz r4, 0x3c(r29)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r5, 0x3c(r29)
    li r0, 0x0
    lfs f0, lbl_8027AF30(r2)
    mr r3, r25
    lwz r4, 0x0(r5)
    ori r4, r4, 0x20
    stw r4, 0x0(r5)
    lwz r5, 0x1b0(r31)
    lwz r4, 0xe8(r28)
    subf r4, r5, r4
    stw r4, 0xf0(r28)
    lwz r4, 0xec(r28)
    stw r4, 0xf4(r28)
    lwz r4, 0xf0(r28)
    neg r4, r4
    stw r4, 0x30(r28)
    stw r0, 0x34(r28)
    stw r0, 0x38(r28)
    lwz r4, 0x58(r28)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    lwz r5, 0x180(r28)
    cmpwi r5, 0x0
    beq lbl_801424C0
    cmpwi r5, 0x1
    beq lbl_80142464
    b lbl_801424B8
lbl_80142464:
    lwz r4, 0x4(r31)
    lis r3, lbl_8022342C@ha
    addi r29, r3, lbl_8022342C@l
    li r0, 0x480
    addi r4, r4, 0x1
    stw r0, 0x58(r29)
    li r0, 0x0
    li r3, 0x800
    stw r4, 0x54(r29)
    stw r5, 0x60(r29)
    lwz r4, 0xd0(r28)
    stw r4, 0x64(r29)
    lwz r4, 0x198(r28)
    stw r4, 0x860(r29)
    stw r28, 0x864(r29)
    stw r0, 0x868(r29)
    bl TskSendMsg
    lwz r0, 0x860(r29)
    stw r0, 0x13c(r28)
    lwz r0, 0x864(r29)
    stw r0, 0x198(r28)
lbl_801424B8:
    li r0, 0x0
    stw r0, 0x180(r28)
lbl_801424C0:
    lwz r3, 0x13c(r28)
    li r0, 0xee
    lfs f0, 0x0(r3)
    stfs f0, 0x100(r28)
    lfs f0, 0x4(r3)
    stfs f0, 0x104(r28)
    lfs f0, 0x8(r3)
    stfs f0, 0x108(r28)
    stw r0, 0xb8(r28)
    b lbl_801425E8
lbl_801424E8:
    lwz r6, 0x180(r28)
    cmpwi r6, 0x0
    beq lbl_8014254C
    cmpwi r6, 0x1
    beq lbl_80142500
    b lbl_80142544
lbl_80142500:
    lwz r4, 0x4(r31)
    lis r3, lbl_8022342C@ha
    addi r5, r3, lbl_8022342C@l
    li r0, 0x480
    addi r4, r4, 0x1
    stw r0, 0x58(r5)
    li r0, 0x0
    li r3, 0x800
    stw r4, 0x54(r5)
    stw r6, 0x60(r5)
    lwz r4, 0xd0(r28)
    stw r4, 0x64(r5)
    lwz r4, 0x198(r28)
    stw r4, 0x860(r5)
    stw r28, 0x864(r5)
    stw r0, 0x868(r5)
    bl TskSendMsg
lbl_80142544:
    li r0, 0x0
    stw r0, 0x180(r28)
lbl_8014254C:
    lwz r3, 0x13c(r28)
    lfs f0, 0x0(r3)
    stfs f0, 0x100(r28)
    lfs f0, 0x4(r3)
    stfs f0, 0x104(r28)
    lfs f0, 0x8(r3)
    stfs f0, 0x108(r28)
    lwz r0, 0x184(r28)
    cmpwi r0, 0x0
    beq lbl_801425E8
    mr r3, r28
    bl fn_8010BE28
    li r0, 0x0
    stw r0, 0x184(r28)
    b lbl_801425E8
lbl_80142588:
    lwz r3, 0x198(r28)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x1
    stw r0, 0x0(r3)
    b lbl_801425E8
lbl_8014259C:
    lwz r3, 0x198(r28)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_801425E8
    li r0, 0xa
    stw r0, 0xb8(r28)
    b lbl_801425E8
lbl_801425B8:
    lwz r3, 0xc0(r28)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r28)
    bgt lbl_801425E8
    lwz r0, 0xbc(r28)
    stw r0, 0xb8(r28)
    b lbl_801425E8
lbl_801425D4:
    li r0, 0xf1
    stw r0, 0xb8(r28)
lbl_801425DC:
    li r0, -0x1
    li r30, 0x1
    stw r0, 0xb8(r28)
lbl_801425E8:
    mr r3, r30
    lmw r25, 0x84(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_80142600() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stmw r25, 0x84(r1)
    mr r27, r3
    li r31, 0x0
    lwz r0, 0xb8(r3)
    lwz r30, 0xd8(r3)
    cmpwi r0, 0x3c
    lwz r29, 0xc8(r3)
    beq lbl_80142824
    bge lbl_80142654
    cmpwi r0, 0xa
    beq lbl_80142824
    bge lbl_80142648
    cmpwi r0, 0x0
    beq lbl_8014267C
    b lbl_80142824
lbl_80142648:
    cmpwi r0, 0x32
    beq lbl_80142824
    b lbl_80142824
lbl_80142654:
    cmpwi r0, 0xf0
    beq lbl_80142810
    bge lbl_80142670
    cmpwi r0, 0xee
    beq lbl_80142824
    bge lbl_801427F4
    b lbl_80142824
lbl_80142670:
    cmpwi r0, 0xf2
    bge lbl_80142824
    b lbl_80142818
lbl_8014267C:
    lwz r0, 0xec(r27)
    addi r3, r1, 0x44
    lwz r5, 0x1b0(r29)
    lwz r4, 0xe8(r27)
    subfic r25, r0, 0x4000
    subf r28, r5, r4
    bl PSMTXIdentity
    addi r0, r25, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x58
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    addi r0, r28, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r26, r5, 2, 16, 29
    rlwinm r25, r0, 2, 16, 29
    lfsx f1, r6, r26
    lfsx f2, r6, r25
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lwz r3, 0x114(r29)
    lha r5, 0xe0(r27)
    lwz r4, 0x3c(r3)
    mr r6, r5
    bl fn_80114B0C
    lwz r4, lbl_8027703C(r13)
    lfs f8, 0xc(r3)
    lfsx f0, r4, r26
    lfs f3, 0x138(r27)
    lfsx f4, r4, r25
    fneg f1, f0
    fmuls f2, f3, f0
    lfs f5, 0x130(r27)
    fmuls f0, f3, f4
    lfs f6, 0x2c(r3)
    lfs f7, 0x1c(r3)
    fmadds f3, f5, f4, f2
    fmadds f0, f5, f1, f0
    lfs f2, 0x134(r27)
    stfs f7, 0xc(r1)
    addi r3, r1, 0x14
    fadds f1, f8, f3
    stfs f8, 0x8(r1)
    fadds f3, f6, f0
    stfs f6, 0x10(r1)
    stfs f1, 0x8(r1)
    stfs f2, 0xc(r1)
    stfs f3, 0x10(r1)
    bl PSMTXTrans
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lfs f0, 0x8(r1)
    addi r3, r1, 0x44
    lfs f1, 0xc(r1)
    stfs f0, 0x100(r27)
    lfs f0, 0x10(r1)
    stfs f1, 0x104(r27)
    stfs f0, 0x108(r27)
    lwz r4, 0x3c(r30)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r4, 0x3c(r30)
    li r0, 0x0
    lwz r3, 0x0(r4)
    ori r3, r3, 0x20
    stw r3, 0x0(r4)
    stw r28, 0xf0(r27)
    lwz r3, 0xec(r27)
    stw r3, 0xf4(r27)
    lwz r3, 0xf0(r27)
    neg r3, r3
    stw r3, 0x30(r27)
    stw r0, 0x34(r27)
    stw r0, 0x38(r27)
    b lbl_80142824
lbl_801427F4:
    lwz r3, 0xc0(r27)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r27)
    bgt lbl_80142824
    lwz r0, 0xbc(r27)
    stw r0, 0xb8(r27)
    b lbl_80142824
lbl_80142810:
    li r0, 0xf1
    stw r0, 0xb8(r27)
lbl_80142818:
    li r0, -0x1
    li r31, 0x1
    stw r0, 0xb8(r27)
lbl_80142824:
    mr r3, r31
    lmw r25, 0x84(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_8014283C() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    mr r30, r3
    addi r3, r4, lbl_802261D8@l
    stw r29, 0x24(r1)
    lwz r0, 0x90(r3)
    lwz r31, 0x4(r30)
    cmpwi r0, 0x17
    beq lbl_80142914
    lwz r3, 0x978(r31)
    li r4, 0x1
    li r5, 0x12
    bl psCreateGeneratorID
    cmplwi r3, 0x0
    beq lbl_80142A64
    li r4, 0x1
    bl psAddGeneratorAppSRT
    lfs f0, 0x3c(r30)
    mr r29, r3
    li r3, 0x0
    stfs f0, 0x8(r29)
    lfs f0, 0x40(r30)
    stfs f0, 0xc(r29)
    lfs f0, 0x44(r30)
    stfs f0, 0x10(r29)
    bl fn_80062090
    stfs f1, 0xc(r29)
    lis r0, 0x4330
    lfs f4, lbl_8027AF50(r2)
    lwz r3, 0x1b0(r31)
    stw r0, 0x18(r1)
    neg r0, r3
    lfd f2, lbl_8027AF60(r2)
    xoris r0, r0, 0x8000
    lfs f3, lbl_8027AF54(r2)
    stw r0, 0x1c(r1)
    lfs f0, lbl_8027AF58(r2)
    lfd f1, 0x18(r1)
    stfs f4, 0x14(r29)
    fsubs f1, f1, f2
    stfs f4, 0x8(r1)
    fmuls f1, f3, f1
    stfs f4, 0x10(r1)
    stfs f1, 0x18(r29)
    stfs f4, 0x1c(r29)
    stfs f0, 0x24(r29)
    stfs f0, 0x28(r29)
    stfs f1, 0xc(r1)
    stfs f0, 0x2c(r29)
    b lbl_80142A64
lbl_80142914:
    bl get_disable_water
    cmpwi r3, 0x0
    beq lbl_801429C4
    lwz r3, 0x978(r31)
    li r4, 0x1
    li r5, 0x12
    bl psCreateGeneratorID
    cmplwi r3, 0x0
    beq lbl_80142A64
    li r4, 0x1
    bl psAddGeneratorAppSRT
    lfs f0, 0x3c(r30)
    mr r29, r3
    li r3, 0x0
    stfs f0, 0x8(r29)
    lfs f0, 0x40(r30)
    stfs f0, 0xc(r29)
    lfs f0, 0x44(r30)
    stfs f0, 0x10(r29)
    bl fn_80062090
    stfs f1, 0xc(r29)
    lis r0, 0x4330
    lfs f4, lbl_8027AF50(r2)
    lwz r3, 0x1b0(r31)
    stw r0, 0x18(r1)
    neg r0, r3
    lfd f2, lbl_8027AF60(r2)
    xoris r0, r0, 0x8000
    lfs f3, lbl_8027AF54(r2)
    stw r0, 0x1c(r1)
    lfs f0, lbl_8027AF58(r2)
    lfd f1, 0x18(r1)
    stfs f4, 0x14(r29)
    fsubs f1, f1, f2
    stfs f4, 0x8(r1)
    fmuls f1, f3, f1
    stfs f4, 0x10(r1)
    stfs f1, 0x18(r29)
    stfs f4, 0x1c(r29)
    stfs f0, 0x24(r29)
    stfs f0, 0x28(r29)
    stfs f1, 0xc(r1)
    stfs f0, 0x2c(r29)
    b lbl_80142A64
lbl_801429C4:
    lwz r3, 0x978(r31)
    li r4, 0x3
    li r5, 0x1
    bl psCreateGeneratorID
    cmplwi r3, 0x0
    beq lbl_80142A64
    li r4, 0x1
    bl psAddGeneratorAppSRT
    lfs f0, 0x3c(r30)
    mr r29, r3
    li r3, 0x0
    stfs f0, 0x8(r29)
    lfs f0, 0x40(r30)
    stfs f0, 0xc(r29)
    lfs f0, 0x44(r30)
    stfs f0, 0x10(r29)
    bl fn_80062090
    stfs f1, 0xc(r29)
    lis r0, 0x4330
    lfs f4, lbl_8027AF50(r2)
    lwz r3, 0x1b0(r31)
    stw r0, 0x18(r1)
    neg r0, r3
    lfd f2, lbl_8027AF60(r2)
    xoris r0, r0, 0x8000
    lfs f3, lbl_8027AF54(r2)
    stw r0, 0x1c(r1)
    lfs f0, lbl_8027AF5C(r2)
    lfd f1, 0x18(r1)
    stfs f4, 0x14(r29)
    fsubs f1, f1, f2
    stfs f4, 0x8(r1)
    fmuls f1, f3, f1
    stfs f4, 0x10(r1)
    stfs f1, 0x18(r29)
    stfs f4, 0x1c(r29)
    stfs f0, 0x24(r29)
    stfs f0, 0x28(r29)
    stfs f1, 0xc(r1)
    stfs f0, 0x2c(r29)
lbl_80142A64:
    lwz r3, 0x978(r31)
    li r4, 0x1
    li r5, 0x15
    bl psCreateGeneratorID
    cmplwi r3, 0x0
    beq lbl_80142B04
    li r4, 0x1
    bl psAddGeneratorAppSRT
    lfs f0, 0x3c(r30)
    mr r29, r3
    li r3, 0x0
    stfs f0, 0x8(r29)
    lfs f0, 0x40(r30)
    stfs f0, 0xc(r29)
    lfs f0, 0x44(r30)
    stfs f0, 0x10(r29)
    bl fn_80062090
    stfs f1, 0xc(r29)
    lis r0, 0x4330
    lfs f4, lbl_8027AF50(r2)
    lwz r3, 0x1b0(r31)
    stw r0, 0x18(r1)
    neg r0, r3
    lfd f2, lbl_8027AF60(r2)
    xoris r0, r0, 0x8000
    lfs f3, lbl_8027AF54(r2)
    stw r0, 0x1c(r1)
    lfs f0, lbl_8027AF58(r2)
    lfd f1, 0x18(r1)
    stfs f4, 0x14(r29)
    fsubs f1, f1, f2
    stfs f4, 0x8(r1)
    fmuls f1, f3, f1
    stfs f4, 0x10(r1)
    stfs f1, 0x18(r29)
    stfs f4, 0x1c(r29)
    stfs f0, 0x24(r29)
    stfs f0, 0x28(r29)
    stfs f1, 0xc(r1)
    stfs f0, 0x2c(r29)
lbl_80142B04:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_80142B20() {
    nofralloc
    stwu r1, -0xb0(r1)
    mflr r0
    stw r0, 0xb4(r1)
    stfd f31, 0xa0(r1)
    psq_st f31, 0xa8(r1), 0, 0
    stmw r24, 0x80(r1)
    mr r24, r3
    li r28, 0x0
    lwz r0, 0xb8(r3)
    addi r29, r24, 0xc4
    cmpwi r0, 0x3c
    beq lbl_801430C8
    bge lbl_80142B84
    cmpwi r0, 0xb
    beq lbl_80143070
    bge lbl_80142B78
    cmpwi r0, 0x0
    beq lbl_80142BA8
    blt lbl_801430C8
    cmpwi r0, 0xa
    bge lbl_80142DF4
    b lbl_801430C8
lbl_80142B78:
    cmpwi r0, 0x32
    beq lbl_801430C8
    b lbl_801430C8
lbl_80142B84:
    cmpwi r0, 0xf0
    beq lbl_801430AC
    bge lbl_80142B9C
    cmpwi r0, 0xee
    beq lbl_801430C8
    b lbl_801430C8
lbl_80142B9C:
    cmpwi r0, 0xf2
    bge lbl_801430C8
    b lbl_801430BC
lbl_80142BA8:
    lwz r26, 0x4(r29)
    addi r3, r1, 0x50
    lwz r0, 0x24(r29)
    lwz r4, 0x1b0(r26)
    lwz r27, 0x14(r29)
    lwz r30, 0x28(r29)
    subf r25, r4, r0
    bl PSMTXIdentity
    subi r0, r30, 0x3ffe
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x20
    addi r0, r5, 0x1000
    li r4, 0x58
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x50
    addi r3, r1, 0x20
    mr r5, r4
    bl PSMTXConcat
    addi r0, r25, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x20
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r31, r5, 2, 16, 29
    rlwinm r30, r0, 2, 16, 29
    lfsx f1, r6, r31
    lfsx f2, r6, r30
    bl PSMTXRotTrig
    addi r4, r1, 0x50
    addi r3, r1, 0x20
    mr r5, r4
    bl PSMTXConcat
    lwz r3, 0x114(r26)
    lha r5, 0x1c(r29)
    lwz r4, 0x3c(r3)
    mr r6, r5
    bl fn_80114B0C
    lwz r4, lbl_8027703C(r13)
    mr r26, r3
    lfs f7, 0xc(r26)
    addi r3, r1, 0x20
    lfsx f0, r4, r31
    lfs f3, 0x74(r29)
    lfsx f4, r4, r30
    fneg f1, f0
    fmuls f2, f3, f0
    lfs f5, 0x6c(r29)
    fmuls f0, f3, f4
    lfs f6, 0x1c(r26)
    stfs f7, 0x14(r1)
    fmadds f3, f5, f4, f2
    fmadds f0, f5, f1, f0
    lfs f4, 0x2c(r26)
    lfs f2, 0x70(r29)
    fadds f1, f7, f3
    stfs f6, 0x18(r1)
    fadds f2, f6, f2
    fadds f3, f4, f0
    stfs f4, 0x1c(r1)
    stfs f1, 0x14(r1)
    stfs f2, 0x18(r1)
    stfs f3, 0x1c(r1)
    bl PSMTXTrans
    addi r4, r1, 0x50
    addi r3, r1, 0x20
    mr r5, r4
    bl PSMTXConcat
    lfs f0, 0x14(r1)
    addi r3, r1, 0x50
    lfs f1, 0x18(r1)
    stfs f0, 0x3c(r29)
    lfs f0, 0x1c(r1)
    stfs f1, 0x40(r29)
    stfs f0, 0x44(r29)
    lwz r4, 0x3c(r27)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r5, 0x3c(r27)
    li r0, 0x0
    lfs f0, lbl_8027AF50(r2)
    mr r3, r26
    lwz r4, 0x0(r5)
    ori r4, r4, 0x20
    stw r4, 0x0(r5)
    lwz r5, lbl_8027703C(r13)
    lwz r4, 0x28(r29)
    lfs f2, 0x38(r29)
    addi r4, r4, 0x2
    lfsx f1, r5, r31
    srawi r4, r4, 2
    rlwinm r6, r4, 2, 16, 29
    fmuls f2, f2, f1
    lfsx f1, r5, r6
    addi r4, r4, 0x1000
    rlwinm r4, r4, 2, 16, 29
    fmuls f1, f2, f1
    stfs f1, 0x54(r29)
    lwz r5, lbl_8027703C(r13)
    lfs f2, 0x38(r29)
    lfsx f1, r5, r4
    fneg f1, f1
    fmuls f1, f2, f1
    stfs f1, 0x58(r29)
    lwz r4, lbl_8027703C(r13)
    lfs f3, 0x38(r29)
    lfsx f2, r4, r30
    lfsx f1, r4, r6
    fmuls f2, f3, f2
    fmuls f1, f2, f1
    stfs f1, 0x5c(r29)
    stw r25, 0x2c(r29)
    lwz r4, 0x28(r29)
    stw r4, 0x30(r29)
    lwz r4, 0x2c(r29)
    neg r4, r4
    stw r4, 0x30(r24)
    stw r0, 0x34(r24)
    stw r0, 0x38(r24)
    lwz r4, 0x58(r24)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    lwz r3, 0x30(r29)
    li r0, 0x1
    lfs f1, lbl_8027AF68(r2)
    stw r3, 0xc0(r29)
    lfs f0, lbl_8027AF6C(r2)
    stw r0, 0xc4(r29)
    stfs f1, 0xc8(r29)
    stfs f0, 0xcc(r29)
    b lbl_801430C8
lbl_80142DF4:
    lwz r25, 0x4(r29)
    li r3, 0x2
    bl fn_80108C7C
    fmr f31, f1
    li r3, 0x0
    bl fn_80062090
    fadds f2, f1, f31
    lfd f1, lbl_8027AF70(r2)
    lfs f0, 0x40(r29)
    fadd f1, f1, f2
    fcmpo cr0, f0, f1
    bge lbl_80142E6C
    lwz r5, 0xc0(r29)
    lis r4, lbl_8022342C@ha
    lis r3, 0xcccd
    addi r0, r5, 0x222
    addi r4, r4, lbl_8022342C@l
    stw r0, 0xc0(r29)
    subi r0, r3, 0x3333
    lwz r3, 0x30(r29)
    addi r3, r3, 0x666
    stw r3, 0x30(r29)
    lwz r3, 0x34(r4)
    mulhwu r0, r0, r3
    srwi r0, r0, 3
    mulli r0, r0, 0xa
    subf. r0, r0, r3
    bne lbl_80142E6C
    mr r3, r29
    bl fn_8014283C
lbl_80142E6C:
    lwz r5, 0x2c(r29)
    mr r3, r29
    lwz r6, lbl_8027703C(r13)
    addi r0, r5, 0x2
    lwz r4, 0xc0(r29)
    rlwinm r5, r0, 0, 16, 29
    lfs f2, 0x38(r29)
    lfsx f1, r6, r5
    addi r0, r4, 0x2
    rlwinm r0, r0, 0, 16, 29
    fmuls f2, f2, f1
    lfsx f0, r6, r0
    lfd f1, lbl_8027AF78(r2)
    fmuls f0, f2, f0
    stfs f0, 0x54(r29)
    lwz r4, 0xc0(r29)
    lwz r5, lbl_8027703C(r13)
    addi r0, r4, 0x2
    srawi r4, r0, 2
    addi r0, r4, 0x1000
    rlwinm r0, r0, 2, 16, 29
    lfsx f0, r5, r0
    fneg f0, f0
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x58(r29)
    lwz r5, 0x2c(r29)
    lwz r4, 0xc0(r29)
    addi r0, r5, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    lfs f2, 0x38(r29)
    addi r0, r4, 0x2
    addi r4, r5, 0x1000
    rlwinm r4, r4, 2, 16, 29
    rlwinm r0, r0, 0, 16, 29
    lfsx f1, r6, r4
    lfsx f0, r6, r0
    fmuls f1, f2, f1
    fmuls f0, f1, f0
    stfs f0, 0x5c(r29)
    bl fn_8010C448
    lfs f2, 0xc8(r29)
    lfs f1, 0xcc(r29)
    lfd f0, lbl_8027AF80(r2)
    fmuls f1, f2, f1
    stfs f1, 0xc8(r29)
    lfs f1, 0xc8(r29)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_80142F40
    lfs f0, lbl_8027AF5C(r2)
    stfs f0, 0xc8(r29)
lbl_80142F40:
    lfs f0, 0x3c(r29)
    mr r3, r25
    addi r4, r1, 0x8
    stfs f0, 0x8(r1)
    lfs f0, 0x40(r29)
    stfs f0, 0xc(r1)
    lfs f0, 0x44(r29)
    stfs f0, 0x10(r1)
    lfs f1, 0xc8(r29)
    lwz r5, 0x24(r29)
    lwz r6, 0x30(r29)
    bl fn_80132790
    li r3, 0x2
    bl fn_80108C7C
    fmr f31, f1
    li r3, 0x0
    bl fn_80062090
    fadds f2, f1, f31
    lfd f1, lbl_8027AF88(r2)
    lfs f0, 0x40(r29)
    fadd f1, f1, f2
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801430C8
    li r3, 0x2
    bl fn_80108C7C
    fmr f31, f1
    li r3, 0x0
    bl fn_80062090
    fadds f2, f1, f31
    lfd f0, lbl_8027AF88(r2)
    lfs f1, lbl_8027AF90(r2)
    mr r4, r25
    addi r3, r29, 0xc4
    addi r5, r29, 0x3c
    fadd f0, f0, f2
    li r7, 0x7000
    frsp f0, f0
    stfs f0, 0x40(r29)
    lwz r6, 0x24(r29)
    bl fn_80132300
    li r0, 0xb
    li r3, 0x0
    stw r0, 0xb8(r24)
    li r4, -0x200
    lwz r5, 0x2c(r29)
    lwz r6, lbl_8027703C(r13)
    addi r0, r5, 0x2
    lfs f2, 0xd0(r29)
    rlwinm r0, r0, 0, 16, 29
    lfs f0, 0x4000(r6)
    lfsx f1, r6, r0
    fmuls f1, f2, f1
    fmuls f0, f1, f0
    stfs f0, 0x54(r29)
    lwz r5, lbl_8027703C(r13)
    lfs f1, 0xd0(r29)
    addis r5, r5, 0x1
    lfs f0, -0x8000(r5)
    fneg f0, f0
    fmuls f0, f1, f0
    stfs f0, 0x58(r29)
    lwz r5, 0x2c(r29)
    lwz r6, lbl_8027703C(r13)
    addi r0, r5, 0x2
    lfs f2, 0xd0(r29)
    srawi r5, r0, 2
    lfs f0, 0x4000(r6)
    addi r0, r5, 0x1000
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r0
    fmuls f1, f2, f1
    fmuls f0, f1, f0
    stfs f0, 0x5c(r29)
    bl fn_80108D6C
    b lbl_801430C8
lbl_80143070:
    mr r3, r29
    bl fn_8010C448
    lis r4, lbl_8022342C@ha
    lis r3, 0xcccd
    addi r4, r4, lbl_8022342C@l
    lwz r4, 0x34(r4)
    subi r0, r3, 0x3333
    mulhwu r0, r0, r4
    srwi r0, r0, 3
    mulli r0, r0, 0xa
    subf. r0, r0, r4
    bne lbl_801430C8
    mr r3, r29
    bl fn_8014283C
    b lbl_801430C8
lbl_801430AC:
    li r3, 0x0
    li r0, 0xf1
    stw r3, 0xc4(r29)
    stw r0, 0xb8(r24)
lbl_801430BC:
    li r0, -0x1
    li r28, 0x1
    stw r0, 0xb8(r24)
lbl_801430C8:
    mr r3, r28
    psq_l f31, 0xa8(r1), 0, 0
    lfd f31, 0xa0(r1)
    lmw r24, 0x80(r1)
    lwz r0, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void fn_801430E8() {
    nofralloc
    stwu r1, -0xd0(r1)
    mflr r0
    stw r0, 0xd4(r1)
    stmw r23, 0xac(r1)
    mr r24, r3
    li r28, 0x0
    addi r29, r24, 0xc4
    lwz r0, 0xb8(r3)
    cmpwi r0, 0x3c
    beq lbl_801440D0
    bge lbl_80143138
    cmpwi r0, 0xa
    beq lbl_801435F0
    bge lbl_8014312C
    cmpwi r0, 0x0
    beq lbl_8014315C
    b lbl_801440D0
lbl_8014312C:
    cmpwi r0, 0x32
    beq lbl_801440D0
    b lbl_801440D0
lbl_80143138:
    cmpwi r0, 0xf0
    beq lbl_801440BC
    bge lbl_80143150
    cmpwi r0, 0xee
    beq lbl_801440D0
    b lbl_801440D0
lbl_80143150:
    cmpwi r0, 0xf2
    bge lbl_801440D0
    b lbl_801440C4
lbl_8014315C:
    lwz r26, 0x4(r29)
    addi r3, r1, 0x50
    lwz r0, 0x24(r29)
    lwz r4, 0x1b0(r26)
    lwz r27, 0x14(r29)
    lwz r30, 0x28(r29)
    subf r25, r4, r0
    bl PSMTXIdentity
    subi r0, r30, 0x3ffe
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x20
    addi r0, r5, 0x1000
    li r4, 0x58
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x50
    addi r3, r1, 0x20
    mr r5, r4
    bl PSMTXConcat
    addi r0, r25, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x20
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r31, r5, 2, 16, 29
    rlwinm r30, r0, 2, 16, 29
    lfsx f1, r6, r31
    lfsx f2, r6, r30
    bl PSMTXRotTrig
    addi r4, r1, 0x50
    addi r3, r1, 0x20
    mr r5, r4
    bl PSMTXConcat
    lwz r3, 0x114(r26)
    lha r5, 0x1c(r29)
    lwz r4, 0x3c(r3)
    mr r6, r5
    bl fn_80114B0C
    mr r23, r3
    lwz r4, lbl_8027703C(r13)
    lfs f8, 0xc(r23)
    addi r3, r1, 0x20
    stfs f8, 0x14(r1)
    lfs f7, 0x1c(r23)
    stfs f7, 0x18(r1)
    lfs f6, 0x2c(r23)
    stfs f6, 0x1c(r1)
    lfsx f0, r4, r31
    lfs f3, 0x74(r29)
    lfsx f4, r4, r30
    fneg f1, f0
    fmuls f2, f3, f0
    lfs f5, 0x6c(r29)
    fmuls f0, f3, f4
    fmadds f2, f5, f4, f2
    fmadds f0, f5, f1, f0
    fadds f1, f8, f2
    fadds f3, f6, f0
    stfs f1, 0x14(r1)
    lfs f0, 0x70(r29)
    fadds f2, f7, f0
    stfs f3, 0x1c(r1)
    stfs f2, 0x18(r1)
    bl PSMTXTrans
    addi r4, r1, 0x50
    addi r3, r1, 0x20
    mr r5, r4
    bl PSMTXConcat
    lfs f0, 0x14(r1)
    addi r3, r1, 0x50
    stfs f0, 0x3c(r29)
    lfs f0, 0x18(r1)
    stfs f0, 0x40(r29)
    lfs f0, 0x1c(r1)
    stfs f0, 0x44(r29)
    lwz r4, 0x3c(r27)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r5, 0x3c(r27)
    li r0, 0x0
    lfs f0, lbl_8027AF50(r2)
    mr r3, r23
    lwz r4, 0x0(r5)
    ori r4, r4, 0x20
    stw r4, 0x0(r5)
    lwz r5, lbl_8027703C(r13)
    lwz r4, 0x28(r29)
    lfs f2, 0x38(r29)
    addi r4, r4, 0x2
    lfsx f1, r5, r31
    srawi r4, r4, 2
    rlwinm r6, r4, 2, 16, 29
    fmuls f2, f2, f1
    lfsx f1, r5, r6
    addi r4, r4, 0x1000
    rlwinm r4, r4, 2, 16, 29
    fmuls f1, f2, f1
    stfs f1, 0x54(r29)
    lwz r5, lbl_8027703C(r13)
    lfs f2, 0x38(r29)
    lfsx f1, r5, r4
    fneg f1, f1
    fmuls f1, f2, f1
    stfs f1, 0x58(r29)
    lwz r4, lbl_8027703C(r13)
    lfs f3, 0x38(r29)
    lfsx f2, r4, r30
    lfsx f1, r4, r6
    fmuls f2, f3, f2
    fmuls f1, f2, f1
    stfs f1, 0x5c(r29)
    stw r25, 0x2c(r29)
    lwz r4, 0x28(r29)
    stw r4, 0x30(r29)
    lwz r4, 0x2c(r29)
    neg r4, r4
    stw r4, 0x30(r24)
    stw r0, 0x34(r24)
    stw r0, 0x38(r24)
    lwz r4, 0x58(r24)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    lwz r0, 0xbc(r29)
    cmpwi r0, 0x2
    beq lbl_801433FC
    bge lbl_801433A4
    cmpwi r0, 0x0
    beq lbl_801433B4
    bge lbl_801433D8
    b lbl_8014345C
lbl_801433A4:
    cmpwi r0, 0x4
    beq lbl_80143440
    bge lbl_8014345C
    b lbl_80143420
lbl_801433B4:
    li r3, 0x0
    li r0, 0xa
    stw r3, 0xc0(r29)
    lfs f1, lbl_8027AF94(r2)
    stw r0, 0xc4(r29)
    lfs f0, lbl_8027AF6C(r2)
    stfs f1, 0xc8(r29)
    stfs f0, 0xcc(r29)
    b lbl_8014345C
lbl_801433D8:
    li r3, 0x0
    li r0, 0x1
    stw r3, 0xc0(r29)
    lfs f1, lbl_8027AF98(r2)
    stw r0, 0xc4(r29)
    lfs f0, lbl_8027AF9C(r2)
    stfs f1, 0xc8(r29)
    stfs f0, 0xcc(r29)
    b lbl_8014345C
lbl_801433FC:
    li r3, 0x0
    li r0, 0xa
    stw r3, 0xc0(r29)
    lfs f1, lbl_8027AF98(r2)
    stw r0, 0xc4(r29)
    lfs f0, lbl_8027AF9C(r2)
    stfs f1, 0xc8(r29)
    stfs f0, 0xcc(r29)
    b lbl_8014345C
lbl_80143420:
    li r0, 0x0
    lfs f1, lbl_8027AF98(r2)
    stw r0, 0xc0(r29)
    lfs f0, lbl_8027AF9C(r2)
    stw r0, 0xc4(r29)
    stfs f1, 0xc8(r29)
    stfs f0, 0xcc(r29)
    b lbl_8014345C
lbl_80143440:
    li r0, 0x0
    lfs f1, lbl_8027AF94(r2)
    stw r0, 0xc0(r29)
    lfs f0, lbl_8027AF6C(r2)
    stw r0, 0xc4(r29)
    stfs f1, 0xc8(r29)
    stfs f0, 0xcc(r29)
lbl_8014345C:
    lfs f0, 0x3c(r29)
    lwz r25, lbl_8027703C(r13)
    stfs f0, 0x14(r1)
    lfs f0, 0x40(r29)
    stfs f0, 0x18(r1)
    lfs f0, 0x44(r29)
    stfs f0, 0x1c(r1)
    lwz r3, 0x2c(r29)
    addi r0, r3, 0x2
    srawi r24, r0, 2
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lis r4, 0x4330
    stw r0, 0x84(r1)
    addi r0, r24, 0x1000
    rlwinm r3, r0, 2, 16, 29
    lfd f2, lbl_8027AF60(r2)
    stw r4, 0x80(r1)
    rlwinm r0, r24, 2, 16, 29
    lfd f0, lbl_8027AFB0(r2)
    lfd f1, 0x80(r1)
    lfd f5, lbl_8027AFB8(r2)
    fsub f1, f1, f2
    lfd f4, lbl_8027AFA8(r2)
    lfsx f3, r25, r3
    lfs f2, lbl_8027AFA0(r2)
    fmul f6, f0, f1
    lfsx f1, r25, r0
    lfs f0, 0x14(r1)
    fdiv f5, f6, f5
    fadd f4, f4, f5
    frsp f4, f4
    fmuls f3, f3, f4
    fmadds f1, f2, f1, f3
    fadds f0, f0, f1
    stfs f0, 0x14(r1)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x8c(r1)
    lfd f2, lbl_8027AF60(r2)
    stw r0, 0x88(r1)
    lwz r3, 0x28(r29)
    lfd f1, 0x88(r1)
    lfd f0, lbl_8027AFB0(r2)
    addi r0, r3, 0x2
    fsub f1, f1, f2
    srawi r3, r0, 2
    addi r0, r3, 0x1000
    lfd f4, lbl_8027AFB8(r2)
    lfd f3, lbl_8027AFA8(r2)
    rlwinm r0, r0, 2, 16, 29
    fmul f5, f0, f1
    lwz r24, lbl_8027703C(r13)
    lfs f2, lbl_8027AFA0(r2)
    lfsx f0, r24, r0
    fdiv f4, f5, f4
    fadd f3, f3, f4
    fneg f1, f0
    lfs f0, 0x18(r1)
    frsp f3, f3
    fmadds f1, f2, f1, f3
    fadds f0, f0, f1
    stfs f0, 0x18(r1)
    lwz r3, 0x2c(r29)
    addi r0, r3, 0x2
    srawi r25, r0, 2
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lis r4, 0x4330
    stw r0, 0x94(r1)
    rlwinm r3, r25, 2, 16, 29
    lfsx f0, r24, r3
    addi r0, r25, 0x1000
    stw r4, 0x90(r1)
    rlwinm r0, r0, 2, 16, 29
    lfd f4, lbl_8027AF60(r2)
    fneg f3, f0
    lfd f2, 0x90(r1)
    mr r3, r26
    lfd f1, lbl_8027AFB0(r2)
    addi r4, r1, 0x14
    fsub f0, f2, f4
    lfd f5, lbl_8027AFB8(r2)
    lfd f4, lbl_8027AFA8(r2)
    fmul f6, f1, f0
    lfs f2, lbl_8027AFA0(r2)
    lfsx f1, r24, r0
    lfs f0, 0x1c(r1)
    fdiv f5, f6, f5
    fadd f4, f4, f5
    frsp f4, f4
    fmuls f3, f3, f4
    fmadds f1, f2, f1, f3
    fadds f0, f0, f1
    stfs f0, 0x1c(r1)
    lfs f1, 0xc8(r29)
    lwz r5, 0x24(r29)
    lwz r6, 0x28(r29)
    bl fn_80132790
    b lbl_801440D0
lbl_801435F0:
    lwz r25, 0x4(r29)
    mr r3, r29
    bl fn_8010C448
    lwz r0, 0xbc(r29)
    cmpwi r0, 0x2
    beq lbl_80143AAC
    bge lbl_8014361C
    cmpwi r0, 0x0
    beq lbl_8014362C
    bge lbl_8014388C
    b lbl_801440AC
lbl_8014361C:
    cmpwi r0, 0x4
    beq lbl_80143EA0
    bge lbl_801440AC
    b lbl_80143CC8
lbl_8014362C:
    lfs f2, 0xc8(r29)
    lfs f1, 0xcc(r29)
    lfd f0, lbl_8027AFC0(r2)
    fmuls f1, f2, f1
    stfs f1, 0xc8(r29)
    lfs f1, 0xc8(r29)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_80143658
    lfs f0, lbl_8027AFC8(r2)
    stfs f0, 0xc8(r29)
lbl_80143658:
    lwz r3, 0xc0(r29)
    slwi r0, r3, 30
    srwi r3, r3, 31
    subf r0, r3, r0
    rotlwi r0, r0, 2
    add. r0, r0, r3
    bne lbl_801440AC
    lfs f0, 0x3c(r29)
    lwz r27, lbl_8027703C(r13)
    stfs f0, 0x8(r1)
    lfs f0, 0x40(r29)
    stfs f0, 0xc(r1)
    lfs f0, 0x44(r29)
    stfs f0, 0x10(r1)
    lwz r3, 0x2c(r29)
    addi r0, r3, 0x2
    srawi r26, r0, 2
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lis r4, 0x4330
    stw r0, 0x94(r1)
    addi r0, r26, 0x1000
    rlwinm r3, r0, 2, 16, 29
    lfd f2, lbl_8027AF60(r2)
    stw r4, 0x90(r1)
    rlwinm r0, r26, 2, 16, 29
    lfd f0, lbl_8027AFB0(r2)
    lfd f1, 0x90(r1)
    lfd f5, lbl_8027AFB8(r2)
    fsub f1, f1, f2
    lfd f4, lbl_8027AFA8(r2)
    lfsx f3, r27, r3
    lfs f2, lbl_8027AFA0(r2)
    fmul f6, f0, f1
    lfsx f1, r27, r0
    lfs f0, 0x8(r1)
    fdiv f5, f6, f5
    fadd f4, f4, f5
    frsp f4, f4
    fmuls f3, f3, f4
    fmadds f1, f2, f1, f3
    fadds f0, f0, f1
    stfs f0, 0x8(r1)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x8c(r1)
    lfd f2, lbl_8027AF60(r2)
    stw r0, 0x88(r1)
    lwz r3, 0x28(r29)
    lfd f1, 0x88(r1)
    lfd f0, lbl_8027AFB0(r2)
    addi r0, r3, 0x2
    fsub f1, f1, f2
    srawi r3, r0, 2
    addi r0, r3, 0x1000
    lfd f4, lbl_8027AFB8(r2)
    lfd f3, lbl_8027AFA8(r2)
    rlwinm r0, r0, 2, 16, 29
    fmul f5, f0, f1
    lwz r27, lbl_8027703C(r13)
    lfs f2, lbl_8027AFA0(r2)
    lfsx f0, r27, r0
    fdiv f4, f5, f4
    fadd f3, f3, f4
    fneg f1, f0
    lfs f0, 0xc(r1)
    frsp f3, f3
    fmadds f1, f2, f1, f3
    fadds f0, f0, f1
    stfs f0, 0xc(r1)
    lwz r3, 0x2c(r29)
    addi r0, r3, 0x2
    srawi r26, r0, 2
    bl HSD_Rand
    lis r4, 0x4330
    xoris r0, r3, 0x8000
    stw r0, 0x84(r1)
    rlwinm r3, r26, 2, 16, 29
    lfsx f0, r27, r3
    addi r0, r26, 0x1000
    stw r4, 0x80(r1)
    rlwinm r0, r0, 2, 16, 29
    lfd f8, lbl_8027AF60(r2)
    fneg f4, f0
    lfd f2, 0x80(r1)
    lfd f1, lbl_8027AFB0(r2)
    fsub f0, f2, f8
    lfd f6, lbl_8027AFB8(r2)
    lfd f5, lbl_8027AFA8(r2)
    lfs f3, lbl_8027AFA0(r2)
    fmul f7, f1, f0
    lfsx f2, r27, r0
    lfs f0, 0x10(r1)
    stw r4, 0x98(r1)
    lfs f1, lbl_8027AFCC(r2)
    fdiv f6, f7, f6
    fadd f5, f5, f6
    frsp f5, f5
    fmuls f4, f4, f5
    fmadds f2, f3, f2, f4
    fadds f0, f0, f2
    stfs f0, 0x10(r1)
    lwz r3, 0xc4(r29)
    addi r0, r3, 0x3
    stw r0, 0xc4(r29)
    lwz r0, 0xc4(r29)
    lwz r4, 0x28(r29)
    xoris r0, r0, 0x8000
    stw r0, 0x9c(r1)
    cmpwi r4, 0x4000
    lfd f0, 0x98(r1)
    fsubs f0, f0, f8
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0xa0(r1)
    lwz r0, 0xa4(r1)
    add r6, r4, r0
    bge lbl_80143844
    cmpwi r6, 0x4000
    ble lbl_80143860
    li r6, 0x4000
    b lbl_80143860
lbl_80143844:
    lis r3, 0x1
    addi r0, r3, -0x8000
    cmpw r4, r0
    bge lbl_80143860
    cmpw r6, r0
    ble lbl_80143860
    mr r6, r0
lbl_80143860:
    lfs f1, 0xc8(r29)
    mr r3, r25
    lwz r5, 0x24(r29)
    addi r4, r1, 0x8
    bl fn_80132790
    lwz r0, 0xc0(r29)
    cmpwi r0, 0x2d
    blt lbl_801440AC
    li r0, 0xf0
    stw r0, 0xb8(r24)
    b lbl_801440AC
lbl_8014388C:
    lfs f2, 0xc8(r29)
    lfs f1, 0xcc(r29)
    lfd f0, lbl_8027AFD0(r2)
    fmuls f1, f2, f1
    stfs f1, 0xc8(r29)
    lfs f1, 0xc8(r29)
    fcmpo cr0, f1, f0
    ble lbl_801438B4
    lfs f0, lbl_8027AFD8(r2)
    stfs f0, 0xc8(r29)
lbl_801438B4:
    lwz r3, 0xc0(r29)
    slwi r0, r3, 30
    srwi r3, r3, 31
    subf r0, r3, r0
    rotlwi r0, r0, 2
    add. r0, r0, r3
    bne lbl_801440AC
    lfs f0, 0x3c(r29)
    lwz r26, lbl_8027703C(r13)
    stfs f0, 0x8(r1)
    lfs f0, 0x40(r29)
    stfs f0, 0xc(r1)
    lfs f0, 0x44(r29)
    stfs f0, 0x10(r1)
    lwz r3, 0x2c(r29)
    addi r0, r3, 0x2
    srawi r24, r0, 2
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lis r4, 0x4330
    stw r0, 0xa4(r1)
    addi r0, r24, 0x1000
    rlwinm r3, r0, 2, 16, 29
    lfd f2, lbl_8027AF60(r2)
    stw r4, 0xa0(r1)
    rlwinm r0, r24, 2, 16, 29
    lfd f0, lbl_8027AFB0(r2)
    lfd f1, 0xa0(r1)
    lfd f5, lbl_8027AFB8(r2)
    fsub f1, f1, f2
    lfd f4, lbl_8027AFA8(r2)
    lfsx f3, r26, r3
    lfs f2, lbl_8027AFA0(r2)
    fmul f6, f0, f1
    lfsx f1, r26, r0
    lfs f0, 0x8(r1)
    fdiv f5, f6, f5
    fadd f4, f4, f5
    frsp f4, f4
    fmuls f3, f3, f4
    fmadds f1, f2, f1, f3
    fadds f0, f0, f1
    stfs f0, 0x8(r1)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x9c(r1)
    lfd f2, lbl_8027AF60(r2)
    stw r0, 0x98(r1)
    lwz r3, 0x28(r29)
    lfd f1, 0x98(r1)
    lfd f0, lbl_8027AFB0(r2)
    addi r0, r3, 0x2
    fsub f1, f1, f2
    srawi r3, r0, 2
    addi r0, r3, 0x1000
    lfd f4, lbl_8027AFB8(r2)
    lfd f3, lbl_8027AFA8(r2)
    rlwinm r0, r0, 2, 16, 29
    fmul f5, f0, f1
    lwz r26, lbl_8027703C(r13)
    lfs f2, lbl_8027AFA0(r2)
    lfsx f0, r26, r0
    fdiv f4, f5, f4
    fadd f3, f3, f4
    fneg f1, f0
    lfs f0, 0xc(r1)
    frsp f3, f3
    fmadds f1, f2, f1, f3
    fadds f0, f0, f1
    stfs f0, 0xc(r1)
    lwz r3, 0x2c(r29)
    addi r0, r3, 0x2
    srawi r24, r0, 2
    bl HSD_Rand
    lis r4, 0x4330
    xoris r0, r3, 0x8000
    stw r0, 0x94(r1)
    rlwinm r3, r24, 2, 16, 29
    lfsx f0, r26, r3
    addi r0, r24, 0x1000
    stw r4, 0x90(r1)
    rlwinm r0, r0, 2, 16, 29
    lfd f8, lbl_8027AF60(r2)
    fneg f4, f0
    lfd f2, 0x90(r1)
    lfd f1, lbl_8027AFB0(r2)
    fsub f0, f2, f8
    lfd f6, lbl_8027AFB8(r2)
    lfd f5, lbl_8027AFA8(r2)
    lfs f3, lbl_8027AFA0(r2)
    fmul f7, f1, f0
    lfsx f2, r26, r0
    lfs f0, 0x10(r1)
    stw r4, 0x88(r1)
    lfs f1, lbl_8027AFCC(r2)
    fdiv f6, f7, f6
    fadd f5, f5, f6
    frsp f5, f5
    fmuls f4, f4, f5
    fmadds f2, f3, f2, f4
    fadds f0, f0, f2
    stfs f0, 0x10(r1)
    lwz r3, 0xc4(r29)
    addi r0, r3, 0x3
    stw r0, 0xc4(r29)
    lwz r0, 0xc4(r29)
    lwz r3, 0x28(r29)
    xoris r0, r0, 0x8000
    stw r0, 0x8c(r1)
    lfd f0, 0x88(r1)
    fsubs f0, f0, f8
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x80(r1)
    lwz r0, 0x84(r1)
    add r6, r3, r0
    cmpwi r6, 0x4000
    ble lbl_80143A94
    li r6, 0x4000
lbl_80143A94:
    lfs f1, 0xc8(r29)
    mr r3, r25
    lwz r5, 0x24(r29)
    addi r4, r1, 0x8
    bl fn_80132790
    b lbl_801440AC
lbl_80143AAC:
    lfs f2, 0xc8(r29)
    lfs f1, 0xcc(r29)
    lfd f0, lbl_8027AFD0(r2)
    fmuls f1, f2, f1
    stfs f1, 0xc8(r29)
    lfs f1, 0xc8(r29)
    fcmpo cr0, f1, f0
    ble lbl_80143AD4
    lfs f0, lbl_8027AFD8(r2)
    stfs f0, 0xc8(r29)
lbl_80143AD4:
    lwz r3, 0xc0(r29)
    slwi r0, r3, 30
    srwi r3, r3, 31
    subf r0, r3, r0
    rotlwi r0, r0, 2
    add. r0, r0, r3
    bne lbl_801440AC
    lfs f0, 0x3c(r29)
    lwz r26, lbl_8027703C(r13)
    stfs f0, 0x8(r1)
    lfs f0, 0x40(r29)
    stfs f0, 0xc(r1)
    lfs f0, 0x44(r29)
    stfs f0, 0x10(r1)
    lwz r3, 0x2c(r29)
    addi r0, r3, 0x2
    srawi r24, r0, 2
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lis r4, 0x4330
    stw r0, 0xa4(r1)
    addi r0, r24, 0x1000
    rlwinm r3, r0, 2, 16, 29
    lfd f2, lbl_8027AF60(r2)
    stw r4, 0xa0(r1)
    rlwinm r0, r24, 2, 16, 29
    lfd f0, lbl_8027AFB0(r2)
    lfd f1, 0xa0(r1)
    lfd f5, lbl_8027AFB8(r2)
    fsub f1, f1, f2
    lfd f4, lbl_8027AFA8(r2)
    lfsx f3, r26, r3
    lfs f2, lbl_8027AFA0(r2)
    fmul f6, f0, f1
    lfsx f1, r26, r0
    lfs f0, 0x8(r1)
    fdiv f5, f6, f5
    fadd f4, f4, f5
    frsp f4, f4
    fmuls f3, f3, f4
    fmadds f1, f2, f1, f3
    fadds f0, f0, f1
    stfs f0, 0x8(r1)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x9c(r1)
    lfd f2, lbl_8027AF60(r2)
    stw r0, 0x98(r1)
    lwz r3, 0x28(r29)
    lfd f1, 0x98(r1)
    lfd f0, lbl_8027AFB0(r2)
    addi r0, r3, 0x2
    fsub f1, f1, f2
    srawi r3, r0, 2
    addi r0, r3, 0x1000
    lfd f4, lbl_8027AFB8(r2)
    lfd f3, lbl_8027AFA8(r2)
    rlwinm r0, r0, 2, 16, 29
    fmul f5, f0, f1
    lwz r26, lbl_8027703C(r13)
    lfs f2, lbl_8027AFA0(r2)
    lfsx f0, r26, r0
    fdiv f4, f5, f4
    fadd f3, f3, f4
    fneg f1, f0
    lfs f0, 0xc(r1)
    frsp f3, f3
    fmadds f1, f2, f1, f3
    fadds f0, f0, f1
    stfs f0, 0xc(r1)
    lwz r3, 0x2c(r29)
    addi r0, r3, 0x2
    srawi r24, r0, 2
    bl HSD_Rand
    lis r4, 0x4330
    xoris r0, r3, 0x8000
    stw r0, 0x94(r1)
    rlwinm r3, r24, 2, 16, 29
    lfsx f0, r26, r3
    addi r0, r24, 0x1000
    stw r4, 0x90(r1)
    rlwinm r0, r0, 2, 16, 29
    lfd f8, lbl_8027AF60(r2)
    fneg f4, f0
    lfd f2, 0x90(r1)
    lfd f1, lbl_8027AFB0(r2)
    fsub f0, f2, f8
    lfd f6, lbl_8027AFB8(r2)
    lfd f5, lbl_8027AFA8(r2)
    lfs f3, lbl_8027AFA0(r2)
    fmul f7, f1, f0
    lfsx f2, r26, r0
    lfs f0, 0x10(r1)
    stw r4, 0x88(r1)
    lfs f1, lbl_8027AFCC(r2)
    fdiv f6, f7, f6
    fadd f5, f5, f6
    frsp f5, f5
    fmuls f4, f4, f5
    fmadds f2, f3, f2, f4
    fadds f0, f0, f2
    stfs f0, 0x10(r1)
    lwz r3, 0xc4(r29)
    addi r0, r3, 0x2
    stw r0, 0xc4(r29)
    lwz r3, 0xc4(r29)
    lwz r0, 0x28(r29)
    xoris r3, r3, 0x8000
    stw r3, 0x8c(r1)
    lfd f0, 0x88(r1)
    fsubs f0, f0, f8
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x80(r1)
    lwz r3, 0x84(r1)
    subf. r6, r3, r0
    bge lbl_80143CB0
    li r6, 0x0
lbl_80143CB0:
    lfs f1, 0xc8(r29)
    mr r3, r25
    lwz r5, 0x24(r29)
    addi r4, r1, 0x8
    bl fn_80132790
    b lbl_801440AC
lbl_80143CC8:
    lfs f2, 0xc8(r29)
    lfs f1, 0xcc(r29)
    lfd f0, lbl_8027AFD0(r2)
    fmuls f1, f2, f1
    stfs f1, 0xc8(r29)
    lfs f1, 0xc8(r29)
    fcmpo cr0, f1, f0
    ble lbl_80143CF0
    lfs f0, lbl_8027AFD8(r2)
    stfs f0, 0xc8(r29)
lbl_80143CF0:
    lwz r3, 0xc0(r29)
    slwi r0, r3, 30
    srwi r3, r3, 31
    subf r0, r3, r0
    rotlwi r0, r0, 2
    add. r0, r0, r3
    bne lbl_801440AC
    lfs f0, 0x3c(r29)
    lwz r26, lbl_8027703C(r13)
    stfs f0, 0x8(r1)
    lfs f0, 0x40(r29)
    stfs f0, 0xc(r1)
    lfs f0, 0x44(r29)
    stfs f0, 0x10(r1)
    lwz r3, 0x2c(r29)
    addi r0, r3, 0x2
    srawi r24, r0, 2
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lis r4, 0x4330
    stw r0, 0xa4(r1)
    addi r0, r24, 0x1000
    rlwinm r3, r0, 2, 16, 29
    lfd f2, lbl_8027AF60(r2)
    stw r4, 0xa0(r1)
    rlwinm r0, r24, 2, 16, 29
    lfd f0, lbl_8027AFB0(r2)
    lfd f1, 0xa0(r1)
    lfd f5, lbl_8027AFB8(r2)
    fsub f1, f1, f2
    lfd f4, lbl_8027AFA8(r2)
    lfsx f3, r26, r3
    lfs f2, lbl_8027AFA0(r2)
    fmul f6, f0, f1
    lfsx f1, r26, r0
    lfs f0, 0x8(r1)
    fdiv f5, f6, f5
    fadd f4, f4, f5
    frsp f4, f4
    fmuls f3, f3, f4
    fmadds f1, f2, f1, f3
    fadds f0, f0, f1
    stfs f0, 0x8(r1)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x9c(r1)
    lfd f2, lbl_8027AF60(r2)
    stw r0, 0x98(r1)
    lwz r3, 0x28(r29)
    lfd f1, 0x98(r1)
    lfd f0, lbl_8027AFB0(r2)
    addi r0, r3, 0x2
    fsub f1, f1, f2
    srawi r3, r0, 2
    addi r0, r3, 0x1000
    lfd f4, lbl_8027AFB8(r2)
    lfd f3, lbl_8027AFA8(r2)
    rlwinm r0, r0, 2, 16, 29
    fmul f5, f0, f1
    lwz r26, lbl_8027703C(r13)
    lfs f2, lbl_8027AFA0(r2)
    lfsx f0, r26, r0
    fdiv f4, f5, f4
    fadd f3, f3, f4
    fneg f1, f0
    lfs f0, 0xc(r1)
    frsp f3, f3
    fmadds f1, f2, f1, f3
    fadds f0, f0, f1
    stfs f0, 0xc(r1)
    lwz r3, 0x2c(r29)
    addi r0, r3, 0x2
    srawi r24, r0, 2
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lis r4, 0x4330
    stw r0, 0x94(r1)
    rlwinm r3, r24, 2, 16, 29
    lfsx f0, r26, r3
    addi r0, r24, 0x1000
    stw r4, 0x90(r1)
    rlwinm r0, r0, 2, 16, 29
    lfd f4, lbl_8027AF60(r2)
    fneg f3, f0
    lfd f2, 0x90(r1)
    mr r3, r25
    lfd f1, lbl_8027AFB0(r2)
    addi r4, r1, 0x8
    fsub f0, f2, f4
    lfd f5, lbl_8027AFB8(r2)
    lfd f4, lbl_8027AFA8(r2)
    fmul f6, f1, f0
    lfs f2, lbl_8027AFA0(r2)
    lfsx f1, r26, r0
    lfs f0, 0x10(r1)
    fdiv f5, f6, f5
    fadd f4, f4, f5
    frsp f4, f4
    fmuls f3, f3, f4
    fmadds f1, f2, f1, f3
    fadds f0, f0, f1
    stfs f0, 0x10(r1)
    lfs f1, 0xc8(r29)
    lwz r5, 0x24(r29)
    lwz r6, 0x28(r29)
    bl fn_80132790
    b lbl_801440AC
lbl_80143EA0:
    lfs f2, 0xc8(r29)
    lfs f1, 0xcc(r29)
    lfd f0, lbl_8027AF80(r2)
    fmuls f1, f2, f1
    stfs f1, 0xc8(r29)
    lfs f1, 0xc8(r29)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_80143F04
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xa4(r1)
    lfd f3, lbl_8027AF60(r2)
    stw r0, 0xa0(r1)
    lfd f2, lbl_8027AFE0(r2)
    lfd f0, 0xa0(r1)
    lfd f1, lbl_8027AFB8(r2)
    fsub f3, f0, f3
    lfd f0, lbl_8027AFC0(r2)
    fmul f2, f2, f3
    fdiv f1, f2, f1
    fadd f0, f0, f1
    frsp f0, f0
    stfs f0, 0xc8(r29)
lbl_80143F04:
    lwz r0, 0xc0(r29)
    srwi r3, r0, 31
    clrlwi r0, r0, 31
    xor r0, r0, r3
    subf. r0, r3, r0
    bne lbl_801440AC
    lfs f0, 0x3c(r29)
    lwz r26, lbl_8027703C(r13)
    stfs f0, 0x8(r1)
    lfs f0, 0x40(r29)
    stfs f0, 0xc(r1)
    lfs f0, 0x44(r29)
    stfs f0, 0x10(r1)
    lwz r3, 0x2c(r29)
    addi r0, r3, 0x2
    srawi r24, r0, 2
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lis r4, 0x4330
    stw r0, 0xa4(r1)
    addi r0, r24, 0x1000
    rlwinm r3, r0, 2, 16, 29
    lfd f2, lbl_8027AF60(r2)
    stw r4, 0xa0(r1)
    rlwinm r0, r24, 2, 16, 29
    lfd f0, lbl_8027AFB0(r2)
    lfd f1, 0xa0(r1)
    lfd f5, lbl_8027AFB8(r2)
    fsub f1, f1, f2
    lfd f4, lbl_8027AFA8(r2)
    lfsx f3, r26, r3
    lfs f2, lbl_8027AFA0(r2)
    fmul f6, f0, f1
    lfsx f1, r26, r0
    lfs f0, 0x8(r1)
    fdiv f5, f6, f5
    fadd f4, f4, f5
    frsp f4, f4
    fmuls f3, f3, f4
    fmadds f1, f2, f1, f3
    fadds f0, f0, f1
    stfs f0, 0x8(r1)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x9c(r1)
    lfd f2, lbl_8027AF60(r2)
    stw r0, 0x98(r1)
    lwz r3, 0x28(r29)
    lfd f1, 0x98(r1)
    lfd f0, lbl_8027AFB0(r2)
    addi r0, r3, 0x2
    fsub f1, f1, f2
    srawi r3, r0, 2
    addi r0, r3, 0x1000
    lfd f4, lbl_8027AFB8(r2)
    lfd f3, lbl_8027AFA8(r2)
    rlwinm r0, r0, 2, 16, 29
    fmul f5, f0, f1
    lwz r26, lbl_8027703C(r13)
    lfs f2, lbl_8027AFA0(r2)
    lfsx f0, r26, r0
    fdiv f4, f5, f4
    fadd f3, f3, f4
    fneg f1, f0
    lfs f0, 0xc(r1)
    frsp f3, f3
    fmadds f1, f2, f1, f3
    fadds f0, f0, f1
    stfs f0, 0xc(r1)
    lwz r3, 0x2c(r29)
    addi r0, r3, 0x2
    srawi r24, r0, 2
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lis r4, 0x4330
    stw r0, 0x94(r1)
    rlwinm r3, r24, 2, 16, 29
    lfsx f0, r26, r3
    addi r0, r24, 0x1000
    stw r4, 0x90(r1)
    rlwinm r0, r0, 2, 16, 29
    lfd f4, lbl_8027AF60(r2)
    fneg f3, f0
    lfd f2, 0x90(r1)
    mr r3, r25
    lfd f1, lbl_8027AFB0(r2)
    addi r4, r1, 0x8
    fsub f0, f2, f4
    lfd f5, lbl_8027AFB8(r2)
    lfd f4, lbl_8027AFA8(r2)
    fmul f6, f1, f0
    lfs f2, lbl_8027AFA0(r2)
    lfsx f1, r26, r0
    lfs f0, 0x10(r1)
    fdiv f5, f6, f5
    fadd f4, f4, f5
    frsp f4, f4
    fmuls f3, f3, f4
    fmadds f1, f2, f1, f3
    fadds f0, f0, f1
    stfs f0, 0x10(r1)
    lfs f1, 0xc8(r29)
    lwz r5, 0x24(r29)
    lwz r6, 0x28(r29)
    bl fn_80132790
lbl_801440AC:
    lwz r3, 0xc0(r29)
    addi r0, r3, 0x1
    stw r0, 0xc0(r29)
    b lbl_801440D0
lbl_801440BC:
    li r0, 0xf1
    stw r0, 0xb8(r24)
lbl_801440C4:
    li r0, -0x1
    li r28, 0x1
    stw r0, 0xb8(r24)
lbl_801440D0:
    mr r3, r28
    lmw r23, 0xac(r1)
    lwz r0, 0xd4(r1)
    mtlr r0
    addi r1, r1, 0xd0
    blr
}

asm void fn_801440E8() {
    nofralloc
    stwu r1, -0xd0(r1)
    mflr r0
    stw r0, 0xd4(r1)
    stfd f31, 0xc0(r1)
    psq_st f31, 0xc8(r1), 0, 0
    stmw r24, 0xa0(r1)
    mr r25, r3
    li r29, 0x0
    lwz r0, 0xb8(r3)
    addi r31, r25, 0xc4
    lwz r30, 0xd8(r3)
    cmpwi r0, 0x29
    beq lbl_80144840
    bge lbl_80144150
    cmpwi r0, 0xa
    beq lbl_801445DC
    bge lbl_80144144
    cmpwi r0, 0x1
    beq lbl_80144400
    bge lbl_80144910
    cmpwi r0, 0x0
    bge lbl_80144178
    b lbl_80144910
lbl_80144144:
    cmpwi r0, 0x28
    bge lbl_8014464C
    b lbl_80144910
lbl_80144150:
    cmpwi r0, 0xef
    beq lbl_801448CC
    bge lbl_80144168
    cmpwi r0, 0x3c
    beq lbl_80144898
    b lbl_80144910
lbl_80144168:
    cmpwi r0, 0xf1
    beq lbl_80144904
    bge lbl_80144910
    b lbl_801448E8
lbl_80144178:
    lbz r0, 0x130(r31)
    mr r28, r31
    lwz r24, 0x4(r31)
    extsb r0, r0
    cmpwi r0, -0x1
    bne lbl_8014419C
    li r0, 0xf0
    stw r0, 0xb8(r25)
    b lbl_80144910
lbl_8014419C:
    lwz r3, 0x114(r24)
    lha r5, 0x1c(r31)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r31)
    bl fn_80114B0C
    mr r0, r3
    addi r3, r1, 0x44
    mr r27, r0
    bl PSMTXIdentity
    lwz r0, 0x9c(r25)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_801441D4
    lwz r26, 0x24(r28)
    b lbl_801441E0
lbl_801441D4:
    lwz r3, 0x1b0(r24)
    lwz r0, 0x24(r28)
    subf r26, r3, r0
lbl_801441E0:
    lwz r0, 0x28(r28)
    addi r3, r1, 0x14
    lwz r6, lbl_8027703C(r13)
    li r4, 0x58
    subfic r5, r0, 0x4000
    addi r0, r5, 0x2
    srawi r5, r0, 2
    addi r0, r5, 0x1000
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    addi r0, r26, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r24, r5, 2, 16, 29
    rlwinm r31, r0, 2, 16, 29
    lfsx f1, r6, r24
    lfsx f2, r6, r31
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lwz r4, lbl_8027703C(r13)
    addi r3, r1, 0x14
    lfs f7, 0xc(r27)
    lfsx f0, r4, r24
    lfs f2, 0x74(r28)
    lfs f6, 0x1c(r27)
    fneg f1, f0
    fmuls f3, f2, f0
    lfsx f4, r4, r31
    lfs f5, 0x6c(r28)
    fmuls f0, f2, f4
    lfs f2, 0x70(r28)
    fmadds f3, f5, f4, f3
    lfs f4, 0x2c(r27)
    fadds f2, f6, f2
    fmadds f0, f5, f1, f0
    fadds f1, f7, f3
    stfs f6, 0xc(r1)
    stfs f7, 0x8(r1)
    fadds f3, f4, f0
    stfs f1, 0x3c(r28)
    stfs f4, 0x10(r1)
    stfs f2, 0x40(r28)
    stfs f1, 0x8(r1)
    stfs f2, 0xc(r1)
    stfs f3, 0x10(r1)
    stfs f3, 0x44(r28)
    bl PSMTXTrans
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lfs f0, 0x8(r1)
    addi r3, r1, 0x44
    lfs f1, 0xc(r1)
    stfs f0, 0x3c(r28)
    lfs f0, 0x10(r1)
    stfs f1, 0x40(r28)
    stfs f0, 0x44(r28)
    lwz r4, 0x3c(r30)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r6, 0x3c(r30)
    li r0, 0x0
    lfs f1, lbl_8027AFE8(r2)
    mr r3, r28
    lwz r5, 0x0(r6)
    li r4, 0x1
    ori r5, r5, 0x20
    stw r5, 0x0(r6)
    lwz r5, 0x28(r28)
    lwz r6, lbl_8027703C(r13)
    addi r5, r5, 0x2
    lfs f3, 0x38(r28)
    srawi r5, r5, 2
    lfsx f2, r6, r24
    rlwinm r7, r5, 2, 16, 29
    lfsx f0, r6, r7
    addi r5, r5, 0x1000
    rlwinm r5, r5, 2, 16, 29
    fmuls f0, f2, f0
    fmuls f0, f3, f0
    stfs f0, 0x54(r28)
    lwz r6, lbl_8027703C(r13)
    lfs f2, 0x38(r28)
    lfsx f0, r6, r5
    fneg f0, f0
    fmuls f0, f2, f0
    stfs f0, 0x58(r28)
    lwz r5, lbl_8027703C(r13)
    lfs f3, 0x38(r28)
    lfsx f2, r5, r31
    lfsx f0, r5, r7
    fmuls f0, f2, f0
    fmuls f0, f3, f0
    stfs f0, 0x5c(r28)
    stw r26, 0x2c(r28)
    lwz r5, 0x28(r28)
    stw r5, 0x30(r28)
    lwz r5, 0x2c(r28)
    neg r5, r5
    stw r5, 0x30(r25)
    stw r0, 0x34(r25)
    stw r0, 0x38(r25)
    bl fn_8010C47C
    lwz r4, 0x58(r25)
    mr r3, r27
    lfs f0, lbl_8027AFEC(r2)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    li r0, 0x1
    stw r0, 0xb8(r25)
    b lbl_80144910
lbl_80144400:
    lbz r4, 0x8(r31)
    lis r3, lbl_80243A50@ha
    lbz r0, 0x130(r31)
    addi r3, r3, lbl_80243A50@l
    mulli r4, r4, 0x48
    extsb r0, r0
    add r3, r3, r4
    slwi r0, r0, 2
    lwzx r0, r3, r0
    cmpwi r0, 0x1
    bne lbl_801445C8
    li r0, 0xa
    li r3, 0x1
    stw r0, 0xb8(r25)
    bl fn_80109278
    lwz r0, 0xbc(r31)
    cmpwi r0, 0x1
    beq lbl_801444D8
    bge lbl_80144458
    cmpwi r0, 0x0
    bge lbl_80144464
    b lbl_80144910
lbl_80144458:
    cmpwi r0, 0x3
    bge lbl_80144910
    b lbl_8014454C
lbl_80144464:
    lfs f1, lbl_8027AFF0(r2)
    bl fn_801067C4
    bl HSD_Rand
    rlwinm r3, r3, 14, 2, 17
    lis r0, 0x4330
    srawi r3, r3, 16
    stw r0, 0x78(r1)
    addze r3, r3
    lfd f3, lbl_8027B028(r2)
    subi r0, r3, 0x2000
    lfs f0, lbl_8027AFF4(r2)
    xoris r0, r0, 0x8000
    lwz r4, 0x3c(r30)
    stw r0, 0x7c(r1)
    li r3, 0x1
    lfs f1, lbl_8027AFF8(r2)
    lfd f2, 0x78(r1)
    fsubs f2, f2, f3
    fmuls f0, f0, f2
    stfs f0, 0x1a4(r4)
    lwz r4, 0x3c(r30)
    lwz r0, 0x168(r4)
    ori r0, r0, 0x4
    stw r0, 0x168(r4)
    bl fn_80108D1C
    lfs f1, lbl_8027AFFC(r2)
    li r3, 0x2
    bl fn_80108D1C
    b lbl_80144910
lbl_801444D8:
    lfs f1, lbl_8027B000(r2)
    bl fn_801067C4
    bl HSD_Rand
    rlwinm r3, r3, 14, 2, 17
    lis r0, 0x4330
    srawi r3, r3, 16
    stw r0, 0x78(r1)
    addze r3, r3
    lfd f3, lbl_8027B028(r2)
    subi r0, r3, 0x2000
    lfs f0, lbl_8027AFF4(r2)
    xoris r0, r0, 0x8000
    lwz r4, 0x3c(r30)
    stw r0, 0x7c(r1)
    li r3, 0x1
    lfs f1, lbl_8027AFF8(r2)
    lfd f2, 0x78(r1)
    fsubs f2, f2, f3
    fmuls f0, f0, f2
    stfs f0, 0x1a4(r4)
    lwz r4, 0x3c(r30)
    lwz r0, 0x168(r4)
    ori r0, r0, 0x4
    stw r0, 0x168(r4)
    bl fn_80108D1C
    lfs f1, lbl_8027AFFC(r2)
    li r3, 0x2
    bl fn_80108D1C
    b lbl_80144910
lbl_8014454C:
    lfs f1, lbl_8027B004(r2)
    bl fn_801067C4
    lfs f0, lbl_8027B008(r2)
    stfs f0, 0x68(r31)
    bl HSD_Rand
    rlwinm r3, r3, 14, 2, 17
    lis r0, 0x4330
    srawi r3, r3, 16
    stw r0, 0x78(r1)
    addze r3, r3
    lfd f3, lbl_8027B028(r2)
    subi r0, r3, 0x2000
    lfs f0, lbl_8027AFF4(r2)
    xoris r0, r0, 0x8000
    lwz r4, 0x3c(r30)
    stw r0, 0x7c(r1)
    li r3, 0x1
    lfs f1, lbl_8027AFF8(r2)
    lfd f2, 0x78(r1)
    fsubs f2, f2, f3
    fmuls f0, f0, f2
    stfs f0, 0x1a4(r4)
    lwz r4, 0x3c(r30)
    lwz r0, 0x168(r4)
    ori r0, r0, 0x4
    stw r0, 0x168(r4)
    bl fn_80108D1C
    lfs f1, lbl_8027AFFC(r2)
    li r3, 0x2
    bl fn_80108D1C
    b lbl_80144910
lbl_801445C8:
    cmpwi r0, -0x1
    bne lbl_80144910
    li r0, 0xf0
    stw r0, 0xb8(r25)
    b lbl_80144910
lbl_801445DC:
    lwz r0, 0xbc(r31)
    cmpwi r0, 0x1
    beq lbl_80144610
    bge lbl_801445F8
    cmpwi r0, 0x0
    bge lbl_80144604
    b lbl_80144910
lbl_801445F8:
    cmpwi r0, 0x3
    bge lbl_80144910
    b lbl_8014461C
lbl_80144604:
    mr r3, r31
    bl fn_8010C448
    b lbl_80144910
lbl_80144610:
    mr r3, r31
    bl fn_8010C448
    b lbl_80144910
lbl_8014461C:
    lwz r4, 0x3c(r30)
    mr r3, r31
    lfs f0, 0x68(r31)
    lfs f1, 0x258(r4)
    fadds f0, f1, f0
    stfs f0, 0x258(r4)
    lwz r4, 0x3c(r30)
    lwz r0, 0x21c(r4)
    ori r0, r0, 0x4
    stw r0, 0x21c(r4)
    bl fn_8010C448
    b lbl_80144910
lbl_8014464C:
    lwz r0, 0x10(r25)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80144680
    li r4, 0x4
    bl fn_8010BF54
    li r3, 0x300
    li r4, 0x20e
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    lfs f31, 0x38(r31)
    b lbl_8014468C
lbl_80144680:
    lfs f1, lbl_8027B00C(r2)
    lfs f0, 0x38(r31)
    fmuls f31, f1, f0
lbl_8014468C:
    lfs f1, lbl_8027AFEC(r2)
    lfs f0, lbl_8027B010(r2)
    stfs f1, 0x84(r31)
    fmuls f0, f0, f31
    stfs f1, 0x88(r31)
    stfs f1, 0x8c(r31)
    stfs f0, 0x90(r31)
    bl HSD_Rand
    clrlwi r3, r3, 16
    lis r0, 0x4330
    mulli r3, r3, 0x2aaa
    stw r0, 0x78(r1)
    lfd f2, lbl_8027B028(r2)
    lfs f3, lbl_8027AFF4(r2)
    srawi r0, r3, 16
    lwz r3, 0x3c(r30)
    addze r4, r0
    lfs f0, lbl_8027AFEC(r2)
    subi r4, r4, 0x1555
    xoris r0, r4, 0x8000
    stw r0, 0x7c(r1)
    lfd f1, 0x78(r1)
    fsubs f1, f1, f2
    fmuls f1, f3, f1
    stfs f1, 0x38(r3)
    lwz r3, 0x3c(r30)
    stfs f0, 0x1a4(r3)
    lwz r3, 0x3c(r30)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x4
    stw r0, 0x0(r3)
    lwz r3, 0x3c(r30)
    lwz r0, 0x168(r3)
    ori r0, r0, 0x4
    stw r0, 0x168(r3)
    lwz r0, 0x2c(r31)
    add r0, r0, r4
    stw r0, 0x2c(r31)
    lwz r0, 0x2c(r31)
    neg r0, r0
    stw r0, 0x30(r25)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x84(r1)
    lfd f1, lbl_8027B028(r2)
    stw r0, 0x80(r1)
    lwz r3, 0x2c(r31)
    lfd f0, 0x80(r1)
    lfs f3, lbl_8027B014(r2)
    addi r0, r3, 0x2
    fsubs f0, f0, f1
    srawi r3, r0, 2
    addi r0, r3, 0x1000
    lfs f1, lbl_8027B018(r2)
    lwz r4, lbl_8027703C(r13)
    rlwinm r3, r3, 2, 16, 29
    fmuls f2, f3, f0
    lfsx f0, r4, r3
    rlwinm r0, r0, 2, 16, 29
    fmuls f0, f31, f0
    fdivs f1, f2, f1
    stfs f0, 0x54(r31)
    lwz r3, lbl_8027703C(r13)
    lfsx f0, r3, r0
    fmuls f0, f31, f0
    fadds f1, f3, f1
    stfs f0, 0x5c(r31)
    lfs f0, 0x54(r31)
    fmuls f0, f0, f1
    stfs f0, 0x54(r31)
    lfs f0, 0x5c(r31)
    fmuls f0, f0, f1
    stfs f0, 0x5c(r31)
    lfs f0, 0x54(r31)
    fneg f0, f0
    stfs f0, 0x54(r31)
    lfs f0, 0x5c(r31)
    fneg f0, f0
    stfs f0, 0x5c(r31)
    bl HSD_Rand
    clrlwi r0, r3, 16
    lis r3, 0x4330
    mulli r4, r0, 0x14
    stw r3, 0x88(r1)
    lfd f1, lbl_8027B028(r2)
    li r0, 0x29
    lfs f2, lbl_8027B01C(r2)
    srawi r4, r4, 16
    addze r4, r4
    stw r3, 0x98(r1)
    addi r3, r4, 0x1e
    lfs f3, lbl_8027AFF4(r2)
    neg r3, r3
    xoris r3, r3, 0x8000
    stw r3, 0x8c(r1)
    lfd f0, 0x88(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x90(r1)
    lwz r3, 0x94(r1)
    xoris r3, r3, 0x8000
    stw r3, 0x9c(r1)
    lfd f0, 0x98(r1)
    fsubs f0, f0, f1
    fmuls f0, f3, f0
    stfs f0, 0x60(r31)
    stw r0, 0xb8(r25)
lbl_80144840:
    mr r3, r31
    bl fn_8010C084
    lwz r4, 0x3c(r30)
    mr r3, r25
    lfs f0, 0x60(r31)
    lfs f1, 0x250(r4)
    fadds f0, f1, f0
    stfs f0, 0x250(r4)
    lwz r4, 0x3c(r30)
    lwz r0, 0x21c(r4)
    ori r0, r0, 0x4
    stw r0, 0x21c(r4)
    bl fn_80107314
    lfs f1, lbl_8027AFEC(r2)
    li r3, 0x4
    li r4, 0x1
    bl fn_801080FC
    lfs f1, lbl_8027B004(r2)
    li r3, 0x0
    li r4, 0x2
    bl fn_801080FC
    b lbl_80144910
lbl_80144898:
    lwz r3, 0xbc(r31)
    addi r0, r3, 0x1
    stw r0, 0xbc(r31)
    lwz r0, 0xbc(r31)
    cmpwi r0, 0x14
    blt lbl_801448B8
    li r0, 0x3c
    stw r0, 0xb8(r25)
lbl_801448B8:
    lfs f1, lbl_8027B020(r2)
    mr r3, r31
    li r4, 0x1
    bl fn_8010C47C
    b lbl_80144910
lbl_801448CC:
    lwz r3, 0xc0(r25)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r25)
    bgt lbl_80144910
    lwz r0, 0xbc(r25)
    stw r0, 0xb8(r25)
    b lbl_80144910
lbl_801448E8:
    li r3, 0x1
    bl fn_801083B0
    li r3, -0x1
    bl fn_80109278
    li r0, 0xf1
    stw r0, 0xb8(r25)
    b lbl_80144910
lbl_80144904:
    li r0, -0x1
    li r29, 0x1
    stw r0, 0xb8(r25)
lbl_80144910:
    mr r3, r29
    psq_l f31, 0xc8(r1), 0, 0
    lfd f31, 0xc0(r1)
    lmw r24, 0xa0(r1)
    lwz r0, 0xd4(r1)
    mtlr r0
    addi r1, r1, 0xd0
    blr
}

asm void fn_80144930() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r4, 0x0
    stw r0, 0x14(r1)
    bne lbl_8014497C
    lfs f2, 0xf8(r3)
    lfd f1, lbl_8027B030(r2)
    lfd f0, lbl_8027B038(r2)
    fadd f1, f2, f1
    frsp f1, f1
    stfs f1, 0xf8(r3)
    lfs f1, 0xf8(r3)
    fcmpo cr0, f1, f0
    ble lbl_80144970
    lfs f0, lbl_8027AFE8(r2)
    stfs f0, 0xf8(r3)
lbl_80144970:
    lfs f1, 0xf8(r3)
    bl fn_801067C4
    b lbl_801449AC
lbl_8014497C:
    lfs f2, 0xf8(r3)
    lfd f1, lbl_8027B030(r2)
    lfs f0, lbl_8027AFEC(r2)
    fsub f1, f2, f1
    frsp f1, f1
    stfs f1, 0xf8(r3)
    lfs f1, 0xf8(r3)
    fcmpo cr0, f1, f0
    bge lbl_801449A4
    stfs f0, 0xf8(r3)
lbl_801449A4:
    lfs f1, 0xf8(r3)
    bl fn_801067C4
lbl_801449AC:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801449BC() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stmw r25, 0x84(r1)
    mr r26, r3
    li r28, 0x0
    lwz r0, 0xb8(r3)
    lwz r30, 0xd8(r3)
    cmpwi r0, 0xc
    lwz r29, 0xc8(r3)
    beq lbl_80144D3C
    bge lbl_80144A04
    cmpwi r0, 0xa
    beq lbl_80144CE0
    bge lbl_80144D08
    cmpwi r0, 0x0
    beq lbl_80144A28
    b lbl_80144DFC
lbl_80144A04:
    cmpwi r0, 0xf0
    beq lbl_80144DA4
    bge lbl_80144A1C
    cmpwi r0, 0x50
    beq lbl_80144D70
    b lbl_80144DFC
lbl_80144A1C:
    cmpwi r0, 0xf2
    bge lbl_80144DFC
    b lbl_80144DAC
lbl_80144A28:
    lbz r0, 0x1f4(r26)
    extsb r0, r0
    cmpwi r0, -0x1
    bne lbl_80144A44
    li r0, 0xf1
    stw r0, 0xb8(r26)
    b lbl_80144DFC
lbl_80144A44:
    lwz r0, 0xec(r26)
    addi r3, r1, 0x44
    lwz r5, 0x1b0(r29)
    lwz r4, 0xe8(r26)
    neg r25, r0
    subf r27, r5, r4
    bl PSMTXIdentity
    addi r0, r25, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x58
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    addi r0, r27, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r25, r5, 2, 16, 29
    rlwinm r31, r0, 2, 16, 29
    lfsx f1, r6, r25
    lfsx f2, r6, r31
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lwz r3, 0x114(r29)
    lha r5, 0xe0(r26)
    lwz r4, 0x3c(r3)
    lha r6, 0xe2(r26)
    bl fn_80114B0C
    lwz r4, lbl_8027703C(r13)
    lfs f5, 0xc(r3)
    lfs f1, 0x138(r26)
    lfsx f0, r4, r25
    lfs f4, 0x1c(r3)
    fmuls f0, f1, f0
    lfs f2, 0x130(r26)
    lfsx f1, r4, r31
    lfs f3, 0x2c(r3)
    li r3, 0x0
    fmadds f0, f2, f1, f0
    stfs f5, 0x8(r1)
    fadds f0, f5, f0
    stfs f4, 0xc(r1)
    stfs f3, 0x10(r1)
    stfs f0, 0x8(r1)
    bl fn_80062090
    lwz r4, lbl_8027703C(r13)
    addi r3, r1, 0x14
    lfs f0, 0x134(r26)
    lfsx f4, r4, r25
    fadds f2, f0, f1
    lfs f3, 0x138(r26)
    lfsx f0, r4, r31
    fneg f4, f4
    lfs f5, 0x130(r26)
    fmuls f0, f3, f0
    lfs f3, 0x10(r1)
    stfs f2, 0xc(r1)
    fmadds f0, f5, f4, f0
    lfs f1, 0x8(r1)
    fadds f3, f3, f0
    stfs f3, 0x10(r1)
    bl PSMTXTrans
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lfs f0, 0x8(r1)
    addi r3, r1, 0x44
    lfs f1, 0xc(r1)
    stfs f0, 0x100(r26)
    lfs f0, 0x10(r1)
    stfs f1, 0x104(r26)
    stfs f0, 0x108(r26)
    lwz r4, 0x3c(r30)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r4, 0x3c(r30)
    li r0, 0x0
    lwz r3, 0x0(r4)
    ori r3, r3, 0x20
    stw r3, 0x0(r4)
    lwz r3, 0xec(r26)
    lwz r4, lbl_8027703C(r13)
    addi r3, r3, 0x2
    lfs f2, 0xfc(r26)
    srawi r3, r3, 2
    lfsx f1, r4, r25
    rlwinm r5, r3, 2, 16, 29
    lfsx f0, r4, r5
    addi r3, r3, 0x1000
    rlwinm r3, r3, 2, 16, 29
    fmuls f0, f1, f0
    fmuls f0, f2, f0
    stfs f0, 0x118(r26)
    lwz r4, lbl_8027703C(r13)
    lfs f1, 0xfc(r26)
    lfsx f0, r4, r3
    fneg f0, f0
    fmuls f0, f1, f0
    stfs f0, 0x11c(r26)
    lwz r3, lbl_8027703C(r13)
    lfs f2, 0xfc(r26)
    lfsx f1, r3, r31
    lfsx f0, r3, r5
    fmuls f0, f1, f0
    fmuls f0, f2, f0
    stfs f0, 0x120(r26)
    stw r27, 0xf0(r26)
    lwz r3, 0xec(r26)
    stw r3, 0xf4(r26)
    lwz r3, 0xf0(r26)
    neg r3, r3
    stw r3, 0x30(r26)
    stw r0, 0x34(r26)
    stw r0, 0x38(r26)
    lwz r3, lbl_80277418(r13)
    subi r0, r3, 0x1
    stw r0, 0x180(r26)
    lwz r3, lbl_80277418(r13)
    lbz r4, 0xcc(r26)
    subi r3, r3, 0x1
    bl fn_800E14F0
    lwz r3, lbl_80277418(r13)
    addi r4, r26, 0x100
    subi r3, r3, 0x1
    bl fn_800E151C
    lwz r3, lbl_80277418(r13)
    bl fn_800E1560
    lwz r0, 0x0(r30)
    li r5, 0x0
    li r4, 0x0
    ori r0, r0, 0x40
    stw r0, 0x0(r30)
    b lbl_80144CAC
lbl_80144C94:
    lwz r3, 0x3c(r30)
    addi r5, r5, 0x1
    lwzx r0, r3, r4
    ori r0, r0, 0x2
    stwx r0, r3, r4
    addi r4, r4, 0xb4
lbl_80144CAC:
    lwz r0, 0x38(r30)
    cmpw r5, r0
    blt lbl_80144C94
    lwz r4, 0x3c(r30)
    mr r3, r30
    lfs f1, lbl_8027AFEC(r2)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x0(r4)
    bl fn_80063EE4
    li r0, 0x0
    stw r0, 0x188(r26)
    b lbl_80144DFC
lbl_80144CE0:
    li r4, 0x0
    bl fn_80144930
    lwz r0, 0x188(r26)
    cmpwi r0, 0x0
    beq lbl_80144DFC
    mr r3, r26
    bl fn_8010BE28
    li r0, 0x0
    stw r0, 0x188(r26)
    b lbl_80144DFC
lbl_80144D08:
    lbz r6, 0xcc(r26)
    lis r4, lbl_80243A50@ha
    lbz r0, 0x1f4(r26)
    addi r5, r4, lbl_80243A50@l
    mulli r6, r6, 0x48
    li r7, 0x1
    extsb r0, r0
    li r4, 0x0
    add r5, r5, r6
    slwi r0, r0, 2
    stwx r7, r5, r0
    bl fn_80144930
    b lbl_80144DFC
lbl_80144D3C:
    lbz r6, 0xcc(r26)
    lis r4, lbl_80243A50@ha
    lbz r0, 0x1f4(r26)
    addi r5, r4, lbl_80243A50@l
    mulli r6, r6, 0x48
    li r7, -0x1
    extsb r0, r0
    li r4, 0x0
    add r5, r5, r6
    slwi r0, r0, 2
    stwx r7, r5, r0
    bl fn_80144930
    b lbl_80144DFC
lbl_80144D70:
    lbz r6, 0xcc(r26)
    lis r4, lbl_80243A50@ha
    lbz r0, 0x1f4(r26)
    addi r5, r4, lbl_80243A50@l
    mulli r6, r6, 0x48
    li r7, -0x1
    extsb r0, r0
    li r4, 0x1
    add r5, r5, r6
    slwi r0, r0, 2
    stwx r7, r5, r0
    bl fn_80144930
    b lbl_80144DFC
lbl_80144DA4:
    li r0, 0xf1
    stw r0, 0xb8(r26)
lbl_80144DAC:
    lwz r3, lbl_80277418(r13)
    li r28, 0x1
    cmpwi r3, 0x0
    beq lbl_80144DC4
    subi r0, r3, 0x1
    stw r0, lbl_80277418(r13)
lbl_80144DC4:
    lbz r4, 0xcc(r26)
    lis r3, lbl_80243A50@ha
    lbz r0, 0x1f4(r26)
    addi r3, r3, lbl_80243A50@l
    mulli r4, r4, 0x48
    li r5, 0x0
    extsb r0, r0
    add r3, r3, r4
    slwi r0, r0, 2
    stwx r5, r3, r0
    lwz r3, 0x180(r26)
    bl fn_800E143C
    li r0, -0x1
    stw r0, 0xb8(r26)
lbl_80144DFC:
    mr r3, r28
    lmw r25, 0x84(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_80144E14() {
    nofralloc
    stwu r1, -0x130(r1)
    mflr r0
    stw r0, 0x134(r1)
    stfd f31, 0x120(r1)
    psq_st f31, 0x128(r1), 0, 0
    stfd f30, 0x110(r1)
    psq_st f30, 0x118(r1), 0, 0
    stmw r24, 0xf0(r1)
    mr r24, r3
    li r26, 0x0
    lwz r0, 0xb8(r3)
    addi r29, r24, 0xc4
    lwz r28, 0xd8(r3)
    cmpwi r0, 0x32
    beq lbl_80145AC0
    bge lbl_80144E90
    cmpwi r0, 0xb
    beq lbl_801456A0
    bge lbl_80144E78
    cmpwi r0, 0x0
    beq lbl_80144EC4
    blt lbl_80145AC0
    cmpwi r0, 0xa
    bge lbl_80145570
    b lbl_80145AC0
lbl_80144E78:
    cmpwi r0, 0x29
    beq lbl_80145930
    bge lbl_80145AC0
    cmpwi r0, 0x28
    bge lbl_801456D0
    b lbl_80145AC0
lbl_80144E90:
    cmpwi r0, 0xef
    beq lbl_80145A90
    bge lbl_80144EB4
    cmpwi r0, 0x3c
    beq lbl_80145A38
    blt lbl_80145AC0
    cmpwi r0, 0xee
    bge lbl_80145A4C
    b lbl_80145AC0
lbl_80144EB4:
    cmpwi r0, 0xf1
    beq lbl_80145AB4
    bge lbl_80145AC0
    b lbl_80145AAC
lbl_80144EC4:
    lwz r3, 0x4(r29)
    lwz r5, 0x954(r3)
    mr r4, r3
    cmplwi r5, 0x0
    bne lbl_80144EDC
    lwz r5, 0x40(r3)
lbl_80144EDC:
    lwz r3, 0x9c(r24)
    rlwinm. r0, r3, 0, 22, 22
    beq lbl_80144EF0
    mr r25, r5
    b lbl_80144EF4
lbl_80144EF0:
    mr r25, r4
lbl_80144EF4:
    rlwinm. r0, r3, 0, 21, 21
    beq lbl_80144F04
    lwz r27, 0x24(r29)
    b lbl_80144F10
lbl_80144F04:
    lwz r3, 0x1b0(r25)
    lwz r0, 0x24(r29)
    subf r27, r3, r0
lbl_80144F10:
    lwz r0, 0x28(r29)
    addi r3, r1, 0x74
    subfic r30, r0, 0x4000
    bl PSMTXIdentity
    addi r0, r30, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x44
    addi r0, r5, 0x1000
    li r4, 0x58
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x74
    addi r3, r1, 0x44
    mr r5, r4
    bl PSMTXConcat
    addi r0, r27, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x44
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r31, r5, 2, 16, 29
    rlwinm r30, r0, 2, 16, 29
    lfsx f1, r6, r31
    lfsx f2, r6, r30
    bl PSMTXRotTrig
    addi r4, r1, 0x74
    addi r3, r1, 0x44
    mr r5, r4
    bl PSMTXConcat
    lwz r3, 0x114(r25)
    li r6, -0x1
    lha r5, 0x1c(r29)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lwz r4, lbl_8027703C(r13)
    mr r25, r3
    lfs f7, 0xc(r25)
    addi r3, r1, 0x44
    lfsx f0, r4, r31
    lfs f3, 0x74(r29)
    lfs f6, 0x1c(r25)
    fneg f1, f0
    fmuls f2, f3, f0
    lfsx f4, r4, r30
    lfs f5, 0x6c(r29)
    fmuls f0, f3, f4
    stfs f6, 0x3c(r1)
    fmadds f3, f5, f4, f2
    lfs f2, 0x70(r29)
    fmadds f0, f5, f1, f0
    lfs f4, 0x2c(r25)
    fadds f1, f7, f3
    stfs f7, 0x38(r1)
    fadds f2, f6, f2
    fadds f3, f4, f0
    stfs f1, 0x3c(r29)
    stfs f4, 0x40(r1)
    stfs f2, 0x40(r29)
    stfs f1, 0x38(r1)
    stfs f2, 0x3c(r1)
    stfs f3, 0x40(r1)
    stfs f3, 0x44(r29)
    bl PSMTXTrans
    addi r4, r1, 0x74
    addi r3, r1, 0x44
    mr r5, r4
    bl PSMTXConcat
    lfs f0, 0x38(r1)
    addi r3, r1, 0x74
    lfs f1, 0x3c(r1)
    stfs f0, 0x3c(r29)
    lfs f0, 0x40(r1)
    stfs f1, 0x40(r29)
    stfs f0, 0x44(r29)
    lwz r4, 0x3c(r28)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r6, 0x3c(r28)
    li r0, 0x0
    lfs f1, lbl_8027AFE8(r2)
    mr r3, r29
    lwz r5, 0x0(r6)
    li r4, 0x1
    ori r5, r5, 0x20
    stw r5, 0x0(r6)
    lwz r6, lbl_8027703C(r13)
    lwz r5, 0x28(r29)
    lfs f2, 0x38(r29)
    addi r5, r5, 0x2
    lfsx f0, r6, r31
    srawi r5, r5, 2
    rlwinm r7, r5, 2, 16, 29
    fmuls f2, f2, f0
    lfsx f0, r6, r7
    addi r5, r5, 0x1000
    rlwinm r5, r5, 2, 16, 29
    fmuls f0, f2, f0
    stfs f0, 0x54(r29)
    lwz r6, lbl_8027703C(r13)
    lfs f2, 0x38(r29)
    lfsx f0, r6, r5
    fneg f0, f0
    fmuls f0, f2, f0
    stfs f0, 0x58(r29)
    lwz r5, lbl_8027703C(r13)
    lfs f3, 0x38(r29)
    lfsx f2, r5, r30
    lfsx f0, r5, r7
    fmuls f2, f3, f2
    fmuls f0, f2, f0
    stfs f0, 0x5c(r29)
    stw r27, 0x2c(r29)
    lwz r5, 0x28(r29)
    stw r5, 0x30(r29)
    lwz r5, 0x2c(r29)
    neg r5, r5
    stw r5, 0x30(r24)
    stw r0, 0x34(r24)
    stw r0, 0x38(r24)
    bl fn_8010C47C
    lwz r4, 0x58(r24)
    mr r3, r25
    lfs f0, lbl_8027AFEC(r2)
    lwz r6, 0x3c(r4)
    stfs f0, 0x20(r6)
    addi r4, r6, 0x30
    mr r5, r4
    stfs f0, 0x24(r6)
    stfs f0, 0x28(r6)
    lfs f0, 0x20(r6)
    stfs f0, 0x30(r6)
    lfs f0, 0x24(r6)
    stfs f0, 0x34(r6)
    lfs f0, 0x28(r6)
    stfs f0, 0x38(r6)
    bl PSMTXMultVec
    li r0, 0x0
    lfs f0, lbl_8027AFEC(r2)
    stw r0, 0xbc(r29)
    lwz r3, 0x3c(r28)
    stfs f0, 0x34(r3)
    stfs f0, 0x38(r3)
    stfs f0, 0x3c(r3)
    lwz r3, 0x3c(r28)
    stfs f0, 0x19c(r3)
    stfs f0, 0x1a0(r3)
    stfs f0, 0x1a4(r3)
    lwz r3, 0x3c(r28)
    stfs f0, 0x250(r3)
    stfs f0, 0x254(r3)
    stfs f0, 0x258(r3)
    lha r0, 0x0(r29)
    cmpwi r0, 0x21
    beq lbl_80145210
    bge lbl_801451A0
    cmpwi r0, 0x1f
    beq lbl_801451B0
    bge lbl_801451BC
    b lbl_80145AC0
lbl_801451A0:
    cmpwi r0, 0x23
    beq lbl_80145264
    bge lbl_80145AC0
    b lbl_801452C0
lbl_801451B0:
    lfs f0, lbl_8027B040(r2)
    stfs f0, 0x60(r29)
    b lbl_80145AC0
lbl_801451BC:
    bl HSD_Rand
    rlwinm r3, r3, 14, 2, 17
    lis r0, 0x4330
    srawi r3, r3, 16
    stw r0, 0xa8(r1)
    addze r3, r3
    lfd f2, lbl_8027B028(r2)
    subi r0, r3, 0x2000
    lfs f0, lbl_8027AFF4(r2)
    xoris r0, r0, 0x8000
    lwz r3, 0x3c(r28)
    stw r0, 0xac(r1)
    lfd f1, 0xa8(r1)
    fsubs f1, f1, f2
    fmuls f0, f0, f1
    stfs f0, 0x1a4(r3)
    lwz r3, 0x3c(r28)
    lwz r0, 0x168(r3)
    ori r0, r0, 0x4
    stw r0, 0x168(r3)
    b lbl_80145AC0
lbl_80145210:
    bl HSD_Rand
    rlwinm r3, r3, 14, 2, 17
    lis r0, 0x4330
    srawi r3, r3, 16
    stw r0, 0xa8(r1)
    addze r3, r3
    lfd f2, lbl_8027B028(r2)
    subi r0, r3, 0x2000
    lfs f0, lbl_8027AFF4(r2)
    xoris r0, r0, 0x8000
    lwz r3, 0x3c(r28)
    stw r0, 0xac(r1)
    lfd f1, 0xa8(r1)
    fsubs f1, f1, f2
    fmuls f0, f0, f1
    stfs f0, 0x1a4(r3)
    lwz r3, 0x3c(r28)
    lwz r0, 0x168(r3)
    ori r0, r0, 0x4
    stw r0, 0x168(r3)
    b lbl_80145AC0
lbl_80145264:
    lfs f0, lbl_8027B008(r2)
    stfs f0, 0x68(r29)
    bl HSD_Rand
    rlwinm r3, r3, 14, 2, 17
    lis r0, 0x4330
    srawi r3, r3, 16
    stw r0, 0xa8(r1)
    addze r3, r3
    lfd f2, lbl_8027B028(r2)
    subi r0, r3, 0x2000
    lfs f0, lbl_8027AFF4(r2)
    xoris r0, r0, 0x8000
    lwz r3, 0x3c(r28)
    stw r0, 0xac(r1)
    lfd f1, 0xa8(r1)
    fsubs f1, f1, f2
    fmuls f0, f0, f1
    stfs f0, 0x1a4(r3)
    lwz r3, 0x3c(r28)
    lwz r0, 0x168(r3)
    ori r0, r0, 0x4
    stw r0, 0x168(r3)
    b lbl_80145AC0
lbl_801452C0:
    lha r0, 0x1c(r29)
    cmpwi r0, 0x51
    bne lbl_801452F4
    lfs f1, lbl_8027B044(r2)
    lwz r3, 0x3c(r28)
    lfs f0, lbl_8027B008(r2)
    stfs f1, 0x1a4(r3)
    lwz r3, 0x3c(r28)
    lwz r0, 0x168(r3)
    ori r0, r0, 0x4
    stw r0, 0x168(r3)
    stfs f0, 0x60(r29)
    b lbl_80145320
lbl_801452F4:
    cmpwi r0, 0x42
    bne lbl_80145320
    lfs f1, lbl_8027B048(r2)
    lwz r3, 0x3c(r28)
    lfs f0, lbl_8027B008(r2)
    stfs f1, 0x1a4(r3)
    lwz r3, 0x3c(r28)
    lwz r0, 0x168(r3)
    ori r0, r0, 0x4
    stw r0, 0x168(r3)
    stfs f0, 0x60(r29)
lbl_80145320:
    lfs f0, 0x58(r29)
    li r3, 0x0
    fabs f31, f0
    bl fn_80062090
    lfs f8, 0x40(r29)
    addi r3, r1, 0x2c
    lfd f4, lbl_8027B038(r2)
    fsubs f0, f8, f1
    lfd f2, lbl_8027B050(r2)
    lfs f7, 0x54(r29)
    lfs f6, 0x3c(r29)
    fdiv f31, f0, f31
    lfs f3, 0x58(r29)
    lfs f0, 0x5c(r29)
    lfs f1, 0x44(r29)
    lfs f5, lbl_8027B00C(r2)
    frsp f31, f31
    fadd f9, f4, f31
    fsub f2, f31, f2
    fmadd f4, f7, f9, f6
    fmadd f2, f3, f2, f8
    frsp f7, f4
    fmadd f0, f0, f9, f1
    frsp f2, f2
    stfs f7, 0x38(r1)
    fsubs f4, f6, f7
    frsp f6, f0
    fsubs f3, f8, f2
    stfs f2, 0x3c(r1)
    fmadds f0, f5, f4, f7
    fsubs f1, f1, f6
    stfs f6, 0x40(r1)
    fmadds f2, f5, f3, f2
    stfs f0, 0x20(r1)
    fmadds f0, f5, f1, f6
    stfs f2, 0x24(r1)
    stfs f0, 0x28(r1)
    stfs f4, 0x2c(r1)
    stfs f3, 0x30(r1)
    stfs f1, 0x34(r1)
    bl PSVECMag
    lfs f0, lbl_8027AFEC(r2)
    fcmpu cr0, f0, f1
    beq lbl_80145400
    lfs f0, lbl_8027AFE8(r2)
    lfs f2, 0x2c(r1)
    fdivs f3, f0, f1
    lfs f1, 0x30(r1)
    lfs f0, 0x34(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x2c(r1)
    stfs f1, 0x30(r1)
    stfs f0, 0x34(r1)
    b lbl_80145444
lbl_80145400:
    lfs f1, 0x2c(r1)
    addi r3, r1, 0x2c
    lfs f0, lbl_8027B058(r2)
    fadds f0, f1, f0
    stfs f0, 0x2c(r1)
    bl PSVECMag
    lfs f0, lbl_8027AFE8(r2)
    lfs f2, 0x2c(r1)
    fdivs f3, f0, f1
    lfs f1, 0x30(r1)
    lfs f0, 0x34(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x2c(r1)
    stfs f1, 0x30(r1)
    stfs f0, 0x34(r1)
lbl_80145444:
    lfs f1, lbl_8027AFEC(r2)
    addi r3, r1, 0x14
    lfs f0, lbl_8027AFE8(r2)
    addi r4, r1, 0x2c
    stfs f1, 0x14(r1)
    addi r5, r1, 0x8
    stfs f0, 0x18(r1)
    stfs f1, 0x1c(r1)
    bl PSVECCrossProduct
    lfd f1, lbl_8027B060(r2)
    lfd f0, lbl_8027B068(r2)
    fmul f1, f1, f31
    lfs f2, lbl_8027AFF8(r2)
    lfs f3, lbl_8027B070(r2)
    fdiv f30, f1, f0
    frsp f30, f30
    fmr f1, f30
    bl fn_800E413C
    lha r0, 0x1c(r29)
    cmpwi r0, 0x51
    bne lbl_8014549C
    fneg f30, f30
lbl_8014549C:
    lfs f1, lbl_8027AFF8(r2)
    li r4, 0x19
    lfs f0, lbl_8027B074(r2)
    li r5, 0x2d
    fmuls f1, f1, f31
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0xa8(r1)
    lwz r24, 0xac(r1)
    mr r3, r24
    bl fn_800E415C
    lfs f2, 0x8(r1)
    li r3, 0x3
    lfs f1, 0xc(r1)
    li r0, 0x0
    lfs f0, 0x10(r1)
    fmuls f3, f2, f30
    fmuls f7, f1, f30
    lfs f2, 0x20(r1)
    fmuls f6, f0, f30
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fadds f5, f3, f2
    stfs f3, 0x8(r1)
    fadds f4, f7, f1
    fadds f3, f6, f0
    lfs f2, 0x38(r1)
    stfs f7, 0xc(r1)
    lfs f1, 0x3c(r1)
    stfs f6, 0x10(r1)
    lfs f0, 0x40(r1)
    stfs f5, 0x8(r1)
    stfs f4, 0xc(r1)
    stfs f3, 0x10(r1)
    stw r3, 0xec(r29)
    stw r24, 0x114(r29)
    lfs f3, 0x3c(r29)
    stfs f3, 0xf0(r29)
    lfs f3, 0x40(r29)
    stfs f3, 0xf4(r29)
    lfs f3, 0x44(r29)
    stfs f3, 0xf8(r29)
    lfs f3, 0x8(r1)
    stfs f3, 0xfc(r29)
    lfs f3, 0xc(r1)
    stfs f3, 0x100(r29)
    lfs f3, 0x10(r1)
    stfs f3, 0x104(r29)
    stfs f2, 0x108(r29)
    stfs f1, 0x10c(r29)
    stfs f0, 0x110(r29)
    stw r0, 0x118(r29)
    b lbl_80145AC0
lbl_80145570:
    lwz r3, 0x3c(r29)
    lwz r0, 0x40(r29)
    stw r3, 0x48(r29)
    stw r0, 0x4c(r29)
    lwz r0, 0x44(r29)
    stw r0, 0x50(r29)
    lha r0, 0x0(r29)
    cmpwi r0, 0x21
    beq lbl_801455F4
    bge lbl_801455A8
    cmpwi r0, 0x1f
    beq lbl_801455B8
    bge lbl_801455E8
    b lbl_80145AC0
lbl_801455A8:
    cmpwi r0, 0x23
    beq lbl_80145600
    bge lbl_80145AC0
    b lbl_80145630
lbl_801455B8:
    lwz r4, 0x3c(r28)
    mr r3, r29
    lfs f0, 0x60(r29)
    lfs f1, 0x250(r4)
    fadds f0, f1, f0
    stfs f0, 0x250(r4)
    lwz r4, 0x3c(r28)
    lwz r0, 0x21c(r4)
    ori r0, r0, 0x4
    stw r0, 0x21c(r4)
    bl fn_8010C448
    b lbl_80145AC0
lbl_801455E8:
    mr r3, r29
    bl fn_8010C448
    b lbl_80145AC0
lbl_801455F4:
    mr r3, r29
    bl fn_8010C448
    b lbl_80145AC0
lbl_80145600:
    lwz r4, 0x3c(r28)
    mr r3, r29
    lfs f0, 0x68(r29)
    lfs f1, 0x258(r4)
    fadds f0, f1, f0
    stfs f0, 0x258(r4)
    lwz r4, 0x3c(r28)
    lwz r0, 0x21c(r4)
    ori r0, r0, 0x4
    stw r0, 0x21c(r4)
    bl fn_8010C448
    b lbl_80145AC0
lbl_80145630:
    lwz r4, 0x3c(r28)
    mr r3, r29
    lfs f0, 0x60(r29)
    lfs f1, 0x250(r4)
    fadds f0, f1, f0
    stfs f0, 0x250(r4)
    lwz r4, 0x3c(r28)
    lwz r0, 0x21c(r4)
    ori r0, r0, 0x4
    stw r0, 0x21c(r4)
    bl fn_8010C100
    cmpwi r3, 0x0
    beq lbl_80145AC0
    lfs f1, 0x3c(r29)
    li r0, 0xb
    lfs f0, 0x48(r29)
    fsubs f0, f1, f0
    stfs f0, 0x54(r29)
    lfs f1, 0x40(r29)
    lfs f0, 0x4c(r29)
    fsubs f0, f1, f0
    stfs f0, 0x58(r29)
    lfs f1, 0x44(r29)
    lfs f0, 0x50(r29)
    fsubs f0, f1, f0
    stfs f0, 0x5c(r29)
    stw r0, 0xb8(r24)
    b lbl_80145AC0
lbl_801456A0:
    lwz r4, 0x3c(r28)
    mr r3, r29
    lfs f0, 0x60(r29)
    lfs f1, 0x250(r4)
    fadds f0, f1, f0
    stfs f0, 0x250(r4)
    lwz r4, 0x3c(r28)
    lwz r0, 0x21c(r4)
    ori r0, r0, 0x4
    stw r0, 0x21c(r4)
    bl fn_8010C448
    b lbl_80145AC0
lbl_801456D0:
    lwz r0, 0x10(r24)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80145704
    li r4, 0x4
    bl fn_8010BF54
    li r3, 0x300
    li r4, 0x20e
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    lfs f31, 0x38(r29)
    b lbl_80145710
lbl_80145704:
    lfs f1, lbl_8027B00C(r2)
    lfs f0, 0x38(r29)
    fmuls f31, f1, f0
lbl_80145710:
    lfs f1, lbl_8027AFEC(r2)
    lfs f0, lbl_8027B010(r2)
    stfs f1, 0x84(r29)
    fmuls f0, f0, f31
    stfs f1, 0x88(r29)
    stfs f1, 0x8c(r29)
    stfs f0, 0x90(r29)
    bl HSD_Rand
    clrlwi r3, r3, 16
    lis r0, 0x4330
    mulli r3, r3, 0x2aaa
    stw r0, 0xa8(r1)
    lfd f2, lbl_8027B028(r2)
    lfs f3, lbl_8027AFF4(r2)
    srawi r0, r3, 16
    lwz r3, 0x3c(r28)
    addze r4, r0
    lfs f0, lbl_8027AFEC(r2)
    subi r4, r4, 0x1555
    xoris r0, r4, 0x8000
    stw r0, 0xac(r1)
    lfd f1, 0xa8(r1)
    fsubs f1, f1, f2
    fmuls f1, f3, f1
    stfs f1, 0x38(r3)
    lwz r3, 0x3c(r28)
    stfs f0, 0x1a4(r3)
    lwz r3, 0x3c(r28)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x4
    stw r0, 0x0(r3)
    lwz r3, 0x3c(r28)
    lwz r0, 0x168(r3)
    ori r0, r0, 0x4
    stw r0, 0x168(r3)
    lwz r0, 0x2c(r29)
    add r0, r0, r4
    stw r0, 0x2c(r29)
    lwz r0, 0x2c(r29)
    neg r0, r0
    stw r0, 0x30(r24)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xb4(r1)
    lfd f1, lbl_8027B028(r2)
    stw r0, 0xb0(r1)
    lwz r3, 0x2c(r29)
    lfd f0, 0xb0(r1)
    lfs f3, lbl_8027B014(r2)
    addi r0, r3, 0x2
    fsubs f0, f0, f1
    srawi r3, r0, 2
    addi r0, r3, 0x1000
    lfs f1, lbl_8027B018(r2)
    lwz r4, lbl_8027703C(r13)
    rlwinm r3, r3, 2, 16, 29
    fmuls f2, f3, f0
    lfsx f0, r4, r3
    rlwinm r0, r0, 2, 16, 29
    fmuls f0, f31, f0
    fdivs f1, f2, f1
    stfs f0, 0x54(r29)
    lwz r3, lbl_8027703C(r13)
    lfsx f0, r3, r0
    fmuls f0, f31, f0
    fadds f1, f3, f1
    stfs f0, 0x5c(r29)
    lfs f0, 0x54(r29)
    fmuls f0, f0, f1
    stfs f0, 0x54(r29)
    lfs f0, 0x5c(r29)
    fmuls f0, f0, f1
    stfs f0, 0x5c(r29)
    lfs f0, 0x54(r29)
    fneg f0, f0
    stfs f0, 0x54(r29)
    lfs f0, 0x5c(r29)
    fneg f0, f0
    stfs f0, 0x5c(r29)
    bl HSD_Rand
    clrlwi r3, r3, 16
    lis r0, 0x4330
    mulli r3, r3, 0x14
    stw r0, 0xb8(r1)
    lfd f1, lbl_8027B028(r2)
    lfs f2, lbl_8027B01C(r2)
    srawi r3, r3, 16
    stw r0, 0xc8(r1)
    addze r3, r3
    lfs f3, lbl_8027AFF4(r2)
    addi r0, r3, 0x1e
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xbc(r1)
    lfd f0, 0xb8(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0xc0(r1)
    lwz r0, 0xc4(r1)
    xoris r0, r0, 0x8000
    stw r0, 0xcc(r1)
    lfd f0, 0xc8(r1)
    fsubs f0, f0, f1
    fmuls f0, f3, f0
    stfs f0, 0x60(r29)
    bl HSD_Rand
    clrlwi r0, r3, 16
    lis r3, 0x4330
    mulli r4, r0, 0x14
    stw r3, 0xd0(r1)
    lfd f1, lbl_8027B028(r2)
    li r0, 0x29
    lfs f2, lbl_8027B01C(r2)
    srawi r4, r4, 16
    addze r4, r4
    stw r3, 0xe0(r1)
    addi r3, r4, 0x1e
    lfs f3, lbl_8027AFF4(r2)
    neg r3, r3
    xoris r3, r3, 0x8000
    stw r3, 0xd4(r1)
    lfd f0, 0xd0(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0xd8(r1)
    lwz r3, 0xdc(r1)
    xoris r3, r3, 0x8000
    stw r3, 0xe4(r1)
    lfd f0, 0xe0(r1)
    fsubs f0, f0, f1
    fmuls f0, f3, f0
    stfs f0, 0x68(r29)
    stw r0, 0xb8(r24)
lbl_80145930:
    mr r3, r29
    bl fn_8010C084
    lha r0, 0x0(r29)
    cmpwi r0, 0x22
    beq lbl_801459AC
    bge lbl_80145954
    cmpwi r0, 0x1f
    bge lbl_8014595C
    b lbl_80145AC0
lbl_80145954:
    cmpwi r0, 0x24
    bge lbl_80145AC0
lbl_8014595C:
    lwz r4, 0x3c(r28)
    mr r3, r24
    lfs f0, 0x60(r29)
    lfs f1, 0x250(r4)
    fadds f0, f1, f0
    stfs f0, 0x250(r4)
    lwz r4, 0x3c(r28)
    lwz r0, 0x21c(r4)
    ori r0, r0, 0x4
    stw r0, 0x21c(r4)
    bl fn_80107314
    lfs f1, lbl_8027AFEC(r2)
    li r3, 0x4
    li r4, 0x1
    bl fn_801080FC
    lfs f1, lbl_8027B004(r2)
    li r3, 0x0
    li r4, 0x2
    bl fn_801080FC
    b lbl_80145AC0
lbl_801459AC:
    bne lbl_801459E8
    lwz r0, 0xbc(r29)
    cmpwi r0, 0x0
    bne lbl_801459E8
    lfs f1, lbl_8027AFEC(r2)
    li r0, 0x1
    lwz r3, 0x3c(r28)
    lfd f0, lbl_8027B038(r2)
    stfs f1, 0x250(r3)
    lfs f1, 0x40(r29)
    fsub f0, f1, f0
    frsp f0, f0
    stfs f0, 0x40(r29)
    stw r0, 0xbc(r29)
    b lbl_80145AC0
lbl_801459E8:
    lwz r4, 0x3c(r28)
    mr r3, r24
    lfs f0, 0x60(r29)
    lfs f1, 0x250(r4)
    fadds f0, f1, f0
    stfs f0, 0x250(r4)
    lwz r4, 0x3c(r28)
    lwz r0, 0x21c(r4)
    ori r0, r0, 0x4
    stw r0, 0x21c(r4)
    bl fn_80107314
    lfs f1, lbl_8027AFEC(r2)
    li r3, 0x6
    li r4, 0x1
    bl fn_801080FC
    lfs f1, lbl_8027B004(r2)
    li r3, 0x0
    li r4, 0x2
    bl fn_801080FC
    b lbl_80145AC0
lbl_80145A38:
    lfs f1, lbl_8027B020(r2)
    mr r3, r29
    li r4, 0x1
    bl fn_8010C47C
    b lbl_80145AC0
lbl_80145A4C:
    lha r0, 0x0(r29)
    cmpwi r0, 0x22
    bne lbl_80145AC0
    lwz r0, 0xbc(r29)
    cmpwi r0, 0x0
    bne lbl_80145AC0
    lfs f1, lbl_8027AFEC(r2)
    li r0, 0x1
    lwz r3, 0x3c(r28)
    lfd f0, lbl_8027B038(r2)
    stfs f1, 0x250(r3)
    lfs f1, 0x40(r29)
    fsub f0, f1, f0
    frsp f0, f0
    stfs f0, 0x40(r29)
    stw r0, 0xbc(r29)
    b lbl_80145AC0
lbl_80145A90:
    lwz r3, 0xc0(r24)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r24)
    bgt lbl_80145AC0
    lwz r0, 0xbc(r24)
    stw r0, 0xb8(r24)
    b lbl_80145AC0
lbl_80145AAC:
    li r0, 0xf1
    stw r0, 0xb8(r24)
lbl_80145AB4:
    li r0, -0x1
    li r26, 0x1
    stw r0, 0xb8(r24)
lbl_80145AC0:
    mr r3, r26
    psq_l f31, 0x128(r1), 0, 0
    lfd f31, 0x120(r1)
    psq_l f30, 0x118(r1), 0, 0
    lfd f30, 0x110(r1)
    lmw r24, 0xf0(r1)
    lwz r0, 0x134(r1)
    mtlr r0
    addi r1, r1, 0x130
    blr
}

asm void fn_80145AE8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r5
    stw r29, 0x14(r1)
    mr r29, r4
    lwz r31, 0x954(r4)
    cmplwi r31, 0x0
    bne lbl_80145B18
    lwz r31, 0x40(r29)
lbl_80145B18:
    lwz r3, 0x114(r31)
    li r6, -0x1
    lwz r5, 0x0(r30)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    lfd f1, lbl_8027B078(r2)
    addi r7, r4, lbl_8022342C@l
    li r0, 0x0
    stw r3, 0x868(r7)
    li r3, 0x10
    li r4, 0x800
    li r5, 0x1
    lfs f0, 0xc(r30)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0xaf0(r7)
    stfs f0, 0xaf4(r7)
    stfs f0, 0xaf8(r7)
    lwz r6, 0x4(r30)
    slwi r6, r6, 4
    stw r6, 0x64(r7)
    lwz r6, 0x8(r30)
    slwi r6, r6, 4
    stw r29, 0x860(r7)
    stw r6, 0x68(r7)
    stw r31, 0x864(r7)
    stw r0, 0x58(r7)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r30, 0x10
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80145BAC() {
    nofralloc
    blr
}

asm void fn_80145BB0() {
    nofralloc
    blr
}

#else
/* RKO (12/10/26 14:45) — T5.61: C del port de code_80133afc.c, escrito desde el asm. De momento, los manejadores por
 * tipo de proyectil de lbl_80213490 que alcanza la ejecución larga (s32 f(proyectil): devuelven 1 al acabar; estado en
 * p+0xB8: 0 = arranque, 0xA = por frame, 0xEF = espera de p+0xC0 frames y salto a p+0xBC, 0xF0/0xF1 = fin) y lo que
 * llaman de la TU:
 *  - fn_8013ED4C (13 155 llamadas como stub): proyectil pegado al hueco del dueño con un generador de partículas;
 *  - fn_8013F5C0 (1278) con fn_8013F1A0 (chispas al tocar el suelo);
 *  - fn_801430E8 (7687), fn_801440E8 (1563), fn_801449BC (521) con fn_80144930, fn_80141D58 (365) y fn_80141A28 (126)
 *    con fn_801418A0, más abajo, cada una con su bloque.
 * Proyectil p (p+0xC4 = w): w+0x4 dueño, w+0x8 banco, w+0x14 modelo, w+0x1C/+0x1E hueco y alternativa (s16), w+0x24/+0x28
 * ángulos (0x10000 por vuelta), w+0x2C/+0x30 ángulos guardados, w+0x38 rapidez, w+0x3C-+0x44 posición, w+0x54-+0x5C
 * velocidad, w+0x6C-+0x74 desplazamiento, w+0x94 generador, w+0x9C su SRT. Dueño c: +0x114 (+0x0 bit 0x4 = mira a la
 * izquierda), +0x1B0 ángulo, +0x978 enlace de partículas. */
#include "guest/ppcfp.h"

extern u8 lbl_802261D8[];        /* GameCfg: +0x90 escenario */
extern u8 lbl_8022342C[];        /* GameState */
extern gu32 lbl_8027703C;        /* tabla de senos (f32, 0x4000 por vuelta; coseno = +0x1000) */
extern const gf32 lbl_8027AEC8;  /* 0.0 */
extern const gf32 lbl_8027AECC;  /* 1.5 */
extern const gf32 lbl_8027AF08;  /* 2π/65536 */
extern const gf32 lbl_8027AF0C;  /* 2.5 */
extern const gf32 lbl_8027AF10;  /* 2.0 */

void* fn_80114B0C(void* ap, void* mp, s32 i, s32 alt); /* code_8010a6ac.c: matriz del hueco i */
void fn_8010C448(void* w);                             /* code_8010a6ac.c */
f32 fn_80062090(void);                                 /* stage.c */
f32 fn_80108C7C(s32 i);                                /* eft_proj.c */
s32 get_disable_water(void);                           /* code_800cf300.c */
void fn_8001E990(s32 x, s32 y);                        /* camera.c (sin C del port) */
void play_hiki_or_hiki2_sound(u32 x, s32 chr);         /* code_8004cfac.c */
void fn_801295E4(void* b, const void* pos, s32 a, s32 c, s32 n, f32 f); /* code_80124ec4.c */
void PSMTXIdentity(f32* m);
void PSMTXCopy(const f32* src, f32* dst);
void PSMTXConcat(const f32* a, const f32* b, f32* ab);
void PSMTXMultVec(const f32* m, const void* src, void* dst);
void PSMTXRotTrig(f32* m, char axis, f32 sinA, f32 cosA);
void PSMTXTrans(f32* m, f32 x, f32 y, f32 z);
void* psCreateGeneratorID(s32 kind, s32 bank, s32 id);
void* psAddGeneratorAppSRT(void* gen, s32 flag);

s32 fn_8013ED4C(void* proj);
void fn_8013F1A0(void* wp, const void* pos);
s32 fn_8013F5C0(void* proj);

#define PJ_U32(a) (DP(gu32, (a))->v)
#define PJ_S32(a) (DP(gs32, (a))->v)
#define PJ_S16(a) (DP(gs16, (a))->v)
#define PJ_U16(a) (DP(gu16, (a))->v)
#define PJ_U8(a)  (DP(gu8, (a))->v)
#define PJ_F32(a) (DP(gf32, (a))->v)
/* seno y coseno de la tabla t para el ángulo a (0x10000 por vuelta): índice ((a + 2) >> 2 con signo) · 4, 16 bits */
#define PJ_SIN(t, a) PJ_F32((t) + (((u32)((s32)((u32)(a) + 2u) >> 2) << 2) & 0xFFFC))
#define PJ_COS(t, a) PJ_F32((t) + ((((u32)((s32)((u32)(a) + 2u) >> 2) + 0x1000u) << 2) & 0xFFFC))
/* entero → float con signo (el 0x43300000_80000000 del asm + fsubs) */
#define PJ_I2F(x) ((f32)(s32)(x))
/* float de un vector que llega como puntero del host (local en big-endian o DP de la RAM de consola) */
#define F32G(q, o) (((const gf32*)((const u8*)(q) + (o)))->v)

/* tipo de lbl_80213490: proyectil pegado al hueco w+0x1C (alternativa w+0x1E) del dueño, con un generador (banco
 * w+0x8 + 4, id 7) que lo sigue */
s32 fn_8013ED4C(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 r = 0;

    switch (PJ_S32(p + 0xB8)) {
    case 0: {
        u32 mdl = PJ_U32(w + 0x14);
        u32 c = PJ_U32(w + 0x4);
        u32 a, m, tb, s, srt;
        void* g;
        f32 mtx[12];
        f32 sn, cs, s2, x, y, z;
        u32 a1, a2;

        PJ_U32(mdl + 0x0) |= 1;
        a = PJ_U32(c + 0x114);
        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(w + 0x1C), PJ_S16(w + 0x1E)));
        PSMTXIdentity(mtx);
        a2 = 0x4000u - PJ_U32(w + 0x28);
        a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        PJ_F32(PJ_U32(mdl + 0x3C) + 0xE8) = PPC_FMULS(lbl_8027AF08.v, PJ_I2F(a2));
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x38) = PPC_FMULS(lbl_8027AF08.v, PJ_I2F(a1));
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x1A4) = lbl_8027AEC8.v;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0xB4) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x168) |= 4;
        /* posición: traslación del hueco + desplazamiento w+0x6C..0x74 girado en y por w+0x24 - +0x1B0 */
        a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        y = PJ_F32(m + 0x1C);
        tb = lbl_8027703C.v;
        sn = PJ_SIN(tb, a1);
        x = PJ_F32(m + 0xC);
        cs = PJ_COS(tb, a1);
        y = PPC_FADDS(y, PJ_F32(w + 0x70));
        z = PJ_F32(m + 0x2C);
        x = PPC_FADDS(x, PPC_FMADDS(PJ_F32(w + 0x6C), cs, PPC_FMULS(PJ_F32(w + 0x74), sn)));
        z = PPC_FADDS(z, PPC_FMADDS(PJ_F32(w + 0x6C), -sn, PPC_FMULS(PJ_F32(w + 0x74), cs)));
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXCopy(mtx, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        /* velocidad: w+0x38 por (sen a1 · sen a2, -cos a2, cos a1 · sen a2), a1 = w+0x24 - +0x1B0 y a2 = w+0x28 */
        a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        a2 = PJ_U32(w + 0x28);
        tb = lbl_8027703C.v;
        sn = PJ_SIN(tb, a1);
        s2 = PJ_SIN(tb, a2);
        PJ_F32(w + 0x54) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), sn), s2);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x58) = PPC_FMULS(PJ_F32(w + 0x38), -PJ_COS(tb, a2));
        tb = lbl_8027703C.v;
        cs = PJ_COS(tb, a1);
        s2 = PJ_SIN(tb, a2);
        PJ_F32(w + 0x5C) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), cs), s2);
        PJ_U32(w + 0x2C) = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        PJ_U32(w + 0x30) = PJ_U32(w + 0x28);
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        /* punto 0 del modelo de la colisión (p+0x58): (0, 0, 0) por la matriz del hueco */
        s = PJ_U32(PJ_U32(p + 0x58) + 0x3C);
        PJ_F32(s + 0x20) = lbl_8027AEC8.v;
        PJ_F32(s + 0x24) = lbl_8027AEC8.v;
        PJ_F32(s + 0x28) = lbl_8027AEC8.v;
        PJ_F32(s + 0x30) = PJ_F32(s + 0x20);
        PJ_F32(s + 0x34) = PJ_F32(s + 0x24);
        PJ_F32(s + 0x38) = PJ_F32(s + 0x28);
        PSMTXMultVec(DP(f32, m), DP(void, s + 0x30), DP(void, s + 0x30));
        g = psCreateGeneratorID(PJ_S32(c + 0x978), (s32)PJ_U8(w + 0x8) + 4, 7);
        if (g == NULL) break;
        srt = GADDR(psAddGeneratorAppSRT(g, 0));
        PJ_F32(srt + 0x14) = PPC_FMULS(lbl_8027AF08.v, PJ_I2F(0x4000u - PJ_U32(w + 0x30)));
        PJ_F32(srt + 0x18) = PPC_FMULS(lbl_8027AF08.v, PJ_I2F(PJ_U32(w + 0x2C)));
        PJ_F32(srt + 0x1C) = lbl_8027AEC8.v;
        PJ_F32(srt + 0x8) = PJ_F32(w + 0x3C);
        PJ_F32(srt + 0xC) = PJ_F32(w + 0x40);
        PJ_F32(srt + 0x10) = PJ_F32(w + 0x44);
        PJ_U32(w + 0x94) = GADDR(g);
        PJ_U32(w + 0x9C) = srt;
        break;
    }
    case 0xA: {
        u32 srt;

        fn_8010C448(DP(void, w));
        srt = PJ_U32(w + 0x9C);
        PJ_F32(srt + 0x8) = PJ_F32(w + 0x3C);
        PJ_F32(srt + 0xC) = PJ_F32(w + 0x40);
        PJ_F32(srt + 0x10) = PJ_F32(w + 0x44);
        break;
    }
    case 0x28:
    case 0x32:
        break;
    case 0x3C: {
        u32 g = PJ_U32(w + 0x94);

        if (g != 0) PJ_U16(g + 0x14) = 1;
        break;
    }
    case 0xEF: {
        s32 n = (s32)(PJ_U32(p + 0xC0) - 1);

        PJ_S32(p + 0xC0) = n;
        if (n <= 0) PJ_U32(p + 0xB8) = PJ_U32(p + 0xBC);
        break;
    }
    case 0xF0: {
        u32 srt = PJ_U32(w + 0x9C);
        u32 g;

        PJ_F32(srt + 0x8) = PJ_F32(w + 0x3C);
        PJ_F32(srt + 0xC) = PJ_F32(w + 0x40);
        PJ_F32(srt + 0x10) = PJ_F32(w + 0x44);
        g = PJ_U32(w + 0x94);
        if (g != 0) PJ_U16(g + 0x14) = 1;
        PJ_S32(p + 0xB8) = 0xF1;
    }
    /* fall through */
    case 0xF1:
        PJ_S32(p + 0xB8) = -1;
        r = 1;
        break;
    default:
        break;
    }
    return r;
}

/* un generador (kind = enlace del dueño c +0x978, banco, id) con su SRT de billboard en pos, la y del suelo
 * (fn_80062090), giro en y -(+0x1B0 de c) y escala s */
static void pj_spark(u32 c, const void* pos, s32 bank, s32 id, f32 s) {
    void* g = psCreateGeneratorID(PJ_S32(c + 0x978), bank, id);
    u32 srt;
    f32 ry;

    if (g == NULL) return;
    srt = GADDR(psAddGeneratorAppSRT(g, 1));
    PJ_F32(srt + 0x8) = F32G(pos, 0x0);
    PJ_F32(srt + 0xC) = F32G(pos, 0x4);
    PJ_F32(srt + 0x10) = F32G(pos, 0x8);
    PJ_F32(srt + 0xC) = fn_80062090();
    ry = PPC_FMULS(lbl_8027AF08.v, PJ_I2F(0u - PJ_U32(c + 0x1B0)));
    PJ_F32(srt + 0x14) = lbl_8027AEC8.v;
    PJ_F32(srt + 0x18) = ry;
    PJ_F32(srt + 0x1C) = lbl_8027AEC8.v;
    PJ_F32(srt + 0x24) = s;
    PJ_F32(srt + 0x28) = s;
    PJ_F32(srt + 0x2C) = s;
}

/* chispas del proyectil w (w+0x4 = dueño) en pos: generadores 1/0x12 (escala 2.5) y 1/9 (1.5); en el escenario 0x17
 * (GameCfg +0x90, cmpwi) y con agua (get_disable_water() = 0), además 3/1 (1.5); siempre 1/0x15 (2.0) */
void fn_8013F1A0(void* wp, const void* pos) {
    u32 c = PJ_U32(GADDR(wp) + 0x4);
    s32 st = ((gs32*)(lbl_802261D8 + 0x90))->v;

    pj_spark(c, pos, 1, 0x12, lbl_8027AF0C.v);
    pj_spark(c, pos, 1, 9, lbl_8027AECC.v);
    if (st == 0x17 && get_disable_water() == 0) {
        pj_spark(c, pos, 3, 1, lbl_8027AECC.v);
    }
    pj_spark(c, pos, 1, 0x15, lbl_8027AF10.v);
}

/* tipo de lbl_80213490: proyectil que cae desde el hueco w+0x1C del dueño (matriz con giros X por 0x4000 - w+0x28 e Y
 * por el ángulo relativo, y traslación) hasta el suelo: al tocarlo (la y del hueco 0x594 del modelo + fn_80108C7C(2) ≥
 * 0, una vez), chispas, temblor de cámara y sonido; si no baja de w+0xC8 en 6 frames, chispas y fin (0xEE). 0x50 =
 * evento de escena 2 (fn_801295E4) y fin */
s32 fn_8013F5C0(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    u32 mdl = PJ_U32(p + 0xD8);
    u32 c = PJ_U32(p + 0xC8);
    s32 r = 0;

    switch (PJ_S32(p + 0xB8)) {
    case 0: {
        f32 m50[12], m20[12];
        u32 a1, a2, a3, a, m, tb;
        f32 x, y, z, mx, my, mz, sn, cs, s2;

        if (PJ_U32(PJ_U32(c + 0x114) + 0x0) & 4) {
            a1 = 0u - (PJ_U32(c + 0x1B0) + PJ_U32(w + 0x24));
        } else {
            a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        }
        a2 = 0x4000u - PJ_U32(w + 0x28);
        PSMTXIdentity(m50);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m20, 0x58, PJ_SIN(tb, a2), PJ_COS(tb, a2));
        PSMTXConcat(m20, m50, m50);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m20, 0x59, PJ_SIN(tb, a1), PJ_COS(tb, a1));
        PSMTXConcat(m20, m50, m50);
        a = PJ_U32(c + 0x114);
        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(w + 0x1C), -1));
        /* posición: traslación del hueco + desplazamiento w+0x6C..0x74 girado en y por -(+0x1B0); y + la del suelo */
        a3 = 0u - PJ_U32(c + 0x1B0);
        mx = PJ_F32(m + 0xC);
        my = PJ_F32(m + 0x1C);
        mz = PJ_F32(m + 0x2C);
        tb = lbl_8027703C.v;
        sn = PJ_SIN(tb, a3);
        cs = PJ_COS(tb, a3);
        x = PPC_FADDS(mx, PPC_FMADDS(PJ_F32(w + 0x6C), cs, PPC_FMULS(PJ_F32(w + 0x74), sn)));
        (void)my;
        y = fn_80062090();
        a3 = 0u - PJ_U32(c + 0x1B0);
        y = PPC_FADDS(PJ_F32(w + 0x70), y);
        tb = lbl_8027703C.v;
        sn = PJ_SIN(tb, a3);
        cs = PJ_COS(tb, a3);
        z = PPC_FADDS(mz, PPC_FMADDS(PJ_F32(w + 0x6C), -sn, PPC_FMULS(PJ_F32(w + 0x74), cs)));
        PSMTXTrans(m20, x, y, z);
        PSMTXConcat(m20, m50, m50);
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXCopy(m50, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        /* velocidad: w+0x38 por (sen a3 · sen w+0x28, -cos w+0x28, cos a3 · sen w+0x28), a3 = -(+0x1B0) */
        a3 = 0u - PJ_U32(c + 0x1B0);
        a2 = PJ_U32(w + 0x28);
        tb = lbl_8027703C.v;
        sn = PJ_SIN(tb, a3);
        s2 = PJ_SIN(tb, a2);
        PJ_F32(w + 0x54) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), sn), s2);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x58) = PPC_FMULS(PJ_F32(w + 0x38), -PJ_COS(tb, a2));
        a3 = 0u - PJ_U32(c + 0x1B0);
        tb = lbl_8027703C.v;
        s2 = PJ_SIN(tb, a2);
        cs = PJ_COS(tb, a3);
        PJ_F32(w + 0x5C) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), cs), s2);
        PJ_U32(w + 0x2C) = a1;
        PJ_U32(w + 0x30) = PJ_U32(w + 0x28);
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        PJ_U32(w + 0xBC) = 0;
        PJ_U32(w + 0xC0) = 0;
        break;
    }
    case 0xA: {
        gf32 v[3];
        f32 fy = fn_80108C7C(2);
        u32 j = PJ_U32(PJ_U32(PJ_U32(w + 0x14) + 0x3C) + 0x594);

        v[0].v = PJ_F32(j + 0x50);
        v[1].v = PJ_F32(j + 0x60);
        v[2].v = PJ_F32(j + 0x70);
        if (PJ_F32(w + 0x40) < PJ_F32(w + 0xC8)) {   /* fcmpo + bge: con NaN va a la otra rama */
            fn_8010C448(DP(void, w));
            if (PPC_FADDS(v[1].v, fy) >= lbl_8027AEC8.v) {   /* cror gt|eq: NaN no */
                if (PJ_U32(w + 0xBC) == 0) {
                    fn_8013F1A0(DP(void, w), (const void*)v);
                    fn_8001E990(PJ_S32(c + 0x858) / 2, -1);
                    play_hiki_or_hiki2_sound(0xB48, 0x1E);
                    PJ_U32(w + 0xBC) = 1;
                }
            }
        } else {
            PJ_U32(w + 0xC0) = PJ_U32(w + 0xC0) + 1;
            if (PJ_S32(w + 0xC0) > 5) {
                fn_8013F1A0(DP(void, w), (const void*)v);
                PJ_S32(p + 0xB8) = 0xEE;
            }
        }
        break;
    }
    case 0x32:
    case 0xEE:
        break;
    case 0x50:
        fn_801295E4(DP(void, c), DP(void, w + 0x3C), PJ_S32(w + 0x2C), (s32)(0x4000u - PJ_U32(w + 0x28)), 0xF,
                    PJ_F32(w + 0x34));
        PJ_S32(p + 0xB8) = 0xF1;
        PJ_S32(p + 0xB8) = -1;
        r = 1;
        break;
    case 0xEF: {
        s32 n = (s32)(PJ_U32(p + 0xC0) - 1);

        PJ_S32(p + 0xC0) = n;
        if (n <= 0) PJ_U32(p + 0xB8) = PJ_U32(p + 0xBC);
        break;
    }
    case 0xF0:
        PJ_S32(p + 0xB8) = 0xF1;
        /* fall through */
    case 0xF1:
        PJ_S32(p + 0xB8) = -1;
        r = 1;
        break;
    default:
        break;
    }
    return r;
}
/* RKO (12/10/26 14:48) — T5.61: fn_801430E8 (7687 llamadas como stub), desde el asm: proyectil que sale del hueco
 * w+0x1C del dueño y cada pocos frames lanza el evento de escena 0 (fn_80132790, code_80129894.c) en su posición con un
 * temblor al azar; el modo w+0xBC (0-4) fija la escala w+0xC8, su factor por frame w+0xCC, la cadencia (cada 4 frames;
 * cada 2 en el 4) y cómo cambia el ángulo vertical (w+0xC4 acumulado · 360/65536 → entero, con tope). */
extern const gf32 lbl_8027AF50;  /* 0.0 */
extern const gf32 lbl_8027AF6C;  /* 1.03 */
extern const gf64 lbl_8027AF80;  /* 1.5 */
extern const gf32 lbl_8027AF94;  /* 0.5 */
extern const gf32 lbl_8027AF98;  /* 0.3 */
extern const gf32 lbl_8027AF9C;  /* 1.2 */
extern const gf32 lbl_8027AFA0;  /* 5.0 */
extern const gf64 lbl_8027AFA8;  /* -1.0 */
extern const gf64 lbl_8027AFB0;  /* 2.0 */
extern const gf64 lbl_8027AFB8;  /* 65536.0 */
extern const gf64 lbl_8027AFC0;  /* 1.1 */
extern const gf32 lbl_8027AFC8;  /* 1.1 */
extern const gf32 lbl_8027AFCC;  /* 65536/360 */
extern const gf64 lbl_8027AFD0;  /* 0.9 */
extern const gf32 lbl_8027AFD8;  /* 0.9 */
extern const gf64 lbl_8027AFE0;  /* 0.05 */
u32 HSD_Rand(void);
void fn_80132790(void* b, const void* pos, s32 a, s32 c, f32 f); /* code_80129894.c */
s32 fn_801430E8(void* proj);

/* -1 + 2·azar/65536 en doble (el entero del azar con signo) y frsp */
static f32 pj_rnd(void) {
    return PPC_FRSP(lbl_8027AFA8.v + (lbl_8027AFB0.v * (f64)(s32)HSD_Rand()) / lbl_8027AFB8.v);
}

/* v = posición w+0x3C..0x44 + (5·sen a + cos a·r1, -5·cos b + r2, 5·cos a - sen a·r3), a = w+0x2C, b = w+0x28 */
static void pj_jitter(u32 w, gf32* v) {
    u32 tb, a;
    f32 r;

    v[0].v = PJ_F32(w + 0x3C);
    v[1].v = PJ_F32(w + 0x40);
    v[2].v = PJ_F32(w + 0x44);
    tb = lbl_8027703C.v;
    a = PJ_U32(w + 0x2C);
    r = pj_rnd();
    v[0].v = PPC_FADDS(v[0].v, PPC_FMADDS(lbl_8027AFA0.v, PJ_SIN(tb, a), PPC_FMULS(PJ_COS(tb, a), r)));
    r = pj_rnd();
    tb = lbl_8027703C.v;
    v[1].v = PPC_FADDS(v[1].v, PPC_FMADDS(lbl_8027AFA0.v, -PJ_COS(tb, PJ_U32(w + 0x28)), r));
    a = PJ_U32(w + 0x2C);
    r = pj_rnd();
    v[2].v = PPC_FADDS(v[2].v, PPC_FMADDS(lbl_8027AFA0.v, PJ_COS(tb, a), PPC_FMULS(-PJ_SIN(tb, a), r)));
}

/* w+0xC8 *= w+0xCC y tope 0.9 (fcmpo + ble: solo si es mayor; NaN no) */
static void pj_scale09(u32 w) {
    PJ_F32(w + 0xC8) = PPC_FMULS(PJ_F32(w + 0xC8), PJ_F32(w + 0xCC));
    if ((f64)PJ_F32(w + 0xC8) > lbl_8027AFD0.v) PJ_F32(w + 0xC8) = lbl_8027AFD8.v;
}

/* w+0xC4 += d y su ángulo: fctiwz(65536/360 · w+0xC4) */
static s32 pj_tilt(u32 w, u32 d) {
    PJ_U32(w + 0xC4) = PJ_U32(w + 0xC4) + d;
    return PPC_FCTIWZ(PPC_FMULS(lbl_8027AFCC.v, PJ_I2F(PJ_U32(w + 0xC4))));
}

s32 fn_801430E8(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 r = 0;

    switch (PJ_S32(p + 0xB8)) {
    case 0: {
        u32 c = PJ_U32(w + 0x4);
        u32 a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        u32 mdl = PJ_U32(w + 0x14);
        u32 a2 = PJ_U32(w + 0x28) - 0x4000u;
        f32 m50[12], m20[12];
        u32 a, m, tb, s;
        f32 sn, cs, x, y, z;
        gf32 v[3];

        PSMTXIdentity(m50);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m20, 0x58, PJ_SIN(tb, a2), PJ_COS(tb, a2));
        PSMTXConcat(m20, m50, m50);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m20, 0x59, PJ_SIN(tb, a1), PJ_COS(tb, a1));
        PSMTXConcat(m20, m50, m50);
        a = PJ_U32(c + 0x114);
        /* hueco w+0x1C, también como alternativa (mr r6, r5) */
        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(w + 0x1C), PJ_S16(w + 0x1C)));
        tb = lbl_8027703C.v;
        sn = PJ_SIN(tb, a1);
        cs = PJ_COS(tb, a1);
        x = PPC_FADDS(PJ_F32(m + 0xC), PPC_FMADDS(PJ_F32(w + 0x6C), cs, PPC_FMULS(PJ_F32(w + 0x74), sn)));
        z = PPC_FADDS(PJ_F32(m + 0x2C), PPC_FMADDS(PJ_F32(w + 0x6C), -sn, PPC_FMULS(PJ_F32(w + 0x74), cs)));
        y = PPC_FADDS(PJ_F32(m + 0x1C), PJ_F32(w + 0x70));
        PSMTXTrans(m20, x, y, z);
        PSMTXConcat(m20, m50, m50);
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXCopy(m50, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        /* velocidad: w+0x38 por (sen a1 · sen w+0x28, -cos w+0x28, cos a1 · sen w+0x28) */
        a2 = PJ_U32(w + 0x28);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x54) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_SIN(tb, a1)), PJ_SIN(tb, a2));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x58) = PPC_FMULS(PJ_F32(w + 0x38), -PJ_COS(tb, a2));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x5C) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_COS(tb, a1)), PJ_SIN(tb, a2));
        PJ_U32(w + 0x2C) = a1;
        PJ_U32(w + 0x30) = PJ_U32(w + 0x28);
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        /* punto 0 del modelo de la colisión (p+0x58): (0, 0, 0) por la matriz del hueco */
        s = PJ_U32(PJ_U32(p + 0x58) + 0x3C);
        PJ_F32(s + 0x20) = lbl_8027AF50.v;
        PJ_F32(s + 0x24) = lbl_8027AF50.v;
        PJ_F32(s + 0x28) = lbl_8027AF50.v;
        PJ_F32(s + 0x30) = PJ_F32(s + 0x20);
        PJ_F32(s + 0x34) = PJ_F32(s + 0x24);
        PJ_F32(s + 0x38) = PJ_F32(s + 0x28);
        PSMTXMultVec(DP(f32, m), DP(void, s + 0x30), DP(void, s + 0x30));
        /* modo w+0xBC: contador, ángulo acumulado, escala y su factor por frame */
        switch (PJ_S32(w + 0xBC)) {
        case 0:
            PJ_U32(w + 0xC0) = 0;
            PJ_U32(w + 0xC4) = 0xA;
            PJ_F32(w + 0xC8) = lbl_8027AF94.v;
            PJ_F32(w + 0xCC) = lbl_8027AF6C.v;
            break;
        case 1:
            PJ_U32(w + 0xC0) = 0;
            PJ_U32(w + 0xC4) = 1;
            PJ_F32(w + 0xC8) = lbl_8027AF98.v;
            PJ_F32(w + 0xCC) = lbl_8027AF9C.v;
            break;
        case 2:
            PJ_U32(w + 0xC0) = 0;
            PJ_U32(w + 0xC4) = 0xA;
            PJ_F32(w + 0xC8) = lbl_8027AF98.v;
            PJ_F32(w + 0xCC) = lbl_8027AF9C.v;
            break;
        case 3:
            PJ_U32(w + 0xC0) = 0;
            PJ_U32(w + 0xC4) = 0;
            PJ_F32(w + 0xC8) = lbl_8027AF98.v;
            PJ_F32(w + 0xCC) = lbl_8027AF9C.v;
            break;
        case 4:
            PJ_U32(w + 0xC0) = 0;
            PJ_U32(w + 0xC4) = 0;
            PJ_F32(w + 0xC8) = lbl_8027AF94.v;
            PJ_F32(w + 0xCC) = lbl_8027AF6C.v;
            break;
        default:
            break;
        }
        pj_jitter(w, v);
        fn_80132790(DP(void, c), (const void*)v, PJ_S32(w + 0x24), PJ_S32(w + 0x28), PJ_F32(w + 0xC8));
        break;
    }
    case 0xA: {
        u32 c = PJ_U32(w + 0x4);
        gf32 v[3];
        s32 b, k;

        fn_8010C448(DP(void, w));
        switch (PJ_S32(w + 0xBC)) {
        case 0:
            PJ_F32(w + 0xC8) = PPC_FMULS(PJ_F32(w + 0xC8), PJ_F32(w + 0xCC));
            if ((f64)PJ_F32(w + 0xC8) >= lbl_8027AFC0.v) PJ_F32(w + 0xC8) = lbl_8027AFC8.v;   /* cror gt|eq: NaN no */
            if (PJ_S32(w + 0xC0) % 4 != 0) break;
            pj_jitter(w, v);
            k = pj_tilt(w, 3);
            b = PJ_S32(w + 0x28);
            k = (s32)((u32)b + (u32)k);
            if (b < 0x4000) {
                if (k > 0x4000) k = 0x4000;
            } else if (b < 0x8000) {
                if (k > 0x8000) k = 0x8000;
            }
            fn_80132790(DP(void, c), (const void*)v, PJ_S32(w + 0x24), k, PJ_F32(w + 0xC8));
            if (PJ_S32(w + 0xC0) >= 0x2D) PJ_S32(p + 0xB8) = 0xF0;
            break;
        case 1:
            pj_scale09(w);
            if (PJ_S32(w + 0xC0) % 4 != 0) break;
            pj_jitter(w, v);
            k = pj_tilt(w, 3);
            k = (s32)(PJ_U32(w + 0x28) + (u32)k);
            if (k > 0x4000) k = 0x4000;
            fn_80132790(DP(void, c), (const void*)v, PJ_S32(w + 0x24), k, PJ_F32(w + 0xC8));
            break;
        case 2:
            pj_scale09(w);
            if (PJ_S32(w + 0xC0) % 4 != 0) break;
            pj_jitter(w, v);
            k = pj_tilt(w, 2);
            k = (s32)(PJ_U32(w + 0x28) - (u32)k);
            if (k < 0) k = 0;
            fn_80132790(DP(void, c), (const void*)v, PJ_S32(w + 0x24), k, PJ_F32(w + 0xC8));
            break;
        case 3:
            pj_scale09(w);
            if (PJ_S32(w + 0xC0) % 4 != 0) break;
            pj_jitter(w, v);
            fn_80132790(DP(void, c), (const void*)v, PJ_S32(w + 0x24), PJ_S32(w + 0x28), PJ_F32(w + 0xC8));
            break;
        case 4:
            PJ_F32(w + 0xC8) = PPC_FMULS(PJ_F32(w + 0xC8), PJ_F32(w + 0xCC));
            if ((f64)PJ_F32(w + 0xC8) >= lbl_8027AF80.v) {   /* cror gt|eq: NaN no */
                PJ_F32(w + 0xC8) = PPC_FRSP(lbl_8027AFC0.v + (lbl_8027AFE0.v * (f64)(s32)HSD_Rand()) / lbl_8027AFB8.v);
            }
            if (PJ_S32(w + 0xC0) % 2 != 0) break;
            pj_jitter(w, v);
            fn_80132790(DP(void, c), (const void*)v, PJ_S32(w + 0x24), PJ_S32(w + 0x28), PJ_F32(w + 0xC8));
            break;
        default:
            break;
        }
        PJ_U32(w + 0xC0) = PJ_U32(w + 0xC0) + 1;
        break;
    }
    case 0x32:
    case 0x3C:
    case 0xEE:
        break;
    case 0xF0:
        PJ_S32(p + 0xB8) = 0xF1;
        /* fall through */
    case 0xF1:
        PJ_S32(p + 0xB8) = -1;
        r = 1;
        break;
    default:
        break;
    }
    return r;
}
/* RKO (12/10/26 14:53) — T5.61: fn_80141A28 (126 llamadas como stub) y fn_801418A0, desde el asm: proyectil pegado al hueco
 * w+0x1C (alternativa w+0x1E) que frena (×0.955 por frame) con un generador (banco w+0x8 + 4, id 0xB) en el hueco. */
extern const gf32 lbl_8027AF30;  /* 0.0 */
extern const gf32 lbl_8027AF34;  /* 2π/65536 */
extern const gf32 lbl_8027AF40;  /* 1.2 */
extern const gf32 lbl_8027AF44;  /* 0.955 */
void fn_801418A0(void* proj);
s32 fn_80141A28(void* proj);

/* generador del proyectil p en el hueco w+0x1C/+0x1E del dueño + desplazamiento w+0x6C..0x74 girado en y por w+0x2C;
 * giros K·(0x8000 - w+0x30) y K·w+0x2C, escala 1.2 */
void fn_801418A0(void* proj) {
    u32 p = GADDR(proj);
    u32 c = PJ_U32(p + 0xC8);
    void* g = psCreateGeneratorID(PJ_S32(c + 0x978), (s32)PJ_U8(p + 0xCC) + 4, 0xB);
    u32 srt, a, m, tb, x;

    if (g == NULL) return;
    srt = GADDR(psAddGeneratorAppSRT(g, 1));
    a = PJ_U32(p + 0xF0);
    PJ_F32(srt + 0x14) = PPC_FMULS(lbl_8027AF34.v, PJ_I2F(0x8000u - PJ_U32(p + 0xF4)));
    PJ_F32(srt + 0x18) = PPC_FMULS(lbl_8027AF34.v, PJ_I2F(a));
    PJ_F32(srt + 0x1C) = lbl_8027AF30.v;
    x = PJ_U32(c + 0x114);
    m = GADDR(fn_80114B0C(DP(void, x), DP(void, PJ_U32(x + 0x3C)), PJ_S16(p + 0xE0), PJ_S16(p + 0xE2)));
    PJ_F32(srt + 0x8) = PJ_F32(m + 0xC);
    PJ_F32(srt + 0xC) = PJ_F32(m + 0x1C);
    PJ_F32(srt + 0x10) = PJ_F32(m + 0x2C);
    tb = lbl_8027703C.v;
    PJ_F32(srt + 0x8) = PPC_FADDS(PJ_F32(srt + 0x8),
                                  PPC_FMADDS(PJ_F32(p + 0x130), PJ_COS(tb, a), PPC_FMULS(PJ_F32(p + 0x138), PJ_SIN(tb, a))));
    PJ_F32(srt + 0xC) = PPC_FADDS(PJ_F32(srt + 0xC), PJ_F32(p + 0x134));
    tb = lbl_8027703C.v;
    PJ_F32(srt + 0x10) = PPC_FADDS(PJ_F32(srt + 0x10),
                                   PPC_FMADDS(PJ_F32(p + 0x130), -PJ_SIN(tb, a), PPC_FMULS(PJ_F32(p + 0x138), PJ_COS(tb, a))));
    PJ_F32(srt + 0x24) = lbl_8027AF40.v;
    PJ_F32(srt + 0x28) = lbl_8027AF40.v;
    PJ_F32(srt + 0x2C) = lbl_8027AF40.v;
    PJ_U32(p + 0x158) = GADDR(g);
    PJ_U32(p + 0x160) = srt;
}

s32 fn_80141A28(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 r = 0;

    switch (PJ_S32(p + 0xB8)) {
    case 0: {
        u32 c = PJ_U32(w + 0x4);
        u32 mdl = PJ_U32(w + 0x14);
        u32 a, m, tb, s, a1, a2;
        f32 m44[12], m14[12];
        f32 x, y, z;

        a = PJ_U32(c + 0x114);
        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(w + 0x1C), PJ_S16(w + 0x1E)));
        PSMTXIdentity(m44);
        a2 = 0x4000u - PJ_U32(w + 0x28);
        tb = lbl_8027703C.v;
        a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        PSMTXRotTrig(m14, 0x58, PJ_SIN(tb, a2), PJ_COS(tb, a2));
        PSMTXConcat(m14, m44, m44);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x59, PJ_SIN(tb, a1), PJ_COS(tb, a1));
        PSMTXConcat(m14, m44, m44);
        /* posición: traslación del hueco + desplazamiento w+0x6C..0x74 girado en y por w+0x24 - +0x1B0 */
        a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        tb = lbl_8027703C.v;
        x = PPC_FADDS(PJ_F32(m + 0xC),
                      PPC_FMADDS(PJ_F32(w + 0x6C), PJ_COS(tb, a1), PPC_FMULS(PJ_F32(w + 0x74), PJ_SIN(tb, a1))));
        y = PPC_FADDS(PJ_F32(m + 0x1C), PJ_F32(w + 0x70));
        z = PPC_FADDS(PJ_F32(m + 0x2C),
                      PPC_FMADDS(PJ_F32(w + 0x6C), -PJ_SIN(tb, a1), PPC_FMULS(PJ_F32(w + 0x74), PJ_COS(tb, a1))));
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXCopy(m44, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        /* velocidad: w+0x38 por (sen a1 · sen w+0x28, -cos w+0x28, cos a1 · sen w+0x28) */
        a2 = PJ_U32(w + 0x28);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x54) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_SIN(tb, a1)), PJ_SIN(tb, a2));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x58) = PPC_FMULS(PJ_F32(w + 0x38), -PJ_COS(tb, a2));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x5C) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_COS(tb, a1)), PJ_SIN(tb, a2));
        PJ_U32(w + 0x2C) = a1;
        PJ_U32(w + 0x30) = PJ_U32(w + 0x28);
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        /* punto 0 del modelo de la colisión (p+0x58): (0, 0, 0) por la matriz del hueco */
        s = PJ_U32(PJ_U32(p + 0x58) + 0x3C);
        PJ_F32(s + 0x20) = lbl_8027AF30.v;
        PJ_F32(s + 0x24) = lbl_8027AF30.v;
        PJ_F32(s + 0x28) = lbl_8027AF30.v;
        PJ_F32(s + 0x30) = PJ_F32(s + 0x20);
        PJ_F32(s + 0x34) = PJ_F32(s + 0x24);
        PJ_F32(s + 0x38) = PJ_F32(s + 0x28);
        PSMTXMultVec(DP(f32, m), DP(void, s + 0x30), DP(void, s + 0x30));
        fn_801418A0(DP(void, p));
        break;
    }
    case 0xA:
        PJ_F32(w + 0x54) = PPC_FMULS(PJ_F32(w + 0x54), lbl_8027AF44.v);
        PJ_F32(w + 0x58) = PPC_FMULS(PJ_F32(w + 0x58), lbl_8027AF44.v);
        PJ_F32(w + 0x5C) = PPC_FMULS(PJ_F32(w + 0x5C), lbl_8027AF44.v);
        fn_8010C448(DP(void, w));
        break;
    case 0x28:
    case 0x32:
    case 0x3C:
        break;
    case 0xEF: {
        s32 n = (s32)(PJ_U32(p + 0xC0) - 1);

        PJ_S32(p + 0xC0) = n;
        if (n <= 0) PJ_U32(p + 0xB8) = PJ_U32(p + 0xBC);
        break;
    }
    case 0xF0:
        PJ_S32(p + 0xB8) = 0xF1;
        /* fall through */
    case 0xF1:
        PJ_S32(p + 0xB8) = -1;
        r = 1;
        break;
    default:
        break;
    }
    return r;
}
/* RKO (12/10/26 14:57) — T5.61: fn_801440E8 (1563 llamadas como stub), desde el asm: proyectil que sale del hueco w+0x1C del
 * dueño (con el bit 0x400 de p+0x9C, el ángulo w+0x24 es absoluto), espera a que la casilla lbl_80243A50[banco][w+0x130]
 * valga 1 (o -1 = fin) para lanzarse con un giro al azar y un efecto según el modo w+0xBC (0-2), rebota (0x28/0x29, como
 * los tipos 1 y 2 de code_8010a6ac.c) y se apaga (0x3C). */
extern u8 lbl_80243A50[];        /* por banco (0x48 B): casillas de 4 B por índice w+0x130 (1 = lanzar, -1 = fin) */
extern const gf32 lbl_8027AFE8;  /* 1.0 */
extern const gf32 lbl_8027AFEC;  /* 0.0 */
extern const gf32 lbl_8027AFF0;  /* 2.75 */
extern const gf32 lbl_8027AFF4;  /* 2π/65536 */
extern const gf32 lbl_8027AFF8;  /* 50.0 */
extern const gf32 lbl_8027AFFC;  /* 40.0 */
extern const gf32 lbl_8027B000;  /* 3.0 */
extern const gf32 lbl_8027B004;  /* 2.0 */
extern const gf32 lbl_8027B008;  /* 0.5236 */
extern const gf32 lbl_8027B00C;  /* 0.5 */
extern const gf32 lbl_8027B010;  /* 7.0 */
extern const gf32 lbl_8027B014;  /* 0.25 */
extern const gf32 lbl_8027B018;  /* 65536.0 */
extern const gf32 lbl_8027B01C;  /* 65536/360 */
extern const gf32 lbl_8027B020;  /* -0.05 */
void fn_8010C47C(void* w, f32 x, s32 both);            /* code_8010a6ac.c */
void fn_8010BF54(void* p, s32 slot);                   /* code_8010a6ac.c */
void fn_8010C084(void* w);                             /* code_8010a6ac.c */
void sound_queue_add(s32 id, s32 snd, s32 vol, s32 delay, s32 extra); /* sound_q.c */
s32 fn_80107314(u8* p);                                /* code_80103550.c */
void fn_801067C4(f32 x);                               /* code_80103550.c (sin C del port) */
s32 fn_801080FC(s32 i, f32 f, s32 k);                  /* eft_proj.c */
void fn_801083B0(u32 flags);                           /* eft_proj.c */
void fn_80109278(s32 x);                               /* eft_proj.c */
void fn_80108D1C(s32 i, f32 v);                        /* eft_proj.c */
s32 fn_801440E8(void* proj);

/* lanzamiento: efecto x, giro al azar del modelo en z (+0x1A4: K·(azar·0x4000/0x10000 - 0x2000)) y los dos valores de
 * fn_80108D1C */
static void pj_launch2(u32 mdl, f32 x) {
    s32 d;

    fn_801067C4(x);
    d = (s32)((HSD_Rand() << 14) & 0x3FFFC000u) / 0x10000 - 0x2000;
    PJ_F32(PJ_U32(mdl + 0x3C) + 0x1A4) = PPC_FMULS(lbl_8027AFF4.v, PJ_I2F(d));
    PJ_U32(PJ_U32(mdl + 0x3C) + 0x168) |= 4;
    fn_80108D1C(1, lbl_8027AFF8.v);
    fn_80108D1C(2, lbl_8027AFFC.v);
}

s32 fn_801440E8(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    u32 mdl = PJ_U32(p + 0xD8);
    s32 r = 0;

    switch (PJ_S32(p + 0xB8)) {
    case 0: {
        u32 c = PJ_U32(w + 0x4);
        u32 a, m, tb, s, a1, a2;
        f32 m44[12], m14[12];
        f32 sn, cs, x, y, z;

        if ((s8)PJ_U8(w + 0x130) == -1) {
            PJ_S32(p + 0xB8) = 0xF0;
            break;
        }
        a = PJ_U32(c + 0x114);
        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(w + 0x1C), PJ_S16(w + 0x1E)));
        PSMTXIdentity(m44);
        if (PJ_U32(p + 0x9C) & 0x400) {
            a1 = PJ_U32(w + 0x24);
        } else {
            a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        }
        a2 = 0x4000u - PJ_U32(w + 0x28);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x58, PJ_SIN(tb, a2), PJ_COS(tb, a2));
        PSMTXConcat(m14, m44, m44);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x59, PJ_SIN(tb, a1), PJ_COS(tb, a1));
        PSMTXConcat(m14, m44, m44);
        /* posición: traslación del hueco + desplazamiento w+0x6C..0x74 girado en y por a1 */
        tb = lbl_8027703C.v;
        sn = PJ_SIN(tb, a1);
        cs = PJ_COS(tb, a1);
        y = PPC_FADDS(PJ_F32(m + 0x1C), PJ_F32(w + 0x70));
        x = PPC_FADDS(PJ_F32(m + 0xC), PPC_FMADDS(PJ_F32(w + 0x6C), cs, PPC_FMULS(PJ_F32(w + 0x74), sn)));
        z = PPC_FADDS(PJ_F32(m + 0x2C), PPC_FMADDS(PJ_F32(w + 0x6C), -sn, PPC_FMULS(PJ_F32(w + 0x74), cs)));
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXTrans(m14, x, y, z);
        PSMTXConcat(m14, m44, m44);
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXCopy(m44, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        /* velocidad: w+0x38 · (sen a1 · sen w+0x28), w+0x38 · -cos w+0x28, w+0x38 · (cos a1 · sen w+0x28) */
        a2 = PJ_U32(w + 0x28);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x54) = PPC_FMULS(PJ_F32(w + 0x38), PPC_FMULS(PJ_SIN(tb, a1), PJ_SIN(tb, a2)));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x58) = PPC_FMULS(PJ_F32(w + 0x38), -PJ_COS(tb, a2));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x5C) = PPC_FMULS(PJ_F32(w + 0x38), PPC_FMULS(PJ_COS(tb, a1), PJ_SIN(tb, a2)));
        PJ_U32(w + 0x2C) = a1;
        PJ_U32(w + 0x30) = PJ_U32(w + 0x28);
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        fn_8010C47C(DP(void, w), lbl_8027AFE8.v, 1);
        /* punto 0 del modelo de la colisión (p+0x58): (0, 0, 0) por la matriz del hueco */
        s = PJ_U32(PJ_U32(p + 0x58) + 0x3C);
        PJ_F32(s + 0x20) = lbl_8027AFEC.v;
        PJ_F32(s + 0x24) = lbl_8027AFEC.v;
        PJ_F32(s + 0x28) = lbl_8027AFEC.v;
        PJ_F32(s + 0x30) = PJ_F32(s + 0x20);
        PJ_F32(s + 0x34) = PJ_F32(s + 0x24);
        PJ_F32(s + 0x38) = PJ_F32(s + 0x28);
        PSMTXMultVec(DP(f32, m), DP(void, s + 0x30), DP(void, s + 0x30));
        PJ_S32(p + 0xB8) = 1;
        break;
    }
    case 1: {
        /* casilla del banco w+0x8 (u8, 0x48 B) e índice w+0x130 (s8) */
        u32 k = PJ_U8(w + 0x8);
        s32 j = (s8)PJ_U8(w + 0x130);
        s32 v = PJ_S32(GADDR(lbl_80243A50) + k * 0x48 + ((u32)j << 2));

        if (v == 1) {
            PJ_S32(p + 0xB8) = 0xA;
            fn_80109278(1);
            switch (PJ_S32(w + 0xBC)) {
            case 0:
                pj_launch2(mdl, lbl_8027AFF0.v);
                break;
            case 1:
                pj_launch2(mdl, lbl_8027B000.v);
                break;
            case 2: {
                s32 d;

                fn_801067C4(lbl_8027B004.v);
                PJ_F32(w + 0x68) = lbl_8027B008.v;
                d = (s32)((HSD_Rand() << 14) & 0x3FFFC000u) / 0x10000 - 0x2000;
                PJ_F32(PJ_U32(mdl + 0x3C) + 0x1A4) = PPC_FMULS(lbl_8027AFF4.v, PJ_I2F(d));
                PJ_U32(PJ_U32(mdl + 0x3C) + 0x168) |= 4;
                fn_80108D1C(1, lbl_8027AFF8.v);
                fn_80108D1C(2, lbl_8027AFFC.v);
                break;
            }
            default:
                break;
            }
        } else if (v == -1) {
            PJ_S32(p + 0xB8) = 0xF0;
        }
        break;
    }
    case 0xA:
        switch (PJ_S32(w + 0xBC)) {
        case 0:
        case 1:
            fn_8010C448(DP(void, w));
            break;
        case 2: {
            u32 j = PJ_U32(mdl + 0x3C);

            PJ_F32(j + 0x258) = PPC_FADDS(PJ_F32(j + 0x258), PJ_F32(w + 0x68));
            PJ_U32(PJ_U32(mdl + 0x3C) + 0x21C) |= 4;
            fn_8010C448(DP(void, w));
            break;
        }
        default:
            break;
        }
        break;
    case 0x28: {
        /* rebote: rapidez w+0x38 (con 0x1000 en p+0x10, partículas del hueco 4 y sonido; si no, la mitad), caída
         * (+0x84..+0x90), giro d al azar, velocidad hacia atrás · (0.25 + azar·0.25/65536) y giro por frame */
        f32 sp, k, f;
        s32 d, n;
        u32 tb, a, j;

        if (PJ_U32(p + 0x10) & 0x1000) {
            fn_8010BF54(DP(void, p), 4);
            sound_queue_add(0x300, 0x20E, 0x7F00, 0, 0);
            sp = PJ_F32(w + 0x38);
        } else {
            sp = PPC_FMULS(lbl_8027B00C.v, PJ_F32(w + 0x38));
        }
        PJ_F32(w + 0x84) = lbl_8027AFEC.v;
        PJ_F32(w + 0x88) = lbl_8027AFEC.v;
        PJ_F32(w + 0x8C) = lbl_8027AFEC.v;
        PJ_F32(w + 0x90) = PPC_FMULS(lbl_8027B010.v, sp);
        d = (s32)(((HSD_Rand() & 0xFFFFu) * 0x2AAAu)) / 0x10000 - 0x1555;
        j = PJ_U32(mdl + 0x3C);
        PJ_F32(j + 0x38) = PPC_FMULS(lbl_8027AFF4.v, PJ_I2F(d));
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x1A4) = lbl_8027AFEC.v;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x168) |= 4;
        PJ_U32(w + 0x2C) = PJ_U32(w + 0x2C) + (u32)d;
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        k = PPC_FMULS(lbl_8027B014.v, PJ_I2F(HSD_Rand()));
        a = PJ_U32(w + 0x2C);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x54) = PPC_FMULS(sp, PJ_SIN(tb, a));
        f = PPC_FDIVS(k, lbl_8027B018.v);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x5C) = PPC_FMULS(sp, PJ_COS(tb, a));
        f = PPC_FADDS(lbl_8027B014.v, f);
        PJ_F32(w + 0x54) = PPC_FMULS(PJ_F32(w + 0x54), f);
        PJ_F32(w + 0x5C) = PPC_FMULS(PJ_F32(w + 0x5C), f);
        PJ_F32(w + 0x54) = -PJ_F32(w + 0x54);
        PJ_F32(w + 0x5C) = -PJ_F32(w + 0x5C);
        /* giro por frame: -(30 + azar(0..19)) grados → fctiwz(·65536/360) · 2π/65536 */
        n = (s32)((HSD_Rand() & 0xFFFFu) * 0x14u) / 0x10000;
        PJ_F32(w + 0x60) = PPC_FMULS(lbl_8027AFF4.v,
                                     PJ_I2F(PPC_FCTIWZ(PPC_FMULS(lbl_8027B01C.v, PJ_I2F(-(n + 0x1E))))));
        PJ_S32(p + 0xB8) = 0x29;
    }
    /* fall through */
    case 0x29: {
        u32 j;

        fn_8010C084(DP(void, w));
        j = PJ_U32(mdl + 0x3C);
        PJ_F32(j + 0x250) = PPC_FADDS(PJ_F32(j + 0x250), PJ_F32(w + 0x60));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x21C) |= 4;
        fn_80107314(DP(u8, p));
        fn_801080FC(4, lbl_8027AFEC.v, 1);
        fn_801080FC(0, lbl_8027B004.v, 2);
        break;
    }
    case 0x3C:
        PJ_U32(w + 0xBC) = PJ_U32(w + 0xBC) + 1;
        if (PJ_S32(w + 0xBC) >= 0x14) PJ_S32(p + 0xB8) = 0x3C;
        fn_8010C47C(DP(void, w), lbl_8027B020.v, 1);
        break;
    case 0xEF: {
        s32 n = (s32)(PJ_U32(p + 0xC0) - 1);

        PJ_S32(p + 0xC0) = n;
        if (n <= 0) PJ_U32(p + 0xB8) = PJ_U32(p + 0xBC);
        break;
    }
    case 0xF0:
        fn_801083B0(1);
        fn_80109278(-1);
        PJ_S32(p + 0xB8) = 0xF1;
        break;
    case 0xF1:
        PJ_S32(p + 0xB8) = -1;
        r = 1;
        break;
    default:
        break;
    }
    return r;
}
/* RKO (12/10/26 14:59) — T5.61: fn_801449BC (521 llamadas como stub) y fn_80144930, desde el asm: proyectil con luz
 * (fn_800E14F0/fn_800E151C/fn_800E1560 de code_800d9434.c sobre la luz lbl_80277418 - 1) que marca su casilla de
 * lbl_80243A50 (1 al estar listo, -1 al acabar, 0 al soltarse) y sube o baja su intensidad p+0xF8 de 0.1 en 0.1. */
extern const gf64 lbl_8027B030;  /* 0.1 */
extern const gf64 lbl_8027B038;  /* 1.0 */
extern gs32 lbl_80277418;        /* número de luces de efecto en uso */
void fn_800E143C(s32 x);                               /* code_800d9434.c (sin C del port) */
void fn_800E14F0(s32 i, s32 bank);                     /* code_800d9434.c (sin C del port) */
void fn_800E151C(s32 i, void* pos);                    /* code_800d9434.c (sin C del port) */
void fn_800E1560(s32 n);                               /* code_800d9434.c (sin C del port) */
void fn_8010BE28(void* p);                             /* code_8010a6ac.c (sin C del port) */
void fn_80063EE4(void* m, f32 frame);                  /* HSD_JObjReqAnimAll(m+0x34, frame) */
void fn_80144930(void* proj, s32 dir);
s32 fn_801449BC(void* proj);

/* intensidad p+0xF8 ± 0.1 (en doble, frsp), con tope 1.0 al subir (fcmpo + ble: solo si es mayor) y 0.0 al bajar (bge:
 * solo si es menor), y fn_801067C4 con el valor */
void fn_80144930(void* proj, s32 dir) {
    u32 p = GADDR(proj);

    if (dir == 0) {
        PJ_F32(p + 0xF8) = PPC_FRSP((f64)PJ_F32(p + 0xF8) + lbl_8027B030.v);
        if ((f64)PJ_F32(p + 0xF8) > lbl_8027B038.v) PJ_F32(p + 0xF8) = lbl_8027AFE8.v;
        fn_801067C4(PJ_F32(p + 0xF8));
    } else {
        PJ_F32(p + 0xF8) = PPC_FRSP((f64)PJ_F32(p + 0xF8) - lbl_8027B030.v);
        if (PJ_F32(p + 0xF8) < lbl_8027AFEC.v) PJ_F32(p + 0xF8) = lbl_8027AFEC.v;
        fn_801067C4(PJ_F32(p + 0xF8));
    }
}

/* casilla de lbl_80243A50 del proyectil: banco p+0xCC (u8, 0x48 B) e índice p+0x1F4 (s8) */
static u32 pj_cell(u32 p) {
    return GADDR(lbl_80243A50) + PJ_U8(p + 0xCC) * 0x48u + ((u32)(s32)(s8)PJ_U8(p + 0x1F4) << 2);
}

s32 fn_801449BC(void* proj) {
    u32 p = GADDR(proj);
    u32 mdl = PJ_U32(p + 0xD8);
    u32 c = PJ_U32(p + 0xC8);
    s32 r = 0;

    switch (PJ_S32(p + 0xB8)) {
    case 0: {
        u32 a, m, tb, a1, a2, off;
        f32 m44[12], m14[12];
        f32 x, y, z;
        s32 i;

        if ((s8)PJ_U8(p + 0x1F4) == -1) {
            PJ_S32(p + 0xB8) = 0xF1;
            break;
        }
        a2 = 0u - PJ_U32(p + 0xEC);
        a1 = PJ_U32(p + 0xE8) - PJ_U32(c + 0x1B0);
        PSMTXIdentity(m44);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x58, PJ_SIN(tb, a2), PJ_COS(tb, a2));
        PSMTXConcat(m14, m44, m44);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x59, PJ_SIN(tb, a1), PJ_COS(tb, a1));
        PSMTXConcat(m14, m44, m44);
        a = PJ_U32(c + 0x114);
        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(p + 0xE0), PJ_S16(p + 0xE2)));
        /* posición: traslación del hueco + desplazamiento p+0x130..0x138 girado en y por a1; y = p+0x134 + suelo */
        tb = lbl_8027703C.v;
        x = PPC_FADDS(PJ_F32(m + 0xC),
                      PPC_FMADDS(PJ_F32(p + 0x130), PJ_COS(tb, a1), PPC_FMULS(PJ_F32(p + 0x138), PJ_SIN(tb, a1))));
        z = PJ_F32(m + 0x2C);
        y = fn_80062090();
        tb = lbl_8027703C.v;
        y = PPC_FADDS(PJ_F32(p + 0x134), y);
        z = PPC_FADDS(z, PPC_FMADDS(PJ_F32(p + 0x130), -PJ_SIN(tb, a1), PPC_FMULS(PJ_F32(p + 0x138), PJ_COS(tb, a1))));
        PSMTXTrans(m14, x, y, z);
        PSMTXConcat(m14, m44, m44);
        PJ_F32(p + 0x100) = x;
        PJ_F32(p + 0x104) = y;
        PJ_F32(p + 0x108) = z;
        PSMTXCopy(m44, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        /* velocidad: p+0xFC · (sen a1 · sen p+0xEC), p+0xFC · -cos p+0xEC, p+0xFC · (cos a1 · sen p+0xEC) */
        a2 = PJ_U32(p + 0xEC);
        tb = lbl_8027703C.v;
        PJ_F32(p + 0x118) = PPC_FMULS(PJ_F32(p + 0xFC), PPC_FMULS(PJ_SIN(tb, a1), PJ_SIN(tb, a2)));
        tb = lbl_8027703C.v;
        PJ_F32(p + 0x11C) = PPC_FMULS(PJ_F32(p + 0xFC), -PJ_COS(tb, a2));
        tb = lbl_8027703C.v;
        PJ_F32(p + 0x120) = PPC_FMULS(PJ_F32(p + 0xFC), PPC_FMULS(PJ_COS(tb, a1), PJ_SIN(tb, a2)));
        PJ_U32(p + 0xF0) = a1;
        PJ_U32(p + 0xF4) = PJ_U32(p + 0xEC);
        PJ_U32(p + 0x30) = 0u - PJ_U32(p + 0xF0);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        /* luz: la última en uso (lbl_80277418 - 1) con el banco y la posición */
        PJ_S32(p + 0x180) = lbl_80277418.v - 1;
        fn_800E14F0(lbl_80277418.v - 1, PJ_U8(p + 0xCC));
        fn_800E151C(lbl_80277418.v - 1, DP(void, p + 0x100));
        fn_800E1560(lbl_80277418.v);
        /* modelo: +0x0 |= 0x40, el bit 0x2 en todos sus huecos (+0x38 de 0xB4 B en +0x3C) salvo el 0, y animación 0 */
        PJ_U32(mdl + 0x0) |= 0x40;
        for (i = 0, off = 0; i < PJ_S32(mdl + 0x38); i++, off += 0xB4) {
            PJ_U32(PJ_U32(mdl + 0x3C) + off) |= 2;
        }
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) &= ~2u;
        fn_80063EE4(DP(void, mdl), lbl_8027AFEC.v);
        PJ_U32(p + 0x188) = 0;
        break;
    }
    case 0xA:
        fn_80144930(DP(void, p), 0);
        if (PJ_U32(p + 0x188) != 0) {
            fn_8010BE28(DP(void, p));
            PJ_U32(p + 0x188) = 0;
        }
        break;
    case 0xB:
        PJ_S32(pj_cell(p)) = 1;
        fn_80144930(DP(void, p), 0);
        break;
    case 0xC:
        PJ_S32(pj_cell(p)) = -1;
        fn_80144930(DP(void, p), 0);
        break;
    case 0x50:
        PJ_S32(pj_cell(p)) = -1;
        fn_80144930(DP(void, p), 1);
        break;
    case 0xF0:
        PJ_S32(p + 0xB8) = 0xF1;
        /* fall through */
    case 0xF1: {
        s32 n = lbl_80277418.v;

        r = 1;
        if (n != 0) lbl_80277418.v = n - 1;
        PJ_S32(pj_cell(p)) = 0;
        fn_800E143C(PJ_S32(p + 0x180));
        PJ_S32(p + 0xB8) = -1;
        break;
    }
    default:
        break;
    }
    return r;
}
/* RKO (12/10/26 15:02) — T5.61: fn_80141D58 (365 llamadas como stub), desde el asm: proyectil que apunta al rival del dueño
 * (c+0x954, o c+0x40 si no hay) desde su hueco p+0xE0/+0xE2, y pide por mensaje 0x800 (GameState +0x58 = 0x480) el
 * punto que sigue (p+0x13C) y su objeto (p+0x198). */
extern const gf32 lbl_8027AF48;  /* 0.5 */
s32 fn_80042254(gf32* v);                              /* chr_phys.c: ángulo horizontal de un vector */
int TskSendMsg(int msg);                               /* tsk.c */
s32 fn_80141D58(void* proj);

/* evento 0x480 (con p+0x180 = 1): b = c (+0x4 + 1 en +0x54), p+0x180 en +0x60, p+0xD0 en +0x64, objeto p+0x198 en
 * +0x860, el proyectil en +0x864 y 0 en +0x868; mensaje 0x800 a todas las tareas */
static void pj_ev480(u32 p, u32 c, s32 k) {
    u8* g = lbl_8022342C;

    ((gs32*)(g + 0x58))->v = 0x480;
    ((gu32*)(g + 0x54))->v = PJ_U32(c + 0x4) + 1;
    ((gs32*)(g + 0x60))->v = k;
    ((gu32*)(g + 0x64))->v = PJ_U32(p + 0xD0);
    ((gu32*)(g + 0x860))->v = PJ_U32(p + 0x198);
    ((gu32*)(g + 0x864))->v = p;
    ((gu32*)(g + 0x868))->v = 0;
    TskSendMsg(0x800);
}

s32 fn_80141D58(void* proj) {
    u32 p = GADDR(proj);
    u32 c = PJ_U32(p + 0xC8);
    s32 r = 0;

    switch (PJ_S32(p + 0xB8)) {
    case 0: {
        u32 t = PJ_U32(c + 0x954);
        u32 mdl = PJ_U32(p + 0xD8);
        u32 a, m, tb, a2, q;
        s32 ang, k;
        f32 m44[12], m14[12];
        gf32 v[3];
        f32 x, y, z, h, sn, cs;

        if (t == 0) t = PJ_U32(c + 0x40);
        v[0].v = PPC_FSUBS(PJ_F32(c + 0x19C), PJ_F32(t + 0x19C));
        v[1].v = PPC_FSUBS(PJ_F32(c + 0x1A0), PJ_F32(t + 0x1A0));
        v[2].v = PPC_FSUBS(PJ_F32(c + 0x1A4), PJ_F32(t + 0x1A4));
        ang = fn_80042254(v);
        a2 = 0x8000u - PJ_U32(p + 0xEC);
        PSMTXIdentity(m44);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x58, PJ_SIN(tb, a2), PJ_COS(tb, a2));
        PSMTXConcat(m14, m44, m44);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x59, PJ_SIN(tb, ang), PJ_COS(tb, ang));
        PSMTXConcat(m14, m44, m44);
        a = PJ_U32(t + 0x114);
        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(p + 0xE0), PJ_S16(p + 0xE2)));
        x = PJ_F32(m + 0xC);
        z = PJ_F32(m + 0x2C);
        /* hueco + (h/2)·(cos + sen, cos - sen) con h = fn_80108C7C(2), + desplazamiento p+0x130..0x138 girado por ang */
        h = PPC_FMULS(fn_80108C7C(2), lbl_8027AF48.v);
        tb = lbl_8027703C.v;
        sn = PJ_SIN(tb, ang);
        cs = PJ_COS(tb, ang);
        x = PPC_FADDS(x, PPC_FMADDS(h, cs, PPC_FMULS(h, sn)));
        z = PPC_FADDS(z, PPC_FMADDS(h, -sn, PPC_FMULS(h, cs)));
        x = PPC_FADDS(x, PPC_FMADDS(PJ_F32(p + 0x130), cs, PPC_FMULS(PJ_F32(p + 0x138), sn)));
        y = fn_80062090();
        y = PPC_FADDS(PJ_F32(p + 0x134), y);
        tb = lbl_8027703C.v;
        z = PPC_FADDS(z, PPC_FMADDS(PJ_F32(p + 0x130), -PJ_SIN(tb, ang), PPC_FMULS(PJ_F32(p + 0x138), PJ_COS(tb, ang))));
        PSMTXTrans(m14, x, y, z);
        PSMTXConcat(m14, m44, m44);
        PJ_F32(p + 0x100) = x;
        PJ_F32(p + 0x104) = y;
        PJ_F32(p + 0x108) = z;
        PSMTXCopy(m44, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        PJ_U32(p + 0xF0) = 0u - (u32)ang;
        PJ_U32(p + 0xF4) = PJ_U32(p + 0xEC);
        PJ_U32(p + 0x30) = 0u - PJ_U32(p + 0xF0);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        k = PJ_S32(p + 0x180);
        if (k != 0) {
            if (k == 1) {
                pj_ev480(p, c, k);
                PJ_U32(p + 0x13C) = ((gu32*)(lbl_8022342C + 0x860))->v;
                PJ_U32(p + 0x198) = ((gu32*)(lbl_8022342C + 0x864))->v;
            }
            PJ_U32(p + 0x180) = 0;
        }
        q = PJ_U32(p + 0x13C);
        PJ_F32(p + 0x100) = PJ_F32(q + 0x0);
        PJ_F32(p + 0x104) = PJ_F32(q + 0x4);
        PJ_F32(p + 0x108) = PJ_F32(q + 0x8);
        PJ_S32(p + 0xB8) = 0xEE;
        break;
    }
    case 0xA: {
        s32 k = PJ_S32(p + 0x180);
        u32 q;

        if (k != 0) {
            if (k == 1) pj_ev480(p, c, k);
            PJ_U32(p + 0x180) = 0;
        }
        q = PJ_U32(p + 0x13C);
        PJ_F32(p + 0x100) = PJ_F32(q + 0x0);
        PJ_F32(p + 0x104) = PJ_F32(q + 0x4);
        PJ_F32(p + 0x108) = PJ_F32(q + 0x8);
        if (PJ_U32(p + 0x184) != 0) {
            fn_8010BE28(DP(void, p));
            PJ_U32(p + 0x184) = 0;
        }
        break;
    }
    case 0xF:
        PJ_U8(PJ_U32(p + 0x198)) |= 1;
        break;
    case 0xEE:
        if (PJ_U32(PJ_U32(p + 0x198)) & 2) PJ_S32(p + 0xB8) = 0xA;
        break;
    case 0xEF: {
        s32 n = (s32)(PJ_U32(p + 0xC0) - 1);

        PJ_S32(p + 0xC0) = n;
        if (n <= 0) PJ_U32(p + 0xB8) = PJ_U32(p + 0xBC);
        break;
    }
    case 0xF0:
        PJ_S32(p + 0xB8) = 0xF1;
        /* fall through */
    case 0xF1:
        PJ_S32(p + 0xB8) = -1;
        r = 1;
        break;
    default:
        break;
    }
    return r;
}
/* RKO (12/10/26 15:13) — T5.61: fn_8013815C (6660 llamadas), fn_801399D8 (191) y fn_801421C8 (1172), desde el asm: tres tipos
 * de lbl_80213490 que empezó a alcanzar la ejecución larga en cuanto los de arriba tuvieron C. */
extern const gf32 lbl_8027AD98;  /* 1.0 */
extern const gf32 lbl_8027AD9C;  /* 0.0 */
extern const gf32 lbl_8027ADA0;  /* -0.5236 */
extern const gf32 lbl_8027ADA4;  /* 0.5236 */
extern const gf32 lbl_8027ADA8;  /* 0.5 */
extern const gf32 lbl_8027ADAC;  /* 7.0 */
extern const gf32 lbl_8027ADB0;  /* 2π/65536 */
extern const gf32 lbl_8027ADB4;  /* π/2 */
extern const gf32 lbl_8027ADB8;  /* 0.25 */
extern const gf32 lbl_8027ADBC;  /* 65536.0 */
extern const gf32 lbl_8027ADC0;  /* 65536/360 */
extern const gf32 lbl_8027ADC4;  /* -0.05 */
extern const gf32 lbl_8027AE08;  /* 0.0 */
s32 fn_8004F234(s32 x);                                /* code_8004cfac.c */
u8* fn_8004F550(u8* c);                                /* code_8004cfac.c */
void psKillFamily(s32 id, s32 link);                   /* particle.c */
s32 fn_8013815C(void* proj);
s32 fn_801399D8(void* proj);
s32 fn_801421C8(void* proj);

/* matriz del hueco w+0x1C/+0x1E del dueño girada 90° en z (las entradas 0x1000 y 0x2000 de la tabla de senos), al JObj
 * del modelo, y la posición w+0x3C..0x44 = traslación del hueco; devuelve la matriz del hueco */
static u32 pj_slot_rotz(u32 w, s32 first) {
    u32 c = PJ_U32(w + 0x4);
    u32 mdl = PJ_U32(w + 0x14);
    u32 a = PJ_U32(c + 0x114);
    u32 m, tb;
    f32 m11c[12], mec[12];

    m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(w + 0x1C), PJ_S16(w + 0x1E)));
    PSMTXCopy(DP(f32, m), m11c);
    tb = lbl_8027703C.v;
    PSMTXRotTrig(mec, 0x5A, PJ_F32(tb + 0x4000), PJ_F32(tb + 0x8000));
    PSMTXConcat(mec, m11c, m11c);
    if (first) {
        PJ_F32(w + 0x3C) = PJ_F32(m + 0xC);
        PJ_F32(w + 0x40) = PJ_F32(m + 0x1C);
        PJ_F32(w + 0x44) = PJ_F32(m + 0x2C);
        PSMTXCopy(m11c, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
    } else {
        PSMTXCopy(m11c, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_F32(w + 0x3C) = PJ_F32(m + 0xC);
        PJ_F32(w + 0x40) = PJ_F32(m + 0x1C);
        PJ_F32(w + 0x44) = PJ_F32(m + 0x2C);
    }
    return m;
}

/* punto 0 del modelo de la colisión (p+0x58): (z, z, z) por la matriz m */
static void pj_colpt(u32 p, u32 m, f32 z) {
    u32 s = PJ_U32(PJ_U32(p + 0x58) + 0x3C);

    PJ_F32(s + 0x20) = z;
    PJ_F32(s + 0x24) = z;
    PJ_F32(s + 0x28) = z;
    PJ_F32(s + 0x30) = PJ_F32(s + 0x20);
    PJ_F32(s + 0x34) = PJ_F32(s + 0x24);
    PJ_F32(s + 0x38) = PJ_F32(s + 0x28);
    PSMTXMultVec(DP(f32, m), DP(void, s + 0x30), DP(void, s + 0x30));
}

/* tipo de lbl_80213490: proyectil que nace girado 90° en el hueco (0), sale en la dirección del dueño (1), lo sigue
 * (0xA), gira (0xF), rebota (0x28/0x29, como fn_801440E8 con otros valores) y se apaga (0x3C). 0 y 1 no cambian el
 * estado (lo cambia quien lo lanza). */
s32 fn_8013815C(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 r = 0;

    switch (PJ_S32(p + 0xB8)) {
    case 0: {
        u32 mdl = PJ_U32(w + 0x14);
        u32 m = pj_slot_rotz(w, 1);

        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        fn_8010C47C(DP(void, w), lbl_8027AD98.v, 1);
        pj_colpt(p, m, lbl_8027AD9C.v);
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x38) = lbl_8027AD9C.v;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0xE8) = lbl_8027AD9C.v;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x1A4) = lbl_8027AD9C.v;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x254) = lbl_8027AD9C.v;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0xB4) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x168) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x21C) |= 4;
        break;
    }
    case 1: {
        u32 c = PJ_U32(w + 0x4);
        u32 mdl = PJ_U32(w + 0x14);
        u32 a = PJ_U32(c + 0x114);
        u32 m, tb, a1, a2;
        f32 mbc[12], m8c[12];
        f32 x, y, z;

        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(w + 0x1C), PJ_S16(w + 0x1E)));
        PSMTXIdentity(mbc);
        a2 = 0x4000u - PJ_U32(w + 0x28);
        tb = lbl_8027703C.v;
        a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        PSMTXRotTrig(m8c, 0x58, PJ_SIN(tb, a2), PJ_COS(tb, a2));
        PSMTXConcat(m8c, mbc, mbc);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m8c, 0x59, PJ_SIN(tb, a1), PJ_COS(tb, a1));
        PSMTXConcat(m8c, mbc, mbc);
        a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        tb = lbl_8027703C.v;
        x = PPC_FADDS(PJ_F32(m + 0xC),
                      PPC_FMADDS(PJ_F32(w + 0x6C), PJ_COS(tb, a1), PPC_FMULS(PJ_F32(w + 0x74), PJ_SIN(tb, a1))));
        y = PPC_FADDS(PJ_F32(m + 0x1C), PJ_F32(w + 0x70));
        z = PPC_FADDS(PJ_F32(m + 0x2C),
                      PPC_FMADDS(PJ_F32(w + 0x6C), -PJ_SIN(tb, a1), PPC_FMULS(PJ_F32(w + 0x74), PJ_COS(tb, a1))));
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXCopy(mbc, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        a2 = PJ_U32(w + 0x28);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x54) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_SIN(tb, a1)), PJ_SIN(tb, a2));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x58) = PPC_FMULS(PJ_F32(w + 0x38), -PJ_COS(tb, a2));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x5C) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_COS(tb, a1)), PJ_SIN(tb, a2));
        PJ_U32(w + 0x2C) = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        PJ_U32(w + 0x30) = PJ_U32(w + 0x28);
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        /* giro en z ±30° según el lado del dueño (bit 0x4 del +0x0 de su +0x114) */
        if (PJ_U32(PJ_U32(c + 0x114) + 0x0) & 4) {
            PJ_F32(w + 0x64) = lbl_8027ADA0.v;
            PJ_F32(PJ_U32(mdl + 0x3C) + 0x1A4) = lbl_8027ADA4.v;
        } else {
            PJ_F32(w + 0x64) = lbl_8027ADA4.v;
            PJ_F32(PJ_U32(mdl + 0x3C) + 0x1A4) = lbl_8027ADA4.v;
        }
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x168) |= 4;
        break;
    }
    case 0xA:
        pj_slot_rotz(w, 0);
        break;
    case 0xF: {
        u32 j = PJ_U32(PJ_U32(w + 0x14) + 0x3C);

        PJ_F32(j + 0x254) = PPC_FADDS(PJ_F32(j + 0x254), PJ_F32(w + 0x64));
        PJ_U32(PJ_U32(PJ_U32(w + 0x14) + 0x3C) + 0x21C) |= 4;
        fn_8010C448(DP(void, w));
        break;
    }
    case 0x28: {
        u32 mdl = PJ_U32(w + 0x14);
        f32 sp, k, f;
        s32 d, n;
        u32 tb, a;

        if (PJ_U32(p + 0x10) & 0x1000) {
            fn_8010BF54(DP(void, p), 0);
            sound_queue_add(0x300, 0x20E, 0x7F00, 0, 0);
            sp = PJ_F32(w + 0x38);
        } else {
            sp = PPC_FMULS(lbl_8027ADA8.v, PJ_F32(w + 0x38));
        }
        PJ_F32(w + 0x84) = lbl_8027AD9C.v;
        PJ_F32(w + 0x88) = lbl_8027AD9C.v;
        PJ_F32(w + 0x8C) = lbl_8027AD9C.v;
        PJ_F32(w + 0x90) = PPC_FMULS(lbl_8027ADAC.v, sp);
        d = (s32)((HSD_Rand() << 14) & 0x3FFFC000u) / 0x10000 - 0x2000;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x38) = PPC_FMULS(lbl_8027ADB0.v, PJ_I2F(d));
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x1A4) = lbl_8027ADB4.v;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x168) |= 4;
        PJ_U32(w + 0x2C) = PJ_U32(w + 0x2C) + (u32)d;
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        k = PPC_FMULS(lbl_8027ADB8.v, PJ_I2F(HSD_Rand()));
        a = PJ_U32(w + 0x2C);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x54) = PPC_FMULS(sp, PJ_SIN(tb, a));
        f = PPC_FDIVS(k, lbl_8027ADBC.v);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x5C) = PPC_FMULS(sp, PJ_COS(tb, a));
        f = PPC_FADDS(lbl_8027ADB8.v, f);
        PJ_F32(w + 0x54) = PPC_FMULS(PJ_F32(w + 0x54), f);
        PJ_F32(w + 0x5C) = PPC_FMULS(PJ_F32(w + 0x5C), f);
        PJ_F32(w + 0x54) = -PJ_F32(w + 0x54);
        PJ_F32(w + 0x5C) = -PJ_F32(w + 0x5C);
        /* giro por frame: -(5 + azar(0..9)) grados → fctiwz(·65536/360) · 2π/65536 */
        n = (s32)((HSD_Rand() & 0xFFFFu) * 0xAu) / 0x10000;
        PJ_F32(w + 0x64) = PPC_FMULS(lbl_8027ADB0.v,
                                     PJ_I2F(PPC_FCTIWZ(PPC_FMULS(lbl_8027ADC0.v, PJ_I2F(-(n + 5))))));
        PJ_S32(p + 0xB8) = 0x29;
    }
    /* fall through */
    case 0x29: {
        u32 mdl = PJ_U32(w + 0x14);
        u32 j;

        fn_8010C084(DP(void, w));
        j = PJ_U32(mdl + 0x3C);
        PJ_F32(j + 0x254) = PPC_FADDS(PJ_F32(j + 0x254), PJ_F32(w + 0x64));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x21C) |= 4;
        fn_80107314(DP(u8, p));
        fn_801080FC(4, lbl_8027AD9C.v, 1);
        fn_801080FC(5, lbl_8027AD9C.v, 1);
        fn_801080FC(6, lbl_8027AD9C.v, 1);
        fn_801080FC(7, lbl_8027AD9C.v, 1);
        break;
    }
    case 0x3C:
        fn_8010C47C(DP(void, w), lbl_8027ADC4.v, 1);
        break;
    case 0xEF: {
        s32 n = (s32)(PJ_U32(p + 0xC0) - 1);

        PJ_S32(p + 0xC0) = n;
        if (n <= 0) PJ_U32(p + 0xB8) = PJ_U32(p + 0xBC);
        break;
    }
    case 0xF0:
        PJ_S32(p + 0xB8) = 0xF1;
        /* fall through */
    case 0xF1:
        PJ_S32(p + 0xB8) = -1;
        r = 1;
        break;
    default:
        break;
    }
    return r;
}

/* ¿hay un «modo especial» (fn_8004F234(0)) y ya no lo tiene el dueño del dueño (fn_8004F550)? → matar la familia del
 * generador w+0x94 (+0x1C u16, +0x19 u8) y fin (0xF0) */
static void pj_special_end(u32 p, u32 w) {
    u32 g;

    if (fn_8004F234(0) == 0) return;
    if (fn_8004F234((s32)GADDR(fn_8004F550(DP(u8, PJ_U32(w + 0x4))))) != 0) return;
    g = PJ_U32(w + 0x94);
    psKillFamily(PJ_U16(g + 0x1C), PJ_U8(g + 0x19));
    PJ_S32(p + 0xB8) = 0xF0;
}

/* tipo de lbl_80213490: proyectil pegado al hueco (0, como fn_80141A28 sin generador); 0xF: un generador (id 0 con
 * p+0x180 = 1, 2 con 2 y 3 con lo demás) en el hueco 0xA8 del modelo, sonido 0x223 y a esperar (0xEE) a que acabe el
 * «modo especial» */
s32 fn_801399D8(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 r = 0;

    switch (PJ_S32(p + 0xB8)) {
    case 0: {
        u32 c = PJ_U32(w + 0x4);
        u32 mdl = PJ_U32(w + 0x14);
        u32 a, m, tb, a1, a2;
        f32 m44[12], m14[12];
        f32 x, y, z;

        a = PJ_U32(c + 0x114);
        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(w + 0x1C), PJ_S16(w + 0x1E)));
        PSMTXIdentity(m44);
        a2 = 0x4000u - PJ_U32(w + 0x28);
        tb = lbl_8027703C.v;
        a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        PSMTXRotTrig(m14, 0x58, PJ_SIN(tb, a2), PJ_COS(tb, a2));
        PSMTXConcat(m14, m44, m44);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x59, PJ_SIN(tb, a1), PJ_COS(tb, a1));
        PSMTXConcat(m14, m44, m44);
        a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        tb = lbl_8027703C.v;
        x = PPC_FADDS(PJ_F32(m + 0xC),
                      PPC_FMADDS(PJ_F32(w + 0x6C), PJ_COS(tb, a1), PPC_FMULS(PJ_F32(w + 0x74), PJ_SIN(tb, a1))));
        y = PPC_FADDS(PJ_F32(m + 0x1C), PJ_F32(w + 0x70));
        z = PPC_FADDS(PJ_F32(m + 0x2C),
                      PPC_FMADDS(PJ_F32(w + 0x6C), -PJ_SIN(tb, a1), PPC_FMULS(PJ_F32(w + 0x74), PJ_COS(tb, a1))));
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXCopy(m44, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        a2 = PJ_U32(w + 0x28);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x54) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_SIN(tb, a1)), PJ_SIN(tb, a2));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x58) = PPC_FMULS(PJ_F32(w + 0x38), -PJ_COS(tb, a2));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x5C) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_COS(tb, a1)), PJ_SIN(tb, a2));
        PJ_U32(w + 0x2C) = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        PJ_U32(w + 0x30) = PJ_U32(w + 0x28);
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        pj_colpt(p, m, lbl_8027AE08.v);
        break;
    }
    case 0xA:
        fn_8010C448(DP(void, w));
        break;
    case 0xF: {
        s32 k = PJ_S32(p + 0x180);
        u32 c = PJ_U32(w + 0x4);
        s32 id;
        void* g;

        if (k == 1) {
            id = 0;
        } else if (k == 2) {
            id = 2;
        } else {
            id = 3;
        }
        g = psCreateGeneratorID(PJ_S32(c + 0x978), (s32)PJ_U8(w + 0x8) + 4, id);
        if (g != NULL) {
            u32 srt = GADDR(psAddGeneratorAppSRT(g, 1));
            u32 j = PJ_U32(PJ_U32(PJ_U32(w + 0x14) + 0x3C) + 0xA8);

            PJ_F32(srt + 0x8) = PJ_F32(j + 0x50);
            PJ_F32(srt + 0xC) = PJ_F32(j + 0x60);
            PJ_F32(srt + 0x10) = PJ_F32(j + 0x70);
            PJ_U32(w + 0x94) = GADDR(g);
            PJ_U32(w + 0x9C) = srt;
        }
        sound_queue_add(0x300, 0x223, 0x7F00, 0, 0);
        PJ_S32(p + 0xB8) = 0xEE;
        pj_special_end(p, w);
        break;
    }
    case 0x28:
    case 0x32:
    case 0x3C:
        break;
    case 0xEE:
        pj_special_end(p, w);
        break;
    case 0xEF: {
        s32 n = (s32)(PJ_U32(p + 0xC0) - 1);

        PJ_S32(p + 0xC0) = n;
        if (n <= 0) PJ_U32(p + 0xB8) = PJ_U32(p + 0xBC);
        break;
    }
    case 0xF0:
        PJ_S32(p + 0xB8) = 0xF1;
        /* fall through */
    case 0xF1:
        PJ_S32(p + 0xB8) = -1;
        r = 1;
        break;
    default:
        break;
    }
    return r;
}

/* tipo de lbl_80213490: como fn_80141D58, pero apunta en la dirección del dueño (p+0xE8 - +0x1B0), sin el medio
 * fn_80108C7C(2), con la y del suelo sin más, y el 0xF marca la palabra (no el byte) del objeto p+0x198 */
s32 fn_801421C8(void* proj) {
    u32 p = GADDR(proj);
    u32 c = PJ_U32(p + 0xC8);
    s32 r = 0;

    switch (PJ_S32(p + 0xB8)) {
    case 0: {
        u32 a2 = 0x4000u - PJ_U32(p + 0xEC);
        u32 mdl = PJ_U32(p + 0xD8);
        u32 a1 = PJ_U32(p + 0xE8) - PJ_U32(c + 0x1B0);
        u32 a, m, tb, q;
        s32 k;
        f32 m44[12], m14[12];
        f32 x, y, z;

        PSMTXIdentity(m44);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x58, PJ_SIN(tb, a2), PJ_COS(tb, a2));
        PSMTXConcat(m14, m44, m44);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x59, PJ_SIN(tb, a1), PJ_COS(tb, a1));
        PSMTXConcat(m14, m44, m44);
        a = PJ_U32(c + 0x114);
        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(p + 0xE0), PJ_S16(p + 0xE2)));
        tb = lbl_8027703C.v;
        x = PPC_FADDS(PJ_F32(m + 0xC),
                      PPC_FMADDS(PJ_F32(p + 0x130), PJ_COS(tb, a1), PPC_FMULS(PJ_F32(p + 0x138), PJ_SIN(tb, a1))));
        z = PJ_F32(m + 0x2C);
        y = fn_80062090();
        tb = lbl_8027703C.v;
        z = PPC_FADDS(z, PPC_FMADDS(PJ_F32(p + 0x130), -PJ_SIN(tb, a1), PPC_FMULS(PJ_F32(p + 0x138), PJ_COS(tb, a1))));
        PSMTXTrans(m14, x, y, z);
        PSMTXConcat(m14, m44, m44);
        PJ_F32(p + 0x100) = x;
        PJ_F32(p + 0x104) = y;
        PJ_F32(p + 0x108) = z;
        PSMTXCopy(m44, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        PJ_U32(p + 0xF0) = PJ_U32(p + 0xE8) - PJ_U32(c + 0x1B0);
        PJ_U32(p + 0xF4) = PJ_U32(p + 0xEC);
        PJ_U32(p + 0x30) = 0u - PJ_U32(p + 0xF0);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        pj_colpt(p, m, lbl_8027AF30.v);
        k = PJ_S32(p + 0x180);
        if (k != 0) {
            if (k == 1) {
                pj_ev480(p, c, k);
                PJ_U32(p + 0x13C) = ((gu32*)(lbl_8022342C + 0x860))->v;
                PJ_U32(p + 0x198) = ((gu32*)(lbl_8022342C + 0x864))->v;
            }
            PJ_U32(p + 0x180) = 0;
        }
        q = PJ_U32(p + 0x13C);
        PJ_F32(p + 0x100) = PJ_F32(q + 0x0);
        PJ_F32(p + 0x104) = PJ_F32(q + 0x4);
        PJ_F32(p + 0x108) = PJ_F32(q + 0x8);
        PJ_S32(p + 0xB8) = 0xEE;
        break;
    }
    case 0xA: {
        s32 k = PJ_S32(p + 0x180);
        u32 q;

        if (k != 0) {
            if (k == 1) pj_ev480(p, c, k);
            PJ_U32(p + 0x180) = 0;
        }
        q = PJ_U32(p + 0x13C);
        PJ_F32(p + 0x100) = PJ_F32(q + 0x0);
        PJ_F32(p + 0x104) = PJ_F32(q + 0x4);
        PJ_F32(p + 0x108) = PJ_F32(q + 0x8);
        if (PJ_U32(p + 0x184) != 0) {
            fn_8010BE28(DP(void, p));
            PJ_U32(p + 0x184) = 0;
        }
        break;
    }
    case 0xF:
        PJ_U32(PJ_U32(p + 0x198)) |= 1;
        break;
    case 0xEE:
        if (PJ_U32(PJ_U32(p + 0x198)) & 2) PJ_S32(p + 0xB8) = 0xA;
        break;
    case 0xEF: {
        s32 n = (s32)(PJ_U32(p + 0xC0) - 1);

        PJ_S32(p + 0xC0) = n;
        if (n <= 0) PJ_U32(p + 0xB8) = PJ_U32(p + 0xBC);
        break;
    }
    case 0xF0:
        PJ_S32(p + 0xB8) = 0xF1;
        /* fall through */
    case 0xF1:
        PJ_S32(p + 0xB8) = -1;
        r = 1;
        break;
    default:
        break;
    }
    return r;
}
/* RKO (12/10/26 15:21) — T5.61: fn_80134818 (5560 llamadas), fn_80134CC0 (1610), fn_80135000 (1270), fn_801353B0 (1076) y
 * fn_8013FA28 (1072), desde el asm: más tipos de lbl_80213490 que alcanzó la ejecución larga con los de arriba ya en C.
 * fn_801062B0 (code_80103550.c) sigue sin C del port. */
extern const gf32 lbl_8027ACF8;  /* 2π/65536 */
extern const gf32 lbl_8027ACFC;  /* 0.0 */
extern const gf32 lbl_8027AD00;  /* 1.0 */
extern const gf32 lbl_8027AD18;  /* 0.4 */
extern const gf32 lbl_8027AD1C;  /* -0.1 */
extern const gf32 lbl_8027AD20;  /* -0.05 */
extern const gf32 lbl_8027AD24;  /* 0.5 */
void fn_801062B0(void* w);                             /* code_80103550.c (sin C del port) */
s32 fn_80134818(void* proj);
s32 fn_80134CC0(void* proj);
s32 fn_80135000(void* proj);
s32 fn_801353B0(void* proj);
s32 fn_8013FA28(void* proj);

/* modelo: +0x0 |= 0x40, el bit 0x2 en todos sus huecos (+0x38 de 0xB4 B en +0x3C) salvo el 0, y animación en f */
static void pj_mdl_anim0(u32 mdl, f32 f) {
    u32 off;
    s32 i;

    PJ_U32(mdl + 0x0) |= 0x40;
    for (i = 0, off = 0; i < PJ_S32(mdl + 0x38); i++, off += 0xB4) {
        PJ_U32(PJ_U32(mdl + 0x3C) + off) |= 2;
    }
    PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) &= ~2u;
    fn_80063EE4(DP(void, mdl), f);
}

/* caso 0 común de fn_80134CC0 y fn_801353B0: matriz con giros X (0x4000 - w+0x28) e Y (w+0x24 - +0x1B0), sin
 * traslación; posición = hueco + desplazamiento girado en x/z y la y del suelo; sin velocidad */
static void pj_case0_ground(u32 p, u32 w) {
    u32 c = PJ_U32(w + 0x4);
    u32 mdl = PJ_U32(w + 0x14);
    u32 a = PJ_U32(c + 0x114);
    u32 m, tb, a1, a2;
    f32 m44[12], m14[12];
    f32 x, y, z;

    m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(w + 0x1C), PJ_S16(w + 0x1E)));
    PSMTXIdentity(m44);
    a2 = 0x4000u - PJ_U32(w + 0x28);
    tb = lbl_8027703C.v;
    a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
    PSMTXRotTrig(m14, 0x58, PJ_SIN(tb, a2), PJ_COS(tb, a2));
    PSMTXConcat(m14, m44, m44);
    tb = lbl_8027703C.v;
    PSMTXRotTrig(m14, 0x59, PJ_SIN(tb, a1), PJ_COS(tb, a1));
    PSMTXConcat(m14, m44, m44);
    a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
    tb = lbl_8027703C.v;
    x = PPC_FADDS(PJ_F32(m + 0xC),
                  PPC_FMADDS(PJ_F32(w + 0x6C), PJ_COS(tb, a1), PPC_FMULS(PJ_F32(w + 0x74), PJ_SIN(tb, a1))));
    z = PJ_F32(m + 0x2C);
    y = fn_80062090();
    tb = lbl_8027703C.v;
    z = PPC_FADDS(z, PPC_FMADDS(PJ_F32(w + 0x6C), -PJ_SIN(tb, a1), PPC_FMULS(PJ_F32(w + 0x74), PJ_COS(tb, a1))));
    PJ_F32(w + 0x3C) = x;
    PJ_F32(w + 0x40) = y;
    PJ_F32(w + 0x44) = z;
    PSMTXCopy(m44, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
    PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
    PJ_U32(w + 0x2C) = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
    PJ_U32(w + 0x30) = PJ_U32(w + 0x28);
    PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
    PJ_U32(p + 0x34) = 0;
    PJ_U32(p + 0x38) = 0;
    fn_8010C47C(DP(void, w), lbl_8027AD00.v, 0);
    pj_colpt(p, m, lbl_8027ACFC.v);
    pj_mdl_anim0(mdl, lbl_8027ACFC.v);
}

/* fin común: 0xEF espera p+0xC0 frames y salta a p+0xBC; 0xF0/0xF1 → -1 y 1 */
static s32 pj_tail(u32 p, s32 st) {
    if (st == 0xEF) {
        s32 n = (s32)(PJ_U32(p + 0xC0) - 1);

        PJ_S32(p + 0xC0) = n;
        if (n <= 0) PJ_U32(p + 0xB8) = PJ_U32(p + 0xBC);
        return 0;
    }
    if (st == 0xF0) PJ_S32(p + 0xB8) = 0xF1;
    PJ_S32(p + 0xB8) = -1;
    return 1;
}

/* tipo de lbl_80213490: proyectil pegado al hueco con velocidad (0, como fn_801399D8) y animación del modelo; 0xF: un
 * generador (id 0) en el hueco 0x42C del modelo con escala 0.4·w+0x34 y giros K·(w+0x30 - 0x4000), K·w+0x2C, y sigue
 * como 0xA; 0x14: frena */
s32 fn_80134818(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 st = PJ_S32(p + 0xB8);

    switch (st) {
    case 0: {
        u32 c = PJ_U32(w + 0x4);
        u32 mdl = PJ_U32(w + 0x14);
        u32 a, m, tb, a1, a2;
        f32 m50[12], m20[12];
        f32 x, y, z;

        a = PJ_U32(c + 0x114);
        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(w + 0x1C), PJ_S16(w + 0x1E)));
        PSMTXIdentity(m50);
        a2 = 0x4000u - PJ_U32(w + 0x28);
        tb = lbl_8027703C.v;
        a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        PSMTXRotTrig(m20, 0x58, PJ_SIN(tb, a2), PJ_COS(tb, a2));
        PSMTXConcat(m20, m50, m50);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m20, 0x59, PJ_SIN(tb, a1), PJ_COS(tb, a1));
        PSMTXConcat(m20, m50, m50);
        a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        tb = lbl_8027703C.v;
        x = PPC_FADDS(PJ_F32(m + 0xC),
                      PPC_FMADDS(PJ_F32(w + 0x6C), PJ_COS(tb, a1), PPC_FMULS(PJ_F32(w + 0x74), PJ_SIN(tb, a1))));
        y = PPC_FADDS(PJ_F32(m + 0x1C), PJ_F32(w + 0x70));
        z = PPC_FADDS(PJ_F32(m + 0x2C),
                      PPC_FMADDS(PJ_F32(w + 0x6C), -PJ_SIN(tb, a1), PPC_FMULS(PJ_F32(w + 0x74), PJ_COS(tb, a1))));
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXCopy(m50, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        a2 = PJ_U32(w + 0x28);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x54) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_SIN(tb, a1)), PJ_SIN(tb, a2));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x58) = PPC_FMULS(PJ_F32(w + 0x38), -PJ_COS(tb, a2));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x5C) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_COS(tb, a1)), PJ_SIN(tb, a2));
        PJ_U32(w + 0x2C) = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        PJ_U32(w + 0x30) = PJ_U32(w + 0x28);
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        fn_8010C47C(DP(void, w), lbl_8027AD00.v, 0);
        pj_colpt(p, m, lbl_8027ACFC.v);
        pj_mdl_anim0(mdl, lbl_8027ACFC.v);
        return 0;
    }
    case 0xF: {
        u32 c = PJ_U32(w + 0x4);
        void* g = psCreateGeneratorID(PJ_S32(c + 0x978), (s32)PJ_U8(w + 0x8) + 4, 0);

        if (g != NULL) {
            u32 srt = GADDR(psAddGeneratorAppSRT(g, 1));
            f32 sc = PPC_FMULS(lbl_8027AD18.v, PJ_F32(w + 0x34));
            u32 j;

            PJ_F32(srt + 0x24) = sc;
            PJ_F32(srt + 0x28) = sc;
            PJ_F32(srt + 0x2C) = sc;
            PJ_F32(srt + 0x14) = PPC_FMULS(lbl_8027ACF8.v, PJ_I2F(PJ_U32(w + 0x30) - 0x4000u));
            PJ_F32(srt + 0x18) = PPC_FMULS(lbl_8027ACF8.v, PJ_I2F(PJ_U32(w + 0x2C)));
            PJ_F32(srt + 0x1C) = lbl_8027ACFC.v;
            j = PJ_U32(PJ_U32(PJ_U32(w + 0x14) + 0x3C) + 0x42C);
            PJ_F32(srt + 0x8) = PJ_F32(j + 0x50);
            PJ_F32(srt + 0xC) = PJ_F32(j + 0x60);
            PJ_F32(srt + 0x10) = PJ_F32(j + 0x70);
            PJ_U32(w + 0x94) = GADDR(g);
            PJ_U32(w + 0x9C) = srt;
        }
        PJ_S32(p + 0xB8) = 0xA;
        fn_8010C448(DP(void, w));
        return 0;
    }
    case 0xA:
        fn_8010C448(DP(void, w));
        return 0;
    case 0x14:
        fn_8010C47C(DP(void, w), lbl_8027AD1C.v, 0);
        return 0;
    case 0xEF:
    case 0xF0:
    case 0xF1:
        return pj_tail(p, st);
    default:
        return 0;
    }
}

/* tipo de lbl_80213490: pegado al hueco sobre el suelo (0) con animación; 0xF: frena */
s32 fn_80134CC0(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 st = PJ_S32(p + 0xB8);

    switch (st) {
    case 0:
        pj_case0_ground(p, w);
        return 0;
    case 0xF:
        fn_8010C47C(DP(void, w), lbl_8027AD20.v, 0);
        return 0;
    case 0xEF:
    case 0xF0:
    case 0xF1:
        return pj_tail(p, st);
    default:
        return 0;
    }
}

/* tipo de lbl_80213490: hacia el rival (c+0x40) desde su hueco w+0x1C, como el 0 de fn_80141D58 sin la traslación de la
 * matriz ni el evento 0x480, con animación; 0x14: solo la animación; 0xA: fn_801062B0 */
s32 fn_80135000(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 st = PJ_S32(p + 0xB8);

    switch (st) {
    case 0: {
        u32 c = PJ_U32(w + 0x4);
        u32 mdl = PJ_U32(w + 0x14);
        u32 t = PJ_U32(c + 0x40);
        u32 a, m, tb, a2;
        s32 ang;
        f32 m44[12], m14[12];
        gf32 v[3];
        f32 x, y, z, h, sn, cs;

        v[0].v = PPC_FSUBS(PJ_F32(c + 0x19C), PJ_F32(t + 0x19C));
        v[1].v = PPC_FSUBS(PJ_F32(c + 0x1A0), PJ_F32(t + 0x1A0));
        v[2].v = PPC_FSUBS(PJ_F32(c + 0x1A4), PJ_F32(t + 0x1A4));
        ang = fn_80042254(v);
        a2 = 0x4000u - PJ_U32(w + 0x28);
        PSMTXIdentity(m44);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x58, PJ_SIN(tb, a2), PJ_COS(tb, a2));
        PSMTXConcat(m14, m44, m44);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x59, PJ_SIN(tb, ang), PJ_COS(tb, ang));
        PSMTXConcat(m14, m44, m44);
        h = PPC_FMULS(fn_80108C7C(2), lbl_8027AD24.v);
        a = PJ_U32(t + 0x114);
        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(w + 0x1C), PJ_S16(w + 0x1E)));
        x = PJ_F32(m + 0xC);
        z = PJ_F32(m + 0x2C);
        tb = lbl_8027703C.v;
        sn = PJ_SIN(tb, ang);
        cs = PJ_COS(tb, ang);
        x = PPC_FADDS(x, PPC_FMADDS(h, cs, PPC_FMULS(h, sn)));
        z = PPC_FADDS(z, PPC_FMADDS(h, -sn, PPC_FMULS(h, cs)));
        x = PPC_FADDS(x, PPC_FMADDS(PJ_F32(w + 0x6C), cs, PPC_FMULS(PJ_F32(w + 0x74), sn)));
        y = fn_80062090();
        tb = lbl_8027703C.v;
        z = PPC_FADDS(z, PPC_FMADDS(PJ_F32(w + 0x6C), -PJ_SIN(tb, ang), PPC_FMULS(PJ_F32(w + 0x74), PJ_COS(tb, ang))));
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXCopy(m44, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        PJ_U32(w + 0x2C) = 0u - (u32)ang;
        PJ_U32(w + 0x30) = PJ_U32(w + 0x28);
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        fn_8010C47C(DP(void, w), lbl_8027AD00.v, 0);
        pj_mdl_anim0(mdl, lbl_8027ACFC.v);
        return 0;
    }
    case 0x14:
        pj_mdl_anim0(PJ_U32(w + 0x14), lbl_8027ACFC.v);
        return 0;
    case 0xA:
        fn_801062B0(DP(void, w));
        return 0;
    case 0xEF:
    case 0xF0:
    case 0xF1:
        return pj_tail(p, st);
    default:
        return 0;
    }
}

/* tipo de lbl_80213490: como fn_80134CC0 (0 sobre el suelo), con fn_801062B0 en 0xA y sin el 0xF */
s32 fn_801353B0(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 st = PJ_S32(p + 0xB8);

    switch (st) {
    case 0:
        pj_case0_ground(p, w);
        return 0;
    case 0xA:
        fn_801062B0(DP(void, w));
        return 0;
    case 0xEF:
    case 0xF0:
    case 0xF1:
        return pj_tail(p, st);
    default:
        return 0;
    }
}

/* tipo de lbl_80213490: como fn_80134818 en 0 pero con un giro en z al azar (±(azar·0x8000/0x10000), signo con otro
 * azar) antes de X e Y, con la traslación en la matriz y sin el fn_8010C47C; 0xA: fn_801062B0 */
s32 fn_8013FA28(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 st = PJ_S32(p + 0xB8);

    switch (st) {
    case 0: {
        u32 c = PJ_U32(w + 0x4);
        u32 mdl = PJ_U32(w + 0x14);
        u32 a, m, tb, a1, a2;
        s32 zr;
        f32 m44[12], m14[12];
        f32 x, y, z;

        a = PJ_U32(c + 0x114);
        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(w + 0x1C), PJ_S16(w + 0x1E)));
        PSMTXIdentity(m44);
        a2 = 0x4000u - PJ_U32(w + 0x28);
        a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        if ((s32)((HSD_Rand() << 1) & 0x1FFFEu) / 0x10000 != 0) {
            zr = -((s32)((HSD_Rand() << 15) & 0x7FFF8000u) / 0x10000);
        } else {
            zr = (s32)((HSD_Rand() << 15) & 0x7FFF8000u) / 0x10000;
        }
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x5A, PJ_SIN(tb, zr), PJ_COS(tb, zr));
        PSMTXConcat(m14, m44, m44);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x58, PJ_SIN(tb, a2), PJ_COS(tb, a2));
        PSMTXConcat(m14, m44, m44);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x59, PJ_SIN(tb, a1), PJ_COS(tb, a1));
        PSMTXConcat(m14, m44, m44);
        a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        tb = lbl_8027703C.v;
        y = PPC_FADDS(PJ_F32(m + 0x1C), PJ_F32(w + 0x70));
        x = PPC_FADDS(PJ_F32(m + 0xC),
                      PPC_FMADDS(PJ_F32(w + 0x6C), PJ_COS(tb, a1), PPC_FMULS(PJ_F32(w + 0x74), PJ_SIN(tb, a1))));
        z = PPC_FADDS(PJ_F32(m + 0x2C),
                      PPC_FMADDS(PJ_F32(w + 0x6C), -PJ_SIN(tb, a1), PPC_FMULS(PJ_F32(w + 0x74), PJ_COS(tb, a1))));
        PSMTXTrans(m14, x, y, z);
        PSMTXConcat(m14, m44, m44);
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXCopy(m44, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        a2 = PJ_U32(w + 0x28);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x54) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_SIN(tb, a1)), PJ_SIN(tb, a2));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x58) = PPC_FMULS(PJ_F32(w + 0x38), -PJ_COS(tb, a2));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x5C) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_COS(tb, a1)), PJ_SIN(tb, a2));
        PJ_U32(w + 0x2C) = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        PJ_U32(w + 0x30) = PJ_U32(w + 0x28);
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        pj_colpt(p, m, lbl_8027AEC8.v);
        pj_mdl_anim0(mdl, lbl_8027AEC8.v);
        return 0;
    }
    case 0xA:
        fn_801062B0(DP(void, w));
        return 0;
    case 0xEF:
    case 0xF0:
    case 0xF1:
        return pj_tail(p, st);
    default:
        return 0;
    }
}
/* RKO (12/10/26 15:32) — T5.61: fn_80137844 (7488 llamadas), desde el asm: el siguiente tipo de lbl_80213490 que alcanzó la
 * ejecución larga; 0 como fn_80134818 (sin animación, con el modelo en reposo), rebote como el tipo 1 de code_8010a6ac.c */
extern const gf32 lbl_8027AD28;  /* 2π/65536 */
extern const gf32 lbl_8027AD2C;  /* 0.0 */
extern const gf32 lbl_8027AD38;  /* 1.0 */
extern const gf32 lbl_8027AD3C;  /* 65536/360 */
extern const gf32 lbl_8027AD5C;  /* 65536.0 */
extern const gf32 lbl_8027AD60;  /* 2.0 */
extern const gf32 lbl_8027AD78;  /* 0.5 */
extern const gf32 lbl_8027AD7C;  /* 7.0 */
extern const gf32 lbl_8027AD80;  /* 0.25 */
extern const gf32 lbl_8027AD84;  /* -0.05 */
s32 fn_80137844(void* proj);

s32 fn_80137844(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 st = PJ_S32(p + 0xB8);

    switch (st) {
    case 0: {
        u32 c = PJ_U32(w + 0x4);
        u32 mdl = PJ_U32(w + 0x14);
        u32 a, m, tb, a1, a2;
        f32 m44[12], m14[12];
        f32 x, y, z;

        a = PJ_U32(c + 0x114);
        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(w + 0x1C), PJ_S16(w + 0x1E)));
        PSMTXIdentity(m44);
        a2 = 0x4000u - PJ_U32(w + 0x28);
        tb = lbl_8027703C.v;
        a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        PSMTXRotTrig(m14, 0x58, PJ_SIN(tb, a2), PJ_COS(tb, a2));
        PSMTXConcat(m14, m44, m44);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x59, PJ_SIN(tb, a1), PJ_COS(tb, a1));
        PSMTXConcat(m14, m44, m44);
        a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        tb = lbl_8027703C.v;
        x = PPC_FADDS(PJ_F32(m + 0xC),
                      PPC_FMADDS(PJ_F32(w + 0x6C), PJ_COS(tb, a1), PPC_FMULS(PJ_F32(w + 0x74), PJ_SIN(tb, a1))));
        y = PPC_FADDS(PJ_F32(m + 0x1C), PJ_F32(w + 0x70));
        z = PPC_FADDS(PJ_F32(m + 0x2C),
                      PPC_FMADDS(PJ_F32(w + 0x6C), -PJ_SIN(tb, a1), PPC_FMULS(PJ_F32(w + 0x74), PJ_COS(tb, a1))));
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXCopy(m44, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        a2 = PJ_U32(w + 0x28);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x54) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_SIN(tb, a1)), PJ_SIN(tb, a2));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x58) = PPC_FMULS(PJ_F32(w + 0x38), -PJ_COS(tb, a2));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x5C) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_COS(tb, a1)), PJ_SIN(tb, a2));
        PJ_U32(w + 0x2C) = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        PJ_U32(w + 0x30) = PJ_U32(w + 0x28);
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        fn_8010C47C(DP(void, w), lbl_8027AD38.v, 0);
        pj_colpt(p, m, lbl_8027AD2C.v);
        PJ_F32(PJ_U32(mdl + 0x3C) + 0xE8) = lbl_8027AD2C.v;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x38) = lbl_8027AD2C.v;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x250) = lbl_8027AD2C.v;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0xB4) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x21C) |= 4;
        return 0;
    }
    case 0xA:
        fn_8010C448(DP(void, w));
        return 0;
    case 0x28: {
        /* rebote: rapidez (con 0x1000 en p+0x10, partículas del hueco 4 y sonido; si no, la mitad), caída, giro
         * d = azar·0x2AAA/0x10000 - 0x1555 en x del modelo, velocidad hacia atrás · (0.25 + azar·0.25/65536) y giro por
         * frame -(40 + azar(0..19)) grados */
        u32 mdl = PJ_U32(w + 0x14);
        f32 sp, k, f;
        s32 d, n;
        u32 tb, a;

        if (PJ_U32(p + 0x10) & 0x1000) {
            fn_8010BF54(DP(void, p), 4);
            sound_queue_add(0x300, 0x20E, 0x7F00, 0, 0);
            sp = PJ_F32(w + 0x38);
        } else {
            sp = PPC_FMULS(lbl_8027AD78.v, PJ_F32(w + 0x38));
        }
        PJ_F32(w + 0x84) = lbl_8027AD2C.v;
        PJ_F32(w + 0x88) = lbl_8027AD2C.v;
        PJ_F32(w + 0x8C) = lbl_8027AD2C.v;
        PJ_F32(w + 0x90) = PPC_FMULS(lbl_8027AD7C.v, sp);
        d = (s32)(((HSD_Rand() & 0xFFFFu) * 0x2AAAu)) / 0x10000 - 0x1555;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x38) = PPC_FMULS(lbl_8027AD28.v, PJ_I2F(d));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
        PJ_U32(w + 0x2C) = PJ_U32(w + 0x2C) + (u32)d;
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        k = PPC_FMULS(lbl_8027AD80.v, PJ_I2F(HSD_Rand()));
        a = PJ_U32(w + 0x2C);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x54) = PPC_FMULS(sp, PJ_SIN(tb, a));
        f = PPC_FDIVS(k, lbl_8027AD5C.v);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x5C) = PPC_FMULS(sp, PJ_COS(tb, a));
        f = PPC_FADDS(lbl_8027AD80.v, f);
        PJ_F32(w + 0x54) = PPC_FMULS(PJ_F32(w + 0x54), f);
        PJ_F32(w + 0x5C) = PPC_FMULS(PJ_F32(w + 0x5C), f);
        PJ_F32(w + 0x54) = -PJ_F32(w + 0x54);
        PJ_F32(w + 0x5C) = -PJ_F32(w + 0x5C);
        n = (s32)((HSD_Rand() & 0xFFFFu) * 0x14u) / 0x10000;
        PJ_F32(w + 0x60) = PPC_FMULS(lbl_8027AD28.v,
                                     PJ_I2F(PPC_FCTIWZ(PPC_FMULS(lbl_8027AD3C.v, PJ_I2F(-(n + 0x28))))));
        PJ_S32(p + 0xB8) = 0x29;
    }
    /* fall through */
    case 0x29: {
        u32 mdl = PJ_U32(w + 0x14);
        u32 j;

        fn_8010C084(DP(void, w));
        j = PJ_U32(mdl + 0x3C);
        PJ_F32(j + 0x250) = PPC_FADDS(PJ_F32(j + 0x250), PJ_F32(w + 0x60));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x21C) |= 4;
        fn_80107314(DP(u8, p));
        fn_801080FC(4, lbl_8027AD2C.v, 1);
        fn_801080FC(0, lbl_8027AD60.v, 2);
        return 0;
    }
    case 0x3C:
        fn_8010C47C(DP(void, w), lbl_8027AD84.v, 0);
        return 0;
    case 0xEF:
    case 0xF0:
    case 0xF1:
        return pj_tail(p, st);
    default:
        return 0;
    }
}
/* RKO (12/10/26 15:36) — T5.61: fn_8013A50C (4623 llamadas), desde el asm: proyectil orientado por el segmento entre los huecos
 * w+0x1E y w+0x20 del dueño (atan2 del rumbo y de la inclinación, con la raíz en línea de MSL); 0xA/0xF: matriz del hueco
 * w+0x1C con los ejes rotados (columnas 1, 2, 0) y la posición del hueco más el desplazamiento.
 * OJO: en 0xA/0xF el asm copia al JObj una matriz de la pila cuya columna de traslación (entradas 3, 7 y 11) no escribe:
 * es basura de llamadas anteriores en la consola. Aquí van a 0 (el intérprete de ppcdiff arranca con la pila a 0). */
extern const gf32 lbl_8027AE18;  /* 0.0 */
extern const gf64 lbl_8027AE20;  /* 0.5 */
extern const gf64 lbl_8027AE28;  /* 3.0 */
extern const gf32 lbl_8027AE30;  /* 1.0 */
extern const gf32 lbl_8027AE34;  /* π */
extern const gf32 lbl_8027AE38;  /* -0.1 */
s32 MATH_atan2(f32 y, f32 x);                          /* math.c */
s32 fn_8013A50C(void* proj);

/* sqrtf en línea de MSL: frsqrte y 3 pasos de Newton en doble (fnmsub), x·r y frsp; con x ≤ 0 (o NaN), x */
static f32 pj_sqrtf(f32 x) {
    if (x > lbl_8027AE18.v) {
        f64 half = lbl_8027AE20.v, three = lbl_8027AE28.v;
        f64 r = PPC_FRSQRTE(x);
        f64 t;
        int k;

        for (k = 0; k < 3; k++) {
            t = r * r;
            r = half * r;
            t = -PPC_FMSUB(x, t, three);
            r = r * t;
        }
        return (f32)(x * r);
    }
    return x;
}

/* matriz del hueco w+0x1C con los ejes rotados (columnas 1, 2, 0; traslación a 0, ver arriba) al JObj del modelo y
 * posición = hueco + desplazamiento w+0x6C..0x74 girado en y por w+0x24 - +0x1B0 */
static void pj_slot_axes(u32 w) {
    u32 c = PJ_U32(w + 0x4);
    u32 mdl = PJ_U32(w + 0x14);
    u32 a = PJ_U32(c + 0x114);
    u32 m, tb, a1;
    f32 mm[12];
    gf32* d = (gf32*)mm;
    s32 i;

    m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(w + 0x1C), -1));
    for (i = 0; i < 3; i++) {
        d[i * 4 + 1].v = PJ_F32(m + i * 0x10 + 0x8);
        d[i * 4 + 2].v = PJ_F32(m + i * 0x10 + 0x0);
        d[i * 4 + 0].v = PJ_F32(m + i * 0x10 + 0x4);
        d[i * 4 + 3].v = 0.0f;
    }
    PSMTXCopy(mm, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
    a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
    tb = lbl_8027703C.v;
    PJ_F32(w + 0x3C) = PPC_FADDS(PJ_F32(m + 0xC),
                                 PPC_FMADDS(PJ_F32(w + 0x6C), PJ_COS(tb, a1), PPC_FMULS(PJ_F32(w + 0x74), PJ_SIN(tb, a1))));
    PJ_F32(w + 0x40) = PPC_FADDS(PJ_F32(m + 0x1C), PJ_F32(w + 0x70));
    PJ_F32(w + 0x44) = PPC_FADDS(PJ_F32(m + 0x2C),
                                 PPC_FMADDS(PJ_F32(w + 0x6C), -PJ_SIN(tb, a1), PPC_FMULS(PJ_F32(w + 0x74), PJ_COS(tb, a1))));
}

s32 fn_8013A50C(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 st = PJ_S32(p + 0xB8);

    switch (st) {
    case 0: {
        u32 c = PJ_U32(w + 0x4);
        u32 mdl = PJ_U32(w + 0x14);
        u32 a = PJ_U32(c + 0x114);
        u32 m1, m2, m, tb, ay, ax;
        f32 m44[12], m14[12];
        f32 dx, dy, dz, q, x, y, z;
        s32 g1, g2;

        m1 = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(w + 0x1E), -1));
        dx = PJ_F32(m1 + 0xC);
        dy = PJ_F32(m1 + 0x1C);
        dz = PJ_F32(m1 + 0x2C);
        a = PJ_U32(c + 0x114);
        m2 = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(w + 0x20), -1));
        dz = PPC_FSUBS(dz, PJ_F32(m2 + 0x2C));
        dx = PPC_FSUBS(dx, PJ_F32(m2 + 0xC));
        dy = PPC_FSUBS(dy, PJ_F32(m2 + 0x1C));
        g1 = MATH_atan2(dx, -dz);
        q = PPC_FADDS(PPC_FMULS(dx, dx), PPC_FMULS(dz, dz));
        q = pj_sqrtf(q);
        g2 = MATH_atan2(dy, q);
        /* rumbo: w+0x24 ± atan2 según el lado del dueño; inclinación: (0x4000 - w+0x28) - atan2 */
        if (PJ_U32(PJ_U32(c + 0x114) + 0x0) & 4) {
            ay = PJ_U32(w + 0x24) + (u32)g1;
        } else {
            ay = PJ_U32(w + 0x24) - (u32)g1;
        }
        ax = (0x4000u - PJ_U32(w + 0x28)) - (u32)g2;
        PSMTXIdentity(m44);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x58, PJ_SIN(tb, ax), PJ_COS(tb, ax));
        PSMTXConcat(m14, m44, m44);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x59, PJ_SIN(tb, ay), PJ_COS(tb, ay));
        PSMTXConcat(m14, m44, m44);
        a = PJ_U32(c + 0x114);
        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(w + 0x1C), -1));
        tb = lbl_8027703C.v;
        x = PPC_FADDS(PJ_F32(m + 0xC),
                      PPC_FMADDS(PJ_F32(w + 0x6C), PJ_COS(tb, ay), PPC_FMULS(PJ_F32(w + 0x74), PJ_SIN(tb, ay))));
        z = PPC_FADDS(PJ_F32(m + 0x2C),
                      PPC_FMADDS(PJ_F32(w + 0x6C), -PJ_SIN(tb, ay), PPC_FMULS(PJ_F32(w + 0x74), PJ_COS(tb, ay))));
        y = PPC_FADDS(PJ_F32(m + 0x1C), PJ_F32(w + 0x70));
        PSMTXTrans(m14, x, y, z);
        PSMTXConcat(m14, m44, m44);
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXCopy(m44, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        fn_8010C47C(DP(void, w), lbl_8027AE30.v, 0);
        PJ_U32(w + 0x2C) = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        PJ_U32(w + 0x30) = PJ_U32(w + 0x28);
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        pj_colpt(p, m, lbl_8027AE18.v);
        pj_mdl_anim0(mdl, lbl_8027AE18.v);
        /* giro en z: π mirando a la izquierda; flags del JObj +0x168: |= 0x1E4 y quitar 0xA; animación otra vez */
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x1A4) =
            (PJ_U32(PJ_U32(c + 0x114) + 0x0) & 4) ? lbl_8027AE34.v : lbl_8027AE18.v;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x168) |= 0x1E4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x168) &= ~0xAu;
        fn_80063EE4(DP(void, mdl), lbl_8027AE18.v);
        return 0;
    }
    case 0xA:
        pj_slot_axes(w);
        return 0;
    case 0xF:
        pj_slot_axes(w);
        fn_8010C47C(DP(void, w), lbl_8027AE38.v, 0);
        return 0;
    case 0xEF:
    case 0xF0:
    case 0xF1:
        return pj_tail(p, st);
    default:
        return 0;
    }
}
/* RKO (12/10/26 17:16) — T5.62: fn_80136B10 (18 304 llamadas como stub) y fn_801396FC (619), desde el asm: dos tipos más de
 * lbl_80213490.
 *  - fn_80136B10: proyectil que nace en el hueco w+0x1C/+0x1E del dueño con el modelo girado por los ángulos del JObj (x en
 *    +0xE8 = K·(0x4000 - w+0x28), y en +0x38 = K·(w+0x24 - +0x1B0); la matriz que copia es la identidad), guarda la posición
 *    en w+0xE0..0xE8 y una fase w+0xC0 = azar(0..9) - 5 (0); flota con el seno de (65536/360)·w+0xC4 (0xA); además apunta
 *    al hueco 5 del rival del dueño, ±0x222 por frame (0xF); sale hacia allí (0x14 → 0x19); frena (0x1E → 0x1F); rebota de
 *    lado (0x23 → 0x24) o con fuerza (0x28 → 0x29, como fn_80137844 más el giro +0x1A4 a 0 y el bit 4 de +0x168); se apaga
 *    (0x3C); 0x32 y 0xEE no hacen nada.
 *  - fn_801396FC: proyectil en el suelo bajo el hueco w+0x1C/+0x1E del rival del dueño, girado X por -w+0x28 e Y hacia el
 *    dueño (atan2 de dueño+0x19C - rival+0x19C) (0); 0xA no hace nada. Lee el +0x40 del dueño antes del switch, en todos
 *    los estados, como el asm. */
extern const gf32 lbl_8027AD58;  /* 10.0 */
extern const gf64 lbl_8027AD68;  /* 0.25 */
extern const gf64 lbl_8027AD70;  /* 65536.0 */
extern const gf32 lbl_8027ADFC;  /* 0.0 */
s32 fn_800421C4(gf32* v);                              /* chr_phys.c: inclinación de un vector */
s32 fn_80136B10(void* proj);
s32 fn_801396FC(void* proj);

/* velocidad w+0x54..0x5C = w+0x38 · (sin a1 · sin a2, -cos a2, cos a1 · sin a2), con la tabla releída en cada componente */
static void pj_vel_6b10(u32 w, u32 a1, u32 a2) {
    u32 tb = lbl_8027703C.v;

    PJ_F32(w + 0x54) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_SIN(tb, a1)), PJ_SIN(tb, a2));
    tb = lbl_8027703C.v;
    PJ_F32(w + 0x58) = PPC_FMULS(PJ_F32(w + 0x38), -PJ_COS(tb, a2));
    tb = lbl_8027703C.v;
    PJ_F32(w + 0x5C) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_COS(tb, a1)), PJ_SIN(tb, a2));
}

/* vaivén: posición = w+0xE0..0xE8 con y + sin((65536/360)·w+0xC4) (fctiwz; índice (k + 2) & 0xFFFC, sin >> 2) y
 * w+0xC4 += w+0xC0 */
static void pj_bob_6b10(u32 w) {
    f32 x = PJ_F32(w + 0xE0);
    f32 y = PJ_F32(w + 0xE4);
    f32 z = PJ_F32(w + 0xE8);
    s32 k = PPC_FCTIWZ(PPC_FMULS(lbl_8027AD3C.v, PJ_I2F(PJ_U32(w + 0xC4))));
    u32 tb = lbl_8027703C.v;

    y = PPC_FADDS(y, PJ_F32(tb + (((u32)k + 2u) & 0xFFFCu)));
    PJ_F32(w + 0x3C) = x;
    PJ_F32(w + 0x40) = y;
    PJ_F32(w + 0x44) = z;
    PJ_U32(w + 0xC4) = PJ_U32(w + 0xC4) + PJ_U32(w + 0xC0);
}

/* 0xF/0x14: el modelo apunta al hueco 5 del rival del dueño. Con v = JObj del modelo (+0xA8 del +0x3C, traslación
 * +0x50/+0x60/+0x70) - hueco: rumbo d1 = atan2(v) + w+0x2C e inclinación d2 = 0x4000 - incl(v) - w+0x30 (s16, como mucho
 * ±0x222 por frame); w+0x2C -= d1, w+0x30 += d2, p+0x30 = -w+0x2C y los giros x (+0x38) e y (+0xE8) del JObj del modelo
 * menos K·d (fnmsubs); bit 4 en +0x0 y +0xB4 */
static void pj_aim_6b10(u32 p, u32 w) {
    u32 c = PJ_U32(w + 0x4);
    u32 mdl = PJ_U32(w + 0x14);
    u32 a, m, jo, j;
    gf32 v[3];
    f32 mx, my, mz;
    s32 d1, d2;

    a = PJ_U32(PJ_U32(c + 0x40) + 0x114);
    m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), 5, -1));
    mx = PJ_F32(m + 0xC);
    my = PJ_F32(m + 0x1C);
    mz = PJ_F32(m + 0x2C);
    jo = PJ_U32(PJ_U32(PJ_U32(w + 0x14) + 0x3C) + 0xA8);
    v[0].v = PPC_FSUBS(PJ_F32(jo + 0x50), mx);
    v[1].v = PPC_FSUBS(PJ_F32(jo + 0x60), my);
    v[2].v = PPC_FSUBS(PJ_F32(jo + 0x70), mz);
    d1 = (s16)((u32)fn_80042254(v) + PJ_U32(w + 0x2C));
    d2 = (s16)(0x4000u - (u32)fn_800421C4(v) - PJ_U32(w + 0x30));
    if (d1 > 0x222) {
        d1 = 0x222;
    } else if (d1 < -0x222) {
        d1 = -0x222;
    }
    if (d2 > 0x222) {
        d2 = 0x222;
    } else if (d2 < -0x222) {
        d2 = -0x222;
    }
    PJ_U32(w + 0x2C) = PJ_U32(w + 0x2C) - (u32)d1;
    PJ_U32(w + 0x30) = PJ_U32(w + 0x30) + (u32)d2;
    PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
    j = PJ_U32(mdl + 0x3C);
    PJ_F32(j + 0x38) = PPC_FNMSUBS(lbl_8027AD28.v, PJ_I2F(d1), PJ_F32(j + 0x38));
    j = PJ_U32(mdl + 0x3C);
    PJ_F32(j + 0xE8) = PPC_FNMSUBS(lbl_8027AD28.v, PJ_I2F(d2), PJ_F32(j + 0xE8));
    PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
    PJ_U32(PJ_U32(mdl + 0x3C) + 0xB4) |= 4;
}

s32 fn_80136B10(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 st = PJ_S32(p + 0xB8);

    switch (st) {
    case 0: {
        u32 c = PJ_U32(w + 0x4);
        u32 mdl = PJ_U32(w + 0x14);
        u32 a, m, tb, a1;
        f32 m50[12];
        f32 rx, ry, x, y, z;
        s32 n;

        a = PJ_U32(c + 0x114);
        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(w + 0x1C), PJ_S16(w + 0x1E)));
        PSMTXIdentity(m50);
        rx = PPC_FMULS(lbl_8027AD28.v, PJ_I2F(0x4000u - PJ_U32(w + 0x28)));
        ry = PPC_FMULS(lbl_8027AD28.v, PJ_I2F(PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0)));
        PJ_F32(PJ_U32(mdl + 0x3C) + 0xE8) = rx;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x38) = ry;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x250) = lbl_8027AD2C.v;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0xB4) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x21C) |= 4;
        a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        tb = lbl_8027703C.v;
        x = PPC_FADDS(PJ_F32(m + 0xC),
                      PPC_FMADDS(PJ_F32(w + 0x6C), PJ_COS(tb, a1), PPC_FMULS(PJ_F32(w + 0x74), PJ_SIN(tb, a1))));
        y = PPC_FADDS(PJ_F32(m + 0x1C), PJ_F32(w + 0x70));
        z = PPC_FADDS(PJ_F32(m + 0x2C),
                      PPC_FMADDS(PJ_F32(w + 0x6C), -PJ_SIN(tb, a1), PPC_FMULS(PJ_F32(w + 0x74), PJ_COS(tb, a1))));
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXCopy(m50, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        pj_vel_6b10(w, PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0), PJ_U32(w + 0x28));
        PJ_U32(w + 0x2C) = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        PJ_U32(w + 0x30) = PJ_U32(w + 0x28);
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        fn_8010C47C(DP(void, w), lbl_8027AD38.v, 0);
        pj_colpt(p, m, lbl_8027AD2C.v);
        PJ_F32(w + 0xE0) = PJ_F32(w + 0x3C);
        PJ_F32(w + 0xE4) = PJ_F32(w + 0x40);
        PJ_F32(w + 0xE8) = PJ_F32(w + 0x44);
        n = (s32)((HSD_Rand() & 0xFFFFu) * 10u) / 0x10000;
        PJ_S32(w + 0xC0) = n - 5;
        PJ_U32(w + 0xC4) = 0;
        return 0;
    }
    case 0xA:
        pj_bob_6b10(w);
        return 0;
    case 0xF:
        pj_aim_6b10(p, w);
        pj_bob_6b10(w);
        return 0;
    case 0x14:
        pj_aim_6b10(p, w);
        pj_vel_6b10(w, PJ_U32(w + 0x2C), PJ_U32(w + 0x30));
        PJ_S32(p + 0xB8) = 0x19;
        /* fall through */
    case 0x19:
        fn_8010C448(DP(void, w));
        return 0;
    case 0x1E:
        /* frenar: sin velocidad y con w+0x84 = 10·azar/65536 */
        PJ_F32(w + 0x54) = lbl_8027AD2C.v;
        PJ_F32(w + 0x58) = lbl_8027AD2C.v;
        PJ_F32(w + 0x5C) = lbl_8027AD2C.v;
        PJ_F32(w + 0x88) = lbl_8027AD2C.v;
        PJ_F32(w + 0x84) = PPC_FDIVS(PPC_FMULS(lbl_8027AD58.v, PJ_I2F(HSD_Rand())), lbl_8027AD5C.v);
        PJ_F32(w + 0x8C) = lbl_8027AD2C.v;
        PJ_F32(w + 0x90) = lbl_8027AD2C.v;
        PJ_S32(p + 0xB8) = 0x1F;
        /* fall through */
    case 0x1F:
        fn_8010C084(DP(void, w));
        fn_80107314(DP(u8, p));
        fn_801080FC(0, lbl_8027AD60.v, 2);
        return 0;
    case 0x23: {
        /* rebote de lado: giro d = (s16)azar en x del modelo y en w+0x2C, velocidad hacia atrás w+0x38 · (sin, cos)
         * · (0.25 + 0.25·azar/65536, en doble) y giro por frame -(40 + azar(0..19)) grados */
        u32 mdl = PJ_U32(w + 0x14);
        u32 tb, a;
        s32 d, n;
        f64 t;
        f32 f;

        d = (s16)HSD_Rand();
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x38) = PPC_FMULS(lbl_8027AD28.v, PJ_I2F(d));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
        PJ_U32(w + 0x2C) = PJ_U32(w + 0x2C) + (u32)d;
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        t = lbl_8027AD68.v * (f64)(s32)HSD_Rand();
        a = PJ_U32(w + 0x2C);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x54) = PPC_FMULS(PJ_F32(w + 0x38), PJ_SIN(tb, a));
        t = t / lbl_8027AD70.v;
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x5C) = PPC_FMULS(PJ_F32(w + 0x38), PJ_COS(tb, a));
        f = PPC_FRSP(lbl_8027AD68.v + t);
        PJ_F32(w + 0x54) = PPC_FMULS(PJ_F32(w + 0x54), f);
        PJ_F32(w + 0x5C) = PPC_FMULS(PJ_F32(w + 0x5C), f);
        PJ_F32(w + 0x54) = -PJ_F32(w + 0x54);
        PJ_F32(w + 0x5C) = -PJ_F32(w + 0x5C);
        n = (s32)((HSD_Rand() & 0xFFFFu) * 0x14u) / 0x10000;
        PJ_F32(w + 0x60) = PPC_FMULS(lbl_8027AD28.v,
                                     PJ_I2F(PPC_FCTIWZ(PPC_FMULS(lbl_8027AD3C.v, PJ_I2F(-(n + 0x28))))));
        PJ_S32(p + 0xB8) = 0x24;
    }
    /* fall through */
    case 0x24: {
        u32 mdl = PJ_U32(w + 0x14);
        u32 j;

        fn_8010C084(DP(void, w));
        j = PJ_U32(mdl + 0x3C);
        PJ_F32(j + 0x250) = PPC_FADDS(PJ_F32(j + 0x250), PJ_F32(w + 0x60));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x21C) |= 4;
        fn_80107314(DP(u8, p));
        fn_801080FC(0, lbl_8027AD60.v, 2);
        return 0;
    }
    case 0x28: {
        /* rebote: como fn_80137844 (rapidez entera con 0x1000 en p+0x10, partículas del hueco 4 y sonido; si no, la
         * mitad), más el giro z (+0x1A4) a 0 y el bit 4 de +0x168 del JObj */
        u32 mdl = PJ_U32(w + 0x14);
        f32 sp, k, f;
        s32 d, n;
        u32 tb, a;

        if (PJ_U32(p + 0x10) & 0x1000) {
            fn_8010BF54(DP(void, p), 4);
            sound_queue_add(0x300, 0x20E, 0x7F00, 0, 0);
            sp = PJ_F32(w + 0x38);
        } else {
            sp = PPC_FMULS(lbl_8027AD78.v, PJ_F32(w + 0x38));
        }
        PJ_F32(w + 0x84) = lbl_8027AD2C.v;
        PJ_F32(w + 0x88) = lbl_8027AD2C.v;
        PJ_F32(w + 0x8C) = lbl_8027AD2C.v;
        PJ_F32(w + 0x90) = PPC_FMULS(lbl_8027AD7C.v, sp);
        d = (s32)(((HSD_Rand() & 0xFFFFu) * 0x2AAAu)) / 0x10000 - 0x1555;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x38) = PPC_FMULS(lbl_8027AD28.v, PJ_I2F(d));
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x1A4) = lbl_8027AD2C.v;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x168) |= 4;
        PJ_U32(w + 0x2C) = PJ_U32(w + 0x2C) + (u32)d;
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        k = PPC_FMULS(lbl_8027AD80.v, PJ_I2F(HSD_Rand()));
        a = PJ_U32(w + 0x2C);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x54) = PPC_FMULS(sp, PJ_SIN(tb, a));
        f = PPC_FDIVS(k, lbl_8027AD5C.v);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x5C) = PPC_FMULS(sp, PJ_COS(tb, a));
        f = PPC_FADDS(lbl_8027AD80.v, f);
        PJ_F32(w + 0x54) = PPC_FMULS(PJ_F32(w + 0x54), f);
        PJ_F32(w + 0x5C) = PPC_FMULS(PJ_F32(w + 0x5C), f);
        PJ_F32(w + 0x54) = -PJ_F32(w + 0x54);
        PJ_F32(w + 0x5C) = -PJ_F32(w + 0x5C);
        n = (s32)((HSD_Rand() & 0xFFFFu) * 0x14u) / 0x10000;
        PJ_F32(w + 0x60) = PPC_FMULS(lbl_8027AD28.v,
                                     PJ_I2F(PPC_FCTIWZ(PPC_FMULS(lbl_8027AD3C.v, PJ_I2F(-(n + 0x28))))));
        PJ_S32(p + 0xB8) = 0x29;
    }
    /* fall through */
    case 0x29: {
        u32 mdl = PJ_U32(w + 0x14);
        u32 j;

        fn_8010C084(DP(void, w));
        j = PJ_U32(mdl + 0x3C);
        PJ_F32(j + 0x250) = PPC_FADDS(PJ_F32(j + 0x250), PJ_F32(w + 0x60));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x21C) |= 4;
        fn_80107314(DP(u8, p));
        fn_801080FC(4, lbl_8027AD2C.v, 1);
        fn_801080FC(0, lbl_8027AD60.v, 2);
        return 0;
    }
    case 0x3C:
        fn_8010C47C(DP(void, w), lbl_8027AD84.v, 0);
        return 0;
    case 0xEF:
    case 0xF0:
    case 0xF1:
        return pj_tail(p, st);
    default:
        return 0;
    }
}

s32 fn_801396FC(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 st = PJ_S32(p + 0xB8);
    u32 c = PJ_U32(w + 0x4);
    u32 mdl = PJ_U32(w + 0x14);
    u32 r = PJ_U32(c + 0x40);

    switch (st) {
    case 0: {
        u32 a, m, tb, g;
        gf32 v[3];
        f32 m44[12], m14[12];
        f32 s, co, x, y, z, gnd;
        s32 h;

        v[0].v = PPC_FSUBS(PJ_F32(c + 0x19C), PJ_F32(r + 0x19C));
        v[1].v = PPC_FSUBS(PJ_F32(c + 0x1A0), PJ_F32(r + 0x1A0));
        v[2].v = PPC_FSUBS(PJ_F32(c + 0x1A4), PJ_F32(r + 0x1A4));
        h = fn_80042254(v);
        a = 0u - PJ_U32(w + 0x28);
        PSMTXIdentity(m44);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x58, PJ_SIN(tb, a), PJ_COS(tb, a));
        PSMTXConcat(m14, m44, m44);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x59, PJ_SIN(tb, h), PJ_COS(tb, h));
        PSMTXConcat(m14, m44, m44);
        a = PJ_U32(r + 0x114);
        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(w + 0x1C), PJ_S16(w + 0x1E)));
        v[0].v = PJ_F32(m + 0xC);
        v[1].v = PJ_F32(m + 0x1C);
        v[2].v = PJ_F32(m + 0x2C);
        g = (u32)fn_80042254(v) + 0x4000u;
        tb = lbl_8027703C.v;
        s = PJ_SIN(tb, g);
        co = PJ_COS(tb, g);
        /* el asm resta un desplazamiento (0, 0) girado (lbl_8027ADFC = 0.0): con un seno inf/NaN deja NaN */
        x = PPC_FSUBS(v[0].v, PPC_FMADDS(lbl_8027ADFC.v, co, PPC_FMULS(lbl_8027ADFC.v, s)));
        z = PPC_FSUBS(v[2].v, PPC_FMADDS(lbl_8027ADFC.v, -s, PPC_FMULS(lbl_8027ADFC.v, co)));
        x = PPC_FADDS(x, PPC_FMADDS(PJ_F32(w + 0x6C), co, PPC_FMULS(PJ_F32(w + 0x74), s)));
        gnd = fn_80062090();
        y = PPC_FADDS(PJ_F32(w + 0x70), gnd);
        tb = lbl_8027703C.v;
        s = PJ_SIN(tb, g);
        co = PJ_COS(tb, g);
        z = PPC_FADDS(z, PPC_FMADDS(PJ_F32(w + 0x6C), -s, PPC_FMULS(PJ_F32(w + 0x74), co)));
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXCopy(m44, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        PJ_U32(w + 0x2C) = 0u - (u32)h;
        PJ_U32(w + 0x30) = PJ_U32(w + 0x28);
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        pj_mdl_anim0(mdl, lbl_8027ADFC.v);
        return 0;
    }
    case 0xF0:
    case 0xF1:
        return pj_tail(p, st);
    default:
        /* 0xA y el resto: nada */
        return 0;
    }
}

/* RKO (12/10/26 22:05) — T5.63: fn_80137E34 (567 llamadas como stub), desde el asm: tipo de lbl_80213490 lanzado desde
 * el hueco 6 del dueño c. 0: la matriz del hueco (fn_80114B0C sin alternativa) al +0x128 del JObj del modelo sin su
 * traslación (+0x134/+0x144/+0x154 = 0) y la posición w+0x3C..0x44 = esa traslación; rapidez = c+0x288 · 0.125 (tope 3)
 * si c+0x140 tiene algún bit de 0x08004400, y si no · 0.06 (tope 1.5) (fcmpo + ble: con NaN se queda); velocidad
 * (sp·sin(-c+0x890)·sin(c+0x88C), 0, sp·cos(-c+0x890)·sin(c+0x88C)) en w+0x54/+0x5C, w+0x84..0x8C = 0, w+0x90 =
 * h·0.5 − h·cos(c+0x88C) con h = c+0x288 (mínimo 0: fcmpo + bge); ángulos guardados w+0x2C = -c+0x890 y w+0x30 =
 * c+0x88C, p+0x30 = -w+0x2C y p+0x34/+0x38 = 0, fn_8010C47C(w, 1.0, 1) y el punto 0 de la colisión. 0xA: avance
 * (fn_8010C084, fn_80107314 y fn_801080FC(2, 1.5, 2)). 0xEF/0xF0/0xF1: fin común; 0x28/0x32/0x3C y el resto, nada.
 * Las relecturas de c+0x88C, c+0x288 y la tabla de senos siguen al asm. */
extern const gf32 lbl_8027AD88;  /* 0.125 */
extern const gf32 lbl_8027AD8C;  /* 3.0 */
extern const gf32 lbl_8027AD90;  /* 0.06 */
extern const gf32 lbl_8027AD94;  /* 1.5 */
s32 fn_80137E34(void* proj);

s32 fn_80137E34(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 st = PJ_S32(p + 0xB8);

    switch (st) {
    case 0: {
        u32 c = PJ_U32(w + 0x4);
        u32 mdl = PJ_U32(w + 0x14);
        u32 a, m, j, tb, rx, ry;
        f32 m8[12];
        f32 sp, h;

        PSMTXIdentity(m8);
        a = PJ_U32(c + 0x114);
        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), 6, -1));
        PSMTXCopy(DP(f32, m), DP(f32, PJ_U32(mdl + 0x3C) + 0x128));
        j = PJ_U32(mdl + 0x3C);
        PJ_F32(j + 0x134) = lbl_8027AD2C.v;
        PJ_F32(j + 0x144) = lbl_8027AD2C.v;
        PJ_F32(j + 0x154) = lbl_8027AD2C.v;
        PJ_F32(w + 0x3C) = PJ_F32(m + 0xC);
        PJ_F32(w + 0x40) = PJ_F32(m + 0x1C);
        PJ_F32(w + 0x44) = PJ_F32(m + 0x2C);
        if (PJ_U32(c + 0x140) & 0x08004400u) {
            sp = PPC_FMULS(lbl_8027AD88.v, PJ_I2F(PJ_U32(c + 0x288)));
            if (sp > lbl_8027AD8C.v) sp = lbl_8027AD8C.v;
        } else {
            sp = PPC_FMULS(lbl_8027AD90.v, PJ_I2F(PJ_U32(c + 0x288)));
            if (sp > lbl_8027AD94.v) sp = lbl_8027AD94.v;
        }
        rx = 0u - PJ_U32(c + 0x890);
        ry = PJ_U32(c + 0x88C);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x54) = PPC_FMULS(PPC_FMULS(sp, PJ_SIN(tb, rx)), PJ_SIN(tb, ry));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x5C) = PPC_FMULS(PPC_FMULS(sp, PJ_COS(tb, rx)), PJ_SIN(tb, ry));
        ry = PJ_U32(c + 0x88C);
        PJ_F32(w + 0x84) = lbl_8027AD2C.v;
        PJ_F32(w + 0x88) = lbl_8027AD2C.v;
        PJ_F32(w + 0x8C) = lbl_8027AD2C.v;
        h = PJ_I2F(PJ_U32(c + 0x288));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x90) = PPC_FMADDS(h, lbl_8027AD78.v, PPC_FMULS(h, -PJ_COS(tb, ry)));
        if (PJ_F32(w + 0x90) < lbl_8027AD2C.v) PJ_F32(w + 0x90) = lbl_8027AD2C.v;
        PJ_U32(w + 0x2C) = 0u - PJ_U32(c + 0x890);
        PJ_U32(w + 0x30) = PJ_U32(c + 0x88C);
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        fn_8010C47C(DP(void, w), lbl_8027AD38.v, 1);
        pj_colpt(p, m, lbl_8027AD2C.v);
        return 0;
    }
    case 0xA:
        fn_8010C084(DP(void, w));
        fn_80107314(DP(u8, p));
        fn_801080FC(2, lbl_8027AD94.v, 2);
        return 0;
    case 0xEF:
    case 0xF0:
    case 0xF1:
        return pj_tail(p, st);
    default:
        return 0;
    }
}

/* RKO (14/10/26 19:13) — T5.64: fn_80144E14 (12 303 llamadas como stub), desde el asm: los tipos 0x1F-0x23 de
 * lbl_80213490 (w+0x0 = tipo). 0: matriz con giros X (0x4000 - w+0x28) e Y (a1) y la traslación del hueco w+0x1C (sin
 * alternativa) del dueño cc + el desplazamiento girado; cc = c, o con el bit 0x200 de p+0x9C, c+0x954 (si es 0, c+0x40);
 * a1 = w+0x24 (absoluto con el bit 0x400) o w+0x24 - cc+0x1B0; velocidad w+0x38 · (sen a1 · sen w+0x28, -cos w+0x28,
 * cos a1 · sen w+0x28), fn_8010C47C(w, 1.0, 1), el punto 0 de la colisión, w+0xBC = 0 y los giros del JObj a 0; por
 * tipo: 0x1F giro en x 0.698/frame (w+0x60), 0x20/0x21 giro en z al azar, 0x23 lo mismo y giro en z 0.5236/frame
 * (w+0x68), y 0x22 una curva de Bézier (modo 3 de fn_8010C100 en w+0xEC..0x118) desde la posición hasta donde llegaría
 * en T + 1 frames (y en T - 4), con T = (y - suelo)/|vy| (fdiv en doble), y el punto de control en el medio desplazado
 * por (0, 1, 0) × dirección · 80·T/35 (negado con el hueco 0x51; los huecos 0x51/0x42 lo giran ∓π/2 en z), en
 * fctiwz(50·T/35) pasos. **El asm descarta el resultado de los dos límites** (fn_800E413C(·, 50, 100) y
 * fn_800E415C(·, 25, 45)): se llaman igual y no se usan. 0xA: guarda la posición en w+0x48 y avanza (fn_8010C448), o
 * en 0x22 recorre la curva y al acabar (fn_8010C100 ≠ 0) pasa a 0xB con la velocidad del último paso. 0x28/0x29:
 * rebote (como fn_801440E8, más el giro w+0x68); en 0x22 la primera vez (w+0xBC = 0) solo baja 1.0 la y y para el
 * giro, como 0xEE. 0x3C: se apaga. 0xEF/0xF0/0xF1: fin común. */
extern const gf32 lbl_8027B040;  /* 0.698 */
extern const gf32 lbl_8027B044;  /* -π/2 */
extern const gf32 lbl_8027B048;  /* π/2 */
extern const gf64 lbl_8027B050;  /* 4.0 */
extern const gf32 lbl_8027B058;  /* 1e-5 */
extern const gf64 lbl_8027B060;  /* 80.0 */
extern const gf64 lbl_8027B068;  /* 35.0 */
extern const gf32 lbl_8027B070;  /* 100.0 */
extern const gf32 lbl_8027B074;  /* 35.0 */
s32 fn_8010C100(void* w);                              /* code_8010a6ac.c (sin C del port): recorrido de w+0xEC */
f32 fn_800E413C(f32 x, f32 lo, f32 hi);                /* code_800d9434.c */
s32 fn_800E415C(s32 x, s32 lo, s32 hi);                /* code_800d9434.c (sin C del port) */
f32 PSVECMag(const void* v);
void PSVECCrossProduct(const void* a, const void* b, void* d);
s32 fn_80144E14(void* proj);

/* operaciones en doble de Gekko (fadd/fsub/fmul/fdiv) con el NaN de frA */
static inline f64 pj_dadd(f64 a, f64 b) { return ppcfp_nan2(a + b, a, b); }
static inline f64 pj_dsub(f64 a, f64 b) { return ppcfp_nan2(a - b, a, b); }
static inline f64 pj_dmul(f64 a, f64 b) { return ppcfp_nan2(a * b, a, b); }
static inline f64 pj_ddiv(f64 a, f64 b) { return ppcfp_nan2(a / b, a, b); }

/* giro en z al azar del JObj del modelo: K·(azar·0x4000/0x10000 - 0x2000) */
static void pj_rotz_rand(u32 mdl) {
    s32 d = (s32)((HSD_Rand() << 14) & 0x3FFFC000u) / 0x10000 - 0x2000;

    PJ_F32(PJ_U32(mdl + 0x3C) + 0x1A4) = PPC_FMULS(lbl_8027AFF4.v, PJ_I2F(d));
    PJ_U32(PJ_U32(mdl + 0x3C) + 0x168) |= 4;
}

/* JObj +0x250/+0x258 (giro en x/z) += v y marca 4 en +0x21C */
static void pj_spin(u32 mdl, u32 off, f32 v) {
    u32 j = PJ_U32(mdl + 0x3C);

    PJ_F32(j + off) = PPC_FADDS(PJ_F32(j + off), v);
    PJ_U32(PJ_U32(mdl + 0x3C) + 0x21C) |= 4;
}

/* 0x22 sin rebote aún: para el giro, baja la y 1.0 (en doble) y lo marca en w+0xBC */
static void pj_drop_e14(u32 w, u32 mdl) {
    PJ_F32(PJ_U32(mdl + 0x3C) + 0x250) = lbl_8027AFEC.v;
    PJ_F32(w + 0x40) = PPC_FRSP(pj_dsub(PJ_F32(w + 0x40), lbl_8027B038.v));
    PJ_S32(w + 0xBC) = 1;
}

/* rebote en el aire: giro, fn_80107314 y los dos fn_801080FC (k, 0.0, 1) y (0, 2.0, 2) */
static void pj_bounce_e14(u32 p, u32 w, u32 mdl, s32 k) {
    pj_spin(mdl, 0x250, PJ_F32(w + 0x60));
    fn_80107314(DP(u8, p));
    fn_801080FC(k, lbl_8027AFEC.v, 1);
    fn_801080FC(0, lbl_8027B004.v, 2);
}

/* giro por frame al azar: -(30 + azar(0..19)) grados → fctiwz(·65536/360) · 2π/65536 */
static f32 pj_rand_turn(void) {
    s32 n = (s32)((HSD_Rand() & 0xFFFFu) * 0x14u) / 0x10000;

    return PPC_FMULS(lbl_8027AFF4.v, PJ_I2F(PPC_FCTIWZ(PPC_FMULS(lbl_8027B01C.v, PJ_I2F(-(n + 0x1E))))));
}

/* 0x22: curva de Bézier de w+0x3C..0x44 a donde llegaría el proyectil, en w+0xEC..0x118 (modo 3 de fn_8010C100) */
static void pj_arc_e14(u32 w, u32 mdl) {
    gf32 up[3], dir[3], mid[3], ctl[3];
    f32 vy, g, x0, y0, z0, ex, ey, ez, dx, dy, dz, mag, inv, t, k;
    f64 t1, t4;
    s32 h = PJ_S16(w + 0x1C);
    s32 n;

    if (h == 0x51) {
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x1A4) = lbl_8027B044.v;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x168) |= 4;
        PJ_F32(w + 0x60) = lbl_8027B008.v;
    } else if (h == 0x42) {
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x1A4) = lbl_8027B048.v;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x168) |= 4;
        PJ_F32(w + 0x60) = lbl_8027B008.v;
    }
    vy = fabsf(PJ_F32(w + 0x58));
    g = fn_80062090();
    y0 = PJ_F32(w + 0x40);
    /* T = (y - suelo) / |vy| en doble y frsp; fin = pos + vel·(1 + T) (la y con T - 4), fmadd en doble y frsp */
    t = PPC_FRSP(pj_ddiv(PPC_FSUBS(y0, g), vy));
    x0 = PJ_F32(w + 0x3C);
    z0 = PJ_F32(w + 0x44);
    t1 = pj_dadd(lbl_8027B038.v, t);
    t4 = pj_dsub(t, lbl_8027B050.v);
    ex = PPC_FRSP(PPC_FMADD(PJ_F32(w + 0x54), t1, x0));
    ey = PPC_FRSP(PPC_FMADD(PJ_F32(w + 0x58), t4, y0));
    ez = PPC_FRSP(PPC_FMADD(PJ_F32(w + 0x5C), t1, z0));
    dx = PPC_FSUBS(x0, ex);
    dy = PPC_FSUBS(y0, ey);
    dz = PPC_FSUBS(z0, ez);
    mid[0].v = PPC_FMADDS(lbl_8027B00C.v, dx, ex);
    mid[1].v = PPC_FMADDS(lbl_8027B00C.v, dy, ey);
    mid[2].v = PPC_FMADDS(lbl_8027B00C.v, dz, ez);
    dir[0].v = dx;
    dir[1].v = dy;
    dir[2].v = dz;
    /* dirección normalizada (fcmpu: con NaN no es 0); si mide 0, x + 1e-5 y otra vez.
     * RKO (14/10/26 20:28) — T5.64 (rev-proyectiles): (void*) en los vectores BE locales que van a PSVEC*, como manda
     * f5_workflow (sin el cast, 5 avisos -Wscalar-storage-order); el código generado no cambia. */
    mag = PSVECMag((void*)dir);
    if (lbl_8027AFEC.v == mag) {
        dir[0].v = PPC_FADDS(dir[0].v, lbl_8027B058.v);
        mag = PSVECMag((void*)dir);
    }
    inv = PPC_FDIVS(lbl_8027AFE8.v, mag);
    dir[0].v = PPC_FMULS(dir[0].v, inv);
    dir[1].v = PPC_FMULS(dir[1].v, inv);
    dir[2].v = PPC_FMULS(dir[2].v, inv);
    up[0].v = lbl_8027AFEC.v;
    up[1].v = lbl_8027AFE8.v;
    up[2].v = lbl_8027AFEC.v;
    PSVECCrossProduct((void*)up, (void*)dir, (void*)ctl);
    k = PPC_FRSP(pj_ddiv(pj_dmul(lbl_8027B060.v, t), lbl_8027B068.v));
    (void)fn_800E413C(k, lbl_8027AFF8.v, lbl_8027B070.v); /* el asm no usa el resultado */
    if (PJ_S16(w + 0x1C) == 0x51) k = -k;
    n = PPC_FCTIWZ(PPC_FDIVS(PPC_FMULS(lbl_8027AFF8.v, t), lbl_8027B074.v));
    (void)fn_800E415C(n, 0x19, 0x2D); /* tampoco este */
    ctl[0].v = PPC_FADDS(PPC_FMULS(ctl[0].v, k), mid[0].v);
    ctl[1].v = PPC_FADDS(PPC_FMULS(ctl[1].v, k), mid[1].v);
    ctl[2].v = PPC_FADDS(PPC_FMULS(ctl[2].v, k), mid[2].v);
    PJ_S32(w + 0xEC) = 3;
    PJ_S32(w + 0x114) = n;
    PJ_F32(w + 0xF0) = PJ_F32(w + 0x3C);
    PJ_F32(w + 0xF4) = PJ_F32(w + 0x40);
    PJ_F32(w + 0xF8) = PJ_F32(w + 0x44);
    PJ_F32(w + 0xFC) = ctl[0].v;
    PJ_F32(w + 0x100) = ctl[1].v;
    PJ_F32(w + 0x104) = ctl[2].v;
    PJ_F32(w + 0x108) = ex;
    PJ_F32(w + 0x10C) = ey;
    PJ_F32(w + 0x110) = ez;
    PJ_S32(w + 0x118) = 0;
}

s32 fn_80144E14(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 st = PJ_S32(p + 0xB8);
    u32 mdl = PJ_U32(p + 0xD8);
    s32 r = 0;

    switch (st) {
    case 0: {
        u32 c = PJ_U32(w + 0x4);
        u32 o = PJ_U32(c + 0x954);
        u32 cc, fl, a1, a2, a, m, tb, j;
        f32 m74[12], m44[12];
        f32 sn, cs, x, y, z;

        if (o == 0) o = PJ_U32(c + 0x40);
        fl = PJ_U32(p + 0x9C);
        cc = (fl & 0x200) ? o : c;
        if (fl & 0x400) {
            a1 = PJ_U32(w + 0x24);
        } else {
            a1 = PJ_U32(w + 0x24) - PJ_U32(cc + 0x1B0);
        }
        a2 = 0x4000u - PJ_U32(w + 0x28);
        PSMTXIdentity(m74);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m44, 0x58, PJ_SIN(tb, a2), PJ_COS(tb, a2));
        PSMTXConcat(m44, m74, m74);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m44, 0x59, PJ_SIN(tb, a1), PJ_COS(tb, a1));
        PSMTXConcat(m44, m74, m74);
        a = PJ_U32(cc + 0x114);
        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(w + 0x1C), -1));
        /* posición: traslación del hueco + desplazamiento w+0x6C..0x74 girado en y por a1 */
        tb = lbl_8027703C.v;
        sn = PJ_SIN(tb, a1);
        cs = PJ_COS(tb, a1);
        x = PPC_FADDS(PJ_F32(m + 0xC), PPC_FMADDS(PJ_F32(w + 0x6C), cs, PPC_FMULS(PJ_F32(w + 0x74), sn)));
        y = PPC_FADDS(PJ_F32(m + 0x1C), PJ_F32(w + 0x70));
        z = PPC_FADDS(PJ_F32(m + 0x2C), PPC_FMADDS(PJ_F32(w + 0x6C), -sn, PPC_FMULS(PJ_F32(w + 0x74), cs)));
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXTrans(m44, x, y, z);
        PSMTXConcat(m44, m74, m74);
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXCopy(m74, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        /* velocidad: (w+0x38 · sen a1) · sen a2, w+0x38 · -cos a2, (w+0x38 · cos a1) · sen a2, con a2 = w+0x28 */
        a2 = PJ_U32(w + 0x28);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x54) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_SIN(tb, a1)), PJ_SIN(tb, a2));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x58) = PPC_FMULS(PJ_F32(w + 0x38), -PJ_COS(tb, a2));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x5C) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_COS(tb, a1)), PJ_SIN(tb, a2));
        PJ_U32(w + 0x2C) = a1;
        PJ_U32(w + 0x30) = PJ_U32(w + 0x28);
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        fn_8010C47C(DP(void, w), lbl_8027AFE8.v, 1);
        pj_colpt(p, m, lbl_8027AFEC.v);
        PJ_S32(w + 0xBC) = 0;
        j = PJ_U32(mdl + 0x3C);
        PJ_F32(j + 0x34) = lbl_8027AFEC.v;
        PJ_F32(j + 0x38) = lbl_8027AFEC.v;
        PJ_F32(j + 0x3C) = lbl_8027AFEC.v;
        j = PJ_U32(mdl + 0x3C);
        PJ_F32(j + 0x19C) = lbl_8027AFEC.v;
        PJ_F32(j + 0x1A0) = lbl_8027AFEC.v;
        PJ_F32(j + 0x1A4) = lbl_8027AFEC.v;
        j = PJ_U32(mdl + 0x3C);
        PJ_F32(j + 0x250) = lbl_8027AFEC.v;
        PJ_F32(j + 0x254) = lbl_8027AFEC.v;
        PJ_F32(j + 0x258) = lbl_8027AFEC.v;
        switch (PJ_S16(w + 0x0)) {
        case 0x1F:
            PJ_F32(w + 0x60) = lbl_8027B040.v;
            break;
        case 0x20:
        case 0x21:
            pj_rotz_rand(mdl);
            break;
        case 0x22:
            pj_arc_e14(w, mdl);
            break;
        case 0x23:
            PJ_F32(w + 0x68) = lbl_8027B008.v;
            pj_rotz_rand(mdl);
            break;
        default:
            break;
        }
        break;
    }
    case 0xA:
        PJ_U32(w + 0x48) = PJ_U32(w + 0x3C);
        PJ_U32(w + 0x4C) = PJ_U32(w + 0x40);
        PJ_U32(w + 0x50) = PJ_U32(w + 0x44);
        switch (PJ_S16(w + 0x0)) {
        case 0x1F:
            pj_spin(mdl, 0x250, PJ_F32(w + 0x60));
            fn_8010C448(DP(void, w));
            break;
        case 0x20:
        case 0x21:
            fn_8010C448(DP(void, w));
            break;
        case 0x22:
            pj_spin(mdl, 0x250, PJ_F32(w + 0x60));
            if (fn_8010C100(DP(void, w)) != 0) {
                PJ_F32(w + 0x54) = PPC_FSUBS(PJ_F32(w + 0x3C), PJ_F32(w + 0x48));
                PJ_F32(w + 0x58) = PPC_FSUBS(PJ_F32(w + 0x40), PJ_F32(w + 0x4C));
                PJ_F32(w + 0x5C) = PPC_FSUBS(PJ_F32(w + 0x44), PJ_F32(w + 0x50));
                PJ_S32(p + 0xB8) = 0xB;
            }
            break;
        case 0x23:
            pj_spin(mdl, 0x258, PJ_F32(w + 0x68));
            fn_8010C448(DP(void, w));
            break;
        default:
            break;
        }
        break;
    case 0xB:
        pj_spin(mdl, 0x250, PJ_F32(w + 0x60));
        fn_8010C448(DP(void, w));
        break;
    case 0x28: {
        /* rebote: rapidez w+0x38 (con 0x1000 en p+0x10, partículas del hueco 4 y sonido; si no, la mitad), caída
         * (+0x84..+0x90), giro d al azar, velocidad hacia atrás · (0.25 + azar·0.25/65536) y giros por frame al azar
         * en w+0x60 y w+0x68 */
        f32 sp, k, f;
        s32 d;
        u32 tb, a, j;

        if (PJ_U32(p + 0x10) & 0x1000) {
            fn_8010BF54(DP(void, p), 4);
            sound_queue_add(0x300, 0x20E, 0x7F00, 0, 0);
            sp = PJ_F32(w + 0x38);
        } else {
            sp = PPC_FMULS(lbl_8027B00C.v, PJ_F32(w + 0x38));
        }
        PJ_F32(w + 0x84) = lbl_8027AFEC.v;
        PJ_F32(w + 0x88) = lbl_8027AFEC.v;
        PJ_F32(w + 0x8C) = lbl_8027AFEC.v;
        PJ_F32(w + 0x90) = PPC_FMULS(lbl_8027B010.v, sp);
        d = (s32)((HSD_Rand() & 0xFFFFu) * 0x2AAAu) / 0x10000 - 0x1555;
        j = PJ_U32(mdl + 0x3C);
        PJ_F32(j + 0x38) = PPC_FMULS(lbl_8027AFF4.v, PJ_I2F(d));
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x1A4) = lbl_8027AFEC.v;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x168) |= 4;
        PJ_U32(w + 0x2C) = PJ_U32(w + 0x2C) + (u32)d;
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        k = PPC_FMULS(lbl_8027B014.v, PJ_I2F(HSD_Rand()));
        a = PJ_U32(w + 0x2C);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x54) = PPC_FMULS(sp, PJ_SIN(tb, a));
        f = PPC_FDIVS(k, lbl_8027B018.v);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x5C) = PPC_FMULS(sp, PJ_COS(tb, a));
        f = PPC_FADDS(lbl_8027B014.v, f);
        PJ_F32(w + 0x54) = PPC_FMULS(PJ_F32(w + 0x54), f);
        PJ_F32(w + 0x5C) = PPC_FMULS(PJ_F32(w + 0x5C), f);
        PJ_F32(w + 0x54) = -PJ_F32(w + 0x54);
        PJ_F32(w + 0x5C) = -PJ_F32(w + 0x5C);
        PJ_F32(w + 0x60) = pj_rand_turn();
        PJ_F32(w + 0x68) = pj_rand_turn();
        PJ_S32(p + 0xB8) = 0x29;
    }
    /* fall through */
    case 0x29:
        fn_8010C084(DP(void, w));
        switch (PJ_S16(w + 0x0)) {
        case 0x1F:
        case 0x20:
        case 0x21:
        case 0x23:
            pj_bounce_e14(p, w, mdl, 4);
            break;
        case 0x22:
            if (PJ_S32(w + 0xBC) == 0) {
                pj_drop_e14(w, mdl);
            } else {
                pj_bounce_e14(p, w, mdl, 6);
            }
            break;
        default:
            break;
        }
        break;
    case 0x3C:
        fn_8010C47C(DP(void, w), lbl_8027B020.v, 1);
        break;
    case 0xEE:
        if (PJ_S16(w + 0x0) == 0x22 && PJ_S32(w + 0xBC) == 0) pj_drop_e14(w, mdl);
        break;
    case 0xEF:
    case 0xF0:
    case 0xF1:
        r = pj_tail(p, st);
        break;
    default:
        break;
    }
    return r;
}

/* RKO (14/10/26 19:19) — T5.64: fn_8013A200 (857 llamadas como stub, tipo 0x3B de lbl_80213490), desde el asm: 0 = matriz
 * con giros X (0x4000 - w+0x28) e Y (w+0x24 - c+0x1B0) sin traslación, posición = hueco w+0x1C/+0x1E del dueño c +
 * desplazamiento girado, velocidad (w+0x38 · sen a1) · sen w+0x28, w+0x38 · -cos w+0x28, (w+0x38 · cos a1) · sen
 * w+0x28, ángulos guardados y p+0x30..0x38; 0xB = si el proyectil del enlace p+0x5C (+0x6C) es del tipo 0x3D, quita
 * los bits 0x40000004 de c+0x130; 0xC = los pone; 0xEF/0xF0/0xF1: fin común. */
s32 fn_8013A200(void* proj);

s32 fn_8013A200(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 st = PJ_S32(p + 0xB8);
    u32 c = PJ_U32(p + 0xC8);
    u32 mdl = PJ_U32(p + 0xD8);

    switch (st) {
    case 0: {
        u32 a = PJ_U32(c + 0x114);
        u32 m, tb, a1, a2;
        f32 m44[12], m14[12];
        f32 sn, cs, x, y, z;

        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(w + 0x1C), PJ_S16(w + 0x1E)));
        PSMTXIdentity(m44);
        a2 = 0x4000u - PJ_U32(w + 0x28);
        a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x58, PJ_SIN(tb, a2), PJ_COS(tb, a2));
        PSMTXConcat(m14, m44, m44);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x59, PJ_SIN(tb, a1), PJ_COS(tb, a1));
        PSMTXConcat(m14, m44, m44);
        /* posición: traslación del hueco + desplazamiento w+0x6C..0x74 girado en y por a1 (relectura) */
        a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        tb = lbl_8027703C.v;
        sn = PJ_SIN(tb, a1);
        cs = PJ_COS(tb, a1);
        x = PPC_FADDS(PJ_F32(m + 0xC), PPC_FMADDS(PJ_F32(w + 0x6C), cs, PPC_FMULS(PJ_F32(w + 0x74), sn)));
        y = PPC_FADDS(PJ_F32(m + 0x1C), PJ_F32(w + 0x70));
        z = PPC_FADDS(PJ_F32(m + 0x2C), PPC_FMADDS(PJ_F32(w + 0x6C), -sn, PPC_FMULS(PJ_F32(w + 0x74), cs)));
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXCopy(m44, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        a2 = PJ_U32(w + 0x28);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x54) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_SIN(tb, a1)), PJ_SIN(tb, a2));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x58) = PPC_FMULS(PJ_F32(w + 0x38), -PJ_COS(tb, a2));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x5C) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_COS(tb, a1)), PJ_SIN(tb, a2));
        PJ_U32(w + 0x2C) = a1;
        PJ_U32(w + 0x30) = PJ_U32(w + 0x28);
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        break;
    }
    case 0xB: {
        u32 q = PJ_U32(p + 0x5C);

        if (q == 0) break;
        q = PJ_U32(q + 0x6C);
        if (q == 0) break;
        if (PJ_S16(q + 0xC4) == 0x3D) PJ_U32(c + 0x130) &= 0xBFFFFFFBu;
        break;
    }
    case 0xC:
        PJ_U32(c + 0x130) |= 0x40000004u;
        break;
    case 0xEF:
    case 0xF0:
    case 0xF1:
        return pj_tail(p, st);
    default:
        break;
    }
    return 0;
}

/* RKO (14/10/26 19:19) — T5.64: fn_80142600 (tipo 0x3A de lbl_80213490; salió con todo T5.63 integrado), desde el asm:
 * 0 = matriz con giros X (0x4000 - w+0x28) e Y (a1 = w+0x24 - c+0x1B0) y la traslación (x, w+0x70, z), con x/z =
 * hueco w+0x1C (también como alternativa) del dueño + desplazamiento girado por a1 y la y tal cual de w+0x70 (sin el
 * hueco); sin velocidad. 0xEF/0xF0/0xF1: fin común; lo demás, nada. */
s32 fn_80142600(void* proj);

s32 fn_80142600(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 st = PJ_S32(p + 0xB8);
    u32 mdl = PJ_U32(p + 0xD8);
    u32 c = PJ_U32(p + 0xC8);

    switch (st) {
    case 0: {
        u32 a, m, tb, a1, a2;
        s32 h;
        f32 m44[12], m14[12];
        f32 sn, cs, x, y, z;

        a2 = 0x4000u - PJ_U32(w + 0x28);
        a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        PSMTXIdentity(m44);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x58, PJ_SIN(tb, a2), PJ_COS(tb, a2));
        PSMTXConcat(m14, m44, m44);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x59, PJ_SIN(tb, a1), PJ_COS(tb, a1));
        PSMTXConcat(m14, m44, m44);
        a = PJ_U32(c + 0x114);
        h = PJ_S16(w + 0x1C);
        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), h, h));
        tb = lbl_8027703C.v;
        sn = PJ_SIN(tb, a1);
        cs = PJ_COS(tb, a1);
        x = PPC_FADDS(PJ_F32(m + 0xC), PPC_FMADDS(PJ_F32(w + 0x6C), cs, PPC_FMULS(PJ_F32(w + 0x74), sn)));
        z = PPC_FADDS(PJ_F32(m + 0x2C), PPC_FMADDS(PJ_F32(w + 0x6C), -sn, PPC_FMULS(PJ_F32(w + 0x74), cs)));
        y = PJ_F32(w + 0x70);
        PSMTXTrans(m14, x, y, z);
        PSMTXConcat(m14, m44, m44);
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXCopy(m44, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        PJ_U32(w + 0x2C) = a1;
        PJ_U32(w + 0x30) = PJ_U32(w + 0x28);
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        break;
    }
    case 0xEF:
    case 0xF0:
    case 0xF1:
        return pj_tail(p, st);
    default:
        break;
    }
    return 0;
}

/* RKO (14/10/26 19:19) — T5.64: fn_801391A0 (tipo 0x2B de lbl_80213490; salió con todo T5.63 integrado), desde el asm:
 * proyectil en el hueco p+0x180 (palabra entera, sin alternativa) del modelo 2 del dueño c (fn_8011482C(c, 2)). 0 =
 * matriz con giros X (w+0x28 - 0x4000) e Y (a1 = w+0x24 - +0x1B0 del rival c+0x40) sin traslación, posición = la del
 * hueco, ángulos guardados, p+0x30..0x38, p+0x188 = 0 y fn_8011D8C0(c, p+0x188, 3, 0, 0x400, 0, 1, 1, 0, 30, 8); 0xA =
 * la posición sigue al hueco; 0xEF/0xF0/0xF1: fin común. El asm lee c+0x40 al entrar, en todos los estados. */
extern const gf32 lbl_8027ADF8;  /* 1.0 */
extern const gf32 lbl_8027AE00;  /* 30.0 */
extern const gf32 lbl_8027AE04;  /* 8.0 */
u32 fn_8011482C(void* c, s32 i);                       /* code_8010a6ac.c: modelo i del personaje c */
void fn_8011D8C0(void* c, void* out, s32 slot, s32 a, s32 b, s32 d, f32 f1, f32 f2, f32 f3, f32 f4,
                 f32 f5);                              /* code_80115dbc.c (C del port desde T5.64) */
s32 fn_801391A0(void* proj);

s32 fn_801391A0(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 st = PJ_S32(p + 0xB8);
    u32 c = PJ_U32(p + 0xC8);
    u32 mdl = PJ_U32(p + 0xD8);
    u32 o = PJ_U32(c + 0x40);

    switch (st) {
    case 0: {
        u32 a1, a2, q, m, tb;
        f32 m50[12], m20[12];
        f32 x, y, z;

        a1 = PJ_U32(w + 0x24) - PJ_U32(o + 0x1B0);
        a2 = PJ_U32(w + 0x28) - 0x4000u;
        PSMTXIdentity(m50);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m20, 0x58, PJ_SIN(tb, a2), PJ_COS(tb, a2));
        PSMTXConcat(m20, m50, m50);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m20, 0x59, PJ_SIN(tb, a1), PJ_COS(tb, a1));
        PSMTXConcat(m20, m50, m50);
        q = fn_8011482C(DP(void, PJ_U32(p + 0xC8)), 2);
        m = GADDR(fn_80114B0C(DP(void, q), DP(void, PJ_U32(q + 0x3C)), PJ_S32(p + 0x180), -1));
        x = PJ_F32(m + 0xC);
        y = PJ_F32(m + 0x1C);
        z = PJ_F32(m + 0x2C);
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXCopy(m50, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        PJ_U32(w + 0x2C) = a1;
        PJ_U32(w + 0x30) = PJ_U32(w + 0x28);
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        PJ_U32(p + 0x188) = 0;
        fn_8011D8C0(DP(void, c), DP(void, p + 0x188), 3, 0, 0x400, 0, lbl_8027ADF8.v, lbl_8027ADF8.v,
                    lbl_8027ADFC.v, lbl_8027AE00.v, lbl_8027AE04.v);
        break;
    }
    case 0xA: {
        u32 q = fn_8011482C(DP(void, c), 2);
        u32 m = GADDR(fn_80114B0C(DP(void, q), DP(void, PJ_U32(q + 0x3C)), PJ_S32(p + 0x180), -1));
        f32 x = PJ_F32(m + 0xC), y = PJ_F32(m + 0x1C), z = PJ_F32(m + 0x2C);

        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        break;
    }
    case 0xEF:
    case 0xF0:
    case 0xF1:
        return pj_tail(p, st);
    default:
        break;
    }
    (void)o;
    return 0;
}

/* RKO (14/10/26 19:19) — T5.64: fn_80141318 (tipo 0x32 de lbl_80213490; salió con todo T5.63 integrado) y fn_8014122C,
 * desde el asm: proyectil que nace en un personaje de otro equipo. 0: busca en las 4 listas de equipo lbl_802261C8
 * (salvo la del dueño, c+0x970) el w+0xC4-ésimo personaje que cuenta (sin el bit 0x01000000; cuenta aunque no valga) y
 * vale (bit 1 sin 0x10), lo guarda en w+0xDC; si no hay, fin y borrar. Si lo hay: matriz con giros X (0x4000 - w+0x28)
 * e Y (t+0x1AC + w+0x24), posición = su hueco w+0x1C/+0x1E + desplazamiento girado por b = 0x8000 - t+0x1AC + w+0x24
 * (la y = w+0x70 + suelo), velocidad (w+0x38 · sen b) · sen w+0x28, w+0x38 · -cos w+0x28, (w+0x38 · cos b) · sen
 * w+0x28, ángulos guardados (w+0x2C = b), p+0x30..0x38 y el punto 0 de la colisión; con w+0xBC = 1, evento 0x480 (k =
 * 1, +0x64 = w+0xC, +0x860 = w+0xD4, +0x864 = el proyectil, +0x868 = t) y recoge +0x860 en w+0x78 y +0x864 en w+0xD4;
 * w+0xBC/+0xC0/+0xC4 = 0. 0xA: con w+0xC0, el generador de fn_8014122C; con w+0xBC = 1, evento 0x480 (+0x864 = 0,
 * +0x868 = el proyectil); avance (fn_8010C448) y, con w+0xC4 y un generador w+0x94, mata su familia. 0xEF/0xF0/0xF1:
 * fin común. */
extern gu32 lbl_802261C8[4];     /* cabezas de las 4 listas de equipo (+0xC primer nodo; nodo: +0x0 personaje, +0xC sig.) */
void fn_8014122C(void* wp);
s32 fn_80141318(void* proj);

/* generador (banco w+0x8 + 4, id 0xD) en la posición w+0x3C..0x44, girado en y por 0x8000 - t+0x1AC + w+0x24 (t =
 * w+0xDC) y con escala w+0x34; w+0x94 = generador y w+0x9C = su SRT */
void fn_8014122C(void* wp) {
    u32 w = GADDR(wp);
    u32 t = PJ_U32(w + 0xDC);
    void* g = psCreateGeneratorID(PJ_S32(PJ_U32(w + 0x4) + 0x978), (s32)PJ_U8(w + 0x8) + 4, 0xD);
    u32 srt;
    f32 s;

    if (g == NULL) return;
    srt = GADDR(psAddGeneratorAppSRT(g, 1));
    PJ_F32(srt + 0x8) = PJ_F32(w + 0x3C);
    PJ_F32(srt + 0xC) = PJ_F32(w + 0x40);
    PJ_F32(srt + 0x10) = PJ_F32(w + 0x44);
    PJ_F32(srt + 0x14) = lbl_8027AF30.v;
    PJ_F32(srt + 0x18) = PPC_FMULS(lbl_8027AF34.v, PJ_I2F(0x8000u - PJ_U32(t + 0x1AC) + PJ_U32(w + 0x24)));
    PJ_F32(srt + 0x1C) = lbl_8027AF30.v;
    s = PJ_F32(w + 0x34);
    PJ_F32(srt + 0x24) = s;
    PJ_F32(srt + 0x28) = s;
    PJ_F32(srt + 0x2C) = s;
    PJ_U32(w + 0x94) = GADDR(g);
    PJ_U32(w + 0x9C) = srt;
}

/* el personaje n.º w+0xC4 de las listas de equipo que no son la del dueño c; 0 si no hay */
static u32 pj_find_rival(u32 w, u32 c) {
    s32 n = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        u32 head = lbl_802261C8[i].v;
        u32 e;

        if (PJ_U32(c + 0x970) == head) continue;
        for (e = PJ_U32(head + 0xC); e != 0; e = PJ_U32(e + 0xC)) {
            u32 t = PJ_U32(e + 0x0);
            u32 f;

            if (t == 0) continue;
            f = PJ_U32(t + 0x0);
            if (f & 0x01000000) continue;
            n++;
            if (!(f & 1)) continue;
            if (f & 0x10) continue;
            if (n != PJ_S32(w + 0xC4)) continue;
            PJ_U32(w + 0xDC) = t;
            return t;
        }
    }
    return 0;
}

/* evento 0x480 (GameState +0x58) con c+0x4 + 1 en +0x54, k en +0x60 y los demás en +0x64/+0x860/+0x864/+0x868;
 * mensaje 0x800 a todas las tareas */
static void pj_msg480(u32 c, s32 k, u32 v64, u32 v860, u32 v864, u32 v868) {
    u8* g = lbl_8022342C;
    u32 n = PJ_U32(c + 0x4) + 1;

    ((gs32*)(g + 0x58))->v = 0x480;
    ((gu32*)(g + 0x54))->v = n;
    ((gs32*)(g + 0x60))->v = k;
    ((gu32*)(g + 0x64))->v = v64;
    ((gu32*)(g + 0x860))->v = v860;
    ((gu32*)(g + 0x864))->v = v864;
    ((gu32*)(g + 0x868))->v = v868;
    TskSendMsg(0x800);
}

s32 fn_80141318(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 st = PJ_S32(p + 0xB8);

    switch (st) {
    case 0: {
        u32 c = PJ_U32(w + 0x4);
        u32 mdl = PJ_U32(w + 0x14);
        u32 t = pj_find_rival(w, c);
        u32 a, m, tb, a1, a2, b;
        s32 k;
        f32 m44[12], m14[12];
        f32 x, y, z, z0, g;

        if (t == 0) return pj_tail(p, 0xF0);
        a = PJ_U32(t + 0x114);
        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(w + 0x1C), PJ_S16(w + 0x1E)));
        PSMTXIdentity(m44);
        a2 = 0x4000u - PJ_U32(w + 0x28);
        a1 = PJ_U32(t + 0x1AC) + PJ_U32(w + 0x24);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x58, PJ_SIN(tb, a2), PJ_COS(tb, a2));
        PSMTXConcat(m14, m44, m44);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x59, PJ_SIN(tb, a1), PJ_COS(tb, a1));
        PSMTXConcat(m14, m44, m44);
        /* posición: hueco + desplazamiento girado por b; la y es w+0x70 + la del suelo */
        b = 0x8000u - PJ_U32(t + 0x1AC) + PJ_U32(w + 0x24);
        tb = lbl_8027703C.v;
        x = PPC_FADDS(PJ_F32(m + 0xC),
                      PPC_FMADDS(PJ_F32(w + 0x6C), PJ_COS(tb, b), PPC_FMULS(PJ_F32(w + 0x74), PJ_SIN(tb, b))));
        z0 = PJ_F32(m + 0x2C);
        g = fn_80062090();
        tb = lbl_8027703C.v;
        y = PPC_FADDS(PJ_F32(w + 0x70), g);
        z = PPC_FADDS(z0, PPC_FMADDS(PJ_F32(w + 0x6C), -PJ_SIN(tb, b), PPC_FMULS(PJ_F32(w + 0x74), PJ_COS(tb, b))));
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXCopy(m44, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        /* velocidad: (w+0x38 · sen b) · sen a2, w+0x38 · -cos a2, (w+0x38 · cos b) · sen a2, con a2 = w+0x28 */
        b = 0x8000u - PJ_U32(t + 0x1AC) + PJ_U32(w + 0x24);
        a2 = PJ_U32(w + 0x28);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x54) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_SIN(tb, b)), PJ_SIN(tb, a2));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x58) = PPC_FMULS(PJ_F32(w + 0x38), -PJ_COS(tb, a2));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x5C) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_COS(tb, b)), PJ_SIN(tb, a2));
        PJ_U32(w + 0x2C) = 0x8000u - PJ_U32(t + 0x1AC) + PJ_U32(w + 0x24);
        PJ_U32(w + 0x30) = PJ_U32(w + 0x28);
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        pj_colpt(p, m, lbl_8027AF30.v);
        k = PJ_S32(w + 0xBC);
        if (k != 0) {
            if (k == 1) {
                pj_msg480(c, k, PJ_U32(w + 0xC), PJ_U32(w + 0xD4), p, t);
                PJ_U32(w + 0x78) = ((gu32*)(lbl_8022342C + 0x860))->v;
                PJ_U32(w + 0xD4) = ((gu32*)(lbl_8022342C + 0x864))->v;
            }
            PJ_S32(w + 0xBC) = 0;
        }
        PJ_S32(w + 0xC0) = 0;
        PJ_S32(w + 0xC4) = 0;
        break;
    }
    case 0xA: {
        s32 f = PJ_S32(w + 0xC0);
        u32 c = PJ_U32(w + 0x4);
        u32 g;
        s32 k;

        if (f != 0) {
            fn_8014122C(DP(void, w));
            PJ_S32(w + 0xC0) = 0;
        }
        k = PJ_S32(w + 0xBC);
        if (k != 0) {
            if (k == 1) pj_msg480(c, k, PJ_U32(w + 0xC), PJ_U32(w + 0xD4), 0, p);
            PJ_S32(w + 0xBC) = 0;
        }
        fn_8010C448(DP(void, w));
        g = PJ_U32(w + 0x94);
        if (g != 0 && PJ_S32(w + 0xC4) != 0) {
            psKillFamily(PJ_U16(g + 0x1C), PJ_U8(g + 0x19));
            PJ_S32(w + 0xC4) = 0;
        }
        break;
    }
    case 0xEF:
    case 0xF0:
    case 0xF1:
        return pj_tail(p, st);
    default:
        break;
    }
    return 0;
}

/* RKO (14/10/26 19:34) — T5.64: fn_801356E8 (3686 llamadas como stub, tipo 0x34 de lbl_80213490), desde el asm: proyectil
 * que persigue un hueco al azar del rival. 0: nace en el hueco w+0x1C/+0x1E del dueño c (posición = hueco +
 * desplazamiento girado por a1 = w+0x24 - c+0x1B0, JObj con +0xE8 = K·(0x4000 - w+0x28), +0x38 = K·a1 y la matriz
 * identidad), fn_8010C47C(w, 1.0, 0), el punto 0 de la colisión, velocidad w+0x38 en una dirección al azar (g1 =
 * -c+0x1B0 + (0x600 + azar(0..0x3FF))·16, g2 = (0x480 + azar(0..0x37F))·16), giros por frame al azar ±40° en w+0x60 y
 * w+0x64, fn_80108674(0, 0, 0, 0), w+0x34 = 0 (escala), w+0xC8 = 0.02, w+0xE0 = posición, w+0xBC = 0, w+0xC0 = azar
 * -5..4 y w+0xC4 = 0. 0xA: elige un hueco al azar de lbl_80205088 (3, 4, 5, 6, 8, 9, 12, 13) en lbl_80277410, gira
 * hacia él (fn_80042254/fn_800421C4 del vector desde el punto +0x50/+0x60/+0x70 de JObj+0xA8 hasta el hueco del rival
 * c+0x40; ±0x444 por frame), frena (·0.85), avanza y crece (w+0xC8 ·= 1.05 en doble, w+0x34 += w+0xC8) hasta 1.0 (fcmpo
 * con cror: con NaN no), y entonces 0xB con w+0xBC = 8 + azar(0..11) frames y w+0xE0 = posición; fn_80108674(0,
 * w+0x34 ×3). 0xB: gira igual, la posición es w+0xE0 con la y + tabla[(fctiwz(65536/360 · w+0xC4) + 2) & 0xFFFC] y
 * w+0xC4 += w+0xC0, hasta agotar w+0xBC (→ 0xC). 0xC: gira, velocidad por los ángulos y → 0xD (avance). 0x1E/0x1F y
 * 0x23/0x24 caídas, 0x28/0x29 rebote (como fn_80137844), 0x3C se apaga, 0xEF/0xF0/0xF1 fin común. */
extern const gf32 lbl_8027AD40;  /* 0.02 */
extern const gf32 lbl_8027AD44;  /* 0.85 */
extern const gf64 lbl_8027AD48;  /* 1.05 */
extern const gf64 lbl_8027AD50;  /* 1.0 */
extern u8 lbl_80205088[];        /* s16[8]: huecos que persigue (3, 4, 5, 6, 8, 9, 12, 13) */
extern gs32 lbl_80277410;        /* hueco elegido */
s32 fn_800421C4(gf32* v);                              /* chr_phys.c: inclinación de un vector */
void fn_80108674(s32 i, f32 x, f32 y, f32 z);          /* eft_proj.c */
s32 fn_801356E8(void* proj);

/* giro por frame al azar: (azar(0..0x4F) - 0x28) grados → fctiwz(·65536/360) · 2π/65536 */
static f32 pj_turn80(void) {
    s32 n = (s32)((HSD_Rand() & 0xFFFFu) * 0x50u) / 0x10000 - 0x28;

    return PPC_FMULS(lbl_8027AD28.v, PJ_I2F(PPC_FCTIWZ(PPC_FMULS(lbl_8027AD3C.v, PJ_I2F(n)))));
}

/* giro por frame al azar: -(40 + azar(0..19)) grados */
static f32 pj_turn40(void) {
    s32 n = (s32)((HSD_Rand() & 0xFFFFu) * 0x14u) / 0x10000;

    return PPC_FMULS(lbl_8027AD28.v, PJ_I2F(PPC_FCTIWZ(PPC_FMULS(lbl_8027AD3C.v, PJ_I2F(-(n + 0x28))))));
}

/* persecución: vector desde el punto +0x50/+0x60/+0x70 de (modelo w+0x14)+0x3C → +0xA8 hasta el hueco slot del rival
 * c+0x40; da = (s16)(ángulo XZ + w+0x2C) y db = (s16)(0x4000 - inclinación - w+0x30), limitados a ±0x444; w+0x2C -= da,
 * w+0x30 += db, p+0x30 = -w+0x2C y el JObj del modelo mdl gira lo mismo (+0x38 y +0xE8 -= K·d, fnmsubs) */
static void pj_home_56e8(u32 p, u32 w, u32 c, u32 mdl, s32 slot) {
    gf32 d[3];
    u32 a = PJ_U32(PJ_U32(c + 0x40) + 0x114);
    u32 m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), slot, -1));
    f32 mx = PJ_F32(m + 0xC), my = PJ_F32(m + 0x1C), mz = PJ_F32(m + 0x2C);
    u32 k = PJ_U32(PJ_U32(PJ_U32(w + 0x14) + 0x3C) + 0xA8);
    u32 j;
    s32 da, db;

    d[0].v = PPC_FSUBS(PJ_F32(k + 0x50), mx);
    d[1].v = PPC_FSUBS(PJ_F32(k + 0x60), my);
    d[2].v = PPC_FSUBS(PJ_F32(k + 0x70), mz);
    da = (s16)((u32)fn_80042254(d) + PJ_U32(w + 0x2C));
    db = (s16)(0x4000u - (u32)fn_800421C4(d) - PJ_U32(w + 0x30));
    if (da > 0x444) {
        da = 0x444;
    } else if (da < -0x444) {
        da = -0x444;
    }
    if (db > 0x444) {
        db = 0x444;
    } else if (db < -0x444) {
        db = -0x444;
    }
    PJ_U32(w + 0x2C) = PJ_U32(w + 0x2C) - (u32)da;
    PJ_U32(w + 0x30) = PJ_U32(w + 0x30) + (u32)db;
    PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
    j = PJ_U32(mdl + 0x3C);
    PJ_F32(j + 0x38) = PPC_FNMSUBS(lbl_8027AD28.v, PJ_I2F(da), PJ_F32(j + 0x38));
    j = PJ_U32(mdl + 0x3C);
    PJ_F32(j + 0xE8) = PPC_FNMSUBS(lbl_8027AD28.v, PJ_I2F(db), PJ_F32(j + 0xE8));
    PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
    PJ_U32(PJ_U32(mdl + 0x3C) + 0xB4) |= 4;
}

s32 fn_801356E8(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 st = PJ_S32(p + 0xB8);

    switch (st) {
    case 0: {
        u32 c = PJ_U32(w + 0x4);
        u32 mdl = PJ_U32(w + 0x14);
        u32 a = PJ_U32(c + 0x114);
        u32 m, tb, a1, a2, g1, g2, r;
        f32 m6c[12];
        f32 sn, cs, x, y, z, e8;
        s32 n;

        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(w + 0x1C), PJ_S16(w + 0x1E)));
        PSMTXIdentity(m6c);
        a2 = 0x4000u - PJ_U32(w + 0x28);
        a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        e8 = PPC_FMULS(lbl_8027AD28.v, PJ_I2F(a2));
        PJ_F32(PJ_U32(mdl + 0x3C) + 0xE8) = e8;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x38) = PPC_FMULS(lbl_8027AD28.v, PJ_I2F(a1));
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x250) = lbl_8027AD2C.v;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0xB4) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x21C) |= 4;
        /* posición: hueco + desplazamiento w+0x6C..0x74 girado en y por a1 (relectura) */
        a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        tb = lbl_8027703C.v;
        sn = PJ_SIN(tb, a1);
        cs = PJ_COS(tb, a1);
        y = PPC_FADDS(PJ_F32(m + 0x1C), PJ_F32(w + 0x70));
        x = PPC_FADDS(PJ_F32(m + 0xC), PPC_FMADDS(PJ_F32(w + 0x6C), cs, PPC_FMULS(PJ_F32(w + 0x74), sn)));
        z = PPC_FADDS(PJ_F32(m + 0x2C), PPC_FMADDS(PJ_F32(w + 0x6C), -sn, PPC_FMULS(PJ_F32(w + 0x74), cs)));
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXCopy(m6c, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        PJ_U32(w + 0x2C) = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        PJ_U32(w + 0x30) = PJ_U32(w + 0x28);
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        fn_8010C47C(DP(void, w), lbl_8027AD38.v, 0);
        pj_colpt(p, m, lbl_8027AD2C.v);
        /* dirección al azar: g1 = -c+0x1B0 + (0x600 + azar)·16, g2 = (0x480 + azar)·16 */
        r = HSD_Rand();
        g1 = 0u - PJ_U32(c + 0x1B0) + (((u32)((s32)((r << 10) & 0x03FFFC00u) / 0x10000) + 0x600u) << 4);
        n = (s32)((HSD_Rand() & 0xFFFFu) * 0x380u) / 0x10000;
        g2 = ((u32)n + 0x480u) << 4;
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x54) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_SIN(tb, g1)), PJ_SIN(tb, g2));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x58) = PPC_FMULS(PJ_F32(w + 0x38), -PJ_COS(tb, g2));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x5C) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_COS(tb, g1)), PJ_SIN(tb, g2));
        PJ_F32(w + 0x60) = pj_turn80();
        PJ_F32(w + 0x64) = pj_turn80();
        fn_80108674(0, lbl_8027AD2C.v, lbl_8027AD2C.v, lbl_8027AD2C.v);
        PJ_F32(w + 0x34) = lbl_8027AD2C.v;
        PJ_F32(w + 0xC8) = lbl_8027AD40.v;
        PJ_F32(w + 0xE0) = PJ_F32(w + 0x3C);
        PJ_F32(w + 0xE4) = PJ_F32(w + 0x40);
        PJ_F32(w + 0xE8) = PJ_F32(w + 0x44);
        PJ_S32(w + 0xBC) = 0;
        PJ_S32(w + 0xC0) = (s32)((HSD_Rand() & 0xFFFFu) * 0xAu) / 0x10000 - 5;
        PJ_S32(w + 0xC4) = 0;
        break;
    }
    case 0xA: {
        u32 c = PJ_U32(w + 0x4);
        u32 mdl = PJ_U32(w + 0x14);
        s32 i, slot;
        f32 v;

        i = (s32)((HSD_Rand() << 3) & 0x7FFF8u) / 0x10000;
        slot = PJ_S16(GADDR(lbl_80205088) + ((u32)i << 1));
        lbl_80277410.v = slot;
        pj_home_56e8(p, w, c, mdl, slot);
        PJ_F32(w + 0x54) = PPC_FMULS(PJ_F32(w + 0x54), lbl_8027AD44.v);
        PJ_F32(w + 0x58) = PPC_FMULS(PJ_F32(w + 0x58), lbl_8027AD44.v);
        PJ_F32(w + 0x5C) = PPC_FMULS(PJ_F32(w + 0x5C), lbl_8027AD44.v);
        fn_8010C448(DP(void, w));
        PJ_F32(w + 0xC8) = PPC_FRSP(pj_dmul(PJ_F32(w + 0xC8), lbl_8027AD48.v));
        PJ_F32(w + 0x34) = PPC_FADDS(PJ_F32(w + 0x34), PJ_F32(w + 0xC8));
        if ((f64)PJ_F32(w + 0x34) >= lbl_8027AD50.v) {
            PJ_F32(w + 0x34) = lbl_8027AD38.v;
            PJ_S32(p + 0xB8) = 0xB;
            PJ_S32(w + 0xBC) = (s32)((HSD_Rand() & 0xFFFFu) * 0xCu) / 0x10000 + 8;
            PJ_F32(w + 0xE0) = PJ_F32(w + 0x3C);
            PJ_F32(w + 0xE4) = PJ_F32(w + 0x40);
            PJ_F32(w + 0xE8) = PJ_F32(w + 0x44);
        }
        v = PJ_F32(w + 0x34);
        fn_80108674(0, v, v, v);
        break;
    }
    case 0xB: {
        u32 c = PJ_U32(w + 0x4);
        u32 mdl = PJ_U32(w + 0x14);
        u32 tb;
        f32 x, y, z;
        s32 o;

        pj_home_56e8(p, w, c, mdl, lbl_80277410.v);
        /* posición = w+0xE0 con la y desplazada por la tabla de senos en fctiwz(65536/360 · w+0xC4) */
        x = PJ_F32(w + 0xE0);
        tb = lbl_8027703C.v;
        y = PJ_F32(w + 0xE4);
        z = PJ_F32(w + 0xE8);
        o = PPC_FCTIWZ(PPC_FMULS(lbl_8027AD3C.v, PJ_I2F(PJ_U32(w + 0xC4))));
        y = PPC_FADDS(y, PJ_F32(tb + (((u32)o + 2u) & 0xFFFCu)));
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PJ_U32(w + 0xC4) = PJ_U32(w + 0xC4) + PJ_U32(w + 0xC0);
        PJ_U32(w + 0xBC) = PJ_U32(w + 0xBC) - 1;
        if (PJ_S32(w + 0xBC) <= 0) PJ_S32(p + 0xB8) = 0xC;
        break;
    }
    case 0xC: {
        u32 c = PJ_U32(w + 0x4);
        u32 mdl = PJ_U32(w + 0x14);
        u32 a, b, tb;

        pj_home_56e8(p, w, c, mdl, lbl_80277410.v);
        a = PJ_U32(w + 0x2C);
        b = PJ_U32(w + 0x30);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x54) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_SIN(tb, a)), PJ_SIN(tb, b));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x58) = PPC_FMULS(PJ_F32(w + 0x38), -PJ_COS(tb, b));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x5C) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_COS(tb, a)), PJ_SIN(tb, b));
        PJ_S32(p + 0xB8) = 0xD;
        break;
    }
    case 0xD:
        fn_8010C448(DP(void, w));
        break;
    case 0x1E:
        PJ_F32(w + 0x54) = lbl_8027AD2C.v;
        PJ_F32(w + 0x58) = lbl_8027AD2C.v;
        PJ_F32(w + 0x5C) = lbl_8027AD2C.v;
        PJ_F32(w + 0x88) = lbl_8027AD2C.v;
        PJ_F32(w + 0x84) = PPC_FDIVS(PPC_FMULS(lbl_8027AD58.v, PJ_I2F(HSD_Rand())), lbl_8027AD5C.v);
        PJ_F32(w + 0x8C) = lbl_8027AD2C.v;
        PJ_F32(w + 0x90) = lbl_8027AD2C.v;
        PJ_S32(p + 0xB8) = 0x1F;
        /* fall through */
    case 0x1F:
        fn_8010C084(DP(void, w));
        fn_80107314(DP(u8, p));
        fn_801080FC(0, lbl_8027AD60.v, 2);
        break;
    case 0x23: {
        /* caída: giro d = (s16) azar, velocidad hacia atrás · (0.25 + azar·0.25/65536, en doble) y giro por frame */
        u32 mdl = PJ_U32(w + 0x14);
        u32 tb, a;
        s32 d;
        f64 k;
        f32 f;

        d = (s32)(HSD_Rand() << 16) / 0x10000;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x38) = PPC_FMULS(lbl_8027AD28.v, PJ_I2F(d));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
        PJ_U32(w + 0x2C) = PJ_U32(w + 0x2C) + (u32)d;
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        k = pj_dmul(lbl_8027AD68.v, (f64)(s32)HSD_Rand());
        a = PJ_U32(w + 0x2C);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x54) = PPC_FMULS(PJ_F32(w + 0x38), PJ_SIN(tb, a));
        k = pj_ddiv(k, lbl_8027AD70.v);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x5C) = PPC_FMULS(PJ_F32(w + 0x38), PJ_COS(tb, a));
        f = PPC_FRSP(pj_dadd(lbl_8027AD68.v, k));
        PJ_F32(w + 0x54) = PPC_FMULS(PJ_F32(w + 0x54), f);
        PJ_F32(w + 0x5C) = PPC_FMULS(PJ_F32(w + 0x5C), f);
        PJ_F32(w + 0x54) = -PJ_F32(w + 0x54);
        PJ_F32(w + 0x5C) = -PJ_F32(w + 0x5C);
        PJ_F32(w + 0x60) = pj_turn40();
        PJ_S32(p + 0xB8) = 0x24;
    }
    /* fall through */
    case 0x24: {
        u32 mdl = PJ_U32(w + 0x14);

        fn_8010C084(DP(void, w));
        pj_spin(mdl, 0x250, PJ_F32(w + 0x60));
        fn_80107314(DP(u8, p));
        fn_801080FC(0, lbl_8027AD60.v, 2);
        break;
    }
    case 0x28: {
        /* rebote: rapidez w+0x38 (con 0x1000 en p+0x10, partículas del hueco 4 y sonido; si no, la mitad), caída
         * (+0x84..+0x90), giro d al azar, velocidad hacia atrás · (0.25 + azar·0.25/65536) y giro por frame */
        u32 mdl = PJ_U32(w + 0x14);
        f32 sp, k, f;
        s32 d;
        u32 tb, a;

        if (PJ_U32(p + 0x10) & 0x1000) {
            fn_8010BF54(DP(void, p), 4);
            sound_queue_add(0x300, 0x20E, 0x7F00, 0, 0);
            sp = PJ_F32(w + 0x38);
        } else {
            sp = PPC_FMULS(lbl_8027AD78.v, PJ_F32(w + 0x38));
        }
        PJ_F32(w + 0x84) = lbl_8027AD2C.v;
        PJ_F32(w + 0x88) = lbl_8027AD2C.v;
        PJ_F32(w + 0x8C) = lbl_8027AD2C.v;
        PJ_F32(w + 0x90) = PPC_FMULS(lbl_8027AD7C.v, sp);
        d = (s32)((HSD_Rand() & 0xFFFFu) * 0x2AAAu) / 0x10000 - 0x1555;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x38) = PPC_FMULS(lbl_8027AD28.v, PJ_I2F(d));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
        PJ_U32(w + 0x2C) = PJ_U32(w + 0x2C) + (u32)d;
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        k = PPC_FMULS(lbl_8027AD80.v, PJ_I2F(HSD_Rand()));
        a = PJ_U32(w + 0x2C);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x54) = PPC_FMULS(sp, PJ_SIN(tb, a));
        f = PPC_FDIVS(k, lbl_8027AD5C.v);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x5C) = PPC_FMULS(sp, PJ_COS(tb, a));
        f = PPC_FADDS(lbl_8027AD80.v, f);
        PJ_F32(w + 0x54) = PPC_FMULS(PJ_F32(w + 0x54), f);
        PJ_F32(w + 0x5C) = PPC_FMULS(PJ_F32(w + 0x5C), f);
        PJ_F32(w + 0x54) = -PJ_F32(w + 0x54);
        PJ_F32(w + 0x5C) = -PJ_F32(w + 0x5C);
        PJ_F32(w + 0x60) = pj_turn40();
        PJ_S32(p + 0xB8) = 0x29;
    }
    /* fall through */
    case 0x29: {
        u32 mdl = PJ_U32(w + 0x14);

        fn_8010C084(DP(void, w));
        pj_spin(mdl, 0x250, PJ_F32(w + 0x60));
        fn_80107314(DP(u8, p));
        fn_801080FC(4, lbl_8027AD2C.v, 1);
        fn_801080FC(0, lbl_8027AD60.v, 2);
        break;
    }
    case 0x3C:
        fn_8010C47C(DP(void, w), lbl_8027AD84.v, 0);
        break;
    case 0xEF:
    case 0xF0:
    case 0xF1:
        return pj_tail(p, st);
    default:
        break;
    }
    return 0;
}

/* RKO (15/10/26 14:25) — T5.65: los cuatro manejadores por tipo de lbl_80213490 que quedaban en stub, desde el asm
 * (llamados desde fn_8010742C+0x77; devuelven 1 = borrar el proyectil). Comparten con los de arriba el arranque en el hueco
 * del dueño (giros x/y del JObj del modelo, posición con el desplazamiento w+0x6C..0x74 girado, velocidad por los ángulos:
 * pj_vel_6b10) y el fin común (pj_tail).
 *  - fn_8013894C (tipo 0xA; 1126 llamadas como stub en T5.64): nace en el hueco w+0x1C/+0x1E (giro z +0x19C a 0;
 *    fn_8010C47C(w, 1.0, 1); bit 0x80 en el modelo; w+0x64 = 0.349) (0); persigue el hueco w+0xBC del rival del dueño
 *    (c+0x954 o, si es 0, c+0x40), ±0x71C por frame, frenando según lo que gira (w+0x38 - w+0x38/90 · grados del mayor
 *    giro), con el giro z del JObj (+0x1A4) acercándose de 0x16C en 0x16C a 65536/360 · w+0xC0, el giro x (+0x254 +=
 *    w+0x64), fn_8010C448, fn_80107314 y fn_801080FC(4..7, 0.0, 1) (0xA); en el suelo, y = suelo + 3 (en doble) y +0x254 =
 *    π/4 (0xF → 0xEE); rebota (0x28 → 0x29: caída 40/0/0/7·w+0x38 y giro por frame (20 - azar(0..39)) grados); 0x32 y
 *    0x3C no hacen nada.
 *  - fn_80139E3C (tipo 6): sin w (todo por p): nace en el hueco p+0xE0/+0xE2 girado Y por w+0x24 - +0x1B0 + 0x8000, con un
 *    generador (banco p+0xCC + 4, id 0, escala 2.0) en la posición más el desplazamiento p+0x168..0x170 y fn_80070CE8(m, 1)
 *    (0); sigue al hueco (0xA); 0xF: generador id 2 en el hueco 4 del modelo (JObj +0x378) y 0xEE.
 *  - fn_8013C0A4 (tipo 9) y fn_8013D078 (tipo 8): el mismo código; el de tipo 8 además gira en x (+0x254 += w+0x64, con
 *    w+0x64 = 0.5236 al nacer) en 0xA, 0xB, 0xF y 0x14. Nacen como fn_8013ED4C (giro z a 0; fn_8010C47C(w, 1.0, 1)) y eligen
 *    objetivo: el rival c+0x40 en w+0xBC, o, si el dueño no puede (c+0x12C bit 0x400000, rival +0x2F0 > 0, bit 0x40000 de
 *    rival+0x128, o bits 0x30000 del dueño sin el 0x08000000 del rival), w+0xBC = 0 y un punto a 500 delante de la cabeza
 *    (hueco 6, JObj +0x4E0) (0). 0xA: persigue el hueco 5 del objetivo (±0x38E/±0x222 por frame; 0xB si los dos cupieron o
 *    a los 60 frames); 0xB: corrige cada 4 frames (0xF si se sale de ±0xE38/±0xAAA); si el objetivo deja de valer (pj_lost_c0a4)
 *    va al punto bajo su hueco 5 (y = suelo - 20, en doble) en 0x14, que persigue hasta que los dos giros caben (0xF). Sin
 *    combate (GameCfg +0x221C → +0x14 = 0) → 0xF. 0x28 → 0x29 rebote (con 0x1000 en p+0x10, fn_8010BF54(p, 0) y sonido) y
 *    0x3C se apaga (fn_8010C47C(w, -0.05, 1)). */
extern const gf32 lbl_8027ADD0;  /* 0.34898064 */
extern const gf32 lbl_8027ADD4;  /* 360/65536 */
extern const gf32 lbl_8027ADD8;  /* 90.0 */
extern const gf32 lbl_8027ADDC;  /* 65536/2π */
extern const gf64 lbl_8027ADE0;  /* 3.0 */
extern const gf32 lbl_8027ADE8;  /* π/4 */
extern const gf32 lbl_8027ADEC;  /* 40.0 */
extern const gf32 lbl_8027ADF0;  /* 4.0 */
extern const gf32 lbl_8027AE10;  /* 0.0 */
extern const gf32 lbl_8027AE14;  /* 2.0 */
extern const gf32 lbl_8027AE70;  /* 2π/65536 */
extern const gf32 lbl_8027AE74;  /* 0.0 */
extern const gf32 lbl_8027AE78;  /* 1.0 */
extern const gf64 lbl_8027AE80;  /* 500.0 */
extern const gf32 lbl_8027AE88;  /* 360/65536 */
extern const gf32 lbl_8027AE8C;  /* 90.0 */
extern const gf64 lbl_8027AE90;  /* 20.0 */
extern const gf32 lbl_8027AE98;  /* 0.5 */
extern const gf32 lbl_8027AE9C;  /* 7.0 */
extern const gf32 lbl_8027AEA0;  /* π/2 */
extern const gf32 lbl_8027AEA4;  /* 0.25 */
extern const gf32 lbl_8027AEA8;  /* 65536.0 */
extern const gf32 lbl_8027AEAC;  /* 65536/360 */
extern const gf32 lbl_8027AEB0;  /* -0.05 */
extern const gf32 lbl_8027AEC0;  /* 0.5236 */
void fn_80070CE8(void* m, s32 x);                      /* modeldyn.c */
s32 fn_8013894C(void* proj);
s32 fn_80139E3C(void* proj);
s32 fn_8013C0A4(void* proj);
s32 fn_8013D078(void* proj);

/* velocidad w+0x54..0x5C = sp · (sin a · sin b, -cos b, cos a · sin b), con la tabla releída en cada componente */
static void pj_vel_sp(u32 w, f32 sp, u32 a, u32 b) {
    u32 tb = lbl_8027703C.v;

    PJ_F32(w + 0x54) = PPC_FMULS(PPC_FMULS(sp, PJ_SIN(tb, a)), PJ_SIN(tb, b));
    tb = lbl_8027703C.v;
    PJ_F32(w + 0x58) = PPC_FMULS(sp, -PJ_COS(tb, b));
    tb = lbl_8027703C.v;
    PJ_F32(w + 0x5C) = PPC_FMULS(PPC_FMULS(sp, PJ_COS(tb, a)), PJ_SIN(tb, b));
}

/* |K·d| del giro de mayor valor absoluto (d1 si |d1| > |d2|, si no d2; los dos caben en s16): los grados que gira */
static f32 pj_deg_max(f32 k, s32 d1, s32 d2) {
    s32 a1 = d1 < 0 ? -d1 : d1;
    s32 a2 = d2 < 0 ? -d2 : d2;

    return fabsf(PPC_FMULS(k, PJ_I2F(a1 > a2 ? d1 : d2)));
}

/* arranque de los tipos 0xA, 8 y 9 en el hueco w+0x1C/+0x1E del dueño c: giros x (+0xE8 = K·(0x4000 - w+0x28)) e y (+0x38
 * = K·(w+0x24 - +0x1B0)) del JObj del modelo, giro z (+zoff) = z0 y bits 4; posición = hueco + desplazamiento girado; la
 * identidad al JObj (+0x74, bit 0x20); velocidad; w+0x2C/+0x30 = ángulos, p+0x30 = -w+0x2C, p+0x34/+0x38 = 0 y
 * fn_8010C47C(w, one, 1). Devuelve la matriz del hueco (dirección de consola) */
static u32 pj_start_slot(u32 p, u32 w, u32 c, u32 mdl, u32 zoff, f32 k, f32 z0, f32 one) {
    u32 a = PJ_U32(c + 0x114);
    u32 m, tb, a1, a2;
    f32 mtx[12];
    f32 sn, cs, x, y, z;

    m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(w + 0x1C), PJ_S16(w + 0x1E)));
    PSMTXIdentity(mtx);
    a2 = 0x4000u - PJ_U32(w + 0x28);
    a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
    PJ_F32(PJ_U32(mdl + 0x3C) + 0xE8) = PPC_FMULS(k, PJ_I2F(a2));
    PJ_F32(PJ_U32(mdl + 0x3C) + 0x38) = PPC_FMULS(k, PJ_I2F(a1));
    PJ_F32(PJ_U32(mdl + 0x3C) + zoff) = z0;
    PJ_U32(PJ_U32(mdl + 0x3C) + 0xB4) |= 4;
    PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
    PJ_U32(PJ_U32(mdl + 0x3C) + 0x168) |= 4;
    a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
    tb = lbl_8027703C.v;
    sn = PJ_SIN(tb, a1);
    cs = PJ_COS(tb, a1);
    y = PPC_FADDS(PJ_F32(m + 0x1C), PJ_F32(w + 0x70));
    x = PPC_FADDS(PJ_F32(m + 0xC), PPC_FMADDS(PJ_F32(w + 0x6C), cs, PPC_FMULS(PJ_F32(w + 0x74), sn)));
    z = PPC_FADDS(PJ_F32(m + 0x2C), PPC_FMADDS(PJ_F32(w + 0x6C), -sn, PPC_FMULS(PJ_F32(w + 0x74), cs)));
    PJ_F32(w + 0x3C) = x;
    PJ_F32(w + 0x40) = y;
    PJ_F32(w + 0x44) = z;
    PSMTXCopy(mtx, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
    PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
    pj_vel_6b10(w, PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0), PJ_U32(w + 0x28));
    PJ_U32(w + 0x2C) = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
    PJ_U32(w + 0x30) = PJ_U32(w + 0x28);
    PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
    PJ_U32(p + 0x34) = 0;
    PJ_U32(p + 0x38) = 0;
    fn_8010C47C(DP(void, w), one, 1);
    return m;
}

s32 fn_8013894C(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 st = PJ_S32(p + 0xB8);

    switch (st) {
    case 0: {
        u32 c = PJ_U32(w + 0x4);
        u32 mdl = PJ_U32(w + 0x14);
        u32 m = pj_start_slot(p, w, c, mdl, 0x19C, lbl_8027ADB0.v, lbl_8027AD9C.v, lbl_8027AD98.v);

        PJ_U32(mdl + 0x0) |= 0x80;
        pj_colpt(p, m, lbl_8027AD9C.v);
        PJ_F32(w + 0x64) = lbl_8027ADD0.v;
        break;
    }
    case 0xA: {
        /* persecución del hueco w+0xBC del rival: v = JObj del modelo - hueco, d1/d2 (s16) limitados a ±0x71C */
        u32 c = PJ_U32(w + 0x4);
        u32 mdl = PJ_U32(w + 0x14);
        u32 rv = PJ_U32(c + 0x954);
        u32 jo, k, j;
        gf32 v[3];
        f32 tx, ty, tz, deg, sp;
        s32 d1, d2, cur, tgt;

        if (rv == 0) rv = PJ_U32(c + 0x40);
        jo = PJ_U32(PJ_U32(PJ_U32(rv + 0x110) + 0x3C) + PJ_U32(w + 0xBC) * 0xB4u + 0xA8);
        tx = PJ_F32(jo + 0x50);
        ty = PJ_F32(jo + 0x60);
        tz = PJ_F32(jo + 0x70);
        k = PJ_U32(PJ_U32(PJ_U32(w + 0x14) + 0x3C) + 0xA8);
        v[0].v = PPC_FSUBS(PJ_F32(k + 0x50), tx);
        v[1].v = PPC_FSUBS(PJ_F32(k + 0x60), ty);
        v[2].v = PPC_FSUBS(PJ_F32(k + 0x70), tz);
        d1 = (s16)((u32)fn_80042254(v) + PJ_U32(w + 0x2C));
        d2 = (s16)(0x4000u - (u32)fn_800421C4(v) - PJ_U32(w + 0x30));
        if (d1 > 0x71C) {
            d1 = 0x71C;
        } else if (d1 < -0x71C) {
            d1 = -0x71C;
        }
        if (d2 > 0x71C) {
            d2 = 0x71C;
        } else if (d2 < -0x71C) {
            d2 = -0x71C;
        }
        /* frena según el mayor giro: w+0x38 - (w+0x38 / 90) · |grados| (fnmsubs) */
        deg = pj_deg_max(lbl_8027ADD4.v, d1, d2);
        sp = PJ_F32(w + 0x38);
        sp = PPC_FNMSUBS(PPC_FDIVS(sp, lbl_8027ADD8.v), deg, sp);
        PJ_U32(w + 0x2C) = PJ_U32(w + 0x2C) - (u32)d1;
        PJ_U32(w + 0x30) = PJ_U32(w + 0x30) + (u32)d2;
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        j = PJ_U32(mdl + 0x3C);
        PJ_F32(j + 0x38) = PPC_FNMSUBS(lbl_8027ADB0.v, PJ_I2F(d1), PJ_F32(j + 0x38));
        j = PJ_U32(mdl + 0x3C);
        PJ_F32(j + 0xE8) = PPC_FNMSUBS(lbl_8027ADB0.v, PJ_I2F(d2), PJ_F32(j + 0xE8));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0xB4) |= 4;
        pj_vel_sp(w, sp, PJ_U32(w + 0x2C), PJ_U32(w + 0x30));
        /* giro z: fctiwz(65536/2π · +0x1A4) se acerca de 0x16C en 0x16C a fctiwz(65536/360 · w+0xC0) */
        j = PJ_U32(mdl + 0x3C);
        cur = PPC_FCTIWZ(PPC_FMULS(lbl_8027ADDC.v, PJ_F32(j + 0x1A4)));
        tgt = PPC_FCTIWZ(PPC_FMULS(lbl_8027ADC0.v, PJ_I2F(PJ_U32(w + 0xC0))));
        if (cur < tgt) {
            cur = ((s32)((u32)cur + 0x16Cu) > tgt) ? tgt : (s32)((u32)cur + 0x16Cu);
        } else if (cur > tgt) {
            cur = ((s32)((u32)cur - 0x16Cu) < tgt) ? tgt : (s32)((u32)cur - 0x16Cu);
        }
        PJ_F32(j + 0x1A4) = PPC_FMULS(lbl_8027ADB0.v, PJ_I2F(cur));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x168) |= 4;
        pj_spin(mdl, 0x254, PJ_F32(w + 0x64));
        fn_8010C448(DP(void, w));
        fn_80107314(DP(u8, p));
        fn_801080FC(4, lbl_8027AD9C.v, 1);
        fn_801080FC(5, lbl_8027AD9C.v, 1);
        fn_801080FC(6, lbl_8027AD9C.v, 1);
        fn_801080FC(7, lbl_8027AD9C.v, 1);
        break;
    }
    case 0xF: {
        /* en el suelo: y = suelo + 3.0 (fadd en doble), giro x π/4 y 0xEE */
        u32 mdl = PJ_U32(w + 0x14);
        f32 g = fn_80062090();

        PJ_F32(w + 0x40) = PPC_FRSP(pj_dadd(lbl_8027ADE0.v, g));
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x254) = lbl_8027ADE8.v;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x21C) |= 4;
        PJ_S32(p + 0xB8) = 0xEE;
        break;
    }
    case 0x28: {
        /* rebote: caída (40, 0, 0, 7·w+0x38) y giro por frame K·fctiwz(65536/360 · (20 - azar(0..39))) */
        s32 n;

        PJ_F32(w + 0x84) = lbl_8027ADEC.v;
        PJ_F32(w + 0x88) = lbl_8027AD9C.v;
        PJ_F32(w + 0x8C) = lbl_8027AD9C.v;
        PJ_F32(w + 0x90) = PPC_FMULS(lbl_8027ADAC.v, PJ_F32(w + 0x38));
        n = 0x14 - (s32)((HSD_Rand() & 0xFFFFu) * 0x28u) / 0x10000;
        PJ_F32(w + 0x64) = PPC_FMULS(lbl_8027ADB0.v, PJ_I2F(PPC_FCTIWZ(PPC_FMULS(lbl_8027ADC0.v, PJ_I2F(n)))));
        PJ_S32(p + 0xB8) = 0x29;
    }
    /* fall through */
    case 0x29: {
        u32 mdl = PJ_U32(w + 0x14);

        fn_8010C084(DP(void, w));
        pj_spin(mdl, 0x254, PJ_F32(w + 0x64));
        fn_80107314(DP(u8, p));
        fn_801080FC(0, lbl_8027ADF0.v, 2);
        break;
    }
    case 0xEF:
    case 0xF0:
    case 0xF1:
        return pj_tail(p, st);
    default:
        break;
    }
    return 0;
}

s32 fn_80139E3C(void* proj) {
    u32 p = GADDR(proj);
    s32 st = PJ_S32(p + 0xB8);

    switch (st) {
    case 0: {
        u32 c = PJ_U32(p + 0xC8);
        u32 mdl = PJ_U32(p + 0xD8);
        u32 a = PJ_U32(c + 0x114);
        u32 m, tb, a1;
        f32 m50[12], m20[12];
        f32 sn, cs, x, y, z;
        void* g;

        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(p + 0xE0), PJ_S16(p + 0xE2)));
        PSMTXIdentity(m50);
        /* giro Y por el ángulo relativo + media vuelta */
        a1 = PJ_U32(p + 0xE8) - PJ_U32(c + 0x1B0) + 0x8000u;
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m20, 0x59, PJ_SIN(tb, a1), PJ_COS(tb, a1));
        PSMTXConcat(m20, m50, m50);
        /* posición: hueco + desplazamiento p+0x130..0x138 girado en y por p+0xE8 - +0x1B0 */
        a1 = PJ_U32(p + 0xE8) - PJ_U32(c + 0x1B0);
        tb = lbl_8027703C.v;
        sn = PJ_SIN(tb, a1);
        cs = PJ_COS(tb, a1);
        y = PPC_FADDS(PJ_F32(m + 0x1C), PJ_F32(p + 0x134));
        x = PPC_FADDS(PJ_F32(m + 0xC), PPC_FMADDS(PJ_F32(p + 0x130), cs, PPC_FMULS(PJ_F32(p + 0x138), sn)));
        z = PPC_FADDS(PJ_F32(m + 0x2C), PPC_FMADDS(PJ_F32(p + 0x130), -sn, PPC_FMULS(PJ_F32(p + 0x138), cs)));
        PJ_F32(p + 0x100) = x;
        PJ_F32(p + 0x104) = y;
        PJ_F32(p + 0x108) = z;
        PSMTXCopy(m50, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        PJ_U32(p + 0xF0) = PJ_U32(p + 0xE8) - PJ_U32(c + 0x1B0);
        PJ_U32(p + 0xF4) = PJ_U32(p + 0xEC);
        PJ_U32(p + 0x30) = 0u - PJ_U32(p + 0xF0);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        pj_colpt(p, m, lbl_8027AE10.v);
        /* generador (banco p+0xCC + 4, id 0) de escala 2.0 en la posición + desplazamiento p+0x168..0x170 girado */
        g = psCreateGeneratorID(PJ_S32(c + 0x978), (s32)PJ_U8(p + 0xCC) + 4, 0);
        if (g != NULL) {
            u32 srt = GADDR(psAddGeneratorAppSRT(g, 1));

            PJ_F32(srt + 0x24) = lbl_8027AE14.v;
            PJ_F32(srt + 0x28) = lbl_8027AE14.v;
            PJ_F32(srt + 0x2C) = lbl_8027AE14.v;
            a1 = PJ_U32(p + 0xE8) - PJ_U32(c + 0x1B0);
            tb = lbl_8027703C.v;
            sn = PJ_SIN(tb, a1);
            cs = PJ_COS(tb, a1);
            y = PPC_FADDS(y, PJ_F32(p + 0x16C));
            x = PPC_FADDS(x, PPC_FMADDS(PJ_F32(p + 0x168), cs, PPC_FMULS(PJ_F32(p + 0x170), sn)));
            z = PPC_FADDS(z, PPC_FMADDS(PJ_F32(p + 0x168), -sn, PPC_FMULS(PJ_F32(p + 0x170), cs)));
            PJ_F32(srt + 0x8) = x;
            PJ_F32(srt + 0xC) = y;
            PJ_F32(srt + 0x10) = z;
            PJ_U32(p + 0x158) = GADDR(g);
            PJ_U32(p + 0x160) = srt;
        }
        fn_80070CE8(DP(void, mdl), 1);
        break;
    }
    case 0xA: {
        u32 c = PJ_U32(p + 0xC8);
        u32 a = PJ_U32(c + 0x114);
        u32 m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(p + 0xE0), PJ_S16(p + 0xE2)));

        PJ_F32(p + 0x100) = PJ_F32(m + 0xC);
        PJ_F32(p + 0x104) = PJ_F32(m + 0x1C);
        PJ_F32(p + 0x108) = PJ_F32(m + 0x2C);
        break;
    }
    case 0xF: {
        /* generador id 2 en el hueco 4 del modelo (JObj +0x378) */
        u32 c = PJ_U32(p + 0xC8);
        u32 mdl = PJ_U32(p + 0xD8);
        void* g = psCreateGeneratorID(PJ_S32(c + 0x978), (s32)PJ_U8(p + 0xCC) + 4, 2);

        if (g != NULL) {
            u32 srt = GADDR(psAddGeneratorAppSRT(g, 1));
            u32 jo = PJ_U32(PJ_U32(mdl + 0x3C) + 0x378);

            PJ_F32(srt + 0x8) = PJ_F32(jo + 0x50);
            PJ_F32(srt + 0xC) = PJ_F32(jo + 0x60);
            PJ_F32(srt + 0x10) = PJ_F32(jo + 0x70);
            PJ_U32(p + 0x15C) = GADDR(g);
            PJ_U32(p + 0x164) = srt;
        }
        PJ_S32(p + 0xB8) = 0xEE;
        break;
    }
    case 0xEF:
    case 0xF0:
    case 0xF1:
        return pj_tail(p, st);
    default:
        break;
    }
    return 0;
}

/* tipos 8/9: el objetivo t (personaje) ya no vale: +0x128 bit 0x40000, o bits 0x30000 sin el 0x08000000, bit 0x10 de
 * +0x0 o +0x2F0 > 0 */
static s32 pj_lost_c0a4(u32 t) {
    u32 f = PJ_U32(t + 0x128);

    if (f & 0x40000) return 1;
    if ((f & 0x30000) && !(f & 0x08000000)) return 1;
    if (PJ_U32(t + 0x0) & 0x10) return 1;
    return PJ_S32(t + 0x2F0) > 0;
}

/* tipos 8/9: persecución del punto (tx, ty, tz) desde el JObj del modelo (+0xA8 del +0x3C, +0x50/+0x60/+0x70): d1 = (s16)
 * (rumbo + w+0x2C) y d2 = (s16)(0x4000 - inclinación - w+0x30); con far, fuera de ±0xE38/±0xAAA → 0xF; limitados a ±0x38E
 * y ±0x222 (devuelve cuántos cupieron sin limitar); w+0x2C -= d1, w+0x30 += d2, p+0x30 = -w+0x2C, giros x/y del JObj del
 * modelo mdl (fnmsubs) y bits 4; velocidad = (w+0x38 - w+0x38/90 · grados del mayor giro) por los ángulos */
static s32 pj_home_c0a4(u32 p, u32 w, u32 mdl, f32 tx, f32 ty, f32 tz, s32 far) {
    u32 k = PJ_U32(PJ_U32(PJ_U32(w + 0x14) + 0x3C) + 0xA8);
    u32 j;
    gf32 v[3];
    f32 deg, sp;
    s32 d1, d2, n = 0;

    v[0].v = PPC_FSUBS(PJ_F32(k + 0x50), tx);
    v[1].v = PPC_FSUBS(PJ_F32(k + 0x60), ty);
    v[2].v = PPC_FSUBS(PJ_F32(k + 0x70), tz);
    d1 = (s16)((u32)fn_80042254(v) + PJ_U32(w + 0x2C));
    d2 = (s16)(0x4000u - (u32)fn_800421C4(v) - PJ_U32(w + 0x30));
    if (far && (d1 > 0xE38 || d1 < -0xE38 || d2 > 0xAAA || d2 < -0xAAA)) PJ_S32(p + 0xB8) = 0xF;
    if (d1 > 0x38E) {
        d1 = 0x38E;
    } else if (d1 < -0x38E) {
        d1 = -0x38E;
    } else {
        n++;
    }
    if (d2 > 0x222) {
        d2 = 0x222;
    } else if (d2 < -0x222) {
        d2 = -0x222;
    } else {
        n++;
    }
    PJ_U32(w + 0x2C) = PJ_U32(w + 0x2C) - (u32)d1;
    PJ_U32(w + 0x30) = PJ_U32(w + 0x30) + (u32)d2;
    PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
    j = PJ_U32(mdl + 0x3C);
    PJ_F32(j + 0x38) = PPC_FNMSUBS(lbl_8027AE70.v, PJ_I2F(d1), PJ_F32(j + 0x38));
    j = PJ_U32(mdl + 0x3C);
    PJ_F32(j + 0xE8) = PPC_FNMSUBS(lbl_8027AE70.v, PJ_I2F(d2), PJ_F32(j + 0xE8));
    PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
    PJ_U32(PJ_U32(mdl + 0x3C) + 0xB4) |= 4;
    deg = pj_deg_max(lbl_8027AE88.v, d1, d2);
    sp = PJ_F32(w + 0x38);
    sp = PPC_FNMSUBS(PPC_FDIVS(sp, lbl_8027AE8C.v), deg, sp);
    pj_vel_sp(w, sp, PJ_U32(w + 0x2C), PJ_U32(w + 0x30));
    return n;
}

/* tipos 8/9: el objetivo t dejó de valer → punto bajo su hueco 5 (x, z) a la altura del suelo - 20 (fsub en doble) y
 * 0x14; sin combate (GameCfg +0x221C → +0x14 = 0) → 0xF; avanza (fn_8010C448). mx/mz: hueco 5 ya leído (0xA) o, con
 * reread, se vuelve a pedir (0xB) */
static void pj_retarget_c0a4(u32 p, u32 w, u32 t, s32 reread, f32 mx, f32 mz) {
    if (pj_lost_c0a4(t)) {
        f32 g;

        if (reread) {
            u32 a = PJ_U32(t + 0x114);
            u32 m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), 5, -1));

            mx = PJ_F32(m + 0xC);
            mz = PJ_F32(m + 0x2C);
        }
        g = fn_80062090();
        PJ_F32(w + 0xE0) = mx;
        PJ_F32(w + 0xE4) = PPC_FRSP(pj_dsub(g, lbl_8027AE90.v));
        PJ_F32(w + 0xE8) = mz;
        PJ_S32(p + 0xB8) = 0x14;
    }
    if (PJ_S32(((gu32*)(lbl_802261D8 + 0x221C))->v + 0x14) == 0) PJ_S32(p + 0xB8) = 0xF;
    fn_8010C448(DP(void, w));
}

/* cuerpo común de fn_8013C0A4 (tipo 9, spin = 0) y fn_8013D078 (tipo 8, spin = 1: giro x +0x254 += w+0x64) */
static s32 pj_type89(u32 p, s32 spin) {
    u32 w = p + 0xC4;
    s32 st = PJ_S32(p + 0xB8);

    switch (st) {
    case 0: {
        u32 c = PJ_U32(w + 0x4);
        u32 mdl = PJ_U32(w + 0x14);
        u32 rv = PJ_U32(c + 0x40);
        u32 m = pj_start_slot(p, w, c, mdl, 0x1A4, lbl_8027AE70.v, lbl_8027AE74.v, lbl_8027AE78.v);
        u32 f;

        pj_colpt(p, m, lbl_8027AE74.v);
        if (spin) PJ_F32(w + 0x64) = lbl_8027AEC0.v;
        /* objetivo: el rival, salvo que el dueño no pueda (orden de lecturas del asm) */
        if (!(PJ_U32(c + 0x12C) & 0x400000) && PJ_S32(PJ_U32(c + 0x40) + 0x2F0) <= 0 &&
            !((f = PJ_U32(rv + 0x128)) & 0x40000) && (!(PJ_U32(c + 0x128) & 0x30000) || (f & 0x08000000))) {
            PJ_U32(w + 0xBC) = rv;
            PJ_U32(w + 0xC0) = 0;
        } else {
            /* sin objetivo: 500 por delante de la cabeza (hueco 6, JObj +0x4E0), en x/z (fmul en doble); y de la cabeza */
            u32 jo = PJ_U32(PJ_U32(PJ_U32(c + 0x110) + 0x3C) + 0x4E0);
            u32 a = 0u - PJ_U32(c + 0x1B0);
            u32 tb;

            PJ_F32(w + 0xE0) = PJ_F32(jo + 0x50);
            PJ_F32(w + 0xE4) = PJ_F32(jo + 0x60);
            PJ_F32(w + 0xE8) = PJ_F32(jo + 0x70);
            tb = lbl_8027703C.v;
            PJ_F32(w + 0xE0) = PPC_FRSP(pj_dmul(lbl_8027AE80.v, PJ_SIN(tb, a)));
            tb = lbl_8027703C.v;
            PJ_F32(w + 0xE8) = PPC_FRSP(pj_dmul(lbl_8027AE80.v, PJ_COS(tb, a)));
            PJ_U32(w + 0xBC) = 0;
            PJ_U32(w + 0xC0) = 0;
        }
        break;
    }
    case 0xA: {
        /* persigue el hueco 5 del objetivo; 0xB a los 60 frames o si los dos giros cupieron */
        u32 t = PJ_U32(w + 0xBC);
        u32 mdl = PJ_U32(w + 0x14);
        u32 a = PJ_U32(t + 0x114);
        u32 m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), 5, -1));
        f32 mx = PJ_F32(m + 0xC), my = PJ_F32(m + 0x1C), mz = PJ_F32(m + 0x2C);
        s32 n = pj_home_c0a4(p, w, mdl, mx, my, mz, 0);
        s32 q;

        if (spin) pj_spin(mdl, 0x254, PJ_F32(w + 0x64));
        q = (s32)(PJ_U32(w + 0xC0) + 1u);
        PJ_S32(w + 0xC0) = q;
        if (q >= 0x3C) PJ_S32(p + 0xB8) = 0xB;
        if (n == 2) PJ_S32(p + 0xB8) = 0xB;
        pj_retarget_c0a4(p, w, t, 0, mx, mz);
        break;
    }
    case 0xB: {
        /* corrige el rumbo una vez cada 4 frames (w+0xC0 = 0..3) */
        s32 q = PJ_S32(w + 0xC0);
        u32 t = PJ_U32(w + 0xBC);
        u32 mdl = PJ_U32(w + 0x14);

        if (q < 3) {
            PJ_S32(w + 0xC0) = (s32)((u32)q + 1u);
        } else {
            u32 a = PJ_U32(t + 0x114);
            u32 m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), 5, -1));

            pj_home_c0a4(p, w, mdl, PJ_F32(m + 0xC), PJ_F32(m + 0x1C), PJ_F32(m + 0x2C), 1);
            PJ_S32(w + 0xC0) = 0;
        }
        if (spin) pj_spin(mdl, 0x254, PJ_F32(w + 0x64));
        pj_retarget_c0a4(p, w, t, 1, lbl_8027AE74.v, lbl_8027AE74.v);
        break;
    }
    case 0xF:
        if (spin) pj_spin(PJ_U32(w + 0x14), 0x254, PJ_F32(w + 0x64));
        fn_8010C448(DP(void, w));
        break;
    case 0x14: {
        /* va al punto w+0xE0..0xE8; 0xF cuando los dos giros caben */
        u32 mdl = PJ_U32(w + 0x14);
        s32 n = pj_home_c0a4(p, w, mdl, PJ_F32(w + 0xE0), PJ_F32(w + 0xE4), PJ_F32(w + 0xE8), 0);

        if (spin) pj_spin(mdl, 0x254, PJ_F32(w + 0x64));
        if (n == 2) PJ_S32(p + 0xB8) = 0xF;
        if (PJ_S32(((gu32*)(lbl_802261D8 + 0x221C))->v + 0x14) == 0) PJ_S32(p + 0xB8) = 0xF;
        fn_8010C448(DP(void, w));
        break;
    }
    case 0x28: {
        /* rebote: rapidez w+0x38 (con 0x1000 en p+0x10, fn_8010BF54(p, 0) y sonido; si no, la mitad), caída (+0x84..+0x90),
         * giro y d = azar·0x4000/0x10000 - 0x2000 y z π/2, velocidad hacia atrás · (0.25 + azar·0.25/65536) y giro por
         * frame -(40 + azar(0..19)) grados */
        u32 mdl = PJ_U32(w + 0x14);
        u32 a, tb;
        f32 sp, f;
        s32 d, n;

        if (PJ_U32(p + 0x10) & 0x1000) {
            fn_8010BF54(DP(void, p), 0);
            sound_queue_add(0x300, 0x20E, 0x7F00, 0, 0);
            sp = PJ_F32(w + 0x38);
        } else {
            sp = PPC_FMULS(lbl_8027AE98.v, PJ_F32(w + 0x38));
        }
        PJ_F32(w + 0x84) = lbl_8027AE74.v;
        PJ_F32(w + 0x88) = lbl_8027AE74.v;
        PJ_F32(w + 0x8C) = lbl_8027AE74.v;
        PJ_F32(w + 0x90) = PPC_FMULS(lbl_8027AE9C.v, sp);
        d = (s32)((HSD_Rand() << 14) & 0x3FFFC000u) / 0x10000 - 0x2000;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x38) = PPC_FMULS(lbl_8027AE70.v, PJ_I2F(d));
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x1A4) = lbl_8027AEA0.v;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x168) |= 4;
        PJ_U32(w + 0x2C) = PJ_U32(w + 0x2C) + (u32)d;
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        f = PPC_FMULS(lbl_8027AEA4.v, PJ_I2F(HSD_Rand()));
        a = PJ_U32(w + 0x2C);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x54) = PPC_FMULS(sp, PJ_SIN(tb, a));
        f = PPC_FDIVS(f, lbl_8027AEA8.v);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x5C) = PPC_FMULS(sp, PJ_COS(tb, a));
        f = PPC_FADDS(lbl_8027AEA4.v, f);
        PJ_F32(w + 0x54) = PPC_FMULS(PJ_F32(w + 0x54), f);
        PJ_F32(w + 0x5C) = PPC_FMULS(PJ_F32(w + 0x5C), f);
        PJ_F32(w + 0x54) = -PJ_F32(w + 0x54);
        PJ_F32(w + 0x5C) = -PJ_F32(w + 0x5C);
        n = (s32)((HSD_Rand() & 0xFFFFu) * 0x14u) / 0x10000;
        PJ_F32(w + 0x64) = PPC_FMULS(lbl_8027AE70.v, PJ_I2F(PPC_FCTIWZ(PPC_FMULS(lbl_8027AEAC.v, PJ_I2F(-(n + 0x28))))));
        PJ_S32(p + 0xB8) = 0x29;
    }
    /* fall through */
    case 0x29: {
        u32 mdl = PJ_U32(w + 0x14);

        fn_8010C084(DP(void, w));
        pj_spin(mdl, 0x254, PJ_F32(w + 0x64));
        fn_80107314(DP(u8, p));
        fn_801080FC(4, lbl_8027AE74.v, 1);
        fn_801080FC(0, lbl_8027AE78.v, 2);
        break;
    }
    case 0x3C:
        fn_8010C47C(DP(void, w), lbl_8027AEB0.v, 1);
        break;
    case 0xEF:
    case 0xF0:
    case 0xF1:
        return pj_tail(p, st);
    default:
        break;
    }
    return 0;
}

s32 fn_8013C0A4(void* proj) {
    return pj_type89(GADDR(proj), 0);
}

s32 fn_8013D078(void* proj) {
    return pj_type89(GADDR(proj), 1);
}

/* RKO (21/10/26 19:16) — T5.71 s2: dos tipos de lbl_80213490 que solo alcanza SCON4 (sg4_vscom: 369 llamadas cada uno como
 * stub; el proyectil del personaje nuevo), desde el asm de GNT4 (sin parches de SCON4 en 0x80140494-0x8014122C). Hacen lo
 * mismo y solo cambian de qué dueño sale el hueco: el de w+0x4 o su «dueño real» (+0x954; si es 0, +0x40). fn_80140494 usa
 * el dueño real en 0x14 y fn_80140B50 en 0, 1 y 0xA. Estados (p+0xB8):
 *  0    matriz del hueco w+0x1C/+0x1E girada 90° en z al JObj del modelo, posición = traslación del hueco, bit 0x20 del JObj,
 *       fn_8010C47C(w, 1.0, 1), punto 0 de la colisión, bit 0x80 del modelo y los giros del JObj a 0 (con sus bits 4);
 *  1    lanzamiento: JObj girado en x por 0x4000 - w+0x28 y en y por w+0x24 - c+0x1B0, posición = hueco + desplazamiento
 *       w+0x6C..0x74 girado en y, velocidad w+0x38 en esa dirección, ángulos guardados en w+0x2C/+0x30 y p+0x30..0x38, y
 *       w+0x64 = ∓π/4 según el lado del dueño (+0x114 → +0x0 bit 4);
 *  0xA  sigue al hueco (como 0, solo la matriz y la posición);
 *  0xF  giro del JObj +0x254 += w+0x64 y fn_8010C448 (avanza);
 *  0x14 vuelve al hueco 6 del dueño: la posición queda a |pos - hueco| del hueco, hacia atrás en la dirección de la
 *       velocidad (fcmpu: si mide 0, x + 1e-5 y otra vez; con NaN no es 0), y pasa a 0xF;
 *  0x3C fn_8010C47C(w, -0.05, 1); 0xEF/0xF0/0xF1 el fin común (pj_tail, sin generador); el resto (0x28, 0x32, 0xEE, …) nada. */
extern const gf32 lbl_8027AF18;  /* 0.0 */
extern const gf32 lbl_8027AF1C;  /* 1.0 */
extern const gf32 lbl_8027AF20;  /* -π/4 */
extern const gf32 lbl_8027AF24;  /* π/4 */
extern const gf32 lbl_8027AF28;  /* 1e-5 */
extern const gf32 lbl_8027AF2C;  /* -0.05 */
s32 fn_80140494(void* proj);
s32 fn_80140B50(void* proj);

/* el dueño del hueco: w+0x4 o, con real, su +0x954 (si es 0, +0x40) */
static u32 pj_owner_954(u32 w, s32 real) {
    u32 c = PJ_U32(w + 0x4);
    u32 d;

    if (!real) return c;
    d = PJ_U32(c + 0x954);
    return d != 0 ? d : PJ_U32(c + 0x40);
}

/* matriz del hueco w+0x1C/+0x1E de c girada 90° en z (entradas 0x1000 y 0x2000 de la tabla de senos) al JObj del modelo y
 * posición w+0x3C..0x44 = traslación del hueco, antes de la copia (pos_first, estado 0) o después (0xA); devuelve el hueco */
static u32 pj_rotz_954(u32 w, u32 c, s32 pos_first) {
    u32 mdl = PJ_U32(w + 0x14);
    u32 a = PJ_U32(c + 0x114);
    u32 m, tb;
    f32 mh[12], mz[12];

    m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(w + 0x1C), PJ_S16(w + 0x1E)));
    PSMTXCopy(DP(f32, m), mh);
    tb = lbl_8027703C.v;
    PSMTXRotTrig(mz, 0x5A, PJ_F32(tb + 0x4000), PJ_F32(tb + 0x8000));
    PSMTXConcat(mz, mh, mh);
    if (pos_first) {
        PJ_F32(w + 0x3C) = PJ_F32(m + 0xC);
        PJ_F32(w + 0x40) = PJ_F32(m + 0x1C);
        PJ_F32(w + 0x44) = PJ_F32(m + 0x2C);
        PSMTXCopy(mh, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
    } else {
        PSMTXCopy(mh, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_F32(w + 0x3C) = PJ_F32(m + 0xC);
        PJ_F32(w + 0x40) = PJ_F32(m + 0x1C);
        PJ_F32(w + 0x44) = PJ_F32(m + 0x2C);
    }
    return m;
}

/* real0: dueño real en 0, 1 y 0xA; real14: en 0x14 */
static s32 pj_type_0494(void* proj, s32 real0, s32 real14) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 st = PJ_S32(p + 0xB8);

    switch (st) {
    case 0: {
        u32 c = pj_owner_954(w, real0);
        u32 mdl = PJ_U32(w + 0x14);
        u32 m = pj_rotz_954(w, c, 1);

        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        fn_8010C47C(DP(void, w), lbl_8027AF1C.v, 1);
        pj_colpt(p, m, lbl_8027AF18.v);
        PJ_U32(mdl + 0x0) |= 0x80;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x38) = lbl_8027AF18.v;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0xE8) = lbl_8027AF18.v;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x1A4) = lbl_8027AF18.v;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x254) = lbl_8027AF18.v;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0xB4) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x168) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x21C) |= 4;
        break;
    }
    case 1: {
        u32 c = pj_owner_954(w, real0);
        u32 mdl = PJ_U32(w + 0x14);
        u32 a = PJ_U32(c + 0x114);
        u32 m, tb, a1, a2;
        f32 mi[12], mr[12];
        f32 sn, cs, x, y, z;

        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(w + 0x1C), PJ_S16(w + 0x1E)));
        PSMTXIdentity(mi);
        a2 = 0x4000u - PJ_U32(w + 0x28);
        a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(mr, 0x58, PJ_SIN(tb, a2), PJ_COS(tb, a2));
        PSMTXConcat(mr, mi, mi);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(mr, 0x59, PJ_SIN(tb, a1), PJ_COS(tb, a1));
        PSMTXConcat(mr, mi, mi);
        /* posición: traslación del hueco + desplazamiento w+0x6C..0x74 girado en y por w+0x24 - +0x1B0 */
        a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        tb = lbl_8027703C.v;
        sn = PJ_SIN(tb, a1);
        cs = PJ_COS(tb, a1);
        x = PPC_FADDS(PJ_F32(m + 0xC), PPC_FMADDS(PJ_F32(w + 0x6C), cs, PPC_FMULS(PJ_F32(w + 0x74), sn)));
        y = PPC_FADDS(PJ_F32(m + 0x1C), PJ_F32(w + 0x70));
        z = PPC_FADDS(PJ_F32(m + 0x2C), PPC_FMADDS(PJ_F32(w + 0x6C), -sn, PPC_FMULS(PJ_F32(w + 0x74), cs)));
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXCopy(mi, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        /* velocidad: w+0x38 por (sen a1 · sen a2, -cos a2, cos a1 · sen a2), a1 = w+0x24 - +0x1B0 y a2 = w+0x28 */
        a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        a2 = PJ_U32(w + 0x28);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x54) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_SIN(tb, a1)), PJ_SIN(tb, a2));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x58) = PPC_FMULS(PJ_F32(w + 0x38), -PJ_COS(tb, a2));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x5C) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_COS(tb, a1)), PJ_SIN(tb, a2));
        PJ_U32(w + 0x2C) = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        PJ_U32(w + 0x30) = PJ_U32(w + 0x28);
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        PJ_F32(w + 0x64) = (PJ_U32(PJ_U32(c + 0x114) + 0x0) & 4) ? lbl_8027AF20.v : lbl_8027AF24.v;
        break;
    }
    case 0xA:
        (void)pj_rotz_954(w, pj_owner_954(w, real0), 0);
        break;
    case 0xF:
        pj_spin(PJ_U32(w + 0x14), 0x254, PJ_F32(w + 0x64));
        fn_8010C448(DP(void, w));
        break;
    case 0x14: {
        u32 c = pj_owner_954(w, real14);
        u32 a = PJ_U32(c + 0x114);
        u32 m;
        gf32 d[3];
        f32 hx, hy, hz, len, mag, inv, dx, dy, dz;

        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), 6, -1));
        hx = PJ_F32(m + 0xC);
        hy = PJ_F32(m + 0x1C);
        hz = PJ_F32(m + 0x2C);
        d[0].v = PPC_FSUBS(PJ_F32(w + 0x3C), hx);
        d[1].v = PPC_FSUBS(PJ_F32(w + 0x40), hy);
        d[2].v = PPC_FSUBS(PJ_F32(w + 0x44), hz);
        len = PSVECMag((void*)d);
        mag = PSVECMag(DP(void, w + 0x54));
        if (lbl_8027AF18.v == mag) {
            PJ_F32(w + 0x54) = PPC_FADDS(PJ_F32(w + 0x54), lbl_8027AF28.v);
            mag = PSVECMag(DP(void, w + 0x54));
        }
        inv = PPC_FDIVS(lbl_8027AF1C.v, mag);
        dx = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x54), inv), len);
        dy = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x58), inv), len);
        dz = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x5C), inv), len);
        PJ_F32(w + 0x3C) = PPC_FSUBS(hx, dx);
        PJ_F32(w + 0x40) = PPC_FSUBS(hy, dy);
        PJ_F32(w + 0x44) = PPC_FSUBS(hz, dz);
        PJ_S32(p + 0xB8) = 0xF;
        break;
    }
    case 0x3C:
        fn_8010C47C(DP(void, w), lbl_8027AF2C.v, 1);
        break;
    case 0xEF:
    case 0xF0:
    case 0xF1:
        return pj_tail(p, st);
    default:
        break;
    }
    return 0;
}

s32 fn_80140494(void* proj) {
    return pj_type_0494(proj, 0, 1);
}

s32 fn_80140B50(void* proj) {
    return pj_type_0494(proj, 1, 0);
}

/* RKO (21/10/26 22:21) — T5.72: fn_8013FE48 (302 880 llamadas como stub en fd_golpe_sg4, fd_aire_sg4 y fd_bloqueo_sg4:
 * entrenamiento de スリーマンセル de SCON4), desde el asm: proyectil que nace en el hueco p+0xE0/+0xE2 del dueño c = p+0xC8
 * y sigue después el punto p+0x13C de un objeto (p+0x198) que recibe por el evento 0x47F. Estados (p+0xB8):
 *  - 0: busca el objetivo p+0x188. Con el bit 0x40000000 de GameCfg+0x8 (formato de equipos de fn_8002E6DC), si p+0x188
 *    ya está puesto o el dueño no tiene rival (c+0x40 = 0), fin; si no, p+0x188 = el +0x4 del rival. Sin el bit, busca en
 *    las 4 listas de equipo de lbl_802261C8 (salvo la del dueño, c+0x970) un personaje que valga (bit 1, sin 0x01000000 ni
 *    0x10) con +0x4 = p+0x188; si no lo hay, fin. Después: matriz con giros X (0x4000 - p+0xEC) e Y (a1 = p+0xE8 - c+0x1B0)
 *    y traslación (hueco + desplazamiento p+0x130/+0x138 girado por a1; la y es solo la del suelo, fn_80062090), copiada
 *    al JObj del modelo p+0xD8 (+0x74, bit 0x20); posición p+0x100..0x108; ángulos p+0xF0/+0xF4; p+0x30 = -p+0xF0; el
 *    punto 0 de la colisión (0.0) por la matriz del hueco; con p+0x180, evento 0x47F con el proyectil en +0x860, del que
 *    recoge p+0x198 = +0x860 y p+0x13C = p+0x198 + 0x98.
 *  - 0xA: con p+0x180, evento 0x47F (sin +0x6C/+0x860); con el p+0x68 de la entrada ≠ 0 y el objeto p+0x198 sin los bits
 *    9 de +0x24, si p+0x68 tiene 0x01000000 en +0x140 u 0x00800000 en +0x14C: objeto +0x24 = 9, +0x13C = p+0x68 y estado
 *    0x50. Después sigue el punto p+0x13C (copia y desplazamiento p+0x130/+0x138 girado por -c+0x1B0 en x/z).
 *  - 0x50: como 0xA sin la comprobación de p+0x68. 0xEF/0xF0/0xF1: fin común (pj_tail); 0x28, 0x32, 0x3C y el resto: nada.
 * c y p+0x68 se leen al entrar (el asm los tiene en r31/r30 durante TskSendMsg). Sin parches de SCON4 en el rango ni en
 * los datos que lee: lo que cambia SCON4 es el formato del combate (ver el informe de T5.72). */
extern const gf32 lbl_8027AF18;  /* 0.0 */
s32 fn_8013FE48(void* proj);

/* evento 0x47F de los estados 0xA y 0x50: c+0x4 + 1 en +0x54, p+0x184 en +0x64, p+0xD0 en +0x68 y el objeto p+0x198 en
 * +0x864; mensaje 0x800 a todas las tareas */
static void pj_ev47f(u32 p, u32 c) {
    u8* g = lbl_8022342C;
    u32 n = PJ_U32(c + 0x4) + 1;

    ((gs32*)(g + 0x58))->v = 0x47F;
    ((gu32*)(g + 0x54))->v = n;
    ((gu32*)(g + 0x64))->v = PJ_U32(p + 0x184);
    ((gu32*)(g + 0x68))->v = PJ_U32(p + 0xD0);
    ((gu32*)(g + 0x864))->v = PJ_U32(p + 0x198);
    TskSendMsg(0x800);
}

/* posición = punto p+0x13C + desplazamiento p+0x130/+0x138 girado en y por -c+0x1B0 (solo x y z) */
static void pj_follow_fe48(u32 p, u32 c) {
    u32 s = PJ_U32(p + 0x13C);
    u32 a, tb;

    PJ_F32(p + 0x100) = PJ_F32(s + 0x0);
    PJ_F32(p + 0x104) = PJ_F32(s + 0x4);
    PJ_F32(p + 0x108) = PJ_F32(s + 0x8);
    a = 0u - PJ_U32(c + 0x1B0);
    tb = lbl_8027703C.v;
    PJ_F32(p + 0x100) = PPC_FADDS(PJ_F32(p + 0x100), PPC_FMADDS(PJ_F32(p + 0x130), PJ_COS(tb, a),
                                                                PPC_FMULS(PJ_F32(p + 0x138), PJ_SIN(tb, a))));
    tb = lbl_8027703C.v;
    PJ_F32(p + 0x108) = PPC_FADDS(PJ_F32(p + 0x108), PPC_FMADDS(PJ_F32(p + 0x130), -PJ_SIN(tb, a),
                                                                PPC_FMULS(PJ_F32(p + 0x138), PJ_COS(tb, a))));
}

/* ¿hay en las listas de equipo que no son la del dueño un personaje que valga con +0x4 = p+0x188? */
static s32 pj_find_id_fe48(u32 p, u32 c) {
    s32 i;

    for (i = 0; i < 4; i++) {
        u32 head = lbl_802261C8[i].v;
        u32 e;

        if (PJ_U32(c + 0x970) == head) continue;
        for (e = PJ_U32(head + 0xC); e != 0; e = PJ_U32(e + 0xC)) {
            u32 t = PJ_U32(e + 0x0);
            u32 f;

            if (t == 0) continue;
            f = PJ_U32(t + 0x0);
            if (f & 0x01000000) continue;
            if (!(f & 1)) continue;
            if (f & 0x10) continue;
            if (PJ_S32(t + 0x4) == PJ_S32(p + 0x188)) return 1;
        }
    }
    return 0;
}

s32 fn_8013FE48(void* proj) {
    u32 p = GADDR(proj);
    u32 c = PJ_U32(p + 0xC8);
    u32 q = PJ_U32(p + 0x68);
    s32 st = PJ_S32(p + 0xB8);

    switch (st) {
    case 0: {
        u32 rv = PJ_U32(c + 0x40);
        u32 mdl = PJ_U32(p + 0xD8);
        u32 a, m, tb, a1, a2;
        f32 m44[12], m14[12];
        f32 x, y, z, z0;

        if (((gu32*)(lbl_802261D8 + 0x8))->v & 0x40000000) {
            if (PJ_S32(p + 0x188) != 0 || rv == 0) return pj_tail(p, 0xF0);
            PJ_U32(p + 0x188) = PJ_U32(rv + 0x4);
        } else if (!pj_find_id_fe48(p, c)) {
            return pj_tail(p, 0xF0);
        }
        a2 = 0x4000u - PJ_U32(p + 0xEC);
        a1 = PJ_U32(p + 0xE8) - PJ_U32(c + 0x1B0);
        PSMTXIdentity(m44);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x58, PJ_SIN(tb, a2), PJ_COS(tb, a2));
        PSMTXConcat(m14, m44, m44);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x59, PJ_SIN(tb, a1), PJ_COS(tb, a1));
        PSMTXConcat(m14, m44, m44);
        a = PJ_U32(c + 0x114);
        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(p + 0xE0), PJ_S16(p + 0xE2)));
        /* x = hueco + desplazamiento girado; la y del hueco (m+0x1C, que el asm lee y pisa) no cuenta: es la del suelo;
         * z0 se lee antes de fn_80062090 y los p+0x130/+0x138 de z, después (como el asm) */
        tb = lbl_8027703C.v;
        x = PPC_FADDS(PJ_F32(m + 0xC), PPC_FMADDS(PJ_F32(p + 0x130), PJ_COS(tb, a1),
                                                  PPC_FMULS(PJ_F32(p + 0x138), PJ_SIN(tb, a1))));
        z0 = PJ_F32(m + 0x2C);
        y = fn_80062090();
        tb = lbl_8027703C.v;
        z = PPC_FADDS(z0, PPC_FMADDS(PJ_F32(p + 0x130), -PJ_SIN(tb, a1), PPC_FMULS(PJ_F32(p + 0x138), PJ_COS(tb, a1))));
        PSMTXTrans(m14, x, y, z);
        PSMTXConcat(m14, m44, m44);
        PJ_F32(p + 0x100) = x;
        PJ_F32(p + 0x104) = y;
        PJ_F32(p + 0x108) = z;
        PSMTXCopy(m44, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        PJ_U32(p + 0xF0) = PJ_U32(p + 0xE8) - PJ_U32(c + 0x1B0);
        PJ_U32(p + 0xF4) = PJ_U32(p + 0xEC);
        PJ_U32(p + 0x30) = 0u - PJ_U32(p + 0xF0);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        pj_colpt(p, m, lbl_8027AF18.v);
        if (PJ_S32(p + 0x180) != 0) {
            u8* g = lbl_8022342C;
            u32 n = PJ_U32(c + 0x4) + 1;

            ((gs32*)(g + 0x58))->v = 0x47F;
            ((gu32*)(g + 0x54))->v = n;
            ((gu32*)(g + 0x64))->v = PJ_U32(p + 0x184);
            ((gu32*)(g + 0x68))->v = PJ_U32(p + 0xD0);
            ((gu32*)(g + 0x6C))->v = PJ_U32(p + 0x188);
            ((gu32*)(g + 0x860))->v = p;
            ((gu32*)(g + 0x864))->v = PJ_U32(p + 0x198);
            TskSendMsg(0x800);
            PJ_U32(p + 0x198) = ((gu32*)(g + 0x860))->v;
            PJ_U32(p + 0x13C) = PJ_U32(p + 0x198) + 0x98;
            PJ_S32(p + 0x180) = 0;
        }
        break;
    }
    case 0xA:
        if (PJ_S32(p + 0x180) != 0) {
            pj_ev47f(p, c);
            PJ_S32(p + 0x180) = 0;
        }
        if (q != 0) {
            u32 o = PJ_U32(p + 0x198);

            if (!(PJ_U32(o + 0x24) & 9) && ((PJ_U32(q + 0x140) & 0x01000000) || (PJ_U32(q + 0x14C) & 0x00800000))) {
                PJ_U32(o + 0x24) = 9;
                PJ_U32(o + 0x13C) = q;
                PJ_S32(p + 0xB8) = 0x50;
            }
        }
        pj_follow_fe48(p, c);
        break;
    case 0x50:
        if (PJ_S32(p + 0x180) != 0) {
            pj_ev47f(p, c);
            PJ_S32(p + 0x180) = 0;
        }
        pj_follow_fe48(p, c);
        break;
    case 0xEF:
    case 0xF0:
    case 0xF1:
        return pj_tail(p, st);
    default:
        break;
    }
    return 0;
}

/* RKO (22/10/26 10:44) — T5.73: fn_80136744 (1800 llamadas como stub en la partida real alineada, p889) y fn_8013B2A4
 * (87 175 en el modo 20 de SCON4, sg4_modo20), desde el asm. Dos tipos de lbl_80213490 que miran al rival:
 *  - fn_80136744: nace en el hueco w+0x1C del modelo del +0x0 de la ficha del dueño (fn_801147EC(c, 0); sin él, fin) y
 *    sale apuntando al hueco 5 de su objetivo (c+0x954 o, si es 0, c+0x40), sin límite de giro;
 *  - fn_8013B2A4: nace en el hueco del dueño (ángulos de la tabla lbl_80205098 si w+0xBC > 0) con un generador (id 1)
 *    que lo sigue; en 0xF, si el +0x14 de GameCfg+0x221C no es 0, gira hacia el hueco 5 del rival (c+0x40, leído al
 *    entrar en todos los estados) como mucho ±0x38E de rumbo y ±0x222 de inclinación por frame, frena según el mayor de
 *    los dos giros (rapidez = w+0x38 - (w+0x38/90)·grados, fnmsubs) y, si el eje z del JObj del modelo (fn_80114AE4)
 *    forma más de 60° con la dirección al rival (acos del producto de los dos vectores normalizados), pasa a 0xA. */
extern u8 lbl_80205098[];        /* pares (rumbo, inclinación) >> 4 por w+0xBC */
extern const gf32 lbl_8027AE40;  /* 1.0 */
extern const gf32 lbl_8027AE44;  /* 0.0 */
extern const gf32 lbl_8027AE4C;  /* 2π/65536 */
extern const gf32 lbl_8027AE60;  /* 360/65536 */
extern const gf32 lbl_8027AE64;  /* 90.0 */
extern const gf32 lbl_8027AE68;  /* 180/π */
extern const gf32 lbl_8027AE6C;  /* 60.0 */
u32 fn_801147EC(void* c, s32 i);                       /* code_8010a6ac.c: modelo i de la ficha de c */
void fn_80065C18(void* m);                             /* model_pos.c */
void* fn_80114AE4(void* mp, s32 i);                    /* code_8010a6ac.c: matriz del JObj del hueco i */
s32 fn_80136744(void* proj);
s32 fn_8013B2A4(void* proj);

/* s16 de 32 bits (slwi 16 + srawi 16) */
#define PJ_S16W(x) ((s32)(s16)(u32)(x))

s32 fn_80136744(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 st = PJ_S32(p + 0xB8);

    switch (st) {
    case 0: {
        u32 c = PJ_U32(w + 0x4);
        u32 mdl = PJ_U32(w + 0x14);
        u32 o = fn_801147EC(DP(void, c), 0);
        u32 t = PJ_U32(c + 0x954);
        u32 m, a, m2, j;
        f32 mtx[12];
        gf32 v[3];
        f32 x, y, z, mx, my, mz;
        s32 r, d1, d2;

        if (t == 0) t = PJ_U32(c + 0x40);
        if (o == 0) {
            PJ_S32(p + 0xB8) = -1;
            return 1;
        }
        fn_80065C18(DP(void, o));
        m = PJ_U32(PJ_U32(o + 0x3C) + (u32)(PJ_S16(w + 0x1C) * 0xB4) + 0xA8) + 0x44;
        PSMTXIdentity(mtx);
        x = PJ_F32(m + 0xC);
        y = PJ_F32(m + 0x1C);
        z = PJ_F32(m + 0x2C);
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXCopy(mtx, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        PJ_U32(w + 0x2C) = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        PJ_U32(w + 0x30) = PJ_U32(w + 0x28);
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        fn_8010C47C(DP(void, w), lbl_8027AD38.v, 0);
        pj_colpt(p, m, lbl_8027AD2C.v);
        /* v = posición - hueco 5 del objetivo: rumbo d1 = atan2(v) + w+0x2C e inclinación d2 = 0x4000 - incl(v) - w+0x30 */
        a = PJ_U32(t + 0x114);
        m2 = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), 5, -1));
        mx = PJ_F32(m2 + 0xC);
        my = PJ_F32(m2 + 0x1C);
        mz = PJ_F32(m2 + 0x2C);
        x = PJ_F32(w + 0x3C);
        y = PJ_F32(w + 0x40);
        z = PJ_F32(w + 0x44);
        v[0].v = PPC_FSUBS(x, mx);
        v[1].v = PPC_FSUBS(y, my);
        v[2].v = PPC_FSUBS(z, mz);
        r = fn_80042254(v);
        d1 = PJ_S16W((u32)r + PJ_U32(w + 0x2C));
        r = fn_800421C4(v);
        d2 = PJ_S16W(0x4000u - (u32)r - PJ_U32(w + 0x30));
        PJ_U32(w + 0x2C) = PJ_U32(w + 0x2C) - (u32)d1;
        PJ_U32(w + 0x30) = PJ_U32(w + 0x30) + (u32)d2;
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        j = PJ_U32(mdl + 0x3C);
        PJ_F32(j + 0xE8) = -PPC_FMULS(lbl_8027AD28.v, PJ_I2F(d2));
        j = PJ_U32(mdl + 0x3C);
        PJ_F32(j + 0x38) = -PPC_FMULS(lbl_8027AD28.v, PJ_I2F(d1));
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x250) = lbl_8027AD2C.v;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0xB4) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x21C) |= 4;
        /* velocidad con los ángulos nuevos (a1 = w+0x2C, a2 = w+0x30, leídos una vez) */
        pj_vel_6b10(w, PJ_U32(w + 0x2C), PJ_U32(w + 0x30));
        return 0;
    }
    case 0xA:
        fn_8010C448(DP(void, w));
        return 0;
    case 0xEF:
    case 0xF0:
    case 0xF1:
        return pj_tail(p, st);
    default:
        return 0;
    }
}

/* SRT del generador (w+0x9C, si hay): posición w+0x3C..0x44 y giros K·(0x4000 - w+0x30), K·w+0x2C y 0; el asm relee
 * w+0x9C antes de los giros */
static void pj_srt_b2a4(u32 w) {
    u32 srt = PJ_U32(w + 0x9C);
    f32 r1, r2;

    if (srt == 0) return;
    PJ_F32(srt + 0x8) = PJ_F32(w + 0x3C);
    PJ_F32(srt + 0xC) = PJ_F32(w + 0x40);
    PJ_F32(srt + 0x10) = PJ_F32(w + 0x44);
    r1 = PPC_FMULS(lbl_8027AE4C.v, PJ_I2F(0x4000u - PJ_U32(w + 0x30)));
    r2 = PPC_FMULS(lbl_8027AE4C.v, PJ_I2F(PJ_U32(w + 0x2C)));
    srt = PJ_U32(w + 0x9C);
    PJ_F32(srt + 0x14) = r1;
    PJ_F32(srt + 0x18) = r2;
    PJ_F32(srt + 0x1C) = lbl_8027AE44.v;
}

/* RKO (22/10/26 12:45) — T5.73 (libm): el acos de MSL (port/src/os/msl_math.c), no el de la libm del host */
f64 msl_acos(f64 x);

/* 0xF: giro hacia el hueco 5 del rival rv, frenada y paso a 0xA si se desvía más de 60° */
static void pj_aim_b2a4(u32 p, u32 w, u32 mdl, u32 rv) {
    u32 a, m, jo, j, q, tb, a1, a2;
    gf32 v[3], dz[3], dr[3];
    f32 mx, my, mz, deg, spd, mag, inv, dot;
    s32 r, d1, d2, ad1, ad2;

    a = PJ_U32(rv + 0x114);
    m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), 5, -1));
    mx = PJ_F32(m + 0xC);
    my = PJ_F32(m + 0x1C);
    mz = PJ_F32(m + 0x2C);
    jo = PJ_U32(PJ_U32(PJ_U32(w + 0x14) + 0x3C) + 0xA8);
    v[0].v = PPC_FSUBS(PJ_F32(jo + 0x50), mx);
    v[1].v = PPC_FSUBS(PJ_F32(jo + 0x60), my);
    v[2].v = PPC_FSUBS(PJ_F32(jo + 0x70), mz);
    r = fn_80042254(v);
    d1 = PJ_S16W((u32)r + PJ_U32(w + 0x2C));
    r = fn_800421C4(v);
    d2 = PJ_S16W(0x4000u - (u32)r - PJ_U32(w + 0x30));
    if (d1 > 0x38E) {
        d1 = 0x38E;
    } else if (d1 < -0x38E) {
        d1 = -0x38E;
    }
    if (d2 > 0x222) {
        d2 = 0x222;
    } else if (d2 < -0x222) {
        d2 = -0x222;
    }
    PJ_U32(w + 0x2C) = PJ_U32(w + 0x2C) - (u32)d1;
    ad1 = d1 < 0 ? -d1 : d1;
    ad2 = d2 < 0 ? -d2 : d2;
    PJ_U32(w + 0x30) = PJ_U32(w + 0x30) + (u32)d2;
    PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
    j = PJ_U32(mdl + 0x3C);
    PJ_F32(j + 0x38) = PPC_FNMSUBS(lbl_8027AE4C.v, PJ_I2F(d1), PJ_F32(j + 0x38));
    j = PJ_U32(mdl + 0x3C);
    PJ_F32(j + 0xE8) = PPC_FNMSUBS(lbl_8027AE4C.v, PJ_I2F(d2), PJ_F32(j + 0xE8));
    PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
    PJ_U32(PJ_U32(mdl + 0x3C) + 0xB4) |= 4;
    /* frenada por el mayor de los dos giros (cmpw de los valores absolutos; empate → d2), en grados */
    deg = fabsf(PPC_FMULS(lbl_8027AE60.v, PJ_I2F(ad1 > ad2 ? d1 : d2)));
    spd = PJ_F32(w + 0x38);
    spd = PPC_FNMSUBS(PPC_FDIVS(spd, lbl_8027AE64.v), deg, spd);
    a1 = PJ_U32(w + 0x2C);
    a2 = PJ_U32(w + 0x30);
    tb = lbl_8027703C.v;
    PJ_F32(w + 0x54) = PPC_FMULS(PPC_FMULS(spd, PJ_SIN(tb, a1)), PJ_SIN(tb, a2));
    tb = lbl_8027703C.v;
    PJ_F32(w + 0x58) = PPC_FMULS(spd, -PJ_COS(tb, a2));
    tb = lbl_8027703C.v;
    PJ_F32(w + 0x5C) = PPC_FMULS(PPC_FMULS(spd, PJ_COS(tb, a1)), PJ_SIN(tb, a2));
    /* eje z del JObj del modelo (hueco 0) y dirección al hueco 5 del rival, normalizados (fcmpu: un NaN normaliza) */
    q = GADDR(fn_80114AE4(DP(void, PJ_U32(w + 0x14)), 0));
    a = PJ_U32(rv + 0x114);
    m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), 5, -1));
    dz[0].v = PJ_F32(q + 0x8);
    dz[1].v = PJ_F32(q + 0x18);
    dz[2].v = PJ_F32(q + 0x28);
    mx = PJ_F32(m + 0xC);
    my = PJ_F32(m + 0x1C);
    mz = PJ_F32(m + 0x2C);
    dr[0].v = PPC_FSUBS(mx, PJ_F32(w + 0x3C));
    dr[1].v = PPC_FSUBS(my, PJ_F32(w + 0x40));
    dr[2].v = PPC_FSUBS(mz, PJ_F32(w + 0x44));
    mag = PSVECMag((void*)dz);
    if (lbl_8027AE44.v != mag) {
        inv = PPC_FDIVS(lbl_8027AE40.v, mag);
        dz[0].v = PPC_FMULS(dz[0].v, inv);
        dz[1].v = PPC_FMULS(dz[1].v, inv);
        dz[2].v = PPC_FMULS(dz[2].v, inv);
    }
    mag = PSVECMag((void*)dr);
    if (lbl_8027AE44.v != mag) {
        inv = PPC_FDIVS(lbl_8027AE40.v, mag);
        dr[0].v = PPC_FMULS(dr[0].v, inv);
        dr[1].v = PPC_FMULS(dr[1].v, inv);
        dr[2].v = PPC_FMULS(dr[2].v, inv);
    }
    dot = PPC_FMULS(dz[1].v, dr[1].v);
    dot = PPC_FMADDS(dz[0].v, dr[0].v, dot);
    dot = PPC_FMADDS(dz[2].v, dr[2].v, dot);
    deg = PPC_FMULS(lbl_8027AE68.v, PPC_FRSP(msl_acos((f64)dot)));
    if (deg > lbl_8027AE6C.v) PJ_S32(p + 0xB8) = 0xA;
}

s32 fn_8013B2A4(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 st = PJ_S32(p + 0xB8);
    u32 c = PJ_U32(p + 0xC8);
    u32 mdl = PJ_U32(p + 0xD8);
    u32 rv = PJ_U32(c + 0x40);

    switch (st) {
    case 0: {
        u32 a, m, tb, a1, srt;
        f32 mtx[12];
        f32 x, y, z, sn, cs, r1, r2;
        s32 k;
        void* g;

        PJ_U32(mdl + 0x0) |= 1;
        a = PJ_U32(c + 0x114);
        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(w + 0x1C), PJ_S16(w + 0x1E)));
        PSMTXIdentity(mtx);
        k = PJ_S32(w + 0xBC);
        if (k > 0) {
            PJ_U32(w + 0x24) = PJ_U32(GADDR(lbl_80205098) + ((u32)k << 3)) << 4;
            k = PJ_S32(w + 0xBC);
            PJ_U32(w + 0x28) = PJ_U32(GADDR(lbl_80205098) + ((u32)k << 3) + 4) << 4;
        }
        r1 = PPC_FMULS(lbl_8027AE4C.v, PJ_I2F(0x4000u - PJ_U32(w + 0x28)));
        r2 = PPC_FMULS(lbl_8027AE4C.v, PJ_I2F(PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0)));
        PJ_F32(PJ_U32(mdl + 0x3C) + 0xE8) = r1;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x38) = r2;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x1A4) = lbl_8027AE44.v;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0xB4) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x168) |= 4;
        /* posición: traslación del hueco + desplazamiento w+0x6C..0x74 girado en y por w+0x24 - +0x1B0 */
        a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        tb = lbl_8027703C.v;
        sn = PJ_SIN(tb, a1);
        cs = PJ_COS(tb, a1);
        x = PPC_FADDS(PJ_F32(m + 0xC), PPC_FMADDS(PJ_F32(w + 0x6C), cs, PPC_FMULS(PJ_F32(w + 0x74), sn)));
        y = PPC_FADDS(PJ_F32(m + 0x1C), PJ_F32(w + 0x70));
        z = PPC_FADDS(PJ_F32(m + 0x2C), PPC_FMADDS(PJ_F32(w + 0x6C), -sn, PPC_FMULS(PJ_F32(w + 0x74), cs)));
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXCopy(mtx, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        pj_vel_6b10(w, PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0), PJ_U32(w + 0x28));
        PJ_U32(w + 0x2C) = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        PJ_U32(w + 0x30) = PJ_U32(w + 0x28);
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        pj_colpt(p, m, lbl_8027AE44.v);
        g = psCreateGeneratorID(PJ_S32(c + 0x978), (s32)PJ_U8(w + 0x8) + 4, 1);
        if (g == NULL) return 0;
        srt = GADDR(psAddGeneratorAppSRT(g, 0));
        r1 = PPC_FMULS(lbl_8027AE4C.v, PJ_I2F(0x4000u - PJ_U32(w + 0x30)));
        r2 = PPC_FMULS(lbl_8027AE4C.v, PJ_I2F(PJ_U32(w + 0x2C)));
        PJ_F32(srt + 0x14) = r1;
        PJ_F32(srt + 0x18) = r2;
        PJ_F32(srt + 0x1C) = lbl_8027AE44.v;
        PJ_F32(srt + 0x8) = PJ_F32(w + 0x3C);
        PJ_F32(srt + 0xC) = PJ_F32(w + 0x40);
        PJ_F32(srt + 0x10) = PJ_F32(w + 0x44);
        PJ_U32(w + 0x94) = GADDR(g);
        PJ_U32(w + 0x9C) = srt;
        return 0;
    }
    case 0xF:
        if (DP(gs32, ((gu32*)(lbl_802261D8 + 0x221C))->v + 0x14)->v != 0) pj_aim_b2a4(p, w, mdl, rv);
        /* fall through */
    case 0xA:
        fn_8010C448(DP(void, w));
        pj_srt_b2a4(w);
        return 0;
    case 0x3C: {
        u32 g = PJ_U32(w + 0x94);

        if (g != 0) PJ_U16(g + 0x14) = 1;
        return 0;
    }
    case 0xF0: {
        u32 srt = PJ_U32(w + 0x9C);

        if (srt != 0) {
            u32 g;

            PJ_F32(srt + 0x8) = PJ_F32(w + 0x3C);
            PJ_F32(srt + 0xC) = PJ_F32(w + 0x40);
            PJ_F32(srt + 0x10) = PJ_F32(w + 0x44);
            g = PJ_U32(w + 0x94);
            if (g != 0) PJ_U16(g + 0x14) = 1;
        }
        return pj_tail(p, 0xF0);
    }
    case 0xEF:
    case 0xF1:
        return pj_tail(p, st);
    default:
        return 0;
    }
}
/* RKO (28/10/26 18:27) — T5.75 (P2): fn_8013E444, desde el asm (stub sin C; con Sarutobi en SCON4, 169 110 llamadas por pasada
 * en el barrido de T7.12). Tipo de lbl_80213490: proyectil del dueño c = w+0x4 (rival rv = c+0x40, leído antes del
 * switch en todos los estados, como el asm) que lanza un efecto de escena con escala:
 *  - 0: nace en el hueco w+0x1C/+0x1E del dueño con el JObj del modelo girado en x por 0x4000 - w+0x28 y en y por
 *    a1 = w+0x24 - c+0x1B0; posición = traslación del hueco + desplazamiento w+0x6C..0x74 girado en y por a1; velocidad
 *    w+0x38 por (sen a1 · sen w+0x28, -cos w+0x28, cos a1 · sen w+0x28) (la tabla se relee y los índices de a1 se
 *    reutilizan, como el asm); punto 0 de la colisión a (0, 0, 0) por la matriz del hueco; GameState +0x60 = 0, +0x64 =
 *    w+0xC y +0x860 = &w+0x3C para fn_80103088 (c, w+0xD4), que deja en +0x864/+0x868 los dos bloques que se guardan
 *    en w+0xD4/+0xD8; escalas w+0xC8/+0xCC = fn_80108C7C(1/2), w+0xD0 = 1.5, posición inicial en w+0xE0..0xE8, w+0x34 =
 *    el float de w+0xD4; fn_80108D1C(1/2, escala · w+0x34); w+0xD8 = (0, 1.5 · w+0x34, 0) y w+0x70 = lo mismo, que se
 *    suma a la y; w+0xC4 = 0;
 *  - 0xA: w+0x34 = el float de w+0xD4; fn_80108D1C(i, recorte de escala · w+0x34 a [20, 10 · escala]) para i = 1, 2;
 *    vuelve a la posición w+0xE0.., frena la velocidad (· 0.975), avanza con fn_8010C448 y guarda la posición; w+0xD8 =
 *    (0, w+0xD0 · w+0x34, 0), sumado a la y;
 *  - 0xB/0xC: fn_8010335C(c, 1, w+0xC, &w+0x3C, 0/8) y, si w+0xC4 ≠ 0, golpe fn_80102A28(c, rv, posición + (±4·azar/65536)
 *    por eje, 4, 4.0) y w+0xC4 = 0 (cada eje: un HSD_Rand para el signo, bit 15, y otro para la magnitud);
 *  - 0xEF: espera p+0xC0 frames y salta a p+0xBC; 0xF0 → 0xF1; 0xF1 → -1 y devuelve 1. 0x28, 0x32 y 0x3C: nada (casos
 *    vacíos del original). */
extern const gf32 lbl_8027AED0;  /* 20.0 */
extern const gf64 lbl_8027AED8;  /* 10.0 */
extern const gf32 lbl_8027AEE0;  /* 0.975 */
extern const gf64 lbl_8027AEE8;  /* 4.0 */
extern const gf64 lbl_8027AEF0;  /* 65536.0 */
extern const gf32 lbl_8027AEF8;  /* 4.0 */
void* fn_80103088(void* c, void* data);                        /* code_800f7a88.c */
void fn_8010335C(void* c, s32 a, u32 b, void* v, s32 k);       /* code_800f7a88.c */
void* fn_80102A28(void* c, u32 b, void* v, s32 flags, f32 f);  /* code_800f7a88.c */
f32 fn_800E413C(f32 x, f32 lo, f32 hi);                        /* code_800d9434.c: recorte */
s32 fn_8013E444(void* proj);

/* ±4·azar/65536: el bit 15 del primer HSD_Rand elige el signo (0 = negativo) y el segundo da la magnitud (entero con
 * signo, en doble y frsp) */
static f32 pj_rnd4_e444(void) {
    if ((s32)((HSD_Rand() << 1) & 0x1FFFEu) / 0x10000 == 0)
        return -PPC_FRSP((lbl_8027AEE8.v * (f64)(s32)HSD_Rand()) / lbl_8027AEF0.v);
    return PPC_FRSP((lbl_8027AEE8.v * (f64)(s32)HSD_Rand()) / lbl_8027AEF0.v);
}

/* golpe de 0xB/0xC en la posición con ruido */
static void pj_hit_e444(u32 w, u32 c, u32 rv, s32 k) {
    gf32 v[3];
    f32 r;

    fn_8010335C(DP(void, c), 1, PJ_U32(w + 0xC), DP(void, w + 0x3C), k);
    if (PJ_S32(w + 0xC4) == 0) return;
    /* el asm saca el ruido antes de leer cada coordenada */
    r = pj_rnd4_e444();
    v[0].v = PPC_FADDS(PJ_F32(w + 0x3C), r);
    r = pj_rnd4_e444();
    v[1].v = PPC_FADDS(PJ_F32(w + 0x40), r);
    r = pj_rnd4_e444();
    v[2].v = PPC_FADDS(PJ_F32(w + 0x44), r);
    fn_80102A28(DP(void, c), rv, (void*)v, 4, lbl_8027AEF8.v);
    PJ_U32(w + 0xC4) = 0;
}

s32 fn_8013E444(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    u32 c = PJ_U32(p + 0xC8);
    u32 rv = PJ_U32(c + 0x40);
    s32 r = 0;

    switch (PJ_S32(p + 0xB8)) {
    case 0: {
        u32 a = PJ_U32(c + 0x114);
        u32 mdl = PJ_U32(w + 0x14);
        u32 m, tb, a1, a2, d;
        f32 m70[12], m40[12];
        f32 sn, cs, s2, x, y, z, k;

        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(w + 0x1C), PJ_S16(w + 0x1E)));
        PSMTXIdentity(m70);
        a2 = 0x4000u - PJ_U32(w + 0x28);
        a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m40, 0x58, PJ_SIN(tb, a2), PJ_COS(tb, a2));
        PSMTXConcat(m40, m70, m70);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m40, 0x59, PJ_SIN(tb, a1), PJ_COS(tb, a1));
        PSMTXConcat(m40, m70, m70);
        /* posición: traslación del hueco + desplazamiento girado en y por a1 (releído) */
        a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        tb = lbl_8027703C.v;
        sn = PJ_SIN(tb, a1);
        cs = PJ_COS(tb, a1);
        x = PPC_FADDS(PJ_F32(m + 0xC), PPC_FMADDS(PJ_F32(w + 0x6C), cs, PPC_FMULS(PJ_F32(w + 0x74), sn)));
        y = PPC_FADDS(PJ_F32(m + 0x1C), PJ_F32(w + 0x70));
        z = PPC_FADDS(PJ_F32(m + 0x2C), PPC_FMADDS(PJ_F32(w + 0x6C), -sn, PPC_FMULS(PJ_F32(w + 0x74), cs)));
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXCopy(m70, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        /* velocidad: la tabla se relee, los índices de a1 son los de arriba */
        a2 = PJ_U32(w + 0x28);
        tb = lbl_8027703C.v;
        s2 = PJ_SIN(tb, a2);
        PJ_F32(w + 0x54) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_SIN(tb, a1)), s2);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x58) = PPC_FMULS(PJ_F32(w + 0x38), -PJ_COS(tb, a2));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x5C) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_COS(tb, a1)), PJ_SIN(tb, a2));
        PJ_U32(w + 0x2C) = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        PJ_U32(w + 0x30) = PJ_U32(w + 0x28);
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        pj_colpt(p, m, lbl_8027AEC8.v);
        /* efecto de escena: fn_80103088 deja sus dos bloques en GameState +0x864/+0x868 */
        ((gu32*)(lbl_8022342C + 0x60))->v = 0;
        ((gu32*)(lbl_8022342C + 0x64))->v = PJ_U32(w + 0xC);
        ((gu32*)(lbl_8022342C + 0x860))->v = w + 0x3C;
        fn_80103088(DP(void, c), DP(void, PJ_U32(w + 0xD4)));
        PJ_U32(w + 0xD4) = ((gu32*)(lbl_8022342C + 0x864))->v;
        PJ_U32(w + 0xD8) = ((gu32*)(lbl_8022342C + 0x868))->v;
        PJ_F32(w + 0xC8) = fn_80108C7C(1);
        PJ_F32(w + 0xCC) = fn_80108C7C(2);
        PJ_F32(w + 0xD0) = lbl_8027AECC.v;
        PJ_F32(w + 0xE0) = PJ_F32(w + 0x3C);
        PJ_F32(w + 0xE4) = PJ_F32(w + 0x40);
        PJ_F32(w + 0xE8) = PJ_F32(w + 0x44);
        PJ_F32(w + 0x34) = PJ_F32(PJ_U32(w + 0xD4));
        fn_80108D1C(1, PPC_FMULS(PJ_F32(w + 0xC8), PJ_F32(w + 0x34)));
        fn_80108D1C(2, PPC_FMULS(PJ_F32(w + 0xCC), PJ_F32(w + 0x34)));
        k = PPC_FMULS(PJ_F32(w + 0xD0), PJ_F32(w + 0x34));
        d = PJ_U32(w + 0xD8);
        PJ_F32(d + 0x0) = lbl_8027AEC8.v;
        PJ_F32(d + 0x4) = k;
        PJ_F32(d + 0x8) = lbl_8027AEC8.v;
        PJ_F32(w + 0x70) = PPC_FMULS(PJ_F32(w + 0xD0), PJ_F32(w + 0x34));
        PJ_F32(w + 0x40) = PPC_FADDS(PJ_F32(w + 0x40), PJ_F32(w + 0x70));
        PJ_U32(w + 0xC4) = 0;
        break;
    }
    case 0xA: {
        u32 d;
        f32 e, k;

        PJ_F32(w + 0x34) = PJ_F32(PJ_U32(w + 0xD4));
        e = PJ_F32(w + 0xC8);
        fn_80108D1C(1, fn_800E413C(PPC_FMULS(e, PJ_F32(w + 0x34)), lbl_8027AED0.v, PPC_FRSP(lbl_8027AED8.v * (f64)e)));
        e = PJ_F32(w + 0xCC);
        fn_80108D1C(2, fn_800E413C(PPC_FMULS(e, PJ_F32(w + 0x34)), lbl_8027AED0.v, PPC_FRSP(lbl_8027AED8.v * (f64)e)));
        PJ_F32(w + 0x3C) = PJ_F32(w + 0xE0);
        PJ_F32(w + 0x40) = PJ_F32(w + 0xE4);
        PJ_F32(w + 0x44) = PJ_F32(w + 0xE8);
        PJ_F32(w + 0x54) = PPC_FMULS(PJ_F32(w + 0x54), lbl_8027AEE0.v);
        PJ_F32(w + 0x58) = PPC_FMULS(PJ_F32(w + 0x58), lbl_8027AEE0.v);
        PJ_F32(w + 0x5C) = PPC_FMULS(PJ_F32(w + 0x5C), lbl_8027AEE0.v);
        fn_8010C448(DP(void, w));
        PJ_F32(w + 0xE0) = PJ_F32(w + 0x3C);
        PJ_F32(w + 0xE4) = PJ_F32(w + 0x40);
        PJ_F32(w + 0xE8) = PJ_F32(w + 0x44);
        k = PPC_FMULS(PJ_F32(w + 0xD0), PJ_F32(w + 0x34));
        d = PJ_U32(w + 0xD8);
        PJ_F32(d + 0x0) = lbl_8027AEC8.v;
        PJ_F32(d + 0x4) = k;
        PJ_F32(d + 0x8) = lbl_8027AEC8.v;
        PJ_F32(w + 0x40) = PPC_FADDS(PJ_F32(w + 0x40), k);
        break;
    }
    case 0xB:
        pj_hit_e444(w, c, rv, 0);
        break;
    case 0xC:
        pj_hit_e444(w, c, rv, 8);
        break;
    case 0x28:
    case 0x32:
    case 0x3C:
        break;
    case 0xEF: {
        s32 n = (s32)(PJ_U32(p + 0xC0) - 1);

        PJ_S32(p + 0xC0) = n;
        if (n <= 0) PJ_U32(p + 0xB8) = PJ_U32(p + 0xBC);
        break;
    }
    case 0xF0:
        PJ_S32(p + 0xB8) = 0xF1;
        break;
    case 0xF1:
        r = 1;
        PJ_S32(p + 0xB8) = -1;
        break;
    }
    return r;
}
/* RKO (28/10/26 18:33) — T5.75 (P2): fn_80142B20 (j.X de Temari, en las dos versiones; 25 694 llamadas como stub por pasada
 * jx en el barrido de T7.12) y fn_8014283C, su chispa (los dos eran stub sin C), desde el asm. Tipo de lbl_80213490:
 *  - 0: como fn_8013E444, nace en el hueco w+0x1C (también de alternativa) del dueño c = w+0x4 con el JObj girado en x
 *    por w+0x28 - 0x4000 y en y por a1 = w+0x24 - c+0x1B0 (leído una vez al principio) y trasladado a la posición
 *    (traslación del hueco + desplazamiento w+0x6C..0x74 girado por a1), que se guarda en w+0x3C..0x44; velocidad w+0x38
 *    por (sen a1 · sen w+0x28, -cos w+0x28, cos a1 · sen w+0x28); punto 0 de la colisión a (0, 0, 0) por la matriz del
 *    hueco; w+0xC0 = w+0x30 (ángulo de caída), w+0xC4 = 1, escala w+0xC8 = 0.4 y su factor w+0xCC = 1.03;
 *  - 0xA (cae): por encima de 12 + suelo (fn_80062090 + fn_80108C7C(2); fcmpo + bge: con NaN no), w+0xC0 += 0x222 y
 *    w+0x30 += 0x666, y una chispa cada 10 frames (GameState +0x34, sin signo); velocidad w+0x38 · (sen w+0x2C ·
 *    sen w+0xC0, -2.5 · cos w+0xC0 en doble, cos w+0x2C · sen w+0xC0), avance con fn_8010C448, escala · factor con
 *    tope 1.5 (≥ en doble; NaN no) y evento de escena 5 (fn_80132790) en su posición; si queda a 1 del suelo o menos
 *    (≤; NaN no), se posa en suelo + 1, evento fn_80132300 (w+0xC4, c, &w+0x3C, w+0x24, 0x7000, 1.0), pasa a 0xB con
 *    velocidad w+0xD0 · (sen w+0x2C · t[0x4000], -t[0x8000], cos w+0x2C · t[0x4000]) y fn_80108D6C(0, -0x200);
 *  - 0xB: avanza (fn_8010C448) y una chispa cada 10 frames;
 *  - 0xF0: w+0xC4 = 0 y sigue como 0xF1 (→ -1 y devuelve 1). 0x32, 0x3C y 0xEE: nada (casos vacíos del original).
 * fn_8014283C(w): generadores con su SRT en la posición w+0x3C.. con la y del suelo (fn_80062090), giro en y -(c+0x1B0)
 * y escala s: 1/0x12 (2.5) salvo en el escenario 0x17 (GameCfg +0x90) con agua (get_disable_water() = 0), donde es
 * 3/1 (1.5); después, siempre 1/0x15 (2.5). */
extern const gf32 lbl_8027AF54;  /* 2π/65536 */
extern const gf32 lbl_8027AF58;  /* 2.5 */
extern const gf32 lbl_8027AF5C;  /* 1.5 */
extern const gf32 lbl_8027AF68;  /* 0.4 */
extern const gf64 lbl_8027AF70;  /* 12.0 */
extern const gf64 lbl_8027AF78;  /* 2.5 */
extern const gf64 lbl_8027AF88;  /* 1.0 */
extern const gf32 lbl_8027AF90;  /* 1.0 */
void fn_80108D6C(s32 x, s32 y);                                                /* eft_proj.c */
void fn_80132300(void* x, void* b, const void* pos, s32 a, s32 k, f32 f);    /* code_80129894.c */
void fn_8014283C(void* wp);
s32 fn_80142B20(void* proj);

/* un generador (kind = enlace del dueño c +0x978, banco, id) con su SRT en la posición w+0x3C.., la y del suelo, giro
 * en y -(c+0x1B0) y escala s (como pj_spark, con las constantes de esta función) */
static void pj_gen_283c(u32 c, u32 w, s32 bank, s32 id, f32 s) {
    void* g = psCreateGeneratorID(PJ_S32(c + 0x978), bank, id);
    u32 srt;
    f32 ry;

    if (g == NULL) return;
    srt = GADDR(psAddGeneratorAppSRT(g, 1));
    PJ_F32(srt + 0x8) = PJ_F32(w + 0x3C);
    PJ_F32(srt + 0xC) = PJ_F32(w + 0x40);
    PJ_F32(srt + 0x10) = PJ_F32(w + 0x44);
    PJ_F32(srt + 0xC) = fn_80062090();
    ry = PPC_FMULS(lbl_8027AF54.v, PJ_I2F(0u - PJ_U32(c + 0x1B0)));
    PJ_F32(srt + 0x14) = lbl_8027AF50.v;
    PJ_F32(srt + 0x18) = ry;
    PJ_F32(srt + 0x1C) = lbl_8027AF50.v;
    PJ_F32(srt + 0x24) = s;
    PJ_F32(srt + 0x28) = s;
    PJ_F32(srt + 0x2C) = s;
}

void fn_8014283C(void* wp) {
    u32 w = GADDR(wp);
    u32 c = PJ_U32(w + 0x4);

    if (((gs32*)(lbl_802261D8 + 0x90))->v != 0x17 || get_disable_water() != 0)
        pj_gen_283c(c, w, 1, 0x12, lbl_8027AF58.v);
    else
        pj_gen_283c(c, w, 3, 1, lbl_8027AF5C.v);
    pj_gen_283c(c, w, 1, 0x15, lbl_8027AF58.v);
}

/* suelo bajo el proyectil: fn_80062090 (escenario) + fn_80108C7C(2), por este orden de llamadas y con fadds */
static f32 pj_floor_2b20(void) {
    f32 h = fn_80108C7C(2);

    return PPC_FADDS(fn_80062090(), h);
}

s32 fn_80142B20(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 r = 0;

    switch (PJ_S32(p + 0xB8)) {
    case 0: {
        u32 c = PJ_U32(w + 0x4);
        u32 a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        u32 mdl = PJ_U32(w + 0x14);
        u32 ax = PJ_U32(w + 0x28);
        u32 a, m, tb, a2;
        f32 m50[12], m20[12];
        f32 sn, cs, s2, x, y, z;

        PSMTXIdentity(m50);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m20, 0x58, PJ_SIN(tb, ax - 0x4000u), PJ_COS(tb, ax - 0x4000u));
        PSMTXConcat(m20, m50, m50);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m20, 0x59, PJ_SIN(tb, a1), PJ_COS(tb, a1));
        PSMTXConcat(m20, m50, m50);
        a = PJ_U32(c + 0x114);
        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(w + 0x1C), PJ_S16(w + 0x1C)));
        /* posición: traslación del hueco + desplazamiento girado por a1 (la tabla se relee; los índices, los de a1) */
        tb = lbl_8027703C.v;
        sn = PJ_SIN(tb, a1);
        cs = PJ_COS(tb, a1);
        x = PPC_FADDS(PJ_F32(m + 0xC), PPC_FMADDS(PJ_F32(w + 0x6C), cs, PPC_FMULS(PJ_F32(w + 0x74), sn)));
        y = PPC_FADDS(PJ_F32(m + 0x1C), PJ_F32(w + 0x70));
        z = PPC_FADDS(PJ_F32(m + 0x2C), PPC_FMADDS(PJ_F32(w + 0x6C), -sn, PPC_FMULS(PJ_F32(w + 0x74), cs)));
        PSMTXTrans(m20, x, y, z);
        PSMTXConcat(m20, m50, m50);
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXCopy(m50, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        a2 = PJ_U32(w + 0x28);
        tb = lbl_8027703C.v;
        s2 = PJ_SIN(tb, a2);
        PJ_F32(w + 0x54) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_SIN(tb, a1)), s2);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x58) = PPC_FMULS(PJ_F32(w + 0x38), -PJ_COS(tb, a2));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x5C) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_COS(tb, a1)), PJ_SIN(tb, a2));
        PJ_U32(w + 0x2C) = a1;
        PJ_U32(w + 0x30) = PJ_U32(w + 0x28);
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        pj_colpt(p, m, lbl_8027AF50.v);
        PJ_U32(w + 0xC0) = PJ_U32(w + 0x30);
        PJ_S32(w + 0xC4) = 1;
        PJ_F32(w + 0xC8) = lbl_8027AF68.v;
        PJ_F32(w + 0xCC) = lbl_8027AF6C.v;
        break;
    }
    case 0xA: {
        u32 c = PJ_U32(w + 0x4);
        u32 tb;
        f32 h;
        gf32 v[3];

        h = pj_floor_2b20();
        if ((f64)PJ_F32(w + 0x40) < lbl_8027AF70.v + (f64)h) {
            PJ_U32(w + 0xC0) = PJ_U32(w + 0xC0) + 0x222;
            PJ_U32(w + 0x30) = PJ_U32(w + 0x30) + 0x666;
            if (((gu32*)(lbl_8022342C + 0x34))->v % 10u == 0) fn_8014283C(DP(void, w));
        }
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x54) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_SIN(tb, PJ_U32(w + 0x2C))), PJ_SIN(tb, PJ_U32(w + 0xC0)));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x58) = PPC_FRSP(lbl_8027AF78.v * (f64)-PJ_COS(tb, PJ_U32(w + 0xC0)));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x5C) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_COS(tb, PJ_U32(w + 0x2C))), PJ_SIN(tb, PJ_U32(w + 0xC0)));
        fn_8010C448(DP(void, w));
        PJ_F32(w + 0xC8) = PPC_FMULS(PJ_F32(w + 0xC8), PJ_F32(w + 0xCC));
        /* fcmpo + cror eq, gt, eq: ≥ (con NaN no) */
        if ((f64)PJ_F32(w + 0xC8) >= lbl_8027AF80.v) PJ_F32(w + 0xC8) = lbl_8027AF5C.v;
        v[0].v = PJ_F32(w + 0x3C);
        v[1].v = PJ_F32(w + 0x40);
        v[2].v = PJ_F32(w + 0x44);
        fn_80132790(DP(void, c), (void*)v, PJ_S32(w + 0x24), PJ_S32(w + 0x30), PJ_F32(w + 0xC8));
        h = pj_floor_2b20();
        /* fcmpo + cror eq, lt, eq: ≤ (con NaN no) */
        if ((f64)PJ_F32(w + 0x40) <= lbl_8027AF88.v + (f64)h) {
            h = pj_floor_2b20();
            PJ_F32(w + 0x40) = PPC_FRSP(lbl_8027AF88.v + (f64)h);
            fn_80132300(DP(void, w + 0xC4), DP(void, c), DP(void, w + 0x3C), PJ_S32(w + 0x24), 0x7000, lbl_8027AF90.v);
            PJ_S32(p + 0xB8) = 0xB;
            tb = lbl_8027703C.v;
            PJ_F32(w + 0x54) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0xD0), PJ_SIN(tb, PJ_U32(w + 0x2C))), PJ_F32(tb + 0x4000));
            tb = lbl_8027703C.v;
            PJ_F32(w + 0x58) = PPC_FMULS(PJ_F32(w + 0xD0), -PJ_F32(tb + 0x8000));
            tb = lbl_8027703C.v;
            PJ_F32(w + 0x5C) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0xD0), PJ_COS(tb, PJ_U32(w + 0x2C))), PJ_F32(tb + 0x4000));
            fn_80108D6C(0, -0x200);
        }
        break;
    }
    case 0xB:
        fn_8010C448(DP(void, w));
        if (((gu32*)(lbl_8022342C + 0x34))->v % 10u == 0) fn_8014283C(DP(void, w));
        break;
    case 0x32:
    case 0x3C:
    case 0xEE:
        break;
    case 0xF0:
        PJ_S32(w + 0xC4) = 0;
        PJ_S32(p + 0xB8) = 0xF1;
        /* fall through */
    case 0xF1:
        r = 1;
        PJ_S32(p + 0xB8) = -1;
        break;
    }
    return r;
}
/* RKO (28/10/26 18:47) — T5.75 (P2): fn_8013BC0C (j.X de Sasuke 1 en SCON4; 278 212 llamadas como stub por pasada jx en el
 * barrido de T7.12), desde el asm. Tipo de lbl_80213490, como el estado 0 de fn_8013B2A4 sin el rival:
 *  - 0: modelo w+0x14 visible (+0x0 |= 1); nace en el hueco w+0x1C/+0x1E del dueño c = w+0x4 con los ángulos de la tabla
 *    lbl_80205098[w+0xBC] (<< 4) si w+0xBC > 0 (cmpwi); giros del JObj del modelo +0xE8 = K·(0x4000 - w+0x28) y +0x38 =
 *    K·(w+0x24 - c+0x1B0), +0x1A4 = 0 y bits 4 en +0xB4/+0x0/+0x168; posición = traslación del hueco + desplazamiento
 *    w+0x6C..0x74 girado en y; matriz identidad al JObj (+0x74) y bit 0x20; velocidad de pj_vel_6b10; w+0x2C/+0x30 y
 *    p+0x30 = -w+0x2C; punto 0 de la colisión a (0, 0, 0) por la matriz del hueco; un generador (banco w+0x8 + 4, id 1)
 *    con su SRT (giros K·(0x4000 - w+0x30) y K·w+0x2C) en la posición: w+0x94/+0x9C (sin generador, nada más);
 *  - 0xA: avanza (fn_8010C448) y el SRT sigue la posición (sin comprobar NULL, como el asm);
 *  - 0x3C: apaga el generador (+0x14 = 1, u16) si lo hay;
 *  - 0xEF/0xF0/0xF1: el fin común (pj_tail; 0xF0 además deja el SRT en la posición y apaga el generador si hay SRT).
 *    0x28 y 0x32: nada (casos vacíos del original). */
s32 fn_8013BC0C(void* proj);

s32 fn_8013BC0C(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 st = PJ_S32(p + 0xB8);

    switch (st) {
    case 0: {
        u32 mdl = PJ_U32(w + 0x14);
        u32 c = PJ_U32(w + 0x4);
        u32 a, m, tb, a1, srt;
        f32 mtx[12];
        f32 x, y, z, sn, cs, r1, r2;
        s32 k;
        void* g;

        PJ_U32(mdl + 0x0) |= 1;
        a = PJ_U32(c + 0x114);
        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(w + 0x1C), PJ_S16(w + 0x1E)));
        PSMTXIdentity(mtx);
        k = PJ_S32(w + 0xBC);
        if (k > 0) {
            PJ_U32(w + 0x24) = PJ_U32(GADDR(lbl_80205098) + ((u32)k << 3)) << 4;
            k = PJ_S32(w + 0xBC);
            PJ_U32(w + 0x28) = PJ_U32(GADDR(lbl_80205098) + ((u32)k << 3) + 4) << 4;
        }
        r1 = PPC_FMULS(lbl_8027AE4C.v, PJ_I2F(0x4000u - PJ_U32(w + 0x28)));
        r2 = PPC_FMULS(lbl_8027AE4C.v, PJ_I2F(PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0)));
        PJ_F32(PJ_U32(mdl + 0x3C) + 0xE8) = r1;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x38) = r2;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x1A4) = lbl_8027AE44.v;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0xB4) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x168) |= 4;
        /* posición: traslación del hueco + desplazamiento girado en y por w+0x24 - c+0x1B0 */
        a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        tb = lbl_8027703C.v;
        sn = PJ_SIN(tb, a1);
        cs = PJ_COS(tb, a1);
        x = PPC_FADDS(PJ_F32(m + 0xC), PPC_FMADDS(PJ_F32(w + 0x6C), cs, PPC_FMULS(PJ_F32(w + 0x74), sn)));
        y = PPC_FADDS(PJ_F32(m + 0x1C), PJ_F32(w + 0x70));
        z = PPC_FADDS(PJ_F32(m + 0x2C), PPC_FMADDS(PJ_F32(w + 0x6C), -sn, PPC_FMULS(PJ_F32(w + 0x74), cs)));
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXCopy(mtx, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        pj_vel_6b10(w, PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0), PJ_U32(w + 0x28));
        PJ_U32(w + 0x2C) = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        PJ_U32(w + 0x30) = PJ_U32(w + 0x28);
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        pj_colpt(p, m, lbl_8027AE44.v);
        g = psCreateGeneratorID(PJ_S32(c + 0x978), (s32)PJ_U8(w + 0x8) + 4, 1);
        if (g == NULL) return 0;
        srt = GADDR(psAddGeneratorAppSRT(g, 0));
        r1 = PPC_FMULS(lbl_8027AE4C.v, PJ_I2F(0x4000u - PJ_U32(w + 0x30)));
        r2 = PPC_FMULS(lbl_8027AE4C.v, PJ_I2F(PJ_U32(w + 0x2C)));
        PJ_F32(srt + 0x14) = r1;
        PJ_F32(srt + 0x18) = r2;
        PJ_F32(srt + 0x1C) = lbl_8027AE44.v;
        PJ_F32(srt + 0x8) = PJ_F32(w + 0x3C);
        PJ_F32(srt + 0xC) = PJ_F32(w + 0x40);
        PJ_F32(srt + 0x10) = PJ_F32(w + 0x44);
        PJ_U32(w + 0x94) = GADDR(g);
        PJ_U32(w + 0x9C) = srt;
        return 0;
    }
    case 0xA: {
        u32 srt;

        fn_8010C448(DP(void, w));
        srt = PJ_U32(w + 0x9C);
        PJ_F32(srt + 0x8) = PJ_F32(w + 0x3C);
        PJ_F32(srt + 0xC) = PJ_F32(w + 0x40);
        PJ_F32(srt + 0x10) = PJ_F32(w + 0x44);
        return 0;
    }
    case 0x3C: {
        u32 g = PJ_U32(w + 0x94);

        if (g != 0) PJ_U16(g + 0x14) = 1;
        return 0;
    }
    case 0xF0: {
        u32 srt = PJ_U32(w + 0x9C);

        if (srt != 0) {
            u32 g;

            PJ_F32(srt + 0x8) = PJ_F32(w + 0x3C);
            PJ_F32(srt + 0xC) = PJ_F32(w + 0x40);
            PJ_F32(srt + 0x10) = PJ_F32(w + 0x44);
            g = PJ_U32(w + 0x94);
            if (g != 0) PJ_U16(g + 0x14) = 1;
        }
        return pj_tail(p, 0xF0);
    }
    case 0xEF:
    case 0xF1:
        return pj_tail(p, st);
    case 0x28:
    case 0x32:
    default:
        return 0;
    }
}
/* RKO (28/10/26 18:50) — T5.75 (P2): fn_8013ABE4 (Sasuke con el sello, 37, en SCON4; 4734 llamadas como stub por pasada en el
 * barrido de T7.12), desde el asm. Tipo de lbl_80213490 que lanza eventos de escena (GameState +0x58, mensaje 0x800 a las
 * tareas de prioridad 0x10, una vez; +0x54 = el +0x4 del dueño + 1). Dueño c = p+0xC8 y modelo mdl = p+0xD8, leídos antes
 * del switch en todos los estados:
 *  - 0: nace en el hueco w+0x1C/+0x1E del objetivo de c (c+0x954 o, si es 0, c+0x40) si p+0x9C tiene el bit 0x200, o de
 *    c si no; JObj girado en x por 0x4000 - w+0x28 y en y por w+0x24 (con el bit 0x400 de p+0x9C) o w+0x24 - c+0x1B0, y
 *    trasladado a la posición (traslación del hueco + desplazamiento w+0x6C..0x74 girado por ese ángulo), que se guarda
 *    antes y después de PSMTXTrans; velocidad de pj_vel_6b10 con w+0x24 - c+0x1B0 (sin el bit, como el asm);
 *    fn_8010C47C(w, 1.0, 1); punto 0 de la colisión a (0, 0, 0) por la matriz del hueco; w+0x64 = 0.5236; giros x e y
 *    del JObj a 0 y el z (+0x1A4) al azar, K·((azar & 0xFFFF) >> 2) - 0x2000); bits 4; evento 8 con +0x860 = c, +0x864
 *    = la matriz del JObj 0 del modelo (fn_80114AE4), +0x868 = &w+0xD4, +0x86C = &p+0x10 y +0x870 = &p+0xB8;
 *  - 0xA: avanza (fn_8010C448) y, por debajo del suelo (fn_80062090; fcmpo + bge: con NaN no), evento 0xA en la
 *    posición (+0xAE0.., con la y leída antes de comparar) con +0x864 = 0 y pasa a 0xF0;
 *  - 0x28: dos eventos 0xB con la dirección normalizada (si su módulo no es 0; fcmpu: con NaN sí) de la posición a los
 *    puntos (0, 10, 10) y (0, -10, 10) del JObj 0 del modelo en +0xAF0..; la posición en +0xAE0.. una vez; pasa a 0xA;
 *  - 0x32 y 0x3C → 0xF0; 0xEF: espera p+0xC0 frames y salta a p+0xBC; 0xF0 → 0xF1 y sigue como 0xF1 (→ -1 y devuelve
 *    1). 0x46: nada (caso vacío del original). */
extern const gf32 lbl_8027AE48;  /* 0.52356684 */
extern const gf32 lbl_8027AE50;  /* 10.0 */
extern const gf32 lbl_8027AE54;  /* -10.0 */
int TskSendMsgTOT(int prio, int msg, int cnt);
s32 fn_8013ABE4(void* proj);

#define GS_U32(o) (((gu32*)(lbl_8022342C + (o)))->v)
#define GS_F32(o) (((gf32*)(lbl_8022342C + (o)))->v)

/* dirección normalizada de la posición w+0x3C.. al punto (0, y, 10) de la matriz m, en GameState +0xAF0.. (solo si su
 * módulo no es 0), y evento 0xB */
static void pj_ev_dir_abe4(u32 w, u32 c, u32 m, f32 y) {
    gf32 v[3];
    f32 mag, inv;

    v[0].v = lbl_8027AE44.v;
    v[1].v = y;
    v[2].v = lbl_8027AE50.v;
    PSMTXMultVec(DP(f32, m), (void*)v, (void*)v);
    v[0].v = PPC_FSUBS(v[0].v, PJ_F32(w + 0x3C));
    v[1].v = PPC_FSUBS(v[1].v, PJ_F32(w + 0x40));
    v[2].v = PPC_FSUBS(v[2].v, PJ_F32(w + 0x44));
    mag = PSVECMag((void*)v);
    if (lbl_8027AE44.v != mag) {
        inv = PPC_FDIVS(lbl_8027AE40.v, mag);
        GS_F32(0xAF0) = PPC_FMULS(v[0].v, inv);
        GS_F32(0xAF4) = PPC_FMULS(v[1].v, inv);
        GS_F32(0xAF8) = PPC_FMULS(v[2].v, inv);
    }
    ((gs32*)(lbl_8022342C + 0x58))->v = 0xB;
    GS_U32(0x54) = PJ_U32(c + 0x4) + 1;
    TskSendMsgTOT(0x10, 0x800, 1);
}

s32 fn_8013ABE4(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 st = PJ_S32(p + 0xB8);
    u32 c = PJ_U32(p + 0xC8);
    u32 mdl = PJ_U32(p + 0xD8);
    s32 r = 0;

    switch (st) {
    case 0: {
        u32 t = PJ_U32(c + 0x954);
        u32 o, a, m, tb, a1;
        f32 m50[12], m20[12];
        f32 sn, cs, x, y, z;
        s32 k;

        if (t == 0) t = PJ_U32(c + 0x40);
        o = (PJ_U32(p + 0x9C) & 0x200) ? t : c;
        a = PJ_U32(o + 0x114);
        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(w + 0x1C), PJ_S16(w + 0x1E)));
        PSMTXIdentity(m50);
        if (PJ_U32(p + 0x9C) & 0x400) {
            a1 = PJ_U32(w + 0x24);
        } else {
            a1 = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        }
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m20, 0x58, PJ_SIN(tb, 0x4000u - PJ_U32(w + 0x28)), PJ_COS(tb, 0x4000u - PJ_U32(w + 0x28)));
        PSMTXConcat(m20, m50, m50);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m20, 0x59, PJ_SIN(tb, a1), PJ_COS(tb, a1));
        PSMTXConcat(m20, m50, m50);
        /* posición: la tabla se relee; los índices, los de a1 */
        tb = lbl_8027703C.v;
        sn = PJ_SIN(tb, a1);
        cs = PJ_COS(tb, a1);
        x = PPC_FADDS(PJ_F32(m + 0xC), PPC_FMADDS(PJ_F32(w + 0x6C), cs, PPC_FMULS(PJ_F32(w + 0x74), sn)));
        y = PPC_FADDS(PJ_F32(m + 0x1C), PJ_F32(w + 0x70));
        z = PPC_FADDS(PJ_F32(m + 0x2C), PPC_FMADDS(PJ_F32(w + 0x6C), -sn, PPC_FMULS(PJ_F32(w + 0x74), cs)));
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXTrans(m20, x, y, z);
        PSMTXConcat(m20, m50, m50);
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXCopy(m50, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        pj_vel_6b10(w, PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0), PJ_U32(w + 0x28));
        PJ_U32(w + 0x2C) = PJ_U32(w + 0x24) - PJ_U32(c + 0x1B0);
        PJ_U32(w + 0x30) = PJ_U32(w + 0x28);
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        fn_8010C47C(DP(void, w), lbl_8027AE40.v, 1);
        pj_colpt(p, m, lbl_8027AE44.v);
        PJ_F32(w + 0x64) = lbl_8027AE48.v;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x38) = lbl_8027AE44.v;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0xE8) = lbl_8027AE44.v;
        /* (rlwinm 14, 2, 17 + srawi/addze): ((azar & 0xFFFF) >> 2) - 0x2000 */
        k = (s32)((HSD_Rand() << 14) & 0x3FFFC000u) / 0x10000 - 0x2000;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x1A4) = PPC_FMULS(lbl_8027AE4C.v, PJ_I2F(k));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0xB4) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x168) |= 4;
        GS_U32(0x860) = c;
        GS_U32(0x864) = GADDR(fn_80114AE4(DP(void, mdl), 0));
        GS_U32(0x868) = w + 0xD4;
        GS_U32(0x86C) = p + 0x10;
        GS_U32(0x870) = p + 0xB8;
        ((gs32*)(lbl_8022342C + 0x58))->v = 8;
        GS_U32(0x54) = PJ_U32(c + 0x4) + 1;
        TskSendMsgTOT(0x10, 0x800, 1);
        break;
    }
    case 0xA: {
        f32 h, y;

        fn_8010C448(DP(void, w));
        h = fn_80062090();
        y = PJ_F32(w + 0x40);
        if (y < h) {
            GS_U32(0x860) = c;
            GS_U32(0x864) = 0;
            GS_F32(0xAE0) = PJ_F32(w + 0x3C);
            GS_F32(0xAE4) = y;
            GS_F32(0xAE8) = PJ_F32(w + 0x44);
            ((gs32*)(lbl_8022342C + 0x58))->v = 0xA;
            GS_U32(0x54) = PJ_U32(c + 0x4) + 1;
            TskSendMsgTOT(0x10, 0x800, 1);
            PJ_S32(p + 0xB8) = 0xF0;
        }
        break;
    }
    case 0x28: {
        u32 m2 = GADDR(fn_80114AE4(DP(void, mdl), 0));

        GS_U32(0x860) = c;
        GS_F32(0xAE0) = PJ_F32(w + 0x3C);
        GS_F32(0xAE4) = PJ_F32(w + 0x40);
        GS_F32(0xAE8) = PJ_F32(w + 0x44);
        pj_ev_dir_abe4(w, c, m2, lbl_8027AE50.v);
        pj_ev_dir_abe4(w, c, m2, lbl_8027AE54.v);
        PJ_S32(p + 0xB8) = 0xA;
        break;
    }
    case 0x32:
    case 0x3C:
        PJ_S32(p + 0xB8) = 0xF0;
        break;
    case 0x46:
        break;
    case 0xEF: {
        s32 n = (s32)(PJ_U32(p + 0xC0) - 1);

        PJ_S32(p + 0xC0) = n;
        if (n <= 0) PJ_U32(p + 0xB8) = PJ_U32(p + 0xBC);
        break;
    }
    case 0xF0:
        PJ_S32(p + 0xB8) = 0xF1;
        /* fall through */
    case 0xF1:
        r = 1;
        PJ_S32(p + 0xB8) = -1;
        break;
    }
    return r;
}

/* RKO (30/10/26 08:24) — T5.79 (P4): fn_8013E0E8, proyectil 60 de lbl_80213490 (lbl_80213490+0xF0), desde el asm; gemelo de fn_8013E444 sin
 * su efecto de escena ni sus golpes. 0: posición en el hueco w+0x1C (alternativa w+0x1E) del dueño más el desplazamiento
 * w+0x6C-+0x74 girado por a1 = w+0x24 − dueño+0x1B0; matriz del modelo = giro x (0x4000 − w+0x28) · giro y (a1); velocidad con
 * la rapidez w+0x38 (a1 y la dirección w+0x28 releída tras copiar la matriz); w+0x2C = a1 (el calculado antes de la copia),
 * w+0x30 = w+0x28 y p+0x30 = −w+0x2C. 0xA: sigue al hueco con w+0x2C. 0xEF: espera p+0xC0 frames y salta a p+0xBC. 0xF0/0xF1:
 * fin (−1, devuelve 1). Los demás estados (0x28, 0x32, 0x3C…) no hacen nada. */
s32 fn_8013E0E8(void* proj);

s32 fn_8013E0E8(void* proj) {
    u32 p = GADDR(proj);
    s32 st = PJ_S32(p + 0xB8);
    u32 c = PJ_U32(p + 0xC8);
    u32 mdl = PJ_U32(p + 0xD8);
    s32 r = 0;

    switch (st) {
    case 0: {
        u32 a = PJ_U32(c + 0x114);
        u32 m, tb, a1, a2;
        f32 m50[12], m20[12];
        f32 sn, cs, x, y, z;

        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(p + 0xE0), PJ_S16(p + 0xE2)));
        PSMTXIdentity(m50);
        a2 = 0x4000u - PJ_U32(p + 0xEC);
        a1 = PJ_U32(p + 0xE8) - PJ_U32(c + 0x1B0);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m20, 0x58, PJ_SIN(tb, a2), PJ_COS(tb, a2));
        PSMTXConcat(m20, m50, m50);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m20, 0x59, PJ_SIN(tb, a1), PJ_COS(tb, a1));
        PSMTXConcat(m20, m50, m50);
        /* posición: traslación del hueco + desplazamiento girado en y por a1 (releído) */
        a1 = PJ_U32(p + 0xE8) - PJ_U32(c + 0x1B0);
        tb = lbl_8027703C.v;
        sn = PJ_SIN(tb, a1);
        cs = PJ_COS(tb, a1);
        x = PPC_FADDS(PJ_F32(m + 0xC), PPC_FMADDS(PJ_F32(p + 0x130), cs, PPC_FMULS(PJ_F32(p + 0x138), sn)));
        y = PPC_FADDS(PJ_F32(m + 0x1C), PJ_F32(p + 0x134));
        z = PPC_FADDS(PJ_F32(m + 0x2C), PPC_FMADDS(PJ_F32(p + 0x130), -sn, PPC_FMULS(PJ_F32(p + 0x138), cs)));
        PJ_F32(p + 0x100) = x;
        PJ_F32(p + 0x104) = y;
        PJ_F32(p + 0x108) = z;
        PSMTXCopy(m50, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        /* velocidad: la tabla y la rapidez se releen; los índices de a1 son los de arriba */
        a2 = PJ_U32(p + 0xEC);
        tb = lbl_8027703C.v;
        PJ_F32(p + 0x118) = PPC_FMULS(PPC_FMULS(PJ_F32(p + 0xFC), PJ_SIN(tb, a1)), PJ_SIN(tb, a2));
        tb = lbl_8027703C.v;
        PJ_F32(p + 0x11C) = PPC_FMULS(PJ_F32(p + 0xFC), -PJ_COS(tb, a2));
        tb = lbl_8027703C.v;
        PJ_F32(p + 0x120) = PPC_FMULS(PPC_FMULS(PJ_F32(p + 0xFC), PJ_COS(tb, a1)), PJ_SIN(tb, a2));
        PJ_U32(p + 0xF0) = a1;
        PJ_U32(p + 0xF4) = PJ_U32(p + 0xEC);
        PJ_U32(p + 0x30) = 0u - PJ_U32(p + 0xF0);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        break;
    }
    case 0xA: {
        u32 a = PJ_U32(c + 0x114);
        u32 m, tb, a1;
        f32 sn, cs, x, y, z;

        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PJ_U32(a + 0x3C)), PJ_S16(p + 0xE0), PJ_S16(p + 0xE2)));
        a1 = PJ_U32(p + 0xF0);
        tb = lbl_8027703C.v;
        sn = PJ_SIN(tb, a1);
        cs = PJ_COS(tb, a1);
        x = PPC_FADDS(PJ_F32(m + 0xC), PPC_FMADDS(PJ_F32(p + 0x130), cs, PPC_FMULS(PJ_F32(p + 0x138), sn)));
        y = PPC_FADDS(PJ_F32(m + 0x1C), PJ_F32(p + 0x134));
        z = PPC_FADDS(PJ_F32(m + 0x2C), PPC_FMADDS(PJ_F32(p + 0x130), -sn, PPC_FMULS(PJ_F32(p + 0x138), cs)));
        PJ_F32(p + 0x100) = x;
        PJ_F32(p + 0x104) = y;
        PJ_F32(p + 0x108) = z;
        break;
    }
    case 0xEF: {
        s32 n = PJ_S32(p + 0xC0) - 1;

        PJ_S32(p + 0xC0) = n;
        if (n <= 0) PJ_S32(p + 0xB8) = PJ_S32(p + 0xBC);
        break;
    }
    case 0xF0:
        PJ_S32(p + 0xB8) = 0xF1;
        /* fall through */
    case 0xF1:
        r = 1;
        PJ_S32(p + 0xB8) = -1;
        break;
    }
    return r;
}
#undef GS_U32
#undef GS_F32
#undef PJ_S16W
#undef PJ_U32
#undef PJ_S32
#undef PJ_S16
#undef PJ_U16
#undef PJ_U8
#undef PJ_F32
#undef PJ_SIN
#undef PJ_COS
#undef PJ_I2F
#undef F32G
/* RKO (28/10/26 18:18) — T5.75 (P2): Anko (personaje 0x16), desde el asm. Las tres eran stub sin C; las alcanzan solo sus
 * técnicas de chakra (barrido de T7.12, docs/f7/mando.md §8):
 *  - fn_80145AE8: manejador de lbl_80212868 (evento de escena 0 con la matriz del hueco, despachado por fn_800E9518 con
 *    (seq, b, pc)). Con el stub, que devuelve NULL, la VM repetía la instrucción y Anko se quedaba para siempre en la
 *    técnica final 403 tras 5X (SCON4). o = b+0x954 (o b+0x40 si es 0). GameState +0x868 = matriz del hueco pc[0] de o
 *    (fn_80114B0C con su +0x114 y el +0x3C de este, sin alternativa; en crudo), +0xAF0/+0xAF4/+0xAF8 = 0.1 · el float
 *    pc[3] (fmul en doble y frsp), +0x64 = pc[1] << 4, +0x68 = pc[2] << 4, +0x860 = b, +0x864 = o y el evento 0 en
 *    +0x58; mensaje 0x800 a las tareas de prioridad 0x10, una vez. Sigue en pc + 4.
 *  - fn_80145BB0 y fn_80145BAC: entradas vacías (blr) de las tablas por personaje lbl_802135C8 (carga) y lbl_80213670
 *    (liberación), void (*)(void) como fn_801157D8. */
struct _SEQ_T;
int TskSendMsgTOT(int prio, int msg, int cnt);
extern const gf64 lbl_8027B078;  /* 0.1 */
unsigned int* fn_80145AE8(struct _SEQ_T* seq, void* b, unsigned int* pc);
void fn_80145BAC(void);
void fn_80145BB0(void);

unsigned int* fn_80145AE8(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* g = lbl_8022342C;
    u32 o = ((gu32*)((u8*)b + 0x954))->v;
    u8* a;
    u32 m;
    f32 f;

    (void)seq;
    if (o == 0) o = ((gu32*)((u8*)b + 0x40))->v;
    a = DP(u8, ((gu32*)(DP(u8, o) + 0x114))->v);
    m = GA_RAW(fn_80114B0C(a, DP(void, ((gu32*)(a + 0x3C))->v), (s32)((gu32*)pc)[0].v, -1));
    ((gu32*)(g + 0x868))->v = m;
    f = PPC_FRSP(lbl_8027B078.v * (f64)((gf32*)pc)[3].v);
    ((gf32*)(g + 0xAF0))->v = f;
    ((gf32*)(g + 0xAF4))->v = f;
    ((gf32*)(g + 0xAF8))->v = f;
    ((gu32*)(g + 0x64))->v = ((gu32*)pc)[1].v << 4;
    ((gu32*)(g + 0x860))->v = GADDR(b);
    ((gu32*)(g + 0x68))->v = ((gu32*)pc)[2].v << 4;
    ((gu32*)(g + 0x864))->v = o;
    ((gs32*)(g + 0x58))->v = 0;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 4;
}

void fn_80145BAC(void) {
}

void fn_80145BB0(void) {
}
/* RKO (28/10/26 18:24) — T5.75 (P3): fn_80133AFC, desde el asm (era stub; solo la alcanzan las técnicas de chakra de Kiba (16) y
 * Akamaru (17) en SCON4: ~7800 llamadas por pasada en el barrido de T7.12, docs/f7/mando.md §8). Tipo de lbl_80213490 con el
 * estado en p+0xB8 (w = p+0xC4, dueño c = w+0x4, modelo w+0x14):
 *  - 0: matriz giro X (0x4000 - w+0x28) · giro Y (a = w+0x24 - +0x1B0 de c + 0x8000) en el +0x74 del +0x3C del modelo
 *    (+0x0 |= 0x20); posición w+0x3C-+0x44 = traslación del hueco w+0x1C/+0x1E (alternativa) de c + w+0x6C..0x74 girado
 *    en y por a; velocidad w+0x38 · (sen a · sen w+0x28, -cos w+0x28, cos a · sen w+0x28); w+0x2C = a, w+0x30 = w+0x28,
 *    p+0x30 = -a, p+0x34 = p+0x38 = 0; punto 0 del modelo de la colisión (p+0x58) por la matriz del hueco; generador
 *    (enlace +0x978 de c, banco w+0x8 + 4, id 0) con su SRT: escala 0.5, giro y K·a (K = 2π/65536), posición = hueco +
 *    w+0xA4/w+0xAC girado por a - 0x8000 con la y del suelo (fn_80062090); generador y SRT en w+0x94/w+0x9C;
 *  - 0xA: frena la velocidad (· 0.955) y fn_8010C448 (mueve w);
 *  - 0xEF: espera p+0xC0 frames y pasa a p+0xBC; 0xF0/0xF1: fin (devuelve 1); el resto (0x28, 0x32, 0x3C…), nada. */
extern gu32 lbl_8027703C;        /* tabla de senos (f32, 0x4000 por vuelta; coseno = +0x1000) */
extern const gf32 lbl_8027ACE0;  /* 0.0 */
extern const gf32 lbl_8027ACE4;  /* 0.5 */
extern const gf32 lbl_8027ACE8;  /* 2π/65536 */
extern const gf32 lbl_8027ACEC;  /* 0.955 */
void* fn_80114B0C(void* ap, void* mp, s32 i, s32 alt); /* code_8010a6ac.c: matriz del hueco i */
void fn_8010C448(void* w);                             /* code_8010a6ac.c */
f32 fn_80062090(void);                                 /* stage.c */
void PSMTXIdentity(f32* m);
void PSMTXCopy(const f32* src, f32* dst);
void PSMTXConcat(const f32* a, const f32* b, f32* ab);
void PSMTXMultVec(const f32* m, const void* src, void* dst);
void PSMTXRotTrig(f32* m, char axis, f32 sinA, f32 cosA);
void* psCreateGeneratorID(s32 kind, s32 bank, s32 id);
void* psAddGeneratorAppSRT(void* gen, s32 flag);
s32 fn_80133AFC(void* proj);

#define PQ_U32(a) (DP(gu32, (a))->v)
#define PQ_S32(a) (DP(gs32, (a))->v)
#define PQ_S16(a) (DP(gs16, (a))->v)
#define PQ_U8(a)  (DP(gu8, (a))->v)
#define PQ_F32(a) (DP(gf32, (a))->v)
/* seno y coseno de la tabla t para el ángulo a (0x10000 por vuelta): índice ((a + 2) >> 2 con signo) · 4, 16 bits */
#define PQ_SIN(t, a) PQ_F32((t) + (((u32)((s32)((u32)(a) + 2u) >> 2) << 2) & 0xFFFC))
#define PQ_COS(t, a) PQ_F32((t) + ((((u32)((s32)((u32)(a) + 2u) >> 2) + 0x1000u) << 2) & 0xFFFC))
/* entero → float con signo (el 0x43300000_80000000 del asm + fsubs) */
#define PQ_I2F(x) ((f32)(s32)(x))

s32 fn_80133AFC(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 r = 0;

    switch (PQ_S32(p + 0xB8)) {
    case 0: {
        u32 c = PQ_U32(w + 0x4);
        u32 mdl = PQ_U32(w + 0x14);
        u32 a, m, tb, s, srt, ax, ay, a1, a28;
        f32 m44[12], m14[12];
        f32 sn, cs, x, y, z, ry;
        void* g;

        a = PQ_U32(c + 0x114);
        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PQ_U32(a + 0x3C)), PQ_S16(w + 0x1C), PQ_S16(w + 0x1E)));
        PSMTXIdentity(m44);
        ax = 0x4000u - PQ_U32(w + 0x28);
        ay = PQ_U32(w + 0x24) - PQ_U32(c + 0x1B0) + 0x8000u;
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x58, PQ_SIN(tb, ax), PQ_COS(tb, ax));
        PSMTXConcat(m14, m44, m44);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x59, PQ_SIN(tb, ay), PQ_COS(tb, ay));
        PSMTXConcat(m14, m44, m44);
        /* posición: traslación del hueco + w+0x6C..0x74 girado en y por a */
        tb = lbl_8027703C.v;
        sn = PQ_SIN(tb, ay);
        cs = PQ_COS(tb, ay);
        x = PPC_FADDS(PQ_F32(m + 0xC), PPC_FMADDS(PQ_F32(w + 0x6C), cs, PPC_FMULS(PQ_F32(w + 0x74), sn)));
        y = PPC_FADDS(PQ_F32(m + 0x1C), PQ_F32(w + 0x70));
        z = PPC_FADDS(PQ_F32(m + 0x2C), PPC_FMADDS(PQ_F32(w + 0x6C), -sn, PPC_FMULS(PQ_F32(w + 0x74), cs)));
        PQ_F32(w + 0x3C) = x;
        PQ_F32(w + 0x40) = y;
        PQ_F32(w + 0x44) = z;
        PSMTXCopy(m44, DP(f32, PQ_U32(mdl + 0x3C) + 0x74));
        PQ_U32(PQ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        /* velocidad: w+0x38 · (sen a · sen w+0x28, -cos w+0x28, cos a · sen w+0x28) */
        a28 = PQ_U32(w + 0x28);
        tb = lbl_8027703C.v;
        PQ_F32(w + 0x54) = PPC_FMULS(PPC_FMULS(PQ_F32(w + 0x38), PQ_SIN(tb, ay)), PQ_SIN(tb, a28));
        tb = lbl_8027703C.v;
        PQ_F32(w + 0x58) = PPC_FMULS(PQ_F32(w + 0x38), -PQ_COS(tb, a28));
        tb = lbl_8027703C.v;
        PQ_F32(w + 0x5C) = PPC_FMULS(PPC_FMULS(PQ_F32(w + 0x38), PQ_COS(tb, ay)), PQ_SIN(tb, a28));
        PQ_U32(w + 0x2C) = ay;
        PQ_U32(w + 0x30) = PQ_U32(w + 0x28);
        PQ_U32(p + 0x30) = 0u - PQ_U32(w + 0x2C);
        PQ_U32(p + 0x34) = 0;
        PQ_U32(p + 0x38) = 0;
        /* punto 0 del modelo de la colisión (p+0x58): (0, 0, 0) por la matriz del hueco */
        s = PQ_U32(PQ_U32(p + 0x58) + 0x3C);
        PQ_F32(s + 0x20) = lbl_8027ACE0.v;
        PQ_F32(s + 0x24) = lbl_8027ACE0.v;
        PQ_F32(s + 0x28) = lbl_8027ACE0.v;
        PQ_F32(s + 0x30) = PQ_F32(s + 0x20);
        PQ_F32(s + 0x34) = PQ_F32(s + 0x24);
        PQ_F32(s + 0x38) = PQ_F32(s + 0x28);
        PSMTXMultVec(DP(f32, m), DP(void, s + 0x30), DP(void, s + 0x30));
        g = psCreateGeneratorID(PQ_S32(c + 0x978), (s32)PQ_U8(w + 0x8) + 4, 0);
        if (g == NULL) break;
        srt = GADDR(psAddGeneratorAppSRT(g, 1));
        PQ_F32(srt + 0x24) = lbl_8027ACE4.v;
        PQ_F32(srt + 0x28) = lbl_8027ACE4.v;
        PQ_F32(srt + 0x2C) = lbl_8027ACE4.v;
        ry = PPC_FMULS(lbl_8027ACE8.v, PQ_I2F(ay));
        PQ_F32(srt + 0x14) = lbl_8027ACE0.v;
        PQ_F32(srt + 0x18) = ry;
        PQ_F32(srt + 0x1C) = lbl_8027ACE0.v;
        /* posición del SRT: hueco + w+0xA4/w+0xAC girado por w+0x24 - +0x1B0; y del suelo (el asm lee z antes de la
         * llamada y vuelve a leer la tabla y w+0xA4/w+0xAC después) */
        a1 = PQ_U32(w + 0x24) - PQ_U32(c + 0x1B0);
        tb = lbl_8027703C.v;
        x = PPC_FADDS(PQ_F32(m + 0xC), PPC_FMADDS(PQ_F32(w + 0xA4), PQ_COS(tb, a1), PPC_FMULS(PQ_F32(w + 0xAC), PQ_SIN(tb, a1))));
        z = PQ_F32(m + 0x2C);
        y = fn_80062090();
        tb = lbl_8027703C.v;
        PQ_F32(srt + 0x8) = x;
        PQ_F32(srt + 0xC) = y;
        PQ_F32(srt + 0x10) = PPC_FADDS(z, PPC_FMADDS(PQ_F32(w + 0xA4), -PQ_SIN(tb, a1), PPC_FMULS(PQ_F32(w + 0xAC), PQ_COS(tb, a1))));
        PQ_U32(w + 0x94) = GADDR(g);
        PQ_U32(w + 0x9C) = srt;
        break;
    }
    case 0xA:
        PQ_F32(w + 0x54) = PPC_FMULS(PQ_F32(w + 0x54), lbl_8027ACEC.v);
        PQ_F32(w + 0x58) = PPC_FMULS(PQ_F32(w + 0x58), lbl_8027ACEC.v);
        PQ_F32(w + 0x5C) = PPC_FMULS(PQ_F32(w + 0x5C), lbl_8027ACEC.v);
        fn_8010C448(DP(void, w));
        break;
    case 0xEF: {
        s32 n = (s32)(PQ_U32(p + 0xC0) - 1);

        PQ_S32(p + 0xC0) = n;
        if (n <= 0) PQ_U32(p + 0xB8) = PQ_U32(p + 0xBC);
        break;
    }
    case 0xF0:
        PQ_S32(p + 0xB8) = 0xF1;
        /* fall through */
    case 0xF1:
        PQ_S32(p + 0xB8) = -1;
        r = 1;
        break;
    default:
        break;
    }
    return r;
}
#undef PQ_U32
#undef PQ_S32
#undef PQ_S16
#undef PQ_U8
#undef PQ_F32
#undef PQ_SIN
#undef PQ_COS
#undef PQ_I2F
/* RKO (28/10/26 18:24) — T5.75 (P3): fn_80133F34, desde el asm (era stub; solo la alcanzan las técnicas de chakra de Gaara (18), en
 * las dos versiones: ~4900 llamadas por pasada en el barrido de T7.12, docs/f7/mando.md §8). Tipo de lbl_80213490 con el
 * estado en p+0xB8 (dueño c = p+0xC8, modelo p+0xD8, hueco p+0xE0/+0xE2 con alternativa, ángulos p+0xE8/+0xEC y los
 * guardados en p+0xF0/+0xF4, desplazamiento p+0x130..0x138, posición p+0x100..0x108):
 *  - 0: matriz giro X (0x4000 - p+0xEC) · giro Y (a = p+0xE8 - +0x1B0 de c) en el +0x74 del +0x3C del modelo
 *    (+0x0 |= 0x20); posición = traslación del hueco + p+0x130/p+0x138 girado en y por a, con y = p+0x134 + la y del
 *    suelo (fn_80062090); p+0xF0 = a, p+0xF4 = p+0xEC, p+0x30 = -a, p+0x34 = p+0x38 = 0; el modelo se enseña
 *    (+0x0 |= 0x40, el bit 0x2 en sus huecos —+0x38 de 0xB4 B en +0x3C— salvo el 0) y animación 0 (fn_80063EE4);
 *  - 0xA: la posición otra vez, girada por p+0xF0;
 *  - 0xB: si p+0x5C → +0x6C tiene +0xC4 = 0x3D (s16), quita los bits 0x40000000 y 0x4 de +0x130 de c; 0xC: los pone;
 *  - 0xEF: espera p+0xC0 frames y pasa a p+0xBC; 0xF0/0xF1: fin (devuelve 1); el resto, nada. */
extern gu32 lbl_8027703C;        /* tabla de senos (f32, 0x4000 por vuelta; coseno = +0x1000) */
extern const gf32 lbl_8027ACFC;  /* 0.0 */
void* fn_80114B0C(void* ap, void* mp, s32 i, s32 alt); /* code_8010a6ac.c: matriz del hueco i */
f32 fn_80062090(void);                                 /* stage.c */
void fn_80063EE4(void* m, f32 frame);                  /* HSD_JObjReqAnimAll(m+0x34, frame) */
void PSMTXIdentity(f32* m);
void PSMTXCopy(const f32* src, f32* dst);
void PSMTXConcat(const f32* a, const f32* b, f32* ab);
void PSMTXRotTrig(f32* m, char axis, f32 sinA, f32 cosA);
s32 fn_80133F34(void* proj);

#define PQ_U32(a) (DP(gu32, (a))->v)
#define PQ_S32(a) (DP(gs32, (a))->v)
#define PQ_S16(a) (DP(gs16, (a))->v)
#define PQ_F32(a) (DP(gf32, (a))->v)
/* seno y coseno de la tabla t para el ángulo a (0x10000 por vuelta): índice ((a + 2) >> 2 con signo) · 4, 16 bits */
#define PQ_SIN(t, a) PQ_F32((t) + (((u32)((s32)((u32)(a) + 2u) >> 2) << 2) & 0xFFFC))
#define PQ_COS(t, a) PQ_F32((t) + ((((u32)((s32)((u32)(a) + 2u) >> 2) + 0x1000u) << 2) & 0xFFFC))

/* posición del proyectil: traslación del hueco + p+0x130/p+0x138 girado en y por el ángulo de p+off, con y = p+0x134 +
 * la y del suelo; el asm lee z del hueco antes de fn_80062090 y la tabla, el ángulo y el desplazamiento otra vez después */
static void pq_pos_80133f34(u32 p, u32 c, u32 off) {
    u32 a = PQ_U32(c + 0x114);
    u32 m = GADDR(fn_80114B0C(DP(void, a), DP(void, PQ_U32(a + 0x3C)), PQ_S16(p + 0xE0), PQ_S16(p + 0xE2)));
    u32 an = PQ_U32(p + off);
    u32 tb = lbl_8027703C.v;
    f32 x, y, z;

    x = PPC_FADDS(PQ_F32(m + 0xC), PPC_FMADDS(PQ_F32(p + 0x130), PQ_COS(tb, an), PPC_FMULS(PQ_F32(p + 0x138), PQ_SIN(tb, an))));
    z = PQ_F32(m + 0x2C);
    y = fn_80062090();
    an = PQ_U32(p + off);
    tb = lbl_8027703C.v;
    y = PPC_FADDS(PQ_F32(p + 0x134), y);
    z = PPC_FADDS(z, PPC_FMADDS(PQ_F32(p + 0x130), -PQ_SIN(tb, an), PPC_FMULS(PQ_F32(p + 0x138), PQ_COS(tb, an))));
    PQ_F32(p + 0x100) = x;
    PQ_F32(p + 0x104) = y;
    PQ_F32(p + 0x108) = z;
}

s32 fn_80133F34(void* proj) {
    u32 p = GADDR(proj);
    u32 c = PQ_U32(p + 0xC8);
    s32 r = 0;

    switch (PQ_S32(p + 0xB8)) {
    case 0: {
        u32 ax = 0x4000u - PQ_U32(p + 0xEC);
        u32 a1 = PQ_U32(p + 0xE8) - PQ_U32(c + 0x1B0);
        u32 mdl = PQ_U32(p + 0xD8);
        u32 tb, a, m, i, off;
        f32 m44[12], m14[12];
        f32 x, y, z;

        PSMTXIdentity(m44);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x58, PQ_SIN(tb, ax), PQ_COS(tb, ax));
        PSMTXConcat(m14, m44, m44);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x59, PQ_SIN(tb, a1), PQ_COS(tb, a1));
        PSMTXConcat(m14, m44, m44);
        a = PQ_U32(c + 0x114);
        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PQ_U32(a + 0x3C)), PQ_S16(p + 0xE0), PQ_S16(p + 0xE2)));
        tb = lbl_8027703C.v;
        x = PPC_FADDS(PQ_F32(m + 0xC), PPC_FMADDS(PQ_F32(p + 0x130), PQ_COS(tb, a1), PPC_FMULS(PQ_F32(p + 0x138), PQ_SIN(tb, a1))));
        z = PQ_F32(m + 0x2C);
        y = fn_80062090();
        tb = lbl_8027703C.v;
        y = PPC_FADDS(PQ_F32(p + 0x134), y);
        z = PPC_FADDS(z, PPC_FMADDS(PQ_F32(p + 0x130), -PQ_SIN(tb, a1), PPC_FMULS(PQ_F32(p + 0x138), PQ_COS(tb, a1))));
        PQ_F32(p + 0x100) = x;
        PQ_F32(p + 0x104) = y;
        PQ_F32(p + 0x108) = z;
        PSMTXCopy(m44, DP(f32, PQ_U32(mdl + 0x3C) + 0x74));
        PQ_U32(PQ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        PQ_U32(p + 0xF0) = a1;
        PQ_U32(p + 0xF4) = PQ_U32(p + 0xEC);
        PQ_U32(p + 0x30) = 0u - PQ_U32(p + 0xF0);
        PQ_U32(p + 0x34) = 0;
        PQ_U32(p + 0x38) = 0;
        /* modelo: +0x0 |= 0x40, el bit 0x2 en todos sus huecos salvo el 0, y animación 0 */
        PQ_U32(mdl + 0x0) |= 0x40;
        for (i = 0, off = 0; (s32)i < PQ_S32(mdl + 0x38); i++, off += 0xB4) {
            PQ_U32(PQ_U32(mdl + 0x3C) + off) |= 2;
        }
        PQ_U32(PQ_U32(mdl + 0x3C) + 0x0) &= ~2u;
        fn_80063EE4(DP(void, mdl), lbl_8027ACFC.v);
        break;
    }
    case 0xA:
        pq_pos_80133f34(p, c, 0xF0);
        break;
    case 0xB: {
        u32 q = PQ_U32(p + 0x5C);

        if (q == 0) break;
        q = PQ_U32(q + 0x6C);
        if (q == 0) break;
        if (PQ_S16(q + 0xC4) != 0x3D) break;
        PQ_U32(c + 0x130) &= 0xBFFFFFFBu;
        break;
    }
    case 0xC:
        PQ_U32(c + 0x130) |= 0x40000004u;
        break;
    case 0xEF: {
        s32 n = (s32)(PQ_U32(p + 0xC0) - 1);

        PQ_S32(p + 0xC0) = n;
        if (n <= 0) PQ_U32(p + 0xB8) = PQ_U32(p + 0xBC);
        break;
    }
    case 0xF0:
        PQ_S32(p + 0xB8) = 0xF1;
        /* fall through */
    case 0xF1:
        PQ_S32(p + 0xB8) = -1;
        r = 1;
        break;
    default:
        break;
    }
    return r;
}
#undef PQ_U32
#undef PQ_S32
#undef PQ_S16
#undef PQ_F32
#undef PQ_SIN
#undef PQ_COS
/* RKO (28/10/26 18:25) — T5.75 (P3): fn_8013441C y fn_80134308, desde el asm (fn_8013441C era stub; solo la alcanzan las técnicas de
 * chakra de Gaara (18), en las dos versiones: ~4900 llamadas por pasada en el barrido de T7.12, docs/f7/mando.md §8; con ella
 * se alcanza fn_80134308, también sin C). Mismos campos que fn_80133F34 (dueño c = p+0xC8, modelo p+0xD8, banco p+0xCC,
 * generador y SRT en p+0x158/p+0x160, peticiones p+0x180/p+0x184):
 *  - fn_80134308(p, k): generador (enlace +0x978 de c, banco p+0xCC + 4, id 8) con su SRT: giro X K·(0x4000 - p+0xF4),
 *    giro Y K·p+0xF0 (K = 2π/65536), Z 0, en la traslación de mundo del JObj (+0xA8, +0x50/+0x60/+0x70) del hueco k del
 *    modelo y escala 1; generador y SRT en p+0x158/p+0x160;
 *  - fn_8013441C, estado p+0xB8: 0 = matriz giro X (0x4000 - p+0xEC) · giro Y (a = p+0xE8 - +0x1B0 de c) en el +0x74 del
 *    +0x3C del modelo (+0x0 |= 0x20), posición p+0x100..0x108 = traslación del hueco p+0xE0/+0xE2 + p+0x130..0x138 girado
 *    en y por a (sin suelo), p+0xF0 = a (releído), p+0xF4 = p+0xEC, p+0x30 = -a, p+0x34 = p+0x38 = 0, el modelo se enseña
 *    (+0x0 |= 0x40, bit 0x2 en sus huecos salvo el 0, animación 0) y p+0x180 = p+0x184 = 0; 0xA = con p+0x180, un
 *    generador (id 4) como el de fn_80134308 en p+0x100..0x108 más 7·(sen, -, cos) de p+0xF0 (fmadd en doble y frsp), y
 *    p+0x180 = 0; con p+0x184, dos veces fn_80134308 con los huecos 6, 7, 8 y 9, y p+0x184 = 0; 0xEF = espera p+0xC0
 *    frames y pasa a p+0xBC; 0xF0/0xF1 = fin (devuelve 1); el resto, nada. */
extern gu32 lbl_8027703C;        /* tabla de senos (f32, 0x4000 por vuelta; coseno = +0x1000) */
extern const gf32 lbl_8027ACF8;  /* 2π/65536 */
extern const gf32 lbl_8027ACFC;  /* 0.0 */
extern const gf32 lbl_8027AD00;  /* 1.0 */
extern const gf64 lbl_8027AD10;  /* 7.0 */
void* fn_80114B0C(void* ap, void* mp, s32 i, s32 alt); /* code_8010a6ac.c: matriz del hueco i */
void fn_80063EE4(void* m, f32 frame);                  /* HSD_JObjReqAnimAll(m+0x34, frame) */
void PSMTXIdentity(f32* m);
void PSMTXCopy(const f32* src, f32* dst);
void PSMTXConcat(const f32* a, const f32* b, f32* ab);
void PSMTXRotTrig(f32* m, char axis, f32 sinA, f32 cosA);
void* psCreateGeneratorID(s32 kind, s32 bank, s32 id);
void* psAddGeneratorAppSRT(void* gen, s32 flag);
void fn_80134308(void* proj, s32 k);
s32 fn_8013441C(void* proj);

#define PQ_U32(a) (DP(gu32, (a))->v)
#define PQ_S32(a) (DP(gs32, (a))->v)
#define PQ_S16(a) (DP(gs16, (a))->v)
#define PQ_U8(a)  (DP(gu8, (a))->v)
#define PQ_F32(a) (DP(gf32, (a))->v)
/* seno y coseno de la tabla t para el ángulo a (0x10000 por vuelta): índice ((a + 2) >> 2 con signo) · 4, 16 bits */
#define PQ_SIN(t, a) PQ_F32((t) + (((u32)((s32)((u32)(a) + 2u) >> 2) << 2) & 0xFFFC))
#define PQ_COS(t, a) PQ_F32((t) + ((((u32)((s32)((u32)(a) + 2u) >> 2) + 0x1000u) << 2) & 0xFFFC))
/* entero → float con signo (el 0x43300000_80000000 del asm + fsubs) */
#define PQ_I2F(x) ((f32)(s32)(x))

void fn_80134308(void* proj, s32 k) {
    u32 p = GADDR(proj);
    u32 mdl = PQ_U32(p + 0xD8);
    void* g = psCreateGeneratorID(PQ_S32(PQ_U32(p + 0xC8) + 0x978), (s32)PQ_U8(p + 0xCC) + 4, 8);
    u32 srt, j;

    if (g == NULL) return;
    srt = GADDR(psAddGeneratorAppSRT(g, 1));
    PQ_F32(srt + 0x14) = PPC_FMULS(lbl_8027ACF8.v, PQ_I2F(0x4000u - PQ_U32(p + 0xF4)));
    PQ_F32(srt + 0x18) = PPC_FMULS(lbl_8027ACF8.v, PQ_I2F(PQ_U32(p + 0xF0)));
    PQ_F32(srt + 0x1C) = lbl_8027ACFC.v;
    j = PQ_U32(PQ_U32(mdl + 0x3C) + (u32)k * 0xB4u + 0xA8);
    PQ_F32(srt + 0x8) = PQ_F32(j + 0x50);
    PQ_F32(srt + 0xC) = PQ_F32(j + 0x60);
    PQ_F32(srt + 0x10) = PQ_F32(j + 0x70);
    PQ_F32(srt + 0x24) = lbl_8027AD00.v;
    PQ_F32(srt + 0x28) = lbl_8027AD00.v;
    PQ_F32(srt + 0x2C) = lbl_8027AD00.v;
    PQ_U32(p + 0x158) = GADDR(g);
    PQ_U32(p + 0x160) = srt;
}

s32 fn_8013441C(void* proj) {
    u32 p = GADDR(proj);
    s32 r = 0;

    switch (PQ_S32(p + 0xB8)) {
    case 0: {
        u32 c = PQ_U32(p + 0xC8);
        u32 ax = 0x4000u - PQ_U32(p + 0xEC);
        u32 a1 = PQ_U32(p + 0xE8) - PQ_U32(c + 0x1B0);
        u32 mdl = PQ_U32(p + 0xD8);
        u32 tb, a, m, i, off;
        f32 m44[12], m14[12];
        f32 sn, cs, x, y, z;

        PSMTXIdentity(m44);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x58, PQ_SIN(tb, ax), PQ_COS(tb, ax));
        PSMTXConcat(m14, m44, m44);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x59, PQ_SIN(tb, a1), PQ_COS(tb, a1));
        PSMTXConcat(m14, m44, m44);
        a = PQ_U32(c + 0x114);
        m = GADDR(fn_80114B0C(DP(void, a), DP(void, PQ_U32(a + 0x3C)), PQ_S16(p + 0xE0), PQ_S16(p + 0xE2)));
        /* posición: traslación del hueco + p+0x130..0x138 girado en y por a */
        tb = lbl_8027703C.v;
        sn = PQ_SIN(tb, a1);
        cs = PQ_COS(tb, a1);
        x = PPC_FADDS(PQ_F32(m + 0xC), PPC_FMADDS(PQ_F32(p + 0x130), cs, PPC_FMULS(PQ_F32(p + 0x138), sn)));
        y = PPC_FADDS(PQ_F32(m + 0x1C), PQ_F32(p + 0x134));
        z = PPC_FADDS(PQ_F32(m + 0x2C), PPC_FMADDS(PQ_F32(p + 0x130), -sn, PPC_FMULS(PQ_F32(p + 0x138), cs)));
        PQ_F32(p + 0x100) = x;
        PQ_F32(p + 0x104) = y;
        PQ_F32(p + 0x108) = z;
        PSMTXCopy(m44, DP(f32, PQ_U32(mdl + 0x3C) + 0x74));
        PQ_U32(PQ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        PQ_U32(p + 0xF0) = PQ_U32(p + 0xE8) - PQ_U32(c + 0x1B0);
        PQ_U32(p + 0xF4) = PQ_U32(p + 0xEC);
        PQ_U32(p + 0x30) = 0u - PQ_U32(p + 0xF0);
        PQ_U32(p + 0x34) = 0;
        PQ_U32(p + 0x38) = 0;
        /* modelo: +0x0 |= 0x40, el bit 0x2 en todos sus huecos salvo el 0, y animación 0 */
        PQ_U32(mdl + 0x0) |= 0x40;
        for (i = 0, off = 0; (s32)i < PQ_S32(mdl + 0x38); i++, off += 0xB4) {
            PQ_U32(PQ_U32(mdl + 0x3C) + off) |= 2;
        }
        PQ_U32(PQ_U32(mdl + 0x3C) + 0x0) &= ~2u;
        fn_80063EE4(DP(void, mdl), lbl_8027ACFC.v);
        PQ_U32(p + 0x180) = 0;
        PQ_U32(p + 0x184) = 0;
        break;
    }
    case 0xA: {
        u32 c = PQ_U32(p + 0xC8);

        if (PQ_S32(p + 0x180) != 0) {
            void* g = psCreateGeneratorID(PQ_S32(c + 0x978), (s32)PQ_U8(p + 0xCC) + 4, 4);

            if (g != NULL) {
                u32 srt = GADDR(psAddGeneratorAppSRT(g, 1));
                u32 a = PQ_U32(p + 0xF0);
                u32 tb;

                PQ_F32(srt + 0x14) = PPC_FMULS(lbl_8027ACF8.v, PQ_I2F(0x4000u - PQ_U32(p + 0xF4)));
                PQ_F32(srt + 0x18) = PPC_FMULS(lbl_8027ACF8.v, PQ_I2F(a));
                PQ_F32(srt + 0x1C) = lbl_8027ACFC.v;
                PQ_F32(srt + 0x8) = PQ_F32(p + 0x100);
                PQ_F32(srt + 0xC) = PQ_F32(p + 0x104);
                PQ_F32(srt + 0x10) = PQ_F32(p + 0x108);
                tb = lbl_8027703C.v;
                PQ_F32(srt + 0x8) = PPC_FRSP(PPC_FMADD(lbl_8027AD10.v, PQ_SIN(tb, a), PQ_F32(srt + 0x8)));
                tb = lbl_8027703C.v;
                PQ_F32(srt + 0x10) = PPC_FRSP(PPC_FMADD(lbl_8027AD10.v, PQ_COS(tb, a), PQ_F32(srt + 0x10)));
                PQ_F32(srt + 0x24) = lbl_8027AD00.v;
                PQ_F32(srt + 0x28) = lbl_8027AD00.v;
                PQ_F32(srt + 0x2C) = lbl_8027AD00.v;
                PQ_U32(p + 0x158) = GADDR(g);
                PQ_U32(p + 0x160) = srt;
            }
            PQ_U32(p + 0x180) = 0;
        }
        if (PQ_S32(p + 0x184) != 0) {
            s32 i;

            for (i = 0; i < 2; i++) {
                fn_80134308(DP(void, p), 6);
                fn_80134308(DP(void, p), 7);
                fn_80134308(DP(void, p), 8);
                fn_80134308(DP(void, p), 9);
            }
            PQ_U32(p + 0x184) = 0;
        }
        break;
    }
    case 0xEF: {
        s32 n = (s32)(PQ_U32(p + 0xC0) - 1);

        PQ_S32(p + 0xC0) = n;
        if (n <= 0) PQ_U32(p + 0xB8) = PQ_U32(p + 0xBC);
        break;
    }
    case 0xF0:
        PQ_S32(p + 0xB8) = 0xF1;
        /* fall through */
    case 0xF1:
        PQ_S32(p + 0xB8) = -1;
        r = 1;
        break;
    default:
        break;
    }
    return r;
}
#undef PQ_U32
#undef PQ_S32
#undef PQ_S16
#undef PQ_U8
#undef PQ_F32
#undef PQ_SIN
#undef PQ_COS
#undef PQ_I2F
/* RKO (28/10/26 18:25) — T5.75 (P3): fn_801393F8, desde el asm (era stub; solo la alcanzan las técnicas de chakra de Jiraiya (23), en
 * las dos versiones: ~8000 llamadas por pasada en el barrido de T7.12, docs/f7/mando.md §8). Tipo de lbl_80213490 con el
 * estado en p+0xB8 (dueño c = p+0xC8, modelo p+0xD8, hueco p+0xE0/+0xE2 con alternativa, ángulos p+0xE8/+0xEC y los
 * guardados en p+0xF0/+0xF4, desplazamiento p+0x130..0x138, posición p+0x100..0x108):
 *  - 0: matriz del hueco (primero), matriz giro X (0x4000 - p+0xEC) · giro Y (a = p+0xE8 - +0x1B0 de c) en el +0x74 del
 *    +0x3C del modelo (+0x0 |= 0x20); posición = traslación del hueco + p+0x130..0x138 girado en y por a (sin suelo);
 *    p+0xF0 = a, p+0xF4 = p+0xEC, p+0x30 = -a, p+0x34 = p+0x38 = 0; el modelo se enseña (+0x0 |= 0x40, bit 0x2 en sus
 *    huecos salvo el 0) y animación 0 (fn_80063EE4);
 *  - 0xA y 0x50: posición = traslación del hueco (sigue al dueño);
 *  - 0xEF: espera p+0xC0 frames y pasa a p+0xBC; 0xF0/0xF1: fin (devuelve 1); el resto (0x28, 0x32, 0x3C…), nada. */
extern gu32 lbl_8027703C;        /* tabla de senos (f32, 0x4000 por vuelta; coseno = +0x1000) */
extern const gf32 lbl_8027ADFC;  /* 0.0 */
void* fn_80114B0C(void* ap, void* mp, s32 i, s32 alt); /* code_8010a6ac.c: matriz del hueco i */
void fn_80063EE4(void* m, f32 frame);                  /* HSD_JObjReqAnimAll(m+0x34, frame) */
void PSMTXIdentity(f32* m);
void PSMTXCopy(const f32* src, f32* dst);
void PSMTXConcat(const f32* a, const f32* b, f32* ab);
void PSMTXRotTrig(f32* m, char axis, f32 sinA, f32 cosA);
s32 fn_801393F8(void* proj);

#define PQ_U32(a) (DP(gu32, (a))->v)
#define PQ_S32(a) (DP(gs32, (a))->v)
#define PQ_S16(a) (DP(gs16, (a))->v)
#define PQ_F32(a) (DP(gf32, (a))->v)
/* seno y coseno de la tabla t para el ángulo a (0x10000 por vuelta): índice ((a + 2) >> 2 con signo) · 4, 16 bits */
#define PQ_SIN(t, a) PQ_F32((t) + (((u32)((s32)((u32)(a) + 2u) >> 2) << 2) & 0xFFFC))
#define PQ_COS(t, a) PQ_F32((t) + ((((u32)((s32)((u32)(a) + 2u) >> 2) + 0x1000u) << 2) & 0xFFFC))

/* matriz del hueco p+0xE0/+0xE2 del dueño c (fn_80114B0C con su +0x114 y el +0x3C de este) */
static u32 pq_slot_801393f8(u32 p, u32 c) {
    u32 a = PQ_U32(c + 0x114);

    return GADDR(fn_80114B0C(DP(void, a), DP(void, PQ_U32(a + 0x3C)), PQ_S16(p + 0xE0), PQ_S16(p + 0xE2)));
}

s32 fn_801393F8(void* proj) {
    u32 p = GADDR(proj);
    s32 r = 0;

    switch (PQ_S32(p + 0xB8)) {
    case 0: {
        u32 c = PQ_U32(p + 0xC8);
        u32 mdl = PQ_U32(p + 0xD8);
        u32 m = pq_slot_801393f8(p, c);
        u32 tb, ax, a1, i, off;
        f32 m44[12], m14[12];
        f32 sn, cs, x, y, z;

        PSMTXIdentity(m44);
        ax = 0x4000u - PQ_U32(p + 0xEC);
        a1 = PQ_U32(p + 0xE8) - PQ_U32(c + 0x1B0);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x58, PQ_SIN(tb, ax), PQ_COS(tb, ax));
        PSMTXConcat(m14, m44, m44);
        tb = lbl_8027703C.v;
        PSMTXRotTrig(m14, 0x59, PQ_SIN(tb, a1), PQ_COS(tb, a1));
        PSMTXConcat(m14, m44, m44);
        /* posición: traslación del hueco + p+0x130..0x138 girado en y por a */
        tb = lbl_8027703C.v;
        sn = PQ_SIN(tb, a1);
        cs = PQ_COS(tb, a1);
        x = PPC_FADDS(PQ_F32(m + 0xC), PPC_FMADDS(PQ_F32(p + 0x130), cs, PPC_FMULS(PQ_F32(p + 0x138), sn)));
        y = PPC_FADDS(PQ_F32(m + 0x1C), PQ_F32(p + 0x134));
        z = PPC_FADDS(PQ_F32(m + 0x2C), PPC_FMADDS(PQ_F32(p + 0x130), -sn, PPC_FMULS(PQ_F32(p + 0x138), cs)));
        PQ_F32(p + 0x100) = x;
        PQ_F32(p + 0x104) = y;
        PQ_F32(p + 0x108) = z;
        PSMTXCopy(m44, DP(f32, PQ_U32(mdl + 0x3C) + 0x74));
        PQ_U32(PQ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        PQ_U32(p + 0xF0) = a1;
        PQ_U32(p + 0xF4) = PQ_U32(p + 0xEC);
        PQ_U32(p + 0x30) = 0u - PQ_U32(p + 0xF0);
        PQ_U32(p + 0x34) = 0;
        PQ_U32(p + 0x38) = 0;
        /* modelo: +0x0 |= 0x40, el bit 0x2 en todos sus huecos salvo el 0, y animación 0 */
        PQ_U32(mdl + 0x0) |= 0x40;
        for (i = 0, off = 0; (s32)i < PQ_S32(mdl + 0x38); i++, off += 0xB4) {
            PQ_U32(PQ_U32(mdl + 0x3C) + off) |= 2;
        }
        PQ_U32(PQ_U32(mdl + 0x3C) + 0x0) &= ~2u;
        fn_80063EE4(DP(void, mdl), lbl_8027ADFC.v);
        break;
    }
    case 0xA:
    case 0x50: {
        u32 m = pq_slot_801393f8(p, PQ_U32(p + 0xC8));

        PQ_F32(p + 0x100) = PQ_F32(m + 0xC);
        PQ_F32(p + 0x104) = PQ_F32(m + 0x1C);
        PQ_F32(p + 0x108) = PQ_F32(m + 0x2C);
        break;
    }
    case 0xEF: {
        s32 n = (s32)(PQ_U32(p + 0xC0) - 1);

        PQ_S32(p + 0xC0) = n;
        if (n <= 0) PQ_U32(p + 0xB8) = PQ_U32(p + 0xBC);
        break;
    }
    case 0xF0:
        PQ_S32(p + 0xB8) = 0xF1;
        /* fall through */
    case 0xF1:
        PQ_S32(p + 0xB8) = -1;
        r = 1;
        break;
    default:
        break;
    }
    return r;
}
#undef PQ_U32
#undef PQ_S32
#undef PQ_S16
#undef PQ_F32
#undef PQ_SIN
#undef PQ_COS
#endif
