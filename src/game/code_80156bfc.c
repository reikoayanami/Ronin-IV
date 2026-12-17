/* RKO (14/10/26 19:03) — T5.64: game/code_80156bfc.c (0x80156BFC-0x8015F048, G4NJDA; 2.º tramo del hueco entre code_8014cb78.c y PPCArch.c; SCON4 parchea css_update_values y show_health_bars, así que SG4JDA enlaza el objeto original: MatchingFor(G4NJDA); decomp propio desde el asm de GNT4): proyectiles (fn_80156BFC, fn_80157B84), selección de personaje y barras de vida. En el DOL, su asm original; en el port, C de lo que se alcanza. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void HSD_Rand();
void PSMTXConcat();
void PSMTXCopy();
void PSMTXIdentity();
void PSMTXMultVec();
void PSMTXRotTrig();
void PSMTXTrans();
void TskSendMsgTOT();
void __cvt_fp2unsigned();
void call_zz_80014968_8();
void fn_80014F24();
void fn_80056558();
void fn_80062090();
void fn_800710B0();
void fn_800824EC();
void fn_800828E8();
void fn_800849C0();
void fn_800849CC();
void fn_80084A7C();
void fn_80084AB0();
void fn_80084B8C();
void fn_80084BB4();
void fn_80084C0C();
void fn_80084C84();
void fn_800D434C();
void fn_800D47A4();
void fn_800D47BC();
void fn_800DD254();
void fn_800DD49C();
void fn_800DD7F8();
void fn_80107314();
void fn_801080FC();
void fn_8010C084();
void fn_8010C448();
void fn_8010C47C();
void fn_8010FB5C();
void fn_80114AE4();
void fn_80114B0C();
void fn_80155DFC();
void fn_80156780();
void fn_801D7D88();
void fn_801D8520();
void fn_801D8F38();
void init_tpl();
void init_tpl2();
extern u8 lbl_80205188[];
extern u8 lbl_80205254[];
extern u8 lbl_80213C50[];
extern u8 lbl_80213C68[];
extern u8 lbl_80213CD4[];
extern u8 lbl_80213CEC[];
extern u8 lbl_80213F7C[];
extern u8 lbl_80214018[];
extern u8 lbl_80214724[];
extern u8 lbl_80214754[];
extern u8 lbl_80222FB0[];
extern u8 lbl_802231E8[];
extern u8 lbl_8022342C[];
extern u8 lbl_802261D8[];
extern u8 lbl_80243C00[];
extern u8 lbl_80243C20[];
extern u8 lbl_80243C40[];
extern u8 lbl_80243C60[];
extern u8 lbl_80243CFC[];
extern u8 lbl_8024466C[];
extern u8 lbl_80244684[];
extern u8 lbl_802769F0[8];
extern u8 lbl_802769F8[8];
extern u8 lbl_80276A00[8];
extern u8 lbl_80276A08[8];
extern u8 lbl_80276A10[8];
extern u8 lbl_80276A18[8];
extern u8 lbl_80276A20[8];
extern u8 lbl_80276A28[8];
extern u8 lbl_8027703C[4];
extern u8 lbl_80277358[4];
extern u8 lbl_80277420[4];
extern u8 lbl_80277424[4];
extern u8 lbl_80277428[4];
extern u8 lbl_8027742C[4];
extern u8 lbl_80277430[4];
extern u8 lbl_80277434[4];
extern const gf32 lbl_8027B2D0;
extern const gf32 lbl_8027B2D4;
extern const gf64 lbl_8027B328;
extern const gf64 lbl_8027B330;
extern const gf64 lbl_8027B338;
extern const gf32 lbl_8027B340;
extern const gf32 lbl_8027B344;
extern const gf32 lbl_8027B348;
extern const gf32 lbl_8027B34C;
extern const gf32 lbl_8027B350;
extern const gf32 lbl_8027B354;
extern const gf32 lbl_8027B358;
extern const gf32 lbl_8027B35C;
extern const gf32 lbl_8027B360;
extern const gf32 lbl_8027B364;
extern const gf32 lbl_8027B368;
extern const gf32 lbl_8027B36C;
extern const gf64 lbl_8027B370;
extern const gf32 lbl_8027B378;
extern const gf32 lbl_8027B37C;
extern const gf32 lbl_8027B380;
extern const gf32 lbl_8027B384;
extern const gf32 lbl_8027B388;
extern const gf64 lbl_8027B390;
extern const gf64 lbl_8027B398;
extern const gf32 lbl_8027B474;
extern const gf32 lbl_8027B478;
extern const gf32 lbl_8027B47C;
extern const gf32 lbl_8027B480;
extern const gf32 lbl_8027B484;
extern const gf32 lbl_8027B488;
extern const gf32 lbl_8027B48C;
extern const gf32 lbl_8027B490;
extern const gf64 lbl_8027B498;
extern const gf32 lbl_8027B4A0;
extern const gf32 lbl_8027B4A4;
extern const gf32 lbl_8027B4A8;
extern const gf64 lbl_8027B4B0;
extern const gf32 lbl_8027B4B8;
extern const gf32 lbl_8027B4BC;
extern const gf32 lbl_8027B4C0;
extern const gf32 lbl_8027B4C4;
extern const gf32 lbl_8027B4C8;
extern const gf32 lbl_8027B4CC;
extern const gf32 lbl_8027B4D0;
extern const gf32 lbl_8027B4D4;
extern const gf32 lbl_8027B4D8;
extern const gf32 lbl_8027B4DC;
extern const gf32 lbl_8027B4E0;
extern const gf32 lbl_8027B4E4;
extern const gf32 lbl_8027B4E8;
extern const gf32 lbl_8027B4EC;
extern const gf32 lbl_8027B4F0;
extern const gf32 lbl_8027B4F4;
extern const gf32 lbl_8027B4F8;
extern const gf32 lbl_8027B4FC;
extern const gf32 lbl_8027B500;
extern const gf32 lbl_8027B504;
extern const gf32 lbl_8027B508;
extern const gf32 lbl_8027B50C;
extern const gf32 lbl_8027B510;
extern const gf32 lbl_8027B514;
extern const gf32 lbl_8027B518;
extern const gf32 lbl_8027B51C;
extern const gf32 lbl_8027B520;
extern const gf32 lbl_8027B524;
extern const gf32 lbl_8027B528;
extern const gf32 lbl_8027B52C;
extern const gf32 lbl_8027B530;
extern const gf32 lbl_8027B534;
extern const gf32 lbl_8027B538;
extern const gf32 lbl_8027B53C;
extern const gf32 lbl_8027B540;
extern const gf32 lbl_8027B544;
extern const gf32 lbl_8027B548;
extern const gf32 lbl_8027B54C;
extern const gf32 lbl_8027B550;
extern const gf32 lbl_8027B554;
extern const gf32 lbl_8027B558;
extern const gf32 lbl_8027B55C;
extern const gf32 lbl_8027B560;
extern const gf32 lbl_8027B564;
extern const gf32 lbl_8027B568;
extern const gf32 lbl_8027B56C;
extern const gf32 lbl_8027B570;
extern const gf32 lbl_8027B574;
extern const gf32 lbl_8027B578;
extern const gf32 lbl_8027B57C;
extern const gf32 lbl_8027B580;
extern const gf32 lbl_8027B584;
extern const gf32 lbl_8027B588;
extern const gf32 lbl_8027B58C;
extern const gf32 lbl_8027B590;
extern const gf32 lbl_8027B594;
extern const gf32 lbl_8027B598;
extern const gf32 lbl_8027B59C;
extern const gf32 lbl_8027B5A0;
extern const gf32 lbl_8027B5A4;
extern const gf32 lbl_8027B5A8;
extern const gf32 lbl_8027B5AC;
extern const gf32 lbl_8027B5B0;
extern const gf32 lbl_8027B5B4;
extern const gf32 lbl_8027B5B8;
extern const gf32 lbl_8027B5BC;
extern const gf32 lbl_8027B5C0;
void memset();
void set_rgba();
void set_tex_stretch();
void fn_80156BFC();
void fn_80156E58();
void fn_801571C4();
void fn_80157554();
void fn_80157B84();
void fn_80158348();
void fn_801583E8();
void fn_80158710();
void fn_80159B90();
void fn_80159D70();
void fn_80159FAC();
void fn_8015A314();
void fn_8015A574();
void fn_8015AE80();
void css_update_values();
void css_unset_chrs_loaded();
void fn_8015BA1C();
void fn_8015BBCC();
void fn_8015BF44();
void fn_8015C5C0();
void fn_8015CB34();
void fn_8015D3C4();
void fn_8015D4C4();
void fn_8015DD70();
void show_health_bars();
void fn_8015EABC();
void fn_8015EB18();
void fn_8015EC48();
void fn_8015ED84();
void fn_8015EE70();

asm void fn_80156BFC() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r7, fn_80156780@ha
    lis r8, lbl_80205188@ha
    stw r0, 0x34(r1)
    addi r0, r7, fn_80156780@l
    stmw r25, 0x14(r1)
    mr r27, r5
    mr r25, r3
    mr r26, r4
    mr r29, r6
    mr r4, r0
    addi r31, r8, lbl_80205188@l
    li r3, 0x10
    lwz r5, lbl_80277358(r13)
    bl fn_80014F24
    mr. r30, r3
    bne lbl_80156C4C
    li r3, 0x0
    b lbl_80156E44
lbl_80156C4C:
    lis r3, 0x1
    li r4, 0x1e
    addi r3, r3, -0x8000
    li r5, 0x0
    bl fn_801D7D88
    lis r4, fn_80155DFC@ha
    li r5, 0x19
    addi r4, r4, fn_80155DFC@l
    mr r28, r3
    li r6, 0xff
    bl fn_801D8520
    lis r4, call_zz_80014968_8@ha
    mr r3, r28
    addi r5, r4, call_zz_80014968_8@l
    mr r6, r30
    li r4, 0x70
    bl fn_801D8F38
    mr r3, r30
    li r4, 0x0
    li r5, 0x35c
    bl memset
    cmplwi r25, 0x0
    beq lbl_80156CAC
    stw r25, 0xc(r30)
lbl_80156CAC:
    stw r28, 0x8(r30)
    lwz r0, 0x0(r29)
    stw r0, 0x0(r30)
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 9, 9
    bne lbl_80156CE4
    lwz r4, 0x34(r29)
    mr r3, r26
    bl fn_80114AE4
    stw r3, 0x1c(r30)
    mr r3, r27
    lwz r4, 0x48(r29)
    bl fn_80114AE4
    stw r3, 0x20(r30)
lbl_80156CE4:
    lfs f0, lbl_8027B2D4(r2)
    stfs f0, 0x30(r30)
    lwz r0, 0x4(r29)
    sth r0, 0x24(r30)
    lwz r0, 0x8(r29)
    sth r0, 0x26(r30)
    lwz r0, 0xc(r29)
    stw r0, 0x2c(r30)
    lwz r0, 0x30(r29)
    stw r0, 0x28(r30)
    lwz r3, 0x0(r30)
    rlwinm. r0, r3, 0, 11, 11
    beq lbl_80156D2C
    addi r3, r31, 0x0
    li r4, 0x0
    bl fn_800710B0
    stw r3, 0x10(r30)
    b lbl_80156D58
lbl_80156D2C:
    rlwinm. r0, r3, 0, 10, 10
    beq lbl_80156D48
    addi r3, r31, 0x10
    li r4, 0x0
    bl fn_800710B0
    stw r3, 0x10(r30)
    b lbl_80156D58
lbl_80156D48:
    addi r3, r31, 0x20
    li r4, 0x0
    bl fn_800710B0
    stw r3, 0x10(r30)
lbl_80156D58:
    lwz r0, 0x10(r29)
    lfd f4, lbl_8027B328(r2)
    stw r0, 0x14(r30)
    lfs f0, lbl_8027B2D0(r2)
    lwz r0, 0x14(r29)
    stw r0, 0x18(r30)
    lfs f1, 0x38(r29)
    lfs f2, 0x3c(r29)
    fmul f1, f4, f1
    lfs f3, 0x40(r29)
    fmul f2, f4, f2
    fmul f3, f4, f3
    frsp f1, f1
    frsp f2, f2
    frsp f3, f3
    stfs f1, 0x320(r30)
    stfs f2, 0x324(r30)
    stfs f3, 0x328(r30)
    lfs f1, 0x4c(r29)
    lfs f2, 0x50(r29)
    fmul f1, f4, f1
    lfs f3, 0x54(r29)
    fmul f2, f4, f2
    fmul f3, f4, f3
    frsp f1, f1
    frsp f2, f2
    frsp f3, f3
    stfs f1, 0x32c(r30)
    stfs f2, 0x330(r30)
    stfs f3, 0x334(r30)
    lfs f1, 0x18(r29)
    stfs f1, 0x338(r30)
    lfs f1, 0x1c(r29)
    stfs f1, 0x33c(r30)
    lfs f1, 0x20(r29)
    fmul f1, f4, f1
    frsp f1, f1
    stfs f1, 0x340(r30)
    lfs f1, 0x24(r29)
    fmul f1, f4, f1
    frsp f1, f1
    stfs f1, 0x344(r30)
    stfs f0, 0x348(r30)
    lfs f0, 0x28(r29)
    fmul f0, f4, f0
    frsp f0, f0
    stfs f0, 0x34c(r30)
    lwz r0, 0x2c(r29)
    stw r0, 0x350(r30)
    lwz r0, 0x44(r29)
    stw r0, 0x354(r30)
    lwz r0, 0x58(r29)
    stw r0, 0x358(r30)
    lwz r0, 0x350(r30)
    cmpwi r0, 0x20
    ble lbl_80156E40
    li r0, 0x20
    stw r0, 0x350(r30)
lbl_80156E40:
    mr r3, r30
lbl_80156E44:
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_80156E58() {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    stw r0, 0x84(r1)
    stmw r26, 0x68(r1)
    mr r27, r3
    li r29, 0x0
    lwz r0, 0xb8(r3)
    lwz r31, 0xc8(r3)
    cmpwi r0, 0x3c
    lwz r28, 0xd8(r3)
    lwz r3, 0x40(r31)
    lwz r30, 0x68(r27)
    beq lbl_801571AC
    bge lbl_80156EB4
    cmpwi r0, 0xa
    beq lbl_801570E0
    bge lbl_80156EA8
    cmpwi r0, 0x0
    beq lbl_80156EDC
    b lbl_801571AC
lbl_80156EA8:
    cmpwi r0, 0x32
    beq lbl_801571AC
    b lbl_801571AC
lbl_80156EB4:
    cmpwi r0, 0xf0
    beq lbl_80157198
    bge lbl_80156ED0
    cmpwi r0, 0xee
    beq lbl_801571AC
    bge lbl_8015717C
    b lbl_801571AC
lbl_80156ED0:
    cmpwi r0, 0xf2
    bge lbl_801571AC
    b lbl_801571A0
lbl_80156EDC:
    lwz r4, 0x1b0(r3)
    addi r3, r1, 0x38
    lwz r0, 0xe8(r27)
    lwz r30, 0xec(r27)
    subf r26, r4, r0
    bl PSMTXIdentity
    subi r0, r30, 0x3ffe
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x8
    addi r0, r5, 0x1000
    li r4, 0x58
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x38
    addi r3, r1, 0x8
    mr r5, r4
    bl PSMTXConcat
    addi r0, r26, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x8
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x38
    addi r3, r1, 0x8
    mr r5, r4
    bl PSMTXConcat
    lwz r3, 0x114(r31)
    li r5, 0x3
    li r6, -0x1
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lfs f0, 0xc(r3)
    stfs f0, 0x100(r27)
    lfs f0, 0x1c(r3)
    stfs f0, 0x104(r27)
    lfs f0, 0x2c(r3)
    li r3, 0x0
    stfs f0, 0x108(r27)
    bl fn_80062090
    stfs f1, 0x104(r27)
    addi r3, r1, 0x38
    lwz r5, 0x1b0(r31)
    lwz r0, 0xe8(r27)
    lwz r4, 0xec(r27)
    subf r30, r5, r0
    lwz r6, lbl_8027703C(r13)
    addi r5, r30, 0x2
    addi r0, r4, 0x2
    srawi r8, r5, 2
    lfs f1, 0xfc(r27)
    rlwinm r4, r8, 2, 16, 29
    srawi r5, r0, 2
    lfsx f0, r6, r4
    addi r4, r5, 0x1000
    rlwinm r7, r5, 2, 16, 29
    addi r0, r8, 0x1000
    fmuls f1, f1, f0
    lfsx f0, r6, r7
    rlwinm r4, r4, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    fmuls f0, f1, f0
    stfs f0, 0x118(r27)
    lwz r5, lbl_8027703C(r13)
    lfs f1, 0xfc(r27)
    lfsx f0, r5, r4
    fneg f0, f0
    fmuls f0, f1, f0
    stfs f0, 0x11c(r27)
    lwz r4, lbl_8027703C(r13)
    lfs f2, 0xfc(r27)
    lfsx f1, r4, r0
    lfsx f0, r4, r7
    fmuls f1, f2, f1
    fmuls f0, f1, f0
    stfs f0, 0x120(r27)
    lwz r4, 0x3c(r28)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r7, 0x3c(r28)
    lis r3, lbl_8022342C@ha
    li r0, 0x0
    li r5, 0x0
    lwz r4, 0x0(r7)
    addi r3, r3, lbl_8022342C@l
    li r6, -0x1
    ori r4, r4, 0x20
    stw r4, 0x0(r7)
    stw r30, 0xf0(r27)
    lwz r4, 0xec(r27)
    stw r4, 0xf4(r27)
    lwz r4, 0xf0(r27)
    neg r4, r4
    stw r4, 0x30(r27)
    stw r0, 0x34(r27)
    stw r0, 0x38(r27)
    stw r0, 0x188(r27)
    stw r31, 0x860(r3)
    lwz r3, 0x114(r31)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r5, lbl_8022342C@ha
    addi r4, r27, 0x198
    addi r8, r5, lbl_8022342C@l
    addi r7, r27, 0x10
    addi r6, r27, 0xb8
    stw r3, 0x864(r8)
    li r0, 0x0
    li r3, 0x10
    stw r4, 0x868(r8)
    li r4, 0x800
    li r5, 0x1
    stw r7, 0x86c(r8)
    stw r6, 0x870(r8)
    lwz r6, 0x4(r31)
    addi r6, r6, 0x1
    stw r0, 0x58(r8)
    stw r6, 0x54(r8)
    bl TskSendMsgTOT
    b lbl_801571AC
lbl_801570E0:
    cmplwi r30, 0x0
    beq lbl_801571AC
    lwz r0, 0x144(r30)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_801571AC
    lwz r0, 0x87c(r30)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_801571AC
    lis r3, lbl_8022342C@ha
    li r5, 0x0
    addi r3, r3, lbl_8022342C@l
    li r6, -0x1
    stw r31, 0x860(r3)
    stw r30, 0x864(r3)
    lwz r3, 0x114(r30)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    addi r5, r27, 0x10
    addi r7, r4, lbl_8022342C@l
    addi r6, r27, 0xb8
    stw r3, 0x868(r7)
    li r0, 0x15
    li r3, 0x10
    li r4, 0x800
    stw r5, 0x86c(r7)
    li r5, 0x1
    stw r6, 0x870(r7)
    lwz r6, 0x4(r31)
    addi r6, r6, 0x1
    stw r0, 0x58(r7)
    stw r6, 0x54(r7)
    bl TskSendMsgTOT
    lwz r3, 0x87c(r30)
    li r0, 0x0
    ori r3, r3, 0x20
    stw r3, 0x87c(r30)
    stw r0, 0x68(r27)
    b lbl_801571AC
lbl_8015717C:
    lwz r3, 0xc0(r27)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r27)
    bgt lbl_801571AC
    lwz r0, 0xbc(r27)
    stw r0, 0xb8(r27)
    b lbl_801571AC
lbl_80157198:
    li r0, 0xf1
    stw r0, 0xb8(r27)
lbl_801571A0:
    li r0, -0x1
    li r29, 0x1
    stw r0, 0xb8(r27)
lbl_801571AC:
    mr r3, r29
    lmw r26, 0x68(r1)
    lwz r0, 0x84(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void fn_801571C4() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stmw r25, 0x84(r1)
    mr r26, r3
    li r29, 0x0
    lwz r0, 0xb8(r3)
    lwz r31, 0xc8(r3)
    cmpwi r0, 0x3c
    lwz r28, 0xd8(r3)
    lwz r27, 0x40(r31)
    lwz r30, 0x68(r3)
    beq lbl_8015753C
    bge lbl_80157220
    cmpwi r0, 0xa
    beq lbl_80157458
    bge lbl_80157214
    cmpwi r0, 0x0
    beq lbl_80157248
    b lbl_8015753C
lbl_80157214:
    cmpwi r0, 0x32
    beq lbl_8015753C
    b lbl_8015753C
lbl_80157220:
    cmpwi r0, 0xf0
    beq lbl_80157528
    bge lbl_8015723C
    cmpwi r0, 0xee
    beq lbl_8015753C
    bge lbl_8015750C
    b lbl_8015753C
lbl_8015723C:
    cmpwi r0, 0xf2
    bge lbl_8015753C
    b lbl_80157530
lbl_80157248:
    lwz r4, 0x1b0(r27)
    addi r3, r1, 0x50
    lwz r0, 0xe8(r26)
    lwz r30, 0xec(r26)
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
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x50
    addi r3, r1, 0x20
    mr r5, r4
    bl PSMTXConcat
    lwz r3, 0x114(r27)
    li r5, 0x3
    li r6, -0x1
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lfs f1, 0x1c(r3)
    lfd f0, lbl_8027B330(r2)
    lfs f2, 0xc(r3)
    fadd f3, f0, f1
    lfs f0, 0x2c(r3)
    stfs f2, 0x14(r1)
    addi r3, r1, 0x50
    frsp f3, f3
    stfs f2, 0x100(r26)
    stfs f1, 0x18(r1)
    stfs f3, 0x104(r26)
    stfs f0, 0x108(r26)
    lwz r5, 0x1b0(r31)
    lwz r0, 0xe8(r26)
    lwz r4, 0xec(r26)
    subf r30, r5, r0
    lwz r6, lbl_8027703C(r13)
    addi r5, r30, 0x2
    addi r0, r4, 0x2
    srawi r7, r5, 2
    lfs f2, 0xfc(r26)
    rlwinm r4, r7, 2, 16, 29
    srawi r5, r0, 2
    lfsx f1, r6, r4
    addi r0, r7, 0x1000
    rlwinm r7, r5, 2, 16, 29
    stfs f0, 0x1c(r1)
    fmuls f1, f2, f1
    lfsx f0, r6, r7
    addi r4, r5, 0x1000
    rlwinm r0, r0, 2, 16, 29
    rlwinm r4, r4, 2, 16, 29
    fmuls f0, f1, f0
    stfs f0, 0x118(r26)
    lwz r5, lbl_8027703C(r13)
    lfs f1, 0xfc(r26)
    lfsx f0, r5, r4
    fneg f0, f0
    fmuls f0, f1, f0
    stfs f0, 0x11c(r26)
    lwz r4, lbl_8027703C(r13)
    lfs f2, 0xfc(r26)
    lfsx f1, r4, r0
    lfsx f0, r4, r7
    fmuls f1, f2, f1
    fmuls f0, f1, f0
    stfs f0, 0x120(r26)
    lwz r4, 0x3c(r28)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r7, 0x3c(r28)
    lis r3, lbl_8022342C@ha
    li r0, 0x0
    li r5, 0x0
    lwz r4, 0x0(r7)
    addi r3, r3, lbl_8022342C@l
    li r6, -0x1
    ori r4, r4, 0x20
    stw r4, 0x0(r7)
    stw r30, 0xf0(r26)
    lwz r4, 0xec(r26)
    stw r4, 0xf4(r26)
    lwz r4, 0xf0(r26)
    neg r4, r4
    stw r4, 0x30(r26)
    stw r0, 0x34(r26)
    stw r0, 0x38(r26)
    stw r0, 0x188(r26)
    stw r31, 0x860(r3)
    lwz r3, 0x114(r27)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r5, lbl_8022342C@ha
    addi r4, r26, 0x198
    addi r8, r5, lbl_8022342C@l
    addi r7, r26, 0x10
    addi r6, r26, 0xb8
    stw r3, 0x864(r8)
    li r0, 0xb
    li r3, 0x10
    stw r4, 0x868(r8)
    li r4, 0x800
    li r5, 0x1
    stw r7, 0x86c(r8)
    stw r6, 0x870(r8)
    lwz r6, 0x4(r31)
    addi r6, r6, 0x1
    stw r0, 0x58(r8)
    stw r6, 0x54(r8)
    bl TskSendMsgTOT
    b lbl_8015753C
lbl_80157458:
    lwz r3, 0x198(r26)
    cmplwi r3, 0x0
    beq lbl_8015749C
    li r4, 0x0
    bl fn_80114AE4
    lfs f1, 0x1c(r3)
    lfd f0, lbl_8027B338(r2)
    lfs f2, 0xc(r3)
    fadd f3, f0, f1
    lfs f0, 0x2c(r3)
    stfs f2, 0x8(r1)
    frsp f3, f3
    stfs f2, 0x100(r26)
    stfs f1, 0xc(r1)
    stfs f3, 0x104(r26)
    stfs f0, 0x10(r1)
    stfs f0, 0x108(r26)
lbl_8015749C:
    cmplwi r30, 0x0
    beq lbl_8015753C
    lwz r0, 0x144(r30)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_8015753C
    lis r3, lbl_8022342C@ha
    li r5, 0x0
    addi r3, r3, lbl_8022342C@l
    li r6, -0x1
    stw r30, 0x860(r3)
    lwz r3, 0x114(r30)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    li r0, 0xc
    addi r7, r4, lbl_8022342C@l
    li r4, 0x800
    stw r3, 0x864(r7)
    li r3, 0x10
    li r5, 0x1
    lwz r6, 0x4(r31)
    addi r6, r6, 0x1
    stw r0, 0x58(r7)
    stw r6, 0x54(r7)
    bl TskSendMsgTOT
    li r0, 0x0
    stw r0, 0x68(r26)
    b lbl_8015753C
lbl_8015750C:
    lwz r3, 0xc0(r26)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r26)
    bgt lbl_8015753C
    lwz r0, 0xbc(r26)
    stw r0, 0xb8(r26)
    b lbl_8015753C
lbl_80157528:
    li r0, 0xf1
    stw r0, 0xb8(r26)
lbl_80157530:
    li r0, -0x1
    li r29, 0x1
    stw r0, 0xb8(r26)
lbl_8015753C:
    mr r3, r29
    lmw r25, 0x84(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_80157554() {
    nofralloc
    stwu r1, -0xd0(r1)
    mflr r0
    stw r0, 0xd4(r1)
    stfd f31, 0xc0(r1)
    psq_st f31, 0xc8(r1), 0, 0
    stmw r24, 0xa0(r1)
    mr r27, r3
    li r30, 0x0
    lwz r0, 0xb8(r3)
    addi r31, r27, 0xc4
    cmpwi r0, 0x3c
    beq lbl_80157B20
    bge lbl_801575C4
    cmpwi r0, 0x28
    beq lbl_801578E8
    bge lbl_801575AC
    cmpwi r0, 0xa
    beq lbl_801578B4
    bge lbl_80157B64
    cmpwi r0, 0x0
    beq lbl_801575F0
    b lbl_80157B64
lbl_801575AC:
    cmpwi r0, 0x32
    beq lbl_80157B64
    bge lbl_80157B64
    cmpwi r0, 0x2a
    bge lbl_80157B64
    b lbl_80157AA8
lbl_801575C4:
    cmpwi r0, 0xef
    beq lbl_80157B34
    bge lbl_801575E0
    cmpwi r0, 0x46
    beq lbl_80157B64
    blt lbl_80157B64
    b lbl_80157B64
lbl_801575E0:
    cmpwi r0, 0xf1
    beq lbl_80157B58
    bge lbl_80157B64
    b lbl_80157B50
lbl_801575F0:
    lwz r3, 0x4(r31)
    lwz r28, 0x14(r31)
    lwz r4, 0x954(r3)
    mr r29, r3
    cmplwi r4, 0x0
    bne lbl_8015760C
    lwz r4, 0x40(r3)
lbl_8015760C:
    lwz r0, 0x9c(r27)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_80157620
    mr r3, r4
    b lbl_80157624
lbl_80157620:
    mr r3, r29
lbl_80157624:
    lwz r3, 0x114(r3)
    lha r5, 0x1c(r31)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r31)
    bl fn_80114B0C
    mr r26, r3
    addi r3, r1, 0x44
    bl PSMTXIdentity
    lwz r0, 0x9c(r27)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_80157658
    lwz r24, 0x24(r31)
    b lbl_80157664
lbl_80157658:
    lwz r3, 0x1b0(r29)
    lwz r0, 0x24(r31)
    subf r24, r3, r0
lbl_80157664:
    lwz r0, 0x28(r31)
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
    addi r0, r24, 0x2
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
    lwz r4, lbl_8027703C(r13)
    addi r3, r1, 0x14
    lfs f7, 0xc(r26)
    lfsx f0, r4, r25
    lfs f2, 0x74(r31)
    lfs f6, 0x1c(r26)
    fneg f1, f0
    fmuls f3, f2, f0
    lfsx f4, r4, r24
    lfs f5, 0x6c(r31)
    fmuls f0, f2, f4
    lfs f2, 0x70(r31)
    fmadds f3, f5, f4, f3
    lfs f4, 0x2c(r26)
    fadds f2, f6, f2
    fmadds f0, f5, f1, f0
    fadds f1, f7, f3
    stfs f6, 0xc(r1)
    stfs f7, 0x8(r1)
    fadds f3, f4, f0
    stfs f1, 0x3c(r31)
    stfs f4, 0x10(r1)
    stfs f2, 0x40(r31)
    stfs f1, 0x8(r1)
    stfs f2, 0xc(r1)
    stfs f3, 0x10(r1)
    stfs f3, 0x44(r31)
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
    lwz r6, 0x3c(r28)
    li r0, 0x0
    lfs f1, lbl_8027B340(r2)
    mr r3, r31
    lwz r5, 0x0(r6)
    li r4, 0x1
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
    stw r5, 0x30(r27)
    stw r0, 0x34(r27)
    stw r0, 0x38(r27)
    bl fn_8010C47C
    lis r3, lbl_8022342C@ha
    addi r7, r27, 0x10
    addi r9, r3, lbl_8022342C@l
    addi r6, r27, 0xb8
    stw r29, 0x860(r9)
    li r0, 0xf
    li r3, 0x10
    li r4, 0x800
    lwz r8, 0x3c(r28)
    li r5, 0x1
    addi r8, r8, 0x74
    stw r7, 0x86c(r9)
    stw r8, 0x864(r9)
    stw r6, 0x870(r9)
    lwz r6, 0x4(r29)
    addi r6, r6, 0x1
    stw r0, 0x58(r9)
    stw r6, 0x54(r9)
    bl TskSendMsgTOT
    b lbl_80157B64
lbl_801578B4:
    lfs f1, lbl_8027B344(r2)
    mr r3, r31
    lfs f0, 0x54(r31)
    fnmsubs f0, f1, f0, f0
    stfs f0, 0x54(r31)
    lfs f0, 0x58(r31)
    fnmsubs f0, f1, f0, f0
    stfs f0, 0x58(r31)
    lfs f0, 0x5c(r31)
    fnmsubs f0, f1, f0, f0
    stfs f0, 0x5c(r31)
    bl fn_8010C448
    b lbl_80157B64
lbl_801578E8:
    lwz r24, 0x14(r31)
    lfs f2, lbl_8027B348(r2)
    lfs f0, 0x38(r31)
    lfs f1, lbl_8027B340(r2)
    fmuls f31, f2, f0
    lfs f0, lbl_8027B34C(r2)
    stfs f1, 0x84(r31)
    stfs f1, 0x88(r31)
    fmuls f0, f0, f31
    stfs f1, 0x8c(r31)
    stfs f0, 0x90(r31)
    bl HSD_Rand
    rlwinm r3, r3, 14, 2, 17
    lis r0, 0x4330
    srawi r3, r3, 16
    stw r0, 0x78(r1)
    addze r3, r3
    lfd f2, lbl_8027B370(r2)
    subi r4, r3, 0x2000
    lfs f3, lbl_8027B350(r2)
    xoris r0, r4, 0x8000
    lwz r3, 0x3c(r24)
    stw r0, 0x7c(r1)
    lfs f0, lbl_8027B354(r2)
    lfd f1, 0x78(r1)
    fsubs f1, f1, f2
    fmuls f1, f3, f1
    stfs f1, 0x38(r3)
    lwz r3, 0x3c(r24)
    stfs f0, 0x1a4(r3)
    lwz r3, 0x3c(r24)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x4
    stw r0, 0x0(r3)
    lwz r3, 0x3c(r24)
    lwz r0, 0x168(r3)
    ori r0, r0, 0x4
    stw r0, 0x168(r3)
    lwz r0, 0x2c(r31)
    add r0, r0, r4
    stw r0, 0x2c(r31)
    lwz r0, 0x2c(r31)
    neg r0, r0
    stw r0, 0x30(r27)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x84(r1)
    lfd f1, lbl_8027B370(r2)
    stw r0, 0x80(r1)
    lwz r3, 0x2c(r31)
    lfd f0, 0x80(r1)
    lfs f3, lbl_8027B358(r2)
    addi r0, r3, 0x2
    fsubs f0, f0, f1
    srawi r3, r0, 2
    addi r0, r3, 0x1000
    lfs f1, lbl_8027B35C(r2)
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
    lfd f1, lbl_8027B370(r2)
    li r0, 0x29
    lfs f2, lbl_8027B360(r2)
    srawi r4, r4, 16
    addze r4, r4
    stw r3, 0x98(r1)
    addi r3, r4, 0x28
    lfs f3, lbl_8027B350(r2)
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
    stfs f0, 0x64(r31)
    stw r0, 0xb8(r27)
lbl_80157AA8:
    mr r3, r31
    bl fn_8010C084
    mr r3, r27
    bl fn_80107314
    lfs f1, lbl_8027B340(r2)
    li r3, 0x4
    li r4, 0x1
    bl fn_801080FC
    lfs f1, 0x34(r31)
    lfs f0, lbl_8027B364(r2)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_80157B0C
    lfs f1, lbl_8027B340(r2)
    li r3, 0x5
    li r4, 0x1
    bl fn_801080FC
    lfs f1, lbl_8027B340(r2)
    li r3, 0x6
    li r4, 0x1
    bl fn_801080FC
    lfs f1, lbl_8027B340(r2)
    li r3, 0x7
    li r4, 0x1
    bl fn_801080FC
lbl_80157B0C:
    lfs f1, lbl_8027B368(r2)
    li r3, 0x0
    li r4, 0x2
    bl fn_801080FC
    b lbl_80157B64
lbl_80157B20:
    lfs f1, lbl_8027B36C(r2)
    mr r3, r31
    li r4, 0x1
    bl fn_8010C47C
    b lbl_80157B64
lbl_80157B34:
    lwz r3, 0xc0(r27)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r27)
    bgt lbl_80157B64
    lwz r0, 0xbc(r27)
    stw r0, 0xb8(r27)
    b lbl_80157B64
lbl_80157B50:
    li r0, 0xf1
    stw r0, 0xb8(r27)
lbl_80157B58:
    li r0, -0x1
    li r30, 0x1
    stw r0, 0xb8(r27)
lbl_80157B64:
    mr r3, r30
    psq_l f31, 0xc8(r1), 0, 0
    lfd f31, 0xc0(r1)
    lmw r24, 0xa0(r1)
    lwz r0, 0xd4(r1)
    mtlr r0
    addi r1, r1, 0xd0
    blr
}

asm void fn_80157B84() {
    nofralloc
    stwu r1, -0x110(r1)
    mflr r0
    stw r0, 0x114(r1)
    stfd f31, 0x100(r1)
    psq_st f31, 0x108(r1), 0, 0
    stmw r24, 0xe0(r1)
    mr r26, r3
    li r29, 0x0
    lwz r0, 0xb8(r3)
    addi r30, r26, 0xc4
    lwz r3, 0xc8(r3)
    cmpwi r0, 0x3c
    lwz r31, 0xd8(r26)
    lwz r6, 0x68(r26)
    mr r28, r3
    beq lbl_80158254
    bge lbl_80157C04
    cmpwi r0, 0x28
    beq lbl_80158044
    bge lbl_80157BEC
    cmpwi r0, 0xa
    beq lbl_80157F88
    bge lbl_80158328
    cmpwi r0, 0x0
    beq lbl_80157C30
    b lbl_80158328
lbl_80157BEC:
    cmpwi r0, 0x32
    beq lbl_80158328
    bge lbl_80158328
    cmpwi r0, 0x2a
    bge lbl_80158328
    b lbl_801581E8
lbl_80157C04:
    cmpwi r0, 0xef
    beq lbl_801582F8
    bge lbl_80157C20
    cmpwi r0, 0x46
    beq lbl_80158328
    blt lbl_80158328
    b lbl_80158328
lbl_80157C20:
    cmpwi r0, 0xf1
    beq lbl_8015831C
    bge lbl_80158328
    b lbl_80158314
lbl_80157C30:
    lwz r4, 0x954(r3)
    cmplwi r4, 0x0
    bne lbl_80157C40
    lwz r4, 0x40(r3)
lbl_80157C40:
    lwz r0, 0x9c(r26)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_80157C54
    mr r3, r4
    b lbl_80157C58
lbl_80157C54:
    mr r3, r28
lbl_80157C58:
    lwz r3, 0x114(r3)
    lha r5, 0x1c(r30)
    lwz r4, 0x3c(r3)
    lha r6, 0x1e(r30)
    bl fn_80114B0C
    mr r0, r3
    addi r3, r1, 0x80
    mr r27, r0
    bl PSMTXIdentity
    lwz r0, 0x9c(r26)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_80157C90
    lwz r24, 0x24(r30)
    b lbl_80157C9C
lbl_80157C90:
    lwz r3, 0x1b0(r28)
    lwz r0, 0x24(r30)
    subf r24, r3, r0
lbl_80157C9C:
    lwz r0, 0x28(r30)
    addi r3, r1, 0x50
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
    addi r4, r1, 0x80
    addi r3, r1, 0x50
    mr r5, r4
    bl PSMTXConcat
    addi r0, r24, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x50
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r25, r5, 2, 16, 29
    rlwinm r24, r0, 2, 16, 29
    lfsx f1, r6, r25
    lfsx f2, r6, r24
    bl PSMTXRotTrig
    addi r4, r1, 0x80
    addi r3, r1, 0x50
    mr r5, r4
    bl PSMTXConcat
    lwz r4, lbl_8027703C(r13)
    addi r3, r1, 0x50
    lfs f7, 0xc(r27)
    lfsx f0, r4, r25
    lfs f2, 0x74(r30)
    lfs f6, 0x1c(r27)
    fneg f1, f0
    fmuls f3, f2, f0
    lfsx f4, r4, r24
    lfs f5, 0x6c(r30)
    fmuls f0, f2, f4
    lfs f2, 0x70(r30)
    fmadds f3, f5, f4, f3
    lfs f4, 0x2c(r27)
    fadds f2, f6, f2
    fmadds f0, f5, f1, f0
    fadds f1, f7, f3
    stfs f6, 0x18(r1)
    stfs f7, 0x14(r1)
    fadds f3, f4, f0
    stfs f1, 0x3c(r30)
    stfs f4, 0x1c(r1)
    stfs f2, 0x40(r30)
    stfs f1, 0x14(r1)
    stfs f2, 0x18(r1)
    stfs f3, 0x1c(r1)
    stfs f3, 0x44(r30)
    bl PSMTXTrans
    addi r4, r1, 0x80
    addi r3, r1, 0x50
    mr r5, r4
    bl PSMTXConcat
    lfs f0, 0x14(r1)
    addi r3, r1, 0x80
    lfs f1, 0x18(r1)
    stfs f0, 0x3c(r30)
    lfs f0, 0x1c(r1)
    stfs f1, 0x40(r30)
    stfs f0, 0x44(r30)
    lwz r4, 0x3c(r31)
    addi r4, r4, 0x74
    bl PSMTXCopy
    lwz r6, 0x3c(r31)
    li r0, 0x0
    lfs f2, lbl_8027B348(r2)
    mr r3, r30
    lwz r5, 0x0(r6)
    li r4, 0x1
    lfs f0, lbl_8027B340(r2)
    ori r5, r5, 0x20
    lfs f1, lbl_8027B368(r2)
    stw r5, 0x0(r6)
    lwz r7, 0x1b0(r28)
    lwz r6, 0x24(r30)
    lwz r5, 0x28(r30)
    subf r6, r7, r6
    lwz r7, lbl_8027703C(r13)
    addi r6, r6, 0x2
    addi r5, r5, 0x2
    srawi r9, r6, 2
    lfs f4, 0x38(r30)
    rlwinm r6, r9, 2, 16, 29
    srawi r5, r5, 2
    lfsx f3, r7, r6
    addi r6, r5, 0x1000
    rlwinm r8, r5, 2, 16, 29
    addi r5, r9, 0x1000
    fmuls f4, f4, f3
    lfsx f3, r7, r8
    rlwinm r6, r6, 2, 16, 29
    rlwinm r5, r5, 2, 16, 29
    fmuls f3, f4, f3
    stfs f3, 0x54(r30)
    lwz r7, lbl_8027703C(r13)
    lfs f4, 0x38(r30)
    lfsx f3, r7, r6
    fneg f3, f3
    fmuls f3, f4, f3
    stfs f3, 0x58(r30)
    lwz r6, lbl_8027703C(r13)
    lfs f5, 0x38(r30)
    lfsx f4, r6, r5
    lfsx f3, r6, r8
    fmuls f4, f5, f4
    fmuls f3, f4, f3
    stfs f3, 0x5c(r30)
    lwz r6, 0x1b0(r28)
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
    lwz r5, 0x3c(r31)
    stfs f2, 0x14(r5)
    stfs f2, 0x18(r5)
    stfs f0, 0x1c(r5)
    bl fn_8010C47C
    lwz r4, 0x58(r26)
    mr r3, r27
    lfs f0, lbl_8027B340(r2)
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
    lfs f1, lbl_8027B378(r2)
    lfs f0, lbl_8027B340(r2)
    stfs f1, 0x64(r30)
    lwz r3, 0x3c(r31)
    stfs f0, 0x38(r3)
    bl HSD_Rand
    rlwinm r3, r3, 14, 2, 17
    lis r0, 0x4330
    srawi r3, r3, 16
    stw r0, 0xb0(r1)
    addze r3, r3
    lfd f3, lbl_8027B370(r2)
    subi r0, r3, 0x2000
    lfs f1, lbl_8027B350(r2)
    xoris r0, r0, 0x8000
    lwz r3, 0x3c(r31)
    stw r0, 0xb4(r1)
    lfs f0, lbl_8027B340(r2)
    lfd f2, 0xb0(r1)
    fsubs f2, f2, f3
    fmuls f1, f1, f2
    stfs f1, 0x1a4(r3)
    lwz r3, 0x3c(r31)
    stfs f0, 0x250(r3)
    lwz r3, 0x3c(r31)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x4
    stw r0, 0x0(r3)
    lwz r3, 0x3c(r31)
    lwz r0, 0x168(r3)
    ori r0, r0, 0x4
    stw r0, 0x168(r3)
    lwz r3, 0x3c(r31)
    lwz r0, 0x21c(r3)
    ori r0, r0, 0x4
    stw r0, 0x21c(r3)
    b lbl_80158328
lbl_80157F88:
    lwz r3, 0x3c(r31)
    lfs f0, lbl_8027B368(r2)
    lfs f1, 0x14(r3)
    fcmpo cr0, f1, f0
    bge lbl_80157FA8
    lfs f0, lbl_8027B344(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r3)
lbl_80157FA8:
    lwz r3, 0x3c(r31)
    lfs f0, lbl_8027B368(r2)
    lfs f1, 0x18(r3)
    fcmpo cr0, f1, f0
    bge lbl_80157FC8
    lfs f0, lbl_8027B344(r2)
    fadds f0, f1, f0
    stfs f0, 0x18(r3)
lbl_80157FC8:
    lwz r3, 0x3c(r31)
    lfs f0, lbl_8027B37C(r2)
    lfs f1, 0x1c(r3)
    fcmpo cr0, f1, f0
    bge lbl_80157FE8
    lfs f0, lbl_8027B380(r2)
    fadds f0, f1, f0
    stfs f0, 0x1c(r3)
lbl_80157FE8:
    cmplwi r6, 0x0
    beq lbl_80158038
    lwz r0, 0x144(r6)
    clrlwi. r0, r0, 31
    beq lbl_80158038
    lis r3, lbl_8022342C@ha
    li r0, 0x18
    addi r7, r3, lbl_8022342C@l
    li r3, 0x10
    stw r28, 0x860(r7)
    li r4, 0x800
    li r5, 0x1
    stw r6, 0x864(r7)
    lwz r6, 0x4(r28)
    addi r6, r6, 0x1
    stw r0, 0x58(r7)
    stw r6, 0x54(r7)
    bl TskSendMsgTOT
    li r0, 0x0
    stw r0, 0x68(r26)
lbl_80158038:
    mr r3, r30
    bl fn_8010C448
    b lbl_80158328
lbl_80158044:
    lfs f1, lbl_8027B348(r2)
    lfs f0, 0x38(r30)
    fmuls f31, f1, f0
    bl HSD_Rand
    clrlwi r3, r3, 16
    lis r0, 0x4330
    mulli r3, r3, 0x2aaa
    stw r0, 0xb0(r1)
    lfd f2, lbl_8027B370(r2)
    lfs f3, lbl_8027B350(r2)
    srawi r0, r3, 16
    lwz r3, 0x3c(r31)
    addze r4, r0
    lfs f0, lbl_8027B340(r2)
    subi r4, r4, 0x1555
    xoris r0, r4, 0x8000
    stw r0, 0xb4(r1)
    lfd f1, 0xb0(r1)
    fsubs f1, f1, f2
    fmuls f1, f3, f1
    stfs f1, 0x38(r3)
    lwz r3, 0x3c(r31)
    stfs f0, 0x1a4(r3)
    lwz r3, 0x3c(r31)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x4
    stw r0, 0x0(r3)
    lwz r3, 0x3c(r31)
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
    stw r3, 0xbc(r1)
    lfd f1, lbl_8027B370(r2)
    stw r0, 0xb8(r1)
    lwz r3, 0x2c(r30)
    lfd f0, 0xb8(r1)
    lfs f3, lbl_8027B358(r2)
    addi r0, r3, 0x2
    fsubs f0, f0, f1
    srawi r3, r0, 2
    addi r0, r3, 0x1000
    lfs f1, lbl_8027B35C(r2)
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
    mulli r4, r0, 0x14
    stw r3, 0xc0(r1)
    lfd f1, lbl_8027B370(r2)
    li r0, 0x29
    lfs f2, lbl_8027B360(r2)
    srawi r4, r4, 16
    addze r4, r4
    stw r3, 0xd0(r1)
    addi r3, r4, 0x28
    lfs f3, lbl_8027B350(r2)
    neg r3, r3
    xoris r3, r3, 0x8000
    stw r3, 0xc4(r1)
    lfd f0, 0xc0(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0xc8(r1)
    lwz r3, 0xcc(r1)
    xoris r3, r3, 0x8000
    stw r3, 0xd4(r1)
    lfd f0, 0xd0(r1)
    fsubs f0, f0, f1
    fmuls f0, f3, f0
    stfs f0, 0x64(r30)
    stw r0, 0xb8(r26)
lbl_801581E8:
    lwz r6, 0x14(r30)
    mr r3, r30
    lfs f5, lbl_8027B37C(r2)
    li r4, 0x1
    lwz r5, 0x3c(r6)
    lfs f6, lbl_8027B384(r2)
    lfs f4, 0x14(r5)
    lfs f0, lbl_8027B388(r2)
    fsubs f2, f4, f5
    lfs f3, lbl_8027B348(r2)
    lfs f1, lbl_8027B36C(r2)
    fnmsubs f2, f6, f2, f4
    stfs f2, 0x14(r5)
    lwz r5, 0x3c(r6)
    lfs f4, 0x18(r5)
    fsubs f2, f4, f5
    fnmsubs f2, f6, f2, f4
    stfs f2, 0x18(r5)
    lwz r5, 0x3c(r6)
    lfs f2, 0x1c(r5)
    fsubs f0, f2, f0
    fnmsubs f0, f3, f0, f2
    stfs f0, 0x1c(r5)
    bl fn_8010C47C
    mr r3, r26
    bl fn_80107314
    b lbl_80158328
lbl_80158254:
    li r3, 0x0
    bl fn_80062090
    lfd f0, lbl_8027B390(r2)
    addi r3, r1, 0x20
    lfs f5, lbl_8027B37C(r2)
    addi r5, r1, 0x8
    fadd f0, f0, f1
    lfs f6, lbl_8027B384(r2)
    lfs f3, lbl_8027B348(r2)
    li r4, 0x2
    lfs f1, lbl_8027B340(r2)
    frsp f2, f0
    lfs f0, lbl_8027B398(r2)
    stfs f2, 0x40(r30)
    lwz r6, 0x3c(r31)
    lfs f4, 0x14(r6)
    fsubs f2, f4, f5
    fnmsubs f2, f6, f2, f4
    stfs f2, 0x14(r6)
    lwz r6, 0x3c(r31)
    lfs f4, 0x18(r6)
    fsubs f2, f4, f5
    fnmsubs f2, f6, f2, f4
    stfs f2, 0x18(r6)
    lwz r6, 0x3c(r31)
    lfs f2, 0x1c(r6)
    fnmsubs f2, f3, f2, f2
    stfs f2, 0x1c(r6)
    stfs f1, 0x8(r1)
    stfs f0, 0xc(r1)
    stfs f1, 0x10(r1)
    bl fn_8010FB5C
    lwz r4, 0x3c(r31)
    addi r3, r1, 0x20
    addi r4, r4, 0x74
    bl PSMTXCopy
    lfs f1, lbl_8027B36C(r2)
    mr r3, r30
    li r4, 0x1
    bl fn_8010C47C
    b lbl_80158328
lbl_801582F8:
    lwz r3, 0xc0(r26)
    subic. r0, r3, 0x1
    stw r0, 0xc0(r26)
    bgt lbl_80158328
    lwz r0, 0xbc(r26)
    stw r0, 0xb8(r26)
    b lbl_80158328
lbl_80158314:
    li r0, 0xf1
    stw r0, 0xb8(r26)
lbl_8015831C:
    li r0, -0x1
    li r29, 0x1
    stw r0, 0xb8(r26)
lbl_80158328:
    mr r3, r29
    psq_l f31, 0x108(r1), 0, 0
    lfd f31, 0x100(r1)
    lmw r24, 0xe0(r1)
    lwz r0, 0x114(r1)
    mtlr r0
    addi r1, r1, 0x110
    blr
}

asm void fn_80158348() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    li r4, 0x1
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    li r3, 0x82
    bl init_tpl2
    lwz r3, 0xec(r31)
    li r4, 0x0
    li r5, 0x0
    addi r0, r3, 0x14
    clrlwi r3, r0, 24
    bl fn_80084C84
    lfs f1, 0x3c(r31)
    lfs f0, 0x40(r31)
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x8(r1)
    stfd f0, 0x10(r1)
    lwz r3, 0xc(r1)
    lwz r4, 0x14(r1)
    bl fn_80084BB4
    li r3, 0x0
    li r4, 0x0
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    li r3, -0x60
    bl set_rgba
    lfs f1, lbl_8027B47C(r2)
    bl fn_80084AB0
    li r3, 0x5000
    bl fn_80084C0C
    bl fn_800849C0
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_801583E8() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stfd f31, 0x50(r1)
    psq_st f31, 0x58(r1), 0, 0
    stmw r25, 0x34(r1)
    mr r26, r3
    lis r0, 0x4330
    lwz r3, 0xec(r3)
    lwz r5, 0xa0(r26)
    mulli r3, r3, 0x1c
    stw r0, 0x8(r1)
    lfd f1, lbl_8027B498(r2)
    add r4, r5, r3
    lwzx r31, r5, r3
    lwz r3, 0x8(r4)
    lwz r0, 0x18(r4)
    xoris r3, r3, 0x8000
    lwz r30, 0x4(r4)
    stw r3, 0xc(r1)
    cmpwi r0, 0x0
    lwz r29, 0xc(r4)
    lfd f0, 0x8(r1)
    lwz r28, 0x10(r4)
    fsubs f31, f0, f1
    lwz r27, 0x14(r4)
    bne lbl_80158510
    bl HSD_Rand
    clrlwi r0, r3, 16
    mulli r0, r0, 0x280
    srawi r0, r0, 16
    addze r31, r0
    bl HSD_Rand
    clrlwi r0, r3, 16
    mulli r0, r0, 0x1e0
    srawi r0, r0, 16
    addze r30, r0
    bl HSD_Rand
    clrlwi r3, r3, 16
    lis r0, 0x4330
    mulli r3, r3, 0xa0
    stw r0, 0x8(r1)
    lfd f1, lbl_8027B498(r2)
    srawi r0, r3, 16
    addze r3, r0
    addi r0, r3, 0x64
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f0, 0x8(r1)
    fsubs f31, f0, f1
    bl HSD_Rand
    rlwinm r0, r3, 1, 15, 30
    srawi r0, r0, 16
    addze. r29, r0
    bne lbl_801584C8
    li r29, -0x1
lbl_801584C8:
    bl HSD_Rand
    clrlwi r0, r3, 16
    mulli r0, r0, 0x32
    srawi r0, r0, 16
    addze r3, r0
    addi r28, r3, 0x32
    bl HSD_Rand
    lwz r0, 0xec(r26)
    clrlwi r3, r3, 16
    mulli r5, r3, 0x32
    lwz r3, 0xa0(r26)
    li r4, 0x1
    mulli r0, r0, 0x1c
    srawi r5, r5, 16
    add r3, r3, r0
    addze r5, r5
    stw r4, 0x18(r3)
    addi r27, r5, 0x32
lbl_80158510:
    addi r30, r30, 0x1
    cmpwi r30, 0x1e0
    bne lbl_80158534
    bl HSD_Rand
    clrlwi r0, r3, 16
    li r30, 0x0
    mulli r0, r0, 0x280
    srawi r0, r0, 16
    addze r31, r0
lbl_80158534:
    xoris r3, r29, 0x8000
    lis r0, 0x4330
    stw r3, 0xc(r1)
    lfd f2, lbl_8027B498(r2)
    stw r0, 0x8(r1)
    lfs f0, lbl_8027B480(r2)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fadds f31, f31, f1
    fcmpu cr0, f0, f31
    bne lbl_8015858C
    mr r27, r28
    bl HSD_Rand
    clrlwi r0, r3, 16
    li r29, 0x1
    mulli r0, r0, 0x96
    srawi r0, r0, 16
    addze r3, r0
    addi r28, r3, 0x32
    subf r0, r27, r28
    subf r31, r0, r31
    b lbl_801585C0
lbl_8015858C:
    lfs f0, lbl_8027B484(r2)
    fcmpu cr0, f0, f31
    bne lbl_801585C0
    mr r27, r28
    bl HSD_Rand
    clrlwi r0, r3, 16
    li r29, -0x1
    mulli r0, r0, 0x96
    srawi r0, r0, 16
    addze r3, r0
    addi r28, r3, 0x32
    subf r0, r27, r28
    add r31, r31, r0
lbl_801585C0:
    lfs f0, lbl_8027B488(r2)
    xoris r3, r28, 0x8000
    lis r0, 0x4330
    stw r3, 0xc(r1)
    fmuls f0, f0, f31
    lfd f2, lbl_8027B498(r2)
    stw r0, 0x8(r1)
    li r3, 0x88
    lwz r6, lbl_8027703C(r13)
    li r4, 0x1
    fctiwz f0, f0
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    stfd f0, 0x10(r1)
    lwz r5, 0x14(r1)
    addi r0, r5, 0x2
    rlwinm r0, r0, 0, 16, 29
    lfsx f0, r6, r0
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r0, 0x1c(r1)
    add r25, r31, r0
    bl init_tpl2
    lwz r0, 0xf0(r26)
    li r4, 0x0
    li r5, 0x0
    clrlwi r3, r0, 24
    bl fn_80084C84
    extsh r3, r25
    extsh r4, r30
    bl fn_80084BB4
    lfs f0, lbl_8027B48C(r2)
    fadds f1, f0, f31
    bl fn_80084A7C
    li r3, 0x0
    li r4, 0x0
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    li r3, 0x5000
    bl fn_80084C0C
    bl fn_800849C0
    lwz r0, 0xec(r26)
    fctiwz f0, f31
    lwz r3, 0xa0(r26)
    mulli r0, r0, 0x1c
    stfd f0, 0x20(r1)
    stwx r31, r3, r0
    lwz r4, 0x24(r1)
    lwz r0, 0xec(r26)
    lwz r3, 0xa0(r26)
    mulli r0, r0, 0x1c
    add r3, r3, r0
    stw r30, 0x4(r3)
    lwz r0, 0xec(r26)
    lwz r3, 0xa0(r26)
    mulli r0, r0, 0x1c
    add r3, r3, r0
    stw r4, 0x8(r3)
    lwz r0, 0xec(r26)
    lwz r3, 0xa0(r26)
    mulli r0, r0, 0x1c
    add r3, r3, r0
    stw r29, 0xc(r3)
    lwz r0, 0xec(r26)
    lwz r3, 0xa0(r26)
    mulli r0, r0, 0x1c
    add r3, r3, r0
    stw r28, 0x10(r3)
    lwz r0, 0xec(r26)
    lwz r3, 0xa0(r26)
    mulli r0, r0, 0x1c
    add r3, r3, r0
    stw r27, 0x14(r3)
    psq_l f31, 0x58(r1), 0, 0
    lfd f31, 0x50(r1)
    lmw r25, 0x34(r1)
    lwz r0, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_80158710() {
    nofralloc
    stwu r1, -0x90(r1)
    mflr r0
    lfd f2, lbl_8027B4B0(r2)
    stw r0, 0x94(r1)
    lis r0, 0x4330
    lfs f0, lbl_8027B4A0(r2)
    stmw r15, 0x4c(r1)
    li r27, 0x0
    stw r0, 0x18(r1)
    lwz r4, lbl_8027742C(r13)
    lwz r30, 0x0(r3)
    stw r4, 0x1c(r1)
    lwz r28, 0xec(r30)
    lfd f1, 0x18(r1)
    lwz r29, 0xf0(r30)
    fsubs f1, f1, f2
    fadds f1, f1, f0
    bl __cvt_fp2unsigned
    stw r3, lbl_8027742C(r13)
    li r3, 0x0
    lfs f1, lbl_8027B4A4(r2)
    li r4, 0x280
    lfs f2, 0x3c(r30)
    li r5, 0x4a
    lfs f0, 0x40(r30)
    li r6, 0x1bc
    fsubs f1, f2, f1
    lwz r31, 0xc0(r30)
    fctiwz f0, f0
    fctiwz f1, f1
    stfd f0, 0x28(r1)
    stfd f1, 0x20(r1)
    lwz r25, 0x2c(r1)
    lwz r19, 0x24(r1)
    bl fn_800828E8
    lfs f1, 0x3c(r30)
    mr r7, r31
    lfs f0, 0x40(r30)
    li r3, 0x87
    fctiwz f1, f1
    li r6, 0x0
    fctiwz f0, f0
    li r8, 0x23a
    li r9, 0x48
    lis r10, 0xe
    stfd f1, 0x30(r1)
    stfd f0, 0x38(r1)
    lwz r4, 0x34(r1)
    lwz r5, 0x3c(r1)
    bl fn_800824EC
    rlwinm. r21, r29, 0, 15, 15
    beq lbl_80158810
    mr r3, r28
    li r4, 0x2
    bl fn_80056558
    mr r5, r3
    mr r4, r28
    lwz r27, 0x1c(r5)
    li r3, 0x2
    lha r24, 0x20(r5)
    mr r23, r5
    bl fn_800D434C
    mr r18, r3
    b lbl_80158A80
lbl_80158810:
    rlwinm. r0, r29, 0, 14, 14
    beq lbl_80158848
    mr r3, r28
    li r4, 0x5
    bl fn_80056558
    mr r5, r3
    mr r4, r28
    lwz r27, 0x1c(r5)
    li r3, 0x5
    lha r24, 0x20(r5)
    mr r23, r5
    bl fn_800D434C
    mr r18, r3
    b lbl_80158A80
lbl_80158848:
    rlwinm. r0, r29, 0, 13, 13
    beq lbl_80158880
    mr r3, r28
    li r4, 0x4
    bl fn_80056558
    mr r5, r3
    mr r4, r28
    lwz r27, 0x10(r5)
    li r3, 0x4
    lha r24, 0x20(r5)
    mr r23, r5
    bl fn_800D434C
    mr r18, r3
    b lbl_80158A80
lbl_80158880:
    rlwinm. r0, r29, 0, 12, 12
    beq lbl_801588AC
    addi r15, r28, 0x1
    mr r3, r15
    bl fn_800D47BC
    mr r0, r3
    mr r3, r15
    mr r24, r0
    bl fn_800D47A4
    mr r27, r3
    b lbl_80158A80
lbl_801588AC:
    rlwinm. r0, r29, 0, 11, 11
    beq lbl_801588E4
    mr r3, r28
    li r4, 0x3
    bl fn_80056558
    mr r5, r3
    mr r4, r28
    lwz r27, 0x14(r5)
    li r3, 0x3
    lha r24, 0x20(r5)
    mr r23, r5
    bl fn_800D434C
    mr r18, r3
    b lbl_80158A80
lbl_801588E4:
    rlwinm. r0, r29, 0, 10, 10
    beq lbl_80158930
    mr r15, r28
    mr r3, r28
    li r4, 0x6
    bl fn_80056558
    lha r26, 0x22(r3)
    mr r23, r3
    lwz r27, 0x1c(r3)
    addi r20, r3, 0x5
    cmpwi r26, 0x0
    lha r24, 0x20(r3)
    bne lbl_8015891C
    li r26, 0x1
lbl_8015891C:
    mr r4, r15
    li r3, 0x6
    bl fn_800D434C
    mr r18, r3
    b lbl_80158A80
lbl_80158930:
    rlwinm. r0, r29, 0, 9, 9
    beq lbl_8015897C
    mr r15, r28
    mr r3, r28
    li r4, 0x7
    bl fn_80056558
    lha r26, 0x22(r3)
    mr r23, r3
    lwz r27, 0x10(r3)
    addi r20, r3, 0x5
    cmpwi r26, 0x0
    lha r24, 0x20(r3)
    bne lbl_80158968
    li r26, 0x1
lbl_80158968:
    mr r4, r15
    li r3, 0x7
    bl fn_800D434C
    mr r18, r3
    b lbl_80158A80
lbl_8015897C:
    rlwinm. r0, r29, 0, 8, 8
    beq lbl_801589D4
    mr r15, r28
    mr r3, r28
    li r4, 0x8
    bl fn_80056558
    lha r26, 0x22(r3)
    mr r23, r3
    lwz r27, 0x1c(r3)
    cmpwi r26, 0x0
    lha r24, 0x20(r3)
    lha r22, 0x24(r3)
    bne lbl_801589B4
    li r26, 0x1
lbl_801589B4:
    cmpwi r22, 0x0
    bne lbl_801589C0
    li r22, 0x1
lbl_801589C0:
    mr r4, r15
    li r3, 0x8
    bl fn_800D434C
    mr r18, r3
    b lbl_80158A80
lbl_801589D4:
    rlwinm. r0, r29, 0, 7, 7
    beq lbl_80158A2C
    mr r15, r28
    mr r3, r28
    li r4, 0x9
    bl fn_80056558
    lha r26, 0x22(r3)
    mr r23, r3
    lwz r27, 0x10(r3)
    cmpwi r26, 0x0
    lha r24, 0x20(r3)
    lha r22, 0x24(r3)
    bne lbl_80158A0C
    li r26, 0x1
lbl_80158A0C:
    cmpwi r22, 0x0
    bne lbl_80158A18
    li r22, 0x1
lbl_80158A18:
    mr r4, r15
    li r3, 0x9
    bl fn_800D434C
    mr r18, r3
    b lbl_80158A80
lbl_80158A2C:
    rlwinm. r0, r29, 0, 6, 6
    beq lbl_80158A80
    mr r15, r28
    mr r3, r28
    li r4, 0xa
    bl fn_80056558
    lha r26, 0x22(r3)
    mr r23, r3
    lwz r27, 0x14(r3)
    cmpwi r26, 0x0
    lha r24, 0x20(r3)
    lha r22, 0x24(r3)
    bne lbl_80158A64
    li r26, 0x1
lbl_80158A64:
    cmpwi r22, 0x0
    bne lbl_80158A70
    li r22, 0x1
lbl_80158A70:
    mr r4, r15
    li r3, 0xa
    bl fn_800D434C
    mr r18, r3
lbl_80158A80:
    lfs f2, 0x40(r30)
    extsh r19, r19
    lfs f0, lbl_8027B4A8(r2)
    subi r17, r19, 0x12
    cmpwi r17, 0x209
    li r5, 0x0
    fsubs f1, f2, f0
    li r3, 0x97
    fadds f0, f0, f2
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x38(r1)
    stfd f0, 0x30(r1)
    lwz r0, 0x3c(r1)
    lwz r4, 0x34(r1)
    ble lbl_80158AC4
    li r5, 0x1
lbl_80158AC4:
    extsh r0, r0
    cmpwi r0, 0x1bc
    ble lbl_80158AD4
    li r5, 0x1
lbl_80158AD4:
    extsh r0, r4
    cmpwi r0, 0x4a
    bge lbl_80158AE4
    li r5, 0x1
lbl_80158AE4:
    cmpwi r5, 0x0
    bne lbl_80158E30
    cmpwi r17, 0x97
    ble lbl_80158AF8
    extsh r3, r17
lbl_80158AF8:
    extsh r0, r3
    cmpwi r0, 0x209
    bgt lbl_80158E30
    rlwinm. r0, r29, 0, 10, 10
    bne lbl_80158B14
    rlwinm. r0, r29, 0, 9, 9
    beq lbl_80158C10
lbl_80158B14:
    lis r3, lbl_80214754@ha
    fctiwz f0, f2
    addi r3, r3, lbl_80214754@l
    addi r22, r19, 0x94
    subi r16, r3, 0x2
    slwi r0, r24, 1
    lhax r3, r16, r0
    stfd f0, 0x38(r1)
    mr r7, r31
    rlwinm r0, r3, 8, 16, 23
    clrlwi r6, r3, 24
    oris r0, r0, 0x5
    lwz r5, 0x3c(r1)
    extsh r4, r22
    li r3, 0x87
    or r10, r0, r6
    li r6, 0x0
    li r8, 0x42
    li r9, 0x42
    bl fn_800824EC
    lfs f0, 0x40(r30)
    mr r7, r31
    extsh r4, r22
    li r3, 0x87
    fctiwz f0, f0
    li r6, 0x0
    li r8, 0x48
    li r9, 0x48
    lis r10, 0x6
    stfd f0, 0x30(r1)
    lwz r5, 0x34(r1)
    bl fn_800824EC
    lfs f0, 0x40(r30)
    slwi r0, r26, 1
    lhax r3, r16, r0
    addi r16, r19, 0xdc
    fctiwz f0, f0
    mr r7, r31
    rlwinm r0, r3, 8, 16, 23
    clrlwi r3, r3, 24
    oris r0, r0, 0x5
    extsh r4, r16
    stfd f0, 0x28(r1)
    or r10, r0, r3
    li r3, 0x87
    li r6, 0x0
    lwz r5, 0x2c(r1)
    li r8, 0x42
    li r9, 0x42
    bl fn_800824EC
    lfs f0, 0x40(r30)
    mr r7, r31
    extsh r4, r16
    li r3, 0x87
    fctiwz f0, f0
    li r6, 0x0
    li r8, 0x48
    li r9, 0x48
    lis r10, 0x6
    stfd f0, 0x20(r1)
    lwz r5, 0x24(r1)
    bl fn_800824EC
    b lbl_80158E1C
lbl_80158C10:
    rlwinm. r0, r29, 0, 6, 6
    bne lbl_80158C28
    rlwinm. r0, r29, 0, 8, 8
    bne lbl_80158C28
    rlwinm. r0, r29, 0, 7, 7
    beq lbl_80158D9C
lbl_80158C28:
    lis r3, lbl_80214754@ha
    fctiwz f0, f2
    addi r3, r3, lbl_80214754@l
    addi r16, r19, 0x76
    subi r15, r3, 0x2
    slwi r0, r24, 1
    lhax r3, r15, r0
    stfd f0, 0x38(r1)
    mr r7, r31
    rlwinm r0, r3, 8, 16, 23
    clrlwi r6, r3, 24
    oris r0, r0, 0x5
    lwz r5, 0x3c(r1)
    extsh r4, r16
    li r3, 0x87
    or r10, r0, r6
    li r6, 0x0
    li r8, 0x42
    li r9, 0x42
    bl fn_800824EC
    lfs f0, 0x40(r30)
    mr r7, r31
    extsh r4, r16
    li r3, 0x87
    fctiwz f0, f0
    li r6, 0x0
    li r8, 0x48
    li r9, 0x48
    lis r10, 0x6
    stfd f0, 0x30(r1)
    lwz r5, 0x34(r1)
    bl fn_800824EC
    lfs f0, 0x40(r30)
    slwi r0, r26, 1
    lhax r3, r15, r0
    addi r16, r19, 0xb4
    fctiwz f0, f0
    mr r7, r31
    rlwinm r0, r3, 8, 16, 23
    clrlwi r3, r3, 24
    oris r0, r0, 0x5
    extsh r4, r16
    stfd f0, 0x28(r1)
    or r10, r0, r3
    li r3, 0x87
    li r6, 0x0
    lwz r5, 0x2c(r1)
    li r8, 0x42
    li r9, 0x42
    bl fn_800824EC
    lfs f0, 0x40(r30)
    mr r7, r31
    extsh r4, r16
    li r3, 0x87
    fctiwz f0, f0
    li r6, 0x0
    li r8, 0x48
    li r9, 0x48
    lis r10, 0x6
    stfd f0, 0x20(r1)
    lwz r5, 0x24(r1)
    bl fn_800824EC
    lfs f0, 0x40(r30)
    slwi r0, r22, 1
    lhax r3, r15, r0
    addi r15, r19, 0xf2
    fctiwz f0, f0
    mr r7, r31
    rlwinm r0, r3, 8, 16, 23
    clrlwi r3, r3, 24
    oris r0, r0, 0x5
    extsh r4, r15
    stfd f0, 0x18(r1)
    or r10, r0, r3
    li r3, 0x87
    li r6, 0x0
    lwz r5, 0x1c(r1)
    li r8, 0x42
    li r9, 0x42
    bl fn_800824EC
    lfs f0, 0x40(r30)
    mr r7, r31
    extsh r4, r15
    li r3, 0x87
    fctiwz f0, f0
    li r6, 0x0
    li r8, 0x48
    li r9, 0x48
    lis r10, 0x6
    stfd f0, 0x40(r1)
    lwz r5, 0x44(r1)
    bl fn_800824EC
    b lbl_80158E1C
lbl_80158D9C:
    lis r3, lbl_80214754@ha
    fctiwz f0, f2
    addi r3, r3, lbl_80214754@l
    slwi r0, r24, 1
    add r3, r3, r0
    addi r15, r19, 0xb0
    lha r3, -0x2(r3)
    stfd f0, 0x40(r1)
    mr r7, r31
    rlwinm r0, r3, 8, 16, 23
    clrlwi r6, r3, 24
    oris r0, r0, 0x5
    lwz r5, 0x44(r1)
    extsh r4, r15
    li r3, 0x87
    or r10, r0, r6
    li r6, 0x0
    li r8, 0x42
    li r9, 0x42
    bl fn_800824EC
    lfs f0, 0x40(r30)
    mr r7, r31
    extsh r4, r15
    li r3, 0x87
    fctiwz f0, f0
    li r6, 0x0
    li r8, 0x48
    li r9, 0x48
    lis r10, 0x6
    stfd f0, 0x38(r1)
    lwz r5, 0x3c(r1)
    bl fn_800824EC
lbl_80158E1C:
    extsh r3, r17
    li r4, 0x280
    li r5, 0x4a
    li r6, 0x1bc
    bl fn_800828E8
lbl_80158E30:
    rlwinm. r22, r29, 0, 12, 12
    bne lbl_80158F10
    rlwinm. r0, r29, 0, 10, 10
    bne lbl_80158E48
    rlwinm. r0, r29, 0, 9, 9
    beq lbl_80158E84
lbl_80158E48:
    lfs f0, 0x40(r30)
    addi r3, r19, 0x232
    rlwinm r0, r18, 8, 16, 23
    mr r7, r31
    fctiwz f0, f0
    extsh r4, r3
    oris r10, r0, 0xc
    li r3, 0x87
    li r6, 0x0
    li r8, 0x40
    stfd f0, 0x40(r1)
    li r9, 0x40
    lwz r5, 0x44(r1)
    bl fn_800824EC
    b lbl_80158F10
lbl_80158E84:
    rlwinm. r0, r29, 0, 6, 6
    bne lbl_80158E9C
    rlwinm. r0, r29, 0, 7, 7
    bne lbl_80158E9C
    rlwinm. r0, r29, 0, 8, 8
    beq lbl_80158ED8
lbl_80158E9C:
    lfs f0, 0x40(r30)
    addi r3, r19, 0x232
    rlwinm r0, r18, 8, 16, 23
    mr r7, r31
    fctiwz f0, f0
    extsh r4, r3
    oris r10, r0, 0xc
    li r3, 0x87
    li r6, 0x0
    li r8, 0x40
    stfd f0, 0x40(r1)
    li r9, 0x40
    lwz r5, 0x44(r1)
    bl fn_800824EC
    b lbl_80158F10
lbl_80158ED8:
    lfs f0, 0x40(r30)
    addi r3, r19, 0x21e
    rlwinm r0, r18, 8, 16, 23
    mr r7, r31
    fctiwz f0, f0
    extsh r4, r3
    oris r10, r0, 0xc
    li r3, 0x87
    li r6, 0x0
    li r8, 0x40
    stfd f0, 0x40(r1)
    li r9, 0x40
    lwz r5, 0x44(r1)
    bl fn_800824EC
lbl_80158F10:
    cmplwi r22, 0x0
    bne lbl_801591B4
    rlwinm. r0, r29, 0, 10, 10
    bne lbl_80158F28
    rlwinm. r0, r29, 0, 9, 9
    beq lbl_8015904C
lbl_80158F28:
    lfs f0, 0x40(r30)
    addi r0, r19, 0x119
    lis r3, 0x2e8c
    mr r18, r23
    fctiwz f0, f0
    mr r26, r20
    extsh r17, r0
    subi r20, r3, 0x5d17
    li r15, 0x0
    stfd f0, 0x40(r1)
    lwz r0, 0x44(r1)
    extsh r3, r0
    subi r23, r3, 0x9
    addi r24, r3, 0x9
lbl_80158F60:
    lbz r3, 0x0(r18)
    lbz r0, 0x0(r26)
    extsb r6, r3
    mulhw r3, r20, r6
    extsb r4, r0
    srawi r3, r3, 4
    mulhw r0, r20, r4
    srwi r5, r3, 31
    add r3, r3, r5
    mulli r5, r3, 0x58
    srawi r0, r0, 4
    srwi r3, r0, 31
    add r0, r0, r3
    subf r3, r5, r6
    mulli r0, r0, 0x58
    extsb r3, r3
    subf r0, r0, r4
    cmpwi r3, 0x54
    extsb r16, r0
    beq lbl_80158FEC
    ble lbl_80158FB8
    subi r3, r3, 0x3
lbl_80158FB8:
    extsb r3, r3
    mr r4, r17
    rlwinm r0, r3, 8, 16, 23
    mr r7, r31
    clrlwi r6, r3, 24
    extsh r5, r23
    oris r0, r0, 0xa
    li r3, 0x87
    or r10, r0, r6
    li r6, 0x0
    li r8, 0x1a
    li r9, 0x12
    bl fn_800824EC
lbl_80158FEC:
    cmpwi r16, 0x54
    beq lbl_80159030
    ble lbl_80158FFC
    subi r16, r16, 0x3
lbl_80158FFC:
    extsb r3, r16
    mr r4, r17
    rlwinm r0, r3, 8, 16, 23
    mr r7, r31
    clrlwi r6, r3, 24
    extsh r5, r24
    oris r0, r0, 0xa
    li r3, 0x87
    or r10, r0, r6
    li r6, 0x0
    li r8, 0x1a
    li r9, 0x12
    bl fn_800824EC
lbl_80159030:
    addi r15, r15, 0x1
    addi r26, r26, 0x1
    cmpwi r15, 0x5
    addi r18, r18, 0x1
    addi r17, r17, 0x20
    blt lbl_80158F60
    b lbl_80159208
lbl_8015904C:
    rlwinm. r0, r29, 0, 6, 6
    bne lbl_80159064
    rlwinm. r0, r29, 0, 8, 8
    bne lbl_80159064
    rlwinm. r0, r29, 0, 7, 7
    beq lbl_8015910C
lbl_80159064:
    lfs f0, 0x40(r30)
    addi r0, r19, 0x128
    lis r3, 0x2e8c
    mr r20, r23
    fctiwz f0, f0
    extsh r15, r0
    subi r18, r3, 0x5d17
    li r16, 0x0
    stfd f0, 0x40(r1)
    lwz r17, 0x44(r1)
lbl_8015908C:
    lbz r0, 0x0(r20)
    extsb r4, r0
    mulhw r0, r18, r4
    srawi r0, r0, 4
    srwi r3, r0, 31
    add r0, r0, r3
    mulli r0, r0, 0x58
    subf r0, r0, r4
    extsb r3, r0
    cmpwi r3, 0x54
    beq lbl_801590F4
    ble lbl_801590C0
    subi r3, r3, 0x3
lbl_801590C0:
    extsb r3, r3
    mr r4, r15
    rlwinm r0, r3, 8, 16, 23
    mr r5, r17
    clrlwi r6, r3, 24
    mr r7, r31
    oris r0, r0, 0xa
    li r3, 0x87
    or r10, r0, r6
    li r6, 0x0
    li r8, 0x1a
    li r9, 0x24
    bl fn_800824EC
lbl_801590F4:
    addi r16, r16, 0x1
    addi r20, r20, 0x1
    cmpwi r16, 0x5
    addi r15, r15, 0x1a
    blt lbl_8015908C
    b lbl_80159208
lbl_8015910C:
    lfs f0, 0x40(r30)
    addi r0, r19, 0xf6
    lis r3, 0x2e8c
    mr r20, r23
    fctiwz f0, f0
    extsh r15, r0
    subi r18, r3, 0x5d17
    li r17, 0x0
    stfd f0, 0x40(r1)
    lwz r16, 0x44(r1)
lbl_80159134:
    lbz r0, 0x0(r20)
    extsb r4, r0
    mulhw r0, r18, r4
    srawi r0, r0, 4
    srwi r3, r0, 31
    add r0, r0, r3
    mulli r0, r0, 0x58
    subf r0, r0, r4
    extsb r3, r0
    cmpwi r3, 0x54
    beq lbl_8015919C
    ble lbl_80159168
    subi r3, r3, 0x3
lbl_80159168:
    extsb r3, r3
    mr r4, r15
    rlwinm r0, r3, 8, 16, 23
    mr r5, r16
    clrlwi r6, r3, 24
    mr r7, r31
    oris r0, r0, 0xa
    li r3, 0x87
    or r10, r0, r6
    li r6, 0x0
    li r8, 0x1a
    li r9, 0x24
    bl fn_800824EC
lbl_8015919C:
    addi r17, r17, 0x1
    addi r20, r20, 0x1
    cmpwi r17, 0x5
    addi r15, r15, 0x1a
    blt lbl_80159134
    b lbl_80159208
lbl_801591B4:
    lfs f0, 0x40(r30)
    lis r3, lbl_80214754@ha
    addi r4, r19, 0x140
    slwi r0, r24, 1
    fctiwz f0, f0
    addi r3, r3, lbl_80214754@l
    add r3, r3, r0
    mr r7, r31
    lha r3, -0x2(r3)
    extsh r4, r4
    stfd f0, 0x40(r1)
    rlwinm r0, r3, 8, 16, 23
    clrlwi r6, r3, 24
    li r3, 0x87
    oris r0, r0, 0xb
    lwz r5, 0x44(r1)
    or r10, r0, r6
    li r6, 0x0
    li r8, 0xa0
    li r9, 0x24
    bl fn_800824EC
lbl_80159208:
    cmplwi r21, 0x0
    beq lbl_801592C8
    stw r27, 0x8(r1)
    li r3, 0x7
    li r0, 0x0
    mr r10, r31
    stw r3, 0xc(r1)
    addi r4, r19, 0x1ae
    li r3, 0x87
    li r6, 0xf
    stw r0, 0x10(r1)
    li r7, 0x1c
    li r8, 0x64
    li r9, 0x64
    lfs f0, 0x40(r30)
    fctiwz f0, f0
    stfd f0, 0x40(r1)
    lwz r5, 0x44(r1)
    bl fn_800DD7F8
    lfs f0, 0x40(r30)
    addi r0, r19, 0x1c4
    lis r3, 0x8
    mr r7, r31
    fctiwz f0, f0
    extsh r4, r0
    addi r10, r3, 0x404
    li r3, 0x87
    li r6, 0x0
    li r8, 0x1c
    stfd f0, 0x38(r1)
    li r9, 0x1c
    lwz r5, 0x3c(r1)
    bl fn_800824EC
    lfs f0, 0x40(r30)
    addi r0, r19, 0x1de
    lis r3, 0x8
    mr r7, r31
    fctiwz f0, f0
    extsh r4, r0
    addi r10, r3, 0x505
    li r3, 0x87
    li r6, 0x0
    li r8, 0x1c
    stfd f0, 0x30(r1)
    li r9, 0x1c
    lwz r5, 0x34(r1)
    bl fn_800824EC
    b lbl_801598C0
lbl_801592C8:
    rlwinm. r0, r29, 0, 14, 14
    beq lbl_80159388
    stw r27, 0x8(r1)
    li r3, 0x7
    li r0, 0x0
    mr r10, r31
    stw r3, 0xc(r1)
    addi r4, r19, 0x1ae
    li r3, 0x87
    li r6, 0xf
    stw r0, 0x10(r1)
    li r7, 0x1c
    li r8, 0x64
    li r9, 0x64
    lfs f0, 0x40(r30)
    fctiwz f0, f0
    stfd f0, 0x40(r1)
    lwz r5, 0x44(r1)
    bl fn_800DD7F8
    lfs f0, 0x40(r30)
    addi r0, r19, 0x1c4
    lis r3, 0x8
    mr r7, r31
    fctiwz f0, f0
    extsh r4, r0
    addi r10, r3, 0x101
    li r3, 0x87
    li r6, 0x0
    li r8, 0x1c
    stfd f0, 0x38(r1)
    li r9, 0x1c
    lwz r5, 0x3c(r1)
    bl fn_800824EC
    lfs f0, 0x40(r30)
    addi r0, r19, 0x1de
    lis r3, 0x8
    mr r7, r31
    fctiwz f0, f0
    extsh r4, r0
    addi r10, r3, 0x202
    li r3, 0x87
    li r6, 0x0
    li r8, 0x1c
    stfd f0, 0x30(r1)
    li r9, 0x1c
    lwz r5, 0x34(r1)
    bl fn_800824EC
    b lbl_801598C0
lbl_80159388:
    rlwinm. r0, r29, 0, 13, 13
    beq lbl_8015940C
    stw r27, 0x8(r1)
    li r3, 0x7
    li r0, 0x0
    mr r10, r31
    stw r3, 0xc(r1)
    addi r4, r19, 0x1da
    li r3, 0x87
    li r6, 0xf
    stw r0, 0x10(r1)
    li r7, 0x1c
    li r8, 0x64
    li r9, 0x64
    lfs f0, 0x40(r30)
    fctiwz f0, f0
    stfd f0, 0x40(r1)
    lwz r5, 0x44(r1)
    bl fn_800DD7F8
    lfs f0, 0x40(r30)
    addi r0, r19, 0x1f0
    mr r7, r31
    li r3, 0x87
    fctiwz f0, f0
    extsh r4, r0
    li r6, 0x0
    li r8, 0x1c
    li r9, 0x1c
    lis r10, 0x8
    stfd f0, 0x38(r1)
    lwz r5, 0x3c(r1)
    bl fn_800824EC
    b lbl_801598C0
lbl_8015940C:
    cmplwi r22, 0x0
    beq lbl_801594D4
    stw r27, 0x8(r1)
    li r3, 0x7
    li r5, 0x0
    li r0, 0x2
    stw r3, 0xc(r1)
    mr r10, r31
    addi r4, r19, 0x1da
    li r3, 0x87
    stw r5, 0x10(r1)
    li r6, 0xf
    li r7, 0x1c
    li r8, 0x64
    stw r0, 0x14(r1)
    li r9, 0x64
    lfs f0, 0x40(r30)
    fctiwz f0, f0
    stfd f0, 0x40(r1)
    lwz r5, 0x44(r1)
    bl fn_800DD49C
    lfs f0, 0x40(r30)
    addi r0, r19, 0x21c
    lis r3, 0x8
    mr r7, r31
    fctiwz f0, f0
    extsh r4, r0
    addi r10, r3, 0x303
    li r3, 0x87
    li r6, 0x0
    li r8, 0x1c
    stfd f0, 0x38(r1)
    li r9, 0x1c
    lwz r5, 0x3c(r1)
    bl fn_800824EC
    lfs f0, 0x40(r30)
    addi r0, r19, 0x1e8
    lis r3, 0x7
    mr r7, r31
    fctiwz f0, f0
    extsh r4, r0
    addi r10, r3, 0xa0a
    li r3, 0x87
    li r6, 0x0
    li r8, 0xe
    stfd f0, 0x30(r1)
    li r9, 0x1c
    lwz r5, 0x34(r1)
    bl fn_800824EC
    b lbl_801598C0
lbl_801594D4:
    rlwinm. r0, r29, 0, 11, 11
    beq lbl_80159588
    li r0, 0x800
    mr r8, r31
    stw r0, 0x8(r1)
    mr r9, r27
    addi r4, r19, 0x202
    li r3, 0x87
    lfs f0, 0x40(r30)
    li r6, 0xf
    li r7, 0x1c
    li r10, 0x7
    fctiwz f0, f0
    stfd f0, 0x40(r1)
    lwz r5, 0x44(r1)
    bl fn_800DD254
    lfs f0, 0x40(r30)
    addi r0, r19, 0x1a0
    lis r3, 0x8
    mr r7, r31
    fctiwz f0, f0
    extsh r4, r0
    addi r10, r3, 0x606
    li r3, 0x87
    li r6, 0x0
    li r8, 0x1c
    stfd f0, 0x38(r1)
    li r9, 0x1c
    lwz r5, 0x3c(r1)
    bl fn_800824EC
    lfs f0, 0x40(r30)
    addi r0, r19, 0x1dc
    lis r3, 0x8
    mr r7, r31
    fctiwz f0, f0
    extsh r4, r0
    addi r10, r3, 0x707
    li r3, 0x87
    li r6, 0x0
    li r8, 0x1c
    stfd f0, 0x30(r1)
    li r9, 0x1c
    lwz r5, 0x34(r1)
    bl fn_800824EC
    b lbl_801598C0
lbl_80159588:
    rlwinm. r0, r29, 0, 10, 10
    beq lbl_80159648
    stw r27, 0x8(r1)
    li r3, 0x7
    li r0, 0x0
    mr r10, r31
    stw r3, 0xc(r1)
    addi r4, r19, 0x1cc
    li r3, 0x87
    li r6, 0xf
    stw r0, 0x10(r1)
    li r7, 0x1c
    li r8, 0x64
    li r9, 0x64
    lfs f0, 0x40(r30)
    fctiwz f0, f0
    stfd f0, 0x40(r1)
    lwz r5, 0x44(r1)
    bl fn_800DD7F8
    lfs f0, 0x40(r30)
    addi r0, r19, 0x1e2
    lis r3, 0x8
    mr r7, r31
    fctiwz f0, f0
    extsh r4, r0
    addi r10, r3, 0x404
    li r3, 0x87
    li r6, 0x0
    li r8, 0x1c
    stfd f0, 0x38(r1)
    li r9, 0x1c
    lwz r5, 0x3c(r1)
    bl fn_800824EC
    lfs f0, 0x40(r30)
    addi r0, r19, 0x1fc
    lis r3, 0x8
    mr r7, r31
    fctiwz f0, f0
    extsh r4, r0
    addi r10, r3, 0x505
    li r3, 0x87
    li r6, 0x0
    li r8, 0x1c
    stfd f0, 0x30(r1)
    li r9, 0x1c
    lwz r5, 0x34(r1)
    bl fn_800824EC
    b lbl_801598C0
lbl_80159648:
    rlwinm. r0, r29, 0, 9, 9
    beq lbl_801596CC
    stw r27, 0x8(r1)
    li r3, 0x7
    li r0, 0x0
    mr r10, r31
    stw r3, 0xc(r1)
    addi r4, r19, 0x1f8
    li r3, 0x87
    li r6, 0xf
    stw r0, 0x10(r1)
    li r7, 0x1c
    li r8, 0x64
    li r9, 0x64
    lfs f0, 0x40(r30)
    fctiwz f0, f0
    stfd f0, 0x40(r1)
    lwz r5, 0x44(r1)
    bl fn_800DD7F8
    lfs f0, 0x40(r30)
    addi r0, r19, 0x20e
    mr r7, r31
    li r3, 0x87
    fctiwz f0, f0
    extsh r4, r0
    li r6, 0x0
    li r8, 0x1c
    li r9, 0x1c
    lis r10, 0x8
    stfd f0, 0x38(r1)
    lwz r5, 0x3c(r1)
    bl fn_800824EC
    b lbl_801598C0
lbl_801596CC:
    rlwinm. r0, r29, 0, 8, 8
    beq lbl_8015978C
    stw r27, 0x8(r1)
    li r3, 0x7
    li r0, 0x0
    mr r10, r31
    stw r3, 0xc(r1)
    addi r4, r19, 0x1cc
    li r3, 0x87
    li r6, 0xf
    stw r0, 0x10(r1)
    li r7, 0x1c
    li r8, 0x64
    li r9, 0x64
    lfs f0, 0x40(r30)
    fctiwz f0, f0
    stfd f0, 0x40(r1)
    lwz r5, 0x44(r1)
    bl fn_800DD7F8
    lfs f0, 0x40(r30)
    addi r0, r19, 0x1e2
    lis r3, 0x8
    mr r7, r31
    fctiwz f0, f0
    extsh r4, r0
    addi r10, r3, 0x404
    li r3, 0x87
    li r6, 0x0
    li r8, 0x1c
    stfd f0, 0x38(r1)
    li r9, 0x1c
    lwz r5, 0x3c(r1)
    bl fn_800824EC
    lfs f0, 0x40(r30)
    addi r0, r19, 0x1fc
    lis r3, 0x8
    mr r7, r31
    fctiwz f0, f0
    extsh r4, r0
    addi r10, r3, 0x505
    li r3, 0x87
    li r6, 0x0
    li r8, 0x1c
    stfd f0, 0x30(r1)
    li r9, 0x1c
    lwz r5, 0x34(r1)
    bl fn_800824EC
    b lbl_801598C0
lbl_8015978C:
    rlwinm. r0, r29, 0, 7, 7
    beq lbl_80159810
    stw r27, 0x8(r1)
    li r3, 0x7
    li r0, 0x0
    mr r10, r31
    stw r3, 0xc(r1)
    addi r4, r19, 0x1f8
    li r3, 0x87
    li r6, 0xf
    stw r0, 0x10(r1)
    li r7, 0x1c
    li r8, 0x64
    li r9, 0x64
    lfs f0, 0x40(r30)
    fctiwz f0, f0
    stfd f0, 0x40(r1)
    lwz r5, 0x44(r1)
    bl fn_800DD7F8
    lfs f0, 0x40(r30)
    addi r0, r19, 0x20e
    mr r7, r31
    li r3, 0x87
    fctiwz f0, f0
    extsh r4, r0
    li r6, 0x0
    li r8, 0x1c
    li r9, 0x1c
    lis r10, 0x8
    stfd f0, 0x38(r1)
    lwz r5, 0x3c(r1)
    bl fn_800824EC
    b lbl_801598C0
lbl_80159810:
    rlwinm. r0, r29, 0, 6, 6
    beq lbl_801598C0
    li r0, 0x800
    mr r8, r31
    stw r0, 0x8(r1)
    mr r9, r27
    addi r4, r19, 0x234
    li r3, 0x87
    lfs f0, 0x40(r30)
    li r6, 0xf
    li r7, 0x1c
    li r10, 0x7
    fctiwz f0, f0
    stfd f0, 0x40(r1)
    lwz r5, 0x44(r1)
    bl fn_800DD254
    lfs f0, 0x40(r30)
    addi r0, r19, 0x1cd
    lis r3, 0x8
    mr r7, r31
    fctiwz f0, f0
    extsh r4, r0
    addi r10, r3, 0x606
    li r3, 0x87
    li r6, 0x0
    li r8, 0x1c
    stfd f0, 0x38(r1)
    li r9, 0x1c
    lwz r5, 0x3c(r1)
    bl fn_800824EC
    lfs f0, 0x40(r30)
    addi r0, r19, 0x209
    lis r3, 0x8
    mr r7, r31
    fctiwz f0, f0
    extsh r4, r0
    addi r10, r3, 0x707
    li r3, 0x87
    li r6, 0x0
    li r8, 0x1c
    stfd f0, 0x30(r1)
    li r9, 0x1c
    lwz r5, 0x34(r1)
    bl fn_800824EC
lbl_801598C0:
    subi r0, r19, 0x1b
    li r4, 0x280
    extsh r3, r0
    li r5, 0x4a
    li r6, 0x1bc
    bl fn_800828E8
    cmplwi r22, 0x0
    bne lbl_80159A94
    addi r0, r28, 0x1
    cmplwi r0, 0xa
    bgt lbl_80159B68
    rlwinm. r0, r29, 0, 10, 10
    bne lbl_801598FC
    rlwinm. r0, r29, 0, 9, 9
    beq lbl_8015997C
lbl_801598FC:
    addi r0, r25, 0x6
    mr r7, r31
    extsh r5, r0
    li r3, 0x87
    li r4, 0x3d
    li r6, 0x0
    li r8, 0x2b
    li r9, 0x2a
    lis r10, 0xd
    bl fn_800824EC
    mr r5, r25
    mr r7, r31
    li r3, 0x87
    li r4, 0x5a
    li r6, 0x0
    li r8, 0x36
    li r9, 0x3a
    lis r10, 0xd
    bl fn_800824EC
    rlwinm r0, r28, 8, 16, 23
    clrlwi r4, r28, 24
    oris r0, r0, 0x9
    mr r5, r25
    mr r7, r31
    li r3, 0x87
    or r10, r0, r4
    li r4, 0x5a
    li r6, 0x0
    li r8, 0x36
    li r9, 0x3a
    bl fn_800824EC
    b lbl_80159B68
lbl_8015997C:
    rlwinm. r0, r29, 0, 8, 8
    bne lbl_80159994
    rlwinm. r0, r29, 0, 7, 7
    bne lbl_80159994
    rlwinm. r0, r29, 0, 6, 6
    beq lbl_80159A14
lbl_80159994:
    addi r0, r25, 0x6
    mr r7, r31
    extsh r5, r0
    li r3, 0x87
    li r4, 0x26
    li r6, 0x0
    li r8, 0x2b
    li r9, 0x2a
    lis r10, 0xd
    bl fn_800824EC
    mr r5, r25
    mr r7, r31
    li r3, 0x87
    li r4, 0x43
    li r6, 0x0
    li r8, 0x36
    li r9, 0x3a
    lis r10, 0xd
    bl fn_800824EC
    rlwinm r0, r28, 8, 16, 23
    clrlwi r4, r28, 24
    oris r0, r0, 0x9
    mr r5, r25
    mr r7, r31
    li r3, 0x87
    or r10, r0, r4
    li r4, 0x43
    li r6, 0x0
    li r8, 0x36
    li r9, 0x3a
    bl fn_800824EC
    b lbl_80159B68
lbl_80159A14:
    addi r0, r25, 0x6
    mr r7, r31
    extsh r5, r0
    li r3, 0x87
    li r4, 0x4c
    li r6, 0x0
    li r8, 0x2b
    li r9, 0x2a
    lis r10, 0xd
    bl fn_800824EC
    mr r5, r25
    mr r7, r31
    li r3, 0x87
    li r4, 0x69
    li r6, 0x0
    li r8, 0x36
    li r9, 0x3a
    lis r10, 0xd
    bl fn_800824EC
    rlwinm r0, r28, 8, 16, 23
    clrlwi r4, r28, 24
    oris r0, r0, 0x9
    mr r5, r25
    mr r7, r31
    li r3, 0x87
    or r10, r0, r4
    li r4, 0x69
    li r6, 0x0
    li r8, 0x36
    li r9, 0x3a
    bl fn_800824EC
    b lbl_80159B68
lbl_80159A94:
    lwz r3, lbl_8027742C(r13)
    lis r0, 0x4330
    addi r4, r25, 0x6
    stw r0, 0x40(r1)
    lfd f1, lbl_8027B4B0(r2)
    mr r7, r31
    stw r3, 0x44(r1)
    extsh r5, r4
    lfs f2, lbl_8027B488(r2)
    li r3, 0x87
    lfd f0, 0x40(r1)
    li r4, 0x4c
    li r8, 0x2b
    li r9, 0x2a
    fsubs f0, f0, f1
    lis r10, 0xd
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x38(r1)
    lwz r6, 0x3c(r1)
    bl fn_800824EC
    lwz r3, lbl_8027742C(r13)
    lis r0, 0x4330
    stw r0, 0x30(r1)
    mr r5, r25
    lfd f1, lbl_8027B4B0(r2)
    mr r7, r31
    stw r3, 0x34(r1)
    li r3, 0x87
    lfs f2, lbl_8027B488(r2)
    li r4, 0x69
    lfd f0, 0x30(r1)
    li r8, 0x36
    li r9, 0x3a
    lis r10, 0xd
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x28(r1)
    lwz r6, 0x2c(r1)
    bl fn_800824EC
    rlwinm r0, r28, 8, 16, 23
    clrlwi r4, r28, 24
    oris r0, r0, 0x9
    mr r5, r25
    mr r7, r31
    li r3, 0x87
    or r10, r0, r4
    li r4, 0x69
    li r6, 0x0
    li r8, 0x36
    li r9, 0x3a
    bl fn_800824EC
lbl_80159B68:
    li r3, 0x0
    li r4, 0x280
    li r5, 0x0
    li r6, 0x1e0
    bl fn_800828E8
    lmw r15, 0x4c(r1)
    lwz r0, 0x94(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}

asm void fn_80159B90() {
    nofralloc
    stwu r1, -0xb0(r1)
    mflr r0
    stw r0, 0xb4(r1)
    stfd f31, 0xa0(r1)
    psq_st f31, 0xa8(r1), 0, 0
    stfd f30, 0x90(r1)
    psq_st f30, 0x98(r1), 0, 0
    stfd f29, 0x80(r1)
    psq_st f29, 0x88(r1), 0, 0
    stfd f28, 0x70(r1)
    psq_st f28, 0x78(r1), 0, 0
    stfd f27, 0x60(r1)
    psq_st f27, 0x68(r1), 0, 0
    stfd f26, 0x50(r1)
    psq_st f26, 0x58(r1), 0, 0
    stfd f25, 0x40(r1)
    psq_st f25, 0x48(r1), 0, 0
    stmw r27, 0x2c(r1)
    lfs f1, 0x3c(r3)
    lfs f0, 0x40(r3)
    fctiwz f4, f1
    lfs f2, lbl_80277428(r13)
    lfs f1, lbl_8027B4B8(r2)
    fctiwz f3, f0
    lfs f0, lbl_8027B4C0(r2)
    fadds f1, f2, f1
    stfd f4, 0x8(r1)
    stfd f3, 0x10(r1)
    fcmpo cr0, f0, f1
    lwz r30, 0xc(r1)
    stfs f1, lbl_80277428(r13)
    lwz r29, 0x14(r1)
    cror eq, lt, eq
    bne lbl_80159C20
    lfs f0, lbl_8027B4BC(r2)
    stfs f0, lbl_80277428(r13)
lbl_80159C20:
    lfs f28, lbl_8027B4C4(r2)
    li r27, 0x0
    lfs f29, lbl_8027B488(r2)
    lis r31, 0x4330
    lfs f30, lbl_8027B480(r2)
    lfd f31, lbl_8027B498(r2)
lbl_80159C38:
    xoris r0, r27, 0x8000
    stw r31, 0x10(r1)
    lfs f0, lbl_80277428(r13)
    li r3, 0x86
    stw r0, 0x14(r1)
    li r4, -0x1
    lwz r6, lbl_8027703C(r13)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f31
    fmuls f25, f30, f1
    fadds f0, f25, f0
    fmuls f0, f29, f0
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r5, 0xc(r1)
    addi r0, r5, 0x2
    srawi r5, r0, 2
    addi r0, r5, 0x1000
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f26, r6, r5
    lfsx f27, r6, r0
    fsubs f0, f26, f27
    fmuls f0, f28, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r0, 0x1c(r1)
    subf r28, r0, r30
    bl init_tpl2
    li r3, 0x2
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    fadds f0, f26, f27
    extsh r3, r28
    fmuls f0, f28, f0
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r0, 0x24(r1)
    subf r0, r0, r29
    extsh r4, r0
    bl fn_80084BB4
    lfs f0, lbl_80277428(r13)
    fadds f0, f25, f0
    fsubs f0, f0, f30
    fneg f1, f0
    bl fn_80084A7C
    li r3, 0x0
    bl fn_80084B8C
    li r3, -0x4e
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    li r3, 0x5000
    bl fn_80084C0C
    addi r27, r27, 0x1
    cmpwi r27, 0x4
    blt lbl_80159C38
    bl fn_800849C0
    psq_l f31, 0xa8(r1), 0, 0
    lfd f31, 0xa0(r1)
    psq_l f30, 0x98(r1), 0, 0
    lfd f30, 0x90(r1)
    psq_l f29, 0x88(r1), 0, 0
    lfd f29, 0x80(r1)
    psq_l f28, 0x78(r1), 0, 0
    lfd f28, 0x70(r1)
    psq_l f27, 0x68(r1), 0, 0
    lfd f27, 0x60(r1)
    psq_l f26, 0x58(r1), 0, 0
    lfd f26, 0x50(r1)
    psq_l f25, 0x48(r1), 0, 0
    lfd f25, 0x40(r1)
    lmw r27, 0x2c(r1)
    lwz r0, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void fn_80159D70() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lfs f0, lbl_8027B490(r2)
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    lfs f1, lbl_80277424(r13)
    lwz r0, 0xc0(r3)
    fcmpo cr0, f1, f0
    stw r0, 0x8(r1)
    cror eq, lt, eq
    bne lbl_80159DAC
    lfs f0, lbl_8027B4C8(r2)
    fadds f0, f1, f0
    stfs f0, lbl_80277424(r13)
    b lbl_80159DCC
lbl_80159DAC:
    lwz r4, 0xa0(r3)
    lwz r0, 0x0(r4)
    cmpwi r0, 0x1
    bne lbl_80159DCC
    li r0, 0x2
    lfs f0, lbl_8027B4CC(r2)
    stw r0, 0x0(r4)
    stfs f0, lbl_80277424(r13)
lbl_80159DCC:
    lwz r4, 0xa0(r3)
    lwz r0, 0x0(r4)
    cmpwi r0, 0x0
    bne lbl_80159DEC
    li r0, 0x1
    lfs f0, lbl_8027B4BC(r2)
    stw r0, 0x0(r4)
    stfs f0, lbl_80277424(r13)
lbl_80159DEC:
    lwz r3, 0xa0(r3)
    lwz r0, 0x0(r3)
    cmpwi r0, 0x2
    beq lbl_80159EC4
    bge lbl_80159F98
    cmpwi r0, 0x1
    bge lbl_80159E0C
    b lbl_80159F98
lbl_80159E0C:
    lfs f1, lbl_8027B490(r2)
    lis r3, lbl_80243C20@ha
    lfs f0, lbl_80277424(r13)
    addi r3, r3, lbl_80243C20@l
    li r4, 0x0
    fsubs f1, f1, f0
    bl fn_8015BA1C
    lfs f1, lbl_8027B490(r2)
    li r3, 0x82
    lfs f0, lbl_80277424(r13)
    li r4, 0x0
    lfs f2, lbl_8027B4D0(r2)
    fsubs f0, f1, f0
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r31, 0x14(r1)
    bl init_tpl
    li r3, 0xb
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    extsh r3, r31
    li r4, 0x35
    bl fn_80084BB4
    lfs f1, lbl_8027B4D0(r2)
    li r4, 0x72
    lfs f0, lbl_80277424(r13)
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r0, 0x1c(r1)
    extsh r3, r0
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    lwz r3, 0x8(r1)
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    lis r3, lbl_80243C20@ha
    addi r3, r3, lbl_80243C20@l
    bl fn_800849CC
    li r3, 0x1026
    bl fn_80084C0C
    b lbl_80159F98
lbl_80159EC4:
    li r3, 0x82
    li r4, 0x0
    bl init_tpl
    li r3, 0xb
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    li r3, 0x0
    li r4, 0x35
    bl fn_80084BB4
    li r3, 0x0
    bl fn_80084B8C
    lwz r3, 0x8(r1)
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    li r3, 0x1026
    bl fn_80084C0C
    lis r3, lbl_80243C20@ha
    lfs f1, lbl_80277424(r13)
    addi r3, r3, lbl_80243C20@l
    li r4, 0x1
    bl fn_8015BA1C
    li r3, 0x82
    li r4, 0x0
    bl init_tpl
    li r3, 0xb
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    li r3, 0x0
    li r4, 0x1ab
    bl fn_80084BB4
    lfs f1, lbl_8027B4D0(r2)
    li r4, -0x72
    lfs f0, lbl_80277424(r13)
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r0, 0x1c(r1)
    extsh r3, r0
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    lwz r3, 0x8(r1)
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    lis r3, lbl_80243C20@ha
    addi r3, r3, lbl_80243C20@l
    bl fn_800849CC
    li r3, 0x1026
    bl fn_80084C0C
lbl_80159F98:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_80159FAC() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stmw r24, 0x20(r1)
    mr r27, r3
    lwz r3, 0xa0(r3)
    lwz r0, 0x0(r3)
    cmpwi r0, 0x0
    bne lbl_80159FF8
    lfs f0, lbl_8027B4BC(r2)
    lis r3, lbl_80243C40@ha
    li r0, 0x1
    li r4, 0x0
    stfs f0, lbl_80277420(r13)
    addi r3, r3, lbl_80243C40@l
    lwz r5, 0xa0(r27)
    stw r0, 0x0(r5)
    lfs f1, lbl_80277420(r13)
    bl fn_8015BA1C
lbl_80159FF8:
    lfs f1, 0x3c(r27)
    lis r3, lbl_80214724@ha
    lfs f0, lbl_8027B4A4(r2)
    addi r4, r3, lbl_80214724@l
    lwz r5, 0xa0(r27)
    fsubs f2, f1, f0
    lfs f1, 0x40(r27)
    lfs f0, lbl_8027B4D4(r2)
    lwz r29, 0xc(r5)
    fsubs f0, f1, f0
    lwz r0, 0x0(r5)
    mulli r6, r29, 0xc
    fctiwz f1, f2
    cmpwi r0, 0x2
    lwz r28, 0x8(r5)
    add r3, r4, r6
    fctiwz f0, f0
    stfd f1, 0x8(r1)
    lwzx r26, r4, r6
    stfd f0, 0x10(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x14(r1)
    lwz r25, 0x4(r3)
    lwz r24, 0x8(r3)
    bne lbl_8015A0AC
    lfs f1, lbl_80277420(r13)
    lfs f0, lbl_8027B490(r2)
    fcmpo cr0, f1, f0
    bge lbl_8015A07C
    lfs f0, lbl_8027B4D8(r2)
    fadds f0, f0, f1
    stfs f0, lbl_80277420(r13)
    b lbl_8015A090
lbl_8015A07C:
    fcmpo cr0, f0, f1
    bge lbl_8015A090
    li r0, 0x3
    stw r0, 0x0(r5)
    stfs f0, lbl_80277420(r13)
lbl_8015A090:
    lfs f1, lbl_8027B490(r2)
    lis r3, lbl_80243C40@ha
    lfs f0, lbl_80277420(r13)
    addi r3, r3, lbl_80243C40@l
    li r4, 0x5
    fsubs f1, f1, f0
    bl fn_8015BA1C
lbl_8015A0AC:
    li r3, 0x89
    li r4, 0x3
    bl init_tpl
    li r3, 0x1
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    addi r3, r31, 0x262
    addi r0, r30, 0x97
    extsh r3, r3
    extsh r4, r0
    bl fn_80084BB4
    lfs f2, lbl_8027B4DC(r2)
    li r4, 0x0
    lfs f1, lbl_80277420(r13)
    lfs f0, lbl_8027B490(r2)
    fnmadds f0, f2, f1, f0
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r3, 0x14(r1)
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    slwi r3, r24, 8
    slwi r0, r25, 16
    ori r3, r3, 0xff
    slwi r4, r26, 24
    or r0, r3, r0
    or r3, r4, r0
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    lis r3, lbl_80243C40@ha
    addi r3, r3, lbl_80243C40@l
    bl fn_800849CC
    li r3, 0x1000
    bl fn_80084C0C
    li r3, 0x89
    li r4, 0x3
    bl init_tpl
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    addi r3, r31, 0x262
    addi r0, r30, 0x97
    extsh r3, r3
    extsh r4, r0
    bl fn_80084BB4
    lfs f2, lbl_8027B4DC(r2)
    li r4, 0x0
    lfs f1, lbl_80277420(r13)
    lfs f0, lbl_8027B490(r2)
    fnmadds f0, f2, f1, f0
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r3, 0xc(r1)
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    li r3, -0x1
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    lis r3, lbl_80243C40@ha
    addi r3, r3, lbl_80243C40@l
    bl fn_800849CC
    li r3, 0x1000
    bl fn_80084C0C
    lwz r3, 0xa0(r27)
    lwz r0, 0x0(r3)
    cmpwi r0, 0x3
    bne lbl_8015A274
    li r3, 0x89
    li r4, 0x3
    bl init_tpl2
    clrlwi r4, r29, 24
    li r3, 0x3
    mr r5, r4
    bl fn_80084C84
    addi r3, r31, 0xd5
    addi r0, r30, 0xa9
    extsh r3, r3
    extsh r4, r0
    bl fn_80084BB4
    li r3, 0x0
    bl fn_80084B8C
    li r3, -0x1
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    li r3, 0x1000
    bl fn_80084C0C
    li r3, 0x89
    li r4, 0x3
    bl init_tpl2
    addi r0, r28, 0x8
    li r4, 0x0
    clrlwi r3, r0, 24
    li r5, 0x0
    bl fn_80084C84
    addi r3, r31, 0x171
    addi r0, r30, 0xab
    extsh r3, r3
    extsh r4, r0
    bl fn_80084BB4
    li r3, 0x0
    bl fn_80084B8C
    li r3, -0x1
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    li r3, 0x1000
    bl fn_80084C0C
lbl_8015A274:
    li r3, 0x89
    li r4, 0x3
    bl init_tpl2
    clrlwi r4, r29, 24
    li r3, 0x2
    mr r5, r4
    bl fn_80084C84
    addi r0, r31, 0x46
    lis r3, 0x4330
    xoris r4, r0, 0x8000
    addi r0, r30, 0xe5
    stw r4, 0x14(r1)
    extsh r4, r0
    lfs f3, lbl_8027B490(r2)
    stw r3, 0x10(r1)
    lfs f2, lbl_80277420(r13)
    lfd f1, lbl_8027B498(r2)
    lfd f0, 0x10(r1)
    fsubs f2, f3, f2
    lfs f3, lbl_8027B4DC(r2)
    fsubs f0, f0, f1
    fmadds f0, f3, f2, f0
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r3, 0xc(r1)
    bl fn_80084BB4
    li r3, 0x0
    bl fn_80084B8C
    li r3, -0x1
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    li r3, 0x1000
    bl fn_80084C0C
    bl fn_800849C0
    lmw r24, 0x20(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8015A314() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    lis r4, lbl_80213C50@ha
    stw r0, 0x44(r1)
    addi r4, r4, lbl_80213C50@l
    stmw r21, 0x14(r1)
    li r23, 0x0
    li r22, 0x0
    li r21, 0x0
    lwz r5, 0xa0(r3)
    lis r3, lbl_802231E8@ha
    addi r31, r3, lbl_802231E8@l
    lwz r0, 0x1c(r5)
    lwz r24, 0x18(r5)
    cmpwi r0, 0x0
    beq lbl_8015A560
    lwz r0, 0x10(r5)
    cmpwi r0, 0x2
    beq lbl_8015A3AC
    bge lbl_8015A374
    cmpwi r0, 0x0
    beq lbl_8015A380
    bge lbl_8015A398
    b lbl_8015A3D4
lbl_8015A374:
    cmpwi r0, 0x4
    bge lbl_8015A3D4
    b lbl_8015A3C4
lbl_8015A380:
    slwi r0, r24, 2
    addi r23, r4, 0x534
    add r23, r23, r0
    li r22, 0x1
    li r21, 0x8e
    b lbl_8015A3D4
lbl_8015A398:
    slwi r0, r24, 2
    addi r23, r4, 0x790
    add r23, r23, r0
    li r21, 0x94
    b lbl_8015A3D4
lbl_8015A3AC:
    slwi r0, r24, 2
    addi r23, r4, 0xa08
    add r23, r23, r0
    li r22, 0x1
    li r21, 0x14
    b lbl_8015A3D4
lbl_8015A3C4:
    slwi r0, r24, 2
    addi r23, r4, 0xa7c
    add r23, r23, r0
    li r21, 0xc
lbl_8015A3D4:
    li r25, 0x0
    li r28, 0x75
    li r27, 0x76
lbl_8015A3E0:
    li r26, 0x0
    li r30, 0xb8
    li r29, 0x11a
lbl_8015A3EC:
    cmpw r24, r21
    bne lbl_8015A40C
    cmpwi r25, 0x4
    bne lbl_8015A40C
    cmpwi r26, 0x1
    bne lbl_8015A40C
    cmpwi r22, 0x1
    beq lbl_8015A548
lbl_8015A40C:
    li r3, 0x84
    li r4, 0x3
    bl init_tpl2
    li r3, 0xa
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    extsh r3, r30
    extsh r4, r28
    bl fn_80084BB4
    li r3, 0x0
    bl fn_80084B8C
    li r3, -0x1
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    li r3, 0x1000
    bl fn_80084C0C
    lwz r5, 0x0(r23)
    li r4, 0x1
    srawi r3, r5, 5
    slwi r0, r5, 27
    addze r6, r3
    srwi r3, r5, 31
    slwi r5, r6, 2
    subf r0, r3, r0
    add r6, r31, r5
    rotlwi r0, r0, 5
    lwz r5, 0x40(r6)
    add r0, r0, r3
    slw r3, r4, r0
    and. r0, r5, r3
    beq lbl_8015A4DC
    li r3, 0x84
    li r4, 0x3
    bl init_tpl2
    li r3, 0x5
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    extsh r3, r29
    extsh r4, r27
    bl fn_80084BB4
    li r3, 0x0
    bl fn_80084B8C
    li r3, -0x1
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    li r3, 0x1000
    bl fn_80084C0C
    b lbl_8015A530
lbl_8015A4DC:
    lwz r0, 0xd0(r6)
    and. r0, r0, r3
    beq lbl_8015A530
    li r3, 0x84
    li r4, 0x3
    bl init_tpl2
    li r3, 0x5
    li r4, 0x1
    li r5, 0x1
    bl fn_80084C84
    extsh r3, r29
    extsh r4, r27
    bl fn_80084BB4
    li r3, 0x0
    bl fn_80084B8C
    li r3, -0x1
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    li r3, 0x1000
    bl fn_80084C0C
lbl_8015A530:
    addi r26, r26, 0x1
    addi r30, r30, 0xf6
    cmpwi r26, 0x2
    addi r29, r29, 0xf6
    addi r23, r23, 0x4
    blt lbl_8015A3EC
lbl_8015A548:
    addi r25, r25, 0x1
    addi r27, r27, 0x2c
    cmpwi r25, 0x5
    addi r28, r28, 0x2c
    blt lbl_8015A3E0
    bl fn_800849C0
lbl_8015A560:
    lmw r21, 0x14(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8015A574() {
    nofralloc
    stwu r1, -0x130(r1)
    mflr r0
    stw r0, 0x134(r1)
    stfd f31, 0x120(r1)
    psq_st f31, 0x128(r1), 0, 0
    stfd f30, 0x110(r1)
    psq_st f30, 0x118(r1), 0, 0
    stfd f29, 0x100(r1)
    psq_st f29, 0x108(r1), 0, 0
    stfd f28, 0xf0(r1)
    psq_st f28, 0xf8(r1), 0, 0
    stfd f27, 0xe0(r1)
    psq_st f27, 0xe8(r1), 0, 0
    stfd f26, 0xd0(r1)
    psq_st f26, 0xd8(r1), 0, 0
    stmw r14, 0x88(r1)
    mr r15, r3
    lis r3, lbl_80213C50@ha
    lwz r4, 0xa0(r15)
    addi r31, r3, lbl_80213C50@l
    lwz r19, 0xec(r15)
    lis r3, lbl_80205254@ha
    lwz r16, 0x10(r4)
    addi r9, r3, lbl_80205254@l
    lwz r5, 0x14(r4)
    slwi r27, r19, 2
    lwz r4, 0x18(r4)
    addi r3, r31, 0x504
    li r0, 0x0
    lwz r8, 0x0(r9)
    stwx r4, r3, r27
    li r18, 0x0
    lwz r7, 0x4(r9)
    li r20, 0x0
    stw r0, 0x64(r1)
    li r0, 0x0
    lwz r6, 0x8(r9)
    lwz r4, 0xc(r9)
    lwz r3, lbl_80277434(r13)
    lwz r10, 0xa0(r15)
    stw r0, 0x60(r1)
    add r14, r5, r3
    lwz r0, 0x4(r10)
    subi r14, r14, 0x4
    stw r8, 0x8(r1)
    cmpwi r0, 0x0
    stw r7, 0xc(r1)
    stw r6, 0x10(r1)
    stw r4, 0x14(r1)
    beq lbl_8015AE3C
    lwz r0, 0x8(r10)
    cmpwi r0, 0x1
    bne lbl_8015A67C
    li r7, 0x0
    lfs f0, lbl_8027B4BC(r2)
    stw r7, 0x8(r10)
    addi r6, r31, 0x1dc
    addi r4, r31, 0x514
    addi r3, r31, 0x524
    addi r5, r31, 0x1cc
    li r0, 0x1
    stfsx f0, r6, r27
    stwx r0, r5, r27
    stwx r7, r4, r27
    stwx r7, r3, r27
    b lbl_8015A76C
lbl_8015A67C:
    cmpwi r0, 0x2
    bne lbl_8015A708
    addi r3, r31, 0x1dc
    lfs f0, lbl_8027B4C0(r2)
    lfsx f2, r3, r27
    fcmpo cr0, f2, f0
    bge lbl_8015A6A4
    fadds f0, f2, f0
    stfsx f0, r3, r27
    b lbl_8015A6F4
lbl_8015A6A4:
    lfs f1, lbl_8027B4E0(r2)
    fcmpu cr0, f1, f2
    bne lbl_8015A6D8
    addi r4, r31, 0x524
    lwzx r3, r4, r27
    cmpwi r3, 0x14
    beq lbl_8015A6CC
    addi r0, r3, 0x1
    stwx r0, r4, r27
    b lbl_8015A6F4
lbl_8015A6CC:
    li r0, 0x3
    stw r0, 0x8(r10)
    b lbl_8015A6F4
lbl_8015A6D8:
    lfs f0, lbl_8027B4E4(r2)
    fadds f0, f2, f0
    stfsx f0, r3, r27
    lfsx f0, r3, r27
    fcmpo cr0, f1, f0
    bge lbl_8015A6F4
    stfsx f1, r3, r27
lbl_8015A6F4:
    addi r3, r31, 0x524
    lwzx r0, r3, r27
    subfic r0, r0, 0x14
    stw r0, 0x64(r1)
    b lbl_8015A76C
lbl_8015A708:
    cmpwi r0, 0x3
    bne lbl_8015A728
    lfs f0, lbl_8027B4BC(r2)
    addi r3, r31, 0x1dc
    li r0, 0x0
    stw r0, 0x64(r1)
    stfsx f0, r3, r27
    b lbl_8015A76C
lbl_8015A728:
    addi r4, r31, 0x1dc
    addi r3, r31, 0x514
    lfsx f1, r4, r27
    lfs f0, lbl_8027B490(r2)
    lwzx r0, r3, r27
    fadds f0, f1, f0
    lfs f1, lbl_8027B4E8(r2)
    srawi r0, r0, 2
    addze r0, r0
    stfsx f0, r4, r27
    lfsx f0, r4, r27
    stw r0, 0x64(r1)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_8015A76C
    lfs f0, lbl_8027B4BC(r2)
    stfsx f0, r4, r27
lbl_8015A76C:
    cmpwi r19, 0x2
    beq lbl_8015A7BC
    bge lbl_8015A788
    cmpwi r19, 0x0
    beq lbl_8015A794
    bge lbl_8015A7A8
    b lbl_8015A7E0
lbl_8015A788:
    cmpwi r19, 0x4
    bge lbl_8015A7E0
    b lbl_8015A7D0
lbl_8015A794:
    li r0, 0x0
    li r18, 0x0
    stw r0, 0x60(r1)
    li r20, 0x1
    b lbl_8015A7E0
lbl_8015A7A8:
    li r0, 0x1
    li r18, 0x0
    stw r0, 0x60(r1)
    li r20, -0x1
    b lbl_8015A7E0
lbl_8015A7BC:
    li r0, 0x0
    li r18, 0x5
    stw r0, 0x60(r1)
    li r20, 0x1
    b lbl_8015A7E0
lbl_8015A7D0:
    li r0, 0x1
    li r18, 0x5
    stw r0, 0x60(r1)
    li r20, -0x1
lbl_8015A7E0:
    cmpwi r19, 0x0
    bne lbl_8015A800
    li r3, 0x0
    li r4, 0x140
    li r5, 0x0
    li r6, 0xf0
    bl fn_800828E8
    b lbl_8015A85C
lbl_8015A800:
    cmpwi r19, 0x1
    bne lbl_8015A820
    li r3, 0x140
    li r4, 0x280
    li r5, 0x0
    li r6, 0xf0
    bl fn_800828E8
    b lbl_8015A85C
lbl_8015A820:
    cmpwi r19, 0x2
    bne lbl_8015A840
    li r3, 0x0
    li r4, 0x140
    li r5, 0xf0
    li r6, 0x1e0
    bl fn_800828E8
    b lbl_8015A85C
lbl_8015A840:
    cmpwi r19, 0x3
    bne lbl_8015A85C
    li r3, 0x140
    li r4, 0x280
    li r5, 0xf0
    li r6, 0x1e0
    bl fn_800828E8
lbl_8015A85C:
    cmpwi r18, 0x5
    bne lbl_8015A868
    subi r14, r14, 0x3
lbl_8015A868:
    cmpwi r16, 0x0
    ble lbl_8015A87C
    li r17, -0x1
    li r5, 0x0
    b lbl_8015A884
lbl_8015A87C:
    li r17, 0x1
    li r5, 0x1
lbl_8015A884:
    addi r26, r31, 0x514
    addi r4, r31, 0x1cc
    lwzx r0, r26, r27
    lwzx r3, r4, r27
    add r0, r0, r3
    stwx r0, r26, r27
    lwzx r0, r26, r27
    cmpwi r0, 0x3c
    blt lbl_8015A8BC
    mulli r3, r3, -0x1
    li r0, 0x3c
    stwx r0, r26, r27
    stwx r3, r4, r27
    b lbl_8015A8D4
lbl_8015A8BC:
    cmpwi r0, 0x0
    bgt lbl_8015A8D4
    mulli r3, r3, -0x1
    li r0, 0x0
    stwx r0, r26, r27
    stwx r3, r4, r27
lbl_8015A8D4:
    mulli r0, r19, 0xc
    addi r25, r31, 0xac
    add r18, r18, r5
    lfs f31, lbl_8027B4EC(r2)
    rlwinm r4, r19, 8, 16, 23
    lfd f30, lbl_8027B498(r2)
    add r25, r25, r0
    clrlwi r6, r19, 24
    mulli r0, r20, 0x5a
    lis r3, lbl_80243C60@ha
    slwi r5, r18, 3
    lfs f29, lbl_8027B480(r2)
    addi r30, r31, 0xdc
    lfs f28, lbl_8027B4F0(r2)
    stw r0, 0x74(r1)
    oris r0, r4, 0x7
    or r0, r0, r6
    addi r29, r31, 0x13c
    stw r0, 0x78(r1)
    addi r0, r25, 0x4
    lfs f27, lbl_8027B488(r2)
    add r30, r30, r5
    stw r0, 0x70(r1)
    addi r0, r25, 0x8
    add r29, r29, r5
    addi r28, r31, 0x504
    stw r0, 0x6c(r1)
    addi r0, r18, 0x6
    stw r0, 0x68(r1)
    addi r0, r3, lbl_80243C60@l
    stw r0, 0x7c(r1)
    addi r0, r31, 0x288
    stw r0, 0x80(r1)
    xoris r0, r20, 0x8000
    stw r0, 0x84(r1)
    b lbl_8015AC80
lbl_8015A964:
    lwz r0, 0x60(r1)
    cmpwi r0, 0x0
    bne lbl_8015A9C4
    subf r0, r17, r18
    lwz r3, 0xa0(r15)
    slwi r0, r0, 3
    addi r5, r31, 0xdc
    add r5, r5, r0
    lwz r6, 0x0(r30)
    lwz r4, 0x0(r5)
    lwz r7, 0x4(r30)
    lwz r0, 0x4(r5)
    subf r4, r6, r4
    mullw r4, r16, r4
    lwz r3, 0xc(r3)
    subf r0, r7, r0
    mullw r0, r16, r0
    divw r4, r4, r3
    divw r0, r0, r3
    mullw r3, r4, r17
    mullw r0, r0, r17
    subf r21, r3, r6
    subf r20, r0, r7
    b lbl_8015AA14
lbl_8015A9C4:
    subf r0, r17, r18
    lwz r3, 0xa0(r15)
    slwi r0, r0, 3
    addi r5, r31, 0x13c
    add r5, r5, r0
    lwz r6, 0x0(r29)
    lwz r4, 0x0(r5)
    lwz r7, 0x4(r29)
    lwz r0, 0x4(r5)
    subf r4, r6, r4
    mullw r4, r16, r4
    lwz r3, 0xc(r3)
    subf r0, r7, r0
    mullw r0, r16, r0
    divw r4, r4, r3
    divw r0, r0, r3
    mullw r3, r4, r17
    mullw r0, r0, r17
    subf r21, r3, r6
    subf r20, r0, r7
lbl_8015AA14:
    extsh r4, r21
    extsh r5, r20
    li r3, 0x86
    li r6, 0x0
    li r7, -0x1
    li r8, 0x42
    li r9, 0x42
    lis r10, 0x8
    bl fn_800824EC
    lwz r4, lbl_80277434(r13)
    add r5, r14, r18
    lwz r0, 0x504(r31)
    divw r3, r5, r4
    mullw r3, r3, r4
    subf r3, r3, r5
    slwi r4, r3, 2
    lwz r3, 0x7c(r1)
    lwzx r4, r3, r4
    cmpw r0, r4
    beq lbl_8015AA88
    lwz r0, 0x4(r28)
    cmpw r0, r4
    beq lbl_8015AA88
    lwz r0, 0x8(r28)
    cmpw r0, r4
    beq lbl_8015AA88
    lwz r0, 0xc(r28)
    cmpw r0, r4
    bne lbl_8015AA90
lbl_8015AA88:
    li r3, 0x1
    b lbl_8015AA94
lbl_8015AA90:
    li r3, 0x0
lbl_8015AA94:
    xoris r0, r18, 0x8000
    cmpwi r3, 0x0
    stw r0, 0x1c(r1)
    lis r0, 0x4330
    lwz r3, 0x80(r1)
    slwi r4, r4, 2
    stw r0, 0x18(r1)
    lwz r0, 0x84(r1)
    lfd f0, 0x18(r1)
    stw r0, 0x24(r1)
    lis r0, 0x4330
    fsubs f0, f0, f30
    lwzx r3, r3, r4
    stw r0, 0x20(r1)
    fmadds f1, f31, f0, f29
    lfd f0, 0x20(r1)
    fsubs f0, f0, f30
    fsubs f1, f1, f28
    fmuls f26, f1, f0
    bne lbl_8015AB24
    slwi r0, r3, 2
    addi r3, r31, 0x1ec
    lwzx r6, r3, r0
    extsh r4, r21
    extsh r5, r20
    li r3, 0x86
    rlwinm r0, r6, 8, 16, 23
    clrlwi r7, r6, 24
    oris r0, r0, 0xa
    li r6, 0x0
    or r10, r0, r7
    li r7, -0x1
    li r8, 0x42
    li r9, 0x42
    bl fn_800824EC
    b lbl_8015AB64
lbl_8015AB24:
    slwi r0, r3, 2
    addi r3, r31, 0x1ec
    lwzx r3, r3, r0
    lis r6, 0x6767
    extsh r4, r21
    extsh r5, r20
    rlwinm r0, r3, 8, 16, 23
    clrlwi r3, r3, 24
    oris r0, r0, 0xa
    addi r7, r6, 0x67ff
    or r10, r0, r3
    li r3, 0x86
    li r6, 0x0
    li r8, 0x42
    li r9, 0x42
    bl fn_800824EC
lbl_8015AB64:
    fmuls f0, f27, f26
    lwz r0, 0x74(r1)
    lwz r10, 0x78(r1)
    extsh r4, r21
    extsh r5, r20
    extsh r8, r0
    fctiwz f0, f0
    li r3, 0x86
    li r7, -0x1
    li r9, 0x5a
    stfd f0, 0x20(r1)
    lwz r6, 0x24(r1)
    bl fn_800824EC
    cmpwi r18, 0x4
    beq lbl_8015ABA8
    cmpwi r18, 0x7
    bne lbl_8015AC74
lbl_8015ABA8:
    lis r3, 0x8889
    lwz r4, 0x0(r25)
    lwzx r7, r26, r27
    subi r0, r3, 0x7777
    lwz r3, 0x70(r1)
    mullw r8, r4, r7
    lwz r4, 0x6c(r1)
    lwz r6, 0x0(r3)
    li r3, 0x86
    lwz r5, 0x0(r4)
    li r4, 0x5
    mulhw r9, r0, r8
    add r8, r9, r8
    srawi r8, r8, 5
    mullw r6, r6, r7
    srwi r9, r8, 31
    add r24, r8, r9
    mullw r5, r5, r7
    mulhw r7, r0, r6
    mulhw r0, r0, r5
    add r6, r7, r6
    srawi r6, r6, 5
    add r0, r0, r5
    srwi r7, r6, 31
    srawi r0, r0, 5
    srwi r5, r0, 31
    add r23, r6, r7
    add r22, r0, r5
    bl init_tpl2
    li r3, 0x6
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    extsh r3, r21
    extsh r4, r20
    bl fn_80084BB4
    fmr f1, f26
    bl fn_80084A7C
    li r3, 0x0
    bl fn_80084B8C
    slwi r3, r22, 8
    slwi r0, r23, 16
    ori r3, r3, 0xe5
    slwi r4, r24, 24
    or r0, r3, r0
    or r3, r4, r0
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    li r3, 0x1026
    bl fn_80084C0C
lbl_8015AC74:
    addi r30, r30, 0x8
    addi r29, r29, 0x8
    addi r18, r18, 0x1
lbl_8015AC80:
    lwz r0, 0x68(r1)
    cmpw r18, r0
    blt lbl_8015A964
    lwz r0, 0x64(r1)
    lis r14, 0x4330
    li r20, 0x0
    stw r14, 0x20(r1)
    xoris r0, r0, 0x8000
    lfd f29, lbl_8027B498(r2)
    stw r0, 0x24(r1)
    slwi r0, r19, 3
    addi r19, r31, 0x1ac
    lfs f1, lbl_8027B4F4(r2)
    lfd f0, 0x20(r1)
    add r19, r19, r0
    lfs f30, lbl_8027B488(r2)
    mr r15, r20
    fsubs f0, f0, f29
    lfs f31, lbl_8027B4F8(r2)
    lfs f27, lbl_8027B480(r2)
    addi r16, r1, 0x8
    addi r17, r31, 0x1dc
    addi r18, r19, 0x4
    fadds f28, f1, f0
lbl_8015ACE0:
    xoris r0, r15, 0x8000
    stw r14, 0x20(r1)
    lfsx f1, r17, r27
    li r3, 0x86
    stw r0, 0x24(r1)
    li r4, 0x5
    lfsx f0, r16, r27
    lfd f2, 0x20(r1)
    fmadds f0, f1, f31, f0
    stw r14, 0x28(r1)
    fsubs f1, f2, f29
    fadds f0, f1, f0
    fmuls f0, f30, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r0, 0x1c(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f26, f0, f29
    bl init_tpl2
    li r3, 0xb
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    fctiwz f0, f26
    lwz r3, 0x0(r19)
    lwz r0, 0x0(r18)
    xoris r3, r3, 0x8000
    stw r14, 0x38(r1)
    xoris r0, r0, 0x8000
    stfd f0, 0x30(r1)
    lwz r5, lbl_8027703C(r13)
    stw r3, 0x3c(r1)
    lwz r4, 0x34(r1)
    lfd f0, 0x38(r1)
    addi r3, r4, 0x2
    stw r0, 0x4c(r1)
    srawi r4, r3, 2
    fsubs f1, f0, f29
    addi r3, r4, 0x1000
    stw r14, 0x48(r1)
    rlwinm r4, r4, 2, 16, 29
    lfd f0, 0x48(r1)
    rlwinm r0, r3, 2, 16, 29
    lfsx f2, r5, r4
    fsubs f0, f0, f29
    fmadds f2, f28, f2, f1
    lfsx f1, r5, r0
    fmadds f0, f28, f1, f0
    fctiwz f2, f2
    fctiwz f0, f0
    stfd f2, 0x40(r1)
    stfd f0, 0x50(r1)
    lwz r3, 0x44(r1)
    lwz r4, 0x54(r1)
    bl fn_80084BB4
    xoris r0, r15, 0x8000
    stw r14, 0x58(r1)
    lfsx f1, r17, r27
    stw r0, 0x5c(r1)
    lfsx f2, r16, r27
    lfd f0, 0x58(r1)
    fsubs f0, f0, f29
    fmadds f0, f1, f31, f0
    fadds f0, f2, f0
    fadds f0, f27, f0
    fneg f1, f0
    bl fn_80084A7C
    li r3, 0x0
    bl fn_80084B8C
    li r3, -0x1
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    li r3, 0x1000
    bl fn_80084C0C
    addi r20, r20, 0x1
    addi r15, r15, 0xb4
    cmpwi r20, 0x2
    blt lbl_8015ACE0
    bl fn_800849C0
    li r3, 0x0
    li r4, 0x280
    li r5, 0x0
    li r6, 0x1e0
    bl fn_800828E8
lbl_8015AE3C:
    psq_l f31, 0x128(r1), 0, 0
    lfd f31, 0x120(r1)
    psq_l f30, 0x118(r1), 0, 0
    lfd f30, 0x110(r1)
    psq_l f29, 0x108(r1), 0, 0
    lfd f29, 0x100(r1)
    psq_l f28, 0xf8(r1), 0, 0
    lfd f28, 0xf0(r1)
    psq_l f27, 0xe8(r1), 0, 0
    lfd f27, 0xe0(r1)
    psq_l f26, 0xd8(r1), 0, 0
    lfd f26, 0xd0(r1)
    lmw r14, 0x88(r1)
    lwz r0, 0x134(r1)
    mtlr r0
    addi r1, r1, 0x130
    blr
}

asm void fn_8015AE80() {
    nofralloc
    stwu r1, -0x130(r1)
    mflr r0
    stw r0, 0x134(r1)
    stfd f31, 0x120(r1)
    psq_st f31, 0x128(r1), 0, 0
    stfd f30, 0x110(r1)
    psq_st f30, 0x118(r1), 0, 0
    stfd f29, 0x100(r1)
    psq_st f29, 0x108(r1), 0, 0
    stfd f28, 0xf0(r1)
    psq_st f28, 0xf8(r1), 0, 0
    stfd f27, 0xe0(r1)
    psq_st f27, 0xe8(r1), 0, 0
    stfd f26, 0xd0(r1)
    psq_st f26, 0xd8(r1), 0, 0
    stmw r14, 0x88(r1)
    lwz r7, 0xa0(r3)
    li r0, 0x0
    stw r0, 0x60(r1)
    mr r15, r3
    lwz r4, 0x14(r7)
    lis r3, lbl_80213C50@ha
    lwz r0, lbl_80277434(r13)
    addi r31, r3, lbl_80213C50@l
    lwz r3, 0x4(r7)
    li r20, 0x0
    add r14, r4, r0
    lwz r0, 0x1c(r7)
    lwz r6, lbl_8027B474(r2)
    cmpwi r3, 0x0
    lwz r5, lbl_8027B478(r2)
    subi r14, r14, 0x5
    stw r0, 0x5c(r1)
    lwz r0, 0x20(r7)
    stw r6, 0x8(r1)
    lwz r17, 0x18(r7)
    stw r5, 0xc(r1)
    lwz r16, 0x10(r7)
    stw r0, 0x58(r1)
    beq lbl_8015B784
    lwz r0, 0x0(r7)
    cmpwi r0, -0x1
    bne lbl_8015AF38
    stw r17, lbl_80276A28(r13)
    li r20, 0x0
    b lbl_8015AF4C
lbl_8015AF38:
    cmpwi r0, 0x1
    bne lbl_8015AF4C
    la r3, lbl_80276A28(r13)
    li r20, 0x1
    stw r17, 0x4(r3)
lbl_8015AF4C:
    lwz r3, 0xa0(r15)
    lwz r0, 0x8(r3)
    cmpwi r0, 0x3
    beq lbl_8015B0BC
    bge lbl_8015AF70
    cmpwi r0, 0x1
    beq lbl_8015AF80
    bge lbl_8015B018
    b lbl_8015B0D8
lbl_8015AF70:
    cmpwi r0, 0x5
    beq lbl_8015AFB8
    bge lbl_8015B0D8
    b lbl_8015B018
lbl_8015AF80:
    li r7, 0x0
    lfs f0, lbl_8027B4BC(r2)
    stw r7, 0x8(r3)
    slwi r8, r20, 2
    addi r6, r31, 0x1dc
    la r4, lbl_80276A18(r13)
    la r3, lbl_80276A20(r13)
    addi r5, r31, 0x1cc
    li r0, 0x1
    stfsx f0, r6, r8
    stwx r0, r5, r8
    stwx r7, r4, r8
    stwx r7, r3, r8
    b lbl_8015B120
lbl_8015AFB8:
    slwi r8, r20, 2
    addi r7, r31, 0x1dc
    lfsx f0, r7, r8
    lis r0, 0x4330
    li r4, 0x2d0
    stw r0, 0x18(r1)
    fctiwz f0, f0
    lfd f1, lbl_8027B498(r2)
    li r5, 0x4
    li r0, 0x0
    la r3, lbl_80276A20(r13)
    stfd f0, 0x10(r1)
    lwz r6, 0x14(r1)
    divw r4, r4, r6
    mullw r4, r4, r6
    subfic r4, r4, 0x2d0
    xoris r4, r4, 0x8000
    stw r4, 0x1c(r1)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f1
    stfsx f0, r7, r8
    lwz r4, 0xa0(r15)
    stw r5, 0x8(r4)
    stwx r0, r3, r8
lbl_8015B018:
    slwi r4, r20, 2
    addi r3, r31, 0x1dc
    lfsx f2, r3, r4
    lfs f0, lbl_8027B4C0(r2)
    fcmpo cr0, f2, f0
    bge lbl_8015B03C
    fadds f0, f2, f0
    stfsx f0, r3, r4
    b lbl_8015B0A8
lbl_8015B03C:
    lfs f1, lbl_8027B4E0(r2)
    fcmpu cr0, f1, f2
    bne lbl_8015B08C
    la r5, lbl_80276A20(r13)
    lwzx r3, r5, r4
    cmpwi r3, 0x14
    beq lbl_8015B064
    addi r0, r3, 0x1
    stwx r0, r5, r4
    b lbl_8015B0A8
lbl_8015B064:
    lwz r3, 0xa0(r15)
    lwz r0, 0x8(r3)
    cmpwi r0, 0x2
    bne lbl_8015B080
    li r0, 0x3
    stw r0, 0x8(r3)
    b lbl_8015B0A8
lbl_8015B080:
    li r0, 0x1
    stw r0, 0x8(r3)
    b lbl_8015B0A8
lbl_8015B08C:
    lfs f0, lbl_8027B4E4(r2)
    fadds f0, f2, f0
    stfsx f0, r3, r4
    lfsx f0, r3, r4
    fcmpo cr0, f1, f0
    bge lbl_8015B0A8
    stfsx f1, r3, r4
lbl_8015B0A8:
    la r3, lbl_80276A20(r13)
    lwzx r0, r3, r4
    subfic r0, r0, 0x14
    stw r0, 0x60(r1)
    b lbl_8015B120
lbl_8015B0BC:
    lfs f0, lbl_8027B4BC(r2)
    li r0, 0x0
    slwi r4, r20, 2
    addi r3, r31, 0x1dc
    stw r0, 0x60(r1)
    stfsx f0, r3, r4
    b lbl_8015B120
lbl_8015B0D8:
    slwi r4, r20, 2
    addi r5, r31, 0x1dc
    lfsx f1, r5, r4
    la r3, lbl_80276A18(r13)
    lfs f0, lbl_8027B490(r2)
    lwzx r0, r3, r4
    fadds f0, f1, f0
    lfs f1, lbl_8027B4E8(r2)
    srawi r0, r0, 2
    addze r0, r0
    stfsx f0, r5, r4
    lfsx f0, r5, r4
    stw r0, 0x60(r1)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_8015B120
    lfs f0, lbl_8027B4BC(r2)
    stfsx f0, r5, r4
lbl_8015B120:
    slwi r28, r20, 2
    addi r5, r31, 0x1cc
    la r3, lbl_80276A18(r13)
    lwzx r4, r5, r28
    lwzx r0, r3, r28
    la r3, lbl_80276A18(r13)
    add r0, r0, r4
    stwx r0, r3, r28
    la r3, lbl_80276A18(r13)
    lwzx r0, r3, r28
    cmpwi r0, 0x3c
    blt lbl_8015B168
    mulli r4, r4, -0x1
    li r0, 0x3c
    la r3, lbl_80276A18(r13)
    stwx r0, r3, r28
    stwx r4, r5, r28
    b lbl_8015B184
lbl_8015B168:
    cmpwi r0, 0x0
    bgt lbl_8015B184
    mulli r4, r4, -0x1
    li r0, 0x0
    la r3, lbl_80276A18(r13)
    stwx r0, r3, r28
    stwx r4, r5, r28
lbl_8015B184:
    cmpwi r16, 0x0
    ble lbl_8015B198
    li r18, -0x1
    li r5, 0x0
    b lbl_8015B1A0
lbl_8015B198:
    li r18, 0x1
    li r5, 0x1
lbl_8015B1A0:
    mulli r0, r20, 0xc
    addi r27, r31, 0xac
    subfic r4, r20, 0x1
    lfs f30, lbl_8027B4EC(r2)
    addi r30, r31, 0xdc
    lfd f29, lbl_8027B498(r2)
    add r27, r27, r0
    slwi r0, r5, 3
    addi r29, r31, 0x13c
    lis r3, lbl_80243C60@ha
    add r30, r30, r0
    lfs f28, lbl_8027B480(r2)
    add r29, r29, r0
    slwi r0, r4, 2
    stw r0, 0x6c(r1)
    addi r0, r27, 0x4
    lfs f27, lbl_8027B4F0(r2)
    mr r19, r5
    stw r0, 0x68(r1)
    addi r0, r27, 0x8
    stw r0, 0x64(r1)
    addi r0, r3, lbl_80243C60@l
    stw r0, 0x70(r1)
    addi r0, r31, 0x288
    stw r0, 0x74(r1)
    addi r0, r31, 0x1ec
    stw r0, 0x78(r1)
    addi r0, r5, 0x9
    stw r0, 0x7c(r1)
    b lbl_8015B5DC
lbl_8015B218:
    cmpwi r20, 0x0
    bne lbl_8015B274
    subf r0, r18, r19
    lwz r3, 0xa0(r15)
    slwi r0, r0, 3
    addi r5, r31, 0xdc
    add r5, r5, r0
    lwz r6, 0x0(r30)
    lwz r4, 0x0(r5)
    lwz r7, 0x4(r30)
    lwz r0, 0x4(r5)
    subf r4, r6, r4
    mullw r4, r16, r4
    lwz r3, 0xc(r3)
    subf r0, r7, r0
    mullw r0, r16, r0
    divw r4, r4, r3
    divw r0, r0, r3
    mullw r3, r4, r18
    mullw r0, r0, r18
    subf r22, r3, r6
    subf r21, r0, r7
    b lbl_8015B2C4
lbl_8015B274:
    subf r0, r18, r19
    lwz r3, 0xa0(r15)
    slwi r0, r0, 3
    addi r5, r31, 0x13c
    add r5, r5, r0
    lwz r6, 0x0(r29)
    lwz r4, 0x0(r5)
    lwz r7, 0x4(r29)
    lwz r0, 0x4(r5)
    subf r4, r6, r4
    mullw r4, r16, r4
    lwz r3, 0xc(r3)
    subf r0, r7, r0
    mullw r0, r16, r0
    divw r4, r4, r3
    divw r0, r0, r3
    mullw r3, r4, r18
    mullw r0, r0, r18
    subf r22, r3, r6
    subf r21, r0, r7
lbl_8015B2C4:
    lwz r5, lbl_80277434(r13)
    add r6, r14, r19
    xoris r0, r19, 0x8000
    lwz r3, 0xa0(r15)
    divw r4, r6, r5
    stw r0, 0x1c(r1)
    lis r0, 0x4330
    lwz r7, 0x0(r3)
    stw r0, 0x18(r1)
    neg r0, r7
    lfd f0, 0x18(r1)
    mullw r4, r4, r5
    xoris r5, r0, 0x8000
    fsubs f0, f0, f29
    lis r0, 0x4330
    stw r0, 0x10(r1)
    subf r0, r4, r6
    fmadds f1, f30, f0, f28
    stw r5, 0x14(r1)
    lwz r4, 0x70(r1)
    slwi r0, r0, 2
    lfd f0, 0x10(r1)
    lwzx r4, r4, r0
    fsubs f1, f1, f27
    fsubs f0, f0, f29
    cmpw r4, r17
    fmuls f26, f1, f0
    beq lbl_8015B34C
    lwz r0, 0x5c(r1)
    cmpw r4, r0
    beq lbl_8015B34C
    lwz r0, 0x58(r1)
    cmpw r4, r0
    bne lbl_8015B35C
lbl_8015B34C:
    li r23, 0x66
    li r24, 0x66
    li r25, 0x66
    b lbl_8015B368
lbl_8015B35C:
    li r23, 0xff
    li r24, 0xff
    li r25, 0xff
lbl_8015B368:
    lwz r0, 0x24(r3)
    cmpwi r0, 0x1
    bne lbl_8015B394
    lwz r0, 0x6c(r1)
    la r3, lbl_80276A28(r13)
    lwzx r0, r3, r0
    cmpw r4, r0
    bne lbl_8015B394
    li r23, 0x66
    li r24, 0x66
    li r25, 0x66
lbl_8015B394:
    slwi r0, r4, 2
    lwz r4, 0x74(r1)
    li r3, 0x86
    lwzx r26, r4, r0
    li r4, 0x3
    bl init_tpl2
    lwz r4, 0x78(r1)
    slwi r0, r26, 2
    li r3, 0xa
    lwzx r0, r4, r0
    clrlwi r4, r0, 24
    mr r5, r4
    bl fn_80084C84
    extsh r3, r22
    extsh r4, r21
    bl fn_80084BB4
    li r3, 0x0
    bl fn_80084B8C
    slwi r3, r23, 8
    slwi r0, r24, 16
    ori r3, r3, 0xff
    slwi r4, r25, 24
    or r0, r3, r0
    or r3, r4, r0
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    li r3, 0x1000
    bl fn_80084C0C
    li r3, 0x86
    li r4, 0x3
    bl init_tpl2
    clrlwi r4, r20, 24
    li r3, 0x7
    mr r5, r4
    bl fn_80084C84
    extsh r3, r22
    extsh r4, r21
    bl fn_80084BB4
    fmr f1, f26
    bl fn_80084A7C
    lwz r3, 0xa0(r15)
    li r4, 0x0
    lwz r0, 0x0(r3)
    neg r0, r0
    mulli r0, r0, 0x5a
    extsh r3, r0
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    li r3, -0x1
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    li r3, 0x1000
    bl fn_80084C0C
    li r3, 0x86
    li r4, 0x2
    bl init_tpl2
    li r3, 0x8
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    extsh r3, r22
    extsh r4, r21
    bl fn_80084BB4
    li r3, 0x0
    li r4, 0x0
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    li r3, 0x1000
    bl fn_80084C0C
    cmpwi r19, 0x5
    bne lbl_8015B5D0
    la r3, lbl_80276A18(r13)
    lis r4, 0x8889
    lwzx r7, r3, r28
    subi r9, r4, 0x7777
    lwz r0, 0x0(r27)
    lwz r3, 0x68(r1)
    mullw r8, r0, r7
    lwz r4, 0x64(r1)
    lwz r5, 0x0(r3)
    li r3, 0x86
    lwz r0, 0x0(r4)
    li r4, 0x4
    mullw r6, r5, r7
    mulhw r5, r9, r8
    mullw r0, r0, r7
    add r5, r5, r8
    srawi r8, r5, 5
    mulhw r7, r9, r6
    mulhw r5, r9, r0
    srwi r9, r8, 31
    add r6, r7, r6
    add r23, r8, r9
    srawi r6, r6, 5
    add r0, r5, r0
    srawi r0, r0, 5
    srwi r7, r6, 31
    srwi r5, r0, 31
    add r24, r6, r7
    add r25, r0, r5
    bl init_tpl2
    li r3, 0x6
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    extsh r3, r22
    extsh r4, r21
    bl fn_80084BB4
    fmr f1, f26
    bl fn_80084A7C
    li r3, 0x0
    bl fn_80084B8C
    slwi r3, r25, 8
    slwi r0, r24, 16
    ori r3, r3, 0xe5
    slwi r4, r23, 24
    or r0, r3, r0
    or r3, r4, r0
    bl set_rgba
    la r3, lbl_80276A18(r13)
    lis r0, 0x4330
    lwzx r3, r3, r28
    stw r0, 0x18(r1)
    xoris r0, r3, 0x8000
    lfd f2, lbl_8027B498(r2)
    stw r0, 0x1c(r1)
    lfs f3, lbl_8027B4A0(r2)
    lfd f1, 0x18(r1)
    lfs f0, lbl_8027B4FC(r2)
    fsubs f1, f1, f2
    lfs f2, lbl_8027B490(r2)
    fmuls f1, f3, f1
    fdivs f0, f1, f0
    fadds f1, f2, f0
    bl fn_80084AB0
    li r3, 0x1026
    bl fn_80084C0C
lbl_8015B5D0:
    addi r30, r30, 0x8
    addi r29, r29, 0x8
    addi r19, r19, 0x1
lbl_8015B5DC:
    lwz r0, 0x7c(r1)
    cmpw r19, r0
    blt lbl_8015B218
    lwz r0, 0x60(r1)
    lis r14, 0x4330
    li r21, 0x0
    stw r14, 0x18(r1)
    xoris r0, r0, 0x8000
    lfd f29, lbl_8027B498(r2)
    stw r0, 0x1c(r1)
    slwi r0, r20, 3
    addi r19, r31, 0x19c
    lfs f1, lbl_8027B4F4(r2)
    lfd f0, 0x18(r1)
    add r19, r19, r0
    lfs f30, lbl_8027B488(r2)
    mr r15, r21
    fsubs f0, f0, f29
    lfs f31, lbl_8027B4F8(r2)
    lfs f27, lbl_8027B480(r2)
    addi r16, r1, 0x8
    addi r17, r31, 0x1dc
    addi r18, r19, 0x4
    fadds f28, f1, f0
lbl_8015B63C:
    xoris r0, r15, 0x8000
    stw r14, 0x18(r1)
    lfsx f1, r17, r28
    li r3, 0x86
    stw r0, 0x1c(r1)
    li r4, 0x4
    lfsx f0, r16, r28
    lfd f2, 0x18(r1)
    fmadds f0, f1, f31, f0
    stw r14, 0x20(r1)
    fsubs f1, f2, f29
    fadds f0, f1, f0
    fmuls f0, f30, f0
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r0, 0x14(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x24(r1)
    lfd f0, 0x20(r1)
    fsubs f26, f0, f29
    bl init_tpl2
    li r3, 0xb
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    fctiwz f0, f26
    lwz r3, 0x0(r19)
    lwz r0, 0x0(r18)
    xoris r3, r3, 0x8000
    stw r14, 0x30(r1)
    xoris r0, r0, 0x8000
    stfd f0, 0x28(r1)
    lwz r5, lbl_8027703C(r13)
    stw r3, 0x34(r1)
    lwz r4, 0x2c(r1)
    lfd f0, 0x30(r1)
    addi r3, r4, 0x2
    stw r0, 0x44(r1)
    srawi r4, r3, 2
    fsubs f1, f0, f29
    addi r3, r4, 0x1000
    stw r14, 0x40(r1)
    rlwinm r4, r4, 2, 16, 29
    lfd f0, 0x40(r1)
    rlwinm r0, r3, 2, 16, 29
    lfsx f2, r5, r4
    fsubs f0, f0, f29
    fmadds f2, f28, f2, f1
    lfsx f1, r5, r0
    fmadds f0, f28, f1, f0
    fctiwz f2, f2
    fctiwz f0, f0
    stfd f2, 0x38(r1)
    stfd f0, 0x48(r1)
    lwz r3, 0x3c(r1)
    lwz r4, 0x4c(r1)
    bl fn_80084BB4
    xoris r0, r15, 0x8000
    stw r14, 0x50(r1)
    lfsx f1, r17, r28
    stw r0, 0x54(r1)
    lfsx f2, r16, r28
    lfd f0, 0x50(r1)
    fsubs f0, f0, f29
    fmadds f0, f1, f31, f0
    fadds f0, f2, f0
    fadds f0, f27, f0
    fneg f1, f0
    bl fn_80084A7C
    li r3, 0x0
    bl fn_80084B8C
    li r3, -0x1
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    li r3, 0x1000
    bl fn_80084C0C
    addi r21, r21, 0x1
    addi r15, r15, 0xb4
    cmpwi r21, 0x2
    blt lbl_8015B63C
    bl fn_800849C0
lbl_8015B784:
    psq_l f31, 0x128(r1), 0, 0
    lfd f31, 0x120(r1)
    psq_l f30, 0x118(r1), 0, 0
    lfd f30, 0x110(r1)
    psq_l f29, 0x108(r1), 0, 0
    lfd f29, 0x100(r1)
    psq_l f28, 0xf8(r1), 0, 0
    lfd f28, 0xf0(r1)
    psq_l f27, 0xe8(r1), 0, 0
    lfd f27, 0xe0(r1)
    psq_l f26, 0xd8(r1), 0, 0
    lfd f26, 0xd0(r1)
    lmw r14, 0x88(r1)
    lwz r0, 0x134(r1)
    mtlr r0
    addi r1, r1, 0x130
    blr
}

asm void css_update_values() {
    nofralloc
    stwu r1, -0x20(r1)
    li r7, 0x0
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    lwz r0, lbl_80277430(r13)
    cmpwi r0, 0x1
    beq lbl_8015B9FC
    lwz r4, 0xec(r3)
    li r0, 0x20
    stw r4, lbl_80277434(r13)
    lwz r4, 0xf0(r3)
    lwz r11, 0x0(r4)
    lwz r12, 0x4(r4)
    mtctr r0
lbl_8015B804:
    bdnz lbl_8015B804
    li r0, 0x20
    mtctr r0
lbl_8015B810:
    bdnz lbl_8015B810
    lis r4, lbl_80243C60@ha
    lis r6, lbl_80213F7C@ha
    addi r5, r4, lbl_80243C60@l
    li r0, 0xd
    lis r4, lbl_80214018@ha
    addi r8, r6, lbl_80213F7C@l
    mr r9, r5
    li r10, 0x0
    addi r4, r4, lbl_80214018@l
    li r6, 0x1
    mtctr r0
lbl_8015B840:
    lwz r30, 0x0(r8)
    mr r29, r11
    cmpwi r30, 0x20
    mr r0, r30
    blt lbl_8015B85C
    mr r29, r12
    subi r0, r30, 0x20
lbl_8015B85C:
    slw r0, r6, r0
    and. r0, r29, r0
    beq lbl_8015B87C
    slwi r0, r30, 2
    addi r7, r7, 0x1
    lwzx r0, r4, r0
    stw r0, 0x0(r9)
    addi r9, r9, 0x4
lbl_8015B87C:
    lwzu r30, 0x4(r8)
    mr r29, r11
    cmpwi r30, 0x20
    mr r0, r30
    blt lbl_8015B898
    mr r29, r12
    subi r0, r30, 0x20
lbl_8015B898:
    slw r0, r6, r0
    and. r0, r29, r0
    beq lbl_8015B8B8
    slwi r0, r30, 2
    addi r7, r7, 0x1
    lwzx r0, r4, r0
    stw r0, 0x0(r9)
    addi r9, r9, 0x4
lbl_8015B8B8:
    lwzu r30, 0x4(r8)
    mr r29, r11
    cmpwi r30, 0x20
    mr r0, r30
    blt lbl_8015B8D4
    mr r29, r12
    subi r0, r30, 0x20
lbl_8015B8D4:
    slw r0, r6, r0
    and. r0, r29, r0
    beq lbl_8015B8F4
    slwi r0, r30, 2
    addi r7, r7, 0x1
    lwzx r0, r4, r0
    stw r0, 0x0(r9)
    addi r9, r9, 0x4
lbl_8015B8F4:
    addi r8, r8, 0x4
    addi r10, r10, 0x2
    bdnz lbl_8015B840
    cmpwi r7, 0x0
    li r6, 0x0
    ble lbl_8015B9F4
    cmpwi r7, 0x8
    subi r8, r7, 0x8
    ble lbl_8015B9BC
    addi r0, r8, 0x7
    mr r4, r6
    srwi r0, r0, 3
    mtctr r0
    cmpwi r8, 0x0
    ble lbl_8015B9BC
lbl_8015B930:
    lwz r0, 0x0(r5)
    addi r30, r4, 0x4
    lwz r8, 0xa0(r3)
    addi r12, r4, 0x8
    addi r11, r4, 0xc
    addi r10, r4, 0x10
    stwx r0, r8, r4
    addi r9, r4, 0x14
    addi r8, r4, 0x18
    addi r0, r4, 0x1c
    lwz r29, 0x4(r5)
    addi r4, r4, 0x20
    lwz r31, 0xa0(r3)
    addi r6, r6, 0x8
    stwx r29, r31, r30
    lwz r30, 0x8(r5)
    lwz r31, 0xa0(r3)
    stwx r30, r31, r12
    lwz r31, 0xc(r5)
    lwz r12, 0xa0(r3)
    stwx r31, r12, r11
    lwz r12, 0x10(r5)
    lwz r11, 0xa0(r3)
    stwx r12, r11, r10
    lwz r11, 0x14(r5)
    lwz r10, 0xa0(r3)
    stwx r11, r10, r9
    lwz r10, 0x18(r5)
    lwz r9, 0xa0(r3)
    stwx r10, r9, r8
    lwz r9, 0x1c(r5)
    addi r5, r5, 0x20
    lwz r8, 0xa0(r3)
    stwx r9, r8, r0
    bdnz lbl_8015B930
lbl_8015B9BC:
    lis r4, lbl_80243C60@ha
    slwi r8, r6, 2
    addi r4, r4, lbl_80243C60@l
    subf r0, r6, r7
    add r5, r4, r8
    mtctr r0
    cmpw r6, r7
    bge lbl_8015B9F4
lbl_8015B9DC:
    lwz r0, 0x0(r5)
    addi r5, r5, 0x4
    lwz r4, 0xa0(r3)
    stwx r0, r4, r8
    addi r8, r8, 0x4
    bdnz lbl_8015B9DC
lbl_8015B9F4:
    li r0, 0x1
    stw r0, lbl_80277430(r13)
lbl_8015B9FC:
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    addi r1, r1, 0x20
    blr
}

asm void css_unset_chrs_loaded() {
    nofralloc
    li r0, 0x0
    stw r0, lbl_80277430(r13)
    blr
}

asm void fn_8015BA1C() {
    nofralloc
    cmpwi r4, 0x0
    bne lbl_8015BA50
    stfs f1, 0x0(r3)
    lfs f2, lbl_8027B4BC(r2)
    lfs f0, lbl_8027B490(r2)
    stfs f2, 0x4(r3)
    stfs f0, 0x8(r3)
    stfs f2, 0xc(r3)
    stfs f0, 0x10(r3)
    stfs f0, 0x14(r3)
    stfs f1, 0x18(r3)
    stfs f0, 0x1c(r3)
    blr
lbl_8015BA50:
    cmpwi r4, 0x1
    bne lbl_8015BA84
    lfs f2, lbl_8027B4BC(r2)
    lfs f0, lbl_8027B490(r2)
    stfs f2, 0x0(r3)
    stfs f2, 0x4(r3)
    stfs f1, 0x8(r3)
    stfs f2, 0xc(r3)
    stfs f1, 0x10(r3)
    stfs f0, 0x14(r3)
    stfs f2, 0x18(r3)
    stfs f0, 0x1c(r3)
    blr
lbl_8015BA84:
    cmpwi r4, 0x2
    bne lbl_8015BAB8
    lfs f2, lbl_8027B4BC(r2)
    lfs f0, lbl_8027B490(r2)
    stfs f2, 0x0(r3)
    stfs f2, 0x4(r3)
    stfs f1, 0x8(r3)
    stfs f2, 0xc(r3)
    stfs f1, 0x10(r3)
    stfs f0, 0x14(r3)
    stfs f2, 0x18(r3)
    stfs f0, 0x1c(r3)
    blr
lbl_8015BAB8:
    cmpwi r4, 0x3
    bne lbl_8015BB60
    lfs f3, lbl_8027B4BC(r2)
    fcmpu cr0, f3, f1
    bne lbl_8015BAD8
    lfs f1, lbl_8027B500(r2)
    lfs f3, lbl_8027B504(r2)
    b lbl_8015BB34
lbl_8015BAD8:
    lfs f0, lbl_8027B490(r2)
    fcmpu cr0, f0, f1
    bne lbl_8015BAF0
    lfs f1, lbl_8027B508(r2)
    lfs f3, lbl_8027B50C(r2)
    b lbl_8015BB34
lbl_8015BAF0:
    lfs f0, lbl_8027B510(r2)
    fcmpu cr0, f0, f1
    bne lbl_8015BB08
    lfs f1, lbl_8027B514(r2)
    lfs f3, lbl_8027B518(r2)
    b lbl_8015BB34
lbl_8015BB08:
    lfs f0, lbl_8027B51C(r2)
    fcmpu cr0, f0, f1
    bne lbl_8015BB20
    lfs f1, lbl_8027B520(r2)
    lfs f3, lbl_8027B524(r2)
    b lbl_8015BB34
lbl_8015BB20:
    lfs f0, lbl_8027B528(r2)
    fcmpu cr0, f0, f1
    bne lbl_8015BB34
    lfs f1, lbl_8027B52C(r2)
    lfs f3, lbl_8027B520(r2)
lbl_8015BB34:
    lfs f2, lbl_8027B4BC(r2)
    lfs f0, lbl_8027B490(r2)
    stfs f2, 0x0(r3)
    stfs f1, 0x4(r3)
    stfs f0, 0x8(r3)
    stfs f1, 0xc(r3)
    stfs f0, 0x10(r3)
    stfs f3, 0x14(r3)
    stfs f2, 0x18(r3)
    stfs f3, 0x1c(r3)
    blr
lbl_8015BB60:
    cmpwi r4, 0x4
    bne lbl_8015BB98
    lfs f2, lbl_8027B490(r2)
    lfs f0, lbl_8027B4BC(r2)
    fsubs f1, f2, f1
    stfs f0, 0x0(r3)
    stfs f1, 0x4(r3)
    stfs f2, 0x8(r3)
    stfs f1, 0xc(r3)
    stfs f2, 0x10(r3)
    stfs f2, 0x14(r3)
    stfs f0, 0x18(r3)
    stfs f2, 0x1c(r3)
    blr
lbl_8015BB98:
    cmpwi r4, 0x5
    bnelr
    lfs f2, lbl_8027B490(r2)
    lfs f0, lbl_8027B4BC(r2)
    stfs f2, 0x0(r3)
    stfs f0, 0x4(r3)
    stfs f1, 0x8(r3)
    stfs f0, 0xc(r3)
    stfs f1, 0x10(r3)
    stfs f2, 0x14(r3)
    stfs f2, 0x18(r3)
    stfs f2, 0x1c(r3)
    blr
}

asm void fn_8015BBCC() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stfd f31, 0x90(r1)
    psq_st f31, 0x98(r1), 0, 0
    stfd f30, 0x80(r1)
    psq_st f30, 0x88(r1), 0, 0
    stfd f29, 0x70(r1)
    psq_st f29, 0x78(r1), 0, 0
    stmw r16, 0x30(r1)
    lfs f1, 0x3c(r3)
    mr r31, r3
    lfs f0, 0x40(r3)
    lis r4, lbl_802261D8@ha
    fctiwz f1, f1
    lfs f29, lbl_8027B4BC(r2)
    fctiwz f0, f0
    lwz r0, 0xc0(r31)
    lis r3, lbl_80243CFC@ha
    fmr f30, f29
    stfd f1, 0x20(r1)
    addi r26, r4, lbl_802261D8@l
    lfd f31, lbl_8027B498(r2)
    addi r23, r3, lbl_80243CFC@l
    stfd f0, 0x28(r1)
    addi r25, r1, 0xc
    lwz r20, 0x24(r1)
    addi r24, r1, 0x14
    stw r0, 0x8(r1)
    li r18, 0x0
    lwz r19, 0x2c(r1)
    li r17, 0x0
    li r16, 0x0
    li r22, 0x0
    lis r30, 0x4330
lbl_8015BC58:
    cmpwi r22, 0x0
    li r0, -0x1
    bne lbl_8015BC68
    li r0, 0x1
lbl_8015BC68:
    lwz r3, 0xec(r31)
    cmpwi r3, 0x0
    bne lbl_8015BCC8
    lwz r3, 0x2220(r26)
    lis r4, 0x4330
    stw r4, 0x28(r1)
    lwz r5, 0x298(r3)
    lwz r3, 0x294(r3)
    stw r5, 0x0(r25)
    lfd f2, lbl_8027B498(r2)
    stw r3, 0x0(r24)
    lwz r3, 0x0(r25)
    lwz r5, 0x0(r24)
    xoris r3, r3, 0x8000
    stw r4, 0x20(r1)
    xoris r4, r5, 0x8000
    stw r4, 0x2c(r1)
    stw r3, 0x24(r1)
    lfd f1, 0x28(r1)
    lfd f0, 0x20(r1)
    fsubs f1, f1, f2
    fsubs f0, f0, f2
    fdivs f29, f1, f0
    b lbl_8015BD38
lbl_8015BCC8:
    cmpwi r3, 0x1
    bne lbl_8015BD2C
    lwz r4, 0x2220(r26)
    lis r3, 0x4330
    stw r3, 0x28(r1)
    lwz r4, 0x34(r4)
    stw r3, 0x20(r1)
    lwz r3, 0x34(r4)
    lfd f2, lbl_8027B498(r2)
    lwz r4, 0x298(r3)
    lwz r3, 0x294(r3)
    stw r4, 0x0(r25)
    stw r3, 0x0(r24)
    lwz r3, 0x0(r25)
    lwz r4, 0x0(r24)
    xoris r3, r3, 0x8000
    xoris r4, r4, 0x8000
    stw r3, 0x24(r1)
    stw r4, 0x2c(r1)
    lfd f0, 0x20(r1)
    lfd f1, 0x28(r1)
    fsubs f0, f0, f2
    fsubs f1, f1, f2
    fdivs f29, f1, f0
    b lbl_8015BD38
lbl_8015BD2C:
    cmpwi r3, 0x2
    bne lbl_8015BD38
    lfs f29, lbl_8027B490(r2)
lbl_8015BD38:
    fcmpo cr0, f29, f30
    cror eq, lt, eq
    bne lbl_8015BD4C
    li r16, 0x0
    b lbl_8015BDE8
lbl_8015BD4C:
    fcmpo cr0, f30, f29
    bge lbl_8015BD68
    lfs f0, lbl_8027B530(r2)
    fcmpo cr0, f29, f0
    bge lbl_8015BD68
    li r16, 0x1
    b lbl_8015BDE8
lbl_8015BD68:
    lfs f0, lbl_8027B530(r2)
    fcmpo cr0, f0, f29
    cror eq, lt, eq
    bne lbl_8015BD8C
    lfs f0, lbl_8027B534(r2)
    fcmpo cr0, f29, f0
    bge lbl_8015BD8C
    li r16, 0x2
    b lbl_8015BDE8
lbl_8015BD8C:
    lfs f0, lbl_8027B534(r2)
    fcmpo cr0, f0, f29
    cror eq, lt, eq
    bne lbl_8015BDB0
    lfs f0, lbl_8027B538(r2)
    fcmpo cr0, f29, f0
    bge lbl_8015BDB0
    li r16, 0x3
    b lbl_8015BDE8
lbl_8015BDB0:
    lfs f0, lbl_8027B538(r2)
    fcmpo cr0, f0, f29
    cror eq, lt, eq
    bne lbl_8015BDD4
    lfs f0, lbl_8027B53C(r2)
    fcmpo cr0, f29, f0
    bge lbl_8015BDD4
    li r16, 0x4
    b lbl_8015BDE8
lbl_8015BDD4:
    lfs f0, lbl_8027B53C(r2)
    fcmpo cr0, f0, f29
    cror eq, lt, eq
    bne lbl_8015BDE8
    li r16, 0x5
lbl_8015BDE8:
    mulli r3, r0, 0x17
    mr r29, r23
    li r21, 0x0
    mulli r27, r0, 0x2e
    subf r28, r3, r20
    b lbl_8015BEF0
lbl_8015BE00:
    cmpwi r21, 0x2
    beq lbl_8015BE48
    bge lbl_8015BE1C
    cmpwi r21, 0x0
    beq lbl_8015BE2C
    bge lbl_8015BE3C
    b lbl_8015BE68
lbl_8015BE1C:
    cmpwi r21, 0x4
    beq lbl_8015BE60
    bge lbl_8015BE68
    b lbl_8015BE54
lbl_8015BE2C:
    lfs f29, lbl_8027B4B8(r2)
    li r18, 0xb
    li r17, 0x1a
    b lbl_8015BE68
lbl_8015BE3C:
    li r18, 0xc
    li r17, 0xe
    b lbl_8015BE68
lbl_8015BE48:
    li r18, 0xb
    li r17, -0x3
    b lbl_8015BE68
lbl_8015BE54:
    li r18, 0xc
    li r17, -0x14
    b lbl_8015BE68
lbl_8015BE60:
    li r18, 0xb
    li r17, -0x1f
lbl_8015BE68:
    xoris r0, r21, 0x8000
    stw r30, 0x28(r1)
    mr r3, r29
    li r4, 0x3
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f1, f0, f31
    bl fn_8015BA1C
    li r3, 0x82
    li r4, 0x4
    bl init_tpl2
    li r3, 0x3
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    add r0, r19, r17
    extsh r3, r28
    extsh r4, r0
    bl fn_80084BB4
    extsh r3, r27
    extsh r4, r18
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    lwz r3, 0x8(r1)
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    mr r3, r29
    bl fn_800849CC
    li r3, 0x1000
    bl fn_80084C0C
    addi r29, r29, 0x20
    addi r21, r21, 0x1
lbl_8015BEF0:
    cmpw r21, r16
    blt lbl_8015BE00
    addi r22, r22, 0x1
    addi r25, r25, 0x4
    cmpwi r22, 0x2
    addi r24, r24, 0x4
    addi r23, r23, 0xa0
    addi r26, r26, 0x4
    blt lbl_8015BC58
    bl fn_800849C0
    psq_l f31, 0x98(r1), 0, 0
    lfd f31, 0x90(r1)
    psq_l f30, 0x88(r1), 0, 0
    lfd f30, 0x80(r1)
    psq_l f29, 0x78(r1), 0, 0
    lfd f29, 0x70(r1)
    lmw r16, 0x30(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_8015BF44() {
    nofralloc
    stwu r1, -0x90(r1)
    mflr r0
    stw r0, 0x94(r1)
    stfd f31, 0x80(r1)
    psq_st f31, 0x88(r1), 0, 0
    stfd f30, 0x70(r1)
    psq_st f30, 0x78(r1), 0, 0
    stmw r24, 0x50(r1)
    lfs f1, 0x3c(r3)
    lis r4, lbl_80243C00@ha
    lfs f0, 0x40(r3)
    addi r31, r4, lbl_80243C00@l
    fctiwz f1, f1
    lwz r29, 0xf0(r3)
    fctiwz f0, f0
    cmpwi r29, 0x3
    stfd f1, 0x10(r1)
    stfd f0, 0x18(r1)
    lwz r28, 0x14(r1)
    lwz r27, 0x1c(r1)
    bne lbl_8015BFA8
    lwz r4, 0xa0(r3)
    lwz r0, 0x18(r4)
    cmpwi r0, 0x4
    bne lbl_8015C59C
lbl_8015BFA8:
    lwz r0, 0xc0(r3)
    li r3, 0x85
    li r4, 0x1
    stw r0, 0x8(r1)
    clrlwi r25, r0, 24
    bl init_tpl2
    li r3, 0x4
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    addi r3, r28, 0x4
    addi r0, r27, 0x3
    extsh r3, r3
    extsh r4, r0
    bl fn_80084BB4
    li r3, 0x0
    li r4, 0x0
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    mulli r0, r25, 0xb4
    srawi r0, r0, 8
    addze r26, r0
    mr r3, r26
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    li r3, 0x1000
    bl fn_80084C0C
    li r3, 0x85
    li r4, 0x1
    bl init_tpl2
    li r3, 0x5
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    addi r3, r28, 0x34
    subi r0, r27, 0x3
    extsh r3, r3
    extsh r4, r0
    bl fn_80084BB4
    li r3, 0x0
    li r4, 0x0
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    mr r3, r26
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    li r3, 0x1000
    bl fn_80084C0C
    li r3, 0x85
    li r4, 0x3
    bl init_tpl2
    li r3, 0x8
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    extsh r3, r28
    extsh r4, r27
    bl fn_80084BB4
    li r3, 0x8c
    li r4, 0x0
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    lwz r3, 0x8(r1)
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    li r3, 0x1000
    bl fn_80084C0C
    lis r3, lbl_802261D8@ha
    slwi r30, r29, 2
    addi r0, r3, lbl_802261D8@l
    add r3, r0, r30
    lwz r3, 0x2220(r3)
    lwz r0, 0x260(r3)
    cmpwi r0, -0x1
    beq lbl_8015C59C
    lwz r3, 0x28c(r3)
    lis r0, 0x4330
    stw r0, 0x18(r1)
    xoris r0, r3, 0x8000
    lfd f3, lbl_8027B498(r2)
    stw r0, 0x1c(r1)
    lfs f1, lbl_8027B540(r2)
    lfd f2, 0x18(r1)
    lfs f0, lbl_8027B490(r2)
    fsubs f2, f2, f3
    fdivs f30, f2, f1
    fcmpo cr0, f0, f30
    bge lbl_8015C128
    fmr f30, f0
    b lbl_8015C138
lbl_8015C128:
    lfs f0, lbl_8027B4CC(r2)
    fcmpo cr0, f30, f0
    bge lbl_8015C138
    fmr f30, f0
lbl_8015C138:
    lfs f0, lbl_8027B544(r2)
    lfs f1, lbl_8027B490(r2)
    fmuls f31, f0, f30
    fcmpo cr0, f1, f31
    cror eq, lt, eq
    bne lbl_8015C1D8
    fmr f1, f30
    slwi r0, r29, 5
    addi r26, r31, 0x2dc
    li r4, 0x2
    add r26, r26, r0
    mr r3, r26
    bl fn_8015BA1C
    li r3, 0x85
    li r4, 0x2
    bl init_tpl
    li r3, 0x4
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    subi r3, r28, 0x24
    subi r0, r27, 0x3
    extsh r3, r3
    extsh r4, r0
    bl fn_80084BB4
    fctiwz f0, f31
    li r4, 0x0
    stfd f0, 0x18(r1)
    lwz r3, 0x1c(r1)
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    lwz r3, 0x8(r1)
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    mr r3, r26
    bl fn_800849CC
    li r3, 0x1000
    bl fn_80084C0C
lbl_8015C1D8:
    lfs f0, lbl_8027B490(r2)
    fcmpo cr0, f0, f30
    cror eq, lt, eq
    bne lbl_8015C588
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    bne lbl_8015C264
    slwi r5, r29, 3
    addi r4, r31, 0x23c
    lwzx r3, r4, r5
    addi r0, r3, 0x2
    stwx r0, r4, r5
    lwzx r0, r4, r5
    cmpwi r0, 0x3f
    blt lbl_8015C220
    li r0, 0x0
    stwx r0, r4, r5
lbl_8015C220:
    addi r0, r31, 0x23c
    add r4, r0, r5
    lwzu r0, 0x4(r4)
    cmpwi r0, 0xa
    bgt lbl_8015C240
    lwz r3, 0x0(r4)
    addi r0, r3, 0x1
    stw r0, 0x0(r4)
lbl_8015C240:
    addi r4, r31, 0xa5c
    lwzx r3, r4, r30
    addi r0, r3, 0x6
    stwx r0, r4, r30
    lwzx r0, r4, r30
    cmpwi r0, 0x200
    ble lbl_8015C264
    li r0, 0x0
    stwx r0, r4, r30
lbl_8015C264:
    addi r3, r31, 0xa5c
    lwzx r0, r3, r30
    cmpwi r0, 0x100
    bge lbl_8015C29C
    xoris r3, r0, 0x8000
    lis r0, 0x4330
    stw r3, 0x1c(r1)
    lfd f2, lbl_8027B498(r2)
    stw r0, 0x18(r1)
    lfs f0, lbl_8027B548(r2)
    lfd f1, 0x18(r1)
    fsubs f1, f1, f2
    fmuls f2, f1, f0
    b lbl_8015C2C4
lbl_8015C29C:
    subfic r3, r0, 0x200
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    stw r0, 0x10(r1)
    lfd f2, lbl_8027B498(r2)
    stw r3, 0x14(r1)
    lfs f0, lbl_8027B548(r2)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f2, f1, f0
lbl_8015C2C4:
    lfs f0, lbl_8027B54C(r2)
    li r3, 0x85
    lfs f1, lbl_8027B53C(r2)
    li r4, 0x2
    fmuls f0, f0, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r26, 0x24(r1)
    bl init_tpl
    li r3, 0xa
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    subi r3, r28, 0x24
    subi r0, r27, 0x3
    extsh r3, r3
    extsh r4, r0
    bl fn_80084BB4
    li r3, 0x0
    bl fn_80084B8C
    mullw r0, r26, r25
    srawi r0, r0, 8
    addze r0, r0
    oris r3, r0, 0xffff
    ori r3, r3, 0xff00
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    slwi r24, r29, 5
    addi r3, r31, 0x2dc
    add r3, r3, r24
    bl fn_800849CC
    li r3, 0x1026
    bl fn_80084C0C
    addi r0, r31, 0x23c
    slwi r29, r29, 3
    add r3, r0, r29
    lis r0, 0x4330
    lwz r3, 0x4(r3)
    addi r30, r31, 0x25c
    add r30, r30, r24
    stw r0, 0x28(r1)
    xoris r0, r3, 0x8000
    lfd f2, lbl_8027B498(r2)
    stw r0, 0x2c(r1)
    mr r3, r30
    lfs f0, lbl_8027B550(r2)
    li r4, 0x4
    lfd f1, 0x28(r1)
    fsubs f1, f1, f2
    fdivs f30, f1, f0
    fmr f1, f30
    bl fn_8015BA1C
    li r3, 0x85
    li r4, 0x1
    bl init_tpl2
    li r3, 0x5
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    lfs f0, lbl_8027B490(r2)
    addi r0, r28, 0x34
    lfs f2, lbl_8027B558(r2)
    extsh r3, r0
    fsubs f1, f0, f30
    lfs f0, lbl_8027B554(r2)
    fmadds f0, f2, f1, f0
    fctiwz f0, f0
    stfd f0, 0x30(r1)
    lwz r0, 0x34(r1)
    add r24, r27, r0
    extsh r4, r24
    bl fn_80084BB4
    lfs f0, lbl_8027B55C(r2)
    li r3, 0x0
    fmuls f31, f0, f30
    fctiwz f0, f31
    stfd f0, 0x38(r1)
    lwz r4, 0x3c(r1)
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    lwz r3, 0x8(r1)
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    mr r3, r30
    bl fn_800849CC
    li r3, 0x1000
    bl fn_80084C0C
    li r3, 0x85
    li r4, 0x1
    bl init_tpl2
    li r3, 0x5
    li r4, 0x1
    li r5, 0x1
    bl fn_80084C84
    addi r0, r28, 0x34
    extsh r4, r24
    extsh r3, r0
    bl fn_80084BB4
    fctiwz f0, f31
    li r3, 0x0
    stfd f0, 0x40(r1)
    lwz r4, 0x44(r1)
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    mulli r0, r25, 0x7f
    srawi r0, r0, 8
    addze r0, r0
    oris r3, r0, 0x7f7f
    ori r3, r3, 0x7f00
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    mr r3, r30
    bl fn_800849CC
    li r3, 0x1026
    bl fn_80084C0C
    subfic r26, r26, 0xff
    li r3, 0x85
    li r4, 0x1
    bl init_tpl2
    li r3, 0x5
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    addi r0, r28, 0x34
    extsh r4, r24
    extsh r3, r0
    bl fn_80084BB4
    fctiwz f0, f31
    li r3, 0x0
    stfd f0, 0x48(r1)
    lwz r4, 0x4c(r1)
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    mullw r0, r26, r25
    srawi r0, r0, 8
    addze r0, r0
    oris r3, r0, 0xbfbf
    ori r3, r3, 0xbf00
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    mr r3, r30
    bl fn_800849CC
    li r3, 0x1000
    bl fn_80084C0C
    li r3, 0x82
    li r4, 0x3
    bl init_tpl2
    addi r4, r31, 0x23c
    li r3, 0x4
    lwzx r0, r4, r29
    srawi r0, r0, 3
    addze r0, r0
    clrlwi r4, r0, 24
    mr r5, r4
    bl fn_80084C84
    addi r3, r28, 0x34
    subi r0, r27, 0x14
    extsh r3, r3
    extsh r4, r0
    bl fn_80084BB4
    li r3, 0x0
    bl fn_80084B8C
    lwz r3, 0x8(r1)
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    li r3, 0x1026
    bl fn_80084C0C
    b lbl_8015C59C
lbl_8015C588:
    addi r3, r31, 0x23c
    slwi r0, r29, 3
    add r3, r3, r0
    li r0, 0x0
    stw r0, 0x4(r3)
lbl_8015C59C:
    psq_l f31, 0x88(r1), 0, 0
    lfd f31, 0x80(r1)
    psq_l f30, 0x78(r1), 0, 0
    lfd f30, 0x70(r1)
    lmw r24, 0x50(r1)
    lwz r0, 0x94(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}

asm void fn_8015C5C0() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stfd f31, 0x90(r1)
    psq_st f31, 0x98(r1), 0, 0
    stfd f30, 0x80(r1)
    psq_st f30, 0x88(r1), 0, 0
    stfd f29, 0x70(r1)
    psq_st f29, 0x78(r1), 0, 0
    stfd f28, 0x60(r1)
    psq_st f28, 0x68(r1), 0, 0
    stmw r24, 0x40(r1)
    lwz r9, 0xf0(r3)
    lis r4, lbl_80243C00@ha
    addi r31, r4, lbl_80243C00@l
    lis r4, 0x4330
    slwi r0, r9, 2
    lfs f1, 0x3c(r3)
    addi r8, r31, 0xa6c
    lfs f0, 0x40(r3)
    lwzx r7, r8, r0
    fctiwz f4, f1
    fctiwz f3, f0
    lwz r6, 0xa0(r3)
    xoris r5, r7, 0x8000
    stw r4, 0x20(r1)
    lwz r4, 0x14(r6)
    stw r5, 0x24(r1)
    lfd f2, lbl_8027B498(r2)
    cmpwi r4, 0x0
    lfd f0, 0x20(r1)
    lfs f1, lbl_8027B4E4(r2)
    fsubs f2, f0, f2
    stfd f4, 0x10(r1)
    lfs f0, lbl_8027B480(r2)
    stfd f3, 0x18(r1)
    fdivs f30, f2, f1
    lwz r28, 0x14(r1)
    lwz r27, 0x1c(r1)
    fmuls f0, f0, f30
    fctiwz f0, f0
    stfd f0, 0x28(r1)
    lwz r26, 0x2c(r1)
    beq lbl_8015CB00
    cmpwi r9, 0x0
    bne lbl_8015C680
    li r29, 0x1
    b lbl_8015C6B8
lbl_8015C680:
    cmpwi r9, 0x1
    bne lbl_8015C690
    li r29, 0x3
    b lbl_8015C6B8
lbl_8015C690:
    cmpwi r9, 0x2
    bne lbl_8015C6A0
    li r29, 0x5
    b lbl_8015C6B8
lbl_8015C6A0:
    cmpwi r9, 0x3
    bne lbl_8015C6B8
    lwz r4, 0x18(r6)
    li r29, 0x7
    cmpwi r4, 0x4
    bne lbl_8015CB00
lbl_8015C6B8:
    cmpwi r7, 0x14
    bge lbl_8015C6E0
    lis r4, lbl_80222FB0@ha
    addi r4, r4, lbl_80222FB0@l
    lha r4, 0x0(r4)
    cmpwi r4, 0x0
    bne lbl_8015C6E0
    lwzx r4, r8, r0
    addi r4, r4, 0x1
    stwx r4, r8, r0
lbl_8015C6E0:
    lis r5, lbl_802261D8@ha
    lis r4, lbl_80213CEC@ha
    addi r6, r5, lbl_802261D8@l
    addi r5, r31, 0xa84
    add r6, r6, r0
    addi r4, r4, lbl_80213CEC@l
    lwz r30, 0x2220(r6)
    lwzx r5, r5, r0
    lwz r6, 0x260(r30)
    lwzx r7, r4, r0
    subf r6, r6, r5
    lwz r8, 0x25c(r30)
    subf r7, r7, r5
    cmpw r7, r6
    subf r10, r8, r5
    bge lbl_8015C748
    lwz r7, 0x1c(r30)
    cmpwi r7, 0x27
    bne lbl_8015C73C
    subf r8, r10, r5
    mr r7, r10
    stwx r8, r4, r0
    b lbl_8015C748
lbl_8015C73C:
    subf r8, r6, r5
    mr r7, r6
    stwx r8, r4, r0
lbl_8015C748:
    lwz r9, 0x128(r30)
    rlwinm. r8, r9, 0, 14, 16
    beq lbl_8015C75C
    rlwinm. r8, r9, 0, 13, 13
    beq lbl_8015C7F4
lbl_8015C75C:
    lis r8, lbl_80222FB0@ha
    addi r8, r8, lbl_80222FB0@l
    lha r8, 0x0(r8)
    cmpwi r8, 0x0
    bne lbl_8015C7F4
    lwz r8, 0x1c(r30)
    cmpwi r8, 0x27
    bne lbl_8015C7B0
    cmpw r10, r7
    bge lbl_8015C7E0
    lwzx r8, r4, r0
    subi r7, r7, 0x1
    cmpw r10, r7
    addi r8, r8, 0x1
    stwx r8, r4, r0
    bge lbl_8015C7E0
    lwzx r8, r4, r0
    subi r7, r7, 0x1
    addi r8, r8, 0x1
    stwx r8, r4, r0
    b lbl_8015C7E0
lbl_8015C7B0:
    cmpw r6, r7
    bge lbl_8015C7E0
    lwzx r8, r4, r0
    subi r7, r7, 0x1
    cmpw r6, r7
    addi r8, r8, 0x1
    stwx r8, r4, r0
    bge lbl_8015C7E0
    lwzx r8, r4, r0
    subi r7, r7, 0x1
    addi r8, r8, 0x1
    stwx r8, r4, r0
lbl_8015C7E0:
    cmpw r7, r6
    bge lbl_8015C7F4
    li r8, 0x0
    mr r7, r6
    stwx r8, r4, r0
lbl_8015C7F4:
    lis r9, 0x4330
    xoris r8, r5, 0x8000
    xoris r4, r6, 0x8000
    stw r9, 0x28(r1)
    lwz r0, 0xc0(r3)
    xoris r5, r7, 0x8000
    stw r4, 0x2c(r1)
    addi r3, r31, 0x35c
    lfd f5, lbl_8027B498(r2)
    li r4, 0x5
    lfd f0, 0x28(r1)
    stw r8, 0x24(r1)
    fsubs f3, f0, f5
    lfs f0, lbl_8027B490(r2)
    stw r9, 0x20(r1)
    fsubs f29, f0, f30
    lfs f2, lbl_8027B560(r2)
    lfd f0, 0x20(r1)
    stw r5, 0x1c(r1)
    fsubs f0, f0, f5
    stw r9, 0x18(r1)
    fmr f1, f29
    lfd f4, 0x18(r1)
    fdivs f31, f3, f0
    stw r8, 0x14(r1)
    stw r9, 0x10(r1)
    lfd f3, 0x10(r1)
    stw r0, 0x8(r1)
    fmuls f0, f2, f31
    fsubs f4, f4, f5
    fsubs f3, f3, f5
    fmuls f0, f0, f30
    fdivs f28, f4, f3
    fmuls f2, f2, f28
    fctiwz f0, f0
    fctiwz f2, f2
    stfd f0, 0x38(r1)
    stfd f2, 0x30(r1)
    lwz r24, 0x3c(r1)
    lwz r25, 0x34(r1)
    bl fn_8015BA1C
    li r3, 0x85
    li r4, 0x0
    bl init_tpl
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    addi r3, r28, 0x2d
    subi r0, r27, 0x14
    extsh r3, r3
    extsh r4, r0
    bl fn_80084BB4
    neg r0, r26
    li r4, 0x28
    extsh r3, r0
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    lwz r3, 0x8(r1)
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    addi r3, r31, 0x35c
    bl fn_800849CC
    li r3, 0x1000
    bl fn_80084C0C
    lwz r0, 0x260(r30)
    cmpwi r0, -0x1
    beq lbl_8015CAA8
    cmpwi r25, 0x0
    beq lbl_8015CA00
    lfs f0, lbl_8027B490(r2)
    fcmpu cr0, f0, f30
    bne lbl_8015CA00
    fsubs f28, f0, f28
    slwi r0, r29, 5
    addi r26, r31, 0x35c
    li r4, 0x0
    add r26, r26, r0
    fadds f1, f29, f28
    mr r3, r26
    bl fn_8015BA1C
    li r3, 0x85
    li r4, 0x0
    bl init_tpl
    li r3, 0x2
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    addi r0, r28, 0x2d
    lis r3, 0x4330
    xoris r4, r0, 0x8000
    subi r0, r27, 0xf
    stw r4, 0x3c(r1)
    fsubs f2, f30, f28
    lfd f1, lbl_8027B498(r2)
    extsh r4, r0
    stw r3, 0x38(r1)
    lfs f3, lbl_8027B560(r2)
    lfd f0, 0x38(r1)
    fsubs f0, f0, f1
    fnmsubs f0, f3, f2, f0
    fctiwz f0, f0
    stfd f0, 0x30(r1)
    lwz r0, 0x34(r1)
    extsh r3, r0
    bl fn_80084BB4
    xoris r3, r25, 0x8000
    lis r0, 0x4330
    stw r3, 0x2c(r1)
    li r4, 0x1a
    lfd f1, lbl_8027B498(r2)
    stw r0, 0x28(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f1
    fmuls f0, f0, f30
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r3, 0x24(r1)
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    lwz r3, 0x8(r1)
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    mr r3, r26
    bl fn_800849CC
    li r3, 0x1000
    bl fn_80084C0C
lbl_8015CA00:
    lfs f0, lbl_8027B490(r2)
    cmpwi r24, 0x0
    fnmsubs f1, f30, f31, f0
    beq lbl_8015CA1C
    lfs f0, lbl_8027B564(r2)
    fcmpo cr0, f0, f1
    bge lbl_8015CA24
lbl_8015CA1C:
    li r24, 0x2
    lfs f1, lbl_8027B564(r2)
lbl_8015CA24:
    addi r0, r29, 0x1
    addi r25, r31, 0x35c
    slwi r0, r0, 5
    li r4, 0x5
    add r25, r25, r0
    mr r3, r25
    bl fn_8015BA1C
    li r3, 0x85
    li r4, 0x0
    bl init_tpl
    li r3, 0x1
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    addi r3, r28, 0x2d
    subi r0, r27, 0xf
    extsh r3, r3
    extsh r4, r0
    bl fn_80084BB4
    neg r0, r24
    li r4, 0x1a
    extsh r3, r0
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    lwz r3, 0x8(r1)
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    mr r3, r25
    bl fn_800849CC
    li r3, 0x1000
    bl fn_80084C0C
lbl_8015CAA8:
    li r3, 0x85
    li r4, 0x2
    bl init_tpl2
    li r3, 0x7
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    addi r0, r28, 0x31
    extsh r4, r27
    extsh r3, r0
    bl fn_80084BB4
    li r3, 0x0
    li r4, 0x0
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    lwz r3, 0x8(r1)
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    li r3, 0x1000
    bl fn_80084C0C
lbl_8015CB00:
    psq_l f31, 0x98(r1), 0, 0
    lfd f31, 0x90(r1)
    psq_l f30, 0x88(r1), 0, 0
    lfd f30, 0x80(r1)
    psq_l f29, 0x78(r1), 0, 0
    lfd f29, 0x70(r1)
    psq_l f28, 0x68(r1), 0, 0
    lfd f28, 0x60(r1)
    lmw r24, 0x40(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_8015CB34() {
    nofralloc
    stwu r1, -0xe0(r1)
    mflr r0
    stw r0, 0xe4(r1)
    stfd f31, 0xd0(r1)
    psq_st f31, 0xd8(r1), 0, 0
    stfd f30, 0xc0(r1)
    psq_st f30, 0xc8(r1), 0, 0
    stfd f29, 0xb0(r1)
    psq_st f29, 0xb8(r1), 0, 0
    stmw r14, 0x68(r1)
    mr r27, r3
    lis r3, 0x5555
    lwz r8, 0xf0(r27)
    addi r0, r3, 0x5556
    lfs f1, 0x3c(r27)
    lis r4, lbl_802261D8@ha
    mulhw r6, r0, r8
    lfs f0, 0x40(r27)
    fctiwz f1, f1
    lwz r3, 0xa0(r27)
    fctiwz f0, f0
    lis r7, lbl_80243C00@ha
    srwi r5, r6, 31
    lwz r0, 0x10(r3)
    add r26, r6, r5
    addi r3, r4, lbl_802261D8@l
    slwi r21, r26, 2
    stfd f1, 0x10(r1)
    add r3, r3, r21
    cmpwi r0, 0x1
    stfd f0, 0x18(r1)
    mulli r0, r26, 0x3
    lwz r3, 0x2220(r3)
    addi r25, r7, lbl_80243C00@l
    lwz r29, 0x14(r1)
    li r31, 0x0
    lwz r28, 0x1c(r1)
    lwz r15, 0x34(r3)
    subf r18, r0, r8
    bne lbl_8015CC00
    lwz r0, 0x94(r15)
    subfic r4, r0, 0x3
    subi r0, r4, 0x1
    add r3, r18, r0
    divw r0, r3, r4
    mullw r0, r0, r4
    subf r0, r0, r3
    slwi r0, r0, 2
    add r3, r15, r0
    lwz r17, 0xbc(r3)
    b lbl_8015CC0C
lbl_8015CC00:
    slwi r0, r18, 2
    add r3, r15, r0
    lwz r17, 0xbc(r3)
lbl_8015CC0C:
    cmpwi r26, 0x0
    bne lbl_8015CC1C
    li r31, 0x1
    b lbl_8015CC28
lbl_8015CC1C:
    cmpwi r26, 0x1
    bne lbl_8015CC28
    li r31, -0x1
lbl_8015CC28:
    lis r4, lbl_80213CD4@ha
    lwz r3, 0xc0(r27)
    slwi r22, r18, 3
    lis r0, 0x4330
    addi r4, r4, lbl_80213CD4@l
    stw r0, 0x18(r1)
    lwzx r0, r4, r22
    mulli r4, r31, 0x1a
    lfd f2, lbl_8027B498(r2)
    cmpwi r26, 0x0
    xoris r0, r0, 0x8000
    lfs f0, lbl_8027B548(r2)
    stw r0, 0x1c(r1)
    subf r29, r4, r29
    clrlwi r30, r3, 24
    lfd f1, 0x18(r1)
    li r14, -0x1
    stw r3, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f30, f1, f0
    bne lbl_8015CC80
    li r14, 0x1
lbl_8015CC80:
    addi r0, r18, 0x6
    li r3, 0x84
    subfic r24, r0, 0x8
    mr r4, r24
    bl init_tpl
    li r3, 0x4
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    subf r3, r14, r29
    addi r0, r28, 0x4
    extsh r3, r3
    extsh r4, r0
    bl fn_80084BB4
    slwi r0, r31, 7
    li r4, 0x0
    extsh r3, r0
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    mulli r0, r18, 0x19
    subfic r0, r0, 0xb4
    mullw r0, r30, r0
    srawi r0, r0, 8
    addze r3, r0
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    li r3, 0x1000
    bl fn_80084C0C
    mr r4, r24
    li r3, 0x84
    bl init_tpl2
    li r3, 0x5
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    mulli r3, r31, 0x86
    addi r0, r28, 0x8
    extsh r4, r0
    add r16, r29, r3
    extsh r3, r16
    bl fn_80084BB4
    li r3, 0x0
    li r4, 0x0
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    mulli r0, r30, 0xb4
    srawi r0, r0, 8
    addze r3, r0
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    li r3, 0x1000
    bl fn_80084C0C
    cmpwi r26, 0x0
    li r14, -0x1
    bne lbl_8015CD70
    li r14, 0x1
lbl_8015CD70:
    slwi r0, r18, 2
    add r15, r15, r0
    lwz r3, 0xbc(r15)
    lwz r0, 0x260(r3)
    cmpwi r0, -0x1
    beq lbl_8015D254
    lwz r4, 0x28c(r17)
    lis r3, 0x4330
    lwz r0, 0x8(r1)
    xoris r4, r4, 0x8000
    stw r3, 0x18(r1)
    lfd f3, lbl_8027B498(r2)
    srwi r19, r0, 24
    stw r4, 0x1c(r1)
    lfs f1, lbl_8027B540(r2)
    lfd f2, 0x18(r1)
    lfs f0, lbl_8027B490(r2)
    fsubs f2, f2, f3
    fdivs f31, f2, f1
    fcmpo cr0, f0, f31
    bge lbl_8015CDCC
    fmr f31, f0
    b lbl_8015CDDC
lbl_8015CDCC:
    lfs f0, lbl_8027B4CC(r2)
    fcmpo cr0, f31, f0
    bge lbl_8015CDDC
    fmr f31, f0
lbl_8015CDDC:
    mulli r17, r26, 0x60
    slwi r18, r18, 5
    fmr f1, f31
    addi r0, r25, 0x56c
    li r4, 0x2
    add r23, r17, r18
    add r23, r0, r23
    mr r3, r23
    bl fn_8015BA1C
    mr r4, r24
    li r3, 0x84
    bl init_tpl
    li r3, 0x4
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    subf r0, r14, r29
    addi r4, r28, 0x4
    stw r0, 0x60(r1)
    extsh r3, r0
    extsh r4, r4
    bl fn_80084BB4
    xoris r3, r31, 0x8000
    lis r0, 0x4330
    stw r3, 0x1c(r1)
    li r4, 0x0
    lfs f0, lbl_8027B568(r2)
    stw r0, 0x18(r1)
    lfd f1, lbl_8027B498(r2)
    fmuls f2, f0, f31
    lfd f0, 0x18(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r3, 0x14(r1)
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    slwi r14, r19, 8
    slwi r20, r19, 16
    or r0, r30, r14
    slwi r19, r19, 24
    or r0, r20, r0
    or r3, r19, r0
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    mr r3, r23
    bl fn_800849CC
    li r3, 0x1000
    bl fn_80084C0C
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    bne lbl_8015CF30
    mulli r6, r26, 0x18
    addi r4, r25, 0x47c
    add r5, r6, r22
    lwzx r3, r4, r5
    addi r0, r3, 0x2
    stwx r0, r4, r5
    lwzx r0, r4, r5
    cmpwi r0, 0x3f
    blt lbl_8015CEE8
    li r0, 0x0
    stwx r0, r4, r5
lbl_8015CEE8:
    addi r0, r25, 0x47c
    add r0, r0, r6
    add r4, r0, r22
    lwzu r0, 0x4(r4)
    cmpwi r0, 0xa
    bgt lbl_8015CF0C
    lwz r3, 0x0(r4)
    addi r0, r3, 0x1
    stw r0, 0x0(r4)
lbl_8015CF0C:
    addi r4, r25, 0xa5c
    lwzx r3, r4, r21
    addi r0, r3, 0x2
    stwx r0, r4, r21
    lwzx r0, r4, r21
    cmpwi r0, 0x200
    ble lbl_8015CF30
    li r0, 0x0
    stwx r0, r4, r21
lbl_8015CF30:
    lfs f0, lbl_8027B490(r2)
    fcmpo cr0, f0, f31
    cror eq, lt, eq
    bne lbl_8015D254
    addi r3, r25, 0xa5c
    lwzx r0, r3, r21
    cmpwi r0, 0x100
    bge lbl_8015CF78
    xoris r3, r0, 0x8000
    lis r0, 0x4330
    stw r3, 0x1c(r1)
    lfd f2, lbl_8027B498(r2)
    stw r0, 0x18(r1)
    lfs f0, lbl_8027B548(r2)
    lfd f1, 0x18(r1)
    fsubs f1, f1, f2
    fmuls f2, f1, f0
    b lbl_8015CFA0
lbl_8015CF78:
    subfic r3, r0, 0x200
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    stw r0, 0x10(r1)
    lfd f2, lbl_8027B498(r2)
    stw r3, 0x14(r1)
    lfs f0, lbl_8027B548(r2)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f2, f1, f0
lbl_8015CFA0:
    lfs f0, lbl_8027B54C(r2)
    mr r4, r24
    lfs f1, lbl_8027B53C(r2)
    li r3, 0x84
    fmuls f0, f0, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r21, 0x24(r1)
    bl init_tpl
    li r3, 0x8
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    lwz r0, 0x60(r1)
    addi r4, r28, 0x4
    extsh r4, r4
    extsh r3, r0
    bl fn_80084BB4
    mulli r0, r31, 0x7e
    li r4, 0x0
    extsh r3, r0
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    mullw r0, r21, r30
    srawi r0, r0, 8
    addze r0, r0
    or r0, r14, r0
    or r0, r20, r0
    or r3, r19, r0
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    mr r3, r23
    bl fn_800849CC
    li r3, 0x1026
    bl fn_80084C0C
    mulli r3, r26, 0x18
    addi r4, r25, 0x47c
    lis r0, 0x4330
    lfd f2, lbl_8027B498(r2)
    stw r0, 0x28(r1)
    addi r0, r25, 0x4ac
    add r3, r4, r3
    add r14, r17, r18
    add r3, r3, r22
    lfs f0, lbl_8027B550(r2)
    lwz r5, 0x4(r3)
    add r14, r0, r14
    mr r3, r14
    li r4, 0x4
    xoris r0, r5, 0x8000
    stw r0, 0x2c(r1)
    lfd f1, 0x28(r1)
    fsubs f1, f1, f2
    fdivs f29, f1, f0
    fmr f1, f29
    bl fn_8015BA1C
    mr r4, r24
    li r3, 0x84
    bl init_tpl2
    li r3, 0x5
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    lfs f0, lbl_8027B490(r2)
    addi r0, r28, 0x7
    lfs f2, lbl_8027B550(r2)
    extsh r3, r16
    fsubs f1, f0, f29
    lfs f0, lbl_8027B56C(r2)
    fnmsubs f0, f2, f1, f0
    fctiwz f0, f0
    stfd f0, 0x30(r1)
    lwz r4, 0x34(r1)
    subf r17, r4, r0
    extsh r4, r17
    bl fn_80084BB4
    lfs f0, lbl_8027B570(r2)
    li r3, 0x0
    fmuls f29, f0, f29
    fctiwz f0, f29
    stfd f0, 0x38(r1)
    lwz r4, 0x3c(r1)
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    lwz r3, 0x8(r1)
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    mr r3, r14
    bl fn_800849CC
    li r3, 0x1000
    bl fn_80084C0C
    lfs f0, lbl_8027B574(r2)
    mr r4, r24
    li r3, 0x84
    fmuls f0, f0, f30
    fctiwz f0, f0
    stfd f0, 0x40(r1)
    lwz r18, 0x44(r1)
    bl init_tpl2
    li r3, 0x5
    li r4, 0x2
    li r5, 0x2
    bl fn_80084C84
    extsh r3, r16
    extsh r4, r17
    bl fn_80084BB4
    fctiwz f0, f29
    li r3, 0x0
    stfd f0, 0x48(r1)
    lwz r4, 0x4c(r1)
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    mulli r0, r30, 0x7f
    slwi r3, r18, 8
    slwi r4, r18, 16
    slwi r5, r18, 24
    srawi r0, r0, 8
    addze r0, r0
    or r0, r3, r0
    or r0, r4, r0
    or r3, r5, r0
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    mr r3, r14
    bl fn_800849CC
    li r3, 0x1026
    bl fn_80084C0C
    lfs f0, lbl_8027B578(r2)
    mr r4, r24
    subfic r19, r21, 0xff
    li r3, 0x84
    fmuls f0, f0, f30
    fctiwz f0, f0
    stfd f0, 0x50(r1)
    lwz r18, 0x54(r1)
    bl init_tpl2
    li r3, 0x5
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    extsh r3, r16
    extsh r4, r17
    bl fn_80084BB4
    fctiwz f0, f29
    li r3, 0x0
    stfd f0, 0x58(r1)
    lwz r4, 0x5c(r1)
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    mullw r0, r19, r30
    slwi r3, r18, 8
    slwi r4, r18, 16
    slwi r5, r18, 24
    srawi r0, r0, 8
    addze r0, r0
    or r0, r3, r0
    or r0, r4, r0
    or r3, r5, r0
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    mr r3, r14
    bl fn_800849CC
    li r3, 0x1000
    bl fn_80084C0C
lbl_8015D254:
    mr r4, r24
    li r3, 0x84
    bl init_tpl2
    li r3, 0x7
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    mulli r3, r31, 0x30
    lis r0, 0x4330
    stw r0, 0x58(r1)
    lfd f3, lbl_8027B498(r2)
    xoris r0, r3, 0x8000
    lfs f4, 0x3c(r27)
    stw r0, 0x5c(r1)
    lfs f1, 0x40(r27)
    lfd f2, 0x58(r1)
    lfs f0, lbl_8027B57C(r2)
    fsubs f2, f2, f3
    fadds f0, f1, f0
    fadds f1, f4, f2
    fctiwz f0, f0
    fctiwz f1, f1
    stfd f0, 0x48(r1)
    stfd f1, 0x50(r1)
    lwz r4, 0x4c(r1)
    lwz r3, 0x54(r1)
    bl fn_80084BB4
    mulli r0, r31, 0x9e
    li r4, 0x0
    extsh r3, r0
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    lwz r3, 0x8(r1)
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    li r3, 0x1000
    bl fn_80084C0C
    lwz r3, 0xbc(r15)
    lwz r0, 0x260(r3)
    cmpwi r0, -0x1
    beq lbl_8015D398
    lfs f0, lbl_8027B490(r2)
    fcmpo cr0, f0, f31
    cror eq, lt, eq
    bne lbl_8015D380
    mr r4, r24
    li r3, 0x82
    bl init_tpl2
    mulli r0, r26, 0x18
    addi r4, r25, 0x47c
    li r3, 0x4
    add r0, r0, r22
    lwzx r0, r4, r0
    srawi r0, r0, 3
    addze r0, r0
    clrlwi r4, r0, 24
    mr r5, r4
    bl fn_80084C84
    mulli r3, r31, 0x85
    subi r0, r28, 0x9
    extsh r4, r0
    add r0, r29, r3
    extsh r3, r0
    bl fn_80084BB4
    li r3, 0x0
    bl fn_80084B8C
    lwz r3, 0x8(r1)
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    li r3, 0x1026
    bl fn_80084C0C
    b lbl_8015D398
lbl_8015D380:
    mulli r0, r26, 0x18
    addi r3, r25, 0x47c
    li r4, 0x0
    add r0, r3, r0
    add r3, r0, r22
    stw r4, 0x4(r3)
lbl_8015D398:
    psq_l f31, 0xd8(r1), 0, 0
    lfd f31, 0xd0(r1)
    psq_l f30, 0xc8(r1), 0, 0
    lfd f30, 0xc0(r1)
    psq_l f29, 0xb8(r1), 0, 0
    lfd f29, 0xb0(r1)
    lmw r14, 0x68(r1)
    lwz r0, 0xe4(r1)
    mtlr r0
    addi r1, r1, 0xe0
    blr
}

asm void fn_8015D3C4() {
    nofralloc
    cmpwi r3, 0x1
    blelr
    cmpwi r3, 0x2
    bne lbl_8015D414
    mulli r6, r4, 0xc
    lis r4, lbl_80213C50@ha
    lis r3, lbl_80244684@ha
    addi r5, r4, lbl_80213C50@l
    addi r3, r3, lbl_80244684@l
    lwzx r10, r5, r6
    add r7, r5, r6
    lwzx r9, r3, r6
    add r8, r3, r6
    lwz r4, 0x4(r7)
    lwz r0, 0x4(r8)
    stwx r4, r5, r6
    stwx r0, r3, r6
    stw r10, 0x4(r7)
    stw r9, 0x4(r8)
    blr
lbl_8015D414:
    cmpwi r3, 0x3
    bnelr
    cmpwi r5, 0x0
    bne lbl_8015D474
    mulli r6, r4, 0xc
    lis r4, lbl_80213C50@ha
    lis r3, lbl_80244684@ha
    addi r5, r4, lbl_80213C50@l
    addi r3, r3, lbl_80244684@l
    lwzx r10, r5, r6
    add r7, r5, r6
    lwzx r9, r3, r6
    add r8, r3, r6
    lwz r4, 0x4(r7)
    lwz r0, 0x4(r8)
    stwx r4, r5, r6
    stwx r0, r3, r6
    lwz r3, 0x8(r7)
    lwz r0, 0x8(r8)
    stw r3, 0x4(r7)
    stw r0, 0x4(r8)
    stw r10, 0x8(r7)
    stw r9, 0x8(r8)
    blr
lbl_8015D474:
    mulli r6, r4, 0xc
    lis r4, lbl_80213C50@ha
    lis r3, lbl_80244684@ha
    addi r5, r4, lbl_80213C50@l
    addi r3, r3, lbl_80244684@l
    lwzx r10, r5, r6
    add r7, r5, r6
    lwzx r9, r3, r6
    add r8, r3, r6
    lwz r4, 0x8(r7)
    lwz r0, 0x8(r8)
    stwx r4, r5, r6
    stwx r0, r3, r6
    lwz r3, 0x4(r7)
    lwz r0, 0x4(r8)
    stw r3, 0x8(r7)
    stw r0, 0x8(r8)
    stw r10, 0x4(r7)
    stw r9, 0x4(r8)
    blr
}

asm void fn_8015D4C4() {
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
    stmw r16, 0x50(r1)
    mr r16, r3
    lis r5, 0x4330
    lwz r7, 0xf0(r3)
    lis r3, lbl_80243C00@ha
    addi r26, r3, lbl_80243C00@l
    lis r3, 0x5555
    slwi r6, r7, 2
    lfs f1, 0x3c(r16)
    addi r4, r26, 0xa6c
    addi r0, r3, 0x5556
    lwzx r4, r4, r6
    mulhw r3, r0, r7
    lfs f0, 0x40(r16)
    fctiwz f8, f1
    xoris r6, r4, 0x8000
    stw r5, 0x30(r1)
    fctiwz f7, f0
    stw r6, 0x34(r1)
    srwi r0, r3, 31
    lfd f6, lbl_8027B498(r2)
    add r4, r3, r0
    lfd f0, 0x30(r1)
    mulli r0, r4, 0x3
    stw r6, 0x2c(r1)
    li r28, 0x0
    fsubs f0, f0, f6
    lfs f5, lbl_8027B580(r2)
    stw r5, 0x28(r1)
    lfs f1, lbl_8027B4E4(r2)
    subf r20, r0, r7
    lfd f4, 0x28(r1)
    fsubs f3, f0, f5
    lfs f2, lbl_8027B584(r2)
    fsubs f0, f4, f6
    stw r6, 0x24(r1)
    lwz r6, 0xa0(r16)
    subfic r3, r20, 0x3
    stw r5, 0x20(r1)
    fdivs f31, f0, f1
    lfs f1, lbl_8027B588(r2)
    lfd f4, 0x20(r1)
    lwz r0, 0x14(r6)
    stfd f8, 0x10(r1)
    lfs f0, lbl_8027B58C(r2)
    fdivs f28, f3, f2
    stfd f7, 0x18(r1)
    cmpw r3, r0
    lwz r30, 0x14(r1)
    lwz r29, 0x1c(r1)
    fsubs f2, f4, f6
    fmuls f1, f1, f31
    fmuls f0, f0, f28
    fdivs f29, f2, f5
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x38(r1)
    stfd f0, 0x40(r1)
    lwz r18, 0x3c(r1)
    lwz r17, 0x44(r1)
    bgt lbl_8015DD3C
    cmpwi r4, 0x1
    mr r22, r20
    beq lbl_8015D614
    bge lbl_8015D628
    cmpwi r4, 0x0
    bge lbl_8015D600
    b lbl_8015D628
lbl_8015D600:
    lfs f30, lbl_8027B490(r2)
    li r19, 0x0
    li r31, 0x4
    li r28, 0x5c
    b lbl_8015D628
lbl_8015D614:
    lfs f30, lbl_8027B56C(r2)
    neg r18, r18
    li r19, 0x1
    li r31, 0x6
    li r28, -0x5c
lbl_8015D628:
    lis r3, lbl_802261D8@ha
    lwz r0, 0x10(r6)
    addi r3, r3, lbl_802261D8@l
    slwi r25, r19, 2
    add r3, r3, r25
    cmpwi r0, 0x0
    lwz r3, 0x2220(r3)
    lwz r27, 0x34(r3)
    beq lbl_8015D6B0
    lwz r0, 0xc(r6)
    cmpwi r0, 0x0
    bne lbl_8015D684
    lwz r0, 0x94(r27)
    subfic r4, r0, 0x3
    subi r0, r4, 0x1
    add r3, r20, r0
    divw r0, r3, r4
    mullw r0, r0, r4
    subf r22, r0, r3
    slwi r0, r22, 2
    add r3, r27, r0
    lwz r21, 0xbc(r3)
    b lbl_8015D6BC
lbl_8015D684:
    lwz r0, 0x94(r27)
    subfic r4, r0, 0x3
    addi r0, r4, 0x1
    add r3, r20, r0
    divw r0, r3, r4
    mullw r0, r0, r4
    subf r22, r0, r3
    slwi r0, r22, 2
    add r3, r27, r0
    lwz r21, 0xbc(r3)
    b lbl_8015D6BC
lbl_8015D6B0:
    slwi r0, r20, 2
    add r3, r27, r0
    lwz r21, 0xbc(r3)
lbl_8015D6BC:
    lwz r0, 0xc0(r16)
    cmpwi r20, 0x0
    stw r0, 0x8(r1)
    bne lbl_8015D748
    lwz r0, 0x1c(r21)
    la r24, lbl_80276A08(r13)
    la r23, lbl_802769F0(r13)
    stwx r0, r24, r25
    lwzx r3, r23, r25
    lwzx r0, r24, r25
    cmpw r3, r0
    beq lbl_8015D734
    cmpwi r3, -0x1
    beq lbl_8015D734
    la r3, lbl_80276A10(r13)
    lwz r6, 0x94(r27)
    lwzx r0, r3, r25
    cmpw r6, r0
    beq lbl_8015D71C
    lwz r5, 0xa0(r16)
    mr r4, r19
    subfic r3, r6, 0x4
    lwz r5, 0xc(r5)
    bl fn_8015D3C4
lbl_8015D71C:
    lwz r3, 0xa0(r16)
    mr r4, r19
    lwz r0, 0x94(r27)
    lwz r5, 0xc(r3)
    subfic r3, r0, 0x3
    bl fn_8015D3C4
lbl_8015D734:
    lwzx r0, r24, r25
    la r3, lbl_80276A10(r13)
    stwx r0, r23, r25
    lwz r0, 0x94(r27)
    stwx r0, r3, r25
lbl_8015D748:
    lwz r0, 0xf0(r16)
    addi r6, r26, 0xa6c
    slwi r5, r0, 2
    lwzx r4, r6, r5
    cmpwi r4, 0x14
    bge lbl_8015D778
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    bne lbl_8015D778
    addi r0, r4, 0x1
    stwx r0, r6, r5
lbl_8015D778:
    lfs f0, lbl_8027B490(r2)
    fcmpo cr0, f0, f29
    bge lbl_8015D788
    fmr f29, f0
lbl_8015D788:
    lfs f0, lbl_8027B4BC(r2)
    fcmpo cr0, f28, f0
    bge lbl_8015D798
    fmr f28, f0
lbl_8015D798:
    lfs f0, lbl_8027B4BC(r2)
    fcmpo cr0, f0, f28
    bge lbl_8015D930
    cmpwi r19, 0x0
    bne lbl_8015D7D8
    addi r0, r19, 0x2
    lfs f0, lbl_8027B490(r2)
    mulli r3, r0, 0x60
    slwi r0, r20, 5
    fsubs f1, f0, f28
    addi r5, r26, 0x62c
    li r4, 0x5
    add r3, r3, r0
    add r3, r5, r3
    bl fn_8015BA1C
    b lbl_8015D7FC
lbl_8015D7D8:
    addi r0, r19, 0x2
    fmr f1, f28
    mulli r3, r0, 0x60
    slwi r0, r20, 5
    addi r5, r26, 0x62c
    li r4, 0x1
    add r3, r3, r0
    add r3, r5, r3
    bl fn_8015BA1C
lbl_8015D7FC:
    mulli r4, r19, 0xc
    lis r3, lbl_80213C68@ha
    lwz r5, 0x1c(r21)
    addi r3, r3, lbl_80213C68@l
    lwzx r0, r3, r4
    cmpw r5, r0
    bne lbl_8015D820
    li r22, 0x0
    b lbl_8015D848
lbl_8015D820:
    add r3, r3, r4
    lwz r0, 0x4(r3)
    cmpw r5, r0
    bne lbl_8015D838
    li r22, 0x1
    b lbl_8015D848
lbl_8015D838:
    lwz r0, 0x8(r3)
    cmpw r5, r0
    bne lbl_8015D848
    li r22, 0x2
lbl_8015D848:
    slwi r3, r22, 1
    addi r0, r20, 0x6
    add r3, r19, r3
    addi r3, r3, 0x96
    subfic r4, r0, 0x8
    clrlwi r3, r3, 16
    bl init_tpl
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    xoris r0, r30, 0x8000
    lis r3, 0x4330
    stw r0, 0x44(r1)
    subi r0, r29, 0xf
    lfd f1, lbl_8027B498(r2)
    extsh r4, r0
    stw r3, 0x40(r1)
    lfs f2, lbl_8027B590(r2)
    lfd f0, 0x40(r1)
    fsubs f0, f0, f1
    fmadds f0, f2, f30, f0
    fctiwz f0, f0
    stfd f0, 0x38(r1)
    lwz r3, 0x3c(r1)
    bl fn_80084BB4
    neg r3, r17
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    stw r0, 0x30(r1)
    lfd f1, lbl_8027B498(r2)
    li r4, 0x1a
    stw r3, 0x34(r1)
    lfd f0, 0x30(r1)
    fsubs f0, f0, f1
    fmuls f0, f0, f30
    fctiwz f0, f0
    stfd f0, 0x28(r1)
    lwz r3, 0x2c(r1)
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    lwz r0, 0x8(r1)
    clrlwi r0, r0, 24
    oris r3, r0, 0xffff
    ori r3, r3, 0xff00
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    addi r3, r19, 0x2
    slwi r0, r20, 5
    mulli r3, r3, 0x60
    addi r4, r26, 0x62c
    add r3, r3, r0
    add r3, r4, r3
    bl fn_800849CC
    li r3, 0x1000
    bl fn_80084C0C
lbl_8015D930:
    mulli r3, r19, 0x60
    lfs f0, lbl_8027B490(r2)
    slwi r24, r20, 5
    addi r0, r26, 0x62c
    fsubs f1, f0, f31
    add r23, r3, r24
    add r23, r0, r23
    li r4, 0x5
    mr r3, r23
    bl fn_8015BA1C
    addi r0, r20, 0x6
    li r3, 0x84
    subfic r25, r0, 0x8
    mr r4, r25
    bl init_tpl
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    xoris r0, r30, 0x8000
    lis r3, 0x4330
    stw r0, 0x44(r1)
    subi r0, r29, 0x16
    lfd f1, lbl_8027B498(r2)
    extsh r4, r0
    stw r3, 0x40(r1)
    lfs f2, lbl_8027B594(r2)
    lfd f0, 0x40(r1)
    fsubs f0, f0, f1
    fmadds f0, f2, f30, f0
    fctiwz f0, f0
    stfd f0, 0x38(r1)
    lwz r3, 0x3c(r1)
    bl fn_80084BB4
    neg r0, r18
    li r4, 0x26
    extsh r3, r0
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    lwz r3, 0x8(r1)
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    mr r3, r23
    bl fn_800849CC
    li r3, 0x1000
    bl fn_80084C0C
    mulli r0, r19, 0x3
    lis r3, lbl_80213C50@ha
    addi r7, r26, 0xa84
    lwz r4, 0x25c(r21)
    addi r5, r3, lbl_80213C50@l
    lwz r8, 0x260(r21)
    mulli r6, r19, 0xc
    add r0, r20, r0
    slwi r3, r20, 2
    slwi r0, r0, 2
    lwzx r0, r7, r0
    add r7, r5, r6
    lwzx r5, r7, r3
    subf r9, r4, r0
    subf r4, r8, r0
    subf r5, r5, r0
    cmpw r5, r9
    bge lbl_8015DA44
    subf r6, r9, r0
    mr r5, r9
    stwx r6, r7, r3
lbl_8015DA44:
    lwz r8, 0x128(r21)
    rlwinm. r6, r8, 0, 14, 16
    beq lbl_8015DA58
    rlwinm. r6, r8, 0, 13, 13
    beq lbl_8015DAB0
lbl_8015DA58:
    lis r6, lbl_80222FB0@ha
    addi r6, r6, lbl_80222FB0@l
    lha r6, 0x0(r6)
    cmpwi r6, 0x0
    bne lbl_8015DAB0
    cmpw r9, r5
    bge lbl_8015DA9C
    lwzx r6, r7, r3
    subi r5, r5, 0x1
    cmpw r9, r5
    addi r6, r6, 0x1
    stwx r6, r7, r3
    bge lbl_8015DA9C
    lwzx r6, r7, r3
    subi r5, r5, 0x1
    addi r6, r6, 0x1
    stwx r6, r7, r3
lbl_8015DA9C:
    cmpw r5, r4
    bge lbl_8015DAB0
    li r6, 0x0
    mr r5, r4
    stwx r6, r7, r3
lbl_8015DAB0:
    lis r7, 0x4330
    xoris r6, r0, 0x8000
    xoris r0, r4, 0x8000
    stw r7, 0x40(r1)
    xoris r4, r5, 0x8000
    add r3, r27, r3
    stw r0, 0x44(r1)
    lfd f4, lbl_8027B498(r2)
    lfd f0, 0x40(r1)
    stw r6, 0x3c(r1)
    fsubs f2, f0, f4
    lwz r3, 0xbc(r3)
    stw r7, 0x38(r1)
    lwz r0, 0x260(r3)
    lfd f0, 0x38(r1)
    stw r4, 0x34(r1)
    cmpwi r0, -0x1
    fsubs f0, f0, f4
    lfs f1, lbl_8027B598(r2)
    stw r7, 0x30(r1)
    lfd f3, 0x30(r1)
    fdivs f31, f2, f0
    stw r6, 0x2c(r1)
    stw r7, 0x28(r1)
    lfd f2, 0x28(r1)
    fmuls f0, f1, f31
    fsubs f3, f3, f4
    fsubs f2, f2, f4
    fmuls f0, f0, f29
    fdivs f2, f3, f2
    fmuls f1, f1, f2
    fmuls f0, f30, f0
    fmuls f1, f1, f30
    fctiwz f0, f0
    fctiwz f1, f1
    stfd f0, 0x18(r1)
    stfd f1, 0x20(r1)
    lwz r18, 0x1c(r1)
    lwz r17, 0x24(r1)
    beq lbl_8015DD3C
    lfs f1, lbl_8027B490(r2)
    lwz r0, 0x8(r1)
    fcmpu cr0, f1, f29
    srwi r27, r0, 24
    bne lbl_8015DC68
    mulli r3, r31, 0x60
    fsubs f0, f1, f29
    fsubs f28, f1, f2
    addi r0, r26, 0x62c
    li r4, 0x0
    add r23, r3, r24
    add r23, r0, r23
    fadds f1, f0, f28
    mr r3, r23
    bl fn_8015BA1C
    mr r4, r25
    li r3, 0x84
    bl init_tpl
    li r3, 0x2
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    add r0, r30, r28
    lis r3, 0x4330
    xoris r4, r0, 0x8000
    subi r0, r29, 0xd
    stw r4, 0x44(r1)
    fsubs f0, f29, f28
    lfs f2, lbl_8027B598(r2)
    extsh r4, r0
    stw r3, 0x40(r1)
    lfd f1, lbl_8027B498(r2)
    fmuls f2, f2, f0
    lfd f0, 0x40(r1)
    fsubs f0, f0, f1
    fnmsubs f0, f30, f2, f0
    fctiwz f0, f0
    stfd f0, 0x38(r1)
    lwz r0, 0x3c(r1)
    extsh r3, r0
    bl fn_80084BB4
    xoris r3, r17, 0x8000
    lis r0, 0x4330
    stw r3, 0x34(r1)
    li r4, 0x17
    lfd f1, lbl_8027B498(r2)
    stw r0, 0x30(r1)
    lfd f0, 0x30(r1)
    fsubs f0, f0, f1
    fmuls f0, f0, f29
    fctiwz f0, f0
    stfd f0, 0x28(r1)
    lwz r3, 0x2c(r1)
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    lwz r3, 0x8(r1)
    slwi r0, r27, 8
    slwi r4, r27, 16
    rlwimi r0, r3, 0, 24, 31
    slwi r3, r27, 24
    or r0, r4, r0
    or r3, r3, r0
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    mr r3, r23
    bl fn_800849CC
    li r3, 0x1000
    bl fn_80084C0C
lbl_8015DC68:
    lfs f0, lbl_8027B490(r2)
    cmpwi r18, 0x0
    fnmsubs f1, f29, f31, f0
    beq lbl_8015DC84
    lfs f0, lbl_8027B564(r2)
    fcmpo cr0, f0, f1
    bge lbl_8015DC9C
lbl_8015DC84:
    lfs f0, lbl_8027B510(r2)
    lfs f1, lbl_8027B564(r2)
    fmuls f0, f0, f30
    fctiwz f0, f0
    stfd f0, 0x40(r1)
    lwz r18, 0x44(r1)
lbl_8015DC9C:
    addi r0, r31, 0x1
    li r4, 0x5
    mulli r3, r0, 0x60
    addi r0, r26, 0x62c
    add r16, r3, r24
    add r16, r0, r16
    mr r3, r16
    bl fn_8015BA1C
    mr r4, r25
    li r3, 0x84
    bl init_tpl
    li r3, 0x1
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    add r3, r30, r28
    subi r0, r29, 0xd
    extsh r3, r3
    extsh r4, r0
    bl fn_80084BB4
    neg r0, r18
    li r4, 0x17
    extsh r3, r0
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    lwz r3, 0x8(r1)
    slwi r0, r27, 8
    slwi r4, r27, 16
    rlwimi r0, r3, 0, 24, 31
    slwi r3, r27, 24
    or r0, r4, r0
    or r3, r3, r0
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    mr r3, r16
    bl fn_800849CC
    li r3, 0x1000
    bl fn_80084C0C
lbl_8015DD3C:
    psq_l f31, 0xc8(r1), 0, 0
    lfd f31, 0xc0(r1)
    psq_l f30, 0xb8(r1), 0, 0
    lfd f30, 0xb0(r1)
    psq_l f29, 0xa8(r1), 0, 0
    lfd f29, 0xa0(r1)
    psq_l f28, 0x98(r1), 0, 0
    lfd f28, 0x90(r1)
    lmw r16, 0x50(r1)
    lwz r0, 0xd4(r1)
    mtlr r0
    addi r1, r1, 0xd0
    blr
}

asm void fn_8015DD70() {
    nofralloc
    stwu r1, -0x90(r1)
    mflr r0
    stw r0, 0x94(r1)
    stfd f31, 0x80(r1)
    psq_st f31, 0x88(r1), 0, 0
    stmw r20, 0x50(r1)
    lfs f1, 0x3c(r3)
    lis r4, lbl_80243C00@ha
    lfs f0, 0x40(r3)
    addi r31, r4, lbl_80243C00@l
    fctiwz f1, f1
    lwz r0, 0xc0(r3)
    fctiwz f0, f0
    lwz r25, 0xf0(r3)
    stw r0, 0x8(r1)
    clrlwi r20, r0, 24
    stfd f1, 0x10(r1)
    cmpwi r25, 0x0
    li r23, 0x0
    stfd f0, 0x18(r1)
    lwz r22, 0x14(r1)
    lwz r21, 0x1c(r1)
    beq lbl_8015DDD4
    cmpwi r25, 0x3
    bne lbl_8015DDDC
lbl_8015DDD4:
    li r23, 0x1
    b lbl_8015DDE8
lbl_8015DDDC:
    cmpwi r25, 0x1
    bne lbl_8015DDE8
    li r23, -0x1
lbl_8015DDE8:
    cmpwi r25, 0x0
    beq lbl_8015DDF8
    cmpwi r25, 0x3
    bne lbl_8015DE00
lbl_8015DDF8:
    li r24, -0x5d
    b lbl_8015DE04
lbl_8015DE00:
    li r24, 0x5d
lbl_8015DE04:
    li r3, 0x83
    li r4, 0x4
    bl init_tpl
    li r3, 0x4
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    add r3, r22, r24
    subi r0, r21, 0x3
    extsh r3, r3
    extsh r4, r0
    bl fn_80084BB4
    mulli r26, r23, 0x9e
    li r4, 0x0
    extsh r3, r26
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    mulli r0, r20, 0xb4
    srawi r0, r0, 8
    addze r27, r0
    mr r3, r27
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    li r3, 0x1000
    bl fn_80084C0C
    li r3, 0x83
    li r4, 0x4
    bl init_tpl2
    li r3, 0x5
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    mulli r3, r23, 0x4d
    addi r0, r21, 0x5
    extsh r4, r0
    add r24, r22, r3
    extsh r3, r24
    bl fn_80084BB4
    li r3, 0x0
    li r4, 0x0
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    mr r3, r27
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    li r3, 0x1000
    bl fn_80084C0C
    cmpwi r25, 0x0
    beq lbl_8015DEE0
    cmpwi r25, 0x3
    bne lbl_8015DEE8
lbl_8015DEE0:
    li r27, -0x5d
    b lbl_8015DEEC
lbl_8015DEE8:
    li r27, 0x5d
lbl_8015DEEC:
    srwi r3, r25, 31
    clrlwi r0, r25, 31
    xor r0, r0, r3
    lis r4, lbl_802261D8@ha
    subf r30, r3, r0
    lis r0, 0x4330
    addi r3, r4, lbl_802261D8@l
    stw r0, 0x18(r1)
    slwi r28, r30, 2
    lfd f3, lbl_8027B498(r2)
    add r3, r3, r28
    lfs f1, lbl_8027B540(r2)
    lwz r3, 0x2220(r3)
    lfs f0, lbl_8027B490(r2)
    lwz r0, 0x28c(r3)
    xoris r0, r0, 0x8000
    stw r0, 0x1c(r1)
    lfd f2, 0x18(r1)
    fsubs f2, f2, f3
    fdivs f31, f2, f1
    fcmpo cr0, f0, f31
    bge lbl_8015DF4C
    fmr f31, f0
    b lbl_8015DF5C
lbl_8015DF4C:
    lfs f0, lbl_8027B4CC(r2)
    fcmpo cr0, f31, f0
    bge lbl_8015DF5C
    fmr f31, f0
lbl_8015DF5C:
    fmr f1, f31
    slwi r25, r30, 5
    addi r29, r31, 0x97c
    li r4, 0x2
    add r29, r29, r25
    mr r3, r29
    bl fn_8015BA1C
    li r3, 0x83
    li r4, 0x4
    bl init_tpl
    li r3, 0x4
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    add r27, r22, r27
    subi r0, r21, 0x3
    extsh r3, r27
    extsh r4, r0
    bl fn_80084BB4
    xoris r3, r23, 0x8000
    lis r0, 0x4330
    stw r3, 0x1c(r1)
    li r4, 0x0
    lfs f0, lbl_8027B59C(r2)
    stw r0, 0x18(r1)
    lfd f1, lbl_8027B498(r2)
    fmuls f2, f0, f31
    lfd f0, 0x18(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r3, 0x14(r1)
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    lwz r3, 0x8(r1)
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    mr r3, r29
    bl fn_800849CC
    li r3, 0x1000
    bl fn_80084C0C
    lfs f0, lbl_8027B490(r2)
    fcmpo cr0, f0, f31
    cror eq, lt, eq
    bne lbl_8015E40C
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    bne lbl_8015E098
    slwi r5, r30, 3
    addi r4, r31, 0x92c
    lwzx r3, r4, r5
    addi r0, r3, 0x2
    stwx r0, r4, r5
    lwzx r0, r4, r5
    cmpwi r0, 0x3f
    blt lbl_8015E054
    li r0, 0x0
    stwx r0, r4, r5
lbl_8015E054:
    addi r0, r31, 0x92c
    add r4, r0, r5
    lwzu r0, 0x4(r4)
    cmpwi r0, 0xa
    bgt lbl_8015E074
    lwz r3, 0x0(r4)
    addi r0, r3, 0x1
    stw r0, 0x0(r4)
lbl_8015E074:
    addi r4, r31, 0xa5c
    lwzx r3, r4, r28
    addi r0, r3, 0x6
    stwx r0, r4, r28
    lwzx r0, r4, r28
    cmpwi r0, 0x200
    ble lbl_8015E098
    li r0, 0x0
    stwx r0, r4, r28
lbl_8015E098:
    addi r3, r31, 0xa5c
    lwzx r0, r3, r28
    cmpwi r0, 0x100
    bge lbl_8015E0D0
    xoris r3, r0, 0x8000
    lis r0, 0x4330
    stw r3, 0x1c(r1)
    lfd f2, lbl_8027B498(r2)
    stw r0, 0x18(r1)
    lfs f0, lbl_8027B548(r2)
    lfd f1, 0x18(r1)
    fsubs f1, f1, f2
    fmuls f2, f1, f0
    b lbl_8015E0F8
lbl_8015E0D0:
    subfic r3, r0, 0x200
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    stw r0, 0x10(r1)
    lfd f2, lbl_8027B498(r2)
    stw r3, 0x14(r1)
    lfs f0, lbl_8027B548(r2)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f2, f1, f0
lbl_8015E0F8:
    lfs f0, lbl_8027B54C(r2)
    li r3, 0x83
    lfs f1, lbl_8027B53C(r2)
    li r4, 0x4
    fmuls f0, f0, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r28, 0x24(r1)
    bl init_tpl
    li r3, 0xb
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    subi r0, r21, 0x3
    extsh r3, r27
    extsh r4, r0
    bl fn_80084BB4
    extsh r3, r26
    li r4, 0x0
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    mullw r0, r28, r20
    srawi r0, r0, 8
    addze r0, r0
    oris r3, r0, 0xffff
    ori r3, r3, 0xff00
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    mr r3, r29
    bl fn_800849CC
    li r3, 0x1026
    bl fn_80084C0C
    addi r0, r31, 0x92c
    slwi r27, r30, 3
    add r3, r0, r27
    lis r0, 0x4330
    lwz r3, 0x4(r3)
    addi r26, r31, 0x93c
    add r26, r26, r25
    stw r0, 0x28(r1)
    xoris r0, r3, 0x8000
    lfd f2, lbl_8027B498(r2)
    stw r0, 0x2c(r1)
    mr r3, r26
    lfs f0, lbl_8027B550(r2)
    li r4, 0x4
    lfd f1, 0x28(r1)
    fsubs f1, f1, f2
    fdivs f31, f1, f0
    fmr f1, f31
    bl fn_8015BA1C
    li r3, 0x83
    li r4, 0x4
    bl init_tpl2
    li r3, 0x5
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    lfs f0, lbl_8027B490(r2)
    extsh r3, r24
    lfs f2, lbl_8027B558(r2)
    fsubs f1, f0, f31
    lfs f0, lbl_8027B5A0(r2)
    fmadds f0, f2, f1, f0
    fctiwz f0, f0
    stfd f0, 0x30(r1)
    lwz r0, 0x34(r1)
    add r25, r21, r0
    extsh r4, r25
    bl fn_80084BB4
    lfs f0, lbl_8027B5A4(r2)
    li r3, 0x0
    fmuls f31, f0, f31
    fctiwz f0, f31
    stfd f0, 0x38(r1)
    lwz r4, 0x3c(r1)
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    lwz r3, 0x8(r1)
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    mr r3, r26
    bl fn_800849CC
    li r3, 0x1000
    bl fn_80084C0C
    li r3, 0x83
    li r4, 0x4
    bl init_tpl2
    li r3, 0x5
    li r4, 0x1
    li r5, 0x1
    bl fn_80084C84
    extsh r3, r24
    extsh r4, r25
    bl fn_80084BB4
    fctiwz f0, f31
    li r3, 0x0
    stfd f0, 0x40(r1)
    lwz r4, 0x44(r1)
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    mulli r0, r20, 0x7f
    srawi r0, r0, 8
    addze r0, r0
    oris r3, r0, 0x7f7f
    ori r3, r3, 0x7f00
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    mr r3, r26
    bl fn_800849CC
    li r3, 0x1026
    bl fn_80084C0C
    subfic r28, r28, 0xff
    li r3, 0x83
    li r4, 0x4
    bl init_tpl2
    li r3, 0x5
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    extsh r3, r24
    extsh r4, r25
    bl fn_80084BB4
    fctiwz f0, f31
    li r3, 0x0
    stfd f0, 0x48(r1)
    lwz r4, 0x4c(r1)
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    mullw r0, r28, r20
    srawi r0, r0, 8
    addze r0, r0
    oris r3, r0, 0xbfbf
    ori r3, r3, 0xbf00
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    mr r3, r26
    bl fn_800849CC
    li r3, 0x1000
    bl fn_80084C0C
    li r3, 0x83
    li r4, 0x4
    bl init_tpl2
    li r3, 0xa
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    extsh r3, r22
    extsh r4, r21
    bl fn_80084BB4
    mulli r0, r23, 0xc6
    li r4, 0x0
    extsh r3, r0
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    lwz r3, 0x8(r1)
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    li r3, 0x1000
    bl fn_80084C0C
    li r3, 0x82
    li r4, 0x4
    bl init_tpl2
    addi r4, r31, 0x92c
    li r3, 0x4
    lwzx r0, r4, r27
    srawi r0, r0, 3
    addze r0, r0
    clrlwi r4, r0, 24
    mr r5, r4
    bl fn_80084C84
    mulli r3, r23, 0x4c
    subi r0, r21, 0x10
    extsh r4, r0
    add r0, r22, r3
    extsh r3, r0
    bl fn_80084BB4
    li r3, 0x0
    bl fn_80084B8C
    lwz r3, 0x8(r1)
    bl set_rgba
    lfs f1, lbl_8027B5A8(r2)
    bl fn_80084AB0
    li r3, 0x1026
    bl fn_80084C0C
    b lbl_8015E478
lbl_8015E40C:
    li r3, 0x83
    li r4, 0x4
    bl init_tpl2
    li r3, 0xa
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    extsh r3, r22
    extsh r4, r21
    bl fn_80084BB4
    mulli r0, r23, 0xc6
    li r4, 0x0
    extsh r3, r0
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    lwz r3, 0x8(r1)
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    li r3, 0x1000
    bl fn_80084C0C
    addi r3, r31, 0x92c
    slwi r0, r30, 3
    add r3, r3, r0
    li r0, 0x0
    stw r0, 0x4(r3)
lbl_8015E478:
    psq_l f31, 0x88(r1), 0, 0
    lfd f31, 0x80(r1)
    lmw r20, 0x50(r1)
    lwz r0, 0x94(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}

asm void show_health_bars() {
    nofralloc
    stwu r1, -0xe0(r1)
    mflr r0
    stw r0, 0xe4(r1)
    stfd f31, 0xd0(r1)
    psq_st f31, 0xd8(r1), 0, 0
    stfd f30, 0xc0(r1)
    psq_st f30, 0xc8(r1), 0, 0
    stfd f29, 0xb0(r1)
    psq_st f29, 0xb8(r1), 0, 0
    stfd f28, 0xa0(r1)
    psq_st f28, 0xa8(r1), 0, 0
    stfd f27, 0x90(r1)
    psq_st f27, 0x98(r1), 0, 0
    stmw r19, 0x5c(r1)
    lis r4, lbl_80243C00@ha
    mr r19, r3
    addi r31, r4, lbl_80243C00@l
    lis r0, 0x4330
    lwz r4, 0xa6c(r31)
    li r20, 0x0
    lfs f1, 0x3c(r3)
    xoris r3, r4, 0x8000
    lfs f0, 0x40(r19)
    stw r3, 0x24(r1)
    fctiwz f4, f1
    fctiwz f3, f0
    lfd f2, lbl_8027B498(r2)
    stw r0, 0x20(r1)
    lfs f1, lbl_8027B4E4(r2)
    lfd f0, 0x20(r1)
    stfd f4, 0x10(r1)
    fsubs f2, f0, f2
    lfs f0, lbl_8027B5AC(r2)
    stfd f3, 0x18(r1)
    lwz r26, 0x14(r1)
    fdivs f28, f2, f1
    lwz r25, 0x1c(r1)
    fmuls f0, f0, f28
    fctiwz f0, f0
    stfd f0, 0x28(r1)
    lwz r21, 0x2c(r1)
    cmpwi r21, 0x0
    bne lbl_8015E544
    li r21, 0x1
lbl_8015E544:
    lwz r0, 0x10(r19)
    lwz r3, 0xc0(r19)
    cmpwi r0, 0x1
    stw r3, 0x8(r1)
    beq lbl_8015E588
    bge lbl_8015E568
    cmpwi r0, 0x0
    bge lbl_8015E574
    b lbl_8015E5B0
lbl_8015E568:
    cmpwi r0, 0x3
    bge lbl_8015E5B0
    b lbl_8015E5A0
lbl_8015E574:
    lfs f29, lbl_8027B490(r2)
    li r28, 0x0
    li r27, 0x1
    li r20, 0x60
    b lbl_8015E5B0
lbl_8015E588:
    lfs f29, lbl_8027B56C(r2)
    neg r21, r21
    li r28, 0x1
    li r27, 0x3
    li r20, -0x61
    b lbl_8015E5B0
lbl_8015E5A0:
    lfs f29, lbl_8027B490(r2)
    li r28, 0x1
    li r27, 0x3
    li r20, 0x60
lbl_8015E5B0:
    cmpwi r4, 0x14
    bge lbl_8015E5E0
    lfs f0, lbl_8027B490(r2)
    fcmpu cr0, f0, f29
    bne lbl_8015E5E0
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    bne lbl_8015E5E0
    lwz r3, 0xa6c(r31)
    addi r0, r3, 0x1
    stw r0, 0xa6c(r31)
lbl_8015E5E0:
    lfs f0, lbl_8027B490(r2)
    addi r3, r31, 0x9bc
    li r4, 0x0
    fsubs f31, f0, f28
    fmr f1, f31
    bl fn_8015BA1C
    lis r3, lbl_802261D8@ha
    slwi r30, r28, 2
    addi r0, r3, lbl_802261D8@l
    addi r29, r31, 0xa84
    add r28, r0, r30
    lwzu r6, 0x2220(r28)
    la r3, lbl_80276A00(r13)
    lwzx r5, r29, r30
    lwz r0, 0x260(r6)
    lwzx r4, r3, r30
    subf r24, r0, r5
    lwz r0, 0x25c(r6)
    subf r23, r4, r5
    cmpw r23, r24
    subf r7, r0, r5
    subf r22, r24, r23
    bge lbl_8015E664
    lwz r0, 0x1c(r6)
    cmpwi r0, 0x27
    bne lbl_8015E658
    subf r0, r7, r5
    mr r23, r7
    stwx r0, r3, r30
    b lbl_8015E664
lbl_8015E658:
    subf r0, r24, r5
    mr r23, r24
    stwx r0, r3, r30
lbl_8015E664:
    lwz r4, 0x128(r6)
    rlwinm. r0, r4, 0, 14, 16
    beq lbl_8015E678
    rlwinm. r0, r4, 0, 13, 13
    beq lbl_8015E6FC
lbl_8015E678:
    lis r4, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r4)
    cmpwi r0, 0x0
    bne lbl_8015E6FC
    lwz r0, 0x1c(r6)
    cmpwi r0, 0x27
    bne lbl_8015E6C8
    cmpw r7, r23
    bge lbl_8015E728
    lwzx r4, r3, r30
    subi r23, r23, 0x1
    cmpw r7, r23
    addi r0, r4, 0x1
    stwx r0, r3, r30
    bge lbl_8015E728
    lwzx r4, r3, r30
    subi r23, r23, 0x1
    addi r0, r4, 0x1
    stwx r0, r3, r30
    b lbl_8015E728
lbl_8015E6C8:
    cmpw r24, r23
    bge lbl_8015E728
    lwzx r4, r3, r30
    subi r23, r23, 0x1
    cmpw r24, r23
    addi r0, r4, 0x1
    stwx r0, r3, r30
    bge lbl_8015E728
    lwzx r4, r3, r30
    subi r23, r23, 0x1
    addi r0, r4, 0x1
    stwx r0, r3, r30
    b lbl_8015E728
lbl_8015E6FC:
    la r3, lbl_802769F8(r13)
    lwzx r0, r3, r30
    cmpw r22, r0
    beq lbl_8015E71C
    lwz r3, 0xa0(r19)
    li r0, 0x1
    stw r0, 0x8(r3)
    b lbl_8015E728
lbl_8015E71C:
    lwz r3, 0xa0(r19)
    li r0, 0x0
    stw r0, 0x8(r3)
lbl_8015E728:
    li r3, 0x83
    li r4, 0x2
    bl init_tpl
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    xoris r0, r26, 0x8000
    lis r3, 0x4330
    stw r0, 0x2c(r1)
    subi r0, r25, 0x1e
    lfs f3, lbl_8027B5B4(r2)
    extsh r4, r0
    stw r3, 0x28(r1)
    lfs f2, lbl_8027B5B0(r2)
    lfd f1, lbl_8027B498(r2)
    lfd f0, 0x28(r1)
    fnmsubs f2, f3, f28, f2
    fsubs f0, f0, f1
    fmadds f0, f2, f29, f0
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r3, 0x24(r1)
    bl fn_80084BB4
    extsh r3, r21
    li r4, 0x3c
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    lwz r3, 0x8(r1)
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    addi r3, r31, 0x9bc
    bl fn_800849CC
    li r3, 0x1000
    bl fn_80084C0C
    lwzx r3, r29, r30
    lis r6, 0x4330
    xoris r0, r24, 0x8000
    xoris r4, r23, 0x8000
    xoris r5, r3, 0x8000
    lwz r3, 0x0(r28)
    stw r0, 0x1c(r1)
    lwz r0, 0x260(r3)
    stw r6, 0x18(r1)
    lfd f4, lbl_8027B498(r2)
    cmpwi r0, -0x1
    lfd f0, 0x18(r1)
    stw r5, 0x14(r1)
    fsubs f2, f0, f4
    lfs f1, lbl_8027B5B8(r2)
    stw r6, 0x10(r1)
    lfd f0, 0x10(r1)
    stw r4, 0x34(r1)
    fsubs f0, f0, f4
    stw r6, 0x30(r1)
    lfd f3, 0x30(r1)
    fdivs f30, f2, f0
    stw r5, 0x3c(r1)
    stw r6, 0x38(r1)
    lfd f2, 0x38(r1)
    fmuls f0, f1, f30
    fsubs f3, f3, f4
    fsubs f2, f2, f4
    fmuls f0, f0, f28
    fdivs f2, f3, f2
    fmuls f1, f1, f2
    fmuls f0, f29, f0
    fmuls f1, f1, f29
    fctiwz f0, f0
    fmuls f1, f28, f1
    stfd f0, 0x48(r1)
    fctiwz f0, f1
    lwz r21, 0x4c(r1)
    stfd f0, 0x40(r1)
    lwz r23, 0x44(r1)
    beq lbl_8015E9E8
    cmpwi r23, 0x0
    beq lbl_8015E930
    lfs f0, lbl_8027B490(r2)
    fcmpu cr0, f0, f28
    bne lbl_8015E930
    fsubs f27, f0, f2
    slwi r0, r27, 5
    addi r19, r31, 0x9bc
    li r4, 0x0
    add r19, r19, r0
    fadds f1, f31, f27
    mr r3, r19
    bl fn_8015BA1C
    li r3, 0x83
    li r4, 0x3
    bl init_tpl
    li r3, 0x2
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    add r0, r26, r20
    lis r3, 0x4330
    xoris r4, r0, 0x8000
    subi r0, r25, 0x16
    stw r4, 0x4c(r1)
    fsubs f0, f28, f27
    lfs f2, lbl_8027B5B8(r2)
    extsh r4, r0
    stw r3, 0x48(r1)
    lfd f1, lbl_8027B498(r2)
    fmuls f2, f2, f0
    lfd f0, 0x48(r1)
    fsubs f0, f0, f1
    fnmsubs f0, f29, f2, f0
    fctiwz f0, f0
    stfd f0, 0x40(r1)
    lwz r0, 0x44(r1)
    extsh r3, r0
    bl fn_80084BB4
    extsh r3, r23
    li r4, 0x28
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    lwz r3, 0x8(r1)
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    mr r3, r19
    bl fn_800849CC
    li r3, 0x1000
    bl fn_80084C0C
lbl_8015E930:
    lfs f0, lbl_8027B490(r2)
    cmpwi r21, 0x0
    fnmsubs f1, f28, f30, f0
    beq lbl_8015E94C
    lfs f0, lbl_8027B564(r2)
    fcmpo cr0, f0, f1
    bge lbl_8015E964
lbl_8015E94C:
    lfs f0, lbl_8027B510(r2)
    lfs f1, lbl_8027B564(r2)
    fmuls f0, f0, f29
    fctiwz f0, f0
    stfd f0, 0x48(r1)
    lwz r21, 0x4c(r1)
lbl_8015E964:
    addi r0, r27, 0x1
    addi r19, r31, 0x9bc
    slwi r0, r0, 5
    li r4, 0x5
    add r19, r19, r0
    mr r3, r19
    bl fn_8015BA1C
    li r3, 0x83
    li r4, 0x3
    bl init_tpl
    li r3, 0x1
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    add r3, r26, r20
    subi r0, r25, 0x16
    extsh r3, r3
    extsh r4, r0
    bl fn_80084BB4
    neg r0, r21
    li r4, 0x28
    extsh r3, r0
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    lwz r3, 0x8(r1)
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    mr r3, r19
    bl fn_800849CC
    li r3, 0x1000
    bl fn_80084C0C
lbl_8015E9E8:
    li r3, 0x83
    li r4, 0x3
    bl init_tpl2
    li r3, 0x7
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    xoris r3, r26, 0x8000
    lis r0, 0x4330
    stw r3, 0x4c(r1)
    extsh r4, r25
    lfd f1, lbl_8027B498(r2)
    stw r0, 0x48(r1)
    lfs f2, lbl_8027B5BC(r2)
    lfd f0, 0x48(r1)
    fsubs f0, f0, f1
    fmadds f0, f2, f29, f0
    fctiwz f0, f0
    stfd f0, 0x40(r1)
    lwz r3, 0x44(r1)
    bl fn_80084BB4
    lfs f0, lbl_8027B5C0(r2)
    li r4, 0x0
    fmuls f0, f0, f29
    fctiwz f0, f0
    stfd f0, 0x38(r1)
    lwz r3, 0x3c(r1)
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    lwz r3, 0x8(r1)
    bl set_rgba
    lfs f1, lbl_8027B490(r2)
    bl fn_80084AB0
    li r3, 0x1000
    bl fn_80084C0C
    la r3, lbl_802769F8(r13)
    stwx r22, r3, r30
    psq_l f31, 0xd8(r1), 0, 0
    lfd f31, 0xd0(r1)
    psq_l f30, 0xc8(r1), 0, 0
    lfd f30, 0xc0(r1)
    psq_l f29, 0xb8(r1), 0, 0
    lfd f29, 0xb0(r1)
    psq_l f28, 0xa8(r1), 0, 0
    lfd f28, 0xa0(r1)
    psq_l f27, 0x98(r1), 0, 0
    lfd f27, 0x90(r1)
    lmw r19, 0x5c(r1)
    lwz r0, 0xe4(r1)
    mtlr r0
    addi r1, r1, 0xe0
    blr
}

asm void fn_8015EABC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r0, 0xec(r3)
    cmpwi r0, 0x1
    beq lbl_8015EAF8
    bge lbl_8015EAE4
    cmpwi r0, 0x0
    bge lbl_8015EAF0
    b lbl_8015EB04
lbl_8015EAE4:
    cmpwi r0, 0x3
    bge lbl_8015EB04
    b lbl_8015EB00
lbl_8015EAF0:
    bl fn_8015DD70
    b lbl_8015EB04
lbl_8015EAF8:
    bl fn_8015CB34
    b lbl_8015EB04
lbl_8015EB00:
    bl fn_8015BF44
lbl_8015EB04:
    bl fn_800849C0
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8015EB18() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r0, 0xec(r3)
    cmpwi r0, 0x2
    beq lbl_8015EC04
    bge lbl_8015EB4C
    cmpwi r0, 0x0
    beq lbl_8015EB58
    bge lbl_8015EBD0
    b lbl_8015EC30
lbl_8015EB4C:
    cmpwi r0, 0x4
    bge lbl_8015EC30
    b lbl_8015EB88
lbl_8015EB58:
    lwz r3, 0xa0(r31)
    lwz r0, 0x4(r3)
    cmpwi r0, 0x0
    bne lbl_8015EB7C
    li r3, 0x2
    bl fn_8015EE70
    lwz r3, 0xa0(r31)
    li r0, 0x1
    stw r0, 0x4(r3)
lbl_8015EB7C:
    mr r3, r31
    bl show_health_bars
    b lbl_8015EC30
lbl_8015EB88:
    lwz r3, 0xa0(r31)
    lwz r0, 0x4(r3)
    cmpwi r0, 0x0
    bne lbl_8015EBC4
    lwz r0, 0xf0(r31)
    cmpwi r0, 0x0
    bne lbl_8015EBB0
    li r3, 0x1
    bl fn_8015EE70
    b lbl_8015EBB8
lbl_8015EBB0:
    li r3, 0x3
    bl fn_8015EE70
lbl_8015EBB8:
    lwz r3, 0xa0(r31)
    li r0, 0x1
    stw r0, 0x4(r3)
lbl_8015EBC4:
    mr r3, r31
    bl show_health_bars
    b lbl_8015EC30
lbl_8015EBD0:
    lwz r3, 0xa0(r31)
    lwz r0, 0x4(r3)
    cmpwi r0, 0x0
    bne lbl_8015EBF0
    bl fn_8015ED84
    lwz r3, 0xa0(r31)
    li r0, 0x1
    stw r0, 0x4(r3)
lbl_8015EBF0:
    mr r3, r31
    bl fn_8015D4C4
    mr r3, r31
    bl fn_8015CB34
    b lbl_8015EC30
lbl_8015EC04:
    lwz r3, 0xa0(r31)
    lwz r0, 0x4(r3)
    cmpwi r0, 0x0
    bne lbl_8015EC28
    lwz r3, 0x18(r3)
    bl fn_8015EC48
    lwz r3, 0xa0(r31)
    li r0, 0x1
    stw r0, 0x4(r3)
lbl_8015EC28:
    mr r3, r31
    bl fn_8015C5C0
lbl_8015EC30:
    bl fn_800849C0
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8015EC48() {
    nofralloc
    cmpwi r3, 0x0
    li r4, 0x0
    blelr
    cmpwi r3, 0x8
    subi r8, r3, 0x8
    ble lbl_8015ED24
    addi r0, r8, 0x7
    lis r7, lbl_802261D8@ha
    lis r6, lbl_80244684@ha
    lis r5, lbl_8024466C@ha
    srwi r0, r0, 3
    addi r7, r7, lbl_802261D8@l
    addi r9, r6, lbl_80244684@l
    addi r10, r5, lbl_8024466C@l
    mtctr r0
    cmpwi r8, 0x0
    ble lbl_8015ED24
lbl_8015EC8C:
    lwz r5, 0x2220(r7)
    li r6, 0x1
    addi r4, r4, 0x8
    lwz r0, 0x27c(r5)
    stw r0, 0x0(r9)
    stw r6, 0x0(r10)
    lwz r5, 0x2224(r7)
    lwz r0, 0x27c(r5)
    stw r0, 0x4(r9)
    stw r6, 0x4(r10)
    lwz r5, 0x2228(r7)
    lwz r0, 0x27c(r5)
    stw r0, 0x8(r9)
    stw r6, 0x8(r10)
    lwz r5, 0x222c(r7)
    lwz r0, 0x27c(r5)
    stw r0, 0xc(r9)
    stw r6, 0xc(r10)
    lwz r5, 0x2230(r7)
    lwz r0, 0x27c(r5)
    stw r0, 0x10(r9)
    stw r6, 0x10(r10)
    lwz r5, 0x2234(r7)
    lwz r0, 0x27c(r5)
    stw r0, 0x14(r9)
    stw r6, 0x14(r10)
    lwz r5, 0x2238(r7)
    lwz r0, 0x27c(r5)
    stw r0, 0x18(r9)
    stw r6, 0x18(r10)
    lwz r5, 0x223c(r7)
    addi r7, r7, 0x20
    lwz r0, 0x27c(r5)
    stw r0, 0x1c(r9)
    addi r9, r9, 0x20
    stw r6, 0x1c(r10)
    addi r10, r10, 0x20
    bdnz lbl_8015EC8C
lbl_8015ED24:
    lis r7, lbl_802261D8@ha
    lis r6, lbl_80244684@ha
    lis r5, lbl_8024466C@ha
    slwi r8, r4, 2
    addi r7, r7, lbl_802261D8@l
    addi r6, r6, lbl_80244684@l
    addi r5, r5, lbl_8024466C@l
    subf r0, r4, r3
    add r7, r7, r8
    add r6, r6, r8
    add r8, r5, r8
    li r5, 0x1
    mtctr r0
    cmpw r4, r3
    bgelr
lbl_8015ED60:
    lwz r3, 0x2220(r7)
    addi r7, r7, 0x4
    lwz r0, 0x27c(r3)
    stw r0, 0x0(r6)
    addi r6, r6, 0x4
    stw r5, 0x0(r8)
    addi r8, r8, 0x4
    bdnz lbl_8015ED60
    blr
}

asm void fn_8015ED84() {
    nofralloc
    stwu r1, -0x30(r1)
    lis r6, lbl_802261D8@ha
    lis r4, lbl_80244684@ha
    lis r3, lbl_80213C50@ha
    stmw r25, 0x14(r1)
    lis r5, lbl_80213C68@ha
    addi r29, r3, lbl_80213C50@l
    lis r3, lbl_8024466C@ha
    addi r31, r5, lbl_80213C68@l
    li r0, 0x2
    addi r12, r6, lbl_802261D8@l
    addi r7, r4, lbl_80244684@l
    addi r5, r3, lbl_8024466C@l
    li r30, 0x0
    la r28, lbl_802769F0(r13)
    mtctr r0
lbl_8015EDC4:
    lwz r3, 0x2220(r12)
    li r0, -0x1
    mr r9, r31
    mr r10, r30
    lwz r25, 0x34(r3)
    mr r11, r29
    slwi r3, r30, 2
    li r27, 0x0
    stw r0, 0x0(r31)
    mr r8, r25
    li r6, 0x1
    li r4, 0x0
    stw r0, 0x4(r31)
    stw r0, 0x8(r31)
    b lbl_8015EE34
lbl_8015EE00:
    lwz r26, 0xbc(r8)
    addi r8, r8, 0x4
    addi r10, r10, 0x1
    addi r27, r27, 0x1
    lwz r0, 0x1c(r26)
    stw r0, 0x0(r9)
    addi r9, r9, 0x4
    lwz r0, 0x27c(r26)
    stw r4, 0x0(r11)
    addi r11, r11, 0x4
    stwx r0, r7, r3
    stwx r6, r5, r3
    addi r3, r3, 0x4
lbl_8015EE34:
    lwz r0, 0x94(r25)
    subfic r0, r0, 0x3
    cmpw r27, r0
    blt lbl_8015EE00
    li r0, -0x1
    addi r31, r31, 0xc
    stw r0, 0x0(r28)
    addi r30, r30, 0x3
    addi r29, r29, 0xc
    addi r28, r28, 0x4
    addi r12, r12, 0x4
    bdnz lbl_8015EDC4
    lmw r25, 0x14(r1)
    addi r1, r1, 0x30
    blr
}

asm void fn_8015EE70() {
    nofralloc
    cmpwi r3, 0x3
    bne lbl_8015EEB4
    lis r3, lbl_802261D8@ha
    lis r4, lbl_80244684@ha
    addi r5, r3, lbl_802261D8@l
    lis r3, lbl_8024466C@ha
    lwz r7, 0x2224(r5)
    addi r6, r4, lbl_80244684@l
    addi r3, r3, lbl_8024466C@l
    li r5, 0x0
    lwz r7, 0x27c(r7)
    la r4, lbl_802769F8(r13)
    li r0, 0x1
    stw r7, 0x4(r6)
    stw r5, 0x4(r4)
    stw r0, 0x4(r3)
    b lbl_8015F02C
lbl_8015EEB4:
    cmpwi r3, 0x0
    li r4, 0x0
    ble lbl_8015F02C
    cmpwi r3, 0x8
    subi r8, r3, 0x8
    ble lbl_8015EFBC
    addi r0, r8, 0x7
    lis r7, lbl_802261D8@ha
    lis r6, lbl_80244684@ha
    lis r5, lbl_8024466C@ha
    srwi r0, r0, 3
    addi r9, r7, lbl_802261D8@l
    addi r10, r6, lbl_80244684@l
    addi r12, r5, lbl_8024466C@l
    la r11, lbl_802769F8(r13)
    mtctr r0
    cmpwi r8, 0x0
    ble lbl_8015EFBC
lbl_8015EEFC:
    lwz r5, 0x2220(r9)
    li r7, 0x0
    li r6, 0x1
    addi r4, r4, 0x8
    lwz r0, 0x27c(r5)
    stw r0, 0x0(r10)
    stw r7, 0x0(r11)
    stw r6, 0x0(r12)
    lwz r5, 0x2224(r9)
    lwz r0, 0x27c(r5)
    stw r0, 0x4(r10)
    stw r7, 0x4(r11)
    stw r6, 0x4(r12)
    lwz r5, 0x2228(r9)
    lwz r0, 0x27c(r5)
    stw r0, 0x8(r10)
    stw r7, 0x8(r11)
    stw r6, 0x8(r12)
    lwz r5, 0x222c(r9)
    lwz r0, 0x27c(r5)
    stw r0, 0xc(r10)
    stw r7, 0xc(r11)
    stw r6, 0xc(r12)
    lwz r5, 0x2230(r9)
    lwz r0, 0x27c(r5)
    stw r0, 0x10(r10)
    stw r7, 0x10(r11)
    stw r6, 0x10(r12)
    lwz r5, 0x2234(r9)
    lwz r0, 0x27c(r5)
    stw r0, 0x14(r10)
    stw r7, 0x14(r11)
    stw r6, 0x14(r12)
    lwz r5, 0x2238(r9)
    lwz r0, 0x27c(r5)
    stw r0, 0x18(r10)
    stw r7, 0x18(r11)
    stw r6, 0x18(r12)
    lwz r5, 0x223c(r9)
    addi r9, r9, 0x20
    lwz r0, 0x27c(r5)
    stw r0, 0x1c(r10)
    addi r10, r10, 0x20
    stw r7, 0x1c(r11)
    addi r11, r11, 0x20
    stw r6, 0x1c(r12)
    addi r12, r12, 0x20
    bdnz lbl_8015EEFC
lbl_8015EFBC:
    lis r7, lbl_802261D8@ha
    lis r6, lbl_80244684@ha
    lis r5, lbl_8024466C@ha
    slwi r10, r4, 2
    addi r7, r7, lbl_802261D8@l
    addi r6, r6, lbl_80244684@l
    addi r5, r5, lbl_8024466C@l
    la r9, lbl_802769F8(r13)
    subf r0, r4, r3
    add r7, r7, r10
    add r8, r6, r10
    add r9, r9, r10
    add r10, r5, r10
    li r6, 0x0
    li r5, 0x1
    mtctr r0
    cmpw r4, r3
    bge lbl_8015F02C
lbl_8015F004:
    lwz r3, 0x2220(r7)
    addi r7, r7, 0x4
    lwz r0, 0x27c(r3)
    stw r0, 0x0(r8)
    addi r8, r8, 0x4
    stw r6, 0x0(r9)
    addi r9, r9, 0x4
    stw r5, 0x0(r10)
    addi r10, r10, 0x4
    bdnz lbl_8015F004
lbl_8015F02C:
    li r0, 0x0
    lis r4, lbl_80213C50@ha
    stwu r0, lbl_80213C50@l(r4)
    lis r3, lbl_8024466C@ha
    stw r0, 0xc(r4)
    stw r0, lbl_8024466C@l(r3)
    blr
}

#else
/* RKO (14/10/26 19:38) — T5.64: C del port de code_80156bfc.c, escrito desde el asm. El creador fn_80156BFC (esquema de
 * code_8014cb78.c: tarea de un pool, fn_80014F24, y GObj de dibujo que la lleva como datos de usuario, tipo 0x70, con un
 * liberador; su tarea fn_80156780 y su liberador call_zz_80014968_8 están en code_8014fdf0.c) y el manejador de proyectil
 * fn_80157B84 de la tabla lbl_80213490. Esta TU lleva parches de SCON4 en css_update_values y show_health_bars
 * (docs/scon4/inventory.csv); ninguna de las funciones de aquí los toca. */
#include "game/gobj.h"
#include "guest/ppcfp.h"
#include "guest/ppcint.h"
#include <string.h>

#define W32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define S32(p, o) (((gs32*)((u8*)(p) + (o)))->v)
#define S16(p, o) (((gs16*)((u8*)(p) + (o)))->v)
#define F32(p, o) (((gf32*)((u8*)(p) + (o)))->v)

void* fn_80014F24(int prio, void* fn, void* pool);
void fn_801D8520(HSD_GObj* gobj, void* cb, u8 gx_link, u8 priority);
void fn_801D8F38(HSD_GObj* gobj, u8 kind, void* remove, void* data);

/* RKO (14/10/26 19:38) — T5.64: fn_80156BFC, desde el asm: crea la cuerda entre dos huecos de modelo (ver fn_8015609C
 * en code_8014fdf0.c) para el manejador 01 de 0x2A/04 (fn_800E844C, code_800e657c.c). Tarea T (fn_80156780, prioridad
 * 0x10) del pool lbl_80277358 (NULL si no queda), GObj 0x8000 (p_link 0x1E) con el dibujo fn_80155DFC (gx_link 0x19,
 * prioridad 0xFF; stub) y T como datos con el liberador call_zz_80014968_8; T a 0 y, desde el descriptor d: +0xC
 * personaje (si lo hay), +0x8 GObj, +0x0 flags = d+0x0; sin el flag 0x400000, +0x1C/+0x20 = matrices de los huecos
 * d+0x34 de b y d+0x48 de c (fn_80114AE4, en crudo); +0x30 = 1.0, +0x24/+0x26 (s16) = d+0x4/+0x8, +0x2C = d+0xC,
 * +0x28 = d+0x30; fichero +0x10 = chr/kid/1002 (flag 0x100000), chr/tay/1002 (0x200000) o chr/cmn/1001;
 * +0x14/+0x18 = d+0x10/+0x14; +0x320/+0x32C = d+0x38/+0x4C ·0.1 (fmul doble + frsp); +0x338/+0x33C = d+0x18/+0x1C;
 * +0x340/+0x344/+0x34C = d+0x20/+0x24/+0x28 ·0.1; +0x348 = 0; +0x350/+0x354/+0x358 = d+0x2C/+0x44/+0x58, con +0x350
 * como mucho 0x20 (con signo). Devuelve T. */
extern gu32 lbl_80277358;          /* pool de tareas de fn_80156BFC (0x35C B) */
extern char lbl_80205188[];        /* .rodata: "chr/kid/1002", "chr/tay/1002", "chr/cmn/1001" (cada 0x10 B) */
extern const gf32 lbl_8027B2D0;    /* 0.0 */
extern const gf32 lbl_8027B2D4;    /* 1.0 */
extern const gf64 lbl_8027B328;    /* 0.1 (doble) */

void* fn_80114AE4(void* mp, s32 i);
void* fn_800710B0(char* path, u32 flags);
void fn_80155DFC(void* gobj, int pass);
s32 fn_80156780(void* data, u32 msg);
void call_zz_80014968_8(void* data);
void* fn_80156BFC(void* chr, void* mdl_b, void* mdl_c, void* desc);

/* x·0.1 en doble y redondeo a simple */
static inline f32 rope_01(f32 x) {
    return PPC_FRSP(lbl_8027B328.v * (f64)x);
}

void* fn_80156BFC(void* chr, void* mdl_b, void* mdl_c, void* desc) {
    u8* d = (u8*)desc;
    u8* t;
    HSD_GObj* g;
    s32 k;

    t = (u8*)fn_80014F24(0x10, GFNP(fn_80156780), DP(void, lbl_80277358.v));
    if (t == NULL) return NULL;
    g = fn_801D7D88(0x8000, 0x1E, 0);
    fn_801D8520(g, GFNP(fn_80155DFC), 0x19, 0xFF);
    fn_801D8F38(g, 0x70, GFNP(call_zz_80014968_8), t);
    memset(t, 0, 0x35C);
    if (chr != NULL) W32(t, 0xC) = GADDR(chr);
    W32(t, 0x8) = GADDR(g);
    W32(t, 0x0) = W32(d, 0x0);
    if (!(W32(t, 0x0) & 0x400000)) {
        W32(t, 0x1C) = GA_RAW(fn_80114AE4(mdl_b, (s32)W32(d, 0x34)));
        W32(t, 0x20) = GA_RAW(fn_80114AE4(mdl_c, (s32)W32(d, 0x48)));
    }
    F32(t, 0x30) = lbl_8027B2D4.v;
    S16(t, 0x24) = (s16)W32(d, 0x4);
    S16(t, 0x26) = (s16)W32(d, 0x8);
    W32(t, 0x2C) = W32(d, 0xC);
    W32(t, 0x28) = W32(d, 0x30);
    if (W32(t, 0x0) & 0x100000) {
        W32(t, 0x10) = GADDR(fn_800710B0(lbl_80205188, 0));
    } else if (W32(t, 0x0) & 0x200000) {
        W32(t, 0x10) = GADDR(fn_800710B0(lbl_80205188 + 0x10, 0));
    } else {
        W32(t, 0x10) = GADDR(fn_800710B0(lbl_80205188 + 0x20, 0));
    }
    W32(t, 0x14) = W32(d, 0x10);
    W32(t, 0x18) = W32(d, 0x14);
    for (k = 0; k < 3; k++) F32(t, 0x320 + 4 * k) = rope_01(F32(d, 0x38 + 4 * k));
    for (k = 0; k < 3; k++) F32(t, 0x32C + 4 * k) = rope_01(F32(d, 0x4C + 4 * k));
    W32(t, 0x338) = W32(d, 0x18);
    W32(t, 0x33C) = W32(d, 0x1C);
    F32(t, 0x340) = rope_01(F32(d, 0x20));
    F32(t, 0x344) = rope_01(F32(d, 0x24));
    F32(t, 0x348) = lbl_8027B2D0.v;
    F32(t, 0x34C) = rope_01(F32(d, 0x28));
    W32(t, 0x350) = W32(d, 0x2C);
    W32(t, 0x354) = W32(d, 0x44);
    W32(t, 0x358) = W32(d, 0x58);
    if (S32(t, 0x350) > 0x20) S32(t, 0x350) = 0x20;
    return t;
}
/* RKO (14/10/26 19:57) — T5.64: fn_80157B84, manejador de proyectil de la tabla lbl_80213490 (entrada 62), desde el asm.
 * Proyectil p (ver code_8015f048.c: +0xB8 estado, +0xC4 bloque w con +0x4 dueño, +0x14 modelo, +0x1C/+0x1E hueco,
 * +0x24/+0x28 ángulos, +0x2C/+0x30 relativos, +0x38 rapidez, +0x3C posición, +0x54 velocidad, +0x64 giro por frame,
 * +0x6C..+0x74 desplazamiento; +0x58 objeto de golpe, +0x68 rival alcanzado). Estados: 0 = colocar en el hueco del
 * dueño (o de su compañero +0x954/+0x40 con 0x200 en +0x9C), orientar el modelo con la traslación (como fn_8010B048 de
 * code_8010a6ac.c), lanzar, escala del modelo (0.5, 0.5, 0), fundido 1.0, hueco 0 del objeto de golpe y giros; 0xA =
 * crecer (x e y +0.05 hasta 1.0, z +0.1 hasta 1.5), con rival alcanzado y el bit 0 de su +0x144, evento de escena 0x18
 * (+0x860/+0x864 = dueño/rival) y se olvida, y avanzar; 0x28 = rebote al azar (velocidad hacia atrás, mitad de rapidez,
 * giro por frame −(40 + azar(0..19))°) → 0x29 = encoger hacia (1.5, 1.5, −0.5) y fundido −0.05 (fn_8010C47C),
 * fn_80107314; 0x3C = en el suelo (y = suelo + 0.1, encoger, matriz de giro fn_8010FB5C(2, (0, −1, 0)) al modelo y
 * fundido); 0xEF = espera; 0xF0/0xF1 = fin (-1, devuelve 1). Los int → float del asm (xoris + 0x4330…) son exactos en
 * doble y frsp redondea: (f32)(s32). */
#include "game/tsk.h"

extern u8 lbl_8022342C[];          /* GameState: +0x54/+0x58 evento de escena, +0x860/+0x864 sus personajes */
extern gu32 lbl_8027703C;          /* tabla de senos (0x4000 por vuelta; coseno = +0x1000) */
extern const gf32 lbl_8027B340;    /* 0.0 */
extern const gf32 lbl_8027B344;    /* 0.05 */
extern const gf32 lbl_8027B348;    /* 0.5 */
extern const gf32 lbl_8027B350;    /* 2π / 0x10000 */
extern const gf32 lbl_8027B358;    /* 0.25 */
extern const gf32 lbl_8027B35C;    /* 65536.0 */
extern const gf32 lbl_8027B360;    /* 0x10000 / 360 */
extern const gf32 lbl_8027B368;    /* 1.0 */
extern const gf32 lbl_8027B36C;    /* -0.05 */
extern const gf32 lbl_8027B378;    /* 0.52357 */
extern const gf32 lbl_8027B37C;    /* 1.5 */
extern const gf32 lbl_8027B380;    /* 0.1 */
extern const gf32 lbl_8027B384;    /* 0.2 */
extern const gf32 lbl_8027B388;    /* -0.5 */
extern const gf64 lbl_8027B390;    /* 0.1 (doble) */
extern const gf32 lbl_8027B398;    /* -1.0 */

u32 HSD_Rand(void);
f32 fn_80062090(void);
void* fn_80114B0C(void* ap, void* mp, s32 i, s32 alt);
void fn_8010C448(void* w);
void fn_8010C47C(void* w, f32 x, s32 both);
void fn_8010FB5C(f32* m, s32 n, f32* v);
s32 fn_80107314(u8* p);
void PSMTXIdentity(f32* m);
void PSMTXRotTrig(f32* m, char axis, f32 sinA, f32 cosA);
void PSMTXConcat(const f32* a, const f32* b, f32* ab);
void PSMTXTrans(f32* m, f32 x, f32 y, f32 z);
void PSMTXCopy(const f32* src, f32* dst);
void PSMTXMultVec(const f32* m, const void* src, void* dst);
s32 fn_80157B84(void* proj);

#define PJ_U32(a) (DP(gu32, (a))->v)
#define PJ_S32(a) (DP(gs32, (a))->v)
#define PJ_S16(a) (DP(gs16, (a))->v)
#define PJ_F32(a) (DP(gf32, (a))->v)
/* seno y coseno de la tabla (0x4000 por vuelta): índice (a + 2) >> 2 con signo, rlwinm 2,16,29 */
#define PJ_SIN(t, a) PJ_F32((t) + (((u32)((s32)((u32)(a) + 2u) >> 2) << 2) & 0xFFFC))
#define PJ_COS(t, a) PJ_F32((t) + ((((u32)((s32)((u32)(a) + 2u) >> 2) + 0x1000u) << 2) & 0xFFFC))
#define GS_U32(o) (((gu32*)(lbl_8022342C + (o)))->v)

/* estado 0x29: escala del modelo (mdl+0x3C, releído en cada componente como el asm) hacia (1.5, 1.5, −0.5) con
 * v −= k·(v − objetivo) (fnmsubs; k = 0.2 en x e y y 0.5 en z) */
static void pj57_shrink(u32 mdl) {
    u32 s;
    f32 v;

    s = PJ_U32(mdl + 0x3C);
    v = PJ_F32(s + 0x14);
    PJ_F32(s + 0x14) = PPC_FNMSUBS(lbl_8027B384.v, PPC_FSUBS(v, lbl_8027B37C.v), v);
    s = PJ_U32(mdl + 0x3C);
    v = PJ_F32(s + 0x18);
    PJ_F32(s + 0x18) = PPC_FNMSUBS(lbl_8027B384.v, PPC_FSUBS(v, lbl_8027B37C.v), v);
    s = PJ_U32(mdl + 0x3C);
    v = PJ_F32(s + 0x1C);
    PJ_F32(s + 0x1C) = PPC_FNMSUBS(lbl_8027B348.v, PPC_FSUBS(v, lbl_8027B388.v), v);
}

s32 fn_80157B84(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    u32 o = PJ_U32(p + 0xC8), mdl = PJ_U32(p + 0xD8), t = PJ_U32(p + 0x68);
    s32 st = PJ_S32(p + 0xB8);

    switch (st) {
    case 0: {
        u32 alt, src, q, j, tb, e, rel;
        gf32 m[12], r[12];
        s32 ang, d;
        f32 sn, cs, x, y, z;

        alt = PJ_U32(o + 0x954);
        if (alt == 0) alt = PJ_U32(o + 0x40);
        src = (PJ_U32(p + 0x9C) & 0x200) ? alt : o;
        q = PJ_U32(src + 0x114);
        j = GADDR(fn_80114B0C(DP(void, q), DP(void, PJ_U32(q + 0x3C)), PJ_S16(w + 0x1C), PJ_S16(w + 0x1E)));
        PSMTXIdentity((f32*)m);
        if (PJ_U32(p + 0x9C) & 0x400)
            ang = PJ_S32(w + 0x24);
        else
            ang = (s32)(PJ_U32(w + 0x24) - PJ_U32(o + 0x1B0));
        e = 0x4000u - PJ_U32(w + 0x28);
        tb = lbl_8027703C.v;
        PSMTXRotTrig((f32*)r, 0x58, PJ_SIN(tb, e), PJ_COS(tb, e));
        PSMTXConcat((f32*)r, (f32*)m, (f32*)m);
        tb = lbl_8027703C.v;
        PSMTXRotTrig((f32*)r, 0x59, PJ_SIN(tb, ang), PJ_COS(tb, ang));
        PSMTXConcat((f32*)r, (f32*)m, (f32*)m);
        tb = lbl_8027703C.v;
        sn = PJ_SIN(tb, ang);
        cs = PJ_COS(tb, ang);
        x = PPC_FADDS(PJ_F32(j + 0xC), PPC_FMADDS(PJ_F32(w + 0x6C), cs, PPC_FMULS(PJ_F32(w + 0x74), sn)));
        y = PPC_FADDS(PJ_F32(j + 0x1C), PJ_F32(w + 0x70));
        z = PPC_FADDS(PJ_F32(j + 0x2C), PPC_FMADDS(PJ_F32(w + 0x6C), -sn, PPC_FMULS(PJ_F32(w + 0x74), cs)));
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXTrans((f32*)r, x, y, z);
        PSMTXConcat((f32*)r, (f32*)m, (f32*)m);
        PSMTXCopy((f32*)m, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        rel = PJ_U32(w + 0x24) - PJ_U32(o + 0x1B0);
        e = PJ_U32(w + 0x28);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x54) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_SIN(tb, rel)), PJ_SIN(tb, e));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x58) = PPC_FMULS(PJ_F32(w + 0x38), -PJ_COS(tb, e));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x5C) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_COS(tb, rel)), PJ_SIN(tb, e));
        PJ_U32(w + 0x2C) = PJ_U32(w + 0x24) - PJ_U32(o + 0x1B0);
        PJ_U32(w + 0x30) = PJ_U32(w + 0x28);
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        {
            u32 s = PJ_U32(mdl + 0x3C);

            PJ_F32(s + 0x14) = lbl_8027B348.v;
            PJ_F32(s + 0x18) = lbl_8027B348.v;
            PJ_F32(s + 0x1C) = lbl_8027B340.v;
        }
        fn_8010C47C(DP(void, w), lbl_8027B368.v, 1);
        {
            u32 s = PJ_U32(PJ_U32(p + 0x58) + 0x3C);
            f32 z0 = lbl_8027B340.v;

            PJ_F32(s + 0x20) = z0;
            PJ_F32(s + 0x24) = z0;
            PJ_F32(s + 0x28) = z0;
            PJ_U32(s + 0x30) = PJ_U32(s + 0x20);
            PJ_U32(s + 0x34) = PJ_U32(s + 0x24);
            PJ_U32(s + 0x38) = PJ_U32(s + 0x28);
            PSMTXMultVec(DP(f32, j), DP(void, s + 0x30), DP(void, s + 0x30));
        }
        PJ_F32(w + 0x64) = lbl_8027B378.v;
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x38) = lbl_8027B340.v;
        d = (s32)((HSD_Rand() << 14) & 0x3FFFC000u) / 0x10000 - 0x2000;   /* rlwinm 14,2,17 + srawi/addze */
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x1A4) = PPC_FMULS(lbl_8027B350.v, (f32)d);
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x250) = lbl_8027B340.v;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x168) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x21C) |= 4;
        break;
    }
    case 0xA: {
        u32 s = PJ_U32(mdl + 0x3C);

        if (PJ_F32(s + 0x14) < lbl_8027B368.v) PJ_F32(s + 0x14) = PPC_FADDS(PJ_F32(s + 0x14), lbl_8027B344.v);
        s = PJ_U32(mdl + 0x3C);
        if (PJ_F32(s + 0x18) < lbl_8027B368.v) PJ_F32(s + 0x18) = PPC_FADDS(PJ_F32(s + 0x18), lbl_8027B344.v);
        s = PJ_U32(mdl + 0x3C);
        if (PJ_F32(s + 0x1C) < lbl_8027B37C.v) PJ_F32(s + 0x1C) = PPC_FADDS(PJ_F32(s + 0x1C), lbl_8027B380.v);
        if (t != 0 && (PJ_U32(t + 0x144) & 1)) {
            GS_U32(0x860) = o;
            GS_U32(0x864) = t;
            GS_U32(0x58) = 0x18;
            GS_U32(0x54) = PJ_U32(o + 0x4) + 1;
            TskSendMsgTOT(0x10, 0x800, 1);
            PJ_U32(p + 0x68) = 0;
        }
        fn_8010C448(DP(void, w));
        break;
    }
    case 0x28: {
        f32 sp = PPC_FMULS(lbl_8027B348.v, PJ_F32(w + 0x38)), k, f;
        s32 d = (s32)(((HSD_Rand() & 0xFFFFu) * 0x2AAAu) >> 16) - 0x1555;
        s32 a, n;
        u32 tb;

        PJ_F32(PJ_U32(mdl + 0x3C) + 0x38) = PPC_FMULS(lbl_8027B350.v, (f32)d);
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x1A4) = lbl_8027B340.v;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x168) |= 4;
        PJ_U32(w + 0x2C) = PJ_U32(w + 0x2C) + (u32)d;
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        k = PPC_FMULS(lbl_8027B358.v, (f32)(s32)HSD_Rand());
        a = PJ_S32(w + 0x2C);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x54) = PPC_FMULS(sp, PJ_SIN(tb, a));
        f = PPC_FDIVS(k, lbl_8027B35C.v);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x5C) = PPC_FMULS(sp, PJ_COS(tb, a));
        f = PPC_FADDS(lbl_8027B358.v, f);
        PJ_F32(w + 0x54) = PPC_FMULS(PJ_F32(w + 0x54), f);
        PJ_F32(w + 0x5C) = PPC_FMULS(PJ_F32(w + 0x5C), f);
        PJ_F32(w + 0x54) = -PJ_F32(w + 0x54);
        PJ_F32(w + 0x5C) = -PJ_F32(w + 0x5C);
        n = (s32)(((HSD_Rand() & 0xFFFFu) * 0x14u) >> 16);
        n = -(n + 0x28);
        PJ_F32(w + 0x64) = PPC_FMULS(lbl_8027B350.v, (f32)PPC_FCTIWZ(PPC_FMULS(lbl_8027B360.v, (f32)n)));
        PJ_S32(p + 0xB8) = 0x29;
    }
        /* fallthrough */
    case 0x29:
        pj57_shrink(PJ_U32(w + 0x14));
        fn_8010C47C(DP(void, w), lbl_8027B36C.v, 1);
        fn_80107314(DP(u8, p));
        break;
    case 0x3C: {
        gf32 m[12], v[3];
        f32 g = fn_80062090();
        u32 s;

        PJ_F32(w + 0x40) = PPC_FRSP(ppcfp_nan2(lbl_8027B390.v + (f64)g, lbl_8027B390.v, (f64)g));
        s = PJ_U32(mdl + 0x3C);
        {
            f32 vx = PJ_F32(s + 0x14);

            PJ_F32(s + 0x14) = PPC_FNMSUBS(lbl_8027B384.v, PPC_FSUBS(vx, lbl_8027B37C.v), vx);
            s = PJ_U32(mdl + 0x3C);
            vx = PJ_F32(s + 0x18);
            PJ_F32(s + 0x18) = PPC_FNMSUBS(lbl_8027B384.v, PPC_FSUBS(vx, lbl_8027B37C.v), vx);
            s = PJ_U32(mdl + 0x3C);
            vx = PJ_F32(s + 0x1C);
            PJ_F32(s + 0x1C) = PPC_FNMSUBS(lbl_8027B348.v, vx, vx);
        }
        v[0].v = lbl_8027B340.v;
        v[1].v = lbl_8027B398.v;
        v[2].v = lbl_8027B340.v;
        /* fn_8010FB5C solo escribe el giro 3×3: la traslación (r1+0x2C/+0x3C/+0x4C) es basura de la pila en la consola
         * y pasa tal cual al modelo; aquí 0, como la pila del arnés de ppcdiff */
        memset(m, 0, sizeof(m));
        fn_8010FB5C((f32*)m, 2, (f32*)v);
        PSMTXCopy((f32*)m, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        fn_8010C47C(DP(void, w), lbl_8027B36C.v, 1);
        break;
    }
    case 0xEF: {
        s32 n = (s32)(PJ_U32(p + 0xC0) - 1);

        PJ_S32(p + 0xC0) = n;
        if (n <= 0) PJ_U32(p + 0xB8) = PJ_U32(p + 0xBC);
        break;
    }
    case 0xF0:
        PJ_S32(p + 0xB8) = 0xF1;
        /* fallthrough */
    case 0xF1:
        PJ_S32(p + 0xB8) = -1;
        return 1;
    }
    return 0;
}
/* RKO (21/10/26 19:45) — T5.71 s2: fn_80157554, manejador de proyectil de la tabla lbl_80213490 (lo llama fn_8010742C;
 * 1482 llamadas como stub en chr_vs_gar_jir), desde el asm. Mismo proyectil que fn_80157B84 (p: +0xB8 estado, +0xBC
 * siguiente, +0xC0 espera; bloque w = p+0xC4). Estados:
 *  - 0: colocar en el hueco (w+0x1C/+0x1E, lha) del dueño w+0x4 (o de su compañero +0x954/+0x40 con 0x200 en +0x9C),
 *    matriz giro X (0x4000 − w+0x28) · giro Y (w+0x24, menos el +0x1B0 del dueño sin 0x400 en +0x9C) · traslación al
 *    hueco + w+0x6C..+0x74 girado, copiada al modelo w+0x14 (+0x3C, +0x74) con su 0x20; velocidad de rapidez w+0x38
 *    (como fn_80157B84), ángulos relativos w+0x2C/+0x30 y p+0x30 = −w+0x2C, p+0x34/+0x38 = 0, fundido 0.0
 *    (fn_8010C47C) y evento de escena 0xF (GameState +0x860 dueño, +0x864 matriz del modelo, +0x86C p+0x10, +0x870
 *    p+0xB8; +0x54 = dueño+0x4 + 1) con mensaje 0x800 a las tareas 0x10;
 *  - 0xA: frenar la velocidad (v −= 0.05·v, fnmsubs) y fn_8010C448;
 *  - 0x28: rebote: w+0x84..+0x8C = 0, w+0x90 = 7·(0.5·rapidez), giro X del modelo (+0x38) = azar(−0x2000..0x1FFF)
 *    en radianes, +0x1A4 = π/2, bits 0x4 de +0x0/+0x168, w+0x2C + el mismo azar, velocidad hacia atrás con el factor
 *    0.25 + 0.25·r/65536 y giro por frame −(40 + azar(0..19))° → 0x29 (y sigue);
 *  - 0x29: fn_8010C084(w), fn_80107314(p), fn_801080FC(4, 0, 1), con w+0x34 ≥ 5 también 5, 6 y 7 (fcmpo + cror: un
 *    NaN no entra), y fn_801080FC(0, 1.0, 2);
 *  - 0x3C: fundido −0.05; 0xEF: espera (+0xC0 − 1; al llegar a ≤ 0, +0xB8 = +0xBC); 0xF0/0xF1: fin (-1, devuelve 1).
 * Los int → float del asm (xoris + 0x4330… y fsubs) son (f32)(s32). Sin parches de SCON4 en el rango. */
extern const gf32 lbl_8027B34C;    /* 7.0 */
extern const gf32 lbl_8027B354;    /* π/2 */
extern const gf32 lbl_8027B364;    /* 5.0 */
void fn_8010C084(void* w);
s32 fn_801080FC(s32 i, f32 f, s32 k);
s32 fn_80157554(void* proj);

s32 fn_80157554(void* proj) {
    u32 p = GADDR(proj);
    u32 w = p + 0xC4;
    s32 st = PJ_S32(p + 0xB8);

    switch (st) {
    case 0: {
        u32 o = PJ_U32(w + 0x4), mdl = PJ_U32(w + 0x14);
        u32 alt, src, q, j, tb, e, rel, g;
        gf32 m[12], r[12];
        s32 ang;
        f32 sn, cs, x, y, z;

        alt = PJ_U32(o + 0x954);
        if (alt == 0) alt = PJ_U32(o + 0x40);
        src = (PJ_U32(p + 0x9C) & 0x200) ? alt : o;
        q = PJ_U32(src + 0x114);
        j = GADDR(fn_80114B0C(DP(void, q), DP(void, PJ_U32(q + 0x3C)), PJ_S16(w + 0x1C), PJ_S16(w + 0x1E)));
        PSMTXIdentity((f32*)m);
        if (PJ_U32(p + 0x9C) & 0x400)
            ang = PJ_S32(w + 0x24);
        else
            ang = (s32)(PJ_U32(w + 0x24) - PJ_U32(o + 0x1B0));
        e = 0x4000u - PJ_U32(w + 0x28);
        tb = lbl_8027703C.v;
        PSMTXRotTrig((f32*)r, 0x58, PJ_SIN(tb, e), PJ_COS(tb, e));
        PSMTXConcat((f32*)r, (f32*)m, (f32*)m);
        tb = lbl_8027703C.v;
        PSMTXRotTrig((f32*)r, 0x59, PJ_SIN(tb, ang), PJ_COS(tb, ang));
        PSMTXConcat((f32*)r, (f32*)m, (f32*)m);
        tb = lbl_8027703C.v;
        sn = PJ_SIN(tb, ang);
        cs = PJ_COS(tb, ang);
        x = PPC_FADDS(PJ_F32(j + 0xC), PPC_FMADDS(PJ_F32(w + 0x6C), cs, PPC_FMULS(PJ_F32(w + 0x74), sn)));
        y = PPC_FADDS(PJ_F32(j + 0x1C), PJ_F32(w + 0x70));
        z = PPC_FADDS(PJ_F32(j + 0x2C), PPC_FMADDS(PJ_F32(w + 0x6C), -sn, PPC_FMULS(PJ_F32(w + 0x74), cs)));
        PJ_F32(w + 0x3C) = x;
        PJ_F32(w + 0x40) = y;
        PJ_F32(w + 0x44) = z;
        PSMTXTrans((f32*)r, x, y, z);
        PSMTXConcat((f32*)r, (f32*)m, (f32*)m);
        PSMTXCopy((f32*)m, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        rel = PJ_U32(w + 0x24) - PJ_U32(o + 0x1B0);
        e = PJ_U32(w + 0x28);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x54) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_SIN(tb, rel)), PJ_SIN(tb, e));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x58) = PPC_FMULS(PJ_F32(w + 0x38), -PJ_COS(tb, e));
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x5C) = PPC_FMULS(PPC_FMULS(PJ_F32(w + 0x38), PJ_COS(tb, rel)), PJ_SIN(tb, e));
        PJ_U32(w + 0x2C) = PJ_U32(w + 0x24) - PJ_U32(o + 0x1B0);
        PJ_U32(w + 0x30) = PJ_U32(w + 0x28);
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        fn_8010C47C(DP(void, w), lbl_8027B340.v, 1);
        g = PJ_U32(mdl + 0x3C) + 0x74;
        GS_U32(0x860) = o;
        GS_U32(0x86C) = p + 0x10;
        GS_U32(0x864) = g;
        GS_U32(0x870) = p + 0xB8;
        GS_U32(0x58) = 0xF;
        GS_U32(0x54) = PJ_U32(o + 0x4) + 1;
        TskSendMsgTOT(0x10, 0x800, 1);
        break;
    }
    case 0xA: {
        f32 k = lbl_8027B344.v, v;

        v = PJ_F32(w + 0x54);
        PJ_F32(w + 0x54) = PPC_FNMSUBS(k, v, v);
        v = PJ_F32(w + 0x58);
        PJ_F32(w + 0x58) = PPC_FNMSUBS(k, v, v);
        v = PJ_F32(w + 0x5C);
        PJ_F32(w + 0x5C) = PPC_FNMSUBS(k, v, v);
        fn_8010C448(DP(void, w));
        break;
    }
    case 0x28: {
        u32 mdl = PJ_U32(w + 0x14);
        f32 sp = PPC_FMULS(lbl_8027B348.v, PJ_F32(w + 0x38)), k, f;
        s32 d, a, n;
        u32 tb;

        PJ_F32(w + 0x84) = lbl_8027B340.v;
        PJ_F32(w + 0x88) = lbl_8027B340.v;
        PJ_F32(w + 0x8C) = lbl_8027B340.v;
        PJ_F32(w + 0x90) = PPC_FMULS(lbl_8027B34C.v, sp);
        d = (s32)((HSD_Rand() << 14) & 0x3FFFC000u) / 0x10000 - 0x2000;   /* rlwinm 14,2,17 + srawi/addze */
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x38) = PPC_FMULS(lbl_8027B350.v, (f32)d);
        PJ_F32(PJ_U32(mdl + 0x3C) + 0x1A4) = lbl_8027B354.v;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 4;
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x168) |= 4;
        PJ_U32(w + 0x2C) = PJ_U32(w + 0x2C) + (u32)d;
        PJ_U32(p + 0x30) = 0u - PJ_U32(w + 0x2C);
        k = PPC_FMULS(lbl_8027B358.v, (f32)(s32)HSD_Rand());
        a = PJ_S32(w + 0x2C);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x54) = PPC_FMULS(sp, PJ_SIN(tb, a));
        f = PPC_FDIVS(k, lbl_8027B35C.v);
        tb = lbl_8027703C.v;
        PJ_F32(w + 0x5C) = PPC_FMULS(sp, PJ_COS(tb, a));
        f = PPC_FADDS(lbl_8027B358.v, f);
        PJ_F32(w + 0x54) = PPC_FMULS(PJ_F32(w + 0x54), f);
        PJ_F32(w + 0x5C) = PPC_FMULS(PJ_F32(w + 0x5C), f);
        PJ_F32(w + 0x54) = -PJ_F32(w + 0x54);
        PJ_F32(w + 0x5C) = -PJ_F32(w + 0x5C);
        n = (s32)(((HSD_Rand() & 0xFFFFu) * 0x14u) >> 16);
        n = -(n + 0x28);
        PJ_F32(w + 0x64) = PPC_FMULS(lbl_8027B350.v, (f32)PPC_FCTIWZ(PPC_FMULS(lbl_8027B360.v, (f32)n)));
        PJ_S32(p + 0xB8) = 0x29;
    }
        /* fallthrough */
    case 0x29:
        fn_8010C084(DP(void, w));
        fn_80107314(DP(u8, p));
        fn_801080FC(4, lbl_8027B340.v, 1);
        if (PJ_F32(w + 0x34) >= lbl_8027B364.v) {
            fn_801080FC(5, lbl_8027B340.v, 1);
            fn_801080FC(6, lbl_8027B340.v, 1);
            fn_801080FC(7, lbl_8027B340.v, 1);
        }
        fn_801080FC(0, lbl_8027B368.v, 2);
        break;
    case 0x3C:
        fn_8010C47C(DP(void, w), lbl_8027B36C.v, 1);
        break;
    case 0xEF: {
        s32 n = (s32)(PJ_U32(p + 0xC0) - 1);

        PJ_S32(p + 0xC0) = n;
        if (n <= 0) PJ_U32(p + 0xB8) = PJ_U32(p + 0xBC);
        break;
    }
    case 0xF0:
        PJ_S32(p + 0xB8) = 0xF1;
        /* fallthrough */
    case 0xF1:
        PJ_S32(p + 0xB8) = -1;
        return 1;
    }
    return 0;
}
/* RKO (15/10/26 21:13) — T5.66: C del port de la selección de personaje y de las barras de vida/chakra de los menús
 * (manejadores de dibujo de los objetos 2D que llama fn_80098xxx con el objeto o), desde el asm de GNT4. Objeto o:
 * +0x10 lado, +0x3C/+0x40 posición (float), +0xA0 estado a, +0xC0 color (rgba), +0xEC tipo, +0xF0 hueco (0-5; equipo =
 * hueco / 3, puesto = hueco % 3). Tablas de .data desde lbl_80213C50 (TBL) y búferes de .bss desde lbl_80243C00 (BSS):
 * uv de 0x20 B (8 floats, fn_8015BA1C) que se pasan a fn_800849CC, contadores de parpadeo y vidas mostradas. Equipos:
 * GameCfg.chr[p]+0x34 (+0x94 bajas, +0xBC personajes); personaje: +0x1C id, +0x128 flags, +0x25C/+0x260 vida (roja y
 * actual), +0x27C, +0x28C chakra, +0x294/+0x298 vida (actual/máxima). Las conversiones int → float del asm (0x4330… y
 * fsubs) son (f32)(s32); fctiwz con PPC_FCTIWZ; mullw en u32 y divisiones del asm por 60/256/8/4 con signo (como C).
 * SCON4: css_update_values («Add Random Select and Reorder CSS v3», 40 → 0x6DAD en la cola de la copia) y
 * show_health_bars («Fix P1 Health Bar Spacing», 0x60 → 0x61; «ZTK Heals Red Health», id 8 → 39), leídos de la cueva de
 * SG4JDA y en su sitio bajo SCON4(). */
extern u8 lbl_80213C50[];          /* .data: tablas de la selección (TBL) */
extern u8 lbl_80213F7C[];          /* .data: 39 bits de desbloqueo (s32) en el orden de la rejilla */
extern u8 lbl_80214018[];          /* .data: personaje de cada bit */
extern u8 lbl_80243C00[];          /* .bss: búferes de la selección (BSS) */
extern u8 lbl_8024466C[];          /* .bss: 6 flags (s32) */
extern u8 lbl_80244684[];          /* .bss: 6 valores (+0x27C de cada personaje) */
extern u8 lbl_802769F0[];          /* .sdata: [2] id mostrado por equipo */
extern u8 lbl_802769F8[];          /* .sdata: [2] última diferencia de vida */
extern u8 lbl_80276A00[];          /* .sdata: [2] vida roja mostrada */
extern u8 lbl_80276A08[];          /* .sdata: [2] id del primer personaje */
extern u8 lbl_80276A10[];          /* .sdata: [2] bajas del equipo */
extern u8 lbl_80276A18[];          /* .sdata: [2] vaivén 0-60 */
extern u8 lbl_80276A20[];          /* .sdata: [2] cuenta de vueltas */
extern u8 lbl_80276A28[];          /* .sdata: [2] personaje elegido por lado */
extern gs32 lbl_80277430;          /* 1 = rejilla ya rellena */
extern gs32 lbl_80277434;          /* personajes de la rejilla */
extern u8 lbl_80222FB0[];          /* SlibPause: +0x0 (s16) pausa */
extern u8 lbl_802261D8[];          /* GameCfg */
extern const gf32 lbl_8027B474, lbl_8027B478, lbl_8027B480, lbl_8027B488, lbl_8027B490, lbl_8027B4A0, lbl_8027B4B8;
extern const gf32 lbl_8027B4BC, lbl_8027B4C0, lbl_8027B4CC, lbl_8027B4E0, lbl_8027B4E4, lbl_8027B4E8, lbl_8027B4EC;
extern const gf32 lbl_8027B4F0, lbl_8027B4F4, lbl_8027B4F8, lbl_8027B4FC, lbl_8027B500, lbl_8027B504, lbl_8027B508;
extern const gf32 lbl_8027B50C, lbl_8027B510, lbl_8027B514, lbl_8027B518, lbl_8027B51C, lbl_8027B520, lbl_8027B524;
extern const gf32 lbl_8027B528, lbl_8027B52C, lbl_8027B530, lbl_8027B534, lbl_8027B538, lbl_8027B53C, lbl_8027B540;
extern const gf32 lbl_8027B548, lbl_8027B54C, lbl_8027B550, lbl_8027B558, lbl_8027B564, lbl_8027B568, lbl_8027B56C;
extern const gf32 lbl_8027B570, lbl_8027B574, lbl_8027B578, lbl_8027B57C, lbl_8027B580, lbl_8027B584, lbl_8027B588;
extern const gf32 lbl_8027B58C, lbl_8027B590, lbl_8027B594, lbl_8027B598, lbl_8027B59C, lbl_8027B5A0, lbl_8027B5A4;
extern const gf32 lbl_8027B5A8, lbl_8027B5AC, lbl_8027B5B0, lbl_8027B5B4, lbl_8027B5B8, lbl_8027B5BC, lbl_8027B5C0;

void init_tpl(s32 id, u32 layer);
void init_tpl2(s32 id, u8 layer);
void fn_80084C84(s32 a, s32 b, s32 c);
void fn_80084BB4(s32 x, s32 y);
void fn_80084B8C(s32 z);
void set_rgba(u32 c);
void fn_80084AB0(f32 v);
void fn_80084C0C(s32 f);
void fn_80084A7C(f32 v);
void set_tex_stretch(s32 w, s32 h);
void fn_800849C0(void);
void fn_800849CC(void* uv);
void fn_8015BF44(void* o);
void fn_8015C5C0(void* o);

void fn_8015BA1C(void* uv, s32 mode, f32 v);
void fn_8015EE70(s32 n);
void fn_8015ED84(void);
void fn_8015EC48(s32 n);
void fn_8015D3C4(s32 n, s32 p, s32 dir);
void fn_8015D4C4(void* o);
void fn_8015CB34(void* o);
void fn_8015DD70(void* o);
void show_health_bars(void* o);
void fn_8015EABC(void* o);
void fn_8015EB18(void* o);
void fn_8015BBCC(void* o);
void fn_8015AE80(void* o);
void css_update_values(void* o);
void css_unset_chrs_loaded(void);

#define CS_U32(a)  (DP(gu32, (u32)(a))->v)
#define CS_S32(a)  (DP(gs32, (u32)(a))->v)
#define CS_F32(a)  (DP(gf32, (u32)(a))->v)
#define CS_TBL     GADDR(lbl_80213C50)
#define CS_BSS     GADDR(lbl_80243C00)
#define CS_SD(l, i) (GADDR(l) + (u32)(s32)(i) * 4u)   /* elemento i de un array de .sdata */
#define CS_CHR(i)  CS_U32(GADDR(lbl_802261D8) + 0x2220u + (u32)(s32)(i) * 4u)
#define CS_PAUSED() (DP(gs16, GADDR(lbl_80222FB0))->v != 0)
#define CS_MUL(a, b) ((s32)((u32)(s32)(a) * (u32)(s32)(b)))
#define CS_GRAY(r, a) (((u32)(r) << 24) | ((u32)(r) << 16) | ((u32)(r) << 8) | (u32)(a))

/* uv de 8 floats (4 esquinas u, v) según el modo y v: 0 = [v,0, 1,0, 1,1, v,1]; 1 y 2 = [0,0, v,0, v,1, 0,1]; 3 = franja
 * horizontal de la tabla (v = 0-4 → (a, b); otro v → (v, 0)): [0,a, 1,a, 1,b, 0,b]; 4 = [0,1-v, 1,1-v, 1,1, 0,1];
 * 5 = [1,0, v,0, v,1, 1,1]; otro modo, nada */
void fn_8015BA1C(void* uvp, s32 mode, f32 v) {
    gf32* uv = (gf32*)uvp;
    f32 z = lbl_8027B4BC.v, o = lbl_8027B490.v, a, b;

    switch (mode) {
    case 0:
        uv[0].v = v; uv[1].v = z; uv[2].v = o; uv[3].v = z;
        uv[4].v = o; uv[5].v = o; uv[6].v = v; uv[7].v = o;
        return;
    case 1:
    case 2:
        uv[0].v = z; uv[1].v = z; uv[2].v = v; uv[3].v = z;
        uv[4].v = v; uv[5].v = o; uv[6].v = z; uv[7].v = o;
        return;
    case 3:
        a = v;
        b = z;
        if (v == z) {
            a = lbl_8027B500.v; b = lbl_8027B504.v;
        } else if (v == o) {
            a = lbl_8027B508.v; b = lbl_8027B50C.v;
        } else if (v == lbl_8027B510.v) {
            a = lbl_8027B514.v; b = lbl_8027B518.v;
        } else if (v == lbl_8027B51C.v) {
            a = lbl_8027B520.v; b = lbl_8027B524.v;
        } else if (v == lbl_8027B528.v) {
            a = lbl_8027B52C.v; b = lbl_8027B520.v;
        }
        uv[0].v = z; uv[1].v = a; uv[2].v = o; uv[3].v = a;
        uv[4].v = o; uv[5].v = b; uv[6].v = z; uv[7].v = b;
        return;
    case 4:
        a = PPC_FSUBS(o, v);
        uv[0].v = z; uv[1].v = a; uv[2].v = o; uv[3].v = a;
        uv[4].v = o; uv[5].v = o; uv[6].v = z; uv[7].v = o;
        return;
    case 5:
        uv[0].v = o; uv[1].v = z; uv[2].v = v; uv[3].v = z;
        uv[4].v = v; uv[5].v = o; uv[6].v = o; uv[7].v = o;
        return;
    default:
        return;
    }
}

/* +0x27C de los n primeros personajes de GameCfg en lbl_80244684[i] (y lbl_802769F8[i] = 0, lbl_8024466C[i] = 1); con
 * n = 3, solo el del hueco 1. Después lbl_80213C50[0] = lbl_80213C50[3] = lbl_8024466C[0] = 0. */
void fn_8015EE70(s32 n) {
    s32 i;

    if (n == 3) {
        CS_U32(CS_SD(lbl_80244684, 1)) = CS_U32(CS_CHR(1) + 0x27Cu);
        CS_U32(CS_SD(lbl_802769F8, 1)) = 0;
        CS_U32(CS_SD(lbl_8024466C, 1)) = 1;
    } else {
        for (i = 0; i < n; i++) {
            CS_U32(CS_SD(lbl_80244684, i)) = CS_U32(CS_CHR(i) + 0x27Cu);
            CS_U32(CS_SD(lbl_802769F8, i)) = 0;
            CS_U32(CS_SD(lbl_8024466C, i)) = 1;
        }
    }
    CS_U32(CS_TBL) = 0;
    CS_U32(CS_TBL + 0xC) = 0;
    CS_U32(GADDR(lbl_8024466C)) = 0;
}

/* equipos de 3: por equipo p (0-1), ids (lbl_80213C68 = TBL+0x18) a -1 y, por cada personaje vivo del equipo
 * (3 − bajas, releído en cada vuelta), su id en TBL+0x18, 0 en TBL+0x0, su +0x27C en lbl_80244684 y 1 en lbl_8024466C
 * (3p + j); lbl_802769F0[p] = -1 */
void fn_8015ED84(void) {
    s32 p, j;

    for (p = 0; p < 2; p++) {
        u32 team = CS_U32(CS_CHR(p) + 0x34u);
        u32 ids = CS_TBL + 0x18u + (u32)p * 0xCu;

        CS_S32(ids) = -1;
        CS_S32(ids + 4) = -1;
        CS_S32(ids + 8) = -1;
        for (j = 0; j < 3 - CS_S32(team + 0x94u); j++) {
            u32 c = CS_U32(team + 0xBCu + (u32)j * 4u);
            u32 k = (u32)(3 * p + j) * 4u;

            CS_U32(ids + (u32)j * 4u) = CS_U32(c + 0x1Cu);
            {
                u32 v = CS_U32(c + 0x27Cu);

                CS_U32(CS_TBL + (u32)p * 0xCu + (u32)j * 4u) = 0;
                CS_U32(GADDR(lbl_80244684) + k) = v;
                CS_U32(GADDR(lbl_8024466C) + k) = 1;
            }
        }
        CS_S32(CS_SD(lbl_802769F0, p)) = -1;
    }
}

/* +0x27C de los n primeros personajes en lbl_80244684[i] y 1 en lbl_8024466C[i] */
void fn_8015EC48(s32 n) {
    s32 i;

    for (i = 0; i < n; i++) {
        CS_U32(CS_SD(lbl_80244684, i)) = CS_U32(CS_CHR(i) + 0x27Cu);
        CS_U32(CS_SD(lbl_8024466C, i)) = 1;
    }
}

/* rotar la fila p (3 palabras) de TBL+0x0 y de lbl_80244684 a la vez: n = 2 cambia 0 y 1; n = 3 rota a la izquierda
 * (dir = 0) o a la derecha; n ≤ 1 u otro, nada */
void fn_8015D3C4(s32 n, s32 p, s32 dir) {
    u32 a = CS_TBL + (u32)p * 0xCu;
    u32 b = GADDR(lbl_80244684) + (u32)p * 0xCu;
    u32 a0, b0;

    if (n <= 1) return;
    if (n == 2) {
        a0 = CS_U32(a);
        b0 = CS_U32(b);
        CS_U32(a) = CS_U32(a + 4);
        CS_U32(b) = CS_U32(b + 4);
        CS_U32(a + 4) = a0;
        CS_U32(b + 4) = b0;
        return;
    }
    if (n != 3) return;
    a0 = CS_U32(a);
    b0 = CS_U32(b);
    if (dir == 0) {
        CS_U32(a) = CS_U32(a + 4);
        CS_U32(b) = CS_U32(b + 4);
        CS_U32(a + 4) = CS_U32(a + 8);
        CS_U32(b + 4) = CS_U32(b + 8);
        CS_U32(a + 8) = a0;
        CS_U32(b + 8) = b0;
    } else {
        CS_U32(a) = CS_U32(a + 8);
        CS_U32(b) = CS_U32(b + 8);
        CS_U32(a + 8) = CS_U32(a + 4);
        CS_U32(b + 8) = CS_U32(b + 4);
        CS_U32(a + 4) = a0;
        CS_U32(b + 4) = b0;
    }
}

void css_unset_chrs_loaded(void) {
    lbl_80277430.v = 0;
}

/* rejilla de la selección: una vez (lbl_80277430), con los 64 bits de desbloqueo de *(o+0xF0), los personajes de los
 * 39 bits de lbl_80213F7C que estén puestos van en orden a lbl_80243C60 (BSS+0x60) y se copian al array de a (o+0xA0,
 * releído por elemento); lbl_80277434 = o+0xEC. El asm copia en bloques de 8 y una cola de 1-8 (los dos bucles vacíos de
 * 0x20 vueltas no hacen nada); SCON4 parchea solo el stwx de la cola: 40 → 0x6DAD (personaje al azar). */
void css_update_values(void* o) {
    u32 bits, lo, hi, buf = CS_BSS + 0x60u;
    s32 n = 0, j, i, nb;

    if (lbl_80277430.v == 1) return;
    lbl_80277434.v = S32(o, 0xEC);
    bits = W32(o, 0xF0);
    lo = CS_U32(bits);
    hi = CS_U32(bits + 4);
    for (j = 0; j < 39; j++) {
        s32 e = CS_S32(GADDR(lbl_80213F7C) + (u32)j * 4u);
        u32 m = lo, sh = (u32)e;

        if (e >= 32) {
            m = hi;
            sh = (u32)e - 32u;
        }
        if (m & PPC_SLW(1u, sh)) {
            CS_U32(buf + (u32)n * 4u) = CS_U32(GADDR(lbl_80214018) + (u32)e * 4u);
            n++;
        }
    }
    if (n > 0) {
        nb = n > 8 ? (s32)(((u32)n - 1u) >> 3) * 8 : 0;
        for (i = 0; i < nb; i++) {
            u32 v = CS_U32(buf + (u32)i * 4u);

            CS_U32(W32(o, 0xA0) + (u32)i * 4u) = v;
        }
        for (; i < n; i++) {
            u32 v = CS_U32(buf + (u32)i * 4u);
            u32 arr = W32(o, 0xA0);

            if (SCON4() && v == 40) v = 0x6DAD;
            CS_U32(arr + (u32)i * 4u) = v;
        }
    }
    lbl_80277430.v = 1;
}

/* rejilla de retratos de la selección (estado a = o+0xA0: +0x0 lado −1/1, +0x4 activo, +0x8 fase, +0xC pasos,
 * +0x10 desplazamiento, +0x14 primero, +0x18/+0x1C/+0x20 elegidos, +0x24 bloqueo): fase (TBL+0x1DC ángulo, +0x1CC
 * sentido, lbl_80276A18 vaivén, lbl_80276A20 vueltas), 9 retratos a lo largo de la curva TBL+0xDC (lado 0) o +0x13C
 * (lado 1) interpolados por el desplazamiento, el central (5) con brillo, y 2 marcos que giran alrededor de TBL+0x19C.
 * Sin a+0x4, nada (ni fn_800849C0). */
void fn_8015AE80(void* o) {
    u32 a = W32(o, 0xA0);
    u32 tbl = CS_TBL;
    s32 sp60 = 0, p = 0, r14, r16, r17, sp5C, sp58, r18, r5, r19, st, k;
    gf32 off[2];

    r14 = (s32)(CS_U32(a + 0x14) + (u32)lbl_80277434.v - 5u);
    sp5C = CS_S32(a + 0x1C);
    off[0].v = lbl_8027B474.v;
    off[1].v = lbl_8027B478.v;
    sp58 = CS_S32(a + 0x20);
    r17 = CS_S32(a + 0x18);
    r16 = CS_S32(a + 0x10);
    if (CS_S32(a + 0x4) == 0) return;
    if (CS_S32(a + 0x0) == -1) {
        CS_S32(CS_SD(lbl_80276A28, 0)) = r17;
        p = 0;
    } else if (CS_S32(a + 0x0) == 1) {
        CS_S32(CS_SD(lbl_80276A28, 1)) = r17;
        p = 1;
    }
    a = W32(o, 0xA0);
    st = CS_S32(a + 0x8);
    {
        u32 ang = tbl + 0x1DCu + (u32)p * 4u;

        switch (st) {
        case 1:
            CS_S32(a + 0x8) = 0;
            CS_F32(ang) = lbl_8027B4BC.v;
            CS_S32(tbl + 0x1CCu + (u32)p * 4u) = 1;
            CS_S32(CS_SD(lbl_80276A18, p)) = 0;
            CS_S32(CS_SD(lbl_80276A20, p)) = 0;
            break;
        case 3:
            sp60 = 0;
            CS_F32(ang) = lbl_8027B4BC.v;
            break;
        case 5: {
            s32 i = PPC_FCTIWZ(CS_F32(ang));

            CS_F32(ang) = (f32)PPC_MODW(0x2D0, i);
            CS_S32(W32(o, 0xA0) + 0x8) = 4;
            CS_S32(CS_SD(lbl_80276A20, p)) = 0;
        }
            /* fallthrough */
        case 2:
        case 4: {
            f32 f2 = CS_F32(ang);

            if (f2 < lbl_8027B4C0.v) {
                CS_F32(ang) = PPC_FADDS(f2, lbl_8027B4C0.v);
            } else if (lbl_8027B4E0.v == f2) {
                s32 c = CS_S32(CS_SD(lbl_80276A20, p));

                if (c != 0x14) {
                    CS_S32(CS_SD(lbl_80276A20, p)) = c + 1;
                } else {
                    u32 a2 = W32(o, 0xA0);

                    if (CS_S32(a2 + 0x8) == 2)
                        CS_S32(a2 + 0x8) = 3;
                    else
                        CS_S32(a2 + 0x8) = 1;
                }
            } else {
                CS_F32(ang) = PPC_FADDS(f2, lbl_8027B4E4.v);
                if (lbl_8027B4E0.v < CS_F32(ang)) CS_F32(ang) = lbl_8027B4E0.v;
            }
            sp60 = (s32)(0x14u - CS_U32(CS_SD(lbl_80276A20, p)));
            break;
        }
        default: {
            f32 f1 = CS_F32(ang);
            s32 w = CS_S32(CS_SD(lbl_80276A18, p));

            CS_F32(ang) = PPC_FADDS(f1, lbl_8027B490.v);
            sp60 = w / 4;
            if (lbl_8027B4E8.v <= CS_F32(ang)) CS_F32(ang) = lbl_8027B4BC.v;
            break;
        }
        }
    }
    {
        u32 dirp = tbl + 0x1CCu + (u32)p * 4u;
        s32 dir = CS_S32(dirp);
        s32 w;

        CS_S32(CS_SD(lbl_80276A18, p)) = (s32)(CS_U32(CS_SD(lbl_80276A18, p)) + (u32)dir);
        w = CS_S32(CS_SD(lbl_80276A18, p));
        if (w >= 0x3C) {
            CS_S32(CS_SD(lbl_80276A18, p)) = 0x3C;
            CS_S32(dirp) = CS_MUL(dir, -1);
        } else if (w <= 0) {
            CS_S32(CS_SD(lbl_80276A18, p)) = 0;
            CS_S32(dirp) = CS_MUL(dir, -1);
        }
    }
    if (r16 > 0) {
        r18 = -1;
        r5 = 0;
    } else {
        r18 = 1;
        r5 = 1;
    }
    {
        u32 rgb = tbl + 0xACu + (u32)p * 0xCu;
        u32 r30 = tbl + 0xDCu + (u32)r5 * 8u;
        u32 r29 = tbl + 0x13Cu + (u32)r5 * 8u;
        s32 end = r5 + 9;

        for (r19 = r5; r19 < end; r19++, r30 += 8, r29 += 8) {
            u32 cur = p == 0 ? r30 : r29;
            u32 nx = (p == 0 ? tbl + 0xDCu : tbl + 0x13Cu) + (u32)(r19 - r18) * 8u;
            s32 x0 = CS_S32(cur), y0 = CS_S32(cur + 4);
            s32 dx = CS_MUL((s32)((u32)CS_S32(nx) - (u32)x0), r16);
            s32 dy = CS_MUL((s32)((u32)CS_S32(nx + 4) - (u32)y0), r16);
            s32 steps = CS_S32(W32(o, 0xA0) + 0xC);
            s32 r22, r21, idx, chr, r23, r24, r25, r26;
            u32 a3;
            f32 f26;

            dx = PPC_DIVW(dx, steps);
            dy = PPC_DIVW(dy, steps);
            r22 = (s32)((u32)x0 - (u32)CS_MUL(dx, r18));
            r21 = (s32)((u32)y0 - (u32)CS_MUL(dy, r18));
            a3 = W32(o, 0xA0);
            idx = PPC_MODW((s32)((u32)r14 + (u32)r19), lbl_80277434.v);
            f26 = PPC_FMULS(PPC_FSUBS(PPC_FMADDS(lbl_8027B4EC.v, (f32)r19, lbl_8027B480.v), lbl_8027B4F0.v),
                            (f32)(s32)(0u - CS_U32(a3 + 0x0)));
            chr = CS_S32(CS_BSS + 0x60u + (u32)idx * 4u);
            if (chr == r17 || chr == sp5C || chr == sp58) {
                r23 = r24 = r25 = 0x66;
            } else {
                r23 = r24 = r25 = 0xFF;
            }
            if (CS_S32(a3 + 0x24) == 1 && chr == CS_S32(CS_SD(lbl_80276A28, 1 - p))) r23 = r24 = r25 = 0x66;
            r26 = CS_S32(tbl + 0x288u + (u32)chr * 4u);
            init_tpl2(0x86, 3);
            {
                u8 v = (u8)CS_U32(tbl + 0x1ECu + (u32)r26 * 4u);

                fn_80084C84(0xA, v, v);
            }
            fn_80084BB4((s16)r22, (s16)r21);
            fn_80084B8C(0);
            set_rgba(((u32)r23 << 8 | 0xFF) | ((u32)r24 << 16) | ((u32)r25 << 24));
            fn_80084AB0(lbl_8027B490.v);
            fn_80084C0C(0x1000);
            init_tpl2(0x86, 3);
            fn_80084C84(7, (u8)p, (u8)p);
            fn_80084BB4((s16)r22, (s16)r21);
            fn_80084A7C(f26);
            set_tex_stretch((s16)CS_MUL(0u - CS_U32(W32(o, 0xA0) + 0x0), 0x5A), 0);
            fn_80084B8C(0);
            set_rgba(0xFFFFFFFFu);
            fn_80084AB0(lbl_8027B490.v);
            fn_80084C0C(0x1000);
            init_tpl2(0x86, 2);
            fn_80084C84(8, 0, 0);
            fn_80084BB4((s16)r22, (s16)r21);
            set_tex_stretch(0, 0);
            fn_80084B8C(0);
            fn_80084AB0(lbl_8027B490.v);
            fn_80084C0C(0x1000);
            if (r19 == 5) {
                k = CS_S32(CS_SD(lbl_80276A18, p));
                r23 = CS_MUL(CS_S32(rgb), k) / 60;
                r24 = CS_MUL(CS_S32(rgb + 4), k) / 60;
                r25 = CS_MUL(CS_S32(rgb + 8), k) / 60;
                init_tpl2(0x86, 4);
                fn_80084C84(6, 0, 0);
                fn_80084BB4((s16)r22, (s16)r21);
                fn_80084A7C(f26);
                fn_80084B8C(0);
                set_rgba(((u32)r25 << 8 | 0xE5) | ((u32)r24 << 16) | ((u32)r23 << 24));
                fn_80084AB0(PPC_FADDS(lbl_8027B490.v,
                                      PPC_FDIVS(PPC_FMULS(lbl_8027B4A0.v, (f32)CS_S32(CS_SD(lbl_80276A18, p))),
                                                lbl_8027B4FC.v)));
                fn_80084C0C(0x1026);
            }
        }
    }
    {
        f32 f28 = PPC_FADDS(lbl_8027B4F4.v, (f32)sp60);
        u32 r19p = tbl + 0x19Cu + (u32)p * 8u;
        s32 r21, r15;

        for (r21 = 0, r15 = 0; r21 < 2; r21++, r15 += 0xB4) {
            f32 f = CS_F32(tbl + 0x1DCu + (u32)p * 4u);
            f32 f26 = (f32)PPC_FCTIWZ(PPC_FMULS(lbl_8027B488.v,
                                                PPC_FADDS((f32)r15, PPC_FMADDS(f, lbl_8027B4F8.v, off[p].v))));
            s32 ang, xi, yi;
            u32 tb;
            f32 sn, cs;

            init_tpl2(0x86, 4);
            fn_80084C84(0xB, 0, 0);
            ang = PPC_FCTIWZ(f26);
            tb = lbl_8027703C.v;
            sn = PJ_SIN(tb, ang);
            cs = PJ_COS(tb, ang);
            xi = PPC_FCTIWZ(PPC_FMADDS(f28, sn, (f32)CS_S32(r19p)));
            yi = PPC_FCTIWZ(PPC_FMADDS(f28, cs, (f32)CS_S32(r19p + 4)));
            fn_80084BB4(xi, yi);
            f = CS_F32(tbl + 0x1DCu + (u32)p * 4u);
            fn_80084A7C(-PPC_FADDS(lbl_8027B480.v,
                                   PPC_FADDS(off[p].v, PPC_FMADDS(f, lbl_8027B4F8.v, (f32)r15))));
            fn_80084B8C(0);
            set_rgba(0xFFFFFFFFu);
            fn_80084AB0(lbl_8027B490.v);
            fn_80084C0C(0x1000);
        }
    }
    fn_800849C0();
}

/* RKO (22/10/26 10:49) — T5.73: fn_8015A574, la rejilla de retratos de la selección de cuatro (modo 20 de SCON4; tipo 39
 * de las celdas TCG, 61 960 llamadas en sg4_modo20), desde el asm. Es fn_8015AE80 por cuarto de pantalla: s = o+0xEC
 * (0-3) elige el recorte (fn_800828E8 al cuarto s de 640 × 480; al acabar, la pantalla entera), el lado de la curva
 * (s impar: TBL+0x13C; par: TBL+0xDC), la fila (s ≥ 2: 5 casillas más abajo y el primero 3 antes) y el sentido (±1). Estado
 * a = o+0xA0: +0x4 activo, +0x8 fase, +0xC pasos, +0x10 desplazamiento, +0x14 primero, +0x18 elegido. Por cuarto, en
 * TBL: +0x504 elegido (se guarda siempre, antes de mirar +0x4), +0x514 vaivén 0-60, +0x524 vueltas, +0x1CC sentido del
 * vaivén, +0x1DC ángulo (float), +0xAC color (3 s32), +0x1AC centro de los marcos. 6 retratos (fn_800824EC: fondo 0x42 y
 * retrato con giro, gris 0x676767FF si es el elegido de algún cuarto), el de la casilla 4/7 con brillo, y 2 marcos que
 * giran. Desfases de los marcos: los 4 floats de lbl_80205254 (±109.25), que el asm copia a su pila (sp+8) e indexa con
 * s; con s fuera de 0-3 (no pasa: es el cuarto de pantalla, como en fn_800D8904) leería otras palabras de su marco: el
 * port usa 0.0. Sin a+0x4, solo el +0x504. */
extern u8 lbl_80205254[];          /* .rodata: 4 floats (desfase de los marcos por cuarto) */

void fn_800824EC(u16 tex, s16 x, s16 y, s32 rot, u32 rgba, s16 w, s16 h, u32 uv);
void fn_800828E8(s16 x0, s16 x1, s16 y0, s16 y1);
void fn_8015A574(void* o);

void fn_8015A574(void* o) {
    u32 a = W32(o, 0xA0);
    u32 tbl = CS_TBL;
    s32 s = S32(o, 0xEC);
    u32 k4 = (u32)s * 4u;
    s32 r16 = CS_S32(a + 0x10), first = CS_S32(a + 0x14);
    s32 sp64 = 0, side = 0, row = 0, dir = 0, r14, r17, r5, i, end;
    f32 off[4], ofs = 0.0f;   /* copias de palabras (lwz/stw): sin aritmética, los bits no cambian */

    off[0] = CS_F32(GADDR(lbl_80205254));
    CS_U32(tbl + 0x504u + k4) = CS_U32(a + 0x18);
    off[1] = CS_F32(GADDR(lbl_80205254) + 0x4u);
    off[2] = CS_F32(GADDR(lbl_80205254) + 0x8u);
    off[3] = CS_F32(GADDR(lbl_80205254) + 0xCu);
    r14 = (s32)((u32)first + (u32)lbl_80277434.v - 4u);
    a = W32(o, 0xA0);
    if (CS_S32(a + 0x4) == 0) return;
    {
        u32 ang = tbl + 0x1DCu + k4;
        s32 st = CS_S32(a + 0x8);

        if (st == 1) {
            CS_S32(a + 0x8) = 0;
            CS_F32(ang) = lbl_8027B4BC.v;
            CS_S32(tbl + 0x1CCu + k4) = 1;
            CS_S32(tbl + 0x514u + k4) = 0;
            CS_S32(tbl + 0x524u + k4) = 0;
        } else if (st == 2) {
            f32 f2 = CS_F32(ang);

            if (f2 < lbl_8027B4C0.v) {
                CS_F32(ang) = PPC_FADDS(f2, lbl_8027B4C0.v);
            } else if (lbl_8027B4E0.v == f2) {
                s32 c = CS_S32(tbl + 0x524u + k4);

                if (c != 0x14)
                    CS_S32(tbl + 0x524u + k4) = (s32)((u32)c + 1u);
                else
                    CS_S32(a + 0x8) = 3;
            } else {
                CS_F32(ang) = PPC_FADDS(f2, lbl_8027B4E4.v);
                if (lbl_8027B4E0.v < CS_F32(ang)) CS_F32(ang) = lbl_8027B4E0.v;
            }
            sp64 = (s32)(0x14u - CS_U32(tbl + 0x524u + k4));
        } else if (st == 3) {
            sp64 = 0;
            CS_F32(ang) = lbl_8027B4BC.v;
        } else {
            f32 f1 = CS_F32(ang);
            s32 w = CS_S32(tbl + 0x514u + k4);

            CS_F32(ang) = PPC_FADDS(f1, lbl_8027B490.v);
            sp64 = w / 4;
            if (lbl_8027B4E8.v <= CS_F32(ang)) CS_F32(ang) = lbl_8027B4BC.v;
        }
    }
    switch (s) {
    case 0: side = 0; row = 0; dir = 1; break;
    case 1: side = 1; row = 0; dir = -1; break;
    case 2: side = 0; row = 5; dir = 1; break;
    case 3: side = 1; row = 5; dir = -1; break;
    }
    if (s == 0) {
        fn_800828E8(0, 0x140, 0, 0xF0);
    } else if (s == 1) {
        fn_800828E8(0x140, 0x280, 0, 0xF0);
    } else if (s == 2) {
        fn_800828E8(0, 0x140, 0xF0, 0x1E0);
    } else if (s == 3) {
        fn_800828E8(0x140, 0x280, 0xF0, 0x1E0);
    }
    if (row == 5) r14 = (s32)((u32)r14 - 3u);
    if (r16 > 0) {
        r17 = -1;
        r5 = 0;
    } else {
        r17 = 1;
        r5 = 1;
    }
    {
        u32 wp = tbl + 0x514u + k4, dp = tbl + 0x1CCu + k4;
        s32 d = CS_S32(dp), w;

        CS_S32(wp) = (s32)(CS_U32(wp) + (u32)d);
        w = CS_S32(wp);
        if (w >= 0x3C) {
            CS_S32(wp) = 0x3C;
            CS_S32(dp) = CS_MUL(d, -1);
        } else if (w <= 0) {
            CS_S32(wp) = 0;
            CS_S32(dp) = CS_MUL(d, -1);
        }
    }
    {
        u32 rgb = tbl + 0xACu + (u32)s * 0xCu;
        u32 uvr = 0x70000u | (((u32)s & 0xFFu) << 8) | ((u32)s & 0xFFu);
        s16 wr = (s16)CS_MUL(dir, 0x5A);
        u32 r30, r29;

        i = row + r5;
        end = i + 6;
        r30 = tbl + 0xDCu + (u32)i * 8u;
        r29 = tbl + 0x13Cu + (u32)i * 8u;
        for (; i < end; i++, r30 += 8, r29 += 8) {
            u32 cur = side == 0 ? r30 : r29;
            u32 nx = (side == 0 ? tbl + 0xDCu : tbl + 0x13Cu) + (u32)(i - r17) * 8u;
            s32 x0 = CS_S32(cur), y0 = CS_S32(cur + 4);
            s32 dx = CS_MUL((s32)((u32)CS_S32(nx) - (u32)x0), r16);
            s32 dy = CS_MUL((s32)((u32)CS_S32(nx + 4) - (u32)y0), r16);
            s32 steps = CS_S32(W32(o, 0xA0) + 0xC);
            s32 x, y, idx, chr, tex, hit;
            u32 uv;
            f32 f26;

            dx = PPC_DIVW(dx, steps);
            dy = PPC_DIVW(dy, steps);
            x = (s32)((u32)x0 - (u32)CS_MUL(dx, r17));
            y = (s32)((u32)y0 - (u32)CS_MUL(dy, r17));
            fn_800824EC(0x86, (s16)x, (s16)y, 0, 0xFFFFFFFFu, 0x42, 0x42, 0x80000);
            idx = PPC_MODW((s32)((u32)r14 + (u32)i), lbl_80277434.v);
            chr = CS_S32(CS_BSS + 0x60u + (u32)idx * 4u);
            hit = chr == CS_S32(tbl + 0x504u) || chr == CS_S32(tbl + 0x508u) || chr == CS_S32(tbl + 0x50Cu) ||
                  chr == CS_S32(tbl + 0x510u);
            f26 = PPC_FMULS(PPC_FSUBS(PPC_FMADDS(lbl_8027B4EC.v, (f32)i, lbl_8027B480.v), lbl_8027B4F0.v), (f32)dir);
            tex = CS_S32(tbl + 0x288u + (u32)chr * 4u);
            {
                u32 v = CS_U32(tbl + 0x1ECu + (u32)tex * 4u);

                uv = 0xA0000u | ((v & 0xFFu) << 8) | (v & 0xFFu);
            }
            fn_800824EC(0x86, (s16)x, (s16)y, 0, hit ? 0x676767FFu : 0xFFFFFFFFu, 0x42, 0x42, uv);
            fn_800824EC(0x86, (s16)x, (s16)y, PPC_FCTIWZ(PPC_FMULS(lbl_8027B488.v, f26)), 0xFFFFFFFFu, wr, 0x5A, uvr);
            if (i == 4 || i == 7) {
                s32 k = CS_S32(tbl + 0x514u + k4);
                s32 r = CS_MUL(CS_S32(rgb), k) / 60;
                s32 g = CS_MUL(CS_S32(rgb + 4), k) / 60;
                s32 b = CS_MUL(CS_S32(rgb + 8), k) / 60;

                init_tpl2(0x86, 5);
                fn_80084C84(6, 0, 0);
                fn_80084BB4((s16)x, (s16)y);
                fn_80084A7C(f26);
                fn_80084B8C(0);
                set_rgba(((u32)b << 8 | 0xE5) | ((u32)g << 16) | ((u32)r << 24));
                fn_80084AB0(lbl_8027B490.v);
                fn_80084C0C(0x1026);
            }
        }
    }
    if ((u32)s < 4u) ofs = off[s];
    {
        f32 f28 = PPC_FADDS(lbl_8027B4F4.v, (f32)sp64);
        u32 ctr = tbl + 0x1ACu + (u32)s * 8u;
        s32 n, r15;

        for (n = 0, r15 = 0; n < 2; n++, r15 += 0xB4) {
            f32 f = CS_F32(tbl + 0x1DCu + k4);
            f32 f26 = (f32)PPC_FCTIWZ(PPC_FMULS(lbl_8027B488.v, PPC_FADDS((f32)r15, PPC_FMADDS(f, lbl_8027B4F8.v, ofs))));
            s32 ang, xi, yi;
            u32 tb;
            f32 sn, cs;

            init_tpl2(0x86, 5);
            fn_80084C84(0xB, 0, 0);
            ang = PPC_FCTIWZ(f26);
            tb = lbl_8027703C.v;
            sn = PJ_SIN(tb, ang);
            cs = PJ_COS(tb, ang);
            xi = PPC_FCTIWZ(PPC_FMADDS(f28, sn, (f32)CS_S32(ctr)));
            yi = PPC_FCTIWZ(PPC_FMADDS(f28, cs, (f32)CS_S32(ctr + 4)));
            fn_80084BB4(xi, yi);
            f = CS_F32(tbl + 0x1DCu + k4);
            fn_80084A7C(-PPC_FADDS(lbl_8027B480.v, PPC_FADDS(ofs, PPC_FMADDS(f, lbl_8027B4F8.v, (f32)r15))));
            fn_80084B8C(0);
            set_rgba(0xFFFFFFFFu);
            fn_80084AB0(lbl_8027B490.v);
            fn_80084C0C(0x1000);
        }
    }
    fn_800849C0();
    fn_800828E8(0, 0x280, 0, 0x1E0);
}

/* barras de vida de los dos equipos en la selección (o+0xEC: 0 = GameCfg.chr[p], 1 = su compañero chr+0x34+0x34,
 * 2 = llenas): 0-5 segmentos (franjas de la uv 3) según vida/máxima en quintos; la razón y el último alto/desplazamiento
 * persisten entre lados y vueltas como en el asm (f29, r16-r18). */
void fn_8015BBCC(void* o) {
    s32 x = PPC_FCTIWZ(F32(o, 0x3C)), y = PPC_FCTIWZ(F32(o, 0x40));
    f32 ratio = lbl_8027B4BC.v, zero = ratio;
    u32 color = W32(o, 0xC0);
    s32 n = 0, h = 0, dy = 0, p, i;
    u32 uvb = CS_BSS + 0xFCu;

    for (p = 0; p < 2; p++, uvb += 0xA0) {
        s32 sgn = p == 0 ? 1 : -1;
        s32 t = S32(o, 0xEC);
        u32 uv;

        if (t == 0) {
            u32 c = CS_CHR(p);

            ratio = PPC_FDIVS((f32)CS_S32(c + 0x294), (f32)CS_S32(c + 0x298));
        } else if (t == 1) {
            u32 c = CS_U32(CS_U32(CS_CHR(p) + 0x34u) + 0x34u);

            ratio = PPC_FDIVS((f32)CS_S32(c + 0x294), (f32)CS_S32(c + 0x298));
        } else if (t == 2) {
            ratio = lbl_8027B490.v;
        }
        if (ratio <= zero) {
            n = 0;
        } else if (zero < ratio && ratio < lbl_8027B530.v) {
            n = 1;
        } else if (lbl_8027B530.v <= ratio && ratio < lbl_8027B534.v) {
            n = 2;
        } else if (lbl_8027B534.v <= ratio && ratio < lbl_8027B538.v) {
            n = 3;
        } else if (lbl_8027B538.v <= ratio && ratio < lbl_8027B53C.v) {
            n = 4;
        } else if (lbl_8027B53C.v <= ratio) {
            n = 5;
        }
        uv = uvb;
        for (i = 0; i < n; i++, uv += 0x20) {
            switch (i) {
            case 0: ratio = lbl_8027B4B8.v; h = 0xB; dy = 0x1A; break;
            case 1: h = 0xC; dy = 0xE; break;
            case 2: h = 0xB; dy = -3; break;
            case 3: h = 0xC; dy = -0x14; break;
            case 4: h = 0xB; dy = -0x1F; break;
            default: break;
            }
            fn_8015BA1C(DP(void, uv), 3, (f32)i);
            init_tpl2(0x82, 4);
            fn_80084C84(3, 0, 0);
            fn_80084BB4((s16)(x - CS_MUL(sgn, 0x17)), (s16)(y + dy));
            set_tex_stretch((s16)CS_MUL(sgn, 0x2E), (s16)h);
            fn_80084B8C(0);
            set_rgba(color);
            fn_80084AB0(lbl_8027B490.v);
            fn_800849CC(DP(void, uv));
            fn_80084C0C(0x1000);
        }
    }
    fn_800849C0();
}

/* chakra de un personaje en la selección (tipo 1): equipo p = hueco / 3, puesto j = hueco % 3 (con a+0x10 = 1, el
 * de la rotación: (j + 2 − bajas) % (3 − bajas)); marco, barra de chakra (+0x28C / 15360, entre 0.01 y 1) y, llena,
 * su parpadeo (BSS+0xA5C) y el indicador de cargas (BSS+0x47C: pasos y nivel 0-11; uv 4 de BSS+0x4AC). f31 queda a 0
 * si el puesto no tiene personaje (en el asm, el f31 del llamador). */
void fn_8015CB34(void* o) {
    s32 hu = S32(o, 0xF0);
    s32 p = hu / 3, j = (s32)((u32)hu - (u32)p * 3u);
    s32 x = PPC_FCTIWZ(F32(o, 0x3C)), y = PPC_FCTIWZ(F32(o, 0x40));
    u32 a = W32(o, 0xA0);
    u32 team = CS_U32(CS_CHR(p) + 0x34u);
    u32 tbl = CS_TBL, bss = CS_BSS;
    u32 r17, color, r15, uv, cnt;
    s32 r31 = 0, r14, r29, alpha, r24, r16, sp60 = 0;
    f32 f30, f31 = 0.0f, f29;

    if (CS_S32(a + 0x10) == 1) {
        s32 m = (s32)(3u - CS_U32(team + 0x94));

        r17 = CS_U32(team + 0xBCu + (u32)PPC_MODW((s32)((u32)j + (u32)m - 1u), m) * 4u);
    } else {
        r17 = CS_U32(team + 0xBCu + (u32)j * 4u);
    }
    if (p == 0)
        r31 = 1;
    else if (p == 1)
        r31 = -1;
    color = W32(o, 0xC0);
    f30 = PPC_FMULS((f32)CS_S32(tbl + 0x84u + (u32)j * 8u), lbl_8027B548.v);
    r29 = (s32)((u32)x - (u32)CS_MUL(r31, 0x1A));
    alpha = (s32)(color & 0xFF);
    r14 = p == 0 ? 1 : -1;
    r24 = (s32)(2u - (u32)j);
    init_tpl(0x84, (u32)r24);
    fn_80084C84(4, 0, 0);
    fn_80084BB4((s16)(r29 - r14), (s16)(y + 4));
    set_tex_stretch((s16)(r31 << 7), 0);
    fn_80084B8C(0);
    set_rgba((u32)(CS_MUL(alpha, (s32)(0xB4u - (u32)j * 0x19u)) / 256));
    fn_80084AB0(lbl_8027B490.v);
    fn_80084C0C(0x1000);
    init_tpl2(0x84, (u8)r24);
    fn_80084C84(5, 0, 0);
    r16 = (s32)((u32)r29 + (u32)CS_MUL(r31, 0x86));
    fn_80084BB4((s16)r16, (s16)(y + 8));
    set_tex_stretch(0, 0);
    fn_80084B8C(0);
    set_rgba((u32)(CS_MUL(alpha, 0xB4) / 256));
    fn_80084AB0(lbl_8027B490.v);
    fn_80084C0C(0x1000);
    r14 = p == 0 ? 1 : -1;
    r15 = team + (u32)j * 4u;
    cnt = bss + 0x47Cu + (u32)p * 0x18u + (u32)j * 8u;
    if (CS_S32(CS_U32(r15 + 0xBC) + 0x260) != -1) {
        u32 r19 = color >> 24;
        u32 gr;

        f31 = PPC_FDIVS((f32)CS_S32(r17 + 0x28C), lbl_8027B540.v);
        if (lbl_8027B490.v < f31)
            f31 = lbl_8027B490.v;
        else if (f31 < lbl_8027B4CC.v)
            f31 = lbl_8027B4CC.v;
        uv = bss + 0x56Cu + (u32)p * 0x60u + (u32)j * 0x20u;
        fn_8015BA1C(DP(void, uv), 2, f31);
        init_tpl(0x84, (u32)r24);
        fn_80084C84(4, 0, 0);
        sp60 = r29 - r14;
        fn_80084BB4((s16)sp60, (s16)(y + 4));
        set_tex_stretch(PPC_FCTIWZ(PPC_FMULS(PPC_FMULS(lbl_8027B568.v, f31), (f32)r31)), 0);
        fn_80084B8C(0);
        gr = CS_GRAY(r19, 0) & 0xFFFFFF00u;
        set_rgba(gr | (u32)alpha);
        fn_80084AB0(lbl_8027B490.v);
        fn_800849CC(DP(void, uv));
        fn_80084C0C(0x1000);
        if (!CS_PAUSED()) {
            s32 c;

            CS_S32(cnt) = (s32)(CS_U32(cnt) + 2u);
            if (CS_S32(cnt) >= 0x3F) CS_S32(cnt) = 0;
            c = CS_S32(cnt + 4);
            if (c <= 10) CS_S32(cnt + 4) = c + 1;
            CS_S32(bss + 0xA5Cu + (u32)p * 4u) = (s32)(CS_U32(bss + 0xA5Cu + (u32)p * 4u) + 2u);
            if (CS_S32(bss + 0xA5Cu + (u32)p * 4u) > 0x200) CS_S32(bss + 0xA5Cu + (u32)p * 4u) = 0;
        }
        if (lbl_8027B490.v <= f31) {
            s32 t = CS_S32(bss + 0xA5Cu + (u32)p * 4u);
            f32 f2;
            s32 r21, r17b, r18, r19b;
            u32 uv2;

            if (t < 0x100)
                f2 = PPC_FMULS((f32)t, lbl_8027B548.v);
            else
                f2 = PPC_FMULS((f32)(s32)(0x200u - (u32)t), lbl_8027B548.v);
            r21 = PPC_FCTIWZ(PPC_FMULS(lbl_8027B53C.v, PPC_FMULS(lbl_8027B54C.v, f2)));
            init_tpl(0x84, (u32)r24);
            fn_80084C84(8, 0, 0);
            fn_80084BB4((s16)sp60, (s16)(y + 4));
            set_tex_stretch((s16)CS_MUL(r31, 0x7E), 0);
            fn_80084B8C(0);
            set_rgba(gr | (u32)(CS_MUL(r21, alpha) / 256));
            fn_80084AB0(lbl_8027B490.v);
            fn_800849CC(DP(void, uv));
            fn_80084C0C(0x1026);
            uv2 = bss + 0x4ACu + (u32)p * 0x60u + (u32)j * 0x20u;
            f29 = PPC_FDIVS((f32)CS_S32(cnt + 4), lbl_8027B550.v);
            fn_8015BA1C(DP(void, uv2), 4, f29);
            init_tpl2(0x84, (u8)r24);
            fn_80084C84(5, 0, 0);
            r17b = (s32)((u32)y + 7u -
                         (u32)PPC_FCTIWZ(PPC_FNMSUBS(lbl_8027B550.v, PPC_FSUBS(lbl_8027B490.v, f29), lbl_8027B56C.v)));
            fn_80084BB4((s16)r16, (s16)r17b);
            f29 = PPC_FMULS(lbl_8027B570.v, f29);
            set_tex_stretch(0, PPC_FCTIWZ(f29));
            fn_80084B8C(0);
            set_rgba(color);
            fn_80084AB0(lbl_8027B490.v);
            fn_800849CC(DP(void, uv2));
            fn_80084C0C(0x1000);
            r18 = PPC_FCTIWZ(PPC_FMULS(lbl_8027B574.v, f30));
            init_tpl2(0x84, (u8)r24);
            fn_80084C84(5, 2, 2);
            fn_80084BB4((s16)r16, (s16)r17b);
            set_tex_stretch(0, PPC_FCTIWZ(f29));
            fn_80084B8C(0);
            set_rgba(CS_GRAY(r18, 0) | (u32)(CS_MUL(alpha, 0x7F) / 256));
            fn_80084AB0(lbl_8027B490.v);
            fn_800849CC(DP(void, uv2));
            fn_80084C0C(0x1026);
            r19b = (s32)(0xFFu - (u32)r21);
            r18 = PPC_FCTIWZ(PPC_FMULS(lbl_8027B578.v, f30));
            init_tpl2(0x84, (u8)r24);
            fn_80084C84(5, 0, 0);
            fn_80084BB4((s16)r16, (s16)r17b);
            set_tex_stretch(0, PPC_FCTIWZ(f29));
            fn_80084B8C(0);
            set_rgba(CS_GRAY(r18, 0) | (u32)(CS_MUL(r19b, alpha) / 256));
            fn_80084AB0(lbl_8027B490.v);
            fn_800849CC(DP(void, uv2));
            fn_80084C0C(0x1000);
        }
    }
    init_tpl2(0x84, (u8)r24);
    fn_80084C84(7, 0, 0);
    {
        f32 ox = (f32)CS_MUL(r31, 0x30);
        f32 fx = F32(o, 0x3C), fy = F32(o, 0x40);
        s32 yy = PPC_FCTIWZ(PPC_FADDS(fy, lbl_8027B57C.v));
        s32 xx = PPC_FCTIWZ(PPC_FADDS(fx, ox));

        fn_80084BB4(xx, yy);
    }
    set_tex_stretch((s16)CS_MUL(r31, 0x9E), 0);
    fn_80084B8C(0);
    set_rgba(color);
    fn_80084AB0(lbl_8027B490.v);
    fn_80084C0C(0x1000);
    if (CS_S32(CS_U32(r15 + 0xBC) + 0x260) != -1) {
        if (lbl_8027B490.v <= f31) {
            u8 v;

            init_tpl2(0x82, (u8)r24);
            v = (u8)(CS_S32(cnt) / 8);
            fn_80084C84(4, v, v);
            fn_80084BB4((s16)(r29 + CS_MUL(r31, 0x85)), (s16)(y - 9));
            fn_80084B8C(0);
            set_rgba(color);
            fn_80084AB0(lbl_8027B490.v);
            fn_80084C0C(0x1026);
        } else {
            CS_S32(cnt + 4) = 0;
        }
    }
}

/* tiras de retratos de un equipo en la selección de combate (tipo 1, con fn_8015CB34): crece con el contador de
 * BSS+0xA6C[hueco] (hasta 20); el primer puesto sigue los cambios de id (lbl_80276A08/lbl_802769F0) y rota las filas
 * con fn_8015D3C4; retrato del puesto (ids TBL+0x18 → textura 0x96 + equipo + 2·k), la vida (+0x260 sobre
 * BSS+0xA84) con la vida roja (TBL+0x0, baja 1-2 por frame sin pausa) y las uv de BSS+0x62C. Con el equipo fuera de
 * 0-1 el asm usa f30/r19/r31 del llamador sin iniciar: aquí 0. */
void fn_8015D4C4(void* o) {
    s32 hu = S32(o, 0xF0);
    u32 bss = CS_BSS, tbl = CS_TBL;
    s32 cnt = CS_S32(bss + 0xA6Cu + (u32)hu * 4u);
    s32 p = hu / 3, j = (s32)((u32)hu - (u32)p * 3u);
    s32 x = PPC_FCTIWZ(F32(o, 0x3C)), y = PPC_FCTIWZ(F32(o, 0x40));
    f32 fc = (f32)cnt;
    f32 f31 = PPC_FDIVS(fc, lbl_8027B4E4.v);
    f32 f28 = PPC_FDIVS(PPC_FSUBS(fc, lbl_8027B580.v), lbl_8027B584.v);
    f32 f29 = PPC_FDIVS(fc, lbl_8027B580.v);
    s32 r18 = PPC_FCTIWZ(PPC_FMULS(lbl_8027B588.v, f31));
    s32 r17 = PPC_FCTIWZ(PPC_FMULS(lbl_8027B58C.v, f28));
    u32 a = W32(o, 0xA0);
    s32 r28 = 0, r19 = 0, r31 = 0, r22 = j, r25;
    f32 f30 = 0.0f;
    u32 team, r21, color, r23;

    if ((s32)(3u - (u32)j) > CS_S32(a + 0x14)) return;
    if (p == 0) {
        f30 = lbl_8027B490.v;
        r19 = 0;
        r31 = 4;
        r28 = 0x5C;
    } else if (p == 1) {
        f30 = lbl_8027B56C.v;
        r18 = -r18;
        r19 = 1;
        r31 = 6;
        r28 = -0x5C;
    }
    team = CS_U32(CS_CHR(r19) + 0x34u);
    if (CS_S32(a + 0x10) != 0) {
        s32 m = (s32)(3u - CS_U32(team + 0x94));

        if (CS_S32(a + 0xC) == 0)
            r22 = PPC_MODW((s32)((u32)j + (u32)m - 1u), m);
        else
            r22 = PPC_MODW((s32)((u32)j + (u32)m + 1u), m);
        r21 = CS_U32(team + 0xBCu + (u32)r22 * 4u);
    } else {
        r21 = CS_U32(team + 0xBCu + (u32)j * 4u);
    }
    color = W32(o, 0xC0);
    if (j == 0) {
        s32 shown;

        CS_U32(CS_SD(lbl_80276A08, r19)) = CS_U32(r21 + 0x1C);
        shown = CS_S32(CS_SD(lbl_802769F0, r19));
        if (shown != CS_S32(CS_SD(lbl_80276A08, r19)) && shown != -1) {
            s32 d = CS_S32(team + 0x94);

            if (d != CS_S32(CS_SD(lbl_80276A10, r19)))
                fn_8015D3C4((s32)(4u - (u32)d), r19, CS_S32(W32(o, 0xA0) + 0xC));
            fn_8015D3C4((s32)(3u - CS_U32(team + 0x94)), r19, CS_S32(W32(o, 0xA0) + 0xC));
        }
        CS_U32(CS_SD(lbl_802769F0, r19)) = CS_U32(CS_SD(lbl_80276A08, r19));
        CS_U32(CS_SD(lbl_80276A10, r19)) = CS_U32(team + 0x94);
    }
    {
        u32 c = bss + 0xA6Cu + (u32)S32(o, 0xF0) * 4u;
        s32 v = CS_S32(c);

        if (v < 0x14 && !CS_PAUSED()) CS_S32(c) = v + 1;
    }
    if (lbl_8027B490.v < f29) f29 = lbl_8027B490.v;
    if (f28 < lbl_8027B4BC.v) f28 = lbl_8027B4BC.v;
    if (lbl_8027B4BC.v < f28) {
        u32 uvt = bss + 0x62Cu + (u32)(r19 + 2) * 0x60u + (u32)j * 0x20u;
        u32 ids = tbl + 0x18u + (u32)r19 * 0xCu;
        s32 id;

        if (r19 == 0)
            fn_8015BA1C(DP(void, uvt), 5, PPC_FSUBS(lbl_8027B490.v, f28));
        else
            fn_8015BA1C(DP(void, uvt), 1, f28);
        id = CS_S32(r21 + 0x1C);
        if (id == CS_S32(ids))
            r22 = 0;
        else if (id == CS_S32(ids + 4))
            r22 = 1;
        else if (id == CS_S32(ids + 8))
            r22 = 2;
        init_tpl((u16)((u32)r19 + (u32)r22 * 2u + 0x96u), (u32)(2 - j));
        fn_80084C84(0, 0, 0);
        fn_80084BB4(PPC_FCTIWZ(PPC_FMADDS(lbl_8027B590.v, f30, (f32)x)), (s16)(y - 0xF));
        set_tex_stretch(PPC_FCTIWZ(PPC_FMULS((f32)(s32)(0u - (u32)r17), f30)), 0x1A);
        fn_80084B8C(0);
        set_rgba((color & 0xFF) | 0xFFFFFF00u);
        fn_80084AB0(lbl_8027B490.v);
        fn_800849CC(DP(void, uvt));
        fn_80084C0C(0x1000);
    }
    r23 = bss + 0x62Cu + (u32)r19 * 0x60u + (u32)j * 0x20u;
    fn_8015BA1C(DP(void, r23), 5, PPC_FSUBS(lbl_8027B490.v, f31));
    r25 = (s32)(2u - (u32)j);
    init_tpl(0x84, (u32)r25);
    fn_80084C84(0, 0, 0);
    fn_80084BB4(PPC_FCTIWZ(PPC_FMADDS(lbl_8027B594.v, f30, (f32)x)), (s16)(y - 0x16));
    set_tex_stretch((s16)(0u - (u32)r18), 0x26);
    fn_80084B8C(0);
    set_rgba(color);
    fn_80084AB0(lbl_8027B490.v);
    fn_800849CC(DP(void, r23));
    fn_80084C0C(0x1000);
    {
        s32 mx = CS_S32(bss + 0xA84u + (u32)(r19 * 3 + j) * 4u);
        u32 red = tbl + (u32)r19 * 0xCu + (u32)j * 4u;
        s32 r9 = (s32)((u32)mx - CS_U32(r21 + 0x25C));
        s32 r4 = (s32)((u32)mx - CS_U32(r21 + 0x260));
        s32 r5 = (s32)((u32)mx - CS_U32(red));
        u32 f;
        f32 f2;
        u32 rr;

        if (r5 < r9) {
            CS_S32(red) = (s32)((u32)mx - (u32)r9);
            r5 = r9;
        }
        f = CS_U32(r21 + 0x128);
        if (!(f & 0x38000) || (f & 0x40000)) {
            if (!CS_PAUSED()) {
                if (r9 < r5) {
                    CS_S32(red) = (s32)(CS_U32(red) + 1u);
                    r5--;
                    if (r9 < r5) {
                        CS_S32(red) = (s32)(CS_U32(red) + 1u);
                        r5--;
                    }
                }
                if (r5 < r4) {
                    CS_S32(red) = 0;
                    r5 = r4;
                }
            }
        }
        f31 = PPC_FDIVS((f32)r4, (f32)mx);
        f2 = PPC_FDIVS((f32)r5, (f32)mx);
        r18 = PPC_FCTIWZ(PPC_FMULS(f30, PPC_FMULS(PPC_FMULS(lbl_8027B598.v, f31), f29)));
        r17 = PPC_FCTIWZ(PPC_FMULS(PPC_FMULS(lbl_8027B598.v, f2), f30));
        if (CS_S32(CS_U32(team + 0xBCu + (u32)j * 4u) + 0x260) == -1) return;
        rr = color >> 24;
        if (lbl_8027B490.v == f29) {
            f32 f0 = PPC_FSUBS(lbl_8027B490.v, f29);
            f32 f28b = PPC_FSUBS(lbl_8027B490.v, f2);
            u32 uvr = bss + 0x62Cu + (u32)r31 * 0x60u + (u32)j * 0x20u;

            fn_8015BA1C(DP(void, uvr), 0, PPC_FADDS(f0, f28b));
            init_tpl(0x84, (u32)r25);
            fn_80084C84(2, 0, 0);
            fn_80084BB4((s16)PPC_FCTIWZ(PPC_FNMSUBS(f30, PPC_FMULS(lbl_8027B598.v, PPC_FSUBS(f29, f28b)),
                                                    (f32)(s32)((u32)x + (u32)r28))),
                        (s16)(y - 0xD));
            set_tex_stretch(PPC_FCTIWZ(PPC_FMULS((f32)r17, f29)), 0x17);
            fn_80084B8C(0);
            set_rgba(CS_GRAY(rr, color & 0xFF));
            fn_80084AB0(lbl_8027B490.v);
            fn_800849CC(DP(void, uvr));
            fn_80084C0C(0x1000);
        }
        {
            f32 f1 = PPC_FNMSUBS(f29, f31, lbl_8027B490.v);
            u32 uvb = bss + 0x62Cu + (u32)(r31 + 1) * 0x60u + (u32)j * 0x20u;

            if (r18 == 0 || lbl_8027B564.v < f1) {
                f1 = lbl_8027B564.v;
                r18 = PPC_FCTIWZ(PPC_FMULS(lbl_8027B510.v, f30));
            }
            fn_8015BA1C(DP(void, uvb), 5, f1);
            init_tpl(0x84, (u32)r25);
            fn_80084C84(1, 0, 0);
            fn_80084BB4((s16)((u32)x + (u32)r28), (s16)(y - 0xD));
            set_tex_stretch((s16)(0u - (u32)r18), 0x17);
            fn_80084B8C(0);
            set_rgba(CS_GRAY(rr, color & 0xFF));
            fn_80084AB0(lbl_8027B490.v);
            fn_800849CC(DP(void, uvb));
            fn_80084C0C(0x1000);
        }
    }
}

/* chakra de un personaje en la selección (tipo 0; hueco 0/3 a la izquierda, 1 a la derecha, otro sin espejo): marco,
 * barra (+0x28C / 15360, 0.01-1, uv de BSS+0x97C) y, llena, el parpadeo (BSS+0xA5C, +6 por frame), el indicador de
 * cargas (BSS+0x92C: pasos y nivel 0-11, uv 4 de BSS+0x93C) con dos capas y el destello; si no, solo el marco y el
 * nivel a 0 */
void fn_8015DD70(void* o) {
    s32 x = PPC_FCTIWZ(F32(o, 0x3C)), y = PPC_FCTIWZ(F32(o, 0x40));
    u32 color = W32(o, 0xC0);
    s32 alpha = (s32)(color & 0xFF);
    s32 k = S32(o, 0xF0);
    s32 r23 = 0, r24, r26, r27, r30, r25;
    u32 bss = CS_BSS, c, uv;
    f32 f31;

    if (k == 0 || k == 3)
        r23 = 1;
    else if (k == 1)
        r23 = -1;
    r24 = (k == 0 || k == 3) ? -0x5D : 0x5D;
    init_tpl(0x83, 4);
    fn_80084C84(4, 0, 0);
    fn_80084BB4((s16)(x + r24), (s16)(y - 3));
    r26 = CS_MUL(r23, 0x9E);
    set_tex_stretch((s16)r26, 0);
    fn_80084B8C(0);
    r27 = CS_MUL(alpha, 0xB4) / 256;
    set_rgba((u32)r27);
    fn_80084AB0(lbl_8027B490.v);
    fn_80084C0C(0x1000);
    init_tpl2(0x83, 4);
    fn_80084C84(5, 0, 0);
    r24 = (s32)((u32)x + (u32)CS_MUL(r23, 0x4D));
    fn_80084BB4((s16)r24, (s16)(y + 5));
    set_tex_stretch(0, 0);
    fn_80084B8C(0);
    set_rgba((u32)r27);
    fn_80084AB0(lbl_8027B490.v);
    fn_80084C0C(0x1000);
    r27 = (k == 0 || k == 3) ? -0x5D : 0x5D;
    r30 = k % 2;
    c = CS_CHR(r30);
    f31 = PPC_FDIVS((f32)CS_S32(c + 0x28C), lbl_8027B540.v);
    if (lbl_8027B490.v < f31)
        f31 = lbl_8027B490.v;
    else if (f31 < lbl_8027B4CC.v)
        f31 = lbl_8027B4CC.v;
    r25 = (s32)((u32)r30 * 0x20u);
    uv = bss + 0x97Cu + (u32)r25;
    fn_8015BA1C(DP(void, uv), 2, f31);
    init_tpl(0x83, 4);
    fn_80084C84(4, 0, 0);
    r27 = (s32)((u32)x + (u32)r27);
    fn_80084BB4((s16)r27, (s16)(y - 3));
    set_tex_stretch(PPC_FCTIWZ(PPC_FMULS(PPC_FMULS(lbl_8027B59C.v, f31), (f32)r23)), 0);
    fn_80084B8C(0);
    set_rgba(color);
    fn_80084AB0(lbl_8027B490.v);
    fn_800849CC(DP(void, uv));
    fn_80084C0C(0x1000);
    if (lbl_8027B490.v <= f31) {
        u32 lv = bss + 0x92Cu + (u32)r30 * 8u;
        u32 bl = bss + 0xA5Cu + (u32)r30 * 4u;
        s32 t, r28;
        f32 f2;
        u32 uv2;

        if (!CS_PAUSED()) {
            s32 v;

            CS_S32(lv) = (s32)(CS_U32(lv) + 2u);
            if (CS_S32(lv) >= 0x3F) CS_S32(lv) = 0;
            v = CS_S32(lv + 4);
            if (v <= 10) CS_S32(lv + 4) = v + 1;
            CS_S32(bl) = (s32)(CS_U32(bl) + 6u);
            if (CS_S32(bl) > 0x200) CS_S32(bl) = 0;
        }
        t = CS_S32(bl);
        if (t < 0x100)
            f2 = PPC_FMULS((f32)t, lbl_8027B548.v);
        else
            f2 = PPC_FMULS((f32)(s32)(0x200u - (u32)t), lbl_8027B548.v);
        r28 = PPC_FCTIWZ(PPC_FMULS(lbl_8027B53C.v, PPC_FMULS(lbl_8027B54C.v, f2)));
        init_tpl(0x83, 4);
        fn_80084C84(0xB, 0, 0);
        fn_80084BB4((s16)r27, (s16)(y - 3));
        set_tex_stretch((s16)r26, 0);
        fn_80084B8C(0);
        set_rgba((u32)(CS_MUL(r28, alpha) / 256) | 0xFFFFFF00u);
        fn_80084AB0(lbl_8027B490.v);
        fn_800849CC(DP(void, uv));
        fn_80084C0C(0x1026);
        uv2 = bss + 0x93Cu + (u32)r25;
        f31 = PPC_FDIVS((f32)CS_S32(lv + 4), lbl_8027B550.v);
        fn_8015BA1C(DP(void, uv2), 4, f31);
        init_tpl2(0x83, 4);
        fn_80084C84(5, 0, 0);
        r25 = (s32)((u32)y +
                    (u32)PPC_FCTIWZ(PPC_FMADDS(lbl_8027B558.v, PPC_FSUBS(lbl_8027B490.v, f31), lbl_8027B5A0.v)));
        fn_80084BB4((s16)r24, (s16)r25);
        f31 = PPC_FMULS(lbl_8027B5A4.v, f31);
        set_tex_stretch(0, PPC_FCTIWZ(f31));
        fn_80084B8C(0);
        set_rgba(color);
        fn_80084AB0(lbl_8027B490.v);
        fn_800849CC(DP(void, uv2));
        fn_80084C0C(0x1000);
        init_tpl2(0x83, 4);
        fn_80084C84(5, 1, 1);
        fn_80084BB4((s16)r24, (s16)r25);
        set_tex_stretch(0, PPC_FCTIWZ(f31));
        fn_80084B8C(0);
        set_rgba((u32)(CS_MUL(alpha, 0x7F) / 256) | 0x7F7F7F00u);
        fn_80084AB0(lbl_8027B490.v);
        fn_800849CC(DP(void, uv2));
        fn_80084C0C(0x1026);
        r28 = (s32)(0xFFu - (u32)r28);
        init_tpl2(0x83, 4);
        fn_80084C84(5, 0, 0);
        fn_80084BB4((s16)r24, (s16)r25);
        set_tex_stretch(0, PPC_FCTIWZ(f31));
        fn_80084B8C(0);
        set_rgba((u32)(CS_MUL(r28, alpha) / 256) | 0xBFBFBF00u);
        fn_80084AB0(lbl_8027B490.v);
        fn_800849CC(DP(void, uv2));
        fn_80084C0C(0x1000);
        init_tpl2(0x83, 4);
        fn_80084C84(0xA, 0, 0);
        fn_80084BB4((s16)x, (s16)y);
        set_tex_stretch((s16)CS_MUL(r23, 0xC6), 0);
        fn_80084B8C(0);
        set_rgba(color);
        fn_80084AB0(lbl_8027B490.v);
        fn_80084C0C(0x1000);
        init_tpl2(0x82, 4);
        {
            u8 v = (u8)(CS_S32(lv) / 8);

            fn_80084C84(4, v, v);
        }
        fn_80084BB4((s16)((u32)x + (u32)CS_MUL(r23, 0x4C)), (s16)(y - 0x10));
        fn_80084B8C(0);
        set_rgba(color);
        fn_80084AB0(lbl_8027B5A8.v);
        fn_80084C0C(0x1026);
    } else {
        init_tpl2(0x83, 4);
        fn_80084C84(0xA, 0, 0);
        fn_80084BB4((s16)x, (s16)y);
        set_tex_stretch((s16)CS_MUL(r23, 0xC6), 0);
        fn_80084B8C(0);
        set_rgba(color);
        fn_80084AB0(lbl_8027B490.v);
        fn_80084C0C(0x1000);
        CS_S32(bss + 0x92Cu + (u32)r30 * 8u + 4u) = 0;
    }
}

/* barra de vida de un lado en la selección/combate (o+0x10: 0 = izquierda, 1 = derecha en espejo, 2 = el personaje 1
 * sin espejo): crece con BSS+0xA6C (hasta 20, sin pausa y sin espejo); vida (+0x260) y vida roja (lbl_80276A00, baja
 * 1-2 por frame hacia +0x260, o hacia +0x25C para el id 0x27; con la guardia de +0x128 o en pausa, a+0x8 = 1 si la
 * diferencia cambió); uv de BSS+0x9BC. Lado fuera de 0-2: el asm usa f29/r27/r28 del llamador sin iniciar; aquí 0.
 * SCON4: 0x60 → 0x61 en los lados 0 y 2 y el id 8 cuenta como 0x27 (ZTK cura la vida roja). */
void show_health_bars(void* o) {
    u32 bss = CS_BSS;
    s32 cnt = CS_S32(bss + 0xA6C);
    s32 x = PPC_FCTIWZ(F32(o, 0x3C)), y = PPC_FCTIWZ(F32(o, 0x40));
    f32 f28 = PPC_FDIVS((f32)cnt, lbl_8027B4E4.v);
    s32 r21 = PPC_FCTIWZ(PPC_FMULS(lbl_8027B5AC.v, f28));
    s32 r20 = 0, r28 = 0, r27 = 0, r24, r23, r22, r7, mx, id;
    u32 color, cp, c, red, sd, f;
    f32 f29 = 0.0f, f31, f30, f2;

    if (r21 == 0) r21 = 1;
    color = W32(o, 0xC0);
    switch (S32(o, 0x10)) {
    case 0:
        f29 = lbl_8027B490.v;
        r28 = 0;
        r27 = 1;
        r20 = SCON4() ? 0x61 : 0x60;
        break;
    case 1:
        f29 = lbl_8027B56C.v;
        r21 = -r21;
        r28 = 1;
        r27 = 3;
        r20 = -0x61;
        break;
    case 2:
        f29 = lbl_8027B490.v;
        r28 = 1;
        r27 = 3;
        r20 = SCON4() ? 0x61 : 0x60;
        break;
    default:
        break;
    }
    if (cnt < 0x14 && lbl_8027B490.v == f29 && !CS_PAUSED()) CS_S32(bss + 0xA6C) = (s32)(CS_U32(bss + 0xA6C) + 1u);
    f31 = PPC_FSUBS(lbl_8027B490.v, f28);
    fn_8015BA1C(DP(void, bss + 0x9BC), 0, f31);
    cp = GADDR(lbl_802261D8) + 0x2220u + (u32)r28 * 4u;
    c = CS_U32(cp);
    sd = (u32)r28 * 4u;
    red = GADDR(lbl_80276A00) + sd;
    mx = CS_S32(bss + 0xA84u + sd);
    r24 = (s32)((u32)mx - CS_U32(c + 0x260));
    r23 = (s32)((u32)mx - CS_U32(red));
    r7 = (s32)((u32)mx - CS_U32(c + 0x25C));
    r22 = (s32)((u32)r23 - (u32)r24);
    if (r23 < r24) {
        id = CS_S32(c + 0x1C);
        if (SCON4() && id == 8) id = 0x27;
        if (id == 0x27) {
            CS_S32(red) = (s32)((u32)mx - (u32)r7);
            r23 = r7;
        } else {
            CS_S32(red) = (s32)((u32)mx - (u32)r24);
            r23 = r24;
        }
    }
    f = CS_U32(c + 0x128);
    if ((!(f & 0x38000) || (f & 0x40000)) && !CS_PAUSED()) {
        s32 lim;

        id = CS_S32(c + 0x1C);
        if (SCON4() && id == 8) id = 0x27;
        lim = id == 0x27 ? r7 : r24;
        if (lim < r23) {
            CS_S32(red) = (s32)(CS_U32(red) + 1u);
            r23--;
            if (lim < r23) {
                CS_S32(red) = (s32)(CS_U32(red) + 1u);
                r23--;
            }
        }
    } else {
        CS_S32(W32(o, 0xA0) + 0x8) = r22 != CS_S32(GADDR(lbl_802769F8) + sd) ? 1 : 0;
    }
    init_tpl(0x83, 2);
    fn_80084C84(0, 0, 0);
    fn_80084BB4(PPC_FCTIWZ(PPC_FMADDS(PPC_FNMSUBS(lbl_8027B5B4.v, f28, lbl_8027B5B0.v), f29, (f32)x)),
                (s16)(y - 0x1E));
    set_tex_stretch((s16)r21, 0x3C);
    fn_80084B8C(0);
    set_rgba(color);
    fn_80084AB0(lbl_8027B490.v);
    fn_800849CC(DP(void, bss + 0x9BC));
    fn_80084C0C(0x1000);
    mx = CS_S32(bss + 0xA84u + sd);
    c = CS_U32(cp);
    f30 = PPC_FDIVS((f32)r24, (f32)mx);
    f2 = PPC_FDIVS((f32)r23, (f32)mx);
    r21 = PPC_FCTIWZ(PPC_FMULS(f29, PPC_FMULS(PPC_FMULS(lbl_8027B5B8.v, f30), f28)));
    r23 = PPC_FCTIWZ(PPC_FMULS(f28, PPC_FMULS(PPC_FMULS(lbl_8027B5B8.v, f2), f29)));
    if (CS_S32(c + 0x260) != -1) {
        u32 uv;
        f32 f1;

        if (r23 != 0 && lbl_8027B490.v == f28) {
            f32 f27 = PPC_FSUBS(lbl_8027B490.v, f2);

            uv = bss + 0x9BCu + (u32)r27 * 0x20u;
            fn_8015BA1C(DP(void, uv), 0, PPC_FADDS(f31, f27));
            init_tpl(0x83, 3);
            fn_80084C84(2, 0, 0);
            fn_80084BB4((s16)PPC_FCTIWZ(PPC_FNMSUBS(f29, PPC_FMULS(lbl_8027B5B8.v, PPC_FSUBS(f28, f27)),
                                                    (f32)(s32)((u32)x + (u32)r20))),
                        (s16)(y - 0x16));
            set_tex_stretch((s16)r23, 0x28);
            fn_80084B8C(0);
            set_rgba(color);
            fn_80084AB0(lbl_8027B490.v);
            fn_800849CC(DP(void, uv));
            fn_80084C0C(0x1000);
        }
        f1 = PPC_FNMSUBS(f28, f30, lbl_8027B490.v);
        if (r21 == 0 || lbl_8027B564.v < f1) {
            f1 = lbl_8027B564.v;
            r21 = PPC_FCTIWZ(PPC_FMULS(lbl_8027B510.v, f29));
        }
        uv = bss + 0x9BCu + (u32)(r27 + 1) * 0x20u;
        fn_8015BA1C(DP(void, uv), 5, f1);
        init_tpl(0x83, 3);
        fn_80084C84(1, 0, 0);
        fn_80084BB4((s16)((u32)x + (u32)r20), (s16)(y - 0x16));
        set_tex_stretch((s16)(0u - (u32)r21), 0x28);
        fn_80084B8C(0);
        set_rgba(color);
        fn_80084AB0(lbl_8027B490.v);
        fn_800849CC(DP(void, uv));
        fn_80084C0C(0x1000);
    }
    init_tpl2(0x83, 3);
    fn_80084C84(7, 0, 0);
    fn_80084BB4(PPC_FCTIWZ(PPC_FMADDS(lbl_8027B5BC.v, f29, (f32)x)), (s16)y);
    set_tex_stretch(PPC_FCTIWZ(PPC_FMULS(lbl_8027B5C0.v, f29)), 0);
    fn_80084B8C(0);
    set_rgba(color);
    fn_80084AB0(lbl_8027B490.v);
    fn_80084C0C(0x1000);
    CS_S32(GADDR(lbl_802769F8) + sd) = r22;
}

/* manejador de dibujo de la selección (tipos 0-2 de o+0xEC) y fn_800849C0 */
void fn_8015EABC(void* o) {
    switch (S32(o, 0xEC)) {
    case 0:
        fn_8015DD70(o);
        break;
    case 1:
        fn_8015CB34(o);
        break;
    case 2:
        fn_8015BF44(o);
        break;
    default:
        break;
    }
    fn_800849C0();
}

/* manejador de dibujo de las barras (tipos 0-3 de o+0xEC): la primera vez (a+0x4 = 0) prepara las tablas
 * (fn_8015EE70(2), fn_8015ED84, fn_8015EC48(a+0x18) o fn_8015EE70(1/3) según o+0xF0) y pone a+0x4 = 1; después dibuja */
void fn_8015EB18(void* o) {
    switch (S32(o, 0xEC)) {
    case 0:
        if (CS_S32(W32(o, 0xA0) + 0x4) == 0) {
            fn_8015EE70(2);
            CS_S32(W32(o, 0xA0) + 0x4) = 1;
        }
        show_health_bars(o);
        break;
    case 3:
        if (CS_S32(W32(o, 0xA0) + 0x4) == 0) {
            if (S32(o, 0xF0) == 0)
                fn_8015EE70(1);
            else
                fn_8015EE70(3);
            CS_S32(W32(o, 0xA0) + 0x4) = 1;
        }
        show_health_bars(o);
        break;
    case 1:
        if (CS_S32(W32(o, 0xA0) + 0x4) == 0) {
            fn_8015ED84();
            CS_S32(W32(o, 0xA0) + 0x4) = 1;
        }
        fn_8015D4C4(o);
        fn_8015CB34(o);
        break;
    case 2: {
        u32 a = W32(o, 0xA0);

        if (CS_S32(a + 0x4) == 0) {
            fn_8015EC48(CS_S32(a + 0x18));
            CS_S32(W32(o, 0xA0) + 0x4) = 1;
        }
        fn_8015C5C0(o);
        break;
    }
    default:
        break;
    }
    fn_800849C0();
}
/* RKO (15/10/26 21:33) — T5.66: los manejadores del tipo 2 que completan los despachadores fn_8015EABC y fn_8015EB18
 * (no los alcanza ningún escenario de «pad», pero sin ellos esos dos tipos se quedaban en stub), desde el asm. */
extern const gf32 lbl_8027B544, lbl_8027B554, lbl_8027B55C, lbl_8027B560;

/* chakra de un hueco k (0-3; el 3 solo con a+0x18 = 4) en la pantalla de 4 jugadores: dos piezas de marco, el marco
 * del indicador, la barra (+0x28C / 15360, 0.01-1, ×80, desde 1 de ancho; uv de BSS+0x2DC) y, llena, el parpadeo
 * (BSS+0xA5C, +6 por frame), el indicador de cargas (BSS+0x23C: pasos y nivel, uv 4 de BSS+0x25C) en dos capas y el
 * destello; si no, el nivel a 0. Nada si el personaje GameCfg.chr[k] no tiene vida (+0x260 = -1). */
void fn_8015BF44(void* o) {
    s32 x = PPC_FCTIWZ(F32(o, 0x3C)), y = PPC_FCTIWZ(F32(o, 0x40));
    s32 k = S32(o, 0xF0);
    u32 bss = CS_BSS, color, c, uv, lv, bl;
    s32 alpha, r26;
    f32 f30, f31;

    if (k == 3 && CS_S32(W32(o, 0xA0) + 0x18) != 4) return;
    color = W32(o, 0xC0);
    alpha = (s32)(color & 0xFF);
    init_tpl2(0x85, 1);
    fn_80084C84(4, 0, 0);
    fn_80084BB4((s16)(x + 4), (s16)(y + 3));
    set_tex_stretch(0, 0);
    fn_80084B8C(0);
    r26 = CS_MUL(alpha, 0xB4) / 256;
    set_rgba((u32)r26);
    fn_80084AB0(lbl_8027B490.v);
    fn_80084C0C(0x1000);
    init_tpl2(0x85, 1);
    fn_80084C84(5, 0, 0);
    fn_80084BB4((s16)(x + 0x34), (s16)(y - 3));
    set_tex_stretch(0, 0);
    fn_80084B8C(0);
    set_rgba((u32)r26);
    fn_80084AB0(lbl_8027B490.v);
    fn_80084C0C(0x1000);
    init_tpl2(0x85, 3);
    fn_80084C84(8, 0, 0);
    fn_80084BB4((s16)x, (s16)y);
    set_tex_stretch(0x8C, 0);
    fn_80084B8C(0);
    set_rgba(color);
    fn_80084AB0(lbl_8027B490.v);
    fn_80084C0C(0x1000);
    c = CS_CHR(k);
    if (CS_S32(c + 0x260) == -1) return;
    f30 = PPC_FDIVS((f32)CS_S32(c + 0x28C), lbl_8027B540.v);
    if (lbl_8027B490.v < f30)
        f30 = lbl_8027B490.v;
    else if (f30 < lbl_8027B4CC.v)
        f30 = lbl_8027B4CC.v;
    f31 = PPC_FMULS(lbl_8027B544.v, f30);
    uv = bss + 0x2DCu + (u32)k * 0x20u;
    if (lbl_8027B490.v <= f31) {
        fn_8015BA1C(DP(void, uv), 2, f30);
        init_tpl(0x85, 2);
        fn_80084C84(4, 0, 0);
        fn_80084BB4((s16)(x - 0x24), (s16)(y - 3));
        set_tex_stretch(PPC_FCTIWZ(f31), 0);
        fn_80084B8C(0);
        set_rgba(color);
        fn_80084AB0(lbl_8027B490.v);
        fn_800849CC(DP(void, uv));
        fn_80084C0C(0x1000);
    }
    lv = bss + 0x23Cu + (u32)k * 8u;
    bl = bss + 0xA5Cu + (u32)k * 4u;
    if (lbl_8027B490.v <= f30) {
        s32 t, r24, v;
        f32 f2;
        u32 uv2;

        if (!CS_PAUSED()) {
            CS_S32(lv) = (s32)(CS_U32(lv) + 2u);
            if (CS_S32(lv) >= 0x3F) CS_S32(lv) = 0;
            v = CS_S32(lv + 4);
            if (v <= 10) CS_S32(lv + 4) = v + 1;
            CS_S32(bl) = (s32)(CS_U32(bl) + 6u);
            if (CS_S32(bl) > 0x200) CS_S32(bl) = 0;
        }
        t = CS_S32(bl);
        if (t < 0x100)
            f2 = PPC_FMULS((f32)t, lbl_8027B548.v);
        else
            f2 = PPC_FMULS((f32)(s32)(0x200u - (u32)t), lbl_8027B548.v);
        r26 = PPC_FCTIWZ(PPC_FMULS(lbl_8027B53C.v, PPC_FMULS(lbl_8027B54C.v, f2)));
        init_tpl(0x85, 2);
        fn_80084C84(0xA, 0, 0);
        fn_80084BB4((s16)(x - 0x24), (s16)(y - 3));
        fn_80084B8C(0);
        set_rgba((u32)(CS_MUL(r26, alpha) / 256) | 0xFFFFFF00u);
        fn_80084AB0(lbl_8027B490.v);
        fn_800849CC(DP(void, uv));
        fn_80084C0C(0x1026);
        uv2 = bss + 0x25Cu + (u32)k * 0x20u;
        f30 = PPC_FDIVS((f32)CS_S32(lv + 4), lbl_8027B550.v);
        fn_8015BA1C(DP(void, uv2), 4, f30);
        init_tpl2(0x85, 1);
        fn_80084C84(5, 0, 0);
        r24 = (s32)((u32)y +
                    (u32)PPC_FCTIWZ(PPC_FMADDS(lbl_8027B558.v, PPC_FSUBS(lbl_8027B490.v, f30), lbl_8027B554.v)));
        fn_80084BB4((s16)(x + 0x34), (s16)r24);
        f31 = PPC_FMULS(lbl_8027B55C.v, f30);
        set_tex_stretch(0, PPC_FCTIWZ(f31));
        fn_80084B8C(0);
        set_rgba(color);
        fn_80084AB0(lbl_8027B490.v);
        fn_800849CC(DP(void, uv2));
        fn_80084C0C(0x1000);
        init_tpl2(0x85, 1);
        fn_80084C84(5, 1, 1);
        fn_80084BB4((s16)(x + 0x34), (s16)r24);
        set_tex_stretch(0, PPC_FCTIWZ(f31));
        fn_80084B8C(0);
        set_rgba((u32)(CS_MUL(alpha, 0x7F) / 256) | 0x7F7F7F00u);
        fn_80084AB0(lbl_8027B490.v);
        fn_800849CC(DP(void, uv2));
        fn_80084C0C(0x1026);
        r26 = (s32)(0xFFu - (u32)r26);
        init_tpl2(0x85, 1);
        fn_80084C84(5, 0, 0);
        fn_80084BB4((s16)(x + 0x34), (s16)r24);
        set_tex_stretch(0, PPC_FCTIWZ(f31));
        fn_80084B8C(0);
        set_rgba((u32)(CS_MUL(r26, alpha) / 256) | 0xBFBFBF00u);
        fn_80084AB0(lbl_8027B490.v);
        fn_800849CC(DP(void, uv2));
        fn_80084C0C(0x1000);
        init_tpl2(0x82, 3);
        {
            u8 b = (u8)(CS_S32(lv) / 8);

            fn_80084C84(4, b, b);
        }
        fn_80084BB4((s16)(x + 0x34), (s16)(y - 0x14));
        fn_80084B8C(0);
        set_rgba(color);
        fn_80084AB0(lbl_8027B490.v);
        fn_80084C0C(0x1026);
    } else {
        CS_S32(lv + 4) = 0;
    }
}

/* barra de vida de un hueco k (0-3; el 3 solo con a+0x18 = 4) en la pantalla de 4 jugadores, sin nada con a+0x14 = 0:
 * crece con BSS+0xA6C[k] (hasta 20, sin pausa); vida (+0x260 sobre BSS+0xA84[k]) y vida roja (TBL+0x9C[k] =
 * lbl_80213CEC, baja 1-2 por frame hacia +0x260, o hacia +0x25C para el id 0x27, y nunca por debajo de la vida);
 * uv de BSS+0x35C (franja k·2+1 y la siguiente). Con k fuera de 0-3 el asm usa r29 del llamador sin iniciar: aquí 0. */
void fn_8015C5C0(void* o) {
    s32 k = S32(o, 0xF0);
    u32 bss = CS_BSS, cntp = bss + 0xA6Cu + (u32)k * 4u, a, c, red, color, uv;
    s32 cnt = CS_S32(cntp);
    s32 x = PPC_FCTIWZ(F32(o, 0x3C)), y = PPC_FCTIWZ(F32(o, 0x40));
    f32 f30 = PPC_FDIVS((f32)cnt, lbl_8027B4E4.v), f29, f31, f28, f1;
    s32 r26 = PPC_FCTIWZ(PPC_FMULS(lbl_8027B480.v, f30));
    s32 r29 = 0, mx, r6, r7, r10, r24, r25;
    u32 f;

    a = W32(o, 0xA0);
    if (CS_S32(a + 0x14) == 0) return;
    if (k == 0) {
        r29 = 1;
    } else if (k == 1) {
        r29 = 3;
    } else if (k == 2) {
        r29 = 5;
    } else if (k == 3) {
        r29 = 7;
        if (CS_S32(a + 0x18) != 4) return;
    }
    if (cnt < 0x14 && !CS_PAUSED()) CS_S32(cntp) = (s32)(CS_U32(cntp) + 1u);
    c = CS_CHR(k);
    mx = CS_S32(bss + 0xA84u + (u32)k * 4u);
    red = GADDR(lbl_80213C50) + 0x9Cu + (u32)k * 4u;
    r6 = (s32)((u32)mx - CS_U32(c + 0x260));
    r7 = (s32)((u32)mx - CS_U32(red));
    r10 = (s32)((u32)mx - CS_U32(c + 0x25C));
    if (r7 < r6) {
        if (CS_S32(c + 0x1C) == 0x27) {
            CS_S32(red) = (s32)((u32)mx - (u32)r10);
            r7 = r10;
        } else {
            CS_S32(red) = (s32)((u32)mx - (u32)r6);
            r7 = r6;
        }
    }
    f = CS_U32(c + 0x128);
    if ((!(f & 0x38000) || (f & 0x40000)) && !CS_PAUSED()) {
        s32 lim = CS_S32(c + 0x1C) == 0x27 ? r10 : r6;

        if (lim < r7) {
            CS_S32(red) = (s32)(CS_U32(red) + 1u);
            r7--;
            if (lim < r7) {
                CS_S32(red) = (s32)(CS_U32(red) + 1u);
                r7--;
            }
        }
        if (r7 < r6) {
            CS_S32(red) = 0;
            r7 = r6;
        }
    }
    color = W32(o, 0xC0);
    f29 = PPC_FSUBS(lbl_8027B490.v, f30);
    f31 = PPC_FDIVS((f32)r6, (f32)mx);
    f28 = PPC_FDIVS((f32)r7, (f32)mx);
    r24 = PPC_FCTIWZ(PPC_FMULS(PPC_FMULS(lbl_8027B560.v, f31), f30));
    r25 = PPC_FCTIWZ(PPC_FMULS(lbl_8027B560.v, f28));
    fn_8015BA1C(DP(void, bss + 0x35C), 5, f29);
    init_tpl(0x85, 0);
    fn_80084C84(0, 0, 0);
    fn_80084BB4((s16)(x + 0x2D), (s16)(y - 0x14));
    set_tex_stretch((s16)(0u - (u32)r26), 0x28);
    fn_80084B8C(0);
    set_rgba(color);
    fn_80084AB0(lbl_8027B490.v);
    fn_800849CC(DP(void, bss + 0x35C));
    fn_80084C0C(0x1000);
    if (CS_S32(c + 0x260) != -1) {
        if (r25 != 0 && lbl_8027B490.v == f30) {
            f28 = PPC_FSUBS(lbl_8027B490.v, f28);
            uv = bss + 0x35Cu + (u32)r29 * 0x20u;
            fn_8015BA1C(DP(void, uv), 0, PPC_FADDS(f29, f28));
            init_tpl(0x85, 0);
            fn_80084C84(2, 0, 0);
            fn_80084BB4((s16)PPC_FCTIWZ(PPC_FNMSUBS(lbl_8027B560.v, PPC_FSUBS(f30, f28), (f32)(x + 0x2D))),
                        (s16)(y - 0xF));
            set_tex_stretch(PPC_FCTIWZ(PPC_FMULS((f32)r25, f30)), 0x1A);
            fn_80084B8C(0);
            set_rgba(color);
            fn_80084AB0(lbl_8027B490.v);
            fn_800849CC(DP(void, uv));
            fn_80084C0C(0x1000);
        }
        f1 = PPC_FNMSUBS(f30, f31, lbl_8027B490.v);
        if (r24 == 0 || lbl_8027B564.v < f1) {
            r24 = 2;
            f1 = lbl_8027B564.v;
        }
        uv = bss + 0x35Cu + (u32)(r29 + 1) * 0x20u;
        fn_8015BA1C(DP(void, uv), 5, f1);
        init_tpl(0x85, 0);
        fn_80084C84(1, 0, 0);
        fn_80084BB4((s16)(x + 0x2D), (s16)(y - 0xF));
        set_tex_stretch((s16)(0u - (u32)r24), 0x1A);
        fn_80084B8C(0);
        set_rgba(color);
        fn_80084AB0(lbl_8027B490.v);
        fn_800849CC(DP(void, uv));
        fn_80084C0C(0x1000);
    }
    init_tpl2(0x85, 2);
    fn_80084C84(7, 0, 0);
    fn_80084BB4((s16)(x + 0x31), (s16)y);
    set_tex_stretch(0, 0);
    fn_80084B8C(0);
    set_rgba(color);
    fn_80084AB0(lbl_8027B490.v);
    fn_80084C0C(0x1000);
}
/* RKO (16/10/26 19:07) — T5.68 (personajes): fn_80156E58, manejador de proyectil de la tabla lbl_80213490 (un agarre: 534
 * llamadas en tools/pad/chr_vs_sik_cho.pad, Shikamaru contra Choji), desde el asm. Al entrar lee el dueño (+0xC8), el
 * modelo (+0xD8), el compañero del dueño (+0x40) y el rival alcanzado (+0x68), en todos los estados (como el asm).
 * 0 = orientar el modelo (giro x de +0xEC − 0x4000 y giro y de +0xE8 − ángulo +0x1B0 del compañero), colocarlo en el
 * hueco 3 del dueño (no del compañero, a diferencia de pjb_launch) a la altura del suelo (fn_80062090), lanzarlo con el ángulo relativo al dueño (velocidad, matriz
 * al modelo con el flag 0x20, ángulos y +0x188 = 0) y evento 0 con GameState +0x860 = dueño, +0x864 = hueco 0 del dueño
 * (en crudo) y +0x868/+0x86C/+0x870 = p+0x198/+0x10/+0xB8. 0xA: con rival que tenga el bit 0x20 de +0x144 y no el de
 * +0x87C, +0x860 = dueño, +0x864 = rival, +0x868 = hueco 0 del rival, +0x86C/+0x870 como arriba y evento 0x15; después,
 * bit 0x20 en +0x87C del rival y +0x68 = 0. 0xEF espera +0xC0 frames y pasa a +0xBC; 0xF0 → 0xF1 → -1 y devuelve 1; los
 * demás (0x32, 0x3C, 0xEE…), nada. */
s32 fn_80156E58(void* proj);

static void pj6e58_event(u32 o, u32 id) {
    GS_U32(0x58) = id;
    GS_U32(0x54) = PJ_U32(o + 0x4) + 1;
    TskSendMsgTOT(0x10, 0x800, 1);
}

s32 fn_80156E58(void* proj) {
    u32 p = GADDR(proj);
    s32 st = PJ_S32(p + 0xB8);
    u32 o = PJ_U32(p + 0xC8), mdl = PJ_U32(p + 0xD8), part = PJ_U32(o + 0x40), t = PJ_U32(p + 0x68);

    switch (st) {
    case 0: {
        u32 rel = PJ_U32(p + 0xE8) - PJ_U32(part + 0x1B0), e = PJ_U32(p + 0xEC), tb, q, j;
        gf32 m[12], r[12];

        PSMTXIdentity((f32*)m);
        tb = lbl_8027703C.v;
        PSMTXRotTrig((f32*)r, 0x58, PJ_SIN(tb, e - 0x4000u), PJ_COS(tb, e - 0x4000u));
        PSMTXConcat((f32*)r, (f32*)m, (f32*)m);
        tb = lbl_8027703C.v;
        PSMTXRotTrig((f32*)r, 0x59, PJ_SIN(tb, rel), PJ_COS(tb, rel));
        PSMTXConcat((f32*)r, (f32*)m, (f32*)m);
        q = PJ_U32(o + 0x114);
        j = GADDR(fn_80114B0C(DP(void, q), DP(void, PJ_U32(q + 0x3C)), 3, -1));
        PJ_U32(p + 0x100) = PJ_U32(j + 0xC);
        PJ_U32(p + 0x104) = PJ_U32(j + 0x1C);
        PJ_U32(p + 0x108) = PJ_U32(j + 0x2C);
        PJ_F32(p + 0x104) = fn_80062090();
        rel = PJ_U32(p + 0xE8) - PJ_U32(o + 0x1B0);
        e = PJ_U32(p + 0xEC);
        tb = lbl_8027703C.v;
        PJ_F32(p + 0x118) = PPC_FMULS(PPC_FMULS(PJ_F32(p + 0xFC), PJ_SIN(tb, rel)), PJ_SIN(tb, e));
        tb = lbl_8027703C.v;
        PJ_F32(p + 0x11C) = PPC_FMULS(PJ_F32(p + 0xFC), -PJ_COS(tb, e));
        tb = lbl_8027703C.v;
        PJ_F32(p + 0x120) = PPC_FMULS(PPC_FMULS(PJ_F32(p + 0xFC), PJ_COS(tb, rel)), PJ_SIN(tb, e));
        PSMTXCopy((f32*)m, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        PJ_U32(p + 0xF0) = rel;
        PJ_U32(p + 0xF4) = PJ_U32(p + 0xEC);
        PJ_U32(p + 0x30) = 0u - PJ_U32(p + 0xF0);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        PJ_U32(p + 0x188) = 0;
        GS_U32(0x860) = o;
        q = PJ_U32(o + 0x114);
        GS_U32(0x864) = GA_RAW(fn_80114B0C(DP(void, q), DP(void, PJ_U32(q + 0x3C)), 0, -1));
        GS_U32(0x868) = p + 0x198;
        GS_U32(0x86C) = p + 0x10;
        GS_U32(0x870) = p + 0xB8;
        pj6e58_event(o, 0);
        break;
    }
    case 0xA:
        if (t != 0 && (PJ_U32(t + 0x144) & 0x20) && !(PJ_U32(t + 0x87C) & 0x20)) {
            u32 q;

            GS_U32(0x860) = o;
            GS_U32(0x864) = t;
            q = PJ_U32(t + 0x114);
            GS_U32(0x868) = GA_RAW(fn_80114B0C(DP(void, q), DP(void, PJ_U32(q + 0x3C)), 0, -1));
            GS_U32(0x86C) = p + 0x10;
            GS_U32(0x870) = p + 0xB8;
            pj6e58_event(o, 0x15);
            PJ_U32(t + 0x87C) |= 0x20;
            PJ_U32(p + 0x68) = 0;
        }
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
        return 1;
    }
    return 0;
}
/* RKO (28/10/26 19:04) — T5.75 (P4): fn_801571C4, manejador de proyectil de la tabla lbl_80213490 (lo llama fn_8010742C), desde el asm (era
 * stub; con Kidōmaru (33) sus técnicas de chakra lo alcanzaban unas 4900 veces en las dos versiones en el barrido de T7.12). Mismo
 * esquema que fn_80157554: p+0xB8 estado (cmpwi), +0xBC siguiente, +0xC0 espera; o = dueño (p+0xC8 = w+0x4), r = su rival
 * (o+0x40), modelo p+0xD8 (= w+0x14). Estados:
 *  - 0: matriz giro X (p+0xEC - 0x4000) · giro Y (p+0xE8 - r+0x1B0) con la tabla de senos (lbl_8027703C, índice (a + 2) >> 2
 *    con signo, coseno 0x1000 más allá), copiada al modelo (+0x3C, +0x74) con su 0x20; p+0x100..+0x108 = traslación del hueco 3
 *    de r (fn_80114B0C con su +0x114 y el +0x3C de este, sin alternativa) con la y + 35 (fadd en doble + frsp); velocidad
 *    p+0x118 = p+0xFC·sen a·sen b, +0x11C = p+0xFC·(-cos b), +0x120 = p+0xFC·cos a·sen b (a = p+0xE8 - o+0x1B0, b = p+0xEC;
 *    fmuls en el orden del asm); p+0xF0 = a, p+0xF4 = b, p+0x30 = -p+0xF0, p+0x34/+0x38/+0x188 = 0; y evento de escena 0xB
 *    (GameState +0x860 = o, +0x864 = matriz del hueco 0 de r, +0x868 = p+0x198, +0x86C = p+0x10, +0x870 = p+0xB8, +0x54 =
 *    o+0x4 + 1) con mensaje 0x800 a las tareas 0x10;
 *  - 0xA: con p+0x198 (un modelo), p+0x100..+0x108 = traslación de su hueco 0 (fn_80114AE4) con la y + 10 (fadd en doble +
 *    frsp); y con p+0x68 (un personaje, leído al entrar) con el bit 0x20 en +0x144: evento de escena 0xC (+0x860 = él, +0x864
 *    = matriz de su hueco 0, +0x54 = o+0x4 + 1), mensaje 0x800 y p+0x68 = 0;
 *  - 0xEF: espera (+0xC0 - 1; al llegar a ≤ 0, +0xB8 = +0xBC); 0xF0/0xF1: fin (-1, devuelve 1); el resto (0x32, 0x3C, 0xEE…),
 *    nada. Sin parches de SCON4 en el rango. */
extern const gf64 lbl_8027B330;    /* 35.0 */
extern const gf64 lbl_8027B338;    /* 10.0 */
s32 fn_801571C4(void* proj);

s32 fn_801571C4(void* proj) {
    u32 p = GADDR(proj);
    s32 st = PJ_S32(p + 0xB8);
    u32 o = PJ_U32(p + 0xC8);
    u32 mdl = PJ_U32(p + 0xD8);
    u32 r = PJ_U32(o + 0x40);
    u32 c = PJ_U32(p + 0x68);
    s32 ret = 0;

    switch (st) {
    case 0: {
        gf32 m[12], t[12];   /* sp+0x50, sp+0x20 */
        u32 a2 = PJ_U32(p + 0xE8) - PJ_U32(r + 0x1B0);
        u32 b = PJ_U32(p + 0xEC);
        u32 tb, q, j, a, g;
        f32 y, sa, sb, ca, cb;

        PSMTXIdentity((f32*)m);
        tb = lbl_8027703C.v;
        PSMTXRotTrig((f32*)t, 0x58, PJ_SIN(tb, b - 0x4000u), PJ_COS(tb, b - 0x4000u));
        PSMTXConcat((f32*)t, (f32*)m, (f32*)m);
        tb = lbl_8027703C.v;
        PSMTXRotTrig((f32*)t, 0x59, PJ_SIN(tb, a2), PJ_COS(tb, a2));
        PSMTXConcat((f32*)t, (f32*)m, (f32*)m);
        q = PJ_U32(r + 0x114);
        j = GADDR(fn_80114B0C(DP(void, q), DP(void, PJ_U32(q + 0x3C)), 3, -1));
        y = PJ_F32(j + 0x1C);
        PJ_F32(p + 0x100) = PJ_F32(j + 0xC);
        PJ_F32(p + 0x104) = PPC_FRSP(lbl_8027B330.v + (f64)y);
        PJ_F32(p + 0x108) = PJ_F32(j + 0x2C);
        a = PJ_U32(p + 0xE8) - PJ_U32(o + 0x1B0);
        b = PJ_U32(p + 0xEC);
        tb = lbl_8027703C.v;
        sa = PJ_SIN(tb, a);
        sb = PJ_SIN(tb, b);
        PJ_F32(p + 0x118) = PPC_FMULS(PPC_FMULS(PJ_F32(p + 0xFC), sa), sb);
        tb = lbl_8027703C.v;
        cb = PJ_COS(tb, b);
        PJ_F32(p + 0x11C) = PPC_FMULS(PJ_F32(p + 0xFC), -cb);
        tb = lbl_8027703C.v;
        ca = PJ_COS(tb, a);
        sb = PJ_SIN(tb, b);
        PJ_F32(p + 0x120) = PPC_FMULS(PPC_FMULS(PJ_F32(p + 0xFC), ca), sb);
        PSMTXCopy((f32*)m, DP(f32, PJ_U32(mdl + 0x3C) + 0x74));
        PJ_U32(PJ_U32(mdl + 0x3C) + 0x0) |= 0x20;
        PJ_U32(p + 0xF0) = a;
        PJ_U32(p + 0xF4) = PJ_U32(p + 0xEC);
        PJ_U32(p + 0x30) = 0u - PJ_U32(p + 0xF0);
        PJ_U32(p + 0x34) = 0;
        PJ_U32(p + 0x38) = 0;
        PJ_U32(p + 0x188) = 0;
        GS_U32(0x860) = o;
        q = PJ_U32(r + 0x114);
        g = GA_RAW(fn_80114B0C(DP(void, q), DP(void, PJ_U32(q + 0x3C)), 0, -1));
        GS_U32(0x864) = g;
        GS_U32(0x868) = p + 0x198;
        GS_U32(0x86C) = p + 0x10;
        GS_U32(0x870) = p + 0xB8;
        GS_U32(0x58) = 0xB;
        GS_U32(0x54) = PJ_U32(o + 0x4) + 1;
        TskSendMsgTOT(0x10, 0x800, 1);
        break;
    }
    case 0xA: {
        u32 mp = PJ_U32(p + 0x198);

        if (mp != 0) {
            u32 j = GADDR(fn_80114AE4(DP(void, mp), 0));
            f32 y = PJ_F32(j + 0x1C);

            PJ_F32(p + 0x100) = PJ_F32(j + 0xC);
            PJ_F32(p + 0x104) = PPC_FRSP(lbl_8027B338.v + (f64)y);
            PJ_F32(p + 0x108) = PJ_F32(j + 0x2C);
        }
        if (c != 0 && (PJ_U32(c + 0x144) & 0x20)) {
            u32 q, g;

            GS_U32(0x860) = c;
            q = PJ_U32(c + 0x114);
            g = GA_RAW(fn_80114B0C(DP(void, q), DP(void, PJ_U32(q + 0x3C)), 0, -1));
            GS_U32(0x864) = g;
            GS_U32(0x58) = 0xC;
            GS_U32(0x54) = PJ_U32(o + 0x4) + 1;
            TskSendMsgTOT(0x10, 0x800, 1);
            PJ_U32(p + 0x68) = 0;
        }
        break;
    }
    case 0xEF: {
        s32 n = (s32)(PJ_U32(p + 0xC0) - 1);

        PJ_S32(p + 0xC0) = n;
        if (n <= 0) PJ_U32(p + 0xB8) = PJ_U32(p + 0xBC);
        break;
    }
    case 0xF0:
        PJ_S32(p + 0xB8) = 0xF1;
        /* fallthrough */
    case 0xF1:
        PJ_S32(p + 0xB8) = -1;
        ret = 1;
        break;
    }
    return ret;
}

/* RKO (29/10/26 11:11) — T5.77 (P2): fn_80158710 (tipo especial 45 de TCG_UpdateCellData), desde el asm: el detalle de una
 * fila de la ランキング. Recibe la DIRECCIÓN de la local celda de TCG_UpdateCellData (TcgCell** como void**, puntero del
 * host, como los tipos de tcg_type.c); solo la lee. c+0xEC = fila (0-9, -1 = la nueva), c+0xF0 = flags: un bit por tabla de récords
 * de lbl_80224B58 (fn_80056558(fila, k), registros de 0x28 B): 0x10000 → k 2, 0x20000 → 5, 0x40000 → 4, 0x80000 → la
 * tabla de fn_800D47BC/fn_800D47A4 (fila + 1), 0x100000 → 3, 0x200000 → 6, 0x400000 → 7, 0x800000 → 8, 0x1000000 → 9,
 * 0x2000000 → 10. Del registro: el valor (+0x10, +0x14 o +0x1C, según la tabla), los personajes (s16 +0x20, +0x22 y +0x24;
 * un 0 cuenta como 1) y el nombre (5 caracteres en +0x0 y, en las tablas 6 y 7, otros 5 en +0x5); fn_800D434C(k, fila) da
 * el puesto. Dibuja (fn_800824EC, textura 0x87): el marco (0x23A × 0x48), los retratos de los personajes (fondo 0x42 y
 * marco 0x48, uv 5/6 con lbl_80214754[pj − 1]) solo si la fila cabe en el recorte x 0x97-0x209 / y 0x4A-0x1BC, el puesto
 * (uv 0xC), el nombre (uv 0xA, tabla de 88 caracteres; el 84 es el espacio y los de detrás se corren 3), el valor
 * (fn_800DD7F8, fn_800DD254 o fn_800DD49C con sus marcas uv 8/7) y el número de fila (uv 9/0xD; con 0x80000, el
 * fondo gira con lbl_8027742C · 182,04, que avanza 0,1 por llamada en coma flotante y se trunca: en la práctica no se
 * mueve de 0). Recortes con fn_800828E8 y, al final, la pantalla entera.
 * Registros sin iniciar del asm: con flags sin ninguno de esos bits (o solo 0x80000) el asm usa r18 (puesto), r23
 * (registro) y r24 (personaje) que trae del llamador; aquí empiezan a 0 (el arnés de ppcdiff arranca con los no volátiles
 * a 0). El juego no crea celdas de tipo 45 sin uno de esos bits (los pone el guion de la ランキング). */
u8* fn_80056558(s32 idx, s32 k);          /* code_8005633c.c: registro idx de la tabla k (lbl_80224B58) */
s32 fn_800D434C(s32 k, s32 idx);          /* stg_obj.c: puesto de la fila */
s32 fn_800D47A4(s32 i);                   /* stg_obj.c: lbl_80242BC8[i].+0x4 */
s32 fn_800D47BC(s32 i);                   /* stg_obj.c: lbl_80242BC8[i].+0x0 */
void fn_800DD7F8(s32 tex, s32 x, s32 y, s32 a3, s32 a4, s32 w, s32 h, u32 rgba, s32 val, s32 n, s32 z);
void fn_800DD254(s32 tex, s32 x, s32 y, s32 a3, s32 a4, u32 rgba, s32 val, s32 n, s32 f);
void fn_800DD49C(s32 tex, s32 x, s32 y, s32 a3, s32 a4, s32 w, s32 h, u32 rgba, s32 val, s32 n, s32 z, s32 k);
void fn_800824EC(u16 tex, s16 x, s16 y, s32 rot, u32 rgba, s16 w, s16 h, u32 uv);
void fn_800828E8(s16 x0, s16 x1, s16 y0, s16 y1);
extern gu32 lbl_8027742C;                 /* .sbss: ángulo del fondo del número de fila (u32) */
extern u8 lbl_80214754[];                 /* .data: s16 por personaje (1..): celda de su retrato */
extern const gf32 lbl_8027B488;           /* 182.04445 (65536 / 360) */
extern const gf32 lbl_8027B4A0;           /* 0.1 */
extern const gf32 lbl_8027B4A4;           /* 320.0 */
extern const gf32 lbl_8027B4A8;           /* 19.0 */
void fn_80158710(void** pc);

/* uv de fn_800824EC: (grupo << 16) | (v & 0xFF) · 0x101 (los rlwinm/clrlwi/oris/or del asm) */
#define RK_UV(g, v)  (((u32)(g) << 16) | (((u32)(v) & 0xFFu) << 8) | ((u32)(v) & 0xFFu))
/* retrato del personaje pj: lbl_80214754[pj - 1] (lhax, índice en u32 como el asm) */
#define RK_PJ(pj)    (DP(gs16, GADDR(lbl_80214754) - 2u + (u32)(s32)(pj) * 2u)->v)
/* y de la celda (fctiwz de c+0x40, releída en cada llamada como el asm) */
#define RK_Y()       PPC_FCTIWZ(F32(c, 0x40))

/* un carácter del nombre: el 84 (espacio) no se dibuja; los de detrás se corren 3 */
static void rk_char(s8 ch, s16 x, s16 y, u32 rgba, s16 h) {
    s32 r = (s8)(ch % 88);

    if (r == 0x54) return;
    if (r > 0x54) r -= 3;
    r = (s8)r;
    fn_800824EC(0x87, x, y, 0, rgba, 0x1A, h, RK_UV(0xA, r));
}

/* valor de las tablas 6 y 8 (dos marcas) y de las 7 y 9 (una), en el orden de bits del asm */
static void rk_val2(u8* c, s32 x19, u32 rgba, s32 val) {
    fn_800DD7F8(0x87, x19 + 0x1CC, RK_Y(), 0xF, 0x1C, 0x64, 0x64, rgba, val, 7, 0);
    fn_800824EC(0x87, (s16)(x19 + 0x1E2), (s16)RK_Y(), 0, rgba, 0x1C, 0x1C, 0x80404);
    fn_800824EC(0x87, (s16)(x19 + 0x1FC), (s16)RK_Y(), 0, rgba, 0x1C, 0x1C, 0x80505);
}

static void rk_val1(u8* c, s32 x19, u32 rgba, s32 val) {
    fn_800DD7F8(0x87, x19 + 0x1F8, RK_Y(), 0xF, 0x1C, 0x64, 0x64, rgba, val, 7, 0);
    fn_800824EC(0x87, (s16)(x19 + 0x20E), (s16)RK_Y(), 0, rgba, 0x1C, 0x1C, 0x80000);
}

void fn_80158710(void** pc) {
    u8* c = (u8*)*pc;
    s32 idx = S32(c, 0xEC);                  /* r28 */
    u32 fl = W32(c, 0xF0);              /* r29 */
    u32 rgba;                            /* r31 */
    s32 y0, x19, x17, sx;
    s32 val = 0;                         /* r27 */
    s32 pj1 = 0, pj2 = 0, pj3 = 0;       /* r24, r26, r22 */
    s32 rank = 0;                        /* r18 */
    u32 rec = 0;                         /* r23 */
    u32 rec5 = 0;                        /* r20 */
    s32 cut, k;
    u32 f80000;
    u8* r;

    lbl_8027742C.v = PPC_FP2U(PPC_FADDS((f32)lbl_8027742C.v, lbl_8027B4A0.v));
    rgba = W32(c, 0xC0);
    y0 = PPC_FCTIWZ(F32(c, 0x40));                                         /* r25 */
    x19 = PPC_FCTIWZ(PPC_FSUBS(F32(c, 0x3C), lbl_8027B4A4.v));             /* r19 */
    fn_800828E8(0, 0x280, 0x4A, 0x1BC);
    fn_800824EC(0x87, (s16)PPC_FCTIWZ(F32(c, 0x3C)), (s16)PPC_FCTIWZ(F32(c, 0x40)), 0, rgba, 0x23A, 0x48, 0xE0000);

    k = -1;
    if (fl & 0x10000) {
        k = 2;
    } else if (fl & 0x20000) {
        k = 5;
    } else if (fl & 0x40000) {
        k = 4;
    } else if (fl & 0x80000) {
        pj1 = fn_800D47BC(idx + 1);
        val = fn_800D47A4(idx + 1);
    } else if (fl & 0x100000) {
        k = 3;
    } else if (fl & 0x200000) {
        k = 6;
    } else if (fl & 0x400000) {
        k = 7;
    } else if (fl & 0x800000) {
        k = 8;
    } else if (fl & 0x1000000) {
        k = 9;
    } else if (fl & 0x2000000) {
        k = 10;
    }
    if (k >= 0) {
        r = fn_80056558(idx, k);
        rec = GADDR(r);
        if (k >= 6) pj2 = S16(r, 0x22);
        switch (k) {
        case 4: case 7: case 9:
            val = S32(r, 0x10);
            break;
        case 3: case 10:
            val = S32(r, 0x14);
            break;
        default:
            val = S32(r, 0x1C);
            break;
        }
        if (k == 6 || k == 7) rec5 = rec + 5u;
        pj1 = S16(r, 0x20);
        if (k >= 8) pj3 = S16(r, 0x24);
        if (k >= 6 && pj2 == 0) pj2 = 1;
        if (k >= 8 && pj3 == 0) pj3 = 1;
        rank = fn_800D434C(k, idx);
    }

    /* retratos de los personajes, solo con la fila dentro del recorte */
    x19 = (s16)x19;
    x17 = x19 - 0x12;
    cut = 0;
    if (x17 > 0x209) cut = 1;
    if ((s16)PPC_FCTIWZ(PPC_FSUBS(F32(c, 0x40), lbl_8027B4A8.v)) > 0x1BC) cut = 1;
    if ((s16)PPC_FCTIWZ(PPC_FADDS(lbl_8027B4A8.v, F32(c, 0x40))) < 0x4A) cut = 1;
    if (cut == 0) {
        s32 xc = 0x97;

        if (x17 > 0x97) xc = (s16)x17;
        if ((s16)xc <= 0x209) {
            if ((fl & 0x200000) || (fl & 0x400000)) {
                fn_800824EC(0x87, (s16)(x19 + 0x94), (s16)RK_Y(), 0, rgba, 0x42, 0x42, RK_UV(5, RK_PJ(pj1)));
                fn_800824EC(0x87, (s16)(x19 + 0x94), (s16)RK_Y(), 0, rgba, 0x48, 0x48, 0x60000);
                fn_800824EC(0x87, (s16)(x19 + 0xDC), (s16)RK_Y(), 0, rgba, 0x42, 0x42, RK_UV(5, RK_PJ(pj2)));
                fn_800824EC(0x87, (s16)(x19 + 0xDC), (s16)RK_Y(), 0, rgba, 0x48, 0x48, 0x60000);
            } else if ((fl & 0x2000000) || (fl & 0x800000) || (fl & 0x1000000)) {
                fn_800824EC(0x87, (s16)(x19 + 0x76), (s16)RK_Y(), 0, rgba, 0x42, 0x42, RK_UV(5, RK_PJ(pj1)));
                fn_800824EC(0x87, (s16)(x19 + 0x76), (s16)RK_Y(), 0, rgba, 0x48, 0x48, 0x60000);
                fn_800824EC(0x87, (s16)(x19 + 0xB4), (s16)RK_Y(), 0, rgba, 0x42, 0x42, RK_UV(5, RK_PJ(pj2)));
                fn_800824EC(0x87, (s16)(x19 + 0xB4), (s16)RK_Y(), 0, rgba, 0x48, 0x48, 0x60000);
                fn_800824EC(0x87, (s16)(x19 + 0xF2), (s16)RK_Y(), 0, rgba, 0x42, 0x42, RK_UV(5, RK_PJ(pj3)));
                fn_800824EC(0x87, (s16)(x19 + 0xF2), (s16)RK_Y(), 0, rgba, 0x48, 0x48, 0x60000);
            } else {
                fn_800824EC(0x87, (s16)(x19 + 0xB0), (s16)RK_Y(), 0, rgba, 0x42, 0x42, RK_UV(5, RK_PJ(pj1)));
                fn_800824EC(0x87, (s16)(x19 + 0xB0), (s16)RK_Y(), 0, rgba, 0x48, 0x48, 0x60000);
            }
            fn_800828E8((s16)x17, 0x280, 0x4A, 0x1BC);
        }
    }

    /* puesto */
    f80000 = fl & 0x80000;
    if (f80000 == 0) {
        if ((fl & 0x200000) || (fl & 0x400000)) {
            sx = x19 + 0x232;
        } else if ((fl & 0x2000000) || (fl & 0x1000000) || (fl & 0x800000)) {
            sx = x19 + 0x232;
        } else {
            sx = x19 + 0x21E;
        }
        fn_800824EC(0x87, (s16)sx, (s16)RK_Y(), 0, rgba, 0x40, 0x40, 0xC0000u | (((u32)rank & 0xFFu) << 8));
    }

    /* nombre */
    if (f80000 == 0) {
        s32 i;

        if ((fl & 0x200000) || (fl & 0x400000)) {
            s16 y = (s16)RK_Y();
            s16 x = (s16)(x19 + 0x119);

            for (i = 0; i < 5; i++) {
                s8 a = DP(gs8, rec + (u32)i)->v;
                s8 b = DP(gs8, rec5 + (u32)i)->v;

                rk_char(a, x, (s16)(y - 9), rgba, 0x12);
                rk_char(b, x, (s16)(y + 9), rgba, 0x12);
                x = (s16)(x + 0x20);
            }
        } else {
            s32 y = RK_Y();
            s16 x = (s16)(x19 + (((fl & 0x2000000) || (fl & 0x800000) || (fl & 0x1000000)) ? 0x128 : 0xF6));

            for (i = 0; i < 5; i++) {
                rk_char(DP(gs8, rec + (u32)i)->v, x, (s16)y, rgba, 0x24);
                x = (s16)(x + 0x1A);
            }
        }
    } else {
        fn_800824EC(0x87, (s16)(x19 + 0x140), (s16)RK_Y(), 0, rgba, 0xA0, 0x24, RK_UV(0xB, RK_PJ(pj1)));
    }

    /* valor */
    if (fl & 0x10000) {
        fn_800DD7F8(0x87, x19 + 0x1AE, RK_Y(), 0xF, 0x1C, 0x64, 0x64, rgba, val, 7, 0);
        fn_800824EC(0x87, (s16)(x19 + 0x1C4), (s16)RK_Y(), 0, rgba, 0x1C, 0x1C, 0x80404);
        fn_800824EC(0x87, (s16)(x19 + 0x1DE), (s16)RK_Y(), 0, rgba, 0x1C, 0x1C, 0x80505);
    } else if (fl & 0x20000) {
        fn_800DD7F8(0x87, x19 + 0x1AE, RK_Y(), 0xF, 0x1C, 0x64, 0x64, rgba, val, 7, 0);
        fn_800824EC(0x87, (s16)(x19 + 0x1C4), (s16)RK_Y(), 0, rgba, 0x1C, 0x1C, 0x80101);
        fn_800824EC(0x87, (s16)(x19 + 0x1DE), (s16)RK_Y(), 0, rgba, 0x1C, 0x1C, 0x80202);
    } else if (fl & 0x40000) {
        fn_800DD7F8(0x87, x19 + 0x1DA, RK_Y(), 0xF, 0x1C, 0x64, 0x64, rgba, val, 7, 0);
        fn_800824EC(0x87, (s16)(x19 + 0x1F0), (s16)RK_Y(), 0, rgba, 0x1C, 0x1C, 0x80000);
    } else if (f80000 != 0) {
        fn_800DD49C(0x87, x19 + 0x1DA, RK_Y(), 0xF, 0x1C, 0x64, 0x64, rgba, val, 7, 0, 2);
        fn_800824EC(0x87, (s16)(x19 + 0x21C), (s16)RK_Y(), 0, rgba, 0x1C, 0x1C, 0x80303);
        fn_800824EC(0x87, (s16)(x19 + 0x1E8), (s16)RK_Y(), 0, rgba, 0xE, 0x1C, 0x70A0A);
    } else if (fl & 0x100000) {
        fn_800DD254(0x87, x19 + 0x202, RK_Y(), 0xF, 0x1C, rgba, val, 7, 0x800);
        fn_800824EC(0x87, (s16)(x19 + 0x1A0), (s16)RK_Y(), 0, rgba, 0x1C, 0x1C, 0x80606);
        fn_800824EC(0x87, (s16)(x19 + 0x1DC), (s16)RK_Y(), 0, rgba, 0x1C, 0x1C, 0x80707);
    } else if (fl & 0x200000) {
        rk_val2(c, x19, rgba, val);
    } else if (fl & 0x400000) {
        rk_val1(c, x19, rgba, val);
    } else if (fl & 0x800000) {
        rk_val2(c, x19, rgba, val);
    } else if (fl & 0x1000000) {
        rk_val1(c, x19, rgba, val);
    } else if (fl & 0x2000000) {
        fn_800DD254(0x87, x19 + 0x234, RK_Y(), 0xF, 0x1C, rgba, val, 7, 0x800);
        fn_800824EC(0x87, (s16)(x19 + 0x1CD), (s16)RK_Y(), 0, rgba, 0x1C, 0x1C, 0x80606);
        fn_800824EC(0x87, (s16)(x19 + 0x209), (s16)RK_Y(), 0, rgba, 0x1C, 0x1C, 0x80707);
    }

    /* número de fila */
    fn_800828E8((s16)(x19 - 0x1B), 0x280, 0x4A, 0x1BC);
    if (f80000 == 0) {
        if ((u32)(idx + 1) <= 0xAu) {
            s32 xa, xb;

            if ((fl & 0x200000) || (fl & 0x400000)) {
                xa = 0x3D;
                xb = 0x5A;
            } else if ((fl & 0x800000) || (fl & 0x1000000) || (fl & 0x2000000)) {
                xa = 0x26;
                xb = 0x43;
            } else {
                xa = 0x4C;
                xb = 0x69;
            }
            fn_800824EC(0x87, (s16)xa, (s16)(y0 + 6), 0, rgba, 0x2B, 0x2A, 0xD0000);
            fn_800824EC(0x87, (s16)xb, (s16)y0, 0, rgba, 0x36, 0x3A, 0xD0000);
            fn_800824EC(0x87, (s16)xb, (s16)y0, 0, rgba, 0x36, 0x3A, RK_UV(9, idx));
        }
    } else {
        fn_800824EC(0x87, 0x4C, (s16)(y0 + 6), PPC_FCTIWZ(PPC_FMULS(lbl_8027B488.v, (f32)lbl_8027742C.v)), rgba, 0x2B,
                    0x2A, 0xD0000);
        fn_800824EC(0x87, 0x69, (s16)y0, PPC_FCTIWZ(PPC_FMULS(lbl_8027B488.v, (f32)lbl_8027742C.v)), rgba, 0x36, 0x3A,
                    0xD0000);
        fn_800824EC(0x87, 0x69, (s16)y0, 0, rgba, 0x36, 0x3A, RK_UV(9, idx));
    }
    fn_800828E8(0, 0x280, 0, 0x1E0);
}

/* RKO (29/10/26 18:31) — T5.78 (P3): tipos especiales 44 (fn_80159D70, Extra → Sound Test de SCON4) y 42 (fn_8015A314, Missions) de las
 * celdas TCG (tcg_upd.c), desde el asm (cmpver: iguales en las dos versiones, también los datos). Objeto o: +0xA0 su estado (un
 * puntero), +0xC0 color. */
extern gf32 lbl_80277424;          /* .sbss: avance de la cortina de fn_80159D70 (0 → 1) */
extern const gf32 lbl_8027B4C8;    /* 0.002 (paso de la cortina) */
extern const gf32 lbl_8027B4D0;    /* 640.0 */
extern u8 lbl_802231E8[0x1C0];     /* partida (GAME_InitSave): +0x40 bits de misiones superadas, +0xD0 los de jugadas */

/* tipo 44: cortina de dos hojas (textura 0x82, imagen 0xB, capa 0, flags 0x1026) con las uv de lbl_80243C20 (fn_8015BA1C).
 * Estado *+0xA0: 0 → 1 con avance 0; mientras el avance sea ≤ 1 (sin NaN, cror lt|eq), +0.002 por frame; pasado 1, en el
 * estado 1 → 2 con avance 0.01. Estado 1: una hoja desde la izquierda (x = 640·(1 − t), y 0x35, ancho 640·t, alto 0x72, uv del
 * modo 0 con 1 − t). Estado 2: la hoja entera en (0, 0x35) sin uv propias y otra desde (0, 0x1AB) hacia arriba (alto −0x72,
 * ancho 640·t, uv del modo 1 con t). Con otro estado, nada */
void fn_80159D70(void* p) {
    u8* o = (u8*)p;
    u32 col = W32(o, 0xC0);   /* sp+0x8 */
    gs32* st;
    s32 x;

    if (lbl_80277424.v <= lbl_8027B490.v) {
        lbl_80277424.v = PPC_FADDS(lbl_80277424.v, lbl_8027B4C8.v);
    } else {
        st = DP(gs32, W32(o, 0xA0));
        if (st->v == 1) {
            st->v = 2;
            lbl_80277424.v = lbl_8027B4CC.v;
        }
    }
    st = DP(gs32, W32(o, 0xA0));
    if (st->v == 0) {
        st->v = 1;
        lbl_80277424.v = lbl_8027B4BC.v;
    }
    switch (DP(gs32, W32(o, 0xA0))->v) {
    case 1:
        fn_8015BA1C(DP(void, CS_BSS + 0x20), 0, PPC_FSUBS(lbl_8027B490.v, lbl_80277424.v));
        x = PPC_FCTIWZ(PPC_FMULS(lbl_8027B4D0.v, PPC_FSUBS(lbl_8027B490.v, lbl_80277424.v)));
        init_tpl(0x82, 0);
        fn_80084C84(0xB, 0, 0);
        fn_80084BB4((s16)x, 0x35);
        set_tex_stretch((s16)PPC_FCTIWZ(PPC_FMULS(lbl_8027B4D0.v, lbl_80277424.v)), 0x72);
        fn_80084B8C(0);
        set_rgba(col);
        fn_80084AB0(lbl_8027B490.v);
        fn_800849CC(DP(void, CS_BSS + 0x20));
        fn_80084C0C(0x1026);
        break;
    case 2:
        init_tpl(0x82, 0);
        fn_80084C84(0xB, 0, 0);
        fn_80084BB4(0, 0x35);
        fn_80084B8C(0);
        set_rgba(col);
        fn_80084AB0(lbl_8027B490.v);
        fn_80084C0C(0x1026);
        fn_8015BA1C(DP(void, CS_BSS + 0x20), 1, lbl_80277424.v);
        init_tpl(0x82, 0);
        fn_80084C84(0xB, 0, 0);
        fn_80084BB4(0, 0x1AB);
        set_tex_stretch((s16)PPC_FCTIWZ(PPC_FMULS(lbl_8027B4D0.v, lbl_80277424.v)), -0x72);
        fn_80084B8C(0);
        set_rgba(col);
        fn_80084AB0(lbl_8027B490.v);
        fn_800849CC(DP(void, CS_BSS + 0x20));
        fn_80084C0C(0x1026);
        break;
    }
}

/* tipo 42: rejilla de misiones (5 filas × 2 columnas) de la página +0x18 del estado *+0xA0, si +0x1C ≠ 0. La categoría +0x10
 * (0-3) elige la lista de misiones de la tabla (TBL +0x534/+0x790/+0xA08/+0xA7C, + 4·página) y la última página (0x8E, 0x94,
 * 0x14, 0xC); en las categorías 0 y 2 la última página solo tiene 9 (falta la casilla 4,1). Cada casilla: marco (textura 0x84,
 * imagen 0xA, capa 3) en (0xB8 + 0xF6·col, 0x75 + 0x2C·fila) y, si la misión v tiene su bit (1 << v % 32 de la palabra v / 32,
 * con signo como el asm) en los superados de la partida (+0x40), la marca 5 en (0x11A + 0xF6·col, 0x76 + 0x2C·fila); si no y
 * está en los jugados (+0xD0), la marca 5 con uv 1,1. Al final, fn_800849C0. Con otra categoría el asm lee la tabla en 0 */
void fn_8015A314(void* p) {
    u8* o = (u8*)p;
    u8* st = DP(u8, W32(o, 0xA0));
    u32 tp = 0;                /* r23: casilla de la tabla (dirección de consola) */
    s32 one = 0;               /* r22 */
    s32 last = 0;              /* r21 */
    s32 pg;                    /* r24 */
    s32 row;
    s32 col;
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;

    pg = S32(st, 0x18);
    if (S32(st, 0x1C) == 0) {
        return;
    }
    switch (S32(st, 0x10)) {
    case 0:
        tp = CS_TBL + 0x534 + ((u32)pg << 2);
        one = 1;
        last = 0x8E;
        break;
    case 1:
        tp = CS_TBL + 0x790 + ((u32)pg << 2);
        last = 0x94;
        break;
    case 2:
        tp = CS_TBL + 0xA08 + ((u32)pg << 2);
        one = 1;
        last = 0x14;
        break;
    case 3:
        tp = CS_TBL + 0xA7C + ((u32)pg << 2);
        last = 0xC;
        break;
    }
    for (row = 0, y0 = 0x75, y1 = 0x76; row < 5; row++, y1 += 0x2C, y0 += 0x2C) {
        for (col = 0, x0 = 0xB8, x1 = 0x11A; col < 2; col++, x0 += 0xF6, x1 += 0xF6, tp += 4) {
            s32 v;
            u32 w;
            u32 bit;

            if (pg == last && row == 4 && col == 1 && one == 1) {
                break;
            }
            init_tpl2(0x84, 3);
            fn_80084C84(0xA, 0, 0);
            fn_80084BB4((s16)x0, (s16)y0);
            fn_80084B8C(0);
            set_rgba(0xFFFFFFFFu);
            fn_80084AB0(lbl_8027B490.v);
            fn_80084C0C(0x1000);
            v = DP(gs32, tp)->v;
            w = GADDR(lbl_802231E8) + ((u32)(v / 32) << 2);
            bit = PPC_SLW(1, (u32)(v % 32));
            if (DP(gu32, w + 0x40)->v & bit) {
                init_tpl2(0x84, 3);
                fn_80084C84(5, 0, 0);
                fn_80084BB4((s16)x1, (s16)y1);
                fn_80084B8C(0);
                set_rgba(0xFFFFFFFFu);
                fn_80084AB0(lbl_8027B490.v);
                fn_80084C0C(0x1000);
            } else if (DP(gu32, w + 0xD0)->v & bit) {
                init_tpl2(0x84, 3);
                fn_80084C84(5, 1, 1);
                fn_80084BB4((s16)x1, (s16)y1);
                fn_80084B8C(0);
                set_rgba(0xFFFFFFFFu);
                fn_80084AB0(lbl_8027B490.v);
                fn_80084C0C(0x1000);
            }
        }
    }
    fn_800849C0();
}

/* RKO (29/10/26 18:57) — T5.78 (P3): tipo especial 48 de las celdas TCG (fn_80158348), desde el asm (cmpver: igual en las dos
 * versiones; sin uso en los guiones): la imagen 0x14 + unkEC (u8) de la textura 0x82 en la capa 1, en la posición de la celda,
 * a su tamaño, escala 1,5, color 0xFFFFFFA0 y flags 0x5000 */
extern const gf32 lbl_8027B47C;    /* 1.5 */

void fn_80158348(void* p) {
    u8* o = (u8*)p;

    init_tpl2(0x82, 1);
    fn_80084C84((u8)(W32(o, 0xEC) + 0x14), 0, 0);
    fn_80084BB4(PPC_FCTIWZ(F32(o, 0x3C)), PPC_FCTIWZ(F32(o, 0x40)));
    set_tex_stretch(0, 0);
    fn_80084B8C(0);
    set_rgba(0xFFFFFFA0u);
    fn_80084AB0(lbl_8027B47C.v);
    fn_80084C0C(0x5000);
    fn_800849C0();
}

/* RKO (29/10/26 18:57) — T5.78 (P3): tipo especial 41 de las celdas TCG (fn_80159B90), desde el asm (cmpver: igual en las dos
 * versiones; sin uso en los guiones): 4 aspas (imagen 2 de la textura 0x86, capa 0xFF, color 0xFFFFFFB2, flags 0x5000) que
 * giran alrededor de la posición de la celda. El giro g (lbl_80277428) avanza 0,25 por frame y vuelve a 0 al llegar a 360 (sin
 * NaN: cror lt|eq); el aspa i va a 90·i + g grados: desplazada 195·(sen − cos, sen + cos) hacia arriba a la izquierda y girada −(90·i + g − 90) */
extern gf32 lbl_80277428;          /* .sbss: giro de las aspas (grados) */
extern const gf32 lbl_8027B4C4;    /* 195.0 */

void fn_80159B90(void* p) {
    u8* o = (u8*)p;
    const gf32* tab = DP(const gf32, lbl_8027703C.v);
    s32 x = PPC_FCTIWZ(F32(o, 0x3C));
    s32 y = PPC_FCTIWZ(F32(o, 0x40));
    f32 g = PPC_FADDS(lbl_80277428.v, lbl_8027B4B8.v);
    s32 i;

    lbl_80277428.v = g;
    if (lbl_8027B4C0.v <= g) {
        lbl_80277428.v = lbl_8027B4BC.v;
    }
    for (i = 0; i < 4; i++) {
        f32 b = PPC_FMULS(lbl_8027B480.v, (f32)i);
        s32 a = PPC_FCTIWZ(PPC_FMULS(lbl_8027B488.v, PPC_FADDS(b, lbl_80277428.v)));
        f32 s = ((const gf32*)((const u8*)tab + ((a + 2) & 0xFFFC)))->v;
        f32 c = ((const gf32*)((const u8*)tab + (((((a + 2) >> 2) + 0x1000) << 2) & 0xFFFC)))->v;
        s32 dx = PPC_FCTIWZ(PPC_FMULS(lbl_8027B4C4.v, PPC_FSUBS(s, c)));

        init_tpl2(0x86, 0xFF);
        fn_80084C84(2, 0, 0);
        fn_80084BB4((s16)((u32)x - (u32)dx), (s16)((u32)y - (u32)PPC_FCTIWZ(PPC_FMULS(lbl_8027B4C4.v, PPC_FADDS(s, c)))));
        fn_80084A7C(-PPC_FSUBS(PPC_FADDS(b, lbl_80277428.v), lbl_8027B480.v));
        fn_80084B8C(0);
        set_rgba(0xFFFFFFB2u);
        fn_80084AB0(lbl_8027B490.v);
        fn_80084C0C(0x5000);
    }
    fn_800849C0();
}

/* RKO (30/10/26 08:20) — T5.79 (P2): tipos especiales 46 (fn_80159FAC) y 47 (fn_801583E8) de las celdas TCG (los llama TCG_UpdateCellData,
 * tcg_upd.c, con la celda: solo leen r3; nvread sin lecturas de no volátiles sin escribir), desde el asm (cmpver: iguales en las
 * dos versiones, también los datos; sin uso en los guiones). */
extern gf32 lbl_80277420;          /* .sbss: avance de la barra de fn_80159FAC (0 → 1, 0.04 por frame) */
extern u8 lbl_80243C40[];          /* .bss: uv de 8 floats de la barra (fn_8015BA1C) */
extern u8 lbl_80214724[];          /* .data: 4 colores (r, g, b como s32: 0xC B) */
extern const gf32 lbl_8027B484;    /* 270.0 */
extern const gf32 lbl_8027B48C;    /* 135.0 */
extern const gf32 lbl_8027B4D4;    /* 240.0 */
extern const gf32 lbl_8027B4D8;    /* 0.04 */
extern const gf32 lbl_8027B4DC;    /* 550.0 */
void fn_801583E8(void* p);
void fn_80159FAC(void* p);

/* elemento de fn_801583E8: c+0xA0 + c+0xEC · 0x1C (el asm lo recalcula en cada escritura) */
#define T47_E(c) DP(u8, W32((c), 0xA0) + (u32)S32((c), 0xEC) * 0x1Cu)
/* HSD_Rand() & 0xFFFF escalado a [0, n): mulli + srawi 16/addze (división con signo; el producto nunca es negativo) */
#define T47_RND(n) ((s32)((HSD_Rand() & 0xFFFFu) * (u32)(n)) / 0x10000)

/* fn_801583E8 (tipo especial 47): una pieza (textura 0x88, capa 1, celda unkF0) que cae oscilando. Elemento de 0x1C B: +0x0 x
 * de base, +0x4 y, +0x8 ángulo (grados, entero), +0xC sentido (±1), +0x10 amplitud, +0x14 la anterior, +0x18 ya iniciado.
 * La primera vez lo sortea todo con HSD_Rand (x 0-639, y 0-479, ángulo 100-259, sentido, amplitudes 50-99). Cada frame: y + 1
 * (al llegar a 480, vuelve a 0 con otra x), ángulo + sentido (en simple) y, al tocar 90 o 270 (fcmpu: igualdad exacta),
 * cambia de sentido con una amplitud nueva de 50-199 y corrige la x de base para no saltar. Se dibuja en x + amplitud ·
 * sen(ángulo) (la tabla de senos de 0x4000 por vuelta, índice fctiwz(ángulo · 65536/360)), girada ángulo + 135, a escala 1 */
void fn_801583E8(void* p) {
    u8* c = (u8*)p;
    u8* e = T47_E(c);
    s32 x = S32(e, 0x0);
    s32 y = S32(e, 0x4);
    s32 d = S32(e, 0xC);
    s32 amp = S32(e, 0x10);
    s32 amp0 = S32(e, 0x14);
    f32 a = (f32)S32(e, 0x8);
    s32 k, r;
    f32 sn;

    if (S32(e, 0x18) == 0) {
        x = T47_RND(0x280);
        y = T47_RND(0x1E0);
        a = (f32)(T47_RND(0xA0) + 0x64);
        d = (s32)((HSD_Rand() & 0xFFFFu) << 1) / 0x10000;   /* rlwinm 1,15,30: 0 o 1 */
        if (d == 0) d = -1;
        amp = T47_RND(0x32) + 0x32;
        r = T47_RND(0x32);
        S32(T47_E(c), 0x18) = 1;
        amp0 = r + 0x32;
    }
    y = (s32)((u32)y + 1u);
    if (y == 0x1E0) {
        x = T47_RND(0x280);
        y = 0;
    }
    a = PPC_FADDS(a, (f32)d);
    if (lbl_8027B480.v == a) {
        amp0 = amp;
        d = 1;
        amp = T47_RND(0x96) + 0x32;
        x = (s32)((u32)x - ((u32)amp - (u32)amp0));
    } else if (lbl_8027B484.v == a) {
        amp0 = amp;
        d = -1;
        amp = T47_RND(0x96) + 0x32;
        x = (s32)((u32)x + ((u32)amp - (u32)amp0));
    }
    k = PPC_FCTIWZ(PPC_FMULS(lbl_8027B488.v, a));
    sn = DP(gf32, lbl_8027703C.v + (((u32)k + 2u) & 0xFFFCu))->v;
    r = (s32)((u32)x + (u32)PPC_FCTIWZ(PPC_FMULS((f32)amp, sn)));
    init_tpl2(0x88, 1);
    fn_80084C84((u8)S32(c, 0xF0), 0, 0);
    fn_80084BB4((s16)r, (s16)y);
    fn_80084A7C(PPC_FADDS(lbl_8027B48C.v, a));
    set_tex_stretch(0, 0);
    fn_80084B8C(0);
    fn_80084AB0(lbl_8027B490.v);
    fn_80084C0C(0x5000);
    fn_800849C0();
    k = PPC_FCTIWZ(a);
    S32(T47_E(c), 0x0) = x;
    S32(T47_E(c), 0x4) = y;
    S32(T47_E(c), 0x8) = k;
    S32(T47_E(c), 0xC) = d;
    S32(T47_E(c), 0x10) = amp;
    S32(T47_E(c), 0x14) = amp0;
}
#undef T47_E
#undef T47_RND

/* fn_80159FAC (tipo especial 46): una barra que se llena (textura 0x89, capa 3) en (unk3C − 320, unk40 − 240). Estado en
 * c+0xA0: +0x0 fase (0 = sin empezar, 2 = llenándose, 3 = llena), +0x8 cifra, +0xC color (0-3, tabla lbl_80214724). Al
 * empezar, avance = 0, fase 1 y uv del modo 0. En la fase 2 el avance sube 0.04 hasta pasar de 1.0 (entonces fase 3 y 1.0;
 * fcmpo: con NaN, nada) y las uv van con el modo 5 y 1 − avance. Dibuja la barra dos veces (celda 1 con el color de la tabla,
 * celda 0 en blanco) de ancho fctiwz(−(550 · avance + 1)) (fnmadds) y alto 0; con la fase 3 (releída), las celdas (3, k, k) y
 * (n + 8, 0, 0); y siempre la (2, k, k) en x = fctiwz(550 · (1 − avance) + (x + 70)) (fmadds) */
void fn_80159FAC(void* p) {
    u8* c = (u8*)p;
    u8* s = DP(u8, W32(c, 0xA0));
    u8* t;
    s32 x, y, k, n;
    u32 rgba;

    if (S32(s, 0x0) == 0) {
        lbl_80277420.v = lbl_8027B4BC.v;
        S32(DP(u8, W32(c, 0xA0)), 0x0) = 1;
        fn_8015BA1C(lbl_80243C40, 0, lbl_80277420.v);
    }
    s = DP(u8, W32(c, 0xA0));
    x = PPC_FCTIWZ(PPC_FSUBS(F32(c, 0x3C), lbl_8027B4A4.v));
    y = PPC_FCTIWZ(PPC_FSUBS(F32(c, 0x40), lbl_8027B4D4.v));
    k = S32(s, 0xC);
    n = S32(s, 0x8);
    t = DP(u8, GADDR(lbl_80214724) + (u32)k * 0xCu);
    rgba = (W32(t, 0x0) << 24) | (W32(t, 0x4) << 16) | (W32(t, 0x8) << 8) | 0xFFu;
    if (S32(s, 0x0) == 2) {
        if (lbl_80277420.v < lbl_8027B490.v) {
            lbl_80277420.v = PPC_FADDS(lbl_8027B4D8.v, lbl_80277420.v);
        } else if (lbl_8027B490.v < lbl_80277420.v) {
            S32(s, 0x0) = 3;
            lbl_80277420.v = lbl_8027B490.v;
        }
        fn_8015BA1C(lbl_80243C40, 5, PPC_FSUBS(lbl_8027B490.v, lbl_80277420.v));
    }
    init_tpl(0x89, 3);
    fn_80084C84(1, 0, 0);
    fn_80084BB4((s16)((u32)x + 0x262u), (s16)((u32)y + 0x97u));
    set_tex_stretch(PPC_FCTIWZ(PPC_FNMADDS(lbl_8027B4DC.v, lbl_80277420.v, lbl_8027B490.v)), 0);
    fn_80084B8C(0);
    set_rgba(rgba);
    fn_80084AB0(lbl_8027B490.v);
    fn_800849CC(lbl_80243C40);
    fn_80084C0C(0x1000);
    init_tpl(0x89, 3);
    fn_80084C84(0, 0, 0);
    fn_80084BB4((s16)((u32)x + 0x262u), (s16)((u32)y + 0x97u));
    set_tex_stretch(PPC_FCTIWZ(PPC_FNMADDS(lbl_8027B4DC.v, lbl_80277420.v, lbl_8027B490.v)), 0);
    fn_80084B8C(0);
    set_rgba(0xFFFFFFFFu);
    fn_80084AB0(lbl_8027B490.v);
    fn_800849CC(lbl_80243C40);
    fn_80084C0C(0x1000);
    if (S32(DP(u8, W32(c, 0xA0)), 0x0) == 3) {
        init_tpl2(0x89, 3);
        fn_80084C84(3, (u8)k, (u8)k);
        fn_80084BB4((s16)((u32)x + 0xD5u), (s16)((u32)y + 0xA9u));
        fn_80084B8C(0);
        set_rgba(0xFFFFFFFFu);
        fn_80084AB0(lbl_8027B490.v);
        fn_80084C0C(0x1000);
        init_tpl2(0x89, 3);
        fn_80084C84((u8)((u32)n + 8u), 0, 0);
        fn_80084BB4((s16)((u32)x + 0x171u), (s16)((u32)y + 0xABu));
        fn_80084B8C(0);
        set_rgba(0xFFFFFFFFu);
        fn_80084AB0(lbl_8027B490.v);
        fn_80084C0C(0x1000);
    }
    init_tpl2(0x89, 3);
    fn_80084C84(2, (u8)k, (u8)k);
    fn_80084BB4(PPC_FCTIWZ(PPC_FMADDS(lbl_8027B4DC.v, PPC_FSUBS(lbl_8027B490.v, lbl_80277420.v),
                                      (f32)(s32)((u32)x + 0x46u))),
                (s16)((u32)y + 0xE5u));
    fn_80084B8C(0);
    set_rgba(0xFFFFFFFFu);
    fn_80084AB0(lbl_8027B490.v);
    fn_80084C0C(0x1000);
    fn_800849C0();
}
#endif
