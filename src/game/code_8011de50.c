/* RKO (12/10/26 14:28) — T5.61: game/code_8011de50.c (0x8011DE50-0x80124EC4, G4NJDA; segundo tramo del hueco entre code_80114b74.c y code_80148418.c, hasta las entradas del personaje 0x14; sin parches de SCON4; decomp propio desde el asm de GNT4): efectos por personaje (entradas de lbl_802135C8/lbl_80213670 de los personajes 3, 0xE, 0xF, 0x10, 4, 0x15, 8, 0xB y 0x14) y manejadores de eventos de escena de lbl_80212868 (0x2A/00: fn_801236E0, fn_801238B8 y vecinas). En el DOL, su asm original; en el port, C de lo que se alcanza. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void GXBegin();
void GXClearVtxDesc();
void GXLoadPosMtxImm();
void GXLoadTexMtxImm();
void GXSetAlphaCompare();
void GXSetAlphaUpdate();
void GXSetArray();
void GXSetBlendMode();
void GXSetChanAmbColor();
void GXSetChanCtrl();
void GXSetChanMatColor();
void GXSetColorUpdate();
void GXSetCullMode();
void GXSetCurrentMtx();
void GXSetNumChans();
void GXSetNumTevStages();
void GXSetNumTexGens();
void GXSetTevAlphaIn();
void GXSetTevAlphaOp();
void GXSetTevColorIn();
void GXSetTevColorOp();
void GXSetTevOrder();
void GXSetTexCoordGen2();
void GXSetVtxAttrFmt();
void GXSetVtxDesc();
void GXSetZCompLoc();
void GXSetZMode();
void HSD_CObjGetCurrent();
void HSD_CObjGetViewingMtx();
void HSD_Rand();
void HSD_StateInvalidate();
void M_Alloc_Full();
void PSMTXConcat();
void PSMTXCopy();
void PSMTXIdentity();
void PSMTXMultVec();
void PSMTXRotTrig();
void PSMTXScale();
void PSMTXTrans();
void PSVECMag();
void SLIB_M_Free__FUlPv();
void TskFree();
void TskReciveMsg();
void TskSendMsgTOT();
void TskSetPrevMalloc();
void fn_80014F24();
void fn_8001D71C();
void fn_8004F570();
void fn_80062090();
void fn_800710B0();
void fn_800878EC();
void fn_80087A28();
void fn_80087A3C();
void fn_800E592C();
void fn_801130D0();
void fn_801147EC();
void fn_8011482C();
void fn_80114B0C();
void fn_80128E34();
void fn_80128E78();
void fn_801D7D88();
void fn_801D7E68();
void fn_801D8520();
void fn_801D8F38();
void fog_disable();
void get_texture_by_id();
extern u8 jumptable_80213860[];
extern u8 jumptable_8021387C[];
extern u8 jumptable_80213898[];
extern u8 jumptable_8021391C[];
extern u8 lbl_80204CF8[];
extern u8 lbl_80204DC0[];
extern u8 lbl_80204DCC[];
extern u8 lbl_80204DF0[];
extern u8 lbl_802137B8[];
extern u8 lbl_80222BA8[];
extern u8 lbl_80222FB0[];
extern u8 lbl_802233A8[];
extern u8 lbl_8022342C[];
extern u8 lbl_802261D8[];
extern u8 lbl_8027703C[4];
extern u8 lbl_802773F8[8];
extern const gf64 lbl_8027A6D0;
extern const gf64 lbl_8027A6D8;
extern const gf32 lbl_8027A6E0;
extern const gf32 lbl_8027A6E4;
extern const gf64 lbl_8027A6E8;
extern const gf32 lbl_8027A6F0;
extern const gf32 lbl_8027A6F4;
extern const gf32 lbl_8027A6FC;
extern const gf32 lbl_8027A700;
extern const gf32 lbl_8027A704;
extern const gf32 lbl_8027A708;
extern const gf32 lbl_8027A70C;
extern const gf64 lbl_8027A710;
extern const gf32 lbl_8027A718;
extern const gf32 lbl_8027A71C;
extern const gf32 lbl_8027A720;
extern const gf64 lbl_8027A728;
extern const gf64 lbl_8027A730;
extern const gf32 lbl_8027A738;
extern const gf64 lbl_8027A740;
extern const gf64 lbl_8027A748;
extern const gf32 lbl_8027A750;
extern const gf32 lbl_8027A754;
extern const gf32 lbl_8027A758;
extern const gf32 lbl_8027A75C;
extern const gf64 lbl_8027A760;
extern const gf32 lbl_8027A768;
extern const gf32 lbl_8027A76C;
extern const gf32 lbl_8027A770;
extern const gf32 lbl_8027A774;
extern const gf32 lbl_8027A778;
extern const gf32 lbl_8027A77C;
extern const gf32 lbl_8027A780;
extern const gf32 lbl_8027A784;
extern const gf32 lbl_8027A788;
extern const gf32 lbl_8027A78C;
extern const gf32 lbl_8027A790;
extern const gf32 lbl_8027A794;
extern const gf32 lbl_8027A798;
extern const gf32 lbl_8027A79C;
extern const gf32 lbl_8027A7A0;
extern const gf32 lbl_8027A7A4;
extern const gf32 lbl_8027A7A8;
extern const gf32 lbl_8027A7AC;
extern const gf32 lbl_8027A7B0;
extern const gf32 lbl_8027A7B4;
extern const gf32 lbl_8027A7B8;
extern const gf32 lbl_8027A7BC;
extern const gf32 lbl_8027A7C0;
extern const gf32 lbl_8027A7C4;
extern const gf32 lbl_8027A7C8;
extern const gf32 lbl_8027A7CC;
extern const gf32 lbl_8027A7D0;
extern const gf32 lbl_8027A7D4;
extern const gf32 lbl_8027A7D8;
extern const gf32 lbl_8027A7DC;
extern const gf32 lbl_8027A7E0;
extern const gf32 lbl_8027A7E4;
extern const gf32 lbl_8027A7E8;
extern const gf32 lbl_8027A7EC;
extern const gf32 lbl_8027A7F0;
extern const gf32 lbl_8027A7F4;
extern const gf32 lbl_8027A7F8;
extern const gf32 lbl_8027A7FC;
extern const gf32 lbl_8027A800;
extern const gf32 lbl_8027A804;
extern const gf32 lbl_8027A808;
extern const gf32 lbl_8027A80C;
extern const gf32 lbl_8027A810;
extern const gf32 lbl_8027A814;
extern const gf32 lbl_8027A818;
extern const gf32 lbl_8027A81C;
extern const gf32 lbl_8027A820;
extern const gf32 lbl_8027A824;
extern const gf32 lbl_8027A828;
extern const gf32 lbl_8027A82C;
extern const gf32 lbl_8027A830;
extern const gf32 lbl_8027A834;
extern const gf32 lbl_8027A838;
extern const gf32 lbl_8027A83C;
extern const gf32 lbl_8027A840;
extern const gf32 lbl_8027A844;
extern const gf32 lbl_8027A848;
extern const gf32 lbl_8027A84C;
extern const gf32 lbl_8027A850;
extern const gf32 lbl_8027A854;
extern const gf32 lbl_8027A858;
extern const gf32 lbl_8027A85C;
extern const gf32 lbl_8027A860;
extern const gf32 lbl_8027A864;
extern const gf32 lbl_8027A868;
extern const gf32 lbl_8027A86C;
extern const gf32 lbl_8027A870;
extern const gf32 lbl_8027A874;
extern const gf32 lbl_8027A878;
extern const gf32 lbl_8027A87C;
extern const gf32 lbl_8027A880;
extern const gf32 lbl_8027A884;
extern const gf32 lbl_8027A888;
extern const gf32 lbl_8027A88C;
extern const gf32 lbl_8027A890;
extern const gf32 lbl_8027A894;
extern const gf32 lbl_8027A898;
extern const gf32 lbl_8027A89C;
extern const gf32 lbl_8027A8A0;
extern const gf32 lbl_8027A8A4;
extern const gf32 lbl_8027A8A8;
extern const gf32 lbl_8027A8AC;
extern const gf32 lbl_8027A8B0;
extern const gf32 lbl_8027A8B4;
extern const gf32 lbl_8027A8B8;
extern const gf32 lbl_8027A8BC;
extern const gf32 lbl_8027A8C0;
extern const gf32 lbl_8027A8C4;
extern const gf32 lbl_8027A8C8;
extern const gf32 lbl_8027A8CC;
extern const gf32 lbl_8027A8D0;
extern const gf32 lbl_8027A8D4;
extern const gf32 lbl_8027A8D8;
extern const gf32 lbl_8027A8DC;
extern const gf32 lbl_8027A8E0;
extern const gf32 lbl_8027A8E4;
extern const gf32 lbl_8027A8E8;
extern const gf32 lbl_8027A8EC;
extern const gf32 lbl_8027A8F0;
extern const gf32 lbl_8027A8F4;
extern const gf32 lbl_8027A8F8;
extern const gf32 lbl_8027A8FC;
extern const gf32 lbl_8027A900;
extern const gf32 lbl_8027A904;
extern const gf32 lbl_8027A908;
extern const gf32 lbl_8027A90C;
extern const gf32 lbl_8027A910;
extern const gf32 lbl_8027A914;
extern const gf32 lbl_8027A918;
extern const gf32 lbl_8027A91C;
extern const gf32 lbl_8027A920;
extern const gf32 lbl_8027A924;
extern const gf32 lbl_8027A928;
extern const gf32 lbl_8027A92C;
extern const gf32 lbl_8027A930;
extern const gf32 lbl_8027A934;
extern const gf32 lbl_8027A938;
extern const gf32 lbl_8027A93C;
extern const gf32 lbl_8027A940;
extern const gf32 lbl_8027A944;
extern const gf32 lbl_8027A948;
extern const gf32 lbl_8027A94C;
extern const gf32 lbl_8027A950;
extern const gf32 lbl_8027A954;
extern const gf32 lbl_8027A958;
extern const gf32 lbl_8027A95C;
extern const gf32 lbl_8027A960;
extern const gf32 lbl_8027A964;
extern const gf32 lbl_8027A968;
extern const gf32 lbl_8027A96C;
extern const gf64 lbl_8027A970;
extern const gf32 lbl_8027A978;
extern const gf32 lbl_8027A97C;
extern const gf64 lbl_8027A980;
extern const gf64 lbl_8027A988;
extern const gf32 lbl_8027A990;
extern const gf32 lbl_8027A994;
extern const gf64 lbl_8027A998;
extern const gf32 lbl_8027A9A0;
extern const gf32 lbl_8027A9A4;
extern const gf64 lbl_8027A9A8;
extern const gf64 lbl_8027A9B0;
extern const gf64 lbl_8027A9B8;
extern const gf32 lbl_8027A9C0;
extern const gf32 lbl_8027A9C4;
extern const gf64 lbl_8027A9C8;
extern const gf32 lbl_8027A9D0;
extern const gf32 lbl_8027A9D4;
extern const gf32 lbl_8027A9D8;
extern const gf32 lbl_8027A9DC;
extern const gf64 lbl_8027A9E0;
void memset();
void fn_8011DE50();
void fn_8011DEA0();
void fn_8011DF00();
void fn_8011DF74();
void fn_8011E008();
void fn_8011E094();
void fn_8011E148();
void fn_8011E214();
void fn_8011E2E4();
void fn_8011E410();
void fn_8011E65C();
void fn_8011E6E0();
void fn_8011E744();
void fn_8011E7B8();
void fn_8011E920();
void fn_8011EA64();
void fn_8011EAF4();
void fn_8011EB44();
void fn_8011EB94();
void fn_8011EB98();
void fn_8011EB9C();
void fn_8011EBDC();
void fn_8011FA04();
void fn_8011FC04();
void fn_8011FD54();
void fn_80120B2C();
void fn_80120B60();
void fn_80121120();
void fn_80121C34();
void fn_80121C84();
void fn_80121DF8();
void fn_80122070();
void fn_80122298();
void fn_801224D8();
void fn_8012277C();
void fn_80122780();
void fn_80122784();
void fn_801228BC();
void fn_801232E4();
void fn_801232E8();
void fn_801232EC();
void fn_801234C0();
void fn_80123524();
void fn_801235F0();
void fn_801235F4();
void fn_801235F8();
void fn_80123650();
void fn_801236E0();
void fn_80123730();
void fn_801237F4();
void fn_80123844();
void fn_801238B8();
void fn_80123994();
void call_zz_80128e34_1();
void call_zz_80128e78_1();
void fn_80123A48();
void fn_80123A4C();
void fn_80123A50();
void fn_80123B9C();
void fn_80123C40();
void fn_80123CDC();
void fn_80123D8C();
void fn_80123E44();
void fn_80123EE8();
void fn_80123FFC();
void fn_801240A0();
void fn_8012414C();
void fn_80124240();
void fn_801242F4();
void fn_801243C4();
void fn_801244A8();
void fn_801245B8();
void fn_80124608();
void fn_801246A4();
void fn_801246F4();
void fn_801246F8();
void fn_801246FC();
void fn_80124890();
void fn_801248E0();
void fn_80124970();
void fn_801249C8();
void fn_80124A18();
void show_chakra_point_atk_hit_gfx();
void fn_80124D58();
void fn_80124D5C();
void fn_80124D60();
void fn_80124DE4();
void fn_80124E34();
void fn_80124EBC();
void fn_80124EC0();

asm void fn_8011DE50() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r6, r3, lbl_8022342C@l
    li r0, 0x11
    li r3, 0x10
    stw r31, 0xc(r1)
    mr r31, r5
    li r5, 0x1
    stw r4, 0x860(r6)
    li r4, 0x800
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8011DEA0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r6, 0x954(r3)
    cmplwi r6, 0x0
    bne lbl_8011DEBC
    lwz r6, 0x40(r3)
lbl_8011DEBC:
    lis r4, lbl_8022342C@ha
    li r0, 0xd
    addi r7, r4, lbl_8022342C@l
    li r4, 0x800
    stw r3, 0x860(r7)
    li r5, 0x1
    stw r6, 0x864(r7)
    lwz r6, 0x4(r3)
    li r3, 0x10
    addi r6, r6, 0x1
    stw r0, 0x58(r7)
    stw r6, 0x54(r7)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8011DF00() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r3, r3, lbl_8022342C@l
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r0, 0x0(r5)
    stw r0, 0x64(r3)
    lwz r7, 0x954(r4)
    cmplwi r7, 0x0
    bne lbl_8011DF34
    lwz r7, 0x40(r4)
lbl_8011DF34:
    lis r3, lbl_8022342C@ha
    li r0, 0xc
    addi r6, r3, lbl_8022342C@l
    li r3, 0x10
    stw r4, 0x860(r6)
    li r4, 0x800
    li r5, 0x1
    stw r7, 0x864(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0x4
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8011DF74() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r8, r4
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    beq lbl_8011DFB0
    bge lbl_8011DFC0
    cmpwi r0, 0x0
    bge lbl_8011DFA8
    b lbl_8011DFC0
lbl_8011DFA8:
    mr r7, r8
    b lbl_8011DFC0
lbl_8011DFB0:
    lwz r7, 0x954(r8)
    cmplwi r7, 0x0
    bne lbl_8011DFC0
    lwz r7, 0x40(r8)
lbl_8011DFC0:
    lis r3, lbl_8022342C@ha
    lwz r4, 0x4(r31)
    addi r6, r3, lbl_8022342C@l
    li r0, 0xb
    stw r4, 0x64(r6)
    li r3, 0x10
    li r4, 0x800
    li r5, 0x1
    stw r8, 0x860(r6)
    stw r7, 0x864(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0x8
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8011E008() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r7, 0x954(r4)
    cmplwi r7, 0x0
    bne lbl_8011E02C
    lwz r7, 0x40(r4)
lbl_8011E02C:
    lwz r0, 0x1c(r7)
    lis r5, lbl_80204CF8@ha
    lis r3, lbl_8022342C@ha
    lfd f0, lbl_8027A6D0(r2)
    slwi r0, r0, 2
    addi r5, r5, lbl_80204CF8@l
    lfsx f1, r5, r0
    addi r6, r3, lbl_8022342C@l
    li r0, 0xa
    stw r4, 0x860(r6)
    fsub f0, f1, f0
    li r3, 0x10
    stfs f1, 0x464(r6)
    li r4, 0x800
    li r5, 0x1
    frsp f0, f0
    stw r7, 0x864(r6)
    stfs f0, 0x468(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8011E094() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    li r6, -0x1
    stw r0, 0x24(r1)
    addi r3, r3, lbl_8022342C@l
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r5
    li r5, 0x5
    stw r28, 0x10(r1)
    mr r28, r4
    lwz r3, 0x888(r3)
    lwz r31, 0x3c(r3)
    mr r30, r3
    mr r4, r31
    bl fn_80114B0C
    lis r5, lbl_8022342C@ha
    mr r4, r31
    addi r6, r5, lbl_8022342C@l
    li r5, 0x0
    stw r3, 0x864(r6)
    mr r3, r30
    li r6, -0x1
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    li r0, 0x9
    addi r6, r4, lbl_8022342C@l
    li r4, 0x800
    stw r3, 0x868(r6)
    li r3, 0x10
    li r5, 0x1
    stw r28, 0x860(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    mr r3, r29
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8011E148() {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    stw r0, 0x84(r1)
    addi r3, r1, 0x38
    stw r31, 0x7c(r1)
    stw r30, 0x78(r1)
    mr r30, r5
    stw r29, 0x74(r1)
    mr r29, r4
    bl PSMTXIdentity
    lwz r0, 0x0(r30)
    addi r3, r1, 0x8
    lwz r6, lbl_8027703C(r13)
    li r4, 0x59
    slwi r5, r0, 4
    addi r0, r5, 0x2
    srawi r5, r0, 2
    addi r0, r5, 0x1000
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x38
    addi r3, r1, 0x8
    mr r5, r4
    bl PSMTXConcat
    lis r4, lbl_8022342C@ha
    addi r3, r1, 0x38
    addi r4, r4, lbl_8022342C@l
    addi r31, r4, 0x960
    mr r4, r31
    bl PSMTXCopy
    lis r3, lbl_8022342C@ha
    li r0, 0x8
    addi r6, r3, lbl_8022342C@l
    li r3, 0x10
    stw r31, 0x864(r6)
    li r4, 0x800
    li r5, 0x1
    stw r29, 0x860(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x84(r1)
    addi r3, r30, 0x4
    lwz r31, 0x7c(r1)
    lwz r30, 0x78(r1)
    lwz r29, 0x74(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void fn_8011E214() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r6, -0x1
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    stw r30, 0x8(r1)
    mr r30, r4
    lwz r3, 0x114(r4)
    lwz r5, 0x0(r5)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    lfd f3, lbl_8027A6D8(r2)
    addi r4, r4, lbl_8022342C@l
    stw r3, 0x868(r4)
    lfs f2, 0xc(r31)
    lfs f1, 0x8(r31)
    lfs f0, 0x4(r31)
    fmul f2, f3, f2
    fmul f1, f3, f1
    fmul f0, f3, f0
    frsp f2, f2
    frsp f1, f1
    frsp f0, f0
    stfs f2, 0xaf8(r4)
    stfs f0, 0xaf0(r4)
    stfs f1, 0xaf4(r4)
    lwz r0, 0x10(r31)
    slwi r0, r0, 4
    stw r0, 0x64(r4)
    lwz r7, 0x954(r30)
    cmplwi r7, 0x0
    bne lbl_8011E2A0
    lwz r7, 0x40(r30)
lbl_8011E2A0:
    lis r3, lbl_8022342C@ha
    li r0, 0x7
    addi r6, r3, lbl_8022342C@l
    li r3, 0x10
    stw r30, 0x860(r6)
    li r4, 0x800
    li r5, 0x1
    stw r7, 0x864(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0x14
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8011E2E4() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    mr r30, r5
    stw r29, 0x24(r1)
    mr r29, r4
    lwz r31, 0x954(r4)
    cmplwi r31, 0x0
    bne lbl_8011E314
    lwz r31, 0x40(r29)
lbl_8011E314:
    lwz r3, 0x114(r31)
    li r6, -0x1
    lwz r5, 0x0(r30)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    addi r4, r4, lbl_8022342C@l
    stw r3, 0x868(r4)
    lfs f0, 0xc(r30)
    stfs f0, 0xaf0(r4)
    stfs f0, 0xaf4(r4)
    stfs f0, 0xaf8(r4)
    lwz r3, 0x114(r31)
    lwz r6, 0x4(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8011E35C
    neg r6, r6
lbl_8011E35C:
    lwz r3, 0x8(r30)
    lis r5, 0x4330
    lis r4, 0x1
    slwi r0, r6, 4
    slwi r7, r3, 4
    lis r3, lbl_8022342C@ha
    addi r6, r4, -0x8000
    xoris r4, r0, 0x8000
    subf r0, r7, r6
    stw r5, 0x8(r1)
    xoris r0, r0, 0x8000
    lfd f3, lbl_8027A6E8(r2)
    stw r0, 0xc(r1)
    addi r7, r3, lbl_8022342C@l
    lfs f0, lbl_8027A6E4(r2)
    li r0, 0x6
    lfd f1, 0x8(r1)
    li r3, 0x10
    stw r4, 0x14(r1)
    li r4, 0x800
    fsubs f2, f1, f3
    lfs f4, lbl_8027A6E0(r2)
    stw r5, 0x10(r1)
    li r5, 0x1
    lfd f1, 0x10(r1)
    fmuls f2, f4, f2
    stfs f0, 0xb08(r7)
    fsubs f0, f1, f3
    stfs f2, 0xb00(r7)
    fmuls f0, f4, f0
    stfs f0, 0xb04(r7)
    lwz r6, 0x10(r30)
    stw r6, 0x64(r7)
    stw r29, 0x860(r7)
    stw r31, 0x864(r7)
    stw r0, 0x58(r7)
    bl TskSendMsgTOT
    lwz r0, 0x34(r1)
    addi r3, r30, 0x14
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8011E410() {
    nofralloc
    stwu r1, -0x120(r1)
    mflr r0
    stw r0, 0x124(r1)
    stfd f31, 0x110(r1)
    psq_st f31, 0x118(r1), 0, 0
    stfd f30, 0x100(r1)
    psq_st f30, 0x108(r1), 0, 0
    stfd f29, 0xf0(r1)
    psq_st f29, 0xf8(r1), 0, 0
    stfd f28, 0xe0(r1)
    psq_st f28, 0xe8(r1), 0, 0
    stfd f27, 0xd0(r1)
    psq_st f27, 0xd8(r1), 0, 0
    stfd f26, 0xc0(r1)
    psq_st f26, 0xc8(r1), 0, 0
    stw r31, 0xbc(r1)
    stw r30, 0xb8(r1)
    stw r29, 0xb4(r1)
    mr r30, r4
    mr r31, r5
    lwz r29, 0x954(r4)
    cmplwi r29, 0x0
    bne lbl_8011E470
    lwz r29, 0x40(r30)
lbl_8011E470:
    addi r3, r1, 0x74
    bl PSMTXIdentity
    lwz r5, lbl_8027703C(r13)
    addi r3, r1, 0x44
    li r4, 0x59
    lfs f1, 0x1778(r5)
    lfs f2, 0x5778(r5)
    bl PSMTXRotTrig
    addi r4, r1, 0x74
    addi r3, r1, 0x44
    mr r5, r4
    bl PSMTXConcat
    lwz r5, 0x110(r30)
    li r3, 0x0
    lwz r4, 0x110(r29)
    lwz r5, 0x3c(r5)
    lwz r4, 0x3c(r4)
    lwz r7, 0x4e0(r5)
    lwz r6, 0x2c4(r5)
    lwz r5, 0x4e0(r4)
    lwz r4, 0x2c4(r4)
    lfs f4, 0x50(r7)
    lfs f27, 0x50(r6)
    lfs f26, 0x60(r7)
    lfs f28, 0x60(r6)
    fsubs f2, f4, f27
    lfs f3, 0x70(r7)
    lfs f29, 0x70(r6)
    fsubs f1, f26, f28
    lfs f30, lbl_8027A6F0(r2)
    fsubs f0, f3, f29
    lfs f11, 0x50(r5)
    lfs f8, 0x50(r4)
    fmadds f31, f30, f2, f27
    fmadds f13, f30, f1, f28
    lfs f10, 0x60(r5)
    lfs f7, 0x60(r4)
    fsubs f1, f11, f8
    fmadds f12, f30, f0, f29
    stfs f4, 0x38(r1)
    fsubs f0, f10, f7
    lfs f9, 0x70(r5)
    fmadds f5, f30, f1, f8
    lfs f6, 0x70(r4)
    fmadds f4, f30, f0, f7
    stfs f26, 0x3c(r1)
    fsubs f2, f9, f6
    fsubs f1, f31, f5
    stfs f3, 0x40(r1)
    fsubs f0, f13, f4
    fmadds f3, f30, f2, f6
    stfs f27, 0x2c(r1)
    fmadds f2, f30, f1, f5
    fmadds f1, f30, f0, f4
    stfs f28, 0x30(r1)
    fsubs f0, f12, f3
    stfs f29, 0x34(r1)
    fmadds f0, f30, f0, f3
    stfs f31, 0x20(r1)
    stfs f13, 0x24(r1)
    stfs f12, 0x28(r1)
    stfs f11, 0x38(r1)
    stfs f10, 0x3c(r1)
    stfs f9, 0x40(r1)
    stfs f8, 0x2c(r1)
    stfs f7, 0x30(r1)
    stfs f6, 0x34(r1)
    stfs f5, 0x14(r1)
    stfs f4, 0x18(r1)
    stfs f3, 0x1c(r1)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    bl fn_80062090
    fmr f0, f1
    lfs f1, 0x8(r1)
    lfs f3, 0x10(r1)
    addi r3, r1, 0x44
    frsp f2, f0
    stfs f0, 0xc(r1)
    bl PSMTXTrans
    addi r4, r1, 0x74
    addi r3, r1, 0x44
    mr r5, r4
    bl PSMTXConcat
    lis r4, lbl_8022342C@ha
    addi r3, r1, 0x74
    addi r4, r4, lbl_8022342C@l
    addi r29, r4, 0x960
    mr r4, r29
    bl PSMTXCopy
    lis r3, lbl_8022342C@ha
    li r0, 0x5
    addi r7, r3, lbl_8022342C@l
    li r3, 0x10
    stw r29, 0x864(r7)
    li r4, 0x800
    li r5, 0x1
    lwz r6, 0x0(r31)
    stw r6, 0x64(r7)
    stw r30, 0x860(r7)
    stw r0, 0x58(r7)
    bl TskSendMsgTOT
    addi r3, r31, 0x4
    psq_l f31, 0x118(r1), 0, 0
    lfd f31, 0x110(r1)
    psq_l f30, 0x108(r1), 0, 0
    lfd f30, 0x100(r1)
    psq_l f29, 0xf8(r1), 0, 0
    lfd f29, 0xf0(r1)
    psq_l f28, 0xe8(r1), 0, 0
    lfd f28, 0xe0(r1)
    psq_l f27, 0xd8(r1), 0, 0
    lfd f27, 0xd0(r1)
    psq_l f26, 0xc8(r1), 0, 0
    lfd f26, 0xc0(r1)
    lwz r31, 0xbc(r1)
    lwz r30, 0xb8(r1)
    lwz r0, 0x124(r1)
    lwz r29, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0x120
    blr
}

asm void fn_8011E65C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r3, 0x114(r4)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8011E694
    lis r3, lbl_8022342C@ha
    li r0, 0x1
    addi r3, r3, lbl_8022342C@l
    stw r0, 0x64(r3)
    b lbl_8011E6A4
lbl_8011E694:
    lis r3, lbl_8022342C@ha
    li r0, 0x0
    addi r3, r3, lbl_8022342C@l
    stw r0, 0x64(r3)
lbl_8011E6A4:
    lis r3, lbl_8022342C@ha
    li r0, 0x4
    addi r6, r3, lbl_8022342C@l
    li r3, 0x10
    stw r4, 0x860(r6)
    li r4, 0x800
    li r5, 0x1
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8011E6E0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r7, 0x954(r4)
    cmplwi r7, 0x0
    bne lbl_8011E704
    lwz r7, 0x40(r4)
lbl_8011E704:
    lis r3, lbl_8022342C@ha
    li r0, 0x3
    addi r6, r3, lbl_8022342C@l
    li r3, 0x10
    stw r4, 0x860(r6)
    li r4, 0x800
    li r5, 0x1
    stw r7, 0x864(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8011E744() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r3, r3, lbl_8022342C@l
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r0, 0x0(r5)
    stw r0, 0x64(r3)
    lwz r7, 0x954(r4)
    cmplwi r7, 0x0
    bne lbl_8011E778
    lwz r7, 0x40(r4)
lbl_8011E778:
    lis r3, lbl_8022342C@ha
    li r0, 0x2
    addi r6, r3, lbl_8022342C@l
    li r3, 0x10
    stw r4, 0x860(r6)
    li r4, 0x800
    li r5, 0x1
    stw r7, 0x864(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0x4
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8011E7B8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    li r6, -0x1
    stw r0, 0x24(r1)
    addi r3, r3, lbl_8022342C@l
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    stw r30, 0x860(r3)
    lwz r3, 0x114(r4)
    lwz r5, 0x0(r5)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    addi r4, r4, lbl_8022342C@l
    stw r3, 0x864(r4)
    lwz r3, 0x114(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8011E828
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    add r0, r3, r0
    neg r7, r0
    b lbl_8011E838
lbl_8011E828:
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    subf r7, r3, r0
lbl_8011E838:
    lwz r0, 0x8(r31)
    lis r5, 0x4330
    xoris r3, r7, 0x8000
    lis r4, lbl_8022342C@ha
    slwi r6, r0, 4
    stw r3, 0x14(r1)
    subi r6, r6, 0x4000
    addi r8, r4, lbl_8022342C@l
    xoris r6, r6, 0x8000
    stw r5, 0x10(r1)
    addi r0, r7, 0x2
    lfd f3, lbl_8027A6E8(r2)
    stw r5, 0x8(r1)
    srawi r7, r0, 2
    lfd f1, 0x10(r1)
    addi r0, r7, 0x1000
    stw r6, 0xc(r1)
    rlwinm r6, r7, 2, 16, 29
    rlwinm r7, r0, 2, 16, 29
    lfs f4, lbl_8027A6F4(r2)
    lfd f0, 0x8(r1)
    li r0, 0xf
    lwz r9, lbl_8027703C(r13)
    li r3, 0x10
    fsubs f2, f0, f3
    lfs f0, lbl_8027A6E4(r2)
    li r4, 0x800
    li r5, 0x1
    stfs f0, 0xaf8(r8)
    fsubs f0, f1, f3
    fmuls f2, f4, f2
    fmuls f0, f4, f0
    stfs f2, 0xaf0(r8)
    stfs f0, 0xaf4(r8)
    lfs f0, 0xc(r31)
    stfs f0, 0x460(r8)
    lfsx f0, r9, r6
    lfs f3, 0x18(r31)
    lfsx f4, r9, r7
    fneg f1, f0
    fmuls f2, f3, f0
    lfs f5, 0x10(r31)
    fmuls f0, f3, f4
    fmadds f2, f5, f4, f2
    fmadds f0, f5, f1, f0
    stfs f2, 0xae0(r8)
    lfs f1, 0x14(r31)
    stfs f1, 0xae4(r8)
    stfs f0, 0xae8(r8)
    stw r0, 0x58(r8)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r31, 0x1c
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8011E920() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x24(r1)
    addi r3, r3, lbl_8022342C@l
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r4, 0x860(r3)
    lwz r0, 0x0(r5)
    stw r0, 0x60(r3)
    lwz r3, 0x114(r4)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8011E970
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r4)
    slwi r0, r0, 4
    add r0, r3, r0
    neg r7, r0
    b lbl_8011E980
lbl_8011E970:
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r4)
    slwi r0, r0, 4
    subf r7, r3, r0
lbl_8011E980:
    lwz r0, 0x8(r31)
    lis r5, 0x4330
    xoris r3, r7, 0x8000
    lis r4, lbl_8022342C@ha
    slwi r6, r0, 4
    stw r3, 0x14(r1)
    subi r6, r6, 0x4000
    addi r8, r4, lbl_8022342C@l
    xoris r6, r6, 0x8000
    stw r5, 0x10(r1)
    addi r0, r7, 0x2
    lfd f3, lbl_8027A6E8(r2)
    stw r5, 0x8(r1)
    srawi r7, r0, 2
    lfd f1, 0x10(r1)
    addi r0, r7, 0x1000
    stw r6, 0xc(r1)
    rlwinm r6, r7, 2, 16, 29
    rlwinm r7, r0, 2, 16, 29
    lfs f4, lbl_8027A6F4(r2)
    lfd f0, 0x8(r1)
    li r0, 0xe
    lwz r9, lbl_8027703C(r13)
    li r3, 0x10
    fsubs f2, f0, f3
    lfs f0, lbl_8027A6E4(r2)
    li r4, 0x800
    li r5, 0x1
    stfs f0, 0xaf8(r8)
    fsubs f0, f1, f3
    fmuls f2, f4, f2
    fmuls f0, f4, f0
    stfs f2, 0xaf0(r8)
    stfs f0, 0xaf4(r8)
    lfs f0, 0xc(r31)
    stfs f0, 0x460(r8)
    lfsx f0, r9, r6
    lfs f3, 0x18(r31)
    lfsx f4, r9, r7
    fneg f1, f0
    fmuls f2, f3, f0
    lfs f5, 0x10(r31)
    fmuls f0, f3, f4
    fmadds f2, f5, f4, f2
    fmadds f0, f5, f1, f0
    stfs f2, 0xae0(r8)
    lfs f1, 0x14(r31)
    stfs f1, 0xae4(r8)
    stfs f0, 0xae8(r8)
    stw r0, 0x58(r8)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r31, 0x1c
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8011EA64() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    stw r30, 0x8(r1)
    mr r30, r4
    lwz r3, 0x114(r4)
    lwz r5, 0x0(r5)
    lwz r4, 0x3c(r3)
    lwz r6, 0x4(r31)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    li r0, 0x10
    addi r7, r4, lbl_8022342C@l
    li r4, 0x800
    stw r3, 0x864(r7)
    li r3, 0x10
    li r5, 0x1
    lwz r6, 0x8(r31)
    slwi r6, r6, 4
    stw r6, 0x64(r7)
    lwz r6, 0xc(r31)
    slwi r6, r6, 4
    stw r30, 0x860(r7)
    neg r6, r6
    stw r6, 0x68(r7)
    stw r0, 0x58(r7)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0x10
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8011EAF4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r6, r3, lbl_8022342C@l
    li r0, 0x1
    li r3, 0x10
    stw r31, 0xc(r1)
    mr r31, r5
    li r5, 0x1
    stw r4, 0x860(r6)
    li r4, 0x800
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8011EB44() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r6, r3, lbl_8022342C@l
    li r0, 0x0
    li r3, 0x10
    stw r31, 0xc(r1)
    mr r31, r5
    li r5, 0x1
    stw r4, 0x860(r6)
    li r4, 0x800
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8011EB94() {
    nofralloc
    blr
}

asm void fn_8011EB98() {
    nofralloc
    blr
}

asm void fn_8011EB9C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x2c(r31)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    mr r3, r31
    bl TskFree
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8011EBDC() {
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
    stmw r18, 0xa8(r1)
    lwz r5, 0x28(r3)
    mr r30, r4
    lwz r4, 0x24(r3)
    addi r3, r1, 0x14
    lfs f0, 0xc(r5)
    lfs f1, 0xc(r4)
    fsubs f0, f1, f0
    stfs f0, 0x14(r1)
    lfs f1, 0x10(r4)
    lfs f0, 0x10(r5)
    fsubs f0, f1, f0
    stfs f0, 0x18(r1)
    lfs f1, 0x14(r4)
    lfs f0, 0x14(r5)
    fsubs f0, f1, f0
    stfs f0, 0x1c(r1)
    bl PSVECMag
    lfs f0, lbl_8027A704(r2)
    fcmpu cr0, f0, f1
    beq lbl_8011EC94
    lfs f0, lbl_8027A708(r2)
    lfs f2, 0x14(r1)
    fdivs f3, f0, f1
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x44(r1)
    stfs f1, 0x48(r1)
    stfs f0, 0x4c(r1)
    b lbl_8011ECD8
lbl_8011EC94:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_8027A70C(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_8027A708(r2)
    lfs f2, 0x14(r1)
    fdivs f3, f0, f1
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x44(r1)
    stfs f1, 0x48(r1)
    stfs f0, 0x4c(r1)
lbl_8011ECD8:
    lis r3, 0x5555
    lwz r21, 0x44(r30)
    lfs f31, lbl_8027A704(r2)
    addi r27, r3, 0x5556
    lfs f29, 0x44(r1)
    lis r29, 0xcc01
    lfs f27, 0x4c(r1)
    lis r28, 0x4330
    lfs f28, 0x48(r1)
    lfd f30, lbl_8027A710(r2)
    b lbl_8011F9BC
lbl_8011ED04:
    lbz r5, 0x124(r25)
    li r0, 0xff
    slwi r3, r5, 1
    cmpwi r3, 0xff
    bgt lbl_8011ED1C
    mr r0, r3
lbl_8011ED1C:
    clrlwi r20, r0, 24
    lwz r4, 0x28(r30)
    subf r0, r5, r20
    li r3, 0x80
    mulhw r6, r27, r0
    subi r0, r4, 0x1
    li r4, 0x0
    rlwinm r5, r0, 2, 16, 29
    srwi r0, r6, 31
    add r0, r6, r0
    clrlwi r19, r0, 24
    bl GXBegin
    lwz r4, 0x58(r25)
    addi r3, r1, 0x14
    lfs f1, 0xc(r4)
    lfs f0, 0x0(r4)
    fsubs f0, f1, f0
    stfs f0, 0x14(r1)
    lfs f1, 0x10(r4)
    lfs f0, 0x4(r4)
    fsubs f0, f1, f0
    stfs f0, 0x18(r1)
    lfs f1, 0x14(r4)
    lfs f0, 0x8(r4)
    fsubs f0, f1, f0
    stfs f0, 0x1c(r1)
    bl PSVECMag
    fcmpu cr0, f31, f1
    beq lbl_8011EDC0
    lfs f0, lbl_8027A708(r2)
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
    b lbl_8011EE04
lbl_8011EDC0:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_8027A70C(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_8027A708(r2)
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
lbl_8011EE04:
    lfs f4, 0x1c(r1)
    addi r3, r1, 0x8
    lfs f3, 0x14(r1)
    lfs f5, 0x18(r1)
    fmuls f0, f4, f28
    fmuls f2, f3, f27
    fmuls f1, f5, f29
    fmsubs f0, f5, f27, f0
    fmsubs f2, f4, f29, f2
    fmsubs f1, f3, f28, f1
    stfs f0, 0x8(r1)
    stfs f2, 0xc(r1)
    stfs f1, 0x10(r1)
    bl PSVECMag
    fcmpu cr0, f31, f1
    beq lbl_8011EE74
    lfs f0, lbl_8027A708(r2)
    lfs f2, 0x8(r1)
    fdivs f3, f0, f1
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x38(r1)
    stfs f1, 0x3c(r1)
    stfs f0, 0x40(r1)
    b lbl_8011EEB8
lbl_8011EE74:
    lfs f1, 0x8(r1)
    addi r3, r1, 0x8
    lfs f0, lbl_8027A70C(r2)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    bl PSVECMag
    lfs f0, lbl_8027A708(r2)
    lfs f2, 0x8(r1)
    fdivs f3, f0, f1
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x38(r1)
    stfs f1, 0x3c(r1)
    stfs f0, 0x40(r1)
lbl_8011EEB8:
    lfs f2, 0xd0(r25)
    subf r0, r19, r20
    lwz r3, 0x58(r25)
    clrlwi r22, r0, 24
    fneg f4, f2
    lfs f1, 0x38(r1)
    lfs f3, 0x3c(r1)
    lfs f0, 0x40(r1)
    fmuls f11, f1, f2
    fmuls f10, f3, f2
    fmuls f9, f0, f2
    lfs f2, 0x0(r3)
    fmuls f8, f1, f4
    lfs f1, 0x4(r3)
    fmuls f7, f3, f4
    fmuls f6, f0, f4
    lfs f0, 0x8(r3)
    fadds f5, f2, f11
    fadds f4, f1, f10
    lbz r0, 0x124(r25)
    fadds f3, f0, f9
    fadds f2, f2, f8
    cmplw r22, r0
    fadds f1, f1, f7
    fadds f0, f0, f6
    stfs f11, 0x2c(r1)
    stfs f10, 0x30(r1)
    stfs f9, 0x34(r1)
    stfs f8, 0x20(r1)
    stfs f7, 0x24(r1)
    stfs f6, 0x28(r1)
    stfs f5, 0x50(r1)
    stfs f4, 0x54(r1)
    stfs f3, 0x58(r1)
    stfs f2, 0x74(r1)
    stfs f1, 0x78(r1)
    stfs f0, 0x7c(r1)
    bge lbl_8011EF54
    mr r22, r0
lbl_8011EF54:
    clrlwi r0, r22, 24
    stw r20, 0x84(r1)
    lfs f2, 0x12c(r25)
    li r31, 0x0
    stw r28, 0x80(r1)
    li r26, 0x0
    lfd f0, 0x80(r1)
    stw r0, 0x94(r1)
    fsubs f1, f0, f30
    stw r28, 0x90(r1)
    lfd f0, 0x90(r1)
    fmuls f1, f1, f2
    fsubs f0, f0, f30
    fctiwz f1, f1
    fmuls f0, f0, f2
    stfd f1, 0x88(r1)
    fctiwz f0, f0
    lwz r23, 0x8c(r1)
    stfd f0, 0x98(r1)
    lwz r18, 0x9c(r1)
lbl_8011EFA4:
    addi r0, r31, 0x1
    lwz r4, 0x58(r25)
    mulli r24, r0, 0xc
    addi r3, r1, 0x14
    add r5, r4, r26
    lfs f0, 0x0(r5)
    add r4, r4, r24
    lfs f1, 0x0(r4)
    fsubs f0, f1, f0
    stfs f0, 0x14(r1)
    lfs f1, 0x4(r4)
    lfs f0, 0x4(r5)
    fsubs f0, f1, f0
    stfs f0, 0x18(r1)
    lfs f1, 0x8(r4)
    lfs f0, 0x8(r5)
    fsubs f0, f1, f0
    stfs f0, 0x1c(r1)
    bl PSVECMag
    fcmpu cr0, f31, f1
    beq lbl_8011F028
    lfs f0, lbl_8027A708(r2)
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
    b lbl_8011F06C
lbl_8011F028:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_8027A70C(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_8027A708(r2)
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
lbl_8011F06C:
    lfs f4, 0x1c(r1)
    addi r3, r1, 0x8
    lfs f3, 0x14(r1)
    lfs f5, 0x18(r1)
    fmuls f0, f4, f28
    fmuls f2, f3, f27
    fmuls f1, f5, f29
    fmsubs f0, f5, f27, f0
    fmsubs f2, f4, f29, f2
    fmsubs f1, f3, f28, f1
    stfs f0, 0x8(r1)
    stfs f2, 0xc(r1)
    stfs f1, 0x10(r1)
    bl PSVECMag
    fcmpu cr0, f31, f1
    beq lbl_8011F0DC
    lfs f0, lbl_8027A708(r2)
    lfs f2, 0x8(r1)
    fdivs f3, f0, f1
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x38(r1)
    stfs f1, 0x3c(r1)
    stfs f0, 0x40(r1)
    b lbl_8011F120
lbl_8011F0DC:
    lfs f1, 0x8(r1)
    addi r3, r1, 0x8
    lfs f0, lbl_8027A70C(r2)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    bl PSVECMag
    lfs f0, lbl_8027A708(r2)
    lfs f2, 0x8(r1)
    fdivs f3, f0, f1
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x38(r1)
    stfs f1, 0x3c(r1)
    stfs f0, 0x40(r1)
lbl_8011F120:
    lwz r4, 0x58(r25)
    li r3, 0x0
    lfs f7, 0xd0(r25)
    li r0, 0x1
    add r4, r4, r24
    lfs f5, 0x38(r1)
    lfs f4, 0x0(r4)
    fneg f12, f7
    lfs f3, 0x4(r4)
    fmuls f6, f5, f7
    lfs f2, 0x8(r4)
    mr r7, r22
    lfs f0, 0x50(r1)
    lfs f1, 0x54(r1)
    fadds f8, f4, f6
    stfs f0, -0x8000(r29)
    fmuls f9, f5, f12
    lfs f0, 0x58(r1)
    stfs f1, -0x8000(r29)
    lfs f1, 0x3c(r1)
    fadds f5, f4, f9
    stfs f0, -0x8000(r29)
    fmuls f11, f1, f7
    lfs f0, 0x40(r1)
    lbz r6, 0x123(r25)
    fmuls f1, f1, f12
    lbz r5, 0x122(r25)
    fmuls f10, f0, f7
    lbz r4, 0x121(r25)
    fadds f7, f3, f11
    stfs f6, 0x2c(r1)
    fadds f6, f2, f10
    fmuls f0, f0, f12
    stb r4, -0x8000(r29)
    fadds f4, f3, f1
    stb r5, -0x8000(r29)
    fadds f3, f2, f0
    lfs f2, 0x74(r1)
    stb r6, -0x8000(r29)
    stb r23, -0x8000(r29)
    stb r3, -0x8000(r29)
    stfs f8, -0x8000(r29)
    stfs f7, -0x8000(r29)
    stfs f6, -0x8000(r29)
    lbz r5, 0x123(r25)
    lbz r4, 0x122(r25)
    lbz r3, 0x121(r25)
    stfs f1, 0x24(r1)
    lfs f1, 0x78(r1)
    stb r3, -0x8000(r29)
    li r3, 0x3
    stb r4, -0x8000(r29)
    li r4, 0x2
    stb r5, -0x8000(r29)
    stb r18, -0x8000(r29)
    stb r0, -0x8000(r29)
    subf r0, r19, r22
    clrlwi r22, r0, 24
    stfs f5, -0x8000(r29)
    stfs f4, -0x8000(r29)
    stfs f3, -0x8000(r29)
    lbz r6, 0x123(r25)
    lbz r5, 0x122(r25)
    lbz r0, 0x121(r25)
    stfs f0, 0x28(r1)
    lfs f0, 0x7c(r1)
    stb r0, -0x8000(r29)
    stb r5, -0x8000(r29)
    stb r6, -0x8000(r29)
    stb r18, -0x8000(r29)
    stb r4, -0x8000(r29)
    stfs f2, -0x8000(r29)
    stfs f1, -0x8000(r29)
    stfs f0, -0x8000(r29)
    lbz r5, 0x123(r25)
    lbz r4, 0x122(r25)
    lbz r0, 0x121(r25)
    stfs f11, 0x30(r1)
    stb r0, -0x8000(r29)
    stb r4, -0x8000(r29)
    stb r5, -0x8000(r29)
    stb r23, -0x8000(r29)
    stb r3, -0x8000(r29)
    lbz r0, 0x124(r25)
    stfs f10, 0x34(r1)
    cmplw r22, r0
    stfs f9, 0x20(r1)
    stfs f8, 0x5c(r1)
    stfs f7, 0x60(r1)
    stfs f6, 0x64(r1)
    stfs f5, 0x68(r1)
    stfs f4, 0x6c(r1)
    stfs f3, 0x70(r1)
    stfs f8, 0x50(r1)
    stfs f7, 0x54(r1)
    stfs f6, 0x58(r1)
    stfs f5, 0x74(r1)
    stfs f4, 0x78(r1)
    stfs f3, 0x7c(r1)
    bge lbl_8011F2B4
    mr r22, r0
lbl_8011F2B4:
    clrlwi r3, r7, 24
    clrlwi r0, r22, 24
    stw r3, 0x9c(r1)
    addi r31, r31, 0x1
    lfs f2, 0x12c(r25)
    cmpwi r31, 0x3
    stw r28, 0x98(r1)
    addi r26, r26, 0xc
    lfd f0, 0x98(r1)
    stw r0, 0x8c(r1)
    fsubs f1, f0, f30
    stw r28, 0x88(r1)
    lfd f0, 0x88(r1)
    fmuls f1, f1, f2
    fsubs f0, f0, f30
    fctiwz f1, f1
    fmuls f0, f0, f2
    stfd f1, 0x90(r1)
    fctiwz f0, f0
    lwz r23, 0x94(r1)
    stfd f0, 0x80(r1)
    lwz r18, 0x84(r1)
    blt lbl_8011EFA4
    mulli r26, r31, 0xc
    b lbl_8011F664
lbl_8011F318:
    addi r0, r31, 0x1
    lwz r4, 0x58(r25)
    mulli r18, r0, 0xc
    addi r3, r1, 0x14
    add r5, r4, r26
    lfs f0, 0x0(r5)
    add r4, r4, r18
    lfs f1, 0x0(r4)
    fsubs f0, f1, f0
    stfs f0, 0x14(r1)
    lfs f1, 0x4(r4)
    lfs f0, 0x4(r5)
    fsubs f0, f1, f0
    stfs f0, 0x18(r1)
    lfs f1, 0x8(r4)
    lfs f0, 0x8(r5)
    fsubs f0, f1, f0
    stfs f0, 0x1c(r1)
    bl PSVECMag
    fcmpu cr0, f31, f1
    beq lbl_8011F39C
    lfs f0, lbl_8027A708(r2)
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
    b lbl_8011F3E0
lbl_8011F39C:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_8027A70C(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_8027A708(r2)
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
lbl_8011F3E0:
    lfs f4, 0x1c(r1)
    addi r3, r1, 0x8
    lfs f3, 0x14(r1)
    lfs f5, 0x18(r1)
    fmuls f0, f4, f28
    fmuls f2, f3, f27
    fmuls f1, f5, f29
    fmsubs f0, f5, f27, f0
    fmsubs f2, f4, f29, f2
    fmsubs f1, f3, f28, f1
    stfs f0, 0x8(r1)
    stfs f2, 0xc(r1)
    stfs f1, 0x10(r1)
    bl PSVECMag
    fcmpu cr0, f31, f1
    beq lbl_8011F450
    lfs f0, lbl_8027A708(r2)
    lfs f2, 0x8(r1)
    fdivs f3, f0, f1
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x38(r1)
    stfs f1, 0x3c(r1)
    stfs f0, 0x40(r1)
    b lbl_8011F494
lbl_8011F450:
    lfs f1, 0x8(r1)
    addi r3, r1, 0x8
    lfs f0, lbl_8027A70C(r2)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    bl PSVECMag
    lfs f0, lbl_8027A708(r2)
    lfs f2, 0x8(r1)
    fdivs f3, f0, f1
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x38(r1)
    stfs f1, 0x3c(r1)
    stfs f0, 0x40(r1)
lbl_8011F494:
    lfs f4, 0xd0(r25)
    lfs f2, 0x38(r1)
    fneg f5, f4
    lfs f1, 0x3c(r1)
    lfs f0, 0x40(r1)
    fmuls f3, f2, f4
    lwz r0, 0x58(r25)
    fmuls f10, f1, f4
    add r3, r0, r18
    fmuls f9, f0, f4
    fmuls f8, f2, f5
    lfs f2, 0x0(r3)
    fmuls f7, f1, f5
    lfs f1, 0x4(r3)
    fmuls f6, f0, f5
    lfs f0, 0x8(r3)
    fadds f5, f2, f3
    lwz r3, 0x128(r25)
    fadds f4, f1, f10
    stfs f3, 0x2c(r1)
    fadds f3, f0, f9
    cmpwi r3, 0x0
    fadds f2, f2, f8
    stfs f10, 0x30(r1)
    fadds f1, f1, f7
    fadds f0, f0, f6
    stfs f9, 0x34(r1)
    stfs f8, 0x20(r1)
    stfs f7, 0x24(r1)
    stfs f6, 0x28(r1)
    stfs f5, 0x5c(r1)
    stfs f4, 0x60(r1)
    stfs f3, 0x64(r1)
    stfs f2, 0x68(r1)
    stfs f1, 0x6c(r1)
    stfs f0, 0x70(r1)
    blt lbl_8011F54C
    subi r0, r3, 0x3
    cmpw r31, r0
    blt lbl_8011F54C
    addi r0, r3, 0x3
    cmpw r31, r0
    bgt lbl_8011F54C
    li r10, 0xff
    li r9, 0xff
    b lbl_8011F554
lbl_8011F54C:
    lbz r10, 0x124(r25)
    mr r9, r10
lbl_8011F554:
    lfs f0, 0x50(r1)
    li r5, 0x0
    lfs f8, 0x5c(r1)
    li r4, 0x1
    stfs f0, -0x8000(r29)
    li r3, 0x2
    lfs f1, 0x54(r1)
    li r0, 0x3
    lfs f0, 0x58(r1)
    addi r26, r26, 0xc
    stfs f1, -0x8000(r29)
    addi r31, r31, 0x1
    lfs f7, 0x60(r1)
    stfs f0, -0x8000(r29)
    lfs f6, 0x64(r1)
    lbz r8, 0x123(r25)
    lbz r7, 0x122(r25)
    lbz r6, 0x121(r25)
    lfs f5, 0x68(r1)
    stb r6, -0x8000(r29)
    lfs f2, 0x74(r1)
    stb r7, -0x8000(r29)
    lfs f4, 0x6c(r1)
    stb r8, -0x8000(r29)
    lfs f1, 0x78(r1)
    stb r9, -0x8000(r29)
    lfs f3, 0x70(r1)
    stb r5, -0x8000(r29)
    lfs f0, 0x7c(r1)
    stfs f8, -0x8000(r29)
    stfs f7, -0x8000(r29)
    stfs f6, -0x8000(r29)
    lbz r7, 0x123(r25)
    lbz r6, 0x122(r25)
    lbz r5, 0x121(r25)
    stfs f8, 0x50(r1)
    stb r5, -0x8000(r29)
    stb r6, -0x8000(r29)
    stb r7, -0x8000(r29)
    stb r10, -0x8000(r29)
    stb r4, -0x8000(r29)
    stfs f5, -0x8000(r29)
    stfs f4, -0x8000(r29)
    stfs f3, -0x8000(r29)
    lbz r6, 0x123(r25)
    lbz r5, 0x122(r25)
    lbz r4, 0x121(r25)
    stfs f7, 0x54(r1)
    stb r4, -0x8000(r29)
    stb r5, -0x8000(r29)
    stb r6, -0x8000(r29)
    stb r10, -0x8000(r29)
    stb r3, -0x8000(r29)
    stfs f2, -0x8000(r29)
    stfs f1, -0x8000(r29)
    stfs f0, -0x8000(r29)
    lbz r5, 0x123(r25)
    lbz r4, 0x122(r25)
    lbz r3, 0x121(r25)
    stfs f6, 0x58(r1)
    stb r3, -0x8000(r29)
    stb r4, -0x8000(r29)
    stb r5, -0x8000(r29)
    stb r9, -0x8000(r29)
    stb r0, -0x8000(r29)
    stfs f5, 0x74(r1)
    stfs f4, 0x78(r1)
    stfs f3, 0x7c(r1)
lbl_8011F664:
    lwz r3, 0x28(r30)
    subi r0, r3, 0x3
    cmpw r31, r0
    blt lbl_8011F318
    lbz r23, 0x124(r25)
    add r0, r23, r19
    clrlwi r22, r0, 24
    cmplw r22, r20
    ble lbl_8011F68C
    mr r22, r20
lbl_8011F68C:
    mulli r26, r31, 0xc
    b lbl_8011F9A8
lbl_8011F694:
    addi r0, r31, 0x1
    lwz r4, 0x58(r25)
    mulli r24, r0, 0xc
    addi r3, r1, 0x14
    add r5, r4, r26
    lfs f0, 0x0(r5)
    add r4, r4, r24
    lfs f1, 0x0(r4)
    fsubs f0, f1, f0
    stfs f0, 0x14(r1)
    lfs f1, 0x4(r4)
    lfs f0, 0x4(r5)
    fsubs f0, f1, f0
    stfs f0, 0x18(r1)
    lfs f1, 0x8(r4)
    lfs f0, 0x8(r5)
    fsubs f0, f1, f0
    stfs f0, 0x1c(r1)
    bl PSVECMag
    fcmpu cr0, f31, f1
    beq lbl_8011F718
    lfs f0, lbl_8027A708(r2)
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
    b lbl_8011F75C
lbl_8011F718:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_8027A70C(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_8027A708(r2)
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
lbl_8011F75C:
    lfs f4, 0x1c(r1)
    addi r3, r1, 0x8
    lfs f3, 0x14(r1)
    lfs f5, 0x18(r1)
    fmuls f0, f4, f28
    fmuls f2, f3, f27
    fmuls f1, f5, f29
    fmsubs f0, f5, f27, f0
    fmsubs f2, f4, f29, f2
    fmsubs f1, f3, f28, f1
    stfs f0, 0x8(r1)
    stfs f2, 0xc(r1)
    stfs f1, 0x10(r1)
    bl PSVECMag
    fcmpu cr0, f31, f1
    beq lbl_8011F7CC
    lfs f0, lbl_8027A708(r2)
    lfs f2, 0x8(r1)
    fdivs f3, f0, f1
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x38(r1)
    stfs f1, 0x3c(r1)
    stfs f0, 0x40(r1)
    b lbl_8011F810
lbl_8011F7CC:
    lfs f1, 0x8(r1)
    addi r3, r1, 0x8
    lfs f0, lbl_8027A70C(r2)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    bl PSVECMag
    lfs f0, lbl_8027A708(r2)
    lfs f2, 0x8(r1)
    fdivs f3, f0, f1
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x38(r1)
    stfs f1, 0x3c(r1)
    stfs f0, 0x40(r1)
lbl_8011F810:
    lwz r4, 0x58(r25)
    li r3, 0x0
    lfs f7, 0xd0(r25)
    li r0, 0x1
    add r4, r4, r24
    lfs f5, 0x38(r1)
    lfs f4, 0x0(r4)
    fneg f12, f7
    lfs f3, 0x4(r4)
    fmuls f6, f5, f7
    lfs f2, 0x8(r4)
    lfs f0, 0x50(r1)
    fmuls f9, f5, f12
    lfs f1, 0x54(r1)
    fadds f8, f4, f6
    stfs f0, -0x8000(r29)
    lfs f0, 0x58(r1)
    fadds f5, f4, f9
    stfs f1, -0x8000(r29)
    lfs f1, 0x3c(r1)
    stfs f0, -0x8000(r29)
    fmuls f11, f1, f7
    lfs f0, 0x40(r1)
    lbz r6, 0x123(r25)
    fmuls f1, f1, f12
    lbz r5, 0x122(r25)
    fmuls f10, f0, f7
    lbz r4, 0x121(r25)
    fadds f7, f3, f11
    stfs f6, 0x2c(r1)
    fadds f6, f2, f10
    fmuls f0, f0, f12
    stb r4, -0x8000(r29)
    fadds f4, f3, f1
    stb r5, -0x8000(r29)
    fadds f3, f2, f0
    lfs f2, 0x74(r1)
    stb r6, -0x8000(r29)
    stb r23, -0x8000(r29)
    stb r3, -0x8000(r29)
    stfs f8, -0x8000(r29)
    stfs f7, -0x8000(r29)
    stfs f6, -0x8000(r29)
    lbz r5, 0x123(r25)
    lbz r4, 0x122(r25)
    lbz r3, 0x121(r25)
    stfs f1, 0x24(r1)
    lfs f1, 0x78(r1)
    stb r3, -0x8000(r29)
    li r3, 0x3
    stb r4, -0x8000(r29)
    li r4, 0x2
    stb r5, -0x8000(r29)
    stb r22, -0x8000(r29)
    stb r0, -0x8000(r29)
    add r0, r22, r19
    stfs f5, -0x8000(r29)
    stfs f4, -0x8000(r29)
    stfs f3, -0x8000(r29)
    lbz r7, 0x123(r25)
    lbz r6, 0x122(r25)
    lbz r5, 0x121(r25)
    stfs f0, 0x28(r1)
    lfs f0, 0x7c(r1)
    stb r5, -0x8000(r29)
    stb r6, -0x8000(r29)
    stb r7, -0x8000(r29)
    stb r22, -0x8000(r29)
    stb r4, -0x8000(r29)
    stfs f2, -0x8000(r29)
    stfs f1, -0x8000(r29)
    stfs f0, -0x8000(r29)
    lbz r6, 0x123(r25)
    lbz r5, 0x122(r25)
    lbz r4, 0x121(r25)
    stfs f11, 0x30(r1)
    stb r4, -0x8000(r29)
    stb r5, -0x8000(r29)
    stb r6, -0x8000(r29)
    stb r23, -0x8000(r29)
    mr r23, r22
    clrlwi r22, r0, 24
    cmplw r22, r20
    stfs f10, 0x34(r1)
    stfs f9, 0x20(r1)
    stfs f8, 0x5c(r1)
    stfs f7, 0x60(r1)
    stfs f6, 0x64(r1)
    stfs f5, 0x68(r1)
    stfs f4, 0x6c(r1)
    stfs f3, 0x70(r1)
    stfs f8, 0x50(r1)
    stfs f7, 0x54(r1)
    stb r3, -0x8000(r29)
    stfs f6, 0x58(r1)
    stfs f5, 0x74(r1)
    stfs f4, 0x78(r1)
    stfs f3, 0x7c(r1)
    ble lbl_8011F9A0
    mr r22, r20
lbl_8011F9A0:
    addi r26, r26, 0xc
    addi r31, r31, 0x1
lbl_8011F9A8:
    lwz r3, 0x28(r30)
    subi r0, r3, 0x1
    cmpw r31, r0
    blt lbl_8011F694
    lwz r21, 0x8(r21)
lbl_8011F9BC:
    lwz r25, 0x0(r21)
    cmplwi r25, 0x1
    bne lbl_8011ED04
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
    lmw r18, 0xa8(r1)
    lwz r0, 0x134(r1)
    mtlr r0
    addi r1, r1, 0x130
    blr
}

asm void fn_8011FA04() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stw r31, 0x4c(r1)
    mr r31, r4
    stw r30, 0x48(r1)
    mr r30, r3
    li r3, 0x1
    bl GXSetNumChans
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x1
    li r7, 0x0
    li r8, 0x2
    li r9, 0x2
    bl GXSetChanCtrl
    li r3, 0x2
    li r4, 0x0
    li r5, 0x0
    li r6, 0x1
    li r7, 0x0
    li r8, 0x2
    li r9, 0x2
    bl GXSetChanCtrl
    lwz r0, lbl_8027A6FC(r2)
    addi r4, r1, 0xc
    li r3, 0x4
    stw r0, 0xc(r1)
    bl GXSetChanAmbColor
    lwz r0, lbl_8027A700(r2)
    addi r4, r1, 0x8
    li r3, 0x4
    stw r0, 0x8(r1)
    bl GXSetChanMatColor
    li r3, 0x1
    li r4, 0x1
    li r5, 0x0
    bl GXSetZMode
    li r3, 0x1
    li r4, 0x4
    li r5, 0x1
    li r6, 0x0
    bl GXSetBlendMode
    lwz r3, 0x14(r31)
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    lwz r3, 0x4(r3)
    li r7, 0x0
    bl fn_800E592C
    li r3, 0x1
    bl GXSetNumTexGens
    li r3, 0x0
    li r4, 0x1
    li r5, 0x4
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x7d
    bl GXSetTexCoordGen2
    li r3, 0x1
    bl GXSetNumTevStages
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x4
    bl GXSetTevOrder
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    li r8, 0x0
    bl GXSetTevColorOp
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    li r8, 0x0
    bl GXSetTevAlphaOp
    li r3, 0x0
    li r4, 0xf
    li r5, 0x8
    li r6, 0xa
    li r7, 0xf
    bl GXSetTevColorIn
    li r3, 0x0
    li r4, 0x7
    li r5, 0x4
    li r6, 0x5
    li r7, 0x7
    bl GXSetTevAlphaIn
    li r3, 0x1
    bl GXSetZCompLoc
    li r3, 0x7
    li r4, 0x0
    li r5, 0x0
    li r6, 0x7
    li r7, 0x0
    bl GXSetAlphaCompare
    li r3, 0x1
    bl GXSetColorUpdate
    li r3, 0x0
    bl GXSetAlphaUpdate
    addi r3, r1, 0x10
    bl PSMTXIdentity
    addi r3, r1, 0x10
    li r4, 0x1e
    li r5, 0x1
    bl GXLoadTexMtxImm
    mr r3, r30
    addi r4, r1, 0x10
    bl HSD_CObjGetViewingMtx
    addi r3, r1, 0x10
    li r4, 0x0
    bl GXLoadPosMtxImm
    li r3, 0x0
    bl GXSetCurrentMtx
    li r3, 0x0
    bl GXSetCullMode
    bl fog_disable
    lwz r0, 0x54(r1)
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_8011FC04() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r4
    lwz r31, 0x2c(r3)
    bl HSD_CObjGetCurrent
    cmplwi r30, 0x2
    mr r30, r3
    bne lbl_8011FD3C
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    blt lbl_8011FD3C
    cmpwi r0, 0xf8
    blt lbl_8011FC48
    b lbl_8011FD3C
lbl_8011FC48:
    lwz r4, 0xc(r31)
    lwz r0, 0x868(r4)
    cmpwi r0, 0x0
    bgt lbl_8011FD3C
    lis r3, 0x8
    lwz r0, 0x130(r4)
    addi r3, r3, 0x2
    and. r0, r0, r3
    bne lbl_8011FD3C
    lwz r4, 0x10(r31)
    cmplwi r4, 0x0
    beq lbl_8011FC90
    lwz r0, 0x868(r4)
    cmpwi r0, 0x0
    bgt lbl_8011FD3C
    lwz r0, 0x130(r4)
    and. r0, r0, r3
    bne lbl_8011FD3C
lbl_8011FC90:
    mr r3, r30
    mr r4, r31
    bl fn_8011FA04
    lis r4, lbl_80204DCC@ha
    li r3, 0xd
    addi r4, r4, lbl_80204DCC@l
    li r5, 0x8
    bl GXSetArray
    bl GXClearVtxDesc
    li r3, 0x9
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0xb
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0xd
    li r4, 0x2
    bl GXSetVtxDesc
    li r3, 0x0
    li r4, 0x9
    li r5, 0x1
    li r6, 0x4
    li r7, 0x0
    bl GXSetVtxAttrFmt
    li r3, 0x0
    li r4, 0xb
    li r5, 0x1
    li r6, 0x5
    li r7, 0x0
    bl GXSetVtxAttrFmt
    li r3, 0x0
    li r4, 0xd
    li r5, 0x1
    li r6, 0x4
    li r7, 0x0
    bl GXSetVtxAttrFmt
    mr r3, r30
    mr r4, r31
    bl fn_8011EBDC
    li r3, 0x2
    bl GXSetCullMode
    li r3, -0x1
    bl HSD_StateInvalidate
lbl_8011FD3C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8011FD54() {
    nofralloc
    stwu r1, -0xf0(r1)
    mflr r0
    stw r0, 0xf4(r1)
    stfd f31, 0xe0(r1)
    psq_st f31, 0xe8(r1), 0, 0
    stfd f30, 0xd0(r1)
    psq_st f30, 0xd8(r1), 0, 0
    stfd f29, 0xc0(r1)
    psq_st f29, 0xc8(r1), 0, 0
    stfd f28, 0xb0(r1)
    psq_st f28, 0xb8(r1), 0, 0
    stfd f27, 0xa0(r1)
    psq_st f27, 0xa8(r1), 0, 0
    stfd f26, 0x90(r1)
    psq_st f26, 0x98(r1), 0, 0
    stmw r23, 0x6c(r1)
    mr r28, r3
    li r29, 0x0
    lwz r30, 0x44(r3)
    b lbl_80120AD8
lbl_8011FDA4:
    lwz r0, 0x2c(r31)
    cmpwi r0, 0x1
    beq lbl_801204C8
    bge lbl_8011FDC0
    cmpwi r0, 0x0
    bge lbl_8011FDCC
    b lbl_80120AD4
lbl_8011FDC0:
    cmpwi r0, 0x3
    bge lbl_80120AD4
    b lbl_801207B4
lbl_8011FDCC:
    lwz r3, 0xd4(r31)
    addi r4, r31, 0x3c
    addi r5, r1, 0x44
    addi r0, r3, 0x1
    stw r0, 0xd4(r31)
    lwz r3, 0x34(r31)
    bl PSMTXMultVec
    lwz r3, 0x38(r31)
    addi r4, r31, 0x48
    addi r5, r1, 0x38
    bl PSMTXMultVec
    lwz r0, 0x28(r31)
    cmplwi r0, 0x6
    bgt lbl_80120064
    lis r3, jumptable_80213860@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80213860@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r4, 0xd4(r31)
    lis r3, 0x4330
    lwz r0, 0xd8(r31)
    xoris r4, r4, 0x8000
    stw r3, 0x50(r1)
    xoris r0, r0, 0x8000
    lfd f1, lbl_8027A728(r2)
    stw r4, 0x54(r1)
    lfs f6, lbl_8027A708(r2)
    lfd f0, 0x50(r1)
    stw r0, 0x5c(r1)
    fsubs f8, f0, f1
    lfs f7, 0x44(r1)
    stw r3, 0x58(r1)
    lfs f5, 0x48(r1)
    lfd f0, 0x58(r1)
    lfs f4, 0x4c(r1)
    fsubs f0, f0, f1
    lfs f3, lbl_8027A718(r2)
    lfs f2, 0x38(r1)
    lfs f1, 0x3c(r1)
    fdivs f12, f8, f0
    lfs f0, 0x40(r1)
    fsubs f6, f6, f12
    fmuls f9, f12, f12
    fmuls f8, f6, f6
    fmuls f3, f3, f6
    fmuls f6, f2, f9
    fmuls f11, f7, f8
    fmuls f2, f5, f8
    fmuls f10, f4, f8
    stfs f6, 0x14(r1)
    fmuls f3, f3, f12
    stfs f11, 0x2c(r1)
    fmuls f5, f1, f9
    fmuls f4, f0, f9
    stfs f2, 0x30(r1)
    stfs f10, 0x34(r1)
    lfs f0, 0xac(r31)
    lfs f1, 0xb0(r31)
    fmuls f9, f0, f3
    lfs f0, 0xb4(r31)
    fmuls f8, f1, f3
    stfs f5, 0x18(r1)
    fmuls f7, f0, f3
    fadds f3, f11, f9
    fadds f2, f2, f8
    stfs f9, 0x20(r1)
    fadds f1, f10, f7
    fadds f0, f3, f6
    stfs f3, 0x2c(r1)
    stfs f2, 0x30(r1)
    stfs f1, 0x34(r1)
    stfs f0, 0x98(r31)
    lfs f0, 0x30(r1)
    stfs f8, 0x24(r1)
    fadds f0, f0, f5
    stfs f7, 0x28(r1)
    stfs f0, 0x9c(r31)
    lfs f0, 0x34(r1)
    stfs f4, 0x1c(r1)
    fadds f0, f0, f4
    stfs f0, 0xa0(r31)
    b lbl_80120064
    lwz r4, 0xd4(r31)
    lis r3, 0x4330
    lwz r0, 0xd8(r31)
    xoris r4, r4, 0x8000
    stw r3, 0x58(r1)
    xoris r0, r0, 0x8000
    lfd f1, lbl_8027A728(r2)
    stw r4, 0x5c(r1)
    lfs f3, lbl_8027A708(r2)
    lfd f0, 0x58(r1)
    stw r0, 0x54(r1)
    fsubs f8, f0, f1
    lfs f7, 0x44(r1)
    stw r3, 0x50(r1)
    lfs f6, 0x48(r1)
    lfd f0, 0x50(r1)
    lfs f5, 0x4c(r1)
    fsubs f0, f0, f1
    lfs f4, lbl_8027A71C(r2)
    lfs f2, 0x38(r1)
    lfs f1, 0x3c(r1)
    fdivs f28, f8, f0
    lfs f0, 0x40(r1)
    fsubs f8, f3, f28
    fmuls f10, f28, f28
    fmuls f9, f8, f8
    fmuls f3, f4, f8
    fmuls f11, f28, f10
    fmuls f8, f8, f9
    fmuls f4, f4, f9
    fmuls f27, f3, f10
    fmuls f26, f7, f8
    fmuls f13, f6, f8
    fmuls f12, f5, f8
    fmuls f7, f2, f11
    stfs f26, 0x2c(r1)
    fmuls f2, f28, f4
    stfs f13, 0x30(r1)
    fmuls f6, f1, f11
    fmuls f5, f0, f11
    stfs f12, 0x34(r1)
    lfs f1, 0xac(r31)
    lfs f0, 0xb8(r31)
    fmuls f11, f1, f2
    lfs f1, 0xb0(r31)
    fmuls f3, f0, f27
    lfs f0, 0xb4(r31)
    fmuls f10, f1, f2
    lfs f1, 0xbc(r31)
    fmuls f9, f0, f2
    lfs f0, 0xc0(r31)
    fmuls f2, f1, f27
    stfs f3, 0x14(r1)
    fmuls f8, f0, f27
    fadds f0, f26, f11
    fadds f3, f3, f7
    stfs f2, 0x18(r1)
    fadds f1, f13, f10
    fadds f4, f12, f9
    stfs f0, 0x2c(r1)
    fadds f2, f2, f6
    fadds f0, f0, f3
    stfs f1, 0x30(r1)
    fadds f1, f8, f5
    stfs f4, 0x34(r1)
    stfs f0, 0x98(r31)
    lfs f0, 0x30(r1)
    stfs f8, 0x1c(r1)
    fadds f0, f0, f2
    stfs f11, 0x20(r1)
    stfs f0, 0x9c(r31)
    lfs f0, 0x34(r1)
    stfs f10, 0x24(r1)
    fadds f0, f0, f1
    stfs f9, 0x28(r1)
    stfs f7, 0x8(r1)
    stfs f6, 0xc(r1)
    stfs f5, 0x10(r1)
    stfs f3, 0x14(r1)
    stfs f2, 0x18(r1)
    stfs f1, 0x1c(r1)
    stfs f0, 0xa0(r31)
lbl_80120064:
    lwz r3, 0x24(r28)
    subic. r9, r3, 0x1
    mulli r7, r9, 0xc
    mr r3, r9
    ble lbl_80120190
    srwi. r0, r9, 2
    mtctr r0
    beq lbl_80120154
lbl_80120084:
    subi r4, r9, 0x1
    lwz r8, 0x54(r31)
    mulli r0, r4, 0xc
    add r5, r8, r7
    subi r4, r9, 0x2
    add r6, r8, r0
    subi r7, r7, 0xc
    lfs f0, 0x0(r6)
    mulli r0, r4, 0xc
    subi r4, r9, 0x3
    stfs f0, 0x0(r5)
    lfs f0, 0x4(r6)
    stfs f0, 0x4(r5)
    lfs f0, 0x8(r6)
    stfs f0, 0x8(r5)
    lwz r8, 0x54(r31)
    add r6, r8, r0
    add r5, r8, r7
    lfs f0, 0x0(r6)
    mulli r0, r4, 0xc
    subi r4, r9, 0x4
    stfs f0, 0x0(r5)
    subi r7, r7, 0xc
    subi r9, r9, 0x4
    lfs f0, 0x4(r6)
    stfs f0, 0x4(r5)
    lfs f0, 0x8(r6)
    stfs f0, 0x8(r5)
    lwz r8, 0x54(r31)
    add r6, r8, r0
    add r5, r8, r7
    lfs f0, 0x0(r6)
    mulli r0, r4, 0xc
    subi r7, r7, 0xc
    stfs f0, 0x0(r5)
    lfs f0, 0x4(r6)
    stfs f0, 0x4(r5)
    lfs f0, 0x8(r6)
    stfs f0, 0x8(r5)
    lwz r8, 0x54(r31)
    add r6, r8, r0
    add r5, r8, r7
    lfs f0, 0x0(r6)
    subi r7, r7, 0xc
    stfs f0, 0x0(r5)
    lfs f0, 0x4(r6)
    stfs f0, 0x4(r5)
    lfs f0, 0x8(r6)
    stfs f0, 0x8(r5)
    bdnz lbl_80120084
    andi. r3, r3, 0x3
    beq lbl_80120190
lbl_80120154:
    mtctr r3
lbl_80120158:
    subi r4, r9, 0x1
    lwz r8, 0x54(r31)
    mulli r0, r4, 0xc
    subi r9, r9, 0x1
    add r5, r8, r7
    subi r7, r7, 0xc
    add r6, r8, r0
    lfs f0, 0x0(r6)
    stfs f0, 0x0(r5)
    lfs f0, 0x4(r6)
    stfs f0, 0x4(r5)
    lfs f0, 0x8(r6)
    stfs f0, 0x8(r5)
    bdnz lbl_80120158
lbl_80120190:
    lwz r3, 0x54(r31)
    lfs f0, 0x98(r31)
    stfs f0, 0x0(r3)
    lfs f0, 0x9c(r31)
    stfs f0, 0x4(r3)
    lfs f0, 0xa0(r31)
    stfs f0, 0x8(r3)
    lwz r3, 0x24(r28)
    cmpwi r3, 0x4
    bge lbl_801201C4
    li r0, 0x0
    li r3, 0x1
    b lbl_801201D4
lbl_801201C4:
    srawi r0, r3, 2
    subi r3, r3, 0x1
    addze r0, r0
    subf r3, r0, r3
lbl_801201D4:
    lwz r5, 0x28(r28)
    lis r4, 0x4330
    li r10, 0x0
    stw r4, 0x58(r1)
    subi r4, r5, 0x1
    lfd f3, lbl_8027A728(r2)
    xoris r4, r4, 0x8000
    lfs f1, lbl_8027A708(r2)
    stw r4, 0x5c(r1)
    mulli r8, r3, 0xc
    lfs f4, lbl_8027A704(r2)
    mr r7, r10
    lfd f2, 0x58(r1)
    mulli r9, r0, 0xc
    lfs f0, lbl_8027A71C(r2)
    fsubs f2, f2, f3
    fdivs f5, f1, f2
    b lbl_80120340
lbl_8012021C:
    fsubs f6, f1, f4
    lfs f9, 0x44(r1)
    fmuls f12, f4, f4
    lfs f8, 0x48(r1)
    lfs f7, 0x4c(r1)
    addi r10, r10, 0x1
    fmuls f11, f6, f6
    fmuls f2, f0, f6
    fmuls f3, f4, f12
    fmuls f10, f6, f11
    fmuls f6, f0, f11
    fmuls f2, f2, f12
    fmuls f31, f8, f10
    fmuls f9, f9, f10
    fmuls f30, f7, f10
    stfs f31, 0x30(r1)
    fmuls f8, f4, f6
    fadds f4, f4, f5
    stfs f9, 0x2c(r1)
    stfs f30, 0x34(r1)
    lwz r4, 0x54(r31)
    add r5, r4, r8
    add r6, r4, r9
    lfs f6, 0x0(r5)
    lfs f7, 0x4(r5)
    fmuls f29, f6, f8
    lfs f6, 0x8(r5)
    fmuls f28, f7, f8
    lfs f7, 0x0(r6)
    fmuls f27, f6, f8
    lfs f6, 0x0(r4)
    fmuls f8, f7, f2
    lfs f7, 0x4(r6)
    fmuls f12, f6, f3
    lfs f6, 0x4(r4)
    fmuls f26, f7, f2
    lfs f13, 0x8(r6)
    fmuls f11, f6, f3
    lfs f10, 0x8(r4)
    fadds f9, f9, f29
    stfs f8, 0x14(r1)
    fadds f7, f8, f12
    fmuls f13, f13, f2
    fadds f8, f31, f28
    stfs f9, 0x2c(r1)
    fadds f6, f30, f27
    fadds f2, f9, f7
    stfs f26, 0x18(r1)
    fmuls f10, f10, f3
    stfs f6, 0x34(r1)
    fadds f6, f26, f11
    stfs f8, 0x30(r1)
    fadds f3, f13, f10
    lwz r4, 0x58(r31)
    stfs f13, 0x1c(r1)
    add r4, r4, r7
    addi r7, r7, 0xc
    stfs f2, 0x0(r4)
    lfs f2, 0x30(r1)
    stfs f29, 0x20(r1)
    fadds f2, f2, f6
    stfs f28, 0x24(r1)
    stfs f2, 0x4(r4)
    lfs f2, 0x34(r1)
    stfs f27, 0x28(r1)
    fadds f2, f2, f3
    stfs f12, 0x8(r1)
    stfs f11, 0xc(r1)
    stfs f10, 0x10(r1)
    stfs f7, 0x14(r1)
    stfs f6, 0x18(r1)
    stfs f3, 0x1c(r1)
    stfs f2, 0x8(r4)
lbl_80120340:
    lwz r4, 0x28(r28)
    subi r4, r4, 0x1
    cmpw r10, r4
    blt lbl_8012021C
    mulli r4, r4, 0xc
    lwz r5, 0x58(r31)
    lfs f0, 0x98(r31)
    add r4, r5, r4
    stfs f0, 0x0(r4)
    lfs f0, 0x9c(r31)
    stfs f0, 0x4(r4)
    lfs f0, 0xa0(r31)
    stfs f0, 0x8(r4)
    lwz r5, 0xd4(r31)
    lwz r4, 0xd8(r31)
    cmpw r5, r4
    blt lbl_801204C0
    srwi r5, r0, 31
    lis r4, 0x4330
    add r0, r5, r0
    li r6, 0x0
    srawi r0, r0, 1
    lwz r5, 0x54(r31)
    subf r3, r0, r3
    stw r4, 0x58(r1)
    mulli r0, r3, 0xc
    lfd f1, lbl_8027A728(r2)
    lfs f2, lbl_8027A708(r2)
    mr r4, r6
    lfs f6, 0x38(r1)
    add r3, r5, r0
    lfs f3, 0x0(r3)
    lfs f0, 0x44(r1)
    stfs f3, 0x2c(r1)
    lfs f7, 0x3c(r1)
    fsubs f3, f0, f6
    lfs f4, 0x4(r3)
    lfs f0, 0x48(r1)
    stfs f4, 0x30(r1)
    lfs f5, lbl_8027A720(r2)
    fsubs f0, f0, f7
    lfs f4, 0x8(r3)
    fmadds f3, f5, f3, f6
    lfs f6, 0x40(r1)
    stfs f4, 0x34(r1)
    fmadds f4, f5, f0, f7
    lfs f0, 0x4c(r1)
    lwz r3, 0x24(r28)
    fsubs f0, f0, f6
    stfs f3, 0x20(r1)
    subi r0, r3, 0x1
    frsp f7, f3
    xoris r0, r0, 0x8000
    frsp f8, f4
    stw r0, 0x5c(r1)
    fmadds f3, f5, f0, f6
    lfs f6, lbl_8027A704(r2)
    lfd f0, 0x58(r1)
    frsp f5, f3
    stfs f4, 0x24(r1)
    fsubs f0, f0, f1
    stfs f3, 0x28(r1)
    fdivs f1, f2, f0
    b lbl_80120484
lbl_80120440:
    lfs f0, 0x2c(r1)
    addi r6, r6, 0x1
    lwz r0, 0x54(r31)
    fsubs f0, f0, f7
    add r3, r0, r4
    addi r4, r4, 0xc
    fmadds f0, f6, f0, f7
    stfs f0, 0x0(r3)
    lfs f0, 0x30(r1)
    fsubs f0, f0, f8
    fmadds f0, f6, f0, f8
    stfs f0, 0x4(r3)
    lfs f0, 0x34(r1)
    fsubs f0, f0, f5
    fmadds f0, f6, f0, f5
    fadds f6, f6, f1
    stfs f0, 0x8(r3)
lbl_80120484:
    lwz r3, 0x24(r28)
    subi r0, r3, 0x1
    cmpw r6, r0
    blt lbl_80120440
    mulli r3, r0, 0xc
    lwz r4, 0x54(r31)
    lfs f0, 0x2c(r1)
    li r0, 0x1
    add r3, r4, r3
    stfs f0, 0x0(r3)
    lfs f0, 0x30(r1)
    stfs f0, 0x4(r3)
    lfs f0, 0x34(r1)
    stfs f0, 0x8(r3)
    stw r0, 0x2c(r31)
lbl_801204C0:
    addi r29, r29, 0x1
    b lbl_80120AD4
lbl_801204C8:
    lwz r3, 0x24(r28)
    subic. r9, r3, 0x1
    mulli r7, r9, 0xc
    mr r3, r9
    ble lbl_801205F4
    srwi. r0, r9, 2
    mtctr r0
    beq lbl_801205B8
lbl_801204E8:
    subi r4, r9, 0x1
    lwz r8, 0x54(r31)
    mulli r0, r4, 0xc
    add r5, r8, r7
    subi r4, r9, 0x2
    add r6, r8, r0
    subi r7, r7, 0xc
    lfs f0, 0x0(r6)
    mulli r0, r4, 0xc
    subi r4, r9, 0x3
    stfs f0, 0x0(r5)
    lfs f0, 0x4(r6)
    stfs f0, 0x4(r5)
    lfs f0, 0x8(r6)
    stfs f0, 0x8(r5)
    lwz r8, 0x54(r31)
    add r6, r8, r0
    add r5, r8, r7
    lfs f0, 0x0(r6)
    mulli r0, r4, 0xc
    subi r4, r9, 0x4
    stfs f0, 0x0(r5)
    subi r7, r7, 0xc
    subi r9, r9, 0x4
    lfs f0, 0x4(r6)
    stfs f0, 0x4(r5)
    lfs f0, 0x8(r6)
    stfs f0, 0x8(r5)
    lwz r8, 0x54(r31)
    add r6, r8, r0
    add r5, r8, r7
    lfs f0, 0x0(r6)
    mulli r0, r4, 0xc
    subi r7, r7, 0xc
    stfs f0, 0x0(r5)
    lfs f0, 0x4(r6)
    stfs f0, 0x4(r5)
    lfs f0, 0x8(r6)
    stfs f0, 0x8(r5)
    lwz r8, 0x54(r31)
    add r6, r8, r0
    add r5, r8, r7
    lfs f0, 0x0(r6)
    subi r7, r7, 0xc
    stfs f0, 0x0(r5)
    lfs f0, 0x4(r6)
    stfs f0, 0x4(r5)
    lfs f0, 0x8(r6)
    stfs f0, 0x8(r5)
    bdnz lbl_801204E8
    andi. r3, r3, 0x3
    beq lbl_801205F4
lbl_801205B8:
    mtctr r3
lbl_801205BC:
    subi r4, r9, 0x1
    lwz r8, 0x54(r31)
    mulli r0, r4, 0xc
    subi r9, r9, 0x1
    add r5, r8, r7
    subi r7, r7, 0xc
    add r6, r8, r0
    lfs f0, 0x0(r6)
    stfs f0, 0x0(r5)
    lfs f0, 0x4(r6)
    stfs f0, 0x4(r5)
    lfs f0, 0x8(r6)
    stfs f0, 0x8(r5)
    bdnz lbl_801205BC
lbl_801205F4:
    lwz r3, 0x34(r31)
    addi r4, r31, 0x3c
    addi r5, r1, 0x44
    bl PSMTXMultVec
    lwz r3, 0x38(r31)
    addi r4, r31, 0x48
    addi r5, r1, 0x38
    bl PSMTXMultVec
    lfs f1, 0x38(r1)
    lis r0, 0x4330
    lfs f0, 0x44(r1)
    li r6, 0x0
    lfs f4, lbl_8027A720(r2)
    mr r5, r6
    fsubs f0, f0, f1
    lwz r3, 0x54(r31)
    stw r0, 0x58(r1)
    lfd f3, lbl_8027A728(r2)
    fmadds f2, f4, f0, f1
    lfs f0, lbl_8027A708(r2)
    lfs f1, lbl_8027A704(r2)
    lfs f12, lbl_8027A718(r2)
    stfs f2, 0x0(r3)
    lfs f5, 0x3c(r1)
    lfs f2, 0x48(r1)
    fsubs f2, f2, f5
    fmadds f2, f4, f2, f5
    stfs f2, 0x4(r3)
    lfs f5, 0x40(r1)
    lfs f2, 0x4c(r1)
    fsubs f2, f2, f5
    fmadds f2, f4, f2, f5
    stfs f2, 0x8(r3)
    lwz r3, 0x28(r28)
    subi r0, r3, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x5c(r1)
    lfd f2, 0x58(r1)
    fsubs f2, f2, f3
    fdivs f2, f0, f2
    b lbl_80120778
lbl_80120698:
    fsubs f4, f0, f1
    lfs f8, 0x44(r1)
    lfs f7, 0x48(r1)
    fmuls f11, f1, f1
    lfs f3, 0x38(r1)
    addi r6, r6, 0x1
    fmuls f10, f4, f4
    lfs f6, 0x4c(r1)
    fmuls f9, f3, f11
    lfs f3, 0x40(r1)
    fmuls f5, f12, f4
    lfs f4, 0x3c(r1)
    fmuls f27, f8, f10
    stfs f9, 0x14(r1)
    fmuls f26, f7, f10
    fmuls f13, f6, f10
    stfs f27, 0x2c(r1)
    fmuls f6, f5, f1
    fmuls f7, f3, f11
    stfs f26, 0x30(r1)
    fmuls f8, f4, f11
    fadds f1, f1, f2
    stfs f13, 0x34(r1)
    lwz r3, 0x24(r28)
    lwz r4, 0x54(r31)
    subi r0, r3, 0x1
    stfs f8, 0x18(r1)
    mulli r0, r0, 0xc
    stfs f7, 0x1c(r1)
    add r3, r4, r0
    lfs f3, 0x0(r3)
    lfs f4, 0x4(r3)
    fmuls f5, f3, f6
    lfs f3, 0x8(r3)
    fmuls f11, f4, f6
    fmuls f10, f3, f6
    fadds f6, f27, f5
    stfs f5, 0x20(r1)
    fadds f5, f26, f11
    fadds f4, f13, f10
    stfs f11, 0x24(r1)
    fadds f3, f6, f9
    stfs f6, 0x2c(r1)
    stfs f5, 0x30(r1)
    stfs f4, 0x34(r1)
    lwz r0, 0x58(r31)
    stfs f10, 0x28(r1)
    add r3, r0, r5
    addi r5, r5, 0xc
    stfs f3, 0x0(r3)
    lfs f3, 0x30(r1)
    fadds f3, f3, f8
    stfs f3, 0x4(r3)
    lfs f3, 0x34(r1)
    fadds f3, f3, f7
    stfs f3, 0x8(r3)
lbl_80120778:
    lwz r3, 0x28(r28)
    subi r0, r3, 0x1
    cmpw r6, r0
    blt lbl_80120698
    mulli r0, r0, 0xc
    lwz r3, 0x58(r31)
    lfs f0, 0x38(r1)
    addi r29, r29, 0x1
    add r3, r3, r0
    stfs f0, 0x0(r3)
    lfs f0, 0x3c(r1)
    stfs f0, 0x4(r3)
    lfs f0, 0x40(r1)
    stfs f0, 0x8(r3)
    b lbl_80120AD4
lbl_801207B4:
    lwz r3, 0x34(r31)
    addi r4, r31, 0x3c
    addi r5, r31, 0x5c
    bl PSMTXMultVec
    lis r3, lbl_80204DC0@ha
    lfs f31, lbl_8027A704(r2)
    addi r27, r3, lbl_80204DC0@l
    mr r25, r31
    mr r24, r31
    addi r26, r31, 0xc
    li r23, 0x1
lbl_801207E0:
    lfs f1, 0x60(r26)
    li r3, 0x0
    lfs f0, 0x0(r27)
    fsubs f0, f1, f0
    stfs f0, 0x60(r26)
    bl fn_80062090
    lfs f0, 0x60(r26)
    fcmpo cr0, f0, f1
    bge lbl_80120810
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0x60(r26)
lbl_80120810:
    lfs f1, 0x5c(r25)
    addi r3, r1, 0x2c
    lfs f0, 0x5c(r26)
    fsubs f0, f1, f0
    stfs f0, 0x2c(r1)
    lfs f1, 0x60(r25)
    lfs f0, 0x60(r26)
    fsubs f0, f1, f0
    stfs f0, 0x30(r1)
    lfs f1, 0x64(r25)
    lfs f0, 0x64(r26)
    fsubs f0, f1, f0
    stfs f0, 0x34(r1)
    bl PSVECMag
    lfs f0, 0x8c(r24)
    fsubs f30, f1, f0
    fcmpo cr0, f30, f31
    ble lbl_80120928
    addi r3, r1, 0x2c
    bl PSVECMag
    lfs f0, lbl_8027A704(r2)
    fcmpu cr0, f0, f1
    beq lbl_8012089C
    lfs f0, lbl_8027A708(r2)
    lfs f2, 0x2c(r1)
    fdivs f3, f0, f1
    lfs f1, 0x30(r1)
    lfs f0, 0x34(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    b lbl_801208E0
lbl_8012089C:
    lfs f1, 0x2c(r1)
    addi r3, r1, 0x2c
    lfs f0, lbl_8027A70C(r2)
    fadds f0, f1, f0
    stfs f0, 0x2c(r1)
    bl PSVECMag
    lfs f0, lbl_8027A708(r2)
    lfs f2, 0x2c(r1)
    fdivs f3, f0, f1
    lfs f1, 0x30(r1)
    lfs f0, 0x34(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
lbl_801208E0:
    lfs f0, 0x20(r1)
    lfs f1, 0x24(r1)
    fmuls f3, f0, f30
    lfs f0, 0x5c(r26)
    fmuls f2, f1, f30
    lfs f1, 0x28(r1)
    fadds f0, f0, f3
    stfs f3, 0x14(r1)
    fmuls f1, f1, f30
    stfs f2, 0x18(r1)
    stfs f0, 0x5c(r26)
    lfs f0, 0x60(r26)
    stfs f1, 0x1c(r1)
    fadds f0, f0, f2
    stfs f0, 0x60(r26)
    lfs f0, 0x64(r26)
    fadds f0, f0, f1
    stfs f0, 0x64(r26)
lbl_80120928:
    addi r23, r23, 0x1
    addi r27, r27, 0x4
    cmpwi r23, 0x4
    addi r25, r25, 0xc
    addi r24, r24, 0x4
    addi r26, r26, 0xc
    blt lbl_801207E0
    lwz r3, 0x28(r28)
    lis r0, 0x4330
    li r5, 0x0
    stw r0, 0x58(r1)
    subi r0, r3, 0x1
    lfd f3, lbl_8027A728(r2)
    xoris r0, r0, 0x8000
    lfs f1, lbl_8027A708(r2)
    stw r0, 0x5c(r1)
    mr r4, r5
    lfs f4, lbl_8027A704(r2)
    lfd f2, 0x58(r1)
    lfs f0, lbl_8027A71C(r2)
    fsubs f2, f2, f3
    fdivs f5, f1, f2
    b lbl_80120A9C
lbl_80120984:
    fsubs f6, f1, f4
    lfs f7, 0x5c(r31)
    fmuls f10, f4, f4
    addi r5, r5, 0x1
    fmuls f9, f6, f6
    fmuls f2, f0, f6
    fmuls f3, f4, f10
    fmuls f8, f6, f9
    fmuls f6, f0, f9
    fmuls f2, f2, f10
    fmuls f9, f7, f8
    fmuls f10, f4, f6
    fadds f4, f4, f5
    stfs f9, 0x2c(r1)
    lfs f6, 0x60(r31)
    fmuls f26, f6, f8
    stfs f26, 0x30(r1)
    lfs f6, 0x64(r31)
    fmuls f27, f6, f8
    stfs f27, 0x34(r1)
    lfs f6, 0x68(r31)
    lfs f7, 0x6c(r31)
    fmuls f28, f6, f10
    lfs f6, 0x70(r31)
    fmuls f29, f7, f10
    lfs f7, 0x74(r31)
    fmuls f31, f6, f10
    lfs f6, 0x80(r31)
    fmuls f8, f7, f2
    lfs f30, 0x78(r31)
    fmuls f12, f6, f3
    lfs f13, 0x7c(r31)
    lfs f11, 0x84(r31)
    fadds f9, f9, f28
    lfs f10, 0x88(r31)
    fadds f6, f26, f29
    fadds f7, f27, f31
    stfs f8, 0x14(r1)
    fadds f8, f8, f12
    stfs f6, 0x30(r1)
    fmuls f30, f30, f2
    fmuls f11, f11, f3
    stfs f7, 0x34(r1)
    fadds f6, f9, f8
    fmuls f13, f13, f2
    stfs f9, 0x2c(r1)
    fadds f7, f30, f11
    fmuls f9, f10, f3
    lwz r0, 0x58(r31)
    stfs f30, 0x18(r1)
    add r3, r0, r4
    fadds f3, f13, f9
    stfs f6, 0x0(r3)
    addi r4, r4, 0xc
    lfs f2, 0x30(r1)
    stfs f13, 0x1c(r1)
    fadds f2, f2, f7
    stfs f28, 0x20(r1)
    stfs f2, 0x4(r3)
    lfs f2, 0x34(r1)
    stfs f29, 0x24(r1)
    fadds f2, f2, f3
    stfs f31, 0x28(r1)
    stfs f12, 0x8(r1)
    stfs f11, 0xc(r1)
    stfs f9, 0x10(r1)
    stfs f8, 0x14(r1)
    stfs f7, 0x18(r1)
    stfs f3, 0x1c(r1)
    stfs f2, 0x8(r3)
lbl_80120A9C:
    lwz r3, 0x28(r28)
    subi r0, r3, 0x1
    cmpw r5, r0
    blt lbl_80120984
    mulli r0, r0, 0xc
    lwz r3, 0x58(r31)
    lfs f0, 0x80(r31)
    addi r29, r29, 0x1
    add r3, r3, r0
    stfs f0, 0x0(r3)
    lfs f0, 0x84(r31)
    stfs f0, 0x4(r3)
    lfs f0, 0x88(r31)
    stfs f0, 0x8(r3)
lbl_80120AD4:
    lwz r30, 0x8(r30)
lbl_80120AD8:
    lwz r31, 0x0(r30)
    cmplwi r31, 0x1
    bne lbl_8011FDA4
    mr r3, r29
    psq_l f31, 0xe8(r1), 0, 0
    lfd f31, 0xe0(r1)
    psq_l f30, 0xd8(r1), 0, 0
    lfd f30, 0xd0(r1)
    psq_l f29, 0xc8(r1), 0, 0
    lfd f29, 0xc0(r1)
    psq_l f28, 0xb8(r1), 0, 0
    lfd f28, 0xb0(r1)
    psq_l f27, 0xa8(r1), 0, 0
    lfd f27, 0xa0(r1)
    psq_l f26, 0x98(r1), 0, 0
    lfd f26, 0x90(r1)
    lmw r23, 0x6c(r1)
    lwz r0, 0xf4(r1)
    mtlr r0
    addi r1, r1, 0xf0
    blr
}

asm void fn_80120B2C() {
    nofralloc
    lwz r5, 0x44(r3)
    b lbl_80120B50
lbl_80120B34:
    lwz r0, 0x0(r4)
    stw r0, 0x134(r3)
    stw r0, 0x130(r3)
    lwz r0, 0x24(r3)
    ori r0, r0, 0x2
    stw r0, 0x24(r3)
    lwz r5, 0x8(r5)
lbl_80120B50:
    lwz r3, 0x0(r5)
    cmplwi r3, 0x1
    bne lbl_80120B34
    blr
}

asm void fn_80120B60() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    cmpwi r4, 0x1
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    mr r31, r3
    stw r30, 0x38(r1)
    stw r29, 0x34(r1)
    beq lbl_80120E70
    bge lbl_80121104
    cmpwi r4, 0x0
    bge lbl_80120B94
    b lbl_80121104
lbl_80120B94:
    lwz r29, 0x44(r31)
    b lbl_80120E60
lbl_80120B9C:
    lwz r0, 0x2c(r30)
    cmpwi r0, 0x1
    bne lbl_80120E5C
    lwz r3, 0x38(r30)
    addi r4, r30, 0x3c
    lwz r0, 0x34(r30)
    addi r5, r30, 0x5c
    stw r0, 0x38(r30)
    stw r3, 0x34(r30)
    lfs f3, 0x48(r30)
    lfs f2, 0x4c(r30)
    lfs f1, 0x50(r30)
    lfs f0, 0x3c(r30)
    stfs f3, 0x8(r1)
    stfs f0, 0x48(r30)
    lfs f0, 0x40(r30)
    stfs f2, 0xc(r1)
    stfs f0, 0x4c(r30)
    lfs f0, 0x44(r30)
    stfs f1, 0x10(r1)
    stfs f0, 0x50(r30)
    stfs f3, 0x3c(r30)
    stfs f2, 0x40(r30)
    stfs f1, 0x44(r30)
    lwz r3, 0x34(r30)
    bl PSMTXMultVec
    lwz r3, 0x38(r30)
    addi r4, r30, 0x48
    addi r5, r30, 0x80
    bl PSMTXMultVec
    lwz r4, 0x24(r31)
    addi r3, r1, 0x14
    lwz r5, 0x54(r30)
    subi r0, r4, 0x1
    lfs f4, lbl_8027A720(r2)
    mulli r0, r0, 0xc
    add r4, r5, r0
    lfs f0, 0x0(r4)
    stfs f0, 0x74(r30)
    lfs f0, 0x4(r4)
    stfs f0, 0x78(r30)
    lfs f0, 0x8(r4)
    stfs f0, 0x7c(r30)
    lfs f2, 0x74(r30)
    lfs f1, 0x5c(r30)
    fsubs f0, f1, f2
    fmadds f0, f4, f0, f2
    stfs f0, 0x20(r1)
    fsubs f1, f1, f0
    lfs f3, 0x78(r30)
    lfs f2, 0x60(r30)
    fsubs f0, f2, f3
    fmadds f0, f4, f0, f3
    stfs f0, 0x24(r1)
    fsubs f0, f2, f0
    lfs f5, 0x7c(r30)
    lfs f3, 0x64(r30)
    fsubs f2, f3, f5
    stfs f1, 0x14(r1)
    stfs f0, 0x18(r1)
    fmadds f1, f4, f2, f5
    fsubs f0, f3, f1
    stfs f1, 0x28(r1)
    stfs f0, 0x1c(r1)
    bl PSVECMag
    lfd f0, lbl_8027A730(r2)
    fcmpo cr0, f1, f0
    ble lbl_80120DC0
    lfs f1, 0x74(r30)
    addi r3, r1, 0x20
    lfs f0, 0x5c(r30)
    fsubs f0, f1, f0
    stfs f0, 0x20(r1)
    lfs f1, 0x78(r30)
    lfs f0, 0x60(r30)
    fsubs f0, f1, f0
    stfs f0, 0x24(r1)
    lfs f1, 0x7c(r30)
    lfs f0, 0x64(r30)
    fsubs f0, f1, f0
    stfs f0, 0x28(r1)
    bl PSVECMag
    lfs f0, lbl_8027A704(r2)
    fcmpu cr0, f0, f1
    beq lbl_80120D20
    lfs f0, lbl_8027A708(r2)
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
    b lbl_80120D64
lbl_80120D20:
    lfs f1, 0x20(r1)
    addi r3, r1, 0x20
    lfs f0, lbl_8027A70C(r2)
    fadds f0, f1, f0
    stfs f0, 0x20(r1)
    bl PSVECMag
    lfs f0, lbl_8027A708(r2)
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
lbl_80120D64:
    lfs f2, 0x20(r1)
    lfs f3, lbl_8027A738(r2)
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    lfs f0, 0x5c(r30)
    fadds f0, f0, f2
    stfs f0, 0x68(r30)
    lfs f1, 0x60(r30)
    lfs f0, 0x18(r1)
    fadds f0, f1, f0
    stfs f0, 0x6c(r30)
    lfs f1, 0x64(r30)
    lfs f0, 0x1c(r1)
    fadds f0, f1, f0
    stfs f0, 0x70(r30)
    stfs f3, 0x8c(r30)
    b lbl_80120DDC
lbl_80120DC0:
    lfs f0, 0x20(r1)
    stfs f0, 0x68(r30)
    lfs f0, 0x24(r1)
    stfs f0, 0x6c(r30)
    lfs f0, 0x28(r1)
    stfs f0, 0x70(r30)
    stfs f1, 0x8c(r30)
lbl_80120DDC:
    lfs f1, 0x68(r30)
    addi r3, r1, 0x20
    lfs f0, 0x74(r30)
    fsubs f0, f1, f0
    stfs f0, 0x20(r1)
    lfs f1, 0x6c(r30)
    lfs f0, 0x78(r30)
    fsubs f0, f1, f0
    stfs f0, 0x24(r1)
    lfs f1, 0x70(r30)
    lfs f0, 0x7c(r30)
    fsubs f0, f1, f0
    stfs f0, 0x28(r1)
    bl PSVECMag
    stfs f1, 0x90(r30)
    addi r3, r1, 0x20
    lfs f1, 0x74(r30)
    lfs f0, 0x80(r30)
    fsubs f0, f1, f0
    stfs f0, 0x20(r1)
    lfs f1, 0x78(r30)
    lfs f0, 0x84(r30)
    fsubs f0, f1, f0
    stfs f0, 0x24(r1)
    lfs f1, 0x7c(r30)
    lfs f0, 0x88(r30)
    fsubs f0, f1, f0
    stfs f0, 0x28(r1)
    bl PSVECMag
    stfs f1, 0x94(r30)
    li r0, 0x2
    stw r0, 0x2c(r30)
lbl_80120E5C:
    lwz r29, 0x8(r29)
lbl_80120E60:
    lwz r30, 0x0(r29)
    cmplwi r30, 0x1
    bne lbl_80120B9C
    b lbl_80121104
lbl_80120E70:
    lwz r29, 0x44(r31)
    b lbl_801210F0
lbl_80120E78:
    lwz r0, 0x2c(r30)
    cmpwi r0, 0x1
    bne lbl_801210EC
    lwz r3, 0x34(r30)
    addi r4, r30, 0x3c
    addi r5, r30, 0x5c
    bl PSMTXMultVec
    lwz r3, 0x38(r30)
    addi r4, r30, 0x48
    addi r5, r30, 0x80
    bl PSMTXMultVec
    lwz r4, 0x24(r31)
    addi r3, r1, 0x14
    lwz r5, 0x54(r30)
    subi r0, r4, 0x1
    lfs f4, lbl_8027A720(r2)
    mulli r0, r0, 0xc
    add r4, r5, r0
    lfs f0, 0x0(r4)
    stfs f0, 0x74(r30)
    lfs f0, 0x4(r4)
    stfs f0, 0x78(r30)
    lfs f0, 0x8(r4)
    stfs f0, 0x7c(r30)
    lfs f2, 0x74(r30)
    lfs f1, 0x5c(r30)
    fsubs f0, f1, f2
    fmadds f0, f4, f0, f2
    stfs f0, 0x20(r1)
    fsubs f1, f1, f0
    lfs f3, 0x78(r30)
    lfs f2, 0x60(r30)
    fsubs f0, f2, f3
    fmadds f0, f4, f0, f3
    stfs f0, 0x24(r1)
    fsubs f0, f2, f0
    lfs f5, 0x7c(r30)
    lfs f3, 0x64(r30)
    fsubs f2, f3, f5
    stfs f1, 0x14(r1)
    stfs f0, 0x18(r1)
    fmadds f1, f4, f2, f5
    fsubs f0, f3, f1
    stfs f1, 0x28(r1)
    stfs f0, 0x1c(r1)
    bl PSVECMag
    lfd f0, lbl_8027A730(r2)
    fcmpo cr0, f1, f0
    ble lbl_80121050
    lfs f1, 0x74(r30)
    addi r3, r1, 0x20
    lfs f0, 0x5c(r30)
    fsubs f0, f1, f0
    stfs f0, 0x20(r1)
    lfs f1, 0x78(r30)
    lfs f0, 0x60(r30)
    fsubs f0, f1, f0
    stfs f0, 0x24(r1)
    lfs f1, 0x7c(r30)
    lfs f0, 0x64(r30)
    fsubs f0, f1, f0
    stfs f0, 0x28(r1)
    bl PSVECMag
    lfs f0, lbl_8027A704(r2)
    fcmpu cr0, f0, f1
    beq lbl_80120FB0
    lfs f0, lbl_8027A708(r2)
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
    b lbl_80120FF4
lbl_80120FB0:
    lfs f1, 0x20(r1)
    addi r3, r1, 0x20
    lfs f0, lbl_8027A70C(r2)
    fadds f0, f1, f0
    stfs f0, 0x20(r1)
    bl PSVECMag
    lfs f0, lbl_8027A708(r2)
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
lbl_80120FF4:
    lfs f2, 0x20(r1)
    lfs f3, lbl_8027A738(r2)
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    lfs f0, 0x5c(r30)
    fadds f0, f0, f2
    stfs f0, 0x68(r30)
    lfs f1, 0x60(r30)
    lfs f0, 0x18(r1)
    fadds f0, f1, f0
    stfs f0, 0x6c(r30)
    lfs f1, 0x64(r30)
    lfs f0, 0x1c(r1)
    fadds f0, f1, f0
    stfs f0, 0x70(r30)
    stfs f3, 0x8c(r30)
    b lbl_8012106C
lbl_80121050:
    lfs f0, 0x20(r1)
    stfs f0, 0x68(r30)
    lfs f0, 0x24(r1)
    stfs f0, 0x6c(r30)
    lfs f0, 0x28(r1)
    stfs f0, 0x70(r30)
    stfs f1, 0x8c(r30)
lbl_8012106C:
    lfs f1, 0x68(r30)
    addi r3, r1, 0x20
    lfs f0, 0x74(r30)
    fsubs f0, f1, f0
    stfs f0, 0x20(r1)
    lfs f1, 0x6c(r30)
    lfs f0, 0x78(r30)
    fsubs f0, f1, f0
    stfs f0, 0x24(r1)
    lfs f1, 0x70(r30)
    lfs f0, 0x7c(r30)
    fsubs f0, f1, f0
    stfs f0, 0x28(r1)
    bl PSVECMag
    stfs f1, 0x90(r30)
    addi r3, r1, 0x20
    lfs f1, 0x74(r30)
    lfs f0, 0x80(r30)
    fsubs f0, f1, f0
    stfs f0, 0x20(r1)
    lfs f1, 0x78(r30)
    lfs f0, 0x84(r30)
    fsubs f0, f1, f0
    stfs f0, 0x24(r1)
    lfs f1, 0x7c(r30)
    lfs f0, 0x88(r30)
    fsubs f0, f1, f0
    stfs f0, 0x28(r1)
    bl PSVECMag
    stfs f1, 0x94(r30)
    li r0, 0x2
    stw r0, 0x2c(r30)
lbl_801210EC:
    lwz r29, 0x8(r29)
lbl_801210F0:
    lwz r30, 0x0(r29)
    cmplwi r30, 0x1
    bne lbl_80120E78
    li r0, 0x0
    stw r0, 0x10(r31)
lbl_80121104:
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    lwz r29, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_80121120() {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    stmw r23, 0x4c(r1)
    mr r23, r3
    mr r24, r4
    lwz r28, 0xc(r3)
    li r3, 0x0
    bl fn_8001D71C
    lwz r5, 0x28(r3)
    lwz r4, 0x24(r3)
    addi r3, r1, 0x14
    lfs f0, 0xc(r5)
    lfs f1, 0xc(r4)
    fsubs f0, f1, f0
    stfs f0, 0x14(r1)
    lfs f1, 0x10(r4)
    lfs f0, 0x10(r5)
    fsubs f0, f1, f0
    stfs f0, 0x18(r1)
    lfs f1, 0x14(r4)
    lfs f0, 0x14(r5)
    fsubs f0, f1, f0
    stfs f0, 0x1c(r1)
    bl PSVECMag
    lfs f0, lbl_8027A704(r2)
    fcmpu cr0, f0, f1
    beq lbl_801211C0
    lfs f0, lbl_8027A708(r2)
    lfs f2, 0x14(r1)
    fdivs f3, f0, f1
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    b lbl_80121204
lbl_801211C0:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_8027A70C(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_8027A708(r2)
    lfs f2, 0x14(r1)
    fdivs f3, f0, f1
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
lbl_80121204:
    lwz r0, 0x878(r28)
    cmpwi r0, 0x0
    beq lbl_80121248
    lwz r3, 0x114(r28)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_8012127C
    lfs f2, 0x20(r1)
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fneg f2, f2
    fneg f1, f1
    fneg f0, f0
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    b lbl_8012127C
lbl_80121248:
    lwz r3, 0x114(r28)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8012127C
    lfs f2, 0x20(r1)
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fneg f2, f2
    fneg f1, f1
    fneg f0, f0
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
lbl_8012127C:
    lwz r29, 0x50(r23)
    mr r31, r24
    li r25, 0x0
    b lbl_80121C14
lbl_8012128C:
    lwz r0, 0x4(r31)
    cmpwi r0, 0x4
    bge lbl_801212AC
    cmpwi r0, 0x2
    bge lbl_801212FC
    cmpwi r0, 0x0
    bge lbl_801212DC
    b lbl_80121BFC
lbl_801212AC:
    cmpwi r0, 0x6
    beq lbl_8012131C
    bge lbl_80121BFC
    mr r3, r28
    bl fn_8004F570
    cmplwi r3, 0x0
    stw r3, 0x10(r23)
    beq lbl_80121BFC
    lwz r3, 0x10(r23)
    lwz r27, 0x110(r3)
    lwz r26, 0x114(r3)
    b lbl_80121374
lbl_801212DC:
    lwz r0, 0x40(r28)
    cmplwi r0, 0x0
    stw r0, 0x10(r23)
    beq lbl_80121BFC
    lwz r3, 0x10(r23)
    lwz r27, 0x110(r3)
    lwz r26, 0x114(r3)
    b lbl_80121374
lbl_801212FC:
    lwz r0, 0x954(r28)
    cmplwi r0, 0x0
    stw r0, 0x10(r23)
    beq lbl_80121BFC
    lwz r3, 0x10(r23)
    lwz r27, 0x110(r3)
    lwz r26, 0x114(r3)
    b lbl_80121374
lbl_8012131C:
    mr r3, r28
    li r4, 0x0
    bl fn_801147EC
    mr. r27, r3
    bne lbl_80121348
    lwz r3, 0x974(r28)
    lwz r3, 0x4(r3)
    lwz r3, 0x0(r3)
    lwz r27, 0x110(r3)
    cmplwi r27, 0x0
    beq lbl_80121BFC
lbl_80121348:
    mr r3, r28
    li r4, 0x2
    bl fn_8011482C
    mr. r26, r3
    bne lbl_80121374
    lwz r3, 0x974(r28)
    lwz r3, 0x4(r3)
    lwz r3, 0x0(r3)
    lwz r26, 0x114(r3)
    cmplwi r26, 0x0
    beq lbl_80121BFC
lbl_80121374:
    lwz r0, 0x4(r31)
    cmplwi r0, 0x6
    bgt lbl_80121BFC
    lis r3, jumptable_8021387C@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8021387C@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r4, 0x0
    lfd f2, lbl_8027A740(r2)
    stw r4, 0x2c(r30)
    li r0, -0x1
    lfd f0, lbl_8027A748(r2)
    li r6, -0x1
    lwz r3, 0x4(r31)
    stw r3, 0x28(r30)
    lwz r3, 0x8(r31)
    stw r3, 0x24(r30)
    stw r4, 0xd4(r30)
    lwz r3, 0xc(r31)
    stw r3, 0xd8(r30)
    lfs f1, 0x10(r31)
    fmul f1, f2, f1
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0xd0(r30)
    lbz r3, 0x14(r31)
    stb r3, 0x121(r30)
    lbz r3, 0x15(r31)
    stb r3, 0x122(r30)
    lbz r3, 0x16(r31)
    stb r3, 0x123(r30)
    lbz r3, 0x17(r31)
    stb r3, 0x124(r30)
    stw r0, 0x128(r30)
    lwz r3, 0x114(r28)
    lwz r4, 0x110(r28)
    lwz r5, 0x18(r31)
    bl fn_80114B0C
    stw r3, 0x34(r30)
    mr r3, r26
    mr r4, r27
    li r6, -0x1
    lwz r5, 0x1c(r31)
    bl fn_80114B0C
    stw r3, 0x38(r30)
    addi r4, r30, 0x3c
    lfd f2, lbl_8027A740(r2)
    addi r5, r1, 0x38
    lfs f1, 0x20(r31)
    lfs f0, lbl_8027A708(r2)
    fmul f1, f2, f1
    frsp f1, f1
    stfs f1, 0xa4(r30)
    lfs f1, 0x24(r31)
    fmul f1, f2, f1
    frsp f1, f1
    stfs f1, 0xa8(r30)
    stfs f0, 0x12c(r30)
    lwz r3, 0x34(r30)
    bl PSMTXMultVec
    lwz r3, 0x38(r30)
    addi r4, r30, 0x48
    addi r5, r1, 0x2c
    bl PSMTXMultVec
    li r5, 0x0
    li r4, 0x0
    b lbl_801214B0
lbl_80121488:
    lwz r0, 0x54(r30)
    addi r5, r5, 0x1
    lfs f0, 0x38(r1)
    add r3, r0, r4
    addi r4, r4, 0xc
    stfs f0, 0x0(r3)
    lfs f0, 0x3c(r1)
    stfs f0, 0x4(r3)
    lfs f0, 0x40(r1)
    stfs f0, 0x8(r3)
lbl_801214B0:
    lwz r0, 0x24(r23)
    cmpw r5, r0
    blt lbl_80121488
    lfs f1, 0x2c(r1)
    addi r3, r1, 0x14
    lfs f0, 0x38(r1)
    lfs f3, 0x30(r1)
    lfs f2, 0x3c(r1)
    fsubs f4, f1, f0
    lfs f1, 0x34(r1)
    lfs f0, 0x40(r1)
    fsubs f2, f3, f2
    stfs f4, 0x14(r1)
    fsubs f0, f1, f0
    stfs f2, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl PSVECMag
    lfs f0, lbl_8027A704(r2)
    fcmpu cr0, f0, f1
    beq lbl_80121530
    lfs f0, lbl_8027A708(r2)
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
    b lbl_80121574
lbl_80121530:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_8027A70C(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_8027A708(r2)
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
lbl_80121574:
    lfs f6, 0x1c(r1)
    addi r3, r1, 0x8
    lfs f5, 0x24(r1)
    lfs f3, 0x20(r1)
    lfs f7, 0x18(r1)
    fmuls f0, f6, f5
    lfs f2, 0x28(r1)
    lfs f4, 0x14(r1)
    fmuls f1, f7, f3
    fmsubs f0, f7, f2, f0
    fmuls f2, f4, f2
    fmsubs f1, f4, f5, f1
    stfs f0, 0x8(r1)
    fmsubs f0, f6, f3, f2
    stfs f1, 0x10(r1)
    stfs f0, 0xc(r1)
    bl PSVECMag
    lfs f0, lbl_8027A704(r2)
    fcmpu cr0, f0, f1
    beq lbl_801215F4
    lfs f0, lbl_8027A708(r2)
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
    b lbl_80121638
lbl_801215F4:
    lfs f1, 0x8(r1)
    addi r3, r1, 0x8
    lfs f0, lbl_8027A70C(r2)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    bl PSVECMag
    lfs f0, lbl_8027A708(r2)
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
lbl_80121638:
    lfs f5, 0x2c(r1)
    addi r4, r30, 0xc
    lfs f0, 0x38(r1)
    addi r0, r23, 0x3c
    lfs f4, lbl_8027A720(r2)
    fsubs f3, f0, f5
    lfs f2, 0x20(r1)
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fmadds f3, f4, f3, f5
    stfs f3, 0xac(r30)
    lfs f5, 0x30(r1)
    lfs f3, 0x3c(r1)
    fsubs f3, f3, f5
    fmadds f3, f4, f3, f5
    stfs f3, 0xb0(r30)
    lfs f5, 0x34(r1)
    lfs f3, 0x40(r1)
    fsubs f3, f3, f5
    fmadds f3, f4, f3, f5
    stfs f3, 0xb4(r30)
    lfs f3, 0xa4(r30)
    lfs f5, 0x8(r1)
    fneg f6, f3
    lfs f4, 0xc(r1)
    lfs f3, 0x10(r1)
    fmuls f5, f5, f6
    fmuls f4, f4, f6
    fmuls f3, f3, f6
    stfs f5, 0x14(r1)
    stfs f4, 0x18(r1)
    stfs f3, 0x1c(r1)
    lfs f3, 0xac(r30)
    fadds f3, f3, f5
    stfs f3, 0xac(r30)
    lfs f4, 0xb0(r30)
    lfs f3, 0x18(r1)
    fadds f3, f4, f3
    stfs f3, 0xb0(r30)
    lfs f4, 0xb4(r30)
    lfs f3, 0x1c(r1)
    fadds f3, f4, f3
    stfs f3, 0xb4(r30)
    lfs f3, 0xa8(r30)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    lfs f0, 0xac(r30)
    fadds f0, f0, f2
    stfs f0, 0xac(r30)
    lfs f1, 0xb0(r30)
    lfs f0, 0x18(r1)
    fadds f0, f1, f0
    stfs f0, 0xb0(r30)
    lfs f1, 0xb4(r30)
    lfs f0, 0x1c(r1)
    fadds f0, f1, f0
    stfs f0, 0xb4(r30)
    lwz r5, 0x1c(r30)
    lwz r3, 0x20(r30)
    stw r3, 0x8(r5)
    stw r5, 0x4(r3)
    lwz r3, 0x44(r23)
    stw r4, 0x4(r3)
    stw r30, 0xc(r30)
    stw r0, 0x10(r30)
    lwz r0, 0x44(r23)
    stw r0, 0x14(r30)
    stw r4, 0x44(r23)
    b lbl_80121BFC
    li r4, 0x0
    lfd f2, lbl_8027A740(r2)
    stw r4, 0x2c(r30)
    li r0, -0x1
    lfd f0, lbl_8027A748(r2)
    li r6, -0x1
    lwz r3, 0x4(r31)
    stw r3, 0x28(r30)
    lwz r3, 0x8(r31)
    stw r3, 0x24(r30)
    stw r4, 0xd4(r30)
    lwz r3, 0xc(r31)
    stw r3, 0xd8(r30)
    lfs f1, 0x10(r31)
    fmul f1, f2, f1
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0xd0(r30)
    lbz r3, 0x14(r31)
    stb r3, 0x121(r30)
    lbz r3, 0x15(r31)
    stb r3, 0x122(r30)
    lbz r3, 0x16(r31)
    stb r3, 0x123(r30)
    lbz r3, 0x17(r31)
    stb r3, 0x124(r30)
    stw r0, 0x128(r30)
    lwz r3, 0x114(r28)
    lwz r4, 0x110(r28)
    lwz r5, 0x18(r31)
    bl fn_80114B0C
    stw r3, 0x34(r30)
    mr r3, r26
    mr r4, r27
    li r6, -0x1
    lwz r5, 0x1c(r31)
    bl fn_80114B0C
    stw r3, 0x38(r30)
    addi r4, r30, 0x3c
    lfd f2, lbl_8027A740(r2)
    addi r5, r1, 0x38
    lfs f1, 0x20(r31)
    lfs f0, lbl_8027A708(r2)
    fmul f1, f2, f1
    frsp f1, f1
    stfs f1, 0xa4(r30)
    lfs f1, 0x24(r31)
    fmul f1, f2, f1
    frsp f1, f1
    stfs f1, 0xa8(r30)
    stfs f0, 0x12c(r30)
    lwz r3, 0x34(r30)
    bl PSMTXMultVec
    lwz r3, 0x38(r30)
    addi r4, r30, 0x48
    addi r5, r1, 0x2c
    bl PSMTXMultVec
    li r5, 0x0
    mr r4, r5
    b lbl_80121874
lbl_8012184C:
    lwz r0, 0x54(r30)
    addi r5, r5, 0x1
    lfs f0, 0x38(r1)
    add r3, r0, r4
    addi r4, r4, 0xc
    stfs f0, 0x0(r3)
    lfs f0, 0x3c(r1)
    stfs f0, 0x4(r3)
    lfs f0, 0x40(r1)
    stfs f0, 0x8(r3)
lbl_80121874:
    lwz r0, 0x24(r23)
    cmpw r5, r0
    blt lbl_8012184C
    lfs f1, 0x2c(r1)
    addi r3, r1, 0x14
    lfs f0, 0x38(r1)
    lfs f3, 0x30(r1)
    lfs f2, 0x3c(r1)
    fsubs f4, f1, f0
    lfs f1, 0x34(r1)
    lfs f0, 0x40(r1)
    fsubs f2, f3, f2
    stfs f4, 0x14(r1)
    fsubs f0, f1, f0
    stfs f2, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl PSVECMag
    lfs f0, lbl_8027A704(r2)
    fcmpu cr0, f0, f1
    beq lbl_801218F4
    lfs f0, lbl_8027A708(r2)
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
    b lbl_80121938
lbl_801218F4:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_8027A70C(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_8027A708(r2)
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
lbl_80121938:
    lfs f6, 0x1c(r1)
    addi r3, r1, 0x8
    lfs f5, 0x24(r1)
    lfs f3, 0x20(r1)
    lfs f7, 0x18(r1)
    fmuls f0, f6, f5
    lfs f2, 0x28(r1)
    lfs f4, 0x14(r1)
    fmuls f1, f7, f3
    fmsubs f0, f7, f2, f0
    fmuls f2, f4, f2
    fmsubs f1, f4, f5, f1
    stfs f0, 0x8(r1)
    fmsubs f0, f6, f3, f2
    stfs f1, 0x10(r1)
    stfs f0, 0xc(r1)
    bl PSVECMag
    lfs f0, lbl_8027A704(r2)
    fcmpu cr0, f0, f1
    beq lbl_801219B8
    lfs f0, lbl_8027A708(r2)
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
    b lbl_801219FC
lbl_801219B8:
    lfs f1, 0x8(r1)
    addi r3, r1, 0x8
    lfs f0, lbl_8027A70C(r2)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    bl PSVECMag
    lfs f0, lbl_8027A708(r2)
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
lbl_801219FC:
    lfs f4, 0x2c(r1)
    lfs f0, 0x38(r1)
    lfs f5, lbl_8027A750(r2)
    fsubs f3, f0, f4
    lfs f2, 0x20(r1)
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fmadds f3, f5, f3, f4
    lfs f4, lbl_8027A754(r2)
    stfs f3, 0xac(r30)
    lfs f6, 0x30(r1)
    lfs f3, 0x3c(r1)
    fsubs f3, f3, f6
    fmadds f3, f5, f3, f6
    stfs f3, 0xb0(r30)
    lfs f6, 0x34(r1)
    lfs f3, 0x40(r1)
    fsubs f3, f3, f6
    fmadds f3, f5, f3, f6
    stfs f3, 0xb4(r30)
    lfs f3, 0xa4(r30)
    lfs f6, 0x8(r1)
    fneg f7, f3
    lfs f5, 0xc(r1)
    lfs f3, 0x10(r1)
    fmuls f6, f6, f7
    fmuls f5, f5, f7
    fmuls f3, f3, f7
    stfs f6, 0x14(r1)
    stfs f5, 0x18(r1)
    stfs f3, 0x1c(r1)
    lfs f3, 0xac(r30)
    fadds f3, f3, f6
    stfs f3, 0xac(r30)
    lfs f5, 0xb0(r30)
    lfs f3, 0x18(r1)
    fadds f3, f5, f3
    stfs f3, 0xb0(r30)
    lfs f5, 0xb4(r30)
    lfs f3, 0x1c(r1)
    fadds f3, f5, f3
    stfs f3, 0xb4(r30)
    lfs f3, 0xa8(r30)
    fmuls f6, f2, f3
    fmuls f5, f1, f3
    fmuls f3, f0, f3
    stfs f6, 0x14(r1)
    stfs f5, 0x18(r1)
    stfs f3, 0x1c(r1)
    lfs f3, 0xac(r30)
    fadds f3, f3, f6
    stfs f3, 0xac(r30)
    lfs f5, 0xb0(r30)
    lfs f3, 0x18(r1)
    fadds f3, f5, f3
    stfs f3, 0xb0(r30)
    lfs f5, 0xb4(r30)
    lfs f3, 0x1c(r1)
    fadds f3, f5, f3
    stfs f3, 0xb4(r30)
    lfs f5, 0x2c(r1)
    lfs f3, 0x38(r1)
    fsubs f3, f3, f5
    fmadds f3, f4, f3, f5
    stfs f3, 0xb8(r30)
    lfs f5, 0x30(r1)
    lfs f3, 0x3c(r1)
    fsubs f3, f3, f5
    fmadds f3, f4, f3, f5
    stfs f3, 0xbc(r30)
    lfs f5, 0x34(r1)
    lfs f3, 0x40(r1)
    fsubs f3, f3, f5
    fmadds f3, f4, f3, f5
    stfs f3, 0xc0(r30)
    lfs f6, 0xa4(r30)
    lfs f5, 0x8(r1)
    lfs f4, 0xc(r1)
    lfs f3, 0x10(r1)
    fmuls f5, f5, f6
    fmuls f4, f4, f6
    fmuls f3, f3, f6
    stfs f5, 0x14(r1)
    stfs f4, 0x18(r1)
    stfs f3, 0x1c(r1)
    lfs f3, 0xb8(r30)
    fadds f3, f3, f5
    stfs f3, 0xb8(r30)
    lfs f4, 0xbc(r30)
    lfs f3, 0x18(r1)
    fadds f3, f4, f3
    stfs f3, 0xbc(r30)
    lfs f4, 0xc0(r30)
    addi r4, r30, 0xc
    lfs f3, 0x1c(r1)
    addi r0, r23, 0x3c
    fadds f3, f4, f3
    stfs f3, 0xc0(r30)
    lfs f3, 0xa8(r30)
    fneg f3, f3
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    lfs f0, 0xb8(r30)
    fadds f0, f0, f2
    stfs f0, 0xb8(r30)
    lfs f1, 0xbc(r30)
    lfs f0, 0x18(r1)
    fadds f0, f1, f0
    stfs f0, 0xbc(r30)
    lfs f1, 0xc0(r30)
    lfs f0, 0x1c(r1)
    fadds f0, f1, f0
    stfs f0, 0xc0(r30)
    lwz r5, 0x1c(r30)
    lwz r3, 0x20(r30)
    stw r3, 0x8(r5)
    stw r5, 0x4(r3)
    lwz r3, 0x44(r23)
    stw r4, 0x4(r3)
    stw r30, 0xc(r30)
    stw r0, 0x10(r30)
    lwz r0, 0x44(r23)
    stw r0, 0x14(r30)
    stw r4, 0x44(r23)
lbl_80121BFC:
    lwz r0, 0x0(r24)
    addi r25, r25, 0x1
    addi r31, r31, 0x24
    cmpw r25, r0
    bge lbl_80121C20
    lwz r29, 0x8(r29)
lbl_80121C14:
    lwz r30, 0x0(r29)
    cmplwi r30, 0x1
    bne lbl_8012128C
lbl_80121C20:
    lmw r23, 0x4c(r1)
    lwz r0, 0x74(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}

asm void fn_80121C34() {
    nofralloc
    lwz r9, 0x44(r3)
    addi r4, r3, 0x48
    b lbl_80121C74
lbl_80121C40:
    lwz r7, 0x10(r8)
    addi r6, r8, 0x18
    lwz r5, 0x14(r8)
    stw r5, 0x8(r7)
    stw r7, 0x4(r5)
    lwz r5, 0x50(r3)
    stw r6, 0x4(r5)
    stw r8, 0x18(r8)
    stw r4, 0x1c(r8)
    lwz r0, 0x50(r3)
    stw r0, 0x20(r8)
    stw r6, 0x50(r3)
    lwz r9, 0x8(r9)
lbl_80121C74:
    lwz r8, 0x0(r9)
    cmplwi r8, 0x1
    bne lbl_80121C40
    blr
}

asm void fn_80121C84() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r3
    lwz r31, 0x44(r3)
    b lbl_80121DD4
lbl_80121CA4:
    lwz r4, 0x24(r3)
    clrlwi. r0, r4, 30
    beq lbl_80121DD0
    rlwinm. r0, r4, 0, 30, 30
    beq lbl_80121D48
    lwz r5, 0x130(r3)
    lis r4, 0x4330
    lwz r0, 0x134(r3)
    xoris r5, r5, 0x8000
    stw r4, 0x8(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_8027A728(r2)
    stw r5, 0xc(r1)
    lfd f0, 0x8(r1)
    stw r0, 0x14(r1)
    fsubs f1, f0, f2
    stw r4, 0x10(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    stfs f0, 0x12c(r3)
    lwz r4, 0x130(r3)
    subic. r0, r4, 0x1
    stw r0, 0x130(r3)
    bgt lbl_80121D48
    lwz r4, 0x24(r3)
    addi r5, r3, 0x18
    addi r0, r30, 0x48
    rlwinm r4, r4, 0, 31, 29
    stw r4, 0x24(r3)
    lwz r6, 0x10(r3)
    lwz r4, 0x14(r3)
    stw r4, 0x8(r6)
    stw r6, 0x4(r4)
    lwz r4, 0x50(r30)
    stw r5, 0x4(r4)
    stw r3, 0x18(r3)
    stw r0, 0x1c(r3)
    lwz r0, 0x50(r30)
    stw r0, 0x20(r3)
    stw r5, 0x50(r30)
lbl_80121D48:
    lwz r0, 0x24(r3)
    clrlwi. r0, r0, 31
    beq lbl_80121DD0
    lwz r5, 0xc(r30)
    lwz r0, 0x154(r5)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_80121D70
    lwz r0, 0x12c(r5)
    rlwinm. r0, r0, 0, 2, 2
    bne lbl_80121D84
lbl_80121D70:
    lis r4, 0x11
    lwz r5, 0x128(r5)
    addi r0, r4, -0x8000
    and. r0, r5, r0
    beq lbl_80121DD0
lbl_80121D84:
    lwz r0, 0x4(r30)
    cmpwi r0, 0x1
    beq lbl_80121D94
    b lbl_80121DD0
lbl_80121D94:
    lwz r0, 0x2c(r3)
    cmpwi r0, 0x1
    beq lbl_80121DC4
    bge lbl_80121DB0
    cmpwi r0, 0x0
    bge lbl_80121DB8
    b lbl_80121DD0
lbl_80121DB0:
    cmpwi r0, 0x3
    bge lbl_80121DD0
lbl_80121DB8:
    mr r3, r30
    bl fn_80121C34
    b lbl_80121DD0
lbl_80121DC4:
    mr r3, r30
    li r4, 0x0
    bl fn_80120B60
lbl_80121DD0:
    lwz r31, 0x8(r31)
lbl_80121DD4:
    lwz r3, 0x0(r31)
    cmplwi r3, 0x1
    bne lbl_80121CA4
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80121DF8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    stw r30, 0x8(r1)
    li r30, 0x0
    beq lbl_80121F60
    clrlwi. r0, r4, 31
    beq lbl_80121E34
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r31)
    b lbl_80122058
lbl_80121E34:
    rlwinm. r0, r4, 0, 23, 23
    beq lbl_80121E74
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x221c(r3)
    lwz r0, 0x5c(r3)
    cmpwi r0, 0x17
    bne lbl_80121E74
    lwz r3, 0xc(r31)
    lwz r0, 0xc(r3)
    cmpwi r0, 0x2
    bne lbl_80121E74
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r31)
    b lbl_80122058
lbl_80121E74:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_80121F58
    lis r3, lbl_8022342C@ha
    addi r4, r3, lbl_8022342C@l
    lwz r5, 0x58(r4)
    cmpwi r5, 0x3e9
    bne lbl_80121EB4
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_80121EA4
    li r3, 0x0
    b lbl_80122058
lbl_80121EA4:
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r31)
    b lbl_80122058
lbl_80121EB4:
    lwz r3, 0x54(r4)
    lwz r0, 0x1c(r31)
    cmpw r3, r0
    bne lbl_80121F58
    lwz r0, 0x18(r31)
    cmpw r5, r0
    bne lbl_80121F58
    lwz r0, 0x64(r4)
    cmpwi r0, 0x2
    beq lbl_80121F2C
    bge lbl_80121EF0
    cmpwi r0, 0x0
    beq lbl_80121EFC
    bge lbl_80121F18
    b lbl_80121F50
lbl_80121EF0:
    cmpwi r0, 0x4
    bge lbl_80121F50
    b lbl_80121F40
lbl_80121EFC:
    lwz r4, 0x864(r4)
    mr r3, r31
    bl fn_80121120
    li r0, 0x1
    stw r0, 0x4(r31)
    bl TskReciveMsg
    b lbl_80121F50
lbl_80121F18:
    mr r3, r31
    li r4, 0x0
    bl fn_80120B60
    bl TskReciveMsg
    b lbl_80121F50
lbl_80121F2C:
    mr r3, r31
    li r4, 0x1
    bl fn_80120B60
    bl TskReciveMsg
    b lbl_80121F50
lbl_80121F40:
    lwz r4, 0x864(r4)
    mr r3, r31
    bl fn_80120B2C
    bl TskReciveMsg
lbl_80121F50:
    li r3, 0x0
    b lbl_80122058
lbl_80121F58:
    li r3, 0x0
    b lbl_80122058
lbl_80121F60:
    lwz r0, 0x4(r31)
    cmpwi r0, 0xf0
    bge lbl_80121F78
    cmpwi r0, 0x0
    beq lbl_80121FD0
    b lbl_80121F84
lbl_80121F78:
    cmpwi r0, 0xf2
    bge lbl_80121F84
    b lbl_80121FD0
lbl_80121F84:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    beq lbl_80121F9C
    li r3, 0x0
    b lbl_80122058
lbl_80121F9C:
    lwz r3, 0xc(r31)
    lwz r0, 0x868(r3)
    cmpwi r0, 0x0
    ble lbl_80121FB4
    li r3, 0x0
    b lbl_80122058
lbl_80121FB4:
    lwz r0, 0x86c(r3)
    cmpwi r0, 0x0
    ble lbl_80121FC8
    li r3, 0x0
    b lbl_80122058
lbl_80121FC8:
    mr r3, r31
    bl fn_80121C84
lbl_80121FD0:
    lwz r0, 0x4(r31)
    cmpwi r0, 0xf0
    beq lbl_80122038
    bge lbl_80121FF8
    cmpwi r0, 0x1
    beq lbl_8012201C
    bge lbl_80122054
    cmpwi r0, 0x0
    bge lbl_80122010
    b lbl_80122054
lbl_80121FF8:
    cmpwi r0, 0xf8
    beq lbl_80122054
    bge lbl_80122054
    cmpwi r0, 0xf2
    bge lbl_80122054
    b lbl_80122040
lbl_80122010:
    li r0, 0xf8
    stw r0, 0x4(r31)
    b lbl_80122054
lbl_8012201C:
    mr r3, r31
    bl fn_8011FD54
    cmpwi r3, 0x0
    bne lbl_80122054
    li r0, 0xf8
    stw r0, 0x4(r31)
    b lbl_80122054
lbl_80122038:
    li r0, 0xf1
    stw r0, 0x4(r31)
lbl_80122040:
    lwz r3, 0x8(r31)
    bl fn_801D7E68
    li r0, -0x1
    li r30, 0x1
    stw r0, 0x4(r31)
lbl_80122054:
    mr r3, r30
lbl_80122058:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80122070() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    stw r30, 0x8(r1)
    li r30, 0x0
    beq lbl_80122188
    clrlwi. r0, r4, 31
    beq lbl_801220AC
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r31)
    b lbl_80122280
lbl_801220AC:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_80122180
    lis r4, lbl_8022342C@ha
    addi r5, r4, lbl_8022342C@l
    lwz r6, 0x58(r5)
    cmpwi r6, 0x3e9
    bne lbl_801220EC
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_801220DC
    li r3, 0x0
    b lbl_80122280
lbl_801220DC:
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r31)
    b lbl_80122280
lbl_801220EC:
    lwz r4, 0x54(r5)
    lwz r0, 0x1c(r31)
    cmpw r4, r0
    bne lbl_80122180
    lwz r0, 0x18(r31)
    cmpw r6, r0
    bne lbl_80122180
    lwz r0, 0x64(r5)
    cmpwi r0, 0x2
    beq lbl_8012215C
    bge lbl_80122128
    cmpwi r0, 0x0
    beq lbl_80122134
    bge lbl_8012214C
    b lbl_80122178
lbl_80122128:
    cmpwi r0, 0x4
    bge lbl_80122178
    b lbl_8012216C
lbl_80122134:
    lwz r4, 0x864(r5)
    bl fn_80121120
    li r0, 0x1
    stw r0, 0x4(r31)
    bl TskReciveMsg
    b lbl_80122178
lbl_8012214C:
    li r4, 0x0
    bl fn_80120B60
    bl TskReciveMsg
    b lbl_80122178
lbl_8012215C:
    li r4, 0x1
    bl fn_80120B60
    bl TskReciveMsg
    b lbl_80122178
lbl_8012216C:
    lwz r4, 0x864(r5)
    bl fn_80120B2C
    bl TskReciveMsg
lbl_80122178:
    li r3, 0x0
    b lbl_80122280
lbl_80122180:
    li r3, 0x0
    b lbl_80122280
lbl_80122188:
    lwz r0, 0x4(r31)
    cmpwi r0, 0xf0
    bge lbl_801221A0
    cmpwi r0, 0x0
    beq lbl_801221F8
    b lbl_801221AC
lbl_801221A0:
    cmpwi r0, 0xf2
    bge lbl_801221AC
    b lbl_801221F8
lbl_801221AC:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    beq lbl_801221C4
    li r3, 0x0
    b lbl_80122280
lbl_801221C4:
    lwz r3, 0xc(r31)
    lwz r0, 0x868(r3)
    cmpwi r0, 0x0
    ble lbl_801221DC
    li r3, 0x0
    b lbl_80122280
lbl_801221DC:
    lwz r0, 0x86c(r3)
    cmpwi r0, 0x0
    ble lbl_801221F0
    li r3, 0x0
    b lbl_80122280
lbl_801221F0:
    mr r3, r31
    bl fn_80121C84
lbl_801221F8:
    lwz r0, 0x4(r31)
    cmpwi r0, 0xf0
    beq lbl_80122260
    bge lbl_80122220
    cmpwi r0, 0x1
    beq lbl_80122244
    bge lbl_8012227C
    cmpwi r0, 0x0
    bge lbl_80122238
    b lbl_8012227C
lbl_80122220:
    cmpwi r0, 0xf8
    beq lbl_8012227C
    bge lbl_8012227C
    cmpwi r0, 0xf2
    bge lbl_8012227C
    b lbl_80122268
lbl_80122238:
    li r0, 0xf8
    stw r0, 0x4(r31)
    b lbl_8012227C
lbl_80122244:
    mr r3, r31
    bl fn_8011FD54
    cmpwi r3, 0x0
    bne lbl_8012227C
    li r0, 0xf8
    stw r0, 0x4(r31)
    b lbl_8012227C
lbl_80122260:
    li r0, 0xf1
    stw r0, 0x4(r31)
lbl_80122268:
    lwz r3, 0x8(r31)
    bl fn_801D7E68
    li r0, -0x1
    li r30, 0x1
    stw r0, 0x4(r31)
lbl_8012227C:
    mr r3, r30
lbl_80122280:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80122298() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, lbl_802233A8@ha
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r28, r3
    addi r3, r5, lbl_802233A8@l
    mr r29, r4
    lwz r0, 0x4(r3)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_801222CC
    li r3, 0x0
    b lbl_801224C4
lbl_801222CC:
    cmplwi r28, 0x0
    bne lbl_801222DC
    li r3, 0x0
    b lbl_801224C4
lbl_801222DC:
    li r3, 0x39
    bl get_texture_by_id
    mr. r31, r3
    bne lbl_801222F4
    li r3, 0x0
    b lbl_801224C4
lbl_801222F4:
    lis r4, fn_80121DF8@ha
    li r3, 0x10
    addi r4, r4, fn_80121DF8@l
    li r5, 0x54
    bl TskSetPrevMalloc
    mr. r30, r3
    bne lbl_80122318
    li r3, 0x0
    b lbl_801224C4
lbl_80122318:
    lis r3, 0x1
    li r4, 0x1e
    addi r3, r3, -0x8000
    li r5, 0x0
    bl fn_801D7D88
    lis r4, fn_8011FC04@ha
    li r5, 0x19
    addi r4, r4, fn_8011FC04@l
    mr r27, r3
    li r6, 0xff
    bl fn_801D8520
    lis r4, fn_8011EB9C@ha
    mr r3, r27
    addi r5, r4, fn_8011EB9C@l
    mr r6, r30
    li r4, 0x70
    bl fn_801D8F38
    mr r3, r30
    li r4, 0x0
    li r5, 0x54
    bl memset
    li r7, 0x1
    addi r6, r30, 0x30
    stw r7, 0x30(r30)
    addi r5, r30, 0x3c
    addi r4, r30, 0x48
    li r3, 0x47c
    stw r6, 0x34(r30)
    li r0, 0x0
    stw r6, 0x38(r30)
    stw r7, 0x3c(r30)
    stw r5, 0x40(r30)
    stw r5, 0x44(r30)
    stw r7, 0x48(r30)
    stw r4, 0x4c(r30)
    stw r4, 0x50(r30)
    lwz r4, 0x0(r29)
    stw r4, 0x0(r30)
    stw r3, 0x18(r30)
    stw r0, 0x4(r30)
    stw r28, 0xc(r30)
    lwz r3, 0x4(r28)
    addi r0, r3, 0x1
    stw r0, 0x1c(r30)
    stw r27, 0x8(r30)
    stw r31, 0x14(r30)
    lwz r0, 0x4(r29)
    stw r0, 0x20(r30)
    lwz r0, 0x8(r29)
    stw r0, 0x24(r30)
    lwz r0, 0xc(r29)
    stw r0, 0x28(r30)
    lwz r0, 0x28(r30)
    cmpwi r0, 0x7
    bge lbl_801223FC
    li r0, 0x7
    stw r0, 0x28(r30)
lbl_801223FC:
    lwz r4, 0x24(r30)
    lis r3, lbl_80222BA8@ha
    lwz r0, 0x28(r30)
    addi r3, r3, lbl_80222BA8@l
    mulli r4, r4, 0xc
    lwz r5, 0x20(r30)
    mulli r0, r0, 0xc
    add r4, r4, r0
    addi r0, r4, 0x16c
    mullw r27, r5, r0
    mr r4, r27
    bl M_Alloc_Full
    mr r5, r27
    mr r28, r3
    li r4, 0x0
    bl memset
    stw r28, 0x2c(r30)
    addi r6, r30, 0x30
    addi r4, r30, 0x48
    li r8, 0x0
    b lbl_801224B4
lbl_80122450:
    lwz r3, 0x38(r30)
    addi r5, r28, 0x18
    addi r7, r28, 0x16c
    addi r8, r8, 0x1
    stw r28, 0x4(r3)
    stw r28, 0x0(r28)
    stw r6, 0x4(r28)
    lwz r0, 0x38(r30)
    stw r0, 0x8(r28)
    stw r28, 0x38(r30)
    lwz r3, 0x50(r30)
    stw r5, 0x4(r3)
    stw r28, 0x18(r28)
    stw r4, 0x1c(r28)
    lwz r0, 0x50(r30)
    stw r0, 0x20(r28)
    stw r5, 0x50(r30)
    lwz r0, 0x24(r30)
    stw r7, 0x54(r28)
    mulli r3, r0, 0xc
    lwz r0, 0x28(r30)
    add r3, r7, r3
    mulli r0, r0, 0xc
    stw r3, 0x58(r28)
    add r28, r3, r0
lbl_801224B4:
    lwz r0, 0x20(r30)
    cmpw r8, r0
    blt lbl_80122450
    mr r3, r30
lbl_801224C4:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_801224D8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, lbl_802233A8@ha
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r28, r3
    addi r3, r5, lbl_802233A8@l
    mr r29, r4
    lwz r0, 0x4(r3)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_8012250C
    li r3, 0x0
    b lbl_80122768
lbl_8012250C:
    cmplwi r28, 0x0
    bne lbl_8012251C
    li r3, 0x0
    b lbl_80122768
lbl_8012251C:
    lwz r0, 0x1c(r28)
    cmpwi r0, 0xf
    beq lbl_80122554
    bge lbl_80122570
    cmpwi r0, 0xe
    bge lbl_80122538
    b lbl_80122570
lbl_80122538:
    lis r3, lbl_802137B8@ha
    li r4, 0x808
    addi r3, r3, lbl_802137B8@l
    lwz r3, 0x4(r3)
    bl fn_800710B0
    mr r30, r3
    b lbl_80122588
lbl_80122554:
    lis r3, lbl_802137B8@ha
    li r4, 0x808
    addi r3, r3, lbl_802137B8@l
    lwz r3, 0x8(r3)
    bl fn_800710B0
    mr r30, r3
    b lbl_80122588
lbl_80122570:
    lis r3, lbl_802137B8@ha
    li r4, 0x808
    addi r3, r3, lbl_802137B8@l
    lwz r3, 0x0(r3)
    bl fn_800710B0
    mr r30, r3
lbl_80122588:
    cmplwi r30, 0x0
    bne lbl_80122598
    li r3, 0x0
    b lbl_80122768
lbl_80122598:
    lis r3, fn_80122070@ha
    lwz r5, lbl_802773F8(r13)
    addi r4, r3, fn_80122070@l
    li r3, 0x10
    bl fn_80014F24
    mr. r31, r3
    bne lbl_801225BC
    li r3, 0x0
    b lbl_80122768
lbl_801225BC:
    lis r3, 0x1
    li r4, 0x1e
    addi r3, r3, -0x8000
    li r5, 0x0
    bl fn_801D7D88
    lis r4, fn_8011FC04@ha
    li r5, 0x19
    addi r4, r4, fn_8011FC04@l
    mr r27, r3
    li r6, 0xff
    bl fn_801D8520
    lis r4, fn_8011EB9C@ha
    mr r3, r27
    addi r5, r4, fn_8011EB9C@l
    mr r6, r31
    li r4, 0x70
    bl fn_801D8F38
    mr r3, r31
    li r4, 0x0
    li r5, 0x54
    bl memset
    li r7, 0x1
    addi r6, r31, 0x30
    stw r7, 0x30(r31)
    addi r5, r31, 0x3c
    addi r4, r31, 0x48
    li r3, 0x47c
    stw r6, 0x34(r31)
    li r0, 0x0
    stw r6, 0x38(r31)
    stw r7, 0x3c(r31)
    stw r5, 0x40(r31)
    stw r5, 0x44(r31)
    stw r7, 0x48(r31)
    stw r4, 0x4c(r31)
    stw r4, 0x50(r31)
    lwz r4, 0x0(r29)
    stw r4, 0x0(r31)
    stw r3, 0x18(r31)
    stw r0, 0x4(r31)
    stw r28, 0xc(r31)
    lwz r3, 0x4(r28)
    addi r0, r3, 0x1
    stw r0, 0x1c(r31)
    stw r27, 0x8(r31)
    stw r30, 0x14(r31)
    lwz r0, 0x4(r29)
    stw r0, 0x20(r31)
    lwz r0, 0x8(r29)
    stw r0, 0x24(r31)
    lwz r0, 0xc(r29)
    stw r0, 0x28(r31)
    lwz r0, 0x28(r31)
    cmpwi r0, 0x7
    bge lbl_801226A0
    li r0, 0x7
    stw r0, 0x28(r31)
lbl_801226A0:
    lwz r4, 0x24(r31)
    lis r3, lbl_80222BA8@ha
    lwz r0, 0x28(r31)
    addi r3, r3, lbl_80222BA8@l
    mulli r4, r4, 0xc
    lwz r5, 0x20(r31)
    mulli r0, r0, 0xc
    add r4, r4, r0
    addi r0, r4, 0x16c
    mullw r27, r5, r0
    mr r4, r27
    bl M_Alloc_Full
    mr r5, r27
    mr r28, r3
    li r4, 0x0
    bl memset
    stw r28, 0x2c(r31)
    addi r6, r31, 0x30
    addi r4, r31, 0x48
    li r8, 0x0
    b lbl_80122758
lbl_801226F4:
    lwz r3, 0x38(r31)
    addi r5, r28, 0x18
    addi r7, r28, 0x16c
    addi r8, r8, 0x1
    stw r28, 0x4(r3)
    stw r28, 0x0(r28)
    stw r6, 0x4(r28)
    lwz r0, 0x38(r31)
    stw r0, 0x8(r28)
    stw r28, 0x38(r31)
    lwz r3, 0x50(r31)
    stw r5, 0x4(r3)
    stw r28, 0x18(r28)
    stw r4, 0x1c(r28)
    lwz r0, 0x50(r31)
    stw r0, 0x20(r28)
    stw r5, 0x50(r31)
    lwz r0, 0x24(r31)
    stw r7, 0x54(r28)
    mulli r3, r0, 0xc
    lwz r0, 0x28(r31)
    add r3, r7, r3
    mulli r0, r0, 0xc
    stw r3, 0x58(r28)
    add r28, r3, r0
lbl_80122758:
    lwz r0, 0x20(r31)
    cmpw r8, r0
    blt lbl_801226F4
    mr r3, r31
lbl_80122768:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8012277C() {
    nofralloc
    blr
}

asm void fn_80122780() {
    nofralloc
    blr
}

asm void fn_80122784() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    li r6, -0x1
    stw r0, 0x24(r1)
    addi r3, r3, lbl_8022342C@l
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    lwz r0, 0x0(r5)
    stw r0, 0x60(r3)
    stw r30, 0x860(r3)
    lwz r3, 0x114(r4)
    lwz r5, 0x4(r5)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    lfs f0, 0xc(r3)
    addi r4, r4, lbl_8022342C@l
    stfs f0, 0xae0(r4)
    lfs f0, 0x1c(r3)
    stfs f0, 0xae4(r4)
    lfs f0, 0x2c(r3)
    stfs f0, 0xae8(r4)
    lwz r3, 0x114(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80122810
    lwz r0, 0x8(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    add r0, r3, r0
    neg r0, r0
    b lbl_80122820
lbl_80122810:
    lwz r0, 0x8(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    subf r0, r3, r0
lbl_80122820:
    lwz r5, 0xc(r31)
    lis r4, 0x4330
    xoris r0, r0, 0x8000
    lis r3, lbl_8022342C@ha
    slwi r5, r5, 4
    stw r4, 0x8(r1)
    subi r5, r5, 0x4000
    lfd f3, lbl_8027A760(r2)
    xoris r5, r5, 0x8000
    stw r0, 0x14(r1)
    lfs f4, lbl_8027A758(r2)
    addi r6, r3, lbl_8022342C@l
    stw r5, 0xc(r1)
    li r0, 0x1
    lfs f0, lbl_8027A75C(r2)
    li r3, 0x10
    stw r4, 0x10(r1)
    li r4, 0x800
    lfd f2, 0x8(r1)
    li r5, 0x1
    lfd f1, 0x10(r1)
    fsubs f2, f2, f3
    stfs f0, 0xaf8(r6)
    fsubs f0, f1, f3
    fmuls f1, f4, f2
    fmuls f0, f4, f0
    stfs f1, 0xaf0(r6)
    stfs f0, 0xaf4(r6)
    lfs f0, 0x10(r31)
    stfs f0, 0x460(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r31, 0x14
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_801228BC() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    lwz r0, 0x20(r3)
    cmpwi r0, 0x1
    beq lbl_80122DB4
    bge lbl_8012326C
    cmpwi r0, 0x0
    bge lbl_801228E4
    b lbl_8012326C
lbl_801228E4:
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x90(r4)
    cmplwi r0, 0x20
    bgt lbl_80122D98
    lis r4, jumptable_8021391C@ha
    slwi r0, r0, 2
    addi r4, r4, jumptable_8021391C@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    lfs f2, lbl_8027A768(r2)
    lis r4, 0x1
    lfs f1, lbl_8027A76C(r2)
    subi r5, r4, 0x78e4
    lfs f0, lbl_8027A770(r2)
    li r6, -0x3000
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A774(r2)
    lis r4, 0x1
    lfs f1, lbl_8027A778(r2)
    subi r5, r4, 0x51c8
    lfs f0, lbl_8027A77C(r2)
    li r6, 0x7000
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A780(r2)
    lis r4, 0x1
    lfs f1, lbl_8027A784(r2)
    subi r5, r4, 0x1556
    lfs f0, lbl_8027A788(r2)
    li r6, 0x5000
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A78C(r2)
    li r5, 0x0
    lfs f1, lbl_8027A75C(r2)
    li r6, 0x3000
    lfs f0, lbl_8027A790(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A794(r2)
    lis r4, 0x1
    lfs f1, lbl_8027A75C(r2)
    subi r5, r4, 0x1556
    lfs f0, lbl_8027A798(r2)
    li r6, 0x5000
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A79C(r2)
    lis r4, 0x1
    lfs f1, lbl_8027A7A0(r2)
    subi r5, r4, 0x1556
    lfs f0, lbl_8027A7A4(r2)
    li r6, 0x5000
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A7A8(r2)
    li r5, 0x0
    lfs f1, lbl_8027A7AC(r2)
    li r6, 0x3000
    lfs f0, lbl_8027A7B0(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A7B4(r2)
    lis r4, 0x1
    lfs f1, lbl_8027A7B8(r2)
    addi r5, r4, -0x8000
    lfs f0, lbl_8027A7BC(r2)
    li r6, -0x5000
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A768(r2)
    lis r4, 0x1
    lfs f1, lbl_8027A7C0(r2)
    addi r5, r4, -0x8000
    lfs f0, lbl_8027A770(r2)
    li r6, -0x3000
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A774(r2)
    lis r4, 0x1
    lfs f1, lbl_8027A778(r2)
    subi r5, r4, 0x51c8
    lfs f0, lbl_8027A77C(r2)
    li r6, 0x7000
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A780(r2)
    lis r4, 0x1
    lfs f1, lbl_8027A784(r2)
    subi r5, r4, 0x1556
    lfs f0, lbl_8027A788(r2)
    li r6, 0x5000
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A78C(r2)
    li r5, 0x0
    lfs f1, lbl_8027A75C(r2)
    li r6, 0x3000
    lfs f0, lbl_8027A790(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A794(r2)
    lis r4, 0x1
    lfs f1, lbl_8027A75C(r2)
    subi r5, r4, 0x1556
    lfs f0, lbl_8027A798(r2)
    li r6, 0x5000
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A7C4(r2)
    li r5, 0x0
    lfs f1, lbl_8027A7A0(r2)
    li r6, 0x3000
    lfs f0, lbl_8027A7C8(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A7CC(r2)
    li r5, 0x0
    lfs f1, lbl_8027A7D0(r2)
    li r6, 0x3000
    lfs f0, lbl_8027A7D4(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A7D8(r2)
    li r5, 0x78e3
    lfs f1, lbl_8027A7DC(r2)
    li r6, -0x5000
    lfs f0, lbl_8027A7E0(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A7E4(r2)
    li r5, 0x4000
    lfs f1, lbl_8027A7E8(r2)
    li r6, 0x1000
    lfs f0, lbl_8027A7EC(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A7F0(r2)
    lis r4, 0x1
    lfs f1, lbl_8027A7F4(r2)
    subi r5, r4, 0x78e4
    lfs f0, lbl_8027A7F8(r2)
    li r6, -0x5000
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f1, lbl_8027A75C(r2)
    li r5, 0x0
    lfs f0, lbl_8027A7FC(r2)
    li r6, 0x3000
    stfs f1, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A800(r2)
    li r5, 0x0
    lfs f1, lbl_8027A804(r2)
    li r6, 0x3000
    lfs f0, lbl_8027A808(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A75C(r2)
    li r5, 0x0
    lfs f1, lbl_8027A80C(r2)
    li r6, 0x3000
    lfs f0, lbl_8027A810(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A814(r2)
    lis r4, 0x1
    lfs f1, lbl_8027A75C(r2)
    subi r5, r4, 0x78e4
    lfs f0, lbl_8027A818(r2)
    li r6, -0x7000
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A81C(r2)
    li r5, -0x4000
    lfs f1, lbl_8027A820(r2)
    li r6, 0x7000
    lfs f0, lbl_8027A824(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A828(r2)
    li r5, -0x4000
    lfs f1, lbl_8027A82C(r2)
    li r6, 0x5000
    lfs f0, lbl_8027A830(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A834(r2)
    li r5, -0x4000
    lfs f1, lbl_8027A838(r2)
    li r6, 0x5000
    lfs f0, lbl_8027A83C(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A840(r2)
    li r5, -0x4000
    lfs f1, lbl_8027A844(r2)
    li r6, 0x5000
    lfs f0, lbl_8027A848(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A84C(r2)
    li r5, -0x2aaa
    lfs f1, lbl_8027A850(r2)
    li r6, 0x5000
    lfs f0, lbl_8027A854(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A858(r2)
    li r5, -0x4000
    lfs f1, lbl_8027A85C(r2)
    li r6, 0x5000
    lfs f0, lbl_8027A860(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A864(r2)
    li r5, -0x4000
    lfs f1, lbl_8027A868(r2)
    li r6, 0x5000
    lfs f0, lbl_8027A75C(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A86C(r2)
    li r5, -0x4000
    lfs f1, lbl_8027A870(r2)
    li r6, 0x5000
    lfs f0, lbl_8027A874(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A878(r2)
    li r5, -0x4000
    lfs f1, lbl_8027A87C(r2)
    li r6, 0x5000
    lfs f0, lbl_8027A880(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
lbl_80122D98:
    lfs f0, lbl_8027A75C(r2)
    li r5, 0x0
    li r6, 0x5000
    stfs f0, 0x8(r1)
    stfs f0, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
lbl_80122DB4:
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x90(r4)
    cmplwi r0, 0x20
    bgt lbl_80123250
    lis r4, jumptable_80213898@ha
    slwi r0, r0, 2
    addi r4, r4, jumptable_80213898@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    lfs f2, lbl_8027A884(r2)
    li r5, 0x6000
    lfs f1, lbl_8027A888(r2)
    li r6, -0x1000
    lfs f0, lbl_8027A88C(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A890(r2)
    li r5, 0x6000
    lfs f1, lbl_8027A894(r2)
    li r6, -0x3000
    lfs f0, lbl_8027A898(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A89C(r2)
    li r5, 0x6000
    lfs f1, lbl_8027A784(r2)
    li r6, -0x3000
    lfs f0, lbl_8027A8A0(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A8A4(r2)
    li r5, 0x0
    lfs f1, lbl_8027A75C(r2)
    li r6, 0x3000
    lfs f0, lbl_8027A790(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A8A8(r2)
    li r5, 0x6000
    lfs f1, lbl_8027A8AC(r2)
    li r6, -0x3000
    lfs f0, lbl_8027A8B0(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A8B4(r2)
    li r5, 0x0
    lfs f1, lbl_8027A7A0(r2)
    li r6, 0x3000
    lfs f0, lbl_8027A8B8(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A8BC(r2)
    lis r4, 0x1
    lfs f1, lbl_8027A8C0(r2)
    addi r5, r4, -0x8000
    lfs f0, lbl_8027A8C4(r2)
    li r6, -0x3000
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A8C8(r2)
    lis r4, 0x1
    lfs f1, lbl_8027A8CC(r2)
    addi r5, r4, -0x8000
    lfs f0, lbl_8027A7BC(r2)
    li r6, -0x5000
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A884(r2)
    li r5, 0x6000
    lfs f1, lbl_8027A8D0(r2)
    li r6, -0x1000
    lfs f0, lbl_8027A88C(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A890(r2)
    li r5, 0x6000
    lfs f1, lbl_8027A894(r2)
    li r6, -0x3000
    lfs f0, lbl_8027A898(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A89C(r2)
    li r5, 0x6000
    lfs f1, lbl_8027A784(r2)
    li r6, -0x3000
    lfs f0, lbl_8027A8A0(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A8A4(r2)
    li r5, 0x0
    lfs f1, lbl_8027A75C(r2)
    li r6, 0x3000
    lfs f0, lbl_8027A790(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A8A8(r2)
    li r5, 0x6000
    lfs f1, lbl_8027A8AC(r2)
    li r6, -0x3000
    lfs f0, lbl_8027A8B0(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A8D4(r2)
    li r5, 0x0
    lfs f1, lbl_8027A7A0(r2)
    li r6, 0x3000
    lfs f0, lbl_8027A8D8(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A8DC(r2)
    li r5, 0x6000
    lfs f1, lbl_8027A7D0(r2)
    li r6, -0x1000
    lfs f0, lbl_8027A8E0(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A8E4(r2)
    lis r4, 0x1
    lfs f1, lbl_8027A75C(r2)
    addi r5, r4, -0x8000
    lfs f0, lbl_8027A8E8(r2)
    li r6, -0x3000
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A7E4(r2)
    li r5, 0x4000
    lfs f1, lbl_8027A7E8(r2)
    li r6, 0x1000
    lfs f0, lbl_8027A794(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A7C4(r2)
    li r5, -0x38e3
    lfs f1, lbl_8027A8EC(r2)
    li r6, 0x7000
    lfs f0, lbl_8027A8F0(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f1, lbl_8027A75C(r2)
    lis r4, 0x1
    lfs f0, lbl_8027A8F4(r2)
    addi r5, r4, -0x8000
    stfs f1, 0x8(r1)
    li r6, -0x5000
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A8F8(r2)
    lis r4, 0x1
    lfs f1, lbl_8027A8FC(r2)
    addi r5, r4, -0x8000
    lfs f0, lbl_8027A900(r2)
    li r6, -0x5000
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A75C(r2)
    lis r4, 0x1
    lfs f1, lbl_8027A904(r2)
    addi r5, r4, -0x8000
    lfs f0, lbl_8027A908(r2)
    li r6, -0x5000
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A90C(r2)
    li r5, 0x5555
    lfs f1, lbl_8027A75C(r2)
    li r6, -0x3000
    lfs f0, lbl_8027A910(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A914(r2)
    li r5, 0x38e3
    lfs f1, lbl_8027A918(r2)
    li r6, 0x1000
    lfs f0, lbl_8027A91C(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A920(r2)
    li r5, 0x4000
    lfs f1, lbl_8027A924(r2)
    li r6, -0x3000
    lfs f0, lbl_8027A928(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A92C(r2)
    li r5, 0x4000
    lfs f1, lbl_8027A838(r2)
    li r6, -0x3000
    lfs f0, lbl_8027A930(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A934(r2)
    li r5, 0x4000
    lfs f1, lbl_8027A844(r2)
    li r6, -0x3000
    lfs f0, lbl_8027A938(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A93C(r2)
    li r5, 0x4000
    lfs f1, lbl_8027A940(r2)
    li r6, -0x3000
    lfs f0, lbl_8027A944(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A948(r2)
    li r5, 0x5555
    lfs f1, lbl_8027A94C(r2)
    li r6, -0x3000
    lfs f0, lbl_8027A950(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A954(r2)
    li r5, 0x4000
    lfs f1, lbl_8027A958(r2)
    li r6, -0x3000
    lfs f0, lbl_8027A75C(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A95C(r2)
    li r5, 0x5555
    lfs f1, lbl_8027A960(r2)
    li r6, -0x3000
    lfs f0, lbl_8027A964(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
    lfs f2, lbl_8027A968(r2)
    li r5, 0x4000
    lfs f1, lbl_8027A96C(r2)
    li r6, 0x5000
    lfs f0, lbl_8027A970(r2)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
lbl_80123250:
    lfs f0, lbl_8027A75C(r2)
    li r5, 0x0
    li r6, 0x5000
    stfs f0, 0x8(r1)
    stfs f0, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80123284
lbl_8012326C:
    lfs f0, lbl_8027A75C(r2)
    li r5, 0x0
    li r6, 0x0
    stfs f0, 0x8(r1)
    stfs f0, 0xc(r1)
    stfs f0, 0x10(r1)
lbl_80123284:
    lis r4, lbl_8022342C@ha
    lfs f2, 0x8(r1)
    addi r7, r4, lbl_8022342C@l
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    li r0, 0x0
    stw r5, 0x64(r7)
    li r4, 0x800
    li r5, 0x1
    stw r6, 0x68(r7)
    stfs f2, 0xaf0(r7)
    stfs f1, 0xaf4(r7)
    stfs f0, 0xaf8(r7)
    stw r3, 0x860(r7)
    lwz r6, 0x4(r3)
    li r3, 0x10
    addi r6, r6, 0x1
    stw r0, 0x58(r7)
    stw r6, 0x54(r7)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_801232E4() {
    nofralloc
    blr
}

asm void fn_801232E8() {
    nofralloc
    blr
}

asm void fn_801232EC() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    mr r30, r5
    stw r29, 0x24(r1)
    lwz r29, 0x954(r4)
    cmplwi r29, 0x0
    bne lbl_80123318
    lwz r29, 0x40(r4)
lbl_80123318:
    lis r3, lbl_8022342C@ha
    lwz r0, 0x0(r30)
    addi r3, r3, lbl_8022342C@l
    li r6, -0x1
    stw r0, 0x60(r3)
    stw r4, 0x860(r3)
    lwz r3, 0x114(r29)
    lwz r5, 0x4(r30)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    lfs f1, 0xc(r3)
    addi r31, r4, lbl_8022342C@l
    lfs f0, lbl_8027A978(r2)
    stfs f1, 0xae0(r31)
    lfs f1, 0x1c(r3)
    stfs f1, 0xae4(r31)
    lfs f1, 0x2c(r3)
    li r3, 0x0
    stfs f1, 0xae8(r31)
    stfs f0, 0xae0(r31)
    stfs f0, 0xae4(r31)
    stfs f0, 0xae8(r31)
    bl fn_80062090
    lis r3, lbl_8022342C@ha
    addi r6, r3, lbl_8022342C@l
    stfs f1, 0xae4(r6)
    lwz r3, 0x114(r29)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_801233AC
    lwz r0, 0x8(r30)
    lwz r3, 0x1b0(r29)
    slwi r0, r0, 4
    add r0, r3, r0
    neg r8, r0
    b lbl_801233BC
lbl_801233AC:
    lwz r0, 0x8(r30)
    lwz r3, 0x1b0(r29)
    slwi r0, r0, 4
    subf r8, r3, r0
lbl_801233BC:
    lwz r0, 0xc(r30)
    lis r5, 0x4330
    lis r4, lbl_8022342C@ha
    xoris r3, r8, 0x8000
    slwi r7, r0, 4
    stw r3, 0x14(r1)
    subi r7, r7, 0x4000
    addi r9, r4, lbl_8022342C@l
    xoris r4, r7, 0x8000
    lfs f0, lbl_8027A978(r2)
    stw r4, 0xc(r1)
    addi r0, r8, 0x2
    srawi r7, r0, 2
    lfd f3, lbl_8027A980(r2)
    stw r5, 0x8(r1)
    addi r0, r7, 0x1000
    rlwinm r8, r0, 2, 16, 29
    lfs f4, lbl_8027A97C(r2)
    lfd f1, 0x8(r1)
    rlwinm r7, r7, 2, 16, 29
    stw r5, 0x10(r1)
    li r0, 0x2
    fsubs f2, f1, f3
    lwz r10, lbl_8027703C(r13)
    lfd f1, 0x10(r1)
    li r3, 0x10
    stfs f0, 0xaf8(r9)
    li r4, 0x800
    fsubs f0, f1, f3
    lfs f8, 0xae0(r31)
    fmuls f2, f4, f2
    lfs f3, 0xae4(r6)
    li r5, 0x1
    fmuls f0, f4, f0
    stfs f2, 0xaf0(r9)
    lfs f2, 0xae8(r9)
    stfs f0, 0xaf4(r9)
    lfs f0, 0x10(r30)
    stfs f0, 0x460(r9)
    lfsx f0, r10, r7
    lfs f5, 0x1c(r30)
    lfsx f6, r10, r8
    fneg f1, f0
    fmuls f4, f5, f0
    lfs f7, 0x14(r30)
    fmuls f0, f5, f6
    fmadds f4, f7, f6, f4
    fmadds f0, f7, f1, f0
    fadds f1, f8, f4
    fadds f0, f2, f0
    stfs f1, 0xae0(r31)
    lfs f1, 0x18(r30)
    fadds f1, f3, f1
    stfs f0, 0xae8(r9)
    stw r0, 0x58(r9)
    stfs f1, 0xae4(r6)
    bl TskSendMsgTOT
    lwz r0, 0x34(r1)
    addi r3, r30, 0x20
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_801234C0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r3, r3, lbl_8022342C@l
    stw r31, 0xc(r1)
    mr r31, r5
    stw r4, 0x860(r3)
    mr r3, r4
    bl fn_8004F570
    lis r4, lbl_8022342C@ha
    li r0, 0x1
    addi r6, r4, lbl_8022342C@l
    li r4, 0x800
    stw r3, 0x864(r6)
    li r3, 0x10
    li r5, 0x1
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80123524() {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    stw r0, 0x84(r1)
    addi r3, r1, 0x38
    stw r31, 0x7c(r1)
    stw r30, 0x78(r1)
    mr r30, r5
    stw r29, 0x74(r1)
    mr r29, r4
    bl PSMTXIdentity
    lwz r0, 0x0(r30)
    addi r3, r1, 0x8
    lwz r6, lbl_8027703C(r13)
    li r4, 0x59
    slwi r5, r0, 4
    addi r0, r5, 0x2
    srawi r5, r0, 2
    addi r0, r5, 0x1000
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x38
    addi r3, r1, 0x8
    mr r5, r4
    bl PSMTXConcat
    lis r4, lbl_8022342C@ha
    addi r3, r1, 0x38
    addi r4, r4, lbl_8022342C@l
    addi r31, r4, 0x960
    mr r4, r31
    bl PSMTXCopy
    lis r3, lbl_8022342C@ha
    li r0, 0x0
    addi r6, r3, lbl_8022342C@l
    li r3, 0x10
    stw r31, 0x864(r6)
    li r4, 0x800
    li r5, 0x1
    stw r29, 0x860(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x84(r1)
    addi r3, r30, 0x4
    lwz r31, 0x7c(r1)
    lwz r30, 0x78(r1)
    lwz r29, 0x74(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void fn_801235F0() {
    nofralloc
    blr
}

asm void fn_801235F4() {
    nofralloc
    blr
}

asm void fn_801235F8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r6, r3, lbl_8022342C@l
    li r0, 0x7
    li r3, 0x10
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r7, 0x0(r5)
    li r5, 0x1
    stw r4, 0x860(r6)
    li r4, 0x800
    stw r7, 0x64(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0x4
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80123650() {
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
    bne lbl_80123680
    lwz r31, 0x40(r29)
lbl_80123680:
    lwz r3, 0x114(r31)
    li r6, -0x1
    lwz r5, 0x0(r30)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    li r0, 0x6
    addi r6, r4, lbl_8022342C@l
    li r4, 0x800
    stw r3, 0x868(r6)
    li r3, 0x10
    li r5, 0x1
    stw r29, 0x860(r6)
    stw r31, 0x864(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r30, 0x4
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_801236E0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r6, r3, lbl_8022342C@l
    li r0, 0x5
    li r3, 0x10
    stw r31, 0xc(r1)
    mr r31, r5
    li r5, 0x1
    stw r4, 0x860(r6)
    li r4, 0x800
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80123730() {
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
    bne lbl_80123760
    lwz r31, 0x40(r29)
lbl_80123760:
    lwz r3, 0x114(r31)
    li r6, -0x1
    lwz r5, 0x0(r30)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    lfd f1, lbl_8027A988(r2)
    addi r7, r4, lbl_8022342C@l
    li r0, 0x4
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

asm void fn_801237F4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r6, r3, lbl_8022342C@l
    li r0, 0x3
    li r3, 0x10
    stw r31, 0xc(r1)
    mr r31, r5
    li r5, 0x1
    stw r4, 0x860(r6)
    li r4, 0x800
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80123844() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r6, -0x1
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    stw r30, 0x8(r1)
    mr r30, r4
    lwz r3, 0x114(r4)
    lwz r5, 0x0(r5)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    li r0, 0x2
    addi r6, r4, lbl_8022342C@l
    li r4, 0x800
    stw r3, 0x864(r6)
    li r3, 0x10
    li r5, 0x1
    stw r30, 0x860(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0x4
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801238B8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r6, -0x1
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    stw r30, 0x8(r1)
    mr r30, r4
    lwz r3, 0x114(r4)
    lwz r5, 0x4(r5)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    addi r4, r4, lbl_8022342C@l
    stw r3, 0x864(r4)
    lwz r0, 0x8(r31)
    stw r0, 0x64(r4)
    lwz r0, 0x0(r31)
    cmpwi r0, 0x0
    bne lbl_80123930
    lwz r3, 0x114(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80123924
    li r0, 0x1
    stw r0, 0x68(r4)
    b lbl_80123954
lbl_80123924:
    li r0, 0x0
    stw r0, 0x68(r4)
    b lbl_80123954
lbl_80123930:
    lwz r3, 0x114(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8012394C
    li r0, 0x0
    stw r0, 0x68(r4)
    b lbl_80123954
lbl_8012394C:
    li r0, 0x1
    stw r0, 0x68(r4)
lbl_80123954:
    lis r3, lbl_8022342C@ha
    li r0, 0x1
    addi r6, r3, lbl_8022342C@l
    li r3, 0x10
    stw r30, 0x860(r6)
    li r4, 0x800
    li r5, 0x1
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0xc
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80123994() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r3, r3, lbl_8022342C@l
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r0, 0x0(r5)
    stw r0, 0x64(r3)
    lwz r7, 0x954(r4)
    cmplwi r7, 0x0
    bne lbl_801239C8
    lwz r7, 0x40(r4)
lbl_801239C8:
    lis r3, lbl_8022342C@ha
    li r0, 0x0
    addi r6, r3, lbl_8022342C@l
    li r3, 0x10
    stw r4, 0x860(r6)
    li r4, 0x800
    li r5, 0x1
    stw r7, 0x864(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0x4
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void call_zz_80128e34_1() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_80128E34
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void call_zz_80128e78_1() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_80128E78
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80123A48() {
    nofralloc
    blr
}

asm void fn_80123A4C() {
    nofralloc
    blr
}

asm void fn_80123A50() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x24(r1)
    addi r3, r3, lbl_8022342C@l
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r4, 0x860(r3)
    lwz r0, 0x0(r5)
    stw r0, 0x60(r3)
    lwz r0, 0x4(r5)
    stw r0, 0x64(r3)
    lwz r3, 0x114(r4)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80123AA8
    lwz r0, 0x8(r31)
    lwz r3, 0x1b0(r4)
    slwi r0, r0, 4
    add r0, r3, r0
    neg r7, r0
    b lbl_80123AB8
lbl_80123AA8:
    lwz r0, 0x8(r31)
    lwz r3, 0x1b0(r4)
    slwi r0, r0, 4
    subf r7, r3, r0
lbl_80123AB8:
    lwz r0, 0xc(r31)
    lis r5, 0x4330
    xoris r3, r7, 0x8000
    lis r4, lbl_8022342C@ha
    slwi r6, r0, 4
    stw r3, 0x14(r1)
    subi r6, r6, 0x4000
    addi r8, r4, lbl_8022342C@l
    xoris r6, r6, 0x8000
    stw r5, 0x10(r1)
    addi r0, r7, 0x2
    lfd f3, lbl_8027A998(r2)
    stw r5, 0x8(r1)
    srawi r7, r0, 2
    lfd f1, 0x10(r1)
    addi r0, r7, 0x1000
    stw r6, 0xc(r1)
    rlwinm r6, r7, 2, 16, 29
    rlwinm r7, r0, 2, 16, 29
    lfs f4, lbl_8027A990(r2)
    lfd f0, 0x8(r1)
    li r0, 0x10
    lwz r9, lbl_8027703C(r13)
    li r3, 0x10
    fsubs f2, f0, f3
    lfs f0, lbl_8027A994(r2)
    li r4, 0x800
    li r5, 0x1
    stfs f0, 0xaf8(r8)
    fsubs f0, f1, f3
    fmuls f2, f4, f2
    fmuls f0, f4, f0
    stfs f2, 0xaf0(r8)
    stfs f0, 0xaf4(r8)
    lfs f0, 0x10(r31)
    stfs f0, 0x460(r8)
    lfsx f0, r9, r6
    lfs f3, 0x1c(r31)
    lfsx f4, r9, r7
    fneg f1, f0
    fmuls f2, f3, f0
    lfs f5, 0x14(r31)
    fmuls f0, f3, f4
    fmadds f2, f5, f4, f2
    fmadds f0, f5, f1, f0
    stfs f2, 0xae0(r8)
    lfs f1, 0x18(r31)
    stfs f1, 0xae4(r8)
    stfs f0, 0xae8(r8)
    stw r0, 0x58(r8)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r31, 0x20
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80123B9C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r10, 0x954(r4)
    cmplwi r10, 0x0
    bne lbl_80123BC0
    lwz r10, 0x40(r4)
lbl_80123BC0:
    lis r3, lbl_8022342C@ha
    li r8, 0x9c
    addi r9, r3, lbl_8022342C@l
    li r7, 0x0
    li r6, 0x400
    stw r4, 0x860(r9)
    lfs f0, lbl_8027A994(r2)
    li r0, 0xd
    stw r10, 0x864(r9)
    li r3, 0x10
    li r4, 0x800
    li r5, 0x1
    stw r8, 0x60(r9)
    stw r7, 0x64(r9)
    stw r6, 0x68(r9)
    lfs f1, 0x8(r31)
    stfs f1, 0x460(r9)
    stfs f0, 0xae0(r9)
    stfs f0, 0xae4(r9)
    stfs f0, 0xae8(r9)
    lwz r6, 0x0(r31)
    stw r6, 0x6c(r9)
    lwz r6, 0x4(r31)
    stw r6, 0x70(r9)
    stw r0, 0x58(r9)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0xc
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80123C40() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r10, 0x954(r4)
    cmplwi r10, 0x0
    bne lbl_80123C64
    lwz r10, 0x40(r4)
lbl_80123C64:
    lis r3, lbl_8022342C@ha
    li r8, 0x3
    addi r9, r3, lbl_8022342C@l
    li r7, 0x0
    li r6, 0x400
    stw r4, 0x860(r9)
    lfs f0, lbl_8027A994(r2)
    li r0, 0xc
    stw r10, 0x864(r9)
    li r3, 0x10
    li r4, 0x800
    li r5, 0x1
    stw r8, 0x60(r9)
    stw r7, 0x64(r9)
    stw r6, 0x68(r9)
    lfs f1, 0x4(r31)
    stfs f1, 0x460(r9)
    stfs f0, 0xae0(r9)
    stfs f0, 0xae4(r9)
    stfs f0, 0xae8(r9)
    lwz r6, 0x0(r31)
    stw r6, 0x6c(r9)
    stw r0, 0x58(r9)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0x8
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80123CDC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r10, 0x954(r4)
    cmplwi r10, 0x0
    bne lbl_80123D00
    lwz r10, 0x40(r4)
lbl_80123D00:
    lis r3, lbl_8022342C@ha
    lfs f2, lbl_8027A9A0(r2)
    addi r9, r3, lbl_8022342C@l
    lfs f1, lbl_8027A994(r2)
    lfs f0, lbl_8027A9A4(r2)
    li r8, 0x3
    li r7, 0x0
    li r6, 0x400
    stw r4, 0x860(r9)
    li r0, 0xb
    li r3, 0x10
    li r4, 0x800
    stw r10, 0x864(r9)
    li r5, 0x1
    stw r8, 0x60(r9)
    stw r7, 0x64(r9)
    stw r6, 0x68(r9)
    stfs f2, 0x460(r9)
    stfs f1, 0xae0(r9)
    stfs f1, 0xae4(r9)
    stfs f0, 0xae8(r9)
    lwz r6, 0x0(r31)
    stw r6, 0x6c(r9)
    lwz r6, 0x4(r31)
    stw r6, 0x70(r9)
    lwz r6, 0x8(r31)
    stw r6, 0x74(r9)
    stw r0, 0x58(r9)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0xc
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80123D8C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r0, 0x0(r5)
    cmplwi r0, 0x0
    bne lbl_80123DB4
    mr r6, r4
    b lbl_80123DC4
lbl_80123DB4:
    lwz r6, 0x954(r4)
    cmplwi r6, 0x0
    bne lbl_80123DC4
    lwz r6, 0x40(r4)
lbl_80123DC4:
    lis r3, lbl_8022342C@ha
    li r0, 0xa
    addi r7, r3, lbl_8022342C@l
    li r3, 0x10
    stw r4, 0x860(r7)
    li r4, 0x800
    li r5, 0x1
    stw r6, 0x864(r7)
    lwz r6, 0x4(r31)
    stw r6, 0x60(r7)
    lwz r6, 0x8(r31)
    stw r6, 0x64(r7)
    lwz r6, 0xc(r31)
    stw r6, 0x68(r7)
    lfs f0, 0x10(r31)
    stfs f0, 0x460(r7)
    lwz r6, 0x14(r31)
    stw r6, 0x6c(r7)
    lfs f2, 0x20(r31)
    lfs f1, 0x1c(r31)
    lfs f0, 0x18(r31)
    stfs f0, 0xae0(r7)
    stfs f1, 0xae4(r7)
    stfs f2, 0xae8(r7)
    stw r0, 0x58(r7)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0x24
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80123E44() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r10, 0x954(r4)
    cmplwi r10, 0x0
    bne lbl_80123E68
    lwz r10, 0x40(r4)
lbl_80123E68:
    lis r3, lbl_8022342C@ha
    li r8, 0x3
    addi r9, r3, lbl_8022342C@l
    li r7, 0x0
    li r6, 0x400
    stw r4, 0x860(r9)
    lfs f0, lbl_8027A994(r2)
    li r0, 0x9
    stw r10, 0x864(r9)
    li r3, 0x10
    li r4, 0x800
    li r5, 0x1
    stw r8, 0x60(r9)
    stw r7, 0x64(r9)
    stw r6, 0x68(r9)
    lfs f1, 0x8(r31)
    stfs f1, 0x460(r9)
    stfs f0, 0xae0(r9)
    stfs f0, 0xae4(r9)
    stfs f0, 0xae8(r9)
    lwz r6, 0x0(r31)
    stw r6, 0x6c(r9)
    lwz r6, 0x4(r31)
    stw r6, 0x70(r9)
    stw r0, 0x58(r9)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0xc
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80123EE8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r7, 0x954(r4)
    cmplwi r7, 0x0
    bne lbl_80123F0C
    lwz r7, 0x40(r4)
lbl_80123F0C:
    lwz r6, 0x0(r31)
    cmpwi r6, 0x9c
    bne lbl_80123F70
    lis r3, lbl_8022342C@ha
    lfs f1, lbl_8027A9A0(r2)
    addi r5, r3, lbl_8022342C@l
    lfs f0, lbl_8027A994(r2)
    li r3, 0x0
    li r0, 0x400
    stw r4, 0x860(r5)
    stw r4, 0x864(r5)
    stw r6, 0x60(r5)
    stw r3, 0x64(r5)
    stw r0, 0x68(r5)
    stfs f1, 0x460(r5)
    stfs f0, 0xae0(r5)
    stfs f0, 0xae4(r5)
    stfs f0, 0xae8(r5)
    lwz r0, 0x4(r31)
    stw r0, 0x6c(r5)
    lfs f0, 0x8(r31)
    stfs f0, 0x464(r5)
    lfs f0, 0xc(r31)
    stfs f0, 0x468(r5)
    b lbl_80123FC4
lbl_80123F70:
    lis r3, lbl_8022342C@ha
    lfs f1, lbl_8027A9A0(r2)
    addi r5, r3, lbl_8022342C@l
    lfs f0, lbl_8027A994(r2)
    li r3, 0x0
    li r0, 0x400
    stw r4, 0x860(r5)
    stw r7, 0x864(r5)
    stw r6, 0x60(r5)
    stw r3, 0x64(r5)
    stw r0, 0x68(r5)
    stfs f1, 0x460(r5)
    stfs f0, 0xae0(r5)
    stfs f0, 0xae4(r5)
    stfs f0, 0xae8(r5)
    lwz r0, 0x4(r31)
    stw r0, 0x6c(r5)
    lfs f0, 0x8(r31)
    stfs f0, 0x464(r5)
    lfs f0, 0xc(r31)
    stfs f0, 0x468(r5)
lbl_80123FC4:
    lis r3, lbl_8022342C@ha
    li r0, 0x8
    addi r4, r3, lbl_8022342C@l
    li r3, 0x10
    stw r0, 0x58(r4)
    li r4, 0x800
    li r5, 0x1
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0x10
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80123FFC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r10, 0x954(r4)
    cmplwi r10, 0x0
    bne lbl_80124020
    lwz r10, 0x40(r4)
lbl_80124020:
    lis r3, lbl_8022342C@ha
    li r8, 0x9c
    addi r9, r3, lbl_8022342C@l
    li r7, 0x0
    li r6, 0x400
    stw r4, 0x860(r9)
    lfs f0, lbl_8027A994(r2)
    li r0, 0x7
    stw r10, 0x864(r9)
    li r3, 0x10
    li r4, 0x800
    li r5, 0x1
    stw r8, 0x60(r9)
    stw r7, 0x64(r9)
    stw r6, 0x68(r9)
    lfs f1, 0x8(r31)
    stfs f1, 0x460(r9)
    stfs f0, 0xae0(r9)
    stfs f0, 0xae4(r9)
    stfs f0, 0xae8(r9)
    lwz r6, 0x0(r31)
    stw r6, 0x6c(r9)
    lwz r6, 0x4(r31)
    stw r6, 0x70(r9)
    stw r0, 0x58(r9)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0xc
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801240A0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r6, 0x954(r4)
    cmplwi r6, 0x0
    bne lbl_801240C4
    lwz r6, 0x40(r4)
lbl_801240C4:
    lis r3, lbl_8022342C@ha
    li r0, 0x6
    addi r7, r3, lbl_8022342C@l
    li r3, 0x10
    stw r4, 0x860(r7)
    li r4, 0x800
    li r5, 0x1
    stw r6, 0x864(r7)
    lwz r6, 0x0(r31)
    stw r6, 0x60(r7)
    lwz r6, 0x4(r31)
    stw r6, 0x64(r7)
    lwz r6, 0x8(r31)
    stw r6, 0x68(r7)
    lfs f0, 0xc(r31)
    stfs f0, 0x460(r7)
    lwz r6, 0x10(r31)
    stw r6, 0x6c(r7)
    lwz r6, 0x14(r31)
    stw r6, 0x70(r7)
    lfs f2, 0x20(r31)
    lfs f1, 0x1c(r31)
    lfs f0, 0x18(r31)
    stfs f0, 0xae0(r7)
    stfs f1, 0xae4(r7)
    stfs f2, 0xae8(r7)
    stw r0, 0x58(r7)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0x24
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8012414C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r6, 0x954(r4)
    cmplwi r6, 0x0
    bne lbl_80124170
    lwz r6, 0x40(r4)
lbl_80124170:
    lwz r0, 0x0(r31)
    cmpwi r0, 0x9c
    bne lbl_801241C4
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    stw r4, 0x860(r3)
    stw r4, 0x864(r3)
    stw r0, 0x60(r3)
    lwz r0, 0x4(r31)
    stw r0, 0x64(r3)
    lwz r0, 0x8(r31)
    stw r0, 0x68(r3)
    lfs f0, 0xc(r31)
    stfs f0, 0x460(r3)
    lwz r0, 0x10(r31)
    stw r0, 0x6c(r3)
    lwz r0, 0x14(r31)
    stw r0, 0x70(r3)
    lwz r0, 0x18(r31)
    stw r0, 0x74(r3)
    b lbl_80124208
lbl_801241C4:
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    stw r4, 0x860(r3)
    stw r6, 0x864(r3)
    stw r0, 0x60(r3)
    lwz r0, 0x4(r31)
    stw r0, 0x64(r3)
    lwz r0, 0x8(r31)
    stw r0, 0x68(r3)
    lfs f0, 0xc(r31)
    stfs f0, 0x460(r3)
    lwz r0, 0x10(r31)
    stw r0, 0x6c(r3)
    lwz r0, 0x14(r31)
    stw r0, 0x70(r3)
    lwz r0, 0x18(r31)
    stw r0, 0x74(r3)
lbl_80124208:
    lis r3, lbl_8022342C@ha
    li r0, 0x5
    addi r4, r3, lbl_8022342C@l
    li r3, 0x10
    stw r0, 0x58(r4)
    li r4, 0x800
    li r5, 0x1
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0x1c
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80124240() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r8, 0x954(r4)
    cmplwi r8, 0x0
    bne lbl_80124264
    lwz r8, 0x40(r4)
lbl_80124264:
    lis r3, lbl_8022342C@ha
    li r7, 0x0
    addi r9, r3, lbl_8022342C@l
    li r6, 0x400
    stw r4, 0x860(r9)
    li r0, 0x4
    li r3, 0x10
    li r4, 0x800
    stw r8, 0x864(r9)
    li r5, 0x1
    lwz r8, 0x0(r31)
    stw r8, 0x60(r9)
    lfs f0, 0x4(r31)
    stfs f0, 0x460(r9)
    stw r7, 0x64(r9)
    stw r6, 0x68(r9)
    lwz r6, 0x8(r31)
    stw r6, 0x6c(r9)
    lwz r6, 0xc(r31)
    stw r6, 0x70(r9)
    lwz r6, 0x10(r31)
    stw r6, 0x74(r9)
    lfs f2, 0x1c(r31)
    lfs f1, 0x18(r31)
    lfs f0, 0x14(r31)
    stfs f0, 0xae0(r9)
    stfs f1, 0xae4(r9)
    stfs f2, 0xae8(r9)
    stw r0, 0x58(r9)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0x20
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801242F4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r6, 0x954(r4)
    cmplwi r6, 0x0
    bne lbl_80124318
    lwz r6, 0x40(r4)
lbl_80124318:
    lis r3, lbl_8022342C@ha
    li r0, 0x9c
    addi r3, r3, lbl_8022342C@l
    stw r4, 0x860(r3)
    stw r6, 0x864(r3)
    stw r0, 0x60(r3)
    bl HSD_Rand
    clrlwi r0, r3, 16
    lis r3, lbl_8022342C@ha
    mulli r0, r0, 0xf00
    addi r3, r3, lbl_8022342C@l
    srawi r0, r0, 16
    addze r0, r0
    stw r0, 0x64(r3)
    bl HSD_Rand
    rlwinm r0, r3, 11, 5, 20
    lis r3, lbl_8022342C@ha
    srawi r0, r0, 16
    lfs f1, lbl_8027A9A0(r2)
    addi r7, r3, lbl_8022342C@l
    lfs f0, lbl_8027A994(r2)
    addze r3, r0
    stfs f1, 0x460(r7)
    li r0, 0x3
    li r4, 0x800
    stw r3, 0x68(r7)
    li r3, 0x10
    li r5, 0x1
    stfs f0, 0xae0(r7)
    stfs f0, 0xae4(r7)
    stfs f0, 0xae8(r7)
    lwz r6, 0x0(r31)
    stw r6, 0x6c(r7)
    lwz r6, 0x4(r31)
    stw r6, 0x70(r7)
    stw r0, 0x58(r7)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0x8
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801243C4() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    lwz r7, 0x954(r4)
    cmplwi r7, 0x0
    bne lbl_801243E8
    lwz r7, 0x40(r4)
lbl_801243E8:
    lis r3, lbl_8022342C@ha
    li r5, 0x9c
    addi r6, r3, lbl_8022342C@l
    li r3, 0x0
    li r0, 0x400
    stw r4, 0x860(r6)
    stw r7, 0x864(r6)
    stw r5, 0x60(r6)
    stw r3, 0x64(r6)
    stw r0, 0x68(r6)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xc(r1)
    lis r3, lbl_8022342C@ha
    lfd f2, lbl_8027A998(r2)
    addi r7, r3, lbl_8022342C@l
    stw r0, 0x8(r1)
    li r0, 0x2
    lfs f0, lbl_8027A994(r2)
    li r3, 0x10
    lfd f1, 0x8(r1)
    li r4, 0x800
    lfd f3, lbl_8027A9B0(r2)
    li r5, 0x1
    fsub f4, f1, f2
    lfd f2, lbl_8027A9B8(r2)
    lfd f1, lbl_8027A9A8(r2)
    stfs f0, 0xae0(r7)
    fmul f3, f3, f4
    stfs f0, 0xae4(r7)
    stfs f0, 0xae8(r7)
    fdiv f0, f3, f2
    fadd f0, f1, f0
    frsp f0, f0
    stfs f0, 0x460(r7)
    lwz r6, 0x0(r31)
    stw r6, 0x6c(r7)
    lwz r6, 0x4(r31)
    stw r6, 0x70(r7)
    stw r0, 0x58(r7)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r31, 0x8
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_801244A8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    lwz r6, 0x954(r4)
    cmplwi r6, 0x0
    bne lbl_801244CC
    lwz r6, 0x40(r4)
lbl_801244CC:
    lis r3, lbl_8022342C@ha
    li r0, 0x9c
    addi r3, r3, lbl_8022342C@l
    stw r4, 0x860(r3)
    stw r6, 0x864(r3)
    stw r0, 0x60(r3)
    bl HSD_Rand
    clrlwi r0, r3, 16
    lis r3, lbl_8022342C@ha
    mulli r0, r0, 0xf00
    addi r3, r3, lbl_8022342C@l
    srawi r0, r0, 16
    addze r0, r0
    stw r0, 0x64(r3)
    bl HSD_Rand
    rlwinm r0, r3, 11, 5, 20
    lis r3, lbl_8022342C@ha
    srawi r0, r0, 16
    addze r0, r0
    addi r3, r3, lbl_8022342C@l
    stw r0, 0x68(r3)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xc(r1)
    lis r3, lbl_8022342C@ha
    lfd f2, lbl_8027A998(r2)
    addi r7, r3, lbl_8022342C@l
    stw r0, 0x8(r1)
    li r0, 0x1
    lfs f0, lbl_8027A994(r2)
    li r3, 0x10
    lfd f1, 0x8(r1)
    li r4, 0x800
    lfd f3, lbl_8027A9B0(r2)
    li r5, 0x1
    fsub f4, f1, f2
    lfd f2, lbl_8027A9B8(r2)
    lfd f1, lbl_8027A9A8(r2)
    stfs f0, 0xae0(r7)
    fmul f3, f3, f4
    stfs f0, 0xae4(r7)
    stfs f0, 0xae8(r7)
    fdiv f0, f3, f2
    fadd f0, f1, f0
    frsp f0, f0
    stfs f0, 0x460(r7)
    lwz r6, 0x0(r31)
    stw r6, 0x6c(r7)
    lwz r6, 0x4(r31)
    stw r6, 0x70(r7)
    stw r0, 0x58(r7)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r31, 0x8
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_801245B8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r6, r3, lbl_8022342C@l
    li r0, 0xe
    li r3, 0x10
    stw r31, 0xc(r1)
    mr r31, r5
    li r5, 0x1
    stw r4, 0x860(r6)
    li r4, 0x800
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80124608() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    li r6, -0x1
    stw r0, 0x14(r1)
    addi r3, r3, lbl_8022342C@l
    stw r31, 0xc(r1)
    mr r31, r5
    stw r30, 0x8(r1)
    mr r30, r4
    lfs f0, 0x8(r5)
    stfs f0, 0xaf0(r3)
    stfs f0, 0xaf4(r3)
    stfs f0, 0xaf8(r3)
    lwz r3, 0x114(r4)
    lwz r5, 0x4(r5)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    li r0, 0xf
    addi r7, r4, lbl_8022342C@l
    li r4, 0x800
    stw r3, 0x864(r7)
    li r3, 0x10
    li r5, 0x1
    lwz r6, 0x0(r31)
    stw r6, 0x64(r7)
    lwz r6, 0xc(r31)
    stw r6, 0x68(r7)
    stw r30, 0x860(r7)
    stw r0, 0x58(r7)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0x10
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801246A4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r6, r3, lbl_8022342C@l
    li r0, 0x0
    li r3, 0x10
    stw r31, 0xc(r1)
    mr r31, r5
    li r5, 0x1
    stw r4, 0x860(r6)
    li r4, 0x800
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801246F4() {
    nofralloc
    blr
}

asm void fn_801246F8() {
    nofralloc
    blr
}

asm void fn_801246FC() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    li r6, -0x1
    stw r0, 0x24(r1)
    addi r3, r3, lbl_8022342C@l
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    stw r30, 0x860(r3)
    lwz r3, 0x114(r4)
    lwz r5, 0x0(r5)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    lfs f0, 0xc(r3)
    addi r6, r4, lbl_8022342C@l
    stfs f0, 0xae0(r6)
    lfs f0, 0x1c(r3)
    stfs f0, 0xae4(r6)
    lfs f0, 0x2c(r3)
    stfs f0, 0xae8(r6)
    lwz r3, 0x114(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80124780
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    add r0, r3, r0
    neg r8, r0
    b lbl_80124790
lbl_80124780:
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    subf r8, r3, r0
lbl_80124790:
    lwz r0, 0x8(r31)
    lis r5, 0x4330
    lis r4, lbl_8022342C@ha
    xoris r3, r8, 0x8000
    slwi r7, r0, 4
    stw r3, 0x14(r1)
    subi r7, r7, 0x4000
    addi r9, r4, lbl_8022342C@l
    xoris r4, r7, 0x8000
    lfs f0, lbl_8027A9C4(r2)
    stw r4, 0xc(r1)
    addi r0, r8, 0x2
    srawi r7, r0, 2
    lfd f3, lbl_8027A9C8(r2)
    stw r5, 0x8(r1)
    addi r0, r7, 0x1000
    rlwinm r8, r0, 2, 16, 29
    lfs f4, lbl_8027A9C0(r2)
    lfd f1, 0x8(r1)
    rlwinm r7, r7, 2, 16, 29
    stw r5, 0x10(r1)
    li r0, 0x6
    fsubs f2, f1, f3
    lwz r10, lbl_8027703C(r13)
    lfd f1, 0x10(r1)
    li r3, 0x10
    stfs f0, 0xaf8(r9)
    li r4, 0x800
    fsubs f0, f1, f3
    lfs f8, 0xae0(r6)
    fmuls f2, f4, f2
    lfs f3, 0xae4(r9)
    li r5, 0x1
    fmuls f0, f4, f0
    stfs f2, 0xaf0(r9)
    lfs f2, 0xae8(r9)
    stfs f0, 0xaf4(r9)
    lfs f0, 0xc(r31)
    stfs f0, 0x460(r9)
    lfsx f0, r10, r7
    lfs f5, 0x18(r31)
    lfsx f6, r10, r8
    fneg f1, f0
    fmuls f4, f5, f0
    lfs f7, 0x10(r31)
    fmuls f0, f5, f6
    fmadds f4, f7, f6, f4
    fmadds f0, f7, f1, f0
    fadds f1, f8, f4
    fadds f0, f2, f0
    stfs f1, 0xae0(r6)
    lfs f1, 0x14(r31)
    fadds f1, f3, f1
    stfs f0, 0xae8(r9)
    stw r0, 0x58(r9)
    stfs f1, 0xae4(r9)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r31, 0x1c
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80124890() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r6, r3, lbl_8022342C@l
    li r0, 0x5
    li r3, 0x10
    stw r31, 0xc(r1)
    mr r31, r5
    li r5, 0x1
    stw r4, 0x860(r6)
    li r4, 0x800
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801248E0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r6, -0x1
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    stw r30, 0x8(r1)
    mr r30, r4
    lwz r3, 0x114(r4)
    lwz r5, 0x0(r5)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    addi r4, r4, lbl_8022342C@l
    stw r3, 0x868(r4)
    lwz r7, 0x954(r30)
    cmplwi r7, 0x0
    bne lbl_8012492C
    lwz r7, 0x40(r30)
lbl_8012492C:
    lis r3, lbl_8022342C@ha
    li r0, 0x4
    addi r6, r3, lbl_8022342C@l
    li r3, 0x10
    stw r30, 0x860(r6)
    li r4, 0x800
    li r5, 0x1
    stw r7, 0x864(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0x4
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80124970() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r6, r3, lbl_8022342C@l
    li r0, 0x3
    li r3, 0x10
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r7, 0x0(r5)
    li r5, 0x1
    stw r4, 0x860(r6)
    li r4, 0x800
    stw r7, 0x64(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0x4
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801249C8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r6, r3, lbl_8022342C@l
    li r0, 0x2
    li r3, 0x10
    stw r31, 0xc(r1)
    mr r31, r5
    li r5, 0x1
    stw r4, 0x860(r6)
    li r4, 0x800
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80124A18() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r6, r3, lbl_8022342C@l
    li r0, 0x0
    li r3, 0x10
    stw r31, 0xc(r1)
    mr r31, r5
    li r5, 0x1
    stw r4, 0x860(r6)
    li r4, 0x800
    lfs f0, 0x0(r31)
    stfs f0, 0x460(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0x4
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void show_chakra_point_atk_hit_gfx() {
    nofralloc
    stwu r1, -0xb0(r1)
    mflr r0
    stw r0, 0xb4(r1)
    stfd f31, 0xa0(r1)
    psq_st f31, 0xa8(r1), 0, 0
    stmw r26, 0x88(r1)
    lwz r0, 0x130(r3)
    mr r28, r3
    mr r29, r4
    mr r30, r5
    rlwinm. r0, r0, 0, 25, 25
    bne lbl_80124D3C
    lis r3, lbl_80204DF0@ha
    lfs f31, lbl_8027A9D0(r2)
    addi r27, r3, lbl_80204DF0@l
    li r31, -0x1
    li r26, 0x0
lbl_80124AB4:
    lwz r3, 0x114(r29)
    li r6, -0x1
    lha r5, 0x0(r27)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lfs f3, 0xc(r3)
    lfs f0, 0x0(r30)
    lfs f2, 0x1c(r3)
    lfs f1, 0x2c(r3)
    fsubs f0, f3, f0
    stfs f3, 0x8(r1)
    addi r3, r1, 0x14
    stfs f0, 0x14(r1)
    lfs f0, 0x4(r30)
    stfs f2, 0xc(r1)
    fsubs f0, f2, f0
    stfs f1, 0x10(r1)
    stfs f0, 0x18(r1)
    lfs f0, 0x8(r30)
    fsubs f0, f1, f0
    stfs f0, 0x1c(r1)
    bl PSVECMag
    fcmpo cr0, f31, f1
    ble lbl_80124B1C
    lha r31, 0x0(r27)
    fmr f31, f1
lbl_80124B1C:
    addi r26, r26, 0x1
    addi r27, r27, 0x2
    cmpwi r26, 0x7
    blt lbl_80124AB4
    addi r3, r1, 0x50
    bl PSMTXIdentity
    lfs f1, lbl_8027A9D4(r2)
    addi r3, r1, 0x20
    fmr f2, f1
    stfs f1, 0x14(r1)
    fmr f3, f1
    stfs f1, 0x18(r1)
    stfs f1, 0x1c(r1)
    bl PSMTXScale
    addi r4, r1, 0x50
    addi r3, r1, 0x20
    mr r5, r4
    bl PSMTXConcat
    lis r3, 0x1
    lwz r4, 0x2c0(r28)
    addi r0, r3, -0x8000
    lwz r5, 0x1b0(r28)
    subf r3, r4, r0
    lwz r4, 0x2b8(r28)
    addi r0, r3, 0x2
    lwz r7, lbl_8027703C(r13)
    srawi r6, r0, 2
    add r5, r5, r4
    addi r0, r6, 0x1000
    addi r3, r1, 0x20
    rlwinm r4, r6, 2, 16, 29
    neg r27, r5
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r7, r4
    lfsx f2, r7, r0
    li r4, 0x58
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
    mr r5, r31
    li r6, -0x1
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    mr r29, r3
    addi r3, r1, 0x20
    lfs f1, 0xc(r29)
    lfs f2, 0x1c(r29)
    lfs f3, 0x2c(r29)
    stfs f1, 0x8(r1)
    stfs f2, 0xc(r1)
    stfs f3, 0x10(r1)
    bl PSMTXTrans
    addi r4, r1, 0x50
    addi r3, r1, 0x20
    mr r5, r4
    bl PSMTXConcat
    lis r4, lbl_8022342C@ha
    addi r3, r1, 0x50
    addi r4, r4, lbl_8022342C@l
    addi r27, r4, 0x960
    mr r4, r27
    bl PSMTXCopy
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    stw r27, 0x864(r3)
    lwz r0, 0x138(r28)
    andis. r0, r0, 0x421
    beq lbl_80124C7C
    stw r29, 0x868(r3)
    b lbl_80124C84
lbl_80124C7C:
    li r0, 0x0
    stw r0, 0x868(r3)
lbl_80124C84:
    lis r3, lbl_8022342C@ha
    li r0, 0x1
    addi r7, r3, lbl_8022342C@l
    li r3, 0x10
    stw r28, 0x860(r7)
    li r4, 0x800
    li r5, 0x1
    lwz r6, 0x4(r28)
    addi r6, r6, 0x1
    stw r0, 0x58(r7)
    stw r6, 0x54(r7)
    bl TskSendMsgTOT
    lwz r0, 0x888(r28)
    cmpwi r0, -0x1
    beq lbl_80124D3C
    lfs f1, lbl_8027A9C4(r2)
    li r3, 0x2
    fmr f2, f1
    fmr f3, f1
    bl fn_800878EC
    lfs f1, lbl_8027A9D8(r2)
    li r3, 0x3
    lfs f3, lbl_8027A9C4(r2)
    fmr f2, f1
    bl fn_800878EC
    lfs f1, lbl_8027A9DC(r2)
    li r3, 0x0
    lfs f3, lbl_8027A9C4(r2)
    fmr f2, f1
    bl fn_800878EC
    lfs f1, lbl_8027A9E0(r2)
    li r3, 0x1
    lfs f3, lbl_8027A9C4(r2)
    fmr f2, f1
    bl fn_800878EC
    li r3, 0x14
    bl fn_80087A28
    li r3, 0x0
    li r4, 0x38
    bl fn_80087A3C
    lfs f1, lbl_8027A9C4(r2)
    mr r3, r28
    mr r4, r30
    li r5, 0x14
    fmr f2, f1
    bl fn_801130D0
lbl_80124D3C:
    psq_l f31, 0xa8(r1), 0, 0
    lfd f31, 0xa0(r1)
    lmw r26, 0x88(r1)
    lwz r0, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void fn_80124D58() {
    nofralloc
    blr
}

asm void fn_80124D5C() {
    nofralloc
    blr
}

asm void fn_80124D60() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r6, -0x1
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    stw r30, 0x8(r1)
    mr r30, r4
    lwz r3, 0x114(r4)
    lwz r5, 0x0(r5)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    li r0, 0x1
    addi r6, r4, lbl_8022342C@l
    li r4, 0x800
    stw r3, 0x864(r6)
    li r3, 0x10
    li r5, 0x1
    lfs f0, 0x4(r31)
    stfs f0, 0xaf0(r6)
    stfs f0, 0xaf4(r6)
    stfs f0, 0xaf8(r6)
    stw r30, 0x860(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0x8
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80124DE4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r6, r3, lbl_8022342C@l
    li r0, 0x0
    li r3, 0x10
    stw r31, 0xc(r1)
    mr r31, r5
    li r5, 0x1
    stw r4, 0x860(r6)
    li r4, 0x800
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80124E34() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    mr r5, r4
    li r6, -0x1
    stw r0, 0x24(r1)
    stfd f31, 0x18(r1)
    fmr f31, f1
    stw r31, 0x14(r1)
    mr r31, r3
    lwz r3, 0x114(r3)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    li r0, 0x1
    addi r7, r4, lbl_8022342C@l
    li r4, 0x800
    stw r3, 0x864(r7)
    li r3, 0x10
    li r5, 0x1
    stfs f31, 0xaf0(r7)
    stfs f31, 0xaf4(r7)
    stfs f31, 0xaf8(r7)
    stw r31, 0x860(r7)
    lwz r6, 0x4(r31)
    addi r6, r6, 0x1
    stw r0, 0x58(r7)
    stw r6, 0x54(r7)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    lfd f31, 0x18(r1)
    lwz r31, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80124EBC() {
    nofralloc
    blr
}

asm void fn_80124EC0() {
    nofralloc
    blr
}

#else
/* RKO (12/10/26 14:43) — T5.61: C del port de code_8011de50.c, escrito desde el asm. De momento:
 *  - manejadores de lbl_80212868 (eventos de escena del 0x2A/00, despachados por fn_800E9518 con (seq, b, pc); devuelven
 *    el pc): fn_801236E0 (evento 5, 790 llamadas como stub: devolvía NULL y hacía repetir el 0x2A/00) y fn_801238B8
 *    (evento 1 con lado, como fn_80115CD8 de code_80114b74.c);
 *  - entradas de carga (lbl_802135C8) y liberación (lbl_80213670) por personaje: las de 3, 0xE, 0xF, 0x10, 0x15, 8, 0xB
 *    y 0x14 son vacías (blr); las de 4 (call_zz_80128e78_1/call_zz_80128e34_1) crean y liberan el pool lbl_80277404
 *    (fn_80128E78/fn_80128E34 de code_80124ec4.c).
 * GameState (lbl_8022342C): +0x58 id del evento, +0x64/+0x68 parámetros, +0x860 personaje, +0x864 matriz. */
struct _SEQ_T;
extern u8 lbl_8022342C[];   /* GameState */
int TskSendMsgTOT(int prio, int msg, int cnt);
void* fn_80114B0C(void* ap, void* mp, s32 i, s32 alt); /* code_8010a6ac.c: matriz del hueco i */
void fn_80128E34(void);     /* code_80124ec4.c */
void fn_80128E78(void);     /* code_80124ec4.c */

void fn_8011EB94(void);
void fn_8011EB98(void);
void fn_8012277C(void);
void fn_80122780(void);
void fn_801232E4(void);
void fn_801232E8(void);
void fn_801235F0(void);
void fn_801235F4(void);
unsigned int* fn_801236E0(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_801238B8(struct _SEQ_T* seq, void* b, unsigned int* pc);
void call_zz_80128e34_1(void);
void call_zz_80128e78_1(void);
void fn_80123A48(void);
void fn_80123A4C(void);
void fn_801246F4(void);
void fn_801246F8(void);
void fn_80124D58(void);
void fn_80124D5C(void);
void fn_80124EBC(void);
void fn_80124EC0(void);

#define W32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define S32(p, o) (((gs32*)((u8*)(p) + (o)))->v)
#define PC(i)     (((gu32*)pc)[i].v)

/* 3: entradas vacías (blr) */
void fn_8011EB94(void) {
}

void fn_8011EB98(void) {
}

/* 0xE */
void fn_8012277C(void) {
}

void fn_80122780(void) {
}

/* 0xF */
void fn_801232E4(void) {
}

void fn_801232E8(void) {
}

/* 0x10 */
void fn_801235F0(void) {
}

void fn_801235F4(void) {
}

/* manejador de lbl_80212868: evento 5 sin operandos (b en +0x860, 5 en +0x58 y mensaje 0x800 a las tareas de prioridad
 * 0x10, una vez). Devuelve el mismo pc. */
unsigned int* fn_801236E0(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    W32(lbl_8022342C, 0x860) = GADDR(b);
    S32(lbl_8022342C, 0x58) = 5;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc;
}

/* manejador de lbl_80212868: matriz del hueco pc[1] del personaje b (fn_80114B0C con su +0x114 y el +0x3C de este, sin
 * alternativa; en crudo) en +0x864, pc[2] en +0x64 y en +0x68 el lado: con pc[0] = 0 (cmpwi), 1 si el +0x0 del +0x114
 * de b tiene el bit 0x4 y 0 si no; con pc[0] ≠ 0, al revés (el asm relee el +0x114 y pc[0] tras las escrituras).
 * Después b en +0x860, evento 1 en +0x58 y mensaje 0x800 a las tareas de prioridad 0x10, una vez. Sigue en pc + 3. */
unsigned int* fn_801238B8(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* a = DP(u8, W32(b, 0x114));
    u32 m;

    (void)seq;
    m = GA_RAW(fn_80114B0C(a, DP(void, W32(a, 0x3C)), (s32)PC(1), -1));
    W32(lbl_8022342C, 0x864) = m;
    W32(lbl_8022342C, 0x64) = PC(2);
    if ((s32)PC(0) == 0) {
        S32(lbl_8022342C, 0x68) = (W32(DP(u8, W32(b, 0x114)), 0x0) & 4) ? 1 : 0;
    } else {
        S32(lbl_8022342C, 0x68) = (W32(DP(u8, W32(b, 0x114)), 0x0) & 4) ? 0 : 1;
    }
    W32(lbl_8022342C, 0x860) = GADDR(b);
    S32(lbl_8022342C, 0x58) = 1;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 3;
}

/* 4: liberar / crear el pool lbl_80277404 */
void call_zz_80128e34_1(void) {
    fn_80128E34();
}

void call_zz_80128e78_1(void) {
    fn_80128E78();
}

/* 0x15: entradas vacías (blr) */
void fn_80123A48(void) {
}

void fn_80123A4C(void) {
}

/* 8 */
void fn_801246F4(void) {
}

void fn_801246F8(void) {
}

/* 0xB */
void fn_80124D58(void) {
}

void fn_80124D5C(void) {
}

/* 0x14 */
void fn_80124EBC(void) {
}

void fn_80124EC0(void) {
}
#undef W32
#undef S32
#undef PC
/* RKO (12/10/26 15:05) — T5.61: manejadores de lbl_80212868 (eventos de escena del 0x2A/00, despachados por fn_800E9518 con
 * (seq, b, pc); devuelven el pc) de esta TU con las dos formas más comunes, desde el asm: sin operandos (b en GameState
 * +0x860, el evento en +0x58 y mensaje 0x800 a las tareas de prioridad 0x10, una vez; devuelven el mismo pc) y con la
 * matriz del hueco pc[0] del personaje b (fn_80114B0C con su +0x114 y el +0x3C de este, sin alternativa; en crudo) en
 * +0x864, antes de lo mismo; siguen en pc + 1. Aún no los alcanza la ejecución larga: así no repiten el evento cada
 * pasada cuando lleguen (T5.56). */
struct _SEQ_T;
int TskSendMsgTOT(int prio, int msg, int cnt);
void* fn_80114B0C(void* ap, void* mp, s32 i, s32 alt); /* code_8010a6ac.c: matriz del hueco i */

static unsigned int* scene_ev0_8011de50(void* b, unsigned int* pc, s32 k) {
    ((gu32*)(lbl_8022342C + 0x860))->v = GADDR(b);
    ((gs32*)(lbl_8022342C + 0x58))->v = k;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc;
}

/* el asm lee el +0x114 de b, pc[0] y el +0x3C antes de la llamada; escribe +0x864, +0x860 y +0x58 */
static unsigned int* scene_evm_8011de50(void* b, unsigned int* pc, s32 k) {
    u8* a = DP(u8, ((gu32*)((u8*)b + 0x114))->v);
    u32 m;

    m = GA_RAW(fn_80114B0C(a, DP(void, ((gu32*)(a + 0x3C))->v), (s32)((gu32*)pc)[0].v, -1));
    ((gu32*)(lbl_8022342C + 0x864))->v = m;
    ((gu32*)(lbl_8022342C + 0x860))->v = GADDR(b);
    ((gs32*)(lbl_8022342C + 0x58))->v = k;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 1;
}

unsigned int* fn_8011DE50(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_8011DE50(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    return scene_ev0_8011de50(b, pc, 0x11);
}

unsigned int* fn_8011EAF4(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_8011EAF4(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    return scene_ev0_8011de50(b, pc, 1);
}

unsigned int* fn_8011EB44(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_8011EB44(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    return scene_ev0_8011de50(b, pc, 0);
}

unsigned int* fn_801237F4(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_801237F4(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    return scene_ev0_8011de50(b, pc, 3);
}

unsigned int* fn_80123844(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80123844(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    return scene_evm_8011de50(b, pc, 2);
}

unsigned int* fn_801245B8(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_801245B8(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    return scene_ev0_8011de50(b, pc, 0xE);
}

unsigned int* fn_801246A4(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_801246A4(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    return scene_ev0_8011de50(b, pc, 0);
}

unsigned int* fn_80124890(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80124890(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    return scene_ev0_8011de50(b, pc, 5);
}

unsigned int* fn_801249C8(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_801249C8(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    return scene_ev0_8011de50(b, pc, 2);
}

unsigned int* fn_80124DE4(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80124DE4(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    return scene_ev0_8011de50(b, pc, 0);
}

/* RKO (12/10/26 15:14) — T5.61: manejadores de lbl_80212868 de la tercera forma, desde el asm: matriz del hueco pc[0] (como
 * arriba) en GameState +0x864, el float pc[1] (copiado con lfs/stfs) en los tres ángulos +0xAF0/+0xAF4/+0xAF8, b en
 * +0x860 y el evento en +0x58; mensaje 0x800 a las tareas de prioridad 0x10, una vez. Siguen en pc + 2. */
struct _SEQ_T;
int TskSendMsgTOT(int prio, int msg, int cnt);
void* fn_80114B0C(void* ap, void* mp, s32 i, s32 alt); /* code_8010a6ac.c: matriz del hueco i */

static unsigned int* scene_evm2_8011de50(void* b, unsigned int* pc, s32 k) {
    u8* a = DP(u8, ((gu32*)((u8*)b + 0x114))->v);
    u32 m;
    f32 f;

    m = GA_RAW(fn_80114B0C(a, DP(void, ((gu32*)(a + 0x3C))->v), (s32)((gu32*)pc)[0].v, -1));
    ((gu32*)(lbl_8022342C + 0x864))->v = m;
    f = ((gf32*)pc)[1].v;
    ((gf32*)(lbl_8022342C + 0xAF0))->v = f;
    ((gf32*)(lbl_8022342C + 0xAF4))->v = f;
    ((gf32*)(lbl_8022342C + 0xAF8))->v = f;
    ((gu32*)(lbl_8022342C + 0x860))->v = GADDR(b);
    ((gs32*)(lbl_8022342C + 0x58))->v = k;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 2;
}

unsigned int* fn_80124D60(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80124D60(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    return scene_evm2_8011de50(b, pc, 1);
}
/* RKO (13/10/26 07:36) — T5.63 (rev-8010a): fn_8011E7B8 y fn_801246FC, desde el asm: manejadores de lbl_80212868
 * (0x2A/00, despachados por fn_800E9518 con (seq, b, pc); primera llamada desde seq_opcode_group_2A+0x584). En la
 * ejecución larga con todo T5.63 integrado los alcanza el hilo de la VM en cuanto 8010a porta los manejadores anteriores:
 * fn_8011E7B8 pasa de 42 a 1394 llamadas como stub y fn_801246FC de 0 a 857 (devolvían NULL: el hilo repetía el 0x2A/00
 * y fn_800E9518 volvía a escribir GameState +0x54/+0x58/+0x860 en cada pasada).
 * Los dos: +0x860 = b; matriz del hueco pc[0] de b (fn_80114B0C con su +0x114 y el +0x3C de este, alternativa -1);
 * ángulo h = pc[1]·16 − b+0x1B0, o −(b+0x1B0 + pc[1]·16) si el +0x0 del +0x114 de b tiene el bit 0x4 (el asm relee el
 * +0x114); +0xAF0 = (pc[2]·16 − 0x4000) y +0xAF4 = h, los dos en grados (360/0x10000, lbl_8027A6F4/lbl_8027A9C0),
 * +0xAF8 = 0.0, +0x460 = pc[3] (lfs/stfs: bits); con s/c = seno/coseno de h en lbl_8027703C (índice (h + 2) >> 2 con
 * srawi; coseno = +0x1000 entradas), x = pc[4]·c + pc[6]·s y z = pc[4]·(−s) + pc[6]·c (fmuls + fmadds); mensaje 0x800
 * a las tareas de prioridad 0x10, una vez, y sigue en pc + 7.
 *  - fn_8011E7B8 (evento 0xF): +0x864 = la matriz, +0xAE0/+0xAE4/+0xAE8 = (x, pc[5], z).
 *  - fn_801246FC (evento 6): no toca +0x864; +0xAE0… = traslación de la matriz (+0xC/+0x1C/+0x2C) más (x, pc[5], z)
 *    (fadds, releyendo +0xAE0… como el asm).
 * RKO (13/10/26 07:42) — fn_80124A18 (evento 0): +0x860 = b, +0x460 = pc[0] (lfs/stfs: bits), +0x58 = 0 y el mensaje;
 * sigue en pc + 1. Con los dos anteriores en C, el hilo llega a ella (68 llamadas como stub). */
#include "guest/ppcfp.h"
#include "guest/ppcint.h"
extern gu32 lbl_8027703C;               /* tabla de senos (f32; 0x4000 por vuelta, coseno = +0x1000 entradas) */
extern gf32 lbl_8027A6E4;               /* 0.0 */
extern gf32 lbl_8027A6F4;               /* 360 / 0x10000 */
extern gf32 lbl_8027A9C0;               /* 360 / 0x10000 */
extern gf32 lbl_8027A9C4;               /* 0.0 */
unsigned int* fn_8011E7B8(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_801246FC(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80124A18(struct _SEQ_T* seq, void* b, unsigned int* pc);

#define EV_W32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define EV_PC(i) (((gu32*)pc)[i].v)
#define EV_GSU(o) (((gu32*)(lbl_8022342C + (o)))->v)
#define EV_GSF(o) (((gf32*)(lbl_8022342C + (o)))->v)
#define EV_PCF(i) (((gf32*)pc)[i].v)
#define EV_TAB(i) (DP(gf32, lbl_8027703C.v + (((u32)(i) << 2) & 0xFFFCu))->v)   /* rlwinm 2,16,29 + lfsx */

/* ángulo h del evento (r7/r8 del asm) */
static u32 ev_angle(void* b, unsigned int* pc) {
    if (EV_W32(DP(u8, EV_W32(b, 0x114)), 0x0) & 0x4)
        return 0u - (EV_W32(b, 0x1B0) + (EV_PC(1) << 4));
    return (EV_PC(1) << 4) - EV_W32(b, 0x1B0);
}

unsigned int* fn_8011E7B8(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* a;
    u32 h, v;
    s32 k;
    f32 s, c, x, z;

    (void)seq;
    EV_W32(lbl_8022342C, 0x860) = GADDR(b);
    a = DP(u8, EV_W32(b, 0x114));
    EV_GSU(0x864) = GA_RAW(fn_80114B0C(a, DP(void, EV_W32(a, 0x3C)), (s32)EV_PC(0), -1));
    h = ev_angle(b, pc);
    v = (EV_PC(2) << 4) - 0x4000u;
    k = PPC_SRAW((s32)(h + 2), 2);
    EV_GSF(0xAF8) = lbl_8027A6E4.v;
    EV_GSF(0xAF0) = PPC_FMULS(lbl_8027A6F4.v, (f32)(s32)v);
    EV_GSF(0xAF4) = PPC_FMULS(lbl_8027A6F4.v, (f32)(s32)h);
    EV_GSU(0x460) = EV_PC(3);
    s = EV_TAB(k);
    c = EV_TAB(k + 0x1000);
    x = PPC_FMADDS(EV_PCF(4), c, PPC_FMULS(EV_PCF(6), s));
    z = PPC_FMADDS(EV_PCF(4), -s, PPC_FMULS(EV_PCF(6), c));
    EV_GSF(0xAE0) = x;
    EV_GSU(0xAE4) = EV_PC(5);
    EV_GSF(0xAE8) = z;
    EV_GSU(0x58) = 0xF;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 7;
}

unsigned int* fn_801246FC(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* a;
    u32 j, h, v;
    s32 k;
    f32 s, c, x, z, x0, y0, z0;

    (void)seq;
    EV_W32(lbl_8022342C, 0x860) = GADDR(b);
    a = DP(u8, EV_W32(b, 0x114));
    j = GA_RAW(fn_80114B0C(a, DP(void, EV_W32(a, 0x3C)), (s32)EV_PC(0), -1));
    EV_GSU(0xAE0) = DP(gu32, j + 0xC)->v;     /* lfs/stfs: bits */
    EV_GSU(0xAE4) = DP(gu32, j + 0x1C)->v;
    EV_GSU(0xAE8) = DP(gu32, j + 0x2C)->v;
    h = ev_angle(b, pc);
    v = (EV_PC(2) << 4) - 0x4000u;
    k = PPC_SRAW((s32)(h + 2), 2);
    EV_GSF(0xAF8) = lbl_8027A9C4.v;
    x0 = EV_GSF(0xAE0);
    y0 = EV_GSF(0xAE4);
    EV_GSF(0xAF0) = PPC_FMULS(lbl_8027A9C0.v, (f32)(s32)v);
    z0 = EV_GSF(0xAE8);
    EV_GSF(0xAF4) = PPC_FMULS(lbl_8027A9C0.v, (f32)(s32)h);
    EV_GSU(0x460) = EV_PC(3);
    s = EV_TAB(k);
    c = EV_TAB(k + 0x1000);
    x = PPC_FMADDS(EV_PCF(4), c, PPC_FMULS(EV_PCF(6), s));
    z = PPC_FMADDS(EV_PCF(4), -s, PPC_FMULS(EV_PCF(6), c));
    EV_GSF(0xAE0) = PPC_FADDS(x0, x);
    EV_GSF(0xAE8) = PPC_FADDS(z0, z);
    EV_GSU(0x58) = 6;
    EV_GSF(0xAE4) = PPC_FADDS(y0, EV_PCF(5));
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 7;
}

unsigned int* fn_80124A18(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    EV_W32(lbl_8022342C, 0x860) = GADDR(b);
    EV_GSU(0x460) = EV_PC(0);
    EV_GSU(0x58) = 0;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 1;
}
#undef EV_GSU
#undef EV_GSF
#undef EV_PCF
#undef EV_TAB
#undef EV_W32
#undef EV_PC

/* RKO (15/10/26 14:31) — T5.65 (eventos): los 8 manejadores de lbl_80212868 de esta TU que seguían en stub (0x2A/00,
 * despachados por fn_800E9518 con (seq, b, pc); como stub devolvían NULL y el hilo repetía el evento cada frame), y
 * show_chakra_point_atk_hit_gfx (la llama damage_stuff de battle.c), desde el asm. Todos ponen b (o el dueño) en
 * GameState +0x860 y el evento en +0x58, y avisan a las tareas de prioridad 0x10 con el mensaje 0x800, una vez.
 * «Rival» = b+0x954 o, si es 0, b+0x40 (se guarda en crudo). Los floats que el asm copia con lfs/stfs van como bits.
 *  - fn_80123994 (0x1E): +0x64 = pc[0], +0x864 = rival, evento 0; pc + 1.
 *  - fn_8011E744 (0x23): igual con el evento 2; pc + 1.
 *  - fn_8011E6E0 (0x24): +0x864 = rival, evento 3; mismo pc.
 *  - fn_8011E65C (0x2B): +0x64 = 1 si el +0x0 del +0x114 de b tiene el bit 0x4 (0 si no), evento 4; mismo pc.
 *  - fn_8011EA64 (0x2A): +0x864 = matriz del hueco pc[0] de b con la alternativa pc[1] (fn_80114B0C con su +0x114 y el
 *    +0x3C de este; en crudo), +0x64 = pc[2]·16, +0x68 = −(pc[3]·16), evento 0x10; pc + 4.
 *  - fn_80123524 (0x2C): giro en y de pc[0]·16 (tabla de senos lbl_8027703C, índice (a + 2) >> 2 con srawi) en
 *    GameState +0x960 (identidad · giro, PSMTXConcat en la pila) y +0x864 = su dirección; evento 0; pc + 1.
 *  - fn_80123730 (0x2E): con el rival r: +0x868 = matriz del hueco pc[0] de r (su +0x114, sin alternativa), +0xAF0/
 *    +0xAF4/+0xAF8 = 0.1·pc[3] (fmul doble + frsp), +0x64 = pc[1]·16, +0x68 = pc[2]·16, +0x864 = r, evento 4; pc + 4.
 *  - fn_80124608 (0x2F): +0xAF0/+0xAF4/+0xAF8 = pc[2] (bits), +0x864 = matriz del hueco pc[1] de b (sin alternativa),
 *    +0x64 = pc[0], +0x68 = pc[3], evento 0xF; pc + 4. */
extern gf64 lbl_8027A988;               /* 0.1 (doble) */
unsigned int* fn_80123994(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_8011E744(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_8011E6E0(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_8011E65C(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_8011EA64(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80123524(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80123730(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80124608(struct _SEQ_T* seq, void* b, unsigned int* pc);
void PSMTXIdentity(f32* m);
void PSMTXRotTrig(f32* m, char axis, f32 sinA, f32 cosA);
void PSMTXConcat(const f32* a, const f32* b, f32* ab);
void PSMTXCopy(const f32* src, f32* dst);
void PSMTXTrans(f32* m, f32 x, f32 y, f32 z);
void PSMTXScale(f32* m, f32 x, f32 y, f32 z);

#define E65_W(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define E65_GSU(o)  (((gu32*)(lbl_8022342C + (o)))->v)
#define E65_GSF(o)  (((gf32*)(lbl_8022342C + (o)))->v)
#define E65_PC(i)   (((gu32*)pc)[i].v)
#define E65_PCF(i)  (((gf32*)pc)[i].v)
#define E65_TAB(i)  (DP(gf32, lbl_8027703C.v + (((u32)(i) << 2) & 0xFFFCu))->v)   /* rlwinm 2,16,29 + lfsx */

/* rival de b: +0x954, o +0x40 si es 0 (cmplwi; en crudo) */
static u32 e65_rival(void* b) {
    u32 r = E65_W(b, 0x954);

    if (r == 0) r = E65_W(b, 0x40);
    return r;
}

static void e65_send(void* b, s32 k) {
    E65_GSU(0x860) = GADDR(b);
    E65_GSU(0x58) = (u32)k;
    TskSendMsgTOT(0x10, 0x800, 1);
}

unsigned int* fn_80123994(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 r;

    (void)seq;
    E65_GSU(0x64) = E65_PC(0);
    r = e65_rival(b);
    E65_GSU(0x860) = GADDR(b);
    E65_GSU(0x864) = r;
    E65_GSU(0x58) = 0;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 1;
}

unsigned int* fn_8011E744(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 r;

    (void)seq;
    E65_GSU(0x64) = E65_PC(0);
    r = e65_rival(b);
    E65_GSU(0x860) = GADDR(b);
    E65_GSU(0x864) = r;
    E65_GSU(0x58) = 2;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 1;
}

unsigned int* fn_8011E6E0(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 r;

    (void)seq;
    r = e65_rival(b);
    E65_GSU(0x860) = GADDR(b);
    E65_GSU(0x864) = r;
    E65_GSU(0x58) = 3;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc;
}

unsigned int* fn_8011E65C(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    E65_GSU(0x64) = (E65_W(DP(u8, E65_W(b, 0x114)), 0x0) & 4) ? 1 : 0;
    e65_send(b, 4);
    return pc;
}

unsigned int* fn_8011EA64(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* a;

    (void)seq;
    a = DP(u8, E65_W(b, 0x114));
    E65_GSU(0x864) = GA_RAW(fn_80114B0C(a, DP(void, E65_W(a, 0x3C)), (s32)E65_PC(0), (s32)E65_PC(1)));
    E65_GSU(0x64) = E65_PC(2) << 4;
    E65_GSU(0x860) = GADDR(b);
    E65_GSU(0x68) = 0u - (E65_PC(3) << 4);
    E65_GSU(0x58) = 0x10;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 4;
}

unsigned int* fn_80123524(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    gf32 m8[12], m38[12];   /* sp+0x8 y sp+0x38 */
    s32 k;

    (void)seq;
    PSMTXIdentity((f32*)m38);
    k = PPC_SRAW((s32)((E65_PC(0) << 4) + 2u), 2);
    PSMTXRotTrig((f32*)m8, 0x59, E65_TAB(k), E65_TAB(k + 0x1000));
    PSMTXConcat((f32*)m8, (f32*)m38, (f32*)m38);
    PSMTXCopy((f32*)m38, (f32*)(lbl_8022342C + 0x960));
    E65_GSU(0x864) = GADDR(lbl_8022342C + 0x960);
    e65_send(b, 0);
    return pc + 1;
}

unsigned int* fn_80123730(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 r;
    u8* a;
    f32 f;

    (void)seq;
    r = e65_rival(b);
    a = DP(u8, E65_W(DP(u8, r), 0x114));
    E65_GSU(0x868) = GA_RAW(fn_80114B0C(a, DP(void, E65_W(a, 0x3C)), (s32)E65_PC(0), -1));
    f = PPC_FRSP(lbl_8027A988.v * (f64)E65_PCF(3));
    E65_GSF(0xAF0) = f;
    E65_GSF(0xAF4) = f;
    E65_GSF(0xAF8) = f;
    E65_GSU(0x64) = E65_PC(1) << 4;
    E65_GSU(0x860) = GADDR(b);
    E65_GSU(0x68) = E65_PC(2) << 4;
    E65_GSU(0x864) = r;
    E65_GSU(0x58) = 4;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 4;
}

unsigned int* fn_80124608(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* a;
    u32 f;

    (void)seq;
    f = E65_PC(2);              /* lfs/stfs: bits */
    E65_GSU(0xAF0) = f;
    E65_GSU(0xAF4) = f;
    E65_GSU(0xAF8) = f;
    a = DP(u8, E65_W(b, 0x114));
    E65_GSU(0x864) = GA_RAW(fn_80114B0C(a, DP(void, E65_W(a, 0x3C)), (s32)E65_PC(1), -1));
    E65_GSU(0x64) = E65_PC(0);
    E65_GSU(0x68) = E65_PC(3);
    E65_GSU(0x860) = GADDR(b);
    E65_GSU(0x58) = 0xF;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 4;
}

/* RKO (15/10/26 14:31) — T5.65 (eventos): show_chakra_point_atk_hit_gfx(c, b, v, d), desde el asm (la llama damage_stuff
 * de battle.c con los ataques 0xB y 0x28; 3 veces como stub en la ejecución larga de T5.64; d no se lee). Salvo con 0x40
 * en c+0x130: de los 7 huecos de lbl_80204DF0 (s16, lha) de b, el más cercano a v (PSVECMag de la traslación de su matriz
 * (+0xC/+0x1C/+0x2C) menos v; estrictamente menor que la mejor, que empieza en 30.0: fcmpo + ble, con NaN no cambia; sin
 * ninguno, −1); matriz identidad · escala 1.8 · giro en x de 0x8000 − c+0x2C0 · giro en y de −(c+0x1B0 + c+0x2B8) ·
 * traslación a la del hueco elegido (fn_80114B0C con el +0x114 de b y el +0x3C de este, sin alternativa) en GameState
 * +0x960 (+0x864 = su dirección); +0x868 = esa matriz del hueco si c+0x138 tiene algún bit de 0x04210000 (0 si no),
 * +0x860 = c, +0x58 = 1, +0x54 = c+0x4 + 1 y mensaje 0x800. Con c+0x888 != −1, además el temblor de pantalla
 * (fn_800878EC ×4, fn_80087A28, fn_80087A3C) y fn_801130D0(c, v, 0x14, 0, 0), como show_atk_hit_gfx. */
extern u8 lbl_80204DF0[];               /* .rodata: 7 huecos (s16) */
extern gf32 lbl_8027A9D0;               /* 30.0 */
extern gf32 lbl_8027A9D4;               /* 1.8 */
extern gf32 lbl_8027A9D8;               /* 1.05 */
extern gf32 lbl_8027A9DC;               /* 125.0 */
extern gf32 lbl_8027A9E0;               /* 255.0 */
f32 PSVECMag(const void* v);
void fn_800878EC(u32 k, f32 a, f32 b, f32 n);                     /* gfx2d2.c */
void fn_80087A28(s16 n);                                          /* gfx2d2.c */
void fn_80087A3C(s16 w, u16 f);                                   /* gfx2d2.c */
void fn_801130D0(void* c, void* v, s32 n, f32 a, f32 b);          /* code_8010a6ac.c */
void show_chakra_point_atk_hit_gfx(void* a, void* b, void* v, s32 d);

void show_chakra_point_atk_hit_gfx(void* cp, void* bp, void* vp, s32 d) {
    u8* c = (u8*)cp;
    gf32* v = (gf32*)vp;
    gf32 dv[3], m20[12], m50[12];   /* sp+0x14, sp+0x20 y sp+0x50 */
    u32 tab = GADDR(lbl_80204DF0);
    u8 *a, *m;
    s32 best, k, ang;
    f32 dist, mag;

    (void)d;
    if (E65_W(c, 0x130) & 0x40) return;
    dist = lbl_8027A9D0.v;
    best = -1;
    for (k = 0; k < 7; k++) {
        a = DP(u8, E65_W(bp, 0x114));
        m = (u8*)fn_80114B0C(a, DP(void, E65_W(a, 0x3C)), DP(gs16, tab + ((u32)k << 1))->v, -1);
        dv[0].v = PPC_FSUBS(((gf32*)(m + 0xC))->v, v[0].v);
        dv[1].v = PPC_FSUBS(((gf32*)(m + 0x1C))->v, v[1].v);
        dv[2].v = PPC_FSUBS(((gf32*)(m + 0x2C))->v, v[2].v);
        mag = PSVECMag((void*)dv);
        if (dist > mag) {
            best = DP(gs16, tab + ((u32)k << 1))->v;
            dist = mag;
        }
    }
    PSMTXIdentity((f32*)m50);
    PSMTXScale((f32*)m20, lbl_8027A9D4.v, lbl_8027A9D4.v, lbl_8027A9D4.v);
    PSMTXConcat((f32*)m20, (f32*)m50, (f32*)m50);
    ang = PPC_SRAW((s32)(0x8000u - E65_W(c, 0x2C0) + 2u), 2);
    PSMTXRotTrig((f32*)m20, 0x58, E65_TAB(ang), E65_TAB(ang + 0x1000));
    PSMTXConcat((f32*)m20, (f32*)m50, (f32*)m50);
    ang = PPC_SRAW((s32)(0u - (E65_W(c, 0x1B0) + E65_W(c, 0x2B8)) + 2u), 2);
    PSMTXRotTrig((f32*)m20, 0x59, E65_TAB(ang), E65_TAB(ang + 0x1000));
    PSMTXConcat((f32*)m20, (f32*)m50, (f32*)m50);
    a = DP(u8, E65_W(bp, 0x114));
    m = (u8*)fn_80114B0C(a, DP(void, E65_W(a, 0x3C)), best, -1);
    PSMTXTrans((f32*)m20, ((gf32*)(m + 0xC))->v, ((gf32*)(m + 0x1C))->v, ((gf32*)(m + 0x2C))->v);
    PSMTXConcat((f32*)m20, (f32*)m50, (f32*)m50);
    PSMTXCopy((f32*)m50, (f32*)(lbl_8022342C + 0x960));
    E65_GSU(0x864) = GADDR(lbl_8022342C + 0x960);
    if (E65_W(c, 0x138) & 0x04210000u)
        E65_GSU(0x868) = GADDR(m);
    else
        E65_GSU(0x868) = 0;
    E65_GSU(0x860) = GADDR(c);
    E65_GSU(0x58) = 1;
    E65_GSU(0x54) = E65_W(c, 0x4) + 1;
    TskSendMsgTOT(0x10, 0x800, 1);
    if ((s32)E65_W(c, 0x888) == -1) return;
    fn_800878EC(2, lbl_8027A9C4.v, lbl_8027A9C4.v, lbl_8027A9C4.v);
    fn_800878EC(3, lbl_8027A9D8.v, lbl_8027A9D8.v, lbl_8027A9C4.v);
    fn_800878EC(0, lbl_8027A9DC.v, lbl_8027A9DC.v, lbl_8027A9C4.v);
    fn_800878EC(1, lbl_8027A9E0.v, lbl_8027A9E0.v, lbl_8027A9C4.v);
    fn_80087A28(0x14);
    fn_80087A3C(0, 0x38);
    fn_801130D0(c, vp, 0x14, lbl_8027A9C4.v, lbl_8027A9C4.v);
}
#undef E65_W
#undef E65_GSU
#undef E65_GSF
#undef E65_PC
#undef E65_PCF
#undef E65_TAB
/* RKO (15/10/26 14:53) — T5.65 (eventos): el resto de manejadores de lbl_80212868 de esta TU que seguían en stub (30;
 * 0x2A/00, despachados por fn_800E9518 con (seq, b, pc); como stub devolvían NULL y el hilo repetía el evento cada
 * frame), desde el asm. Todos ponen b en GameState +0x860 y el evento en +0x58 y acaban con el mensaje 0x800 a las tareas
 * de prioridad 0x10, una vez. «Rival» = b+0x954 o, si es 0, b+0x40 (en crudo); «matriz del hueco i de x» = fn_80114B0C
 * con el +0x114 de x y el +0x3C de este, sin alternativa (en crudo); «ángulo h de x con n» = n·16 − x+0x1B0, o
 * −(x+0x1B0 + n·16) con el bit 0x4 del +0x0 del +0x114 de x; «desplazamiento (p, q) girado por h» = (p·c + q·s, p·(−s) +
 * q·c) con s/c de la tabla de senos lbl_8027703C en (h + 2) >> 2 (srawi; coseno +0x1000), fmuls + fmadds. Los floats que
 * el asm copia con lfs/stfs van como bits; K = 360/0x10000 (grados) salvo donde se dice.
 *  - fn_8011DF00 (evento 0xC): +0x64 = pc[0], +0x864 = rival; pc + 1.
 *  - fn_8011DF74 (0xB): +0x864 = rival con pc[0] = 1, b con pc[0] = 0, +0x64 = pc[1]; pc + 2. Con pc[0] ∉ {0, 1} el asm
 *    guarda el r7 de entrada, sin iniciar, que desde fn_800E9518 es b (lo usa como r4 del manejador): el port guarda b
 *    (como fn_8011BDDC, T5.62).
 *  - fn_8011E008 (0xA): +0x464 = lbl_80204CF8[rival+0x1C] (f32, slwi 2: bits), +0x468 = ese valor − 0.7 (fsub doble +
 *    frsp), +0x864 = rival; mismo pc.
 *  - fn_8011E094 (9): con el descriptor a = GameState +0x888 (y su +0x3C), +0x864 = matriz del hueco 5 y +0x868 = la del
 *    hueco 0 (fn_80114B0C sin alternativa); mismo pc.
 *  - fn_8011E148 (8): giro en y de pc[0]·16 en GameState +0x960 (identidad · giro) y +0x864 = su dirección; pc + 1.
 *  - fn_8011E214 (7): +0x868 = matriz del hueco pc[0] de b, +0xAF0/+0xAF4/+0xAF8 = pc[1..3]·0.1 (fmul doble + frsp),
 *    +0x64 = pc[4]·16, +0x864 = rival; pc + 5.
 *  - fn_8011E2E4 (6): con el rival r: +0x868 = matriz del hueco pc[0] de r, +0xAF0/+0xAF4/+0xAF8 = pc[3] (bits), +0xB00 =
 *    K'·(0x8000 − pc[2]·16) y +0xB04 = K'·(t·16) con t = pc[1], o −pc[1] con el bit 0x4 del +0x0 del +0x114 de r
 *    (K' = 2π/0x10000, radianes), +0xB08 = 0, +0x64 = pc[4], +0x864 = r; pc + 5.
 *  - fn_8011E410 (5): GameState +0x960 = identidad · giro en y fijo (tabla +0x1778/+0x5778) · traslación a (x, suelo,
 *    z), con (x, z) el punto medio (fmadds 0.5·(p − q) + q) de los puntos medios de los huesos +0x4E0/+0x2C4 (JObj,
 *    +0x50/+0x60/+0x70) de los modelos (+0x110 → +0x3C) de b y del rival, y el suelo de fn_80062090 (la y media del asm
 *    no se usa); +0x864 = su dirección, +0x64 = pc[0]; pc + 1.
 *  - fn_8011E920 (0xE): +0x60 = pc[0]; ángulos +0xAF0 = K·(pc[2]·16 − 0x4000), +0xAF4 = K·h (h de b con pc[1]), +0xAF8 =
 *    0; +0x460 = pc[3]; +0xAE0/+0xAE8 = (pc[4], pc[6]) girado por h, +0xAE4 = pc[5]; pc + 7.
 *  - fn_80122784 (1): +0x60 = pc[0]; +0xAE0/+0xAE4/+0xAE8 = traslación (bits) de la matriz del hueco pc[1] de b; ángulos
 *    como fn_8011E920 con pc[2]/pc[3]; +0x460 = pc[4]; pc + 5.
 *  - fn_801232EC (2): con el rival r: +0x60 = pc[0]; +0xAE0… = traslación de la matriz del hueco pc[1] de r, que el asm
 *    sobrescribe con 0, 0, 0 y luego +0xAE4 = el suelo (fn_80062090); ángulos de r con pc[2]/pc[3]; +0x460 = pc[4];
 *    +0xAE0/+0xAE8 += (pc[5], pc[7]) girado por h y +0xAE4 += pc[6] (fadds, releyendo los tres); pc + 8.
 *  - fn_801234C0 (1): +0x864 = fn_8004F570(b); mismo pc.
 *  - fn_801235F8 (7) y fn_80124970 (3): +0x64 = pc[0]; pc + 1.
 *  - fn_80123650 (6) y fn_801248E0 (4): +0x868 = matriz del hueco pc[0] del rival (fn_80123650) o de b (fn_801248E0),
 *    +0x864 = rival; pc + 1.
 *  - fn_80123A50 (0x10): +0x60/+0x64 = pc[0..1]; ángulos con pc[2]/pc[3]; +0x460 = pc[4]; +0xAE0/+0xAE8 = (pc[5], pc[7])
 *    girado por h, +0xAE4 = pc[6]; pc + 8.
 *  - Cámaras con +0x864 = rival (o b), +0x60 modo, +0x64, +0x68 y +0x460: fn_80123B9C (0xD: 0x9C, 0, 0x400, pc[2];
 *    +0xAE0… = 0; +0x6C/+0x70 = pc[0..1]; pc + 3), fn_80123C40 (0xC: 3, 0, 0x400, pc[1]; +0xAE0… = 0; +0x6C = pc[0];
 *    pc + 2), fn_80123CDC (0xB: 3, 0, 0x400, 1.0; +0xAE0… = (0, 0, −10); +0x6C…+0x74 = pc[0..2]; pc + 3), fn_80123D8C
 *    (0xA: rival si pc[0] != 0 (cmplwi), b si no; pc[1..3], pc[4]; +0x6C = pc[5]; +0xAE0… = pc[6..8]; pc + 9),
 *    fn_80123E44 (9: 3, 0, 0x400, pc[2]; +0xAE0… = 0; +0x6C/+0x70 = pc[0..1]; pc + 3), fn_80123EE8 (8: b si pc[0] = 0x9C,
 *    rival si no; pc[0], 0, 0x400, 1.0; +0xAE0… = 0; +0x6C = pc[1], +0x464/+0x468 = pc[2..3]; pc + 4), fn_80123FFC (7:
 *    0x9C, 0, 0x400, pc[2]; +0xAE0… = 0; +0x6C/+0x70 = pc[0..1]; pc + 3), fn_801240A0 (6: pc[0..2], pc[3]; +0x6C/+0x70 =
 *    pc[4..5]; +0xAE0… = pc[6..8]; pc + 9), fn_8012414C (5: b si pc[0] = 0x9C, rival si no; pc[0..2], pc[3]; +0x6C…+0x74 =
 *    pc[4..6]; pc + 7), fn_80124240 (4: pc[0], 0, 0x400, pc[1]; +0x6C…+0x74 = pc[2..4]; +0xAE0… = pc[5..7]; pc + 8),
 *    fn_801242F4 (3: 0x9C, azar 0..0xEFF (·0xF00 >> 16), azar 0..0x7FF (rlwinm 11,5,20), 1.0; +0xAE0… = 0; +0x6C/+0x70
 *    = pc[0..1]; pc + 2), fn_801243C4 (2: 0x9C, 0, 0x400, 1 + 2·azar/65536 en doble (azar con signo) + frsp; +0xAE0… = 0;
 *    +0x6C/+0x70 = pc[0..1]; pc + 2) y fn_801244A8 (1: como fn_801242F4 con el +0x460 de fn_801243C4: tres HSD_Rand). */
extern u8 lbl_80204CF8[];               /* .rodata: f32 por personaje (+0x1C) */
extern gf64 lbl_8027A6D0;               /* 0.7 (doble) */
extern gf64 lbl_8027A6D8;               /* 0.1 (doble) */
extern gf32 lbl_8027A6E0;               /* 2π / 0x10000 */
extern gf32 lbl_8027A6F0;               /* 0.5 */
extern gf32 lbl_8027A758;               /* 2π / 0x10000 */
extern gf32 lbl_8027A75C;               /* 0.0 */
extern gf32 lbl_8027A978;               /* 0.0 */
extern gf32 lbl_8027A97C;               /* 360 / 0x10000 */
extern gf32 lbl_8027A990;               /* 360 / 0x10000 */
extern gf32 lbl_8027A994;               /* 0.0 */
extern gf32 lbl_8027A9A0;               /* 1.0 */
extern gf32 lbl_8027A9A4;               /* -10.0 */
extern gf64 lbl_8027A9A8;               /* 1.0 (doble) */
extern gf64 lbl_8027A9B0;               /* 2.0 (doble) */
extern gf64 lbl_8027A9B8;               /* 65536.0 (doble) */
u32 HSD_Rand(void);
f32 fn_80062090(void);                  /* altura del suelo (el asm le pasa r3 = 0, que no lee) */
u8* fn_8004F570(u8* c);                 /* code_8004cfac.c */
unsigned int* fn_8011DF00(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_8011DF74(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_8011E008(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_8011E094(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_8011E148(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_8011E214(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_8011E2E4(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_8011E410(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_8011E920(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80122784(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_801232EC(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_801234C0(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_801235F8(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80123650(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80123A50(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80123B9C(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80123C40(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80123CDC(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80123D8C(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80123E44(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80123EE8(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80123FFC(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_801240A0(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_8012414C(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80124240(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_801242F4(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_801243C4(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_801244A8(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_801248E0(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80124970(struct _SEQ_T* seq, void* b, unsigned int* pc);

#define E65B_W(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define E65B_F(p, o) (((gf32*)((u8*)(p) + (o)))->v)
#define E65B_GSU(o)  (((gu32*)(lbl_8022342C + (o)))->v)
#define E65B_GSF(o)  (((gf32*)(lbl_8022342C + (o)))->v)
#define E65B_PC(i)   (((gu32*)pc)[i].v)
#define E65B_PCF(i)  (((gf32*)pc)[i].v)
#define E65B_TAB(i)  (DP(gf32, lbl_8027703C.v + (((u32)(i) << 2) & 0xFFFCu))->v)   /* rlwinm 2,16,29 + lfsx */

/* rival de x: +0x954, o +0x40 si es 0 (cmplwi; en crudo) */
static u32 e65b_rival(void* x) {
    u32 r = E65B_W(x, 0x954);

    if (r == 0) r = E65B_W(x, 0x40);
    return r;
}

/* matriz del hueco i de x (fn_80114B0C con su +0x114 y el +0x3C de este, sin alternativa), en crudo */
static u32 e65b_hueco(void* x, u32 i) {
    u8* a = DP(u8, E65B_W(x, 0x114));

    return GA_RAW(fn_80114B0C(a, DP(void, E65B_W(a, 0x3C)), (s32)i, -1));
}

/* ángulo h de x con n */
static u32 e65b_angle(void* x, u32 n) {
    if (E65B_W(DP(u8, E65B_W(x, 0x114)), 0x0) & 0x4)
        return 0u - (E65B_W(x, 0x1B0) + (n << 4));
    return (n << 4) - E65B_W(x, 0x1B0);
}

/* (p, q) girado por h: x = p·c + q·s y z = p·(−s) + q·c (fmuls + fmadds, como el asm) */
static void e65b_rot(u32 h, f32 p, f32 q, f32* x, f32* z) {
    s32 k = PPC_SRAW((s32)(h + 2u), 2);
    f32 s = E65B_TAB(k), c = E65B_TAB(k + 0x1000);

    *x = PPC_FMADDS(p, c, PPC_FMULS(q, s));
    *z = PPC_FMADDS(p, -s, PPC_FMULS(q, c));
}

/* ángulos de cámara: +0xAF8 = cero, +0xAF0 = K·(v·16 − 0x4000) y +0xAF4 = K·h */
static void e65b_angs(u32 h, u32 v, f32 k, f32 cero) {
    E65B_GSF(0xAF8) = cero;
    E65B_GSF(0xAF0) = PPC_FMULS(k, (f32)(s32)((v << 4) - 0x4000u));
    E65B_GSF(0xAF4) = PPC_FMULS(k, (f32)(s32)h);
}

static unsigned int* e65b_send(s32 ev, unsigned int* pc) {
    E65B_GSU(0x58) = (u32)ev;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc;
}

/* cámara: +0x860 = b, +0x864 = o, +0x60/+0x64/+0x68 y +0x460 (bits) */
static void e65b_cam(void* b, u32 o, u32 m60, u32 m64, u32 m68, u32 f460) {
    E65B_GSU(0x860) = GADDR(b);
    E65B_GSU(0x864) = o;
    E65B_GSU(0x60) = m60;
    E65B_GSU(0x64) = m64;
    E65B_GSU(0x68) = m68;
    E65B_GSU(0x460) = f460;
}

/* +0xAE0/+0xAE4/+0xAE8 = la misma palabra */
static void e65b_ae(u32 x, u32 y, u32 z) {
    E65B_GSU(0xAE0) = x;
    E65B_GSU(0xAE4) = y;
    E65B_GSU(0xAE8) = z;
}

unsigned int* fn_8011DF00(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 r;

    (void)seq;
    E65B_GSU(0x64) = E65B_PC(0);
    r = e65b_rival(b);
    E65B_GSU(0x860) = GADDR(b);
    E65B_GSU(0x864) = r;
    return e65b_send(0xC, pc + 1);
}

unsigned int* fn_8011DF74(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 o = GADDR(b);   /* pc[0] ∉ {0, 1}: el r7 de entrada (b desde fn_800E9518) */

    (void)seq;
    if ((s32)E65B_PC(0) == 1) o = e65b_rival(b);
    E65B_GSU(0x64) = E65B_PC(1);
    E65B_GSU(0x860) = GADDR(b);
    E65B_GSU(0x864) = o;
    return e65b_send(0xB, pc + 2);
}

unsigned int* fn_8011E008(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 r = e65b_rival(b), fb;
    f32 f;

    (void)seq;
    fb = DP(gu32, GADDR(lbl_80204CF8) + (E65B_W(DP(u8, r), 0x1C) << 2))->v;   /* lfsx: bits */
    f = DP(gf32, GADDR(lbl_80204CF8) + (E65B_W(DP(u8, r), 0x1C) << 2))->v;
    E65B_GSU(0x860) = GADDR(b);
    E65B_GSU(0x464) = fb;
    E65B_GSU(0x864) = r;
    E65B_GSF(0x468) = PPC_FRSP((f64)f - lbl_8027A6D0.v);
    return e65b_send(0xA, pc);
}

unsigned int* fn_8011E094(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* a = DP(u8, E65B_GSU(0x888));
    void* mp = DP(void, E65B_W(a, 0x3C));

    (void)seq;
    E65B_GSU(0x864) = GA_RAW(fn_80114B0C(a, mp, 5, -1));
    E65B_GSU(0x868) = GA_RAW(fn_80114B0C(a, mp, 0, -1));
    E65B_GSU(0x860) = GADDR(b);
    return e65b_send(9, pc);
}

unsigned int* fn_8011E148(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    gf32 m8[12], m38[12];   /* sp+0x8 y sp+0x38 */
    s32 k;

    (void)seq;
    PSMTXIdentity((f32*)m38);
    k = PPC_SRAW((s32)((E65B_PC(0) << 4) + 2u), 2);
    PSMTXRotTrig((f32*)m8, 0x59, E65B_TAB(k), E65B_TAB(k + 0x1000));
    PSMTXConcat((f32*)m8, (f32*)m38, (f32*)m38);
    PSMTXCopy((f32*)m38, (f32*)(lbl_8022342C + 0x960));
    E65B_GSU(0x864) = GADDR(lbl_8022342C + 0x960);
    E65B_GSU(0x860) = GADDR(b);
    return e65b_send(8, pc + 1);
}

unsigned int* fn_8011E214(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    f32 x, y, z;
    u32 r;

    (void)seq;
    E65B_GSU(0x868) = e65b_hueco(b, E65B_PC(0));
    z = PPC_FRSP(lbl_8027A6D8.v * (f64)E65B_PCF(3));
    y = PPC_FRSP(lbl_8027A6D8.v * (f64)E65B_PCF(2));
    x = PPC_FRSP(lbl_8027A6D8.v * (f64)E65B_PCF(1));
    E65B_GSF(0xAF8) = z;
    E65B_GSF(0xAF0) = x;
    E65B_GSF(0xAF4) = y;
    E65B_GSU(0x64) = E65B_PC(4) << 4;
    r = e65b_rival(b);
    E65B_GSU(0x860) = GADDR(b);
    E65B_GSU(0x864) = r;
    return e65b_send(7, pc + 5);
}

unsigned int* fn_8011E2E4(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 r = e65b_rival(b), f, t;

    (void)seq;
    E65B_GSU(0x868) = e65b_hueco(DP(void, r), E65B_PC(0));
    f = E65B_PC(3);             /* lfs/stfs: bits */
    E65B_GSU(0xAF0) = f;
    E65B_GSU(0xAF4) = f;
    E65B_GSU(0xAF8) = f;
    t = E65B_PC(1);
    if (E65B_W(DP(u8, E65B_W(DP(u8, r), 0x114)), 0x0) & 0x4) t = 0u - t;
    E65B_GSF(0xB08) = lbl_8027A6E4.v;
    E65B_GSF(0xB00) = PPC_FMULS(lbl_8027A6E0.v, (f32)(s32)(0x8000u - (E65B_PC(2) << 4)));
    E65B_GSF(0xB04) = PPC_FMULS(lbl_8027A6E0.v, (f32)(s32)(t << 4));
    E65B_GSU(0x64) = E65B_PC(4);
    E65B_GSU(0x860) = GADDR(b);
    E65B_GSU(0x864) = r;
    return e65b_send(6, pc + 5);
}

unsigned int* fn_8011E410(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    gf32 m44[12], m74[12];   /* sp+0x44 y sp+0x74 */
    u8 *r, *mb, *mr, *j1, *j2, *k1, *k2;
    u32 tb;
    f32 h, xb, zb, xr, zr, x, z;

    (void)seq;
    r = DP(u8, e65b_rival(b));
    PSMTXIdentity((f32*)m74);
    tb = lbl_8027703C.v;
    PSMTXRotTrig((f32*)m44, 0x59, DP(gf32, tb + 0x1778)->v, DP(gf32, tb + 0x5778)->v);
    PSMTXConcat((f32*)m44, (f32*)m74, (f32*)m74);
    mb = DP(u8, E65B_W(DP(u8, E65B_W(b, 0x110)), 0x3C));
    mr = DP(u8, E65B_W(DP(u8, E65B_W(r, 0x110)), 0x3C));
    j1 = DP(u8, E65B_W(mb, 0x4E0));
    j2 = DP(u8, E65B_W(mb, 0x2C4));
    k1 = DP(u8, E65B_W(mr, 0x4E0));
    k2 = DP(u8, E65B_W(mr, 0x2C4));
    h = lbl_8027A6F0.v;
    xb = PPC_FMADDS(h, PPC_FSUBS(E65B_F(j1, 0x50), E65B_F(j2, 0x50)), E65B_F(j2, 0x50));
    zb = PPC_FMADDS(h, PPC_FSUBS(E65B_F(j1, 0x70), E65B_F(j2, 0x70)), E65B_F(j2, 0x70));
    xr = PPC_FMADDS(h, PPC_FSUBS(E65B_F(k1, 0x50), E65B_F(k2, 0x50)), E65B_F(k2, 0x50));
    zr = PPC_FMADDS(h, PPC_FSUBS(E65B_F(k1, 0x70), E65B_F(k2, 0x70)), E65B_F(k2, 0x70));
    x = PPC_FMADDS(h, PPC_FSUBS(xb, xr), xr);
    z = PPC_FMADDS(h, PPC_FSUBS(zb, zr), zr);
    PSMTXTrans((f32*)m44, x, PPC_FRSP(fn_80062090()), z);
    PSMTXConcat((f32*)m44, (f32*)m74, (f32*)m74);
    PSMTXCopy((f32*)m74, (f32*)(lbl_8022342C + 0x960));
    E65B_GSU(0x864) = GADDR(lbl_8022342C + 0x960);
    E65B_GSU(0x64) = E65B_PC(0);
    E65B_GSU(0x860) = GADDR(b);
    return e65b_send(5, pc + 1);
}

unsigned int* fn_8011E920(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 h;
    f32 x, z;

    (void)seq;
    E65B_GSU(0x860) = GADDR(b);
    E65B_GSU(0x60) = E65B_PC(0);
    h = e65b_angle(b, E65B_PC(1));
    e65b_angs(h, E65B_PC(2), lbl_8027A6F4.v, lbl_8027A6E4.v);
    E65B_GSU(0x460) = E65B_PC(3);
    e65b_rot(h, E65B_PCF(4), E65B_PCF(6), &x, &z);
    E65B_GSF(0xAE0) = x;
    E65B_GSU(0xAE4) = E65B_PC(5);
    E65B_GSF(0xAE8) = z;
    return e65b_send(0xE, pc + 7);
}

unsigned int* fn_80122784(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* j;
    u32 h;

    (void)seq;
    E65B_GSU(0x60) = E65B_PC(0);
    E65B_GSU(0x860) = GADDR(b);
    j = DP(u8, e65b_hueco(b, E65B_PC(1)));
    E65B_GSU(0xAE0) = E65B_W(j, 0xC);
    E65B_GSU(0xAE4) = E65B_W(j, 0x1C);
    E65B_GSU(0xAE8) = E65B_W(j, 0x2C);
    h = e65b_angle(b, E65B_PC(2));
    e65b_angs(h, E65B_PC(3), lbl_8027A758.v, lbl_8027A75C.v);
    E65B_GSU(0x460) = E65B_PC(4);
    return e65b_send(1, pc + 5);
}

unsigned int* fn_801232EC(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8 *r, *j;
    u32 h;
    f32 x0, y0, z0, x, z;

    (void)seq;
    r = DP(u8, e65b_rival(b));
    E65B_GSU(0x60) = E65B_PC(0);
    E65B_GSU(0x860) = GADDR(b);
    j = DP(u8, e65b_hueco(r, E65B_PC(1)));
    {   /* copias muertas (las pisa lo siguiente), pero el asm lee la matriz: volatile para que GCC no quite las lecturas */
        volatile u32 t0 = E65B_W(j, 0xC), t1 = E65B_W(j, 0x1C), t2 = E65B_W(j, 0x2C);

        E65B_GSU(0xAE0) = t0;
        E65B_GSU(0xAE4) = t1;
        E65B_GSU(0xAE8) = t2;
    }
    E65B_GSF(0xAE0) = lbl_8027A978.v;
    E65B_GSF(0xAE4) = lbl_8027A978.v;
    E65B_GSF(0xAE8) = lbl_8027A978.v;
    E65B_GSF(0xAE4) = fn_80062090();
    h = e65b_angle(r, E65B_PC(2));
    E65B_GSF(0xAF8) = lbl_8027A978.v;
    x0 = E65B_GSF(0xAE0);
    y0 = E65B_GSF(0xAE4);
    E65B_GSF(0xAF0) = PPC_FMULS(lbl_8027A97C.v, (f32)(s32)((E65B_PC(3) << 4) - 0x4000u));
    z0 = E65B_GSF(0xAE8);
    E65B_GSF(0xAF4) = PPC_FMULS(lbl_8027A97C.v, (f32)(s32)h);
    E65B_GSU(0x460) = E65B_PC(4);
    e65b_rot(h, E65B_PCF(5), E65B_PCF(7), &x, &z);
    E65B_GSF(0xAE0) = PPC_FADDS(x0, x);
    E65B_GSF(0xAE8) = PPC_FADDS(z0, z);
    E65B_GSU(0x58) = 2;
    E65B_GSF(0xAE4) = PPC_FADDS(y0, E65B_PCF(6));
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 8;
}

unsigned int* fn_801234C0(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    E65B_GSU(0x860) = GADDR(b);
    E65B_GSU(0x864) = GADDR(fn_8004F570((u8*)b));
    return e65b_send(1, pc);
}

unsigned int* fn_801235F8(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    E65B_GSU(0x860) = GADDR(b);
    E65B_GSU(0x64) = E65B_PC(0);
    return e65b_send(7, pc + 1);
}

unsigned int* fn_80123650(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 r = e65b_rival(b);

    (void)seq;
    E65B_GSU(0x868) = e65b_hueco(DP(void, r), E65B_PC(0));
    E65B_GSU(0x860) = GADDR(b);
    E65B_GSU(0x864) = r;
    return e65b_send(6, pc + 1);
}

unsigned int* fn_80123A50(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 h;
    f32 x, z;

    (void)seq;
    E65B_GSU(0x860) = GADDR(b);
    E65B_GSU(0x60) = E65B_PC(0);
    E65B_GSU(0x64) = E65B_PC(1);
    h = e65b_angle(b, E65B_PC(2));
    e65b_angs(h, E65B_PC(3), lbl_8027A990.v, lbl_8027A994.v);
    E65B_GSU(0x460) = E65B_PC(4);
    e65b_rot(h, E65B_PCF(5), E65B_PCF(7), &x, &z);
    E65B_GSF(0xAE0) = x;
    E65B_GSU(0xAE4) = E65B_PC(6);
    E65B_GSF(0xAE8) = z;
    return e65b_send(0x10, pc + 8);
}

unsigned int* fn_80123B9C(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    e65b_cam(b, e65b_rival(b), 0x9C, 0, 0x400, E65B_PC(2));
    E65B_GSF(0xAE0) = lbl_8027A994.v;
    E65B_GSF(0xAE4) = lbl_8027A994.v;
    E65B_GSF(0xAE8) = lbl_8027A994.v;
    E65B_GSU(0x6C) = E65B_PC(0);
    E65B_GSU(0x70) = E65B_PC(1);
    return e65b_send(0xD, pc + 3);
}

unsigned int* fn_80123C40(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    e65b_cam(b, e65b_rival(b), 3, 0, 0x400, E65B_PC(1));
    E65B_GSF(0xAE0) = lbl_8027A994.v;
    E65B_GSF(0xAE4) = lbl_8027A994.v;
    E65B_GSF(0xAE8) = lbl_8027A994.v;
    E65B_GSU(0x6C) = E65B_PC(0);
    return e65b_send(0xC, pc + 2);
}

unsigned int* fn_80123CDC(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    e65b_cam(b, e65b_rival(b), 3, 0, 0x400, 0);
    E65B_GSF(0x460) = lbl_8027A9A0.v;
    E65B_GSF(0xAE0) = lbl_8027A994.v;
    E65B_GSF(0xAE4) = lbl_8027A994.v;
    E65B_GSF(0xAE8) = lbl_8027A9A4.v;
    E65B_GSU(0x6C) = E65B_PC(0);
    E65B_GSU(0x70) = E65B_PC(1);
    E65B_GSU(0x74) = E65B_PC(2);
    return e65b_send(0xB, pc + 3);
}

unsigned int* fn_80123D8C(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 o = GADDR(b);

    (void)seq;
    if (E65B_PC(0) != 0) o = e65b_rival(b);
    e65b_cam(b, o, E65B_PC(1), E65B_PC(2), E65B_PC(3), E65B_PC(4));
    E65B_GSU(0x6C) = E65B_PC(5);
    e65b_ae(E65B_PC(6), E65B_PC(7), E65B_PC(8));
    return e65b_send(0xA, pc + 9);
}

unsigned int* fn_80123E44(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    e65b_cam(b, e65b_rival(b), 3, 0, 0x400, E65B_PC(2));
    E65B_GSF(0xAE0) = lbl_8027A994.v;
    E65B_GSF(0xAE4) = lbl_8027A994.v;
    E65B_GSF(0xAE8) = lbl_8027A994.v;
    E65B_GSU(0x6C) = E65B_PC(0);
    E65B_GSU(0x70) = E65B_PC(1);
    return e65b_send(9, pc + 3);
}

unsigned int* fn_80123EE8(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 r = e65b_rival(b), m = E65B_PC(0);

    (void)seq;
    e65b_cam(b, (s32)m == 0x9C ? GADDR(b) : r, m, 0, 0x400, 0);
    E65B_GSF(0x460) = lbl_8027A9A0.v;
    E65B_GSF(0xAE0) = lbl_8027A994.v;
    E65B_GSF(0xAE4) = lbl_8027A994.v;
    E65B_GSF(0xAE8) = lbl_8027A994.v;
    E65B_GSU(0x6C) = E65B_PC(1);
    E65B_GSU(0x464) = E65B_PC(2);   /* lfs/stfs: bits */
    E65B_GSU(0x468) = E65B_PC(3);
    return e65b_send(8, pc + 4);
}

unsigned int* fn_80123FFC(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    e65b_cam(b, e65b_rival(b), 0x9C, 0, 0x400, E65B_PC(2));
    E65B_GSF(0xAE0) = lbl_8027A994.v;
    E65B_GSF(0xAE4) = lbl_8027A994.v;
    E65B_GSF(0xAE8) = lbl_8027A994.v;
    E65B_GSU(0x6C) = E65B_PC(0);
    E65B_GSU(0x70) = E65B_PC(1);
    return e65b_send(7, pc + 3);
}

unsigned int* fn_801240A0(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    e65b_cam(b, e65b_rival(b), E65B_PC(0), E65B_PC(1), E65B_PC(2), E65B_PC(3));
    E65B_GSU(0x6C) = E65B_PC(4);
    E65B_GSU(0x70) = E65B_PC(5);
    e65b_ae(E65B_PC(6), E65B_PC(7), E65B_PC(8));
    return e65b_send(6, pc + 9);
}

unsigned int* fn_8012414C(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 r = e65b_rival(b), m = E65B_PC(0);

    (void)seq;
    e65b_cam(b, (s32)m == 0x9C ? GADDR(b) : r, m, E65B_PC(1), E65B_PC(2), E65B_PC(3));
    E65B_GSU(0x6C) = E65B_PC(4);
    E65B_GSU(0x70) = E65B_PC(5);
    E65B_GSU(0x74) = E65B_PC(6);
    return e65b_send(5, pc + 7);
}

unsigned int* fn_80124240(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    e65b_cam(b, e65b_rival(b), E65B_PC(0), 0, 0x400, E65B_PC(1));
    E65B_GSU(0x6C) = E65B_PC(2);
    E65B_GSU(0x70) = E65B_PC(3);
    E65B_GSU(0x74) = E65B_PC(4);
    e65b_ae(E65B_PC(5), E65B_PC(6), E65B_PC(7));
    return e65b_send(4, pc + 8);
}

/* azares de las cámaras 3 y 1: +0x64 = ((r & 0xFFFF)·0xF00) >> 16 y +0x68 = ((r << 11) & 0x07FFF800) >> 16 (srawi/addze) */
static u32 e65b_rnd64(void) {
    return (u32)((s32)((HSD_Rand() & 0xFFFF) * 0xF00) / 0x10000);
}

static u32 e65b_rnd68(void) {
    return (u32)((s32)((HSD_Rand() << 11) & 0x07FFF800) / 0x10000);
}

/* azar de las cámaras 2 y 1: 1 + 2·r/65536 en doble (r con signo) y frsp */
static f32 e65b_rnd460(void) {
    s32 r = (s32)HSD_Rand();

    return PPC_FRSP(lbl_8027A9A8.v + lbl_8027A9B0.v * (f64)r / lbl_8027A9B8.v);
}

unsigned int* fn_801242F4(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 r = e65b_rival(b), m64, m68;

    (void)seq;
    E65B_GSU(0x860) = GADDR(b);
    E65B_GSU(0x864) = r;
    E65B_GSU(0x60) = 0x9C;
    m64 = e65b_rnd64();
    E65B_GSU(0x64) = m64;
    m68 = e65b_rnd68();
    E65B_GSF(0x460) = lbl_8027A9A0.v;
    E65B_GSU(0x68) = m68;
    E65B_GSF(0xAE0) = lbl_8027A994.v;
    E65B_GSF(0xAE4) = lbl_8027A994.v;
    E65B_GSF(0xAE8) = lbl_8027A994.v;
    E65B_GSU(0x6C) = E65B_PC(0);
    E65B_GSU(0x70) = E65B_PC(1);
    return e65b_send(3, pc + 2);
}

unsigned int* fn_801243C4(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 r = e65b_rival(b);
    f32 f;

    (void)seq;
    E65B_GSU(0x860) = GADDR(b);
    E65B_GSU(0x864) = r;
    E65B_GSU(0x60) = 0x9C;
    E65B_GSU(0x64) = 0;
    E65B_GSU(0x68) = 0x400;
    f = e65b_rnd460();
    E65B_GSF(0xAE0) = lbl_8027A994.v;
    E65B_GSF(0xAE4) = lbl_8027A994.v;
    E65B_GSF(0xAE8) = lbl_8027A994.v;
    E65B_GSF(0x460) = f;
    E65B_GSU(0x6C) = E65B_PC(0);
    E65B_GSU(0x70) = E65B_PC(1);
    return e65b_send(2, pc + 2);
}

unsigned int* fn_801244A8(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 r = e65b_rival(b);
    f32 f;

    (void)seq;
    E65B_GSU(0x860) = GADDR(b);
    E65B_GSU(0x864) = r;
    E65B_GSU(0x60) = 0x9C;
    E65B_GSU(0x64) = e65b_rnd64();
    E65B_GSU(0x68) = e65b_rnd68();
    f = e65b_rnd460();
    E65B_GSF(0xAE0) = lbl_8027A994.v;
    E65B_GSF(0xAE4) = lbl_8027A994.v;
    E65B_GSF(0xAE8) = lbl_8027A994.v;
    E65B_GSF(0x460) = f;
    E65B_GSU(0x6C) = E65B_PC(0);
    E65B_GSU(0x70) = E65B_PC(1);
    return e65b_send(1, pc + 2);
}

unsigned int* fn_801248E0(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 r;

    (void)seq;
    E65B_GSU(0x868) = e65b_hueco(b, E65B_PC(0));
    r = e65b_rival(b);
    E65B_GSU(0x860) = GADDR(b);
    E65B_GSU(0x864) = r;
    return e65b_send(4, pc + 1);
}

unsigned int* fn_80124970(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    E65B_GSU(0x860) = GADDR(b);
    E65B_GSU(0x64) = E65B_PC(0);
    return e65b_send(3, pc + 1);
}
#undef E65B_W
#undef E65B_F
#undef E65B_GSU
#undef E65B_GSF
#undef E65B_PC
#undef E65B_PCF
#undef E65B_TAB
/* RKO (15/10/26 21:16) — T5.66 (restosA): bloque para code_8011de50.c (fichero sin dueño en T5.66; empalmar antes
 * del #endif final). fn_80124E34(c, i, f), desde el asm: la alcanza fn_80112F00 (code_8010a6ac.c, T5.66) con el
 * personaje 0x14. Matriz del hueco i de c (fn_80114B0C con c+0x114, su +0x3C y -1) en GameState +0x864, f en
 * +0xAF0..0xAF8, c en +0x860, evento 1 para el personaje c+0x4 + 1 (+0x58 y +0x54) y mensaje 0x800 a las tareas de
 * prioridad 0x10. Gemela de fn_801337B8 (code_80129894.c, evento 2). */
void fn_80124E34(void* c, s32 i, f32 f);
void fn_80124E34(void* c, s32 i, f32 f) {
    u8* g = lbl_8022342C;
    u8* ap = DP(u8, ((gu32*)((u8*)c + 0x114))->v);
    void* m = fn_80114B0C(ap, DP(void, ((gu32*)(ap + 0x3C))->v), i, -1);

    ((gu32*)(g + 0x864))->v = GADDR(m);
    ((gf32*)(g + 0xAF0))->v = f;
    ((gf32*)(g + 0xAF4))->v = f;
    ((gf32*)(g + 0xAF8))->v = f;
    ((gu32*)(g + 0x860))->v = GADDR(c);
    ((gs32*)(g + 0x58))->v = 1;
    ((gu32*)(g + 0x54))->v = ((gu32*)((u8*)c + 0x4))->v + 1;
    TskSendMsgTOT(0x10, 0x800, 1);
}
/* RKO (28/10/26 18:52) — T5.75 (P3, fork A): el dibujo del efecto de Karasu (15) que crea fn_80122298 (hilos de chakra de la
 * marioneta), desde el asm. Eran stubs; los alcanza el callback GX del GObj (fn_801D8520(g, fn_8011FC04, 0x19, 0xFF)) en cuanto
 * fn_80122298 tiene C. Objeto o (g+0x2C, 0x54 B): +0x4 estado, +0xC dueño, +0x10 otro personaje (o 0), +0x14 textura
 * (get_texture_by_id(0x39)), +0x28 d3 = puntos por hilo, +0x3C lista de hilos {1, anterior, siguiente}. Hilo e: +0x58 sus
 * d3 puntos (12 B), +0xD0 semiancho, +0x121..+0x123 color, +0x124 alfa base, +0x128 punto resaltado (s32; < 0 = ninguno),
 * +0x12C escala del alfa de la punta.
 *  - fn_8011FC04(g, pase): callback GX; solo en el pase 2 (cmplwi), con o+0x4 en 1..0xF7 y ni el dueño ni el otro (si lo hay)
 *    con +0x868 > 0 o los bits 0x80002 de +0x130: estado de GX (fn_8011FA04), posición f32 + color directo + uv por índice
 *    de lbl_80204DCC (GXSetArray 0xD, paso 8), los hilos (fn_8011EBDC) y culling 2 + HSD_StateInvalidate(-1). El CObj se
 *    pide antes de mirar el pase, como el asm.
 *  - fn_8011FA04(cobj, o): estado de GX como fn_8010387C (code_80103550.c): un canal, ambiente 0x80808040 y material blanco,
 *    mezcla 1/4/1, textura o+0x14 → +0x4 (fn_800E592C), TEV modulado, matriz de textura identidad y de posición la de vista
 *    del CObj, sin culling ni niebla.
 *  - fn_8011EBDC(cobj, o): c = dirección de la cámara normalizada (posición del +0x24 del CObj menos la del +0x28; +0xC..
 *    +0x14). Por cada hilo, una tira de GX_QUADS (d3 - 1 cuadros, (d3 - 1)·4 vértices): para el tramo i, t = P[i+1] - P[i]
 *    normalizado, s = t × c normalizado y los dos bordes P[i+1] ± s·semiancho; cada cuadro va del par anterior (A, B) al nuevo
 *    (C, D) en el orden A C D B con uv 0 1 2 3. Normalizar = |v| con PSVECMag y, si es 0 (fcmpu: NaN no), v.x += 1e-5 y otra
 *    vez; v · (1/|v|). Alfa: tope = min(2·base, 255), paso = (tope - base)/3; los 3 primeros cuadros se desvanecen desde el
 *    tope (fctiwz de nivel · +0x12C, con el nivel anterior en A/B y el nuevo en C/D, sin bajar de la base), los del medio
 *    llevan la base (255 a ±3 puntos de +0x128) y los 2 últimos suben de la base al tope de paso en paso (sin escalar). */
#include "game/sdk.h"
#include "guest/ppcfp.h"
#include "guest/gxfifo.h"
#include "sysdolphin/initialize.h"
extern u8 lbl_80204DCC[];         /* .data: tabla de uv (4 × 2 f32) */
extern const GXColor lbl_8027A6FC; /* 0x80808040 */
extern const GXColor lbl_8027A700; /* 0xFFFFFFFF */
extern const gf32 lbl_8027A704;   /* 0.0 */
extern const gf32 lbl_8027A708;   /* 1.0 */
extern const gf32 lbl_8027A70C;   /* 1e-5 */
f32 PSVECMag(const void* v);
void PSMTXIdentity(f32* m);
void* HSD_CObjGetCurrent(void);
void HSD_StateInvalidate(int what);
void fn_800E592C(void* tex, s32 img, s32 tlut, s32 map, s32 wrap); /* eft_main.c */
void fog_disable(void);
void GXSetNumChans(u8 n);
void GXSetChanCtrl(s32 chan, u8 enable, s32 amb_src, s32 mat_src, u32 light_mask, s32 diff_fn, s32 attn_fn);
void GXSetChanAmbColor(s32 chan, GXColor color);
void GXSetChanMatColor(s32 chan, GXColor color);
void GXSetZMode(u8 enable, int func, u8 update);
void GXSetBlendMode(s32 type, s32 src, s32 dst, s32 op);
void GXSetNumTexGens(u8 n);
void GXSetTexCoordGen2(u32 dst, u32 func, u32 src, u32 mtx, u8 normalize, u32 pt_mtx);
void GXSetNumTevStages(u8 n);
void GXSetTevOrder(u32 stage, u32 coord, u32 map, u32 color);
void GXSetTevColorOp(u32 stage, s32 op, u32 bias, u32 scale, u32 clamp, u32 out_reg);
void GXSetTevAlphaOp(u32 stage, s32 op, u32 bias, u32 scale, u32 clamp, u32 out_reg);
void GXSetTevColorIn(u32 stage, u32 a, u32 b, u32 c, u32 d);
void GXSetTevAlphaIn(u32 stage, u32 a, u32 b, u32 c, u32 d);
void GXSetZCompLoc(u8 before_tex);
void GXSetAlphaCompare(int c0, u8 r0, int op, int c1, u8 r1);
void GXSetColorUpdate(u8 on);
void GXSetAlphaUpdate(u8 on);
void GXLoadTexMtxImm(void* mtx, u32 id, s32 type);
void GXSetCullMode(s32 mode);
void GXSetArray(s32 attr, void* base, u8 stride);
void GXClearVtxDesc(void);
void fn_8011EBDC(void* cobj, void* o);
void fn_8011FA04(void* cobj, void* o);
void fn_8011FC04(void* gobj, int pass);

#define RA_U32(a) (DP(gu32, (a))->v)
#define RA_S32(a) (DP(gs32, (a))->v)
#define RA_U8(a)  (DP(gu8, (a))->v)
#define RA_F32(a) (DP(gf32, (a))->v)

static void de50a_fifo_f32(f32 v) { gxfifo_f32(v); }
static void de50a_fifo_u8(u8 v) { gxfifo_u8(v); }

/* v (vector local en big-endian, como el del asm en la pila) normalizado en out, como el asm */
static void norm_de50a(gf32* v, f32* out) {
    f32 m = PSVECMag((const void*)v);
    f32 k;

    if (lbl_8027A704.v == m) {
        v[0].v = PPC_FADDS(v[0].v, lbl_8027A70C.v);
        m = PSVECMag((const void*)v);
    }
    k = PPC_FDIVS(lbl_8027A708.v, m);
    out[0] = PPC_FMULS(v[0].v, k);
    out[1] = PPC_FMULS(v[1].v, k);
    out[2] = PPC_FMULS(v[2].v, k);
}

/* lado s del tramo i del hilo e: t = P[i+1] - P[i] normalizado, s = t × c normalizado */
static void side_de50a(u32 e, s32 i, const f32* c, f32* s) {
    u32 p = RA_U32(e + 0x58);
    u32 a = p + (u32)i * 12u, b = p + (u32)(i + 1) * 12u;
    gf32 v[3], n[3];
    f32 t[3];

    v[0].v = PPC_FSUBS(RA_F32(b + 0x0), RA_F32(a + 0x0));
    v[1].v = PPC_FSUBS(RA_F32(b + 0x4), RA_F32(a + 0x4));
    v[2].v = PPC_FSUBS(RA_F32(b + 0x8), RA_F32(a + 0x8));
    norm_de50a(v, t);
    n[0].v = PPC_FMSUBS(t[1], c[2], PPC_FMULS(t[2], c[1]));
    n[1].v = PPC_FMSUBS(t[2], c[0], PPC_FMULS(t[0], c[2]));
    n[2].v = PPC_FMSUBS(t[0], c[1], PPC_FMULS(t[1], c[0]));
    norm_de50a(n, s);
}

/* los dos bordes del punto j del hilo e (P releído): cp = P[j] + s·w, dp = P[j] + s·(-w), w = e+0xD0 */
static void edges_de50a(u32 e, s32 j, const f32* s, f32* cp, f32* dp) {
    u32 q = RA_U32(e + 0x58) + (u32)j * 12u;
    f32 w = RA_F32(e + 0xD0);
    f32 nw = -w;

    cp[0] = PPC_FADDS(RA_F32(q + 0x0), PPC_FMULS(s[0], w));
    cp[1] = PPC_FADDS(RA_F32(q + 0x4), PPC_FMULS(s[1], w));
    cp[2] = PPC_FADDS(RA_F32(q + 0x8), PPC_FMULS(s[2], w));
    dp[0] = PPC_FADDS(RA_F32(q + 0x0), PPC_FMULS(s[0], nw));
    dp[1] = PPC_FADDS(RA_F32(q + 0x4), PPC_FMULS(s[1], nw));
    dp[2] = PPC_FADDS(RA_F32(q + 0x8), PPC_FMULS(s[2], nw));
}

/* un vértice: posición, color del hilo (releído) con alfa al, índice de uv k */
static void vtx_de50a(u32 e, const f32* p, u8 al, u8 k) {
    de50a_fifo_f32(p[0]);
    de50a_fifo_f32(p[1]);
    de50a_fifo_f32(p[2]);
    de50a_fifo_u8(RA_U8(e + 0x121));
    de50a_fifo_u8(RA_U8(e + 0x122));
    de50a_fifo_u8(RA_U8(e + 0x123));
    de50a_fifo_u8(al);
    de50a_fifo_u8(k);
}

/* el cuadro A C D B con alfas a0 (A, B) y a1 (C, D); después A = C y B = D */
static void quad_de50a(u32 e, f32* pa, f32* pb, const f32* cp, const f32* dp, u8 a0, u8 a1) {
    s32 k;

    vtx_de50a(e, pa, a0, 0);
    vtx_de50a(e, cp, a1, 1);
    vtx_de50a(e, dp, a1, 2);
    vtx_de50a(e, pb, a0, 3);
    for (k = 0; k < 3; k++) {
        pa[k] = cp[k];
        pb[k] = dp[k];
    }
}

/* fctiwz(nivel · e+0x12C) (byte bajo, como el stb) */
static u8 tipal_de50a(u32 e, u8 lv) {
    return (u8)PPC_FCTIWZ(PPC_FMULS((f32)lv, RA_F32(e + 0x12C)));
}

void fn_8011EBDC(void* cobj, void* o) {
    u32 co = GADDR(cobj), ob = GADDR(o);
    u32 eye = RA_U32(co + 0x24), at = RA_U32(co + 0x28);
    u32 l, e;
    gf32 v[3];
    f32 c[3];

    v[0].v = PPC_FSUBS(RA_F32(eye + 0xC), RA_F32(at + 0xC));
    v[1].v = PPC_FSUBS(RA_F32(eye + 0x10), RA_F32(at + 0x10));
    v[2].v = PPC_FSUBS(RA_F32(eye + 0x14), RA_F32(at + 0x14));
    norm_de50a(v, c);
    for (l = RA_U32(ob + 0x44); (e = RA_U32(l + 0x0)) != 1; l = RA_U32(l + 0x8)) {
        u8 b = RA_U8(e + 0x124);
        u8 top = (u8)(((s32)b * 2 <= 0xFF) ? (s32)b * 2 : 0xFF);
        u8 step = (u8)((s32)((u32)top - (u32)b) / 3);
        u8 lv, old, a0, a1;
        f32 s[3], pa[3], pb[3], cp[3], dp[3];
        s32 i, h;

        GXBegin(0x80, 0, (u16)((RA_U32(ob + 0x28) - 1u) << 2));
        /* tramo 0: el primer par (A, B) sale de P[0] */
        side_de50a(e, 0, c, s);
        edges_de50a(e, 0, s, pa, pb);
        lv = (u8)(top - step);
        if (lv < RA_U8(e + 0x124)) lv = RA_U8(e + 0x124);
        a0 = tipal_de50a(e, top);
        a1 = tipal_de50a(e, lv);
        /* 3 cuadros desde el tope (el asm los hace siempre, sin mirar d3) */
        for (i = 0; i < 3; i++) {
            side_de50a(e, i, c, s);
            edges_de50a(e, i + 1, s, cp, dp);
            quad_de50a(e, pa, pb, cp, dp, a0, a1);
            old = lv;
            lv = (u8)(lv - step);
            if (lv < RA_U8(e + 0x124)) lv = RA_U8(e + 0x124);
            a0 = tipal_de50a(e, old);
            a1 = tipal_de50a(e, lv);
        }
        /* los del medio, con la base (255 a ±3 puntos del resaltado) */
        for (; i < (s32)(RA_U32(ob + 0x28) - 3u); i++) {
            u8 al;

            side_de50a(e, i, c, s);
            edges_de50a(e, i + 1, s, cp, dp);
            h = RA_S32(e + 0x128);
            if (h >= 0 && i >= (s32)((u32)h - 3u) && i <= (s32)((u32)h + 3u)) {
                al = 0xFF;
            } else {
                al = RA_U8(e + 0x124);
            }
            quad_de50a(e, pa, pb, cp, dp, al, al);
        }
        /* los 2 últimos suben de la base hacia el tope, de paso en paso */
        a0 = RA_U8(e + 0x124);
        lv = (u8)(a0 + step);
        if (lv > top) lv = top;
        for (; i < (s32)(RA_U32(ob + 0x28) - 1u); i++) {
            u8 nx;

            side_de50a(e, i, c, s);
            edges_de50a(e, i + 1, s, cp, dp);
            quad_de50a(e, pa, pb, cp, dp, a0, lv);
            nx = (u8)(lv + step);
            a0 = lv;
            lv = nx;
            if (lv > top) lv = top;
        }
    }
}

void fn_8011FA04(void* cobj, void* o) {
    gf32 m[12];

    GXSetNumChans(1);
    GXSetChanCtrl(0, 0, 0, 1, 0, 2, 2);
    GXSetChanCtrl(2, 0, 0, 1, 0, 2, 2);
    GXSetChanAmbColor(4, lbl_8027A6FC);
    GXSetChanMatColor(4, lbl_8027A700);
    GXSetZMode(1, 1, 0);
    GXSetBlendMode(1, 4, 1, 0);
    fn_800E592C(DP(void, RA_U32(RA_U32(GADDR(o) + 0x14) + 0x4)), 0, 0, 0, 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevColorIn(0, 0xF, 8, 0xA, 0xF);
    GXSetTevAlphaIn(0, 7, 4, 5, 7);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(0);
    PSMTXIdentity((f32*)m);
    GXLoadTexMtxImm((void*)m, 0x1E, 1);
    HSD_CObjGetViewingMtx(cobj, (f32(*)[4])m);
    GXLoadPosMtxImm((f32(*)[4])m, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(0);
    fog_disable();
}

void fn_8011FC04(void* gobj, int pass) {
    u32 oa = RA_U32(GADDR(gobj) + 0x2C);
    void* cobj = HSD_CObjGetCurrent();
    u32 c;
    s32 s;

    if ((u32)pass != 2) return;
    s = RA_S32(oa + 0x4);
    if (s < 1) return;
    if (s >= 0xF8) return;
    c = RA_U32(oa + 0xC);
    if (RA_S32(c + 0x868) > 0) return;
    if (RA_U32(c + 0x130) & 0x80002u) return;
    c = RA_U32(oa + 0x10);
    if (c != 0) {
        if (RA_S32(c + 0x868) > 0) return;
        if (RA_U32(c + 0x130) & 0x80002u) return;
    }
    fn_8011FA04(cobj, DP(void, oa));
    GXSetArray(0xD, lbl_80204DCC, 8);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxDesc(0xD, 2);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    fn_8011EBDC(cobj, DP(void, oa));
    GXSetCullMode(2);
    HSD_StateInvalidate(-1);
}
#undef RA_U32
#undef RA_S32
#undef RA_U8
#undef RA_F32
/* RKO (28/10/26 18:55) — T5.75 (P3, fork B): fn_8011FD54 y fn_80121120, desde el asm (eran stub sin C; las alcanza la tarea fn_80121DF8
 * del efecto de Karasu (15) que crea fn_80122298: los hilos de chakra de la marioneta). Objeto o: +0xC dueño c, +0x10 otro
 * personaje, +0x24 n (puntos de la cola por hilo), +0x28 d3 (puntos de la curva), +0x3C cabecera de la lista de hilos activos
 * (nodo en e+0xC; se recorre por +0x8 desde +0x44), +0x48 la de los libres (nodo en e+0x18; desde +0x50). Hilo e: +0x24 =
 * dato del registro, +0x28 tipo (par = curva cuadrática con un control en +0xAC; impar = cúbica con dos, +0xAC y +0xB8),
 * +0x2C fase (0 = se tiende, 1 = tendido, 2 = suelto con gravedad), +0x34/+0x38 matrices de los huecos de los dos extremos,
 * +0x3C/+0x48 sus puntos locales, +0x54 cola (n × 12 B: e54[0] = la punta), +0x58 curva (d3 × 12 B), +0x5C-+0x88 cuatro
 * puntos sueltos (fase 2), +0x8C-+0x94 sus longitudes, +0x98 punta nueva, +0xA4/+0xA8 desplazamientos, +0xD0, +0xD4/+0xD8
 * frame y duración, +0x121-+0x124 color, +0x128 = -1, +0x12C = 1.
 *  - fn_80121120(o, d): registros d+0x24·i (d+0x0 = cuántos; +0x4 tipo, +0x8, +0xC duración, +0x10, +0x14-+0x17 color,
 *    +0x18/+0x1C huecos, +0x20/+0x24 desplazamientos), uno por hilo libre: el otro extremo es el rival (+0x40 de c, tipos
 *    0-1), el +0x954 (2-3), fn_8004F570(c) (4-5; los tres en o+0x10) o el modelo propio (6: fn_801147EC(c, 0) y
 *    fn_8011482C(c, 2), o los del +0x974); dir = la recta de la cámara (fn_8001D71C(0), +0x24 - +0x28) normalizada, con el
 *    sentido de c (+0x878 y el bit 0x4 de su +0x114); los controles salen del punto medio (o del tercio y los dos tercios)
 *    más ±(+0xA4)·(d × dir normalizado) y ±(+0xA8)·dir; el hilo pasa de la lista libre a la activa. Las normalizaciones
 *    suman 1e-5 a la x si la longitud es 0.
 *  - fn_8011FD54(o): por hilo activo, fase 0: avanza +0xD4, la punta nueva es la curva entre los dos extremos en t =
 *    +0xD4/+0xD8, la cola se corre un punto y la curva (d3 puntos) va del extremo 1 a la punta por dos puntos de la cola; al
 *    llegar, la cola se reparte en recta del punto medio de los extremos a su punto n/4·… y pasa a la fase 1; fase 1: la
 *    cola se corre, la punta es el punto medio y la curva es cuadrática con el último punto de la cola; fase 2: el extremo 1
 *    al +0x5C, los otros tres caen (0.4/0.3/0.2 por frame, sin bajar del suelo de fn_80062090) y se recogen a su longitud,
 *    y la curva es la cúbica de los cuatro. Devuelve cuántos hilos ha movido (0 = fin del efecto). */
#include "guest/ppcfp.h"

extern const gf32 lbl_8027A704;    /* 0.0 */
extern const gf32 lbl_8027A708;    /* 1.0 */
extern const gf32 lbl_8027A70C;    /* 1e-5 */
extern const gf32 lbl_8027A718;    /* 2.0 */
extern const gf32 lbl_8027A71C;    /* 3.0 */
extern const gf32 lbl_8027A720;    /* 0.5 */
extern const gf64 lbl_8027A740;    /* 0.1 */
extern const gf64 lbl_8027A748;    /* 0.5 */
extern const gf32 lbl_8027A750;    /* 0.33 */
extern const gf32 lbl_8027A754;    /* 0.66 */
extern const gf32 lbl_80204DC0[3]; /* caída por frame de los puntos sueltos: 0.4, 0.3, 0.2 */
void* fn_8001D71C(s32 i);                              /* camera.c */
u8* fn_8004F570(u8* c);                                /* code_8004cfac.c */
u32 fn_801147EC(void* c, s32 i);                       /* code_8010a6ac.c: modelo i de la ficha de c */
u32 fn_8011482C(void* c, s32 i);                       /* code_8010a6ac.c: modelo i del personaje c */
void* fn_80114B0C(void* ap, void* mp, s32 i, s32 alt); /* code_8010a6ac.c: matriz del hueco i */
f32 fn_80062090(void);                                 /* stage.c */
void PSMTXMultVec(const f32* m, const void* src, void* dst);
f32 PSVECMag(const void* v);
s32 fn_8011FD54(void* op);
void fn_80121120(void* op, void* dp);

/* los vectores locales gf32[3] (big-endian, como en la RAM de consola) van como void* a PSVECMag y PSMTXMultVec, que los
 * leen y escriben en big-endian: el aviso -Wscalar-storage-order no aplica */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wscalar-storage-order"
#define RB_U32(a) (DP(gu32, (a))->v)
#define RB_S32(a) (DP(gs32, (a))->v)
#define RB_U8(a)  (DP(gu8, (a))->v)
#define RB_F32(a) (DP(gf32, (a))->v)
/* entero → float con signo (el 0x43300000_80000000 del asm + fsubs) */
#define RB_I2F(x) ((f32)(s32)(x))
/* campo s32 menos 1 con la vuelta de 32 bits (subi del asm) */
#define RB_M1(a) ((s32)((u32)RB_S32(a) - 1u))

/* v / |v| en out (puede ser v); con |v| = 0 (fcmpu), v.x += 1e-5 antes y otra PSVECMag */
static void rb_unit_de50b(gf32* v, gf32* out) {
    f32 m = PSVECMag(v);
    f32 inv;

    if (lbl_8027A704.v == m) {
        v[0].v = PPC_FADDS(v[0].v, lbl_8027A70C.v);
        m = PSVECMag(v);
    }
    inv = PPC_FDIVS(lbl_8027A708.v, m);
    out[0].v = PPC_FMULS(v[0].v, inv);
    out[1].v = PPC_FMULS(v[1].v, inv);
    out[2].v = PPC_FMULS(v[2].v, inv);
}

/* cuadrática de Bézier en t: (p0·u² + p1·(2u)·t) + p2·t², u = 1 - t (sumas en el orden del asm) */
static void rb_bez2_de50b(f32* r, f32 t, const gf32* p0, const gf32* p1, const gf32* p2) {
    f32 u = PPC_FSUBS(lbl_8027A708.v, t);
    f32 tt = PPC_FMULS(t, t), uu = PPC_FMULS(u, u);
    f32 k = PPC_FMULS(PPC_FMULS(lbl_8027A718.v, u), t);
    int i;

    for (i = 0; i < 3; i++) {
        r[i] = PPC_FADDS(PPC_FADDS(PPC_FMULS(p0[i].v, uu), PPC_FMULS(p1[i].v, k)), PPC_FMULS(p2[i].v, tt));
    }
}

/* cúbica de Bézier en t: (p0·u³ + p1·t·3u²) + (p2·3u·t² + p3·t³) */
static void rb_bez3_de50b(f32* r, f32 t, const gf32* p0, const gf32* p1, const gf32* p2, const gf32* p3) {
    f32 u = PPC_FSUBS(lbl_8027A708.v, t);
    f32 tt = PPC_FMULS(t, t), uu = PPC_FMULS(u, u);
    f32 u3 = PPC_FMULS(lbl_8027A71C.v, u);
    f32 ttt = PPC_FMULS(t, tt), uuu = PPC_FMULS(u, uu);
    f32 k1 = PPC_FMULS(t, PPC_FMULS(lbl_8027A71C.v, uu));
    f32 k2 = PPC_FMULS(u3, tt);
    int i;

    for (i = 0; i < 3; i++) {
        r[i] = PPC_FADDS(PPC_FADDS(PPC_FMULS(p0[i].v, uuu), PPC_FMULS(p1[i].v, k1)),
                         PPC_FADDS(PPC_FMULS(p2[i].v, k2), PPC_FMULS(p3[i].v, ttt)));
    }
}

static void rb_put3_de50b(u32 d, const f32* r) {
    RB_F32(d + 0x0) = r[0];
    RB_F32(d + 0x4) = r[1];
    RB_F32(d + 0x8) = r[2];
}

static void rb_cpy3_de50b(u32 d, u32 s) {
    RB_F32(d + 0x0) = RB_F32(s + 0x0);
    RB_F32(d + 0x4) = RB_F32(s + 0x4);
    RB_F32(d + 0x8) = RB_F32(s + 0x8);
}

/* la cola e+0x54 se corre un punto: e54[i] = e54[i - 1] de n - 1 a 1 (el asm relee +0x54 en cada punto) */
static void rb_shift_de50b(u32 o, u32 e) {
    s32 i;

    for (i = RB_M1(o + 0x24); i > 0; i--) {
        u32 b = RB_U32(e + 0x54);

        rb_cpy3_de50b(b + (u32)i * 12u, b + (u32)(i - 1) * 12u);
    }
}

/* punto medio de a y b: b + 0.5·(a - b) */
static void rb_mid_de50b(f32* r, const gf32* a, const gf32* b) {
    int i;

    for (i = 0; i < 3; i++) r[i] = PPC_FMADDS(lbl_8027A720.v, PPC_FSUBS(a[i].v, b[i].v), b[i].v);
}

s32 fn_8011FD54(void* op) {
    u32 o = GADDR(op);
    u32 nd = RB_U32(o + 0x44);
    s32 cnt = 0;
    u32 e;

    while ((e = RB_U32(nd + 0x0)) != 1) {
        switch (RB_S32(e + 0x2C)) {
        case 0: {
            gf32 A[3], B[3];
            f32 r[3], s, step;
            u32 k, b, d;
            s32 n, q, idx, i;

            RB_U32(e + 0xD4) = RB_U32(e + 0xD4) + 1u;
            PSMTXMultVec(DP(f32, RB_U32(e + 0x34)), DP(void, e + 0x3C), A);
            PSMTXMultVec(DP(f32, RB_U32(e + 0x38)), DP(void, e + 0x48), B);
            k = RB_U32(e + 0x28);
            if (k <= 6) {
                f32 t = PPC_FDIVS(RB_I2F(RB_U32(e + 0xD4)), RB_I2F(RB_U32(e + 0xD8)));

                if ((k & 1) == 0) rb_bez2_de50b(r, t, A, DP(gf32, e + 0xAC), B);
                else rb_bez3_de50b(r, t, A, DP(gf32, e + 0xAC), DP(gf32, e + 0xB8), B);
                rb_put3_de50b(e + 0x98, r);
            }
            /* la cola se corre y la punta nueva entra en e54[0] */
            rb_shift_de50b(o, e);
            rb_cpy3_de50b(RB_U32(e + 0x54), e + 0x98);
            /* curva: cúbica de A a e54[0] por e54[idx] y e54[q] (q = n/4, idx = n - 1 - q; con n < 4, 1 y 0) */
            n = RB_S32(o + 0x24);
            if (n < 4) {
                q = 0;
                idx = 1;
            } else {
                q = n / 4;
                idx = n - 1 - q;
            }
            step = PPC_FDIVS(lbl_8027A708.v, RB_I2F(RB_M1(o + 0x28)));
            s = lbl_8027A704.v;
            for (i = 0, d = 0; i < RB_M1(o + 0x28); i++, d += 12) {
                b = RB_U32(e + 0x54);
                rb_bez3_de50b(r, s, A, DP(gf32, b + (u32)idx * 12u), DP(gf32, b + (u32)q * 12u), DP(gf32, b));
                s = PPC_FADDS(s, step);
                rb_put3_de50b(RB_U32(e + 0x58) + d, r);
            }
            rb_cpy3_de50b(RB_U32(e + 0x58) + (u32)RB_M1(o + 0x28) * 12u, e + 0x98);
            /* al acabar el recorrido: la cola en recta del punto medio de los extremos a e54[idx - q/2], y fase 1 */
            if (RB_S32(e + 0xD4) >= RB_S32(e + 0xD8)) {
                gf32 C[3];
                f32 M[3];
                u32 c = RB_U32(e + 0x54) + (u32)(idx - q / 2) * 12u;

                C[0].v = RB_F32(c + 0x0);
                C[1].v = RB_F32(c + 0x4);
                C[2].v = RB_F32(c + 0x8);
                rb_mid_de50b(M, A, B);
                s = lbl_8027A704.v;
                step = PPC_FDIVS(lbl_8027A708.v, RB_I2F(RB_M1(o + 0x24)));
                for (i = 0, d = 0; i < RB_M1(o + 0x24); i++, d += 12) {
                    u32 p = RB_U32(e + 0x54) + d;

                    RB_F32(p + 0x0) = PPC_FMADDS(s, PPC_FSUBS(C[0].v, M[0]), M[0]);
                    RB_F32(p + 0x4) = PPC_FMADDS(s, PPC_FSUBS(C[1].v, M[1]), M[1]);
                    RB_F32(p + 0x8) = PPC_FMADDS(s, PPC_FSUBS(C[2].v, M[2]), M[2]);
                    s = PPC_FADDS(s, step);
                }
                d = RB_U32(e + 0x54) + (u32)RB_M1(o + 0x24) * 12u;
                RB_F32(d + 0x0) = C[0].v;
                RB_F32(d + 0x4) = C[1].v;
                RB_F32(d + 0x8) = C[2].v;
                RB_S32(e + 0x2C) = 1;
            }
            cnt++;
            break;
        }
        case 1: {
            gf32 A[3], B[3];
            f32 r[3], s, step;
            s32 i;
            u32 d;

            rb_shift_de50b(o, e);
            PSMTXMultVec(DP(f32, RB_U32(e + 0x34)), DP(void, e + 0x3C), A);
            PSMTXMultVec(DP(f32, RB_U32(e + 0x38)), DP(void, e + 0x48), B);
            rb_mid_de50b(r, A, B);
            rb_put3_de50b(RB_U32(e + 0x54), r);
            /* curva: cuadrática de A a B por el último punto de la cola */
            step = PPC_FDIVS(lbl_8027A708.v, RB_I2F(RB_M1(o + 0x28)));
            s = lbl_8027A704.v;
            for (i = 0, d = 0; i < RB_M1(o + 0x28); i++, d += 12) {
                u32 l = RB_U32(e + 0x54) + (u32)RB_M1(o + 0x24) * 12u;

                rb_bez2_de50b(r, s, A, DP(gf32, l), B);
                s = PPC_FADDS(s, step);
                rb_put3_de50b(RB_U32(e + 0x58) + d, r);
            }
            d = RB_U32(e + 0x58) + (u32)RB_M1(o + 0x28) * 12u;
            RB_F32(d + 0x0) = B[0].v;
            RB_F32(d + 0x4) = B[1].v;
            RB_F32(d + 0x8) = B[2].v;
            cnt++;
            break;
        }
        case 2: {
            f32 r[3], s, step;
            s32 k, i;
            u32 d;

            PSMTXMultVec(DP(f32, RB_U32(e + 0x34)), DP(void, e + 0x3C), DP(void, e + 0x5C));
            /* puntos 1-3 (+0x68, +0x74, +0x80): caen, no bajan del suelo y se recogen hacia el anterior a su longitud */
            for (k = 1; k < 4; k++) {
                u32 pk = e + 0xC * (u32)k, pp = pk - 0xC;
                gf32 v[3];
                f32 m, ex;

                RB_F32(pk + 0x60) = PPC_FSUBS(RB_F32(pk + 0x60), lbl_80204DC0[k - 1].v);
                m = fn_80062090();
                if (RB_F32(pk + 0x60) < m) RB_F32(pk + 0x60) = fn_80062090();
                v[0].v = PPC_FSUBS(RB_F32(pp + 0x5C), RB_F32(pk + 0x5C));
                v[1].v = PPC_FSUBS(RB_F32(pp + 0x60), RB_F32(pk + 0x60));
                v[2].v = PPC_FSUBS(RB_F32(pp + 0x64), RB_F32(pk + 0x64));
                ex = PPC_FSUBS(PSVECMag(v), RB_F32(e + 0x88 + 4 * (u32)k));
                if (ex > lbl_8027A704.v) {
                    gf32 nv[3];

                    rb_unit_de50b(v, nv);
                    RB_F32(pk + 0x5C) = PPC_FADDS(RB_F32(pk + 0x5C), PPC_FMULS(nv[0].v, ex));
                    RB_F32(pk + 0x60) = PPC_FADDS(RB_F32(pk + 0x60), PPC_FMULS(nv[1].v, ex));
                    RB_F32(pk + 0x64) = PPC_FADDS(RB_F32(pk + 0x64), PPC_FMULS(nv[2].v, ex));
                }
            }
            /* curva: cúbica de los cuatro puntos */
            step = PPC_FDIVS(lbl_8027A708.v, RB_I2F(RB_M1(o + 0x28)));
            s = lbl_8027A704.v;
            for (i = 0, d = 0; i < RB_M1(o + 0x28); i++, d += 12) {
                rb_bez3_de50b(r, s, DP(gf32, e + 0x5C), DP(gf32, e + 0x68), DP(gf32, e + 0x74), DP(gf32, e + 0x80));
                s = PPC_FADDS(s, step);
                rb_put3_de50b(RB_U32(e + 0x58) + d, r);
            }
            rb_cpy3_de50b(RB_U32(e + 0x58) + (u32)RB_M1(o + 0x28) * 12u, e + 0x80);
            cnt++;
            break;
        }
        default:
            break;
        }
        nd = RB_U32(nd + 0x8);
    }
    return cnt;
}

/* p + k·v, campo a campo (fadds con frA = el campo) */
static void rb_addk_de50b(u32 p, const gf32* v, f32 k) {
    f32 x = PPC_FMULS(v[0].v, k), y = PPC_FMULS(v[1].v, k), z = PPC_FMULS(v[2].v, k);

    RB_F32(p + 0x0) = PPC_FADDS(RB_F32(p + 0x0), x);
    RB_F32(p + 0x4) = PPC_FADDS(RB_F32(p + 0x4), y);
    RB_F32(p + 0x8) = PPC_FADDS(RB_F32(p + 0x8), z);
}

/* control en p: Q + f·(P - Q) */
static void rb_ctl_de50b(u32 p, f32 f, const gf32* P, const gf32* Q) {
    RB_F32(p + 0x0) = PPC_FMADDS(f, PPC_FSUBS(P[0].v, Q[0].v), Q[0].v);
    RB_F32(p + 0x4) = PPC_FMADDS(f, PPC_FSUBS(P[1].v, Q[1].v), Q[1].v);
    RB_F32(p + 0x8) = PPC_FMADDS(f, PPC_FSUBS(P[2].v, Q[2].v), Q[2].v);
}

void fn_80121120(void* op, void* dp) {
    u32 o = GADDR(op);
    u32 dat = GADDR(dp);
    u32 c = RB_U32(o + 0xC);
    u32 cam = GADDR(fn_8001D71C(0));
    u32 ca = RB_U32(cam + 0x24), cb = RB_U32(cam + 0x28);
    gf32 v[3], dir[3];
    u32 nd, rec;
    s32 i;

    /* la recta de la cámara, normalizada, con el sentido del dueño */
    v[0].v = PPC_FSUBS(RB_F32(ca + 0xC), RB_F32(cb + 0xC));
    v[1].v = PPC_FSUBS(RB_F32(ca + 0x10), RB_F32(cb + 0x10));
    v[2].v = PPC_FSUBS(RB_F32(ca + 0x14), RB_F32(cb + 0x14));
    rb_unit_de50b(v, dir);
    if (RB_S32(c + 0x878) != 0 ? !(RB_U32(RB_U32(c + 0x114)) & 4) : (RB_U32(RB_U32(c + 0x114)) & 4) != 0) {
        dir[0].v = -dir[0].v;
        dir[1].v = -dir[1].v;
        dir[2].v = -dir[2].v;
    }
    nd = RB_U32(o + 0x50);
    rec = dat;
    for (i = 0; RB_U32(nd + 0x0) != 1;) {
        u32 e = RB_U32(nd + 0x0);
        s32 ty = RB_S32(rec + 0x4);
        u32 m27 = 0, m26 = 0, x = 0;
        int ok = 1;

        /* el otro extremo: modelo (+0x110) y huecos (+0x114) */
        if (ty >= 4) {
            if (ty == 6) {
                m27 = fn_801147EC(DP(void, c), 0);
                if (m27 == 0) {
                    m27 = RB_U32(RB_U32(RB_U32(RB_U32(c + 0x974) + 0x4) + 0x0) + 0x110);
                    if (m27 == 0) ok = 0;
                }
                if (ok) {
                    m26 = fn_8011482C(DP(void, c), 2);
                    if (m26 == 0) {
                        m26 = RB_U32(RB_U32(RB_U32(RB_U32(c + 0x974) + 0x4) + 0x0) + 0x114);
                        if (m26 == 0) ok = 0;
                    }
                }
                x = 1;
            } else if (ty > 6) {
                ok = 0;
            } else {
                RB_U32(o + 0x10) = GADDR(fn_8004F570(DP(u8, c)));
            }
        } else if (ty >= 2) {
            RB_U32(o + 0x10) = RB_U32(c + 0x954);
        } else if (ty >= 0) {
            RB_U32(o + 0x10) = RB_U32(c + 0x40);
        } else {
            ok = 0;
        }
        if (ok && !x) {
            u32 r = RB_U32(o + 0x10);

            if (r == 0) {
                ok = 0;
            } else {
                m27 = RB_U32(r + 0x110);
                m26 = RB_U32(r + 0x114);
            }
        }
        if (ok && RB_U32(rec + 0x4) <= 6) {
            u32 t = RB_U32(rec + 0x4);
            gf32 P[3], Q[3], dv[3], cr[3];
            s32 j;
            u32 nx, pv, h;

            RB_U32(e + 0x2C) = 0;
            RB_U32(e + 0x28) = RB_U32(rec + 0x4);
            RB_U32(e + 0x24) = RB_U32(rec + 0x8);
            RB_U32(e + 0xD4) = 0;
            RB_U32(e + 0xD8) = RB_U32(rec + 0xC);
            RB_F32(e + 0xD0) = PPC_FRSP((lbl_8027A740.v * (f64)RB_F32(rec + 0x10)) * lbl_8027A748.v);
            RB_U8(e + 0x121) = RB_U8(rec + 0x14);
            RB_U8(e + 0x122) = RB_U8(rec + 0x15);
            RB_U8(e + 0x123) = RB_U8(rec + 0x16);
            RB_U8(e + 0x124) = RB_U8(rec + 0x17);
            RB_S32(e + 0x128) = -1;
            RB_U32(e + 0x34) = GADDR(fn_80114B0C(DP(void, RB_U32(c + 0x114)), DP(void, RB_U32(c + 0x110)),
                                                 RB_S32(rec + 0x18), -1));
            RB_U32(e + 0x38) = GADDR(fn_80114B0C(DP(void, m26), DP(void, m27), RB_S32(rec + 0x1C), -1));
            RB_F32(e + 0xA4) = PPC_FRSP(lbl_8027A740.v * (f64)RB_F32(rec + 0x20));
            RB_F32(e + 0xA8) = PPC_FRSP(lbl_8027A740.v * (f64)RB_F32(rec + 0x24));
            RB_F32(e + 0x12C) = lbl_8027A708.v;
            PSMTXMultVec(DP(f32, RB_U32(e + 0x34)), DP(void, e + 0x3C), P);
            PSMTXMultVec(DP(f32, RB_U32(e + 0x38)), DP(void, e + 0x48), Q);
            for (j = 0; j < RB_S32(o + 0x24); j++) {
                u32 p = RB_U32(e + 0x54) + (u32)j * 12u;

                RB_F32(p + 0x0) = P[0].v;
                RB_F32(p + 0x4) = P[1].v;
                RB_F32(p + 0x8) = P[2].v;
            }
            /* dv = (Q - P) normalizado; cr = dv × dir normalizado */
            dv[0].v = PPC_FSUBS(Q[0].v, P[0].v);
            dv[1].v = PPC_FSUBS(Q[1].v, P[1].v);
            dv[2].v = PPC_FSUBS(Q[2].v, P[2].v);
            rb_unit_de50b(dv, dv);
            cr[0].v = PPC_FMSUBS(dv[1].v, dir[2].v, PPC_FMULS(dv[2].v, dir[1].v));
            cr[2].v = PPC_FMSUBS(dv[0].v, dir[1].v, PPC_FMULS(dv[1].v, dir[0].v));
            cr[1].v = PPC_FMSUBS(dv[2].v, dir[0].v, PPC_FMULS(dv[0].v, dir[2].v));
            rb_unit_de50b(cr, cr);
            if ((t & 1) == 0) {
                /* cuadrática: un control en el punto medio, -A4 por cr y +A8 por dir */
                rb_ctl_de50b(e + 0xAC, lbl_8027A720.v, P, Q);
                rb_addk_de50b(e + 0xAC, cr, -RB_F32(e + 0xA4));
                rb_addk_de50b(e + 0xAC, dir, RB_F32(e + 0xA8));
            } else {
                /* cúbica: controles al 0.33 (-A4, +A8) y al 0.66 (+A4, -A8) */
                rb_ctl_de50b(e + 0xAC, lbl_8027A750.v, P, Q);
                rb_addk_de50b(e + 0xAC, cr, -RB_F32(e + 0xA4));
                rb_addk_de50b(e + 0xAC, dir, RB_F32(e + 0xA8));
                rb_ctl_de50b(e + 0xB8, lbl_8027A754.v, P, Q);
                rb_addk_de50b(e + 0xB8, cr, RB_F32(e + 0xA4));
                rb_addk_de50b(e + 0xB8, dir, -RB_F32(e + 0xA8));
            }
            /* el hilo pasa de la lista libre (nodo e+0x18) a la activa (nodo e+0xC, tras o+0x44) */
            nx = RB_U32(e + 0x1C);
            pv = RB_U32(e + 0x20);
            RB_U32(nx + 0x8) = pv;
            RB_U32(pv + 0x4) = nx;
            h = RB_U32(o + 0x44);
            RB_U32(h + 0x4) = e + 0xC;
            RB_U32(e + 0xC) = e;
            RB_U32(e + 0x10) = o + 0x3C;
            RB_U32(e + 0x14) = RB_U32(o + 0x44);
            RB_U32(o + 0x44) = e + 0xC;
        }
        i++;
        rec += 0x24;
        if (i >= RB_S32(dat + 0x0)) break;
        nd = RB_U32(nd + 0x8);
    }
}
#undef RB_U32
#undef RB_S32
#undef RB_U8
#undef RB_F32
#undef RB_I2F
#undef RB_M1
#pragma GCC diagnostic pop
/* RKO (28/10/26 18:53) — T5.75 (P3): el efecto de Karasu (15) que crea fn_80122298, desde el asm (era stub; solo lo alcanza su técnica de
 * chakra en SCON4: efecto 0xF del 0x4B/07 de seq6.c, barrido de T7.12, docs/f7/mando.md §8). Con el stub, el efecto no existía.
 *  - fn_80122298(c, d): si lbl_802233A8+0x4 tiene el bit 0x8, c no es NULL y existe la textura 0x39, crea la tarea de
 *    prioridad 0x10 con fn_80121DF8 y 0x54 B de datos (o), un GObj (0x8000, p_link 0x1E) que dibuja fn_8011FC04 (gx_link
 *    0x19, prioridad 0xFF) y libera o con fn_8011EB9C (tipo 0x70). o: +0x0 = d[0], +0x4 estado (0), +0x8 GObj, +0xC c,
 *    +0x14 textura, +0x18 = 0x47C (evento que espera), +0x1C = +0x4 de c + 1, +0x20 n = d[1], +0x24 d2 = d[2], +0x28 d3 =
 *    d[3] (7 como mínimo; cmpwi), +0x2C el pool de n entradas de 0x16C + 12·(d2 + d3) B (M_Alloc_Full, a cero) y tres
 *    listas con centinela incrustado {1, siguiente +0x4, anterior +0x8} en +0x30 (libres), +0x3C (activas) y +0x48
 *    (acabadas). Cada entrada e entra al final de +0x30 por su nodo e+0x0 y al de +0x48 por e+0x18; e+0x54 = e+0x16C (d2
 *    puntos de 12 B) y e+0x58 = e+0x54 + 12·d2 (d3 puntos). Devuelve o (va a r19/r21 del 0x4B/07).
 *  - fn_8011EB9C(o): libera el pool (+0x2C) y la tarea.
 *  - fn_80121DF8(o, msg): proceso de la tarea. Con mensaje: bit 0x1 → fin (estado 0xF0, devuelve 1); bit 0x100 → fin si el
 *    +0x5C del +0x221C de GameCfg vale 0x17 y el +0xC de c vale 2; bit 0x800 (evento de escena): con el evento 0x3E9 en
 *    GameState+0x58, fin salvo con el bit 0x200 de o+0x0; si +0x54/+0x58 de GameState son o+0x1C/o+0x18, según +0x64:
 *    0 → fn_80121120(o, +0x864) y estado 1, 1/2 → fn_80120B60(o, 0/1), 3 → fn_80120B2C(o, +0x864), y TskReciveMsg.
 *    Sin mensaje: con el estado ≠ 0, 0xF0, 0xF1, sin pausa (lbl_80222FB0.value) y +0x868/+0x86C de c ≤ 0, fn_80121C84;
 *    después, estado 0 → 0xF8; 1 → fn_8011FD54 y, si devuelve 0, 0xF8; 0xF0/0xF1 → destruye el GObj, estado -1 y
 *    devuelve 1.
 *  - fn_80120B2C(o, v): en cada entrada activa (lista +0x3C, desde el final), +0x130 = +0x134 = *v y +0x24 |= 2.
 *  - fn_80121C34(o): pasa todas las entradas activas a la lista +0x48 (por su nodo e+0x18), desde el final.
 *  - fn_80121C84(o): por cada entrada activa con +0x24 & 3: con el bit 0x2, +0x12C = +0x130 / +0x134 (enteros con signo
 *    a float, fdivs) y, al llegar +0x130 a 0 (subic. y bgt), quita el 0x2 y la pasa a +0x48; con el bit 0x1, si c (o+0xC)
 *    no tiene el 0x1000 de +0x154 y sí el 0x20000000 de +0x12C, o tiene alguno de 0x108000 en +0x128, y o está en el
 *    estado 1: según e+0x2C, 1 → fn_80120B60(o, 0) y 0/2 → fn_80121C34(o).
 *  - fn_80120B60(o, k): k = 0 o 1 (si no, nada). Por cada entrada activa con +0x2C = 1: con k = 0 intercambia las
 *    matrices +0x34/+0x38 y los puntos +0x3C/+0x48; +0x5C = M(+0x34)·(+0x3C), +0x80 = M(+0x38)·(+0x48), +0x74 = el
 *    último punto de +0x54; m = +0x74 + 0.5·(+0x5C - +0x74) (fmadds) y, si |+0x5C - m| > 10 (fcmpo + ble: con NaN, no),
 *    +0x68 = +0x5C + 5·unitario(+0x74 - +0x5C) (con |·| = 0, la x + 1e-5 antes de normalizar) y +0x8C = 5; si no, +0x68 =
 *    m y +0x8C = esa distancia; +0x90 = |+0x68 - +0x74|, +0x94 = |+0x74 - +0x80| y +0x2C = 2. Con k = 1, al final
 *    o+0x10 = 0. Los vectores intermedios van en la pila como gf32[3] (PSVECMag los lee en big-endian). */
#include "game/gobj.h"
#include "game/slib.h"
#include "game/tsk.h"
#include "guest/ppcfp.h"
#include <string.h>

extern u8 lbl_802233A8[];        /* +0x4: bit 0x8 = efectos de Karasu activos */
extern u8 lbl_802261D8[];        /* GameCfg */
extern u8 lbl_802137B8[];        /* rutas de las texturas de fn_801224D8 */
extern gu32 lbl_802773F8;        /* pool de tareas de fn_801224D8 (nadie lo crea) */
extern u8 lbl_8022342C[];        /* GameState */
extern const gf32 lbl_8027A704;  /* 0.0 */
extern const gf32 lbl_8027A708;  /* 1.0 */
extern const gf32 lbl_8027A70C;  /* 1e-5 */
extern const gf32 lbl_8027A720;  /* 0.5 */
extern const gf64 lbl_8027A730;  /* 10.0 */
extern const gf32 lbl_8027A738;  /* 5.0 */
void* get_texture_by_id(u16 id);
void fn_801D8520(HSD_GObj* gobj, void* cb, u8 gx_link, u8 priority);
void fn_801D8F38(HSD_GObj* gobj, u8 kind, void* remove, void* data);
void PSMTXMultVec(const f32* m, const void* src, void* dst);
f32 PSVECMag(const void* v);
void fn_8011FC04(void* gobj, int pass);       /* dibujo (fork A, de50_render.c) */
s32 fn_8011FD54(void* op);                    /* por frame en el estado 1 (fork B, de50_task.c) */
void fn_80121120(void* op, void* dp);         /* evento 0 (fork B, de50_task.c) */
void fn_8011EB9C(void* o);
void fn_80120B2C(void* o, const void* v);
void fn_80120B60(void* o, s32 k);
void fn_80121C34(void* o);
void fn_80121C84(void* o);
s32 fn_80121DF8(void* task, u32 msg);
s32 fn_80122070(void* task, u32 msg);
void* fn_80122298(void* c, void* d);
void* fn_801224D8(void* c, void* d);
void* fn_800710B0(char* path, u32 flags);              /* modeldyn.c: carga un fichero por nombre */
void* fn_80014F24(int prio, void* fn, void* pool);     /* tsk.c: tarea de un pool */

#define KA_U32(a) (DP(gu32, (a))->v)
#define KA_S32(a) (DP(gs32, (a))->v)
#define KA_F32(a) (DP(gf32, (a))->v)
#define KA_I2F(x) ((f32)(s32)(x))

/* lo común de fn_80122298 y fn_801224D8 tras conseguir la textura y la tarea o: GObj, listas, campos y el pool */
static void* ka_crear_de50(void* c, void* d, u32 o, u32 tex) {
    u32 cc, dd, g, pool, e, last, i, sz, q;

    cc = GADDR(c);
    dd = GADDR(d);
    g = GADDR(fn_801D7D88(0x8000, 0x1E, 0));
    fn_801D8520(DP(HSD_GObj, g), GFNP(fn_8011FC04), 0x19, 0xFF);
    fn_801D8F38(DP(HSD_GObj, g), 0x70, GFNP(fn_8011EB9C), DP(void, o));
    memset(DP(void, o), 0, 0x54);
    KA_U32(o + 0x30) = 1;
    KA_U32(o + 0x34) = o + 0x30;
    KA_U32(o + 0x38) = o + 0x30;
    KA_U32(o + 0x3C) = 1;
    KA_U32(o + 0x40) = o + 0x3C;
    KA_U32(o + 0x44) = o + 0x3C;
    KA_U32(o + 0x48) = 1;
    KA_U32(o + 0x4C) = o + 0x48;
    KA_U32(o + 0x50) = o + 0x48;
    KA_U32(o + 0x0) = KA_U32(dd + 0x0);
    KA_U32(o + 0x18) = 0x47C;
    KA_U32(o + 0x4) = 0;
    KA_U32(o + 0xC) = cc;
    KA_U32(o + 0x1C) = KA_U32(cc + 0x4) + 1;
    KA_U32(o + 0x8) = g;
    KA_U32(o + 0x14) = tex;
    KA_U32(o + 0x20) = KA_U32(dd + 0x4);
    KA_U32(o + 0x24) = KA_U32(dd + 0x8);
    KA_U32(o + 0x28) = KA_U32(dd + 0xC);
    if (KA_S32(o + 0x28) < 7) KA_U32(o + 0x28) = 7;
    sz = KA_U32(o + 0x20) * (KA_U32(o + 0x24) * 0xCu + KA_U32(o + 0x28) * 0xCu + 0x16Cu);
    pool = GADDR(M_Alloc_Full(lbl_80222BA8, sz));
    memset(DP(void, pool), 0, sz);
    KA_U32(o + 0x2C) = pool;
    e = pool;
    for (i = 0; (s32)i < KA_S32(o + 0x20); i++) {
        /* al final de la lista +0x30 por e+0x0 y al de +0x48 por e+0x18 */
        last = KA_U32(o + 0x38);
        KA_U32(last + 0x4) = e;
        KA_U32(e + 0x0) = e;
        KA_U32(e + 0x4) = o + 0x30;
        KA_U32(e + 0x8) = KA_U32(o + 0x38);
        KA_U32(o + 0x38) = e;
        last = KA_U32(o + 0x50);
        KA_U32(last + 0x4) = e + 0x18;
        KA_U32(e + 0x18) = e;
        KA_U32(e + 0x1C) = o + 0x48;
        KA_U32(e + 0x20) = KA_U32(o + 0x50);
        KA_U32(o + 0x50) = e + 0x18;
        /* el asm lee +0x24 antes de escribir e+0x54 y +0x28 antes de e+0x58 */
        q = KA_U32(o + 0x24) * 0xCu;
        KA_U32(e + 0x54) = e + 0x16C;
        q += e + 0x16C;
        sz = KA_U32(o + 0x28) * 0xCu;
        KA_U32(e + 0x58) = q;
        e = q + sz;
    }
    return DP(void, o);
}

void* fn_80122298(void* c, void* d) {
    u32 tex, o;

    if ((((gu32*)(lbl_802233A8 + 0x4))->v & 8) == 0) return NULL;
    if (c == NULL) return NULL;
    tex = GADDR(get_texture_by_id(0x39));
    if (tex == 0) return NULL;
    o = GADDR(TskSetPrevMalloc(0x10, GFNP(fn_80121DF8), 0x54));
    if (o == 0) return NULL;
    return ka_crear_de50(c, d, o, tex);
}

/* RKO (28/10/26 19:28) — T5.75 (P3): fn_801224D8 (efecto 6 del 0x4B/07), desde el asm: como fn_80122298, pero la textura es el fichero
 * lbl_802137B8[0], [1] o [2] (fn_800710B0 con 0x808) según c+0x1C (0xE → [1], 0xF → [2], el resto [0]) y la tarea (fn_80122070)
 * sale del pool lbl_802773F8 (fn_80014F24). En el DOL nadie escribe lbl_802773F8 (solo esta función lo lee), así que con
 * la textura cargada fn_80014F24 desreferencia un pool NULL: en la consola fallaría igual que aquí (DP de NULL). Ningún
 * escenario ni barrido lo alcanza; va portada para cerrar la TU. */
void* fn_801224D8(void* c, void* d) {
    u32 tex, o;
    s32 k;

    if ((((gu32*)(lbl_802233A8 + 0x4))->v & 8) == 0) return NULL;
    if (c == NULL) return NULL;
    k = KA_S32(GADDR(c) + 0x1C);
    if (k == 0xF) {
        tex = GADDR(fn_800710B0(DP(char, ((gu32*)(lbl_802137B8 + 0x8))->v), 0x808));
    } else if (k == 0xE) {
        tex = GADDR(fn_800710B0(DP(char, ((gu32*)(lbl_802137B8 + 0x4))->v), 0x808));
    } else {
        tex = GADDR(fn_800710B0(DP(char, ((gu32*)(lbl_802137B8 + 0x0))->v), 0x808));
    }
    if (tex == 0) return NULL;
    o = GADDR(fn_80014F24(0x10, GFNP(fn_80122070), DP(void, lbl_802773F8.v)));
    if (o == 0) return NULL;
    return ka_crear_de50(c, d, o, tex);
}

void fn_8011EB9C(void* o) {
    SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, KA_U32(GADDR(o) + 0x2C)));
    TskFree(o);
}

void fn_80120B2C(void* o, const void* v) {
    u32 n = KA_U32(GADDR(o) + 0x44);
    u32 e;

    for (;;) {
        e = KA_U32(n + 0x0);
        if (e == 1) break;
        KA_U32(e + 0x134) = ((const gu32*)v)->v;
        KA_U32(e + 0x130) = ((const gu32*)v)->v;
        KA_U32(e + 0x24) |= 2;
        n = KA_U32(n + 0x8);
    }
}

/* la entrada e sale de las activas (nodo e+0xC: siguiente +0x10, anterior +0x14) y entra al final de +0x48 por e+0x18 */
static void ka_acabar_de50(u32 o, u32 e) {
    u32 nx = KA_U32(e + 0x10);
    u32 pv = KA_U32(e + 0x14);

    KA_U32(nx + 0x8) = pv;
    KA_U32(pv + 0x4) = nx;
    KA_U32(KA_U32(o + 0x50) + 0x4) = e + 0x18;
    KA_U32(e + 0x18) = e;
    KA_U32(e + 0x1C) = o + 0x48;
    KA_U32(e + 0x20) = KA_U32(o + 0x50);
    KA_U32(o + 0x50) = e + 0x18;
}

void fn_80121C34(void* o) {
    u32 oo = GADDR(o);
    u32 n = KA_U32(oo + 0x44);
    u32 e;

    for (;;) {
        e = KA_U32(n + 0x0);
        if (e == 1) break;
        ka_acabar_de50(oo, e);
        n = KA_U32(n + 0x8);
    }
}

void fn_80121C84(void* o) {
    u32 oo = GADDR(o);
    u32 n = KA_U32(oo + 0x44);
    u32 e, c, f;

    for (;;) {
        e = KA_U32(n + 0x0);
        if (e == 1) break;
        f = KA_U32(e + 0x24);
        if ((f & 3) == 0) goto sigue;
        if (f & 2) {
            s32 k;

            KA_F32(e + 0x12C) = PPC_FDIVS(KA_I2F(KA_U32(e + 0x130)), KA_I2F(KA_U32(e + 0x134)));
            k = (s32)(KA_U32(e + 0x130) - 1);
            KA_S32(e + 0x130) = k;
            if (k <= 0) {
                KA_U32(e + 0x24) &= ~2u;
                ka_acabar_de50(oo, e);
            }
        }
        if ((KA_U32(e + 0x24) & 1) == 0) goto sigue;
        c = KA_U32(oo + 0xC);
        if ((KA_U32(c + 0x154) & 0x1000) != 0 || (KA_U32(c + 0x12C) & 0x20000000) == 0) {
            if ((KA_U32(c + 0x128) & 0x108000) == 0) goto sigue;
        }
        if (KA_S32(oo + 0x4) != 1) goto sigue;
        switch (KA_S32(e + 0x2C)) {
        case 0:
        case 2:
            fn_80121C34(o);
            break;
        case 1:
            fn_80120B60(o, 0);
            break;
        default:
            break;
        }
    sigue:
        n = KA_U32(n + 0x8);
    }
}

/* lo que fn_80120B60 hace con cada entrada activa e, tras +0x5C = M(+0x34)·(+0x3C) */
static void ka_tramo_de50(u32 o, u32 e) {
    u32 q;
    gf32 u[3], d[3];
    f32 k, mag, s;

    PSMTXMultVec(DP(f32, KA_U32(e + 0x38)), DP(void, e + 0x48), DP(void, e + 0x80));
    q = KA_U32(e + 0x54) + (KA_U32(o + 0x24) - 1) * 0xCu;
    k = lbl_8027A720.v;
    KA_F32(e + 0x74) = KA_F32(q + 0x0);
    KA_F32(e + 0x78) = KA_F32(q + 0x4);
    KA_F32(e + 0x7C) = KA_F32(q + 0x8);
    /* d = m (punto medio) y u = +0x5C - m */
    d[0].v = PPC_FMADDS(k, PPC_FSUBS(KA_F32(e + 0x5C), KA_F32(e + 0x74)), KA_F32(e + 0x74));
    u[0].v = PPC_FSUBS(KA_F32(e + 0x5C), d[0].v);
    d[1].v = PPC_FMADDS(k, PPC_FSUBS(KA_F32(e + 0x60), KA_F32(e + 0x78)), KA_F32(e + 0x78));
    u[1].v = PPC_FSUBS(KA_F32(e + 0x60), d[1].v);
    d[2].v = PPC_FMADDS(k, PPC_FSUBS(KA_F32(e + 0x64), KA_F32(e + 0x7C)), KA_F32(e + 0x7C));
    u[2].v = PPC_FSUBS(KA_F32(e + 0x64), d[2].v);
    mag = PSVECMag((void*)u);
    if ((f64)mag > lbl_8027A730.v) {
        d[0].v = PPC_FSUBS(KA_F32(e + 0x74), KA_F32(e + 0x5C));
        d[1].v = PPC_FSUBS(KA_F32(e + 0x78), KA_F32(e + 0x60));
        d[2].v = PPC_FSUBS(KA_F32(e + 0x7C), KA_F32(e + 0x64));
        mag = PSVECMag((void*)d);
        if (lbl_8027A704.v == mag) {
            d[0].v = PPC_FADDS(d[0].v, lbl_8027A70C.v);
            mag = PSVECMag((void*)d);
        }
        s = PPC_FDIVS(lbl_8027A708.v, mag);
        d[0].v = PPC_FMULS(d[0].v, s);
        d[1].v = PPC_FMULS(d[1].v, s);
        d[2].v = PPC_FMULS(d[2].v, s);
        u[0].v = PPC_FMULS(d[0].v, lbl_8027A738.v);
        u[1].v = PPC_FMULS(d[1].v, lbl_8027A738.v);
        u[2].v = PPC_FMULS(d[2].v, lbl_8027A738.v);
        KA_F32(e + 0x68) = PPC_FADDS(KA_F32(e + 0x5C), u[0].v);
        KA_F32(e + 0x6C) = PPC_FADDS(KA_F32(e + 0x60), u[1].v);
        KA_F32(e + 0x70) = PPC_FADDS(KA_F32(e + 0x64), u[2].v);
        KA_F32(e + 0x8C) = lbl_8027A738.v;
    } else {
        KA_F32(e + 0x68) = d[0].v;
        KA_F32(e + 0x6C) = d[1].v;
        KA_F32(e + 0x70) = d[2].v;
        KA_F32(e + 0x8C) = mag;
    }
    d[0].v = PPC_FSUBS(KA_F32(e + 0x68), KA_F32(e + 0x74));
    d[1].v = PPC_FSUBS(KA_F32(e + 0x6C), KA_F32(e + 0x78));
    d[2].v = PPC_FSUBS(KA_F32(e + 0x70), KA_F32(e + 0x7C));
    KA_F32(e + 0x90) = PSVECMag((void*)d);
    d[0].v = PPC_FSUBS(KA_F32(e + 0x74), KA_F32(e + 0x80));
    d[1].v = PPC_FSUBS(KA_F32(e + 0x78), KA_F32(e + 0x84));
    d[2].v = PPC_FSUBS(KA_F32(e + 0x7C), KA_F32(e + 0x88));
    KA_F32(e + 0x94) = PSVECMag((void*)d);
    KA_U32(e + 0x2C) = 2;
}

void fn_80120B60(void* o, s32 k) {
    u32 oo = GADDR(o);
    u32 n, e;

    if (k == 0) {
        n = KA_U32(oo + 0x44);
        for (;;) {
            e = KA_U32(n + 0x0);
            if (e == 1) break;
            if (KA_S32(e + 0x2C) == 1) {
                u32 t = KA_U32(e + 0x38);
                f32 x = KA_F32(e + 0x48), y = KA_F32(e + 0x4C), z = KA_F32(e + 0x50);

                KA_U32(e + 0x38) = KA_U32(e + 0x34);
                KA_U32(e + 0x34) = t;
                KA_F32(e + 0x48) = KA_F32(e + 0x3C);
                KA_F32(e + 0x4C) = KA_F32(e + 0x40);
                KA_F32(e + 0x50) = KA_F32(e + 0x44);
                KA_F32(e + 0x3C) = x;
                KA_F32(e + 0x40) = y;
                KA_F32(e + 0x44) = z;
                PSMTXMultVec(DP(f32, KA_U32(e + 0x34)), DP(void, e + 0x3C), DP(void, e + 0x5C));
                ka_tramo_de50(oo, e);
            }
            n = KA_U32(n + 0x8);
        }
    } else if (k == 1) {
        n = KA_U32(oo + 0x44);
        for (;;) {
            e = KA_U32(n + 0x0);
            if (e == 1) break;
            if (KA_S32(e + 0x2C) == 1) {
                PSMTXMultVec(DP(f32, KA_U32(e + 0x34)), DP(void, e + 0x3C), DP(void, e + 0x5C));
                ka_tramo_de50(oo, e);
            }
            n = KA_U32(n + 0x8);
        }
        KA_U32(oo + 0x10) = 0;
    }
}

/* el proceso de fn_80121DF8 y fn_80122070: la segunda no mira el bit 0x100 del mensaje (fin100 = 0) */
static s32 ka_proc_de50(void* task, u32 msg, s32 fin100) {
    u32 o = GADDR(task);
    u8* g = lbl_8022342C;
    s32 r = 0;
    s32 st;

    if (msg != 0) {
        if (msg & 1) {
            KA_U32(o + 0x4) = 0xF0;
            return 1;
        }
        if (fin100 && (msg & 0x100)) {
            if (KA_S32(KA_U32(GADDR(lbl_802261D8) + 0x221C) + 0x5C) == 0x17 && KA_S32(KA_U32(o + 0xC) + 0xC) == 2) {
                KA_U32(o + 0x4) = 0xF0;
                return 1;
            }
        }
        if (msg & 0x800) {
            s32 ev = ((gs32*)(g + 0x58))->v;

            if (ev == 0x3E9) {
                if (KA_U32(o + 0x0) & 0x200) return 0;
                KA_U32(o + 0x4) = 0xF0;
                return 1;
            }
            if (((gs32*)(g + 0x54))->v == KA_S32(o + 0x1C) && ev == KA_S32(o + 0x18)) {
                switch (((gs32*)(g + 0x64))->v) {
                case 0:
                    fn_80121120(task, DP(void, ((gu32*)(g + 0x864))->v));
                    KA_U32(o + 0x4) = 1;
                    TskReciveMsg();
                    break;
                case 1:
                    fn_80120B60(task, 0);
                    TskReciveMsg();
                    break;
                case 2:
                    fn_80120B60(task, 1);
                    TskReciveMsg();
                    break;
                case 3:
                    fn_80120B2C(task, DP(void, ((gu32*)(g + 0x864))->v));
                    TskReciveMsg();
                    break;
                default:
                    break;
                }
                return 0;
            }
        }
        return 0;
    }
    st = KA_S32(o + 0x4);
    if (st != 0 && st != 0xF0 && st != 0xF1) {
        u32 c;

        if (lbl_80222FB0.value != 0) return 0;
        c = KA_U32(o + 0xC);
        if (KA_S32(c + 0x868) > 0) return 0;
        if (KA_S32(c + 0x86C) > 0) return 0;
        fn_80121C84(task);
    }
    switch (KA_S32(o + 0x4)) {
    case 0:
        KA_U32(o + 0x4) = 0xF8;
        break;
    case 1:
        if (fn_8011FD54(task) == 0) KA_U32(o + 0x4) = 0xF8;
        break;
    case 0xF0:
        KA_U32(o + 0x4) = 0xF1;
        /* fall through */
    case 0xF1:
        fn_801D7E68(DP(HSD_GObj, KA_U32(o + 0x8)));
        KA_S32(o + 0x4) = -1;
        r = 1;
        break;
    default:
        break;
    }
    return r;
}

s32 fn_80121DF8(void* task, u32 msg) {
    return ka_proc_de50(task, msg, 1);
}

/* RKO (28/10/26 19:28) — T5.75 (P3): fn_80122070, la tarea de fn_801224D8, desde el asm: como fn_80121DF8 sin la salida por el bit 0x100 */
s32 fn_80122070(void* task, u32 msg) {
    return ka_proc_de50(task, msg, 0);
}
#undef KA_U32
#undef KA_S32
#undef KA_F32
#undef KA_I2F
/* RKO (28/10/26 18:49) — T5.75 (P3): fn_801228BC, desde el asm (era stub; solo la alcanza la técnica de chakra de Karasu (15) en SCON4,
 * barrido de T7.12, docs/f7/mando.md §8; es el efecto 9 del 0x4B/07 de seq6.c, con el personaje c). Evento de escena 0 de cámara: según
 * c+0x20 (0 o 1; cualquier otro valor, todo a 0) y el escenario (GameCfg lbl_802261D8+0x90, 0..0x20 sin signo; fuera de rango,
 * como el 0), tres floats de .sdata2 en GameState +0xAF0/+0xAF4/+0xAF8 y dos enteros en +0x64/+0x68; luego c en +0x860, el
 * evento 0 en +0x58, el +0x4 de c + 1 en +0x54 y el mensaje 0x800 a las tareas de prioridad 0x10, una vez. Las dos tablas de
 * salto del asm (jumptable_8021391C para c+0x20 = 0 y jumptable_80213898 para 1) van como tablas de datos: las direcciones de
 * los floats (se leen de la RAM de consola, como el lfs del asm) y los dos enteros de cada caso, sacadas del asm con
 * build/t575/p3/py/tabla28bc.py; la entrada 0 de las dos es el bloque por defecto (0, 0, 0; 0; 0x5000). */
extern u8 lbl_802261D8[];        /* GameCfg: +0x90 escenario */
extern u8 lbl_8022342C[];        /* GameState */
extern gf32 lbl_8027A75C;        /* 0.0 (sin const: así lo declara ya la TU) */
int TskSendMsgTOT(int prio, int msg, int cnt);
void fn_801228BC(void* c);

typedef struct { u32 x, y, z, a, b; } Ev28bcCam;
static const Ev28bcCam ev28bc_cam[2][0x21] = {
    { /* c+0x20 = 0 (jumptable_8021391C) */
        { 0x8027A75Cu, 0x8027A75Cu, 0x8027A75Cu, 0x00000000u, 0x00005000u }, /*  0 */
        { 0x8027A768u, 0x8027A76Cu, 0x8027A770u, 0x0000871Cu, 0xFFFFD000u }, /*  1 */
        { 0x8027A774u, 0x8027A778u, 0x8027A77Cu, 0x0000AE38u, 0x00007000u }, /*  2 */
        { 0x8027A780u, 0x8027A784u, 0x8027A788u, 0x0000EAAAu, 0x00005000u }, /*  3 */
        { 0x8027A78Cu, 0x8027A75Cu, 0x8027A790u, 0x00000000u, 0x00003000u }, /*  4 */
        { 0x8027A794u, 0x8027A75Cu, 0x8027A798u, 0x0000EAAAu, 0x00005000u }, /*  5 */
        { 0x8027A79Cu, 0x8027A7A0u, 0x8027A7A4u, 0x0000EAAAu, 0x00005000u }, /*  6 */
        { 0x8027A7A8u, 0x8027A7ACu, 0x8027A7B0u, 0x00000000u, 0x00003000u }, /*  7 */
        { 0x8027A7B4u, 0x8027A7B8u, 0x8027A7BCu, 0x00008000u, 0xFFFFB000u }, /*  8 */
        { 0x8027A768u, 0x8027A7C0u, 0x8027A770u, 0x00008000u, 0xFFFFD000u }, /*  9 */
        { 0x8027A774u, 0x8027A778u, 0x8027A77Cu, 0x0000AE38u, 0x00007000u }, /* 10 */
        { 0x8027A780u, 0x8027A784u, 0x8027A788u, 0x0000EAAAu, 0x00005000u }, /* 11 */
        { 0x8027A78Cu, 0x8027A75Cu, 0x8027A790u, 0x00000000u, 0x00003000u }, /* 12 */
        { 0x8027A794u, 0x8027A75Cu, 0x8027A798u, 0x0000EAAAu, 0x00005000u }, /* 13 */
        { 0x8027A7C4u, 0x8027A7A0u, 0x8027A7C8u, 0x00000000u, 0x00003000u }, /* 14 */
        { 0x8027A7CCu, 0x8027A7D0u, 0x8027A7D4u, 0x00000000u, 0x00003000u }, /* 15 */
        { 0x8027A7D8u, 0x8027A7DCu, 0x8027A7E0u, 0x000078E3u, 0xFFFFB000u }, /* 16 */
        { 0x8027A7E4u, 0x8027A7E8u, 0x8027A7ECu, 0x00004000u, 0x00001000u }, /* 17 */
        { 0x8027A7F0u, 0x8027A7F4u, 0x8027A7F8u, 0x0000871Cu, 0xFFFFB000u }, /* 18 */
        { 0x8027A7F0u, 0x8027A7F4u, 0x8027A7F8u, 0x0000871Cu, 0xFFFFB000u }, /* 19 */
        { 0x8027A75Cu, 0x8027A75Cu, 0x8027A7FCu, 0x00000000u, 0x00003000u }, /* 20 */
        { 0x8027A800u, 0x8027A804u, 0x8027A808u, 0x00000000u, 0x00003000u }, /* 21 */
        { 0x8027A75Cu, 0x8027A80Cu, 0x8027A810u, 0x00000000u, 0x00003000u }, /* 22 */
        { 0x8027A814u, 0x8027A75Cu, 0x8027A818u, 0x0000871Cu, 0xFFFF9000u }, /* 23 */
        { 0x8027A81Cu, 0x8027A820u, 0x8027A824u, 0xFFFFC000u, 0x00007000u }, /* 24 */
        { 0x8027A828u, 0x8027A82Cu, 0x8027A830u, 0xFFFFC000u, 0x00005000u }, /* 25 */
        { 0x8027A834u, 0x8027A838u, 0x8027A83Cu, 0xFFFFC000u, 0x00005000u }, /* 26 */
        { 0x8027A840u, 0x8027A844u, 0x8027A848u, 0xFFFFC000u, 0x00005000u }, /* 27 */
        { 0x8027A84Cu, 0x8027A850u, 0x8027A854u, 0xFFFFD556u, 0x00005000u }, /* 28 */
        { 0x8027A858u, 0x8027A85Cu, 0x8027A860u, 0xFFFFC000u, 0x00005000u }, /* 29 */
        { 0x8027A864u, 0x8027A868u, 0x8027A75Cu, 0xFFFFC000u, 0x00005000u }, /* 30 */
        { 0x8027A86Cu, 0x8027A870u, 0x8027A874u, 0xFFFFC000u, 0x00005000u }, /* 31 */
        { 0x8027A878u, 0x8027A87Cu, 0x8027A880u, 0xFFFFC000u, 0x00005000u }, /* 32 */
    },
    { /* c+0x20 = 1 (jumptable_80213898) */
        { 0x8027A75Cu, 0x8027A75Cu, 0x8027A75Cu, 0x00000000u, 0x00005000u }, /*  0 */
        { 0x8027A884u, 0x8027A888u, 0x8027A88Cu, 0x00006000u, 0xFFFFF000u }, /*  1 */
        { 0x8027A890u, 0x8027A894u, 0x8027A898u, 0x00006000u, 0xFFFFD000u }, /*  2 */
        { 0x8027A89Cu, 0x8027A784u, 0x8027A8A0u, 0x00006000u, 0xFFFFD000u }, /*  3 */
        { 0x8027A8A4u, 0x8027A75Cu, 0x8027A790u, 0x00000000u, 0x00003000u }, /*  4 */
        { 0x8027A8A8u, 0x8027A8ACu, 0x8027A8B0u, 0x00006000u, 0xFFFFD000u }, /*  5 */
        { 0x8027A8B4u, 0x8027A7A0u, 0x8027A8B8u, 0x00000000u, 0x00003000u }, /*  6 */
        { 0x8027A8BCu, 0x8027A8C0u, 0x8027A8C4u, 0x00008000u, 0xFFFFD000u }, /*  7 */
        { 0x8027A8C8u, 0x8027A8CCu, 0x8027A7BCu, 0x00008000u, 0xFFFFB000u }, /*  8 */
        { 0x8027A884u, 0x8027A8D0u, 0x8027A88Cu, 0x00006000u, 0xFFFFF000u }, /*  9 */
        { 0x8027A890u, 0x8027A894u, 0x8027A898u, 0x00006000u, 0xFFFFD000u }, /* 10 */
        { 0x8027A89Cu, 0x8027A784u, 0x8027A8A0u, 0x00006000u, 0xFFFFD000u }, /* 11 */
        { 0x8027A8A4u, 0x8027A75Cu, 0x8027A790u, 0x00000000u, 0x00003000u }, /* 12 */
        { 0x8027A8A8u, 0x8027A8ACu, 0x8027A8B0u, 0x00006000u, 0xFFFFD000u }, /* 13 */
        { 0x8027A8D4u, 0x8027A7A0u, 0x8027A8D8u, 0x00000000u, 0x00003000u }, /* 14 */
        { 0x8027A8DCu, 0x8027A7D0u, 0x8027A8E0u, 0x00006000u, 0xFFFFF000u }, /* 15 */
        { 0x8027A8E4u, 0x8027A75Cu, 0x8027A8E8u, 0x00008000u, 0xFFFFD000u }, /* 16 */
        { 0x8027A7E4u, 0x8027A7E8u, 0x8027A794u, 0x00004000u, 0x00001000u }, /* 17 */
        { 0x8027A7C4u, 0x8027A8ECu, 0x8027A8F0u, 0xFFFFC71Du, 0x00007000u }, /* 18 */
        { 0x8027A7C4u, 0x8027A8ECu, 0x8027A8F0u, 0xFFFFC71Du, 0x00007000u }, /* 19 */
        { 0x8027A75Cu, 0x8027A75Cu, 0x8027A8F4u, 0x00008000u, 0xFFFFB000u }, /* 20 */
        { 0x8027A8F8u, 0x8027A8FCu, 0x8027A900u, 0x00008000u, 0xFFFFB000u }, /* 21 */
        { 0x8027A75Cu, 0x8027A904u, 0x8027A908u, 0x00008000u, 0xFFFFB000u }, /* 22 */
        { 0x8027A90Cu, 0x8027A75Cu, 0x8027A910u, 0x00005555u, 0xFFFFD000u }, /* 23 */
        { 0x8027A914u, 0x8027A918u, 0x8027A91Cu, 0x000038E3u, 0x00001000u }, /* 24 */
        { 0x8027A920u, 0x8027A924u, 0x8027A928u, 0x00004000u, 0xFFFFD000u }, /* 25 */
        { 0x8027A92Cu, 0x8027A838u, 0x8027A930u, 0x00004000u, 0xFFFFD000u }, /* 26 */
        { 0x8027A934u, 0x8027A844u, 0x8027A938u, 0x00004000u, 0xFFFFD000u }, /* 27 */
        { 0x8027A93Cu, 0x8027A940u, 0x8027A944u, 0x00004000u, 0xFFFFD000u }, /* 28 */
        { 0x8027A948u, 0x8027A94Cu, 0x8027A950u, 0x00005555u, 0xFFFFD000u }, /* 29 */
        { 0x8027A954u, 0x8027A958u, 0x8027A75Cu, 0x00004000u, 0xFFFFD000u }, /* 30 */
        { 0x8027A95Cu, 0x8027A960u, 0x8027A964u, 0x00005555u, 0xFFFFD000u }, /* 31 */
        { 0x8027A968u, 0x8027A96Cu, 0x8027A970u, 0x00004000u, 0x00005000u }, /* 32 */
    },
};

void fn_801228BC(void* c) {
    u8* g = lbl_8022342C;
    s32 k = ((gs32*)((u8*)c + 0x20))->v;
    u32 e = ((gu32*)(lbl_802261D8 + 0x90))->v;
    f32 x, y, z;
    u32 a, b;

    if (k == 0 || k == 1) {
        const Ev28bcCam* t = &ev28bc_cam[k][e > 0x20u ? 0 : e];

        x = DP(gf32, t->x)->v;
        y = DP(gf32, t->y)->v;
        z = DP(gf32, t->z)->v;
        a = t->a;
        b = t->b;
    } else {
        x = y = z = lbl_8027A75C.v;
        a = 0;
        b = 0;
    }
    ((gu32*)(g + 0x64))->v = a;
    ((gu32*)(g + 0x68))->v = b;
    ((gf32*)(g + 0xAF0))->v = x;
    ((gf32*)(g + 0xAF4))->v = y;
    ((gf32*)(g + 0xAF8))->v = z;
    ((gu32*)(g + 0x860))->v = GADDR(c);
    ((gs32*)(g + 0x58))->v = 0;
    ((gu32*)(g + 0x54))->v = ((gu32*)((u8*)c + 0x4))->v + 1;
    TskSendMsgTOT(0x10, 0x800, 1);
}

/* RKO (30/10/26 08:23) — T5.79 (P4): fn_8011DEA0 (0x4B/07, seq6.c), desde el asm: evento de escena 0xD con c en GameState +0x860 y en
 * +0x864 c+0x954 o, si es 0, c+0x40 (el rival); +0x54 = c+0x4 + 1 y TskSendMsgTOT(0x10, 0x800, 1). Orden del asm. */
void fn_8011DEA0(void* c);

void fn_8011DEA0(void* c) {
    u8* g = lbl_8022342C;
    u32 m = ((gu32*)((u8*)c + 0x954))->v;
    u32 k;

    if (m == 0) m = ((gu32*)((u8*)c + 0x40))->v;
    ((gu32*)(g + 0x860))->v = GADDR(c);
    ((gu32*)(g + 0x864))->v = m;
    k = ((gu32*)((u8*)c + 0x4))->v + 1;
    ((gs32*)(g + 0x58))->v = 0xD;
    ((gu32*)(g + 0x54))->v = k;
    TskSendMsgTOT(0x10, 0x800, 1);
}
#endif
